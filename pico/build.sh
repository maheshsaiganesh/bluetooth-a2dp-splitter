#!/bin/sh
# Build (and optionally flash) the Pico firmware. macOS / Linux / WSL / Git Bash.
#   ./build.sh                      Pico W, USB serial on   -> build-pico_w/splitter.uf2
#   ./build.sh pico2_w              Pico 2 W
#   ./build.sh standalone           USB serial off (quietest AUX)
#   ./build.sh pico2_w standalone flash   ...and load it with picotool
# Finds the Pico SDK and Arm toolchain from PICO_SDK_PATH / PICO_TOOLCHAIN_PATH,
# or from ~/.pico-sdk (where the Raspberry Pi Pico VS Code extension puts them).
set -e
cd "$(dirname "$0")"
BOARD=pico_w STANDALONE=OFF FLASH=
for a in "$@"; do
    case "$a" in
    pico_w | pico2_w) BOARD=$a ;;
    standalone) STANDALONE=ON ;;
    flash) FLASH=1 ;;
    *) echo "unknown option: $a (use pico_w, pico2_w, standalone, flash)"; exit 1 ;;
    esac
done

newest() { ls -d "$@" 2>/dev/null | sort -V | tail -n 1; }
if [ -z "$PICO_SDK_PATH" ]; then
    PICO_SDK_PATH=$(newest "$HOME"/.pico-sdk/sdk/* "$HOME"/.pico-sdk/sdk-*)
fi
if [ -z "$PICO_SDK_PATH" ] || [ ! -d "$PICO_SDK_PATH" ]; then
    echo "Pico SDK not found. Set PICO_SDK_PATH, or install the Raspberry Pi Pico VS Code extension (docs/building.md)."
    exit 1
fi
export PICO_SDK_PATH
if [ -z "$PICO_TOOLCHAIN_PATH" ] && ! command -v arm-none-eabi-gcc >/dev/null 2>&1; then
    PICO_TOOLCHAIN_PATH=$(newest "$HOME"/.pico-sdk/toolchain/* "$HOME"/.pico-sdk/arm-gnu-toolchain-*)
fi
[ -n "$PICO_TOOLCHAIN_PATH" ] && export PICO_TOOLCHAIN_PATH

BUILD=build-$BOARD
[ "$STANDALONE" = ON ] && BUILD=$BUILD-standalone
GEN=
command -v ninja >/dev/null 2>&1 && GEN="-G Ninja"
cmake -S . -B "$BUILD" $GEN -DCMAKE_BUILD_TYPE=Release -DPICO_BOARD="$BOARD" -DSTANDALONE=$STANDALONE >/dev/null
cmake --build "$BUILD"
echo "Built $BUILD/splitter.uf2"

if [ -n "$FLASH" ]; then
    if command -v picotool >/dev/null 2>&1; then
        # -f reboots a running Pico (USB serial build) into BOOTSEL first.
        picotool load -x -f "$BUILD/splitter.uf2"
    else
        echo "picotool not found: hold BOOTSEL, plug the Pico in, and copy $BUILD/splitter.uf2 to the drive that appears."
    fi
fi
