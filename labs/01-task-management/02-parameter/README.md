# 02-create-with-parameter

通过 `pvParameters` 向任务传参，复用同一任务函数创建多个实例。

## 关键知识点

- `xTaskCreate` 第 4 个参数传给任务函数，任务内 cast 回实际类型
- 同一任务函数可创建多实例，靠参数区分