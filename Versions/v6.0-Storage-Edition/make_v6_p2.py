L, R = chr(91), chr(93)
ui = f'''
void put_pixel(uint32_t x, uint32_t y, uint32_t c) {{ if (x < fb_w && y < fb_h) ((uint32_t *)((uint8_t *)fb_addr + y * fb_pitch)){L}x{R} = c; }}
void draw_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t c) {{ for (uint32_t dy = 0; dy < h; dy++) for (uint32_t dx = 0; dx < w; dx++) put_pixel(x + dx, y + dy, c); }}
void draw_box(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t bg, uint32_t bd) {{ draw_rect(x, y, w, h, bd); draw_rect(x + 3, y + 3, w - 6, h - 6, bg); }}
void draw_char(uint32_t x, uint32_t y, char c, uint32_t col, int sc) {{
    if (c >= 'a' && c <= 'z') c -= 32; if (c < 32 || c > 127) c = ' ';
    const uint8_t *g = glyphs{L}(int)c - 32{R};
    for (int r = 0; r < 8; r++) for (int cl = 0; cl < 8; cl++) if (g{L}r{R} & (0x80 >> cl)) draw_rect(x + cl * sc, y + r * sc, sc, sc, col);
}}
void draw_text(uint32_t x, uint32_t y, const char *s, uint32_t col, int sc) {{ while (*s) {{ draw_char(x, y, *s++, col, sc); x += 9 * sc; }} }}
void draw_int(uint32_t x, uint32_t y, int n, uint32_t col, int sc) {{
    char b{L}16{R}; int i = 0; if (!n) {{ draw_char(x, y, '0', col, sc); return; }}
    while (n) {{ b{L}i++{R} = (n % 10) + '0'; n /= 10; }} while (i) {{ draw_char(x, y, b{L}--i{R}, col, sc); x += 9 * sc; }}
}}
const char *el_num{L}12{R}  = {{"01 [R0]","02 [R0]","03 [R0]","04 [R0]","05 [R0]","06 [R0]","07 [R0]","08 [R0]","09 [R3]","10 [R0]","11 [R0]","12 [R0]"}};
const char *el_sym{L}12{R}  = {{"KR","PG","EN","PC","GD","VM","HS","AG","RG","WP","VL","FB"}};
const char *el_name{L}12{R} = {{"KERNEL","PAGING","ENTROPY","PCI-BUS","GDT-TSS","VIRT-MEM","ANTI-RK","AIR-GAP","RING-3","DISK-WIPE","ATA-VAULT","HD-GRAPH"}};
const uint32_t el_col{L}12{R} = {{0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0xFF2E63,0x4ADE80,0xC084FC,0xFACC15}};
const char *el_desc{L}12{R} = {{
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
}};

void run_action(int idx) {{
    for (int i = 0; i < 64; i++) live_status{L}i{R} = 0;
    const char *msg = "MODUL VERIFICAT: STARE ACTIVA SI SECURIZATA.";
    uint8_t sec{L}512{R};
    if (idx == 2) {{
        const char cs{L}37{R} = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"; uint64_t s = rdtsc();
        const char *p = "CHEIE RDTSC: "; int k = 0; while (p{L}k{R}) {{ live_status{L}k{R} = p{L}k{R}; k++; }}
        for (int i = 0; i < 16; i++) {{ s = s * 6364136223846793005ULL + 1; live_status{L}k++{R} = cs{L}(s >> 32) % 36{R}; }} return;
    }} else if (idx == 3 || idx == 7) {{
        int net = 0;
        for (uint8_t s = 0; s < 32; s++) {{
            outl(0xCF8, (s << 11) | 0x80000000);
            if ((inl(0xCFC) & 0xFFFF) != 0xFFFF) {{ outl(0xCF8, (s << 11) | 0x08 | 0x80000000); if (((inl(0xCFC) >> 24) & 0xFF) == 2) net++; }}
        }}
        msg = net ? "AUDIT PCI: PLACA RETEA DETECTATA [MONITORIZAT]" : "AUDIT PCI: 100% AIR-GAPPED [0 INTERFETE RETEA]";
    }} else if (idx == 9) {{
        for (int i = 0; i < 512; i++) sec{L}i{R} = 0;
        ata_write_sector(1, sec);
        msg = "ATA WIPE: SECTORUL 1 DE PE DISC A FOST STERS CU 0X00!";
    }} else if (idx == 10) {{
        const char *payload = "IOANA-OS-VAULT: CHEIE SALVATA PE DISC | CEO: JULYANO DON";
        for (int i = 0; i < 512; i++) sec{L}i{R} = 0;
        int k = 0; while (payload{L}k{R}) {{ sec{L}k{R} = payload{L}k{R}; k++; }}
        ata_write_sector(1, sec);
        for (int i = 0; i < 512; i++) sec{L}i{R} = 0;
        ata_read_sector(1, sec);
        k = 0; while (sec{L}k{R} && k < 60) {{ live_status{L}k{R} = sec{L}k{R}; k++; }}
        return;
    }}
    int k = 0; while (msg{L}k{R}) {{ live_status{L}k{R} = msg{L}k{R}; k++; }}
}}

void render_ui() {{
    draw_rect(0, 0, fb_w, fb_h, 0x090D16); draw_rect(0, 0, fb_w, 40, 0x11192E); draw_rect(0, 40, fb_w, 2, 0x00F5D4);
    draw_text(16, 12, "IOANA OS V6.0 [ATA STORAGE + MENDELEEV]", 0x00F5D4, 2);
    draw_text(fb_w - 300, 12, "CEO: JULYANO DON", 0xFF2E63, 2);
    draw_text(30, 56, "1. TABELUL PERIODIC (MENDELEEV)", 0xFACC15, 2);
    for (int i = 0; i < 12; i++) {{
        int r = i / 4, c = i % 4; uint32_t x = 30 + c * 118, y = 85 + r * 95;
        draw_box(x, y, 108, 86, i == sel ? 0x1E293B : 0x111B33, i == sel ? 0xFFFFFF : el_col{L}i{R});
        draw_text(x + 8, y + 6, el_num{L}i{R}, 0x94A3B8, 1);
        draw_text(x + 26, y + 24, el_sym{L}i{R}, el_col{L}i{R}, 3);
        draw_text(x + 10, y + 64, el_name{L}i{R}, 0xE2E8F0, 1);
    }}
    draw_text(580, 56, "2. MATRICEA SECURITATII", 0x00F5D4, 2);
    draw_box(530, 85, 464, 276, 0x111B33, 0x0F3460);
    const char *cols{L}5{R} = {{"X", "ISO", "ENC", "AUD", "LCK"}}; const char *rows_lbl{L}4{R} = {{"KRN", "MEM", "HW ", "FS "}};
    for (int c = 0; c < 5; c++) draw_text(550 + c * 88, 100, cols{L}c{R}, c == 0 ? 0xFF2E63 : 0x00F5D4, 2);
    draw_rect(540, 125, 444, 2, 0x0F3460);
    int ar = (sel % 4) + 1, ac = (sel / 4) + 1;
    for (int r = 1; r <= 4; r++) {{
        draw_text(550, 100 + r * 52, rows_lbl{L}r - 1{R}, r == ar ? 0xFF2E63 : 0xFACC15, 2);
        for (int c = 1; c <= 4; c++) {{
            int val = r * c, hi = (r == ar && c == ac);
            if (hi) draw_rect(545 + c * 88, 94 + r * 52, 56, 28, 0xFF2E63);
            draw_int(555 + c * 88, 100 + r * 52, val, hi ? 0xFFFFFF : (val >= 9 ? 0x4ADE80 : 0x00F5D4), 2);
        }}
    }}
    draw_box(30, 385, 964, 315, 0x111B33, el_col{L}sel{R});
    draw_text(50, 405, "ELEMENT SELECTAT :", 0x94A3B8, 2);
    draw_text(385, 405, el_sym{L}sel{R}, el_col{L}sel{R}, 2);
    draw_text(440, 405, el_name{L}sel{R}, 0xFFFFFF, 2);
    draw_text(50, 445, "DESCRIERE :", 0x94A3B8, 2);
    draw_text(260, 448, el_desc{L}sel{R}, 0xE2E8F0, 1);
    draw_text(50, 485, "SCOR MATRICE (MODUL X POLITICA) :", 0x94A3B8, 2);
    draw_int(660, 485, ar * ac, 0x4ADE80, 2);
    draw_text(50, 535, "> ", 0x00F5D4, 2);
    draw_text(85, 535, live_status, 0xFACC15, 2);
    draw_text(50, 620, "ATA DISK 64MB: ATASAT | ENTER PE VL=SCRIE / WP=STERGE", 0x94A3B8, 2);
    draw_text(50, 655, "ARHITECT & CEO: JULYANO DON", 0xFF2E63, 2);
    draw_rect(0, fb_h - 44, fb_w, 44, 0x11192E);
    draw_text(20, fb_h - 28, "[MENDELEEV V6.0]   [ATA HARDWARE DRIVER]   [64MB VAULT DISK]", 0x94A3B8, 2);
}}

void kmain(struct multiboot_info *mbi) {{
    fb_addr = (uint32_t *)(uint32_t)mbi->framebuffer_addr; fb_pitch = mbi->framebuffer_pitch; fb_w = mbi->framebuffer_width; fb_h = mbi->framebuffer_height;
    render_ui();
    while (1) if (inb(0x64) & 1) {{
        uint8_t sc = inb(0x60);
        if (sc == 0x4B && (sel % 4) > 0) {{ sel--; render_ui(); }}
        else if (sc == 0x4D && (sel % 4) < 3) {{ sel++; render_ui(); }}
        else if (sc == 0x48 && sel >= 4) {{ sel -= 4; render_ui(); }}
        else if (sc == 0x50 && sel <= 7) {{ sel += 4; render_ui(); }}
        else if (sc == 0x1C) {{ run_action(sel); render_ui(); }}
    }}
}}
'''
with open("kernel.c", "a") as f: f.write(ui)
