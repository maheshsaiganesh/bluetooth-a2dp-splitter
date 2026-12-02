#!/bin/sh
# Build every prebuilt firmware file into dist/ (what goes on a GitHub release).
# Needs the Pico SDK + Arm toolchain (see pico/build.sh) and ESP-IDF 5.4 (see esp32/build.sh).
#   scripts/make-release.sh          Pico + ESP32
#   scripts/make-release.sh pico     Pico only
#   scripts/make-release.sh esp32    ESP32 only
set -e
cd "$(dirname "$0")/.."
mkdir -p dist
WHAT=${1:-all}
if [ "$WHAT" = all ] || [ "$WHAT" = pico ]; then
    for board in pico_w pico2_w; do
        pico/build.sh "$board"
        cp "pico/build-$board/splitter.uf2" "dist/splitter-$board.uf2"
        pico/build.sh "$board" standalone
        cp "pico/build-$board-standalone/splitter.uf2" "dist/splitter-$board-standalone.uf2"
    done
fi
if [ "$WHAT" = all ] || [ "$WHAT" = esp32 ]; then
    esp32/build.sh merged
    cp esp32/build/splitter-esp32-merged.bin dist/splitter-esp32.bin
fi
sh scripts/check-private.sh dist/*
cp LICENSE THIRD_PARTY_NOTICES.md dist/
(cd dist && shasum -a 256 * > SHA256SUMS.txt 2>/dev/null || sha256sum * > SHA256SUMS.txt)
ls -l dist
