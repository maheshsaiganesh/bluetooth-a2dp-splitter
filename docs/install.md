# Installation

This covers flashing the prebuilt firmware, pairing, and day-to-day use. To
compile it yourself, see [building.md](building.md).

## Firmware files

Each [release](https://github.com/maheshsaiganesh/bluetooth-a2dp-splitter/releases)
has these files:

| File | Board |
| --- | --- |
| `splitter-pico_w.uf2` | Pico W |
| `splitter-pico_w-standalone.uf2` | Pico W, USB serial disabled |
| `splitter-pico2_w.uf2` | Pico 2 W |
| `splitter-pico2_w-standalone.uf2` | Pico 2 W, USB serial disabled |
| `splitter-esp32.bin` | ESP32 (bootloader, partition table and app in one image) |

Start with the regular Pico build. It has a serial console over USB, which is
handy during setup. The standalone build turns USB off. That's only worth it
if the Pico has to be powered from a computer or a car's USB data port, where
USB traffic can be heard as a buzz on the wired output (see
[tuning.md](tuning.md#buzz-that-follows-the-volume)).

## Flashing a Pico W or Pico 2 W

No software is needed, on any OS.

1. Hold the BOOTSEL button and plug the Pico into your computer. Use a data
   cable; some USB cables only charge.
2. A drive called `RPI-RP2` (Pico W) or `RP2350` (Pico 2 W) shows up.
3. Copy the `.uf2` file onto it. The Pico reboots into the firmware and the
   drive goes away.

On macOS, Finder sometimes reports an error while copying even though the file
arrived. If the Pico didn't reboot, copy it from a terminal instead:

```sh
cp -X ~/Downloads/splitter-pico_w.uf2 /Volumes/RPI-RP2/
```

## Flashing an ESP32

### From the browser

This needs Chrome, Edge or Opera on a desktop OS. Safari and Firefox don't
support Web Serial.

1. Plug in the board and open https://espressif.github.io/esptool-js/
2. Leave the baud rate at 115200, click **Connect** and select the board's
   serial port (usually CP210x, CH340 or "USB Serial").
3. Set the flash address to `0x0`, choose `splitter-esp32.bin` and click
   **Program**. It takes about a minute.
4. Press the board's EN (reset) button.

If connecting fails, hold the BOOT button while you click Connect and let go
once it's connected.

### From the command line

```sh
pip install esptool
esptool.py --chip esp32 --baud 115200 write_flash 0x0 splitter-esp32.bin
```

Add `--port COM5` (Windows) or `--port /dev/ttyUSB0` (Linux) if the port isn't
found automatically.

### Drivers

If no serial port appears, the board's USB-to-serial chip probably needs a
driver. The chip's name is printed on it, next to the USB socket.

- Windows 10 and 11 usually install it automatically. If not, get the
  [CP210x driver](https://www.silabs.com/developer-tools/usb-to-uart-bridge-vcp-drivers)
  or the [CH340 driver](https://www.wch-ic.com/downloads/CH341SER_ZIP.html).
- Current macOS versions include both. On older versions, install one of the
  drivers above ([CH34x for macOS](https://www.wch-ic.com/downloads/CH34XSER_MAC_ZIP.html)).
- Linux needs no driver, but you may have to add yourself to the `dialout`
  group (`uucp` on Arch).

A charge-only USB cable also produces "no port", so try another cable too.

## Wiring and power

The wired output is optional; [wiring.md](wiring.md) shows the three
connections. Power the board from any USB source. A power bank or a phone
charger gives the cleanest audio. Computers and car USB ports work too, but
can add noise.

The board draws 50 to 150 mA, which some power banks treat as "nothing
connected" and switch off after a while. If yours does that, look for a
low-current mode.

## Pairing speakers

The splitter looks for new speakers by itself whenever it has a free slot
(two in total) and nothing is playing.

1. Power up the splitter.
2. Put a speaker in pairing mode. On most speakers you hold the Bluetooth
   button until the light blinks fast.
3. Within about ten seconds the splitter finds it, pairs, and connects.
4. Repeat for the second speaker.

Keep your phone's Bluetooth off while doing this, or a speaker might
reconnect to the phone instead. Speakers that only remember one device need
to be reset (or have the phone removed from their list) before they'll pair
with anything new.

The splitter accepts any device that reports itself as a speaker or
headphones. If you have speakers that report something else, or other
people's speakers are in pairing mode nearby, set `SPEAKER_NAME_FILTER` (see
[building.md](building.md)).

Paired speakers reconnect when they're switched on. While music is playing,
that can take up to 15 seconds.

## Pairing a phone or computer

The splitter shows up as **Pico BT Splitter** or **ESP32 BT Splitter**. There's
no PIN.

### iPhone and iPad

Settings > Bluetooth, then tap the splitter. To play through it, open Control
Center, tap the AirPlay icon on the music controls and choose the splitter.

### macOS

System Settings > Bluetooth, then Connect next to the splitter. Choose it as
the output in Control Center > Sound.

### Windows

Windows 11: Settings > Bluetooth & devices > Add device > Bluetooth. Then
pick the splitter in the output list next to the taskbar's volume slider.

Windows 10: Settings > Devices > Bluetooth & other devices > Add Bluetooth
or other device.

### Android

Settings > Connected devices > Pair new device. Android switches media to it
automatically.

### Linux

Pair it in your desktop's Bluetooth settings or with `bluetoothctl`, then
select it as the output device.

## Everyday use

Power up the splitter, switch on the speakers, and play. Use the phone's
volume for everything, and each speaker's and the amplifier's own volume to
balance them.

| Button | Action | LED |
| --- | --- | --- |
| Press once | Wired output 10 ms later | 1 blink |
| Press twice | Wired output 10 ms earlier | 2 blinks |
| Hold 2 s | Re-sync both speakers | 3 blinks |
| Hold 10 s | Forget both speakers | 6 blinks |

The button is BOOTSEL on a Pico and BOOT on an ESP32. The LED is the on-board
LED (GPIO2 on most ESP32 boards). It also blinks once at startup when
Bluetooth is ready.

Don't hold the ESP32's BOOT button while resetting or powering it, as that
puts the chip into its download mode.

## Serial console

The regular Pico builds and all ESP32 builds have a serial console at 115200
baud. Every key acts immediately, without Enter.

- In Chrome or Edge on any OS: https://googlechromelabs.github.io/serial-terminal/
- macOS: `screen /dev/cu.usbmodem* 115200` (Pico) or `screen /dev/cu.usbserial-* 115200` (ESP32)
- Linux: `picocom -b 115200 /dev/ttyACM0` (Pico) or `/dev/ttyUSB0` (ESP32)
- Windows: [PuTTY](https://www.putty.org/), connection type Serial, your COM port, speed 115200

Opening the port may reset an ESP32. That's normal.

| Key | Action |
| --- | --- |
| `s` | Print status |
| `v` | Status every 5 s on/off (turns itself off after 10 minutes) |
| `+` `-` | Wired output 10 ms later / earlier (saved) |
| `g` `G` | Wired output gain down / up 10 % (saved) |
| `n` | Cycle noise shaping order 0, 1, 2 (saved) |
| `r` | Re-sync speakers |
| `d` | Disconnect speakers (they reconnect) |
| `f` | Forget speakers |
| `a` | Automatic re-sync on/off until reboot |
| `y` `t` | Experimental sync options, see [design.md](design.md#experiments) |
| `p` | ESP32 only: cycle Bluetooth transmit power |
| `x` | ESP32 only: check the DAC pins with the ADC |
| `h` | ESP32 only: Bluetooth debug log (stops when playback starts) |

## Resetting

- Pairing new speakers: hold the button for 10 seconds, or press `f` in the
  console.
- Removing your phone: forget the splitter in the phone's Bluetooth settings,
  then pair again.
- Erasing everything: on a Pico, run `picotool erase -a` or flash Raspberry
  Pi's `flash_nuke.uf2`, then flash the splitter again. On an ESP32, use
  Erase Flash in the web flasher or `esptool.py --chip esp32 erase_flash`.
