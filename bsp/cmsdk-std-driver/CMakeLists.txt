# ============================================================
# CMSDK 外设标准库：cmsdk-std-driver
# 产出：cmsdk_std_driver 静态库（不依赖 FreeRTOS）
# ============================================================

# 1. 外设驱动源文件编成静态库
add_library( cmsdk_std_driver STATIC
    src/cmsdk_uart.c
)

# 2. 暴露驱动头文件目录
#    PUBLIC：上层应用 include "cmsdk_uart.h" 时能解析到
target_include_directories( cmsdk_std_driver PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

# 3. 依赖 bsp_mps2 获取 CMSDK_CM3.h（CMSDK 寄存器定义）
#    PUBLIC：把 CMSIS 头文件路径继续传递给使用方
target_link_libraries( cmsdk_std_driver PUBLIC
    bsp_mps2
)