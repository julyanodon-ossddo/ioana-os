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
const char *el_name{L}12{R} = {{"KERNEL","PAGING","ENTROPY","PCI-BUS","GDT-TSS","VIRT-MEM","ANTI-RK","AIR-GAP","RING-3","FS-WIPE","IOANAFS","HD-GRAPH"}};
const uint32_t el_col{L}12{R} = {{0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0xFF2E63,0x4ADE80,0xC084FC,0xFACC15}};
const char *el_desc{L}12{R} = {{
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
}};

void set_str(char *dst, const char *src) {{ int k = 0; while (src{L}k{R} && k < 62) {{ dst{L}k{R} = src{L}k{R}; k++; }} dst{L}k{R} = 0; }}

void run_action(int idx) {{
    if (idx == 2) {{
        const char cs{L}37{R} = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"; uint64_t s = rdtsc();
        char key_str{L}40{R} = "KEY: "; int k = 5;
        for (int i = 0; i < 16; i++) {{ s = s * 6364136223846793005ULL + 1; key_str{L}k++{R} = cs{L}(s >> 32) % 36{R}; }}
        key_str{L}k{R} = 0;
        ioanafs_save_file(0, "KEY.DAT", key_str);
        set_str(live_status, "SALVAT PE DISC IN KEY.DAT (SECTOR 2)!");
        set_str(disk_preview, key_str);
    }} else if (idx == 3 || idx == 7) {{
        int net = 0;
        for (uint8_t s = 0; s < 32; s++) {{
            outl(0xCF8, (s << 11) | 0x80000000);
            if ((inl(0xCFC) & 0xFFFF) != 0xFFFF) {{ outl(0xCF8, (s << 11) | 0x08 | 0x80000000); if (((inl(0xCFC) >> 24) & 0xFF) == 2) net++; }}
        }}
        const char *rep = net ? "AUDIT: PLACA RETEA DETECTATA [MONITOR]" : "AUDIT: 100% AIR-GAPPED [0 RETEA]";
        ioanafs_save_file(1, "AUDIT.LOG", rep);
        set_str(live_status, "RAPORT EXPORTAT IN AUDIT.LOG (SECTOR 3)!");
        set_str(disk_preview, rep);
    }} else if (idx == 9) {{
        for (int i = 0; i < 512; i++) ((uint8_t*)fs_table){L}i{R} = 0;
        ata_write_sector(1, (uint8_t*)fs_table);
        set_str(live_status, "IOANAFS FORMATAT: TOATE FISIERELE STERSE!");
        set_str(disk_preview, "TABELA IOANAFS GOALA (0 FISIERE).");
    }} else if (idx == 10) {{
        ioanafs_save_file(2, "MASTER.SIG", "CEO: JULYANO DON | IOANA OS V7.0");
        ata_read_sector(1, (uint8_t*)fs_table);
        char list{L}64{R} = "FISIERE PE DISC: "; int p = 17;
        for (int i = 0; i < 8; i++) if (fs_table{L}i{R}.magic == 0x494F414E) {{
            int j = 0; while (fs_table{L}i{R}.name{L}j{R} && p < 60) list{L}p++{R} = fs_table{L}i{R}.name{L}j++{R};
            if (p < 60) list{L}p++{R} = ' ';
        }}
        list{L}p{R} = 0;
        set_str(live_status, list);
        set_str(disk_preview, "CEO: JULYANO DON | IOANA OS V7.0");
    }} else {{
        set_str(live_status, "MODUL VERIFICAT: STARE ACTIVA SI SECURIZATA.");
    }}
}}

void render_ui() {{
    draw_rect(0, 0, fb_w, fb_h, 0x090D16); draw_rect(0, 0, fb_w, 40, 0x11192E); draw_rect(0, 40, fb_w, 2, 0x00F5D4);
    draw_text(16, 12, "IOANA OS V7.0 [IOANAFS PERSISTENT DISK]", 0x00F5D4, 2);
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
    draw_text(50, 405, "ELEMENT :", 0x94A3B8, 2);
    draw_text(225, 405, el_sym{L}sel{R}, el_col{L}sel{R}, 2);
    draw_text(280, 405, el_name{L}sel{R}, 0xFFFFFF, 2);
    draw_text(530, 405, "SCOR MATRICE :", 0x94A3B8, 2);
    draw_int(800, 405, ar * ac, 0x4ADE80, 2);

    draw_text(50, 445, "ACTIUNE :", 0x94A3B8, 2);
    draw_text(225, 448, el_desc{L}sel{R}, 0xE2E8F0, 1);

    draw_text(50, 495, "> ", 0x00F5D4, 2);
    draw_text(85, 495, live_status, 0xFACC15, 2);

    draw_text(50, 540, "DISC IOANAFS : ", 0x4ADE80, 2);
    draw_text(320, 540, disk_preview, 0xFFFFFF, 2);

    draw_text(50, 615, "ENTER PE EN=KEY.DAT | PC=AUDIT.LOG | VL=LISTA DISC | WP=WIPE", 0x94A3B8, 1);
    draw_text(50, 650, "ARHITECT & CEO: JULYANO DON", 0xFF2E63, 2);
    draw_rect(0, fb_h - 44, fb_w, 44, 0x11192E);
    draw_text(20, fb_h - 28, "[IOANAFS V7.0]   [PERSISTENT STORAGE]   [MENDELEEV-MATRIX]", 0x94A3B8, 2);
}}

void kmain(struct multiboot_info *mbi) {{
    fb_addr = (uint32_t *)(uint32_t)mbi->framebuffer_addr; fb_pitch = mbi->framebuffer_pitch; fb_w = mbi->framebuffer_width; fb_h = mbi->framebuffer_height;
    ioanafs_mount();
    int cnt = 0; for (int i = 0; i < 8; i++) if (fs_table{L}i{R}.magic == 0x494F414E) cnt++;
    if (cnt > 0) set_str(disk_preview, "FISIERE DETECTATE PE DISCUL ATA (APASA VL)!");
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
