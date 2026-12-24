# 01-create

用 `xTaskCreate` 创建两个同优先级任务，观察任务并发执行与共享资源竞争。

## 预期现象

`Task 1 is running` 与 `Task 2 is running` 交替打印；因两个任务并发抢 UART，输出会出现字符交错（如 `TTask...`）。

## 涉及 API

- `xTaskCreate()`：创建任务（函数、名字、栈深度、参数、优先级、句柄）
- `vTaskStartScheduler()`：启动调度器

## 小结

- 任务 = 函数 + 独立栈 + TCB，典型形态是无限循环，不能 return
- 忙等循环（`mainDELAY_LOOP_COUNT`）是粗糙延时，应改用 `vTaskDelay`
- 交错根因：两任务并发抢 UART，`printf` 非原子，需互斥量保护