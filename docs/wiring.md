# Wiring

The wired output is three connections, left, right and ground, to any
line-level input: a car stereo's AUX jack, an amplifier's line input, powered
speakers, a mixer or a soundbar. Don't connect it to headphones, passive
speakers or a microphone input.

## Pinout

### Pico W and Pico 2 W

| Pin | GPIO | Signal | 3.5 mm plug | RCA |
| ---: | --- | --- | --- | --- |
| 19 | GP14 | Left | Tip | White, centre pin |
| 20 | GP15 | Right | Ring | Red, centre pin |
| 18 | GND | Ground | Sleeve | Both shells |

Pins 18 to 20 are the last three on the left side when you look at the board
from the top with the USB socket pointing up.

The pins can be moved with `PICO_PIN_AUX_LEFT` in
[`config/splitter_config.h`](../config/splitter_config.h). Left has to be an
even GPIO; right is always the next pin up.

### ESP32

| Pin | Signal | 3.5 mm plug | RCA |
| --- | --- | --- | --- |
| GPIO25 | Left | Tip | White, centre pin |
| GPIO26 | Right | Ring | Red, centre pin |
| GND | Ground | Sleeve | Both shells |

GPIO25 and GPIO26 are the ESP32's only DAC pins, so these are fixed. Boards
label them `25`, `D25` or `IO25`; layouts vary between boards.

## Making the cable

The cheapest way is to cut a 3.5 mm stereo cable in half (one with a TRS
plug: tip, ring, sleeve) and solder the three wires to the board. Wire colours
vary. Red is usually right; white, blue, green or yellow is left; bare or
braided wire is ground. Check with a multimeter against the plug before you
trust them. The thin coloured wires are often enamel coated, and solder won't
take until you burn the coating off with the iron or scrape it with a knife.

A 3.5 mm jack breakout board is tidier: three wires to the board, and any
normal AUX cable plugs into it. For a home amplifier, use a 3.5 mm to RCA
cable, or wire RCA sockets directly.

Keep the wires short, twist them together if you can, and keep them away from
the antenna. On a Pico W that's the end opposite the USB socket; on an ESP32
module it's the end with the PCB antenna.

## Power

Any 5 V USB source works: a power bank, a phone charger, a computer, or a car
USB port. The board draws 50 to 150 mA. Power banks and chargers give the
cleanest audio; computers and car ports can add noise (see
[tuning.md](tuning.md#noise-on-the-wired-output)).

In a car, use a proper USB adapter. Never connect the board to 12 V.

When building the splitter into something else, a Pico accepts 1.8 to 5.5 V
on VSYS (pin 39), and most ESP32 DevKits take 5 V on the `5V` or `VIN` pin.
Check your board's documentation before powering it from that pin and USB at
the same time.

## Optional parts

Most setups don't need any of these. [tuning.md](tuning.md) tells you when
they help.

### Low-pass filter

The Pico's output is PWM at 488 kHz (586 kHz on the Pico 2 W). Nearly every
input filters that out, but a few don't. Per channel:

```
GP14 ──[ 1 kΩ ]──┬───── left (tip)
                 │
              [ 3.3 nF ]
                 │
GND ─────────────┴───── ground (sleeve)
```

Do the same for GP15 and the right channel. The corner frequency is about
48 kHz, so there's no audible treble loss and the carrier drops by about
20 dB. For more filtering, use 6.8 nF (about 23 kHz). The ESP32 doesn't need
this.

### DC blocking capacitor

Both boards' outputs sit at around 1.6 V DC. AUX and line inputs normally
block that. If yours doesn't (a loud thump at power-up, distorted sound), add
a 10 µF capacitor in series with each channel, with the positive lead towards
the board.

### Ground loop isolator

For hum or engine whine, a plug-in 3.5 mm ground loop isolator between the
splitter and the amplifier is the no-soldering fix.

## Enclosures

Plastic is fine. A metal case or a spot under a metal panel blocks Bluetooth
and causes dropouts. Leave a hole for reaching the button, and ideally one for
seeing the LED.
