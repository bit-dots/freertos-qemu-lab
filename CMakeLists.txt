cmake_minimum_required(VERSION 3.20)
project(freertos_qemu_lab C)

# 内核的前置配置
# 定义接口库，用于包含FreeRTOSConfig.h
add_library(freertos_config INTERFACE)
target_include_directories(freertos_config SYSTEM INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/config
)

# 使用 Cortex-M3 的 port
set(FREERTOS_PORT GCC_ARM_CM3 CACHE STRING "FreeRTOS port")

# 选择heap_4.c进行内存管理
set(FREERTOS_HEAP 4 CACHE STRING "FreeRTOS heap implementation")

# 全局编译选项
add_compile_options(
    -mcpu=cortex-m3
    -mthumb
    -ffreestanding
    -ffunction-sections
    -fdata-sections
    -Wall
    -Wextra
    -g3
    -O0
)

# 全局链接选项
add_link_options(
    -mcpu=cortex-m3
    -mthumb
    -nostartfiles
    --specs=nano.specs
    --specs=nosys.specs
    -Wl,--gc-sections
)

# 引入各组件
add_subdirectory(FreeRTOS/FreeRTOS-Kernel) # FreeRTOS内核
add_subdirectory(runtime)                  # 运行时支持（newlib syscall 桩）
add_subdirectory(bsp/mps2-an385)           # 板级支持包
add_subdirectory(bsp/cmsdk-std-driver)     # CMSDK 外设标准库
add_subdirectory(drivers)                  # 设备驱动层

set(BUILD_LABS "all" CACHE STRING "Build all labs or specific lab with lab folder name")
if(BUILD_LABS STREQUAL "all")
    add_subdirectory(labs/00-hello-freertos)
    add_subdirectory(labs/01-task-management/01-create)
    add_subdirectory(labs/01-task-management/02-parameter)
    add_subdirectory(labs/01-task-management/03-priority)
    add_subdirectory(labs/01-task-management/04-relative-delay)
    add_subdirectory(labs/01-task-management/05-absolute-delay)
    add_subdirectory(labs/01-task-management/06-blocking-nonblocking)
    add_subdirectory(labs/01-task-management/07-idle-task-hook)
else()
    add_subdirectory(labs/${BUILD_LABS})
endif()