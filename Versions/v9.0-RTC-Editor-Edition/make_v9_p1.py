L, R = chr(91), chr(93)
hdr = f'''#include <stdint.h>
struct multiboot_info {{
    uint32_t flags, mem_lower, mem_upper, boot_device, cmdline, mods_count, mods_addr;
    uint32_t syms1, syms2, syms3, syms4, mmap_length, mmap_addr, drives_length, drives_addr;
    uint32_t config_table, boot_loader_name, apm_table, vbe_control_info, vbe_mode_info;
    uint16_t vbe_mode, vbe_interface_seg, vbe_interface_off, vbe_interface_len;
    uint64_t framebuffer_addr;
    uint32_t framebuffer_pitch, framebuffer_width, framebuffer_height;
    uint8_t  framebuffer_bpp, framebuffer_type;
}} __attribute__((packed));
static const uint8_t glyphs{L}96{R}{L}8{R} = {{
'''
raw = {
    32:(0,0,0,0,0,0,0,0), 33:(0x18,0x3C,0x3C,0x18,0x18,0,0x18,0),
    42:(0,0x66,0x3C,0xFF,0x3C,0x66,0,0), 43:(0,0x18,0x18,0x7E,0x18,0x18,0,0),
    45:(0,0,0,0x7E,0,0,0,0), 46:(0,0,0,0,0,0x18,0x18,0),
    47:(6,12,24,48,96,192,128,0), 48:(0x3C,0x66,0x6E,0x7E,0x76,0x66,0x3C,0),
    49:(0x18,0x38,0x18,0x18,0x18,0x18,0x7E,0), 50:(0x3C,0x66,6,12,24,48,0x7E,0),
    51:(0x3C,0x66,6,0x1C,6,0x66,0x3C,0), 52:(12,28,60,108,0x7E,12,12,0),
    53:(0x7E,96,0x7C,6,6,0x66,0x3C,0), 54:(0x3C,96,0x7C,0x66,0x66,0x66,0x3C,0),
    55:(0x7E,6,12,24,48,48,48,0), 56:(0x3C,0x66,0x66,0x3C,0x66,0x66,0x3C,0),
    57:(0x3C,0x66,0x66,0x3E,6,12,56,0), 58:(0,24,24,0,24,24,0,0),
    61:(0,0,0x7E,0,0x7E,0,0,0), 62:(0x30,0x18,0x0C,0x06,0x0C,0x18,0x30,0),
    65:(24,60,102,102,0x7E,102,102,0), 66:(0x7C,102,102,0x7C,102,102,0x7C,0),
    67:(60,102,96,96,96,102,60,0), 68:(120,108,102,102,102,108,120,0),
    69:(0x7E,96,96,0x7C,96,96,0x7E,0), 70:(0x7E,96,96,0x7C,96,96,96,0),
    71:(60,102,96,110,102,102,62,0), 72:(102,102,102,0x7E,102,102,102,0),
    73:(0x7E,24,24,24,24,24,0x7E,0), 74:(62,12,12,12,12,108,56,0),
    75:(102,108,120,112,120,108,102,0), 76:(96,96,96,96,96,96,0x7E,0),
    77:(99,119,127,107,99,99,99,0), 78:(102,118,126,126,110,102,102,0),
    79:(60,102,102,102,102,102,60,0), 80:(0x7C,102,102,0x7C,96,96,96,0),
    81:(60,102,102,102,106,108,54,0), 82:(0x7C,102,102,0x7C,108,102,102,0),
    83:(60,102,96,60,6,102,60,0), 84:(0x7E,24,24,24,24,24,24,0),
    85:(102,102,102,102,102,102,60,0), 86:(102,102,102,102,102,60,24,0),
    87:(99,99,99,107,127,119,99,0), 88:(102,102,60,24,60,102,102,0),
    89:(102,102,102,60,24,24,24,0), 90:(0x7E,6,12,24,48,96,0x7E,0),
    91:(60,48,48,48,48,48,60,0), 93:(60,12,12,12,12,12,60,0), 95:(0,0,0,0,0,0,0xFF,0)
}
rows = ["    {" + ",".join(str(x) for x in raw.get(c, (0,0,0,0,0,0,0,0))) + "}" for c in range(32, 128)]

p1 = f'''}};

uint32_t *fb_addr, fb_pitch, fb_w, fb_h;
int sel = 0;
int mouse_x = 512, mouse_y = 384;
uint8_t mouse_cycle = 0;
int8_t mouse_byte{L}3{R};
uint8_t rtc_h = 0, rtc_m = 0, rtc_s = 0;

char cmd_buf{L}48{R};
int cmd_len = 0;
char term_out{L}64{R} = "CMD: NOTE <NUME> <TEXT> | CAT <NUME> | LS | KEYGEN";

struct ioanafs_entry {{
    uint32_t magic;
    char name{L}12{R};
    uint32_t sector_lba;
    uint32_t size;
    char summary{L}40{R};
}} __attribute__((packed));
struct ioanafs_entry fs_table{L}8{R};

static inline uint8_t inb(uint16_t p) {{ uint8_t r; __asm__ volatile ("inb %1, %0" : "=a"(r) : "Nd"(p)); return r; }}
static inline void outb(uint16_t p, uint8_t v) {{ __asm__ volatile ("outb %0, %1" : : "a"(v), "Nd"(p)); }}
static inline uint16_t inw(uint16_t p) {{ uint16_t r; __asm__ volatile ("inw %1, %0" : "=a"(r) : "Nd"(p)); return r; }}
static inline void outw(uint16_t p, uint16_t v) {{ __asm__ volatile ("outw %0, %1" : : "a"(v), "Nd"(p)); }}
static inline uint32_t inl(uint16_t p) {{ uint32_t r; __asm__ volatile ("inl %1, %0" : "=a"(r) : "Nd"(p)); return r; }}
static inline void outl(uint16_t p, uint32_t v) {{ __asm__ volatile ("outl %0, %1" : : "a"(v), "Nd"(p)); }}
uint64_t rdtsc() {{ uint32_t lo, hi; __asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi)); return ((uint64_t)hi << 32) | lo; }}

// --- CMOS REAL-TIME CLOCK (CEAS HARDWARE PLACA DE BAZA) ---
uint8_t cmos_read(uint8_t reg) {{ outb(0x70, reg); return inb(0x71); }}
uint8_t bcd2bin(uint8_t v) {{ return (v & 0x0F) + ((v / 16) * 10); }}
void rtc_update() {{
    while (cmos_read(0x0A) & 0x80);
    uint8_t s = cmos_read(0x00), m = cmos_read(0x02), h = cmos_read(0x04);
    uint8_t regB = cmos_read(0x0B);
    if (!(regB & 0x04)) {{ s = bcd2bin(s); m = bcd2bin(m); h = bcd2bin(h & 0x7F); }}
    rtc_s = s; rtc_m = m; rtc_h = h;
}}

void ata_wait_bsy() {{ while (inb(0x1F7) & 0x80); }}
void ata_wait_drq() {{ while (!(inb(0x1F7) & 0x08)); }}

void ata_write_sector(uint32_t lba, const uint8_t *buf) {{
    ata_wait_bsy(); outb(0x1F6, 0xE0 | ((lba >> 24) & 0x0F));
    outb(0x1F2, 1); outb(0x1F3, lba); outb(0x1F4, lba >> 8); outb(0x1F5, lba >> 16);
    outb(0x1F7, 0x30); ata_wait_bsy(); ata_wait_drq();
    for (int i = 0; i < 256; i++) outw(0x1F0, buf{L}i*2{R} | (buf{L}i*2+1{R} << 8));
    outb(0x1F7, 0xE7); ata_wait_bsy();
}}

void ata_read_sector(uint32_t lba, uint8_t *buf) {{
    ata_wait_bsy(); outb(0x1F6, 0xE0 | ((lba >> 24) & 0x0F));
    outb(0x1F2, 1); outb(0x1F3, lba); outb(0x1F4, lba >> 8); outb(0x1F5, lba >> 16);
    outb(0x1F7, 0x20); ata_wait_bsy(); ata_wait_drq();
    for (int i = 0; i < 256; i++) {{ uint16_t w = inw(0x1F0); buf{L}i*2{R} = w & 0xFF; buf{L}i*2+1{R} = w >> 8; }}
}}

void mouse_wait(uint8_t type) {{ uint32_t t = 100000; if (!type) {{ while (t--) if (inb(0x64) & 1) return; }} else {{ while (t--) if (!(inb(0x64) & 2)) return; }} }}
void mouse_write(uint8_t val) {{ mouse_wait(1); outb(0x64, 0xD4); mouse_wait(1); outb(0x60, val); }}
void mouse_init() {{
    mouse_wait(1); outb(0x64, 0xA8); mouse_wait(1); outb(0x64, 0x20); mouse_wait(0); uint8_t st = (inb(0x60) | 2);
    mouse_wait(1); outb(0x64, 0x60); mouse_wait(1); outb(0x60, st); mouse_write(0xF6); mouse_write(0xF4);
}}
'''
with open("kernel.c", "w") as f: f.write(hdr + ",\n".join(rows) + p1)
