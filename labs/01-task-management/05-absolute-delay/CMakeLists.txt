add_executable( task_absolute_delay 
    main.c
)

target_link_libraries( task_absolute_delay PRIVATE
    freertos_kernel
    bsp_mps2
    drivers
    newlib_syscalls
)

add_custom_command(TARGET task_absolute_delay POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:task_absolute_delay> task_absolute_delay.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:task_absolute_delay>
)