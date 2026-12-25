#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "drv_uart.h"



/******************************* private variables define start ******************************/
static const char *pcTextForTask1 = "Task 1 is running";
static const char *pcTextForTask2 = "Task 2 is running";
/******************************* private variables define end *******************************/

/**************************************** global variables define start *****************************************************/
volatile unsigned long ulIdleCycleCount = 0UL; /* Declare a variable that will be incremented by the hook function. */
/**************************************** global variables define end *****************************************************/


/*
 * Idle hook functions MUST be called vApplicationIdleHook(), take no
 * parameters, and return void.
 */
void vApplicationIdleHook(void)
{
    /* This hook function does nothing but increment a counter. */
    ulIdleCycleCount++;
}

void vTaskFunction(void *pvParameters)
{
    char            *pcTaskName;
    const TickType_t xDelay250ms = pdMS_TO_TICKS(250);
    /*
     * The string to print out is passed in via the parameter. Cast this to
     * a character pointer.
     */
    pcTaskName = (char *)pvParameters;
    /* As per most tasks, this task is implemented in an infinite loop. */
    for (;;)
    {
        /*
         * Print out the name of this task AND the number of times
         * ulIdleCycleCount has been incremented.
         */
        printf("%s: %lu\r\n", pcTaskName, ulIdleCycleCount);
        /* Delay for a period of 250 milliseconds. */
        vTaskDelay(xDelay250ms);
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