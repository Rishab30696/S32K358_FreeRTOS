/**
 * @file    app_tasks.c
 * @brief   Minimal FreeRTOS demo: a producer/consumer queue pair, a 250 ms
 *          periodic task, a software timer, and the mandatory kernel hooks.
 *
 * This exercises the parts of the kernel most sensitive to a correct port:
 *   - context switching (queue block/wake)        -> producer / consumer
 *   - SysTick-driven periodic unblocking          -> vTaskDelayUntil
 *   - software timer daemon                       -> heartbeat timer
 *   - tick interrupt hook                         -> vApplicationTickHook
 */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "timers.h"

#include "app_tasks.h"
#include "board.h"
#include "diagnostics.h"

/* Demo tuning. */
#define DEMO_PRODUCER_PERIOD_MS   ( 250U )
#define DEMO_HEARTBEAT_MS         ( 1000U )
#define DEMO_QUEUE_LENGTH         ( 8U )

/* Task priorities (idle = 0, configMAX_PRIORITIES - 1 = highest). */
#define PRIO_PRODUCER             ( tskIDLE_PRIORITY + 2U )
#define PRIO_CONSUMER             ( tskIDLE_PRIORITY + 3U )

#define DEMO_STACK_WORDS          ( configMINIMAL_STACK_SIZE * 2U )

/* Module state. */
static QueueHandle_t    xDemoQueue   = NULL;
static TimerHandle_t    xHeartbeat   = NULL;
static volatile uint32_t ulTickCount = 0U;

/* -------------------------------------------------------------------------
 * Tasks
 * ---------------------------------------------------------------------- */

/**
 * @brief Produce an incrementing 32-bit counter into the demo queue.
 */
static void prvProducerTask(void *pvParameters)
{
    (void)pvParameters;
    uint32_t ulCounter = 0U;
    TickType_t xLastWake = xTaskGetTickCount();

    for (;;)
    {
        ulCounter++;
        /* Non-blocking send: drop the sample if the consumer is behind so the
         * producer keeps a fixed cadence. */
        (void)xQueueSend(xDemoQueue, &ulCounter, 0U);

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(DEMO_PRODUCER_PERIOD_MS));
    }
}

/**
 * @brief Consume counter values from the queue and toggle the LED.
 */
static void prvConsumerTask(void *pvParameters)
{
    (void)pvParameters;
    uint32_t ulValue = 0U;

    for (;;)
    {
        if (xQueueReceive(xDemoQueue, &ulValue, portMAX_DELAY) == pdPASS)
        {
            (void)ulValue;      /* In a real app: process the sample here. */
            board_led_toggle();
        }
    }
}

/* -------------------------------------------------------------------------
 * Software timer callback (runs in the timer service task, not an ISR).
 * ---------------------------------------------------------------------- */
static void prvHeartbeatCallback(TimerHandle_t xTimer)
{
    (void)xTimer;
    board_led_toggle();
}

/* -------------------------------------------------------------------------
 * Public API
 * ---------------------------------------------------------------------- */
void app_init(void)
{
    BaseType_t xResult;

    xDemoQueue = xQueueCreate(DEMO_QUEUE_LENGTH, sizeof(uint32_t));
    configASSERT(xDemoQueue != NULL);

    xResult = xTaskCreate(prvProducerTask, "producer", DEMO_STACK_WORDS,
                          NULL, PRIO_PRODUCER, NULL);
    configASSERT(xResult == pdPASS);

    xResult = xTaskCreate(prvConsumerTask, "consumer", DEMO_STACK_WORDS,
                          NULL, PRIO_CONSUMER, NULL);
    configASSERT(xResult == pdPASS);

    xHeartbeat = xTimerCreate("heartbeat",
                              pdMS_TO_TICKS(DEMO_HEARTBEAT_MS),
                              pdTRUE,          /* auto-reload          */
                              NULL,
                              prvHeartbeatCallback);
    configASSERT(xHeartbeat != NULL);

    xResult = xTimerStart(xHeartbeat, 0U);
    configASSERT(xResult == pdPASS);

    /* Create the periodic runtime diagnostics task after demo resources. */
    diagnostics_init();
}

/* -------------------------------------------------------------------------
 * Kernel hook functions required by FreeRTOSConfig.h.
 * ---------------------------------------------------------------------- */

void vApplicationTickHook(void)
{
    /* Runs from the SysTick ISR: keep it short, no blocking calls. */
    ulTickCount++;
}

void vApplicationMallocFailedHook(void)
{
    /* pvPortMalloc() returned NULL: heap exhausted. Trap for inspection. */
    taskDISABLE_INTERRUPTS();
    board_assert_halt(__FILE__, __LINE__);
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    diagnostics_report_stack_overflow(xTask, pcTaskName);
    taskDISABLE_INTERRUPTS();
    board_assert_halt(__FILE__, __LINE__);
}
