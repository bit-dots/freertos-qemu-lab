# 06-blocking-nonblocking

混合阻塞与非阻塞任务：两个忙等任务（从不阻塞）持续占用 CPU，一个周期任务（`vTaskDelayUntil`）每 3ms 抢占一次。

## 预期现象

`Continuous task 1/2 is running` 大量刷屏，每隔约 3ms 穿插一条 `Periodic task is running`；两个连续任务之间会字符交错。

## 涉及 API

- `xTaskCreate()`：创建任务
- `vTaskDelayUntil()`：绝对延时，让周期任务阻塞
- `xTaskGetTickCount()`：初始化 `xLastWakeTime`
- `pdMS_TO_TICKS()`：毫秒换算为 tick

## 小结

- 忙等任务（非阻塞）从不主动让出 CPU，会持续占用处理器
- 周期任务（阻塞）仅在需要时运行，其余时间让出 CPU
- 混合后：高优先级周期任务每 3ms 抢占一次，其余时间被忙等任务填满，系统几乎无空闲