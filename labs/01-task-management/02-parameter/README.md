# 02-parameter

通过 `pvParameters` 向任务传参，用同一任务函数创建多个实例。

## 预期现象

`Task 1 is running` 与 `Task 2 is running` 交替打印，任务名来自创建时传入的参数。

## 涉及 API

- `xTaskCreate()`：第 4 个参数 `pvParameters` 传给任务函数
- `vTaskStartScheduler()`：启动调度器

## 小结

- 任务内把 `pvParameters` cast 回实际类型再使用
- 同一任务函数可创建多个实例，靠参数区分各自行为