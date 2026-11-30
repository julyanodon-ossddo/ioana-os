L, R = chr(91), chr(93)
p3 = f'''
const char sc_map{L}60{R} = {{
    0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b','\t',
    'Q','W','E','R','T','Y','U','I','O','P','[',']','\n',0,
    'A','S','D','F','G','H','J','K','L',';','\'','`',0,'\\',
    'Z','X','C','V','B','N','M',',','.','/',0,'*',0,' '
}};

void render_ui() {{
    draw_rect(0, 0, fb_w, fb_h, 0x090D16); draw_rect(0, 0, fb_w, 40, 0x11192E); draw_rect(0, 40, fb_w, 2, 0x00F5D4);
    draw_text(16, 12, "IOANA OS V8.0 [HYBRID MOUSE + SHELL]", 0x00F5D4, 2);
    draw_text(fb_w - 300, 12, "CEO: JULYANO DON", 0xFF2E63, 2);

    draw_text(30, 56, "1. TABELUL PERIODIC (CLICK SAU SAGETI)", 0xFACC15, 2);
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

    // Fereastra Hybrid Terminal
    draw_box(30, 385, 964, 315, 0x0D1322, 0x00F5D4);
    draw_rect(30, 385, 964, 32, 0x0F3460);
    draw_text(45, 393, "IOANA HYBRID SECURITY TERMINAL (TASTEAZA COMENZI + ENTER)", 0xFFFFFF, 2);

    draw_text(50, 440, "MODUL ACTIV : ", 0x94A3B8, 2);
    draw_text(300, 440, el_name{L}sel{R}, el_col{L}sel{R}, 2);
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
}}

void handle_mouse_click() {{
    for (int i = 0; i < 12; i++) {{
        int r = i / 4, c = i % 4; uint32_t x = 30 + c * 118, y = 85 + r * 95;
        if (mouse_x >= (int)x && mouse_x <= (int)(x + 108) && mouse_y >= (int)y && mouse_y <= (int)(y + 86)) {{
            sel = i;
            if (i == 2) exec_cmd("keygen");
            else if (i == 3 || i == 7) exec_cmd("audit");
            else if (i == 9) exec_cmd("wipe");
            else if (i == 10) exec_cmd("ls");
            break;
        }}
    }}
}}

void kmain(struct multiboot_info *mbi) {{
    fb_addr = (uint32_t *)(uint32_t)mbi->framebuffer_addr; fb_pitch = mbi->framebuffer_pitch; fb_w = mbi->framebuffer_width; fb_h = mbi->framebuffer_height;
    ata_read_sector(1, (uint8_t*)fs_table);
    mouse_init();
    render_ui();

    while (1) {{
        uint8_t st = inb(0x64);
        if (st & 1) {{
            uint8_t data = inb(0x60);
            if (st & 0x20) {{ // Pachet Mouse PS/2
                mouse_byte{L}mouse_cycle++{R} = data;
                if (mouse_cycle == 3) {{
                    mouse_cycle = 0;
                    mouse_x += mouse_byte{L}1{R};
                    mouse_y -= mouse_byte{L}2{R};
                    if (mouse_x < 0) mouse_x = 0; if (mouse_x >= (int)fb_w - 14) mouse_x = fb_w - 15;
                    if (mouse_y < 0) mouse_y = 0; if (mouse_y >= (int)fb_h - 14) mouse_y = fb_h - 15;
                    if (mouse_byte{L}0{R} & 1) handle_mouse_click();
                    render_ui();
                }}
            }} else {{ // Tastatura PS/2
                if (data == 0x4B && (sel % 4) > 0) {{ sel--; render_ui(); }}
                else if (data == 0x4D && (sel % 4) < 3) {{ sel++; render_ui(); }}
                else if (data == 0x48 && sel >= 4) {{ sel -= 4; render_ui(); }}
                else if (data == 0x50 && sel <= 7) {{ sel += 4; render_ui(); }}
                else if (data == 0x1C) {{ exec_cmd(cmd_buf); cmd_len = 0; cmd_buf{L}0{R} = 0; render_ui(); }}
                else if (data == 0x0E && cmd_len > 0) {{ cmd_buf{L}--cmd_len{R} = 0; render_ui(); }}
                else if (data < 60 && sc_map{L}data{R} >= 32 && cmd_len < 30) {{
                    cmd_buf{L}cmd_len++{R} = sc_map{L}data{R}; cmd_buf{L}cmd_len{R} = 0; render_ui();
                }}
            }}
        }}
    }}
}}
'''
with open("kernel.c", "a") as f: f.write(p3)
