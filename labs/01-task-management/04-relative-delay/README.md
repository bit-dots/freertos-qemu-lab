# 04-relative-delay

用 `vTaskDelay` 实现相对延时，替代忙等循环；高优先级任务阻塞时，低优先级任务得以运行。

## 预期现象

`Task 1 is running` 与 `Task 2 is running` 交替打印（约每 250ms 一次），无字符交错——任一时刻只有一个任务处于就绪态。

## 涉及 API

- `vTaskDelay()`：相对延时，让任务从调用时刻起阻塞 N tick
- `pdMS_TO_TICKS()`：把毫秒换算为 tick 数（基于 `configTICK_RATE_HZ`）
- `xTaskCreate()`：创建任务

## 小结

- 忙等循环占着 CPU 不放 → 低优先级任务饿死（见 03-priority）
- `vTaskDelay` 让任务阻塞、让出 CPU → 低优先级任务得以运行
- 相对延时从调用时刻起算：实际周期 = 执行耗时 + 延时值，会随执行耗时漂移