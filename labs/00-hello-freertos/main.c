#include "FreeRTOS.h"
#include "task.h"

int main(void)
{
    // 启动freertos调度器
    vTaskStartScheduler();

    for( ;; )
    {
        // 正常不会运行到这里
    }
    
}