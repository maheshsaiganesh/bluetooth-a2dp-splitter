# Tuning

- [Sync the wired output](#sync-the-wired-output)
- [Noise on the wired output](#noise-on-the-wired-output)
- [Dropouts on the speakers](#dropouts-on-the-speakers)
- [Speakers drifting apart](#speakers-drifting-apart)
- [Settings](#settings)
- [Reading the status line](#reading-the-status-line)

## Sync the wired output

Bluetooth speakers buffer audio before playing it, usually 100 to 250 ms.
The wired output has no such buffer, so the splitter holds it back by a fixed
delay (180 ms by default). Every speaker model is different, so set it once by
ear:

1. Put a Bluetooth speaker next to the wired system's speaker, or sit where
   you hear both equally.
2. Play something with sharp, sparse hits. A metronome track works well, and
   so does a song with a clear snare.
3. If you hear each hit twice, the two are out of sync:
   - wired output first: press the button once (10 ms later)
   - Bluetooth speaker first: press it twice (10 ms earlier)
4. Repeat until each hit sounds like one.

The value is saved. `+` and `-` in the serial console do the same thing.

Most setups end up between 150 and 250 ms. Car stereos, AV receivers and
soundbars add their own processing delay, so they need less. The maximum is
500 ms on the Pico and 400 ms on the ESP32. If the wired side is slower than
the speakers even at 0 ms, look for a low-latency or game mode on the
amplifier; the splitter can delay the wired output but not the speakers.

With two different speaker models, sync to the one nearest where you listen.

## Noise on the wired output

Start by working out what the noise follows:

| Symptom | Likely cause |
| --- | --- |
| Buzz that gets louder with the volume, board powered from a computer or car USB port | [USB data](#buzz-that-follows-the-volume) |
| Low hum, or whine that rises and falls with a car's engine | [Ground loop](#hum-or-engine-whine) |
| Rhythmic buzzing, chirps or ticking, worse while the speakers play | [Radio bursts](#rhythmic-buzz-or-chirps) |
| Soft steady hiss, mostly between songs (Pico) | [PWM noise floor](#steady-hiss-pico) |
| Whistle or high tone on one particular amplifier (Pico) | [Unfiltered carrier](#whistle-or-high-tone-pico) |
| Distortion on loud passages | [Level too high](#distortion) |
| Thump at power on or off | [DC step](#thumps) |

A quick test: run the board from a power bank, connect nothing to play, and
turn the amplifier up. What's left comes from the board and its wiring.
Whatever went away came from the power source.

### Buzz that follows the volume

USB data traffic leaks into the output whenever the board is plugged into
something that talks to it, like a computer or a car stereo's USB port.

- Power it from a power bank or a plain charger. The buzz goes away entirely.
- If the Pico has to stay on a computer or car USB port, flash the standalone
  build, which has USB turned off.
- With the regular build, periodic status output stops on its own after 10
  minutes (`v` stops it right away). That reduces the traffic but doesn't
  eliminate it.

### Hum or engine whine

This is a ground loop: the board's ground reaches the amplifier through the
AUX cable and also through the power supply, and current flowing around that
loop ends up in the audio.

1. Run the board from a power bank. This breaks the loop and is the most
   reliable fix.
2. Put a 3.5 mm ground loop isolator (a small inline transformer, a few
   dollars) between the splitter and the amplifier.
3. In a car, try a USB port that's part of the head unit rather than a
   separate 12 V adapter. If that port talks USB, use the Pico standalone
   build.
4. Check the ground wire's solder joint. A poor ground makes every kind of
   noise worse.

### Rhythmic buzz or chirps

Each Bluetooth transmission draws a pulse of current from the 3.3 V rail, and
the wired output is generated from that rail.

- On the ESP32, lower the transmit power: `p` in the console steps through
  0, +3, +6 and +9 dBm. Less power is quieter but has less range.
- Keep the AUX wires short, twist them together, and route them away from the
  antenna end of the board. Shielded cable helps.
- Solder a 100 µF electrolytic and a 100 nF ceramic capacitor between 3V3 and
  GND, close to the board.
- Cheap car USB adapters are often noisy. Try a better one or a power bank.

### Steady hiss (Pico)

The Pico produces audio by switching pins very fast (PWM), which leaves a
small constant noise floor. The ESP32 doesn't have this, because its DACs hold
a steady voltage during silence.

- Keep the gain high and the amplifier low. The hiss is fixed in volts, so a
  stronger signal puts it further below the music. The default is 90 %; `G`
  raises it to 100 %.
- Try the noise shaping order with `n`. The default of 1 is usually the
  cleanest; 2 can add hiss and 0 adds grain.
- Keep the phone's volume high and turn down the amplifier instead.
- Add the [low-pass filter](wiring.md#low-pass-filter).

### Whistle or high tone (Pico)

A few inputs don't filter out the roughly 500 kHz PWM carrier: some class-D
amplifier boards, USB audio interfaces, and long unshielded cables. Add the
[low-pass filter](wiring.md#low-pass-filter).

### Distortion

At full scale the output is about 3 V peak to peak, similar to a phone's
headphone jack at full volume. Some inputs can't take that. Press `g` until
the distortion goes away, usually somewhere around 60 to 70 %, or just turn
the phone down a little. If the output is too quiet, raise it with `G`.

### Thumps

The output ramps up gently at boot, but some amplifiers still thump when the
board gets power. Power the splitter before switching on the amplifier. A
loud thump together with distortion means the input isn't AC-coupled; add the
[DC blocking capacitor](wiring.md#dc-blocking-capacitor).

## Dropouts on the speakers

The radio carries three audio links at once, one in and two out. Crackles or
short gaps on the speakers mean that's too much for the conditions. Press `s`
in the console and look at each speaker's `dropped` count and the source's
`max gap`.

- Keep the splitter within a few metres of both speakers with a clear line of
  sight. Metal boxes, metal panels and people's bodies all block 2.4 GHz.
- Busy 2.4 GHz Wi-Fi, a phone hotspot or lots of Bluetooth devices nearby all
  compete for the same band. Moving Wi-Fi to 5 GHz helps.
- Lower `SOURCE_MAX_BITPOOL` in `config/splitter_config.h` and rebuild. The
  Pico default is 45 (try 40 or 35), and the ESP32 default is 53 (try 45).
- On the ESP32, raise the transmit power with `p`, as long as it doesn't add
  noise to the wired output.
- If a Pico W won't stay clean where you use it, an ESP32 probably will.

If all outputs glitch at the same moment, the problem is between the phone
and the splitter. Move them closer together. Macs lower their bitrate when
their radio is busy; `SOURCE_MIN_BITPOOL` (35) stops it from dropping low
enough to sound hollow.

## Speakers drifting apart

Two Bluetooth speakers don't share a clock, so they drift apart by a few
milliseconds over time. The splitter restarts them together during a quiet
moment: at least 0.4 s of near-silence, which usually means between songs.
It does this at most every two minutes, or sooner if the incoming audio ran
dry. Holding the button for two seconds forces a re-sync.

- DJ mixes and crossfade leave no gaps, so hold the button when you notice
  drift, or turn crossfade off.
- With podcasts, a re-sync during a pause can clip the first syllable on the
  speakers. Raise `SILENCE_RESYNC_MS` to something like 800.
- `AUTO_RESYNC_INTERVAL_MS 0` turns automatic re-sync off.

## Settings

| Setting | Default | How to change | Persists |
| --- | --- | --- | --- |
| Wired delay | 180 ms | button, `+` `-`, `AUX_DEFAULT_DELAY_MS` | yes |
| Wired gain | 90 % | `g` `G`, `AUX_GAIN_PERCENT` | yes |
| Noise shaping | 1 | `n`, `AUX_SHAPING` | yes |
| Transmit power (ESP32) | controller default | `p` | no |
| Bitrate | 35 to 45 (Pico), 35 to 53 (ESP32) | `SOURCE_MIN_BITPOOL`, `SOURCE_MAX_BITPOOL` | build |
| Auto re-sync | every 2 min, gaps of 0.4 s | `AUTO_RESYNC_INTERVAL_MS`, `SILENCE_RESYNC_MS` | build |

Values in `config/splitter_config.h` need a rebuild ([building.md](building.md)).
Values saved with the button or the console take priority over them; erase the
board to go back to the defaults.

## Reading the status line

`s` prints one long line. Split up, it looks like this (ESP32 format; the
Pico's AUX section differs slightly):

```
status: source playing, in 5123 pkts, bad 0, max gap 61 ms, bitpool 53-53
 | Speaker 1 streaming, sent 4087, dropped 0, max gap 41 ms, max queue 2
 | Speaker 2 streaming, sent 4085, dropped 0, max gap 45 ms, max queue 3
 | auto resyncs 2, stalls 0, shared drops 0
 | feed on, buffer 151 ms (avg 150), pace 12 ppm, starved 0, overflow 0
 | AUX delay 180 ms (ring avg 168 ms + DMA 12 ms), trim 14 ppm, jumps 0, underruns 0, ...
```

- `max gap` (source): longest pause between packets from the phone. Above
  about 150 ms the buffer runs dry, `starved` goes up, and everything stutters.
- `bitpool`: the bitrate the phone is using; 53 is the best.
- `dropped` (speaker): frames that couldn't be sent in time. A few are fine;
  a count that keeps climbing means a weak link. `max queue` near 10 means the
  same.
- `stalls`: times a speaker went 200 ms without data.
- `pace`: how far the splitter speeds up or slows down to follow the phone's
  clock. A few hundred ppm is normal.
- `jumps`, `underruns` (AUX): corrections and gaps in the wired output. Both
  should stay at or near zero.
