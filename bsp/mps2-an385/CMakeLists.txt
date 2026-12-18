# ============================================================
# 板级支持包：mps2-an385（Cortex-M3）
# 产出：bsp_mps2 静态库
# ============================================================

# 1. 启动文件（向量表 + Reset_Handler）编成静态库
add_library( bsp_mps2 STATIC
    startup_gcc.c
)

# 2. 暴露 CMSIS / CMSDK 头文件目录
#    PUBLIC：本库编译时用到，上层应用（labs、main.c）也能 include
target_include_directories( bsp_mps2 PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/CMSIS
)

# 3. 把链接脚本作为接口选项传给使用方：
#    任何 target_link_libraries(... bsp_mps2) 的可执行目标，
#    链接时都会自动带上 -T 指向本链接脚本
target_link_options( bsp_mps2 INTERFACE
    -T${CMAKE_CURRENT_SOURCE_DIR}/mps2_m3.ld
)