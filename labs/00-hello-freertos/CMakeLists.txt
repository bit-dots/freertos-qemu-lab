# ============================================================
# 实验 00：hello_freertos —— 最小内核打通验收
# 只启动调度器，不创建业务任务
# ============================================================

# 1. 定义本实验的可执行目标
add_executable( hello_freertos main.c )

# 2. 链接 FreeRTOS 内核、板级支持包、设备驱动层与 libc 运行时支持
#    freertos_kernel ：内核代码 + FreeRTOS.h/task.h + FreeRTOSConfig.h 头文件路径
#    bsp_mps2        ：启动文件（向量表 + Reset_Handler）+ 链接脚本
#    drivers         ：设备驱动层（drv_uart 等，内部依赖 cmsdk_std_driver）
#    newlib_syscalls ：newlib 系统调用桩（printf 等依赖 libc 运行时，runtime/ 提供）
target_link_libraries( hello_freertos PRIVATE
    freertos_kernel
    bsp_mps2
    drivers
    newlib_syscalls
)

# 把 .elf 转成可烧录的 .bin
add_custom_command(TARGET hello_freertos POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:hello_freertos> hello_freertos.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:hello_freertos>
)