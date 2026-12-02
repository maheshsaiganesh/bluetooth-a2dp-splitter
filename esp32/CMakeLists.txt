# bluetooth-a2dp-splitter, ESP32 version (ESP-IDF 5.4 + BTstack). Build with ./build.sh
# or idf.py (docs/building.md). Settings: ../config/splitter_config.h.
cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
# Keep the build machine's folder names out of the binary.
idf_build_set_property(COMPILE_OPTIONS "-ffile-prefix-map=$ENV{HOME}=~" APPEND)
project(splitter_esp32)
