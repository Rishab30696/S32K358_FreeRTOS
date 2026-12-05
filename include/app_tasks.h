/**
 * @file    app_tasks.h
 * @brief   FreeRTOS demo application entry point for the S32K358.
 */
#ifndef APP_TASKS_H
#define APP_TASKS_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Create the demo tasks, queue and software timer.
 *
 * Call from main() after board_init() and before vTaskStartScheduler().
 */
void app_init(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_TASKS_H */
