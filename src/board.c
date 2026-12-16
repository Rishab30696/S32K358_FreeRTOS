/**
 * @file    board.c
 * @brief   Weak board-support hooks for the S32K388 FreeRTOS demo.
 *
 * Override any of these with strong definitions once the NXP Real-Time
 * Drivers (RTD) are integrated.  For example, to drive a real GPIO LED:
 *
 *     #include "Siul2_Dio_Ip.h"
 *     void board_led_toggle(void)
 *     {
 *         static uint8_t level = 0U;
 *         level ^= 1U;
 *         Siul2_Dio_Ip_WritePin(LED_PORT, LED_PIN, level);
 *     }
 *
 * Until then these are deliberate no-ops so the kernel and demo tasks run
 * unchanged on a board, simulator, or in a bring-up image.
 */
#include "board.h"

/* Weak: no hardware initialisation by default. */
__attribute__((weak)) void board_init(void)
{
    /* Intentionally empty. */
}

/* Weak: no visible LED by default. */
__attribute__((weak)) void board_led_toggle(void)
{
    /* Intentionally empty. */
}

/* Weak default assertion trap: stop the core and wait for a debugger. */
__attribute__((weak)) void board_assert_halt(const char *file, unsigned long line)
{
    (void)file;
    (void)line;
    for (;;)
    {
        __asm volatile ("nop");
    }
}

/* Weak: diagnostics can be observed through the debugger or a board override. */
__attribute__((weak)) void board_diagnostics_output(const char *line)
{
    (void)line;
}
