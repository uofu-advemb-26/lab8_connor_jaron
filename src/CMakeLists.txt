find_program(OPENOCD openocd)
find_program(PICOTOOL picotool)

# Usage: add_rtos_target(<name> <source.c> [DEFS <def1> <def2> ...])
function(add_rtos_target name src)
    cmake_parse_arguments(ARG "" "" "DEFS" ${ARGN})

    add_executable(${name}
        ${src}
        can.c
    )

    pico_set_program_name(${name} "test")
    pico_set_program_version(${name} "0.1")

    # UART/USB stdio are mutually exclusive, only set one.
    pico_enable_stdio_uart(${name} 0)
    pico_enable_stdio_usb(${name} 1)

    target_link_libraries(${name} PRIVATE
        pico_stdlib
        pico_multicore
        pico_async_context_freertos
        FreeRTOS-Kernel-Heap4
        can2040
    )

    # CYW43 is the Wifi/Bluetooth module (pico_w only), used for LED support.
    if(PICO_CYW43_SUPPORTED)
        target_link_libraries(${name} PRIVATE pico_cyw43_arch_none)
    endif()

    if(ARG_DEFS)
        target_compile_definitions(${name} PRIVATE ${ARG_DEFS})
    endif()

    pico_add_extra_outputs(${name})

    add_custom_target(flash_${name}
        ${PICOTOOL} load -f $<TARGET_FILE:${name}>
        DEPENDS ${name}
        VERBATIM
    )

    add_custom_target(openocd_flash_${name}
        ${OPENOCD} -s ${OPENOCD_PATH}
            -f interface/cmsis-dap.cfg
            -f target/rp2040.cfg
            -c "adapter speed 5000"
            -c "program $<TARGET_FILE:${name}> verify reset exit"
        DEPENDS ${name}
        VERBATIM
    )
endfunction()

add_rtos_target(rtos_rx rtos_rx.c)
add_rtos_target(rtos_tx rtos_tx.c)

add_rtos_target(rtos_both_high rtos_both.c
    DEFS TX_PRIORITY=4U RX_PRIORITY=4U)

# FIXME: set the actual low priorities you want
add_rtos_target(rtos_both_low rtos_both.c
    DEFS TX_PRIORITY=3U RX_PRIORITY=3U)