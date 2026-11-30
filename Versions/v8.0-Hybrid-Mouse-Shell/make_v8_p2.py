L, R = chr(91), chr(93)
p2 = f'''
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
void draw_cursor(int x, int y) {{
    for (int i = 0; i < 14; i++) draw_rect(x, y + i, 14 - i, 1, 0x00F5D4);
    for (int i = 1; i < 11; i++) draw_rect(x + 1, y + i, 11 - i, 1, 0xFFFFFF);
}}

int strcmp(const char *a, const char *b) {{ while (*a && *a == *b) {{ a++; b++; }} return *(uint8_t*)a - *(uint8_t*)b; }}
void set_str(char *dst, const char *src) {{ int k = 0; while (src{L}k{R} && k < 62) {{ dst{L}k{R} = src{L}k{R}; k++; }} dst{L}k{R} = 0; }}

const char *el_num{L}12{R}  = {{"01 [R0]","02 [R0]","03 [R0]","04 [R0]","05 [R0]","06 [R0]","07 [R0]","08 [R0]","09 [R3]","10 [R0]","11 [R0]","12 [R0]"}};
const char *el_sym{L}12{R}  = {{"KR","PG","EN","PC","GD","VM","HS","AG","RG","WP","VL","FB"}};
const char *el_name{L}12{R} = {{"KERNEL","PAGING","ENTROPY","PCI-BUS","GDT-TSS","VIRT-MEM","ANTI-RK","AIR-GAP","RING-3","FS-WIPE","IOANAFS","HD-GRAPH"}};
const uint32_t el_col{L}12{R} = {{0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0xFF2E63,0x4ADE80,0xC084FC,0xFACC15}};

void exec_cmd(const char *c) {{
    if (!strcmp(c, "help")) set_str(term_out, "CMD: LS | KEYGEN | AUDIT | WIPE | CEO | CLEAR");
    else if (!strcmp(c, "ceo")) set_str(term_out, "CEO & FONDATOR IOANA OS: JULYANO DON");
    else if (!strcmp(c, "clear")) set_str(term_out, "TERMINAL CURATAT.");
    else if (!strcmp(c, "keygen")) {{
        const char cs{L}37{R} = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"; uint64_t s = rdtsc();
        char ks{L}32{R} = "KEY: "; int k = 5;
        for (int i = 0; i < 16; i++) {{ s = s * 6364136223846793005ULL + 1; ks{L}k++{R} = cs{L}(s >> 32) % 36{R}; }} ks{L}k{R} = 0;
        ioanafs_save(0, "KEY.DAT", ks); set_str(term_out, ks);
    }} else if (!strcmp(c, "audit")) {{
        int net = 0;
        for (uint8_t s = 0; s < 32; s++) {{
            outl(0xCF8, (s << 11) | 0x80000000);
            if ((inl(0xCFC) & 0xFFFF) != 0xFFFF) {{ outl(0xCF8, (s << 11) | 0x08 | 0x80000000); if (((inl(0xCFC) >> 24) & 0xFF) == 2) net++; }}
        }}
        const char *rep = net ? "PCI: RETEA DETECTATA [MONITOR]" : "PCI: 100% AIR-GAPPED [0 RETEA]";
        ioanafs_save(1, "AUDIT.LOG", rep); set_str(term_out, rep);
    }} else if (!strcmp(c, "ls")) {{
        ata_read_sector(1, (uint8_t*)fs_table);
        char list{L}64{R} = "IOANAFS: "; int p = 9;
        for (int i = 0; i < 8; i++) if (fs_table{L}i{R}.magic == 0x494F414E) {{
            int j = 0; while (fs_table{L}i{R}.name{L}j{R} && p < 60) list{L}p++{R} = fs_table{L}i{R}.name{L}j++{R};
            if (p < 60) list{L}p++{R} = ' ';
        }}
        list{L}p{R} = 0; set_str(term_out, p > 9 ? list : "IOANAFS: (NICIUN FISIER)");
    }} else if (!strcmp(c, "wipe")) {{
        for (int i = 0; i < 512; i++) ((uint8_t*)fs_table){L}i{R} = 0;
        ata_write_sector(1, (uint8_t*)fs_table); set_str(term_out, "WIPE COMPLET: DISC IOANAFS STERS!");
    }} else if (c{L}0{R}) set_str(term_out, "COMANDA NECUNOSCUTA (SCRIE HELP)");
}}
'''
with open("kernel.c", "a") as f: f.write(p2)
