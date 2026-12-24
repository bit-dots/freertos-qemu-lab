add_executable(task_blocking_nonblocking
    main.c
)


target_link_libraries( task_blocking_nonblocking PRIVATE
    freertos_kernel
    bsp_mps2
    drivers
    newlib_syscalls
)

add_custom_command(TARGET task_blocking_nonblocking POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:task_blocking_nonblocking> task_blocking_nonblocking.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:task_blocking_nonblocking>
)