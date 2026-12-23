# ============================================================
# 运行时支持：newlib 系统调用桩（retarget）
# 产出：newlib_syscalls（对外接口库）
# 不依赖任何板级/BSP/CMSIS 头文件，可复用于任意板卡
# ============================================================

# 1. 实现：静态库
add_library( newlib_syscalls_impl STATIC
    syscalls.c
)

# 2. 对外接口：强制整库链接
#    这些符号只被 libc 间接引用，普通静态归档成员会被链接器丢弃，
#    故用 --whole-archive 保证任意位置调用 printf 都能解析到桩
add_library( newlib_syscalls INTERFACE )
target_link_libraries( newlib_syscalls INTERFACE
    -Wl,--whole-archive
    newlib_syscalls_impl
    -Wl,--no-whole-archive
)