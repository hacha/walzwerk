/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha */
/* Walzwerk's voices, included by wz.c: one voice a track, each written as the bench's FAST ones were (its state
 * copied into locals for the block and written back after; the strip, the DJ's high-pass, the level, the pan and
 * the sends, done in the voice's own loop; the envelopes once every 16 samples, straight lines between; the sine from
 * the table; the hats' six squares as integer phases). A silent voice is skipped, its strip too.
 *
 * What a voice reads: its hits this block (trig: 1 + a MIDI note, trv: the velocity), and EF[t], its values for the
 * block (wz.c's params(): the song's, the locks', the LFO's, 0..1). */

/* where a voice's sound goes for EDIT's picture: the scope's block if it is the track shown, else its core's
 * junk (a store either way: no branch in the voices' loops) */
static AI float *scope_out(const voice_t *v, const acc_t *a)
{
    const uint32_t st = wz.scope_t;
    return st < WZ_NTRACK && v == &V[st] ? scope_buf : scope_junk[a == &ACC[1]];
}

/* the strip: STRIP_DECL as the voice begins, STRIP_SEG(s) at each segment (the gains move a segment at a time to
 * the block's), STRIP_OUT(y, j) each sample, STRIP_END after */
#define STRIP_DECL(v, e, a, drum, n)                                                                                  \
    float *restrict ol = (drum) ? (a)->dl : (a)->sl, *restrict orr = (drum) ? (a)->dr : (a)->sr;                    \
    float *restrict osc = scope_out(v, a);                                                                          \
    float *restrict oe = (a)->echo, *restrict orv = (a)->rev;                                                       \
    const float g0l = (v)->gl, g0r = (v)->gr, g0e = (v)->ge, g0v = (v)->gv, rseg = (float)CR / (float)(n);          \
    const float dgl = ((e)->gl - g0l) * rseg, dgr = ((e)->gr - g0r) * rseg, dge = ((e)->ge - g0e) * rseg,           \
                dgv = ((e)->gv - g0v) * rseg;                                                                       \
    float gl = g0l, gr = g0r, ge = g0e, gv = g0v;                                                                   \
    svfc_t hc;                                                                                                      \
    float hs1 = (v)->dj.s1, hs2 = (v)->dj.s2;                                                                       \
    svf_set(&hc, (e)->hpf, 0.707f)
#define STRIP_SEG(s)                                                                                                  \
    (gl = g0l + dgl * (float)(s), gr = g0r + dgr * (float)(s), ge = g0e + dge * (float)(s), gv = g0v + dgv * (float)(s))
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
        osc[j] = h_;                                                                                                \
    } while (0)
#define STRIP_END(v, e) ((v)->dj.s1 = flushf(hs1), (v)->dj.s2 = flushf(hs2), (v)->gl = (e)->gl, (v)->gr = (e)->gr, \
                         (v)->ge = (e)->ge, (v)->gv = (e)->gv)

/* a filter's sample, its state in locals (lp and bp out) */
#define SVF_RUN(c, s1, s2, x, bp, lp)                                                                                 \
    do {                                                                                                            \
        float x_ = (x), v3_ = x_ - s2, v1_ = (c).a1 * s1 + (c).a2 * v3_, v2_ = s2 + (c).a2 * s1 + (c).a3 * v3_;        \
        s1 = 2.0f * v1_ - s1;                                                                                       \
        s2 = 2.0f * v2_ - s2;                                                                                       \
        bp = v1_;                                                                                                   \
        lp = v2_;                                                                                                   \
    } while (0)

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
static AI float wrap1(float p)         /* back into 0..1 however far it went (a phase's step can pass 1: high notes
                                        * and the LFO's PITCH) */
{
    p -= (float)(int32_t)p;
    return p < 0.0f ? p + 1.0f : p;
}

/* the envelopes' times from 0..1 */
static AI float att_s(float a, float scale) { return (0.0005f + 0.25f * a * a) * scale; }
static AI float tau_s(float d, float lo, float hi) { return lo * fm_exp2f(d * fm_log2f(hi / lo)); }

/* each voice's envelopes (the voices and ENV's picture, wz_env): the attack's scale (att_s), the decay's time
 * constant (tau_s lo..hi, s), ENV 2's and 3's (mlo..mhi) */
static const struct { float atk, dlo, dhi, mlo, mhi; } ENV[WZ_NTRACK] = {
    {0.02f, 0.04f, 0.9f, 0.004f, 0.12f},      /* KICK */
    {0.2f, 0.03f, 1.2f, 0.01f, 0.6f},         /* LOW */
    {0.05f, 0.04f, 0.8f, 0.005f, 0.08f},      /* CLAP */
    {0.05f, 0.008f, 0.35f, 0.005f, 0.2f},     /* HAT */
    {0.05f, 0.05f, 1.5f, 0.005f, 0.2f},       /* OPEN */
    {0.05f, 0.15f, 3.0f, 0.005f, 0.2f},       /* RIDE */
    {0.05f, 0.04f, 1.0f, 0.005f, 0.15f},      /* TOM */
    {0.05f, 0.02f, 1.2f, 0.003f, 0.3f},       /* METAL */
    {0.2f, 0.02f, 1.5f, 0.01f, 0.8f},         /* LOOP */
    {0.5f, 0.03f, 2.0f, 0.01f, 1.0f},         /* STAB */
    {16.0f, 0.2f, 8.0f, 0.3f, 16.0f},         /* ATMOS */
};

/* ENV 2's and 3's targets, a track's (P_MTGT's places): what each moves and how far at AMOUNT 100. The first is the
 * voice's own (ENV 2's from the start: its sweep as it always was). PITCH: octaves (KICK a ratio 1 + amt * AMOUNT^2,
 * CLAP its body's 1 + amt * AMOUNT); TONE the track's filter or brightness, octaves (KICK: its FM index, added; ATMOS:
 * COLOR dark at the start, opening: BLOOM); DRIVE, INDEX (METAL's FM), DRONE (ATMOS's): added */
enum { TG_PITCH, TG_TONE, TG_DRIVE, TG_INDEX, TG_DRONE };
static const struct { uint8_t n, tg[4]; float amt[4]; const char *name[4]; } TGT[WZ_NTRACK] = {
    {3, {TG_PITCH, TG_TONE, TG_DRIVE}, {14.0f, 3.0f, 1.0f}, {"PITCH", "TONE", "DRIVE"}},              /* KICK */
    {3, {TG_TONE, TG_PITCH, TG_DRIVE}, {5.0f, 2.0f, 1.0f}, {"CUTOFF", "PITCH", "DRIVE"}},             /* LOW */
    {3, {TG_PITCH, TG_TONE, TG_DRIVE}, {2.0f, 2.0f, 1.0f}, {"PITCH", "TONE", "DRIVE"}},               /* CLAP */
    {3, {TG_TONE, TG_PITCH, TG_DRIVE}, {1.5f, 1.0f, 1.0f}, {"TONE", "PITCH", "DRIVE"}},               /* HAT */
    {3, {TG_TONE, TG_PITCH, TG_DRIVE}, {1.5f, 1.0f, 1.0f}, {"TONE", "PITCH", "DRIVE"}},               /* OPEN */
    {3, {TG_TONE, TG_PITCH, TG_DRIVE}, {1.5f, 1.0f, 1.0f}, {"TONE", "PITCH", "DRIVE"}},               /* RIDE */
    {3, {TG_PITCH, TG_TONE, TG_DRIVE}, {2.5f, 3.0f, 1.0f}, {"PITCH", "LOWPASS", "DRIVE"}},            /* TOM */
    {4, {TG_INDEX, TG_PITCH, TG_TONE, TG_DRIVE}, {8.0f, 2.0f, 3.0f, 1.0f}, {"INDEX", "PITCH", "FILTER", "DRIVE"}},
    {3, {TG_TONE, TG_PITCH, TG_DRIVE}, {5.0f, 2.0f, 1.0f}, {"CUTOFF", "PITCH", "DRIVE"}},             /* LOOP */
    {3, {TG_TONE, TG_PITCH, TG_DRIVE}, {4.5f, 1.0f, 1.0f}, {"CUTOFF", "PITCH", "DRIVE"}},             /* STAB */
    {3, {TG_TONE, TG_PITCH, TG_DRONE}, {2.5f, 1.0f, 1.0f}, {"COLOR", "PITCH", "DRONE"}},              /* ATMOS */
};
#define KICK_HOLD 0.12f                /* KICK's HOLD at 100, s */
#define CLAP_BURST_FALL 220.0f         /* CLAP: each burst's fall (1/s), its room's level and time (+ ROOM x) */
#define CLAP_ROOM_G 0.35f
#define CLAP_ROOM_T0 0.15f
#define CLAP_ROOM_T1 0.6f
#define CLAP_SPREAD0 0.004f            /* CLAP: a burst's length (+ SPREAD x) */
#define CLAP_SPREAD1 0.016f
static AI float vel_gain(int v) { float x = (float)v * (1.0f / 127.0f); return x * x; }
static AI float drive(float x, float d)   /* 0..1: clean .. hard, about the same loudness */
{
    float g = 1.0f + 6.0f * d;
    return clip3(x * g) * (1.0f + 0.5f * d) / (1.0f + 1.5f * d);
}

/* the velocities: a hit's level (ENV 1's VEL: at 1 the velocity's gain, as always; at 0 every hit full), ENV 2's and
 * 3's depth for the hit (VEL: at 0 the same for all; at 1 the velocity's, straight) */
static AI float vel_level(const eff_t *e, int v)
{
    const float g = vel_gain(v);
    return e->lvel < 1.0f ? g + (1.0f - g) * (1.0f - e->lvel) : g;
}
static AI void vel_hit(voice_t *v, const eff_t *e, int vel)
{
    const float x = 1.0f - (float)vel * (1.0f / 127.0f);
    v->vf[0] = 1.0f - e->mvel[0] * x;
    v->vf[1] = 1.0f - e->mvel[1] * x;
}
static AI float own_mod(const voice_t *v, const eff_t *e) { return e->own ? e->mod * v->vf[0] : 0.0f; }   /* ENV 2's
                                                * AMOUNT for the voice's own sweep (0: ENV 2 elsewhere) */

/* ENV 2 (off the voice's own target) and ENV 3 this segment, from u0 to u1 seconds into the sound: the pitch's factor,
 * a filter's frequency's (TONE), what is added (KICK's TONE, METAL's INDEX, ATMOS's DRONE) and DRIVE's (at u0) */
#define TGB(k) (1u << (k))
typedef struct { float pf0, pf1, tf0, tf1, ad0, ad1, dr; } gm_t;
static AI void gm_seg(int t, const voice_t *v, const eff_t *e, float u0, float u1, gm_t *g)
{
    int j;
    g->pf0 = g->pf1 = g->tf0 = g->tf1 = 1.0f;
    g->ad0 = g->ad1 = g->dr = 0.0f;
    for (j = 0; j < 2; j++) {
        const int k = e->gk[j];
        float a, e0, e1, d;
        if (k < 0)
            continue;
        a = e->ga[j] * v->vf[j];
        e0 = fm_expf(-u0 * e->gw[j]);
        e1 = fm_expf(-u1 * e->gw[j]);
        d = e->gf[j] * a;
        if (k == TG_PITCH) {
            if (t == T_KICK || t == T_CLAP) {   /* (their own laws: a ratio) */
                d = t == T_KICK ? d * a : d;
                g->pf0 *= 1.0f + d * e0, g->pf1 *= 1.0f + d * e1;
            } else
                g->pf0 *= fm_exp2f(d * e0), g->pf1 *= fm_exp2f(d * e1);
        } else if (k == TG_TONE && t != T_KICK) {
            d = t == T_ATMOS ? -d : d;
            g->tf0 *= fm_exp2f(d * e0), g->tf1 *= fm_exp2f(d * e1);
        } else if (k == TG_DRIVE)
            g->dr += d * e0;
        else
            g->ad0 += d * e0, g->ad1 += d * e1;
    }
}

/* ------------------------------------------------------------------- kick --- */
/* a sine whose pitch falls from a punch to its tune, modulated by itself (TONE), a click, held then let go; driven,
 * and GRIT's second clipper. Straight to the bus (kick_mono), where the rumble and the duck read it */
static void k_kick(voice_t *restrict v, const eff_t *e, const uint8_t *tg, const uint8_t *tv, uint32_t n)
{
    float *restrict o = kick_mono;
    float ph0 = v->ph[0], ph1 = v->ph[1], amp = v->amp, t = v->t, vg = v->vel, base = v->note;
    const float tune = (38.0f + 32.0f * e->p[0]) * v->pmul, drv = e->p[1], click = e->p[2],
                tone = 1.6f * e->p[3] * e->p[3];   /* (the tune times the LFO's pitch) */
    const float hold = KICK_HOLD * e->p[4], grit = e->p[7], atk = att_s(e->atk, ENV[T_KICK].atk);
    const float rdec = 1.0f / tau_s(e->dec, ENV[T_KICK].dlo, ENV[T_KICK].dhi),
                rpt = 1.0f / tau_s(e->mtime, ENV[T_KICK].mlo, ENV[T_KICK].mhi);
    const uint32_t gon = e->gon;
    float m1 = own_mod(v, e), depth = 1.0f + TGT[T_KICK].amt[0] * m1 * m1;
    uint32_t s, i, z = v->nz;
    for (s = 0; s < n / CR; s++) {
        float f0, f1, a1, i0, i1, df, da, di, f, a, idx, te, dv = drv;
        if (tg[s]) {
            t = 0.0f;
            vg = vel_level(e, tv[s]);
            vel_hit(v, e, tv[s]);
            m1 = own_mod(v, e), depth = 1.0f + TGT[T_KICK].amt[0] * m1 * m1;
            base = fm_exp2f((float)((int)tg[s] - 1 - 60) * (1.0f / 12.0f));   /* a step's note moves the tune */
        }
        if (t < 0.0f) {
            for (i = 0; i < CR; i++)
                o[s * CR + i] = 0.0f;
            kick_env[s] = 0.0f;
            continue;
        }
        te = t + CR * DT;
        f0 = tune * base * (1.0f + (depth - 1.0f) * fm_expf(-t * rpt));
        f1 = tune * base * (1.0f + (depth - 1.0f) * fm_expf(-te * rpt));
        a1 = te < atk ? te / atk : te < atk + hold ? 1.0f : fm_expf(-(te - atk - hold) * rdec);
        a1 *= vg;
        i0 = tone + 2.0f * click * fm_expf(-t * 300.0f);
        i1 = tone + 2.0f * click * fm_expf(-te * 300.0f);
        if (gon) {                     /* (ENV 2 elsewhere, ENV 3) */
            gm_t g;
            gm_seg(T_KICK, v, e, t, te, &g);
            f0 *= g.pf0, f1 *= g.pf1, i0 += g.ad0, i1 += g.ad1;
            if (gon & TGB(TG_DRIVE))
                dv = clampf(drv + g.dr, 0.0f, 1.0f);
        }
        df = (f1 - f0) * (1.0f / CR);
        da = (a1 - amp) * (1.0f / CR);
        di = (i1 - i0) * (1.0f / CR);
        f = f0;
        a = amp;
        idx = i0;
        for (i = 0; i < CR; i++) {
            float mo = tsin01(ph1) * idx * 0.159155f, x;
            ph0 = wrap1(ph0 + f * DT);
            ph1 = wrap1(ph1 + f * DT);
            x = tsin(ph0 + mo);
            if (t < 0.004f)
                x += click * 0.5f * nz(&z) * (1.0f - t * 250.0f);
            x = drive(x * a, dv);
            if (grit > 0.0f)
                x += grit * (clip3(4.0f * x) * 0.6f - x);
            o[s * CR + i] = x;
            f += df;
            a += da;
            idx += di;
        }
        amp = a1;
        kick_env[s] = a1;
        t = te;
        if (te > atk + hold && a1 < 0.0005f)
            t = -1.0f, amp = 0.0f;
    }
    v->ph[0] = ph0, v->ph[1] = ph1, v->amp = amp, v->t = t, v->nz = z, v->vel = vg, v->note = base;
}

/* -------------------------------------------------------------------- low --- */
/* the bass: an FM sine and a saw (WAVE between), a sub an octave down, through a resonant low-pass its envelope
 * opens; GLIDE slides to a new note */
static void k_low(voice_t *restrict v, const eff_t *e, const uint8_t *tg, const uint8_t *tv, uint32_t n,
                  acc_t *restrict ac)
{
    float ph0 = v->ph[0], ph1 = v->ph[1], ph2 = v->ph[2], ph3 = v->ph[3], amp = v->amp, t = v->t, vg = v->vel;
    float hz = v->hz, hzt = v->note, f1s = v->f.s1, f2s = v->f.s2;
    const float wave = e->p[0], cut = 40.0f * fm_exp2f(e->p[1] * 7.0f), q = 0.6f + 7.0f * e->p[2] * e->p[2],
                drv = e->p[3], fmi = 3.0f * e->p[4] * e->p[4], sub = e->p[5], det = 1.0f + 0.012f * e->p[6],
                glide = e->p[7] > 0.01f ? 1.0f - fm_expf(-(float)CR * DT / (0.003f + 0.15f * e->p[7])) : 1.0f;
    const float atk = att_s(e->atk, ENV[T_LOW].atk), rdec = 1.0f / tau_s(e->dec, ENV[T_LOW].dlo, ENV[T_LOW].dhi),
                rmt = 1.0f / tau_s(e->mtime, ENV[T_LOW].mlo, ENV[T_LOW].mhi), pmul = v->pmul;
    const uint32_t gon = e->gon;
    float envo = TGT[T_LOW].amt[0] * own_mod(v, e);
    uint32_t s, i;
    STRIP_DECL(v, e, ac, 0, n);
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, te, inc, inc2, r1, r2, bp, lp, cf, dv = drv;
        gm_t g;
        svfc_t c;
        STRIP_SEG(s);
        if (tg[s]) {
            float nhz = note_hz((float)(tg[s] - 1));
            if (t < 0.0f || glide >= 1.0f)
                hz = nhz;
            hzt = nhz;
            t = 0.0f;
            vg = vel_level(e, tv[s]);
            vel_hit(v, e, tv[s]);
            envo = TGT[T_LOW].amt[0] * own_mod(v, e);
        }
        if (t < 0.0f)
            continue;
        hz += (hzt - hz) * glide;
        te = t + CR * DT;
        a1 = (te < atk ? te / atk : fm_expf(-(te - atk) * rdec)) * vg;
        cf = cut * fm_exp2f(envo * fm_expf(-t * rmt));
        if (gon) {                     /* (ENV 2 elsewhere, ENV 3) */
            gm_seg(T_LOW, v, e, t, te, &g);
            if (gon & TGB(TG_TONE))
                cf *= g.tf0;
            if (gon & TGB(TG_DRIVE))
                dv = clampf(drv + g.dr, 0.0f, 1.0f);
        }
        svf_set(&c, cf, q);
        da = (a1 - amp) * (1.0f / CR);
        a = amp;
        inc = hz * pmul * DT;
        if (gon & TGB(TG_PITCH))
            inc *= g.pf0;
        inc2 = inc * det;
        r1 = 1.0f / inc;
        r2 = 1.0f / inc2;
        for (i = 0; i < CR; i++) {
            float fm = tsin(ph0 + tsin01(ph0) * fmi * 0.159155f), sw = 0.5f * (saw(&ph1, inc, r1) + saw(&ph2, inc2, r2)),
                  x = fm + wave * (sw - fm) + sub * tsin01(ph3);
            ph0 = wrap1(ph0 + inc);
            ph3 = wrap1(ph3 + 0.5f * inc);
            SVF_RUN(c, f1s, f2s, x, bp, lp);
            STRIP_OUT(drive(lp * a, dv), s * CR + i);
            a += da;
        }
        amp = a1;
        t = te;
        if (te > atk && a1 < 0.0005f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v, e);
    v->ph[0] = ph0, v->ph[1] = ph1, v->ph[2] = ph2, v->ph[3] = ph3, v->amp = amp, v->t = t, v->vel = vg;
    v->hz = hz, v->note = hzt, v->f.s1 = flushf(f1s), v->f.s2 = flushf(f2s);
}

/* ------------------------------------------------------------------- clap --- */
/* noise through a band-pass, struck in bursts (BURSTS of them, SPREAD apart), then its tail; SNARE adds a body (a
 * falling sine), COLOR the noise's brightness, ROOM a longer, softer tail */
static void k_clap(voice_t *restrict v, const eff_t *e, const uint8_t *tg, const uint8_t *tv, uint32_t n,
                   acc_t *restrict ac)
{
    float amp = v->amp, t = v->t, vg = v->vel, f1s = v->f.s1, f2s = v->f.s2, ph0 = v->ph[0], body = v->ph[1],
          pmul = v->note;
    const float tone = 600.0f * fm_exp2f(2.3f * e->p[0]), spread = CLAP_SPREAD0 + CLAP_SPREAD1 * e->p[1],
                drv = e->p[3], snare = e->p[4], bhz = 120.0f + 200.0f * e->p[5], color = e->p[6], room = e->p[7];
    const int bursts = 1 + (int)(e->p[2] * 4.99f);
    const float atk = att_s(e->atk, ENV[T_CLAP].atk), rdec = 1.0f / tau_s(e->dec, ENV[T_CLAP].dlo, ENV[T_CLAP].dhi),
                rroom = 1.0f / (CLAP_ROOM_T0 + CLAP_ROOM_T1 * room),
                rmt = 1.0f / tau_s(e->mtime, ENV[T_CLAP].mlo, ENV[T_CLAP].mhi);
    const float burst_end = spread * (float)bursts;
    const uint32_t gon = e->gon;
    float bend = 1.0f + TGT[T_CLAP].amt[0] * own_mod(v, e);
    uint32_t s, i, z = v->nz;
    svfc_t c;
    STRIP_DECL(v, e, ac, 1, n);
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, bp, lp, te, b1, db, bb, bf, dv = drv;
        gm_t g;
        STRIP_SEG(s);
        if (tg[s]) {
            t = 0.0f;
            vg = vel_level(e, tv[s]);
            vel_hit(v, e, tv[s]);
            bend = 1.0f + TGT[T_CLAP].amt[0] * own_mod(v, e);
            pmul = fm_exp2f((float)((int)tg[s] - 1 - 60) * (1.0f / 12.0f));
        }
        if (t < 0.0f)
            continue;
        if (gon) {                     /* (ENV 2 elsewhere, ENV 3) */
            gm_seg(T_CLAP, v, e, t, t + CR * DT, &g);
            if (gon & TGB(TG_DRIVE))
                dv = clampf(drv + g.dr, 0.0f, 1.0f);
        }
        if (gon & TGB(TG_TONE))
            svf_set(&c, tone * pmul * v->pmul * g.tf0, 1.6f);
        else
            svf_set(&c, tone * pmul * v->pmul, 1.6f);
        te = t + CR * DT;
        if (te < burst_end) {          /* the bursts: each a quick fall, the next starting over */
            float k = te - spread * (float)(int)(te / spread);
            a1 = fm_expf(-k * CLAP_BURST_FALL);
        } else {
            a1 = fm_expf(-(te - burst_end) * rdec) + room * CLAP_ROOM_G * fm_expf(-(te - burst_end) * rroom);
        }
        if (te < atk)
            a1 *= te / atk;
        a1 *= vg;
        b1 = snare * vg * fm_expf(-te * 18.0f);
        da = (a1 - amp) * (1.0f / CR);
        db = (b1 - body) * (1.0f / CR);
        a = amp;
        bb = body;
        bf = bhz * pmul * v->pmul * (1.0f + (bend - 1.0f) * fm_expf(-t * rmt)) * DT;
        if (gon & TGB(TG_PITCH))
            bf *= g.pf0;
        for (i = 0; i < CR; i++) {
            float x = nz(&z), y;
            SVF_RUN(c, f1s, f2s, x, bp, lp);
            y = 2.0f * bp + color * (x - lp - 0.6f * bp) * 0.6f;
            ph0 = wrap1(ph0 + bf);
            y = y * a + bb * tsin01(ph0);
            STRIP_OUT(drive(y, dv), s * CR + i);
            a += da;
            bb += db;
        }
        amp = a1;
        body = b1;
        t = te;
        if (te > burst_end && a1 < 0.0005f && b1 < 0.0005f)
            t = -1.0f, amp = 0.0f, body = 0.0f;
    }
    STRIP_END(v, e);
    v->amp = amp, v->t = t, v->nz = z, v->vel = vg, v->f.s1 = flushf(f1s), v->f.s2 = flushf(f2s), v->ph[0] = ph0,
    v->ph[1] = body, v->note = pmul;
}

/* ---------------------------------------------------------- hats and ride --- */
/* six squares a metal cluster (integer phases), METAL between them and noise, through a resonant filter (high-pass
 * for the hats, band for the ride) and a gentle low-pass above it (an octave over TONE, 7–14 kHz: the top not
 * fizzing); BELL a ringing FM partial; GRIT holds samples (a rougher grain). The OPEN hat is choked by the HAT
 * (v->choke) */
static const float SQ_HZ[3][6] = {{307.9f, 456.6f, 554.4f, 784.0f, 810.0f, 1200.0f},
                                  {353.0f, 512.0f, 621.0f, 873.0f, 1004.0f, 1351.0f},
                                  {263.0f, 400.0f, 523.0f, 715.0f, 931.0f, 1110.0f}};
static void k_metal(voice_t *restrict v, const eff_t *e, const uint8_t *tg, const uint8_t *tv, uint32_t n,
                    acc_t *restrict ac, int set, float dlo, float dhi, int ride)
{
    float amp = v->amp, t = v->t, vg = v->vel, f1s = v->f.s1, f2s = v->f.s2, b0 = v->ph[0], b1 = v->ph[1],
          hold = v->ph[2], pmul = v->note, top = v->f2.s1;
    uint32_t s, i, p0 = v->ip[0], p1 = v->ip[1], p2 = v->ip[2], p3 = v->ip[3], p4 = v->ip[4], p5 = v->ip[5];
    uint32_t q[6], z = v->nz, gc = v->gc;
    const float tone = 2500.0f * fm_exp2f(2.4f * e->p[0]), metal = e->p[1], q0 = 0.7f + 4.0f * e->p[2] * e->p[2],
                pitch = 0.7f + 0.7f * e->p[3], bell = e->p[4], drv = e->p[5], grit = e->p[7];
    const float atk = att_s(e->atk, ENV[T_HAT + set].atk), rdec = 1.0f / tau_s(e->dec, dlo, dhi),
                rmt = 1.0f / tau_s(e->mtime, ENV[T_HAT + set].mlo, ENV[T_HAT + set].mhi);
    const uint32_t gon = e->gon;
    float sweep = TGT[T_HAT + set].amt[0] * own_mod(v, e), bpf = 1.0f;
    const float topk = 1.0f - fm_expf(-6.2831853f * clampf(2.0f * tone, 7000.0f, 14000.0f) * DT);
    const uint32_t hold_n = grit > 0.02f ? 1u + (uint32_t)(grit * 7.0f) : 1u;
    int k;
    svfc_t c;
    STRIP_DECL(v, e, ac, 1, n);
    for (k = 0; k < 6; k++)
        q[k] = (uint32_t)(SQ_HZ[set][k] * pitch * pmul * v->pmul * DT * 4294967296.0f);
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, bp, lp, te, cf, dv = drv;
        gm_t g;
        STRIP_SEG(s);
        if (tg[s]) {
            t = 0.0f;
            vg = vel_level(e, tv[s]);
            vel_hit(v, e, tv[s]);
            sweep = TGT[T_HAT + set].amt[0] * own_mod(v, e);
            v->choke = 0;
            pmul = fm_exp2f((float)((int)tg[s] - 1 - 60) * (1.0f / 12.0f));
            for (k = 0; k < 6; k++)
                q[k] = (uint32_t)(SQ_HZ[set][k] * pitch * pmul * v->pmul * DT * 4294967296.0f);
        }
        if (t < 0.0f)
            continue;
        te = t + CR * DT;
        a1 = (te < atk ? te / atk : fm_expf(-(te - atk) * rdec)) * vg;
        if (v->choke)
            a1 = amp * 0.6f;
        cf = tone * fm_exp2f(sweep * fm_expf(-t * rmt));
        if (gon) {                     /* (ENV 2 elsewhere, ENV 3) */
            gm_seg(T_HAT + set, v, e, t, te, &g);
            if (gon & TGB(TG_TONE))
                cf *= g.tf0;
            if (gon & TGB(TG_DRIVE))
                dv = clampf(drv + g.dr, 0.0f, 1.0f);
            if (gon & TGB(TG_PITCH)) {   /* (the squares' steps anew: below the Nyquist) */
                bpf = g.pf0;
                for (k = 0; k < 6; k++)
                    q[k] = (uint32_t)(fm_minf(SQ_HZ[set][k] * pitch * pmul * v->pmul * bpf * DT, 0.45f) *
                                      4294967296.0f);
            }
        }
        svf_set(&c, cf, q0);
        da = (a1 - amp) * (1.0f / CR);
        a = amp;
        for (i = 0; i < CR; i++) {
            uint32_t cnt = ((p0 += q[0]) >> 31) + ((p1 += q[1]) >> 31) + ((p2 += q[2]) >> 31) +
                           ((p3 += q[3]) >> 31) + ((p4 += q[4]) >> 31) + ((p5 += q[5]) >> 31);
            float sq = 1.0f - (float)cnt * (1.0f / 3.0f), x = sq + metal * (nz(&z) - sq), y;
            SVF_RUN(c, f1s, f2s, x, bp, lp);
            y = ride ? bp + 0.3f * (x - lp) : x - c.k * bp - lp;
            if (bell > 0.0f) {
                y += bell * 0.5f * tsin(b0 + 0.6f * tsin01(b1));
                b0 = wrap1(b0 + 2637.0f * pitch * pmul * v->pmul * DT * bpf);
                b1 = wrap1(b1 + 2637.0f * 2.76f * pitch * pmul * v->pmul * DT * bpf);
            }
            top += topk * (y - top);
            y = top;
            if (++gc >= hold_n)
                gc = 0, hold = y;
            STRIP_OUT(drive(hold * a, dv), s * CR + i);
            a += da;
        }
        amp = a1;
        t = te;
        if (te > atk && a1 < 0.0005f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v, e);
    v->amp = amp, v->t = t, v->vel = vg, v->f.s1 = flushf(f1s), v->f.s2 = flushf(f2s), v->ph[0] = b0, v->ph[1] = b1,
    v->ph[2] = hold, v->nz = z, v->gc = gc, v->note = pmul, v->f2.s1 = flushf(top);
    v->ip[0] = p0, v->ip[1] = p1, v->ip[2] = p2, v->ip[3] = p3, v->ip[4] = p4, v->ip[5] = p5;
}

/* -------------------------------------------------------------------- tom --- */
/* a sine (FM'd by itself, TONE), its pitch falling from a bend, with a ring a fifth up and noise at the strike,
 * through a low-pass (the hard groove's sixteenth toms, low-passed, rolling under the kick) */
static void k_tom(voice_t *restrict v, const eff_t *e, const uint8_t *tg, const uint8_t *tv, uint32_t n,
                  acc_t *restrict ac)
{
    float ph0 = v->ph[0], ph1 = v->ph[1], amp = v->amp, t = v->t, vg = v->vel, hz = v->hz, f1s = v->f.s1,
          f2s = v->f.s2;
    const float tune = 60.0f * fm_exp2f(2.3f * e->p[0]), fmi = 2.0f * e->p[1] * e->p[1], noise = e->p[2],
                drv = e->p[3], lpf = 150.0f * fm_exp2f(5.8f * e->p[4]), ring = e->p[6], grit = e->p[7];
    const float atk = att_s(e->atk, ENV[T_TOM].atk), rdec = 1.0f / tau_s(e->dec, ENV[T_TOM].dlo, ENV[T_TOM].dhi),
                rmt = 1.0f / tau_s(e->mtime, ENV[T_TOM].mlo, ENV[T_TOM].mhi), pmul = v->pmul;
    const uint32_t gon = e->gon;
    float bend = TGT[T_TOM].amt[0] * own_mod(v, e);
    uint32_t s, i, z = v->nz;
    svfc_t c;
    STRIP_DECL(v, e, ac, 1, n);
    svf_set(&c, lpf, 0.8f);
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, f0, f1, df, f, te, bp, lp, dv = drv;
        STRIP_SEG(s);
        if (tg[s]) {
            t = 0.0f;
            vg = vel_level(e, tv[s]);
            vel_hit(v, e, tv[s]);
            bend = TGT[T_TOM].amt[0] * own_mod(v, e);
            hz = tune * fm_exp2f((float)((int)tg[s] - 1 - 60) * (1.0f / 12.0f));
        }
        if (t < 0.0f)
            continue;
        te = t + CR * DT;
        a1 = (te < atk ? te / atk : fm_expf(-(te - atk) * rdec)) * vg;
        f0 = hz * pmul * fm_exp2f(bend * fm_expf(-t * rmt));
        f1 = hz * pmul * fm_exp2f(bend * fm_expf(-te * rmt));
        if (gon) {                     /* (ENV 2 elsewhere, ENV 3) */
            gm_t g;
            gm_seg(T_TOM, v, e, t, te, &g);
            f0 *= g.pf0, f1 *= g.pf1;
            if (gon & TGB(TG_TONE))
                svf_set(&c, lpf * g.tf0, 0.8f);
            if (gon & TGB(TG_DRIVE))
                dv = clampf(drv + g.dr, 0.0f, 1.0f);
        }
        df = (f1 - f0) * (1.0f / CR);
        da = (a1 - amp) * (1.0f / CR);
        a = amp;
        f = f0;
        for (i = 0; i < CR; i++) {
            float x = tsin(ph0 + tsin01(ph0) * fmi * 0.159155f) + ring * 0.5f * tsin01(ph1);
            ph0 = wrap1(ph0 + f * DT);
            ph1 = wrap1(ph1 + 1.5f * f * DT);
            if (t < 0.006f)
                x += noise * nz(&z) * (1.0f - t * 166.0f);
            SVF_RUN(c, f1s, f2s, x, bp, lp);
            x = drive(lp * a, dv);
            if (grit > 0.0f)
                x += grit * (clip3(4.0f * x) * 0.6f - x);
            STRIP_OUT(x, s * CR + i);
            a += da;
            f += df;
        }
        amp = a1;
        t = te;
        if (te > atk && a1 < 0.0005f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v, e);
    v->ph[0] = ph0, v->ph[1] = ph1, v->amp = amp, v->t = t, v->vel = vg, v->hz = hz, v->nz = z,
    v->f.s1 = flushf(f1s), v->f.s2 = flushf(f2s);
}

/* ------------------------------------------------------------------ metal --- */
/* three operators in a row (the industrial's struck metal): the carrier at PITCH, two modulators at RATIO's
 * inharmonic ratios, INDEX deep at the strike (ENV's MOD) and settling; NOISE roughens the modulation; a resonant
 * band-pass after */
static const float RATIOS[8] = {1.41f, 1.73f, 2.0f, 2.41f, 2.76f, 3.14f, 3.5f, 4.23f};
static void k_fm3(voice_t *restrict v, const eff_t *e, const uint8_t *tg, const uint8_t *tv, uint32_t n,
                  acc_t *restrict ac)
{
    float ph0 = v->ph[0], ph1 = v->ph[1], ph2 = v->ph[2], amp = v->amp, t = v->t, vg = v->vel, hz = v->hz,
          f1s = v->f.s1, f2s = v->f.s2;
    const float pitch = 100.0f * fm_exp2f(3.9f * e->p[0]), rx = e->p[1] * 6.99f, base_i = 6.0f * e->p[2],
                noise = e->p[3], filt = 300.0f * fm_exp2f(5.5f * e->p[4]), q0 = 0.7f + 6.0f * e->p[5] * e->p[5],
                drv = e->p[6];
    const int ri = (int)rx;
    const float r1 = RATIOS[ri] + (rx - (float)ri) * (RATIOS[ri + 1] - RATIOS[ri]), r2 = r1 * 1.53f;
    const float atk = att_s(e->atk, ENV[T_METAL].atk), rdec = 1.0f / tau_s(e->dec, ENV[T_METAL].dlo, ENV[T_METAL].dhi),
                rmt = 1.0f / tau_s(e->mtime, ENV[T_METAL].mlo, ENV[T_METAL].mhi), pmul = v->pmul;
    const uint32_t gon = e->gon;
    float imod = TGT[T_METAL].amt[0] * own_mod(v, e);
    uint32_t s, i, z = v->nz;
    svfc_t c;
    STRIP_DECL(v, e, ac, 1, n);
    svf_set(&c, filt, q0);
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, i0, i1, di, idx, inc, inc1, inc2, bp, lp, te, dv = drv;
        gm_t g;
        STRIP_SEG(s);
        if (tg[s]) {
            t = 0.0f;
            vg = vel_level(e, tv[s]);
            vel_hit(v, e, tv[s]);
            imod = TGT[T_METAL].amt[0] * own_mod(v, e);
            hz = pitch * fm_exp2f((float)((int)tg[s] - 1 - 60) * (1.0f / 12.0f));
        }
        if (t < 0.0f)
            continue;
        te = t + CR * DT;
        a1 = (te < atk ? te / atk : fm_expf(-(te - atk) * rdec)) * vg;
        i0 = base_i + imod * fm_expf(-t * rmt);
        i1 = base_i + imod * fm_expf(-te * rmt);
        if (gon) {                     /* (ENV 2 elsewhere, ENV 3) */
            gm_seg(T_METAL, v, e, t, te, &g);
            i0 += g.ad0, i1 += g.ad1;
            if (gon & TGB(TG_TONE))
                svf_set(&c, filt * g.tf0, q0);
            if (gon & TGB(TG_DRIVE))
                dv = clampf(drv + g.dr, 0.0f, 1.0f);
        }
        da = (a1 - amp) * (1.0f / CR);
        di = (i1 - i0) * (1.0f / CR);
        a = amp;
        idx = i0;
        inc = hz * pmul * DT;
        if (gon & TGB(TG_PITCH))
            inc *= g.pf0;
        inc1 = inc * r1;
        inc2 = inc * r2;
        for (i = 0; i < CR; i++) {
            float k = idx * 0.159155f, m2 = (tsin01(ph2) + noise * nz(&z)) * k, m1 = tsin(ph1 + m2) * k,
                  x = tsin(ph0 + m1);
            ph0 = wrap1(ph0 + inc);
            ph1 = wrap1(ph1 + inc1);
            ph2 = wrap1(ph2 + inc2);
            SVF_RUN(c, f1s, f2s, x, bp, lp);
            STRIP_OUT(drive((0.4f * x + bp) * a, dv), s * CR + i);
            a += da;
            idx += di;
        }
        amp = a1;
        t = te;
        if (te > atk && a1 < 0.0005f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v, e);
    v->ph[0] = ph0, v->ph[1] = ph1, v->ph[2] = ph2, v->amp = amp, v->t = t, v->vel = vg, v->hz = hz, v->nz = z,
    v->f.s1 = flushf(f1s), v->f.s2 = flushf(f2s);
}

/* ------------------------------------------------------------------- loop --- */
/* the hypnotic line: two saws (or a pulse from them: WAVE), OCTAVE up or down, through a resonant low-pass its
 * envelope opens (ACCENT: the loud steps more), GLIDE between steps */
static void k_loop(voice_t *restrict v, const eff_t *e, const uint8_t *tg, const uint8_t *tv, uint32_t n,
                   acc_t *restrict ac)
{
    float ph0 = v->ph[0], ph1 = v->ph[1], ph2 = v->ph[2], amp = v->amp, t = v->t, vg = v->vel, hz = v->hz,
          hzt = v->note, acc = v->ph[3], f1s = v->f.s1, f2s = v->f.s2;
    const float wave = e->p[0], cut = 80.0f * fm_exp2f(e->p[1] * 6.5f), q0 = 0.6f + 11.0f * e->p[2] * e->p[2],
                drv = e->p[3], det = 1.0f + 0.015f * e->p[4], oct = fm_exp2f((float)((int)(e->p[5] * 3.99f) - 1)),
                accent = e->p[6],
                glide = e->p[7] > 0.01f ? 1.0f - fm_expf(-(float)CR * DT / (0.003f + 0.12f * e->p[7])) : 1.0f;
    const float atk = att_s(e->atk, ENV[T_LOOP].atk), rdec = 1.0f / tau_s(e->dec, ENV[T_LOOP].dlo, ENV[T_LOOP].dhi),
                rmt = 1.0f / tau_s(e->mtime, ENV[T_LOOP].mlo, ENV[T_LOOP].mhi), pmul = v->pmul;
    const uint32_t gon = e->gon;
    float envo = TGT[T_LOOP].amt[0] * own_mod(v, e);
    uint32_t s, i;
    STRIP_DECL(v, e, ac, 0, n);
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, te, inc, inc2, r1, r2, bp, lp, cf, dv = drv;
        gm_t g;
        svfc_t c;
        STRIP_SEG(s);
        if (tg[s]) {
            float nhz = note_hz((float)(tg[s] - 1));
            if (t < 0.0f || glide >= 1.0f)
                hz = nhz;
            hzt = nhz;
            t = 0.0f;
            vg = vel_level(e, tv[s]);
            vel_hit(v, e, tv[s]);
            envo = TGT[T_LOOP].amt[0] * own_mod(v, e);
            acc = accent * (float)tv[s] * (1.0f / 127.0f);
        }
        if (t < 0.0f)
            continue;
        hz += (hzt - hz) * glide;
        te = t + CR * DT;
        a1 = (te < atk ? te / atk : fm_expf(-(te - atk) * rdec)) * vg;
        cf = cut * fm_exp2f((envo + 3.0f * acc) * fm_expf(-t * rmt));
        if (gon) {                     /* (ENV 2 elsewhere, ENV 3) */
            gm_seg(T_LOOP, v, e, t, te, &g);
            if (gon & TGB(TG_TONE))
                cf *= g.tf0;
            if (gon & TGB(TG_DRIVE))
                dv = clampf(drv + g.dr, 0.0f, 1.0f);
        }
        svf_set(&c, cf, q0);
        da = (a1 - amp) * (1.0f / CR);
        a = amp;
        inc = hz * oct * pmul * DT;
        if (gon & TGB(TG_PITCH))
            inc *= g.pf0;
        inc2 = inc * det;
        r1 = 1.0f / inc;
        r2 = 1.0f / inc2;
        for (i = 0; i < CR; i++) {    /* (ph2 runs half a turn from ph0: their difference a square) */
            float s1 = saw(&ph0, inc, r1), s2 = saw(&ph1, inc2, r2), s3 = saw(&ph2, inc, r1),
                  x = s1 + s2 + wave * (s1 - s3 - s1 - s2);
            SVF_RUN(c, f1s, f2s, 0.5f * x, bp, lp);
            STRIP_OUT(drive(lp * a, dv), s * CR + i);
            a += da;
        }
        amp = a1;
        t = te;
        if (te > atk && a1 < 0.0005f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v, e);
    v->ph[0] = ph0, v->ph[1] = ph1, v->ph[2] = ph2, v->ph[3] = acc, v->amp = amp, v->t = t, v->vel = vg, v->hz = hz,
    v->note = hzt, v->f.s1 = flushf(f1s), v->f.s2 = flushf(f2s);
}

/* ------------------------------------------------------------------- stab --- */
/* a chord (CHORD's shape, VOICES of its notes), each note two saws (DETUNE), through a resonant low-pass its
 * envelope opens: the deep's dub chord, short or long */
static const int8_t CHORDS[8][4] = {{0, 3, 7, 10}, {0, 3, 7, 14}, {0, 5, 7, 10}, {0, 7, 12, 19},
                                    {0, 3, 7, 12}, {0, 3, 10, 17}, {0, 12, 19, 24}, {0, 3, 8, 15}};
static void k_stab(voice_t *restrict v, const eff_t *e, const uint8_t *tg, const uint8_t *tv, uint32_t n,
                   acc_t *restrict ac)
{
    float amp = v->amp, t = v->t, vg = v->vel, f1s = v->f.s1, f2s = v->f.s2, p[8], inc[8], rinc[8], root = v->note;
    const int ch = (int)(e->p[0] * 7.99f), m = 2 * (1 + (int)(e->p[4] * 3.99f));
    const float cut = 100.0f * fm_exp2f(e->p[1] * 6.5f), q0 = 0.6f + 6.0f * e->p[2] * e->p[2],
                det = 1.0f + 0.02f * e->p[3], drv = e->p[6], wave = e->p[7];
    const float atk = att_s(e->atk, ENV[T_STAB].atk), rdec = 1.0f / tau_s(e->dec, ENV[T_STAB].dlo, ENV[T_STAB].dhi),
                rmt = 1.0f / tau_s(e->mtime, ENV[T_STAB].mlo, ENV[T_STAB].mhi), pmul = v->pmul,
                norm = 1.0f / (float)m;
    const uint32_t gon = e->gon;
    float envo = TGT[T_STAB].amt[0] * own_mod(v, e), pin[8], prin[8];
    const float *ic = inc, *ric = rinc;   /* (the notes' steps this segment: ENV's PITCH moving them, pin) */
    uint32_t s, i;
    int k;
    STRIP_DECL(v, e, ac, 0, n);
    for (k = 0; k < 8; k++)
        p[k] = v->ph8[k];
    for (s = 0; s < n / CR; s++) {
        float a1, da, a, te, bp, lp, cf, dv = drv;
        svfc_t c;
        STRIP_SEG(s);
        if (tg[s]) {
            t = 0.0f;
            vg = vel_level(e, tv[s]);
            vel_hit(v, e, tv[s]);
            envo = TGT[T_STAB].amt[0] * own_mod(v, e);
            root = (float)(tg[s] - 1);
        }
        if (t < 0.0f)
            continue;
        if (s == 0 || tg[s]) {
            for (k = 0; k < m; k++) {
                inc[k] = note_hz(root + (float)CHORDS[ch][k >> 1]) * pmul * DT * ((k & 1) ? det : 1.0f);
                rinc[k] = 1.0f / inc[k];
            }
        }
        te = t + CR * DT;
        a1 = (te < atk ? te / atk : fm_expf(-(te - atk) * rdec)) * vg;
        cf = cut * fm_exp2f(envo * fm_expf(-t * rmt));
        if (gon) {                     /* (ENV 2 elsewhere, ENV 3) */
            gm_t g;
            gm_seg(T_STAB, v, e, t, te, &g);
            if (gon & TGB(TG_TONE))
                cf *= g.tf0;
            if (gon & TGB(TG_DRIVE))
                dv = clampf(drv + g.dr, 0.0f, 1.0f);
            if (gon & TGB(TG_PITCH)) {
                for (k = 0; k < m; k++)
                    pin[k] = inc[k] * g.pf0, prin[k] = rinc[k] / g.pf0;
                ic = pin, ric = prin;
            }
        }
        svf_set(&c, cf, q0);
        da = (a1 - amp) * (1.0f / CR);
        a = amp;
        for (i = 0; i < CR; i++) {
            float x = 0.0f;
            for (k = 0; k < m; k++) {
                float y = saw(&p[k], ic[k], ric[k]);
                x += y + wave * (fm_fabsf(y) * 2.0f - 1.0f - y);
            }
            SVF_RUN(c, f1s, f2s, x * norm, bp, lp);
            STRIP_OUT(drive(1.6f * lp * a, dv), s * CR + i);
            a += da;
        }
        amp = a1;
        t = te;
        if (te > atk && a1 < 0.0005f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v, e);
    for (k = 0; k < 8; k++)
        v->ph8[k] = p[k];
    v->amp = amp, v->t = t, v->vel = vg, v->note = root, v->f.s1 = flushf(f1s), v->f.s2 = flushf(f2s);
}

/* ------------------------------------------------------------------ atmos --- */
/* the air: what SOURCE gives - noise (left), the two saws (the middle: the root and a fifth, or TUNE's interval), each
 * saw a spread three (a pad, at three quarters) or glass (right: each note a sine an octave up, phase-modulated at seven
 * times that, its brightness swaying with MOTION), the neighbours blended between - through two resonant band-passes
 * that sway (MOTION): wind, or a voice whose vowel turns, or ringing; and a drone of the same tone low-passed (DARK);
 * swells as its steps strike, with long envelopes. A breath of air over the noise, less as the drone grows. Only what
 * SOURCE blends is computed (the noise for GRIT's clicks too). A step while it still sounds moves the note and swells
 * on from the level it is at (legato: a chord changing under it, no dip; BLOOM's opening kept, timed from the sound's
 * start) */
static const float INTERVALS[6] = {7.0f, 12.0f, 5.0f, 10.0f, 3.0f, 0.0f};
#define PAD_UP 1.0057929f              /* (the pad's spread: a tenth of a semitone either way) */
#define PAD_DN 0.9942404f
#define GLASS_BP 0.3f                  /* (glass beside the saws: into the band-passes less, its partials strong where
                                        * a saw's are weak) */
#define GLASS_DR 0.8f
static void k_atmos(voice_t *restrict v, const eff_t *e, const uint8_t *tg, const uint8_t *tv, uint32_t n,
                    acc_t *restrict ac)
{
    float ph0 = v->ph[0], ph1 = v->ph[1], lt = v->ph[2], amp = v->amp, t = v->t, vg = v->vel, root = v->note,
          a1s = v->f.s1, a2s = v->f.s2, b1s = v->f2.s1, b2s = v->f2.s2, d1s = v->f3.s1, d2s = v->f3.s2, tb = v->ph[3],
          q[8];
    const float color = 400.0f * fm_exp2f(3.0f * e->p[0]), motion = 0.02f + 0.5f * e->p[1] * e->p[1],
                drone = e->p[2], q0 = 1.0f + 10.0f * e->p[3], iv = INTERVALS[(int)(e->p[4] * 5.99f)], sr = e->p[5],
                m = sr < 0.5f ? 2.0f * sr : 1.0f,                                  /* noise .. the tone */
                u = sr <= 0.5f ? 0.0f : sr >= 0.75f ? 1.0f : 4.0f * (sr - 0.5f),   /* the saws .. the pad */
                g = sr <= 0.75f ? 0.0f : 4.0f * (sr - 0.75f),                      /* the pad .. glass */
                dark = 150.0f * fm_exp2f(5.0f * e->p[6]), grit = e->p[7],
                sg = 0.7f * m * fm_exp2f(-0.5f * fm_log2f(q0)), hiss = 0.03f * (1.0f - drone) * (1.0f - m);   /* (the
                                                * tone by the band-passes' Q: a harmonic on a centre is Q times louder) */
    const float wsaw = fm_sqrtf(1.0f - g) * fm_exp2f(-0.5f * fm_log2f(1.0f + 2.0f * u * u)), wside = wsaw * u,
                wgb = fm_sqrtf(g) * GLASS_BP, wgd = fm_sqrtf(g) * GLASS_DR;   /* (the pad as loud as the saws: three a
                                                * note, apart; the pad and glass blended at an even power) */
    const int noise = m < 1.0f || grit > 0.0f, saws = g < 1.0f, side = u > 0.0f && saws, glass = g > 0.0f;
    const float atk = att_s(e->atk, ENV[T_ATMOS].atk), rdec = 1.0f / tau_s(e->dec, ENV[T_ATMOS].dlo, ENV[T_ATMOS].dhi),
                pmul = v->pmul, rbl = 1.0f / tau_s(e->mtime, ENV[T_ATMOS].mlo, ENV[T_ATMOS].mhi);
    const uint32_t gon = e->gon;
    float bloom = TGT[T_ATMOS].amt[0] * own_mod(v, e);   /* BLOOM: dark at the start, opening */
    float inc = note_hz(root) * pmul * DT, inc2 = note_hz(root + iv) * pmul * DT, r1 = 1.0f / inc, r2 = 1.0f / inc2;
    uint32_t s, i, k, z = v->nz;
    svfc_t cd;
    STRIP_DECL(v, e, ac, 0, n);
    for (k = 0; k < 8; k++)
        q[k] = v->ph8[k];              /* (the pad's four saws more; glass's two sines and their modulators) */
    svf_set(&cd, dark, 0.8f);
    for (s = 0; s < n / CR; s++) {
        float lfo, a1, da, a, te, gi, iu1, id1, iu2, id2, ru1, rd1, ru2, rd2, ci, ci2, cr1, cr2, dn = drone;
        gm_t g;
        svfc_t c1, c2;
        STRIP_SEG(s);
        if (tg[s]) {
            vg = vel_level(e, tv[s]);
            vel_hit(v, e, tv[s]);
            bloom = TGT[T_ATMOS].amt[0] * own_mod(v, e);
            if (t >= 0.0f && amp > 0.0005f)
                t = amp < vg ? amp / vg * atk : atk;   /* (on the attack where it is at that level) */
            else
                t = 0.0f, tb = 0.0f;
            root = (float)(tg[s] - 1);
            inc = note_hz(root) * pmul * DT;
            inc2 = note_hz(root + iv) * pmul * DT;
            r1 = 1.0f / inc;
            r2 = 1.0f / inc2;
        }
        if (t < 0.0f)
            continue;
        te = t + CR * DT;
        a1 = (te < atk ? te / atk : fm_expf(-(te - atk) * rdec)) * vg;
        lt += CR * DT * motion;
        if (lt > 1.0f)
            lt -= 1.0f;
        lfo = tsin01(lt);
        ci = inc, ci2 = inc2, cr1 = r1, cr2 = r2;   /* (the note's steps, after a hit's) */
        {
            float cb = bloom > 0.0f ? color * fm_exp2f(-bloom * fm_expf(-tb * rbl)) : color;
            if (gon) {                 /* (ENV 2 elsewhere, ENV 3: from the sound's start, as BLOOM) */
                gm_seg(T_ATMOS, v, e, tb, tb + CR * DT, &g);
                if (gon & TGB(TG_TONE))
                    cb *= g.tf0;
                if (gon & TGB(TG_DRONE))
                    dn = clampf(drone + g.ad0, 0.0f, 1.0f);
                if (gon & TGB(TG_PITCH))
                    ci = inc * g.pf0, ci2 = inc2 * g.pf0, cr1 = r1 / g.pf0, cr2 = r2 / g.pf0;
            }
            svf_set(&c1, cb * (1.0f + 0.5f * lfo), q0);
            svf_set(&c2, cb * 2.6f * (1.0f - 0.35f * lfo), q0);
        }
        iu1 = ci * PAD_UP, id1 = ci * PAD_DN, iu2 = ci2 * PAD_UP, id2 = ci2 * PAD_DN;
        ru1 = cr1 * (1.0f / PAD_UP), rd1 = cr1 * (1.0f / PAD_DN), ru2 = cr2 * (1.0f / PAD_UP), rd2 = cr2 * (1.0f / PAD_DN);
        gi = 1.3f * 0.159155f * (1.0f + 0.4f * lfo);   /* (glass's index, radians to turns) */
        da = (a1 - amp) * (1.0f / CR);
        a = amp;
        for (i = 0; i < CR; i++) {
            float x = noise ? nz(&z) : 0.0f, sw = 0.0f, sd, xin, bb1, bb2, bd, l1, l2, dl, y;
            if (saws) {
                sw = saw(&ph0, ci, cr1) + saw(&ph1, ci2, cr2);
                if (side)
                    sw = wsaw * sw + wside * (saw(&q[0], iu1, ru1) + saw(&q[1], id1, rd1) + saw(&q[2], iu2, ru2) +
                                              saw(&q[3], id2, rd2));
            }
            sd = sw;
            if (glass) {
                float gl = tsin(q[4] + gi * tsin01(q[6])) + tsin(q[5] + gi * tsin01(q[7]));
                sw += wgb * gl;
                sd += wgd * gl;
                q[4] += 2.0f * ci, q[5] += 2.0f * ci2, q[6] += 14.0f * ci, q[7] += 14.0f * ci2;
                for (k = 4; k < 8; k++)
                    if (q[k] >= 1.0f)
                        q[k] -= (float)(int32_t)q[k];
            }
            xin = (1.0f - m) * x + sg * sw;
            SVF_RUN(c1, a1s, a2s, xin, bb1, l1);
            SVF_RUN(c2, b1s, b2s, xin, bb2, l2);
            SVF_RUN(cd, d1s, d2s, sd, bd, dl);
            y = (1.0f - 0.6f * dn) * 0.5f * (bb1 + bb2) + dn * 0.4f * dl + hiss * (x - l2);
            if (grit > 0.0f && (z >> 24) < (uint32_t)(grit * 6.0f))
                y += 0.3f * grit * x;
            STRIP_OUT(y * a, s * CR + i);
            a += da;
        }
        amp = a1;
        t = te;
        if (tb < 100.0f)
            tb += CR * DT;
        if (te > atk && a1 < 0.0005f)
            t = -1.0f, amp = 0.0f;
    }
    STRIP_END(v, e);
    for (k = 0; k < 8; k++)
        v->ph8[k] = q[k];
    v->ph[0] = ph0, v->ph[1] = ph1, v->ph[2] = lt, v->ph[3] = tb, v->amp = amp, v->t = t, v->vel = vg, v->note = root, v->nz = z;
    v->f.s1 = flushf(a1s), v->f.s2 = flushf(a2s), v->f2.s1 = flushf(b1s), v->f2.s2 = flushf(b2s),
    v->f3.s1 = flushf(d1s), v->f3.s2 = flushf(d2s);
}
