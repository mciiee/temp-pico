cmake_minimum_required(VERSION 3.13...3.27)

# initialize the SDK based on PICO_SDK_PATH
# note: this must happen before project()
include(pico_sdk_import.cmake)

project(tempsend)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 23)
# initialize the Raspberry Pi Pico SDK
pico_sdk_init()

# rest of your project
add_executable(entrypoint
    src/main.c
)

# Add pico_stdlib library which aggregates commonly used features
target_link_libraries(entrypoint pico_stdlib)
if (PICO_CYW43_SUPPORTED)
    target_link_libraries(entrypoint pico_cyw43_arch_none)
endif()
pico_enable_stdio_usb(entrypoint 1)
pico_enable_stdio_uart(entrypoint 0)

# create map/bin/hex/uf2 file in addition to ELF.
pico_add_extra_outputs(entrypoint)
