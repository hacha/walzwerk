/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha */
/* Walzwerk's CPU bench (bench.h). The sounds are rough on purpose; what matters is that each track costs about what
 * its real voice will: the same oscillators, filters and envelopes, done the way RhinoTiger does them (the
 * envelopes and the filters' coefficients once every 16 samples, straight lines between; the clippers polynomials).
 *
 * A block: the sequencer first (which sixteen-sample segment each hit lands on), then the voices, each into its own
 * buffer and through its strip into the core's sums, then the bus. With the second core, TOM .. ATMOS and the extra
 * voices are its job, into sums of their own. */
#include "bench.h"
#include "plat.h"
#define inline inline __attribute__((always_inline))   /* fastmath.h's functions inlined everywhere: the RAM code may
                                                        * call nothing in the flash */
#include "fastmath.h"
#undef inline

#define CR 16u                         /* samples to a control segment */
#define MAXN 256u
#define NSEG (MAXN / CR)
#define DT (1.0f / BN_SR)
#define AI inline __attribute__((always_inline))

static AI float clampf(float x, float lo, float hi) { return x < lo ? lo : x > hi ? hi : x; }
static AI float flushf(float x) { return x < 1e-20f && x > -1e-20f ? 0.0f : x; }

bn_ctl_t bn;

static const char *const NAME[BN_NTRACK] = {"KICK", "LOW", "CLAP", "HAT", "OPEN", "RIDE", "TOM", "METAL", "LOOP",
                                            "STAB", "ATMOS"};
const char *bn_track_name(int t) { return t >= 0 && t < BN_NTRACK ? NAME[t] : ""; }

/* ------------------------------------------------------------------ parts --- */
static AI float clip3(float x)     /* a cubic soft clip: x - 4x^3/27, flat at +-1 from |x| 1.5 */
{
    if (x > 1.5f)
        return 1.0f;
    if (x < -1.5f)
        return -1.0f;
    return x - 0.148148148f * x * x * x;
}

typedef struct { float s1, s2; } svf_t;
typedef struct { float a1, a2, a3, k; } svfc_t;
static AI void svf_set(svfc_t *c, float hz, float q)   /* (Simper's trapezoidal SVF) */
{
    float g = fm_tanf(FM_PI * clampf(hz, 20.0f, 18000.0f) * DT);
    c->k = 1.0f / q;
    c->a1 = 1.0f / (1.0f + g * (g + c->k));
    c->a2 = g * c->a1;
    c->a3 = g * c->a2;
}
static AI float svf_run(svf_t *s, const svfc_t *c, float x, float *bp)   /* the low-pass; bp the band */
{
    float v3 = x - s->s2, v1 = c->a1 * s->s1 + c->a2 * v3, v2 = s->s2 + c->a2 * s->s1 + c->a3 * v3;
    s->s1 = 2.0f * v1 - s->s1;
    s->s2 = 2.0f * v2 - s->s2;
    *bp = v1;
    return v2;
}

static AI float nz(uint32_t *s)    /* -1..1 */
{
    *s = *s * 1664525u + 1013904223u;
    return (float)(int32_t)*s * (1.0f / 2147483648.0f);
}

static AI float blep(float ph, float inc, float rinc)   /* the polyBLEP residual at a saw's wrap */
{
    float t;
    if (ph < inc) {
        t = ph * rinc;
        return t + t - t * t - 1.0f;
    }
    if (ph > 1.0f - inc) {
        t = (ph - 1.0f) * rinc;
        return t * t + t + t + 1.0f;
    }
    return 0.0f;
}
static AI float saw(float *ph, float inc, float rinc)
{
    float p = *ph, y = 2.0f * p - 1.0f - blep(p, inc, rinc);
    p += inc;
    if (p >= 1.0f)
        p -= 1.0f;
    *ph = p;
    return y;
}

static AI float note_hz(float note) { return 440.0f * fm_exp2f((note - 69.0f) * (1.0f / 12.0f)); }

/* the oscillators' sine (bn.sine): 0 fastmath's (degree 13), 1 a degree-7 polynomial on a quarter, 2 a table of 1024
 * with straight lines between. A phase in turns, any value */
#define SINT_N 1024
static float SINT[SINT_N + 2];
static int sinmode;
static AI float osc_sin(float ph)
{
    float x, y, y2;
    int i;
    if (sinmode == 0)
        return fm_sin_turns(ph);
    ph -= (float)(int32_t)ph;          /* to 0..1 */
    if (ph < 0.0f)
        ph += 1.0f;
    if (sinmode == 2) {
        x = ph * (float)SINT_N;
        i = (int32_t)x;
        x -= (float)i;
        return SINT[i] + x * (SINT[i + 1] - SINT[i]);
    }
    x = ph < 0.5f ? ph : ph - 1.0f;    /* -0.5..0.5, then folded to -0.25..0.25 */
    if (x > 0.25f)
        x = 0.5f - x;
    else if (x < -0.25f)
        x = -0.5f - x;
    y = x * 6.28318531f;
    y2 = y * y;
    return y * (1.0f + y2 * (-0.166666667f + y2 * (0.00833333333f + y2 * -0.000198412698f)));
}

/* ----------------------------------------------------------------- voices --- */
typedef struct {
    float t;                           /* seconds since the hit, < 0 silent */
    float vel, amp;                    /* the amplitude at the segment's end (the next one starts from it) */
    float ph[6], ph2[3];
    uint32_t ip[6];                    /* the fast hats' squares: integer phases */
    float note;
    uint32_t nz;
    svf_t f, f2, f3, dj;
    svfc_t c, c2, c3, djc;
} voice_t;

static voice_t V[BN_NTRACK], STB[4], EXV[BN_MAXEXTRA];
static uint8_t trig[BN_NTRACK][NSEG];  /* this block's hits: 1 + a note index, 0 none */
static uint8_t trig_ex[NSEG];
static int8_t loop_note[16] = {0, 0, 3, 0, 7, 0, 10, 12, 0, 3, 0, 5, 0, 7, 3, 0};

/* what the block runs with: the switches, read once as it begins (the second core reads only this) */
static struct {
    uint32_t on;
    int stab_notes, fx, extra, fast;
    float sp16;                        /* samples to a sixteenth */
} blk;

/* the sums: each core its own */
typedef struct { float dl[MAXN], dr[MAXN], sl[MAXN], sr[MAXN], echo[MAXN], rev[MAXN]; } acc_t;
static PLAT_POOL acc_t ACC[2];
static float kick_mono[MAXN], kick_env[NSEG];
static float buf2[2][MAXN];            /* a voice's own output, per core */

static AI void hit(voice_t *v, float vel, float note)
{
    v->t = 0.0f;
    v->vel = vel;
    v->note = note;
}

/* the tables the voices read: in RAM (not const), as the RAM code wants them */
static float LEVEL[BN_NTRACK] = {0.9f, 0.55f, 0.35f, 0.18f, 0.16f, 0.12f, 0.35f, 0.18f, 0.25f, 0.2f, 0.15f};
static float PAN[BN_NTRACK] = {0.0f, 0.0f, 0.05f, 0.3f, -0.25f, 0.2f, -0.3f, 0.35f, -0.1f, 0.0f, 0.0f};
static float SEND_E[BN_NTRACK] = {0.0f, 0.0f, 0.15f, 0.1f, 0.1f, 0.05f, 0.2f, 0.3f, 0.3f, 0.5f, 0.2f};
static float SEND_R[BN_NTRACK] = {0.0f, 0.0f, 0.3f, 0.1f, 0.15f, 0.2f, 0.25f, 0.3f, 0.2f, 0.5f, 0.6f};
static float SQ[2][6] = {{307.9f, 456.6f, 554.4f, 784.0f, 810.0f, 1200.0f},
                               {353.0f, 512.0f, 621.0f, 873.0f, 1004.0f, 1351.0f}};
static int8_t CHORD[4] = {0, 3, 7, 10};

/* -------------------------------------------------------------------- bus --- */
#define ECHO_N 32768u                  /* 0.74 s */
static PLAT_POOL int16_t echo_buf[2][ECHO_N];
static uint32_t echo_w;
static float echo_lp[2];

#define RV_N 4
static uint16_t RV_LEN[RV_N] = {1557, 1867, 2251, 2617};
static uint16_t AP_LEN[2] = {225, 341};
static PLAT_POOL float rv_buf[1557 + 1867 + 2251 + 2617];
static PLAT_POOL float ap_buf[225 + 341];
static uint16_t rv_pos[RV_N], ap_pos[2];
static float rv_lp[RV_N];

#define RU_A 1123u
#define RU_B 1871u
static PLAT_POOL float ru_buf[RU_A + RU_B];
static uint16_t ru_pos[2];
static float ru_lp[2];
static svf_t ru_f;
static svfc_t ru_c;

/* the voices, the strips and the bus as first written (bn.fast 0); bench_fast.inc has them written for speed */
static acc_t *ACCP;                    /* the sums the bus reads: ACC, or the fast voices' ACCF */
#define FN(x) x##_f
#define ATTR
#include "bench_dsp.inc"
#undef FN
#undef ATTR
#define CALL(fn, ...) fn##_f(__VA_ARGS__)

volatile uint32_t bn_ticks[BN_NTICK];

/* the tracks of one core: 0 the first (KICK .. RIDE), 1 the second's (TOM .. ATMOS and the extra voices); each
 * track's time counted (plat_ticks24, on whichever core runs it) */
static void voices(int core, uint32_t n)
{
    acc_t *a = &ACC[core];
    float *o = buf2[core];
    uint32_t i, t0;
    int t, lo = core ? T_TOM : T_KICK, hi = core ? T_ATMOS : T_RIDE;
    for (i = 0; i < n; i++)
        a->dl[i] = a->dr[i] = a->sl[i] = a->sr[i] = a->echo[i] = a->rev[i] = 0.0f;
    for (t = lo; t <= hi; t++) {
        int drum = t <= T_METAL;
        if (!(blk.on >> t & 1u))
            continue;
        t0 = plat_ticks24();
        switch (t) {
        case T_KICK: CALL(r_kick, &V[t], trig[t], kick_mono, n); break;
        case T_LOW: CALL(r_low, &V[t], trig[t], o, n); break;
        case T_CLAP: CALL(r_clap, &V[t], trig[t], o, n); break;
        case T_HAT: CALL(r_metalhat, &V[t], trig[t], o, n, 0.035f, 7000.0f, 0, 0); break;
        case T_OPEN: CALL(r_metalhat, &V[t], trig[t], o, n, 0.25f, 6000.0f, 1, 0); break;
        case T_RIDE: CALL(r_metalhat, &V[t], trig[t], o, n, 0.9f, 5500.0f, 1, 1); break;
        case T_TOM: CALL(r_tom, &V[t], trig[t], o, n); break;
        case T_METAL: CALL(r_fm3, &V[t], trig[t], o, n, 72.0f); break;
        case T_LOOP: CALL(r_loop, &V[t], trig[t], o, n); break;
        case T_STAB: CALL(r_stab, trig[t], o, n, blk.stab_notes); break;
        default: CALL(r_atmos, &V[t], o, n); break;
        }
        if (t != T_KICK)           /* the kick goes straight to the bus (no strip: the rumble and the duck read it) */
            CALL(strip, t, &V[t], o, n, a, drum);
        bn_ticks[t] += plat_ticks24() - t0;
    }
    if (core == 1 && blk.extra) {
        t0 = plat_ticks24();
        for (t = 0; t < blk.extra; t++) {
            CALL(r_fm3, &EXV[t], trig_ex, o, n, 60.0f + 5.0f * (float)t);
            CALL(strip, T_METAL, &EXV[t], o, n, a, 0);
        }
        bn_ticks[BN_TICK_EXTRA] += plat_ticks24() - t0;
    }
}

#include "bench_fast.inc"

static void job2(uint32_t n)
{
    if (blk.fast)
        voices_fast(1, n);
    else
        voices(1, n);
}

/* -------------------------------------------------------------- sequencer --- */
static uint32_t tick;                  /* sixty-fourths since PLAY */
static float pos;                      /* samples into the current sixty-fourth */
static uint32_t ex_rot;

/* the groove (stress 0): sixteenths each track strikes */
static const uint16_t GROOVE[BN_NTRACK] = {0x1111u, 0xCCCCu, 0x1010u, 0xAAAAu, 0x4444u, 0x5555u, 0x2848u, 0x8080u,
                                           0x5249u, 0x0400u, 0x0001u};
static void sequence(uint32_t n)
{
    uint32_t s;
    int t;
    float sp64 = blk.sp16 * 0.25f;
    for (s = 0; s < n / CR; s++) {
        for (t = 0; t < BN_NTRACK; t++)
            trig[t][s] = 0;
        trig_ex[s] = 0;
        if (!bn.playing)
            continue;
        pos += (float)CR;
        while (pos >= sp64) {
            uint32_t st = (tick >> 2) & 15u, sub = tick & 3u;
            pos -= sp64;
            for (t = 0; t < BN_NTRACK; t++) {
                int go;
                if (bn.stress == 0)
                    go = sub == 0u && (GROOVE[t] >> st & 1u);
                else if (bn.stress == 1)
                    go = sub == 0u;
                else
                    go = t == T_KICK ? sub == 0u : 1;
                if (go)
                    trig[t][s] = (uint8_t)(1 + (t == T_LOOP ? loop_note[st] : t == T_LOW ? (st & 1u) * 12 : (int)(st & 3u)));
            }
            if (sub == 0u || bn.stress >= 2)
                trig_ex[s] = (uint8_t)(1 + (ex_rot++ & 7u));
            tick++;
        }
    }
}

/* ----------------------------------------------------------------- render --- */
static int used_two;
int bn_two_used(void) { return used_two; }

void bn_init(void)
{
    int t;
    for (t = 0; t < BN_NTRACK; t++) {
        V[t].t = -1.0f;
        V[t].nz = 0x9E3779B9u * (uint32_t)(t + 1);
    }
    for (t = 0; t < BN_MAXEXTRA; t++)
        EXV[t].t = -1.0f;
    STB[0].t = -1.0f;
    V[T_ATMOS].t = 0.0f;
    bn.on = (1u << BN_NTRACK) - 1u;
    bn.bpm = 150;
    bn.stress = 2;
    bn.stab_notes = 4;
    bn.fx = 3;
    bn.extra = 0;
    bn.two = 1;
    bn.playing = 1;
    bn.sine = 0;
    bn.fast = 0;
    for (t = 0; t < SINT_N + 2; t++)
        SINT[t] = fm_sin_turns((float)t / (float)SINT_N);
}

void bn_render(float *l, float *r, uint32_t n)
{
    int on2;
    uint32_t t0;
    if (n > MAXN)
        n = MAXN;
    blk.on = bn.on;
    blk.stab_notes = bn.stab_notes < 1 ? 1 : bn.stab_notes > 4 ? 4 : bn.stab_notes;
    blk.fx = bn.fx;
    blk.extra = bn.extra < 0 ? 0 : bn.extra > BN_MAXEXTRA ? BN_MAXEXTRA : bn.extra;
    blk.fast = bn.fast;
    sinmode = bn.sine < 0 ? 0 : bn.sine > 2 ? 2 : bn.sine;
    blk.sp16 = BN_SR * 60.0f / (float)(bn.bpm < 60 ? 60 : bn.bpm) * 0.25f;
    if (!bn.playing && (V[T_ATMOS].t >= 0.0f))
        blk.on &= 1u << T_ATMOS;       /* stopped: only the atmosphere goes on (the voices ring out silently) */
    sequence(n);
    on2 = bn.two && plat_cpu2_on() && plat_cpu2_run(job2, n);
    ACCP = blk.fast ? ACCF : ACC;
    if (blk.fast)
        voices_fast(0, n);
    else
        voices(0, n);
    if (on2) {
        if (plat_cpu2_wait() != 0)
            job2(n), on2 = 0;
    } else {
        job2(n);
    }
    used_two = on2;
    t0 = plat_ticks24();
    CALL(bus, l, r, n);
    bn_ticks[BN_TICK_BUS] += plat_ticks24() - t0;
}
