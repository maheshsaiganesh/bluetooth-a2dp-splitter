# Third-party notices

bluetooth-a2dp-splitter's own code is MIT licensed (see [LICENSE](LICENSE)). The
firmware is built on the projects below, which keep their own licenses. The
prebuilt firmware files on the Releases page contain code from all of them.

| Component | Used in | License |
|---|---|---|
| [BTstack](https://github.com/bluekitchen/btstack) © BlueKitchen GmbH | Pico + ESP32 | BlueKitchen license (below): **non-commercial use**, except under Raspberry Pi's license for Pico W / Pico 2 W |
| SBC codec from Android's bluedroid (inside BTstack) © The Android Open Source Project, Open Interface North America | Pico + ESP32 | Apache 2.0 |
| [Raspberry Pi Pico SDK](https://github.com/raspberrypi/pico-sdk) © Raspberry Pi Ltd | Pico | BSD 3-Clause |
| [cyw43-driver](https://github.com/georgerobotics/cyw43-driver) © George Robotics | Pico | Free for use with Raspberry Pi RP2040/RP2350 products (see the driver's LICENSE.RP) |
| [ESP-IDF](https://github.com/espressif/esp-idf) © Espressif Systems | ESP32 | Apache 2.0 (the Bluetooth controller is a binary library under Espressif's terms) |

Some files in `esp32/components/btstack/` are copied from BTstack's ESP32
port and keep their BlueKitchen license headers. Parts of `pico/src/hub.c` and
`esp32/main/hub.c` are adapted from BTstack's `a2dp_source_demo.c` and
`a2dp_sink_demo.c`, and BTstack's license applies to those parts.

## What this means in practice

- **Personal use** of either version, including building it into your own car
  or home setup: fine.
- **Pico W / Pico 2 W, commercial use:** Raspberry Pi has licensed BTstack for
  use with its wireless boards and products built on them. See `LICENSE.RP` in
  the Pico SDK's `src/rp2_common/pico_btstack/` for the exact terms.
- **ESP32, commercial use** (selling devices running this firmware, for
  example) needs a commercial BTstack license from
  [BlueKitchen](https://bluekitchen-gmbh.com).

## BTstack license

```

Copyright (C) 2009 BlueKitchen GmbH
All rights reserved 

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:

1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.

3. Neither the name of the copyright holders nor the names of
   contributors may be used to endorse or promote products derived
   from this software without specific prior written permission.

4. Any redistribution, use, or modification is done solely for
   personal benefit and not for any commercial purpose or for
   monetary gain.

THIS SOFTWARE IS PROVIDED BY BLUEKITCHEN GMBH AND CONTRIBUTORS
``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL BLUEKITCHEN 
GMBH OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
SUCH DAMAGE.
```
