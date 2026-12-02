<div align="center">

# bluetooth-a2dp-splitter

Play one phone on two Bluetooth speakers and a wired stereo at the same time, in sync.<br>
Firmware for the Raspberry Pi Pico W and the ESP32. No extra parts.

[![Build](https://github.com/maheshsaiganesh/bluetooth-a2dp-splitter/actions/workflows/build.yml/badge.svg)](https://github.com/maheshsaiganesh/bluetooth-a2dp-splitter/actions/workflows/build.yml)
[![Release](https://img.shields.io/github/v/release/maheshsaiganesh/bluetooth-a2dp-splitter?include_prereleases&sort=semver)](https://github.com/maheshsaiganesh/bluetooth-a2dp-splitter/releases)
[![License](https://img.shields.io/github/license/maheshsaiganesh/bluetooth-a2dp-splitter)](LICENSE)

</div>

Phones send Bluetooth audio to one device at a time. This firmware turns a
Pico W or an ESP32 into something that looks like an ordinary Bluetooth
speaker. Behind it, the audio goes out to up to two real speakers and to a
3.5 mm output, all lined up with each other.

```
phone / laptop ──bt──► Pico W ──bt──► speaker 1
                         │  └───bt──► speaker 2
                         └──aux────► car stereo, amplifier, powered speakers
```

All it takes is the board and a USB cable for power. The wired output is
three wires from the board to an AUX cable; no DAC, resistors or capacitors.

## Features

- Works with any app on iOS, macOS, Windows, Android and Linux
- Pairs with almost any Bluetooth speaker or headphones, no app needed
- Keeps two speakers in sync, and quietly re-syncs them between songs
- Forwards the phone's SBC stream as-is, so there's no second encode
- Delays the wired output to match the speakers, adjustable with the board's button
- Remembers speakers, phones and settings across power cycles
- Prebuilt firmware: drag and drop onto a Pico, or flash an ESP32 from the browser

## Hardware

| Board | Status | Wired output pins |
| --- | --- | --- |
| Raspberry Pi Pico W | Tested | GP14 (L), GP15 (R), GND |
| Raspberry Pi Pico 2 W | Builds, not yet tested on hardware | GP14 (L), GP15 (R), GND |
| ESP32 (original chip: ESP32-WROOM-32, WROVER, DevKitC and clones) | Tested | GPIO25 (L), GPIO26 (R), GND |

ESP32-S2, S3, C3, C6 and H2 boards won't work: they don't have Classic
Bluetooth. Neither will a Pico without the W.

The Pico W is the easier one to flash. The ESP32 has real DACs and a stronger
radio, so its wired output is cleaner (no hiss between tracks) and it copes
better with three links at full quality.

## Getting started

1. Download the firmware for your board from the
   [latest release](https://github.com/maheshsaiganesh/bluetooth-a2dp-splitter/releases/latest).
2. Flash it.
   - Pico W / Pico 2 W: hold BOOTSEL while plugging it in, then drag the
     `.uf2` file onto the drive that appears.
   - ESP32: open [esptool-js](https://espressif.github.io/esptool-js/) in
     Chrome or Edge, connect, and program `splitter-esp32.bin` at address `0x0`.
3. Put your speakers in pairing mode. The splitter finds and pairs them on its own.
4. Pair your phone or computer with **Pico BT Splitter** (or **ESP32 BT
   Splitter**) and pick it as the audio output.
5. Using the wired output? [Wire it up](docs/wiring.md), then
   [line it up](docs/tuning.md#sync-the-wired-output) with the speakers.

[docs/install.md](docs/install.md) has the details: drivers, steps for each
OS, and what to do when something doesn't show up.

## Usage

Once set up, power the board, switch on the speakers and press play. Speakers
reconnect by themselves.

The BOOTSEL button (Pico) or BOOT button (ESP32) does the rest:

| Button | Action |
| --- | --- |
| Press once | Wired output 10 ms later |
| Press twice | Wired output 10 ms earlier |
| Hold 2 s | Re-sync the speakers |
| Hold 10 s | Forget the speakers, to pair new ones |

Delay, gain and noise shaping are saved on the board. A serial console
(115200 baud) shows status and has a few more controls; see
[docs/install.md](docs/install.md#serial-console).

## Configuration

Build-time options are in [`config/splitter_config.h`](config/splitter_config.h):
device name, a speaker name filter, one or two speakers, pins, bitrate and
re-sync timing. To use them you'll need to build the firmware yourself, see
[docs/building.md](docs/building.md).

## Documentation

- [Installation](docs/install.md)
- [Wiring](docs/wiring.md)
- [Tuning: sync, buzz, hum, hiss and dropouts](docs/tuning.md)
- [Troubleshooting](docs/troubleshooting.md)
- [Building from source](docs/building.md)
- [Design notes](docs/design.md)

## Limitations

- At most two Bluetooth speakers. Three audio links is about what these radios carry reliably.
- Speakers of different models buffer differently and won't line up perfectly. Two of the same model land within about a millisecond.
- It adds roughly 150 ms of latency. Fine for music, but video lip-sync may be off.
- Volume is set on the phone, each speaker and the amplifier. Volume buttons aren't relayed.
- Like most speakers, it accepts pairing from anyone in range. Turn it off when you're not using it.

## Contributing

Bug reports, test results with other boards, speakers and phones, and pull
requests are all welcome. Please read [CONTRIBUTING.md](CONTRIBUTING.md) first.

## License

[MIT](LICENSE), for this project's own code.

The firmware is built on [BTstack](https://github.com/bluekitchen/btstack),
which is free for non-commercial use. Raspberry Pi's BTstack license also
covers commercial use on the Pico W and Pico 2 W. The ESP32 builds are for
personal use unless you get a license from BlueKitchen. Details are in
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Acknowledgements

- [BTstack](https://github.com/bluekitchen/btstack) by BlueKitchen, the Bluetooth stack on both boards
- [Raspberry Pi Pico SDK](https://github.com/raspberrypi/pico-sdk) and [ESP-IDF](https://github.com/espressif/esp-idf)
- The SBC codec from Android's bluedroid, bundled with BTstack

Not affiliated with Raspberry Pi Ltd, Espressif Systems or BlueKitchen GmbH.
