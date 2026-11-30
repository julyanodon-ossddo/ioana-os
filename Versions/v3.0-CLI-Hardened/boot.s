section .multiboot
    dd 0x1BADB002
    dd 0x00
    dd - (0x1BADB002 + 0x00)
section .text
global start, gdt_flush, tss_flush, idt_load, irq0_stub, irq1_stub, isr_default, isr_gpf, isr_page_fault, isr_syscall, enable_paging, enter_ring3
extern kmain, irq0_handler, irq1_handler, kernel_panic, gpf_handler, page_fault_handler, syscall_handler, user_sandbox_main
start:
    cli
    mov esp, stack_space
    call kmain
    cli
    hlt
gdt_flush:
    mov eax, [esp+4]
    lgdt [eax]
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    jmp 0x08:.flush
.flush:
    ret
tss_flush:
    mov ax, 0x2B
    ltr ax
    ret
idt_load:
    mov eax, [esp+4]
    lidt [eax]
    ret
enable_paging:
    mov eax, [esp+4]
    mov cr3, eax
    mov eax, cr0
    or eax, 0x80000000
    mov cr0, eax
    ret
irq0_stub:
    pusha
    call irq0_handler
    popa
    iret
irq1_stub:
    pusha
    call irq1_handler
    popa
    iret
isr_gpf:
    cli
    call gpf_handler
    hlt
isr_page_fault:
    cli
    call page_fault_handler
    hlt
isr_default:
    cli
    call kernel_panic
    hlt
isr_syscall:
    push ebx
    push eax
    call syscall_handler
    add esp, 8
    iret
enter_ring3:
    cli
    mov ax, 0x23
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov eax, user_stack_top
    push 0x23
    push eax
    pushf
    pop eax
    or eax, 0x200
    push eax
    push 0x1B
    push user_sandbox_main
    iret
section .bss
resb 16384
stack_space:
resb 8192
user_stack_top:
