# 05-absolute-delay

用 `vTaskDelayUntil` 实现绝对延时，让任务以精确的固定周期执行。

## 预期现象

`Task 1 is running` 与 `Task 2 is running` 交替打印，每 250ms 一个周期，无字符交错。

## 涉及 API

- `vTaskDelayUntil()`：绝对延时，以固定 tick 为基准保持精确周期
- `xTaskGetTickCount()`：获取当前 tick 计数，用于初始化 `xLastWakeTime`
- `pdMS_TO_TICKS()`：把毫秒换算为 tick 数
- `xTaskCreate()`：创建任务

## 小结

- 相对延时（04-relative-delay）从调用时刻起算，周期随执行耗时漂移
- 绝对延时以固定 tick 为基准，自动补偿执行耗时，保持精确周期
- `xLastWakeTime` 只需初始化一次，之后由 `vTaskDelayUntil` 自动更新