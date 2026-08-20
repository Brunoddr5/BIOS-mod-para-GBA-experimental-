OUTPUT_FORMAT("elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_start)

MEMORY
{
    ROM (rx)  : ORIGIN = 0x08000000, LENGTH = 32M
    EWRAM (rwx): ORIGIN = 0x02000000, LENGTH = 256K
    IWRAM (rwx): ORIGIN = 0x03000000, LENGTH = 32K
}

SECTIONS
{
    .text : ALIGN(4)
    {
        KEEP(*(.text.start))
        *(.text*)
        *(.rodata*)
    } > ROM

    .data : ALIGN(4)
    {
        *(.data*)
    } > EWRAM AT > ROM

    .bss (NOLOAD) : ALIGN(4)
    {
        __bss_start__ = .;
        *(.bss*)
        *(COMMON)
        __bss_end__ = .;
    } > EWRAM

    __stack_top__ = ORIGIN(IWRAM) + LENGTH(IWRAM) - 4;
}
