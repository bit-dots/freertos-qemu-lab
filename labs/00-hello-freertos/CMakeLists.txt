# ============================================================
# 实验 00：hello_freertos —— 最小内核打通验收
# 只启动调度器，不创建业务任务
# ============================================================

# 1. 定义本实验的可执行目标
add_executable( hello_freertos main.c )

# 2. 链接 FreeRTOS 内核、板级支持包与 CMSDK 外设标准库
#    freertos_kernel ：内核代码 + FreeRTOS.h/task.h + FreeRTOSConfig.h 头文件路径
#    bsp_mps2        ：启动文件（向量表 + Reset_Handler）+ 链接脚本
#    cmsdk_std_driver：CMSDK 外设标准库（UART 等外设驱动）
target_link_libraries( hello_freertos PRIVATE
    freertos_kernel
    bsp_mps2
    cmsdk_std_driver
)

# 把 .elf 转成可烧录的 .bin
add_custom_command(TARGET hello_freertos POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:hello_freertos> hello_freertos.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:hello_freertos>
)