add_executable( task_relative_delay 
    main.c
)

target_link_libraries( task_relative_delay PRIVATE
    freertos_kernel
    bsp_mps2
    drivers
    newlib_syscalls
)

add_custom_command(TARGET task_relative_delay POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:task_relative_delay> task_relative_delay.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:task_relative_delay>
)