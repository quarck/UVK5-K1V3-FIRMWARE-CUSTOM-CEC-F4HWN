/* CURVE leaf: steady-state spectrum renderer: one solid bar per measured bin,
 * and in manual dB a dotted outline of the last 5 to 10 s maximum. */
#include "spectrum_app.h"

static void pixel(spectrum_state_t *s, uint8_t x, uint8_t y)
{
    uint8_t *const p = &s->A->fb[y >> 3][x];
    *p |= (uint8_t)(1u << (y & 7u));
}

static uint8_t isqrt16(uint16_t n)
{
    if (!n) return 0u;
    uint16_t x = n, y = (uint16_t)((x + 1u) >> 1);
    while (y < x) { x = y; y = (uint16_t)((x + n / x) >> 1); }
    return (uint8_t)x;
}

static uint8_t rssi_y(spectrum_state_t *s, uint16_t rssi)
{
    const int32_t lo = s->settings.db_min * 2;
    const int32_t hi = s->settings.db_max * 2;
    const int32_t range = hi - lo;
    const int32_t db = sp_clamp(sp_rssi_dbm(rssi) * 2, lo, hi);
    if (range <= 0) return SP_DRAW_BOTTOM;
    const uint8_t linear = (uint8_t)(((db - lo) * (SP_DRAW_BOTTOM - SP_DRAW_TOP) + range / 2) / range);
    const uint8_t compressed = isqrt16((uint16_t)linear * (SP_DRAW_BOTTOM - SP_DRAW_TOP));
    return (uint8_t)(SP_DRAW_BOTTOM - ((uint16_t)linear + compressed) / 2u);
}

/* Nearest neighbour on purpose: a column shows the bin it falls in, never a
 * value interpolated between two of them. */
static uint8_t bin_of(uint8_t bars, uint8_t x)
{
    return (uint8_t)(((uint16_t)x * bars) >> 7);
}

/* The screen row of each bin, and the hold buckets. */
static void build_rows(spectrum_state_t *s, uint8_t row[SP_WIDTH], uint8_t bars)
{
    const uint32_t now = s->A->ticks_ms();
    if (s->hold_reset || s->hold_max != s->settings.db_max) {
        /* Rows mean nothing once the window or the top of the scale moves.
         * db_min moves with the noise floor at each sweep: not watched. */
        sp_memset(s->hold_open, SP_ROW_NONE, SP_WIDTH);
        sp_memset(s->hold_closed, SP_ROW_NONE, SP_WIDTH);
        s->hold_max = s->settings.db_max; s->hold_ms = now;
        s->hold_reset = false;
    } else if (now - s->hold_ms >= SP_HOLD_MS) {
        sp_memcpy(s->hold_closed, s->hold_open, SP_WIDTH);
        sp_memset(s->hold_open, SP_ROW_NONE, SP_WIDTH);
        s->hold_ms = now;
    }
    for (uint8_t i = 0; i < bars; i++) {
        const uint16_t r = s->rssi_history[i];
        row[i] = (!r || r == SP_RSSI_INVALID) ? SP_ROW_NONE : rssi_y(s, r);
        if (row[i] < s->hold_open[i]) s->hold_open[i] = row[i];
    }
}

static void draw_bars(spectrum_state_t *s, const uint8_t row[SP_WIDTH], uint8_t bars)
{
    for (uint8_t x = 0; x < SP_WIDTH; x++) {
        const uint8_t i = bin_of(bars, x), top = row[i];
        if (top != SP_ROW_NONE)
            for (uint8_t y = top; y <= SP_DRAW_BOTTOM; y++) pixel(s, x, y);
        if (!s->settings.manual) continue;
        const uint8_t a = s->hold_open[i], b = s->hold_closed[i];
        const uint8_t h = a < b ? a : b;
        if (h < top && !((x + h) & 1u)) pixel(s, x, h);
    }
}

static void ticks(spectrum_state_t *s)
{
    const uint32_t start = sp_start(), span = sp_end() - start;
    const uint32_t near = span / SP_WIDTH;
    const uint8_t stride = (uint8_t)(1u << s->settings.step_count);
    for (uint8_t x = 0; x < SP_WIDTH; x = (uint8_t)(x + stride)) {
        const uint32_t f = start + span * x / SP_WIDTH;
        uint8_t v = 1u;
        if (f % 10000u < near) v |= 2u;
        if (f % 50000u < near) v |= 4u;
        if (f % 100000u < near) v |= 0x18u;
        s->A->fb[5][x] |= v;
    }
    if (sp_center_mode()) {
        for (uint8_t x = 62u; x <= 66u; x++) s->A->fb[5][x] = 0x80u;
        s->A->fb[5][64] = 0xFFu;
    } else {
        for (uint8_t x = 1u; x <= 3u; x++) s->A->fb[5][x] = 0x80u;
        for (uint8_t x = 124u; x <= 126u; x++) s->A->fb[5][x] = 0x80u;
        s->A->fb[5][0] = s->A->fb[5][127] = 0xFFu;
    }
}

static void trigger(spectrum_state_t *s, const uint8_t row[SP_WIDTH], uint8_t bars)
{
    if (s->settings.trigger == SP_RSSI_INVALID || s->monitor) return;
    const uint8_t y = rssi_y(s, s->settings.trigger);
    const uint16_t major = sp_step() / 100u;
    const uint8_t step_w = (uint8_t)((major >= 100u ? 7u : major >= 10u ? 6u : 5u) * 4u);
    const uint8_t bw_w = s->settings.listen_bw ? 20u : 12u;
    for (uint8_t x = 0; x < SP_WIDTH; x += 2u) {
        if (row[bin_of(bars, x)] <= y + 1u) continue;
        if (y <= 12u && (x < step_w + 2u || x >= 126u - bw_w)) continue;
        if (s->A->fb[y >> 3][x] & (uint8_t)(1u << (y & 7u))) continue;
        pixel(s, x, y);
    }
}

void sp_curve_render(spectrum_state_t *s)
{
    uint8_t row[SP_WIDTH];
    const uint16_t count = sp_steps();
    const uint8_t bars = count > SP_WIDTH ? SP_WIDTH : (uint8_t)count;
    s->A->display_clear();
    build_rows(s, row, bars); ticks(s);
    const uint8_t x = count > 1u ? (uint8_t)((uint32_t)128u * s->peak.i / (count - 1u)) : 0u;
    for (int8_t d = -2; d <= 2; d++) {
        const int16_t q = (int16_t)x + d;
        if (q >= 0 && q < 128) {
            const uint8_t shift = (uint8_t)(d < 0 ? -d : d);
            s->A->fb[5][q] |= (uint8_t)((0x78u << shift) & 0x78u);
        }
    }
    draw_bars(s, row, bars);
    for (uint8_t q = 0u; q < SP_WIDTH; q++) {
        s->A->fb[0][q] |= s->text_cache[0][q];
        s->A->fb[1][q] |= s->text_cache[1][q];
        s->A->fb[6][q] |= s->text_cache[2][q];
    }
    trigger(s, row, bars);
}
