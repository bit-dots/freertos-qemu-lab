add_executable(task_parameter main.c)

target_link_libraries(task_parameter PRIVATE
    freertos_kernel
    bsp_mps2
    drivers
    newlib_syscalls
)

add_custom_command(TARGET task_parameter POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:task_parameter> task_parameter.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:task_parameter>
)