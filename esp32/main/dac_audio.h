// Wired audio output (AUX / line out) on the ESP32's built-in DACs, with
// no external parts: left on GPIO25, right on GPIO26.
//
// A task pinned to core 1 resamples the queued 44.1 kHz PCM up to the DAC
// rate (~500 kHz per channel) and noise-shapes it down to the DAC's 8 bits,
// which pushes the quantisation noise far above the audible band. Unlike the
// Pico's PWM, the pins carry a real analog voltage, so there's no switching
// carrier, and digital silence is a perfectly steady voltage: no hiss.
//
// The BTstack task pushes 16-bit stereo frames into a single-producer /
// single-consumer ring. Audio waiting in the ring (plus the DAC's fixed DMA
// buffer) is the AUX delay, which lines the wired output up with the speakers.
#pragma once

#include <stdbool.h>
#include <stdint.h>

// gain_pct: peak-to-peak swing at full-scale input, as % of the DAC's range
// (~3.2 V). Starts the output task on core 1.
void dac_audio_init(uint32_t input_rate_hz, unsigned gain_pct);

uint32_t dac_audio_queued_frames(void);
uint32_t dac_audio_free_frames(void);
uint32_t dac_audio_capacity_frames(void);
bool dac_audio_push(int16_t left, int16_t right);

// Audio held in the DMA buffers after it leaves the ring, in input frames.
// Fixed; the AUX delay is ring + this.
uint32_t dac_audio_dma_frames(void);

// Play slightly faster (+) or slower (-) to follow the sender's clock and keep
// the queue (= AUX delay) steady. A few hundred ppm is inaudible.
void dac_audio_set_rate_trim_ppm(int32_t ppm);

uint32_t dac_audio_underruns(void);
uint32_t dac_audio_pushed_total(void); // frames ever queued
uint32_t dac_audio_played_total(void); // frames ever played
uint32_t dac_audio_out_rate(void);      // per-channel DAC rate the resampler assumes
uint32_t dac_audio_measured_rate(void); // per-channel rate actually consumed (0 = not yet)
unsigned dac_audio_cpu_percent(void);   // core 1 time spent producing samples

// Tuning, safe to call any time from the BTstack task.
void dac_audio_set_shaping(unsigned order); // 0 = plain rounding, 1 (default), 2
unsigned dac_audio_get_shaping(void);
void dac_audio_set_gain(unsigned gain_pct);
unsigned dac_audio_get_gain(void);
void dac_audio_set_swap(bool swap_lr); // swap which pin gets which channel

// Diagnostic: hold the pins at fixed DAC codes (0..255); -1 = back to audio.
void dac_audio_force_codes(int left, int right);
