MBALIGN  equ 1 << 0
MEMINFO  equ 1 << 1
VIDMODE  equ 1 << 2
FLAGS    equ MBALIGN | MEMINFO | VIDMODE
MAGIC    equ 0x1BADB002
CHECKSUM equ -(MAGIC + FLAGS)

section .multiboot
align 4
    dd MAGIC
    dd FLAGS
    dd CHECKSUM
    dd 0, 0, 0, 0, 0
    dd 0        ; 0 = Mod Grafic Linear Framebuffer!
    dd 1024     ; Latime HD (1024 px)
    dd 768      ; Inaltime HD (768 px)
    dd 32       ; 32-bit TrueColor (RGBA)

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:

section .text
global _start
extern kmain
_start:
    mov esp, stack_top
    push ebx    ; Pointer catre structura Multiboot (contine adresa Framebuffer-ului)
    call kmain
    cli
.hang:
    hlt
    jmp .hang
