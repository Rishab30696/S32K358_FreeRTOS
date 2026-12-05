/**
 * @file    system_s32k358.c
 * @brief   Minimal system/clock bring-up for the NXP S32K358 (Cortex-M7).
 */
#include "system_s32k358.h"

/* -------------------------------------------------------------------------
 * Private register definitions (avoids a dependency on the full NXP SDK).
 * ---------------------------------------------------------------------- */

/* Fast Internal RC (FIRC) frequency on S32K3xx family.
 * VERIFY against the S32K358 reference manual / datasheet for your part;
 * this is the reset clock the core runs from before any PLL configuration. */
#define S32K358_FIRC_HZ         (16000000UL)

/* Core/AIPS slow clock divider at reset (RCU). On S32K3 the reset core clock
 * is FIRC divided by a fixed value; this assumes the reset divider is 1. */
#define S32K358_RESET_CORE_HZ   (S32K358_FIRC_HZ)

/* Software Watchdog Timer (SWT) - S32K3xx peripheral base and registers.
 *   SWT_CR : control register
 *   SWT_SR : service register (also used for the unlock sequence)
 * See S32K3xx reference manual, "SWT" chapter. */
#define SWT_BASE_ADDR           (0x40270000UL)
#define SWT_CR                  (*(volatile uint32_t *)(SWT_BASE_ADDR + 0x00UL))
#define SWT_SR                  (*(volatile uint32_t *)(SWT_BASE_ADDR + 0x04UL))

/* Unlock keys for the SWT service register. */
#define SWT_UNLOCK_KEY1         (0xC520UL)
#define SWT_UNLOCK_KEY2         (0xD928UL)

/* Control value with the Watchdog ENable bit (WEN, bit0) cleared.
 * 0xFF000012 keeps the reset defaults for the surrounding fields while
 * clearing WEN, i.e. the counter stops and cannot trigger a reset. */
#define SWT_CR_DISABLE          (0xFF000012UL)

/* Cortex-M7 System Control Block VTOR (vector table offset). */
#define SCB_VTOR                (*(volatile uint32_t *)(0xE000ED08UL))
/* Cortex-M7 Coprocessor Access Control Register (enable CP10/CP11 = FPU). */
#define SCB_CPACR               (*(volatile uint32_t *)(0xE000ED88UL))

/* -------------------------------------------------------------------------
 * Public data
 * ---------------------------------------------------------------------- */
uint32_t SystemCoreClock = S32K358_RESET_CORE_HZ;

/* -------------------------------------------------------------------------
 * Private helpers
 * ---------------------------------------------------------------------- */

/**
 * @brief Stop the Software Watchdog Timer so the RTOS image is not reset.
 *
 * Writes the two unlock keys to SWT_SR, then writes SWT_CR with WEN = 0.
 * The CR write must follow the unlock within the peripheral's timing window.
 */
static void swt_disable(void)
{
    /* Unlock sequence: two magic values written back-to-back to SWT_SR. */
    SWT_SR = SWT_UNLOCK_KEY1;   /* unlock step 1                            */
    SWT_SR = SWT_UNLOCK_KEY2;   /* unlock step 2                            */
    SWT_CR = SWT_CR_DISABLE;    /* WEN = 0: watchdog disabled               */
}

/**
 * @brief Enable the Cortex-M7 double-precision FPU (CP10/CP11 full access).
 *
 * The FreeRTOS ARM_CM7 port is compiled for hardware floating point, so the
 * FPU must be on before any task that uses the VFP runs.
 */
static void fpu_enable(void)
{
    SCB_CPACR |= (0xFUL << 20UL);   /* CP10/CP11: full access (bits 20..23)*/
    __asm volatile ("dsb");
    __asm volatile ("isb");
}

/* -------------------------------------------------------------------------
 * Public functions
 * ---------------------------------------------------------------------- */

void SystemInit(void)
{
    /* Keep the vector table pointing at the image in program flash. The
     * boot ROM fetches the initial MSP/PC from flash, but VTOR must be set
     * explicitly so exceptions use our table once we leave the ROM. */
    SCB_VTOR = (uint32_t)0x00400000UL;

    /* Turn the watchdog off before it can reset the application. */
    swt_disable();

    /* Enable the hardware FPU. */
    fpu_enable();

    /* Publish the reset (FIRC) core clock. Replace with real clock-tree
     * initialisation for accurate SysTick timing at higher frequencies. */
    SystemCoreClock = S32K358_RESET_CORE_HZ;

    __asm volatile ("dsb");
    __asm volatile ("isb");
}
