cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)
project(trafficlights C CXX ASM)
pico_sdk_init()

add_executable(trafficlights
    main.c
    traffic_lights.c
)

target_link_libraries(trafficlights
    pico_stdlib
)

pico_enable_stdio_uart(trafficlights 0)

pico_add_extra_outputs(trafficlights)       # generates the .uf2
