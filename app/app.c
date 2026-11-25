/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha */
/* Walzwerk, for now its CPU bench: the eleven tracks and the bus of dsp/bench.c play, and the screen shows how much
 * of each audio block's time the render took (its own reading, from plat_ticks24 around bn_render), with
 * fm1-base's own (plat_cpu_pct), the blocks over 70 % and 90 %, and the xruns.
 *
 * Controls (taps and knobs only):
 *   K1 BPM 100..180      K2 STRESS (GROOVE / FULL / RATCHET)      K3 STAB notes 1..4      K4 FX (NONE / ECHO / +REV / ALL)
 *   PRESETS  extra three-operator FM voices, 0..8 (the headroom, in voices)
 *   SEL      the second core on or off (when it runs)
 *   HOME     the peak, the max and the counts from zero
 *   PLAY     plays or stops (stopped: the atmosphere alone)
 *   ALGORITHM  the oscillators' sine: POLY13 (fastmath's) / POLY7 / TABLE
 *   FX       the voices as first written (PLAIN) or as written for speed (FAST: the table's sine whatever SINE says)
 *   white keys 1..11  a track on or off; key 12 all on
 * Part of the unity build (device/unity.c, host/plat_host.c), after the platform: gfx.c and announce.c are in scope. */
#include "fastmath.h"
#include "bench.h"

/* ------------------------------------------------------------------ audio --- */
static float eng_l[APP_BLOCK], eng_r[APP_BLOCK], gain_now;
static int cpu2_ok;                    /* plat_cpu2_set(1) answered: the second core runs */

/* the readings: the render's ticks per block, as % x10 of the block's time */
static volatile uint32_t st_last, st_peak, st_max, st_blocks, st_over70, st_over90, st_overload;
static volatile uint32_t st_sum, st_n;  /* for the average the screen shows (it takes and clears them) */

void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    uint32_t i, t0 = plat_ticks24(), dt, pct, budget;
    float gain = (float)master_q12 / 4096.0f * 8388000.0f;
    bn_render(eng_l, eng_r, n);
    dt = plat_ticks24() - t0;
    budget = n * 1000000u / 44100u * PLAT_TICKS_PER_US;
    pct = dt * 1000u / budget;
    st_last = pct;
    if (pct > st_peak)
        st_peak = pct;
    if (pct > st_max)
        st_max = pct;
    st_blocks++;
    if (pct > 700u)
        st_over70++;
    if (pct > 900u)
        st_over90++;
    st_sum += pct;
    st_n++;
    for (i = 0; i < n; i++) {
        gain_now += (gain - gain_now) * 0.004f;
        lr[2 * i] = (int32_t)(eng_l[i] * gain_now);
        lr[2 * i + 1] = (int32_t)(eng_r[i] * gain_now);
    }
}

void app_panic(void) { bn.playing = 0; }
void app_overload(void) { st_overload++; }

void app_init(void)
{
    bn_init();
    cpu2_ok = plat_cpu2_set(1) == 0;
}

/* --------------------------------------------------------------------- UI --- */
static struct {
    char msg[2][24];
    uint32_t msg_until, keys, btn, shown_at;
    uint32_t avg, peak;                /* % x10: the last second's average and peak */
    uint32_t part[BN_NTICK];           /* % x10 of a block: each track's, the extra voices', the bus's, last second */
    uint8_t redraw;
} ui;

static void text_cat(char *d, const char *s)
{
    while (*d)
        d++;
    while (*s)
        *d++ = *s++;
    *d = 0;
}

static void int_text(int32_t v, char *b)
{
    char t[12];
    int n = 0;
    uint32_t u = (uint32_t)(v < 0 ? -v : v);
    do
        t[n++] = (char)('0' + u % 10u);
    while ((u /= 10u) && n < 11);
    if (v < 0)
        *b++ = '-';
    while (n)
        *b++ = t[--n];
    *b = 0;
}

static void pct_text(uint32_t x10, char *b)   /* 123 -> "12.3%" */
{
    char t[12];
    int_text((int32_t)(x10 / 10u), b);
    text_cat(b, ".");
    int_text((int32_t)(x10 % 10u), t);
    text_cat(b, t);
    text_cat(b, "%");
}

void app_say(const char *a, const char *b)
{
    uint32_t i;
    for (i = 0; i < 23u && a && a[i]; i++)
        ui.msg[0][i] = a[i];
    ui.msg[0][i] = 0;
    for (i = 0; i < 23u && b && b[i]; i++)
        ui.msg[1][i] = b[i];
    ui.msg[1][i] = 0;
    ui.msg_until = plat_ms() + 1300u;
    ui.redraw = 1;
    if (ann_on()) {
        char t[48];
        t[0] = 0;
        text_cat(t, ui.msg[0]);
        text_cat(t, " ");
        text_cat(t, ui.msg[1]);
        ann_say(t, 0, ANN_NOW);
    }
}

static const char *const STRESS_NAME[3] = {"GROOVE", "FULL", "RATCHET"};
static const char *const FX_NAME[4] = {"NONE", "ECHO", "+REV", "ALL"};
static const char *const SINE_NAME[3] = {"POLY13", "POLY7", "TABLE"};

static void reset_stats(void)
{
    st_peak = st_max = st_blocks = st_over70 = st_over90 = st_overload = 0;
    ui.peak = 0;
    app_say("RESET", "");
}

static int knob(int v, int e, int lo, int hi)
{
    v += e;
    return v < lo ? lo : v > hi ? hi : v;
}

static void input(void)
{
    static const uint8_t WK[16] = PLAT_WHITE_KEYS;
    uint32_t keys, btn = plat_buttons(), k;
    int32_t e;
    char t[16];
    touch_poll();
    keys = touch_keys();
    for (k = 0; k < 16u; k++) {        /* white keys: tracks on and off; the 12th all on */
        uint32_t bit = 1u << WK[k];
        if (!(keys & bit) || (ui.keys & bit))
            continue;
        if (k < (uint32_t)BN_NTRACK) {
            bn.on ^= 1u << k;
            app_say(bn_track_name((int)k), bn.on >> k & 1u ? "ON" : "OFF");
        } else if (k == 11u) {
            bn.on = (1u << BN_NTRACK) - 1u;
            app_say("ALL", "ON");
        }
    }
    for (k = 0; k < NB; k++) {
        uint32_t bit = 1u << k;
        if (!(btn & bit) || (ui.btn & bit))
            continue;
        if (k == B_SEL) {
            bn.two = !bn.two;
            app_say("CORES", bn.two && cpu2_ok ? "2" : "1");
        } else if (k == B_HOME) {
            reset_stats();
        } else if (k == B_FX) {
            bn.fast = !bn.fast;
            app_say("CODE", bn.fast ? "FAST" : "PLAIN");
        } else if (k == B_PLAY) {
            bn.playing = !bn.playing;
            app_say(bn.playing ? "PLAY" : "STOP", "");
        }
    }
    if ((e = plat_enc(EN_K1)) != 0) {
        bn.bpm = knob(bn.bpm, e, 100, 180);
        int_text(bn.bpm, t);
        app_say("BPM", t);
    }
    if ((e = plat_enc(EN_K2)) != 0) {
        bn.stress = knob(bn.stress, e, 0, 2);
        app_say("STRESS", STRESS_NAME[bn.stress]);
    }
    if ((e = plat_enc(EN_K3)) != 0) {
        bn.stab_notes = knob(bn.stab_notes, e, 1, 4);
        int_text(bn.stab_notes, t);
        app_say("STAB NOTES", t);
    }
    if ((e = plat_enc(EN_K4)) != 0) {
        bn.fx = knob(bn.fx, e, 0, 3);
        app_say("FX", FX_NAME[bn.fx]);
    }
    if ((e = plat_enc(EN_PRESET)) != 0) {
        bn.extra = knob(bn.extra, e, 0, BN_MAXEXTRA);
        int_text(bn.extra, t);
        app_say("EXTRA FM", t);
    }
    if ((e = plat_enc(EN_ALGO)) != 0) {
        bn.sine = knob(bn.sine, e, 0, 2);
        app_say("SINE", SINE_NAME[bn.sine]);
    }
    plat_enc(EN_SELECT);
    if (keys != ui.keys || btn != ui.btn)
        ui.redraw = 1;
    ui.keys = keys;
    ui.btn = btn;
    {
        uint32_t lit = 0;
        for (k = 0; k < (uint32_t)BN_NTRACK; k++)
            if (bn.on >> k & 1u)
                lit |= 1u << WK[k];
        plat_glow(1);
        plat_leds(btn | (bn.playing ? 1u << B_PLAY : 0u) | (bn.two && cpu2_ok ? 1u << B_SEL : 0u) |
                  (bn.fast ? 1u << B_FX : 0u), lit);
    }
}

void app_input_only(void) { input(); }

static void row(int32_t y, const char *label, const char *value, uint16_t c)
{
    cv_text(8, y, &FONT_XS, label, C_GRAY);
    cv_text(96, y, &FONT_XS, value, c);
}

static void draw(void)
{
    char t[32], u[16];
    uint32_t i, k, now = plat_ms();
    int two = bn_two_used();
    cv_begin(240, 32, C_BLACK);
    if (now < ui.msg_until) {
        int32_t x = cv_text(10, 6, &FONT_B, ui.msg[0], C_WHITE);
        cv_text(x + 8, 6, &FONT_B, ui.msg[1], C_HI);
    } else {
        cv_text(10, 6, &FONT_B, "WALZWERK", C_WHITE);
        cv_text(150, 10, &FONT_XS, "CPU BENCH", C_HI);
    }
    cv_blit(0, 0);

    cv_begin(240, 144, C_BLACK);
    pct_text(ui.avg, t);               /* the readings */
    cv_text(8, 0, &FONT_XS, "LOAD (1 S AVG)", C_GRAY);
    cv_text(8, 12, &FONT_L, t, C_WHITE);
    pct_text(ui.peak, t);
    cv_text(124, 0, &FONT_XS, "PEAK (1 S)", C_GRAY);
    cv_text(124, 12, &FONT_L, t, ui.peak > 900u ? C_WHITE : C_HI);
    pct_text(st_max, t);
    row(44, "MAX", t, C_HI);
    int_text((int32_t)plat_cpu_pct(), t);
    text_cat(t, "%");
    row(55, "BASE'S CPU", t, C_HI);
    int_text((int32_t)st_over70, t);
    text_cat(t, " / ");
    int_text((int32_t)st_over90, u);
    text_cat(t, u);
    text_cat(t, " / ");
    int_text((int32_t)st_overload, u);
    text_cat(t, u);
    row(66, ">70 >90 OVER", t, C_HI);
    pct_text(ui.part[BN_TICK_BUS], t);
    text_cat(t, "  ");
    pct_text(ui.part[BN_TICK_EXTRA], u);
    text_cat(t, u);
    row(77, "BUS  EXTRA", t, C_HI);
    int_text((int32_t)plat_xruns(), t);
    text_cat(t, "  ");
    text_cat(t, two ? "2" : "1");
    if (!cpu2_ok)
        text_cat(t, "  (NO 2ND)");
    else if (plat_cpu2_gave_up()) {
        text_cat(t, "  (GAVE UP ");
        int_text(plat_cpu2_gave_up(), u);
        text_cat(t, u);
        text_cat(t, ")");
    }
    row(88, "XRUNS  CORES", t, C_HI);
    int_text(bn.bpm, t);               /* the configuration */
    text_cat(t, "  ");
    text_cat(t, STRESS_NAME[bn.stress]);
    row(102, "BPM  STRESS", t, C_WHITE);
    int_text(bn.stab_notes, t);
    text_cat(t, "  ");
    text_cat(t, FX_NAME[bn.fx]);
    text_cat(t, "  +");
    int_text(bn.extra, u);
    text_cat(t, u);
    row(113, "STAB  FX  EXTRA", t, C_WHITE);
    t[0] = 0;
    text_cat(t, bn.fast ? "TABLE" : SINE_NAME[bn.sine]);
    text_cat(t, "  ");
    text_cat(t, bn.fast ? "FAST" : "PLAIN");
    row(124, "SINE  CODE", t, C_WHITE);
    cv_blit(0, 36);

    cv_begin(240, 50, C_BLACK);        /* the tracks: lit when on, each with its share of a block */
    for (i = 0; i < (uint32_t)BN_NTRACK; i++) {
        int32_t x = 4 + (int32_t)(i % 6u) * 39, y = (int32_t)(i / 6u) * 25;
        int on = bn.on >> i & 1u;
        cv_rect(x, y, 37, 24, on ? C_HI : C_LINE);
        cv_text(x + (37 - text_w(&FONT_T, bn_track_name((int)i))) / 2, y, &FONT_T, bn_track_name((int)i),
                on ? C_BLACK : C_GRAY);
        pct_text(ui.part[i], t);
        for (k = 0; t[k + 1]; k++)
            ;
        t[k] = 0;                      /* (no %: the cell is narrow) */
        cv_text(x + (37 - text_w(&FONT_T, t)) / 2, y + 11, &FONT_T, t, on ? C_BLACK : C_DIM);
    }
    cv_blit(0, 190);
}

void app_ui_init(void)
{
    touch_on(1);
    lcd_fill(0, 0, 240, 240, C_BLACK);
    ui.redraw = 1;
}

void app_frame(void)
{
    uint32_t now = plat_ms();
    input();
    ann_tick(now);
    if (now - ui.shown_at >= 1000u) {  /* once a second: the average and the peak of that second */
        uint32_t n = st_n, k, budget = APP_BLOCK * 1000000u / 44100u * PLAT_TICKS_PER_US;
        ui.avg = n ? st_sum / n : 0u;
        for (k = 0; k < (uint32_t)BN_NTICK; k++) {
            uint32_t tk = bn_ticks[k];
            bn_ticks[k] = 0;
            ui.part[k] = n ? tk / n * 1000u / budget : 0u;   /* (a block's ticks first: 32 bits, no 64-bit divide) */
        }
        ui.peak = st_peak;
        st_sum = st_n = 0;
        st_peak = 0;
        ui.shown_at = now;
        ui.redraw = 1;
    }
    if (ui.msg_until && now >= ui.msg_until) {
        ui.msg_until = 0;
        ui.redraw = 1;
    }
    if (ui.redraw) {
        ui.redraw = 0;
        draw();
    }
}

#ifdef PLAT_HOST
int app_expect(const char *what, int *got)
{
    if (!strcmp(what, "load"))
        *got = (int)st_last;
    else if (!strcmp(what, "peak"))
        *got = (int)ui.peak;
    else if (!strcmp(what, "max"))
        *got = (int)st_max;
    else if (!strcmp(what, "two"))
        *got = bn_two_used();
    else if (!strcmp(what, "on"))
        *got = (int)bn.on;
    else
        return 0;
    return 1;
}
#endif
