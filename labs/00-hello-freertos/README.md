# 00-hello-freertos

最小 FreeRTOS 启动示例：初始化 UART、printf 输出、启动调度器。用于验证工具链与构建链路是否打通。

## 预期现象

串口输出 `Hello FreeRTOS!` 后不再有输出——main 完成初始化后，调度器接管，系统进入 idle 任务空转。

## 涉及 API

- `drv_uart_init()`：初始化控制台 UART（板级，非 FreeRTOS API）
- `vTaskStartScheduler()`：启动调度器，此后 main 不再返回

## 小结

- `printf` 经 `_write` 重定向到 UART，才得以输出到串口
- `vTaskStartScheduler()` 后 main 不会返回，无用户任务时由 idle 任务兜底