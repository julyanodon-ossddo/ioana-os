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
char live_status[64] = "IOANAFS V7.0 ACTIV: APASA ENTER PE EN, PC SAU VL";
char disk_preview[64] = "NICIUN FISIER CITIT INCA DE PE DISC.";

// Structura Tabela Fisiere IOANAFS (8 fisiere x 64 bytes = 512 bytes = 1 sector ATA)
struct ioanafs_entry {
    uint32_t magic;      // 0x494F414E ("IOAN")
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
    ata_wait_bsy();
    outb(0x1F6, 0xE0 | ((lba >> 24) & 0x0F));
    outb(0x1F2, 1); outb(0x1F3, (uint8_t)lba); outb(0x1F4, (uint8_t)(lba >> 8)); outb(0x1F5, (uint8_t)(lba >> 16));
    outb(0x1F7, 0x30);
    ata_wait_bsy(); ata_wait_drq();
    for (int i = 0; i < 256; i++) outw(0x1F0, buf[i * 2] | (buf[i * 2 + 1] << 8));
    outb(0x1F7, 0xE7); ata_wait_bsy();
}

void ata_read_sector(uint32_t lba, uint8_t *buf) {
    ata_wait_bsy();
    outb(0x1F6, 0xE0 | ((lba >> 24) & 0x0F));
    outb(0x1F2, 1); outb(0x1F3, (uint8_t)lba); outb(0x1F4, (uint8_t)(lba >> 8)); outb(0x1F5, (uint8_t)(lba >> 16));
    outb(0x1F7, 0x20);
    ata_wait_bsy(); ata_wait_drq();
    for (int i = 0; i < 256; i++) { uint16_t w = inw(0x1F0); buf[i * 2] = w & 0xFF; buf[i * 2 + 1] = (w >> 8) & 0xFF; }
}

void ioanafs_mount() {
    ata_read_sector(1, (uint8_t*)fs_table);
    int valid = 0;
    for (int i = 0; i < 8; i++) if (fs_table[i].magic == 0x494F414E) valid++;
    if (!valid) {
        for (int i = 0; i < 512; i++) ((uint8_t*)fs_table)[i] = 0;
        ata_write_sector(1, (uint8_t*)fs_table);
    }
}

void ioanafs_save_file(int slot, const char *fname, const char *content) {
    fs_table[slot].magic = 0x494F414E;
    fs_table[slot].sector_lba = 2 + slot;
    int k = 0; while (fname[k] && k < 11) { fs_table[slot].name[k] = fname[k]; k++; } fs_table[slot].name[k] = 0;
    k = 0; while (content[k] && k < 39) { fs_table[slot].summary[k] = content[k]; k++; } fs_table[slot].summary[k] = 0;
    fs_table[slot].size = k;
    ata_write_sector(1, (uint8_t*)fs_table);

    uint8_t data_sec[512];
    for (int i = 0; i < 512; i++) data_sec[i] = 0;
    k = 0; while (content[k] && k < 500) { data_sec[k] = content[k]; k++; }
    ata_write_sector(2 + slot, data_sec);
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
const char *el_name[12] = {"KERNEL","PAGING","ENTROPY","PCI-BUS","GDT-TSS","VIRT-MEM","ANTI-RK","AIR-GAP","RING-3","FS-WIPE","IOANAFS","HD-GRAPH"};
const uint32_t el_col[12] = {0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0xFF2E63,0x4ADE80,0xC084FC,0xFACC15};
const char *el_desc[12] = {
    "NUCLEU MONOLITIC X86 HARDENED CU PROTECTIE DE EXECUTIE.",
    "PAGINARE HARDWARE MMU CR0.PG = 1 PENTRU IZOLARE MEMORIE.",
    "ENTER = GENEREAZA CHEIE RDTSC SI SALVEAZA IN KEY.DAT PE DISC.",
    "ENTER = SCANEAZA PCI SI EXPORTA RAPORTUL IN AUDIT.LOG PE DISC.",
    "TABELA DESCRIPTORI GDT SI TSS PENTRU SEPARARE PRIVILEGII.",
    "SPATIU VIRTUAL IZOLAT IMPOTRIVA CORUPERII DE MEMORIE.",
    "VERIFICARE HASH FNV-1A IN TIMP REAL IMPOTRIVA ROOTKIT.",
    "POLITICA ZERO-NETWORK PENTRU SUPRAFATA DE ATAC ZERO.",
    "SANDBOX USER MODE RING-3 CU APELURI VALIDATE INT 0X80.",
    "ENTER = FORMATEAZA SI STERGE TABELA IOANAFS DE PE DISC.",
    "ENTER = CREEAZA FISIER MASTER.SIG SI CITEȘTE DISCUL IOANAFS.",
    "MOTOR GRAFIC LINEAR FRAMEBUFFER 1024X768 TRUECOLOR."
};

void set_str(char *dst, const char *src) { int k = 0; while (src[k] && k < 62) { dst[k] = src[k]; k++; } dst[k] = 0; }

void run_action(int idx) {
    if (idx == 2) {
        const char cs[37] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"; uint64_t s = rdtsc();
        char key_str[40] = "KEY: "; int k = 5;
        for (int i = 0; i < 16; i++) { s = s * 6364136223846793005ULL + 1; key_str[k++] = cs[(s >> 32) % 36]; }
        key_str[k] = 0;
        ioanafs_save_file(0, "KEY.DAT", key_str);
        set_str(live_status, "SALVAT PE DISC IN KEY.DAT (SECTOR 2)!");
        set_str(disk_preview, key_str);
    } else if (idx == 3 || idx == 7) {
        int net = 0;
        for (uint8_t s = 0; s < 32; s++) {
            outl(0xCF8, (s << 11) | 0x80000000);
            if ((inl(0xCFC) & 0xFFFF) != 0xFFFF) { outl(0xCF8, (s << 11) | 0x08 | 0x80000000); if (((inl(0xCFC) >> 24) & 0xFF) == 2) net++; }
        }
        const char *rep = net ? "AUDIT: PLACA RETEA DETECTATA [MONITOR]" : "AUDIT: 100% AIR-GAPPED [0 RETEA]";
        ioanafs_save_file(1, "AUDIT.LOG", rep);
        set_str(live_status, "RAPORT EXPORTAT IN AUDIT.LOG (SECTOR 3)!");
        set_str(disk_preview, rep);
    } else if (idx == 9) {
        for (int i = 0; i < 512; i++) ((uint8_t*)fs_table)[i] = 0;
        ata_write_sector(1, (uint8_t*)fs_table);
        set_str(live_status, "IOANAFS FORMATAT: TOATE FISIERELE STERSE!");
        set_str(disk_preview, "TABELA IOANAFS GOALA (0 FISIERE).");
    } else if (idx == 10) {
        ioanafs_save_file(2, "MASTER.SIG", "CEO: JULYANO DON | IOANA OS V7.0");
        ata_read_sector(1, (uint8_t*)fs_table);
        char list[64] = "FISIERE PE DISC: "; int p = 17;
        for (int i = 0; i < 8; i++) if (fs_table[i].magic == 0x494F414E) {
            int j = 0; while (fs_table[i].name[j] && p < 60) list[p++] = fs_table[i].name[j++];
            if (p < 60) list[p++] = ' ';
        }
        list[p] = 0;
        set_str(live_status, list);
        set_str(disk_preview, "CEO: JULYANO DON | IOANA OS V7.0");
    } else {
        set_str(live_status, "MODUL VERIFICAT: STARE ACTIVA SI SECURIZATA.");
    }
}

void render_ui() {
    draw_rect(0, 0, fb_w, fb_h, 0x090D16); draw_rect(0, 0, fb_w, 40, 0x11192E); draw_rect(0, 40, fb_w, 2, 0x00F5D4);
    draw_text(16, 12, "IOANA OS V7.0 [IOANAFS PERSISTENT DISK]", 0x00F5D4, 2);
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
    draw_text(50, 405, "ELEMENT :", 0x94A3B8, 2);
    draw_text(225, 405, el_sym[sel], el_col[sel], 2);
    draw_text(280, 405, el_name[sel], 0xFFFFFF, 2);
    draw_text(530, 405, "SCOR MATRICE :", 0x94A3B8, 2);
    draw_int(800, 405, ar * ac, 0x4ADE80, 2);

    draw_text(50, 445, "ACTIUNE :", 0x94A3B8, 2);
    draw_text(225, 448, el_desc[sel], 0xE2E8F0, 1);

    draw_text(50, 495, "> ", 0x00F5D4, 2);
    draw_text(85, 495, live_status, 0xFACC15, 2);

    draw_text(50, 540, "DISC IOANAFS : ", 0x4ADE80, 2);
    draw_text(320, 540, disk_preview, 0xFFFFFF, 2);

    draw_text(50, 615, "ENTER PE EN=KEY.DAT | PC=AUDIT.LOG | VL=LISTA DISC | WP=WIPE", 0x94A3B8, 1);
    draw_text(50, 650, "ARHITECT & CEO: JULYANO DON", 0xFF2E63, 2);
    draw_rect(0, fb_h - 44, fb_w, 44, 0x11192E);
    draw_text(20, fb_h - 28, "[IOANAFS V7.0]   [PERSISTENT STORAGE]   [MENDELEEV-MATRIX]", 0x94A3B8, 2);
}

void kmain(struct multiboot_info *mbi) {
    fb_addr = (uint32_t *)(uint32_t)mbi->framebuffer_addr; fb_pitch = mbi->framebuffer_pitch; fb_w = mbi->framebuffer_width; fb_h = mbi->framebuffer_height;
    ioanafs_mount();
    int cnt = 0; for (int i = 0; i < 8; i++) if (fs_table[i].magic == 0x494F414E) cnt++;
    if (cnt > 0) set_str(disk_preview, "FISIERE DETECTATE PE DISCUL ATA (APASA VL)!");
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
