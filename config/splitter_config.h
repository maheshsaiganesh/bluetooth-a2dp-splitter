// User settings for bluetooth-a2dp-splitter: the one file to edit before building.
//
// Every value has a safe default, so a build works unchanged. You can also
// override any of them without touching this file, for example:
//   Pico:  cmake ... -DSPLITTER_DEFINES="DEVICE_NAME=\"Garage Audio\";MAX_SPEAKERS=1"
//   ESP32: idf.py -DSPLITTER_DEFINES="AUX_DEFAULT_DELAY_MS=150" build
// Settings changed at run time over the serial console (AUX delay, gain, noise
// shaping) are saved in flash and win over the defaults below.
// See docs/tuning.md for what each one does to the sound.
#pragma once

// ---------------------------------------------------------------------------
// Names and pairing
// ---------------------------------------------------------------------------

// The name your phone / computer shows in its Bluetooth list.
#ifndef DEVICE_NAME
#if defined(ESP_PLATFORM)
#define DEVICE_NAME "ESP32 BT Splitter"
#else
#define DEVICE_NAME "Pico BT Splitter"
#endif
#endif

// Which speakers to pair with. The splitter scans only while it has a free
// speaker slot and nothing is playing, and only picks up devices that are in
// pairing mode.
//   ""        (default) any device that says it is a speaker or headphones
//             (Bluetooth class "Audio/Video" with the audio-output bits set).
//   "JBL"     only devices whose name contains this text (case-insensitive).
//             Use this if other people's speakers might be in pairing mode
//             nearby, or if your speaker reports an unusual device class.
#ifndef SPEAKER_NAME_FILTER
#define SPEAKER_NAME_FILTER ""
#endif

// How many Bluetooth speakers to drive: 1 or 2. With 1, the second slot is
// never filled, so the splitter never scans for another speaker.
#ifndef MAX_SPEAKERS
#define MAX_SPEAKERS 2
#endif

// PIN for very old devices that use legacy PIN pairing (almost nothing made
// after 2010 does; modern devices pair with "just works").
#ifndef LEGACY_PIN
#define LEGACY_PIN "0000"
#endif

// ---------------------------------------------------------------------------
// Wired output (AUX / line out)
// ---------------------------------------------------------------------------

// How long the wired output is held back so it lines up with the Bluetooth
// speakers (their own buffering adds latency). 150-250 ms is typical; tune by
// ear with the button (docs/tuning.md). 0 if you only use the wired output.
#ifndef AUX_DEFAULT_DELAY_MS
#define AUX_DEFAULT_DELAY_MS 180
#endif

// Output swing at full scale, % of the 3.3 V rail. 90 % is ~3 V peak-to-peak,
// about a phone's headphone jack at full volume. The background hiss is fixed
// in volts, so a large signal with the amplifier turned down is quietest.
// Lower it if loud passages distort on your amplifier's input.
#ifndef AUX_GAIN_PERCENT
#define AUX_GAIN_PERCENT 90
#endif

// Noise shaping order, 0, 1 or 2. Pushes the converter's rounding noise above
// the audible range. 1 sounds cleanest on most inputs; try 0 or 2 if you hear
// hiss (docs/tuning.md).
#ifndef AUX_SHAPING
#define AUX_SHAPING 1
#endif

// Raspberry Pi Pico only: GPIO for the left channel. Must be even; the right
// channel is the next pin up (same PWM slice). Default GP14 (pin 19) + GP15
// (pin 20).
#ifndef PICO_PIN_AUX_LEFT
#define PICO_PIN_AUX_LEFT 14
#endif
// (ESP32: the DACs are fixed in hardware at GPIO25 = left, GPIO26 = right.)

// ESP32 only: button and LED. GPIO0 is the BOOT button on DevKit boards;
// GPIO2 is the on-board LED on most of them (-1 = no LED).
#ifndef ESP32_PIN_BUTTON
#define ESP32_PIN_BUTTON 0
#endif
#ifndef ESP32_PIN_LED
#define ESP32_PIN_LED 2
#endif

// ---------------------------------------------------------------------------
// Bluetooth quality vs. reliability
// ---------------------------------------------------------------------------

// SBC bitpool range accepted from the phone/computer. It sets the bitrate on
// every link: 53 = SBC "high quality" (~330 kbit/s per link), 35 = "middle
// quality" (~240 kbit/s). Three links at 53 is a lot for one radio:
//   * Pico W / Pico 2 W: 45 by default. Drop to 40 or 35 if speakers crackle
//     or drop out, especially in a moving car or a busy 2.4 GHz area.
//   * ESP32: 53 is fine on the bench; drop to 45 if a speaker drops frames.
// The minimum keeps sources that lower the bitpool under radio load (macOS
// does) from going so low that it sounds hollow.
#ifndef SOURCE_MAX_BITPOOL
#if defined(ESP_PLATFORM)
#define SOURCE_MAX_BITPOOL 53
#else
#define SOURCE_MAX_BITPOOL 45
#endif
#endif
#ifndef SOURCE_MIN_BITPOOL
#define SOURCE_MIN_BITPOOL 35
#endif

// ---------------------------------------------------------------------------
// Keeping the speakers in sync
// ---------------------------------------------------------------------------

// Two Bluetooth speakers have no shared clock, so they slowly drift apart.
// The splitter restarts them together in a quiet gap (between songs) at most
// this often. 0 turns automatic resync off (hold the button 2 s to resync).
#ifndef AUTO_RESYNC_INTERVAL_MS
#define AUTO_RESYNC_INTERVAL_MS 120000
#endif

// How long the audio must stay quiet (below about -60 dBFS) to count as a gap.
// Raise it (e.g. 800) if resyncs clip the start of words in podcasts.
#ifndef SILENCE_RESYNC_MS
#define SILENCE_RESYNC_MS 400
#endif
