#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "drv_uart.h"

int main(void)
{
    drv_uart_init();
    printf("Hello FreeRTOS!\r\n");

    // 启动freertos调度器
    vTaskStartScheduler();

    for( ;; )
    {
        // 正常不会运行到这里
    }
    
}