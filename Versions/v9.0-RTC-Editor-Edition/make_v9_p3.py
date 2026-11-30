L, R = chr(91), chr(93)
p3 = f'''
const char *el_num{L}12{R}  = {{"01 [R0]","02 [R0]","03 [R0]","04 [R0]","05 [R0]","06 [R0]","07 [R0]","08 [R0]","09 [R3]","10 [R0]","11 [R0]","12 [R0]"}};
const char *el_sym{L}12{R}  = {{"KR","PG","EN","PC","GD","VM","HS","AG","RG","WP","VL","FB"}};
const char *el_name{L}12{R} = {{"KERNEL","PAGING","ENTROPY","PCI-BUS","GDT-TSS","VIRT-MEM","ANTI-RK","AIR-GAP","RING-3","FS-WIPE","IOANAFS","HD-GRAPH"}};
const uint32_t el_col{L}12{R} = {{0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0x00F5D4,0x4ADE80,0xC084FC,0xFACC15,0xFF2E63,0x4ADE80,0xC084FC,0xFACC15}};
const char sc_map{L}60{R} = {{
    0,27,49,50,51,52,53,54,55,56,57,48,45,61,8,9,
    81,87,69,82,84,89,85,73,79,80,91,93,10,0,
    65,83,68,70,71,72,74,75,76,59,39,96,0,92,
    90,88,67,86,66,78,77,44,46,47,0,42,0,32
}};

void exec_cmd(const char *c) {{
    if (!strcmp(c, "help")) set_str(term_out, "NOTE <N> <T> | CAT <N> | LS | KEYGEN | AUDIT | WIPE");
    else if (!strcmp(c, "ceo")) set_str(term_out, "CEO & FONDATOR IOANA OS: JULYANO DON");
    else if (!strncmp(c, "note ", 5)) cmd_note(c + 5);
    else if (!strncmp(c, "cat ", 4)) cmd_cat(c + 4);
    else if (!strcmp(c, "keygen")) {{
        const char cs{L}37{R} = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"; uint64_t s = rdtsc();
        char ks{L}32{R} = "KEY: "; int k = 5;
        for (int i = 0; i < 16; i++) {{ s = s * 6364136223846793005ULL + 1; ks{L}k++{R} = cs{L}(s >> 32) % 36{R}; }} ks{L}k{R} = 0;
        ioanafs_write_named("KEY.DAT", ks); set_str(term_out, ks);
    }} else if (!strcmp(c, "audit")) {{
        int net = 0;
        for (uint8_t s = 0; s < 32; s++) {{
            outl(0xCF8, (s << 11) | 0x80000000);
            if ((inl(0xCFC) & 0xFFFF) != 0xFFFF) {{ outl(0xCF8, (s << 11) | 0x08 | 0x80000000); if (((inl(0xCFC) >> 24) & 0xFF) == 2) net++; }}
        }}
        const char *rep = net ? "PCI: RETEA DETECTATA [MONITOR]" : "PCI: 100% AIR-GAPPED [0 RETEA]";
        ioanafs_write_named("AUDIT.LOG", rep); set_str(term_out, rep);
    }} else if (!strcmp(c, "ls")) {{
        ata_read_sector(1, (uint8_t*)fs_table);
        char list{L}64{R} = "DISC: "; int p = 6;
        for (int i = 0; i < 8; i++) if (fs_table{L}i{R}.magic == 0x494F414E) {{
            int j = 0; while (fs_table{L}i{R}.name{L}j{R} && p < 60) list{L}p++{R} = fs_table{L}i{R}.name{L}j++{R};
            if (p < 60) list{L}p++{R} = ' ';
        }}
        list{L}p{R} = 0; set_str(term_out, p > 6 ? list : "DISC: (GOL)");
    }} else if (!strcmp(c, "wipe")) {{
        for (int i = 0; i < 512; i++) ((uint8_t*)fs_table){L}i{R} = 0;
        ata_write_sector(1, (uint8_t*)fs_table); set_str(term_out, "WIPE COMPLET: DISC IOANAFS STERS!");
    }} else if (c{L}0{R}) set_str(term_out, "NECUNOSCUT (SCRIE HELP)");
}}

void render_ui() {{
    rtc_update();
    draw_rect(0, 0, fb_w, fb_h, 0x090D16); draw_rect(0, 0, fb_w, 40, 0x11192E); draw_rect(0, 40, fb_w, 2, 0x00F5D4);
    draw_text(16, 12, "IOANA OS V9.0 [RTC + EDITOR]", 0x00F5D4, 2);

    // Ceas Hardware CMOS RTC in bara de sus
    draw_2d(540, 12, rtc_h, 0x4ADE80, 2); draw_char(576, 12, ':', 0x4ADE80, 2);
    draw_2d(594, 12, rtc_m, 0x4ADE80, 2); draw_char(630, 12, ':', 0x4ADE80, 2);
    draw_2d(648, 12, rtc_s, 0x4ADE80, 2);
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
    draw_text(20, fb_h - 28, "[IOANA OS V9.0]   [CMOS RTC]   [SECURE NOTE EDITOR]   [IOANAFS]", 0x94A3B8, 2);
    draw_cursor(mouse_x, mouse_y);
}}

void kmain(struct multiboot_info *mbi) {{
    fb_addr = (uint32_t *)(uint32_t)mbi->framebuffer_addr; fb_pitch = mbi->framebuffer_pitch; fb_w = mbi->framebuffer_width; fb_h = mbi->framebuffer_height;
    ata_read_sector(1, (uint8_t*)fs_table); mouse_init(); render_ui();
    uint32_t tick = 0;

    while (1) {{
        if (++tick % 5000000 == 0) render_ui(); // Actualizeaza ceasul RTC live
        uint8_t st = inb(0x64);
        if (st & 1) {{
            uint8_t data = inb(0x60);
            if (st & 0x20) {{
                mouse_byte{L}mouse_cycle++{R} = data;
                if (mouse_cycle == 3) {{
                    mouse_cycle = 0; mouse_x += mouse_byte{L}1{R}; mouse_y -= mouse_byte{L}2{R};
                    if (mouse_x < 0) mouse_x = 0; if (mouse_x >= (int)fb_w - 14) mouse_x = fb_w - 15;
                    if (mouse_y < 0) mouse_y = 0; if (mouse_y >= (int)fb_h - 14) mouse_y = fb_h - 15;
                    if (mouse_byte{L}0{R} & 1) for (int i = 0; i < 12; i++) {{
                        uint32_t x = 30 + (i % 4) * 118, y = 85 + (i / 4) * 95;
                        if (mouse_x >= (int)x && mouse_x <= (int)(x + 108) && mouse_y >= (int)y && mouse_y <= (int)(y + 86)) {{ sel = i; break; }}
                    }}
                    render_ui();
                }}
            }} else {{
                if (data == 0x4B && (sel % 4) > 0) {{ sel--; render_ui(); }}
                else if (data == 0x4D && (sel % 4) < 3) {{ sel++; render_ui(); }}
                else if (data == 0x48 && sel >= 4) {{ sel -= 4; render_ui(); }}
                else if (data == 0x50 && sel <= 7) {{ sel += 4; render_ui(); }}
                else if (data == 0x1C) {{ exec_cmd(cmd_buf); cmd_len = 0; cmd_buf{L}0{R} = 0; render_ui(); }}
                else if (data == 0x0E && cmd_len > 0) {{ cmd_buf{L}--cmd_len{R} = 0; render_ui(); }}
                else if (data < 60 && sc_map{L}data{R} >= 32 && cmd_len < 36) {{
                    cmd_buf{L}cmd_len++{R} = sc_map{L}data{R}; cmd_buf{L}cmd_len{R} = 0; render_ui();
                }}
            }}
        }}
    }}
}}
'''
with open("kernel.c", "a") as f: f.write(p3)
