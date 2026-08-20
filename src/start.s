    .section .text.start, "ax", %progbits
    .arm
    .global _start
    .type _start, %function

_start:
    ldr sp, =__stack_top__

    /* IRQs off, supervisor mode. */
    mov r0, #0xD3
    msr cpsr_c, r0

    /* Clear BSS. */
    ldr r0, =__bss_start__
    ldr r1, =__bss_end__
    mov r2, #0
1:
    cmp r0, r1
    strlo r2, [r0], #4
    blo 1b

    bl main

2:
    b 2b

    .size _start, .-_start
