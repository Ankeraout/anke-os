section .text
_start:
    cli

    mov ax, cs
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, g_kernel_stackBottom
    
    jmp main
