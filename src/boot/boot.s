section .multiboot

MBALIGN  equ 1 << 0
MEMINFO  equ 1 << 1
FLAGS    equ MBALIGN | MEMINFO
MAGIC    equ 0x1BADB002
CHECKSUM equ -(MAGIC + FLAGS)

align 4
dd MAGIC
dd FLAGS
dd CHECKSUM

section .text

global start

extern kernel_main

start:
    cli
    mov esp, stack_top
    push ebx
    push eax
    call kernel_main

halt_loop:
    cli
    hlt
    jmp halt_loop

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:
