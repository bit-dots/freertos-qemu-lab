# ============================================================
# 实验 00：hello_freertos —— 最小内核打通验收
# 只启动调度器，不创建业务任务
# ============================================================

# 1. 定义本实验的可执行目标
add_executable( hello_freertos main.c )

# 2. 链接 FreeRTOS 内核与板级支持包
#    freertos_kernel：内核代码 + FreeRTOS.h/task.h + FreeRTOSConfig.h 头文件路径
#    bsp_mps2       ：启动文件（向量表 + Reset_Handler）+ 链接脚本
target_link_libraries( hello_freertos PRIVATE
    freertos_kernel
    bsp_mps2
)