/*
 * GNU ld linker script for NXP S32K388 (Arm Cortex-M7).
 *
 * Memory map (from S32K3xx reference manual / AN14893 "S32K3xx Linker File and
 * Startup Code" and AN13388 "S32K3 Memories Guide"):
 *
 *   0x00000000 - 0x00007FFF   32 KB   ITCM (instruction TCM)
 *   0x20000000 - 0x2000FFFF   64 KB  DTCM (data TCM)
 *   0x00400000 - 0x00BFFFFF    8 MB   Program flash (PFLASH)
 *   0x10000000 - 0x1001FFFF  128 KB   Data flash / EEPROM (DFLASH)
 *   0x20400000 - 0x204BFFFF  768 KB  Shared SRAM
 *
 * The first 4 KiB of PFLASH is reserved for the boot header and the upper
 * 176 KiB for HSE. This image starts at 0x00401000; it does not generate the
 * boot header required for standalone boot on physical hardware.
 *
 * Confirm the flash/HSE layout against the exact S32K388 ordering code and
 * security configuration before programming physical hardware.
 */

ENTRY(Reset_Handler)

MEMORY
{
    ITCM   (rx)  : ORIGIN = 0x00000000, LENGTH = 0x00008000   /*  32 KB  */
    DTCM   (rw)  : ORIGIN = 0x20000000, LENGTH = 0x00010000   /*  64 KB  */
    PFLASH (rx)  : ORIGIN = 0x00401000, LENGTH = 0x007D3000   /* 8 MB - 4 KiB header - 176 KiB HSE */
    DFLASH (r)   : ORIGIN = 0x10000000, LENGTH = 0x00020000   /* 128 KB  */
    SRAM   (rwx) : ORIGIN = 0x20400000, LENGTH = 0x000C0000   /* 768 KB  */
}

/* Highest address of the main stack (grows down from top of SRAM). */
_estack = ORIGIN(SRAM) + LENGTH(SRAM);

/* Minimum stack/heap guards (in bytes) - used by the runtime check below. */
_Min_Stack_Size = 0x00000800;   /* 2 KB main/ISR stack */

SECTIONS
{
    /* The S32K388 boot header occupies PFLASH before this vector table. */
    .isr_vector : ALIGN(1024)
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > PFLASH

    /* ---- Program code and read-only data ------------------------------ */
    .text :
    {
        . = ALIGN(4);
        *(.text)
        *(.text*)
        *(.glue_7)
        *(.glue_7t)
        *(.eh_frame)

        KEEP(*(.init))
        KEEP(*(.fini))

        . = ALIGN(4);
        _etext = .;
    } > PFLASH

    .rodata :
    {
        . = ALIGN(4);
        *(.rodata)
        *(.rodata*)
        . = ALIGN(4);
    } > PFLASH

    /* ARM exception unwind tables (C only project - kept for newlib/libgcc). */
    .ARM.extab :
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > PFLASH

    .ARM :
    {
        __exidx_start = .;
        *(.ARM.exidx*)
        __exidx_end = .;
    } > PFLASH

    /* ---- Initialised data: stored in flash, copied to SRAM at startup -- */
    _sidata = LOADADDR(.data);

    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM AT > PFLASH

    /* ---- Zero-initialised data ---------------------------------------- */
    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        __bss_start__ = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end__ = .;
    } > SRAM

    /* ---- Non-initialised FreeRTOS heap and task stacks are placed in
     *      .bss via the static ucHeap[] array in heap_4.c.  Nothing extra
     *      is required here. ------------------------------------------- */

    .ARM.attributes 0 : { *(.ARM.attributes) }
}

/* Top of stack symbol consumed by the startup code / vector table. */
PROVIDE(__initial_sp = _estack);
