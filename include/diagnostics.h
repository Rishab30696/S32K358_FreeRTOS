/**
 * @file    diagnostics.h
 * @brief   FreeRTOS runtime diagnostics and fault reporting.
 */
#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H

#include "FreeRTOS.h"
#include "task.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Create the periodic diagnostics task. Call before starting the scheduler. */
void diagnostics_init(void);

/** Report an assertion failure with source location. */
void diagnostics_report_assert(const char *pcFile, unsigned long ulLine);

/** Report a task stack overflow. */
void diagnostics_report_stack_overflow(TaskHandle_t xTask, const char *pcTaskName);

#ifdef __cplusplus
}
#endif

#endif /* DIAGNOSTICS_H */
