# Design notes

Measurements, dead ends and gotchas from building this. Read this before
changing the code, or if you wonder why something works the way it does.

```
Source ──A2DP──▶ splitter ──A2DP──▶ speaker 1
(phone/PC)          │      └─A2DP──▶ speaker 2
                    └──PWM (Pico) / DAC (ESP32), delayed──▶ AUX
```

## Why the splitter drives both speakers itself

Many speakers can link up with each other ("party mode"), but only with the
same brand and model, through an app or a button combo, and often only when
they're paired to nothing else. Here every speaker pairs only with the
splitter, the phone pairs only with the splitter, and the splitter sends the
same audio to each speaker. That works with any mix of speakers.

## Bluetooth: forwarding, not re-encoding

- The splitter is an A2DP sink for the source and an A2DP source for
  each speaker, using BTstack on both boards.
- Every link is pinned to one SBC configuration: 44.1 kHz, joint stereo,
  16 blocks, 8 subbands, loudness allocation. Every A2DP device must support
  it, so the source's SBC frames can be forwarded to the speakers
  untouched. There's no decode/re-encode, no extra quality loss, and very
  little CPU.
- Radio throughput is the limit. Three links at bitpool 53 (~330 kbit/s
  each) is a lot. On a Pico W the speakers first got only ~80 % of frames.
  The fixes:
  1. Fill each outgoing packet up to the speaker's maximum payload (~880
     bytes) instead of one-in-one-out. Fewer, fuller packets use the radio far
     better.
  2. More controller ACL buffers (`MAX_NR_CONTROLLER_ACL_BUFFERS` 3 → 6), so
     packets for both speakers overlap.

  That gave 0 drops at bitpool 53 on the bench. In a moving car the Pico W
  still dropped frames at 53 and needed 45, which is the Pico default. The
  ESP32 carries 53 with the speaker queues barely used.
- Paging and scanning steal radio time from the speakers. So the page timeout
  is 2 s, reconnect attempts while playing are every 15 s, and scanning for
  new speakers only happens while nothing plays.
- Speakers are found by inquiry and accepted by Bluetooth class of device
  (Audio/Video, audio-output service bits, speaker/headphone minor class) or
  by a name filter. Pairing is "just works" (no PIN). The addresses are kept
  in flash.

## Keeping two speakers in sync

- Without care, two speakers ended up ~1 s apart: the first was starved while
  the splitter paged the second. Whenever a speaker joins or the source
  starts, all speakers are paused and restarted together (`resync()`), so
  each starts from the same frame with an empty buffer. By ear they're then
  about 1 ms apart. A start is only sent once every speaker has confirmed its
  pause, because a start that arrives while a pause is still in flight can be
  ignored, leaving one speaker seconds late.
- The speakers have no shared clock, and a frame dropped for only one
  speaker moves it ~3 ms ahead for good. So the speakers are restarted
  together automatically in quiet gaps: at least 400 ms below about −60
  dBFS, typically between songs. That happens at most every 2 minutes, or
  sooner after the incoming audio ran dry. It's inaudible in a real gap.
- Speakers don't send A2DP delay reports in practice, so the splitter can't
  measure their latency. That's why the wired output's delay is tuned by ear.

## One timeline for every output

The source sends in bursts. Gaps of up to ~180 ms were seen in a car, and the
burst pattern differs between apps. Incoming SBC frames go into a FIFO,
and a pacer (every 2 ms) releases them at a steady real-time rate to the
speakers and to the AUX decoder at the same moment. That way all outputs see
one timeline, and the AUX-vs-speakers offset doesn't depend on the app.

- The pacer aims to keep ~150 ms in the FIFO. A PI controller trims its rate
  by up to ±500 ppm to follow the source's clock: smoothed over ~8 s, P term
  60 ppm per 10 ms of error, and an I term capped at ±300 ppm that learns the
  clock offset.
- Sources send slightly slow for the first ~20 s after play starts. That isn't
  a clock difference, so the I term only learns after 10 s.
- A backlog far above the target (after a stall) is cut at once rather than
  played out slowly over minutes.
- Catch-up after a late tick must not be capped low. The run loop can be held
  up ~40 ms, and an early 20 ms cap made the feed run 0.4 % slow.

## Wired output

The source's SBC frames are also decoded (bluedroid decoder, ~21 % of a
Pico core) into a ring buffer that doubles as the delay line: the audio
queued in the ring *is* the AUX delay. The output plays at the pacer's rate,
plus a small correction that holds the ring at the target. Big errors
(>50 ms) are fixed with a jump: silence inserted or audio skipped. Button
presses apply exactly 10 ms at once, the same way.

### Pico W: PWM with no external parts

- Two GPIOs on one PWM slice, switching at 488 kHz (125 MHz / 256; 586 kHz
  on the 150 MHz Pico 2 W). DMA writes one 32-bit word per PWM period into the
  slice's compare register (both channels at once).
- Core 1 owns the output: linear-interpolation resampling from 44.1 kHz to the
  carrier rate, plus first-order error-feedback noise shaping, which makes
  the 8-bit PWM behave like ~14 bits in the audio band.
- Noise hunting, by ear on an AUX input:
  - Putting the Pico W's regulator in PWM mode (CYW43 `WL_GPIO1` high) gave
    clearly less noise.
  - Pins held at GND were silent, and pins at 3.3 V gave a mild hiss (supply
    noise). PWM at 50 % gave obvious static, so the switching itself was the
    main source.
  - Running the right channel in antiphase (the two pins never switch
    together) was the quietest.
  - Carrier 488 vs 244 vs 122 kHz, and soft vs sharp edges: no audible
    difference.
  - Second-order noise shaping added audible hiss; first-order didn't.
  - The hiss is fixed in volts, so a ~3 V p-p full-scale signal with the
    amplifier turned down keeps it lowest.
- A silence gate (fading the output to 0 V when nothing plays) was tried
  and left off. Every fade tried (linear, raised-cosine, 150 and 400 ms)
  made an audible "bzzt", and an instant switch pops. The code is still in
  `pwm_audio_set_gate()`.
- USB data is audible. A faint buzz that rose with volume was the USB
  link to the computer, and it was gone on a power bank. Hence the
  `STANDALONE` build with USB off.
- Gotchas:
  - `cyw43_arch_init()` doesn't power the radio; the first cyw43 call does
    (~0.5 s firmware load). Do that before starting audio, or core 0 stalls
    and the ring drains.
  - Turning phase-correct mode off can leave the PWM counter counting down
    through all 65536 counts (audio at ~0.4 % speed). The carrier setup resets
    the whole PWM block.
  - Reading BOOTSEL briefly disconnects the flash (the button shares the
    flash chip-select pin). Core 1 is parked in RAM with the multicore
    lockout during the read, and RP2040 and RP2350 read the pin from different
    register bits.
  - A flash write (saving a setting) stalls core 0 briefly; one speaker once
    dropped 7 frames during one.

### ESP32: the built-in DACs

- GPIO25 / GPIO26, driven by I2S0 DMA in alternating mode at 500 kHz per
  channel (160 MHz / (32 × 10), an integer divider for a clean clock). The
  same resampling and first-order noise shaping bring 16 bits down to the
  DAC's 8.
- It's a real analog voltage, so there's no switching carrier, and digital
  silence is a perfectly steady voltage. The PWM version's idle hiss is gone
  by construction. A 1 s raised-cosine fade-in of the midpoint at boot avoids
  a pop.
- Core 1 runs only the output (~24 % load). BTstack and the Bluetooth
  controller run on core 0.
- The AUX delay includes the fixed DMA buffer (~12 ms), so the saved delay is
  the real output delay.
- Gotchas:
  - The controller allows 2 Classic links by default. Source + two
    speakers needs 3 (`CONFIG_BTDM_CTRL_BR_EDR_MAX_ACL_CONN=4`). Without it,
    the third link is silently refused.
  - In alternating mode, the DAC driver's `freq_hz` is the per-channel
    rate. It's measured at runtime and shown in the status line.
  - The ADC driver powers the DAC down on any pad it samples
    (`CONFIG_ADC_DISABLE_DAC_OUTPUT`, off here), which would silence the
    output. With it off, `x` reads both pins back.
  - Heap is tight. BTstack mallocs ~10 KB per link. A fixed 80 KB ring +
    40 KB DMA left ~3 KB, and BTstack rejected the phone with "limited
    resources" (0x0D). The ring is now sized from free heap with a 56 KB
    reserve.
  - The HCI packet log at 115200 baud stalls BTstack while streaming, so it
    switches itself off when playback starts.
  - NVS writes (saving a setting) pause both cores. The DMA buffer covers
    that.
  - `idf_component_register` ignores `SRC_DIRS` when `SRCS` is given. The
    trimmed BTstack component adds the port files with `target_sources`.

## Experiments

These are serial toggles, off by default:

- `y`, shared drops: when one speaker's queue is full, drop the frame for
  both, so they stay aligned. It sounded worse: every congestion glitch then
  hit both speakers.
- `t`, resync on stall: when any speaker goes ≥200 ms without data, re-sync
  at the next quiet gap instead of waiting for the 2-minute interval. With it
  off, stalls are only counted. A gap in the *incoming* audio long enough to
  empty the buffer always makes a re-sync due.

## Open questions

- How well the automatic re-sync keeps up with long stretches without gaps
  (DJ mixes, crossfade).
- Per-speaker delay for mixed speaker models. The speakers don't report their
  latency, so this would need a manual offset per speaker.
- Sending a delay report to the source, so video apps can compensate for the
  splitter's latency.
- Hardware testing on the Pico 2 W.

## Source layout

| Path | Purpose |
|---|---|
| `config/splitter_config.h` | User settings, shared by both boards |
| `pico/src/hub.c` | Pico firmware: Bluetooth, forwarding, sync, button, console |
| `pico/src/pwm_audio.c/.h` | Pico wired output: core 1, DMA, resampling, noise shaping |
| `pico/config/btstack_config.h` | BTstack configuration (Pico) |
| `esp32/main/hub.c` | ESP32 firmware (same structure as the Pico's) |
| `esp32/main/dac_audio.c/.h` | ESP32 wired output on the built-in DACs |
| `esp32/components/btstack*` | Trimmed BTstack ESP32 port (Classic + SBC only) and its config |
| `esp32/sdkconfig.defaults` | ESP-IDF settings (Classic-only controller, 3+ links, 240 MHz, …) |
| `scripts/` | Release build and privacy check |
