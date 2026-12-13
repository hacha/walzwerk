/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha */
/* Walzwerk's songs, made from a style, a root, a tempo and a seed (wz.h: wz_gen). Main loop: the UI calls it for
 * PRESETS' songs and when the hands ask for AUTO PLAY's next one (into the slot no track plays from).
 *
 * Each style is a way of building the eleven tracks: which ones play, their patterns (a four-on-the-floor kick, a
 * rolling or an offbeat bass, sixteenth hats with accents, offbeat open hats, a hypnotic line of a few notes, a
 * resonant line that slides, dub chords, low-passed toms, small clicks, struck metal, an air that swells), their
 * sounds, a slow LFO or two and a few locks (the steps that open, slide or ring longer). The same arguments make the
 * same song. */
#include "wz.h"
#include "fastmath.h"

static uint32_t g_rng;
static uint32_t rr(void)
{
    g_rng ^= g_rng << 13;
    g_rng ^= g_rng >> 17;
    g_rng ^= g_rng << 5;
    return g_rng;
}
static int rn(int lo, int hi) { return lo + (int)(rr() % (uint32_t)(hi - lo + 1)); }   /* lo..hi */
static int pc(int pct) { return (int)(rr() % 100u) < pct; }

/* k hits spread over n steps (Bjorklund's, by the rounding rule), turned by rot */
static uint64_t euclid(int k, int n, int rot)
{
    uint64_t m = 0;
    int i;
    if (n <= 0)
        return 0;
    for (i = 0; i < n; i++)
        if (((i * k) % n) < k)
            m |= 1ull << (uint32_t)((i + rot) % n);
    return m;
}

static void clear(wz_track_t *tr)
{
    int i;
    for (i = 0; i < WZ_STEPS; i++)
        tr->step[i].v = 100;           /* off, 100 kept for when it is turned on */
}
static void hit(wz_track_t *tr, int i, int vel)
{
    if (i < 0 || i >= WZ_STEPS)
        return;
    tr->step[i].v = (uint8_t)(WZ_ON | (vel < 1 ? 1 : vel > 127 ? 127 : vel));
}
static int on(const wz_track_t *tr, int i) { return (tr->step[i].v & WZ_ON) != 0; }
static void mask(wz_track_t *tr, uint64_t m, int len, int vel)
{
    int i;
    for (i = 0; i < len; i++)
        if (m >> (uint32_t)i & 1u)
            hit(tr, i, vel);
}
static void set(wz_track_t *tr, int p, int v) { tr->par[p] = (uint8_t)(v < 0 ? 0 : v > 100 ? 100 : v); }
static void jit(wz_track_t *tr, int p, int lo, int hi) { set(tr, p, rn(lo, hi)); }
static void lfo(wz_track_t *tr, int rate, int shape, int dest, int depth)
{
    set(tr, P_LRATE, rate * 100 / 9 + 5);
    set(tr, P_LSHAPE, shape * 100 / 6 + 5);
    set(tr, P_LDEST, dest * 100 / WZ_NLDEST + 5);
    set(tr, P_LDEPTH, depth);
}
/* a lane left with no step locked: given back */
static void lane_tidy(wz_track_t *tr)
{
    int k, i, any;
    for (k = 0; k < WZ_NLOCK; k++) {
        if (tr->lock_par[k] == WZ_NOLOCK)
            continue;
        for (i = 0, any = 0; i < WZ_STEPS; i++)
            any |= tr->lock[k][i] != WZ_NOLOCK;
        if (!any)
            tr->lock_par[k] = WZ_NOLOCK;
    }
}
static int lane(wz_track_t *tr, int par)   /* a lock lane for par (the first free one) */
{
    int k;
    for (k = 0; k < WZ_NLOCK; k++)
        if (tr->lock_par[k] == WZ_NOLOCK || tr->lock_par[k] == par) {
            tr->lock_par[k] = (uint8_t)par;
            return k;
        }
    return -1;
}

/* the scale's degree d (any, octaves beyond 7) in semitones */
static int degree(const int8_t sc[7], int d)
{
    int o = 0;
    while (d < 0)
        d += 7, o -= 12;
    while (d >= 7)
        d -= 7, o += 12;
    return sc[d] + o;
}

/* a pitched drum in the song's key: TUNE's value, near want, whose pitch (hz: TUNE's law at TUNE / 100) is the root,
 * or (fifth) the root or its fifth; the nearest in pitch, the truest of those, the fifth only if half a semitone
 * nearer than the root */
static float kick_hz(float p) { return WZ_KICK_HZ(p); }
static float tom_hz(float p) { return WZ_TOM_HZ(p); }
static int key_tune(int want, int root, int fifth, float (*hz)(float))
{
    const float w = 12.0f * fm_log2f(hz((float)want * 0.01f));
    float best = 1e9f;
    int v, got = want;
    for (v = 0; v <= 100; v++) {
        const float m = 12.0f * fm_log2f(hz((float)v * 0.01f)), d = fm_fabsf(m - w);   /* (semitones) */
        float x = m - 36.3763f - (float)root, e;   /* (its MIDI note, over the root: 0..12) */
        x -= 12.0f * (float)(int)(x * (1.0f / 12.0f));
        e = x < 6.0f ? x : 12.0f - x;
        if (e <= 0.2f && d + 3.0f * e < best)
            best = d + 3.0f * e, got = v;
        e = fm_fabsf(x - 7.0f);
        if (fifth && e <= 0.2f && d + 3.0f * e + 0.5f < best)
            best = d + 3.0f * e + 0.5f, got = v;
    }
    return got;
}
/* the kick's note over the song's root, 0..11 (key_tune puts it on 0 or 7) */
static int kick_pc(const wz_song_t *s)
{
    const float m = 12.0f * fm_log2f(WZ_KICK_HZ((float)s->tr[T_KICK].par[P_E0] * 0.01f)) - 36.3763f - (float)s->root;
    return ((int)(m + 0.5f + 120.0f)) % 12;
}
/* a bass note (over the root) a semitone or a tritone from the kick's: the two rub in the low end */
static int rubs(int note, int kpc)
{
    const int d = ((note - kpc) % 12 + 12) % 12;
    return d == 1 || d == 6 || d == 11;
}

/* ------------------------------------------------------------------ parts --- */
static void kick(wz_track_t *tr, int style, int root)
{
    clear(tr);
    mask(tr, 0x1111u, 16, 120);
    switch (style) {
    case ST_HYPNOTIC:
        jit(tr, P_E0, 32, 45), jit(tr, P_E1, 22, 40), jit(tr, P_E2, 25, 40), jit(tr, P_E3, 8, 20);
        jit(tr, P_E4, 10, 25), jit(tr, P_E5, 50, 75), jit(tr, P_E6, 55, 70), set(tr, P_E7, 0);
        jit(tr, P_DEC, 38, 50), jit(tr, P_MOD, 45, 58), jit(tr, P_MTIME, 25, 38);
        break;
    case ST_DEEP:
        jit(tr, P_E0, 28, 40), jit(tr, P_E1, 10, 22), jit(tr, P_E2, 15, 28), jit(tr, P_E3, 5, 15);
        jit(tr, P_E4, 20, 35), jit(tr, P_E5, 60, 85), jit(tr, P_E6, 60, 80), set(tr, P_E7, 0);
        jit(tr, P_DEC, 48, 62), jit(tr, P_MOD, 40, 50), jit(tr, P_MTIME, 32, 45);
        break;
    case ST_GROOVE:
        jit(tr, P_E0, 42, 55), jit(tr, P_E1, 30, 45), jit(tr, P_E2, 38, 55), jit(tr, P_E3, 15, 28);
        jit(tr, P_E4, 5, 15), jit(tr, P_E5, 20, 40), jit(tr, P_E6, 45, 60), set(tr, P_E7, 0);
        jit(tr, P_DEC, 32, 44), jit(tr, P_MOD, 55, 68), jit(tr, P_MTIME, 20, 30);
        if (pc(45)) {
            /* the draws are taken in order, left to right, so every compiler makes the same songs */
            const int hs = pc(50) ? 3 : 11;
            const int hv = rn(40, 60);
            hit(tr, hs, hv);   /* a ghost before the backbeat */
        }
        break;
    case ST_ACID:                      /* (punchy and dry: the line over it) */
        jit(tr, P_E0, 36, 48), jit(tr, P_E1, 25, 40), jit(tr, P_E2, 35, 50), jit(tr, P_E3, 12, 25);
        jit(tr, P_E4, 8, 18), jit(tr, P_E5, 15, 30), jit(tr, P_E6, 50, 65), set(tr, P_E7, 0);
        jit(tr, P_DEC, 34, 46), jit(tr, P_MOD, 50, 62), jit(tr, P_MTIME, 22, 32);
        break;
    case ST_MINIMAL:                   /* (short and tight, little rumble: room for the small sounds) */
        jit(tr, P_E0, 30, 42), jit(tr, P_E1, 10, 25), jit(tr, P_E2, 30, 45), jit(tr, P_E3, 10, 22);
        jit(tr, P_E4, 5, 15), jit(tr, P_E5, 8, 22), jit(tr, P_E6, 40, 55), set(tr, P_E7, 0);
        jit(tr, P_DEC, 26, 36), jit(tr, P_MOD, 45, 55), jit(tr, P_MTIME, 18, 28);
        set(tr, P_LEVEL, 93);          /* (short: louder, to sit level with the songs either side in a set) */
        break;
    default:
        jit(tr, P_E0, 32, 48), jit(tr, P_E1, 55, 80), jit(tr, P_E2, 40, 60), jit(tr, P_E3, 22, 38);
        jit(tr, P_E4, 12, 25), jit(tr, P_E5, 45, 65), jit(tr, P_E6, 55, 70), jit(tr, P_E7, 15, 50);
        jit(tr, P_DEC, 40, 55), jit(tr, P_MOD, 55, 70), jit(tr, P_MTIME, 25, 35);
        if (pc(35))
            hit(tr, 14, rn(60, 80));
        break;
    }
    tr->len = 16;
    set(tr, P_E0, key_tune(tr->par[P_E0], root, 1, kick_hz));   /* (its body on the root or the fifth: in key with the
                                                                  * bass) */
}

static void low(wz_track_t *tr, int style, const int8_t sc[7])
{
    int i, kind;
    clear(tr);
    tr->len = 16;
    switch (style) {
    case ST_HYPNOTIC:
        kind = rn(0, 2);
        if (kind == 0)                 /* rolling: three sixteenths after each kick */
            for (i = 0; i < 16; i++)
                if (i & 3)
                    hit(tr, i, (i & 3) == 2 ? 110 : 85);
        if (kind == 1)                 /* the offbeat eighth, and its echo */
            for (i = 2; i < 16; i += 4)
                hit(tr, i, 115), hit(tr, i + 1, 70);
        if (kind == 2)
            mask(tr, 0x6666u, 16, 100);
        jit(tr, P_E0, 10, 40), jit(tr, P_E1, 28, 42), jit(tr, P_E2, 20, 45), jit(tr, P_E3, 15, 35);
        jit(tr, P_E4, 15, 45), jit(tr, P_E5, 25, 40), jit(tr, P_DEC, 14, 26), jit(tr, P_MOD, 30, 55);
        jit(tr, P_MTIME, 20, 35);
        break;
    case ST_DEEP:
        for (i = 2; i < 16; i += 4)
            hit(tr, i, 110);
        if (pc(50))
            hit(tr, 7, 80), hit(tr, 15, 75);
        jit(tr, P_E0, 0, 20), jit(tr, P_E1, 22, 35), jit(tr, P_E2, 10, 25), jit(tr, P_E3, 5, 20);
        jit(tr, P_E4, 10, 30), jit(tr, P_E5, 32, 50), jit(tr, P_DEC, 30, 45), jit(tr, P_MOD, 20, 35);
        jit(tr, P_MTIME, 30, 45);
        break;
    case ST_GROOVE:
        mask(tr, pc(50) ? 0x4C4Cu : 0x6C4Au, 16, 100);
        jit(tr, P_E0, 30, 60), jit(tr, P_E1, 30, 48), jit(tr, P_E2, 30, 55), jit(tr, P_E3, 20, 40);
        jit(tr, P_E4, 20, 50), jit(tr, P_E5, 25, 40), jit(tr, P_DEC, 16, 28), jit(tr, P_MOD, 40, 60);
        jit(tr, P_MTIME, 18, 30), set(tr, P_E7, pc(40) ? rn(20, 40) : 0);
        break;
    case ST_ACID:                      /* a sub under the line: the root on the offbeats, short and dark */
        for (i = 2; i < 16; i += 4)
            hit(tr, i, 105);
        jit(tr, P_E0, 0, 15), jit(tr, P_E1, 12, 24), jit(tr, P_E2, 5, 15), jit(tr, P_E3, 5, 20);
        jit(tr, P_E4, 0, 15), jit(tr, P_E5, 45, 60), jit(tr, P_DEC, 14, 22), jit(tr, P_MOD, 10, 22);
        jit(tr, P_MTIME, 20, 30), set(tr, P_LEVEL, 76);
        break;
    case ST_MINIMAL: {                 /* a short bounce between the kicks: three to five notes off the beat (the odd
                                        * sixteenths rather), one a pickup into a beat; a ghost or two left to chance */
        int n = rn(3, 5), got = 1, tries, g = rn(1, 2);
        {
            const int hs = 3 + 4 * rn(0, 3);
            const int hv = rn(90, 112);
            hit(tr, hs, hv);
        }
        for (tries = 0; got < n && tries < 100; tries++) {
            int j = rn(1, 15);
            if ((j & 3) == 0 || on(tr, j) || (!(j & 1) && pc(50)))
                continue;
            hit(tr, j, rn(80, 112)), got++;
        }
        for (tries = 0; g > 0 && tries < 100; tries++) {
            int j = rn(1, 15);
            if ((j & 3) == 0 || on(tr, j))
                continue;
            hit(tr, j, rn(45, 60)), tr->step[j].chance = (uint8_t)rn(50, 75), g--;
        }
        jit(tr, P_E0, 20, 50), jit(tr, P_E1, 25, 40), jit(tr, P_E2, 15, 35), jit(tr, P_E3, 5, 20);
        jit(tr, P_E4, 10, 30), jit(tr, P_E5, 30, 45), jit(tr, P_DEC, 10, 20), jit(tr, P_MOD, 25, 45);
        jit(tr, P_MTIME, 10, 20), set(tr, P_LEVEL, 90);   /* (short notes: louder for it) */
        break;
    }
    default:
        for (i = 0; i < 16; i++)
            if (i & 3)
                hit(tr, i, (i & 1) ? 80 : 105);
        jit(tr, P_E0, 45, 75), jit(tr, P_E1, 30, 45), jit(tr, P_E2, 30, 50), jit(tr, P_E3, 45, 70);
        jit(tr, P_E4, 30, 50), jit(tr, P_E5, 20, 35), jit(tr, P_DEC, 12, 22), jit(tr, P_MOD, 45, 65);
        jit(tr, P_MTIME, 15, 25);
        break;
    }
    {                                  /* the notes: the root, with a move or two a bar (the octave, the fifth, the
                                        * seventh below; not the third, down there): a riff, the same every bar */
        int moves = style == ST_HYPNOTIC || style == ST_DEEP ? rn(0, 1) : style == ST_ACID ? 0 : rn(1, 2), cand[16],
            nc = 0;                    /* (ACID's: the root only, under the line) */
        for (i = 0; i < 16; i++) {
            tr->step[i].note = 0;
            if (i && on(tr, i))
                cand[nc++] = i;
        }
        while (moves-- > 0 && nc > 0) {
            int j = rn(0, nc - 1), r = rn(0, 2);
            tr->step[cand[j]].note = (int8_t)(r == 0 ? 12 : r == 1 ? degree(sc, 4) : degree(sc, 6) - 12);
            cand[j] = cand[--nc];
        }
    }
    if (style == ST_MINIMAL && pc(50)) {   /* (a rubbery bend into one move a bar) */
        int k = lane(tr, P_E7);
        for (i = 1; k >= 0 && i < 16; i++)
            if (on(tr, i) && tr->step[i].note != 0) {
                tr->lock[k][i] = (uint8_t)rn(15, 35);
                break;
            }
    }
    if (pc(40)) {                      /* the bass's filter opens on some steps */
        int k = lane(tr, P_E1);
        if (k >= 0)
            for (i = 0; i < 16; i++)
                tr->lock[k][i] = (tr->step[i].v & WZ_ON) && pc(25) ? (uint8_t)(tr->par[P_E1] + rn(8, 18)) : WZ_NOLOCK;
    }
}

static void clap(wz_track_t *tr, int style)
{
    clear(tr);
    tr->len = 16;
    if (style == ST_HYPNOTIC && pc(40))
        return;                        /* (none: the groove carried by the hats and the line) */
    if (style == ST_ACID && pc(30))
        return;
    hit(tr, 4, 112), hit(tr, 12, 115);
    switch (style) {
    case ST_ACID: jit(tr, P_E0, 40, 55), jit(tr, P_E1, 35, 55), jit(tr, P_E7, 25, 45), jit(tr, P_REVERB, 20, 35); break;
    case ST_MINIMAL:                   /* a snap near a rim: thin, few bursts, a little echo; now and then only the
                                        * second backbeat */
        hit(tr, 4, 96), hit(tr, 12, 100);
        if (pc(35))
            tr->step[4].v &= (uint8_t)~WZ_ON;
        jit(tr, P_E0, 60, 80), jit(tr, P_E1, 5, 20), jit(tr, P_E2, 0, 15), jit(tr, P_E7, 15, 35);
        jit(tr, P_REVERB, 20, 40), jit(tr, P_ECHO, 15, 30);
        break;
    case ST_HYPNOTIC: jit(tr, P_E0, 35, 55), jit(tr, P_E7, 40, 70), jit(tr, P_REVERB, 35, 55); break;
    case ST_DEEP:
        jit(tr, P_E0, 30, 45), jit(tr, P_E4, 15, 35), jit(tr, P_E7, 55, 80), jit(tr, P_REVERB, 45, 65);
        jit(tr, P_ECHO, 15, 30);
        break;
    case ST_GROOVE:
        jit(tr, P_E0, 45, 65), jit(tr, P_E1, 30, 55), jit(tr, P_E7, 20, 40);
        if (pc(60))
            hit(tr, 15, 55), tr->step[15].chance = 60;
        if (pc(40))
            hit(tr, 7, 50), tr->step[7].chance = 50;
        break;
    default:
        jit(tr, P_E0, 40, 60), jit(tr, P_E3, 35, 60), jit(tr, P_E4, 30, 60), jit(tr, P_E5, 30, 50);
        jit(tr, P_E7, 30, 50), jit(tr, P_REVERB, 30, 50);
        break;
    }
}

static void hats(wz_track_t *hat, wz_track_t *open, wz_track_t *ride, int style)
{
    int i, kind = rn(0, 2);
    clear(hat), clear(open), clear(ride);
    hat->len = open->len = ride->len = 16;
    switch (style) {
    case ST_DEEP:                      /* offbeat eighths, a shuffle of sixteenths now and then */
        for (i = 2; i < 16; i += 4)
            hit(hat, i, 105);
        if (kind)
            for (i = 0; i < 16; i += 2)
                if ((i & 3) == 0 && pc(40))
                    hit(hat, i + 1, 55), hat->step[i + 1].chance = 70;
        for (i = 2; i < 16; i += 4)
            hit(open, i, 90);
        jit(hat, P_E0, 50, 65), jit(hat, P_DEC, 15, 25);
        jit(open, P_DEC, 25, 38);
        if (pc(50)) {                  /* (a ride in eighths, the offbeats louder) */
            for (i = 0; i < 16; i += 2)
                hit(ride, i, (i & 2) ? 100 : 70), jit(ride, P_E4, 25, 45);
            set(ride, P_LEVEL, 44);   /* (under the hats) */
        }
        break;
    case ST_HYPNOTIC:                  /* sixteenths, the offbeats loud, some left to chance */
        for (i = 0; i < 16; i++) {
            int off = (i & 3) == 2;
            hit(hat, i, off ? 110 : (i & 1) ? 70 : 55);
            if (!off && pc(30))
                hat->step[i].chance = (uint8_t)rn(55, 85);
        }
        if (kind != 2)
            for (i = 2; i < 16; i += 4)
                hit(open, i, 85);
        else
            hit(open, 14, 85);
        jit(hat, P_E0, 55, 75), jit(hat, P_E1, 35, 60), jit(hat, P_DEC, 12, 22);
        if (pc(45)) {
            for (i = 0; i < 16; i += 2)
                hit(ride, i, (i & 2) ? 100 : 70), jit(ride, P_E4, 15, 35);
            set(ride, P_LEVEL, 44);   /* (under the hats) */
        }
        break;
    case ST_GROOVE:                    /* sixteenths with accents, swung; a sixteenth ride */
        for (i = 0; i < 16; i++)
            hit(hat, i, (i & 3) == 2 ? 115 : (i & 1) ? 80 : 65);
        for (i = 2; i < 16; i += 4)
            hit(open, i, 90);
        if (pc(50))
            hit(open, 7, 60), open->step[7].chance = 50;
        jit(hat, P_E0, 50, 70), jit(hat, P_E1, 40, 65), jit(hat, P_DEC, 14, 26);
        if (pc(75)) {                  /* (mostly a ride in eighths over the sixteenths) */
            for (i = 0; i < 16; i += 2)
                hit(ride, i, (i & 2) ? 105 : 72);
            jit(ride, P_E4, 30, 50);
            set(ride, P_LEVEL, 48);
        }
        break;
    default:                           /* driven, metallic */
        for (i = 0; i < 16; i++)
            hit(hat, i, (i & 3) == 2 ? 112 : (i & 1) ? 85 : 70);
        for (i = 2; i < 16; i += 4)
            hit(open, i, 95);
        jit(hat, P_E0, 45, 65), jit(hat, P_E1, 20, 40), jit(hat, P_E5, 30, 60), jit(hat, P_E7, 10, 40);
        jit(open, P_E5, 30, 55);
        if (pc(55))
            mask(ride, 0x2222u, 16, 90), jit(ride, P_E5, 20, 40);
        break;
    case ST_ACID: {                    /* sixteenths with the open hat on every offbeat; or the open hat over ghosts
                                        * left to chance; or the sixteenths driving, the open hat once a bar */
        int lo = rn(52, 68), mid = rn(70, 86), hi = rn(100, 114);
        for (i = 0; i < 16; i++) {
            if (kind == 1 && (i & 3) == 2)
                continue;
            hit(hat, i, (i & 3) == 2 ? hi : (i & 1) ? mid : lo);
            if (kind == 1)
                hat->step[i].v = (uint8_t)(WZ_ON | rn(45, 65)), hat->step[i].chance = (uint8_t)rn(50, 80);
        }
        if (kind == 2)
            hit(open, 14, 92), open->step[14].chance = 60;
        else
            for (i = 2; i < 16; i += 4)
                hit(open, i, rn(84, 98));
        jit(hat, P_E0, 55, 70), jit(hat, P_E1, 35, 55), jit(hat, P_DEC, 10, 20);
        jit(open, P_DEC, 22, 34);
        if (pc(40)) {
            for (i = 0; i < 16; i += 2)
                hit(ride, i, (i & 2) ? 100 : 70);
            jit(ride, P_E4, 20, 40);
            set(ride, P_LEVEL, 44);
        }
        break;
    }
    case ST_MINIMAL:                   /* few and small: a tick on each offbeat, ghosts between left to chance;
                                        * seldom an open hat */
        for (i = 2; i < 16; i += 4)
            hit(hat, i, 100);
        for (i = 1; i < 16; i += 2)
            if (pc(35))
                hit(hat, i, rn(45, 65)), hat->step[i].chance = (uint8_t)rn(50, 80);
        if (kind == 2)
            hit(open, 14, 80);
        jit(hat, P_E0, 65, 85), jit(hat, P_E1, 10, 30), jit(hat, P_DEC, 6, 14), set(hat, P_LEVEL, 66);
        jit(open, P_DEC, 15, 25);
        break;
    }
    if (pc(60)) {                      /* a few hats ring longer */
        int k = lane(hat, P_DEC);
        if (k >= 0)
            for (i = 0; i < 16; i++)
                hat->lock[k][i] = (style == ST_DEEP || style == ST_MINIMAL ? (i & 3) == 2 : (i & 3) == 3) && pc(35) ?   /* (DEEP's and MINIMAL's hats: the offbeats) */ (uint8_t)(hat->par[P_DEC] + rn(12, 25)) : WZ_NOLOCK;
    }
    {
        const int a = rn(5, 7);
        const int sh = pc(50) ? LS_SINE : LS_TRI;
        const int d = rn(10, 25);
        lfo(hat, a, sh, LD_TONE, d);
    }
}

static void tom(wz_track_t *tr, int style, const int8_t sc[7], int root)
{
    int i;
    clear(tr);
    tr->len = 16;
    switch (style) {
    case ST_GROOVE: {                  /* the hard groove's: a rolling euclid off the kick, its accents rising and
                                        * falling (never loud on the open hat's offbeat), low-passed, a few notes */
        static const uint8_t CONTOUR[4] = {100, 80, 84, 62};
        const int ek = pc(50) ? 7 : 9;
        const int er = rn(0, 3);
        uint64_t m = euclid(ek, 16, er);
        int n = 0;
        for (i = 0; i < 16; i++)
            if ((m >> (uint32_t)i & 1u) && (i & 3)) {
                int v = CONTOUR[n++ & 3];
                hit(tr, i, (i & 3) == 2 && v > 80 ? 80 : v);
            }
        for (i = 0; i < 16; i++)
            tr->step[i].note = (int8_t)(pc(65) ? 0 : pc(50) ? degree(sc, 4) - 12 : degree(sc, 2));
        jit(tr, P_E0, 22, 38), jit(tr, P_E4, 30, 50), jit(tr, P_DEC, 22, 35), jit(tr, P_MOD, 25, 45);
        break;
    }
    case ST_INDUSTRIAL:
        {
            const int ek = pc(50) ? 3 : 5;
            const int er = rn(1, 3);
            mask(tr, euclid(ek, 16, er), 16, 100);
        }
        for (i = 0; i < 16; i++)
            tr->step[i].note = (int8_t)(pc(50) ? 0 : 5);
        jit(tr, P_E0, 30, 50), jit(tr, P_E3, 40, 70), jit(tr, P_E7, 10, 35), jit(tr, P_E4, 50, 75);
        jit(tr, P_ECHO, 20, 40);
        break;
    case ST_HYPNOTIC:
        if (pc(50)) {
            tr->len = (uint8_t)(pc(50) ? 12 : 6);
            mask(tr, euclid(rn(2, 3), tr->len, 1), tr->len, 90);
            jit(tr, P_E0, 35, 55), jit(tr, P_ECHO, 25, 45);
        }
        break;
    case ST_ACID:                      /* now and then a low tom, once a bar */
        if (pc(25))
            hit(tr, pc(50) ? 10 : 14, 78), jit(tr, P_ECHO, 25, 45);
        break;
    case ST_MINIMAL: {                 /* small wooden clicks: a loop of its own length, high and short, a few
                                        * notes, some left to chance */
        static const uint8_t TL[4] = {12, 14, 10, 16};
        tr->len = TL[rn(0, 3)];
        {
            const int ek = rn(3, 5);
            const int er = rn(1, 3);
            mask(tr, euclid(ek, tr->len, er), tr->len, 90);
        }
        for (i = 0; i < tr->len; i++) {
            tr->step[i].note = (int8_t)(pc(60) ? 0 : pc(50) ? degree(sc, 4) : degree(sc, 2));
            if (on(tr, i) && pc(30))
                tr->step[i].chance = (uint8_t)rn(55, 85), tr->step[i].v = (uint8_t)(WZ_ON | rn(60, 85));
        }
        jit(tr, P_E0, 60, 85), jit(tr, P_E1, 45, 65), jit(tr, P_E2, 10, 30), jit(tr, P_E4, 55, 80);
        jit(tr, P_DEC, 6, 16), jit(tr, P_MOD, 10, 25), jit(tr, P_ECHO, 25, 45);
        break;
    }
    default:
        if (pc(30))
            hit(tr, 10, 80), jit(tr, P_ECHO, 30, 50);
        break;
    }
    set(tr, P_E0, key_tune(tr->par[P_E0], root, 0, tom_hz));   /* (its notes the scale's, from the root) */
}

static void metal(wz_track_t *tr, int style, const int8_t sc[7])
{
    int i;
    clear(tr);
    tr->len = 16;
    switch (style) {
    case ST_INDUSTRIAL:
    {                                  /* (a loop of its own length; on sixteen, never four on the kick) */
        static const uint8_t ML[4] = {16, 12, 14, 10};
        int k;
        tr->len = ML[pc(30) ? 0 : rn(1, 3)];
        k = rn(3, 6);
        if (tr->len == 16 && k == 4)
            k = pc(50) ? 3 : 5;
        mask(tr, euclid(k, tr->len, rn(1, 3)), tr->len, 100);
    }
        for (i = 0; i < tr->len; i++)
            tr->step[i].note = (int8_t)(pc(60) ? 0 : rn(-5, 7));
        jit(tr, P_E0, 30, 70), jit(tr, P_E1, 20, 80), jit(tr, P_E2, 40, 70), jit(tr, P_E3, 10, 40);
        jit(tr, P_E6, 30, 60), jit(tr, P_DEC, 20, 40), jit(tr, P_MOD, 50, 80), jit(tr, P_REVERB, 30, 50);
        jit(tr, P_LEVEL, 28, 36);      /* (accents: under the hats, not over them) */
        break;
    case ST_GROOVE:
        mask(tr, euclid(3, 16, rn(1, 4)), 16, 95);
        jit(tr, P_E0, 55, 70), jit(tr, P_E1, 0, 20), jit(tr, P_E2, 15, 30), jit(tr, P_DEC, 10, 22);
        jit(tr, P_LEVEL, 32, 38);
        break;
    case ST_HYPNOTIC:
        if (pc(55)) {
            tr->len = (uint8_t)(pc(50) ? 16 : 10);
            mask(tr, euclid(2, tr->len, rn(1, 4)), tr->len, 85);
            jit(tr, P_E0, 45, 75), jit(tr, P_ECHO, 40, 60), jit(tr, P_DEC, 15, 30);
        }
        break;
    case ST_ACID:
        if (pc(30)) {
            mask(tr, euclid(2, 16, rn(1, 4)), 16, 85);
            jit(tr, P_E0, 45, 70), jit(tr, P_DEC, 10, 22), jit(tr, P_LEVEL, 28, 34);
        }
        break;
    case ST_MINIMAL: {                 /* ticks: a loop of an odd length, very short, high and quiet */
        static const uint8_t TL[4] = {7, 11, 13, 9};
        tr->len = TL[rn(0, 3)];
        {
            const int ek = rn(2, 3);
            const int er = rn(1, 3);
            mask(tr, euclid(ek, tr->len, er), tr->len, 85);
        }
        for (i = 0; i < tr->len; i++) {
            if (on(tr, i) && pc(25))
                tr->step[i].chance = (uint8_t)rn(50, 80);
            if (on(tr, i) && pc(40)) { /* (some off the root: a step of the scale, or an octave) */
                int r = rn(0, 3);
                tr->step[i].note = (int8_t)(r == 0 ? degree(sc, 2) : r == 1 ? degree(sc, 4) : r == 2 ? 12 : -12);
            }
        }
        {                              /* (the ticks from side to side, one of them longer) */
            int k = lane(tr, P_PAN), d = lane(tr, P_DEC), l = rn(20, 35), r = rn(65, 80), side = 0, one = -1;
            for (i = 0; i < tr->len; i++)
                if (on(tr, i)) {
                    if (k >= 0)
                        tr->lock[k][i] = (uint8_t)((side ^= 1) ? l : r);
                    if (one < 0 || pc(40))
                        one = i;
                }
            jit(tr, P_DEC, 4, 12);
            if (d >= 0 && one >= 0)
                tr->lock[d][one] = (uint8_t)(tr->par[P_DEC] + rn(10, 20));
        }
        jit(tr, P_E0, 60, 85), jit(tr, P_E1, 30, 70), jit(tr, P_E2, 15, 40), jit(tr, P_E3, 10, 30);
        jit(tr, P_E4, 55, 80), jit(tr, P_MOD, 10, 30), jit(tr, P_REVERB, 15, 30);
        jit(tr, P_ECHO, 20, 40), jit(tr, P_LEVEL, 30, 36);
        break;
    }
    default:
        break;
    }
    (void)sc;
}

/* ACID's line: sixteenths with rests, mostly the root and its octave and a few notes of the scale, long enough for the
 * resonance to sing through a step; two to four slides a bar (GLIDE locked on the note slid into: wider leaps rather),
 * three to five accents (louder, the envelope opening further: ACCENT, and ENV AMT locked up), off the beat rather,
 * never three in a row, seldom on a note slid into and often on the one before; resonant and driven, its tone turning
 * slowly over sixteen bars */
static void acid_line(wz_track_t *tr, const int8_t sc[7])
{
    static const uint8_t DEG[5] = {2, 4, 6, 1, 3};
    int i, k, r, n_notes = rn(3, 5), notes[5], slid[16] = {0}, ns = 0, na, tries;
    notes[0] = 0, notes[1] = 12;
    for (i = 2; i < n_notes; i++) {    /* (below the root only from the fifth up: out of the bass's way) */
        int d = degree(sc, DEG[rn(0, 4)]);
        notes[i] = d - (pc(35) && d >= 7 ? 12 : 0);
    }
    for (i = 0; i < 16; i++) {
        if (i && !pc((i & 3) == 0 ? 80 : (i & 1) ? 55 : 70))
            continue;
        hit(tr, i, rn(58, 74));
        r = rn(0, 99);
        tr->step[i].note = (int8_t)(r < 45 ? notes[0] : r < 65 ? notes[1] : notes[rn(2, n_notes - 1)]);
    }
    k = lane(tr, P_E7);
    if (k >= 0) {
        for (i = 1; i < 16 && ns < 4; i++)
            if (on(tr, i) && on(tr, i - 1) && tr->step[i].note != tr->step[i - 1].note) {
                int leap = tr->step[i].note - tr->step[i - 1].note;
                if (pc(leap >= 5 || leap <= -5 ? 80 : 55))
                    tr->lock[k][i] = (uint8_t)rn(40, 60), slid[i] = 1, ns++;
            }
        for (i = 1; i < 16 && ns < 2; i++)   /* (two at least: a note after one the same turned to the other octave) */
            if (on(tr, i) && on(tr, i - 1) && !slid[i]) {
                if (tr->step[i].note == tr->step[i - 1].note)
                    tr->step[i].note = (int8_t)(tr->step[i].note >= 12 ? tr->step[i].note - 12 : tr->step[i].note + 12);
                tr->lock[k][i] = (uint8_t)rn(40, 60), slid[i] = 1, ns++;
            }
    }
    na = rn(3, 5);
    for (tries = 0; na > 0 && tries < 200; tries++) {
        int a = rn(0, 15), run = 1;
        if (!on(tr, a) || tr->step[a].v >= (WZ_ON | 100))
            continue;
        if ((a & 3) == 0 && pc(50))    /* (off the beat twice as often) */
            continue;
        if (slid[a] && pc(75))
            continue;
        if (!(a < 15 && slid[a + 1]) && pc(30))   /* (before a slide: rather) */
            continue;
        for (i = a - 1; i >= 0 && on(tr, i) && tr->step[i].v >= (WZ_ON | 100); i--)
            run++;
        for (i = a + 1; i < 16 && on(tr, i) && tr->step[i].v >= (WZ_ON | 100); i++)
            run++;
        if (run > 2)
            continue;
        hit(tr, a, rn(115, 127)), na--;
    }
    set(tr, P_E0, pc(65) ? rn(0, 12) : rn(85, 100));   /* (a saw, or the pulse) */
    jit(tr, P_E1, 16, 30), jit(tr, P_E2, 68, 86), jit(tr, P_E3, 35, 65), jit(tr, P_E4, 0, 8);
    jit(tr, P_E5, 26, 30), jit(tr, P_E6, 55, 80), set(tr, P_E7, 0);
    set(tr, P_ATK, 0), set(tr, P_DEC, pc(35) ? rn(32, 40) : rn(42, 56));   /* (tight, or long) */
    jit(tr, P_MOD, 45, 62), jit(tr, P_MTIME, 32, 58);
    k = lane(tr, P_MOD);
    if (k >= 0)
        for (i = 0; i < 16; i++)
            tr->lock[k][i] = on(tr, i) && tr->step[i].v >= (WZ_ON | 100) ? (uint8_t)rn(70, 90) : WZ_NOLOCK;
    jit(tr, P_ECHO, 10, 25), jit(tr, P_REVERB, 5, 15), set(tr, P_LEVEL, 40);   /* (long notes: as loud as the
                                                                                  * short ones were) */
    {
        const int sh = pc(50) ? LS_SINE : LS_TRI;
        lfo(tr, 8, sh, LD_TONE, rn(25, 40));
    }
}

/* MINIMAL's line: a few short high notes far apart, into the echo, a length of its own against the bar (or none) */
static void blips(wz_track_t *tr, const int8_t sc[7])
{
    static const uint8_t LENS[4] = {12, 14, 10, 16};
    int i, n_notes, notes[3];
    if (pc(30))
        return;
    tr->len = LENS[rn(0, 3)];
    n_notes = rn(2, 3);
    notes[0] = 0;
    for (i = 1; i < n_notes; i++)
        notes[i] = degree(sc, rn(2, 6));
    for (i = 0; i < tr->len; i++)
        if (i == 1 || pc((i & 1) ? 22 : 12)) {
            hit(tr, i, pc(30) ? 100 : 75);
            tr->step[i].note = (int8_t)notes[rn(0, n_notes - 1)];
        }
    jit(tr, P_E0, 50, 90), jit(tr, P_E1, 40, 60), jit(tr, P_E2, 15, 35), jit(tr, P_E3, 0, 15);
    jit(tr, P_E4, 10, 30), jit(tr, P_E5, 55, 70), jit(tr, P_E6, 20, 40), set(tr, P_E7, 0);
    jit(tr, P_DEC, 8, 18), jit(tr, P_MOD, 20, 40), jit(tr, P_MTIME, 8, 18);
    jit(tr, P_ECHO, 40, 60), jit(tr, P_REVERB, 15, 30), set(tr, P_LEVEL, 75);   /* (few and short: louder) */
    {
        const int a = rn(6, 8);
        lfo(tr, a, LS_SINE, LD_TONE, rn(15, 30));
    }
}

/* the hypnotic line: a few notes of the scale, sixteenths with holes, a length that turns against the bar */
static void loop(wz_track_t *tr, int style, const int8_t sc[7])
{
    static const uint8_t LENS[6] = {16, 12, 14, 7, 10, 11};
    int i, n_notes, notes[4];
    clear(tr);
    tr->len = 16;
    if (style == ST_ACID) {
        acid_line(tr, sc);
        return;
    }
    if (style == ST_MINIMAL) {
        blips(tr, sc);
        return;
    }
    if (style == ST_DEEP && pc(65))
        return;
    if (style == ST_GROOVE && pc(55))
        return;
    tr->len = style == ST_HYPNOTIC ? LENS[rn(0, 5)] : 16;
    n_notes = rn(2, 4);
    notes[0] = 0;
    for (i = 1; i < n_notes; i++) {    /* (below the root only from the fifth up: out of the bass's way) */
        int d = degree(sc, rn(1, 6));
        notes[i] = d - (pc(30) && d >= 7 ? 12 : 0);
    }
    for (i = 0; i < tr->len; i++) {    /* (the hypnotic: a few notes, more off the beat than on it; two strengths) */
        int on = style == ST_INDUSTRIAL ? pc(70) : style == ST_HYPNOTIC || style == ST_DEEP ? pc((i & 3) >= 2 ? 52 : 30)
               : pc(62);               /* (DEEP: sparse, under the chords) */
        if (i == 0)
            on = 1;
        if (on) {
            hit(tr, i, pc(30) ? 105 : 75);
            tr->step[i].note = (int8_t)notes[pc(55) ? 0 : rn(1, n_notes - 1)];
        }
    }
    switch (style) {
    case ST_HYPNOTIC:
        jit(tr, P_E0, 0, 40), jit(tr, P_E1, 22, 40), jit(tr, P_E2, 40, 60), jit(tr, P_E3, 15, 40);
        jit(tr, P_E6, 40, 70), jit(tr, P_DEC, 18, 35), jit(tr, P_MOD, 35, 60), jit(tr, P_MTIME, 20, 40);
        jit(tr, P_ECHO, 30, 55), jit(tr, P_REVERB, 15, 35);
        {
            const int a = rn(6, 8);
            const int sh = pc(50) ? LS_SINE : LS_TRI;
            const int d = rn(25, 45);
            lfo(tr, a, sh, LD_TONE, d);
        }
        break;
    case ST_INDUSTRIAL:
        jit(tr, P_E0, 0, 30), jit(tr, P_E1, 25, 40), jit(tr, P_E2, 40, 65), jit(tr, P_E3, 50, 80);
        jit(tr, P_E5, 26, 30), jit(tr, P_DEC, 15, 28), jit(tr, P_MOD, 40, 65);   /* (OCTAVE: not down
                                                                                  * into the bass's) */
        {
            const int a = rn(5, 7);
            lfo(tr, a, LS_SINE, LD_TONE, rn(20, 35));
        }
        break;
    default:
        jit(tr, P_E0, 40, 80), jit(tr, P_E1, 25, 40), jit(tr, P_E2, 30, 50), jit(tr, P_DEC, 15, 30);
        jit(tr, P_ECHO, 30, 50);
        {
            const int a = rn(6, 8);
            lfo(tr, a, LS_SINE, LD_TONE, rn(20, 35));
        }
        break;
    }
    if (pc(50)) {                      /* the steps that open further */
        int k = lane(tr, P_MOD);
        if (k >= 0)
            for (i = 0; i < tr->len; i++)
                tr->lock[k][i] = (tr->step[i].v & WZ_ON) && pc(20) ? (uint8_t)rn(65, 85) : WZ_NOLOCK;
    }
}

static void stab(wz_track_t *tr, int style, const int8_t sc[7])
{
    static const uint16_t DUB[5] = {0x0408u, 0x2084u, 0x0840u, 0x4220u, 0x0804u};
    clear(tr);
    tr->len = 16;
    switch (style) {
    case ST_DEEP:                      /* the dub chord: offbeat, long, into the echo; often moved in the second bar
                                        * (the same chord on the fourth, the third or the seventh below) */
        if (pc(65))
            tr->len = 32;
        {
            const uint64_t lo = DUB[rn(0, 4)];
            const uint64_t hi = tr->len == 32 ? (uint64_t)DUB[rn(0, 4)] << 16 : 0u;
            mask(tr, lo | hi, tr->len, 100);
        }
        if (tr->len == 32 && pc(70)) {
            int r = rn(0, 2), mv = r == 0 ? degree(sc, 3) : r == 1 ? degree(sc, 2) : degree(sc, 6) - 12, i;
            for (i = 16; i < 32; i++)
                tr->step[i].note = (int8_t)mv;
        }
        jit(tr, P_E0, 0, 40), jit(tr, P_E1, 25, 42), jit(tr, P_E2, 20, 45), jit(tr, P_DEC, 25, 45);
        jit(tr, P_MOD, 30, 50), jit(tr, P_ECHO, 50, 70), jit(tr, P_REVERB, 40, 60);
        {
            const int a = rn(6, 8);
            lfo(tr, a, LS_SINE, LD_TONE, rn(20, 40));
        }
        set(tr, P_LEVEL, 52);          /* (the chord leads in DEEP: over the clap) */
        break;
    case ST_HYPNOTIC:
        if (pc(35)) {
            tr->len = 32;
            hit(tr, rn(2, 14), 95);
            jit(tr, P_E0, 0, 30), jit(tr, P_E1, 30, 45), jit(tr, P_DEC, 40, 60), jit(tr, P_ECHO, 55, 75);
        }
        break;
    case ST_INDUSTRIAL:
        if (pc(45)) {
            hit(tr, rn(1, 3) * 4 + 2, 110);
            set(tr, P_E0, 3 * 100 / 8 + 5);   /* fifths and octaves */
            jit(tr, P_E1, 25, 40), jit(tr, P_E6, 50, 80), jit(tr, P_DEC, 15, 30), jit(tr, P_ECHO, 40, 60);
        }
        break;
    case ST_ACID:                      /* seldom: one chord in two bars, into the echo */
        if (pc(20)) {
            tr->len = 32;
            hit(tr, rn(1, 3) * 4 + 2, 95);
            jit(tr, P_E0, 0, 30), jit(tr, P_E1, 30, 45), jit(tr, P_DEC, 30, 50), jit(tr, P_ECHO, 50, 70);
        }
        break;
    case ST_MINIMAL:                   /* now and then a short dub chord: an offbeat, maybe a late answer in the
                                        * second bar, quiet, into the echo */
        if (pc(50)) {
            tr->len = 32;
            hit(tr, rn(0, 3) * 4 + 2, 95);
            if (pc(50))
                hit(tr, 16 + rn(0, 3) * 4 + 3, 80);
            jit(tr, P_E0, 0, 40), jit(tr, P_E1, 30, 45), jit(tr, P_DEC, 12, 25), jit(tr, P_MOD, 25, 45);
            jit(tr, P_ECHO, 50, 70), jit(tr, P_REVERB, 25, 40), set(tr, P_LEVEL, 56);
        }
        break;
    default:
        if (pc(30))
            hit(tr, 6, 100), jit(tr, P_DEC, 10, 20), jit(tr, P_ECHO, 40, 60);
        break;
    }
}

static int in_scale(const int8_t sc[7], int x)
{
    int i;
    for (i = 0; i < 7; i++)
        if (((sc[i] - x) % 12 + 12) % 12 == 0)
            return 1;
    return 0;
}

/* a slow change of chord under the air, a sounding kind's: two bars on the root, then two on the sixth, the seventh,
 * the fourth, the third or (PHRYGIAN) the flat second, whichever the scale holds with TUNE's interval over it too,
 * now and then the last bar on another of them; the steps legato (the voice moves the note and swells on). Near the
 * root: the sixth and the seventh below it */
static void atmos_prog(wz_track_t *tr, const int8_t sc[7], int iv)
{
    static const int8_t MV[5] = {8, 10, 5, 3, 1};
    int ok[5], n = 0, i, a, b;
    for (i = 0; i < 5; i++)
        if (in_scale(sc, MV[i]) && in_scale(sc, MV[i] + iv))
            ok[n++] = MV[i];
    if (!n)
        return;
    tr->len = 64;
    a = ok[(rr() >> 16) % (uint32_t)n];   /* (the high bits: the low ones, a few draws after the stream's start, never
                                           * gave the first) */
    hit(tr, 32, 100), tr->step[32].note = (int8_t)(a > 6 ? a - 12 : a);
    if (n > 1 && pc(35)) {
        do
            b = ok[(rr() >> 16) % (uint32_t)n];
        while (b == a);
        hit(tr, 48, 100), tr->step[48].note = (int8_t)(b > 6 ? b - 12 : b);
    }
}

/* the air's character, a song each, the style giving each kind its share: wind (noise through the swaying
 * band-passes), a howl (the band-passes resonant, sweeping slowly), a dark drone (the two saws at an interval, through
 * the band-passes too), a drone with a crackle over it (GRIT's few clicks a second), a voice (the saws through the
 * band-passes: a vowel that turns), a ringing (the saws through them resonant: one harmonic after another) or a pad
 * (the saws spread three a note, open, changing chord); then some of the drones, voices, ringings and pads are glass
 * instead (SOURCE's sines, their partials ringing in the band-passes), chosen by a hash of the song's seed, so the
 * others keep their kind and values as before glass came. The style keeps only its level. Only wind and the howl are
 * noise: the others feed their band-passes a tone, a little noise at most (noise through a band-pass that sways is
 * wind, under whatever else plays). SOURCE: 0 noise, 50 the saws, 75 the pad, 100 glass. From a stream of its own: the
 * rest of the song as it was */
static void atmos_kind(wz_track_t *tr, int style, const int8_t sc[7])
{
    static const uint8_t PROG[WZ_NSTYLE] = {60, 70, 50, 30, 50, 50};   /* (the songs that change chord, %: HYPNOTIC,
                                                                        * DEEP, HARD GROOVE, INDUSTRIAL, ACID, MINIMAL) */
    static const int8_t IV[5] = {7, 12, 5, 10, 3};
    static const uint8_t GAIN[8] = {91, 78, 98, 107, 140, 169, 93, 122};   /* (each kind level with the others) */
    static const uint8_t SHARE[WZ_NSTYLE][7] = {
        /* wind howl drone crackle voice ringing pad, % */
        {8, 10, 22, 8, 17, 15, 20},    /* HYPNOTIC */
        {5, 5, 15, 5, 25, 20, 25},     /* DEEP: voices, ringing and pads round the dub chords */
        {12, 10, 18, 20, 15, 10, 15},  /* HARD GROOVE */
        {10, 15, 20, 35, 5, 10, 5},    /* INDUSTRIAL: the crackle, the howl */
        {10, 8, 25, 12, 15, 10, 20},   /* ACID */
        {5, 5, 15, 10, 25, 25, 15},    /* MINIMAL: small and clear, a voice or a ringing */
    };
    static const uint8_t GLASS[WZ_NSTYLE] = {25, 25, 15, 15, 20, 25};   /* (of the drones, voices, ringings and pads,
                                                                         * % glass: about 14 songs in 96) */
    uint32_t keep = g_rng, h = keep * 0x85EBCA6Bu;
    int kind, lv = tr->par[P_LEVEL], r;
    h ^= h >> 13, h *= 0xC2B2AE35u, h ^= h >> 16;
    g_rng = keep * 0x9E3779B1u ^ 0x5BD1E995u;
    if (!g_rng)
        g_rng = 1;
    rr(), rr();
    r = (int)((rr() >> 16) % 100u);
    for (kind = 0; kind < 6 && r >= SHARE[style][kind]; kind++)
        r -= SHARE[style][kind];
    if (kind >= 2 && kind != 3 && h % 100u < GLASS[style])
        kind = 7;
    set(tr, P_E5, 0), set(tr, P_E7, 0);
    switch (kind) {
    case 0:
        jit(tr, P_E0, 25, 60), jit(tr, P_E1, 25, 55), jit(tr, P_E2, 10, 30), jit(tr, P_E3, 25, 50);
        jit(tr, P_E6, 30, 50), jit(tr, P_MOD, 20, 40);
        break;
    case 1:
        jit(tr, P_E0, 30, 70), jit(tr, P_E1, 10, 35), jit(tr, P_E2, 20, 45), jit(tr, P_E3, 80, 100);
        jit(tr, P_E6, 25, 45), jit(tr, P_MOD, 40, 70), jit(tr, P_MTIME, 50, 80);
        break;
    case 2:
        jit(tr, P_E0, 20, 45), jit(tr, P_E1, 10, 30), jit(tr, P_E2, 75, 95), jit(tr, P_E3, 20, 40);
        set(tr, P_E5, (rn(92, 100) + 1) / 2), jit(tr, P_E6, 30, 60), jit(tr, P_MOD, 30, 60);   /* (SOURCE 46..50: as
                                                * 92..100 was before glass came, its draw the same) */
        break;
    case 3:                            /* (GRIT 18..32: a click in 256 samples, about 190 a second) */
        jit(tr, P_E0, 50, 85), jit(tr, P_E1, 10, 30), jit(tr, P_E2, 65, 85), jit(tr, P_E3, 15, 35);
        set(tr, P_E5, (rn(85, 95) + 1) / 2), jit(tr, P_E6, 25, 50), jit(tr, P_E7, 18, 32), jit(tr, P_MOD, 20, 40);
        break;
    case 4:                            /* (the band-passes where a voice's first two formants are; MOTION turns it) */
        jit(tr, P_E0, 15, 45), jit(tr, P_E1, 25, 50), jit(tr, P_E2, 5, 20), jit(tr, P_E3, 35, 60);
        set(tr, P_E5, (rn(92, 100) + 1) / 2), jit(tr, P_E6, 30, 55), jit(tr, P_MOD, 30, 60);
        break;
    case 5:
        jit(tr, P_E0, 40, 75), jit(tr, P_E1, 10, 30), jit(tr, P_E2, 5, 20), jit(tr, P_E3, 80, 100);
        set(tr, P_E5, (rn(96, 100) + 1) / 2), jit(tr, P_E6, 25, 45), jit(tr, P_MOD, 20, 50);   /* (resonant: noise at
                                                * all whistles) */
        break;
    case 6:                            /* a pad: the saws spread (SOURCE 66..75, from COLOR: no draw more) low-passed
                                        * open (DARK), the band-passes broad, opening slowly (BLOOM); it always changes
                                        * chord where the scale lets it */
        jit(tr, P_E0, 40, 70), jit(tr, P_E2, 70, 90), jit(tr, P_E3, 10, 25), set(tr, P_E5, 66 + tr->par[P_E0] % 10);
        jit(tr, P_E6, 62, 80), jit(tr, P_MOD, 40, 70), jit(tr, P_MTIME, 50, 80);
        break;
    case 7:                            /* glass (SOURCE 90..100, some of the pad under it at the low end): the
                                        * band-passes about its upper partials, ringing a little; the drone its body */
        jit(tr, P_E0, 35, 70), jit(tr, P_E2, 35, 65), jit(tr, P_E3, 25, 55), jit(tr, P_E5, 90, 100);
        jit(tr, P_E6, 45, 70), jit(tr, P_MOD, 20, 50);
        break;
    }
    {
        int ii = rn(0, 4);
        if (!in_scale(sc, IV[ii]))     /* (the seventh or the third the scale has not: the fifth) */
            ii = 0;
        set(tr, P_E4, ii * 100 / 6 + 8);   /* (the drone's interval: a fifth, an octave, a fourth, a seventh or a
                                            * third) */
        if (kind >= 2) {               /* a sounding kind: its sway in time with the bars (the LFO on COLOR, over two,
                                        * four or eight; MOTION's own drift slow), and in some songs a change of chord */
            jit(tr, P_E1, kind == 4 ? 10 : 0, kind == 4 ? 25 : 12);
            {
                const int a = rn(5, 7);
                lfo(tr, a, LS_SINE, LD_TONE, rn(20, 40));
            }
            if (kind == 6 || rn(0, 99) < PROG[style])
                atmos_prog(tr, sc, IV[ii]);
        }
    }
    set(tr, P_LEVEL, lv * GAIN[kind] / 100);
    g_rng = keep;
}

static void atmos(wz_track_t *tr, int style, const int8_t sc[7])
{
    clear(tr);
    tr->len = (uint8_t)(pc(50) ? 32 : 64);
    hit(tr, 0, 100);
    switch (style) {
    case ST_DEEP: jit(tr, P_E2, 40, 65), jit(tr, P_E3, 40, 60), jit(tr, P_E6, 35, 55), jit(tr, P_ATK, 40, 70); break;
    case ST_INDUSTRIAL:                /* (a dark wash with grit, its air low: under the metal, not a hiss) */
        jit(tr, P_E2, 10, 30), jit(tr, P_E5, 15, 40), jit(tr, P_E7, 20, 50), jit(tr, P_E0, 35, 65);
        jit(tr, P_LEVEL, 26, 32);
        break;
    case ST_GROOVE: jit(tr, P_E2, 20, 40), jit(tr, P_LEVEL, 20, 30); break;
    case ST_ACID: jit(tr, P_E2, 10, 25), jit(tr, P_E6, 40, 60), jit(tr, P_LEVEL, 26, 32); break;
    case ST_MINIMAL: jit(tr, P_E1, 20, 40), jit(tr, P_E2, 15, 35), jit(tr, P_LEVEL, 28, 36); break;
    default: jit(tr, P_E2, 25, 50), jit(tr, P_E1, 20, 50); break;
    }
    jit(tr, P_DEC, 65, 85);
    atmos_kind(tr, style, sc);
}

/* ------------------------------------------------------------- four bars --- */
/* a one-bar part made four, the fourth answering the first three (its steps and locks copied, then changed) */
static void four(wz_track_t *tr)
{
    int b, i, k;
    for (b = 1; b < 4; b++)
        for (i = 0; i < 16; i++) {
            tr->step[b * 16 + i] = tr->step[i];
            for (k = 0; k < WZ_NLOCK; k++)
                tr->lock[k][b * 16 + i] = tr->lock[k][i];
        }
    tr->len = 64;
}

static void vary(wz_song_t *s, int style, const int8_t sc[7])
{
    wz_track_t *tr;
    int i;
    tr = &s->tr[T_LOW];                /* the bass: the last beat's notes move (the octave, the fifth), a pickup */
    if (tr->len == 16 && pc(55)) {
        four(tr);
        for (i = 60; i < 64; i++)
            if (on(tr, i) && pc(60))
                tr->step[i].note = (int8_t)(pc(50) ? 12 : degree(sc, pc(50) ? 4 : 6) - 12);
        if (!on(tr, 63) && pc(50))
            hit(tr, 63, 90), tr->step[63].note = (int8_t)(pc(50) ? 12 : 0);
    }
    tr = &s->tr[T_HAT];                /* the hats: a breath in the fourth bar, or its last steps louder */
    if (tr->len == 16 && pc(55)) {     /* (the hypnotic only breathes; the louder steps rise) */
        static const uint8_t RAMP[4] = {72, 86, 102, 118};
        four(tr);
        if (style == ST_HYPNOTIC || pc(50)) {
            for (i = 56; i < 60; i++)
                if ((i & 3) != 2)
                    tr->step[i].v &= (uint8_t)~WZ_ON;
        } else
            for (i = 60; i < 64; i++)
                if (on(tr, i))
                    tr->step[i].v = (uint8_t)(WZ_ON | RAMP[i - 60]), tr->step[i].chance = 100;
    }
    tr = &s->tr[T_LOOP];               /* the line: one or two notes of the fourth bar another of its notes */
    if (tr->len == 16 && pc(60)) {
        int n = 0, i0 = -1;
        four(tr);
        for (i = 48; i < 64; i++)
            if (on(tr, i) && tr->step[i].note != tr->step[48].note && i0 < 0)
                i0 = i;
        for (i = 52; i < 64 && n < 2; i++)
            if (on(tr, i) && pc(40)) {
                tr->step[i].note = (int8_t)(i0 >= 0 && pc(60) ? tr->step[i0].note : degree(sc, rn(1, 5)));
                n++;
            }
        if (style == ST_HYPNOTIC && pc(50))   /* (or a step more, out of the bar's pattern) */
            hit(tr, 62, 100), tr->step[62].note = tr->step[48].note;
    }
    tr = &s->tr[T_TOM];                /* the toms: a roll at the fourth bar's end */
    if (tr->len == 16 && (style == ST_GROOVE || style == ST_INDUSTRIAL) && pc(60)) {
        four(tr);
        hit(tr, 61, 85), tr->step[61].ratchet = 2;
        hit(tr, 63, 100), tr->step[63].note = (int8_t)(degree(sc, 4) - 12);
    }
    tr = &s->tr[T_CLAP];               /* the clap: a ghost before the fourth bar's last backbeat */
    if (tr->len == 16 && on(tr, 12) && (style == ST_GROOVE || style == ST_DEEP) && pc(40)) {
        four(tr);
        hit(tr, 59, 55);
    }
    tr = &s->tr[T_KICK];               /* the kick (hard groove, industrial): a ghost at the fourth bar's end */
    if (tr->len == 16 && (style == ST_GROOVE || style == ST_INDUSTRIAL) && !on(tr, 14) && pc(30) &&
        !on(&s->tr[T_LOW], 62 % (s->tr[T_LOW].len ? s->tr[T_LOW].len : 16))) {
        four(tr);
        hit(tr, 62, 70);
    }
}

/* the bass that moves, in some songs (the style's share): a four-bar riff, its notes in some bars on another chord's
 * root (the air's change of chord over bars 3 and 4, else the dub chord's in bars 2 and 4, else one of its own: the
 * sixth, the seventh, the fourth or the third, as the scale has it, over bars 3 and 4 or bar 4), a move more in each
 * bar (the octave or the fifth), a little louder and more open, to be heard; never onto a note that rubs against the
 * kick's (a chord there: the bass stays). From a stream of its own: the rest of the song as it was */
static void bass_moves(wz_song_t *s, int style, const int8_t sc[7])
{
    static const uint8_t SHARE[WZ_NSTYLE] = {40, 45, 50, 35, 0, 40};   /* (%: HYPNOTIC, DEEP, HARD GROOVE,
                                                                        * INDUSTRIAL, ACID, MINIMAL) */
    static const int8_t MV[4] = {8, 10, 5, 3};
    wz_track_t *b = &s->tr[T_LOW], *a = &s->tr[T_ATMOS], *c = &s->tr[T_STAB];
    const uint32_t keep = g_rng;
    const int base = 36 + s->root - (s->root > 5 ? 12 : 0),   /* (the bass's root: wz.c's base_note) */
        kpc = kick_pc(s);
    int mv[4] = {0, 0, 0, 0}, i, k, n = 0;
    g_rng = keep * 0x2C1B3C6Du ^ 0x297A2D39u;
    if (!g_rng)
        g_rng = 1;
    rr(), rr();
    for (i = 0; i < b->len; i++)
        n += on(b, i);
    if (!n || (b->len != 16 && b->len != 64) || rn(0, 99) >= SHARE[style]) {
        g_rng = keep;
        return;
    }
    if (a->len == 64 && on(a, 32) && a->step[32].note) {   /* the air's chord */
        mv[2] = mv[3] = rubs(a->step[32].note, kpc) ? 0 : a->step[32].note;
        if (on(a, 48))
            mv[3] = rubs(a->step[48].note, kpc) ? 0 : a->step[48].note;
    } else {
        for (i = 16; c->len == 32 && i < 32 && !mv[1]; i++)   /* the dub chord's, its second bar */
            if (on(c, i) && !rubs(c->step[i].note, kpc))
                mv[1] = mv[3] = c->step[i].note;
        if (!mv[1]) {                  /* its own */
            int ok[4], m = 0;
            for (i = 0; i < 4; i++)
                if (in_scale(sc, MV[i]) && !rubs(MV[i], kpc))
                    ok[m++] = MV[i];
            if (m) {
                mv[3] = ok[rn(0, m - 1)];
                if (pc(50))
                    mv[2] = mv[3];
            }
        }
    }
    if (b->len == 16)
        four(b);
    for (k = 0; k < 4; k++) {
        int r = mv[k], j, cand[16], nc = 0;
        if (r && base + r < 31)        /* (in the bass's own register) */
            r += 12;
        if (r && base + r > 47)
            r -= 12;
        for (i = k * 16; i < k * 16 + 16; i++) {
            int x = b->step[i].note;   /* (a move of the riff's, from the new root, if the scale has it; else
                                        * its octave) */
            if (r)
                b->step[i].note = (int8_t)(r + (in_scale(sc, r + x) && !rubs(r + x, kpc) ? x : x > 0 ? 12 : 0));
            if (on(b, i) && i > k * 16 && b->step[i].note == r)
                cand[nc++] = i;
        }
        if (nc && pc(70)) {            /* a move more: the octave, or the fifth if the scale has it */
            j = cand[rn(0, nc - 1)];
            b->step[j].note = (int8_t)(r + (pc(50) && in_scale(sc, r + 7) && !rubs(r + 7, kpc) ? 7 : 12));
        }
    }
    set(b, P_LEVEL, b->par[P_LEVEL] * 109 / 100);   /* (+0.75 dB of level, +1.5 of gain) */
    set(b, P_E1, b->par[P_E1] + 6);
    g_rng = keep;
}

/* ------------------------------------------------------------------- song --- */
void wz_gen(wz_song_t *s, int style, int root, int bpm10, uint32_t seed)
{
    static const char *const PRE[WZ_NSTYLE] = {"HYP", "DEEP", "GRV", "IND", "ACID", "MIN"};
    int t, i;
    int8_t sc[7];
    g_rng = seed * 2654435761u ^ ((uint32_t)style << 24) ^ 0x9E3779B9u;
    if (!g_rng)
        g_rng = 1;
    for (i = 0; i < 4; i++)
        rr();
    style = style < 0 || style >= WZ_NSTYLE ? 0 : style;
    s->magic = WZ_SONG_MAGIC;
    s->bpm10 = (uint16_t)bpm10;
    s->seed = (uint16_t)seed;
    s->style = (uint8_t)style;
    s->root = (uint8_t)(root % 12);
    switch (style) {
    case ST_HYPNOTIC: s->scale = (uint8_t)(pc(60) ? SC_MINOR : SC_PHRYGIAN), s->swing = (uint8_t)rn(5, 25); break;
    case ST_DEEP: s->scale = (uint8_t)(pc(55) ? SC_MINOR : SC_DORIAN), s->swing = (uint8_t)rn(15, 35); break;
    case ST_GROOVE: s->scale = (uint8_t)(pc(50) ? SC_DORIAN : SC_PENTA), s->swing = (uint8_t)rn(35, 60); break;
    case ST_ACID: s->scale = (uint8_t)(pc(55) ? SC_MINOR : SC_PHRYGIAN), s->swing = (uint8_t)rn(5, 20); break;
    case ST_MINIMAL: s->scale = (uint8_t)(pc(50) ? SC_DORIAN : SC_MINOR), s->swing = (uint8_t)rn(40, 70); break;
    default: s->scale = (uint8_t)(pc(55) ? SC_PHRYGIAN : SC_HARMONIC), s->swing = (uint8_t)rn(0, 15); break;
    }
    s->number = 0;
    {                                  /* its name: the style's and a number */
        const char *p = PRE[style];
        uint32_t n = seed % 1000u;
        for (i = 0; *p; i++)
            s->name[i] = *p++;
        s->name[i++] = '-';
        s->name[i++] = (char)('0' + n / 100u);
        s->name[i++] = (char)('0' + n / 10u % 10u);
        s->name[i++] = (char)('0' + n % 10u);
        s->name[i] = 0;
    }
    wz_scale_notes(s->scale, sc);
    for (t = 0; t < WZ_NTRACK; t++)
        wz_defaults(&s->tr[t], t);
    kick(&s->tr[T_KICK], style, s->root);
    low(&s->tr[T_LOW], style, sc);
    clap(&s->tr[T_CLAP], style);
    hats(&s->tr[T_HAT], &s->tr[T_OPEN], &s->tr[T_RIDE], style);
    tom(&s->tr[T_TOM], style, sc, s->root);
    metal(&s->tr[T_METAL], style, sc);
    loop(&s->tr[T_LOOP], style, sc);
    stab(&s->tr[T_STAB], style, sc);
    atmos(&s->tr[T_ATMOS], style, sc);
    vary(s, style, sc);
    bass_moves(s, style, sc);
    {                                  /* the bass off the kick's note: a note that rubs against it (HARMONIC's
                                        * leading tone under a kick on the root, say) the fifth below, or the octave */
        wz_track_t *b = &s->tr[T_LOW];
        const int kpc = kick_pc(s);
        for (i = 0; i < WZ_STEPS; i++)
            if (rubs(b->step[i].note, kpc))
                b->step[i].note = (int8_t)(b->step[i].note < 0 ? -5 : 12);
    }
    {                                  /* the bass off the kick's ghosts (one low hit at a time) */
        wz_track_t *k = &s->tr[T_KICK], *b = &s->tr[T_LOW];
        int kl = k->len ? k->len : 16;
        for (i = 0; i < b->len; i++)
            if ((i & 3) && on(k, i % kl))
                b->step[i].v &= (uint8_t)~WZ_ON;
    }
    for (t = T_CLAP; t < WZ_NTRACK; t++) {   /* the echo as open as the part is sparse */
        wz_track_t *tr = &s->tr[t];
        int n = 0, len = tr->len ? tr->len : 16, cap;
        for (i = 0; i < len; i++)
            n += on(tr, i);
        cap = 75 - 4 * (n * 16 / len);
        if (tr->par[P_ECHO] > cap)
            set(tr, P_ECHO, cap < 10 ? 10 : cap);
    }
    if (style == ST_ACID) {            /* the line is the bass now and then; else the sub keeps out of its steps */
        wz_track_t *b = &s->tr[T_LOW], *l = &s->tr[T_LOOP];
        int ll = l->len ? l->len : 16;
        for (i = 0; i < b->len; i++)
            if (on(b, i) && on(l, i % ll))
                b->step[i].v &= (uint8_t)~WZ_ON;
        if (pc(20))
            for (i = 0; i < WZ_STEPS; i++)
                b->step[i].v &= (uint8_t)~WZ_ON;
        s->tr[T_CLAP].late = (uint8_t)rn(0, 5);
    }
    if (style == ST_MINIMAL) {         /* the small sounds each a little behind the kick and the bass, by its own
                                        * amount; the ticks and the clicks on sides of their own, a song each */
        s->tr[T_CLAP].late = (uint8_t)rn(5, 12), s->tr[T_TOM].late = (uint8_t)rn(3, 12);
        s->tr[T_METAL].late = (uint8_t)rn(0, 15), s->tr[T_HAT].late = (uint8_t)rn(0, 6);
        s->tr[T_LOOP].late = (uint8_t)rn(0, 8);
        if (pc(50)) {
            set(&s->tr[T_METAL], P_PAN, 100 - s->tr[T_METAL].par[P_PAN]);
            set(&s->tr[T_TOM], P_PAN, 100 - s->tr[T_TOM].par[P_PAN]);
        }
    }
    if (s->tr[T_STAB].par[P_ECHO] + s->tr[T_STAB].par[P_REVERB] > 100)   /* (the chord: echo or reverb, not both full) */
        set(&s->tr[T_STAB], P_REVERB, 100 - s->tr[T_STAB].par[P_ECHO]);
    if (s->tr[T_KICK].par[P_E5] + s->tr[T_LOW].par[P_E5] > 120)          /* (the rumble and the sub: one low end) */
        set(&s->tr[T_KICK], P_E5, 120 - s->tr[T_LOW].par[P_E5]);
    for (t = 0; t < WZ_NTRACK; t++)
        lane_tidy(&s->tr[t]);
    for (t = 0; t < WZ_NTRACK; t++)    /* the pans a little apart, song to song */
        if (t >= T_HAT && t != T_STAB && t != T_ATMOS)
            set(&s->tr[t], P_PAN, s->tr[t].par[P_PAN] + rn(-8, 8));
}

/* one track's part made anew in a style and a scale (ARP's NEW on a drum, ARP 2's on a pitched track): into out, the
 * whole track as the generator makes it (the caller keeps the pattern and its locks, not the sound). HAT, OPEN and
 * RIDE are made together; the other two are dropped. The same arguments make the same part. */
void wz_gen_part(wz_track_t *out, int style, int scale, int root, int t, uint32_t seed)
{
    static wz_track_t hx[3];
    int8_t sc[7];
    style = style < 0 || style >= WZ_NSTYLE ? 0 : style;
    g_rng = seed * 2654435761u ^ ((uint32_t)t << 20) ^ 0x85EBCA6Bu;
    if (!g_rng)
        g_rng = 1;
    rr(), rr(), rr();
    wz_scale_notes(scale, sc);
    wz_defaults(out, t);
    switch (t) {
    case T_KICK: kick(out, style, root % 12); break;
    case T_LOW: low(out, style, sc); break;
    case T_CLAP: clap(out, style); break;
    case T_HAT: case T_OPEN: case T_RIDE:
        wz_defaults(&hx[0], T_HAT), wz_defaults(&hx[1], T_OPEN), wz_defaults(&hx[2], T_RIDE);
        hats(&hx[0], &hx[1], &hx[2], style);
        *out = hx[t - T_HAT];
        break;
    case T_TOM: tom(out, style, sc, root % 12); break;
    case T_METAL: metal(out, style, sc); break;
    case T_LOOP: loop(out, style, sc); break;
    case T_STAB: stab(out, style, sc); break;
    default: atmos(out, style, sc); break;
    }
    lane_tidy(out);
}
