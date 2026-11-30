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
void draw_2d(uint32_t x, uint32_t y, uint8_t n, uint32_t col, int sc) {{
    draw_char(x, y, (n / 10) + '0', col, sc); draw_char(x + 9 * sc, y, (n % 10) + '0', col, sc);
}}
void draw_cursor(int x, int y) {{
    for (int i = 0; i < 14; i++) draw_rect(x, y + i, 14 - i, 1, 0x00F5D4);
    for (int i = 1; i < 11; i++) draw_rect(x + 1, y + i, 11 - i, 1, 0xFFFFFF);
}}

int strcmp(const char *a, const char *b) {{ while (*a && *a == *b) {{ a++; b++; }} return *(uint8_t*)a - *(uint8_t*)b; }}
int strncmp(const char *a, const char *b, int n) {{ while (n && *a && *a == *b) {{ a++; b++; n--; }} return n ? *(uint8_t*)a - *(uint8_t*)b : 0; }}
void set_str(char *dst, const char *src) {{ int k = 0; while (src{L}k{R} && k < 62) {{ dst{L}k{R} = src{L}k{R}; k++; }} dst{L}k{R} = 0; }}

void ioanafs_write_named(const char *fname, const char *content) {{
    ata_read_sector(1, (uint8_t*)fs_table);
    int slot = -1;
    for (int i = 0; i < 8; i++) {{
        if (fs_table{L}i{R}.magic == 0x494F414E && !strcmp(fs_table{L}i{R}.name, fname)) {{ slot = i; break; }}
        if (fs_table{L}i{R}.magic != 0x494F414E && slot == -1) slot = i;
    }}
    if (slot == -1) {{ set_str(term_out, "EROARE: DISC IOANAFS PLIN (MAX 8 FISIERE)"); return; }}
    fs_table{L}slot{R}.magic = 0x494F414E; fs_table{L}slot{R}.sector_lba = 2 + slot;
    int k = 0; while (fname{L}k{R} && k < 11) {{ fs_table{L}slot{R}.name{L}k{R} = fname{L}k{R}; k++; }} fs_table{L}slot{R}.name{L}k{R} = 0;
    k = 0; while (content{L}k{R} && k < 39) {{ fs_table{L}slot{R}.summary{L}k{R} = content{L}k{R}; k++; }} fs_table{L}slot{R}.summary{L}k{R} = 0;
    fs_table{L}slot{R}.size = k; ata_write_sector(1, (uint8_t*)fs_table);
    uint8_t sec{L}512{R}; for (int i = 0; i < 512; i++) sec{L}i{R} = 0;
    k = 0; while (content{L}k{R} && k < 500) {{ sec{L}k{R} = content{L}k{R}; k++; }}
    ata_write_sector(2 + slot, sec);
}}

void cmd_note(const char *args) {{
    char nm{L}12{R}; int i = 0, j = 0; while (args{L}i{R} == ' ') i++;
    while (args{L}i{R} && args{L}i{R} != ' ' && j < 11) nm{L}j++{R} = args{L}i++{R}; nm{L}j{R} = 0;
    while (args{L}i{R} == ' ') i++;
    if (!j || !args{L}i{R}) {{ set_str(term_out, "UTILIZARE: NOTE <NUME> <TEXT>"); return; }}
    ioanafs_write_named(nm, args + i);
    set_str(term_out, "SALVAT PERMANENT PE DISC IOANAFS!");
}}

void cmd_cat(const char *args) {{
    while (*args == ' ') args++;
    ata_read_sector(1, (uint8_t*)fs_table);
    for (int i = 0; i < 8; i++) if (fs_table{L}i{R}.magic == 0x494F414E && !strcmp(fs_table{L}i{R}.name, args)) {{
        uint8_t sec{L}512{R}; ata_read_sector(fs_table{L}i{R}.sector_lba, sec);
        set_str(term_out, (const char*)sec); return;
    }}
    set_str(term_out, "FISIER INEXISTENT PE DISC.");
}}
'''
with open("kernel.c", "a") as f: f.write(p2)
