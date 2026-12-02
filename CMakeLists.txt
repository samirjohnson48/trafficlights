cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)          # must come before project()
project(trafficlights C CXX ASM)
pico_sdk_init()                         # must come after project()

add_executable(trafficlights
    main.c
)

target_link_libraries(trafficlights
    pico_stdlib
    # add hardware_* libraries here as you need them
)

pico_enable_stdio_usb(trafficlights 1)      # printf over USB serial
pico_enable_stdio_uart(trafficlights 0)

pico_add_extra_outputs(trafficlights)       # generates the .uf2
