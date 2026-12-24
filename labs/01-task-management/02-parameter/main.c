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
 * Define the strings that will be passed in as the task parameters. These are
 * defined const and not on the stack used by main() to ensure they remain
 * valid when the tasks are executing.
 */
static const char *pcTextForTask1 = "Task 1 is running";
static const char *pcTextForTask2 = "Task 2 is running";

int main(void)
{
    drv_uart_init();
    /*
     * Variables declared here may no longer exist after starting the FreeRTOS
     * scheduler. Do not attempt to access variables declared on the stack used
     * by main() from tasks.
     */
    /* Create one of the two tasks. */
    xTaskCreate(vTaskFunction,          /* Pointer to the function that
                                          implements the task. */
                "Task 1",               /* Text name for the task. This is to
                                          facilitate debugging only. */
                1000,                   /* Stack depth - small  microcontrollers
                                          will use much less stack than this.*/
                (void *)pcTextForTask1, /* Pass the text to be printed into
                                          the task using the task parameter.*/
                1,                      /* This task will run at priority 1.*/
                NULL);                  /* The task handle is not used in this example. */
    /*
     * Create the other task in exactly the same way. Note this time that
     * multiple tasks are being created from the SAME task implementation
     * (vTaskFunction). Only the value passed in the parameter is different.
     * Two instances of the same task definition are being created.
     */
    xTaskCreate(vTaskFunction,
                "Task 2",
                1000,
                (void *)pcTextForTask2,
                1,
                NULL);
    /* Start the scheduler so the tasks start executing. */
    vTaskStartScheduler();
    /*
     * If all is well main() will not reach here because the scheduler will
     * now be running the created tasks. If main() does reach here then there
     * was not enough heap memory to create either the idle or timer tasks
     * (described later in this book). Chapter 3 provides more information on
     * heap memory management.
     */
    for (;;)
    {
    }
}