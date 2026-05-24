/******************************************************************************
 * Linker script for CIU32F003F5Px (Cortex-M0+)
 *
 * Memory layout:
 *   FLASH: 0x00000000, 24KB (0x6000)
 *   SRAM:  0x20000000,  3KB (0x0C00)
 ******************************************************************************/

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 0x00006000
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 0x00000C00
}

_estack = ORIGIN(RAM) + LENGTH(RAM);      /* Top of stack */

/* Heap and stack sizes */
_Min_Heap_Size  = 0;                      /* No heap */
_Min_Stack_Size = 0x400;                  /* 1KB stack */

SECTIONS
{
    /* ---------------------------------------------------------------------------
     * Vector table at the very beginning of FLASH
     * -------------------------------------------------------------------------*/
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* ---------------------------------------------------------------------------
     * Code and const data in FLASH
     * -------------------------------------------------------------------------*/
    .text :
    {
        . = ALIGN(4);
        *(.text)
        *(.text*)
        *(.glue_7)
        *(.glue_7t)

        KEEP(*(.init))
        KEEP(*(.fini))

        . = ALIGN(4);
        _etext = .;
    } > FLASH

    .rodata :
    {
        . = ALIGN(4);
        *(.rodata)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    .ARM.extab :
    {
        . = ALIGN(4);
        *(.ARM.extab* .gnu.linkonce.armextab.*)
        . = ALIGN(4);
    } > FLASH

    .ARM.exidx :
    {
        . = ALIGN(4);
        __exidx_start = .;
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        __exidx_end = .;
        . = ALIGN(4);
    } > FLASH

    .preinit_array :
    {
        . = ALIGN(4);
        PROVIDE_HIDDEN(__preinit_array_start = .);
        KEEP(*(.preinit_array*))
        PROVIDE_HIDDEN(__preinit_array_end = .);
        . = ALIGN(4);
    } > FLASH

    .init_array :
    {
        . = ALIGN(4);
        PROVIDE_HIDDEN(__init_array_start = .);
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array*))
        PROVIDE_HIDDEN(__init_array_end = .);
        . = ALIGN(4);
    } > FLASH

    .fini_array :
    {
        . = ALIGN(4);
        PROVIDE_HIDDEN(__fini_array_start = .);
        KEEP(*(SORT(.fini_array.*)))
        KEEP(*(.fini_array*))
        PROVIDE_HIDDEN(__fini_array_end = .);
        . = ALIGN(4);
    } > FLASH

    /* Used by the startup to initialize .data */
    _sidata = LOADADDR(.data);

    /* ---------------------------------------------------------------------------
     * Initialized data: LMA in FLASH, VMA in RAM
     * -------------------------------------------------------------------------*/
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data*)

        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    /* ---------------------------------------------------------------------------
     * Zero-initialized data in RAM
     * -------------------------------------------------------------------------*/
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss)
        *(.bss*)
        *(COMMON)

        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /* ---------------------------------------------------------------------------
     * Stack and heap: Reserve at end of RAM.
     * The _user_heap_stack section consumes remaining RAM so gc-sections works.
     * -------------------------------------------------------------------------*/
    ._user_heap_stack :
    {
        . = ALIGN(8);
        PROVIDE(end = .);
        PROVIDE(_end = .);
        . = . + _Min_Heap_Size;
        . = . + _Min_Stack_Size;
        . = ALIGN(8);
    } > RAM

    /* Discard anything not explicitly kept */
    /DISCARD/ :
    {
        libc.a ( * )
        libm.a ( * )
        libgcc.a ( * )
    }
}
