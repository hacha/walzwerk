/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha */
/* Walzwerk's engine (wz.h): the sequencer, the tracks' values for each block, the voices (voices.inc), the hands
 * (hands.inc: FLOW and AUTO PLAY) and the bus.
 *
 * A block: the hands at each bar, the sequencer (which sixteen-sample segment each hit lands on, a queue for the ones
 * swing, LATE or a ratchet puts later), each track's values for the block (params(): the song's, its lock at the step,
 * its LFO, the hands' moves), the voices (KICK .. RIDE on the first core, TOM .. ATMOS on the second when it runs),
 * then the bus: the drums driven, the rest ducked under the kick, the echo, the reverb, the kick's rumble, the
 * master's filter and the performance's effects. Everything is written as the CPU bench's FAST voices were. */
#include "wz.h"
#include "plat.h"
#define inline inline __attribute__((always_inline))
#include "fastmath.h"
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
#include <stdio.h>
#include <stdlib.h>
#endif
#undef inline

#define CR 16u                         /* samples to a control segment */
#define MAXN 256u
#define NSEG (MAXN / CR)
#define DT (1.0f / WZ_SR)
#define AI inline __attribute__((always_inline))

static AI float clampf(float x, float lo, float hi) { return x < lo ? lo : x > hi ? hi : x; }
static AI float flushf(float x) { return x < 1e-20f && x > -1e-20f ? 0.0f : x; }

wz_ctl_t wz;
wz_stat_t wz_st;
PLAT_POOL wz_song_t wz_song[2];
volatile uint8_t wz_src[WZ_NTRACK];

/* ------------------------------------------------------------------ names --- */
static const char *const NAME[WZ_NTRACK] = {"KICK", "LOW", "CLAP", "HAT", "OPEN", "RIDE", "TOM", "METAL", "LOOP",
                                            "STAB", "ATMOS"};
const char *wz_track_name(int t) { return t >= 0 && t < WZ_NTRACK ? NAME[t] : ""; }

static const char *const PNAME[WZ_NTRACK][12] = {
    {"TUNE", "DRIVE", "CLICK", "TONE", "HOLD", "RUMBLE", "DUCK", "GRIT", "ATTACK", "DECAY", "PUNCH", "SWEEP"},
    {"WAVE", "CUTOFF", "RES", "DRIVE", "FM", "SUB", "DETUNE", "GLIDE", "ATTACK", "DECAY", "ENV AMT", "ENV TIME"},
    {"TONE", "SPREAD", "BURSTS", "DRIVE", "SNARE", "BODY", "COLOR", "ROOM", "ATTACK", "DECAY", "BEND", "BEND TIME"},
    {"TONE", "METAL", "RES", "PITCH", "BELL", "DRIVE", "SPREAD", "GRIT", "ATTACK", "DECAY", "SWEEP", "SWP TIME"},
    {"TONE", "METAL", "RES", "PITCH", "BELL", "DRIVE", "SPREAD", "GRIT", "ATTACK", "DECAY", "SWEEP", "SWP TIME"},
    {"TONE", "METAL", "RES", "PITCH", "BELL", "DRIVE", "SPREAD", "GRIT", "ATTACK", "DECAY", "SWEEP", "SWP TIME"},
    {"TUNE", "TONE", "NOISE", "DRIVE", "LOWPASS", "SPREAD", "RING", "GRIT", "ATTACK", "DECAY", "BEND", "BEND TIME"},
    {"PITCH", "RATIO", "INDEX", "NOISE", "FILTER", "RES", "DRIVE", "SPREAD", "ATTACK", "DECAY", "STRIKE", "STRK TIME"},
    {"WAVE", "CUTOFF", "RES", "DRIVE", "DETUNE", "OCTAVE", "ACCENT", "GLIDE", "ATTACK", "DECAY", "ENV AMT", "ENV TIME"},
    {"CHORD", "CUTOFF", "RES", "DETUNE", "VOICES", "SPREAD", "DRIVE", "WAVE", "ATTACK", "DECAY", "ENV AMT", "ENV TIME"},
    {"COLOR", "MOTION", "DRONE", "RES", "TUNE", "SOURCE", "DARK", "GRIT", "ATTACK", "DECAY", "BLOOM", "BLM TIME"},
};
static const char *const PNAME_REST[WZ_NPAR - 12] = {"RATE", "SHAPE", "DEST", "DEPTH", "LEVEL", "PAN", "DELAY",
                                                     "REVERB", "", "ENV2 TGT", "ENV2 ATK", "ENV3 AMT", "ENV3 DEC",
                                                     "ENV3 TGT", "ENV3 ATK", "LFO2 RATE", "LFO2 SHP",
                                                     "LFO2 DEST", "LFO2 DPT"};
const char *wz_par_name(int t, int p)
{
    if (t < 0 || t >= WZ_NTRACK || p < 0 || p >= WZ_NPAR)
        return "";
    return p == P_MOD ? "ENV2 AMT" : p == P_MTIME ? "ENV2 DEC" : p < 12 ? PNAME[t][p] : PNAME_REST[p - 12];
}
static const char *const STYLE[WZ_NSTYLE] = {"HYPNOTIC", "DEEP", "HARD GROOVE", "INDUSTRIAL", "ACID",
                                              "MINIMAL"};
const char *wz_style_name(int s) { return s >= 0 && s < WZ_NSTYLE ? STYLE[s] : ""; }
static const char *const SCALE[WZ_NSCALE] = {"MINOR", "PHRYGIAN", "DORIAN", "HARMONIC", "PENTA"};
const char *wz_scale_name(int s) { return s >= 0 && s < WZ_NSCALE ? SCALE[s] : ""; }
static const int8_t SCALE_NOTES[WZ_NSCALE][7] = {{0, 2, 3, 5, 7, 8, 10}, {0, 1, 3, 5, 7, 8, 10}, {0, 2, 3, 5, 7, 9, 10},
                                                 {0, 2, 3, 5, 7, 8, 11}, {0, 3, 5, 7, 10, 12, 15}};
void wz_scale_notes(int scale, int8_t out[7])
{
    int i;
    for (i = 0; i < 7; i++)
        out[i] = SCALE_NOTES[scale >= 0 && scale < WZ_NSCALE ? scale : 0][i];
}
static const char *const FXN[WZ_NFX] = {"1/4", "1/8", "1/16", "3/16", "LP", "HP", "FLANGER", "LOW CUT",
                                        "THROW", "WASH", "DUB", "FREEZE", "RISER", "ROLL", "GATE", "CRUSH"};
const char *wz_fx_name(int i) { return i >= 0 && i < WZ_NFX ? FXN[i] : ""; }

static const uint8_t TONE_PAR[WZ_NTRACK] = {P_E3, P_E1, P_E0, P_E0, P_E0, P_E0, P_E4, P_E4, P_E1, P_E1, P_E0};
static const uint8_t DRIVE_PAR[WZ_NTRACK] = {P_E1, P_E3, P_E3, P_E5, P_E5, P_E5, P_E3, P_E6, P_E3, P_E6, P_E7};
int wz_drive_par(int t) { return t >= 0 && t < WZ_NTRACK && t != T_ATMOS ? DRIVE_PAR[t] : -1; }
static const int8_t SPREAD_PAR[WZ_NTRACK] = {-1, -1, -1, P_E6, P_E6, P_E6, P_E5, P_E7, -1, P_E5, -1};
int wz_tone_par(int t) { return t >= 0 && t < WZ_NTRACK ? TONE_PAR[t] : 0; }
/* what the LFOs' RES and WAVE move (NO_PAR: the track has none) */
#define NO_PAR 0xFFu
static const uint8_t RES_PAR[WZ_NTRACK] = {NO_PAR, P_E2, NO_PAR, P_E2, P_E2, P_E2, NO_PAR, P_E5, P_E2, P_E2, P_E3};
static const uint8_t WAVE_PAR[WZ_NTRACK] = {NO_PAR, P_E0, NO_PAR, NO_PAR, NO_PAR, NO_PAR, NO_PAR, P_E2, P_E0, P_E7,
                                            NO_PAR};
int wz_lfo_has(int t, int d)
{
    if (t < 0 || t >= WZ_NTRACK || d < 0 || d >= WZ_NLDEST)
        return 0;
    return d == LD_RES ? RES_PAR[t] != NO_PAR : d == LD_WAVE ? WAVE_PAR[t] != NO_PAR : 1;
}
const char *wz_lfo_goal(int t, int d)
{
    static const char *const N[WZ_NLDEST] = {"TONE", "DECAY", "PITCH", "LEVEL", "PAN",  "DELAY",
                                             "MOD",  "DRIVE", "REVERB", "RES", "WAVE"};
    return d < 0 || d >= WZ_NLDEST ? "" : d == LD_WAVE && t == T_METAL ? "INDEX" : N[d];
}

/* each track's sound as it begins (gen.c moves it per song) */
static const uint8_t DEF[WZ_NTRACK][P_LRATE2] = {   /* (LFO 2 begins as LFO 1: still) */
    /*        EDIT A           EDIT B           ENV 1, 2         LFO 1           MIX           (form 3: -, ENV 2 TARGET ATTACK, ENV 3) */
    /* KICK */ {40, 30, 35, 15, 20, 40, 60, 0, 0, 45, 55, 35, 50, 0, LD_TONE, 0, 85, 50, 0, 0, 0, 0, 0, 0, 30, 50, 0},
    /* LOW  */ {30, 40, 30, 20, 30, 40, 20, 0, 0, 30, 40, 30, 50, 0, LD_TONE, 0, 70, 50, 0, 5, 0, 0, 0, 0, 30, 50, 0},
    /* CLAP */ {45, 40, 50, 15, 10, 40, 30, 40, 0, 35, 20, 30, 50, 0, LD_TONE, 0, 55, 52, 10, 30, 0, 0, 0, 0, 30, 50, 0},
    /* HAT  */ {60, 50, 20, 50, 0, 10, 10, 0, 0, 25, 10, 20, 50, 0, LD_TONE, 0, 50, 58, 5, 10, 0, 0, 0, 0, 30, 50, 0},
    /* OPEN */ {50, 45, 25, 50, 10, 10, 0, 0, 0, 40, 10, 30, 50, 0, LD_TONE, 0, 45, 42, 10, 15, 0, 0, 0, 0, 30, 50, 0},
    /* RIDE */ {45, 30, 40, 55, 35, 0, 0, 0, 0, 50, 0, 20, 50, 0, LD_TONE, 0, 35, 62, 5, 20, 0, 0, 0, 0, 30, 50, 0},
    /* TOM  */ {35, 20, 30, 20, 60, 30, 20, 0, 0, 35, 40, 30, 50, 0, LD_TONE, 0, 50, 40, 15, 25, 0, 0, 0, 0, 30, 50, 0},
    /* METAL*/ {50, 40, 40, 10, 60, 30, 20, 40, 0, 30, 50, 30, 50, 0, LD_TONE, 0, 40, 65, 25, 30, 0, 0, 0, 0, 30, 50, 0},
    /* LOOP */ {20, 35, 55, 25, 20, 50, 40, 0, 0, 35, 45, 30, 50, 0, LD_TONE, 0, 50, 45, 25, 20, 0, 0, 0, 0, 30, 50, 0},
    /* STAB */ {0, 40, 25, 30, 100, 20, 10, 0, 0, 40, 40, 40, 50, 0, LD_TONE, 0, 40, 50, 45, 45, 0, 0, 0, 0, 30, 50, 0},
    /* ATMOS*/ {40, 30, 40, 40, 0, 0, 40, 0, 50, 70, 30, 50, 50, 0, LD_TONE, 0, 35, 50, 20, 60, 0, 0, 0, 0, 30, 50, 0},
};
int wz_par_default(int t, int p)
{
    if (t < 0 || t >= WZ_NTRACK || p < 0 || p >= WZ_NPAR)
        return 0;
    return DEF[t][p >= P_LRATE2 ? P_LRATE + (p - P_LRATE2) : p];
}

void wz_defaults(wz_track_t *tr, int t)
{
    int i, k;
    for (i = 0; i < WZ_NPAR; i++)
        tr->par[i] = (uint8_t)wz_par_default(t, i);
    tr->len = 16;
    tr->late = 0;
    for (k = 0; k < WZ_NLOCK; k++) {
        tr->lock_par[k] = WZ_NOLOCK;
        for (i = 0; i < WZ_STEPS; i++)
            tr->lock[k][i] = WZ_NOLOCK;
    }
    for (i = 0; i < WZ_STEPS; i++) {
        tr->step[i].v = 100;
        tr->step[i].chance = 100;
        tr->step[i].ratchet = 1;
        tr->step[i].note = 0;
    }
}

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

#define SINT_N 1024
static float SINT[SINT_N + 2];

/* ----------------------------------------------------------------- voices --- */
typedef struct {
    float t;                           /* seconds since the hit, < 0 silent */
    float vel, amp;                    /* the velocity's gain; the amplitude at the segment's end */
    float ph[6], ph8[8];
    uint32_t ip[6];                    /* the hats' squares: integer phases */
    float note, hz, pmul;              /* the note (or a drum's pitch factor), the frequency, the LFO's pitch factor */
    uint32_t nz, gc;
    int choke;
    svf_t f, f2, f3, dj;
    float gl, gr, ge, gv;              /* the strip's gains at the last block's end */
    float panj;                        /* SPREAD: this hit's pan moved */
} voice_t;

/* a track's values for the block, 0..1, and its strip */
typedef struct {
    float p[8];
    float atk, dec, mod, mtime;
    float ma[2];                       /* ENV 2's and 3's ATTACK (s; 0: none, the fall from the hit) */
    int own;                           /* ENV 2 on the voice's own target: its sweep in the voice's own code */
    uint32_t gon;                      /* what ENV 2 (off its own target) and ENV 3 move this block, 1 << TG_* */
    int gk[2];                         /* their targets (TG_*; -1: none) */
    float ga[2], gw[2], gf[2];         /* their AMOUNTs, 1 / their times, how far each goes at 100 */
    float gl, gr, ge, gv;              /* level and pan, the echo's and the reverb's sends */
    float hpf;                         /* the DJ's high-pass (the hands' moves), Hz */
} eff_t;

typedef struct { float dl[MAXN], dr[MAXN], sl[MAXN], sr[MAXN], echo[MAXN], rev[MAXN]; } acc_t;
static acc_t ACC[2];
static float kick_mono[MAXN], kick_env[NSEG];
static float scope_buf[MAXN], scope_junk[2][MAXN];   /* the scoped voice's sound this block; the others' (unread) */
volatile int8_t wz_scope[WZ_SCOPE_N];
volatile uint8_t wz_scope_ready;
static voice_t V[WZ_NTRACK];
static eff_t EF[WZ_NTRACK];
static uint8_t trig[WZ_NTRACK][NSEG], trv[WZ_NTRACK][NSEG];   /* this block's hits: 1 + a MIDI note; velocity */

#include "voices.inc"

int wz_targets(int t) { return t >= 0 && t < WZ_NTRACK ? TGT[t].n : 1; }
const char *wz_target_name(int t, int i)
{
    return t >= 0 && t < WZ_NTRACK && i >= 0 && i < TGT[t].n ? TGT[t].name[i] : "";
}

/* how far an envelope at a (0..1) of AMOUNT takes target k, as the voices lay it on (gm_seg; ENV 2 on the voice's own
 * target the same): octaves of pitch or of a filter (KICK's and CLAP's PITCH a ratio, as octaves), or what is added
 * (KICK's TONE and METAL's INDEX an FM index, DRIVE and DRONE on their 0..100) */
static float env_far(int t, int k, float gf, float a)
{
    if (k == TG_PITCH)
        return t == T_KICK ? fm_log2f(1.0f + gf * a * a) : t == T_CLAP ? fm_log2f(1.0f + gf * a) : gf * a;
    if (k == TG_TONE && t == T_ATMOS)
        return -gf * a;
    return k == TG_DRIVE || k == TG_DRONE ? 100.0f * gf * a : gf * a;
}

/* EDIT's pictures: the same expressions as the voices' (k_low, k_clap, k_metal, k_tom, k_fm3, k_loop, k_stab,
 * k_atmos), from the eight values as 0..100 */
void wz_filter(int t, const uint8_t *e8, int dark, wz_filt_t *f)
{
    float p[8];
    int k;
    for (k = 0; k < 8; k++)
        p[k] = (float)e8[k] * 0.01f;
    f->form = WZ_F_LP, f->hz2 = f->mix = 0.0f;
    switch (t) {
    case T_LOW: f->hz = 40.0f * fm_exp2f(p[1] * 7.0f), f->q = 0.6f + 7.0f * p[2] * p[2]; break;
    case T_CLAP: f->form = WZ_F_CLAP, f->hz = 600.0f * fm_exp2f(2.3f * p[0]), f->q = 1.6f, f->mix = p[6]; break;
    case T_HAT: case T_OPEN: case T_RIDE:
        f->form = t == T_RIDE ? WZ_F_RIDE : WZ_F_HP;
        f->hz = 2500.0f * fm_exp2f(2.4f * p[0]), f->q = 0.7f + 4.0f * p[2] * p[2];
        break;
    case T_TOM: f->hz = 150.0f * fm_exp2f(5.8f * p[4]), f->q = 0.8f; break;
    case T_METAL: f->form = WZ_F_BPDRY, f->hz = 300.0f * fm_exp2f(5.5f * p[4]), f->q = 0.7f + 6.0f * p[5] * p[5]; break;
    case T_LOOP: f->hz = 80.0f * fm_exp2f(p[1] * 6.5f), f->q = 0.6f + 11.0f * p[2] * p[2]; break;
    case T_STAB: f->hz = 100.0f * fm_exp2f(p[1] * 6.5f), f->q = 0.6f + 6.0f * p[2] * p[2]; break;
    case T_ATMOS:
        if (dark)
            f->hz = 150.0f * fm_exp2f(5.0f * p[6]), f->q = 0.8f;
        else
            f->form = WZ_F_BP2, f->hz = 400.0f * fm_exp2f(3.0f * p[0]), f->hz2 = 2.6f * f->hz, f->q = 1.0f + 10.0f * p[3];
        break;
    default: f->form = WZ_F_NONE, f->hz = 1000.0f, f->q = 0.7f; break;
    }
}

/* the trapezoidal SVF is its analog prototype at w = tan(pi f / fs) / tan(pi fc / fs): 1 / d, jw / d, -w^2 / d with
 * d = 1 - w^2 + jkw (low, band, high) */
static void svf_resp(float hz, float fc, float q, float *lr, float *li, float *br, float *bi)
{
    const float ny = 0.49f * WZ_SR, w = fm_tanf(FM_PI * fm_minf(hz, ny) * DT) /
                                        fm_tanf(FM_PI * clampf(fc, 20.0f, 18000.0f) * DT),
                dr = 1.0f - w * w, di = w / q, m = 1.0f / (dr * dr + di * di);
    *lr = dr * m, *li = -di * m;       /* 1 / d */
    *br = w * di * m, *bi = w * dr * m;   /* jw / d */
}
float wz_filter_db(const wz_filt_t *f, float hz)
{
    float lr, li, br, bi, r, i;
    svf_resp(hz, f->hz, f->q, &lr, &li, &br, &bi);
    switch (f->form) {
    case WZ_F_LP: r = lr, i = li; break;
    case WZ_F_HP: r = 1.0f - lr - br / f->q, i = -li - bi / f->q; break;   /* x - k bp - lp */
    case WZ_F_RIDE: r = br + 0.3f * (1.0f - lr), i = bi - 0.3f * li; break;   /* bp + 0.3 (x - lp) */
    case WZ_F_CLAP:                    /* 2 bp + COLOR 0.6 (x - lp - 0.6 bp) */
        r = 2.0f * br + f->mix * 0.6f * (1.0f - lr - 0.6f * br), i = 2.0f * bi + f->mix * 0.6f * (-li - 0.6f * bi);
        break;
    case WZ_F_BPDRY: r = 0.4f + br, i = bi; break;
    case WZ_F_BP2: {                   /* the two bands' mean */
        float l2r, l2i, b2r, b2i;
        svf_resp(hz, f->hz2, f->q, &l2r, &l2i, &b2r, &b2i);
        r = 0.5f * (br + b2r), i = 0.5f * (bi + b2i);
        break;
    }
    default: return 0.0f;
    }
    return 3.0103f * fm_log2f(fm_maxf(r * r + i * i, 1e-9f));   /* (10 log10) */
}

float wz_wave(int t, const uint8_t *e8, float ph)
{
    const float wave = (float)e8[t == T_STAB ? 7 : 0] * 0.01f, y = 2.0f * ph - 1.0f;   /* (a saw) */
    if (t == T_LOW) {                  /* the FM sine to the saws, and SUB an octave down */
        const float fmi = 3.0f * (float)e8[4] * (float)e8[4] * 1e-4f, fm = tsin(ph + tsin01(ph) * fmi * 0.159155f);
        return fm + wave * (y - fm) + (float)e8[5] * 0.01f * tsin01(0.5f * ph);
    }
    if (t == T_LOOP) {                 /* two saws to a saw less one half a turn on: a square */
        const float s3 = 2.0f * (ph < 0.5f ? ph + 0.5f : ph - 0.5f) - 1.0f;
        return 0.5f * (y + y + wave * (y - s3 - y - y));
    }
    return y + wave * (fm_fabsf(y) * 2.0f - 1.0f - y);   /* STAB: the saw to a triangle */
}

float wz_shape(int grit, float v, float x) { return grit ? x + v * (clip3(4.0f * x) * 0.6f - x) : drive(x, v); }
int wz_hold(float grit) { return grit > 0.02f ? 1 + (int)(grit * 7.0f) : 1; }

float wz_tune(int t, const uint8_t *e8)
{
    const float p0 = (float)e8[0] * 0.01f;
    switch (t) {
    case T_KICK: return WZ_KICK_HZ(p0);
    case T_TOM: return WZ_TOM_HZ(p0);
    case T_METAL: return 100.0f * fm_exp2f(3.9f * p0);
    case T_HAT: case T_OPEN: case T_RIDE: return 0.7f + 0.7f * (float)e8[3] * 0.01f;
    default: return 0.0f;
    }
}

int wz_chord(int ch, int i) { return CHORDS[clamp(ch, 0, 7)][clamp(i, 0, 3)]; }

float wz_partial(int t, const uint8_t *e8, int k)
{
    if (t == T_METAL) {                /* (as k_metal: RATIO between its places) */
        const float rx = (float)e8[1] * 0.01f * 6.99f;
        const int ri = clamp((int)rx, 0, 6);
        return RATIOS[ri] + (rx - (float)ri) * (RATIOS[ri + 1] - RATIOS[ri]);
    }
    if (t >= T_HAT && t <= T_RIDE)
        return SQ_HZ[t - T_HAT][clamp(k, 0, 5)] * wz_tune(t, e8);
    return 0.0f;
}

void wz_env(int t, const uint8_t *par, wz_env_t *o)
{
    static const uint8_t AMT[2] = {P_MOD, P_MOD2}, TIME[2] = {P_MTIME, P_MTIME2}, TG[2] = {P_MTGT, P_MTGT2},
                         ATK[2] = {P_MATK, P_MATK2};
    const float a = (float)par[P_ATK] * 0.01f, d = (float)par[P_DEC] * 0.01f;
    int j;
    t = clamp(t, 0, WZ_NTRACK - 1);
    o->atk = att_s(a, ENV[t].atk);
    o->tau = tau_s(d, ENV[t].dlo, ENV[t].dhi);
    o->hold = t == T_KICK ? KICK_HOLD * (float)par[P_E4] * 0.01f : 0.0f;
    o->spread = CLAP_SPREAD0 + CLAP_SPREAD1 * (float)par[P_E1] * 0.01f;
    o->burst = t == T_CLAP ? o->spread * (float)(1 + (int)((float)par[P_E2] * 0.01f * 4.99f)) : 0.0f;   /* (k_clap) */
    o->room = t == T_CLAP ? CLAP_ROOM_G * (float)par[P_E7] * 0.01f : 0.0f;
    o->room_tau = CLAP_ROOM_T0 + CLAP_ROOM_T1 * (float)par[P_E7] * 0.01f;
    for (j = 0; j < 2; j++) {          /* (the place as params reads it) */
        wz_menv_t *m = &o->m[j];
        const int g = clamp((int)((float)par[TG[j]] * 0.01f * ((float)TGT[t].n - 0.01f)), 0, TGT[t].n - 1),
                  k = TGT[t].tg[g];
        m->tg = g;
        m->far = env_far(t, k, TGT[t].amt[g], (float)par[AMT[j]] * 0.01f);
        m->full = env_far(t, k, TGT[t].amt[g], 1.0f);
        m->tau = tau_s((float)par[TIME[j]] * 0.01f, ENV[t].mlo, ENV[t].mhi);
        m->atk = menv_atk(t, (float)par[ATK[j]] * 0.01f);
        m->target = TGT[t].name[g];
        m->unit = k == TG_PITCH || (k == TG_TONE && t != T_KICK) ? "OCT" : "";
        m->dec = k == TG_DRIVE || k == TG_DRONE ? 0 : 1;
    }
}

float wz_env_amp(const wz_env_t *o, float s)
{
    float a;
    if (s < 0.0f)
        return 0.0f;
    if (o->burst > 0.0f && s < o->burst) {   /* CLAP's bursts */
        a = fm_expf(-(s - o->spread * (float)(int)(s / o->spread)) * CLAP_BURST_FALL);
    } else if (o->burst > 0.0f)
        a = fm_expf(-(s - o->burst) / o->tau) + o->room * fm_expf(-(s - o->burst) / o->room_tau);
    else
        a = s < o->atk ? 1.0f : s < o->atk + o->hold ? 1.0f : fm_expf(-(s - o->atk - o->hold) / o->tau);
    if (s < o->atk)
        a *= s / o->atk;
    return a;
}

float wz_env_len(const wz_env_t *o)
{
    float lo = o->atk + o->hold + o->burst, hi = lo + 60.0f;
    int i;
    for (i = 0; i < 40; i++) {
        const float mid = 0.5f * (lo + hi);
        if (wz_env_amp(o, mid) > 0.0316f)
            lo = mid;
        else
            hi = mid;
    }
    return hi;
}

/* ------------------------------------------------------------- the hands --- */
/* what the hands (hands.inc) set, the engine reads */
static float xg[WZ_NTRACK], xg_t[WZ_NTRACK];   /* a track's gain in a move (now, target) */
static float xh[WZ_NTRACK], xh_t[WZ_NTRACK];   /* its high-pass in a move, 0..1 (now, target) */
static float xh_rate[WZ_NTRACK], xg_rate[WZ_NTRACK];   /* per block */
static float tone_off[WZ_NTRACK];      /* the hands' long sweeps of a track's tone, -1..1 */
static float send_add[WZ_NTRACK];      /* an echo thrown at a part leaving */
static uint32_t amute;                 /* the arrangement's mutes */
static uint32_t fx_auto;               /* the effects the hands hold */
static int fill_on;                    /* the hands' fill: this beat */
static uint32_t mark_out;              /* the hands' phrase mark: the tracks left out over this beat */
static uint32_t turn_out;              /* the hands' turn of 32 bars: the tracks left out over its bars */
static uint32_t touched_at[WZ_NTRACK]; /* the bar the user last turned this track's values (wz_touched) */
static uint32_t rng = 0x2545F491u;
static AI uint32_t rnd(void)
{
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    return rng;
}
static AI int chance(int pct) { return (int)(rnd() % 100u) < pct; }

/* --------------------------------------------------------------- sequencer --- */
static uint32_t s16;                   /* sixteenths since PLAY */
static float pos16;                    /* samples into the current sixteenth */
static float sp16;                     /* samples to a sixteenth now */
static float bpm_now = 130.0f;
static uint32_t rep_base, rep_len,     /* REPEAT: the loop's start and length in sixteenths (0: none) */
                rep_ph;                /* (and where its first round began: 3/16 from its start on the beat) */
static int rep_on;
typedef struct { uint32_t at; uint8_t t, note, vel; } ev_t;
#define NEV 96
static ev_t evq[NEV];
static int nev;

static AI int base_note(int t, int root)
{
    int lo = root > 5 ? -12 : 0;
    switch (t) {
    case T_LOW: return 36 + root + lo;
    case T_LOOP: return 48 + root + lo;
    case T_STAB: return 48 + root;
    case T_ATMOS: return 36 + root + lo;
    default: return 60;
    }
}
static AI wz_track_t *TR(int t) { return &wz_song[wz_src[t] & 1u].tr[t]; }
static AI wz_song_t *SG(int t) { return &wz_song[wz_src[t] & 1u]; }

static void push(uint32_t at, int t, int note, int vel)
{
    if (nev >= NEV)
        return;
    evq[nev].at = at;
    evq[nev].t = (uint8_t)t;
    evq[nev].note = (uint8_t)clamp(note, 0, 126);
    evq[nev].vel = (uint8_t)clamp(vel, 1, 127);
    nev++;
}

static void hands_bar(void);           /* hands.inc */
static int phrase_turns(void);         /* hands.inc */
static void hands_step(void);
static void tempo_nudge(void);
static int fill_hit(int t, uint32_t st, int *rat, int *note, int *vel);

/* a sixteenth begins at sample at of this block: each track's step, its hit (and its ratchets) queued */
static void step(uint32_t at)
{
    static const uint8_t ORDER[WZ_NTRACK] = {T_KICK, T_LOW, T_CLAP, T_OPEN, T_HAT, T_RIDE, T_TOM, T_METAL, T_LOOP,
                                             T_STAB, T_ATMOS};
    int t, o, open_now = 0;
    uint32_t e16 = s16, swing = 0;
    const float swg = (float)SG(T_HAT)->swing * 0.01f * 0.33f;
    if (rep_on && rep_len)
        e16 = rep_base + (s16 - rep_ph) % rep_len;
    wz_st.e16 = e16;
    if (s16 & 1u)
        swing = (uint32_t)(swg * sp16);
    for (o = 0; o < WZ_NTRACK; o++) {  /* (the open hat first: where it sounds, the closed one gives way) */
        wz_track_t *tr = TR(t = ORDER[o]);
        uint32_t len = tr->len ? tr->len : 16u, idx = e16 % len;
        const wz_step_t *st = &tr->step[idx];
        int rat = st->ratchet ? st->ratchet : 1, note, vel = st->v & 127, on = (st->v & WZ_ON) != 0, k;
        uint32_t d = at + swing + (uint32_t)((float)tr->late * 0.01f * sp16);
        wz_st.pos[t] = (uint8_t)idx;
        note = base_note(t, SG(t)->root) + st->note;
        if (on && st->chance < 100 && !chance(st->chance))
            on = 0;
        if (fill_on || (fx_auto | wz.fx_held | wz.fx_latch) & (1u << FX_ROLL)) {
            int f = fill_hit(t, s16, &rat, &note, &vel);
            on = f > 0 ? 1 : f < 0 ? 0 : on;
        }
        if (!on || ((wz.mute | amute | mark_out | turn_out) >> t & 1u) || (t == T_HAT && open_now))
            continue;
        open_now |= t == T_OPEN;
        for (k = 0; k < rat; k++)
            push(d + (uint32_t)((float)k * sp16 / (float)rat), t, note, k ? vel * 3 / 4 : vel);
    }
    hands_step();
}

/* the block's hits: the queue into segments; the clock moved on (a bar begun: the hands) */
static void sequence(uint32_t n)
{
    uint32_t s;
    int t, i;
    for (t = 0; t < WZ_NTRACK; t++)
        for (s = 0; s < n / CR; s++)
            trig[t][s] = 0;
    if (wz.audition) {                 /* a key's test hit, now */
        int at = wz.audition_track;
        if (at >= 0 && at < WZ_NTRACK) {
            int nb = at == T_KICK || (at >= T_CLAP && at <= T_METAL) ? 60 : base_note(at, SG(at)->root);
            trig[at][0] = (uint8_t)(1 + clamp(nb + wz.audition - 1 - 12, 0, 126));
            trv[at][0] = wz.audition_vel ? wz.audition_vel : 100;
            if (at == T_HAT)
                V[T_OPEN].choke = 1;
        }
        wz.audition = 0;
    }
    if (wz.playing) {
        for (s = 0; s < n / CR; s++) {
            if (pos16 >= sp16) {
                if ((wz.stop_beat && (s16 & 3u) == 0u) || (wz.stop_phrase && phrase_turns())) {
                    wz.stop_beat = wz.stop_phrase = 0;   /* STOP waited for this beat, or the phrase's end: here,
                                                         * before it sounds */
                    wz.playing = 0;
                    break;
                }
                pos16 -= sp16;
                if ((s16 & 15u) == 0u)
                    hands_bar();
                if (!wz.playing)       /* the set's end: before the bar's first sixteenth sounds, as STOP's */
                    break;
                step(s * CR);
                s16++;
            }
            pos16 += (float)CR;
        }
    }
    for (i = 0; i < nev;) {            /* the queue: what lands in this block, into its segment */
        if (evq[i].at < n) {
            int tt = evq[i].t;
            uint32_t sg = evq[i].at / CR;
            trig[tt][sg] = (uint8_t)(evq[i].note + 1);
            trv[tt][sg] = evq[i].vel;
            if (tt == T_HAT)
                V[T_OPEN].choke = 1;
            if (SPREAD_PAR[tt] >= 0)
                V[tt].panj = ((float)(rnd() & 1023u) * (1.0f / 512.0f) - 1.0f) *
                             (float)TR(tt)->par[SPREAD_PAR[tt]] * 0.006f;
            wz_st.hits[tt]++;
            evq[i] = evq[--nev];
        } else {
            evq[i].at -= n;
            i++;
        }
    }
}

/* ------------------------------------------------------------ the values --- */
/* the tracks' gains, from tests/balance.txt (tools/balance.py: each alone against the kick, two songs a style), set for
 * RMS below the kick: LOW -7 dB, CLAP -13, HAT -18, OPEN -17, RIDE -24, TOM -15, METAL -16, LOOP -13, STAB -21 (it
 * hits seldom), ATMOS -21 */
static const float TRACK_GAIN[WZ_NTRACK] = {1.0f, 1.26f, 0.93f, 2.3f, 2.1f, 1.75f, 0.54f, 2.35f, 1.3f, 1.76f, 2.6f};
static const float HPF_MIN[WZ_NTRACK] = {20.0f, 28.0f, 120.0f, 400.0f, 300.0f, 250.0f, 40.0f, 80.0f, 60.0f, 90.0f,
                                         60.0f};
static const uint16_t LFO_SIXTEENTHS[9] = {1, 2, 4, 8, 16, 32, 64, 128, 256};
static float stop_g[WZ_NTRACK];        /* a part's gain in a STOP's fade, 1 normally */
static uint32_t stop_fading;           /* a bit for each part in that fade */
static int set_ended;                  /* the set ended by itself: nothing fades */

static float lfo_hold[2][WZ_NTRACK];   /* (RANDOM's value and its cycle, each LFO's) */
static uint32_t lfo_cycle[2][WZ_NTRACK];

static float lfo_value(int w, int t, int shape, float ph, uint32_t cycle)
{
    switch (shape) {
    case LS_SINE: return tsin01(ph);
    case LS_TRI: return ph < 0.5f ? 4.0f * ph - 1.0f : 3.0f - 4.0f * ph;
    case LS_DOWN: return 1.0f - 2.0f * ph;
    case LS_UP: return 2.0f * ph - 1.0f;
    case LS_SQUARE: return ph < 0.5f ? 1.0f : -1.0f;
    default:                           /* a new random value each cycle */
        if (cycle != lfo_cycle[w][t]) {
            lfo_cycle[w][t] = cycle;
            lfo_hold[w][t] = (float)(rnd() & 1023u) * (1.0f / 512.0f) - 1.0f;
        }
        return lfo_hold[w][t];
    }
}

static float frz_grab;                 /* FREEZE just pressed: the samples the reverb still takes the mix in (bus) */
static float wash_g;                   /* WASH held: how far in, over a beat (bus) */

static void params(void)
{
    int t, k;
    const uint32_t held = wz.fx_held | wz.fx_latch | fx_auto;
    const float throw_ = held & (1u << FX_THROW) ? 0.7f : 0.0f,
                wash = 0.55f * wash_g, dub = held & (1u << FX_DUB) ? 0.7f : 0.0f,
                grab = frz_grab > 0.0f ? 0.9f : 0.0f;
    /* HOME's SPACE past its middle: every track but the kick and the bass sent on further into the echo and the
     * reverb (double at 100, and some of a track that sends none) */
    const float sp_up = wz.macro[1] > 50 ? (float)(wz.macro[1] - 50) * 0.02f : 0.0f;
    {                                  /* FREEZE pressed: the reverb takes in the mix a moment, then holds it */
        static uint32_t was;
        if (held & ~was & (1u << FX_FREEZE))
            frz_grab = sp16 * 2.0f;
        else if (!(held & (1u << FX_FREEZE)))
            frz_grab = 0.0f;
        was = held;
    }
    const float frac = sp16 > 0.0f ? clampf(pos16 / sp16, 0.0f, 0.999f) : 0.0f;   /* (pos16 can pass sp16 a little) */
    for (t = 0; t < WZ_NTRACK; t++) {
        wz_track_t *tr = TR(t);
        eff_t *e = &EF[t];
        float raw[WZ_NPAR], lfo, depth, lfo2 = 0.0f, depth2 = 0.0f, lv, pan;
        int dest, dest2 = -1, idx = wz_st.pos[t];
        for (k = 0; k < WZ_NPAR; k++)
            raw[k] = (float)tr->par[k];
        for (k = 0; k < WZ_NLOCK; k++) {
            int lp = tr->lock_par[k];
            if (lp < WZ_NPAR && tr->lock[k][idx] != WZ_NOLOCK)
                raw[lp] = (float)tr->lock[k][idx];
        }
        for (k = 0; k < WZ_NPAR; k++)
            raw[k] *= 0.01f;
        {                              /* the LFOs: in time with the bars (LFO 2 only when it moves something) */
            uint32_t per = LFO_SIXTEENTHS[clamp((int)(raw[P_LRATE] * 8.99f), 0, 8)];
            float ph = ((float)(s16 % per) + frac) / (float)per;
            lfo = lfo_value(0, t, clamp((int)(raw[P_LSHAPE] * 5.99f), 0, 5), ph, s16 / per);
            depth = raw[P_LDEPTH];
            dest = clamp((int)(raw[P_LDEST] * ((float)WZ_NLDEST - 0.01f)), 0, WZ_NLDEST - 1);
            if (raw[P_LDEPTH2] > 0.0f) {
                per = LFO_SIXTEENTHS[clamp((int)(raw[P_LRATE2] * 8.99f), 0, 8)];
                ph = ((float)(s16 % per) + frac) / (float)per;
                lfo2 = lfo_value(1, t, clamp((int)(raw[P_LSHAPE2] * 5.99f), 0, 5), ph, s16 / per);
                depth2 = raw[P_LDEPTH2];
                dest2 = clamp((int)(raw[P_LDEST2] * ((float)WZ_NLDEST - 0.01f)), 0, WZ_NLDEST - 1);
            }
        }
/* the LFOs' push on goal D, each its depth times its value times k (the two on one goal add) */
#define LFO_AT(D, k) ((dest == (D) ? (k) * depth * lfo : 0.0f) + (dest2 == (D) ? (k) * depth2 * lfo2 : 0.0f))
/* a send's: from 0 up to the depth */
#define LFO_UP(D) ((dest == (D) ? 0.5f * depth * (lfo + 1.0f) : 0.0f) + \
                   (dest2 == (D) ? 0.5f * depth2 * (lfo2 + 1.0f) : 0.0f))
        for (k = 0; k < 8; k++)
            e->p[k] = raw[k];
        e->p[TONE_PAR[t]] = clampf(e->p[TONE_PAR[t]] + tone_off[t] + LFO_AT(LD_TONE, 0.5f), 0.0f, 1.0f);
        if (dest == LD_DRIVE || dest2 == LD_DRIVE)
            e->p[DRIVE_PAR[t]] = clampf(e->p[DRIVE_PAR[t]] + LFO_AT(LD_DRIVE, 0.5f), 0.0f, 1.0f);
        if ((dest == LD_RES || dest2 == LD_RES) && RES_PAR[t] != NO_PAR)
            e->p[RES_PAR[t]] = clampf(e->p[RES_PAR[t]] + LFO_AT(LD_RES, 0.5f), 0.0f, 1.0f);
        if ((dest == LD_WAVE || dest2 == LD_WAVE) && WAVE_PAR[t] != NO_PAR)
            e->p[WAVE_PAR[t]] = clampf(e->p[WAVE_PAR[t]] + LFO_AT(LD_WAVE, 0.5f), 0.0f, 1.0f);
        for (k = 0; k < 8; k++)
            wz_st.live[t][k] = (uint8_t)(e->p[k] * 100.0f + 0.5f);
        e->atk = raw[P_ATK];
        e->dec = clampf(raw[P_DEC] + LFO_AT(LD_DECAY, 0.4f), 0.0f, 1.0f);
        e->mod = clampf(raw[P_MOD] + LFO_AT(LD_MOD, 0.5f), 0.0f, 1.0f);
        e->mtime = raw[P_MTIME];
        e->ma[0] = menv_atk(t, raw[P_MATK]);
        e->ma[1] = menv_atk(t, raw[P_MATK2]);
        {                              /* ENV 2's and 3's targets: ENV 2 on the voice's own in its code, the rest here */
            const float nt = (float)TGT[t].n - 0.01f;
            const int g1 = clamp((int)(raw[P_MTGT] * nt), 0, TGT[t].n - 1),
                      g2 = clamp((int)(raw[P_MTGT2] * nt), 0, TGT[t].n - 1);
            e->own = g1 == 0;
            e->gon = 0;
            e->gk[0] = e->gk[1] = -1;
            if (g1 != 0 && e->mod > 0.0f) {
                e->gk[0] = TGT[t].tg[g1], e->ga[0] = e->mod, e->gf[0] = TGT[t].amt[g1];
                e->gw[0] = 1.0f / tau_s(e->mtime, ENV[t].mlo, ENV[t].mhi);
                e->gon |= 1u << e->gk[0];
            }
            if (raw[P_MOD2] > 0.0f) {
                e->gk[1] = TGT[t].tg[g2], e->ga[1] = raw[P_MOD2], e->gf[1] = TGT[t].amt[g2];
                e->gw[1] = 1.0f / tau_s(raw[P_MTIME2], ENV[t].mlo, ENV[t].mhi);
                e->gon |= 1u << e->gk[1];
            }
        }
        V[t].pmul = dest == LD_PITCH || dest2 == LD_PITCH ? fm_exp2f(LFO_AT(LD_PITCH, 1.0f)) : 1.0f;
        lv = raw[P_LEVEL] * raw[P_LEVEL] * 1.4f * TRACK_GAIN[t] * xg[t] * stop_g[t];
        if (dest == LD_LEVEL)          /* (down from the level, each LFO's dip a factor) */
            lv *= 1.0f - depth * (0.5f - 0.5f * lfo);
        if (dest2 == LD_LEVEL)
            lv *= 1.0f - depth2 * (0.5f - 0.5f * lfo2);
        pan = clampf((raw[P_PAN] - 0.5f) * 2.0f + LFO_AT(LD_PAN, 1.0f) + V[t].panj, -1.0f, 1.0f);
        e->gl = lv * (pan > 0.0f ? 1.0f - pan : 1.0f);
        e->gr = lv * (pan < 0.0f ? 1.0f + pan : 1.0f);
        e->ge = lv * clampf(raw[P_ECHO] * raw[P_ECHO] + LFO_UP(LD_ECHO) + send_add[t] + throw_ +
                                (t >= T_CLAP && t != T_HAT ? dub : 0.0f), 0.0f, 1.2f);
        e->gv = lv * clampf(raw[P_REVERB] * raw[P_REVERB] + LFO_UP(LD_REVERB) + wash + grab, 0.0f, 1.2f);
        if (t <= T_LOW) {              /* (no throws and washes into the low end: the mud; its own LFOs as set) */
            e->ge = lv * clampf(raw[P_ECHO] * raw[P_ECHO] + LFO_UP(LD_ECHO), 0.0f, 1.2f);
            e->gv = lv * clampf(raw[P_REVERB] * raw[P_REVERB] + LFO_UP(LD_REVERB), 0.0f, 1.2f);
        } else if (sp_up > 0.0f) {
            e->ge = e->ge * (1.0f + sp_up) + lv * 0.15f * sp_up;
            e->gv = e->gv * (1.0f + sp_up) + lv * 0.35f * sp_up;
        }
        e->hpf = HPF_MIN[t] * fm_exp2f(xh[t] * 7.0f);
    }
#undef LFO_AT
#undef LFO_UP
}

/* the hands' moves glide a block at a time */
static void glides(void)
{
    int t;
    for (t = 0; t < WZ_NTRACK; t++) {
        float d = xg_t[t] - xg[t];
        xg[t] += d > xg_rate[t] ? xg_rate[t] : d < -xg_rate[t] ? -xg_rate[t] : d;
        d = xh_t[t] - xh[t];
        xh[t] += d > xh_rate[t] ? xh_rate[t] : d < -xh_rate[t] ? -xh_rate[t] : d;
        send_add[t] *= 0.995f;
        wz_st.xf[t] = (uint8_t)(xh[t] * 255.0f);
    }
}

#include "hands.inc"

/* -------------------------------------------------------------------- bus --- */
#define ECHO_N 32768u                  /* 0.74 s */
static PLAT_POOL int16_t echo_buf[2][ECHO_N];
static uint32_t echo_w;
static float echo_lp[2], echo_dly;

#define RV_N 4
static const uint16_t RV_LEN[RV_N] = {1557, 1867, 2251, 2617};
static const uint16_t AP_LEN[2] = {225, 341};
static PLAT_POOL float rv_buf[1557 + 1867 + 2251 + 2617];
static PLAT_POOL float ap_buf[225 + 341];
static uint16_t rv_pos[RV_N], ap_pos[2];
static float rv_lp[RV_N];

#define PD_N 4412u                     /* the reverb's pre-delay: 100 ms */
static PLAT_POOL float pd_buf[PD_N];
static uint32_t pd_w;
static float pd_dly;                   /* its delay now, samples (glided; 0 none: the line not read) */

#define RU_A 1123u
#define RU_B 1871u
static PLAT_POOL float ru_buf[RU_A + RU_B];
static uint16_t ru_pos[2];
static float ru_lp[2];
static svf_t ru_f;

static svf_t mf_lp[2], mf_hp[2];       /* the master's filters */
static float ms_tilt, ms_tlp[2];       /* MASTER's TONE: -1 dark .. 1 bright (glided), its split's low-passes */
static float ms_wide = 1.0f, ms_slp;   /* WIDTH: the sides' gain 0..2 (glided), their lows' low-pass */
static float ms_glue, ms_env, ms_gain = 1.0f, ms_gr;   /* GLUE: 0..1 (glided), the level it follows, its gain now, the
                                                        * block's turn down (dB) */
static float mf_lpc = 1.0f, mf_hpc = 0.0f, fx_lp, fx_hp;   /* 0..1 how far each has moved */
static float thr_tail, dub_tail;       /* THROW, DUB: 1 held, then down over a bar (the echoes ring on, louder) */
static float echo_ret = 1.0f;          /* the echo's return (more in a throw) */
#define FL_N 256u                      /* the flanger's lines: 5.8 ms */
static PLAT_POOL float fl_buf[2][FL_N];
static uint32_t fl_w;
static float fl_amt, fl_ph, fl_d[2];   /* how far in, its sweep (two bars), the lines' delays now */
static float riser, riser_lvl, gate_g = 1.0f, crush_h[2];
#define GATE_LO 0.0f                   /* (GATE's closed part: silence; the tails ring on) */
#define DUB_RET 2.0f                   /* (DUB's return over the echo's own, THROW's 1.2) */
static uint32_t crush_n, riser_z = 12345u;
static float kick_g;                   /* the kick's level (glided) */
static float duck_s;

static const float ECHO_DIV[6] = {1.0f, 2.0f, 3.0f, 4.0f, 6.0f, 8.0f};

/* a TONE knob (0..100) as a one-pole's coefficient: mid at 50 exactly (the sound as it was before the knob), lo at 0,
 * hi at 100, evenly in octaves between */
static float tone_k(int v, float lo, float mid, float hi)
{
    if (v == 50)
        return mid;
    return v < 50 ? mid * fm_exp2f(fm_log2f(lo / mid) * (float)(50 - v) * 0.02f)
                  : mid * fm_exp2f(fm_log2f(hi / mid) * (float)(v - 50) * 0.02f);
}

static void bus(float *l, float *r, uint32_t n)
{
    acc_t *a = &ACC[0], *b = &ACC[1];
    const uint32_t held = wz.fx_held | wz.fx_latch | fx_auto;
    const eff_t *ke = &EF[T_KICK];
    uint32_t i, j;
    float want_dly = sp16 * ECHO_DIV[clamp(wz.fxk[0] * 6 / 101, 0, 5)];
    float fb = 0.85f * (float)wz.fxk[1] * 0.01f, rfb = 0.3f + 0.18f * (float)wz.fxk[2] * 0.01f,
          rdamp = tone_k(wz.fxk[7], 0.12f, 0.45f, 0.9f);
    /* the delay's WIDTH: its repeats from the middle (0) to left and right in turn (100, as it was); the reverb's
     * pre-delay */
    const float ewid = wz.fxk[5] >= 100 ? 1.0f : (float)wz.fxk[5] * 0.01f,
                want_pd = (float)wz.fxk[6] * (WZ_SR * 0.001f);
    /* HOME's SPACE: the echo's and the reverb's return, none at 0, as they are at 50, 1.6x at 100 (and past 50 the
     * tracks send more: params). DRIVE: the drums' sum driven, and past 30 the whole mix too, the kick with it (at
     * 100 1.6 times into the soft clip, the quiet parts 1.25x: the peaks held, the mix denser; from 30 blended in) */
    float elp = tone_k(wz.fxk[4], 0.09f, 0.35f, 1.0f), drv = (float)wz.macro[2] * 0.01f,
          space = wz.macro[1] >= 50 ? 0.4f + 1.2f * (float)wz.macro[1] * 0.01f : (float)wz.macro[1] * 0.02f;
    const float md = wz.macro[2] > 30 ? (float)(wz.macro[2] - 30) * (1.0f / 70.0f) : 0.0f, mdg = 1.0f + 0.6f * md,
                mdo = (1.0f + 0.25f * md) / mdg, mdw = md * (2.0f - md);   /* (mdw: how much of it, from 0 gently) */
    const float kg = (ke->gl + ke->gr) * 0.5f, duckd = 0.8f * EF[T_KICK].p[6];
    const float rum = EF[T_KICK].p[5] * (float)wz.fxk[3] * 0.01f, kecho = ke->ge, krev = ke->gv;
    float lpc, hpc, rin = 1.0f, em = 0.0f, rm = 0.0f, fld[2] = {0.0f, 0.0f}, flstep[2] = {0.0f, 0.0f};
    svfc_t clp, chp, cru;
    const float bar_n = (float)n / (sp16 * 16.0f);
    uint32_t ms_on;
    float tg_hi, tg_lo, wd_lo, gl_thr, gl_slope, gl_mk, gl_att, gl_rel;
    /* THROW and DUB: the echo louder while held, and ringing on a bar after (the feedback kept, the return down);
     * DUB's darker, its time swaying as a tape's */
    wash_g = held & (1u << FX_WASH) ? fm_minf(wash_g + bar_n * 4.0f, 1.0f) : 0.0f;   /* (WASH: in over a beat) */
    thr_tail = held & (1u << FX_THROW) ? 1.0f : fm_maxf(thr_tail - bar_n, 0.0f);
    dub_tail = held & (1u << FX_DUB) ? 1.0f : fm_maxf(dub_tail - bar_n, 0.0f);
    if (thr_tail > 0.0f)
        fb = fm_maxf(fb, 0.6f);
    if (dub_tail > 0.0f) {
        const float bp = ((float)((s16 - 1u) & 15u) + pos16 / sp16) * (1.0f / 16.0f);
        fb = fm_maxf(fb, 0.9f), elp = fm_minf(elp, 0.2f);
        want_dly *= 1.0f + 0.01f * dub_tail * tsin01(bp);
    }
    if (want_dly > (float)(ECHO_N - 2u))   /* (after DUB's sway: the line's length at most) */
        want_dly = (float)(ECHO_N - 2u);
    echo_ret += 0.3f * (1.0f + fm_maxf(1.2f * thr_tail, DUB_RET * dub_tail) - echo_ret);
    if (held & (1u << FX_WASH))
        rfb = fm_maxf(rfb, 0.452f);    /* (WASH: the room as SIZE 84, if smaller) */
    if (held & (1u << FX_FREEZE)) {    /* (just pressed: the mix in a moment, params' grab; then held) */
        rfb = 0.499f, rin = frz_grab > 0.0f ? 1.0f : 0.0f, rdamp = 0.9f;
        frz_grab = fm_maxf(frz_grab - (float)n, 0.0f);
    }
    {                                  /* the master's filters: MASTER's FILTER, the held LP / HP / LOW CUT */
        const float m = (float)wz.mst[0];
        const float rate = (float)n / (sp16 * 16.0f);   /* a bar to close, a beat to open (the hands' own, let go a
                                                         * sixteenth before the phrase: open within it, fx_snap) */
        fx_snap &= ~held;
        fx_lp = clampf(fx_lp + (held & (1u << FX_LP) ? rate : (fx_snap >> FX_LP & 1u ? -20.0f : -4.0f) * rate), 0.0f,
                       1.0f);
        fx_hp = clampf(fx_hp + (held & (1u << FX_HP) ? rate : (fx_snap >> FX_HP & 1u ? -20.0f : -4.0f) * rate), 0.0f,
                       1.0f);
        if (fx_lp <= 0.0f)
            fx_snap &= ~(1u << FX_LP);
        if (fx_hp <= 0.0f)
            fx_snap &= ~(1u << FX_HP);
        lpc = m < 45.0f ? (45.0f - m) / 45.0f : 0.0f;
        hpc = m > 55.0f ? (m - 55.0f) / 45.0f : 0.0f;
        lpc = fm_maxf(lpc, fx_lp * 0.92f);
        hpc = fm_maxf(hpc, fx_hp * 0.9f);
        if (held & (1u << FX_LOWCUT))
            hpc = fm_maxf(hpc, 0.42f);
        mf_lpc += 0.3f * (lpc - mf_lpc);
        mf_hpc += 0.3f * (hpc - mf_hpc);
        svf_set(&clp, 18000.0f * fm_exp2f(-6.9f * mf_lpc), 0.9f + 1.2f * mf_lpc);
        svf_set(&chp, 20.0f * fm_exp2f(7.0f * mf_hpc), 0.8f + 0.6f * mf_hpc);
    }
    svf_set(&cru, 85.0f, 0.8f);
    {                                  /* the flanger: two short lines swept over two bars, from long to short and
                                        * back, fed back (the jet); each press from the start */
        static uint32_t was;
        if (held & ~was & (1u << FX_FLANGER)) {
            uint32_t q;
            for (q = 0; q < FL_N; q++)
                fl_buf[0][q] = fl_buf[1][q] = 0.0f;
            fl_ph = 0.0f;
        }
        was = held;
        fl_amt = held & (1u << FX_FLANGER) ? fm_minf(fl_amt + bar_n * 8.0f, 1.0f)
                                           : fm_maxf(fl_amt - bar_n * 8.0f, 0.0f);
        if (fl_amt > 0.0f) {
            const float dmin = 0.25f * 0.001f * WZ_SR, oct = fm_log2f(5.0f * 0.001f * WZ_SR / dmin);
            fl_ph += bar_n * 0.5f;
            if (fl_ph >= 1.0f)
                fl_ph -= 1.0f;
            for (j = 0; j < 2u; j++) {
                float ph = fl_ph + (j ? 0.04f : 0.0f), tri;
                ph -= (float)(int)ph;
                tri = ph < 0.5f ? 1.0f - 2.0f * ph : 2.0f * ph - 1.0f;
                fld[j] = fl_d[j] > 0.0f ? fl_d[j] : dmin * fm_exp2f(oct * tri);
                fl_d[j] = dmin * fm_exp2f(oct * tri);
                flstep[j] = (fl_d[j] - fld[j]) / (float)n;
            }
        } else
            fl_d[0] = fl_d[1] = 0.0f;
    }
    {                                  /* MASTER's TONE, WIDTH and GLUE: each glided to its knob, on while it does
                                        * something (or is still on its way back) */
        const float tt = ((float)wz.mst[1] - 50.0f) * 0.02f, wt = (float)wz.mst[3] * 0.02f,
                    gt = (float)wz.mst[2] * 0.01f;
        ms_tilt += 0.3f * (tt - ms_tilt);
        ms_wide += 0.3f * (wt - ms_wide);
        ms_glue += 0.1f * (gt - ms_glue);
        if (wz.mst[1] == 50 && fm_fabsf(ms_tilt) < 0.002f)
            ms_tilt = 0.0f;
        if (wz.mst[3] == 50 && fm_fabsf(ms_wide - 1.0f) < 0.002f)
            ms_wide = 1.0f;
        if (wz.mst[2] == 0 && ms_glue < 0.002f && fm_fabsf(ms_gain - 1.0f) < 0.001f)
            ms_glue = 0.0f, ms_gain = 1.0f, ms_env = 0.0f;
        ms_on = (ms_tilt != 0.0f ? 1u : 0u) | (ms_wide != 1.0f ? 2u : 0u) |
                (ms_glue != 0.0f || ms_gain != 1.0f ? 4u : 0u);
        tg_hi = fm_exp2f(0.75f * ms_tilt);   /* (4.5 dB either way at the ends) */
        tg_lo = 1.0f / tg_hi;
        wd_lo = ms_wide < 1.0f ? ms_wide : 1.0f;
        /* GLUE: from a light hold (-3 dB, 1.5:1, from nothing below 10) to a squeeze that breathes with the kick (-15
         * dB, 4:1, released over 300 ms), the level made up by about half of it */
        gl_thr = fm_exp2f(-(3.0f + 12.0f * ms_glue) * 0.16609640f);
        gl_slope = (1.0f - 1.0f / (1.5f + 2.5f * ms_glue)) * fm_minf(ms_glue * 10.0f, 1.0f);
        gl_mk = ms_glue > 0.0f ? 0.6f * (3.0f + 12.0f * ms_glue) * gl_slope : 0.0f;
        gl_att = 1.0f - fm_exp2f(-1.442695f * (float)CR / ((0.010f - 0.006f * ms_glue) * WZ_SR));
        gl_rel = 1.0f - fm_exp2f(-1.442695f * (float)CR / ((0.100f + 0.200f * ms_glue) * WZ_SR));
        ms_gr = 0.0f;
    }
    riser_lvl = (held & (1u << FX_RISER)) ? fm_minf(riser_lvl + (float)n / (sp16 * 32.0f), 1.0f)
                                         : fm_maxf(riser_lvl - (float)n / (sp16 * 2.0f), 0.0f);
    for (i = 0; i < n; i++) {
        float dl = a->dl[i] + b->dl[i], dr = a->dr[i] + b->dr[i], sl = a->sl[i] + b->sl[i], sr = a->sr[i] + b->sr[i];
        float e = a->echo[i] + b->echo[i], rv = a->rev[i] + b->rev[i], k, ol, or_, duck;
        if ((i & (CR - 1u)) == 0u) {
            float d = kick_env[i / CR] * duckd;
            duck_s += (d > duck_s ? 0.6f : 0.08f) * (d - duck_s);
            kick_g += 0.2f * (kg - kick_g);
            echo_dly += 0.05f * (want_dly - echo_dly);
            pd_dly += 0.05f * (want_pd - pd_dly);
            if (fm_fabsf(want_pd - pd_dly) < 0.5f)
                pd_dly = want_pd;
            if ((held & (1u << FX_GATE))) {   /* the gate: each eighth's first part open (the key's and the
                                                * hands' alike) */
                float ph = ((float)((s16 - 1u) & 1u) + (pos16 + (float)i) / sp16) * 0.5f;
                gate_g += 0.5f * ((ph - (float)(int)ph < 0.55f ? 1.0f : GATE_LO) - gate_g);
            } else
                gate_g += 0.5f * (1.0f - gate_g);
        }
        duck = 1.0f - duck_s;
        k = kick_mono[i] * kick_g;
        e += k * kecho;
        rv += k * krev;
        dl = clip3((1.0f + 1.5f * drv) * dl) / (1.0f + 0.5f * drv);
        dr = clip3((1.0f + 1.5f * drv) * dr) / (1.0f + 0.5f * drv);
        ol = (sl * duck + dl + k) * gate_g;   /* (GATE: the dry and what goes into the echo and the reverb; their
                                               * tails ring through) */
        or_ = (sr * duck + dr + k) * gate_g;
        e *= gate_g;
        rv *= gate_g;
        {                              /* the echo: ping-pong, its repeats darkened (int16, the pool) */
            float rdf = (float)echo_w - echo_dly, fr, yl, yr;
            uint32_t r0, r1;
            if (rdf < 0.0f)
                rdf += (float)ECHO_N;
            r0 = (uint32_t)rdf;
            fr = rdf - (float)r0;
            r0 &= ECHO_N - 1u;
            r1 = (r0 + 1u) & (ECHO_N - 1u);
            yl = ((float)echo_buf[0][r0] + fr * (float)(echo_buf[0][r1] - echo_buf[0][r0])) * (1.0f / 16384.0f);
            yr = ((float)echo_buf[1][r0] + fr * (float)(echo_buf[1][r1] - echo_buf[1][r0])) * (1.0f / 16384.0f);
            echo_lp[0] += elp * (yl - echo_lp[0]);
            echo_lp[1] += elp * (yr - echo_lp[1]);
            echo_buf[0][echo_w] = (int16_t)(clampf(e + fb * echo_lp[1], -1.99f, 1.99f) * 16384.0f);
            echo_buf[1][echo_w] = (int16_t)(clampf(0.6f * e + fb * echo_lp[0], -1.99f, 1.99f) * 16384.0f);
            echo_w = (echo_w + 1u) & (ECHO_N - 1u);
            yl = space * 0.85f * echo_ret * (0.7f + 0.3f * duck);
            if (ewid < 1.0f) {         /* (WIDTH: the repeats drawn in towards the middle) */
                const float mid = 0.5f * (1.0f - ewid) * (echo_lp[0] + echo_lp[1]);
                ol += yl * (mid + ewid * echo_lp[0]);
                or_ += yl * (mid + ewid * echo_lp[1]);
            } else {
                ol += yl * echo_lp[0];
                or_ += yl * echo_lp[1];
            }
            if ((i & (CR - 1u)) == 0u)    /* (the meters: a sample in sixteen is enough) */
                em = fm_maxf(em, yl * fm_maxf(fm_fabsf(echo_lp[0]), fm_fabsf(echo_lp[1])));
        }
        {                              /* the reverb: two all-passes, then four lines mixed (Hadamard), damped */
            float x = rv * rin, y[RV_N], m[RV_N];
            uint32_t off = 0;
            pd_buf[pd_w] = x;          /* the pre-delay: the line always written, read when there is one (FREEZE
                                        * catches the mix at once) */
            if (pd_dly > 0.0f && !(held & (1u << FX_FREEZE))) {
                float rd = (float)pd_w - pd_dly, fr;
                uint32_t r0, r1;
                if (rd < 0.0f)
                    rd += (float)PD_N;
                r0 = (uint32_t)rd;
                fr = rd - (float)r0;
                if (r0 >= PD_N)
                    r0 -= PD_N;
                r1 = r0 + 1u >= PD_N ? 0u : r0 + 1u;
                x = pd_buf[r0] + fr * (pd_buf[r1] - pd_buf[r0]);
            }
            if (++pd_w >= PD_N)
                pd_w = 0;
            for (j = 0; j < 2u; j++) {
                float *p = ap_buf + (j ? AP_LEN[0] : 0u), d = p[ap_pos[j]], w = x + 0.6f * d;
                p[ap_pos[j]] = w;
                x = d - 0.6f * w;
                if (++ap_pos[j] >= AP_LEN[j])
                    ap_pos[j] = 0;
            }
            for (j = 0; j < RV_N; j++) {
                y[j] = rv_buf[off + rv_pos[j]];
                rv_lp[j] += rdamp * (y[j] - rv_lp[j]);
                off += RV_LEN[j];
            }
            m[0] = rv_lp[0] + rv_lp[1] + rv_lp[2] + rv_lp[3];
            m[1] = rv_lp[0] - rv_lp[1] + rv_lp[2] - rv_lp[3];
            m[2] = rv_lp[0] + rv_lp[1] - rv_lp[2] - rv_lp[3];
            m[3] = rv_lp[0] - rv_lp[1] - rv_lp[2] + rv_lp[3];
            for (j = 0, off = 0; j < RV_N; j++) {
                rv_buf[off + rv_pos[j]] = x + rfb * m[j];
                if (++rv_pos[j] >= RV_LEN[j])
                    rv_pos[j] = 0;
                off += RV_LEN[j];
            }
            {
                const float g = space * 0.45f * (0.6f + 0.4f * duck);
                ol += g * (y[0] + y[2]);
                or_ += g * (y[1] + y[3]);
                if ((i & (CR - 1u)) == 0u)
                    rm = fm_maxf(rm, g * fm_maxf(fm_fabsf(y[0] + y[2]), fm_fabsf(y[1] + y[3])));
            }
        }
        if (rum > 0.0f) {              /* the rumble: the kick into two dark lines, low-passed, ducked */
            float y0 = ru_buf[ru_pos[0]], y1 = ru_buf[RU_A + ru_pos[1]], u, v3, v1, v2;
            ru_lp[0] += 0.08f * (y0 - ru_lp[0]);
            ru_lp[1] += 0.08f * (y1 - ru_lp[1]);
            ru_buf[ru_pos[0]] = rum * k + 0.62f * (ru_lp[0] + ru_lp[1]);
            ru_buf[RU_A + ru_pos[1]] = rum * k + 0.62f * (ru_lp[0] - ru_lp[1]);
            if (++ru_pos[0] >= RU_A)
                ru_pos[0] = 0;
            if (++ru_pos[1] >= RU_B)
                ru_pos[1] = 0;
            u = clip3(1.5f * (y0 + y1));
            v3 = u - ru_f.s2;
            v1 = cru.a1 * ru_f.s1 + cru.a2 * v3;
            v2 = ru_f.s2 + cru.a2 * ru_f.s1 + cru.a3 * v3;
            ru_f.s1 = 2.0f * v1 - ru_f.s1;
            ru_f.s2 = 2.0f * v2 - ru_f.s2;
            u = v2 * (1.0f - 0.9f * duck_s * 1.25f);
            ol += 0.55f * u;
            or_ += 0.55f * u;
            if ((i & (CR - 1u)) == 0u)
                rm = fm_maxf(rm, 0.55f * fm_fabsf(u));
        }
        if (riser_lvl > 0.0f) {        /* the riser: noise, its high-pass climbing as it is held */
            float x = nz(&riser_z) * riser_lvl * riser_lvl * 0.25f;
            riser += (0.02f + 0.6f * riser_lvl) * (x - riser);
            ol += x - riser;
            or_ += x - riser;
        }
        if (mf_lpc > 0.002f || mf_hpc > 0.002f) {
            float xs[2] = {ol, or_};
            for (j = 0; j < 2u; j++) {
                float x = xs[j], v3, v1, v2;
                if (mf_lpc > 0.002f) {
                    v3 = x - mf_lp[j].s2;
                    v1 = clp.a1 * mf_lp[j].s1 + clp.a2 * v3;
                    v2 = mf_lp[j].s2 + clp.a2 * mf_lp[j].s1 + clp.a3 * v3;
                    mf_lp[j].s1 = 2.0f * v1 - mf_lp[j].s1;
                    mf_lp[j].s2 = 2.0f * v2 - mf_lp[j].s2;
                    x = v2;
                }
                if (mf_hpc > 0.002f) {
                    v3 = x - mf_hp[j].s2;
                    v1 = chp.a1 * mf_hp[j].s1 + chp.a2 * v3;
                    v2 = mf_hp[j].s2 + chp.a2 * mf_hp[j].s1 + chp.a3 * v3;
                    mf_hp[j].s1 = 2.0f * v1 - mf_hp[j].s1;
                    mf_hp[j].s2 = 2.0f * v2 - mf_hp[j].s2;
                    x = x - chp.k * v1 - v2;
                }
                xs[j] = x;
            }
            ol = xs[0];
            or_ = xs[1];
        }
        if (fl_amt > 0.0f) {           /* the flanger */
            float xs[2] = {ol, or_};
            for (j = 0; j < 2u; j++) {
                float rd = (float)fl_w - fld[j], fr, y;
                uint32_t r0, r1;
                fld[j] += flstep[j];
                if (rd < 0.0f)
                    rd += (float)FL_N;
                r0 = (uint32_t)rd;
                fr = rd - (float)r0;
                r0 &= FL_N - 1u;
                r1 = (r0 + 1u) & (FL_N - 1u);
                y = fl_buf[j][r0] + fr * (fl_buf[j][r1] - fl_buf[j][r0]);
                fl_buf[j][fl_w] = clampf(xs[j] + 0.55f * y, -4.0f, 4.0f);
                xs[j] = xs[j] * (1.0f - 0.4f * fl_amt) + 0.36f * fl_amt * y;
            }
            fl_w = (fl_w + 1u) & (FL_N - 1u);
            ol = xs[0];
            or_ = xs[1];
        }
        if (held & (1u << FX_CRUSH)) { /* the crush: held samples, fewer steps */
            if (++crush_n >= 5u) {
                crush_n = 0;
                crush_h[0] = (float)(int32_t)(ol * 24.0f) * (1.0f / 24.0f);
                crush_h[1] = (float)(int32_t)(or_ * 24.0f) * (1.0f / 24.0f);
            }
            ol = crush_h[0];
            or_ = crush_h[1];
        }
        if (md > 0.0f) {               /* (DRIVE past 30: the whole mix, blended in as it rises: no step at 31) */
            ol += mdw * (clip3(mdg * ol) * mdo - ol);
            or_ += mdw * (clip3(mdg * or_) * mdo - or_);
        }
        if (ms_on) {                   /* (MASTER on: its pass below) */
            l[i] = ol;
            r[i] = or_;
        } else {
            l[i] = clip3(0.72f * ol);
            r[i] = clip3(0.72f * or_);
        }
    }
    if (ms_on) {                       /* MASTER, a segment at a time: TONE (split at 700 Hz, the lows and the highs
                                        * tilted against each other), WIDTH (the sides narrowed, or widened above 200
                                        * Hz: the low end kept), GLUE (the gain a line through the segment, to what the
                                        * last one's peaks asked for), each where it does something */
        const int tone = ms_on & 1u, wide = (ms_on & 2u) != 0u, glue = (ms_on & 4u) != 0u;
        const float td = tg_lo - tg_hi, wdd = wd_lo - ms_wide;
        float a = ms_tlp[0], b = ms_tlp[1], q = ms_slp, g = ms_gain;
        for (j = 0; j < n; j += CR) {
            float pk = 0.0f, dg = 0.0f;
            uint32_t k, e = j + CR < n ? j + CR : n;
            if (glue) {
                float over = ms_env > gl_thr ? 6.0206f * fm_log2f(ms_env / gl_thr) * gl_slope : 0.0f;
                if (over > ms_gr)
                    ms_gr = over;
                dg = (fm_exp2f((gl_mk - over) * 0.16609640f) - g) * (1.0f / (float)CR);   /* (dB to a gain) */
            }
            for (k = j; k < e; k++) {
                float x = l[k], y = r[k];
                if (tone) {
                    a += 0.095f * (x - a);
                    b += 0.095f * (y - b);
                    x = tg_hi * x + td * a;
                    y = tg_hi * y + td * b;
                }
                if (wide) {
                    const float mid = 0.5f * (x + y), side = 0.5f * (x - y);
                    float sd;
                    q += 0.028f * (side - q);
                    sd = ms_wide * side + wdd * q;
                    x = mid + sd;
                    y = mid - sd;
                }
                if (glue) {
                    pk = fm_maxf(pk, fm_maxf(fm_fabsf(x), fm_fabsf(y)));
                    g += dg;
                    x *= g;
                    y *= g;
                }
                l[k] = clip3(0.72f * x);
                r[k] = clip3(0.72f * y);
            }
            if (glue)                  /* (its peaks before GLUE: the level it follows) */
                ms_env += (pk > ms_env ? gl_att : gl_rel) * (pk - ms_env);
        }
        ms_tlp[0] = flushf(a), ms_tlp[1] = flushf(b), ms_slp = flushf(q), ms_env = flushf(ms_env);
        ms_gain = g;
    }
    for (i = 0; i < RV_N; i++)
        rv_lp[i] = flushf(rv_lp[i]);
    for (i = 0; i < 2u; i++) {
        mf_lp[i].s1 = flushf(mf_lp[i].s1), mf_lp[i].s2 = flushf(mf_lp[i].s2);
        mf_hp[i].s1 = flushf(mf_hp[i].s1), mf_hp[i].s2 = flushf(mf_hp[i].s2);
    }
    {                                  /* GLUE's turn down for MASTER's meter: 12 dB, held a while */
        const uint32_t v = ms_gr >= 12.0f ? 255u : (uint32_t)(ms_gr * (255.0f / 12.0f));
        wz_st.glue_m = (uint8_t)(v > wz_st.glue_m ? v : wz_st.glue_m - (wz_st.glue_m + 15u) / 16u);
    }
    {                                  /* the echo's and the reverb's returns for FX's meters: 48 dB, held a while */
        const float pk[2] = {em, rm};
        volatile uint8_t *const m[2] = {&wz_st.echo_m, &wz_st.rev_m};
        for (i = 0; i < 2u; i++) {
            float db = pk[i] > 1e-6f ? 6.0206f * fm_log2f(pk[i]) : -120.0f;
            uint32_t v = db <= -48.0f ? 0u : db >= 0.0f ? 255u : (uint32_t)((db + 48.0f) * (255.0f / 48.0f));
            *m[i] = (uint8_t)(v > *m[i] ? v : *m[i] - (*m[i] + 15u) / 16u);
        }
    }
}

/* ----------------------------------------------------------------- render --- */
static void voices(int core, uint32_t n)
{
    acc_t *restrict a = &ACC[core];
    uint32_t i, t0;
    int t, lo = core ? T_RIDE : T_KICK, hi = core ? T_ATMOS : T_OPEN;   /* (the halves about even: the first core
                                                                          * runs the bus after) */
    for (i = 0; i < n; i++)
        a->dl[i] = a->dr[i] = a->sl[i] = a->sr[i] = a->echo[i] = a->rev[i] = 0.0f;
    for (t = lo; t <= hi; t++) {
        const eff_t *e = &EF[t];
        t0 = plat_ticks24();
        switch (t) {
        case T_KICK: k_kick(&V[t], e, trig[t], trv[t], n); break;
        case T_LOW: k_low(&V[t], e, trig[t], trv[t], n, a); break;
        case T_CLAP: k_clap(&V[t], e, trig[t], trv[t], n, a); break;
        case T_HAT: k_metal(&V[t], e, trig[t], trv[t], n, a, 0, ENV[T_HAT].dlo, ENV[T_HAT].dhi, 0); break;
        case T_OPEN: k_metal(&V[t], e, trig[t], trv[t], n, a, 1, ENV[T_OPEN].dlo, ENV[T_OPEN].dhi, 0); break;
        case T_RIDE: k_metal(&V[t], e, trig[t], trv[t], n, a, 2, ENV[T_RIDE].dlo, ENV[T_RIDE].dhi, 1); break;
        case T_TOM: k_tom(&V[t], e, trig[t], trv[t], n, a); break;
        case T_METAL: k_fm3(&V[t], e, trig[t], trv[t], n, a); break;
        case T_LOOP: k_loop(&V[t], e, trig[t], trv[t], n, a); break;
        case T_STAB: k_stab(&V[t], e, trig[t], trv[t], n, a); break;
        default: k_atmos(&V[t], e, trig[t], trv[t], n, a); break;
        }
        wz_st.ticks[t] += plat_ticks24() - t0;
    }
}
static void job2(uint32_t n) { voices(1, n); }

static int used_two;
int wz_two_used(void) { return used_two; }

/* the settings as a new FM-1 has them (GLO's SAVE held: back to these): the mode, HOME's SPACE and DRIVE, the FX
 * pages' knobs, MASTER's, AUTO's and its arc (not ENERGY: wz_init's) */
void wz_settings_defaults(void)
{
    wz.mode = MODE_FLOW;
    wz.macro[1] = 50;
    wz.macro[2] = 30;
    wz.mst[0] = 50;
    wz.mst[1] = 50;
    wz.mst[2] = 0;
    wz.mst[3] = 50;
    wz.fxk[0] = 45;                    /* a dotted eighth */
    wz.fxk[1] = 45;
    wz.fxk[2] = 55;
    wz.fxk[3] = 60;
    wz.fxk[4] = 50;                    /* (the tones, the width, as they were before their knobs; no pre-delay) */
    wz.fxk[5] = 100;
    wz.fxk[6] = 0;
    wz.fxk[7] = 50;
    wz.auto_len = LEN_60;
    wz.auto_seed = 0;
    wz_arc_shape(wz.arc, ARC_ARC);
    wz.auto_fx = 50;
}

void wz_init(void)
{
    int t, k;
    for (t = 0; t < WZ_NTRACK; t++) {
        V[t].t = -1.0f;
        V[t].nz = 0x9E3779B9u * (uint32_t)(t + 1);
        V[t].pmul = 1.0f;
        V[t].note = 1.0f;
        V[t].hz = 55.0f;
        xg[t] = xg_t[t] = 1.0f;
        stop_g[t] = 1.0f;
        xh[t] = xh_t[t] = 0.0f;
        xg_rate[t] = xh_rate[t] = 0.01f;
        wz_src[t] = 0;
    }
    V[T_LOOP].ph[2] = 0.5f;
    for (k = 0; k < 8; k++) {
        V[T_STAB].ph8[k] = (float)k * 0.137f;
        V[T_ATMOS].ph8[k] = (float)((k * 29 + 13) % 100) * 0.01f;   /* (the pad's saws apart from the first two) */
    }
    for (t = 0; t < SINT_N + 2; t++)
        SINT[t] = fm_sin_turns((float)t / (float)SINT_N);
    wz.playing = 0;
    wz.stop_beat = wz.stop_phrase = 0;
    wz.bpm = 130.0f;
    wz.macro[0] = 50;
    wz_settings_defaults();
    wz.scope_t = 255;
    wz.two = 1;
    sp16 = WZ_SR * 60.0f / 130.0f * 0.25f;
    hands_init();
}

/* STOP: the parts still sounding fade out over two beats (a short hit has died away by then), then fall silent; the
 * echo and the reverb ring on */
static void stop_fade(int n)
{
    int t, s;
    for (t = 0; t < WZ_NTRACK; t++) {
        if (!(stop_fading & (1u << t)))
            continue;
        for (s = 0; s < n / (int)CR && !trig[t][s]; s++)
            ;
        if (s < n / (int)CR) {         /* a hit (a test, or PLAY again): it plays as itself */
            stop_fading &= ~(1u << t);
            stop_g[t] = 1.0f;
        } else if (stop_g[t] <= 0.0f) {   /* it reached 0 last block: silent now */
            V[t].t = -1.0f;
            V[t].amp = 0.0f;
            stop_g[t] = 1.0f;
            stop_fading &= ~(1u << t);
        } else
            stop_g[t] = fm_maxf(stop_g[t] - (float)n / (8.0f * sp16), 0.0f);
    }
}

void wz_render(float *l, float *r, uint32_t n)
{
    int on2;
    uint32_t t0;
    if (n > MAXN)
        n = MAXN;
    tempo_nudge();
    {                                  /* the tempo glides to the one asked for */
        float want = clampf(wz.bpm, 60.0f, 200.0f), most = 0.0005f * (float)n;   /* (0.128 a block at most) */
        bpm_now += clampf(want - bpm_now, -most, most);
        sp16 = WZ_SR * 60.0f / bpm_now * 0.25f;
        wz_st.bpm_now = bpm_now;
    }
    {
        static int was_playing;
        if (!wz.playing) {
            if (was_playing) {         /* stopped: back to the start, the queue dropped */
                s16 = 0;
                wz.stop_phrase = 0;    /* (a set ended by itself: nothing left asked) */
                nev = 0;
                rep_on = 0;            /* (a REPEAT held over STOP starts again from the first sixteenth) */
                hands_stop();
                wz.fx_latch = 0;       /* (the kept effects off: a latched FREEZE or DUB would ring on; THROW's and
                                        * DUB's echoes ring their bar out) */
                if (!set_ended) {      /* the parts still sounding fade out (see stop_fade) */
                    int t;
                    for (t = 0; t < WZ_NTRACK; t++)
                        if (V[t].t >= 0.0f)
                            stop_fading |= 1u << t;
                }
                set_ended = 0;
            }
            pos16 = sp16;              /* (the first sixteenth at once when PLAY comes) */
        }
        was_playing = wz.playing;
    }
    sequence(n);
    stop_fade(n);
    glides();
    params();
    if (wz.scope_t < WZ_NTRACK) {      /* (a silent segment writes nothing) */
        uint32_t i;
        for (i = 0; i < n; i++)
            scope_buf[i] = 0.0f;
    }
    on2 = wz.two && plat_cpu2_on() && plat_cpu2_run(job2, n);
    voices(0, n);
    if (on2) {
        if (plat_cpu2_wait() != 0)
            job2(n), on2 = 0;
    } else {
        job2(n);
    }
    used_two = on2;
    {                                  /* EDIT's picture: a sample in six of the scoped track, a frame at a time */
        static uint32_t pos, ph;
        const uint32_t st = wz.scope_t;
        if (st < WZ_NTRACK && !wz_scope_ready) {
            const float *src = st == T_KICK ? kick_mono : scope_buf;
            uint32_t i;
            for (i = ph; i < n && pos < WZ_SCOPE_N; i += 6u)
                wz_scope[pos++] = (int8_t)clamp((int)(src[i] * 96.0f), -127, 127);
            ph = i >= n ? i - n : 0u;
            if (pos >= WZ_SCOPE_N)
                wz_scope_ready = 1, pos = 0, ph = 0;
        }
    }
    t0 = plat_ticks24();
    bus(l, r, n);
    wz_st.ticks[WZ_TICK_BUS] += plat_ticks24() - t0;
    {
        int t;
        for (t = 0; t < WZ_NTRACK; t++) {
            float m = V[t].amp * (EF[t].gl + EF[t].gr) * 0.5f / TRACK_GAIN[t] * 220.0f;
            uint32_t mv = m > 255.0f ? 255u : (uint32_t)m;
            wz_st.meter[t] = (uint8_t)(mv > wz_st.meter[t] ? mv : wz_st.meter[t] * 7u / 8u);
            wz_st.vt[t] = V[t].t;
        }
    }
    wz_st.s16 = s16;
    wz_st.bar = s16 / 16u;
}
