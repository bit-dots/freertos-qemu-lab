# 00-hello-freertos

最小 FreeRTOS 示例：初始化 UART、printf 输出、启动调度器。

## 预期现象

串口输出 `Hello FreeRTOS!`，随后调度器接管，main 不再返回。

## 关键知识点

- `printf` 经 `_write` 重定向到 UART（`drv_uart`）
- `vTaskStartScheduler()` 后 main 不会返回，系统进入 idle 任务