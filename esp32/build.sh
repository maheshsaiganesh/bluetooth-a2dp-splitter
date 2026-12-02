#!/bin/sh
# Build / flash the ESP32 firmware. macOS / Linux / WSL / Git Bash.
# (Windows without a shell: use the "ESP-IDF 5.4 PowerShell" and idf.py, see docs/building.md.)
#   ./build.sh                 build            -> build/splitter_esp32.bin
#   ./build.sh flash           build + flash
#   ./build.sh monitor         serial console (Ctrl-] quits)
#   ./build.sh flash monitor
#   ./build.sh merged          one file for web / esptool flashing at 0x0 -> build/splitter-esp32-merged.bin
# IDF_PATH: ESP-IDF 5.4 (default ~/esp/esp-idf-v5.4.2, or already exported).
# BTSTACK_ROOT: a BTstack 1.6.2 checkout. If unset, uses ../third_party/btstack,
# else the copy inside a Pico SDK, else clones it there.
# PORT: serial port (default: the first USB-serial adapter found).
set -e
cd "$(dirname "$0")"

if ! command -v idf.py >/dev/null 2>&1; then
    : "${IDF_PATH:=$HOME/esp/esp-idf-v5.4.2}"
    if [ ! -f "$IDF_PATH/export.sh" ]; then
        echo "ESP-IDF not found at $IDF_PATH. Install ESP-IDF 5.4 (docs/building.md) or set IDF_PATH."
        exit 1
    fi
    export IDF_PATH
    . "$IDF_PATH/export.sh" >/dev/null
fi

if [ -z "$BTSTACK_ROOT" ]; then
    for d in ../third_party/btstack "$HOME"/.pico-sdk/sdk/*/lib/btstack "$HOME"/.pico-sdk/sdk-*/lib/btstack; do
        if [ -f "$d/src/btstack.h" ]; then BTSTACK_ROOT=$(cd "$d" && pwd); break; fi
    done
fi
if [ -z "$BTSTACK_ROOT" ]; then
    echo "Fetching BTstack 1.6.2 into third_party/btstack ..."
    git clone --quiet --depth 1 --branch v1.6.2 https://github.com/bluekitchen/btstack ../third_party/btstack
    BTSTACK_ROOT=$(cd ../third_party/btstack && pwd)
fi
export BTSTACK_ROOT

if [ -z "$PORT" ]; then
    PORT=$(ls /dev/cu.usbserial-* /dev/cu.SLAB_USBtoUART* /dev/cu.wchusbserial* /dev/ttyUSB* /dev/ttyACM* 2>/dev/null | head -n 1)
fi
case "$1" in
"") idf.py build ;;
merged)
    idf.py build
    (cd build && esptool.py --chip esp32 merge_bin -o splitter-esp32-merged.bin @flash_args)
    echo "Wrote build/splitter-esp32-merged.bin (flash at offset 0x0)"
    ;;
*)
    [ -n "$PORT" ] || { echo "No serial port found: plug the board in, or set PORT."; exit 1; }
    idf.py -p "$PORT" -b 115200 build "$@"
    ;;
esac
