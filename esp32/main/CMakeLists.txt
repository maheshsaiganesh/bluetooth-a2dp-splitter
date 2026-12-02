idf_component_register(
    SRCS main.c hub.c dac_audio.c
    INCLUDE_DIRS . ../../config
    REQUIRES btstack bt esp_phy esp_timer esp_driver_dac esp_driver_gpio esp_adc nvs_flash)
# Settings that override config/splitter_config.h, as a ;-list:
#   idf.py -DSPLITTER_DEFINES="MAX_SPEAKERS=1;AUX_DEFAULT_DELAY_MS=150" build
if(SPLITTER_DEFINES)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE ${SPLITTER_DEFINES})
endif()
