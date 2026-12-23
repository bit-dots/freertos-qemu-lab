add_executable(task_create main.c)

target_link_libraries( task_create PRIVATE
    freertos_kernel
    bsp_mps2
    drivers
    newlib_syscalls
)

add_custom_command(TARGET task_create POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:task_create> task_create.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:task_create>
)