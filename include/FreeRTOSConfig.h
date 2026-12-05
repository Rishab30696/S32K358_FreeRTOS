/**
 * @file    FreeRTOSConfig.h
 * @brief   FreeRTOS V10.0.1 configuration for the NXP S32K358 (Cortex-M7).
 *
 * Tick source : Cortex-M7 SysTick, clocked from the core clock.
 * Port        : portable/GCC/ARM_CM7/r0p1 (hardware FPU required).
 */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include <stdint.h>
#include <stddef.h>

/* Defined in startup/system_s32k358.c and updated by SystemInit(). */
extern uint32_t SystemCoreClock;

/* Called from configASSERT(). Implemented in main.c. */
extern void vAssertCalled(const char *pcFile, unsigned long ulLine);

/* -------------------------------------------------------------------------
 * Scheduler configuration
 * ---------------------------------------------------------------------- */
#define configUSE_PREEMPTION                    1
#define configUSE_TIME_SLICING                  1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 1
#define configUSE_TICKLESS_IDLE                 0
#define configCPU_CLOCK_HZ                      ( SystemCoreClock )
#define configTICK_RATE_HZ                      ( ( TickType_t ) 1000 )
#define configMAX_PRIORITIES                    ( 7 )
#define configMINIMAL_STACK_SIZE                ( ( uint16_t ) 256 )
#define configMAX_TASK_NAME_LEN                 ( 16 )
#define configUSE_16_BIT_TICKS                  0
#define configIDLE_SHOULD_YIELD                 1
#define configUSE_TASK_NOTIFICATIONS            1
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             1
#define configUSE_COUNTING_SEMAPHORES           1
#define configQUEUE_REGISTRY_SIZE               8
#define configUSE_QUEUE_SETS                    1
#define configUSE_NEWLIB_REENTRANT              0

/* Memory allocation: heap_4.c provides a static pool (no libc malloc). */
#define configSUPPORT_STATIC_ALLOCATION         0
#define configSUPPORT_DYNAMIC_ALLOCATION        1
#define configTOTAL_HEAP_SIZE                   ( ( size_t ) ( 32 * 1024 ) )
#define configAPPLICATION_ALLOCATED_HEAP        0

/* Hook functions. */
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     1
#define configUSE_MALLOC_FAILED_HOOK            1
#define configCHECK_FOR_STACK_OVERFLOW          2
#define configUSE_DAEMON_TASK_STARTUP_HOOK      0

/* Run-time stats / trace. */
#define configGENERATE_RUN_TIME_STATS           0
#define configUSE_TRACE_FACILITY                1
#define configUSE_STATS_FORMATTING_FUNCTIONS    0

/* Software timers. */
#define configUSE_TIMERS                        1
#define configTIMER_TASK_PRIORITY               ( configMAX_PRIORITIES - 1 )
#define configTIMER_QUEUE_LENGTH                10
#define configTIMER_TASK_STACK_DEPTH            ( configMINIMAL_STACK_SIZE )

/* Co-routines are not used. */
#define configUSE_CO_ROUTINES                   0
#define configMAX_CO_ROUTINE_PRIORITIES         ( 2 )

/* -------------------------------------------------------------------------
 * Interrupt priority configuration (Cortex-M7, 4 implemented priority bits).
 *
 * configMAX_SYSCALL_INTERRUPT_PRIORITY is the highest (numerically lowest)
 * priority from which FreeRTOS "FromISR" APIs may be called.  Any ISR that
 * calls a FreeRTOS API must run at this priority or a lower one (numerically
 * higher).  Raise configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY (lower number)
 * to allow higher-priority ISRs to use the RTOS API.
 * ---------------------------------------------------------------------- */
#define configPRIO_BITS                                 4
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY         15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY    5

#define configKERNEL_INTERRUPT_PRIORITY \
    ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )
#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
    ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )

/* -------------------------------------------------------------------------
 * Assertion handling.
 * ---------------------------------------------------------------------- */
#ifndef configASSERT
    #define configASSERT( x ) \
        do { if ( ( x ) == 0 ) { vAssertCalled( __FILE__, __LINE__ ); } } while ( 0 )
#endif

/* -------------------------------------------------------------------------
 * Map the FreeRTOS port exception handlers onto the CMSIS vector names used
 * by startup_s32k358.c.
 * ---------------------------------------------------------------------- */
#define vPortSVCHandler                         SVC_Handler
#define xPortPendSVHandler                      PendSV_Handler
#define xPortSysTickHandler                     SysTick_Handler

/* -------------------------------------------------------------------------
 * Optional FreeRTOS API inclusion.
 * ---------------------------------------------------------------------- */
#define INCLUDE_vTaskPrioritySet                1
#define INCLUDE_uxTaskPriorityGet               1
#define INCLUDE_vTaskDelete                     1
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_vTaskDelayUntil                 1
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_xTaskGetSchedulerState          1
#define INCLUDE_xTaskGetCurrentTaskHandle       1
#define INCLUDE_uxTaskGetStackHighWaterMark     1
#define INCLUDE_xTaskGetIdleTaskHandle          1
#define INCLUDE_eTaskGetState                   1
#define INCLUDE_xTimerPendFunctionCall          1
#define INCLUDE_xTaskAbortDelay                 1
#define INCLUDE_xTaskGetHandle                  1
#define INCLUDE_xQueueGetMutexHolder            1

#endif /* FREERTOS_CONFIG_H */
