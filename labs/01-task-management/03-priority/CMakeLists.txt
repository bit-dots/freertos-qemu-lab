add_executable( task_priority 
    main.c
)

target_link_libraries( task_priority PRIVATE
    freertos_kernel
    bsp_mps2
    drivers
    newlib_syscalls
)

add_custom_command(TARGET task_priority POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:task_priority> task_priority.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:task_priority>
)