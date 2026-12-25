# 07-idle-task-hook

通过 `vApplicationIdleHook()` 统计空闲任务被调用的次数，直观观察空闲任务只在其他任务都阻塞时才运行。

## 预期现象

`Task 1 is running: N` 与 `Task 2 is running: N` 交替打印，且计数 N 快速增长——两个任务各自阻塞 250ms 的间隙里，空闲任务反复运行并递增计数。

## 涉及 API

- `vApplicationIdleHook()`：空闲任务钩子，每次空闲任务运行时被内核调用
- `xTaskCreate()`：创建任务
- `vTaskDelay()`：相对延时，让任务进入阻塞态
- `pdMS_TO_TICKS()`：毫秒换算为 tick

## 小结

- 空闲任务优先级 0（最低），仅在没有任何就绪任务时运行
- `configUSE_IDLE_HOOK` 须设为 1，且须提供 `vApplicationIdleHook()` 定义；本 lab 提供强定义，覆盖 runtime 层的 weak 空实现
- 计数越大，说明任务阻塞间隙里空闲任务运行得越多，即系统越空闲
- `ulIdleCycleCount` 是共享变量：idle hook 写、两个任务读，属「单写多读」，计数不会丢失，但读者可能读到略旧的值