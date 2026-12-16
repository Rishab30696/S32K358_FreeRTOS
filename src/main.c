/**
 * @file    main.c
 * @brief   Entry point for the NXP S32K388 + FreeRTOS demo.
 *
 * Boot flow:
 *   Reset_Handler (startup_s32k388.c)
 *     -> SystemInit()            (watchdog off, FPU on, VTOR)
 *     -> main()                  (this file)
 *          -> board_init()
 *          -> app_init()          (create tasks / queue / timer)
 *          -> vTaskStartScheduler()   (never returns)
 */
#include "FreeRTOS.h"
#include "task.h"

#include "board.h"
#include "app_tasks.h"
#include "diagnostics.h"

/**
 * @brief FreeRTOS assertion trap.
 *
 * Referenced by configASSERT() in FreeRTOSConfig.h. Disables interrupts and
 * hands control to the board halt handler so a debugger can inspect the call
 * stack at the failing check.
 */
void vAssertCalled(const char *pcFile, unsigned long ulLine)
{
    taskDISABLE_INTERRUPTS();
    diagnostics_report_assert(pcFile, ulLine);
    board_assert_halt(pcFile, ulLine);
    for (;;)
    {
        __asm volatile ("nop");
    }
}

int main(void)
{
    /* Board-level bring-up (no-op until real hardware hooks are provided). */
    board_init();

    /* Create the demo tasks, queue and software timer. */
    app_init();

    /* Start the scheduler. Unless tickless idle is enabled this never
     * returns; execution continues in the first task. */
    vTaskStartScheduler();

    /* Reached only if the scheduler could not start (out of heap). */
    for (;;)
    {
        __asm volatile ("nop");
    }
}
