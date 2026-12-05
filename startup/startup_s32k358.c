/**
 * @file    startup_s32k358.c
 * @brief   Startup code for the NXP S32K358 (Arm Cortex-M7, GCC).
 *
 * Responsibilities:
 *   - Provide the initial vector table (placed at the start of program
 *     flash by the linker script).
 *   - Implement Reset_Handler: copy .data from flash to SRAM, zero .bss,
 *     run SystemInit(), then branch to main().
 *
 * The FreeRTOS exception handlers (SVC/PendSV/SysTick) are supplied by the
 * ARM_CM7 port.  FreeRTOSConfig.h remaps the port's handler names onto the
 * canonical CMSIS names (SVC_Handler, PendSV_Handler, SysTick_Handler) so the
 * vector table below can reference them directly.
 *
 * Peripheral-IRQ entries all default to Default_Handler.  To service a real
 * peripheral interrupt, add a strong handler with the exact name/number from
 * the S32K358 interrupt vector table (reference manual) at that index.
 */
#include <stdint.h>
#include "system_s32k358.h"

/* Symbols defined by the linker script. */
extern uint32_t __initial_sp;   /* top of SRAM (initial MSP)                */
extern uint32_t _sidata;        /* .data load address (in flash)            */
extern uint32_t _sdata;         /* .data start (in SRAM)                    */
extern uint32_t _edata;         /* .data end                                */
extern uint32_t __bss_start__;  /* .bss start                               */
extern uint32_t __bss_end__;    /* .bss end                                 */

/* Number of external (NVIC) interrupt lines. Cortex-M7 supports up to 240.
 * S32K358 exposes its own count; extra unused entries are harmless. */
#define S32K358_IRQ_COUNT   (240U)
#define S32K358_VECTOR_COUNT (16U + S32K358_IRQ_COUNT)

/* Provided by the FreeRTOS ARM_CM7 port (renamed via FreeRTOSConfig.h). */
extern void SVC_Handler(void);
extern void PendSV_Handler(void);
extern void SysTick_Handler(void);

/* Handlers implemented in this file. */
void Reset_Handler(void);
void Default_Handler(void);

/* Weak aliases: any core exception without a dedicated handler traps in
 * Default_Handler so a debugger stops at a single known location. */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));

int main(void);

/* -------------------------------------------------------------------------
 * Vector table.  GNU designators fill every slot with Default_Handler first,
 * then the important entries are overridden.  This is a GCC extension but is
 * well supported by arm-none-eabi-gcc.
 * ---------------------------------------------------------------------- */
__attribute__((section(".isr_vector"), used))
const void * const g_pfnVectors[S32K358_VECTOR_COUNT] =
{
    [0 ... (S32K358_VECTOR_COUNT - 1U)] = (const void *)Default_Handler,

    [0]  = (const void *)&__initial_sp,      /* Initial Main Stack Pointer   */
    [1]  = (const void *)Reset_Handler,      /* Reset                        */
    [2]  = (const void *)NMI_Handler,        /* Non-Maskable Interrupt       */
    [3]  = (const void *)HardFault_Handler,  /* Hard Fault                   */
    [4]  = (const void *)MemManage_Handler,  /* MPU Fault                    */
    [5]  = (const void *)BusFault_Handler,   /* Bus Fault                    */
    [6]  = (const void *)UsageFault_Handler, /* Usage Fault                  */
    [7]  = (const void *)0,                  /* Reserved                     */
    [8]  = (const void *)0,                  /* Reserved                     */
    [9]  = (const void *)0,                  /* Reserved                     */
    [10] = (const void *)0,                  /* Reserved                     */
    [11] = (const void *)SVC_Handler,        /* SVCall      (FreeRTOS port)  */
    [12] = (const void *)DebugMon_Handler,   /* Debug Monitor                */
    [13] = (const void *)0,                  /* Reserved                     */
    [14] = (const void *)PendSV_Handler,     /* PendSV      (FreeRTOS port)  */
    [15] = (const void *)SysTick_Handler,    /* SysTick     (FreeRTOS tick)  */
};

/* -------------------------------------------------------------------------
 * Default handler: trap forever so a debugger can catch unexpected faults.
 * ---------------------------------------------------------------------- */
void Default_Handler(void)
{
    for (;;)
    {
        /* Stay here. Attach a debugger and inspect the stack/LR. */
        __asm volatile ("nop");
    }
}

/* -------------------------------------------------------------------------
 * Reset handler.
 * ---------------------------------------------------------------------- */
void Reset_Handler(void)
{
    /* Copy initialised data from flash (.data load image) into SRAM. */
    const uint32_t *src = &_sidata;
    uint32_t       *dst = &_sdata;
    while (dst < &_edata)
    {
        *dst = *src;
        ++dst;
        ++src;
    }

    /* Zero the .bss section (includes the FreeRTOS heap and kernel state). */
    for (dst = &__bss_start__; dst < &__bss_end__; )
    {
        *dst = 0U;
        ++dst;
    }

    /* Watchdog off, FPU on, VTOR set, clock published. */
    SystemInit();

    /* Enter the application.  main() starts the FreeRTOS scheduler and never
     * returns; the loop below is a safety net. */
    (void)main();

    for (;;)
    {
        __asm volatile ("nop");
    }
}
