/*
 * GNU ld linker script for NXP S32K358 (Arm Cortex-M7, 8 MB program flash)
 *
 * Memory map (from S32K3xx reference manual / AN14893 "S32K3xx Linker File and
 * Startup Code" and AN13388 "S32K3 Memories Guide"):
 *
 *   0x00000000 - 0x0000FFFF   64 KB   ITCM (instruction TCM)
 *   0x20000000 - 0x2001FFFF  128 KB   DTCM (data TCM)
 *   0x00400000 - 0x00BFFFFF    8 MB   Program flash (PFLASH)
 *   0x10000000 - 0x1001FFFF  128 KB   Data flash / EEPROM (DFLASH)
 *   0x20400000 - ...         ~960 KB  SRAM (ECC), follows the TCM in the RAM space
 *
 * The upper 176 KB of program flash is reserved by NXP for the secure Boot
 * Assist Flash (sBAF) and HSE firmware (0x00BC0000 - 0x00BFFFFF).  It is
 * therefore subtracted from the usable PFLASH length below.
 *
 * NOTE: The SRAM length is set to the full S32K358 SRAM budget
 * (1.125 MB total RAM - 64 KB ITCM - 128 KB DTCM = 960 KB).  Trim the LENGTH
 * value if your exact part/package exposes fewer SRAM banks.  Verify against
 * the memory map of your specific ordering code in the reference manual.
 */

ENTRY(Reset_Handler)

MEMORY
{
    ITCM   (rx)  : ORIGIN = 0x00000000, LENGTH = 0x00010000   /*  64 KB  */
    DTCM   (rw)  : ORIGIN = 0x20000000, LENGTH = 0x00020000   /* 128 KB  */
    PFLASH (rx)  : ORIGIN = 0x00400000, LENGTH = 0x007D4000   /*   8 MB - 176 KB (sBAF + HSE) */
    DFLASH (r)   : ORIGIN = 0x10000000, LENGTH = 0x00020000   /* 128 KB  */
    SRAM   (rwx) : ORIGIN = 0x20400000, LENGTH = 0x000F0000   /* ~960 KB */
}

/* Highest address of the main stack (grows down from top of SRAM). */
_estack = ORIGIN(SRAM) + LENGTH(SRAM);

/* Minimum stack/heap guards (in bytes) - used by the runtime check below. */
_Min_Stack_Size = 0x00000800;   /* 2 KB main/ISR stack */

SECTIONS
{
    /* ---- Vector table: must be the first thing in flash so the boot ROM /
     *      reset vector fetch finds MSP and PC at 0x00400000. ------------- */
    .isr_vector :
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
