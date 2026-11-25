/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha */
/* Walzwerk's bench, the voices written for speed (bn.fast), included by bench.c: the same sounds as bench_dsp.inc's,
 *   - each voice's state (phases, filters, noise) copied into locals for the block and written back after: the
 *     compiler keeps them in registers instead of loading and storing them every sample
 *   - the strip (the DJ's high-pass, level, pan, sends) done in the voice's own loop, into sums in plain RAM (not the
 *     pool), with restrict pointers
 *   - the oscillators' sine from the table; the hats' six squares as integer phases (their signs counted)
 *   - a silent voice skipped (its strip too) */

static acc_t ACCF[2];                  /* the fast voices' sums: plain RAM */

static AI float tsin01(float ph)       /* the table's sine of a phase in 0..1 */
{
    float x = ph * (float)SINT_N;
    int32_t i = (int32_t)x;
    x -= (float)i;
    return SINT[i] + x * (SINT[i + 1] - SINT[i]);
}
static AI float tsin(float ph)         /* any phase */
{
    ph -= (float)(int32_t)ph;
    if (ph < 0.0f)
        ph += 1.0f;
    return tsin01(ph);
}
static AI float nzl(uint32_t *s)
{
    *s = *s * 1664525u + 1013904223u;
    return (float)(int32_t)*s * (1.0f / 2147483648.0f);
}

/* the strip, in the voice's loop: STRIP_DECL as it begins, STRIP_OUT(y, j) for each sample, STRIP_END after */
#define STRIP_DECL(tr, a, drum, v)                                                                                    \
    float *restrict ol = (drum) ? (a)->dl : (a)->sl, *restrict orr = (drum) ? (a)->dr : (a)->sr;                    \
    float *restrict oe = (a)->echo, *restrict orv = (a)->rev;                                                       \
    const float gl = LEVEL[tr] * (1.0f - PAN[tr]), gr = LEVEL[tr] * (1.0f + PAN[tr]), ge = SEND_E[tr],               \
                gv = SEND_R[tr];                                                                                    \
    svfc_t hc;                                                                                                      \
    float hs1 = (v)->dj.s1, hs2 = (v)->dj.s2;                                                                       \
    svf_set(&hc, 30.0f, 0.707f)
#define STRIP_OUT(y, j)                                                                                               \
    do {                                                                                                            \
        float y_ = (y), v3_ = y_ - hs2, v1_ = hc.a1 * hs1 + hc.a2 * v3_, v2_ = hs2 + hc.a2 * hs1 + hc.a3 * v3_, h_;   \
        hs1 = 2.0f * v1_ - hs1;                                                                                     \
        hs2 = 2.0f * v2_ - hs2;                                                                                     \
        h_ = y_ - hc.k * v1_ - v2_;                                                                                 \
        ol[j] += gl * h_;                                                                                           \
        orr[j] += gr * h_;                                                                                          \
        oe[j] += ge * h_;                                                                                           \
        orv[j] += gv * h_;                                                                                          \
    } while (0)
#define STRIP_END(v) ((v)->dj.s1 = hs1, (v)->dj.s2 = hs2)

/* a voice filter's state and one sample through it (lp returned, bp out) */
#define SVF_RUN(c, s1, s2, x, bp, lp)                                                                                 \
    do {                                                                                                            \
        float x_ = (x), v3_ = x_ - s2, v1_ = (c).a1 * s1 + (c).a2 * v3_, v2_ = s2 + (c).a2 * s1 + (c).a3 * v3_;        \
        s1 = 2.0f * v1_ - s1;                                                                                       \
        s2 = 2.0f * v2_ - s2;                                                                                       \
        bp = v1_;                                                                                                   \
        lp = v2_;                                                                                                   \
    } while (0)

static void k_kick(voice_t *restrict v, const uint8_t *tg, uint32_t n)
{
    float *restrict o = kick_mono;
    float ph0 = v->ph[0], ph1 = v->ph[1], amp = v->amp, t = v->t;
    uint32_t s, i, z = v->nz;
    for (s = 0; s < n / CR; s++) {
        float f0, f1, a1, i0, i1, df, da, di, f, a, idx;
        if (tg[s])
            t = 0.0f;
        if (t < 0.0f) {
            for (i = 0; i < CR; i++)
                o[s * CR + i] = 0.0f;
            kick_env[s] = 0.0f;
            continue;
        }
        f0 = 48.0f + 380.0f * fm_expf(-t * 33.0f);
        f1 = 48.0f + 380.0f * fm_expf(-(t + CR * DT) * 33.0f);
        a1 = t > 0.45f ? 0.0f : fm_expf(-(t + CR * DT) * 5.0f) * (1.0f - (t + CR * DT) / 0.45f);
        if (a1 < 0.0f)
            a1 = 0.0f;
        i0 = 2.0f * fm_expf(-t * 250.0f);
        i1 = 2.0f * fm_expf(-(t + CR * DT) * 250.0f);
        df = (f1 - f0) * (1.0f / CR);
        da = (a1 - amp) * (1.0f / CR);
        di = (i1 - i0) * (1.0f / CR);
        f = f0;
        a = amp;
        idx = i0;
        for (i = 0; i < CR; i++) {
            float mo = tsin01(ph1) * idx, x;
            ph0 += f * DT;
            if (ph0 >= 1.0f)
                ph0 -= 1.0f;
            ph1 += f * 1.53f * DT;
            if (ph1 >= 1.0f)
                ph1 -= 1.0f;
            x = tsin(ph0 + mo) * a;
            if (t < 0.003f)
                x += 0.3f * nzl(&z) * (1.0f - t * 333.0f);
            o[s * CR + i] = clip3(1.6f * x);
            f += df;
            a += da;
            idx += di;
        }
        amp = a1;
        kick_env[s] = a1;
        t += CR * DT;
        if (t > 0.45f)
            t = -1.0f, amp = 0.0f;
    }
    v->ph[0] = ph0, v->ph[1] = ph1, v->amp = amp, v->t = t, v->nz = z;
}

static void k_low(voice_t *restrict v, const uint8_t *tg, uint32_t n, acc_t *restrict ac, int tr)
{
    float ph0 = v->ph[0], ph1 = v->ph[1], amp = v->amp, t = v->t, note = v->note, f1s = v->f.s1, f2s = v->f.s2;
    uint32_t s, i;
    STRIP_DECL(tr, ac, 1, v);
    for (s = 0; s < n / CR; s++) {
        float a1, i0, i1, da, di, a, idx, inc, bp, lp;
        svfc_t c;
        if (tg[s])
            t = 0.0f, note = (float)(tg[s] - 1);
        if (t < 0.0f)
            continue;
        a1 = t + CR * DT < 0.09f ? 1.0f : fm_expf(-(t + CR * DT - 0.09f) * 120.0f);
        i0 = 0.4f + 2.2f * fm_expf(-t * 30.0f);
        i1 = 0.4f + 2.2f * fm_expf(-(t + CR * DT) * 30.0f);
        svf_set(&c, 200.0f + 1800.0f * fm_expf(-t * 20.0f), 1.2f);
        da = (a1 - amp) * (1.0f / CR);
        di = (i1 - i0) * (1.0f / CR);
        a = amp;
        idx = i0;
        inc = note_hz(36.0f + note) * DT;
        for (i = 0; i < CR; i++) {
            float x = tsin(ph0 + tsin01(ph1) * idx * 0.159155f);
            ph0 += inc;
            if (ph0 >= 1.0f)
                ph0 -= 1.0f;
            ph1 += inc;
            if (ph1 >= 1.0f)
                ph1 -= 1.0f;
            SVF_RUN(c, f1s, f2s, x * a, bp, lp);
            STRIP_OUT(clip3(1.5f * lp), s * CR + i);
            a += da;
            idx += di;
        }
        amp = a1;
        t += CR * DT;
        if (t > 0.2f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v);
    v->ph[0] = ph0, v->ph[1] = ph1, v->amp = amp, v->t = t, v->note = note, v->f.s1 = f1s, v->f.s2 = f2s;
}

static void k_clap(voice_t *restrict v, const uint8_t *tg, uint32_t n, acc_t *restrict ac, int tr)
{
    float amp = v->amp, t = v->t, f1s = v->f.s1, f2s = v->f.s2;
    uint32_t s, i, z = v->nz;
    svfc_t c;
    STRIP_DECL(tr, ac, 1, v);
    svf_set(&c, 1300.0f, 1.5f);
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, bp, lp, te;
        if (tg[s])
            t = 0.0f;
        if (t < 0.0f)
            continue;
        te = t + CR * DT;
        a1 = te < 0.03f ? fm_expf(-(te - 0.01f * (float)(int)(te * 100.0f)) * 250.0f) : fm_expf(-(te - 0.03f) * 14.0f);
        da = (a1 - amp) * (1.0f / CR);
        a = amp;
        for (i = 0; i < CR; i++) {
            SVF_RUN(c, f1s, f2s, nzl(&z), bp, lp);
            STRIP_OUT(2.0f * bp * a, s * CR + i);
            a += da;
        }
        amp = a1;
        t += CR * DT;
        if (t > 0.4f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v);
    v->amp = amp, v->t = t, v->nz = z, v->f.s1 = f1s, v->f.s2 = f2s;
}

static void k_metalhat(voice_t *restrict v, const uint8_t *tg, uint32_t n, acc_t *restrict ac, int tr, float decay,
                       float hz, int set, int bell)
{
    float amp = v->amp, t = v->t, f1s = v->f.s1, f2s = v->f.s2, b0 = v->ph2[0], b1 = v->ph2[1];
    uint32_t s, i, p0 = v->ip[0], p1 = v->ip[1], p2 = v->ip[2], p3 = v->ip[3], p4 = v->ip[4], p5 = v->ip[5];
    uint32_t q0 = (uint32_t)(SQ[set][0] * DT * 4294967296.0f), q1 = (uint32_t)(SQ[set][1] * DT * 4294967296.0f),
             q2 = (uint32_t)(SQ[set][2] * DT * 4294967296.0f), q3 = (uint32_t)(SQ[set][3] * DT * 4294967296.0f),
             q4 = (uint32_t)(SQ[set][4] * DT * 4294967296.0f), q5 = (uint32_t)(SQ[set][5] * DT * 4294967296.0f);
    svfc_t c;
    STRIP_DECL(tr, ac, 1, v);
    svf_set(&c, hz, bell ? 1.2f : 0.9f);
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, bp, lp;
        if (tg[s])
            t = 0.0f;
        if (t < 0.0f)
            continue;
        a1 = fm_expf(-(t + CR * DT) / decay);
        da = (a1 - amp) * (1.0f / CR);
        a = amp;
        for (i = 0; i < CR; i++) {
            uint32_t cnt = ((p0 += q0) >> 31) + ((p1 += q1) >> 31) + ((p2 += q2) >> 31) + ((p3 += q3) >> 31) +
                           ((p4 += q4) >> 31) + ((p5 += q5) >> 31);
            float sq = 1.0f - (float)cnt * (1.0f / 3.0f), y;   /* (six signs: +1 in a square's first half) */
            SVF_RUN(c, f1s, f2s, sq, bp, lp);
            if (bell) {
                float b = tsin(b0 + 0.4f * tsin01(b1));
                b0 += 2637.0f * DT;
                if (b0 >= 1.0f)
                    b0 -= 1.0f;
                b1 += 2637.0f * 2.76f * DT;
                if (b1 >= 1.0f)
                    b1 -= 1.0f;
                y = (bp + 0.3f * b) * a;
            } else {
                y = (sq - c.k * bp - lp) * a;
            }
            STRIP_OUT(y, s * CR + i);
            a += da;
        }
        amp = a1;
        t += CR * DT;
        if (a1 < 0.001f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v);
    v->amp = amp, v->t = t, v->f.s1 = f1s, v->f.s2 = f2s, v->ph2[0] = b0, v->ph2[1] = b1;
    v->ip[0] = p0, v->ip[1] = p1, v->ip[2] = p2, v->ip[3] = p3, v->ip[4] = p4, v->ip[5] = p5;
}

static void k_tom(voice_t *restrict v, const uint8_t *tg, uint32_t n, acc_t *restrict ac, int tr)
{
    float ph0 = v->ph[0], amp = v->amp, t = v->t, note = v->note;
    uint32_t s, i, z = v->nz;
    STRIP_DECL(tr, ac, 1, v);
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, f0, f1, df, f;
        if (tg[s])
            t = 0.0f, note = (float)(tg[s] - 1);
        if (t < 0.0f)
            continue;
        a1 = fm_expf(-(t + CR * DT) * 12.0f);
        f0 = 95.0f + 15.0f * note + 120.0f * fm_expf(-t * 40.0f);
        f1 = 95.0f + 15.0f * note + 120.0f * fm_expf(-(t + CR * DT) * 40.0f);
        df = (f1 - f0) * (1.0f / CR);
        da = (a1 - amp) * (1.0f / CR);
        a = amp;
        f = f0;
        for (i = 0; i < CR; i++) {
            ph0 += f * DT;
            if (ph0 >= 1.0f)
                ph0 -= 1.0f;
            STRIP_OUT((tsin01(ph0) + (t < 0.004f ? 0.2f * nzl(&z) : 0.0f)) * a, s * CR + i);
            a += da;
            f += df;
        }
        amp = a1;
        t += CR * DT;
        if (a1 < 0.001f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v);
    v->ph[0] = ph0, v->amp = amp, v->t = t, v->note = note, v->nz = z;
}

static void k_fm3(voice_t *restrict v, const uint8_t *tg, uint32_t n, acc_t *restrict ac, int tr, float base, int drum)
{
    float ph0 = v->ph[0], ph1 = v->ph[1], ph2 = v->ph[2], amp = v->amp, t = v->t, note = v->note, f1s = v->f.s1,
          f2s = v->f.s2;
    uint32_t s, i;
    svfc_t c;
    STRIP_DECL(tr, ac, drum, v);
    svf_set(&c, 2500.0f, 2.0f);
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, i0, i1, di, idx, inc, inc1, inc2, bp, lp;
        if (tg[s])
            t = 0.0f, note = (float)(tg[s] - 1);
        if (t < 0.0f)
            continue;
        a1 = fm_expf(-(t + CR * DT) * 9.0f);
        i0 = 3.0f * fm_expf(-t * 18.0f);
        i1 = 3.0f * fm_expf(-(t + CR * DT) * 18.0f);
        da = (a1 - amp) * (1.0f / CR);
        di = (i1 - i0) * (1.0f / CR);
        a = amp;
        idx = i0;
        inc = note_hz(base + note) * DT;
        inc1 = inc * 1.41f;
        inc2 = inc * 3.7f;
        for (i = 0; i < CR; i++) {
            float k = idx * 0.159155f, m2 = tsin01(ph2) * k, m1 = tsin(ph1 + m2) * k, x = tsin(ph0 + m1);
            ph0 += inc;
            if (ph0 >= 1.0f)
                ph0 -= 1.0f;
            ph1 += inc1;
            if (ph1 >= 1.0f)
                ph1 -= 1.0f;
            ph2 += inc2;
            if (ph2 >= 1.0f)
                ph2 -= 1.0f;
            SVF_RUN(c, f1s, f2s, x, bp, lp);
            STRIP_OUT((x + bp) * 0.5f * a, s * CR + i);
            a += da;
            idx += di;
        }
        amp = a1;
        t += CR * DT;
        if (a1 < 0.001f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v);
    v->ph[0] = ph0, v->ph[1] = ph1, v->ph[2] = ph2, v->amp = amp, v->t = t, v->note = note, v->f.s1 = f1s,
    v->f.s2 = f2s;
}

static void k_loop(voice_t *restrict v, const uint8_t *tg, uint32_t n, acc_t *restrict ac, int tr)
{
    float ph0 = v->ph[0], ph1 = v->ph[1], amp = v->amp, t = v->t, note = v->note, f1s = v->f.s1, f2s = v->f.s2;
    uint32_t s, i;
    STRIP_DECL(tr, ac, 0, v);
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, inc, inc2, r1, r2, bp, lp;
        svfc_t c;
        if (tg[s])
            t = 0.0f, note = (float)(tg[s] - 1);
        if (t < 0.0f)
            continue;
        a1 = fm_expf(-(t + CR * DT) * 8.0f);
        svf_set(&c, 300.0f + 3000.0f * fm_expf(-t * 25.0f), 4.0f);
        da = (a1 - amp) * (1.0f / CR);
        a = amp;
        inc = note_hz(48.0f + note) * DT;
        inc2 = inc * 1.006f;
        r1 = 1.0f / inc;
        r2 = 1.0f / inc2;
        for (i = 0; i < CR; i++) {
            float x = saw(&ph0, inc, r1) + saw(&ph1, inc2, r2);
            SVF_RUN(c, f1s, f2s, 0.5f * x, bp, lp);
            STRIP_OUT(clip3(1.2f * lp) * a, s * CR + i);
            a += da;
        }
        amp = a1;
        t += CR * DT;
        if (a1 < 0.001f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v);
    v->ph[0] = ph0, v->ph[1] = ph1, v->amp = amp, v->t = t, v->note = note, v->f.s1 = f1s, v->f.s2 = f2s;
}

static void k_stab(const uint8_t *tg, uint32_t n, int notes, acc_t *restrict ac, int tr)
{
    voice_t *restrict v = &STB[0];
    float amp = v->amp, t = v->t, f1s = v->f.s1, f2s = v->f.s2, p[8], inc[8], rinc[8];
    uint32_t s, i;
    int k, m = 2 * notes;
    STRIP_DECL(tr, ac, 0, v);
    for (k = 0; k < m; k++) {
        p[k] = STB[k >> 1].ph[k & 1];
        inc[k] = note_hz(60.0f + CHORD[k >> 1]) * DT * ((k & 1) ? 1.008f : 1.0f);
        rinc[k] = 1.0f / inc[k];
    }
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, bp, lp;
        svfc_t c;
        if (tg[s])
            t = 0.0f;
        if (t < 0.0f)
            continue;
        a1 = fm_expf(-(t + CR * DT) * 5.0f);
        svf_set(&c, 400.0f + 2500.0f * fm_expf(-t * 12.0f), 1.5f);
        da = (a1 - amp) * (1.0f / CR);
        a = amp;
        for (i = 0; i < CR; i++) {
            float x = 0.0f;
            for (k = 0; k < m; k++)
                x += saw(&p[k], inc[k], rinc[k]);
            SVF_RUN(c, f1s, f2s, 0.25f * x, bp, lp);
            STRIP_OUT(lp * a, s * CR + i);
            a += da;
        }
        amp = a1;
        t += CR * DT;
        if (a1 < 0.001f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v);
    for (k = 0; k < m; k++)
        STB[k >> 1].ph[k & 1] = p[k];
    v->amp = amp, v->t = t, v->f.s1 = f1s, v->f.s2 = f2s;
}

static void k_atmos(voice_t *restrict v, uint32_t n, acc_t *restrict ac, int tr)
{
    float ph0 = v->ph[0], ph1 = v->ph[1], t = v->t, a1s = v->f.s1, a2s = v->f.s2, b1s = v->f2.s1, b2s = v->f2.s2,
          d1s = v->f3.s1, d2s = v->f3.s2;
    float inc = note_hz(36.0f) * DT, inc2 = inc * 1.5037f, r1 = 1.0f / inc, r2 = 1.0f / inc2;
    uint32_t s, i, z = v->nz;
    svfc_t cd;
    STRIP_DECL(tr, ac, 0, v);
    svf_set(&cd, 500.0f, 0.8f);
    for (s = 0; s < n / CR; s++) {
        float lfo;
        svfc_t c1, c2;
        t += CR * DT;
        if (t > 1000.0f)
            t -= 1000.0f;
        lfo = tsin(t * 0.07f);
        svf_set(&c1, 900.0f + 600.0f * lfo, 6.0f);
        svf_set(&c2, 3000.0f - 1500.0f * lfo, 5.0f);
        for (i = 0; i < CR; i++) {
            float x = nzl(&z), bb1, bb2, bd, l1, l2, dl;
            SVF_RUN(c1, a1s, a2s, x, bb1, l1);
            SVF_RUN(c2, b1s, b2s, x, bb2, l2);
            SVF_RUN(cd, d1s, d2s, saw(&ph0, inc, r1) + saw(&ph1, inc2, r2), bd, dl);
            STRIP_OUT(0.3f * (bb1 + bb2) + 0.2f * dl, s * CR + i);
        }
    }
    STRIP_END(v);
    v->ph[0] = ph0, v->ph[1] = ph1, v->t = t, v->nz = z, v->f.s1 = a1s, v->f.s2 = a2s, v->f2.s1 = b1s, v->f2.s2 = b2s,
    v->f3.s1 = d1s, v->f3.s2 = d2s;
}

/* the fast voices of one core, timed as voices() times its own */
static void voices_fast(int core, uint32_t n)
{
    acc_t *restrict a = &ACCF[core];
    uint32_t i, t0;
    int t, lo = core ? T_TOM : T_KICK, hi = core ? T_ATMOS : T_RIDE;
    for (i = 0; i < n; i++)
        a->dl[i] = a->dr[i] = a->sl[i] = a->sr[i] = a->echo[i] = a->rev[i] = 0.0f;
    for (t = lo; t <= hi; t++) {
        if (!(blk.on >> t & 1u))
            continue;
        t0 = plat_ticks24();
        switch (t) {
        case T_KICK: k_kick(&V[t], trig[t], n); break;
        case T_LOW: k_low(&V[t], trig[t], n, a, t); break;
        case T_CLAP: k_clap(&V[t], trig[t], n, a, t); break;
        case T_HAT: k_metalhat(&V[t], trig[t], n, a, t, 0.035f, 7000.0f, 0, 0); break;
        case T_OPEN: k_metalhat(&V[t], trig[t], n, a, t, 0.25f, 6000.0f, 1, 0); break;
        case T_RIDE: k_metalhat(&V[t], trig[t], n, a, t, 0.9f, 5500.0f, 1, 1); break;
        case T_TOM: k_tom(&V[t], trig[t], n, a, t); break;
        case T_METAL: k_fm3(&V[t], trig[t], n, a, t, 72.0f, 1); break;
        case T_LOOP: k_loop(&V[t], trig[t], n, a, t); break;
        case T_STAB: k_stab(trig[t], n, blk.stab_notes, a, t); break;
        default: k_atmos(&V[t], n, a, t); break;
        }
        bn_ticks[t] += plat_ticks24() - t0;
    }
    if (core == 1 && blk.extra) {
        t0 = plat_ticks24();
        for (t = 0; t < blk.extra; t++)
            k_fm3(&EXV[t], trig_ex, n, a, T_METAL, 60.0f + 5.0f * (float)t, 0);
        bn_ticks[BN_TICK_EXTRA] += plat_ticks24() - t0;
    }
}
