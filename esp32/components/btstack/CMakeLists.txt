# Trimmed copy of BTstack's port/esp32 component: Classic Bluetooth + the SBC
# codec only (the stock component also builds LE, mesh, LE audio, ...). The
# port glue files next to this one are copied from BTstack 1.6.2; the only
# change is an #ifdef ENABLE_BLE around an LE-only call in btstack_port_esp32.c.
if(NOT DEFINED ENV{BTSTACK_ROOT})
    message(FATAL_ERROR "Set BTSTACK_ROOT to a BTstack checkout (build.sh does this)")
endif()
set(BTSTACK_ROOT $ENV{BTSTACK_ROOT})

set(include_dirs
    ${BTSTACK_ROOT}/3rd-party/bluedroid/decoder/include
    ${BTSTACK_ROOT}/3rd-party/bluedroid/encoder/include
    ${BTSTACK_ROOT}/3rd-party/yxml
    ${BTSTACK_ROOT}/3rd-party/md5
    ${BTSTACK_ROOT}/chipset/zephyr
    ${BTSTACK_ROOT}/src/classic
    ${BTSTACK_ROOT}/src/ble
    ${BTSTACK_ROOT}/src
    ${BTSTACK_ROOT}/platform/embedded
    ${BTSTACK_ROOT}/platform/freertos
    include)

set(src_dirs
    ${BTSTACK_ROOT}/3rd-party/bluedroid/decoder/srce
    ${BTSTACK_ROOT}/3rd-party/bluedroid/encoder/srce
    ${BTSTACK_ROOT}/3rd-party/yxml
    ${BTSTACK_ROOT}/3rd-party/md5
    ${BTSTACK_ROOT}/src/classic
    ${BTSTACK_ROOT}/src)
# The port's init code references the Zephyr chipset driver (used only for
# external controllers) and the LE device DB / TLV (only with ENABLE_BLE).

set(srcs
    btstack_port_esp32.c
    btstack_stdio_esp32.c
    btstack_tlv_esp32.c
    hci_transport_esp32_vhci.c
    ${BTSTACK_ROOT}/platform/freertos/btstack_run_loop_freertos.c
    ${BTSTACK_ROOT}/platform/embedded/hci_dump_embedded_stdout.c
    ${BTSTACK_ROOT}/chipset/zephyr/btstack_chipset_zephyr.c)

# Not needed here and/or depending on 3rd-party code we don't build.
set(exclude_srcs
    ${BTSTACK_ROOT}/src/btstack_lc3_google.c
    ${BTSTACK_ROOT}/src/btstack_lc3plus_fraunhofer.c
    ${BTSTACK_ROOT}/src/btstack_audio_song.c
    ${BTSTACK_ROOT}/src/hci_transport_em9304_spi.c
    ${BTSTACK_ROOT}/src/hci_transport_h5.c
    ${BTSTACK_ROOT}/src/btstack_uart_slip_wrapper.c)

idf_component_register(
    SRC_DIRS "${src_dirs}"
    EXCLUDE_SRCS "${exclude_srcs}"
    INCLUDE_DIRS "${include_dirs}"
    PRIV_REQUIRES nvs_flash bt vfs esp_driver_uart esp_driver_gpio
    REQUIRES btstack_config)
# (SRCS would make idf_component_register ignore SRC_DIRS.)
target_sources(${COMPONENT_LIB} PRIVATE ${srcs})
