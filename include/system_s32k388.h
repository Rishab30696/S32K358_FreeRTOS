/**
 * @file    system_s32k388.h
 * @brief   Minimal system/clock support for the NXP S32K388 (Cortex-M7).
 *
 * This is a bring-up layer only.  It does NOT configure the PLL/clock tree.
 * After reset the S32K388 runs from the 48 MHz Fast Internal RC (FIRC)
 * oscillator.
 * For production timing, replace SystemInit() with the NXP Real-Time Drivers
 * (Clock_Ip / Mcu) initialisation and make sure SystemCoreClock is updated to
 * the resulting core clock so the FreeRTOS SysTick reload is correct.
 */
#ifndef SYSTEM_S32K388_H
#define SYSTEM_S32K388_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Current core (HCLK) clock in Hz, used by SysTick / FreeRTOS.
 *
 * Defaults to the FIRC reset clock. Update this once real clock
 * initialisation is added.
 */
extern uint32_t SystemCoreClock;

/**
 * @brief System initialisation called from Reset_Handler before main().
 *
 * Disables the software watchdog (SWT) so a bare-metal/RTOS image is not
 * reset, and publishes the current core clock in SystemCoreClock.
 *
 * @note  The SWT disable sequence should be re-validated against the
 *        reference manual for your exact S32K388 ordering code.
 */
void SystemInit(void);

#ifdef __cplusplus
}
#endif

#endif /* SYSTEM_S32K388_H */
