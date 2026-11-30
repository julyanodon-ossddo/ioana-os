# Ioana OS — Zero-Trust Defensive Security Operating System

**CEO & Fondator:** Julyano Don  
**Arhitectură:** x86 Bare-Metal Kernel (C & NASM Assembly)  
**Principii:** Defensive Security / Blue Team / Mendeleev Periodic Architecture & Multiplication Security Matrix

---

## Istoricul Versiunilor (`Versions/`)

1. **`v3.0-CLI-Hardened` (`ioana-sec.iso`)**
   * Kernel pe 32-biți cu GDT, IDT, Hardware Timer (100Hz) și Paging MMU (`CR0.PG`).
   * Separare a privilegiilor **Ring 0 / Ring 3 (TSS + Syscalls `INT 0x80`)**.
   * Monitor Anti-Rootkit (`integrity` cu hash FNV-1a), PCI Hardware Scanner (`hwscan`) și seif volatil criptat în RAM (`write`, `read`, `wipe`).

2. **`v5.1-GUI-Mendeleev` (`ioana-v5-mendeleev.iso`)**
   * Interfață grafică HD (`1024x768x32 TrueColor`) organizată după **Tabelul Periodic al lui Mendeleev** și **Matricea Tablei Înmulțirii de Securitate**.

3. **`v6.0-Storage-Edition` (`ioana-v6-storage.iso`)**
   * Driver hardware **ATA PIO** (`0x1F0`) pentru citire/scriere directă de sectoare fizice de 512 bytes pe disc.

4. **`v7.0-IOANAFS-Edition` (`ioana-v7-ioanafs.iso`)**
   * Sistem de fișiere propriu persistent (**`IOANAFS`**) cu export automat pentru chei criptografice (`KEY.DAT`) și rapoarte de audit (`AUDIT.LOG`).

5. **`v8.0-Hybrid-Mouse-Shell` (`ioana-v8-hybrid.iso`)**
   * Driver hardware **Mouse PS/2** cu cursor grafic și **Terminal Hibrid** integrat în desktop.

6. **`v9.0-RTC-Editor-Edition` (`ioana-v9-rtc-editor.iso`)**
   * Ceas hardware live din placa de bază (**CMOS RTC**) și editor persistent multi-fișier (`NOTE`, `CAT`, `LS`).

7. **`v10.0-Login-Security-Edition` (`ioana-v10-auth.iso`)**
   * Ecran de autentificare la pornire (**Secure Boot Login Gate**, parolă implicită: `a`), protecție anti-brute-force și blocare instantanee (`LOCK`).

---

## Cum se rulează în QEMU (Linux)

```bash
cd Versions/v10.0-Login-Security-Edition
dd if=/dev/zero of=ioana-v10-disk.img bs=1M count=64
qemu-system-i386 -cdrom ioana-v10-auth.iso -drive file=ioana-v10-disk.img,format=raw -vga std
```
