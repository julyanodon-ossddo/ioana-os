L, R = chr(91), chr(93)
code = open("kernel.c").read()

login_fn = f'''
void login_screen() {{
    char pass{L}24{R};
    int plen = 0, fails = 0;
    while (1) {{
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

        if (fails > 0) {{
            draw_text(260, 420, "ACCES RESPINS! INCERCARI ESUATE: ", 0xFF2E63, 2);
            draw_int(845, 420, fails, 0xFF2E63, 2);
        }} else {{
            draw_text(260, 420, "INTRODU PAROLA SI APASA ENTER", 0x94A3B8, 2);
        }}

        while (1) {{
            if (inb(0x64) & 1) {{
                uint8_t st = inb(0x64);
                uint8_t sc = inb(0x60);
                if (st & 0x20) continue;
                if (sc == 0x1C) {{
                    pass{L}plen{R} = 0;
                    if (!strcmp(pass, "A") || !strcmp(pass, "a")) return;
                    fails++; plen = 0; break;
                }} else if (sc == 0x0E && plen > 0) {{
                    plen--; break;
                }} else if (sc < 60 && sc_map{L}sc{R} >= 32 && plen < 10) {{
                    pass{L}plen++{R} = sc_map{L}sc{R}; break;
                }}
            }}
        }}
    }}
}}
'''

code = code.replace("IOANA OS V9.0 [RTC + EDITOR]", "IOANA OS V10.0 [AUTH + EDITOR]")
code = code.replace("[IOANA OS V9.0]", "[IOANA OS V10.0]")
code = code.replace("void kmain(struct multiboot_info *mbi) {", login_fn + "\nvoid kmain(struct multiboot_info *mbi) {")
code = code.replace("ata_read_sector(1, (uint8_t*)fs_table); mouse_init(); render_ui();", "login_screen();\n    ata_read_sector(1, (uint8_t*)fs_table); mouse_init(); render_ui();")
code = code.replace('else if (!strcmp(c, "ceo"))', 'else if (!strcmp(c, "lock")) { login_screen(); render_ui(); }\n    else if (!strcmp(c, "ceo"))')

open("kernel.c", "w").write(code)
print("Ioana OS v10.0 patched cu succes!")
