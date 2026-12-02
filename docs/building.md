# Building from source

You only need this to change build-time options or to work on the code. To
just use the splitter, flash a [release](install.md).

## Options

Everything configurable lives in
[`config/splitter_config.h`](../config/splitter_config.h), shared by both
boards, with a comment on each setting. The ones people usually change:

| Option | Default | Notes |
| --- | --- | --- |
| `DEVICE_NAME` | `"Pico BT Splitter"`, `"ESP32 BT Splitter"` | Name shown in the phone's Bluetooth list |
| `SPEAKER_NAME_FILTER` | `""` | Only pair speakers whose name contains this |
| `MAX_SPEAKERS` | `2` | `1` stops it from looking for a second speaker |
| `AUX_DEFAULT_DELAY_MS` | `180` | Initial wired output delay |
| `AUX_GAIN_PERCENT` | `90` | Wired output level |
| `SOURCE_MAX_BITPOOL` | `45` (Pico), `53` (ESP32) | Lower is more robust, slightly worse quality |
| `AUTO_RESYNC_INTERVAL_MS` | `120000` | `0` disables automatic speaker re-sync |
| `PICO_PIN_AUX_LEFT` | `14` | Pico output pins (right is left + 1) |
| `ESP32_PIN_BUTTON`, `ESP32_PIN_LED` | `0`, `2` | `-1` for no LED |

You can edit the file or pass overrides at configure time as a
`;`-separated list in `SPLITTER_DEFINES` (examples below).

Settings saved on the device (delay, gain, noise shaping) override these
defaults. Erase the board to see a changed default take effect.

## Pico W and Pico 2 W

Requirements: Pico SDK 2.x (tested with 2.3.1), the Arm GNU toolchain, CMake,
and optionally Ninja and picotool.

### VS Code

The [Raspberry Pi Pico extension](https://marketplace.visualstudio.com/items?itemName=raspberry-pi.raspberry-pi-pico)
installs the SDK and toolchain for you on Windows, macOS and Linux.

1. Install VS Code and the extension.
2. Use **Import Project** on the `pico` folder of this repository.
3. Select `pico_w` or `pico2_w` as the board.
4. Click **Compile**. The output is `pico/build/splitter.uf2`.

### Command line

Install the toolchain:

```sh
# macOS
brew install cmake ninja picotool
brew install --cask gcc-arm-embedded

# Debian, Ubuntu, Raspberry Pi OS
sudo apt install cmake ninja-build gcc-arm-none-eabi libnewlib-arm-none-eabi libstdc++-arm-none-eabi-newlib
```

Get the SDK, unless the VS Code extension already put one in `~/.pico-sdk`:

```sh
git clone --depth 1 --branch 2.3.1 https://github.com/raspberrypi/pico-sdk ~/pico-sdk
git -C ~/pico-sdk submodule update --init --depth 1
export PICO_SDK_PATH=~/pico-sdk
```

Build:

```sh
cd pico
./build.sh                           # Pico W -> build-pico_w/splitter.uf2
./build.sh pico2_w                   # Pico 2 W
./build.sh standalone                # USB serial off
./build.sh pico2_w standalone flash  # build and load it with picotool
```

`build.sh` uses `PICO_SDK_PATH` and `PICO_TOOLCHAIN_PATH` if set, and
otherwise looks in `~/.pico-sdk`. With `flash`, a Pico running the regular
build is rebooted into BOOTSEL automatically; for a standalone build, hold
BOOTSEL while plugging it in first.

With overrides:

```sh
cmake -S pico -B build -G Ninja -DPICO_BOARD=pico_w \
  -DSPLITTER_DEFINES='DEVICE_NAME="Living Room";MAX_SPEAKERS=1'
cmake --build build
```

## ESP32

Requirements: ESP-IDF 5.4 (tested with 5.4.2) and BTstack 1.6.2.

### Installing ESP-IDF

Follow Espressif's
[getting started guide](https://docs.espressif.com/projects/esp-idf/en/v5.4.2/esp32/get-started/index.html).
On Windows, use the ESP-IDF Tools Installer with version 5.4 and run the
commands below from the "ESP-IDF 5.4 PowerShell" it installs. On macOS and
Linux:

```sh
git clone --depth 1 --branch v5.4.2 --recursive https://github.com/espressif/esp-idf ~/esp/esp-idf-v5.4.2
~/esp/esp-idf-v5.4.2/install.sh esp32
```

The ESP-IDF extension for VS Code works too.

### Building and flashing

On macOS and Linux, `esp32/build.sh` loads ESP-IDF from `~/esp/esp-idf-v5.4.2`
(or `IDF_PATH`) and downloads BTstack into `third_party/btstack` on first use:

```sh
cd esp32
./build.sh                 # build
./build.sh flash monitor   # flash, then open the console (Ctrl-] to quit)
./build.sh merged          # single image for address 0x0
```

Set `PORT=/dev/ttyUSB0` to pick a serial port.

On Windows:

```powershell
git clone --depth 1 --branch v1.6.2 https://github.com/bluekitchen/btstack third_party\btstack
$env:BTSTACK_ROOT = "$PWD\third_party\btstack"
cd esp32
idf.py build
idf.py -p COM5 -b 115200 flash monitor
```

With overrides:

```sh
idf.py -DSPLITTER_DEFINES='DEVICE_NAME="Garage";SOURCE_MAX_BITPOOL=45' build
```

Flashing runs at 115200 baud because some boards' USB serial chips corrupt
data at higher speeds. If you change `sdkconfig.defaults`, delete the
generated `esp32/sdkconfig` so the change is picked up.

## Releases

`scripts/make-release.sh` builds every firmware file into `dist/`, checks them
for personal data, and writes checksums. CI does the same on every push, and
publishes a GitHub release when a `v*` tag is pushed.
