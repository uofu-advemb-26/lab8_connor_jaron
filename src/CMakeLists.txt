# This is the main binary. List your C files here.
add_executable(rtos_rx.c
    rtos_rx.c
    can.c
    )

pico_set_program_name(rtos_rx.c "test")
pico_set_program_version(rtos_rx.c "0.1")

# Modify the below lines to enable/disable output over UART/USB.
# These are mutually exclusive, only set one.
pico_enable_stdio_uart(rtos_rx.c 0)
pico_enable_stdio_usb(rtos_rx.c 1)

# Add the libraries to the build
target_link_libraries(rtos_rx.c PRIVATE
  pico_stdlib
  pico_multicore
  pico_async_context_freertos
  FreeRTOS-Kernel-Heap4
  can2040
)

# The CYW43 is the Wifi/Bluetooth module. If the board is set to pico_w, this
# variable will be set and the wireless libraries added.
if(PICO_CYW43_SUPPORTED)
    # For led support on pico_w
    target_link_libraries(rtos_rx.c PRIVATE
        pico_cyw43_arch_none
    )
endif()

# Another pico macro which generates the uf2 file in addition to the elf
pico_add_extra_outputs(rtos_rx.c)

find_program(OPENOCD openocd)
find_program(PICOTOOL picotool)

add_custom_target(flash_rx ${PICOTOOL} load -f $<TARGET_FILE:rtos_rx.c> DEPENDS rtos_rx.c)
add_custom_target(openocd_flash_rx ${OPENOCD} -s ${OPENOCD_PATH} -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c 'adapter speed 5000' -c program "$<TARGET_FILE:rtos_rx.c>" verify reset exit' DEPENDS rtos_rx.c)

# This is the main binary. List your C files here.
add_executable(rtos_tx.c
    rtos_tx.c
    can.c
    )

pico_set_program_name(rtos_tx.c "test")
pico_set_program_version(rtos_tx.c "0.1")

# Modify the below lines to enable/disable output over UART/USB.
# These are mutually exclusive, only set one.
pico_enable_stdio_uart(rtos_tx.c 0)
pico_enable_stdio_usb(rtos_tx.c 1)

# Add the libraries to the build
target_link_libraries(rtos_tx.c PRIVATE
  pico_stdlib
  pico_multicore
  pico_async_context_freertos
  FreeRTOS-Kernel-Heap4
  can2040
)

# The CYW43 is the Wifi/Bluetooth module. If the board is set to pico_w, this
# variable will be set and the wireless libraries added.
if(PICO_CYW43_SUPPORTED)
    # For led support on pico_w
    target_link_libraries(rtos_tx.c PRIVATE
        pico_cyw43_arch_none
    )
endif()

# Another pico macro which generates the uf2 file in addition to the elf
pico_add_extra_outputs(rtos_tx.c)

find_program(OPENOCD openocd)
find_program(PICOTOOL picotool)

add_custom_target(flash_tx ${PICOTOOL} load -f $<TARGET_FILE:rtos_tx.c> DEPENDS rtos_tx.c)
add_custom_target(openocd_flash_tx ${OPENOCD} -s ${OPENOCD_PATH} -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c 'adapter speed 5000' -c program "$<TARGET_FILE:rtos_tx.c>" verify reset exit' DEPENDS rtos_tx.c)
