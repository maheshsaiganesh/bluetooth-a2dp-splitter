#include "dac_audio.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "driver/dac_continuous.h"
#include "esp_attr.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// --- ring buffer (BTstack task writes, DAC task reads) ----------------------
// ~464 ms at 44.1 kHz: room for the AUX delay (max 400 ms) plus a margin.
// Allocated at start-up; the Bluetooth controller takes much of the RAM.
#define RING_FRAMES_WANTED 20480u
#define HEAP_RESERVE_BYTES 56000u // left for BTstack: ~10 KB per phone/speaker link + margin
static uint32_t *ring;            // (uint16 right << 16) | uint16 left
static uint32_t ring_frames;
static volatile uint32_t ring_head; // written by the BTstack task
static volatile uint32_t ring_tail; // written by the DAC task
// Counters run free (their difference is the fill level, wrap-safe); each side
// keeps its own slot index because the size isn't a power of two.
static uint32_t write_pos, read_pos;

uint32_t dac_audio_queued_frames(void) { return ring_head - ring_tail; }
uint32_t dac_audio_free_frames(void) { return ring_frames - dac_audio_queued_frames(); }
uint32_t dac_audio_capacity_frames(void) { return ring_frames; }

bool dac_audio_push(int16_t left, int16_t right) {
    uint32_t head = ring_head;
    if (head - ring_tail >= ring_frames) return false;
    ring[write_pos] = ((uint32_t)(uint16_t)right << 16) | (uint16_t)left;
    if (++write_pos == ring_frames) write_pos = 0;
    ring_head = head + 1; // volatile store: Xtensa orders it after the data (memw)
    return true;
}

// --- DAC clock ----------------------------------------------------------------
// The DAC is clocked by I2S0 from the 160 MHz PLL: rate = 160 MHz / (32 * DIV).
// An integer divider gives a clean clock (the fractional divider would add
// jitter). In alternating mode that rate is *per channel* (measured: each
// stereo pair in the buffer takes one period), so DIV 10 -> 500 kHz per
// channel, 1 MHz of conversions in total, ~11x oversampled. Espressif warn of
// distortion above ~2 MHz.
#define DAC_DIV 10
#define DAC_FREQ_HZ (160000000u / (32u * DAC_DIV))
#define OUT_RATE_HZ DAC_FREQ_HZ
// DMA: DESC buffers of CHUNK stereo samples (2 bytes per DAC sample, value in
// the high byte). 6 x 2 ms = 12 ms of output buffered: rides out short stalls
// (NVS flash writes pause both cores) while staying a fixed, known latency.
#define CHUNK 1000u
#define DMA_DESC 6u
#define BUF_BYTES (CHUNK * 4u)

static dac_continuous_handle_t dac;
static uint16_t out_buf[CHUNK * 2];
static uint32_t input_rate;
static uint32_t base_step_q32, step_q32, phase_q32;
static volatile int32_t rate_trim_q20; // speed trim, parts per 2^20 (~ppm)
static int32_t prev_l, prev_r, cur_l, cur_r;
static int32_t e1l, e2l, e1r, e2r;
static volatile unsigned shaping_order = 1;
static volatile unsigned gain_percent = 90;
static volatile bool swap_lr;
static volatile int force_l = -1, force_r = -1;
static volatile uint32_t underruns;
static bool started; // don't count underruns before the first frame arrives
static int32_t gain_mult; // int16 sample -> Q16 DAC codes

// Boot fade: the pins idle at 0 V before we start; ramp the midpoint up so the
// amplifier's AC-coupled input doesn't see a 1.6 V step (a loud pop).
#define CENTER_Q16 (128 << 16)
#define RAMP_CHUNKS 500u // x 2 ms = 1 s
static uint32_t ramp_chunk;
static float ramp_curve[RAMP_CHUNKS + 1];

// Measurement
static volatile uint64_t samples_out, busy_us;
static uint64_t meas_t0_us, meas_s0;
static volatile uint32_t measured_rate;
static volatile unsigned cpu_pct;

// Error-feedback quantiser to 8 bits. Order 1: q = x + (1 - z^-1) e.
// Order 2: q = x + (1 - z^-1)^2 e (more noise pushed up, more of it in total).
static inline int32_t shape(int32_t x_q16, int32_t *e1, int32_t *e2, unsigned order) {
    int32_t u = order == 2 ? x_q16 - 2 * *e1 + *e2 : order == 1 ? x_q16 - *e1 : x_q16;
    int32_t q = (u + 0x8000) >> 16;
    if (q < 0) q = 0;
    else if (q > 255) q = 255;
    int32_t e = (q << 16) - u;
    // Keep the loop stable if we ever clip.
    if (e > 0x18000) e = 0x18000;
    else if (e < -0x18000) e = -0x18000;
    *e2 = *e1;
    *e1 = e;
    return q;
}

static void IRAM_ATTR fill(uint16_t *buf) {
    step_q32 = base_step_q32 + (uint32_t)(((int64_t)base_step_q32 * rate_trim_q20) >> 20);
    unsigned order = shaping_order;
    // full-scale int16 -> +/- (gain% of 256)/2 codes, in Q16
    gain_mult = (int32_t)(256u * gain_percent / 200u) * 2;
    int32_t g = gain_mult;
    int li = swap_lr ? 1 : 0, ri = li ^ 1;

    int fl = force_l, fr = force_r;
    if (fl >= 0) {
        if (fr < 0) fr = fl;
        for (uint32_t i = 0; i < CHUNK; i++) {
            buf[2 * i + li] = (uint16_t)(fl << 8);
            buf[2 * i + ri] = (uint16_t)(fr << 8);
        }
        return;
    }

    // Midpoint for this chunk: fixed after the boot fade, interpolated during it.
    int32_t c0 = CENTER_Q16, dc = 0;
    if (ramp_chunk < RAMP_CHUNKS) {
        c0 = (int32_t)(CENTER_Q16 * ramp_curve[ramp_chunk]);
        int32_t c1 = (int32_t)(CENTER_Q16 * ramp_curve[ramp_chunk + 1]);
        dc = (c1 - c0) / (int32_t)CHUNK;
        ramp_chunk++;
        g = 0; // nothing plays during the fade anyway
    }

    uint32_t tail = ring_tail;
    const uint32_t head = ring_head;
    for (uint32_t i = 0; i < CHUNK; i++) {
        uint32_t np = phase_q32 + step_q32;
        if (np < phase_q32) { // crossed into the next input frame
            prev_l = cur_l;
            prev_r = cur_r;
            if (head != tail) {
                uint32_t f = ring[read_pos];
                if (++read_pos == ring_frames) read_pos = 0;
                cur_l = (int16_t)(f & 0xffff);
                cur_r = (int16_t)(f >> 16);
                tail++;
                started = true;
            } else {
                cur_l = cur_r = 0;
                if (started) underruns++;
            }
        }
        phase_q32 = np;

        int32_t frac = (int32_t)(np >> 17); // 15-bit fraction
        int32_t l = prev_l + (((cur_l - prev_l) * frac) >> 15);
        int32_t r = prev_r + (((cur_r - prev_r) * frac) >> 15);
        int32_t c = c0 + dc * (int32_t)i;

        buf[2 * i + li] = (uint16_t)(shape(c + l * g, &e1l, &e2l, order) << 8);
        buf[2 * i + ri] = (uint16_t)(shape(c + r * g, &e1r, &e2r, order) << 8);
    }
    ring_tail = tail;
}

static void dac_task(void *arg) {
    (void)arg;
    for (;;) {
        uint64_t t0 = esp_timer_get_time();
        fill(out_buf);
        uint64_t t1 = esp_timer_get_time();
        busy_us += t1 - t0;
        // Blocks until a DMA buffer is free: this paces the task at the DAC rate.
        dac_continuous_write(dac, (uint8_t *)out_buf, BUF_BYTES, NULL, -1);
        samples_out += CHUNK;

        // Once a second: measured per-channel rate (after a 2 s settle) and CPU.
        uint64_t now = esp_timer_get_time();
        if (!meas_t0_us && now > 2000000) { meas_t0_us = now; meas_s0 = samples_out; busy_us = 0; }
        else if (meas_t0_us && now - meas_t0_us >= 1000000 && !measured_rate) {
            uint64_t dt = now - meas_t0_us;
            measured_rate = (uint32_t)((samples_out - meas_s0) * 1000000ull / dt);
            cpu_pct = (unsigned)(busy_us * 100 / dt);
        }
    }
}

void dac_audio_init(uint32_t input_rate_hz, unsigned gain_pct) {
    input_rate = input_rate_hz;
    gain_percent = gain_pct;
    base_step_q32 = (uint32_t)(((uint64_t)input_rate << 32) / OUT_RATE_HZ);
    step_q32 = base_step_q32;
    for (unsigned i = 0; i <= RAMP_CHUNKS; i++)
        ramp_curve[i] = (float)((1.0 - cos(M_PI * i / RAMP_CHUNKS)) / 2.0);

    // The ring is the biggest allocation. Size it from what's left so
    // BTstack keeps enough heap for its connection records (each phone or
    // speaker link mallocs a few KB when it connects; running out makes
    // BTstack refuse the connection with "limited resources").
    // RAM is split over several regions: budget from the total, but one
    // allocation must fit in the largest block.
    size_t total = heap_caps_get_free_size(MALLOC_CAP_8BIT);
    size_t largest = heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
    size_t reserve = HEAP_RESERVE_BYTES + DMA_DESC * BUF_BYTES; // DMA buffers come after
    size_t budget = total > reserve ? total - reserve : 0;
    if (budget > largest) budget = largest;
    ring_frames = (uint32_t)(budget / sizeof(uint32_t));
    if (ring_frames > RING_FRAMES_WANTED) ring_frames = RING_FRAMES_WANTED;
    ring_frames &= ~1023u;
    if (ring_frames >= 4096)
        ring = heap_caps_malloc(ring_frames * sizeof(uint32_t), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if (!ring) { printf("DAC: no memory for the audio ring\n"); return; }

    dac_continuous_config_t cfg = {
        .chan_mask = DAC_CHANNEL_MASK_ALL,
        .desc_num = DMA_DESC,
        .buf_size = BUF_BYTES,
        .freq_hz = DAC_FREQ_HZ,
        .offset = 0,
        .clk_src = DAC_DIGI_CLK_SRC_DEFAULT, // 160 MHz PLL
        .chan_mode = DAC_CHANNEL_MODE_ALTER,
    };
    ESP_ERROR_CHECK(dac_continuous_new_channels(&cfg, &dac));
    ESP_ERROR_CHECK(dac_continuous_enable(dac));
    printf("DAC: %u Hz per channel, ring %lu frames (%lu ms), DMA %lu ms\n", (unsigned)OUT_RATE_HZ,
           (unsigned long)ring_frames, (unsigned long)(ring_frames * 1000ull / input_rate),
           (unsigned long)(dac_audio_dma_frames() * 1000ull / input_rate));
    // Core 1 is ours: BTstack and the Bluetooth controller run on core 0.
    xTaskCreatePinnedToCore(dac_task, "dac", 4096, NULL, configMAX_PRIORITIES - 3, NULL, 1);
}

uint32_t dac_audio_dma_frames(void) {
    // Full DMA queue plus, on average, half the chunk being prepared.
    return (uint32_t)((uint64_t)(DMA_DESC * CHUNK + CHUNK / 2) * input_rate / OUT_RATE_HZ);
}

void dac_audio_set_rate_trim_ppm(int32_t ppm) {
    rate_trim_q20 = (int32_t)(((int64_t)ppm * 1048576) / 1000000);
}

uint32_t dac_audio_underruns(void) { return underruns; }
uint32_t dac_audio_pushed_total(void) { return ring_head; }
uint32_t dac_audio_played_total(void) { return ring_tail; }
uint32_t dac_audio_out_rate(void) { return OUT_RATE_HZ; }
uint32_t dac_audio_measured_rate(void) { return measured_rate; }
unsigned dac_audio_cpu_percent(void) { return cpu_pct; }

void dac_audio_set_shaping(unsigned order) { shaping_order = order > 2 ? 2 : order; }
unsigned dac_audio_get_shaping(void) { return shaping_order; }
void dac_audio_set_gain(unsigned pct) { gain_percent = pct > 100 ? 100 : pct; }
unsigned dac_audio_get_gain(void) { return gain_percent; }
void dac_audio_set_swap(bool s) { swap_lr = s; }

void dac_audio_force_codes(int left, int right) {
    force_r = right;
    force_l = left; // written last: fill() tests it first
}
