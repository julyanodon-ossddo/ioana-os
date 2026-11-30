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
    {0,0,0,0,0,0,255,0},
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
int mouse_x = 512, mouse_y = 384;
uint8_t mouse_cycle = 0;
int8_t mouse_byte[3];

char cmd_buf[48];
int cmd_len = 0;
char term_out[64] = "COMENZI: HELP | LS | KEYGEN | AUDIT | WIPE | CEO";

struct ioanafs_entry {
    uint32_t magic;
    char name[12];
    uint32_t sector_lba;
    uint32_t size;
    char summary[40];
} __attribute__((packed));
struct ioanafs_entry fs_table[8];

static inline uint8_t inb(uint16_t p) { uint8_t r; __asm__ volatile ("inb %1, %0" : "=a"(r) : "Nd"(p)); return r; }
static inline void outb(uint16_t p, uint8_t v) { __asm__ volatile ("outb %0, %1" : : "a"(v), "Nd"(p)); }
static inline uint16_t inw(uint16_t p) { uint16_t r; __asm__ volatile ("inw %1, %0" : "=a"(r) : "Nd"(p)); return r; }
static inline void outw(uint16_t p, uint16_t v) { __asm__ volatile ("outw %0, %1" : : "a"(v), "Nd"(p)); }
static inline uint32_t inl(uint16_t p) { uint32_t r; __asm__ volatile ("inl %1, %0" : "=a"(r) : "Nd"(p)); return r; }
static inline void outl(uint16_t p, uint32_t v) { __asm__ volatile ("outl %0, %1" : : "a"(v), "Nd"(p)); }
uint64_t rdtsc() { uint32_t lo, hi; __asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi)); return ((uint64_t)hi << 32) | lo; }

void ata_wait_bsy() { while (inb(0x1F7) & 0x80); }
void ata_wait_drq() { while (!(inb(0x1F7) & 0x08)); }

void ata_write_sector(uint32_t lba, const uint8_t *buf) {
    ata_wait_bsy(); outb(0x1F6, 0xE0 | ((lba >> 24) & 0x0F));
    outb(0x1F2, 1); outb(0x1F3, lba); outb(0x1F4, lba >> 8); outb(0x1F5, lba >> 16);
    outb(0x1F7, 0x30); ata_wait_bsy(); ata_wait_drq();
    for (int i = 0; i < 256; i++) outw(0x1F0, buf[i*2] | (buf[i*2+1] << 8));
    outb(0x1F7, 0xE7); ata_wait_bsy();
}

void ata_read_sector(uint32_t lba, uint8_t *buf) {
    ata_wait_bsy(); outb(0x1F6, 0xE0 | ((lba >> 24) & 0x0F));
    outb(0x1F2, 1); outb(0x1F3, lba); outb(0x1F4, lba >> 8); outb(0x1F5, lba >> 16);
    outb(0x1F7, 0x20); ata_wait_bsy(); ata_wait_drq();
    for (int i = 0; i < 256; i++) { uint16_t w = inw(0x1F0); buf[i*2] = w & 0xFF; buf[i*2+1] = w >> 8; }
}

void ioanafs_save(int slot, const char *fname, const char *content) {
    fs_table[slot].magic = 0x494F414E; fs_table[slot].sector_lba = 2 + slot;
    int k = 0; while (fname[k] && k < 11) { fs_table[slot].name[k] = fname[k]; k++; } fs_table[slot].name[k] = 0;
    k = 0; while (content[k] && k < 39) { fs_table[slot].summary[k] = content[k]; k++; } fs_table[slot].summary[k] = 0;
    fs_table[slot].size = k; ata_write_sector(1, (uint8_t*)fs_table);
}

// --- DRIVER MOUSE PS/2 ---
void mouse_wait(uint8_t type) {
    uint32_t t = 100000;
    if (type == 0) { while (t--) if (inb(0x64) & 1) return; }
    else { while (t--) if (!(inb(0x64) & 2)) return; }
}
void mouse_write(uint8_t val) { mouse_wait(1); outb(0x64, 0xD4); mouse_wait(1); outb(0x60, val); }
uint8_t mouse_read() { mouse_wait(0); return inb(0x60); }
void mouse_init() {
    mouse_wait(1); outb(0x64, 0xA8);
    mouse_wait(1); outb(0x64, 0x20); mouse_wait(0); uint8_t st = (inb(0x60) | 2);
    mouse_wait(1); outb(0x64, 0x60); mouse_wait(1); outb(0x60, st);
    mouse_write(0xF6);
    mouse_write(0xF4);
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
void draw_cursor(int x, int y) {
    for (int i = 0; i < 14; i++) draw_rect(x, y + i, 14 - i, 1, 0x00F5D4);
    for (int i = 1; i < 11; i++) draw_rect(x + 1, y + i, 11 - i, 1, 0xFFFFFF);
}

int strcmp(const char *a, const char *b) { while (*a && *a == *b) { a++; b++; } return *(uint8_t*)a - *(uint8_t*)b; }
void set_str(char *dst, const char *src) { int k = 0; while (src[k] && k < 62) { dst[k] = src[k]; k++; } dst[k] = 0; }

const char *el_num[12]  = {"01 [R0]","02 [R0]","03 [R0]","04 [R0]","05 [R0]","06 [R0]","07 [R0]","08 [R0]","09 [R3]","10 [R0]","11 [R0]","12 [R0]"};
const char *el_sym[12]  = {"KR","PG","EN","PC","GD","VM","HS","AG","RG","WP","VL","FB"};
const char *el_name[12] = {"KERNEL","PAGING","ENTROPY","PCI-BUS","GDT-TSS","VIRT-MEM","ANTI-RK","AIR-GAP","RING-3","FS-WIPE","IOANAFS","HD-GRAPH"};
const uint32_t el_col[12] = {0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0xFF2E63,0x4ADE80,0xC084FC,0xFACC15};

void exec_cmd(const char *c) {
    if (!strcmp(c, "help")) set_str(term_out, "CMD: LS | KEYGEN | AUDIT | WIPE | CEO | CLEAR");
    else if (!strcmp(c, "ceo")) set_str(term_out, "CEO & FONDATOR IOANA OS: JULYANO DON");
    else if (!strcmp(c, "clear")) set_str(term_out, "TERMINAL CURATAT.");
    else if (!strcmp(c, "keygen")) {
        const char cs[37] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"; uint64_t s = rdtsc();
        char ks[32] = "KEY: "; int k = 5;
        for (int i = 0; i < 16; i++) { s = s * 6364136223846793005ULL + 1; ks[k++] = cs[(s >> 32) % 36]; } ks[k] = 0;
        ioanafs_save(0, "KEY.DAT", ks); set_str(term_out, ks);
    } else if (!strcmp(c, "audit")) {
        int net = 0;
        for (uint8_t s = 0; s < 32; s++) {
            outl(0xCF8, (s << 11) | 0x80000000);
            if ((inl(0xCFC) & 0xFFFF) != 0xFFFF) { outl(0xCF8, (s << 11) | 0x08 | 0x80000000); if (((inl(0xCFC) >> 24) & 0xFF) == 2) net++; }
        }
        const char *rep = net ? "PCI: RETEA DETECTATA [MONITOR]" : "PCI: 100% AIR-GAPPED [0 RETEA]";
        ioanafs_save(1, "AUDIT.LOG", rep); set_str(term_out, rep);
    } else if (!strcmp(c, "ls")) {
        ata_read_sector(1, (uint8_t*)fs_table);
        char list[64] = "IOANAFS: "; int p = 9;
        for (int i = 0; i < 8; i++) if (fs_table[i].magic == 0x494F414E) {
            int j = 0; while (fs_table[i].name[j] && p < 60) list[p++] = fs_table[i].name[j++];
            if (p < 60) list[p++] = ' ';
        }
        list[p] = 0; set_str(term_out, p > 9 ? list : "IOANAFS: (NICIUN FISIER)");
    } else if (!strcmp(c, "wipe")) {
        for (int i = 0; i < 512; i++) ((uint8_t*)fs_table)[i] = 0;
        ata_write_sector(1, (uint8_t*)fs_table); set_str(term_out, "WIPE COMPLET: DISC IOANAFS STERS!");
    } else if (c[0]) set_str(term_out, "COMANDA NECUNOSCUTA (SCRIE HELP)");
}

const char sc_map[60] = {
    0,27,'1','2','3','4','5','6','7','8','9','0','-','=','','	',
    'Q','W','E','R','T','Y','U','I','O','P','[',']','
',0,
    'A','S','D','F','G','H','J','K','L',';',''','`',0,'\',
    'Z','X','C','V','B','N','M',',','.','/',0,'*',0,' '
};

void render_ui() {
    draw_rect(0, 0, fb_w, fb_h, 0x090D16); draw_rect(0, 0, fb_w, 40, 0x11192E); draw_rect(0, 40, fb_w, 2, 0x00F5D4);
    draw_text(16, 12, "IOANA OS V8.0 [HYBRID MOUSE + SHELL]", 0x00F5D4, 2);
    draw_text(fb_w - 300, 12, "CEO: JULYANO DON", 0xFF2E63, 2);

    draw_text(30, 56, "1. TABELUL PERIODIC (CLICK SAU SAGETI)", 0xFACC15, 2);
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

    // Fereastra Hybrid Terminal
    draw_box(30, 385, 964, 315, 0x0D1322, 0x00F5D4);
    draw_rect(30, 385, 964, 32, 0x0F3460);
    draw_text(45, 393, "IOANA HYBRID SECURITY TERMINAL (TASTEAZA COMENZI + ENTER)", 0xFFFFFF, 2);

    draw_text(50, 440, "MODUL ACTIV : ", 0x94A3B8, 2);
    draw_text(300, 440, el_name[sel], el_col[sel], 2);
    draw_text(520, 440, "SCOR MATRICE : ", 0x94A3B8, 2);
    draw_int(790, 440, ar * ac, 0x4ADE80, 2);

    draw_text(50, 490, "OUTPUT > ", 0x4ADE80, 2);
    draw_text(210, 490, term_out, 0xFACC15, 2);

    draw_text(50, 550, "SEC@IOANA# ", 0x00F5D4, 2);
    draw_text(250, 550, cmd_buf, 0xFFFFFF, 2);
    draw_text(250 + cmd_len * 18, 550, "_", 0xFF2E63, 2);

    draw_text(50, 635, "MOUSE PS/2: ACTIV | ARHITECT & CEO: JULYANO DON", 0xFF2E63, 2);
    draw_rect(0, fb_h - 44, fb_w, 44, 0x11192E);
    draw_text(20, fb_h - 28, "[IOANA OS V8.0]   [PS/2 MOUSE]   [HYBRID SHELL]   [IOANAFS]", 0x94A3B8, 2);
    draw_cursor(mouse_x, mouse_y);
}

void handle_mouse_click() {
    for (int i = 0; i < 12; i++) {
        int r = i / 4, c = i % 4; uint32_t x = 30 + c * 118, y = 85 + r * 95;
        if (mouse_x >= (int)x && mouse_x <= (int)(x + 108) && mouse_y >= (int)y && mouse_y <= (int)(y + 86)) {
            sel = i;
            if (i == 2) exec_cmd("keygen");
            else if (i == 3 || i == 7) exec_cmd("audit");
            else if (i == 9) exec_cmd("wipe");
            else if (i == 10) exec_cmd("ls");
            break;
        }
    }
}

void kmain(struct multiboot_info *mbi) {
    fb_addr = (uint32_t *)(uint32_t)mbi->framebuffer_addr; fb_pitch = mbi->framebuffer_pitch; fb_w = mbi->framebuffer_width; fb_h = mbi->framebuffer_height;
    ata_read_sector(1, (uint8_t*)fs_table);
    mouse_init();
    render_ui();

    while (1) {
        uint8_t st = inb(0x64);
        if (st & 1) {
            uint8_t data = inb(0x60);
            if (st & 0x20) { // Pachet Mouse PS/2
                mouse_byte[mouse_cycle++] = data;
                if (mouse_cycle == 3) {
                    mouse_cycle = 0;
                    mouse_x += mouse_byte[1];
                    mouse_y -= mouse_byte[2];
                    if (mouse_x < 0) mouse_x = 0; if (mouse_x >= (int)fb_w - 14) mouse_x = fb_w - 15;
                    if (mouse_y < 0) mouse_y = 0; if (mouse_y >= (int)fb_h - 14) mouse_y = fb_h - 15;
                    if (mouse_byte[0] & 1) handle_mouse_click();
                    render_ui();
                }
            } else { // Tastatura PS/2
                if (data == 0x4B && (sel % 4) > 0) { sel--; render_ui(); }
                else if (data == 0x4D && (sel % 4) < 3) { sel++; render_ui(); }
                else if (data == 0x48 && sel >= 4) { sel -= 4; render_ui(); }
                else if (data == 0x50 && sel <= 7) { sel += 4; render_ui(); }
                else if (data == 0x1C) { exec_cmd(cmd_buf); cmd_len = 0; cmd_buf[0] = 0; render_ui(); }
                else if (data == 0x0E && cmd_len > 0) { cmd_buf[--cmd_len] = 0; render_ui(); }
                else if (data < 60 && sc_map[data] >= 32 && cmd_len < 30) {
                    cmd_buf[cmd_len++] = sc_map[data]; cmd_buf[cmd_len] = 0; render_ui();
                }
            }
        }
    }
}
