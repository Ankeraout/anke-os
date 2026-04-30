bits 16
cpu 8086

%include "kernel/config.inc"

times C_KERNEL_OFFSET-($-$$) nop

; Must be included first
%include "kernel/entry.inc"

%include "kernel/a20.inc"
%include "kernel/critical_section.inc"
%include "kernel/irq.inc"
%include "kernel/isr.inc"
%include "kernel/list.inc"
%include "kernel/main.inc"
%include "kernel/mm.inc"
%include "kernel/printk.inc"
%include "kernel/stdlib.inc"
%include "kernel/string.inc"
%include "kernel/task.inc"

section .bss
align 2, resb 1
g_kernel_stackTop:
    resb C_KERNEL_STACK_SIZE
g_kernel_stackBottom:
g_kernel_end:
