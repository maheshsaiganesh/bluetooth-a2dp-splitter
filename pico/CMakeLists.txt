# bluetooth-a2dp-splitter for the Raspberry Pi Pico W (default) and Pico 2 W.
#   cmake -S . -B build -DPICO_BOARD=pico_w      (or pico2_w)
#   cmake --build build                         -> build/splitter.uf2
# Or use ./build.sh, or the Raspberry Pi Pico VS Code extension (docs/building.md).
cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico_w CACHE STRING "Board type: pico_w or pico2_w")
include(pico_sdk_import.cmake)

project(bluetooth_a2dp_splitter C CXX ASM)
set(CMAKE_C_STANDARD 11)
pico_sdk_init()

# STANDALONE=ON: USB serial off. USB data traffic can be heard as a faint buzz
# on the AUX output, so this is the quietest build. There is no serial
# console; reflash by holding BOOTSEL while plugging the Pico in.
option(STANDALONE "USB serial off (quietest AUX output)" OFF)
# Extra settings, overriding config/splitter_config.h, as a ;-list:
#   -DSPLITTER_DEFINES="MAX_SPEAKERS=1;AUX_DEFAULT_DELAY_MS=150"
set(SPLITTER_DEFINES "" CACHE STRING "Settings that override config/splitter_config.h")

add_executable(splitter src/hub.c src/pwm_audio.c)
target_include_directories(splitter PRIVATE src config ${CMAKE_CURRENT_LIST_DIR}/../config)
target_compile_definitions(splitter PRIVATE CYW43_LWIP=0 ${SPLITTER_DEFINES}) # Bluetooth only, no Wi-Fi stack
# Keep the build machine's folder names out of the binary (assert messages).
target_compile_options(splitter PRIVATE
    -ffile-prefix-map=${CMAKE_CURRENT_LIST_DIR}/..=.
    -ffile-prefix-map=$ENV{HOME}=~)
target_link_libraries(splitter
    pico_stdlib
    pico_multicore
    hardware_pwm
    hardware_dma
    hardware_resets
    pico_cyw43_arch_threadsafe_background
    pico_btstack_classic
    pico_btstack_cyw43
    pico_btstack_sbc_decoder
)
if(STANDALONE)
    pico_enable_stdio_usb(splitter 0)
else()
    pico_enable_stdio_usb(splitter 1)
endif()
pico_enable_stdio_uart(splitter 0)
pico_set_program_name(splitter "bluetooth-a2dp-splitter")
pico_add_extra_outputs(splitter)
