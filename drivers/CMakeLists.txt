# ============================================================
# 设备驱动层：drivers
# 产出：drivers 静态库（仅依赖 cmsdk_std_driver，不依赖 FreeRTOS）
# ============================================================

# 1. 设备驱动源文件编成静态库
add_library( drivers STATIC
    src/drv_uart.c
)

# 2. 暴露驱动头文件目录
#    PUBLIC：上层应用 include "drv_uart.h" 时能解析到
target_include_directories( drivers PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

# 3. 依赖 cmsdk_std_driver 使用 CMSDK 外设标准库（寄存器封装层）
#    PUBLIC：把标准库及其 CMSIS 头文件路径继续传递给使用方
target_link_libraries( drivers PUBLIC
    cmsdk_std_driver
)