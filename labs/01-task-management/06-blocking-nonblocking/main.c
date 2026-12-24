#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "drv_uart.h"

/******************************* private variables define start ******************************/
static const char *pcTextForTask1 = "Continuous task 1 is running";
static const char *pcTextForTask2 = "Continuous task 2 is running";
/******************************* private variables define end *******************************/

/**
 * @brief 连续处理任务
 * @param pvParameters 任务参数
 * @return 无
 */
void vContinuousProcessingTask(void *pvParameters)
{
    char *pcTaskName;
    /*
     * The string to print out is passed in via the parameter. Cast this to a
     * character pointer.
     */
    pcTaskName = (char *)pvParameters;
    /* As per most tasks, this task is implemented in an infinite loop. */
    for (;;)
    {
        /*
         * Print out the name of this task. This task just does this repeatedly
         * without ever blocking or delaying.
         */
        printf("%s\r\n", pcTaskName);
    }
}

/**
 * @brief 周期性处理任务
 * @param pvParameters 任务参数
 * @return 无
 */
void vPeriodicTask(void *pvParameters)
{
    (void)pvParameters;
    TickType_t       xLastWakeTime;
    const TickType_t xDelay3ms = pdMS_TO_TICKS(3);
    /*
     * The xLastWakeTime variable needs to be initialized with the current tick
     * count. Note that this is the only time the variable is explicitly
     * written to. After this xLastWakeTime is managed automatically by the
     * vTaskDelayUntil() API function.
     */
    xLastWakeTime = xTaskGetTickCount();
    /* As per most tasks, this task is implemented in an infinite loop. */
    for (;;)
    {
        /* Print out the name of this task. */
        printf("Periodic task is running\r\n");
        /*
         * The task should execute every 3 milliseconds exactly – see the
         * declaration of xDelay3ms in this function.
         */
        vTaskDelayUntil(&xLastWakeTime, xDelay3ms);
    }
}

int main(void)
{
    drv_uart_init();  // 初始化串口

    /* Create the first continuous processing task with a priority of 1. */
    xTaskCreate(vContinuousProcessingTask, /* Task function. */
                "Continuous task 1",       /* Task name. */
                1000,                      /*Task stack depth*/
                (void *)pcTextForTask1,    /* Task parameters. */
                1,                         /* Task priority. */
                NULL);

    /* Create the second continuous processing task with a priority of 1. */
    xTaskCreate(vContinuousProcessingTask, /* Task function. */
                "Continuous task 2",       /* Task name. */
                1000,                      /*Task stack depth*/
                (void *)pcTextForTask2,    /* Task parameters. */
                1,                         /* Task priority. */
                NULL);

    /* Create the perid processing task with a priority of 2. */
    xTaskCreate(vPeriodicTask,   /* Task function. */
                "Periodic task", /* Task name. */
                1000,            /*Task stack depth*/
                NULL,            /* Task parameters. */
                2,               /* Task priority. */
                NULL);

    /* Start the scheduler. */
    vTaskStartScheduler();
    /* Never reach here. */
    return 0;
}