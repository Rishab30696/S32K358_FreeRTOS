/**
 * @file    diagnostics.c
 * @brief   Periodic FreeRTOS task and heap health reporting.
 *
 * The default board output hook is a no-op. Applications can provide a strong
 * board_diagnostics_output() implementation to send lines to UART, RTT,
 * semihosting, or another diagnostic channel.
 */
#include "FreeRTOS.h"
#include "task.h"

#include "diagnostics.h"
#include "board.h"

#define DIAGNOSTICS_PERIOD_MS       ( 5000U )
#define DIAGNOSTICS_STACK_WORDS     ( configMINIMAL_STACK_SIZE * 2U )
#define DIAGNOSTICS_MAX_TASKS       ( 16U )

static char *prvAppendText(char *pcCursor, char *pcEnd, const char *pcText)
{
    while ((pcCursor < pcEnd) && (*pcText != '\0'))
    {
        *pcCursor++ = *pcText++;
    }
    return pcCursor;
}

static char *prvAppendUint(char *pcCursor, char *pcEnd, uint32_t ulValue)
{
    char acDigits[10];
    uint32_t uxIndex = 0U;

    do
    {
        acDigits[uxIndex++] = (char)('0' + (ulValue % 10U));
        ulValue /= 10U;
    } while ((ulValue != 0U) && (uxIndex < sizeof(acDigits)));

    while ((uxIndex != 0U) && (pcCursor < pcEnd))
    {
        *pcCursor++ = acDigits[--uxIndex];
    }
    return pcCursor;
}

static void prvTerminateLine(char *pcCursor, char *pcEnd)
{
    if (pcCursor < pcEnd)
    {
        *pcCursor = '\0';
    }
    else
    {
        pcEnd[-1] = '\0';
    }
}

static const char *prvTaskStateName(eTaskState eState)
{
    switch (eState)
    {
        case eRunning:   return "RUN";
        case eReady:     return "RDY";
        case eBlocked:   return "BLK";
        case eSuspended: return "SUSP";
        case eDeleted:   return "DEL";
        default:         return "INV";
    }
}

static void prvDiagnosticsTask(void *pvParameters)
{
    TaskStatus_t xStatus[DIAGNOSTICS_MAX_TASKS];
    char acLine[128];
    TickType_t xLastWake;

    (void)pvParameters;
    xLastWake = xTaskGetTickCount();

    for (;;)
    {
        UBaseType_t uxTaskCount = uxTaskGetSystemState(
            xStatus, DIAGNOSTICS_MAX_TASKS, NULL);

        char *pcCursor = acLine;
        char *pcEnd = acLine + sizeof(acLine);

        pcCursor = prvAppendText(pcCursor, pcEnd, "DIAG ticks=");
        pcCursor = prvAppendUint(pcCursor, pcEnd,
                                 (uint32_t)xTaskGetTickCount());
        pcCursor = prvAppendText(pcCursor, pcEnd, " heap_free=");
        pcCursor = prvAppendUint(pcCursor, pcEnd,
                                 (uint32_t)xPortGetFreeHeapSize());
        pcCursor = prvAppendText(pcCursor, pcEnd, " heap_min=");
        pcCursor = prvAppendUint(pcCursor, pcEnd,
                                 (uint32_t)xPortGetMinimumEverFreeHeapSize());
        prvTerminateLine(pcCursor, pcEnd);
        board_diagnostics_output(acLine);

        for (UBaseType_t uxIndex = 0U; uxIndex < uxTaskCount; uxIndex++)
        {
            pcCursor = acLine;
            pcCursor = prvAppendText(pcCursor, pcEnd, "TASK name=");
            pcCursor = prvAppendText(pcCursor, pcEnd,
                                     xStatus[uxIndex].pcTaskName);
            pcCursor = prvAppendText(pcCursor, pcEnd, " state=");
            pcCursor = prvAppendText(
                pcCursor, pcEnd,
                prvTaskStateName((eTaskState)xStatus[uxIndex].eCurrentState));
            pcCursor = prvAppendText(pcCursor, pcEnd, " hwm=");
            pcCursor = prvAppendUint(
                pcCursor, pcEnd,
                (uint32_t)uxTaskGetStackHighWaterMark(
                    xStatus[uxIndex].xHandle));
            prvTerminateLine(pcCursor, pcEnd);
            board_diagnostics_output(acLine);
        }

        vTaskDelayUntil(&xLastWake, pdMS_TO_TICKS(DIAGNOSTICS_PERIOD_MS));
    }
}

void diagnostics_init(void)
{
    BaseType_t xResult = xTaskCreate(prvDiagnosticsTask,
                                     "diagnostics",
                                     DIAGNOSTICS_STACK_WORDS,
                                     NULL,
                                     tskIDLE_PRIORITY + 1U,
                                     NULL);
    configASSERT(xResult == pdPASS);
}

void diagnostics_report_assert(const char *pcFile, unsigned long ulLine)
{
    char acLine[128];
    char *pcCursor = acLine;
    char *pcEnd = acLine + sizeof(acLine);

    pcCursor = prvAppendText(pcCursor, pcEnd, "FAULT assert file=");
    pcCursor = prvAppendText(pcCursor, pcEnd,
                             pcFile == NULL ? "<unknown>" : pcFile);
    pcCursor = prvAppendText(pcCursor, pcEnd, " line=");
    pcCursor = prvAppendUint(pcCursor, pcEnd, (uint32_t)ulLine);
    prvTerminateLine(pcCursor, pcEnd);
    board_diagnostics_output(acLine);
}

void diagnostics_report_stack_overflow(TaskHandle_t xTask, const char *pcTaskName)
{
    char acLine[128];
    char *pcCursor = acLine;
    char *pcEnd = acLine + sizeof(acLine);

    (void)xTask;
    pcCursor = prvAppendText(pcCursor, pcEnd,
                             "FAULT stack_overflow task=");
    pcCursor = prvAppendText(pcCursor, pcEnd,
                             pcTaskName == NULL ? "<unknown>" : pcTaskName);
    prvTerminateLine(pcCursor, pcEnd);
    board_diagnostics_output(acLine);
}
