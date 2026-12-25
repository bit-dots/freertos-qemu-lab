#include "FreeRTOS.h"
#include "task.h"


/**
 * @brief 空闲任务钩子函数
 *        默认空实现：configUSE_IDLE_HOOK 开启后，
 *        未提供强定义的 lab 链接到此，行为不变；
 */
__attribute__((weak)) void vApplicationIdleHook(void)
{
}