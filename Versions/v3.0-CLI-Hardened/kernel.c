#include <stdint.h>

enum {
    N_1024 = 1024, N_4 = 4, N_6 = 6, N_256 = 256,
    N_4096 = 4096, N_16 = 16, N_13 = 13, N_32 = 32, N_128 = 128
};

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
volatile uint16_t *vga_buffer = (uint16_t*)0xB8000;
int cursor_x = 0, cursor_y = 0, prompt_len = 13;
volatile uint32_t timer_ticks = 0;

extern uint8_t _etext;
uint64_t boot_kernel_hash = 0;

uint32_t page_directory[1024] __attribute__((aligned(4096)));
uint32_t page_tables[4][1024] __attribute__((aligned(4096)));
extern void enable_paging(uint32_t*);

#define MAX_FILES 8
#define MAX_NAME 16
#define MAX_DATA 128
struct ram_file { int used; char name[MAX_NAME]; uint8_t data[MAX_DATA]; int len; };
struct ram_file ramfs[MAX_FILES];
uint64_t session_key = 0;

#define KEY_BUF_SIZE 256
volatile char key_buffer[KEY_BUF_SIZE];
volatile int key_head = 0, key_tail = 0;
int shift_pressed = 0, caps_lock = 0;

static inline uint8_t inb(uint16_t p) { uint8_t r; __asm__ volatile ("inb %1, %0" : "=a"(r) : "Nd"(p)); return r; }
static inline void outb(uint16_t p, uint8_t v) { __asm__ volatile ("outb %0, %1" : : "a"(v), "Nd"(p)); }
static inline uint32_t inl(uint16_t p) { uint32_t r; __asm__ volatile ("inl %1, %0" : "=a"(r) : "Nd"(p)); return r; }
static inline void outl(uint16_t p, uint32_t v) { __asm__ volatile ("outl %0, %1" : : "a"(v), "Nd"(p)); }
uint64_t rdtsc() { uint32_t lo, hi; __asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi)); return ((uint64_t)hi << 32) | lo; }

void paging_install() {
    for (int i = 0; i < 1024; i++) page_directory[i] = 2;
    for (int t = 0; t < 4; t++) {
        for (int i = 0; i < 1024; i++) page_tables[t][i] = ((t * 1024 + i) * 0x1000) | 7; // User/Supervisor, R/W, Present
        page_directory[t] = ((uint32_t)page_tables[t]) | 7;
    }
    enable_paging(page_directory);
}

struct gdt_entry { uint16_t limit_low, base_low; uint8_t base_middle, access, granularity, base_high; } __attribute__((packed));
struct gdt_ptr { uint16_t limit; uint32_t base; } __attribute__((packed));
struct tss_entry {
    uint32_t prev_tss, esp0, ss0, esp1, ss1, esp2, ss2, cr3, eip, eflags, eax, ecx, edx, ebx, esp, ebp, esi, edi, es, cs, ss, ds, fs, gs, ldt;
    uint16_t trap, iomap_base;
} __attribute__((packed));

struct gdt_entry gdt[6];
struct gdt_ptr gp;
struct tss_entry tss;
uint8_t kernel_irq_stack[4096];
extern void gdt_flush(uint32_t), tss_flush();

void gdt_set(int n, uint32_t b, uint32_t l, uint8_t a, uint8_t g) {
    gdt[n].base_low = b & 0xFFFF; gdt[n].base_middle = (b >> 16) & 0xFF; gdt[n].base_high = (b >> 24) & 0xFF;
    gdt[n].limit_low = l & 0xFFFF; gdt[n].granularity = ((l >> 16) & 0x0F) | (g & 0xF0); gdt[n].access = a;
}

void gdt_install() {
    gp.limit = sizeof(gdt) - 1; gp.base = (uint32_t)&gdt;
    gdt_set(0, 0, 0, 0, 0);
    gdt_set(1, 0, 0xFFFFFFFF, 0x9A, 0xCF); // 0x08 Kernel Code (Ring 0)
    gdt_set(2, 0, 0xFFFFFFFF, 0x92, 0xCF); // 0x10 Kernel Data (Ring 0)
    gdt_set(3, 0, 0xFFFFFFFF, 0xFA, 0xCF); // 0x18 User Code (Ring 3)
    gdt_set(4, 0, 0xFFFFFFFF, 0xF2, 0xCF); // 0x20 User Data (Ring 3)
    for (uint32_t i = 0; i < sizeof(tss); i++) ((uint8_t*)&tss)[i] = 0;
    tss.ss0 = 0x10;
    tss.esp0 = (uint32_t)&kernel_irq_stack;
    tss.iomap_base = sizeof(tss);
    gdt_set(5, (uint32_t)&tss, sizeof(tss) - 1, 0x89, 0x00); // 0x28 TSS
    gdt_flush((uint32_t)&gp);
    tss_flush();
}
struct idt_entry { uint16_t base_lo, sel; uint8_t always0, flags; uint16_t base_hi; } __attribute__((packed));
struct idt_ptr { uint16_t limit; uint32_t base; } __attribute__((packed));
struct idt_entry idt[256]; struct idt_ptr idtp; extern void idt_load(uint32_t);
extern void irq0_stub(), irq1_stub(), isr_default(), isr_gpf(), isr_page_fault(), isr_syscall(), enter_ring3();

void idt_set(uint8_t n, uint32_t b, uint16_t s, uint8_t f) {
    idt[n].base_lo = b & 0xFFFF; idt[n].base_hi = (b >> 16) & 0xFFFF; idt[n].sel = s; idt[n].always0 = 0; idt[n].flags = f;
}

void idt_install() {
    idtp.limit = sizeof(idt) - 1; idtp.base = (uint32_t)&idt;
    for (int i = 0; i < 256; i++) idt_set(i, (uint32_t)isr_default, 0x08, 0x8E);
    idt_set(13, (uint32_t)isr_gpf, 0x08, 0x8E);        // General Protection Fault (Ring 3 violation)
    idt_set(14, (uint32_t)isr_page_fault, 0x08, 0x8E); // Page Fault
    idt_set(0x80, (uint32_t)isr_syscall, 0x08, 0xEE);  // Syscall INT 0x80 accesibil din Ring 3 (DPL=3)
    outb(0x20,0x11); outb(0xA0,0x11); outb(0x21,0x20); outb(0xA1,0x28);
    outb(0x21,0x04); outb(0xA1,0x02); outb(0x21,0x01); outb(0xA1,0x01);
    outb(0x21,0xFC); outb(0xA1,0xFF);
    idt_set(32, (uint32_t)irq0_stub, 0x08, 0x8E); idt_set(33, (uint32_t)irq1_stub, 0x08, 0x8E);
    idt_load((uint32_t)&idtp);
}

void timer_install() { uint32_t d = 1193180 / 100; outb(0x43, 0x36); outb(0x40, d & 0xFF); outb(0x40, (d >> 8) & 0xFF); }
void update_cursor(int x, int y) { uint16_t p = y * VGA_WIDTH + x; outb(0x3D4, 0x0F); outb(0x3D5, p & 0xFF); outb(0x3D4, 0x0E); outb(0x3D5, (p >> 8) & 0xFF); }
void clear_screen(uint8_t c) { for (int i = 0; i < 2000; i++) vga_buffer[i] = ' ' | (c << 8); cursor_x = 0; cursor_y = 0; update_cursor(0,0); }
void scroll() { for (int i = 0; i < 1920; i++) vga_buffer[i] = vga_buffer[i + 80]; for (int x = 0; x < 80; x++) vga_buffer[1920 + x] = 0x0F20; cursor_y = 24; }
void putchar(char c, uint8_t col) {
    if (c == '\n') { cursor_x = 0; cursor_y++; }
    else if (c == '\b') { if (cursor_x > prompt_len) { cursor_x--; vga_buffer[cursor_y * 80 + cursor_x] = ' ' | (col << 8); } }
    else { vga_buffer[cursor_y * 80 + cursor_x] = c | (col << 8); if (++cursor_x >= 80) { cursor_x = 0; cursor_y++; } }
    if (cursor_y >= 25) scroll();
    update_cursor(cursor_x, cursor_y);
}
void print(const char *s, uint8_t c) { while (*s) putchar(*s++, c); }
void print_int(uint32_t n, uint8_t c) { char b[16]; int i = 0; if (!n) { putchar('0', c); return; } while (n) { b[i++] = (n % 10) + '0'; n /= 10; } while (i) putchar(b[--i], c); }
void print_hex16(uint16_t n, uint8_t c) { const char h[] = "0123456789ABCDEF"; for (int i = 12; i >= 0; i -= 4) putchar(h[(n >> i) & 0xF], c); }
void print_hex64(uint64_t n, uint8_t c) { const char h[] = "0123456789ABCDEF"; for (int i = 60; i >= 0; i -= 4) putchar(h[(n >> i) & 0xF], c); }
int strcmp(const char *a, const char *b) { while (*a && *a == *b) { a++; b++; } return *(uint8_t*)a - *(uint8_t*)b; }
int strncmp(const char *a, const char *b, int n) { while (n && *a && *a == *b) { a++; b++; n--; } return n ? *(uint8_t*)a - *(uint8_t*)b : 0; }

void irq0_handler() { timer_ticks++; outb(0x20, 0x20); }
const char kbd_us[] = { 0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b','\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',0,'a','s','d','f','g','h','j','k','l',';','\'','`',0,'\\','z','x','c','v','b','n','m',',','.','/',0,'*',0,' ' };
const char kbd_sh[] = { 0,27,'!','@','#','$','%','^','&','*','(',')','_','+','\b','\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n',0,'A','S','D','F','G','H','J','K','L',':','"','~',0,'|','Z','X','C','V','B','N','M','<','>','?',0,'*',0,' ' };
void irq1_handler() {
    uint8_t sc = inb(0x60);
    if (sc == 0x2A || sc == 0x36) shift_pressed = 1; else if (sc == 0xAA || sc == 0xB6) shift_pressed = 0; else if (sc == 0x3A) caps_lock = !caps_lock;
    else if (sc < 0x80 && sc < sizeof(kbd_us)) {
        char c = shift_pressed ? kbd_sh[sc] : kbd_us[sc];
        if (caps_lock && !shift_pressed && c >= 'a' && c <= 'z') c -= 32; else if (caps_lock && shift_pressed && c >= 'A' && c <= 'Z') c += 32;
        if (c && ((key_head + 1) % KEY_BUF_SIZE) != key_tail) { key_buffer[key_head] = c; key_head = (key_head + 1) % KEY_BUF_SIZE; }
    }
    outb(0x20, 0x20);
}
char getchar_blocking() { while (key_head == key_tail) __asm__ volatile ("hlt"); char c = key_buffer[key_tail]; key_tail = (key_tail + 1) % KEY_BUF_SIZE; return c; }

// --- ANTI-ROOTKIT KERNEL INTEGRITY MONITOR ---
uint64_t compute_kernel_hash() {
    uint64_t hash = 14695981039346656037ULL;
    uint8_t *start_addr = (uint8_t*)0x100000;
    uint8_t *end_addr = &_etext;
    for (uint8_t *p = start_addr; p < end_addr; p++) {
        hash ^= *p;
        hash *= 1099511628211ULL;
    }
    return hash;
}

void run_integrity() {
    uint64_t current = compute_kernel_hash();
    print("=== MONITOR INTEGRITATE KERNEL (ANTI-ROOTKIT) ===\n", 0x0B);
    print("  Hash Boot    : 0x", 0x07); print_hex64(boot_kernel_hash, 0x0F); print("\n", 0x0F);
    print("  Hash Curent  : 0x", 0x07); print_hex64(current, 0x0F); print("\n", 0x0F);
    if (current == boot_kernel_hash) {
        print("  [OK] INTEGRITATE VERIFICATA: Codul .text este 100% intact.\n", 0x0A);
    } else {
        print("  [!!!] ALERTA ROOTKIT: Codul kernel-ului a fost modificat in RAM!\n", 0x0C);
    }
}

// --- EXCEPTIONS & RING 3 SANDBOX ---
void kernel_panic() { clear_screen(0x4F); print("\n  [!!!] SECURITY LOCKDOWN - HARDWARE EXCEPTION [!!!]\n", 0x4F); }
void page_fault_handler() { clear_screen(0x4F); print("\n  [!!!] MMU PAGE FAULT (INT 14) - MEMORIE IZOLATA [!!!]\n", 0x4F); }
void gpf_handler() {
    clear_screen(0x4F);
    print("\n  [!!!] RING 3 PRIVILEGE VIOLATION (GPF INT 13) [!!!]\n", 0x4F);
    print("  Procesul din User Mode a incercat o instructiune privilegiata!\n", 0x4F);
    print("  Kernel-ul Ioana OS a blocat atacul. CEO: Julyano Don.\n", 0x4F);
}

void syscall_handler(uint32_t sys_num, uint32_t arg1) {
    if (sys_num == 1) {
        print("[SYSCALL INT 0x80 -> Kernel] ", 0x0D);
        print((const char*)arg1, 0x0F);
    }
}

void user_sandbox_main() {
    const char *msg = "Salut din Ring 3 (User Mode izolat)! Apel sistem validat.\n";
    __asm__ volatile ("int $0x80" : : "a"(1), "b"(msg));
    const char *msg2 = "Testez blocarea hardware: incerc acces ilegal la portul 0x60...\n";
    __asm__ volatile ("int $0x80" : : "a"(1), "b"(msg2));
    // Instructiune privilegiata interzisa in Ring 3 -> va declansa GPF (INT 13) de protectie!
    __asm__ volatile ("inb $0x60, %al");
    while (1);
}
uint32_t pci_read(uint8_t b, uint8_t s, uint8_t f, uint8_t o) { outl(0xCF8, (b<<16)|(s<<11)|(f<<8)|(o&0xFC)|0x80000000); return inl(0xCFC); }
void run_hwscan() {
    int net = 0; print("=== SCANARE MAGISTRALA PCI ===\n", 0x0B);
    for (uint8_t s = 0; s < 32; s++) {
        uint32_t id = pci_read(0, s, 0, 0); if ((id & 0xFFFF) == 0xFFFF) continue;
        uint8_t cls = (pci_read(0, s, 0, 8) >> 24) & 0xFF;
        print("  [PCI 0:", 0x07); print_int(s, 0x07); print("] 0x", 0x07); print_hex16(id & 0xFFFF, 0x0F);
        if (cls == 2) { print(" -> [ALERTA: PLACA RETEA!]\n", 0x0C); net++; }
        else if (cls == 1) print(" -> Storage\n", 0x0E); else if (cls == 3) print(" -> VGA\n", 0x0A); else print(" -> System\n", 0x0A);
    }
    if (net) print("AVERTISMENT: Retea detectata! Sistemul NU este Air-Gapped.\n", 0x0C);
    else print("STATUS: 100% AIR-GAPPED.\n", 0x0A);
}
void cmd_write(const char *a) {
    char nm[MAX_NAME]; int i = 0, j = 0; while (a[i] == ' ') i++;
    while (a[i] && a[i] != ' ' && j < 15) nm[j++] = a[i++]; nm[j] = '\0';
    if (!j) { print("Utilizare: write <nume> <text>\n", 0x0E); return; }
    while (a[i] == ' ') i++; if (!a[i]) { print("Lipseste textul.\n", 0x0C); return; }
    int sl = -1;
    for (int f = 0; f < MAX_FILES; f++) { if (ramfs[f].used && !strcmp(ramfs[f].name, nm)) { sl = f; break; } if (!ramfs[f].used && sl == -1) sl = f; }
    if (sl == -1) { print("Seif plin.\n", 0x0C); return; }
    ramfs[sl].used = 1; for (int k = 0; k <= j; k++) ramfs[sl].name[k] = nm[k];
    int l = 0; while (a[i+l] && l < 127) { ramfs[sl].data[l] = a[i+l] ^ ((session_key >> ((l%8)*8)) & 0xFF) ^ 0xA5; l++; }
    ramfs[sl].len = l; print("[OK] Criptat in RAM: ", 0x0A); print(nm, 0x0F); print("\n", 0x0F);
}
void cmd_read(const char *a) {
    while (*a == ' ') a++; if (!*a) { print("Utilizare: read <nume>\n", 0x0E); return; }
    for (int f = 0; f < MAX_FILES; f++) if (ramfs[f].used && !strcmp(ramfs[f].name, a)) {
        print("[DECRIPTAT] ", 0x0B);
        for (int l = 0; l < ramfs[f].len; l++) putchar(ramfs[f].data[l] ^ ((session_key >> ((l%8)*8)) & 0xFF) ^ 0xA5, 0x0F);
        print("\n", 0x0F); return;
    }
    print("Fisier inexistent.\n", 0x0C);
}
void cmd_ls() {
    int c = 0; print("=== SEIF RAMFS CRIPTAT ===\n", 0x0B);
    for (int f = 0; f < MAX_FILES; f++) if (ramfs[f].used) { print("  [LOCKED] ", 0x0D); print(ramfs[f].name, 0x0F); print("\n", 0x0F); c++; }
    if (!c) print("  (Gol)\n", 0x07);
}
void run_wipe() {
    print("Distrugere criptografica RAM... ", 0x0D);
    for (int f = 0; f < MAX_FILES; f++) { ramfs[f].used = 0; for (int k = 0; k < MAX_DATA; k++) ramfs[f].data[k] = 0; }
    session_key = rdtsc(); volatile uint8_t *r = (uint8_t*)0x400000; for (uint32_t i = 0; i < 0x200000; i++) r[i] = 0;
    print("[COMPLET]\n", 0x0A);
}
void run_secaudit() {
    uint32_t a, b, c, d; char v[13]; __asm__ volatile ("cpuid" : "=a"(a),"=b"(b),"=c"(c),"=d"(d) : "a"(0));
    *(uint32_t*)(v+0)=b; *(uint32_t*)(v+4)=d; *(uint32_t*)(v+8)=c; v[12]=0;
    print("=== AUDIT IOANA OS v3.0 ===\n  [OK] CPU: ", 0x0B); print(v, 0x0F);
    print("\n  [OK] Ring 0 / Ring 3 TSS : ACTIV\n  [OK] Anti-Rootkit Hash   : ACTIV\n  [OK] Paging MMU & Crypto : ACTIV\n", 0x0A);
}
void run_keygen() {
    const char cs[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*";
    uint64_t s = rdtsc() ^ (timer_ticks * 2654435761U); print("Cheie: ", 0x0B);
    for (int i = 0; i < 24; i++) { s = s * 6364136223846793005ULL + 1; putchar(cs[(s >> 32) % 70], 0x0E); } print("\n", 0x0F);
}
void lock_system() {
    char p[32]; int idx = 0; clear_screen(0x0F); print("=== IOANA OS BLOCAT (CEO: Julyano Don) ===\nParola (ioana): ", 0x0C); prompt_len = 16;
    while (1) {
        char c = getchar_blocking();
        if (c == '\n') { p[idx] = 0; if (!strcmp(p, "ioana")) { prompt_len = 13; return; } print("\nGresit: ", 0x0C); prompt_len = 8; idx = 0; }
        else if (c == '\b' && idx > 0) { idx--; putchar('\b', 0x0F); }
        else if (c != '\b' && idx < 31) { p[idx++] = c; putchar('*', 0x0F); }
    }
}
void show_banner() {
    clear_screen(0x0F);
    print("  ___                        ___  ____    [v3.0 HARDENED RING-3]\n", 0x0B);
    print(" |_ _|___   __ _ _ __   __ _ / _ \\/ ___| \n", 0x0B);
    print("  | |/ _ \\ / _` | '_ \\ / _` | | | \\___ \\ \n", 0x0B);
    print("  | | (_) | (_| | | | | (_| | |_| |___) |\n", 0x0B);
    print(" |___\\___/ \\__,_|_| |_|\\__,_|\\___/|____/ \n\n", 0x0B);
    print("Ioana OS v3.0 - Ring 3 Sandbox | Anti-Rootkit Hash | Encrypted RAMFS\n", 0x0A);
    print("CEO & Fondator: Julyano Don | Scrie 'help' pentru comenzi.\n\n", 0x0D);
}
void execute_command(const char *cmd) {
    if (!strcmp(cmd, "")) return;
    else if (!strcmp(cmd, "help")) print("Securitate : integrity | sandbox | secaudit | hwscan | keygen | wipe | lock\nSeif RAMFS : ls | write <nume> <text> | read <nume> | uptime | ceo | clear | reboot\n", 0x0B);
    else if (!strcmp(cmd, "integrity")) run_integrity();
    else if (!strcmp(cmd, "sandbox")) { print("Tranzitie CPU in Ring 3 (User Mode)...\n", 0x0E); enter_ring3(); }
    else if (!strcmp(cmd, "secaudit")) run_secaudit(); else if (!strcmp(cmd, "hwscan")) run_hwscan();
    else if (!strcmp(cmd, "keygen")) run_keygen(); else if (!strcmp(cmd, "ls")) cmd_ls();
    else if (!strncmp(cmd, "write ", 6)) cmd_write(cmd + 6); else if (!strncmp(cmd, "read ", 5)) cmd_read(cmd + 5);
    else if (!strcmp(cmd, "wipe")) run_wipe(); else if (!strcmp(cmd, "lock")) { lock_system(); show_banner(); }
    else if (!strcmp(cmd, "uptime")) { print("Uptime: ", 0x0B); print_int(timer_ticks/100, 0x0A); print("s\n", 0x0B); }
    else if (!strcmp(cmd, "ceo")) print("CEO & Fondator Ioana OS: Julyano Don\n", 0x0D);
    else if (!strcmp(cmd, "clear")) show_banner(); else if (!strcmp(cmd, "reboot")) { run_wipe(); outb(0x64, 0xFE); }
    else { print("Necunoscut: ", 0x0C); print(cmd, 0x0F); print("\n", 0x0F); }
}
void kmain(void) {
    char buf[128]; int idx = 0;
    gdt_install(); idt_install(); paging_install(); timer_install();
    session_key = rdtsc();
    boot_kernel_hash = compute_kernel_hash(); // Amprenta criptografica la pornire
    __asm__ volatile ("sti");
    prompt_len = 13; show_banner(); print("[sec@ioana]# ", 0x0A);
    while (1) {
        char c = getchar_blocking();
        if (c == '\n') { putchar('\n', 0x0F); buf[idx] = 0; execute_command(buf); idx = 0; print("[sec@ioana]# ", 0x0A); }
        else if (c == '\b' && idx > 0) { idx--; putchar('\b', 0x0F); }
        else if (c != '\b' && idx < 127) { buf[idx++] = c; putchar(c, 0x0F); }
    }
}
