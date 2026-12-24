#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "drv_uart.h"

/******************************* private variables define start ******************************/
static const char *pcTextForTask1 = "Task 1 is running";
static const char *pcTextForTask2 = "Task 2 is running";
/******************************* private variables define end *******************************/

void vTaskFunction(void *pvParameters)
{
    char      *pcTaskName;
    TickType_t xLastWakeTime;
    /*
     * The string to print out is passed in via the parameter. Cast this to a
     * character pointer.
     */
    pcTaskName = (char *)pvParameters;
    /*
     * The xLastWakeTime variable needs to be initialized with the current tick
     * count. Note that this is the only time the variable is written to
     * explicitly. After this xLastWakeTime is automatically updated within
     * vTaskDelayUntil().
     */
    xLastWakeTime = xTaskGetTickCount();
    /* As per most tasks, this task is implemented in an infinite loop. */
    for (;;)
    {
        /* Print out the name of this task. */
        printf("%s\r\n", pcTaskName);
        /*
         * This task should execute every 250 milliseconds exactly. As per
         * the vTaskDelay() function, time is measured in ticks, and the
         * pdMS_TO_TICKS() macro is used to convert milliseconds into ticks.
         * xLastWakeTime is automatically updated within vTaskDelayUntil(), so
         * is not explicitly updated by the task.
         */
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(250));
    }
}

int main(void)
{
    drv_uart_init();
    /* Create the first task with a priority of 1. */
    xTaskCreate(vTaskFunction,          /* Task Function */
                "Task 1",               /* Task Name */
                1000,                   /* Task Stack Depth */
                (void *)pcTextForTask1, /* Task Parameter */
                1,                      /* Task Priority */
                NULL);
    /* Create the second task at a higher priority of 2. */
    xTaskCreate(vTaskFunction,          /* Task Function */
                "Task 2",               /* Task Name */
                1000,                   /* Task Stack Depth */
                (void *)pcTextForTask2, /* Task Parameter */
                2,                      /* Task Priority */
                NULL);
    /* Start the scheduler so the tasks start executing. */
    vTaskStartScheduler();
    /* Will not reach here. */
    return 0;
}