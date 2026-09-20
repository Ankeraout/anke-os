bits 64

extern bootstrap_init
extern main
extern _init
global _start

section .text

_start:
    ; Initialize kernel stack
    mov rsp, s_kernelStackBottom

    ; Initialize kernel
    call bootstrap_init
    call _init

    ; Call main
    jmp main

section .bss
align 8

s_kernelStackTop:
    resb 16384
s_kernelStackBottom:
