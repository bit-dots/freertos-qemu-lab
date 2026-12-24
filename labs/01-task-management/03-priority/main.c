#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "drv_uart.h"


/************************************* private macro define start *****************************/
#define mainDELAY_LOOP_COUNT (1000000)
/************************************* private macro define end   *****************************/

void vTaskFunction(void *pvParameters)
{
    char                  *pcTaskName;
    volatile unsigned long ul; /* volatile to ensure ul is not optimized away. */
    /*
     * The string to print out is passed in via the parameter. Cast this to a
     * character pointer.
     */
    pcTaskName = (char *)pvParameters;
    /* As per most tasks, this task is implemented in an infinite loop. */
    for (;;)
    {
        /* Print out the name of this task. */
        printf("%s\r\n", pcTaskName);
        /* Delay for a period. */
        for (ul = 0; ul < mainDELAY_LOOP_COUNT; ul++)
        {
            /*
             * This loop is just a very crude delay implementation. There is
             * nothing to do in here. Later exercises will replace this crude
             * loop with a proper delay/sleep function.
             */
        }
    }
}

/*
 * Define the strings that will be passed in as the task parameters.
 * These are defined const and not on the stack to ensure they remain valid
 * when the tasks are executing.
 */
static const char *pcTextForTask1 = "Task 1 is running";
static const char *pcTextForTask2 = "Task 2 is running";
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