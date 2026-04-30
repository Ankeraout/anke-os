section .text

main:
    mov ax, g_kernel_msg_boot
    push cs
    push ax
    call printk
    add sp, 4

    cli
    hlt

section .rodata
align 2
g_kernel_msg_boot:
    db "AnkeOS kernel x86_16 0.1.0 (", __DATE__, " ", __TIME__, ")", 13, 10, 0
