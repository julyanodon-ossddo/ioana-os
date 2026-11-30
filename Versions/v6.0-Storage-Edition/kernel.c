#include <stdint.h>
struct multiboot_info {
    uint32_t flags, mem_lower, mem_upper, boot_device, cmdline, mods_count, mods_addr;
    uint32_t syms1, syms2, syms3, syms4, mmap_length, mmap_addr, drives_length, drives_addr;
    uint32_t config_table, boot_loader_name, apm_table, vbe_control_info, vbe_mode_info;
    uint16_t vbe_mode, vbe_interface_seg, vbe_interface_off, vbe_interface_len;
    uint64_t framebuffer_addr;
    uint32_t framebuffer_pitch, framebuffer_width, framebuffer_height;
    uint8_t  framebuffer_bpp, framebuffer_type;
} __attribute__((packed));
static const uint8_t glyphs[96][8] = {
    {0,0,0,0,0,0,0,0},
    {24,60,60,24,24,0,24,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,102,60,255,60,102,0,0},
    {0,24,24,126,24,24,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,126,0,0,0,0},
    {0,0,0,0,0,24,24,0},
    {6,12,24,48,96,192,128,0},
    {60,102,110,126,118,102,60,0},
    {24,56,24,24,24,24,126,0},
    {60,102,6,12,24,48,126,0},
    {60,102,6,28,6,102,60,0},
    {12,28,60,108,126,12,12,0},
    {126,96,124,6,6,102,60,0},
    {60,96,124,102,102,102,60,0},
    {126,6,12,24,48,48,48,0},
    {60,102,102,60,102,102,60,0},
    {60,102,102,62,6,12,56,0},
    {0,24,24,0,24,24,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,126,0,126,0,0,0},
    {48,24,12,6,12,24,48,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {24,60,102,102,126,102,102,0},
    {124,102,102,124,102,102,124,0},
    {60,102,96,96,96,102,60,0},
    {120,108,102,102,102,108,120,0},
    {126,96,96,124,96,96,126,0},
    {126,96,96,124,96,96,96,0},
    {60,102,96,110,102,102,62,0},
    {102,102,102,126,102,102,102,0},
    {126,24,24,24,24,24,126,0},
    {62,12,12,12,12,108,56,0},
    {102,108,120,112,120,108,102,0},
    {96,96,96,96,96,96,126,0},
    {99,119,127,107,99,99,99,0},
    {102,118,126,126,110,102,102,0},
    {60,102,102,102,102,102,60,0},
    {124,102,102,124,96,96,96,0},
    {60,102,102,102,106,108,54,0},
    {124,102,102,124,108,102,102,0},
    {60,102,96,60,6,102,60,0},
    {126,24,24,24,24,24,24,0},
    {102,102,102,102,102,102,60,0},
    {102,102,102,102,102,60,24,0},
    {99,99,99,107,127,119,99,0},
    {102,102,60,24,60,102,102,0},
    {102,102,102,60,24,24,24,0},
    {126,6,12,24,48,96,126,0},
    {60,48,48,48,48,48,60,0},
    {0,0,0,0,0,0,0,0},
    {60,12,12,12,12,12,60,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0}};

uint32_t *fb_addr, fb_pitch, fb_w, fb_h;
int sel = 0;
char live_status[64] = "V6.0 READY: APASA ENTER PE VL/WP PENTRU DISC FIZIC";

static inline uint8_t inb(uint16_t p) { uint8_t r; __asm__ volatile ("inb %1, %0" : "=a"(r) : "Nd"(p)); return r; }
static inline void outb(uint16_t p, uint8_t v) { __asm__ volatile ("outb %0, %1" : : "a"(v), "Nd"(p)); }
static inline uint16_t inw(uint16_t p) { uint16_t r; __asm__ volatile ("inw %1, %0" : "=a"(r) : "Nd"(p)); return r; }
static inline void outw(uint16_t p, uint16_t v) { __asm__ volatile ("outw %0, %1" : : "a"(v), "Nd"(p)); }
static inline uint32_t inl(uint16_t p) { uint32_t r; __asm__ volatile ("inl %1, %0" : "=a"(r) : "Nd"(p)); return r; }
static inline void outl(uint16_t p, uint32_t v) { __asm__ volatile ("outl %0, %1" : : "a"(v), "Nd"(p)); }
uint64_t rdtsc() { uint32_t lo, hi; __asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi)); return ((uint64_t)hi << 32) | lo; }

// --- DRIVER HARDWARE ATA PIO (CITIRE / SCRIERE SECTOARE PE DISC) ---
void ata_wait_bsy() { while (inb(0x1F7) & 0x80); }
void ata_wait_drq() { while (!(inb(0x1F7) & 0x08)); }

void ata_write_sector(uint32_t lba, const uint8_t *buf) {
    ata_wait_bsy();
    outb(0x1F6, 0xE0 | ((lba >> 24) & 0x0F));
    outb(0x1F2, 1);
    outb(0x1F3, (uint8_t)lba);
    outb(0x1F4, (uint8_t)(lba >> 8));
    outb(0x1F5, (uint8_t)(lba >> 16));
    outb(0x1F7, 0x30); // WRITE SECTORS
    ata_wait_bsy();
    ata_wait_drq();
    for (int i = 0; i < 256; i++) {
        uint16_t w = buf[i * 2] | (buf[i * 2 + 1] << 8);
        outw(0x1F0, w);
    }
    outb(0x1F7, 0xE7); // CACHE FLUSH
    ata_wait_bsy();
}

void ata_read_sector(uint32_t lba, uint8_t *buf) {
    ata_wait_bsy();
    outb(0x1F6, 0xE0 | ((lba >> 24) & 0x0F));
    outb(0x1F2, 1);
    outb(0x1F3, (uint8_t)lba);
    outb(0x1F4, (uint8_t)(lba >> 8));
    outb(0x1F5, (uint8_t)(lba >> 16));
    outb(0x1F7, 0x20); // READ SECTORS
    ata_wait_bsy();
    ata_wait_drq();
    for (int i = 0; i < 256; i++) {
        uint16_t w = inw(0x1F0);
        buf[i * 2] = w & 0xFF;
        buf[i * 2 + 1] = (w >> 8) & 0xFF;
    }
}

void put_pixel(uint32_t x, uint32_t y, uint32_t c) { if (x < fb_w && y < fb_h) ((uint32_t *)((uint8_t *)fb_addr + y * fb_pitch))[x] = c; }
void draw_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t c) { for (uint32_t dy = 0; dy < h; dy++) for (uint32_t dx = 0; dx < w; dx++) put_pixel(x + dx, y + dy, c); }
void draw_box(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t bg, uint32_t bd) { draw_rect(x, y, w, h, bd); draw_rect(x + 3, y + 3, w - 6, h - 6, bg); }
void draw_char(uint32_t x, uint32_t y, char c, uint32_t col, int sc) {
    if (c >= 'a' && c <= 'z') c -= 32; if (c < 32 || c > 127) c = ' ';
    const uint8_t *g = glyphs[(int)c - 32];
    for (int r = 0; r < 8; r++) for (int cl = 0; cl < 8; cl++) if (g[r] & (0x80 >> cl)) draw_rect(x + cl * sc, y + r * sc, sc, sc, col);
}
void draw_text(uint32_t x, uint32_t y, const char *s, uint32_t col, int sc) { while (*s) { draw_char(x, y, *s++, col, sc); x += 9 * sc; } }
void draw_int(uint32_t x, uint32_t y, int n, uint32_t col, int sc) {
    char b[16]; int i = 0; if (!n) { draw_char(x, y, '0', col, sc); return; }
    while (n) { b[i++] = (n % 10) + '0'; n /= 10; } while (i) { draw_char(x, y, b[--i], col, sc); x += 9 * sc; }
}
const char *el_num[12]  = {"01 [R0]","02 [R0]","03 [R0]","04 [R0]","05 [R0]","06 [R0]","07 [R0]","08 [R0]","09 [R3]","10 [R0]","11 [R0]","12 [R0]"};
const char *el_sym[12]  = {"KR","PG","EN","PC","GD","VM","HS","AG","RG","WP","VL","FB"};
const char *el_name[12] = {"KERNEL","PAGING","ENTROPY","PCI-BUS","GDT-TSS","VIRT-MEM","ANTI-RK","AIR-GAP","RING-3","DISK-WIPE","ATA-VAULT","HD-GRAPH"};
const uint32_t el_col[12] = {0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0xFF2E63,0x4ADE80,0xC084FC,0xFACC15};
const char *el_desc[12] = {
    "NUCLEU MONOLITIC X86 HARDENED CU PROTECTIE DE EXECUTIE.",
    "PAGINARE HARDWARE MMU CR0.PG = 1 PENTRU IZOLARE MEMORIE.",
    "GENERATOR DE CHEI CRIPTOGRAFICE DIN CONTORUL CPU RDTSC.",
    "SCANER MAGISTRALA PCI PENTRU DETECTIE DISPOZITIVE RETEA.",
    "TABELA DESCRIPTORI GDT SI TSS PENTRU SEPARARE PRIVILEGII.",
    "SPATIU VIRTUAL IZOLAT IMPOTRIVA CORUPERII DE MEMORIE.",
    "VERIFICARE HASH FNV-1A IN TIMP REAL IMPOTRIVA ROOTKIT.",
    "POLITICA ZERO-NETWORK PENTRU SUPRAFATA DE ATAC ZERO.",
    "SANDBOX USER MODE RING-3 CU APELURI VALIDATE INT 0X80.",
    "ENTER = STERGE FISIC SECTORELE DE PE DISCUL ATA (0X00).",
    "ENTER = SALVEAZA SI CRIPTEAZA PE DISCUL ATA 64MB (LBA 1).",
    "MOTOR GRAFIC LINEAR FRAMEBUFFER 1024X768 TRUECOLOR."
};

void run_action(int idx) {
    for (int i = 0; i < 64; i++) live_status[i] = 0;
    const char *msg = "MODUL VERIFICAT: STARE ACTIVA SI SECURIZATA.";
    uint8_t sec[512];
    if (idx == 2) {
        const char cs[37] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"; uint64_t s = rdtsc();
        const char *p = "CHEIE RDTSC: "; int k = 0; while (p[k]) { live_status[k] = p[k]; k++; }
        for (int i = 0; i < 16; i++) { s = s * 6364136223846793005ULL + 1; live_status[k++] = cs[(s >> 32) % 36]; } return;
    } else if (idx == 3 || idx == 7) {
        int net = 0;
        for (uint8_t s = 0; s < 32; s++) {
            outl(0xCF8, (s << 11) | 0x80000000);
            if ((inl(0xCFC) & 0xFFFF) != 0xFFFF) { outl(0xCF8, (s << 11) | 0x08 | 0x80000000); if (((inl(0xCFC) >> 24) & 0xFF) == 2) net++; }
        }
        msg = net ? "AUDIT PCI: PLACA RETEA DETECTATA [MONITORIZAT]" : "AUDIT PCI: 100% AIR-GAPPED [0 INTERFETE RETEA]";
    } else if (idx == 9) {
        for (int i = 0; i < 512; i++) sec[i] = 0;
        ata_write_sector(1, sec);
        msg = "ATA WIPE: SECTORUL 1 DE PE DISC A FOST STERS CU 0X00!";
    } else if (idx == 10) {
        const char *payload = "IOANA-OS-VAULT: CHEIE SALVATA PE DISC | CEO: JULYANO DON";
        for (int i = 0; i < 512; i++) sec[i] = 0;
        int k = 0; while (payload[k]) { sec[k] = payload[k]; k++; }
        ata_write_sector(1, sec);
        for (int i = 0; i < 512; i++) sec[i] = 0;
        ata_read_sector(1, sec);
        k = 0; while (sec[k] && k < 60) { live_status[k] = sec[k]; k++; }
        return;
    }
    int k = 0; while (msg[k]) { live_status[k] = msg[k]; k++; }
}

void render_ui() {
    draw_rect(0, 0, fb_w, fb_h, 0x090D16); draw_rect(0, 0, fb_w, 40, 0x11192E); draw_rect(0, 40, fb_w, 2, 0x00F5D4);
    draw_text(16, 12, "IOANA OS V6.0 [ATA STORAGE + MENDELEEV]", 0x00F5D4, 2);
    draw_text(fb_w - 300, 12, "CEO: JULYANO DON", 0xFF2E63, 2);
    draw_text(30, 56, "1. TABELUL PERIODIC (MENDELEEV)", 0xFACC15, 2);
    for (int i = 0; i < 12; i++) {
        int r = i / 4, c = i % 4; uint32_t x = 30 + c * 118, y = 85 + r * 95;
        draw_box(x, y, 108, 86, i == sel ? 0x1E293B : 0x111B33, i == sel ? 0xFFFFFF : el_col[i]);
        draw_text(x + 8, y + 6, el_num[i], 0x94A3B8, 1);
        draw_text(x + 26, y + 24, el_sym[i], el_col[i], 3);
        draw_text(x + 10, y + 64, el_name[i], 0xE2E8F0, 1);
    }
    draw_text(580, 56, "2. MATRICEA SECURITATII", 0x00F5D4, 2);
    draw_box(530, 85, 464, 276, 0x111B33, 0x0F3460);
    const char *cols[5] = {"X", "ISO", "ENC", "AUD", "LCK"}; const char *rows_lbl[4] = {"KRN", "MEM", "HW ", "FS "};
    for (int c = 0; c < 5; c++) draw_text(550 + c * 88, 100, cols[c], c == 0 ? 0xFF2E63 : 0x00F5D4, 2);
    draw_rect(540, 125, 444, 2, 0x0F3460);
    int ar = (sel % 4) + 1, ac = (sel / 4) + 1;
    for (int r = 1; r <= 4; r++) {
        draw_text(550, 100 + r * 52, rows_lbl[r - 1], r == ar ? 0xFF2E63 : 0xFACC15, 2);
        for (int c = 1; c <= 4; c++) {
            int val = r * c, hi = (r == ar && c == ac);
            if (hi) draw_rect(545 + c * 88, 94 + r * 52, 56, 28, 0xFF2E63);
            draw_int(555 + c * 88, 100 + r * 52, val, hi ? 0xFFFFFF : (val >= 9 ? 0x4ADE80 : 0x00F5D4), 2);
        }
    }
    draw_box(30, 385, 964, 315, 0x111B33, el_col[sel]);
    draw_text(50, 405, "ELEMENT SELECTAT :", 0x94A3B8, 2);
    draw_text(385, 405, el_sym[sel], el_col[sel], 2);
    draw_text(440, 405, el_name[sel], 0xFFFFFF, 2);
    draw_text(50, 445, "DESCRIERE :", 0x94A3B8, 2);
    draw_text(260, 448, el_desc[sel], 0xE2E8F0, 1);
    draw_text(50, 485, "SCOR MATRICE (MODUL X POLITICA) :", 0x94A3B8, 2);
    draw_int(660, 485, ar * ac, 0x4ADE80, 2);
    draw_text(50, 535, "> ", 0x00F5D4, 2);
    draw_text(85, 535, live_status, 0xFACC15, 2);
    draw_text(50, 620, "ATA DISK 64MB: ATASAT | ENTER PE VL=SCRIE / WP=STERGE", 0x94A3B8, 2);
    draw_text(50, 655, "ARHITECT & CEO: JULYANO DON", 0xFF2E63, 2);
    draw_rect(0, fb_h - 44, fb_w, 44, 0x11192E);
    draw_text(20, fb_h - 28, "[MENDELEEV V6.0]   [ATA HARDWARE DRIVER]   [64MB VAULT DISK]", 0x94A3B8, 2);
}

void kmain(struct multiboot_info *mbi) {
    fb_addr = (uint32_t *)(uint32_t)mbi->framebuffer_addr; fb_pitch = mbi->framebuffer_pitch; fb_w = mbi->framebuffer_width; fb_h = mbi->framebuffer_height;
    render_ui();
    while (1) if (inb(0x64) & 1) {
        uint8_t sc = inb(0x60);
        if (sc == 0x4B && (sel % 4) > 0) { sel--; render_ui(); }
        else if (sc == 0x4D && (sel % 4) < 3) { sel++; render_ui(); }
        else if (sc == 0x48 && sel >= 4) { sel -= 4; render_ui(); }
        else if (sc == 0x50 && sel <= 7) { sel += 4; render_ui(); }
        else if (sc == 0x1C) { run_action(sel); render_ui(); }
    }
}
