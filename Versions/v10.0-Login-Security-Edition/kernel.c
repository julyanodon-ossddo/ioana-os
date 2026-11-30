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
uint8_t rtc_h = 0, rtc_m = 0, rtc_s = 0;

char cmd_buf[48];
int cmd_len = 0;
char term_out[64] = "CMD: NOTE <NUME> <TEXT> | CAT <NUME> | LS | KEYGEN";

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

// --- CMOS REAL-TIME CLOCK (CEAS HARDWARE PLACA DE BAZA) ---
uint8_t cmos_read(uint8_t reg) { outb(0x70, reg); return inb(0x71); }
uint8_t bcd2bin(uint8_t v) { return (v & 0x0F) + ((v / 16) * 10); }
void rtc_update() {
    while (cmos_read(0x0A) & 0x80);
    uint8_t s = cmos_read(0x00), m = cmos_read(0x02), h = cmos_read(0x04);
    uint8_t regB = cmos_read(0x0B);
    if (!(regB & 0x04)) { s = bcd2bin(s); m = bcd2bin(m); h = bcd2bin(h & 0x7F); }
    rtc_s = s; rtc_m = m; rtc_h = h;
}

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

void mouse_wait(uint8_t type) { uint32_t t = 100000; if (!type) { while (t--) if (inb(0x64) & 1) return; } else { while (t--) if (!(inb(0x64) & 2)) return; } }
void mouse_write(uint8_t val) { mouse_wait(1); outb(0x64, 0xD4); mouse_wait(1); outb(0x60, val); }
void mouse_init() {
    mouse_wait(1); outb(0x64, 0xA8); mouse_wait(1); outb(0x64, 0x20); mouse_wait(0); uint8_t st = (inb(0x60) | 2);
    mouse_wait(1); outb(0x64, 0x60); mouse_wait(1); outb(0x60, st); mouse_write(0xF6); mouse_write(0xF4);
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
void draw_2d(uint32_t x, uint32_t y, uint8_t n, uint32_t col, int sc) {
    draw_char(x, y, (n / 10) + '0', col, sc); draw_char(x + 9 * sc, y, (n % 10) + '0', col, sc);
}
void draw_cursor(int x, int y) {
    for (int i = 0; i < 14; i++) draw_rect(x, y + i, 14 - i, 1, 0x00F5D4);
    for (int i = 1; i < 11; i++) draw_rect(x + 1, y + i, 11 - i, 1, 0xFFFFFF);
}

int strcmp(const char *a, const char *b) { while (*a && *a == *b) { a++; b++; } return *(uint8_t*)a - *(uint8_t*)b; }
int strncmp(const char *a, const char *b, int n) { while (n && *a && *a == *b) { a++; b++; n--; } return n ? *(uint8_t*)a - *(uint8_t*)b : 0; }
void set_str(char *dst, const char *src) { int k = 0; while (src[k] && k < 62) { dst[k] = src[k]; k++; } dst[k] = 0; }

void ioanafs_write_named(const char *fname, const char *content) {
    ata_read_sector(1, (uint8_t*)fs_table);
    int slot = -1;
    for (int i = 0; i < 8; i++) {
        if (fs_table[i].magic == 0x494F414E && !strcmp(fs_table[i].name, fname)) { slot = i; break; }
        if (fs_table[i].magic != 0x494F414E && slot == -1) slot = i;
    }
    if (slot == -1) { set_str(term_out, "EROARE: DISC IOANAFS PLIN (MAX 8 FISIERE)"); return; }
    fs_table[slot].magic = 0x494F414E; fs_table[slot].sector_lba = 2 + slot;
    int k = 0; while (fname[k] && k < 11) { fs_table[slot].name[k] = fname[k]; k++; } fs_table[slot].name[k] = 0;
    k = 0; while (content[k] && k < 39) { fs_table[slot].summary[k] = content[k]; k++; } fs_table[slot].summary[k] = 0;
    fs_table[slot].size = k; ata_write_sector(1, (uint8_t*)fs_table);
    uint8_t sec[512]; for (int i = 0; i < 512; i++) sec[i] = 0;
    k = 0; while (content[k] && k < 500) { sec[k] = content[k]; k++; }
    ata_write_sector(2 + slot, sec);
}

void cmd_note(const char *args) {
    char nm[12]; int i = 0, j = 0; while (args[i] == ' ') i++;
    while (args[i] && args[i] != ' ' && j < 11) nm[j++] = args[i++]; nm[j] = 0;
    while (args[i] == ' ') i++;
    if (!j || !args[i]) { set_str(term_out, "UTILIZARE: NOTE <NUME> <TEXT>"); return; }
    ioanafs_write_named(nm, args + i);
    set_str(term_out, "SALVAT PERMANENT PE DISC IOANAFS!");
}

void cmd_cat(const char *args) {
    while (*args == ' ') args++;
    ata_read_sector(1, (uint8_t*)fs_table);
    for (int i = 0; i < 8; i++) if (fs_table[i].magic == 0x494F414E && !strcmp(fs_table[i].name, args)) {
        uint8_t sec[512]; ata_read_sector(fs_table[i].sector_lba, sec);
        set_str(term_out, (const char*)sec); return;
    }
    set_str(term_out, "FISIER INEXISTENT PE DISC.");
}

const char *el_num[12]  = {"01 [R0]","02 [R0]","03 [R0]","04 [R0]","05 [R0]","06 [R0]","07 [R0]","08 [R0]","09 [R3]","10 [R0]","11 [R0]","12 [R0]"};
const char *el_sym[12]  = {"KR","PG","EN","PC","GD","VM","HS","AG","RG","WP","VL","FB"};
const char *el_name[12] = {"KERNEL","PAGING","ENTROPY","PCI-BUS","GDT-TSS","VIRT-MEM","ANTI-RK","AIR-GAP","RING-3","FS-WIPE","IOANAFS","HD-GRAPH"};
const uint32_t el_col[12] = {0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0xFF2E63,0x4ADE80,0xC084FC,0xFACC15};
const char sc_map[60] = {
    0,27,49,50,51,52,53,54,55,56,57,48,45,61,8,9,
    81,87,69,82,84,89,85,73,79,80,91,93,10,0,
    65,83,68,70,71,72,74,75,76,59,39,96,0,92,
    90,88,67,86,66,78,77,44,46,47,0,42,0,32
};

void exec_cmd(const char *c) {
    if (!strcmp(c, "help")) set_str(term_out, "NOTE <N> <T> | CAT <N> | LS | KEYGEN | AUDIT | WIPE");
    else if (!strcmp(c, "lock")) { login_screen(); render_ui(); }
    else if (!strcmp(c, "ceo")) set_str(term_out, "CEO & FONDATOR IOANA OS: JULYANO DON");
    else if (!strncmp(c, "note ", 5)) cmd_note(c + 5);
    else if (!strncmp(c, "cat ", 4)) cmd_cat(c + 4);
    else if (!strcmp(c, "keygen")) {
        const char cs[37] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"; uint64_t s = rdtsc();
        char ks[32] = "KEY: "; int k = 5;
        for (int i = 0; i < 16; i++) { s = s * 6364136223846793005ULL + 1; ks[k++] = cs[(s >> 32) % 36]; } ks[k] = 0;
        ioanafs_write_named("KEY.DAT", ks); set_str(term_out, ks);
    } else if (!strcmp(c, "audit")) {
        int net = 0;
        for (uint8_t s = 0; s < 32; s++) {
            outl(0xCF8, (s << 11) | 0x80000000);
            if ((inl(0xCFC) & 0xFFFF) != 0xFFFF) { outl(0xCF8, (s << 11) | 0x08 | 0x80000000); if (((inl(0xCFC) >> 24) & 0xFF) == 2) net++; }
        }
        const char *rep = net ? "PCI: RETEA DETECTATA [MONITOR]" : "PCI: 100% AIR-GAPPED [0 RETEA]";
        ioanafs_write_named("AUDIT.LOG", rep); set_str(term_out, rep);
    } else if (!strcmp(c, "ls")) {
        ata_read_sector(1, (uint8_t*)fs_table);
        char list[64] = "DISC: "; int p = 6;
        for (int i = 0; i < 8; i++) if (fs_table[i].magic == 0x494F414E) {
            int j = 0; while (fs_table[i].name[j] && p < 60) list[p++] = fs_table[i].name[j++];
            if (p < 60) list[p++] = ' ';
        }
        list[p] = 0; set_str(term_out, p > 6 ? list : "DISC: (GOL)");
    } else if (!strcmp(c, "wipe")) {
        for (int i = 0; i < 512; i++) ((uint8_t*)fs_table)[i] = 0;
        ata_write_sector(1, (uint8_t*)fs_table); set_str(term_out, "WIPE COMPLET: DISC IOANAFS STERS!");
    } else if (c[0]) set_str(term_out, "NECUNOSCUT (SCRIE HELP)");
}

void render_ui() {
    rtc_update();
    draw_rect(0, 0, fb_w, fb_h, 0x090D16); draw_rect(0, 0, fb_w, 40, 0x11192E); draw_rect(0, 40, fb_w, 2, 0x00F5D4);
    draw_text(16, 12, "IOANA OS V10.0 [AUTH + EDITOR]", 0x00F5D4, 2);

    // Ceas Hardware CMOS RTC in bara de sus
    draw_2d(540, 12, rtc_h, 0x4ADE80, 2); draw_char(576, 12, ':', 0x4ADE80, 2);
    draw_2d(594, 12, rtc_m, 0x4ADE80, 2); draw_char(630, 12, ':', 0x4ADE80, 2);
    draw_2d(648, 12, rtc_s, 0x4ADE80, 2);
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

    draw_box(30, 385, 964, 315, 0x0D1322, 0x00F5D4);
    draw_rect(30, 385, 964, 32, 0x0F3460);
    draw_text(45, 393, "IOANA SECURE EDITOR & HYBRID SHELL (CMOS RTC + IOANAFS)", 0xFFFFFF, 2);

    draw_text(50, 440, "EXEMPLU: NOTE PLAN MESAJ SECRET  |  CAT PLAN  |  LS", 0x94A3B8, 2);
    draw_text(50, 495, "OUTPUT > ", 0x4ADE80, 2);
    draw_text(210, 495, term_out, 0xFACC15, 2);

    draw_text(50, 555, "SEC@IOANA# ", 0x00F5D4, 2);
    draw_text(250, 555, cmd_buf, 0xFFFFFF, 2);
    draw_text(250 + cmd_len * 18, 555, "_", 0xFF2E63, 2);

    draw_text(50, 635, "ARHITECT & CEO: JULYANO DON", 0xFF2E63, 2);
    draw_rect(0, fb_h - 44, fb_w, 44, 0x11192E);
    draw_text(20, fb_h - 28, "[IOANA OS V10.0]   [CMOS RTC]   [SECURE NOTE EDITOR]   [IOANAFS]", 0x94A3B8, 2);
    draw_cursor(mouse_x, mouse_y);
}


void login_screen() {
    char pass[24];
    int plen = 0, fails = 0;
    while (1) {
        draw_rect(0, 0, fb_w, fb_h, 0x070A12);
        draw_rect(0, 0, fb_w, 40, 0x11192E);
        draw_rect(0, 40, fb_w, 2, 0xFF2E63);
        draw_text(16, 12, "IOANA OS V10.0 [ZERO-TRUST AUTHENTICATION]", 0xFF2E63, 2);
        draw_text(fb_w - 300, 12, "CEO: JULYANO DON", 0x00F5D4, 2);

        draw_box(230, 190, 564, 340, 0x111B33, 0xFF2E63);
        draw_rect(230, 190, 564, 36, 0x2A1228);
        draw_text(295, 200, "SISTEM PROTEJAT - AUTENTIFICARE", 0xFFFFFF, 2);

        draw_text(260, 260, "ARHITECT & CEO : JULYANO DON", 0x00F5D4, 2);
        draw_text(260, 300, "STARE NUCLEU   : BLOCAT [RING-0]", 0xFACC15, 2);

        draw_text(260, 360, "PAROLA ACCES   : ", 0xE2E8F0, 2);
        draw_box(550, 352, 210, 32, 0x090D16, 0x00F5D4);
        for (int i = 0; i < plen; i++) draw_char(562 + i * 18, 360, '*', 0x4ADE80, 2);
        draw_char(562 + plen * 18, 360, '_', 0xFF2E63, 2);

        if (fails > 0) {
            draw_text(260, 420, "ACCES RESPINS! INCERCARI ESUATE: ", 0xFF2E63, 2);
            draw_int(845, 420, fails, 0xFF2E63, 2);
        } else {
            draw_text(260, 420, "INTRODU PAROLA SI APASA ENTER", 0x94A3B8, 2);
        }

        while (1) {
            if (inb(0x64) & 1) {
                uint8_t st = inb(0x64);
                uint8_t sc = inb(0x60);
                if (st & 0x20) continue;
                if (sc == 0x1C) {
                    pass[plen] = 0;
                    if (!strcmp(pass, "A") || !strcmp(pass, "a")) return;
                    fails++; plen = 0; break;
                } else if (sc == 0x0E && plen > 0) {
                    plen--; break;
                } else if (sc < 60 && sc_map[sc] >= 32 && plen < 10) {
                    pass[plen++] = sc_map[sc]; break;
                }
            }
        }
    }
}

void kmain(struct multiboot_info *mbi) {
    fb_addr = (uint32_t *)(uint32_t)mbi->framebuffer_addr; fb_pitch = mbi->framebuffer_pitch; fb_w = mbi->framebuffer_width; fb_h = mbi->framebuffer_height;
    login_screen();
    ata_read_sector(1, (uint8_t*)fs_table); mouse_init(); render_ui();
    uint8_t last_s = 255;

    while (1) {
        rtc_update();
        if (rtc_s != last_s) {
            last_s = rtc_s;
            draw_rect(535, 8, 160, 26, 0x11192E);
            draw_2d(540, 12, rtc_h, 0x4ADE80, 2); draw_char(576, 12, 58, 0x4ADE80, 2);
            draw_2d(594, 12, rtc_m, 0x4ADE80, 2); draw_char(630, 12, 58, 0x4ADE80, 2);
            draw_2d(648, 12, rtc_s, 0x4ADE80, 2);
        } // Actualizeaza ceasul RTC live
        uint8_t st = inb(0x64);
        if (st & 1) {
            uint8_t data = inb(0x60);
            if (st & 0x20) {
                mouse_byte[mouse_cycle++] = data;
                if (mouse_cycle == 3) {
                    mouse_cycle = 0; mouse_x += mouse_byte[1]; mouse_y -= mouse_byte[2];
                    if (mouse_x < 0) mouse_x = 0; if (mouse_x >= (int)fb_w - 14) mouse_x = fb_w - 15;
                    if (mouse_y < 0) mouse_y = 0; if (mouse_y >= (int)fb_h - 14) mouse_y = fb_h - 15;
                    if (mouse_byte[0] & 1) for (int i = 0; i < 12; i++) {
                        uint32_t x = 30 + (i % 4) * 118, y = 85 + (i / 4) * 95;
                        if (mouse_x >= (int)x && mouse_x <= (int)(x + 108) && mouse_y >= (int)y && mouse_y <= (int)(y + 86)) { sel = i; break; }
                    }
                    render_ui();
                }
            } else {
                if (data == 0x4B && (sel % 4) > 0) { sel--; render_ui(); }
                else if (data == 0x4D && (sel % 4) < 3) { sel++; render_ui(); }
                else if (data == 0x48 && sel >= 4) { sel -= 4; render_ui(); }
                else if (data == 0x50 && sel <= 7) { sel += 4; render_ui(); }
                else if (data == 0x1C) { exec_cmd(cmd_buf); cmd_len = 0; cmd_buf[0] = 0; render_ui(); }
                else if (data == 0x0E && cmd_len > 0) { cmd_buf[--cmd_len] = 0; render_ui(); }
                else if (data < 60 && sc_map[data] >= 32 && cmd_len < 36) {
                    cmd_buf[cmd_len++] = sc_map[data]; cmd_buf[cmd_len] = 0; render_ui();
                }
            }
        }
    }
}
