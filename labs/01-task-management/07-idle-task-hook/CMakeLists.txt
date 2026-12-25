add_executable(task_idle_hook
    main.c
)


target_link_libraries( task_idle_hook PRIVATE
    freertos_kernel
    bsp_mps2
    drivers
    runtime
)

add_custom_command(TARGET task_idle_hook POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:task_idle_hook> task_idle_hook.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:task_idle_hook>
)