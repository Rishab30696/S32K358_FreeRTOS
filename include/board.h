/**
 * @file    board.h
 * @brief   Board-support hooks for the S32K358 FreeRTOS demo.
 *
 * These are intentionally minimal and implemented as weak no-ops so the
 * project builds and runs with no external SDK.  Provide strong definitions
 * to wire up real hardware, e.g. an LED via the NXP Real-Time Drivers
 * (Siul2_Dio) or a debug UART (Lpuart_Uart).
 */
#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** One-time board bring-up, called from main() before the scheduler starts. */
void board_init(void);

/** Toggle the user LED (weak no-op by default). */
void board_led_toggle(void);

/** Report a FreeRTOS assertion failure (weak: busy-loops by default). */
void board_assert_halt(const char *file, unsigned long line);

/** Write one NUL-terminated diagnostics line (weak: no-op by default). */
void board_diagnostics_output(const char *line);

#ifdef __cplusplus
}
#endif

#endif /* BOARD_H */
