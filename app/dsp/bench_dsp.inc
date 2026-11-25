/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha */
/* Walzwerk's bench: the voices, the strips and the bus, included twice by bench.c: once as XIP code (FN(x) x_f), once
 * as RAM code (FN(x) x_r, ATTR PLAT_RAM_CODE). Only always-inline helpers are called from here. */

/* a strip: the track's DJ filter (a high-pass, always running), its level, pan and sends */
static ATTR void FN(strip)(int tr, voice_t *v, const float *x, uint32_t n, acc_t *a, int drum)
{
    uint32_t i;
    float gl = LEVEL[tr] * (1.0f - PAN[tr]), gr = LEVEL[tr] * (1.0f + PAN[tr]), se = SEND_E[tr], sr = SEND_R[tr], bp;
    float *ol = drum ? a->dl : a->sl, *or_ = drum ? a->dr : a->sr;
    svf_set(&v->djc, 30.0f, 0.707f);   /* (each block: the DJ's knob moves) */
    for (i = 0; i < n; i++) {
        float lp = svf_run(&v->dj, &v->djc, x[i], &bp), y = x[i] - v->djc.k * bp - lp;   /* the high-pass */
        ol[i] += gl * y;
        or_[i] += gr * y;
        a->echo[i] += se * y;
        a->rev[i] += sr * y;
    }
}

/* each voice renders n samples into o, its hits landing on the segments trig names */
static ATTR void FN(r_kick)(voice_t *v, const uint8_t *tg, float *o, uint32_t n)
{
    uint32_t s, i;
    for (s = 0; s < n / CR; s++) {
        float f0, f1, a1, i0, i1, df, da, di, f, a, idx;
        if (tg[s])
            hit(v, 1.0f, 0.0f);
        if (v->t < 0.0f) {
            for (i = 0; i < CR; i++)
                o[s * CR + i] = 0.0f;
            kick_env[s] = 0.0f;
            continue;
        }
        f0 = 48.0f + 380.0f * fm_expf(-v->t * 33.0f);
        f1 = 48.0f + 380.0f * fm_expf(-(v->t + CR * DT) * 33.0f);
        a1 = v->t > 0.45f ? 0.0f : fm_expf(-(v->t + CR * DT) * 5.0f) * (1.0f - (v->t + CR * DT) / 0.45f);
        if (a1 < 0.0f)
            a1 = 0.0f;
        i0 = 2.0f * fm_expf(-v->t * 250.0f);
        i1 = 2.0f * fm_expf(-(v->t + CR * DT) * 250.0f);
        df = (f1 - f0) * (1.0f / CR);
        da = (a1 - v->amp) * (1.0f / CR);
        di = (i1 - i0) * (1.0f / CR);
        f = f0;
        a = v->amp;
        idx = i0;
        for (i = 0; i < CR; i++) {
            float mo = osc_sin(v->ph[1]) * idx, x;
            v->ph[0] += f * DT;
            if (v->ph[0] >= 1.0f)
                v->ph[0] -= 1.0f;
            v->ph[1] += f * 1.53f * DT;
            if (v->ph[1] >= 1.0f)
                v->ph[1] -= 1.0f;
            x = osc_sin(v->ph[0] + mo) * a;
            if (v->t < 0.003f)          /* the click */
                x += 0.3f * nz(&v->nz) * (1.0f - v->t * 333.0f);
            o[s * CR + i] = clip3(1.6f * x);
            f += df;
            a += da;
            idx += di;
        }
        v->amp = a1;
        kick_env[s] = a1;
        v->t += CR * DT;
        if (v->t > 0.45f)
            v->t = -1.0f, v->amp = 0.0f;
    }
}

static ATTR void FN(r_low)(voice_t *v, const uint8_t *tg, float *o, uint32_t n)   /* a 2-op FM bass, low-passed, driven */
{
    uint32_t s, i;
    for (s = 0; s < n / CR; s++) {
        float a1, i0, i1, da, di, a, idx, inc, bp;
        if (tg[s])
            hit(v, 1.0f, (float)(tg[s] - 1));
        if (v->t < 0.0f) {
            for (i = 0; i < CR; i++)
                o[s * CR + i] = 0.0f;
            continue;
        }
        a1 = v->t + CR * DT < 0.09f ? 1.0f : fm_expf(-(v->t + CR * DT - 0.09f) * 120.0f);
        i0 = 0.4f + 2.2f * fm_expf(-v->t * 30.0f);
        i1 = 0.4f + 2.2f * fm_expf(-(v->t + CR * DT) * 30.0f);
        svf_set(&v->c, 200.0f + 1800.0f * fm_expf(-v->t * 20.0f), 1.2f);
        da = (a1 - v->amp) * (1.0f / CR);
        di = (i1 - i0) * (1.0f / CR);
        a = v->amp;
        idx = i0;
        inc = note_hz(36.0f + v->note) * DT;
        for (i = 0; i < CR; i++) {
            float x = osc_sin(v->ph[0] + osc_sin(v->ph[1]) * idx * 0.159155f);
            v->ph[0] += inc;
            if (v->ph[0] >= 1.0f)
                v->ph[0] -= 1.0f;
            v->ph[1] += inc;
            if (v->ph[1] >= 1.0f)
                v->ph[1] -= 1.0f;
            o[s * CR + i] = clip3(1.5f * svf_run(&v->f, &v->c, x * a, &bp));
            a += da;
            idx += di;
        }
        v->amp = a1;
        v->t += CR * DT;
        if (v->t > 0.2f)
            v->t = -1.0f, v->amp = 0.0f;
    }
}

static ATTR void FN(r_clap)(voice_t *v, const uint8_t *tg, float *o, uint32_t n)   /* noise, three bursts, a band */
{
    uint32_t s, i;
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, bp, te;
        if (tg[s])
            hit(v, 1.0f, 0.0f);
        if (v->t < 0.0f) {
            for (i = 0; i < CR; i++)
                o[s * CR + i] = 0.0f;
            continue;
        }
        te = v->t + CR * DT;
        a1 = te < 0.03f ? fm_expf(-(te - 0.01f * (float)(int)(te * 100.0f)) * 250.0f) : fm_expf(-(te - 0.03f) * 14.0f);
        svf_set(&v->c, 1300.0f, 1.5f);
        da = (a1 - v->amp) * (1.0f / CR);
        a = v->amp;
        for (i = 0; i < CR; i++) {
            svf_run(&v->f, &v->c, nz(&v->nz), &bp);
            o[s * CR + i] = 2.0f * bp * a;
            a += da;
        }
        v->amp = a1;
        v->t += CR * DT;
        if (v->t > 0.4f)
            v->t = -1.0f, v->amp = 0.0f;
    }
}

static ATTR void FN(r_metalhat)(voice_t *v, const uint8_t *tg, float *o, uint32_t n, float decay, float hz, int set, int bell)
{   /* six squares, inharmonic; a high-pass (or a band, the ride's), and the ride's FM bell over them */
    uint32_t s, i, k;
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, bp;
        if (tg[s])
            hit(v, 1.0f, 0.0f);
        if (v->t < 0.0f) {
            for (i = 0; i < CR; i++)
                o[s * CR + i] = 0.0f;
            continue;
        }
        a1 = fm_expf(-(v->t + CR * DT) / decay);
        svf_set(&v->c, hz, bell ? 1.2f : 0.9f);
        da = (a1 - v->amp) * (1.0f / CR);
        a = v->amp;
        for (i = 0; i < CR; i++) {
            float sq = 0.0f, lp;
            for (k = 0; k < 6u; k++) {
                v->ph[k] += SQ[set][k] * DT;
                if (v->ph[k] >= 1.0f)
                    v->ph[k] -= 1.0f;
                sq += v->ph[k] < 0.5f ? 1.0f : -1.0f;
            }
            lp = svf_run(&v->f, &v->c, sq * (1.0f / 6.0f), &bp);
            if (bell) {
                float b = osc_sin(v->ph2[0] + 0.4f * osc_sin(v->ph2[1]));
                v->ph2[0] += 2637.0f * DT;
                if (v->ph2[0] >= 1.0f)
                    v->ph2[0] -= 1.0f;
                v->ph2[1] += 2637.0f * 2.76f * DT;
                if (v->ph2[1] >= 1.0f)
                    v->ph2[1] -= 1.0f;
                o[s * CR + i] = (bp + 0.3f * b) * a;
            } else {
                o[s * CR + i] = (sq * (1.0f / 6.0f) - v->c.k * bp - lp) * a;
            }
            a += da;
        }
        v->amp = a1;
        v->t += CR * DT;
        if (a1 < 0.001f)
            v->t = -1.0f, v->amp = 0.0f;
    }
}

static ATTR void FN(r_tom)(voice_t *v, const uint8_t *tg, float *o, uint32_t n)
{
    uint32_t s, i;
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, f0, f1, df, f;
        if (tg[s])
            hit(v, 1.0f, (float)(tg[s] - 1));
        if (v->t < 0.0f) {
            for (i = 0; i < CR; i++)
                o[s * CR + i] = 0.0f;
            continue;
        }
        a1 = fm_expf(-(v->t + CR * DT) * 12.0f);
        f0 = 95.0f + 15.0f * v->note + 120.0f * fm_expf(-v->t * 40.0f);
        f1 = 95.0f + 15.0f * v->note + 120.0f * fm_expf(-(v->t + CR * DT) * 40.0f);
        df = (f1 - f0) * (1.0f / CR);
        da = (a1 - v->amp) * (1.0f / CR);
        a = v->amp;
        f = f0;
        for (i = 0; i < CR; i++) {
            v->ph[0] += f * DT;
            if (v->ph[0] >= 1.0f)
                v->ph[0] -= 1.0f;
            o[s * CR + i] = (osc_sin(v->ph[0]) + (v->t < 0.004f ? 0.2f * nz(&v->nz) : 0.0f)) * a;
            a += da;
            f += df;
        }
        v->amp = a1;
        v->t += CR * DT;
        if (a1 < 0.001f)
            v->t = -1.0f, v->amp = 0.0f;
    }
}

static ATTR void FN(r_fm3)(voice_t *v, const uint8_t *tg, float *o, uint32_t n, float base)   /* three operators in a chain, a band */
{
    uint32_t s, i;
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, i0, i1, di, idx, inc, bp;
        if (tg[s])
            hit(v, 1.0f, (float)(tg[s] - 1));
        if (v->t < 0.0f) {
            for (i = 0; i < CR; i++)
                o[s * CR + i] = 0.0f;
            continue;
        }
        a1 = fm_expf(-(v->t + CR * DT) * 9.0f);
        i0 = 3.0f * fm_expf(-v->t * 18.0f);
        i1 = 3.0f * fm_expf(-(v->t + CR * DT) * 18.0f);
        svf_set(&v->c, 2500.0f, 2.0f);
        da = (a1 - v->amp) * (1.0f / CR);
        di = (i1 - i0) * (1.0f / CR);
        a = v->amp;
        idx = i0;
        inc = note_hz(base + v->note) * DT;
        for (i = 0; i < CR; i++) {
            float m2 = osc_sin(v->ph[2]) * idx * 0.159155f, m1 = osc_sin(v->ph[1] + m2) * idx * 0.159155f, x;
            x = osc_sin(v->ph[0] + m1);
            v->ph[0] += inc;
            if (v->ph[0] >= 1.0f)
                v->ph[0] -= 1.0f;
            v->ph[1] += inc * 1.41f;
            if (v->ph[1] >= 1.0f)
                v->ph[1] -= 1.0f;
            v->ph[2] += inc * 3.7f;
            if (v->ph[2] >= 1.0f)
                v->ph[2] -= 1.0f;
            svf_run(&v->f, &v->c, x, &bp);
            o[s * CR + i] = (x + bp) * 0.5f * a;
            a += da;
            idx += di;
        }
        v->amp = a1;
        v->t += CR * DT;
        if (a1 < 0.001f)
            v->t = -1.0f, v->amp = 0.0f;
    }
}

static ATTR void FN(r_loop)(voice_t *v, const uint8_t *tg, float *o, uint32_t n)   /* two saws, a resonant low-pass, driven */
{
    uint32_t s, i;
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, inc, inc2, r1, r2, bp;
        if (tg[s])
            hit(v, 1.0f, (float)(tg[s] - 1));
        if (v->t < 0.0f) {
            for (i = 0; i < CR; i++)
                o[s * CR + i] = 0.0f;
            continue;
        }
        a1 = fm_expf(-(v->t + CR * DT) * 8.0f);
        svf_set(&v->c, 300.0f + 3000.0f * fm_expf(-v->t * 25.0f), 4.0f);
        da = (a1 - v->amp) * (1.0f / CR);
        a = v->amp;
        inc = note_hz(48.0f + v->note) * DT;
        inc2 = inc * 1.006f;
        r1 = 1.0f / inc;
        r2 = 1.0f / inc2;
        for (i = 0; i < CR; i++) {
            float x = saw(&v->ph[0], inc, r1) + saw(&v->ph[1], inc2, r2);
            o[s * CR + i] = clip3(1.2f * svf_run(&v->f, &v->c, 0.5f * x, &bp)) * a;
            a += da;
        }
        v->amp = a1;
        v->t += CR * DT;
        if (a1 < 0.001f)
            v->t = -1.0f, v->amp = 0.0f;
    }
}

static ATTR void FN(r_stab)(const uint8_t *tg, float *o, uint32_t n, int notes)   /* up to four notes of two saws, one filter */
{
    uint32_t s, i;
    int k;
    voice_t *v = &STB[0];
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, inc[8], rinc[8];
        if (tg[s])
            hit(v, 1.0f, 0.0f);
        if (v->t < 0.0f) {
            for (i = 0; i < CR; i++)
                o[s * CR + i] = 0.0f;
            continue;
        }
        a1 = fm_expf(-(v->t + CR * DT) * 5.0f);
        svf_set(&v->c, 400.0f + 2500.0f * fm_expf(-v->t * 12.0f), 1.5f);
        for (k = 0; k < notes; k++) {
            inc[2 * k] = note_hz(60.0f + CHORD[k]) * DT;
            inc[2 * k + 1] = inc[2 * k] * 1.008f;
            rinc[2 * k] = 1.0f / inc[2 * k];
            rinc[2 * k + 1] = 1.0f / inc[2 * k + 1];
        }
        da = (a1 - v->amp) * (1.0f / CR);
        a = v->amp;
        for (i = 0; i < CR; i++) {
            float x = 0.0f, bp;
            for (k = 0; k < 2 * notes; k++)
                x += saw(&STB[k >> 1].ph[k & 1], inc[k], rinc[k]);
            o[s * CR + i] = svf_run(&v->f, &v->c, 0.25f * x, &bp) * a;
            a += da;
        }
        v->amp = a1;
        v->t += CR * DT;
        if (a1 < 0.001f)
            v->t = -1.0f, v->amp = 0.0f;
    }
}

static ATTR void FN(r_atmos)(voice_t *v, float *o, uint32_t n)   /* noise through two moving bands, a low drone of two saws */
{
    uint32_t s, i;
    for (s = 0; s < n / CR; s++) {
        float inc = note_hz(36.0f) * DT, inc2 = inc * 1.5037f, r1 = 1.0f / inc, r2 = 1.0f / inc2, lfo;
        v->t += CR * DT;
        if (v->t > 1000.0f)
            v->t -= 1000.0f;
        lfo = osc_sin(v->t * 0.07f);
        svf_set(&v->c, 900.0f + 600.0f * lfo, 6.0f);
        svf_set(&v->c2, 3000.0f - 1500.0f * lfo, 5.0f);
        svf_set(&v->c3, 500.0f, 0.8f);   /* the drone's low-pass */
        for (i = 0; i < CR; i++) {
            float x = nz(&v->nz), b1, b2, d, dl;
            svf_run(&v->f, &v->c, x, &b1);
            svf_run(&v->f2, &v->c2, x, &b2);
            d = saw(&v->ph[0], inc, r1) + saw(&v->ph[1], inc2, r2);
            dl = svf_run(&v->f3, &v->c3, d, &x);
            o[s * CR + i] = 0.3f * (b1 + b2) + 0.2f * dl;
        }
    }
}

static ATTR void FN(bus)(float *l, float *r, uint32_t n)
{
    acc_t *a = &ACCP[0], *b = &ACCP[1];
    uint32_t i, dly = (uint32_t)(blk.sp16 * 3.0f);   /* a dotted eighth */
    float duck = 0.0f;
    if (dly >= ECHO_N)
        dly = ECHO_N - 1u;
    svf_set(&ru_c, 90.0f, 0.8f);
    for (i = 0; i < n; i++) {
        float dl = a->dl[i] + b->dl[i], dr = a->dr[i] + b->dr[i], sl = a->sl[i] + b->sl[i], sr = a->sr[i] + b->sr[i];
        float e = a->echo[i] + b->echo[i], rv = a->rev[i] + b->rev[i], k = (blk.on & 1u) ? kick_mono[i] : 0.0f, ol, or_;
        if ((i & (CR - 1u)) == 0u)
            duck = (blk.on & 1u) ? kick_env[i / CR] : 0.0f;
        ol = sl;
        or_ = sr;
        if (blk.fx >= 3) {              /* the drums driven, the rest ducked under the kick */
            dl = clip3(1.3f * dl);
            dr = clip3(1.3f * dr);
            ol *= 1.0f - 0.6f * duck;
            or_ *= 1.0f - 0.6f * duck;
        }
        ol += dl + 0.9f * k;
        or_ += dr + 0.9f * k;
        if (blk.fx >= 1) {              /* the echo: ping-pong, its repeats darkened */
            uint32_t rd = (echo_w - dly) & (ECHO_N - 1u);
            float yl = (float)echo_buf[0][rd] * (1.0f / 16384.0f), yr = (float)echo_buf[1][rd] * (1.0f / 16384.0f);
            echo_lp[0] += 0.35f * (yl - echo_lp[0]);
            echo_lp[1] += 0.35f * (yr - echo_lp[1]);
            echo_buf[0][echo_w] = (int16_t)(clampf(e + 0.55f * echo_lp[1], -1.99f, 1.99f) * 16384.0f);
            echo_buf[1][echo_w] = (int16_t)(clampf(0.55f * echo_lp[0], -1.99f, 1.99f) * 16384.0f);
            echo_w = (echo_w + 1u) & (ECHO_N - 1u);
            ol += 0.6f * yl;
            or_ += 0.6f * yr;
        }
        if (blk.fx >= 2) {              /* the reverb: two all-passes, then four lines mixed (Hadamard), damped */
            float x = rv, y[RV_N], m[RV_N];
            uint32_t j, off = 0;
            for (j = 0; j < 2u; j++) {
                float *p = ap_buf + (j ? AP_LEN[0] : 0u), d = p[ap_pos[j]], w = x + 0.6f * d;
                p[ap_pos[j]] = w;
                x = d - 0.6f * w;
                if (++ap_pos[j] >= AP_LEN[j])
                    ap_pos[j] = 0;
            }
            for (j = 0; j < RV_N; j++) {
                y[j] = rv_buf[off + rv_pos[j]];
                rv_lp[j] += 0.45f * (y[j] - rv_lp[j]);
                off += RV_LEN[j];
            }
            m[0] = rv_lp[0] + rv_lp[1] + rv_lp[2] + rv_lp[3];
            m[1] = rv_lp[0] - rv_lp[1] + rv_lp[2] - rv_lp[3];
            m[2] = rv_lp[0] + rv_lp[1] - rv_lp[2] - rv_lp[3];
            m[3] = rv_lp[0] - rv_lp[1] - rv_lp[2] + rv_lp[3];
            for (j = 0, off = 0; j < RV_N; j++) {
                rv_buf[off + rv_pos[j]] = x + 0.42f * m[j];
                if (++rv_pos[j] >= RV_LEN[j])
                    rv_pos[j] = 0;
                off += RV_LEN[j];
            }
            ol += 0.5f * (y[0] + y[2]);
            or_ += 0.5f * (y[1] + y[3]);
        }
        if (blk.fx >= 3) {              /* the rumble: the kick into two dark lines, low-passed, ducked */
            float y0 = ru_buf[ru_pos[0]], y1 = ru_buf[RU_A + ru_pos[1]], bp, u;
            ru_lp[0] += 0.08f * (y0 - ru_lp[0]);
            ru_lp[1] += 0.08f * (y1 - ru_lp[1]);
            ru_buf[ru_pos[0]] = 0.5f * k + 0.62f * (ru_lp[0] + ru_lp[1]);
            ru_buf[RU_A + ru_pos[1]] = 0.5f * k + 0.62f * (ru_lp[0] - ru_lp[1]);
            if (++ru_pos[0] >= RU_A)
                ru_pos[0] = 0;
            if (++ru_pos[1] >= RU_B)
                ru_pos[1] = 0;
            u = svf_run(&ru_f, &ru_c, clip3(1.5f * (y0 + y1)), &bp) * (1.0f - 0.9f * duck);
            ol += 0.5f * u;
            or_ += 0.5f * u;
        }
        l[i] = clip3(0.7f * ol);
        r[i] = clip3(0.7f * or_);
    }
    for (i = 0; i < RV_N; i++)
        rv_lp[i] = flushf(rv_lp[i]);
}
