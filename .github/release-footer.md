
## Downloads

| File | Board |
| --- | --- |
| `splitter-pico_w.uf2` | Raspberry Pi Pico W |
| `splitter-pico_w-standalone.uf2` | Pico W, USB serial off (quietest when powered from a computer or car USB port) |
| `splitter-pico2_w.uf2` | Raspberry Pi Pico 2 W |
| `splitter-pico2_w-standalone.uf2` | Pico 2 W, USB serial off |
| `splitter-esp32.bin` | ESP32 (original chip), flash at address `0x0` |

Pico: hold BOOTSEL while plugging in, then copy the `.uf2` onto the drive.
ESP32: flash from the browser with [esptool-js](https://espressif.github.io/esptool-js/).
Full steps are in [docs/install.md](https://github.com/maheshsaiganesh/bluetooth-a2dp-splitter/blob/main/docs/install.md).
`SHA256SUMS.txt` has checksums for every file.

The firmware includes BTstack, which is free for non-commercial use; see
`THIRD_PARTY_NOTICES.md`.
