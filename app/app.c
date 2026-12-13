/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha
 * Started from fm1-base's template app (charlesvestal/fm1-base, template/app.c, MPL-2.0, by Charles Vestal) by way of
 * RhinoTiger's; a few of its idioms remain (app_say(), the keys' edges, the rule over the knobs). */
/* Walzwerk on fm1-base: the app's unity build (compiled into fm1-base's, after the platform: gfx.c and announce.c
 * are in scope), the glue to the engine (dsp/wz.c, its own -O2 unit; dsp/gen.c the songs) and the screen.
 *
 * Every button does what its print says; pressed again (or OCT- / OCT+) it turns to its next page, and is lit while
 * one of its pages shows. SELECT chooses within a page, ALGORITHM the track (on every page; the black keys too, but
 * on FX and MIX, where they mute).
 *   HOME     1 HOME   the eleven tracks, each where it plays. K1 Energy (fewer parts left, more right: the hands'
 *                     energy moved; in MANUAL the later parts out under 50), K2 Space (the echo's and the reverb's
 *                     return), K3 Drive, K4 Mode (MANUAL, FLOW, AUTO). White keys 1..4: FILL, BREAK, DROP, NEXT (the
 *                     next song)
 *            2 AUTO   AUTO PLAY's set: K1 Length (30, 45, 60, 90, 120 min, endless; turned in a set, from the next
 *                     bar), K2 Seed (0: a new one each time), K3 Moves (how often the hands play the effects, in FLOW
 *                     too), K4 Mode. The set's song and style, its time (m:ss / its length; endless h:mm:ss), its arc
 *                     hot where it has gone, and its songs so far (endless: the hour now in)
 *            3 AUTO ARC  AUTO PLAY's arc in sixteen columns (each a sixteenth of the set; endless, of an hour),
 *                     as on AUTO (the song, the time, the songs so far): a white key a column; K1 Shape (ARC,
 *                     RISE, EARLY, TWO, WAVE, FLAT: the sixteen anew), K2 Height (its neighbours along, less each step
 *                     out), K4 Mode. The next songs' styles and tempos follow it, and a little, each phrase's energy.
 *                     Kept by SAVE on GLO
 *   SEQ      1 TRIG   white keys: the selected track's sixteen steps on and off (SELECT the next sixteen);
 *                     K1 Length, K2 Rotate, K3 Late, K4 Swing. Above, every track small; below, the track whole,
 *                     its sixteens in rows
 *            2 STEP   a step (SELECT, or a white key): K1 Velocity, K2 Chance, K3 Ratchet, K4 Note
 *            3 LOCK 1..4  a lane each, always four: K3 Dest (what it locks; taken a moment after the last notch),
 *                     K1 Value (a white key stamps it on its step, or takes the step's lock off; the chosen step's
 *                     lock turned with it), K2 Shape (thirteen: UP DOWN ARCH SWELL SAW SAW DN STAIRS WAVE ZIGZAG BEAT
 *                     OFFBEAT RANDOM DRIFT, poured over the track's steps around Value, K4 Depth wide; - gives the lane
 *                     back)
 *   EDIT     1, 2     the selected track's sound: eight values, four a page
 *   ENV               Attack, Decay, and the envelope that moves its pitch or its filter (how far, how long)
 *   LFO      1, 2     Rate (a sixteenth to sixteen bars), Shape, Dest (where it goes), Depth; two on one goal add
 *   SEL      MIX      the eleven side by side (under the selected one's name and window): the selected one's Level,
 *                     Pan, Delay, Reverb; black keys: the tracks muted and back
 *   FX       1 DELAY  K1..K4 Time, Feedback, Tone, Width (above them what comes back from it now). White keys: sixteen
 *                     effects while held
 *                     (REPEAT 1/4 1/8 1/16 3/16, FILTER LP HP FLANGER LOW CUT, SPACE THROW WASH DUB FREEZE, TENSION
 *                     RISER ROLL GATE CRUSH); with the FX button held, a key keeps its effect on (again: off; the
 *                     key alone: held now). The kept ones stay on other pages (an FX mark in the header) until STOP.
 *                     Black keys: the tracks muted and back. FX pressed here turns to MASTER on its release (not
 *                     when a key was kept meanwhile)
 *            2 REVERB K1..K4 Size, Pre-delay, Tone, Rumble; the keys as on DELAY
 *            3 MASTER the whole mix: K1 Filter (left low-pass, right high-pass), K2 Tone (dark .. bright), K3 Glue (a
 *                     compressor, up to breathing with the kick), K4 Width (mono .. wide, the lows kept); the keys as
 *                     FX's
 *   ARP      1 ARP    the track's pattern, as suits it. LOW, LOOP, STAB, ATMOS the notes: K1 Root, K2 Scale, K3 New
 *                     (right: the selected track's notes made anew; left: the ones before again), K4 Range. The
 *                     drums the rhythm: K1 New (a part made anew in the song's style, or one near it), K2 Density
 *                     (hits out or in where the groove leans least or most), K3 Accent, K4 Vary (the last bar
 *                     answering the first): each from the part the track had when one was first turned, so turned
 *                     back it is as it was
 *            2 ARP 2  LOW, LOOP, STAB, ATMOS only: their rhythm, as the drums' on ARP. On both pages SELECT moves
 *                     SEQ's window (a rhythm's bars: its row on a lighter ground)
 *   GLO               K1 Tempo (in tenths), K2 BPM, K3 Lights, K4 Swing; the render's load. SAVE here keeps the
 *                     settings
 * PRESETS: its list (USER-1..USER-8 the saved ones, then each style's); a key takes the song, from the next phrase, a
 * part at a time. SAVE: the USER slots listed, one chosen with PRESETS (at first the song's own, or the first empty
 * one); SAVE again saves the song as it plays there, held clears the slot. Either list: anything else, or 5 s of
 * nothing, closes it, nothing done. GLO's SAVE held: the settings as new.
 * REC tapped: from the next bar, one turn of the
 * selected track, the knobs turned are written as locks at each step (the keys on TRIG as steps; SELECT back to ALL);
 * held, the track's locks gone (a sound page, a step chosen: that step's locks of the page's values). PLAY: play or
 * stop.
 * On EDIT, ENV, LFO and MIX SELECT chooses a step for the knobs to lock (left of step 1, ALL: the track's own values;
 * from ALL, the window's first step), and show the window beside the track's name, its windows left of it. On those
 * pages and on ARP and ARP 2 the white keys work as on TRIG, SEQ's window's steps on and off. */
#include <stddef.h>
#include "fastmath.h"
#include "wz.h"

/* ------------------------------------------------------------------ audio --- */
static float eng_l[APP_BLOCK], eng_r[APP_BLOCK], gain_now;
static int cpu2_ok;
static volatile uint32_t st_last, st_peak, st_sum, st_n, st_over;
#ifdef PLAT_HOST
static uint32_t host_nonfinite;
static uint64_t host_ticks[WZ_NTRACK + 2];   /* each track's time, the bus's, all along (host command cpu) */
#endif

void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    uint32_t i, t0 = plat_ticks24(), pct, budget;
    float gain = (float)master_q12 / 4096.0f * 8388000.0f;
    wz_render(eng_l, eng_r, n);
#ifdef PLAT_HOST
    for (i = 0; i < n; i++)            /* (the host counts samples not finite: expect nonfinite 0) */
        if (!(eng_l[i] - eng_l[i] == 0.0f) || !(eng_r[i] - eng_r[i] == 0.0f))
            host_nonfinite++;
#endif
    budget = n * 1000000u / 44100u * PLAT_TICKS_PER_US;
    pct = (plat_ticks24() - t0) * 1000u / budget;
    st_last = pct;
    if (pct > st_peak)
        st_peak = pct;
    st_sum += pct;
    st_n++;
    for (i = 0; i < n; i++) {
        gain_now += (gain - gain_now) * 0.004f;
        lr[2 * i] = (int32_t)(eng_l[i] * gain_now);
        lr[2 * i + 1] = (int32_t)(eng_r[i] * gain_now);
    }
}
void app_panic(void) { wz.playing = 0, wz.stop_beat = wz.stop_phrase = 0; }
void app_overload(void) { st_over++; }

/* --------------------------------------------------------------- settings --- */
#define SET_MAGIC 0x33535A57u            /* "WZS3": LENGTH's six places (a later build adds after the fields: a shorter
                                          * one read, the rest as new) */
#define SET_MAGIC_V2 0x32535A57u         /* "WZS2": MASTER's four after the first form's; LENGTH 30, 60, 90, endless */
#define SET_MAGIC_V1 0x31535A57u         /* "WZS1": macro[0] HOME's FILTER (MASTER's now) */
#define SET_LEN_V1 24
typedef struct {
    uint32_t magic;
    uint8_t lights, mode, auto_len, auto_fx;
    uint16_t auto_seed;
    uint8_t macro[4], fxk[4];            /* (macro[0], ENERGY, not kept: 50 here once saved) */
    uint8_t preset, rsv[3];
    uint8_t mst[4];                      /* (WZS2) */
    uint8_t arc[16], arc_shape, rsv3, rsv2[2];   /* AUTO PLAY's arc (AUTO ARC); rsv3 was its SMOOTH */
    uint8_t arc_drawn[16], arc_has, rsv4[3];     /* the arc as last drawn (arc_has: there is one) */
    uint8_t fxk2[4];                     /* the FX pages' knobs since: DELAY's TONE and WIDTH, REVERB's PRE-DELAY and
                                          * TONE (wz.fxk[4..7]) */
} settings_t;
static settings_t set;
/* AUTO ARC: SHAPE's place (a shape, or ARC_DRAWN, left of them all: the arc as last drawn, kept in arc_drawn once
 * HEIGHT has turned a column, so that SHAPE turned away and back brings it back; saved as WZ_NARC); the heights as
 * turned (wz.arc rounded) */
enum { ARC_DRAWN = -1 };
static int arc_shape, arc_has;
static uint8_t arc_drawn[16];
static float arc_f[16];
static void arc_take(void)
{
    int i;
    for (i = 0; i < 16; i++)
        arc_f[i] = (float)wz.arc[i];
}

static void settings_defaults(void)
{
    int i;
    uint8_t *p = (uint8_t *)&set;
    for (i = 0; i < (int)sizeof set; i++)
        p[i] = 0;
    set.magic = SET_MAGIC;
    set.lights = 1;
    set.mode = MODE_FLOW;
    set.auto_len = LEN_60;
    set.auto_fx = 50;
    set.preset = 8;
    set.mst[0] = set.mst[1] = set.mst[3] = 50;
    set.fxk2[0] = 50, set.fxk2[1] = 100, set.fxk2[2] = 0, set.fxk2[3] = 50;   /* (as the engine starts: wz.c) */
    wz_arc_shape(set.arc, ARC_ARC);
}
/* the settings as saved (any form: the first's HOME FILTER to MASTER's; the first two's LENGTH to its place now; what
 * a shorter one lacks as new) */
static void settings_load(void)
{
    int n;
    settings_defaults();
    n = plat_store_load(OBJ_SETTINGS, &set, sizeof set);
    if (n < SET_LEN_V1 || (set.magic != SET_MAGIC && set.magic != SET_MAGIC_V2 && set.magic != SET_MAGIC_V1)) {
        settings_defaults();
        return;
    }
    if (set.magic == SET_MAGIC_V1) {
        const int had = set.macro[0] || set.macro[1];   /* (the macros saved: settings_apply's test) */
        set.mst[0] = had ? set.macro[0] : 50;
        set.macro[0] = had ? 50 : 0;
    }
    if (set.magic != SET_MAGIC) {      /* (30, 60, 90, endless: 45 and 120 between them now) */
        static const uint8_t WAS[4] = {LEN_30, LEN_60, LEN_90, LEN_ENDLESS};
        set.auto_len = WAS[set.auto_len & 3u];
        set.magic = SET_MAGIC;
    }
}
static void settings_apply(void)
{
    int i;
    wz.mode = set.mode < WZ_NMODE ? set.mode : MODE_FLOW;
    wz.auto_len = set.auto_len < WZ_NLEN ? set.auto_len : LEN_60;
    wz.auto_fx = set.auto_fx > 100 ? 100 : set.auto_fx;
    wz.auto_seed = set.auto_seed;
    if (set.macro[0] || set.macro[1])
        for (i = 0; i < 4; i++)
            wz.macro[i] = set.macro[i], wz.fxk[i] = set.fxk[i], wz.fxk[4 + i] = set.fxk2[i] > 100 ? 100 : set.fxk2[i];
    wz.macro[0] = 50;                  /* (ENERGY: each power-on as the hands play) */
    for (i = 0; i < 4; i++)
        wz.mst[i] = set.mst[i] > 100 ? 100 : set.mst[i];
    for (i = 0; i < 16; i++) {
        wz.arc[i] = set.arc[i] > 100 ? 100 : set.arc[i];
        arc_drawn[i] = set.arc_drawn[i] > 100 ? 100 : set.arc_drawn[i];
    }
    arc_has = set.arc_has == 1;
    arc_shape = set.arc_shape < WZ_NARC ? set.arc_shape : set.arc_shape == WZ_NARC && arc_has ? ARC_DRAWN : 0;
    {                                  /* (saved before DRAWN was a place: an arc unlike its shape, drawn) */
        uint8_t a[16];
        int same = 1;
        if (arc_shape != ARC_DRAWN) {
            wz_arc_shape(a, arc_shape);
            for (i = 0; i < 16; i++)
                same &= a[i] == wz.arc[i];
        }
        if (!same) {
            for (i = 0; i < 16; i++)
                arc_drawn[i] = wz.arc[i];
            arc_has = 1, arc_shape = ARC_DRAWN;
        }
    }
    arc_take();
}
static void settings_take(void)
{
    int i;
    set.mode = (uint8_t)wz.mode;
    set.auto_len = wz.auto_len;
    set.auto_fx = wz.auto_fx;
    set.auto_seed = wz.auto_seed;
    for (i = 0; i < 4; i++)
        set.macro[i] = wz.macro[i], set.fxk[i] = wz.fxk[i], set.fxk2[i] = wz.fxk[4 + i], set.mst[i] = wz.mst[i];
    set.macro[0] = 50;
    for (i = 0; i < 16; i++)
        set.arc[i] = wz.arc[i], set.arc_drawn[i] = arc_drawn[i];
    set.arc_shape = (uint8_t)(arc_shape == ARC_DRAWN ? WZ_NARC : arc_shape);
    set.arc_has = (uint8_t)arc_has;
}

static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static float clamp100f(float v) { return v < 0.0f ? 0.0f : v > 100.0f ? 100.0f : v; }

/* ------------------------------------------------------------------ songs --- */
#define NUSER 8
#define NGEN 16                          /* each style's songs in PRESETS */
#define NPRESET (NUSER + WZ_NSTYLE * NGEN)
#define HALF ((uint32_t)sizeof(wz_song_t) / 2u)
static uint8_t user_has[NUSER];          /* a saved song in the slot */
static char user_name[NUSER][12];
static uint8_t user_style[NUSER];
static PLAT_POOL wz_song_t song_io;      /* a saved song read or written whole */
static PLAT_POOL wz_song_t song_back;    /* the song the last one taken replaced (PRESETS' BACK) */
static uint8_t back_has;
static uint8_t song_gen[2];             /* each slot's loads, counted (ARP's turns hold only within one) */
#define P_BACK (-1)                      /* PRESETS' BACK, left of USER-1 */
static uint16_t songs_born;              /* the songs NEXT and AUTO made since power-on */

static void text_cat(char *d, const char *s);
static void int_cat(char *d, int32_t v);
/* a song's name (at most 11 letters): its style's letters, then its place in PRESETS (HYP-09, the ninth HYPNOTIC
 * there), or N and its count among the songs NEXT and AUTO made since power-on (HYP-N3, the third); one saved is USER-1..USER-8 */
static const char *const STYLE_ABBR[WZ_NSTYLE] = {"HYP", "DEEP", "GRV", "IND", "ACID", "MIN"};
static void song_title(char *out, int style, int n, int born)
{
    out[0] = 0;
    text_cat(out, STYLE_ABBR[style >= 0 && style < WZ_NSTYLE ? style : 0]);
    text_cat(out, born ? "-N" : n < 10 ? "-0" : "-");
    int_cat(out, n);
}

/* PRESETS' order, the quiet first: the styles MINIMAL, DEEP, HYPNOTIC, ACID, HARD GROOVE, INDUSTRIAL, and in each its
 * sixteen songs from the quietest to the busiest. A style's song k (0..15) is the same whatever its place (its seed, its
 * root, its tempo below); its name is its place (MIN-01 the first). PRESET_K: the k at each place, a style each (by
 * ST_*), from tools/calm_order.py (each song's hits a sixteen steps, ATMOS aside, louder ones counting more, and its
 * tracks' DRIVE: the fewest first, ties by k); after a change to the songs, run it again (--check tells) */
static const uint8_t PRESET_STYLE[WZ_NSTYLE] = {ST_MINIMAL, ST_DEEP, ST_HYPNOTIC, ST_ACID, ST_GROOVE, ST_INDUSTRIAL};
static const uint8_t PRESET_K[WZ_NSTYLE][NGEN] = {
    {14, 15, 2, 6, 5, 13, 12, 8, 10, 9, 1, 4, 7, 11, 0, 3},   /* HYPNOTIC */
    {3, 7, 2, 8, 12, 13, 9, 6, 15, 4, 11, 0, 10, 14, 1, 5},   /* DEEP */
    {10, 2, 0, 3, 8, 5, 6, 1, 9, 15, 14, 7, 13, 4, 11, 12},   /* HARD GROOVE */
    {0, 13, 12, 1, 9, 11, 3, 4, 14, 8, 7, 15, 6, 5, 2, 10},   /* INDUSTRIAL */
    {5, 13, 14, 4, 0, 1, 7, 11, 15, 8, 6, 12, 10, 2, 3, 9},   /* ACID */
    {6, 14, 7, 15, 8, 0, 2, 10, 12, 9, 3, 5, 4, 1, 11, 13},   /* MINIMAL */
};
/* preset p (NUSER..): its style, its song k in the style, its place (1..16) */
static void preset_at(int p, int *st, int *k, int *n)
{
    int j = (p - NUSER) % NGEN;
    *st = PRESET_STYLE[(p - NUSER) / NGEN % WZ_NSTYLE];
    *k = PRESET_K[*st][j];
    *n = j + 1;
}
/* a style's song k, as PRESETS has it */
static void gen_style_k(wz_song_t *s, int st, int k)
{
    static const uint8_t ROOTS[8] = {9, 2, 7, 4, 0, 5, 10, 1};
    static const uint16_t BPM10[WZ_NSTYLE] = {1300, 1260, 1340, 1380, 1350, 1250};
    wz_gen(s, st, ROOTS[k & 7], BPM10[st] + (k % 3) * 10 - 10, (uint32_t)(st * 1000 + k * 37 + 11));
}
static void gen_preset(wz_song_t *s, int p)
{
    int st, k, n;
    preset_at(p, &st, &k, &n);
    gen_style_k(s, st, k);
    song_title(s->name, st, n, 0);
}
/* the older forms: forms 0..2 (WZ_SONG_MAGIC_V2) 20 values a track, forms 3..4 (WZ_SONG_MAGIC_V3) 27; each song in two
 * halves of OLD_SONG / 2 */
#define OLD_TRACK(np) ((uint32_t)sizeof(wz_track_t) - (uint32_t)(WZ_NPAR - (np)))
#define OLD_SONG(np) ((uint32_t)offsetof(wz_song_t, tr) + WZ_NTRACK * OLD_TRACK(np))
#define V2_SONG OLD_SONG(WZ_NPAR_V2)
/* an older song read into s (OLD_SONG(np) bytes from its start): each track widened from np to WZ_NPAR values, the new
 * ones as a new song has them (the sound as it was), from the last track back (each lands at or past where it was) */
static void old_widen(wz_song_t *s, int np)
{
    uint8_t *b = (uint8_t *)s->tr;
    const uint32_t ot = OLD_TRACK(np);
    int t, i;
    for (t = WZ_NTRACK - 1; t >= 0; t--) {
        uint8_t *src = b + (uint32_t)t * ot, *dst = b + (uint32_t)t * (uint32_t)sizeof(wz_track_t);
        for (i = (int)(ot - (uint32_t)np); i-- > 0;)   /* (back to front: dst is at or past src) */
            dst[WZ_NPAR + i] = src[np + i];
        for (i = np; i-- > 0;)
            dst[i] = src[i];
        for (i = np; i < WZ_NPAR; i++)
            dst[i] = (uint8_t)wz_par_default(t, i);
    }
}
static int bin(int v, int n);
static int place_step(int v, int n, int e);
/* an LFO goal saved in the eight places of song form 5 and before, in its place of the eleven */
static uint8_t goal_of8(uint8_t v) { return (uint8_t)place_step(0, WZ_NLDEST, bin(v, 8)); }
/* a USER slot's name (and its song's): USER-1 .. USER-8 */
static void user_title(int u, char *out)
{
    out[0] = 0;
    text_cat(out, "USER-");
    int_cat(out, u + 1);
}
static int user_load(int u, wz_song_t *s)
{
    uint8_t *p = (uint8_t *)s;
    uint32_t rest = (uint32_t)sizeof(wz_song_t) - HALF;
    if (plat_store_head((uint32_t)(OBJ_SONG0 + 2 * u), s, 32) != 32)
        return -1;
    if (s->magic == WZ_SONG_MAGIC_V2 || s->magic == WZ_SONG_MAGIC_V3) {   /* (an older form: its halves as long
                                                                           * as they were, then widened) */
        const int v2 = s->magic == WZ_SONG_MAGIC_V2, np = v2 ? WZ_NPAR_V2 : WZ_NPAR_V3;
        const uint32_t len = OLD_SONG(np);
        if (plat_store_load((uint32_t)(OBJ_SONG0 + 2 * u), p, len / 2u) != (int)(len / 2u))
            return -1;
        if (plat_store_load((uint32_t)(OBJ_SONG0 + 2 * u + 1), p + len / 2u, len - len / 2u) != (int)(len - len / 2u))
            return -1;
        old_widen(s, np);
        s->magic = WZ_SONG_MAGIC;
        if (s->ver > (v2 ? 2 : 4))
            s->ver = (uint8_t)(v2 ? 2 : 4);
    } else {
        if (plat_store_load((uint32_t)(OBJ_SONG0 + 2 * u), p, HALF) != (int)HALF)
            return -1;
        if (plat_store_load((uint32_t)(OBJ_SONG0 + 2 * u + 1), p + HALF, rest) != (int)rest)
            return -1;
    }
    if (s->magic != WZ_SONG_MAGIC)
        return -1;
    user_title(u, s->name);            /* (named for its slot, whatever it was saved as: U3 before USER-3) */
    if (s->ver < 1) {                  /* (saved before ATMOS's AIR became SOURCE: its noise, as it was; a lane on AIR
                                        * let go) */
        wz_track_t *a = &s->tr[T_ATMOS];
        int k, i;
        a->par[P_E5] = 0;
        for (k = 0; k < WZ_NLOCK; k++)
            if (a->lock_par[k] == P_E5) {
                a->lock_par[k] = WZ_NOLOCK;
                for (i = 0; i < WZ_STEPS; i++)
                    a->lock[k][i] = WZ_NOLOCK;
            }
    }
    if (s->ver < 2) {                  /* (saved before SOURCE went on past the saws to the pad and glass: its noise ..
                                        * saws as they were, now 0..50; a lane on it the same) */
        wz_track_t *a = &s->tr[T_ATMOS];
        int k, i;
        a->par[P_E5] = (uint8_t)((clampi(a->par[P_E5], 0, 100) + 1) / 2);
        for (k = 0; k < WZ_NLOCK; k++)
            if (a->lock_par[k] == P_E5)
                for (i = 0; i < WZ_STEPS; i++)
                    if (a->lock[k][i] != WZ_NOLOCK)
                        a->lock[k][i] = (uint8_t)((clampi(a->lock[k][i], 0, 100) + 1) / 2);
    }
    if (s->ver < 4) {                  /* (saved with the ENVs' VELs: their places now ENV 2's and 3's ATTACK, at
                                        * none; a lane on one let go) */
        static const uint8_t GONE[3] = {P_FREE, P_MATK, P_MATK2};
        int t, k, i, g;
        for (t = 0; t < WZ_NTRACK; t++) {
            wz_track_t *a = &s->tr[t];
            for (g = 0; g < 3; g++) {
                a->par[GONE[g]] = (uint8_t)wz_par_default(t, GONE[g]);
                for (k = 0; k < WZ_NLOCK; k++)
                    if (a->lock_par[k] == GONE[g]) {
                        a->lock_par[k] = WZ_NOLOCK;
                        for (i = 0; i < WZ_STEPS; i++)
                            a->lock[k][i] = WZ_NOLOCK;
                    }
            }
        }
    }
    if (s->ver < 6) {                  /* (saved with the LFOs' eight goals: each in its place of the eleven, a lane's
                                        * steps too) */
        int t, k, i, g;
        for (t = 0; t < WZ_NTRACK; t++) {
            wz_track_t *a = &s->tr[t];
            for (g = 0; g < 2; g++) {
                const int p = g ? P_LDEST2 : P_LDEST;
                a->par[p] = goal_of8(a->par[p]);
                for (k = 0; k < WZ_NLOCK; k++)
                    if (a->lock_par[k] == p)
                        for (i = 0; i < WZ_STEPS; i++)
                            if (a->lock[k][i] != WZ_NOLOCK)
                                a->lock[k][i] = goal_of8(a->lock[k][i]);
            }
        }
    }
    s->ver = WZ_SONG_VER;
    {                                  /* (whatever the flash held: every value in its range) */
        int t, i, k;
        s->style %= WZ_NSTYLE;
        s->scale %= WZ_NSCALE;
        s->root %= 12u;
        if (s->swing > 100)
            s->swing = 100;
        if (s->bpm10 < 600 || s->bpm10 > 2000)
            s->bpm10 = 1300;
        s->name[11] = 0;
        for (t = 0; t < WZ_NTRACK; t++) {
            wz_track_t *tr = &s->tr[t];
            tr->len = (uint8_t)clampi(tr->len, 1, WZ_STEPS);
            if (tr->late > 50)
                tr->late = 50;
            for (i = 0; i < WZ_NPAR; i++)
                if (tr->par[i] > 100)
                    tr->par[i] = 100;
            for (i = 0; i < WZ_STEPS; i++) {
                if (tr->step[i].chance > 100)
                    tr->step[i].chance = 100;
                tr->step[i].ratchet = (uint8_t)clampi(tr->step[i].ratchet, 1, 4);
                tr->step[i].note = (int8_t)clampi(tr->step[i].note, -36, 36);
            }
            for (k = 0; k < WZ_NLOCK; k++) {
                if (tr->lock_par[k] >= WZ_NPAR)
                    tr->lock_par[k] = WZ_NOLOCK;
                for (i = 0; i < WZ_STEPS; i++)
                    if (tr->lock[k][i] > 100)
                        tr->lock[k][i] = WZ_NOLOCK;
            }
        }
    }
    return 0;
}
/* a backup streaming over USB (device/backup.c, app_backup_hold): nothing saved meanwhile, SAVE says so. 1 busy */
static uint8_t backup_on;
static int backup_busy(void)
{
    if (backup_on)
        app_say("USB BACKUP", "SAVE AGAIN SOON");
    return backup_on;
}
_Static_assert(sizeof(wz_song_t) - sizeof(wz_song_t) / 2u <= 3840u, "a song's half fits a backup's object");
static int user_save(int u, const wz_song_t *s)
{
    const uint8_t *p = (const uint8_t *)s;
    if (plat_store_save((uint32_t)(OBJ_SONG0 + 2 * u), p, HALF) != 0)
        return -1;
    return plat_store_save((uint32_t)(OBJ_SONG0 + 2 * u + 1), p + HALF, (uint32_t)sizeof(wz_song_t) - HALF);
}
/* PRESETS' list: each song's key and tempo, and its place on the list's map (score_of), found once (a preset made, a
 * saved song read, into song_io) and kept; ok 1 found, 2 nothing to find (a USER slot empty or unreadable) */
static struct {
    uint8_t ok, root, scale, share, drive, swing, space, low10;
    uint16_t bpm10, busy10, parts;
} rinfo[NPRESET];
static void user_scan(void)
{
    int u, i;
    for (u = 0; u < NUSER; u++) {
        wz_song_t *s = &song_io;
        user_has[u] = 0;
        rinfo[u].ok = 0;
        if (plat_store_head((uint32_t)(OBJ_SONG0 + 2 * u), s, 32) == 32 &&
            (s->magic == WZ_SONG_MAGIC || s->magic == WZ_SONG_MAGIC_V3 || s->magic == WZ_SONG_MAGIC_V2)) {
            user_has[u] = 1;
            user_style[u] = (uint8_t)(s->style < WZ_NSTYLE ? s->style : 0);
            for (i = 0; i < 11; i++)
                user_name[u][i] = s->name[i];
            user_name[u][11] = 0;
        }
    }
}

/* --------------------------------------------------------------------- UI --- */
/* (ENV 2 and 3 last: the pages before keep their numbers; a button's pages follow each other in this order) */
enum { PG_HOME, PG_AUTO, PG_TRIG, PG_STEP, PG_LOCK, PG_EDIT1, PG_EDIT2, PG_ENV, PG_LFO, PG_MIX, PG_FX, PG_ARP, PG_GLO,
       PG_ENV2, PG_ENV3, PG_LOCK2, PG_LFO2, PG_MASTER, PG_ARC, PG_ARP2, PG_REVERB, PG_LOCK3, PG_LOCK4, NPAGE };
static const char *const PAGE_NAME[NPAGE] = {"HOME", "AUTO", "TRIG", "STEP", "LOCK 1", "EDIT 1", "EDIT 2", "ENV 1",
                                             "LFO 1", "MIX", "DELAY", "ARP", "GLOBAL", "ENV 2", "ENV 3", "LOCK 2",
                                             "LFO 2", "MASTER", "AUTO ARC", "ARP 2", "REVERB", "LOCK 3", "LOCK 4"};
static const uint8_t PAGE_BTN[NPAGE] = {B_HOME, B_HOME, B_SEQ, B_SEQ, B_SEQ, B_EDIT, B_EDIT, B_ENV, B_LFO, B_SEL, B_FX,
                                        B_ARP, B_GLO, B_ENV, B_ENV, B_SEQ, B_LFO, B_FX, B_HOME, B_ARP, B_FX, B_SEQ, B_SEQ};
/* a LOCK page's lane (0..3; -1: not one) */
static int lock_lane(int p)
{
    return p == PG_LOCK ? 0 : p == PG_LOCK2 ? 1 : p == PG_LOCK3 ? 2 : p == PG_LOCK4 ? 3 : -1;
}
static const uint8_t LOCK_PG[WZ_NLOCK] = {PG_LOCK, PG_LOCK2, PG_LOCK3, PG_LOCK4};
/* where page p comes among its button's: the numbers' order, but REVERB (numbered last) after DELAY */
static int page_ord(int p) { return p == PG_REVERB ? 2 * PG_FX + 1 : 2 * p; }

static struct {
    int page, track, step, lane;         /* the page, the selected track, STEP's step, LOCK's lane */
    int step_keyed;                      /* STEP: the track + 1 whose step a key chose on this page (0: none) */
    int win[WZ_NTRACK];                  /* TRIG's sixteen-step window, a track each (0..3) */
    char msg[2][24];
    uint32_t msg_until;
    uint32_t btn, keys;
    uint32_t btn_at[NB];                 /* when each button went down */
    uint32_t turned_at[4];               /* when each knob last turned */
    uint32_t hit_seen[WZ_NTRACK], hit_at[WZ_NTRACK];
    int preset, preset_shown, preset_from;   /* PRESETS' song: its row, a key pressed for it and not yet taken (a
                                              * move under way); the song before that (HOME: back to it) */
    int list_open, list_from, list_had;  /* PRESETS' list on the page; the row and preset_shown before it opened */
    uint32_t list_at;                    /* (PRESETS' list last turned: left alone LIST_IDLE_MS, it closes) */
    int save_open, save_slot, save_fresh;   /* SAVE's list on the page, the USER slot chosen; the SAVE press that
                                             * opened it still down (its release: nothing) */
    uint32_t save_at;                    /* (SAVE's list opened or turned) */
    int arp_range;
    int arp_fell;                        /* ARP 2 left for a drum's ARP (a track chosen): ARP 2 on the next pitched */
    uint32_t unkept;                     /* FX: kept effects pressed alone, held until let go */
    uint32_t load_avg, load_peak, load_max, shown_at, part[WZ_NTRACK + 2];   /* (MAX: PEAK's highest since PLAY) */
    int play_wait;                       /* PLAY pressed while it plays: tapped (on its release) or held (STOP at the
                                          * phrase's end) */
    int rec_wait;                        /* REC pressed: tapped (on its release) unless held (the locks gone at once: the
                                          * chosen step's, or the track's) */
    int save_wait;                       /* SAVE pressed on GLO or on its list (not the press that opened it): tapped
                                          * (on its release) unless held (the slot cleared, or the settings as new) */
    int fx_wait, fx_keyed;               /* FX pressed on FX or MASTER: the other page on its release, unless a white
                                          * key went down meanwhile (the effect kept: FX held, a key) */
    int arc_col;                         /* ARC: the column chosen (a white key) */
    int sound_step;                      /* the sound pages: the step SELECT chose for the knobs to lock, + 1 (0: ALL,
                                          * the track's own values); ALL again on another page or track */
    int home_pic;                        /* HOME: SPACE or DRIVE turned last (1, 2; 0 none), when: home_pic_at */
    uint32_t home_pic_at;
    uint8_t lval[WZ_NTRACK][WZ_NLOCK];   /* LOCK's VALUE, a lane a track (WZ_NOLOCK: the track's own value) */
    uint8_t ldepth[WZ_NTRACK][WZ_NLOCK]; /* LOCK's DEPTH */
} ui;

/* LOCK's SHAPE: poured over the lane, every step of the track, around VALUE as wide as DEPTH; what the lane held
 * before kept, SHAPE back to - giving it back. Live while the lane is as it was poured (a key, another lane, track or
 * page: kept as it is) */
enum { LF_NONE, LF_UP, LF_DOWN, LF_ARCH, LF_SWELL, LF_SAW, LF_SAWDN, LF_STAIRS, LF_WAVE, LF_ZIGZAG, LF_BEAT, LF_OFFBEAT,
       LF_RANDOM, LF_DRIFT, LF_N };
static const char *const FILL_NAME[LF_N] = {"-",      "UP",   "DOWN",   "ARCH", "SWELL",   "SAW",    "SAW DN",
                                            "STAIRS", "WAVE", "ZIGZAG", "BEAT", "OFFBEAT", "RANDOM", "DRIFT"};
/* LOCK's DEST turned: taken a moment after the last notch (DEST_MS; the name blinking meanwhile, the lane as it was;
 * turned back to the lane's own: nothing), or at once by the lane's other knobs and keys */
enum { DEST_MS = 800 };
static struct {
    int on, lane, to, track;             /* to: the parameter (-1: NONE) */
    wz_track_t *tr;
    uint32_t at;
} dpend;
static int dest_mine(int l);
static struct {
    int shape, lane, par;
    const wz_track_t *tr;
    uint32_t seed;
    uint8_t was[WZ_STEPS], put[WZ_STEPS];
} lfill;

/* REC: one turn of the selected track, the knobs turned written as locks */
static struct {
    int state;                           /* 0 off, 1 armed (the next bar), 2 taking */
    int track, src;                      /* the track, the song slot it plays from */
    uint32_t start, len, last_s16;
    uint8_t lane_of[WZ_NPAR];            /* a turned parameter's lane + 1 (0: not turned) */
    uint8_t val[WZ_NPAR];
} rec;

static int slen(const char *s)
{
    int n = 0;
    while (s[n])
        n++;
    return n;
}
static void text_cat(char *d, const char *s)
{
    while (*d)
        d++;
    while (*s)
        *d++ = *s++;
    *d = 0;
}
static void text_cpy(char *d, const char *s, int max)
{
    int i;
    for (i = 0; i < max - 1 && s && s[i]; i++)
        d[i] = s[i];
    d[i] = 0;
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
static void int_cat(char *d, int32_t v) { int_text(v, d + slen(d)); }

void app_say(const char *a, const char *b)
{
    text_cpy(ui.msg[0], a, 24);
    text_cpy(ui.msg[1], b, 24);
    ui.msg_until = plat_ms() + 1300u;
    if (ann_on()) {
        char t[48];
        t[0] = 0;
        text_cat(t, ui.msg[0]);
        text_cat(t, " ");
        text_cat(t, ui.msg[1]);
        ann_say(t, 0, ANN_NOW);
    }
}

static wz_track_t *trk(int t) { return &wz_song[wz_src[t] & 1u].tr[t]; }
static wz_track_t *view_tr;              /* (drawing a sound page with a step chosen: the track as the step plays) */
static wz_track_t *sel_tr(void) { return view_tr ? view_tr : trk(ui.track); }
static wz_song_t *sel_song(void) { return &wz_song[wz_src[ui.track] & 1u]; }
static wz_song_t *cur_song(void) { return &wz_song[wz_src[T_KICK] & 1u]; }
/* the songs the header names: the one playing (in a move, the one it leaves, whichever the kick plays: not the two
 * turned round in the bar between the kick's going over and the move's end), and after its > the next (in a move, the
 * one it goes to; else one waiting in the other slot; NULL none) */
static void head_songs(const wz_song_t **now, const wz_song_t **next)
{
    unsigned k = wz_st.moving ? 1u - (wz_st.move_dst & 1u) : wz_src[T_KICK] & 1u;
    *now = &wz_song[k];
    *next = wz_st.moving || wz_song_waiting() ? &wz_song[1u - k] : (const wz_song_t *)0;
}
/* the header's > and next song lit: in a move it blinks with the beat (lit one beat, out the next), so a move is told
 * from a song waiting (dim and steady) */
static int head_next_lit(void) { return !wz_st.moving || !(wz_st.s16 / 4u & 1u); }
static int pitched(int t) { return t == T_LOW || t == T_LOOP || t == T_STAB || t == T_ATMOS; }
static int noted(int t) { return pitched(t) || t == T_TOM || t == T_METAL; }

/* a song's notes into another scale: a degree to the same degree (between two seven-note scales), else to the
 * nearest note of the new one (lower on a tie); on the tracks that play the root's notes. Always from the notes as
 * they were when SCALE first moved (kept while nothing else changes them), so turning through the scales and back
 * gives the line back as it was */
static int scale_pcs(int scale, int8_t pc[7])
{
    int8_t d[7];
    int i, n = 0;
    wz_scale_notes(scale, d);
    for (i = 0; i < 7; i++)
        if (d[i] < 12)
            pc[n++] = d[i];
    return n;
}
static int scale_map(int n, const int8_t *a, int na, const int8_t *b, int nb)
{
    int oct = (n + 120) / 12 - 10, pc = n - oct * 12, best = 0, bd = 99, deg = -1, k;
    for (k = 0; k < na; k++)
        if (a[k] == pc)
            deg = k;
    if (deg >= 0 && na == 7 && nb == 7)
        best = b[deg];
    else
        for (k = 0; k <= nb; k++) {    /* (k == nb: the root an octave up) */
            int c = k < nb ? b[k] : 12, d = c > pc ? c - pc : pc - c;
            if (d < bd)
                bd = d, best = c;
        }
    return clampi(oct * 12 + best, -24, 24);
}
static const uint8_t PITCHED[4] = {T_LOW, T_LOOP, T_STAB, T_ATMOS};
static struct {
    const wz_song_t *song;
    int8_t was[4][WZ_STEPS], wrote[4][WZ_STEPS];   /* the notes before SCALE moved, the ones it last wrote */
    uint8_t scale0, scale_now, ok;
} snap;
static void rescale(wz_song_t *s, int from, int to)
{
    int8_t a[7], b[7];
    int na, nb, k, i, same = snap.ok && snap.song == s && snap.scale_now == from;
    for (k = 0; k < 4 && same; k++)
        for (i = 0; i < WZ_STEPS; i++)
            if (s->tr[PITCHED[k]].step[i].note != snap.wrote[k][i])
                same = 0;
    if (!same) {                       /* (the notes changed since, or a new song: from these) */
        for (k = 0; k < 4; k++)
            for (i = 0; i < WZ_STEPS; i++)
                snap.was[k][i] = s->tr[PITCHED[k]].step[i].note;
        snap.song = s;
        snap.scale0 = (uint8_t)from;
        snap.ok = 1;
    }
    na = scale_pcs(snap.scale0, a);
    nb = scale_pcs(to, b);
    for (k = 0; k < 4; k++)
        for (i = 0; i < WZ_STEPS; i++) {
            int n = to == snap.scale0 ? snap.was[k][i] : scale_map(snap.was[k][i], a, na, b, nb);
            s->tr[PITCHED[k]].step[i].note = (int8_t)n;
            snap.wrote[k][i] = (int8_t)n;
        }
    snap.scale_now = (uint8_t)to;
}

/* ------------------------------------------------------------- the knobs --- */
static const char *const MODE_NAME[WZ_NMODE] = {"MANUAL", "FLOW", "AUTO"};
static const char *const SHAPE_NAME[WZ_NLSHAPE] = {"SINE", "TRI", "DOWN", "UP", "SQUARE", "RANDOM"};
static const char *const RATE_NAME[9] = {"1/16", "1/8", "1/4", "1/2", "1 BAR", "2 BARS", "4 BARS", "8 BARS",
                                         "16 BARS"};
static const char *const LEN_NAME[WZ_NLEN] = {"30 MIN", "45 MIN", "60 MIN", "90 MIN", "120 MIN", "ENDLESS"};
static const char *const ARC_NAME[WZ_NARC] = {"ARC", "RISE", "EARLY", "TWO", "WAVE", "FLAT"};
static const char *const ECHO_NAME[6] = {"1/16", "1/8", "3/16", "1/4", "3/8", "1/2"};
/* DELAY's and REVERB's knobs: which of wz.fxk each turns (the first four as they were on the one FX page) */
static const uint8_t FX_K[2][4] = {{0, 1, 4, 5}, {2, 6, 7, 3}};
static const char *const NOTE_NAME[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
static const char *const CHORD_NAME[8] = {"MIN7", "MIN9", "SUS", "FIFTHS", "MINOR", "MIN11", "OCTAVES", "DARK"};

/* the track value a page's knob is (-1: not one) */
static int knob_par(int page, int k)
{
    switch (page) {
    case PG_EDIT1: return P_E0 + k;
    case PG_EDIT2: return P_E4 + k;
    case PG_ENV: return k == 0 ? P_ATK : k == 1 ? P_DEC : -1;
    case PG_ENV2: return k == 0 ? P_MATK : k == 1 ? P_MTIME : k == 2 ? P_MOD : P_MTGT;
    case PG_ENV3: return k == 0 ? P_MATK2 : k == 1 ? P_MTIME2 : k == 2 ? P_MOD2 : P_MTGT2;
    case PG_LFO: return P_LRATE + k;
    case PG_LFO2: return P_LRATE2 + k;
    case PG_MIX: return P_LEVEL + k;
    default: return -1;
    }
}
/* a page of a track's values (EDIT, ENV, LFO, MIX): SELECT the step its knobs lock, the window's steps beside the
 * track's name */
static int sound_page(int p) { return knob_par(p, 0) >= 0; }
/* the white keys as on TRIG, the window's steps on and off: there, and ARP's pages */
static int trig_keys(int p) { return sound_page(p) || p == PG_ARP || p == PG_ARP2; }
/* the lock on step s of track tr's value p (-1: none) */
static int step_lock(const wz_track_t *tr, int p, int s)
{
    int l;
    for (l = 0; l < WZ_NLOCK; l++)
        if (tr->lock_par[l] == p && tr->lock[l][s] != WZ_NOLOCK)
            return tr->lock[l][s];
    return -1;
}

/* a 0..100 value's bin of n, as the engine reads it ((int)(v * 0.01 * (n - 0.01))) */
static int bin(int v, int n)
{
    int b = (int)((float)clampi(v, 0, 100) * 0.01f * ((float)n - 0.01f));
    return clampi(b, 0, n - 1);
}

/* a value's places, for the ones that are a choice (STAB's chord and voices, LOOP's octave, CLAP's bursts, ATMOS's
 * interval, the LFO's rate, shape and goal); 0: a level */
static int par_places(int t, int p)
{
    if (p == P_LRATE || p == P_LRATE2)
        return 9;
    if (p == P_LSHAPE || p == P_LSHAPE2)
        return WZ_NLSHAPE;
    if (p == P_LDEST || p == P_LDEST2)
        return WZ_NLDEST;
    if (t == T_STAB && p == P_E0)
        return 8;
    if ((t == T_STAB && p == P_E4) || (t == T_LOOP && p == P_E5))
        return 4;
    if (t == T_CLAP && p == P_E2)
        return 5;
    if (t == T_ATMOS && p == P_E4)
        return 6;
    if (p == P_MTGT || p == P_MTGT2)
        return wz_targets(t);
    return 0;
}

/* a choice's value e places on: the middle of that place (one a notch, as the menus) */
static int place_step(int v, int n, int e)
{
    int b = clampi(bin(v, n) + e, 0, n - 1), w = (int)(100.0f * ((float)b + 0.5f) / ((float)n - 0.01f) + 0.5f);
    w = clampi(w, 0, 100);
    while (w < 100 && bin(w, n) < b)
        w++;
    while (w > 0 && bin(w, n) > b)
        w--;
    return w;
}
/* track t's value p (n places) moved e places: the LFOs' goals the track has not passed over (RES, WAVE) */
static int par_step(int t, int p, int v, int n, int e)
{
    const int b = bin(v, n), s = e < 0 ? -1 : 1;
    int c = b, left = e < 0 ? -e : e;
    if (p != P_LDEST && p != P_LDEST2)
        return place_step(v, n, e);
    while (left-- > 0) {
        int d = c + s;
        while (d >= 0 && d < n && !wz_lfo_has(t, d))
            d += s;
        if (d < 0 || d >= n)
            break;
        c = d;
    }
    return place_step(v, n, c - b);
}

/* K1 TIME's place as the engine reads it (v * 6 / 101, not bin()'s), and the value e places on: the middle of that place */
static int echo_bin(int v) { return clampi(v * 6 / 101, 0, 5); }
static int echo_step(int v, int e)
{
    int b = clampi(echo_bin(v) + e, 0, 5), w = clampi((int)(100.0f * ((float)b + 0.5f) / 6.0f + 0.5f), 0, 100);
    while (w < 100 && echo_bin(w) < b)
        w++;
    while (w > 0 && echo_bin(w) > b)
        w--;
    return w;
}

static void par_text(int t, int p, int v, char *out)
{
    out[0] = 0;
    if (p == P_LRATE || p == P_LRATE2)
        text_cat(out, RATE_NAME[bin(v, 9)]);
    else if (p == P_LSHAPE || p == P_LSHAPE2)
        text_cat(out, SHAPE_NAME[bin(v, 6)]);
    else if (p == P_LDEST || p == P_LDEST2)
        text_cat(out, wz_lfo_goal(t, bin(v, WZ_NLDEST)));
    else if (p == P_PAN) {
        if (v == 50)
            text_cat(out, "C");
        else {
            text_cat(out, v < 50 ? "L" : "R");
            int_cat(out, v < 50 ? 50 - v : v - 50);
        }
    } else if (t == T_STAB && p == P_E0)
        text_cat(out, CHORD_NAME[bin(v, 8)]);
    else if (t == T_STAB && p == P_E4)
        int_text(1 + bin(v, 4), out);
    else if (t == T_LOOP && p == P_E5) {
        static const char *const O[4] = {"-1", "0", "+1", "+2"};
        text_cat(out, O[bin(v, 4)]);
    } else if (t == T_CLAP && p == P_E2)
        int_text(1 + bin(v, 5), out);
    else if (p == P_MTGT || p == P_MTGT2)
        text_cat(out, wz_target_name(t, bin(v, wz_targets(t))));
    else if (t == T_ATMOS && p == P_E4) {   /* (as the engine's INTERVALS: semitones 7 12 5 10 3 0) */
        static const char *const I[6] = {"FIFTH", "OCTAVE", "FOURTH", "SEVENTH", "THIRD", "UNISON"};
        text_cat(out, I[bin(v, 6)]);
    } else
        int_text(v, out);
}

static void part_knob_text(int k, char *out);   /* (ARP on a drum, ARP 2: below) */

static const char *knob_label(int page, int k)
{
    static const char *const DRUM[4] = {"NEW", "DENSITY", "ACCENT", "VARY"};
    static const char *const L[NPAGE][4] = {
        {"ENERGY", "SPACE", "DRIVE", "MODE"}, {"LENGTH", "SEED", "MOVES", "MODE"},
        {"LENGTH", "ROTATE", "LATE", "SWING"}, {"VELOCITY", "CHANCE", "RATCHET", "NOTE"},
        {0}, {0}, {0}, {"ATTACK", "DECAY", "", "TARGET"}, {0}, {0},
        {"TIME", "FEEDBACK", "TONE", "WIDTH"}, {"ROOT", "SCALE", "NEW", "RANGE"}, {"TEMPO", "BPM", "LIGHTS", "SWING"},
        {"ATTACK", "DECAY", "AMOUNT", "TARGET"}, {"ATTACK", "DECAY", "AMOUNT", "TARGET"},
        {0}, {0}, {"FILTER", "TONE", "GLUE", "WIDTH"},
        {"SHAPE", "HEIGHT", "", "MODE"}, {"NEW", "DENSITY", "ACCENT", "VARY"}, {"SIZE", "PRE-DELAY", "TONE", "RUMBLE"}};
    int p = knob_par(page, k);
    if (lock_lane(page) >= 0) {        /* (as LFO's: K2 SHAPE, K3 DEST, K4 DEPTH) */
        static const char *const LK[4] = {"VALUE", "SHAPE", "DEST", "DEPTH"};
        return LK[k];
    }
    if (page == PG_ENV || page == PG_ENV2 || page == PG_ENV3)   /* (the page tells which envelope) */
        return L[page][k];
    if (page == PG_LFO2)               /* (the same: named as LFO 1's) */
        return wz_par_name(ui.track, P_LRATE + k);
    if (p >= 0)
        return wz_par_name(ui.track, p);
    if (page == PG_ARP && !pitched(ui.track))
        return DRUM[k];
    return L[page][k] ? L[page][k] : "";
}

/* LOCK lane l's SHAPE still being poured: the lane as it was left */
static int fill_live(int l)
{
    const wz_track_t *tr = sel_tr();
    int i;
    if (lfill.shape == LF_NONE || lfill.tr != tr || lfill.lane != l || lfill.par != tr->lock_par[l])
        return 0;
    for (i = 0; i < WZ_STEPS; i++)
        if (tr->lock[l][i] != lfill.put[i])
            return 0;
    return 1;
}
/* LOCK lane l's VALUE: the selected step's lock while it has one (a pour aside: its middle), else as last turned or
 * stamped, else the track's own value */
static int lock_value(int l)
{
    const wz_track_t *tr = sel_tr();
    const int lp = tr->lock_par[l];
    if (lp < WZ_NPAR && !fill_live(l) && ui.step < (tr->len ? tr->len : 16) && tr->lock[l][ui.step] != WZ_NOLOCK)
        ui.lval[ui.track][l] = tr->lock[l][ui.step];
    return ui.lval[ui.track][l] != WZ_NOLOCK ? ui.lval[ui.track][l] : lp < WZ_NPAR ? tr->par[lp] : 0;
}

static void knob_text(int page, int k, char *out)
{
    wz_track_t *tr = sel_tr();
    const wz_step_t *st = &tr->step[ui.step];
    int p = knob_par(page, k);
    out[0] = 0;
    if (p >= 0) {
        par_text(ui.track, p, tr->par[p], out);
        return;
    }
    switch (page * 4 + k) {
    case PG_HOME * 4 + 0:              /* (ENERGY: 0 as the hands play) */
        if (wz.macro[0] > 50)
            text_cat(out, "+");
        int_cat(out, wz.macro[0] - 50);
        break;
    case PG_MASTER * 4 + 0:
        if (wz.mst[0] >= 45 && wz.mst[0] <= 55)
            text_cat(out, "OPEN");
        else {
            text_cat(out, wz.mst[0] < 45 ? "LP " : "HP ");
            int_cat(out, wz.mst[0] < 45 ? 45 - wz.mst[0] : wz.mst[0] - 55);
        }
        break;
    case PG_MASTER * 4 + 1:
        if (wz.mst[1] == 50)
            text_cat(out, "FLAT");
        else {
            text_cat(out, wz.mst[1] < 50 ? "DARK " : "BRIGHT ");
            int_cat(out, wz.mst[1] < 50 ? 50 - wz.mst[1] : wz.mst[1] - 50);
        }
        break;
    case PG_MASTER * 4 + 2:
        if (wz.mst[2])
            int_text(wz.mst[2], out);
        else
            text_cat(out, "OFF");
        break;
    case PG_MASTER * 4 + 3:            /* (the sides' level: 100% as it is) */
        if (wz.mst[3])
            int_text(wz.mst[3] * 2, out), text_cat(out, "%");
        else
            text_cat(out, "MONO");
        break;
    case PG_HOME * 4 + 1: int_text(wz.macro[1], out); break;
    case PG_HOME * 4 + 2: int_text(wz.macro[2], out); break;
    case PG_HOME * 4 + 3: case PG_AUTO * 4 + 3: case PG_ARC * 4 + 3: text_cat(out, MODE_NAME[wz.mode]); break;
    case PG_ARC * 4 + 1: int_text(wz.arc[ui.arc_col & 15], out); break;
    case PG_ARC * 4 + 0: text_cat(out, arc_shape == ARC_DRAWN ? "DRAWN" : ARC_NAME[arc_shape]); break;
    case PG_AUTO * 4 + 0: text_cat(out, LEN_NAME[wz.auto_len % WZ_NLEN]); break;
    case PG_AUTO * 4 + 1:
        if (wz.auto_seed)
            int_text(wz.auto_seed, out);
        else if (wz.mode == MODE_AUTO && wz.playing && wz_st.set_seed) {   /* (the set playing: its number) */
            text_cat(out, "NEW ");
            int_cat(out, wz_st.set_seed);
        } else
            text_cat(out, "NEW");
        break;
    case PG_AUTO * 4 + 2: int_text(wz.auto_fx, out); break;
    case PG_TRIG * 4 + 0: int_text(tr->len, out); break;
    case PG_TRIG * 4 + 1: text_cat(out, "< >"); break;
    case PG_TRIG * 4 + 2: int_text(tr->late, out); break;
    case PG_TRIG * 4 + 3: case PG_GLO * 4 + 3: int_text(sel_song()->swing, out); break;
    case PG_GLO * 4 + 1: text_cat(out, wz.tempo_hold ? "HOLD" : "AUTO"); break;
    case PG_STEP * 4 + 0: int_text(st->v & 127, out); break;
    case PG_STEP * 4 + 1: int_text(st->chance, out), text_cat(out, "%"); break;
    case PG_STEP * 4 + 2: int_text(st->ratchet ? st->ratchet : 1, out); break;
    case PG_STEP * 4 + 3:
        if (st->note > 0)
            text_cat(out, "+");
        int_cat(out, st->note);
        break;
    case PG_LOCK * 4 + 0: case PG_LOCK * 4 + 1: case PG_LOCK * 4 + 2: case PG_LOCK * 4 + 3:
    case PG_LOCK2 * 4 + 0: case PG_LOCK2 * 4 + 1: case PG_LOCK2 * 4 + 2: case PG_LOCK2 * 4 + 3:
    case PG_LOCK3 * 4 + 0: case PG_LOCK3 * 4 + 1: case PG_LOCK3 * 4 + 2: case PG_LOCK3 * 4 + 3:
    case PG_LOCK4 * 4 + 0: case PG_LOCK4 * 4 + 1: case PG_LOCK4 * 4 + 2: case PG_LOCK4 * 4 + 3: {
        const int l = lock_lane(page), lp = tr->lock_par[l];
        if (k == 2) {
            const int to = dest_mine(l) ? dpend.to : lp < WZ_NPAR ? lp : -1;
            text_cat(out, to >= 0 ? wz_par_name(ui.track, to) : "NONE");
        } else if (dest_mine(l) && k != 3)   /* (DEST waiting: the rest as for the new one) */
            text_cat(out, "-");
        else if (k == 3)
            int_text(ui.ldepth[ui.track][l], out);
        else if (lp >= WZ_NPAR)
            text_cat(out, "-");
        else if (k == 1)
            text_cat(out, FILL_NAME[fill_live(l) ? lfill.shape : LF_NONE]);
        else
            par_text(ui.track, lp, lock_value(l), out);
        break;
    }
    case PG_ENV * 4 + 3: text_cat(out, "LEVEL"); break;   /* (ENV 1's target, fixed) */
    case PG_FX * 4 + 0: text_cat(out, ECHO_NAME[echo_bin(wz.fxk[0])]); break;
    case PG_FX * 4 + 1: case PG_FX * 4 + 2: case PG_FX * 4 + 3: int_text(wz.fxk[FX_K[0][k]], out); break;
    case PG_REVERB * 4 + 1:            /* (PRE-DELAY: in ms) */
        if (wz.fxk[6])
            int_text(wz.fxk[6], out), text_cat(out, " MS");
        else
            text_cat(out, "OFF");
        break;
    case PG_REVERB * 4 + 0: case PG_REVERB * 4 + 2: case PG_REVERB * 4 + 3: int_text(wz.fxk[FX_K[1][k]], out); break;
    case PG_ARP2 * 4 + 0: case PG_ARP2 * 4 + 1: case PG_ARP2 * 4 + 2: case PG_ARP2 * 4 + 3:
        part_knob_text(k, out);
        break;
    case PG_ARP * 4 + 0: case PG_ARP * 4 + 1: case PG_ARP * 4 + 2: case PG_ARP * 4 + 3:
        if (!pitched(ui.track))
            part_knob_text(k, out);
        else if (k == 0)
            text_cat(out, NOTE_NAME[sel_song()->root % 12u]);
        else if (k == 1)
            text_cat(out, wz_scale_name(sel_song()->scale));
        else if (k == 2)
            text_cat(out, "TURN");
        else
            int_text(ui.arp_range + 1, out), text_cat(out, " OCT");
        break;
    case PG_GLO * 4 + 0: {
        int b = (int)(wz.bpm * 10.0f + 0.5f);
        int_text(b / 10, out);
        text_cat(out, ".");
        int_cat(out, b % 10);
        break;
    }
    case PG_GLO * 4 + 2: {
        static const char *const LI[3] = {"OFF", "LOW", "HIGH"};
        text_cat(out, LI[set.lights % 3u]);
        break;
    }
    default: break;
    }
}

/* the lane that locks track tr's value p: the one that does, else the first free (emptied, given p); -1: none free */
static int lane_for(wz_track_t *tr, int p)
{
    int k, i;
    for (k = 0; k < WZ_NLOCK; k++)
        if (tr->lock_par[k] == p)
            return k;
    for (k = 0; k < WZ_NLOCK; k++)
        if (tr->lock_par[k] == WZ_NOLOCK) {
            for (i = 0; i < WZ_STEPS; i++)
                tr->lock[k][i] = WZ_NOLOCK;
            tr->lock_par[k] = (uint8_t)p;
            return k;
        }
    return -1;
}

/* REC: a value turned while it takes */
static void rec_turned(int t, int p, int v)
{
    if (rec.state == 0 || t != rec.track || p < 0)
        return;
    if (!rec.lane_of[p]) {
        const int lane = lane_for(trk(t), p);
        if (lane < 0) {
            app_say("LOCKS", "FULL (4)");
            return;
        }
        rec.lane_of[p] = (uint8_t)(lane + 1);
    }
    rec.val[p] = (uint8_t)v;
}

/* each frame while it takes: the steps gone by written with the values turned */
static void rec_frame(void)
{
    uint32_t now = wz_st.s16;
    if (rec.state == 1 && wz.playing && now / 16u != rec.last_s16 / 16u) {
        rec.state = 2;
        rec.start = now & ~15u;
        rec.src = wz_src[rec.track];
        rec.len = trk(rec.track)->len ? trk(rec.track)->len : 16u;
        rec.last_s16 = rec.start;
        app_say("REC", "TAKING");
    }
    if (rec.state == 2 && wz_src[rec.track] != rec.src) {   /* (the part went over to the next song) */
        rec.state = 0;
        app_say("REC", "STOPPED");
    }
    if (rec.state == 2) {
        wz_track_t *tr = trk(rec.track);
        uint32_t n = tr->len ? tr->len : 16u;
        while (rec.last_s16 < now && rec.last_s16 < rec.start + rec.len) {
            uint32_t idx = rec.last_s16 % n;   /* (the step the render played then) */
            int p;
            for (p = 0; p < WZ_NPAR; p++)
                if (rec.lane_of[p])
                    tr->lock[rec.lane_of[p] - 1][idx] = rec.val[p];
            rec.last_s16++;
        }
        if (now >= rec.start + rec.len || !wz.playing) {
            rec.state = 0;
            app_say("REC", "DONE");
        }
    }
    if (rec.state == 1 && !wz.playing)
        rec.last_s16 = now;
}

static void par_turn(int t, int p, int e)
{
    wz_track_t *tr = trk(t);
    int v = clampi((int)tr->par[p] + e, 0, 100);
    tr->par[p] = (uint8_t)v;
    wz_touched(t);
    rec_turned(t, p, v);
}

/* ARP's NEW on a pitched track: the selected track's notes made anew, from the scale, within RANGE */
static uint32_t arp_seed = 0x1234567u;
static uint32_t arp_rnd(void)
{
    arp_seed = arp_seed * 1664525u + 1013904223u;
    return arp_seed >> 8;
}
static void arp_new(void)
{
    wz_track_t *tr = sel_tr();
    int8_t sc[7];
    int i, n = tr->len ? tr->len : 16, nn = 2 + (int)(arp_rnd() % 3u), pool[4];
    wz_scale_notes(sel_song()->scale, sc);
    pool[0] = 0;
    for (i = 1; i < nn; i++) {
        /* the draws are taken in order, left to right, so every compiler makes the same songs */
        const int8_t note = sc[arp_rnd() % 7u];
        const uint32_t oct = arp_rnd() % (uint32_t)(ui.arp_range + 1);
        pool[i] = note + 12 * (int)oct - (ui.arp_range ? 12 : 0);
    }
    for (i = 0; i < n; i++)
        tr->step[i].note = (int8_t)pool[arp_rnd() % 100u < 55u ? 0 : arp_rnd() % (uint32_t)nn];
    wz_touched(ui.track);
}

/* ARP on a drum (KICK, CLAP, HAT, OPEN, RIDE, TOM, METAL), and ARP 2 on a pitched one: the rhythm. A track keeps the
 * part it had when one of these knobs first turned for it (its own), and each turn makes the part again from that: NEW
 * another part (0: its own), DENSITY places out or in, ACCENT the heavy places louder or quieter, VARY the last bar
 * answering the first (0: as it was). So turning back is always the way back. Changed elsewhere since (SEQ, REC,
 * another song, ARP's notes): its own again from there. */
typedef struct {
    uint32_t made;                       /* the pattern as ARP last wrote it (a sum): anything else, a new own */
    const wz_song_t *song;
    uint16_t seed;
    uint8_t gen;                         /* the slot's load it was taken in */
    int8_t idx, dens, acc, vary;         /* NEW's part (0 its own), DENSITY's places, ACCENT's notches, VARY's changes
                                          * (as asked: a part with fewer places, or no bars, does less, and NEW back
                                          * gives them again) */
    int8_t dens_got, vary_got;           /* as done */
    uint8_t shapes, from, scale;         /* NEW's parts to turn through (0: not counted yet); the style it came from;
                                          * the scale its notes are made in (the song's when it was taken) */
    uint8_t len, lock_par[WZ_NLOCK];
    wz_step_t step[WZ_STEPS];
    uint8_t lock[WZ_NLOCK][WZ_STEPS];
} part_t;
static part_t part_own[WZ_NTRACK];
static wz_track_t part_new;              /* NEW's part as made, for the track, the turn and the song below */
static struct {
    int track, idx;
    const wz_song_t *song;
    uint16_t seed;
    uint8_t gen;
} part_new_is = {-1, 0, 0, 0, 0};

static int part_len(const wz_track_t *tr) { return tr->len ? tr->len : 16; }
static void seq_fit(void);
static int part_hits(const wz_track_t *tr)
{
    int i, n = 0;
    for (i = 0; i < part_len(tr); i++)
        n += (tr->step[i].v & WZ_ON) != 0;
    return n;
}
static uint32_t part_sum(const wz_track_t *tr)   /* the pattern, its steps and its locks, as one number */
{
    uint32_t h = 2166136261u ^ tr->len;
    int i, k;
    for (i = 0; i < WZ_STEPS; i++) {
        const wz_step_t *st = &tr->step[i];
        h = (h ^ (st->v | (uint32_t)st->chance << 8 | (uint32_t)st->ratchet << 16 | (uint32_t)(uint8_t)st->note << 24)) *
            16777619u;
    }
    for (k = 0; k < WZ_NLOCK; k++) {
        h = (h ^ tr->lock_par[k]) * 16777619u;
        for (i = 0; i < WZ_STEPS; i++)
            h = (h ^ tr->lock[k][i]) * 16777619u;
    }
    return h;
}
static uint32_t part_hash(int t, int q)   /* a fixed shuffle, per song and track */
{
    uint32_t h = (uint32_t)sel_song()->seed * 31u + (uint32_t)t * 131u + (uint32_t)q * 2654435761u;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    return h;
}
static void part_copy_in(wz_track_t *tr, int len, const wz_step_t *step, const uint8_t *lock_par,
                         uint8_t lock[WZ_NLOCK][WZ_STEPS])
{
    int i, k;
    tr->len = (uint8_t)len;
    for (i = 0; i < WZ_STEPS; i++)
        tr->step[i] = step[i];
    for (k = 0; k < WZ_NLOCK; k++) {
        tr->lock_par[k] = lock_par[k];
        for (i = 0; i < WZ_STEPS; i++)
            tr->lock[k][i] = lock[k][i];
    }
}

static part_t *part_of(int t)          /* a track's own part, while ARP's turns still hold for it (else none) */
{
    part_t *p = &part_own[t];
    const wz_song_t *sg = &wz_song[wz_src[t] & 1u];
    return p->song == sg && p->seed == sg->seed && p->gen == song_gen[sg - wz_song] && p->made == part_sum(trk(t))
               ? p : 0;
}
static part_t *part_take(void)         /* the selected track's own part: kept now, if its turns no longer hold */
{
    part_t *p = part_of(ui.track);
    wz_track_t *tr = sel_tr();
    int i, k;
    if (p)
        return p;
    p = &part_own[ui.track];
    p->song = sel_song();
    p->seed = sel_song()->seed;
    p->gen = song_gen[sel_song() - wz_song];
    p->idx = p->dens = p->acc = p->vary = p->dens_got = p->vary_got = 0;
    p->shapes = 0;
    p->from = sel_song()->style;
    p->scale = sel_song()->scale;
    p->len = tr->len;
    for (i = 0; i < WZ_STEPS; i++)
        p->step[i] = tr->step[i];
    for (k = 0; k < WZ_NLOCK; k++) {
        p->lock_par[k] = tr->lock_par[k];
        for (i = 0; i < WZ_STEPS; i++)
            p->lock[k][i] = tr->lock[k][i];
    }
    p->made = part_sum(tr);
    return p;
}

static int part_weight(int t, int i)   /* how much the groove leans on a step (0..100): the last to go out */
{
    int q = i & 15, b = q & 3;
    switch (t) {
    case T_KICK: return b == 0 ? (q == 0 ? 100 : q == 8 ? 96 : 92) : b == 2 ? 40 : b == 3 ? 32 : 20;
    case T_CLAP: return q == 4 || q == 12 ? 100 : b == 2 ? 30 : b == 0 ? 12 : 20;
    case T_HAT: return b == 2 ? 90 : b == 0 ? 55 : b == 3 ? 45 : 40;
    case T_OPEN: return b == 2 ? 100 : b == 3 ? 30 : b == 1 ? 22 : 12;
    case T_RIDE: return b == 2 ? 85 : b == 0 ? 70 : b == 3 ? 45 : 40;
    case T_LOW: case T_STAB: return b == 2 ? 90 : b == 3 ? 50 : b == 1 ? 40 : 20;   /* (the offbeat; the beat, under
                                                                                       * the kick, first out) */
    case T_LOOP: return q == 0 ? 90 : b == 2 ? 70 : b == 0 ? 55 : b == 3 ? 45 : 35;
    case T_ATMOS: return q == 0 ? 100 : q == 8 ? 70 : b == 0 ? 50 : 30;   /* (the bar's start, its middle) */
    default: return b == 3 ? 52 : b == 2 ? 48 : b == 1 ? 44 : 36;   /* (the tom, the metal: off the heavy places) */
    }
}
static int part_add_weight(int t, int i)   /* where a hit goes in first: the backbone, then the style's ghost places */
{
    int q = i & 15, b = q & 3;
    switch (t) {
    case T_KICK: return b == 0 ? 100 : q == 3 || q == 11 ? 60 : q == 14 ? 55 : q == 7 || q == 15 ? 40 : b == 2 ? 30 : 20;
    case T_CLAP: return q == 4 || q == 12 ? 100 : q == 7 || q == 15 ? 60 : q == 6 || q == 14 ? 45 : b == 2 ? 30 : 15;
    default: return part_weight(t, i);
    }
}
static int part_heavy(int t, int i)    /* ACCENT's heavy places (the kick's four alike: only its ghosts move) */
{
    return t == T_KICK && (i & 3) == 0 ? 100 : part_weight(t, i);
}

/* DENSITY: d places (the same sixteenth in every bar) out (the lightest, the quietest first) or in; the ones done */
static int part_places(wz_track_t *tr, int t, int d)
{
    int len = part_len(tr), nq = len < 16 ? len : 16, done = 0;
    for (; d; d += d > 0 ? -1 : 1) {
        int q, i, best = -1, br = 0;
        for (q = 0; q < nq; q++) {
            int on = 0, off = 0, vmax = 0, r;
            for (i = q; i < len; i += 16)
                if (tr->step[i].v & WZ_ON) {
                    on++;
                    vmax = (tr->step[i].v & 127) > vmax ? tr->step[i].v & 127 : vmax;
                } else
                    off++;
            if (d < 0 && on) {
                r = part_weight(t, q) * 4096 + vmax * 16 + (int)(part_hash(t, q) & 15u);
                if (best < 0 || r < br)
                    best = q, br = r;
            } else if (d > 0 && off) {
                r = part_add_weight(t, q) * 16 + (int)(part_hash(t, q) & 15u);
                if (best < 0 || r > br)
                    best = q, br = r;
            }
        }
        if (best < 0)
            break;
        for (i = best; i < len; i += 16) {
            wz_step_t *st = &tr->step[i];
            if (d < 0)
                st->v &= (uint8_t)~WZ_ON;
            else if (!(st->v & WZ_ON)) {
                int j, v = st->v & 127, nb = 0, sum = 0;
                if (!v || v == 100) {  /* (a new hit: as loud as those at the same place in the beat) */
                    for (j = 0; j < len; j++)
                        if ((tr->step[j].v & WZ_ON) && (j & 3) == (i & 3))
                            sum += tr->step[j].v & 127, nb++;
                    v = nb ? sum / nb : part_add_weight(t, i) >= 80 ? 100 : 64;
                    for (j = i - 1; j >= 0 && !(tr->step[j].v & WZ_ON); j--)
                        ;
                    st->note = j >= 0 ? tr->step[j].note : st->note;   /* (a tom's, a metal's: the note before) */
                    st->chance = 100;
                    st->ratchet = 1;
                }
                st->v = (uint8_t)(WZ_ON | clampi(v, 1, 127));
            }
        }
        done += d > 0 ? 1 : -1;
    }
    return done;
}

/* ACCENT: each hit's place, heavy (+1) to light (-1) against the hits' mean (0: nothing to shape, all alike) */
static int part_shape(const wz_track_t *tr, int t, float *s)
{
    int i, len = part_len(tr), n = 0, lo = 100, hi = 0;
    float mean = 0.0f;
    for (i = 0; i < len; i++)
        if (tr->step[i].v & WZ_ON) {
            int w = part_heavy(t, i);
            mean += (float)w, n++;
            lo = w < lo ? w : lo;
            hi = w > hi ? w : hi;
        }
    if (n < 2 || hi == lo)
        return 0;
    mean /= (float)n;
    for (i = 0; i < len; i++)
        s[i] = fm_clampf(((float)part_heavy(t, i) - mean) / ((float)(hi - lo) * 0.5f), -1.0f, 1.0f);
    return 1;
}
static void part_accent_on(wz_track_t *tr, int t, int a)   /* a notches: 5 of velocity each at the extremes */
{
    float s[WZ_STEPS];
    int i;
    if (!part_shape(tr, t, s))
        return;
    for (i = 0; i < part_len(tr); i++)
        if (tr->step[i].v & WZ_ON) {
            float x = (float)(5 * a) * s[i];
            int v = (tr->step[i].v & 127) + (int)(x + (x >= 0.0f ? 0.5f : -0.5f));
            tr->step[i].v = (uint8_t)(WZ_ON | clampi(v, 8, 127));
        }
}

/* VARY: the last bar the first, with changes from its end: a hit put in (louder toward the bar's end), a hit rolled,
 * a ghost let out; the kick's beats kept (but its fourth, let out as the very last change) */
enum { VO_ADD, VO_ROLL, VO_OUT };
static int part_vary_ops(const wz_track_t *tr, int t, int *q_of, int *op_of)   /* the changes, in order */
{
    int order[8], q, n = 0, kick4 = 0;
    for (q = 0; q < 8; q++)
        order[q] = 15 - q;
    for (q = 0; q < 7; q++)            /* (from the bar's end, a little shuffled per song) */
        if (part_hash(t, order[q]) % 3u == 0u) {
            int x = order[q];
            order[q] = order[q + 1], order[q + 1] = x, q++;
        }
    for (q = 0; q < 8; q++) {
        const wz_step_t *st = &tr->step[order[q]];
        int op;
        if (!(st->v & WZ_ON))
            op = VO_ADD;
        else if (t == T_KICK) {
            if (part_weight(t, order[q]) >= 90) {
                kick4 |= order[q] == 12;
                continue;
            }
            op = VO_OUT;
        } else
            op = VO_ROLL;
        q_of[n] = order[q], op_of[n++] = op;
    }
    if (kick4)
        q_of[n] = 12, op_of[n++] = VO_OUT;
    return n;
}
static int part_vary_can(const wz_track_t *tr)
{
    int len = part_len(tr);
    return len == 16 || (len >= 32 && !(len & 15));
}
static int part_vary_on(wz_track_t *tr, int t, int n)   /* n changes (as many as there are); the ones made */
{
    int q_of[9], op_of[9], m, k, i, len, last;
    if (n <= 0 || !part_vary_can(tr))
        return 0;
    if (part_len(tr) == 16) {          /* (one bar: four of it first) */
        for (i = 16; i < 64; i++) {
            tr->step[i] = tr->step[i & 15];
            for (k = 0; k < WZ_NLOCK; k++)
                tr->lock[k][i] = tr->lock[k][i & 15];
        }
        tr->len = 64;
    }
    len = part_len(tr);
    last = len - 16;
    for (q_of[0] = 0; q_of[0] < 16; q_of[0]++) {
        tr->step[last + q_of[0]] = tr->step[q_of[0]];
        for (k = 0; k < WZ_NLOCK; k++)
            tr->lock[k][last + q_of[0]] = tr->lock[k][q_of[0]];
    }
    m = part_vary_ops(tr, t, q_of, op_of);
    n = n < m ? n : m;
    for (k = 0; k < n; k++) {
        wz_step_t *st = &tr->step[last + q_of[k]];
        if (op_of[k] == VO_OUT)
            st->v &= (uint8_t)~WZ_ON;
        else if (op_of[k] == VO_ROLL)
            st->ratchet = (uint8_t)(st->ratchet < 2 ? 2 : 3);
        else {
            for (i = last + q_of[k] - 1; i >= 0 && !(tr->step[i].v & WZ_ON); i--)
                ;
            st->note = i >= 0 ? tr->step[i].note : st->note;
            st->v = (uint8_t)(WZ_ON | clampi(56 + (q_of[k] - 8) * 8, 1, 127));
            st->chance = 100;
            st->ratchet = 1;
        }
    }
    return n;
}

static uint32_t part_shape_of(int len, const wz_step_t *step)   /* where a part hits, rolls and its notes */
{
    uint32_t h = 2166136261u ^ (uint32_t)len;
    int i;
    for (i = 0; i < len; i++) {
        const wz_step_t *st = &step[i];
        uint32_t x = st->v & WZ_ON ? 1u + (st->ratchet > 1 ? 2u : 0u) + (uint32_t)(uint8_t)st->note * 4u : 0u;
        h = (h ^ x) * 16777619u;
    }
    return h;
}

/* NEW: the shapes the song's style makes for this track, then the nearest styles' (a style that plays a part one way,
 * or leaves it out, still gives others), none twice, not its own. How many (at most 35); with n (1..) its n-th into
 * part_new */
static int part_make(part_t *p, int n)
{
    static const uint8_t NEAR[WZ_NSTYLE][WZ_NSTYLE] = {
        {ST_HYPNOTIC, ST_DEEP, ST_MINIMAL, ST_INDUSTRIAL, ST_ACID, ST_GROOVE},
        {ST_DEEP, ST_HYPNOTIC, ST_MINIMAL, ST_GROOVE, ST_INDUSTRIAL, ST_ACID},
        {ST_GROOVE, ST_INDUSTRIAL, ST_HYPNOTIC, ST_ACID, ST_DEEP, ST_MINIMAL},
        {ST_INDUSTRIAL, ST_GROOVE, ST_ACID, ST_HYPNOTIC, ST_DEEP, ST_MINIMAL},
        {ST_ACID, ST_HYPNOTIC, ST_INDUSTRIAL, ST_GROOVE, ST_MINIMAL, ST_DEEP},
        {ST_MINIMAL, ST_DEEP, ST_HYPNOTIC, ST_GROOVE, ST_ACID, ST_INDUSTRIAL}};
    enum { PER = 6, NC = PER * WZ_NSTYLE };
    const wz_song_t *sg = p->song;      /* (the song it was taken from, whatever a move does meanwhile) */
    uint32_t seen[NC], base = (uint32_t)sg->seed * 7919u + (uint32_t)ui.track * 31u;
    uint8_t pick[NC];
    int c, j, u = 0, st0 = sg->style < WZ_NSTYLE ? sg->style : 0;
    seen[0] = part_shape_of(p->len ? p->len : 16, p->step);
    for (c = 0; c < NC && u < NC - 1; c++) {
        uint32_t h;
        wz_gen_part(&part_new, NEAR[st0][c / PER], p->scale, sg->root, ui.track, base + (uint32_t)c * 104729u);
        if (!part_hits(&part_new))
            continue;
        h = part_shape_of(part_len(&part_new), part_new.step);
        for (j = 0; j <= u && seen[j] != h; j++)
            ;
        if (j <= u)
            continue;
        seen[++u] = h;
        pick[u - 1] = (uint8_t)c;
    }
    part_new_is.track = -1;
    if (n >= 1 && n <= u) {            /* (cached for this track, turn, song and load) */
        c = pick[n - 1];
        wz_gen_part(&part_new, NEAR[st0][c / PER], p->scale, sg->root, ui.track, base + (uint32_t)c * 104729u);
        p->from = NEAR[st0][c / PER];
        part_new_is.track = ui.track, part_new_is.idx = n, part_new_is.song = sg, part_new_is.seed = sg->seed;
        part_new_is.gen = p->gen;
    }
    return u;
}

static void part_build(part_t *p)      /* the part again: its own or NEW's, then DENSITY, ACCENT and VARY on it */
{
    wz_track_t *tr = &wz_song[p->song - wz_song].tr[ui.track];   /* (the slot it was taken from) */
    if (p->idx && (part_new_is.track != ui.track || part_new_is.idx != p->idx || part_new_is.song != p->song ||
                   part_new_is.seed != p->seed || part_new_is.gen != p->gen)) {
        int u = part_make(p, p->idx);
        if (p->idx > u)                /* (fewer shapes than it was turned to: the last) */
            p->idx = (int8_t)u, part_make(p, u);
    }
    if (p->idx)
        part_copy_in(tr, part_new.len, part_new.step, p->lock_par, p->lock);   /* (its own locks: the sound stays) */
    else {
        part_copy_in(tr, p->len, p->step, p->lock_par, p->lock);
        p->from = p->song->style;
    }
    p->dens_got = (int8_t)(p->dens ? part_places(tr, ui.track, p->dens) : 0);
    if (p->acc)
        part_accent_on(tr, ui.track, p->acc);
    p->vary_got = (int8_t)(p->vary ? part_vary_on(tr, ui.track, p->vary) : 0);
    p->made = part_sum(tr);
    seq_fit();                         /* (SEQ's window and step inside it) */
    wz_touched(ui.track);
}

static int part_idx(void)               /* NEW's turn on the selected track (0: its own part) */
{
    part_t *p = part_of(ui.track);
    return p ? p->idx : 0;
}
static void part_knob(int k, int e)    /* ARP on a drum, ARP 2: its rhythm */
{
    part_t *p = part_take();
    const char *nm = wz_track_name(ui.track);
    int d = e > 0 ? 1 : -1;
    switch (k) {
    case 0:
        if (!p->shapes)
            p->shapes = (uint8_t)part_make(p, 0);
        if (!p->shapes) {
            app_say(nm, "NO OTHER RHYTHM");
            return;
        }
        p->idx = (int8_t)clampi(p->idx + d, 0, p->shapes);
        part_build(p);
        if (p->idx) {
            char t[16];
            t[0] = 0;
            text_cat(t, "RHYTHM ");
            int_cat(t, p->idx);
            text_cat(t, "/");
            int_cat(t, p->shapes);
            app_say(nm, t);
        } else
            app_say(nm, "ITS OWN");
        break;
    case 1:
        p->dens = (int8_t)clampi(p->dens_got + clampi(e, -4, 4), -16, 16);   /* (from what is done: no dead turns) */
        part_build(p);
        break;
    case 2: {
        float s[WZ_STEPS];
        if (!part_shape(sel_tr(), ui.track, s) && !p->acc) {
            app_say(nm, "ALL HITS ALIKE");
            return;
        }
        p->acc = (int8_t)clampi(p->acc + clampi(e, -3, 3), -12, 12);
        part_build(p);
        break;
    }
    default:
        if (!part_vary_can(sel_tr())) {
            app_say(nm, "NO BARS TO VARY");
            return;
        }
        p->vary = (int8_t)clampi(p->vary_got + d, 0, 8);
        part_build(p);
        break;
    }
}

static void part_knob_text(int k, char *out)   /* the knobs' values: how far each was turned from its own part */
{
    const wz_track_t *tr = sel_tr();
    const part_t *p = part_of(ui.track);
    float s[WZ_STEPS];
    switch (k) {
    case 0:
        if (p && p->idx) {
            int_text(p->idx, out);
            text_cat(out, "/");
            int_cat(out, p->shapes);
        } else
            text_cat(out, "TURN");
        break;
    case 1:
        int_text(part_hits(tr), out);
        text_cat(out, "/");
        int_cat(out, part_len(tr));
        break;
    case 2:
        if (!part_shape(tr, ui.track, s) && !(p && p->acc))
            text_cat(out, "-");
        else {
            if (p && p->acc > 0)
                text_cat(out, "+");
            int_cat(out, p ? p->acc : 0);
        }
        break;
    default:
        if (!part_vary_can(tr))
            text_cat(out, "-");
        else
            int_text(p ? p->vary_got : 0, out);
        break;
    }
}

/* ARP's NEW on a pitched track (LOW, LOOP, STAB, ATMOS): right, new notes, the ones before kept; left, those again
 * (once: turned on, the same). Changed elsewhere since (SCALE, ARP 2, SEQ, REC, another song): none to go back to */
typedef struct {
    uint32_t made;                       /* the pattern as NEW last wrote it (a sum): anything else, none */
    const wz_song_t *song;
    uint16_t seed;
    uint8_t gen;                         /* the slot's load it was made in */
    int8_t note[WZ_STEPS];               /* the notes before */
} notes_t;
static notes_t notes_kept[4];
static notes_t *notes_slot(int t) { return &notes_kept[t == T_LOW ? 0 : t == T_LOOP ? 1 : t == T_STAB ? 2 : 3]; }
static notes_t *notes_of(int t)        /* a pitched track's notes before, while they still hold for it (else none) */
{
    notes_t *n = notes_slot(t);
    const wz_song_t *sg = &wz_song[wz_src[t] & 1u];
    return pitched(t) && n->song == sg && n->seed == sg->seed && n->gen == song_gen[sg - wz_song] &&
                   n->made == part_sum(trk(t))
               ? n : 0;
}
static void notes_knob(int e)
{
    notes_t *n = notes_of(ui.track);
    wz_track_t *tr = sel_tr();
    const char *nm = wz_track_name(ui.track);
    int i;
    if (e < 0) {
        if (!n) {
            app_say(nm, "NO NOTES BEFORE");
            return;
        }
        for (i = 0; i < WZ_STEPS; i++)
            tr->step[i].note = n->note[i];
        app_say(nm, "NOTES BEFORE");
    } else {
        n = notes_slot(ui.track);
        n->song = sel_song();
        n->seed = sel_song()->seed;
        n->gen = song_gen[sel_song() - wz_song];
        for (i = 0; i < WZ_STEPS; i++)
            n->note[i] = tr->step[i].note;
        arp_seed += 7919u;
        arp_new();
        app_say(nm, "NEW NOTES");
    }
    wz_touched(ui.track);
    n->made = part_sum(tr);
}

static void arp_knob(int k, int e)    /* ARP on a pitched track: the notes */
{
    switch (k) {
    case 0: sel_song()->root = (uint8_t)(((int)sel_song()->root + (e > 0 ? 1 : -1) + 12) % 12); break;
    case 1: {
        int was = sel_song()->scale;
        sel_song()->scale = (uint8_t)clampi(was + (e > 0 ? 1 : -1), 0, WZ_NSCALE - 1);
        if (sel_song()->scale != was)
            rescale(sel_song(), was, sel_song()->scale);
        break;
    }
    case 2: notes_knob(e); break;
    default: ui.arp_range = clampi(ui.arp_range + (e > 0 ? 1 : -1), 0, 2); break;
    }
}

/* a value with many places, spun: how far a notch moves it, by the pace of the notches (each encoder its own). Slow,
 * one a notch, so a value is met exactly; faster, 2, 4, 8, 16 a notch (no more than top). A turn begun (after a
 * quarter second's rest) or turned back starts slow; a pace that slows is taken at once, one that quickens halfway */
/* STOP held for the phrase's end, let go when something else is asked of a later moment (a cue, a song, the mode):
 * the message's first line kept, its second says so */
static void stop_held_off(void)
{
    if (wz.stop_phrase) {
        char a[24];
        wz.stop_phrase = 0;
        text_cpy(a, ui.msg[0], 24);
        app_say(a, "STOP CANCELLED");
    }
}

enum { SPIN_K1, SPIN_SELECT = 4, SPIN_PRESET, NSPIN };
static struct {
    uint32_t at;                       /* (the last notch) */
    float ms;                          /* (the time between notches) */
    int dir;
} spin_st[NSPIN];

static int spin_pace(int id, int e, int quick)   /* (the pace's step, 1 .. 16; quick: it rises within fewer notches) */
{
    const uint32_t now = plat_ms(), gap = now - spin_st[id].at;
    const int dir = e < 0 ? -1 : 1;
    const float each = (float)gap / (float)(e < 0 ? -e : e);
    float ms = spin_st[id].ms;
    if (dir != spin_st[id].dir || gap > 250u)
        ms = 100.0f;
    else
        ms = each >= ms ? each : quick ? 0.25f * ms + 0.75f * each : 0.5f * (ms + each);
    spin_st[id].at = now, spin_st[id].ms = ms, spin_st[id].dir = dir;
    return ms > 50.0f ? 1 : ms > 33.0f ? 2 : ms > 20.0f ? 4 : ms > 12.5f ? 8 : 16;
}

static int spun(int e, int pace, int top) { return e * (pace < top ? pace : top); }
static int tempo_spun(int e, int pace)  /* (GLO's TEMPO, in tenths: 0.1 a notch turned slowly, spun 0.5, 1, 2, 4 BPM) */
{ return e * (pace >= 16 ? 40 : pace >= 8 ? 20 : pace >= 4 ? 10 : pace >= 2 ? 5 : 1); }

/* LOCK: lane l's DEST waiting (the selected track's) */
static int dest_mine(int l)
{
    return dpend.on && dpend.lane == l && dpend.tr == sel_tr();
}
/* the waiting DEST taken: NONE empties the lane; VALUE from the new one's own value */
static void dest_take(void)
{
    wz_track_t *tr = dpend.tr;
    const int l = dpend.lane, to = dpend.to < 0 ? WZ_NOLOCK : dpend.to;
    int j, had = 0;
    if (!dpend.on)
        return;
    dpend.on = 0;
    if (tr->lock_par[l] == to)
        return;
    if (to == WZ_NOLOCK) {
        for (j = 0; j < WZ_STEPS; j++) {
            had |= tr->lock[l][j] != WZ_NOLOCK;
            tr->lock[l][j] = WZ_NOLOCK;
        }
        if (had)
            app_say(PAGE_NAME[LOCK_PG[l]], "CLEARED");
    }
    tr->lock_par[l] = (uint8_t)to;
    ui.lval[dpend.track][l] = WZ_NOLOCK;
    lfill.shape = LF_NONE;
    wz_touched(dpend.track);
}

/* LOCK: SHAPE poured over lane l, every step of the track (past its end the lane as it was), around VALUE as wide as
 * DEPTH; a choice's values the middle of their place */
static uint32_t fill_hash(uint32_t x)
{
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    return x ^ (x >> 16);
}
static void lock_pour(int l)
{
    wz_track_t *tr = sel_tr();
    static const int16_t WAVE[16] = {0, 38, 146, 309, 500, 691, 854, 962, 1000, 962, 854, 691, 500, 309, 146, 38};
    const int lp = tr->lock_par[l], len = part_len(tr), n = par_places(ui.track, lp), c = lock_value(l),
              d = ui.ldepth[ui.track][l], lo = c - d / 2, per = len < 16 ? (len > 1 ? len : 2) : 16;
    int i, walk = c;
    for (i = 0; i < WZ_STEPS; i++) {
        int v;
        if (i >= len) {
            tr->lock[l][i] = lfill.was[i];
            continue;
        }
        switch (lfill.shape) {
        case LF_UP: v = c - d / 2 + (len > 1 ? d * i / (len - 1) : 0); break;
        case LF_DOWN: v = c + d / 2 - (len > 1 ? d * i / (len - 1) : 0); break;
        case LF_RANDOM: v = c - d / 2 + (int)(fill_hash(lfill.seed + (uint32_t)i * 0x9e3779b9u) % (uint32_t)(d + 1)); break;
        case LF_ARCH: {                /* (up to the middle, down to the end) */
            const int a = len > 1 ? 2 * d * i / (len - 1) - d : -d;
            v = lo + d - (a < 0 ? -a : a);
            break;
        }
        case LF_SWELL: v = lo + (len > 1 ? d * i * i * i / ((len - 1) * (len - 1) * (len - 1)) : 0); break;
        case LF_SAW: v = lo + d * (i % per) / (per - 1); break;
        case LF_SAWDN: v = lo + d - d * (i % per) / (per - 1); break;
        case LF_STAIRS: v = lo + d * (i % 16 / 4) / 3; break;   /* (a step a beat, four a bar) */
        case LF_WAVE: v = lo + d * WAVE[i % 16] / 1000; break;  /* (once a bar, low at its start) */
        case LF_BEAT: v = i % 4 == 0 ? lo + d : lo; break;
        case LF_OFFBEAT: v = i % 4 == 2 ? lo + d : lo; break;
        case LF_DRIFT:                 /* (from the middle, a little each step, kept inside) */
            walk = clampi(walk + (int)(fill_hash(lfill.seed + (uint32_t)i * 0x9e3779b9u) % (uint32_t)(d / 2 + 1)) - d / 4,
                          lo, lo + d);
            v = walk;
            break;
        default: v = i & 1 ? c + d - d / 2 : c - d / 2; break;   /* (ZIGZAG: low, high, a step each) */
        }
        v = clampi(v, 0, 100);
        tr->lock[l][i] = (uint8_t)(n ? place_step(v, n, 0) : v);
    }
    for (i = 0; i < WZ_STEPS; i++)
        lfill.put[i] = tr->lock[l][i];
}
/* LOCK's knobs on lane l: K1 VALUE (the selected step's too, if locked; a pour's middle), K2 SHAPE (- gives the lane
 * back), K3 DEST (none, or one of the track's not on another lane, a notch a place; NONE empties the lane), K4 DEPTH */
static void lock_turn(int l, int k, int e, int pace)
{
    wz_track_t *tr = sel_tr();
    const int lp = tr->lock_par[l], live = fill_live(l);
    int i;
    ui.lane = l;
    if (k == 2) {
        const int d = e > 0 ? 1 : -1, mine = dest_mine(l);
        int cur = mine ? dpend.to : lp < WZ_NPAR ? lp : -1, j;
        for (i = cur + d; i >= -1 && i < WZ_NPAR; i += d) {
            int used = i == P_FREE;
            for (j = 0; j < WZ_NLOCK && i >= 0; j++)
                used |= j != l && tr->lock_par[j] == i;
            if (!used)
                break;
        }
        if (i < -1 || i >= WZ_NPAR)    /* (none free that way: it stays) */
            return;
        if (!mine)
            dest_take();               /* (another lane's still waiting: taken first) */
        dpend.on = 1, dpend.lane = l, dpend.to = i, dpend.track = ui.track, dpend.tr = tr, dpend.at = plat_ms();
        return;
    }
    if (dest_mine(l)) {                /* (the lane's DEST still waiting: taken now) */
        dest_take();
        if (tr->lock_par[l] != lp) {
            lock_turn(l, k, e, pace);
            return;
        }
    }
    if (lp >= WZ_NPAR) {
        app_say(PAGE_NAME[ui.page], "TURN DEST FIRST");
        return;
    }
    if (k == 0) {
        const int n = par_places(ui.track, lp), v = lock_value(l),
                  w = n ? par_step(ui.track, lp, v, n, e) : clampi(v + spun(e, pace, 4), 0, 100);
        const int locked = ui.step < part_len(tr) && tr->lock[l][ui.step] != WZ_NOLOCK;
        ui.lval[ui.track][l] = (uint8_t)w;
        if (live)
            lock_pour(l);
        else if (locked)
            tr->lock[l][ui.step] = (uint8_t)w;
    } else if (k == 1) {
        const int cur = live ? lfill.shape : LF_NONE, s = clampi(cur + e, LF_NONE, LF_N - 1);
        if (s == cur)
            return;
        if (cur == LF_NONE) {          /* (a new pour: the lane kept as it is) */
            for (i = 0; i < WZ_STEPS; i++)
                lfill.was[i] = tr->lock[l][i];
            lfill.tr = tr, lfill.lane = l, lfill.par = lp;
        }
        if (s == LF_NONE) {            /* (back: the lane as it was) */
            for (i = 0; i < WZ_STEPS; i++)
                tr->lock[l][i] = lfill.was[i];
            lfill.shape = LF_NONE;
            return;
        }
        if (s == LF_RANDOM || s == LF_DRIFT)   /* (RANDOM, DRIFT again: new values) */
            lfill.seed = fill_hash(plat_ms() ^ (uint32_t)(l * 131 + ui.track * 7));
        lfill.shape = s;
        lock_pour(l);
    } else {
        ui.ldepth[ui.track][l] = (uint8_t)clampi(ui.ldepth[ui.track][l] + spun(e, pace, 4), 0, 100);
        if (live)
            lock_pour(l);
    }
}
/* LOCK: a white key on lane l's step idx: its lock off if it has one, else VALUE stamped there; the step chosen (a
 * shape poured: kept as it is) */
static void lock_key(int l, int idx)
{
    wz_track_t *tr = sel_tr();
    ui.lane = l;
    if (idx >= part_len(tr))
        return;
    if (dest_mine(l))
        dest_take();
    lfill.shape = LF_NONE;
    if (tr->lock_par[l] >= WZ_NPAR) {
        ui.step = idx;
        app_say(PAGE_NAME[ui.page], "TURN DEST FIRST");
        return;
    }
    if (tr->lock[l][idx] != WZ_NOLOCK)
        tr->lock[l][idx] = WZ_NOLOCK;
    else
        tr->lock[l][idx] = (uint8_t)lock_value(l);
    ui.step = idx;
    wz_touched(ui.track);
}

/* a sound page's knob, a step chosen: that step's lock of value p (from the track's own value, if it has none), on
 * the lane that locks p or the first free one, as REC's; the track's value as it was */
static void step_turn(int p, int e, int pace)
{
    wz_track_t *tr = sel_tr();
    const int s = ui.sound_step - 1, n = par_places(ui.track, p);
    int l, v;
    dest_take();                       /* (LOCK's DEST still waiting: taken first, so no two lanes lock p) */
    if ((l = lane_for(tr, p)) < 0) {
        app_say("LOCKS", "FULL (4)");
        return;
    }
    v = tr->lock[l][s] != WZ_NOLOCK ? tr->lock[l][s] : tr->par[p];
    tr->lock[l][s] = (uint8_t)(n ? par_step(ui.track, p, v, n, e) : clampi(v + spun(e, pace, 4), 0, 100));
    wz_touched(ui.track);
}

/* REC held on a sound page, a step chosen: that step's locks of this page's values taken off; a lane emptied by it
 * is freed */
static void step_unlock(void)
{
    wz_track_t *tr = sel_tr();
    const int s = ui.sound_step - 1;
    int k, l, j, n = 0, any;
    char t[16] = "STEP ";
    dest_take();
    for (k = 0; k < 4; k++) {
        const int p = knob_par(ui.page, k);
        if (p < 0)
            continue;
        for (l = 0; l < WZ_NLOCK; l++) {
            if (tr->lock_par[l] != p || tr->lock[l][s] == WZ_NOLOCK)
                continue;
            tr->lock[l][s] = WZ_NOLOCK;
            n++;
            for (any = 0, j = 0; j < WZ_STEPS; j++)
                any |= tr->lock[l][j] != WZ_NOLOCK;
            if (!any)
                tr->lock_par[l] = WZ_NOLOCK;
        }
    }
    int_cat(t, ui.sound_step);
    if (n)
        wz_touched(ui.track);
    app_say(t, n ? "LOCKS CLEARED" : "NO LOCKS");
}

static void knob_turn(int k, int e)
{
    int page = ui.page, p = knob_par(page, k);
    wz_track_t *tr = sel_tr();
    wz_step_t *st = &tr->step[ui.step];
    const int pace = spin_pace(SPIN_K1 + k, e, page == PG_GLO && k == 0);
    ui.turned_at[k] = plat_ms();
    if (p >= 0 && ui.sound_step) {     /* a step chosen: its lock */
        step_turn(p, e, pace);
        return;
    }
    if (p >= 0) {                      /* a track's value: a choice a place a notch, the rest faster when spun */
        const int n = par_places(ui.track, p);
        if (n)
            e = par_step(ui.track, p, tr->par[p], n, e) - tr->par[p];
        else
            e = spun(e, pace, 4);
        par_turn(ui.track, p, e);
        return;
    }
    if ((page == PG_TRIG && k != 3) || page == PG_STEP || lock_lane(page) >= 0)
        wz_touched(ui.track);          /* (the pattern or its locks: the hands let the track play) */
    switch (page * 4 + k) {
    case PG_HOME * 4 + 0: case PG_HOME * 4 + 1: case PG_HOME * 4 + 2:
        wz.macro[k] = (uint8_t)clampi(wz.macro[k] + spun(e, pace, 4), 0, 100);
        if (k)                         /* (SPACE, DRIVE: their picture over the lanes a moment) */
            ui.home_pic = k, ui.home_pic_at = plat_ms();
        break;
    case PG_ARC * 4 + 1: {             /* HEIGHT: the column's; its neighbours carried along, less each step out
                                        * (0.4, 0.16, 0.064 ..) */
        const int c = ui.arc_col & 15;
        const float to = (float)clampi((int)(arc_f[c] + 0.5f) + spun(e, pace, 4), 0, 100), d = to - arc_f[c];
        float w = 1.0f;
        int j, moved = 0;
        arc_f[c] = to;
        for (j = 1; j < 16; j++) {
            w *= 0.4f;
            if (w < 0.02f)
                break;
            if (c - j >= 0)
                arc_f[c - j] = clamp100f(arc_f[c - j] + d * w);
            if (c + j < 16)
                arc_f[c + j] = clamp100f(arc_f[c + j] + d * w);
        }
        for (j = 0; j < 16; j++) {
            const uint8_t a = (uint8_t)(arc_f[j] + 0.5f);
            moved |= a != wz.arc[j];
            wz.arc[j] = a;
        }
        if (moved) {                   /* (turned past its end, nothing moved: the drawing kept, the shape too) */
            for (j = 0; j < 16; j++)
                arc_drawn[j] = wz.arc[j];
            arc_has = 1, arc_shape = ARC_DRAWN;
        }
        break;
    }
    case PG_ARC * 4 + 0: {             /* SHAPE: a shape, its sixteen heights; left of them, the arc as last drawn */
        int j;
        arc_shape = clampi(arc_shape + (e > 0 ? 1 : -1), arc_has ? ARC_DRAWN : 0, WZ_NARC - 1);
        if (arc_shape == ARC_DRAWN)
            for (j = 0; j < 16; j++)
                wz.arc[j] = arc_drawn[j];
        else
            wz_arc_shape(wz.arc, arc_shape);
        arc_take();
        break;
    }
    case PG_HOME * 4 + 3: case PG_AUTO * 4 + 3: case PG_ARC * 4 + 3: {
        const int was = wz.mode;
        wz.mode = clampi(wz.mode + (e > 0 ? 1 : -1), 0, WZ_NMODE - 1);
        app_say("MODE", MODE_NAME[wz.mode]);
        if (wz.mode != was)
            stop_held_off();
        break;
    }
    case PG_AUTO * 4 + 0: wz.auto_len = (uint8_t)clampi(wz.auto_len + (e > 0 ? 1 : -1), 0, WZ_NLEN - 1); break;
    case PG_AUTO * 4 + 1: wz.auto_seed = (uint16_t)clampi(wz.auto_seed + spun(e, pace, 16), 0, 999); break;
    case PG_AUTO * 4 + 2: wz.auto_fx = (uint8_t)clampi(wz.auto_fx + spun(e, pace, 4), 0, 100); break;
    case PG_TRIG * 4 + 0:
        tr->len = (uint8_t)clampi(tr->len + spun(e, pace, 4), 1, WZ_STEPS);
        seq_fit();
        wz_touched(ui.track);
        break;
    case PG_TRIG * 4 + 1: {            /* the pattern turned a step later or earlier (its locks with it) */
        int n = tr->len ? tr->len : 16, d = e > 0 ? 1 : n - 1, i, l;
        wz_step_t tmp[WZ_STEPS];
        uint8_t lt[WZ_STEPS];
        for (i = 0; i < n; i++)
            tmp[i] = tr->step[i];
        for (i = 0; i < n; i++)
            tr->step[(i + d) % n] = tmp[i];
        for (l = 0; l < WZ_NLOCK; l++) {
            for (i = 0; i < n; i++)
                lt[i] = tr->lock[l][i];
            for (i = 0; i < n; i++)
                tr->lock[l][(i + d) % n] = lt[i];
        }
        wz_touched(ui.track);
        break;
    }
    case PG_TRIG * 4 + 2: tr->late = (uint8_t)clampi(tr->late + spun(e, pace, 4), 0, 50); break;
    case PG_TRIG * 4 + 3: case PG_GLO * 4 + 3:
        sel_song()->swing = (uint8_t)clampi(sel_song()->swing + spun(e, pace, 4), 0, 100);
        break;
    case PG_STEP * 4 + 0:
        st->v = (uint8_t)((st->v & WZ_ON) | clampi((st->v & 127) + spun(e, pace, 4) * 2, 1, 127));
        wz_touched(ui.track);
        break;
    case PG_STEP * 4 + 1: st->chance = (uint8_t)clampi(st->chance + spun(e, pace, 4) * 2, 0, 100); break;
    case PG_STEP * 4 + 2: st->ratchet = (uint8_t)clampi((st->ratchet ? st->ratchet : 1) + (e > 0 ? 1 : -1), 1, 4); break;
    case PG_STEP * 4 + 3: st->note = (int8_t)clampi(st->note + spun(e, pace, 4), -24, 24); break;
    case PG_LOCK * 4 + 0: case PG_LOCK * 4 + 1: case PG_LOCK * 4 + 2: case PG_LOCK * 4 + 3:
    case PG_LOCK2 * 4 + 0: case PG_LOCK2 * 4 + 1: case PG_LOCK2 * 4 + 2: case PG_LOCK2 * 4 + 3:
    case PG_LOCK3 * 4 + 0: case PG_LOCK3 * 4 + 1: case PG_LOCK3 * 4 + 2: case PG_LOCK3 * 4 + 3:
    case PG_LOCK4 * 4 + 0: case PG_LOCK4 * 4 + 1: case PG_LOCK4 * 4 + 2: case PG_LOCK4 * 4 + 3:
        lock_turn(lock_lane(page), k, e, pace);
        break;
    case PG_MASTER * 4 + 0: case PG_MASTER * 4 + 1: case PG_MASTER * 4 + 2: case PG_MASTER * 4 + 3:
        wz.mst[k] = (uint8_t)clampi(wz.mst[k] + spun(e, pace, 4), 0, 100);
        break;
    case PG_FX * 4 + 0: wz.fxk[0] = (uint8_t)echo_step(wz.fxk[0], e > 0 ? 1 : -1); break;
    case PG_FX * 4 + 1: case PG_FX * 4 + 2: case PG_FX * 4 + 3:
    case PG_REVERB * 4 + 0: case PG_REVERB * 4 + 1: case PG_REVERB * 4 + 2: case PG_REVERB * 4 + 3: {
        const int i = FX_K[page == PG_REVERB][k];
        wz.fxk[i] = (uint8_t)clampi(wz.fxk[i] + spun(e, pace, 4), 0, 100);
        break;
    }
    case PG_ARP * 4 + 0: case PG_ARP * 4 + 1: case PG_ARP * 4 + 2: case PG_ARP * 4 + 3:
        if (pitched(ui.track))
            arp_knob(k, e);
        else
            part_knob(k, e);
        break;
    case PG_ARP2 * 4 + 0: case PG_ARP2 * 4 + 1: case PG_ARP2 * 4 + 2: case PG_ARP2 * 4 + 3: part_knob(k, e); break;
    case PG_GLO * 4 + 0:
        if (wz_st.tempo_to > 0.0f)     /* the hands carrying it (a move's glide, the set's last bars): the glide moved
                                        * by as much, where it goes too (the engine's, next block) */
            wz.tempo_nudged = (uint16_t)(wz.tempo_nudged + tempo_spun(e, pace));
        else
            wz.bpm = (float)clampi((int)(wz.bpm * 10.0f + 0.5f) + tempo_spun(e, pace), 600, 1800) * 0.1f;
        break;
    case PG_GLO * 4 + 1: wz.tempo_hold = e > 0; break;   /* (AUTO, HOLD) */
    case PG_GLO * 4 + 2: set.lights = (uint8_t)clampi(set.lights + (e > 0 ? 1 : -1), 0, 2); break;
    default: break;
    }
}

/* ------------------------------------------------------------ the presets --- */
static const char *const STYLE_NAME[WZ_NSTYLE] = {"HYPNOTIC", "DEEP", "HARD GROOVE", "INDUSTRIAL", "ACID", "MINIMAL"};

/* an empty USER slot's song: this style's sounds, every pattern empty but the kick's four, named for its slot */
static void blank_song(wz_song_t *s, int u)
{
    const wz_song_t *c = cur_song();
    int t, i, k;
    wz_gen(s, c->style, c->root, (int)(wz.bpm * 10.0f + 0.5f), plat_ms() & 0xFFFFu);
    for (t = 0; t < WZ_NTRACK; t++) {
        wz_track_t *tr = &s->tr[t];
        tr->len = 16;
        for (i = 0; i < WZ_STEPS; i++) {
            tr->step[i].v = 100;
            tr->step[i].chance = 100;
            tr->step[i].ratchet = 1;
            tr->step[i].note = 0;
            for (k = 0; k < WZ_NLOCK; k++)
                tr->lock[k][i] = WZ_NOLOCK;
        }
        for (k = 0; k < WZ_NLOCK; k++)
            tr->lock_par[k] = WZ_NOLOCK;
    }
    for (i = 0; i < 16; i += 4)
        s->tr[T_KICK].step[i].v = (uint8_t)(WZ_ON | 120);
    user_title(u, s->name);
}
static void preset_name(int p, char *out)
{
    out[0] = 0;
    if (p == P_BACK) {
        text_cat(out, "BACK ");
        text_cat(out, song_back.name);
    } else if (p < NUSER) {
        user_title(p, out);
        text_cat(out, " ");
        text_cat(out, user_has[p] ? STYLE_NAME[user_style[p]] : "NEW SONG");
    } else {
        int st, k, n;
        preset_at(p, &st, &k, &n);
        song_title(out, st, n, 0);     /* (the name it loads with) */
    }
}
/* the name PRESETS' song p loads with (12 bytes) */
static void preset_title(int p, char *out)
{
    if (p == P_BACK)
        text_cpy(out, song_back.name, 12);
    else if (p < NUSER)
        user_title(p, out);
    else {
        int st, k, n;
        preset_at(p, &st, &k, &n);
        song_title(out, st, n, 0);
    }
}
/* PRESETS' list: on the page from PRESETS' first turn until a key takes its song (list_take), or anything else, or
 * LIST_IDLE_MS of nothing, closes it with nothing taken (list_cancel). SAVE's list closes the same way */
#define LIST_IDLE_MS 5000u
/* PRESETS' song, a key pressed for it, not yet taken (a move under way: taken at its end) */
static int preset_pending(uint32_t now) { (void)now; return ui.preset_shown && !ui.list_open; }
/* PRESETS' map: a song's place from its score, as tools/song_map.py measures it. busy: calm_order's (each track's hits
 * a sixteen steps, ATMOS aside, X 1 x .7 o .35 ? 0.5 r 1; and 0.3 x the DRIVE of the tracks sounding, summed, over all
 * eleven); the drums' hits and the pitched tracks' (LOW LOOP STAB) apart; DRIVE's mean over the tracks sounding
 * (ATMOS's 0: it has none); the sends' (DELAY and REVERB, halved) mean over the tracks sounding by their LEVEL; LOW's
 * hits; the tracks sounding, a bit each */
typedef struct {
    float busy, drums, pitched, drive, space, low;
    unsigned parts;
} score_t;
static void score_of(const wz_song_t *s, score_t *o)   /* s NULL: the song as it plays (each track from where it plays) */
{
    int t, i, on = 0;
    float dsum = 0.0f, lsum = 0.0f, ssum = 0.0f;
    o->busy = o->drums = o->pitched = o->low = 0.0f;
    o->parts = 0;
    for (t = 0; t < WZ_NTRACK; t++) {
        const wz_track_t *tr = s ? &s->tr[t] : trk(t);
        const int n = tr->len < 1 ? 1 : tr->len > WZ_STEPS ? WZ_STEPS : tr->len, dp = wz_drive_par(t);
        int w = 0, any = 0;
        float h;
        for (i = 0; i < n; i++) {
            const wz_step_t *st = &tr->step[i];
            const int v = st->v & 127;
            if (!(st->v & WZ_ON))
                continue;
            any = 1;               /* (in twentieths) */
            w += st->chance < 100 ? 10 : st->ratchet > 1 ? 20 : v >= 105 ? 20 : v >= 80 ? 14 : 7;
        }
        h = (float)w * 16.0f / (20.0f * (float)n);
        if (t == T_LOW)
            o->low = h;
        if (t == T_LOW || t == T_LOOP || t == T_STAB)
            o->pitched += h;
        else if (t != T_ATMOS)
            o->drums += h;
        if (any) {
            on++;
            o->parts |= 1u << t;
            if (dp >= 0)
                dsum += (float)tr->par[dp];
            lsum += (float)tr->par[P_LEVEL];
            ssum += (float)tr->par[P_LEVEL] * (float)(tr->par[P_ECHO] + tr->par[P_REVERB]) * 0.5f;
        }
    }
    o->busy = o->drums + o->pitched + 0.3f * dsum / (float)WZ_NTRACK;
    o->drive = on ? dsum / (float)on : 0.0f;
    o->space = lsum > 0.0f ? ssum / lsum : 0.0f;
}
/* a song's place as the map draws it: busy x10, the pitched share of the hits (%), DRIVE, its tempo x10 (and the
 * tempo now, x10: TEMPO's middle), the key, SWING, the sends, LOW's hits x10, the tracks sounding */
typedef struct {
    uint16_t busy10, bpm10, tempo10, parts;
    uint8_t share, drive, root, scale, swing, space, low10;
} place_t;
static void place_of(const wz_song_t *s, place_t *pl)   /* s NULL: the song as it plays, at its own tempo, and the
                                                         * tempo now the header's */
{
    const wz_song_t *k = s ? s : cur_song();
    score_t o;
    float hits;
    score_of(s, &o);
    hits = o.drums + o.pitched;
    pl->busy10 = (uint16_t)(o.busy * 10.0f + 0.5f);
    pl->share = (uint8_t)(hits > 0.0f ? o.pitched * 100.0f / hits + 0.5f : 0.0f);
    pl->drive = (uint8_t)(o.drive + 0.5f);
    pl->bpm10 = k->bpm10;
    pl->tempo10 = s ? s->bpm10 : (uint16_t)(wz_st.bpm_now * 10.0f + 0.5f);
    pl->root = (uint8_t)(k->root % 12u);
    pl->scale = k->scale;
    pl->swing = k->swing;
    pl->space = (uint8_t)(o.space + 0.5f);
    pl->low10 = (uint8_t)(o.low * 10.0f + 0.5f);
    pl->parts = (uint16_t)o.parts;
}
static place_t map_base;           /* the map's middle: the song as it plays (each frame the list shows, map_frame) */
/* PRESETS turned to song p: its name said, on the list */
static void preset_turn(int p, uint32_t now)
{
    char t[24];
    if (!ui.list_open) {               /* (as it was, for the list closed untaken) */
        ui.list_open = 1;
        ui.list_from = ui.preset;
        ui.list_had = ui.preset_shown;
        place_of(0, &map_base);        /* (the map's middle: the song as it plays, from now on each frame) */
    }
    ui.preset = p;
    ui.list_at = now;
    preset_name(p, t);
    app_say("SONG", t);
}
/* a key on PRESETS' list: its song taken (input: at once, or at a move's end) */
static void list_take(void)
{
    if (!ui.list_open)
        return;
    if (!ui.list_had)                  /* (the song before, for HOME to go back to while it waits) */
        ui.preset_from = ui.list_from;
    ui.list_open = 0;
    ui.preset_shown = 1;
}
/* PRESETS' list closed, nothing taken: PRESETS where it was (a song waiting before goes on waiting) */
static void list_cancel(void)
{
    ui.list_open = 0;
    ui.preset = ui.list_from;
    ui.preset_shown = ui.list_had;
    app_say("PRESETS", "CANCELLED");
}
/* PRESETS' song waiting for a move left before it is taken (HOME): the song playing goes on, PRESETS where it was */
static void preset_cancel(void)
{
    ui.preset = ui.preset_from;
    ui.preset_shown = 0;
    app_say("NEXT", "CANCELLED");
}
/* the list's row p found (a preset made or a saved song read: one a frame). 1 work done */
static int rinfo_fill(int p)
{
    const wz_song_t *s = &song_io;
    place_t pl;
    if (p < 0 || p >= NPRESET || rinfo[p].ok)
        return 0;
    if (p < NUSER && (!user_has[p] || user_load(p, &song_io) != 0)) {
        rinfo[p].ok = 2;
        return user_has[p];
    }
    if (p >= NUSER)
        gen_preset(&song_io, p);
    place_of(s, &pl);
    rinfo[p].root = pl.root;
    rinfo[p].scale = pl.scale;
    rinfo[p].bpm10 = pl.bpm10;
    rinfo[p].busy10 = pl.busy10;
    rinfo[p].share = pl.share;
    rinfo[p].drive = pl.drive;
    rinfo[p].swing = pl.swing;
    rinfo[p].space = pl.space;
    rinfo[p].low10 = pl.low10;
    rinfo[p].parts = pl.parts;
    rinfo[p].ok = 1;
    return 1;
}
/* while the list shows (or SAVE's): its rows not yet found, the chosen one first, then outward (one a frame) */
static void list_fill(uint32_t now)
{
    int d;
    (void)now;
    if (ui.save_open) {                /* (SAVE's list: the USER slots) */
        for (d = 0; d < NUSER; d++)
            if (rinfo_fill(d))
                return;
        return;
    }
    if (!ui.list_open)
        return;
    for (d = 0; d <= 12; d++)
        if (rinfo_fill(ui.preset + (d & 1 ? (d + 1) / 2 : -(d / 2))))
            return;
    for (d = 0; d < NPRESET; d++)      /* (then the rest, for the map's dots) */
        if (rinfo_fill(d))
            return;
}

/* the song as it plays (each track from where it plays), kept for PRESETS' BACK */
static void back_keep(void)
{
    int t;
    song_back = *cur_song();
    for (t = 0; t < WZ_NTRACK; t++)
        song_back.tr[t] = trk(t)[0];
    song_back.bpm10 = (uint16_t)(wz.bpm * 10.0f + 0.5f);
    song_back.name[11] = 0;
    back_has = 1;
}

/* PRESETS' song: playing, into the slot no track plays and moved to from the next phrase; stopped, in place. The
 * song it replaces kept as BACK. 1 taken, 0 nothing there, -1 not now (a move under way) */
static int preset_take(int p)
{
    int slot, t;
    wz_song_t *s;
    if (p == P_BACK && !back_has)
        return 0;
    if (wz.playing && wz_want_song)
        return -1;
    if (p >= 0 && p < NUSER && user_has[p] && user_load(p, &song_io) != 0)
        return 0;                      /* (read first: a song that cannot be read leaves the one waiting as it was) */
    if (wz.playing) {
        wz_song_unready();             /* (a song waiting there: no move to it while it is written) */
        slot = wz_free_slot();
        if (slot < 0)
            return -1;
    } else
        slot = wz_src[T_KICK] & 1;
    if (p == P_BACK)
        song_io = song_back;
    else if (p < NUSER && !user_has[p])
        blank_song(&song_io, p);
    back_keep();
    if (!wz.playing)
        for (t = 0; t < WZ_NTRACK; t++)
            wz_src[t] = (uint8_t)slot;
    s = &wz_song[slot];
    song_gen[slot]++;
    if (p < NUSER)                     /* (BACK too) */
        *s = song_io;
    else
        gen_preset(s, p);
    if (wz.playing)
        wz_song_ready();
    if (!wz.playing && !wz.tempo_hold) /* (playing: FLOW's and AUTO's move glides to it, MANUAL keeps the tempo; HOLD:
                                        * the tempo as it is) */
        wz.bpm = (float)s->bpm10 * 0.1f;
    return 1;
}

/* SAVE's list: the eight USER slots, the one to save into chosen with PRESETS. It opens on the slot the song playing
 * was saved as (USER-3: its name), else the first empty one, else USER-1. SAVE again saves there (held, the slot
 * cleared); anything else, or LIST_IDLE_MS of nothing, closes it, nothing saved */
static void save_say(void)
{
    char t[12];
    user_title(ui.save_slot, t);
    app_say(user_has[ui.save_slot] ? "OVERWRITE" : "SAVE TO", t);
}
static void save_open(void)
{
    const char *n = cur_song()->name;
    int u = -1, i;
    if (n[0] == 'U' && n[1] == 'S' && n[4] == '-' && n[5] >= '1' && n[5] < '1' + NUSER && !n[6])
        u = n[5] - '1';
    for (i = 0; i < NUSER && u < 0; i++)
        if (!user_has[i])
            u = i;
    ui.save_slot = u < 0 ? 0 : u;
    ui.save_open = ui.save_fresh = 1;
    ui.save_at = plat_ms();
    save_say();
}
/* SAVE's list closed by anything else (a button, a key, a knob) or left alone: nothing saved */
static void save_cancel(void)
{
    ui.save_open = 0;
    app_say("SAVE", "CANCELLED");
}
/* a list on the page (PRESETS' or SAVE's) closed, nothing done: 1 there was one */
static int lists_close(void)
{
    if (ui.list_open)
        list_cancel();
    else if (ui.save_open)
        save_cancel();
    else
        return 0;
    return 1;
}

/* the song as it plays into USER slot u, named for it */
static void save_song(int u)
{
    int i;
    char t[12];
    if (backup_busy())
        return;
    song_io = *cur_song();
    for (i = 0; i < WZ_NTRACK; i++)    /* (the parts mid-move: each from where it plays) */
        song_io.tr[i] = trk(i)[0];
    song_io.bpm10 = (uint16_t)(wz.bpm * 10.0f + 0.5f);
    song_io.ver = WZ_SONG_VER;
    for (i = 0; i < 12; i++)
        song_io.name[i] = 0;
    user_title(u, song_io.name);
    user_title(u, t);
    if (user_save(u, &song_io) == 0) {
        for (i = 0; i < 12; i++)
            cur_song()->name[i] = song_io.name[i];
        user_scan();
        app_say("SAVED", t);
        ui.preset = u;                 /* (PRESETS on from there) */
    } else
        app_say("SAVE FAILED", t);
}

/* USER slot u emptied (its song playing goes on, its name kept: saved again, it is back) */
static void user_clear(int u)
{
    char t[12];
    if (backup_busy())
        return;
    user_title(u, t);
    if (!user_has[u]) {
        app_say(t, "EMPTY");
        return;
    }
    if (plat_store_save((uint32_t)(OBJ_SONG0 + 2 * u), &song_io, 0) == 0) {   /* (an empty object: none) */
        plat_store_save((uint32_t)(OBJ_SONG0 + 2 * u + 1), &song_io, 0);
        user_scan();
        app_say("CLEARED", t);
    } else
        app_say("CLEAR FAILED", t);
}

/* GLO's SAVE held: the settings as a new FM-1 has them, now and at the next start (the song playing as it is) */
static void settings_reset(void)
{
    const int was = wz.mode;
    int i;
    if (backup_busy())
        return;
    wz_settings_defaults();
    for (i = 0; i < 16; i++)
        arc_drawn[i] = 0;
    arc_has = 0, arc_shape = ARC_ARC;
    arc_take();
    set.lights = 1;
    settings_take();
    set.preset = NUSER;                /* (MIN-01) */
    if (wz.mode != was)
        stop_held_off();
    app_say("SETTINGS", plat_store_save(OBJ_SETTINGS, &set, sizeof set) == 0 ? "RESET" : "FAILED");
}

/* --------------------------------------------------------------- the keys --- */
static const uint8_t WK[16] = PLAT_WHITE_KEYS;
static const uint8_t BK[11] = PLAT_BLACK_KEYS;

/* SEQ's window and chosen step kept together inside the selected track: the window within its length, the step in the
 * window (moved to the same place in it, as moving the window does), so the knobs never work on a step not shown. After
 * anything that moves one of them or changes the length (a track switch, a song loaded or moved to, ARP, REC), and each
 * frame */
static void seq_fit(void)
{
    int len = part_len(sel_tr()), n = (len + 15) / 16, w = clampi(ui.win[ui.track], 0, n - 1), st;
    if (ui.sound_step > len)           /* (the track shorter now: its last step) */
        ui.sound_step = len;
    ui.win[ui.track] = w;
    st = ui.step / 16 == w && ui.step < len ? ui.step : clampi(w * 16 + ui.step % 16, 0, len - 1);
    if (st != ui.step)
        ui.step = st, ui.step_keyed = 0;   /* (a step no key chose here: its key chooses it first) */
}

static void select_track(int t)
{
    ui.track = (t % WZ_NTRACK + WZ_NTRACK) % WZ_NTRACK;
    ui.sound_step = 0;
    lfill.shape = LF_NONE;
    if (ui.page == PG_ARP2 && !pitched(ui.track))   /* (a drum has one ARP page, its rhythm: there, and back to
                                                       * ARP 2 on the next pitched track) */
        ui.page = PG_ARP, ui.arp_fell = 1;
    else if (ui.page == PG_ARP && ui.arp_fell && pitched(ui.track))
        ui.page = PG_ARP2, ui.arp_fell = 0;
    seq_fit();
}

static void audition(int white, int vel)
{
    int8_t sc[7];
    int d = white - 7, o = 0;
    wz_scale_notes(sel_song()->scale, sc);
    while (d < 0)
        d += 7, o -= 12;
    while (d >= 7)
        d -= 7, o += 12;
    wz.audition_track = (uint8_t)ui.track;
    wz.audition_vel = (uint8_t)vel;
    wz.audition = (int8_t)(1 + 12 + sc[d] + o);
}

/* TRIG's white key w (and the sound pages', ARP's): the window's step on or off, as loud as it was struck,
 * and SEQ's step with it (choose: not on a sound page with a step chosen, the knobs' step kept); REC writing this
 * track: a hit on the step playing */
static void trig_key(int w, int vel, int choose)
{
    wz_track_t *tr = sel_tr();
    int idx = ui.win[ui.track] * 16 + w;
    if (rec.state == 2 && wz.playing && rec.track == ui.track) {
        idx = wz_st.pos[ui.track];
        tr->step[idx].v = (uint8_t)(WZ_ON | clampi(vel, 20, 127));
        if (noted(ui.track)) {         /* (a pitched one: the key's note, as the keys play it) */
            audition(w, vel);
            tr->step[idx].note = (int8_t)(wz.audition - 1 - 12);
        } else
            audition(7, vel);
        wz_touched(ui.track);
    } else if (idx < tr->len) {
        tr->step[idx].v ^= WZ_ON;
        if (tr->step[idx].v & WZ_ON)
            tr->step[idx].v = (uint8_t)(WZ_ON | clampi(vel, 20, 127));
        if (choose)
            ui.step = idx;
        wz_touched(ui.track);
    }
}

static void key_down(uint32_t key, int vel)
{
    int w = -1, b = -1, i;
    for (i = 0; i < 16; i++)
        if (WK[i] == key)
            w = i;
    for (i = 0; i < 11; i++)
        if (BK[i] == key)
            b = i;
    if (b >= 0) {
        if (PAGE_BTN[ui.page] == B_FX || (ui.page == PG_MIX && b == ui.track)) {   /* FX's pages:
                                                                            * the tracks muted and back; MIX: the
                                                                            * selected one's (a key selects) */
            wz.mute ^= 1u << b;
            app_say(wz_track_name(b), wz.mute >> b & 1u ? "MUTED" : wz_st.amute >> b & 1u ? "ON, WALZWERK HAS IT OUT" : "ON");
        } else {
            select_track(b);
            app_say("TRACK", wz_track_name(b));
        }
        return;
    }
    if (w < 0)
        return;
    switch (ui.page) {
    case PG_HOME: {
        static const uint8_t CUE[4] = {CUE_FILL, CUE_BREAK, CUE_DROP, CUE_NEXT};
        static const char *const CN[4] = {"FILL", "BREAK", "DROP", "NEXT"};
        if (w < 4) {
            wz.cue = CUE[w];
            app_say("CUE", CN[w]);
            stop_held_off();
        }
        break;
    }
    case PG_TRIG:
    case PG_EDIT1: case PG_EDIT2: case PG_ENV: case PG_ENV2: case PG_ENV3: case PG_LFO: case PG_LFO2: case PG_MIX:
    case PG_ARP: case PG_ARP2:
        trig_key(w, vel, !(sound_page(ui.page) && ui.sound_step));
        break;
    case PG_LOCK: case PG_LOCK2: case PG_LOCK3: case PG_LOCK4:
        lock_key(lock_lane(ui.page), ui.win[ui.track] * 16 + w);
        break;
    case PG_STEP: {                    /* a step chosen; the chosen one's key again: on or off */
        wz_track_t *tr = sel_tr();
        int idx = ui.win[ui.track] * 16 + w;
        if (idx < tr->len) {
            if (ui.page == PG_STEP && idx == ui.step && ui.step_keyed == ui.track + 1) {
                tr->step[idx].v ^= WZ_ON;
                if (tr->step[idx].v & WZ_ON)
                    tr->step[idx].v = (uint8_t)(WZ_ON | clampi(vel, 20, 127));
                wz_touched(ui.track);
            }
            ui.step = idx;
            if (ui.page == PG_STEP)
                ui.step_keyed = ui.track + 1;
        }
        break;
    }
    case PG_ARC:                       /* a column: its sixteenth of the set */
        ui.arc_col = w;
        break;
    case PG_FX: case PG_REVERB: case PG_MASTER:
        if (ui.btn & (1u << B_FX)) {   /* the FX button held: the effect kept on, or let go */
            ui.fx_keyed = 1;
            wz.fx_latch ^= 1u << w;
            ui.unkept &= ~(1u << w);
            app_say(wz_fx_name(w), wz.fx_latch >> w & 1u ? "KEPT" : "OFF");
        } else {
            if (wz.fx_latch >> w & 1u) {   /* (a kept one pressed alone: it is held now, and stops with the key) */
                wz.fx_latch &= ~(1u << w);
                ui.unkept |= 1u << w;
                app_say(wz_fx_name(w), "HELD");
            }
            wz.fx_held |= 1u << w;
        }
        break;
    default: break;
    }
}

static void key_up(uint32_t key)
{
    int i;
    for (i = 0; i < 16; i++)
        if (WK[i] == key && PAGE_BTN[ui.page] == B_FX) {
            wz.fx_held &= ~(1u << i);
            if (ui.unkept >> i & 1u) {  /* (a kept one let go: off now) */
                ui.unkept &= ~(1u << i);
                app_say(wz_fx_name(i), "OFF");
            }
        }
}

/* ------------------------------------------------------------ the buttons --- */
static void page_to(int p)             /* (a new page: no value white from the last one's knobs) */
{
    int k;
    ui.page = p;
    ui.arp_fell = 0;
    ui.sound_step = 0;
    lfill.shape = LF_NONE;             /* (LOCK's pour kept as it is) */
    if (lock_lane(p) >= 0)
        ui.lane = lock_lane(p);
    for (k = 0; k < 4; k++)
        ui.turned_at[k] = plat_ms() - 1000u;
}

static int page_here(int p, int b)    /* a page of button b, for the selected track (ARP 2: a pitched one's) */
{
    return PAGE_BTN[p] == b && (p != PG_ARP2 || pitched(ui.track));
}

/* the button's page after (d 1) or before (d -1) page cur, round the ends; cur itself when it is the one */
static int page_next(int cur, int d)
{
    const int b = PAGE_BTN[cur], o = page_ord(cur);
    int p, best = cur, wrap = cur;
    for (p = 0; p < NPAGE; p++) {
        int q;
        if (p == cur || !page_here(p, b))
            continue;
        q = page_ord(p);
        if (d > 0 ? q > o && (best == cur || q < page_ord(best)) : q < o && (best == cur || q > page_ord(best)))
            best = p;
        if (d > 0 ? wrap == cur || q < page_ord(wrap) : wrap == cur || q > page_ord(wrap))
            wrap = p;
    }
    return best != cur ? best : wrap;
}
static void goto_button(int b)
{
    int p, first = -1, cur = ui.page;
    if (PAGE_BTN[cur] == b)            /* again: its next page */
        first = page_next(cur, 1);
    for (p = 0; p < NPAGE; p++)        /* (else its first) */
        if (page_here(p, b) && (first < 0 || (PAGE_BTN[cur] != b && page_ord(p) < page_ord(first))))
            first = p;
    if (first >= 0 && first != cur) {
        if (PAGE_BTN[cur] == B_FX && b != B_FX)   /* (leaving FX and MASTER: the held effects let go; the kept ones
                                                    * stay) */
            wz.fx_held = 0, ui.unkept = 0;
        page_to(first);
        if (ann_on())
            ann_say(PAGE_NAME[first], 0, ANN_NOW);
    }
}

/* a page about SEQ's window: SEQ's three, and ARP's (the notes, a rhythm's bars) */
static int windowed(void)
{
    return ui.page == PG_TRIG || ui.page == PG_STEP || lock_lane(ui.page) >= 0 || ui.page == PG_ARP ||
           ui.page == PG_ARP2;
}

static void win_step(int d)            /* SELECT on TRIG and ARP's pages: the window of sixteen steps */
{
    int n = (part_len(sel_tr()) + 15) / 16;
    ui.win[ui.track] = clampi(ui.win[ui.track] + d, 0, n - 1);
    seq_fit();
}

static void page_step(int d)           /* OCT-/+: the button's other pages, on every page, round the ends */
{
    const int p = page_next(ui.page, d);
    if (p != ui.page) {                /* (a button of one page: nothing) */
        page_to(p);
        if (ann_on())
            ann_say(PAGE_NAME[p], 0, ANN_NOW);
    }
}

static void button_down(int b)
{
    if (b == B_HOME && ui.preset_shown) {   /* PRESETS' song waiting for a move: left, and HOME (from AUTO and AUTO
                                             * ARC too; on HOME, it stays) */
        preset_cancel();
        if (PAGE_BTN[ui.page] != B_HOME)
            goto_button(B_HOME);
        else if (ui.page != PG_HOME) {
            page_to(PG_HOME);
            if (ann_on())
                ann_say(PAGE_NAME[PG_HOME], 0, ANN_NOW);
        }
        return;
    }
    switch (b) {
    case B_PLAY:
        wz.stir = wz.stir * 2654435761u + plat_ms();   /* (a human's timing: the only thing that differs at boot) */
        if (!wz.playing) {             /* PLAY at once; STOP waits to know a tap from a hold (input, button_up) */
            wz.stop_beat = wz.stop_phrase = 0;
            wz.playing = 1;
            ui.load_max = 0;
            app_say("PLAY", "");
        } else
            ui.play_wait = 1;
        break;
    case B_OCTDN: page_step(-1); break;
    case B_OCTUP: page_step(1); break;
    case B_REC:                        /* (tapped: REC, on its release; held: locks off, the frame, once held a moment) */
        ui.rec_wait = 1;
        break;
    case B_SAVE:                       /* (GLO's, SAVE's list's: tapped, on its release; held, the frame) */
        if (ui.page != PG_GLO && !ui.save_open)
            save_open();
        else
            ui.save_wait = 1;
        break;
    default:
        if (b == B_FX && PAGE_BTN[ui.page] == B_FX)   /* (on FX or MASTER: the other on its release, unless a key
                                                       * was kept meanwhile) */
            ui.fx_wait = 1, ui.fx_keyed = 0;
        else
            goto_button(b);
        break;
    }
}

static void button_up(int b)
{
    if (b == B_FX) {
        if (ui.fx_wait && !ui.fx_keyed && PAGE_BTN[ui.page] == B_FX)
            goto_button(B_FX);
        ui.fx_wait = 0;
        return;
    }
    if (b == B_PLAY) {                 /* tapped while it plays: STOP at the next beat (sooner than a phrase's end
                                        * asked), or tapped again while it waits, at once */
        if (ui.play_wait && wz.playing) {
            if (!wz.stop_beat)
                wz.stop_beat = 1, wz.stop_phrase = 0;
            else
                wz.stop_beat = 0, wz.playing = 0;
            app_say("STOP", "");
        }
        ui.play_wait = 0;
        return;
    }
    if (b == B_SAVE) {
        int wait = ui.save_wait;       /* (held: already done, nothing on its release) */
        ui.save_wait = 0;
        if (ui.save_fresh)             /* (the press that opened SAVE's list) */
            ui.save_fresh = 0;
        else if (!wait)
            ;
        else if (ui.save_open) {       /* SAVE's list: the song saved in the slot chosen */
            ui.save_open = 0;
            save_song(ui.save_slot);
        } else if (ui.page == PG_GLO && !backup_busy()) {   /* GLO: the settings kept */
            settings_take();
            set.preset = (uint8_t)(ui.preset >= 0 ? ui.preset : NUSER);
            app_say("SETTINGS", plat_store_save(OBJ_SETTINGS, &set, sizeof set) == 0 ? "SAVED" : "FAILED");
        }
        return;
    }
    if (b != B_REC || !ui.rec_wait)    /* (held: the locks already gone, nothing on its release) */
        return;
    ui.rec_wait = 0;
    if (rec.state) {
        rec.state = 0;
        app_say("REC", "OFF");
    } else {
        int p;
        rec.state = 1;
        ui.sound_step = 0;             /* (ALL: the knobs feed the recording) */
        rec.track = ui.track;
        rec.last_s16 = wz_st.s16;
        for (p = 0; p < WZ_NPAR; p++)
            rec.lane_of[p] = 0;
        app_say("REC", "NEXT BAR");
    }
}

static uint32_t in_events;             /* (a key or button pressed, a knob turned: the intro ends) */
static int intro_on;                   /* (the boot's intro playing: what ends it does nothing else) */
static uint32_t in_eaten_k, in_eaten_b;   /* (keys and buttons pressed in the intro or on a list: let go, nothing
                                          * either) */
/* a knob turned while a list shows: the list closed, and the rest of that turn eaten too (its notches until it has been
 * still KNOB_EAT_MS), so the turn changes nothing. 1 eaten */
#define KNOB_EAT_MS 300u
static uint32_t knob_eat[NE];
static int knob_closes(int en, uint32_t now)
{
    if ((int32_t)(knob_eat[en] - now) > 0 || lists_close()) {
        knob_eat[en] = now + KNOB_EAT_MS;
        return 1;
    }
    return 0;
}
static void input(void)
{
    uint32_t btn = plat_buttons(), k, now = plat_ms(), keys;
    int32_t e;
    touch_poll();                      /* the sensed keys' presses and velocities */
    keys = touch_keys();
    in_events += (keys & ~ui.keys) || (btn & ~ui.btn);
    if (intro_on) {                    /* (the intro: a touch counted, kept from the page; the knobs' turns too) */
        in_eaten_k = (in_eaten_k | (keys & ~ui.keys)) & keys;
        in_eaten_b = (in_eaten_b | (btn & ~ui.btn)) & btn;
        ui.keys = keys, ui.btn = btn;
        for (k = 0; k < NE; k++)
            if (plat_enc((int)k) != 0)
                in_events++;
        return;
    }
    for (k = 0; k < NKEYS; k++) {
        uint32_t bit = 1u << k;
        if ((keys & bit) && !(ui.keys & bit)) {
            uint8_t v = touch_vel(k);
            if (ui.list_open || ui.save_open) {   /* a list: PRESETS' song taken, SAVE's closed; the key nothing
                                                   * else (its release neither) */
                if (ui.list_open)
                    list_take();
                else
                    save_cancel();
                in_eaten_k |= bit;
            } else
                key_down(k, v ? v : 100);
        } else if (!(keys & bit) && (ui.keys & bit)) {
            if (in_eaten_k & bit)
                in_eaten_k &= ~bit;
            else
                key_up(k);
        }
    }
    ui.keys = keys;
    for (k = 0; k < NB; k++) {
        uint32_t bit = 1u << k;
        if ((btn & bit) && !(ui.btn & bit)) {
            ui.btn_at[k] = now;
            if (ui.list_open || (ui.save_open && k != B_SAVE)) {   /* a list closed, the button nothing else */
                lists_close();
                in_eaten_b |= bit;
            } else
                button_down((int)k);
        } else if (!(btn & bit) && (ui.btn & bit)) {
            if (in_eaten_b & bit)
                in_eaten_b &= ~bit;
            else
                button_up((int)k);
        }
    }
    ui.btn = btn;
    if (ui.play_wait && (btn >> B_PLAY & 1u) && now - ui.btn_at[B_PLAY] >= 700u) {
        ui.play_wait = 0;              /* PLAY held: STOP where the phrase ends (held again: not) */
        if (wz.stop_phrase) {
            wz.stop_phrase = 0;
            app_say("STOP", "CANCELLED");
        } else if (wz.playing) {
            wz.stop_phrase = 1, wz.stop_beat = 0;
            app_say("STOP", "AT THE PHRASE'S END");
        }
    }
    if (ui.save_wait && (btn >> B_SAVE & 1u) && now - ui.btn_at[B_SAVE] >= 700u) {
        ui.save_wait = 0;              /* SAVE held: its list closed and the slot cleared; on GLO, the settings as new
                                        * (the list closed meanwhile, off GLO: nothing) */
        if (ui.save_open) {
            ui.save_open = 0;
            user_clear(ui.save_slot);
        } else if (ui.page == PG_GLO)
            settings_reset();
    }
    if (ui.rec_wait && (btn >> B_REC & 1u) && now - ui.btn_at[B_REC] >= 700u) {
        ui.rec_wait = 0;               /* REC held: a step chosen on a sound page, its locks of this page's values gone;
                                        * else the selected track's locks */
        if (sound_page(ui.page) && ui.sound_step)
            step_unlock();
        else {
            wz_track_t *tr = sel_tr();
            int i;
            for (k = 0; k < WZ_NLOCK; k++) {
                tr->lock_par[k] = WZ_NOLOCK;
                for (i = 0; i < WZ_STEPS; i++)
                    tr->lock[k][i] = WZ_NOLOCK;
            }
            app_say(wz_track_name(ui.track), "LOCKS CLEARED");
        }
        rec.state = 0;
    }
    for (k = 0; k < 4u; k++)
        if ((e = plat_enc(EN_K1 + (int)k)) != 0) {
            in_events++;
            if (!knob_closes(EN_K1 + (int)k, now))   /* (a list: closed, the turn nothing else) */
                knob_turn((int)k, (int)e);
        }
    if ((e = plat_enc(EN_ALGO)) != 0 && ++in_events && !knob_closes(EN_ALGO, now)) {
        select_track(ui.track + (int)e);
        app_say("TRACK", wz_track_name(ui.track));
    }
    if ((e = plat_enc(EN_SELECT)) != 0 && ++in_events && !knob_closes(EN_SELECT, now)) {
        if (ui.page == PG_STEP || lock_lane(ui.page) >= 0) {   /* along the sequence: the step, the window with it */
            ui.step = clampi(ui.step + spun((int)e, spin_pace(SPIN_SELECT, (int)e, 0), 4), 0, part_len(sel_tr()) - 1);
            ui.win[ui.track] = ui.step / 16;
            ui.step_keyed = 0;         /* (a step SELECT chose: its key chooses it first, then switches it; on LOCK
                                        * a locked one's value VALUE's: lock_value) */
        } else if (ui.page == PG_TRIG || ui.page == PG_ARP || ui.page == PG_ARP2)   /* (the step along) */
            win_step((int)e);
        else if (sound_page(ui.page)) {   /* the step the knobs lock, the window with it (0: ALL, the track; from it,
                                           * the window's first step) */
            const int d = spun((int)e, spin_pace(SPIN_SELECT, (int)e, 0), 4);
            ui.sound_step = clampi((ui.sound_step ? ui.sound_step : d > 0 ? ui.win[ui.track] * 16 : 0) + d, 0,
                                   part_len(sel_tr()));
            if (ui.sound_step) {
                ui.step = ui.sound_step - 1;
                ui.win[ui.track] = ui.step / 16;
                ui.step_keyed = 0;
            }
        } else if (ui.page == PG_ARC)  /* along the set: the column, as the white keys choose it */
            ui.arc_col = clampi(ui.arc_col + spun((int)e, spin_pace(SPIN_SELECT, (int)e, 0), 4), 0, 15);
    }
    if ((e = plat_enc(EN_PRESET)) != 0 && ++in_events) {
        if (ui.save_open) {            /* SAVE's list: the slot (no song taken) */
            const int u = clampi(ui.save_slot + (int)e, 0, NUSER - 1);
            ui.save_at = now;
            if (u != ui.save_slot) {
                ui.save_slot = u;
                save_say();
            }
        } else
            preset_turn(clampi(ui.preset + spun((int)e, spin_pace(SPIN_PRESET, (int)e, 0), 8),
                               back_has ? P_BACK : 0, NPRESET - 1), now);
    }
    if (ui.list_open && now - ui.list_at > LIST_IDLE_MS)   /* a list left alone: closed, nothing done */
        list_cancel();
    if (ui.save_open && now - ui.save_at > LIST_IDLE_MS)
        save_cancel();
    if (ui.preset_shown && !ui.list_open) {   /* PRESETS' song, a key pressed for it: taken (or at a move's end) */
        int r = preset_take(ui.preset);
        if (r >= 0)
            ui.preset_shown = 0;
        if (r > 0 && ui.preset >= 0 && ui.preset < NUSER && !user_has[ui.preset])
            app_say("NEW SONG", wz.playing ? "FROM THE PHRASE" : "READY");
        else if (r > 0)
            app_say("NEXT", wz.playing ? "FROM THE PHRASE" : "LOADED");
        if (r > 0)
            stop_held_off();
        else if (r == 0)
            app_say("SONG", "NOT READ");
    }
}
void app_input_only(void) { input(); }

/* ------------------------------------------------------------------ draw --- */
/* look A, "red heat": black and steel, one family of heat colours; a step glows white-hot only as it sounds */
#define C_HOT RGB(255, 240, 190)
#define C_ORANGE RGB(255, 110, 26)
#define C_EMBER RGB(150, 40, 12)
#define C_STEEL RGB(70, 76, 84)
#define C_LANE RGB(24, 27, 30)
#define C_LABEL RGB(172, 178, 186)
#define C_FAINT RGB(46, 50, 56)
#define C_DARK RGB(14, 16, 18)

static uint16_t mix565(uint16_t a, uint16_t b, int t255)   /* a towards b by t/255 */
{
    int ar = a >> 11, ag = (a >> 5) & 63, ab = a & 31, br = b >> 11, bg = (b >> 5) & 63, bb = b & 31;
    t255 = clampi(t255, 0, 255);
    return (uint16_t)(((ar + (br - ar) * t255 / 255) << 11) | ((ag + (bg - ag) * t255 / 255) << 5) |
                      (ab + (bb - ab) * t255 / 255));
}
/* the heat: 0 dark steel .. 255 white-hot, through ember and orange */
static uint16_t heat(int h)
{
    if (h < 96)
        return mix565(C_FAINT, C_EMBER, h * 255 / 96);
    if (h < 176)
        return mix565(C_EMBER, C_ORANGE, (h - 96) * 255 / 80);
    if (h < 256)
        return mix565(C_ORANGE, C_HOT, (h - 176) * 255 / 80);
    return C_HOT;
}

/* the lanes' ground: a temper colour a group, faintly (low end straw, drums bronze, percussion purple, notes blue) */
static const uint8_t GROUP[WZ_NTRACK] = {0, 0, 1, 1, 1, 1, 2, 2, 3, 3, 3};
static const char *const SHORT[WZ_NTRACK] = {"KI", "LW", "CL", "HH", "OH", "RD", "TM", "MT", "LP", "ST", "AT"};
static const uint16_t TEMPER[4] = {RGB(200, 165, 90), RGB(170, 100, 60), RGB(120, 70, 140), RGB(60, 100, 170)};
static uint16_t lane_ground(int t) { return mix565(C_LANE, TEMPER[GROUP[t]], 30); }
/* HOME's names: the selected one near white (C_HOT whiter), the others a little under C_LABEL, one out (muted, or the hands keeping it out)
 * darker; a lane played thin, a grey line towards ember */
#define C_NAME_SEL RGB(255, 251, 232)
#define C_NAME RGB(150, 155, 163)
#define C_NAME_OUT RGB(54, 58, 65)
#define C_THIN RGB(134, 100, 90)

enum { HOLD_W = 11 };                  /* (the header's padlock and its gap) */
enum { TO_W = 7, TO_GAP = 4 };         /* (the tempo's way: its arrow, the gap before it) */
enum { HEAD_R = 219 };                 /* (the header's right: the tempo ends there, the battery after it) */
/* the battery, standing at the header's right end: three cells from the bottom up (the last one orange, none an orange
 * case), a USB host's power the tip orange; not read yet, nothing */
static void draw_battery(void)
{
    const int b = plat_battery(), x = 224, y = 6;   /* (its foot on the text's baseline: row 19) */
    const uint16_t c = b == 0 ? C_ORANGE : mix565(C_STEEL, C_LABEL, 110);
    int i;
    if (b < 0)
        return;
    cv_rect(x + 2, y, 4, 2, b == 4 ? C_ORANGE : c);   /* (the tip) */
    cv_rect(x, y + 2, 8, 1, c);        /* (the case) */
    cv_rect(x, y + 13, 8, 1, c);
    cv_rect(x, y + 2, 1, 12, c);
    cv_rect(x + 7, y + 2, 1, 12, c);
    for (i = 0; i < 3 && i < (b == 4 ? 3 : b); i++)
        cv_rect(x + 2, y + 10 - i * 3, 4, 2, b == 1 ? C_ORANGE : C_LABEL);
}
enum { SET_LOG = 48 };                 /* (AUTO PLAY's songs so far: set_log) */
static struct { float at[SET_LOG], p; uint32_t laps, sec; uint8_t style[SET_LOG], n, song; } setlog;
/* AUTO PLAY's set, how far: a line along the screen's top, orange to now, a gap where each song came in (endless: the
 * hour) */
static void draw_set_line(void)
{
    const float base = (float)setlog.laps, now = base + wz_st.set_pos;
    int i;
    if (!(wz.mode == MODE_AUTO && wz.playing))
        return;
    cv_rect(0, 0, 240, 2, C_FAINT);
    cv_rect(0, 0, (int32_t)(wz_st.set_pos * 240.0f), 2, C_ORANGE);
    for (i = 1; i < setlog.n; i++)
        if (setlog.at[i] >= base && setlog.at[i] <= now)
            cv_rect((int32_t)((setlog.at[i] - base) * 240.0f), 0, 1, 2, C_BLACK);
}
static void draw_header(uint32_t now)
{
    char t[24], tt[8];
    int32_t x;
    cv_begin(240, 32, C_BLACK);
    if (now < ui.msg_until) {          /* a message: on an ember band, so it reads as passing */
        int big = 18 + text_w(&FONT_B, ui.msg[0]) + text_w(&FONT_B, ui.msg[1]) <= 217;   /* (clear of the battery) */
        cv_rect(0, 2, 240, 27, mix565(C_BLACK, C_EMBER, 80));
        x = cv_text(8, big ? 7 : 8, big ? &FONT_B : &FONT_XS, ui.msg[0], C_HOT);
        cv_text(x + 8, big ? 7 : 8, big ? &FONT_B : &FONT_XS, ui.msg[1], C_ORANGE);
        draw_battery();
    } else {
        const wz_song_t *s, *o;
        int32_t left, rx;              /* (where the left's names end, where the right's mode begins) */
        const int32_t bn = (int32_t)(wz_st.bpm_now + 0.5f), bt = (int32_t)(wz_st.tempo_to + 0.5f);
        int32_t tw = 0;                /* (the tempo's way: its width) */
        head_songs(&s, &o);
        int_text(bn, t);
        if (wz_st.tempo_to > 0.0f && bt != bn) {   /* carried to another tempo: where, small after it */
            int_text(bt, tt);
            tw = TO_GAP + TO_W + 2 + text_w(&FONT_T, tt);
        }
        rx = HEAD_R - tw - text_w(&FONT_B, t) - (wz.tempo_hold ? HOLD_W : 0) - 6 -
             text_w(&FONT_T, rec.state ? "REC" : MODE_NAME[wz.mode]);
        x = cv_text(8, 7, &FONT_B, s->name[0] ? s->name : "WALZWERK", wz.playing ? C_ORANGE : C_LABEL);
        left = x;
        if (o) {                       /* the next song's name, small: coming in (blinking), or dim while it waits for
                                        * the phrase's end; where it goes kept while it is out */
            int lit = head_next_lit();
            x += 6;
            if (lit)
                cv_text(x, 10, &FONT_T, ">", C_LABEL);
            x += text_w(&FONT_T, ">") + 4;
            if (lit)
                cv_text(x, 10, &FONT_T, o->name, wz_st.moving ? C_HOT : mix565(C_STEEL, C_LABEL, 128));
            left = x + text_w(&FONT_T, o->name);
            if (wz_st.moving && preset_pending(now)) {   /* PRESETS' song, waiting for the move's end: dim after it */
                char p[12];
                preset_title(ui.preset, p);
                if (left + 10 + text_w(&FONT_T, ">") + text_w(&FONT_T, p) <= rx - 8) {
                    x = cv_text(left + 6, 10, &FONT_T, ">", C_LABEL);
                    left = cv_text(x + 4, 10, &FONT_T, p, mix565(C_STEEL, C_LABEL, 128));
                }
            }
        }
        x = HEAD_R;
        if (tw) {                      /* the way: up or down, where to (the feet on row 19) */
            int i, up = bt > bn;
            x -= text_w(&FONT_T, tt);
            cv_text(x, 10, &FONT_T, tt, C_ORANGE);
            x -= 2 + TO_W;
            for (i = 0; i < TO_W / 2 + 1; i++)
                cv_rect(x + (up ? TO_W / 2 - i : i), 19 - TO_W / 2 + i, up ? 1 + 2 * i : TO_W - 2 * i, 1, C_ORANGE);
            x -= TO_GAP;
        }
        x -= text_w(&FONT_B, t);
        cv_text(x, 7, &FONT_B, t, C_HOT);
        draw_battery();
        if (wz.tempo_hold) {           /* GLO's BPM on HOLD: a padlock before the tempo (the rest moved left of it) */
            x -= HOLD_W;
            cv_rect(x + 1, 10, 4, 1, C_ORANGE);   /* (its shackle) */
            cv_rect(x, 11, 1, 3, C_ORANGE);
            cv_rect(x + 5, 11, 1, 3, C_ORANGE);
            cv_rect(x - 1, 14, 8, 6, C_ORANGE);   /* (its body, a keyhole) */
            cv_rect(x + 2, 16, 2, 2, C_BLACK);
        }
        if (rec.state)                 /* REC: armed (blinking) or taking */
            cv_text(x - 6 - text_w(&FONT_T, "REC"), 10, &FONT_T, "REC",
                    rec.state == 2 || (now / 250u) & 1u ? C_ORANGE : C_EMBER);
        else
            cv_text(x - 6 - text_w(&FONT_T, MODE_NAME[wz.mode]), 10, &FONT_T, MODE_NAME[wz.mode],
                    wz.mode == MODE_AUTO ? C_ORANGE : C_LABEL);
        {                              /* the render near its limit lately: a mark for three seconds (GLO tells more) */
            static uint32_t seen, at;
            uint32_t o = st_over;
            if (o != seen)
                seen = o, at = now;
            if (seen && now - at < 3000u)
                cv_text(x - 18 - text_w(&FONT_T, rec.state ? "REC" : MODE_NAME[wz.mode]), 10, &FONT_T, "!", C_HOT);
        }
        if (wz.fx_latch) {             /* the effects kept on (FX): left of the mode's name (and the "!"'s room), the
                                        * one's name, or how many */
            char k[12];
            uint32_t m = wz.fx_latch;
            int n = 0, id = 0, i;
            for (i = 0; i < 16; i++)
                if (m >> i & 1u)
                    n++, id = i;
            int32_t r = x - 28 - text_w(&FONT_T, rec.state ? "REC" : MODE_NAME[wz.mode]);
            k[0] = 0;
            if (n == 1)
                text_cat(k, wz_fx_name(id));
            if (n > 1 || r - text_w(&FONT_T, k) < left + 6) {   /* (no room for the name: FX and how many) */
                k[0] = 0;
                text_cat(k, "FX ");
                int_cat(k, n);
            }
            if (r - text_w(&FONT_T, k) >= left + 6)
                cv_text(r - text_w(&FONT_T, k), 10, &FONT_T, k, C_ORANGE);
        }
    }
    if (wz.playing) {                  /* the line, the phrase: its bars gone by ember, the one playing orange; a song
                                        * waiting to come in at its end, a mark there (white-hot in its last bar) */
        int len, at, i, mark = wz_phrase(&len, &at);
        int32_t w = 224 / len;
        for (i = 0; i < len; i++)
            cv_rect(8 + i * w, i == at ? 29 : 30, w - 2, i == at ? 2 : 1,
                    i < at ? C_EMBER : i == at ? C_ORANGE : C_FAINT);
        if (wz.stop_phrase)            /* STOP held for the phrase's end: a square there (not the song's mark) */
            cv_rect(227, 24, 6, 6, at == len - 1 ? C_HOT : C_ORANGE);
        else if (mark)
            cv_rect(231, 24, 2, 7, at == len - 1 ? C_HOT : C_ORANGE);
    } else
        cv_rect(0, 30, 240, 1, C_FAINT);
    draw_set_line();
    cv_blit(0, 0);
}

/* a step's slot (the beat's first lighter) and a sounding step's steel, brighter as it is louder */
static uint16_t slot_col(int t, int s, int muted)
{
    return muted ? ((s & 3) ? RGB(14, 15, 17) : RGB(19, 21, 23))
                 : mix565((s & 3) ? RGB(20, 22, 25) : RGB(32, 35, 39), TEMPER[GROUP[t]], 16);
}
static uint16_t tile_col(int v, int muted)
{
    return muted ? mix565(RGB(40, 43, 48), RGB(66, 71, 78), 2 * v) : mix565(RGB(78, 84, 92), RGB(198, 203, 210), 2 * v);
}
static int track_out(int t) { return (int)(((wz.mute | wz_st.amute) >> t) & 1u); }
/* in a move, gone over to the next song before the kick (the song named at the top): the tracks go over one by one,
 * and one still in the last song after the kick is not "next" */
static int track_next(int t)
{
    return wz_st.moving && wz_src[t] != wz_src[T_KICK] && (wz_src[t] & 1u) == (wz_st.move_dst & 1u);
}

/* HOME's lanes: each track's own steps from its first, sixteen at a time: the sixteen it is playing (stopped, the
 * first). Past the last step nothing at all (the screen's black). On a near-black ground, each step a
 * slot (the beat's first lighter, the one playing lighter still), a step that sounds a steel tile. A track longer than
 * sixteen: between its name and its steps a short line for each sixteen, the one shown long */
static void draw_lanes(uint32_t now, int y0, int h)
{
    int t, s;
    for (t = 0; t < WZ_NTRACK; t++) {
        const wz_track_t *tr = trk(t);
        int y = y0 + t * h, pos = wz_st.pos[t], sel = t == ui.track, len = tr->len ? tr->len : 16;
        int win = wz.playing ? pos / 16 : 0, muted = track_out(t);
        const int used = len - win * 16 < 16 ? len - win * 16 : 16, bw = used == 16 ? 194 : 12 * used;   /* the steps' width */
        uint32_t since = now - ui.hit_at[t];   /* (muted: the name in steel, the slots darker, its tiles faint) */
        int glow = since < 160u ? 255 - (int)since * 255 / 160 : 0;
        uint16_t band = mix565(RGB(6, 7, 8), TEMPER[GROUP[t]], 10);
        cv_rect(0, y, sel ? 3 : 2, h - 1, sel ? C_ORANGE : mix565(C_LANE, TEMPER[GROUP[t]], muted ? 60 : 150));
        cv_text(4, y + (h - 12) / 2, &FONT_T, wz_track_name(t), sel ? C_NAME_SEL : muted ? C_NAME_OUT : C_NAME);
        cv_rect(44, y, bw, h - 1, band);   /* (only as far as its steps: past them, the screen's black) */
        if (len > 16) {                /* its sixteens: a short line each, the one shown long, two wide, a column a
                                        * sixteen (names end by x 30, a gap before the lane) */
            int n = (len + 15) / 16, i;
            for (i = 0; i < n; i++)
                if (i == win)
                    cv_rect(32 + i * 3, y, 2, h - 1, muted ? C_STEEL : C_LABEL);
                else
                    cv_rect(32 + i * 3, y + h / 2 - 2, 2, 3, muted ? C_FAINT : C_STEEL);
        }
        if (sel) {                     /* the selected lane: a thin frame */
            uint16_t f = mix565(C_LANE, C_ORANGE, 220);
            cv_rect(44, y, bw, 1, f), cv_rect(44, y + h - 2, bw, 1, f);
            cv_rect(44, y, 1, h - 1, f), cv_rect(43 + bw, y, 1, h - 1, f);
        }
        if (wz_st.xf[t] > 8)           /* the hands playing it thin (its high-pass: coming back into the arrangement,
                                        * or in a move), the longer the thinner; a grey towards ember, not the
                                        * selection's orange (the selected lane: over its frame's foot) */
            cv_rect(45, y + h - 2, (bw - 2) * wz_st.xf[t] / 255, 1, C_THIN);
        for (s = 0; s < 16; s++) {
            int idx = win * 16 + s, x = 44 + s * 12, here = idx == pos, before = idx == (pos + len - 1) % len;
            const wz_step_t *st;
            uint16_t slot;
            if (idx >= len)            /* (past the end: the ground only) */
                continue;
            st = &tr->step[idx];
            slot = slot_col(t, s, muted);
            if (here && wz.playing)
                slot = mix565(slot, C_LABEL, 30);
            else if (!(st->v & WZ_ON))   /* (no hit: the slot a little darker) */
                slot = mix565(slot, C_BLACK, 60);
            cv_rect(x + 1, y + 1, 10, h - 3, slot);
            if (st->v & WZ_ON) {       /* a tile; white-hot in an orange ring as it sounds, the one before cooling
                                        * to ember */
                uint16_t c = tile_col(st->v & 127, muted);
                if (here && wz.playing && glow && !muted) {
                    cv_rect(x + 1, y + 1, 10, h - 3, glow > 120 ? C_ORANGE : heat(110 + glow));
                    cv_rect(x + 2, y + 2, 8, h - 5, heat(150 + glow * 106 / 255));
                    continue;
                }
                if (before && wz.playing && !muted)
                    c = mix565(c, C_EMBER, 170);
                cv_rect(x + 1, y + 1, 10, h - 3, c);
                if (st->chance < 100)   /* a chance: its tile's top cut */
                    cv_rect(x + 1, y + 1, 10, 2, band);
            }
        }
    }
}

/* TRIG: above, every track small, a thin strip each, the sixteen it is playing (the selected one marked orange); below,
 * the selected track whole, in four rows of sixteen whatever its length (the steps it has not a faint outline each, so
 * a longer length fills them in place): the window being written bright with a long orange line beside it, the others
 * dim with a short one; the steps as bars as tall as they are loud (a roll notched, a chance's top cut), the one playing
 * white-hot; an orange line at the end */
static void draw_trig(uint32_t now)
{
    enum { TH = 5, Y0 = 2, BY = Y0 + WZ_NTRACK * TH + 5, BH = 80 };   /* a strip: 3 high and a gap of 2; the track
                                                                         * below, its sixteens sharing the height */
    const wz_track_t *tr = sel_tr();
    int t, s, r, len = tr->len ? tr->len : 16, pos = wz_st.pos[ui.track], muted = track_out(ui.track);
    int rows = (len + 15) / 16, rh = BH / 4, win = ui.win[ui.track];
    for (t = 0; t < WZ_NTRACK; t++) {
        const wz_track_t *o = trk(t);
        int y = Y0 + t * TH, ol = o->len ? o->len : 16, op = wz_st.pos[t], om = track_out(t);
        int ow = wz.playing ? op / 16 : 0, lit = now - ui.hit_at[t] < 160u && wz.playing && !om;
        if (t == ui.track)             /* (the selected one: a mark and a thin line along to its steps) */
            cv_rect(0, y, 4, TH - 2, C_ORANGE), cv_rect(6, y + 1, 35, 1, mix565(C_LANE, C_ORANGE, 170));
        else
            cv_rect(0, y, 2, TH - 2, mix565(C_LANE, TEMPER[GROUP[t]], om ? 60 : 150));
        for (s = 0; s < 16 && ow * 16 + s < ol; s++) {
            int idx = ow * 16 + s, x = 44 + s * 12;
            const wz_step_t *st = &o->step[idx];
            uint16_t c = mix565(slot_col(t, s, om), C_BLACK, 90);
            if (idx == op && wz.playing)
                c = mix565(c, C_LABEL, 30);
            if (st->v & WZ_ON)
                c = idx == op && lit ? C_ORANGE : tile_col(st->v & 127, om);
            cv_rect(x + 1, y, 10, TH - 2, c);
        }
    }
    cv_rect(0, BY - 3, 240, 1, C_FAINT);
    cv_text(5, BY + 1, &FONT_T, wz_track_name(ui.track), muted ? C_STEEL : C_HOT);
    if (track_next(ui.track))
        cv_text(5, BY + 13, &FONT_T, "NEXT", C_LABEL);
    for (r = 0; r < 4; r++) {
        int ry = BY + r * rh, cur = r == win, sh = rh - 4;   /* (the slots' height) */
        if (cur)                       /* its sixteens: a short line each, the one being written long */
            cv_rect(37, ry, 2, rh - 1, C_ORANGE);
        else if (r < rows)
            cv_rect(37, ry + rh / 2 - 2, 2, 3, C_STEEL);
        for (s = 0; s < 16; s++) {
            int idx = r * 16 + s, x = 44 + s * 12;
            const wz_step_t *st = &tr->step[idx];
            uint16_t slot = slot_col(ui.track, s, muted);
            if (idx >= len) {          /* (a step it has not: an outline) */
                uint16_t o = RGB(26, 28, 32);
                cv_rect(x + 1, ry + 1, 10, 1, o), cv_rect(x + 1, ry + sh, 10, 1, o);
                cv_rect(x + 1, ry + 1, 1, sh, o), cv_rect(x + 10, ry + 1, 1, sh, o);
                continue;
            }
            if (idx == pos && wz.playing)
                slot = mix565(slot, C_LABEL, 30);
            if (!cur)
                slot = mix565(slot, C_BLACK, 110);
            cv_rect(x + 1, ry + 1, 10, sh, slot);
            if (st->v & WZ_ON) {
                int v = st->v & 127, bh = 2 + (sh - 2) * v / 127, k, rr = st->ratchet ? st->ratchet : 1;
                int top = ry + 1 + sh - bh;
                uint16_t c = idx == pos && wz.playing && !muted ? C_HOT : tile_col(v, muted);
                if (!cur && c != C_HOT)
                    c = mix565(c, C_BLACK, 110);
                cv_rect(x + 1, top, 10, bh, c);
                for (k = 1; k < rr; k++)   /* (a roll: notched) */
                    cv_rect(x + 1, top + bh * k / rr, 10, 1, slot);
                if (st->chance < 100)   /* (a chance: its top cut) */
                    cv_rect(x + 1, top, 10, 1, slot);
            }
            if (idx == len - 1)        /* the end */
                cv_rect(x + 11, ry + 1, 2, sh, C_ORANGE);
            if (cur && idx == ui.step)
                cv_rect(x + 1, ry + rh - 2, 10, 1, C_HOT);
        }
    }
}

static void draw_bar(int32_t x, int32_t y, int32_t w, int32_t h, int v, int max, uint16_t c)
{
    cv_rect(x, y, w, h, C_LANE);
    cv_rect(x, y, w * clampi(v, 0, max) / (max ? max : 1), h, c);
}

/* a sound page: the window's sixteen steps at the title's right (TRIG's window, the white keys': it moves only
 * as SELECT or TRIG move it), the step chosen white-hot, one with a note an ember as loud as it is, one with a lock of
 * the page's knobs a mark over it, the step playing a tick under it; left of them the track's windows, a row each, the
 * one shown white-hot, the one playing a tick at its left */
enum { SS_X = 150, SS_PX = SS_X - 9 };
static void draw_step_strip(void)
{
    const wz_track_t *tr = sel_tr();
    const int s = ui.sound_step - 1, w = ui.win[ui.track], len = part_len(tr), n = (len + 15) / 16;
    int i, k;
    for (i = 0; i < n; i++) {
        cv_rect(SS_PX, 7 + i * 3, 6, 2, i == w ? C_HOT : C_STEEL);
        if (wz.playing && wz_st.pos[ui.track] / 16 == i)
            cv_rect(SS_PX - 3, 7 + i * 3, 2, 2, C_LABEL);
    }
    for (i = 0; i < 16 && w * 16 + i < len; i++) {
        const int idx = w * 16 + i, x = SS_X + i * 5 + (i >> 2) * 2, v = tr->step[idx].v;
        int locked = 0;
        for (k = 0; k < 4; k++)
            locked |= knob_par(ui.page, k) >= 0 && step_lock(tr, knob_par(ui.page, k), idx) >= 0;
        if (locked)
            cv_rect(x, 3, 4, 2, C_ORANGE);
        if (idx == s)
            cv_rect(x, 7, 4, 11, C_HOT);
        else if (v & WZ_ON)
            cv_rect(x, 11, 4, 7, heat(60 + (v & 127) / 2));
        else
            cv_rect(x, 17, 4, 1, (i & 3) == 0 ? C_STEEL : C_LANE);
        if (wz.playing && idx == wz_st.pos[ui.track])
            cv_rect(x, 20, 4, 1, C_LABEL);
    }
}

static void draw_track_title(void)
{
    const char *n = wz_track_name(ui.track);
    const int strip = sound_page(ui.page);
    int32_t x = cv_text(8, 2, &FONT_M, n, C_HOT);
    cv_rect(x + 8, 13, 20, 3, mix565(C_LANE, TEMPER[GROUP[ui.track]], 110));
    if (track_next(ui.track))          /* (beside the strip, NEXT where NEXT SONG would not fit) */
        cv_text(x + 40, 8, &FONT_T, !strip || x + 40 + text_w(&FONT_T, "NEXT SONG") < SS_PX - 6 ? "NEXT SONG" : "NEXT",
                C_LABEL);
    if (strip)
        draw_step_strip();
}

/* EDIT's pictures, one over each knob: what the value does to the sound (a filter over its RES too where RES is the next
 * knob; CLAP's bursts over SPREAD and BURSTS) */
enum { PK_BAR, PK_NONE, PK_NOTE, PK_RATIO, PK_DRIVE, PK_GRIT, PK_STAIR, PK_DOTS, PK_WAVE, PK_FILT, PK_FILT2, PK_PEAK,
       PK_DARK, PK_BURST2, PK_KEYS, PK_COUNT, PK_WIDTH, PK_PLACES, PK_FM, PK_SUB, PK_DETUNE, PK_NOISE, PK_SNARE,
       PK_TONEHZ, PK_CLICK, PK_RUMBLE, PK_GLIDE, PK_RING, PK_BELL, PK_CLUSTER, PK_SOURCE, PK_MOTION, PK_DRONE, PK_HOLD,
       PK_ROOM, PK_DUCK, PK_COLOR, PK_ACCENT, PK_MRATIO };
static const uint8_t PIC[WZ_NTRACK][8] = {
    {PK_NOTE, PK_DRIVE, PK_CLICK, PK_FM, PK_HOLD, PK_RUMBLE, PK_DUCK, PK_GRIT},              /* KICK */
    {PK_WAVE, PK_FILT2, PK_NONE, PK_DRIVE, PK_FM, PK_SUB, PK_DETUNE, PK_GLIDE},              /* LOW */
    {PK_FILT, PK_BURST2, PK_NONE, PK_DRIVE, PK_SNARE, PK_TONEHZ, PK_COLOR, PK_ROOM},         /* CLAP */
    {PK_FILT, PK_CLUSTER, PK_PEAK, PK_RATIO, PK_BELL, PK_DRIVE, PK_WIDTH, PK_STAIR},         /* HAT */
    {PK_FILT, PK_CLUSTER, PK_PEAK, PK_RATIO, PK_BELL, PK_DRIVE, PK_WIDTH, PK_STAIR},         /* OPEN */
    {PK_FILT, PK_CLUSTER, PK_PEAK, PK_RATIO, PK_BELL, PK_DRIVE, PK_WIDTH, PK_STAIR},         /* RIDE */
    {PK_NOTE, PK_FM, PK_NOISE, PK_DRIVE, PK_FILT, PK_WIDTH, PK_RING, PK_GRIT},               /* TOM */
    {PK_NOTE, PK_MRATIO, PK_FM, PK_NOISE, PK_FILT2, PK_NONE, PK_DRIVE, PK_WIDTH},            /* METAL */
    {PK_WAVE, PK_FILT2, PK_NONE, PK_DRIVE, PK_DETUNE, PK_PLACES, PK_ACCENT, PK_GLIDE},       /* LOOP */
    {PK_KEYS, PK_FILT2, PK_NONE, PK_DETUNE, PK_COUNT, PK_WIDTH, PK_DRIVE, PK_WAVE},          /* STAB */
    {PK_FILT, PK_MOTION, PK_DRONE, PK_PEAK, PK_PLACES, PK_SOURCE, PK_DARK, PK_DOTS}};        /* ATMOS */
enum { PY = 70, PH = 44, PW = 52 };    /* (the pictures' top, height, a knob's width) */
static const uint8_t DRIVE_E[WZ_NTRACK] = {1, 3, 3, 5, 5, 5, 3, 6, 3, 6, 0};   /* (each track's DRIVE among the eight) */

static int pic_wide(int kind) { return kind == PK_FILT2 || kind == PK_BURST2; }

/* the pictures drawn from a value's own law (pic_val): about the middle (-1 .. 1), or from the foot (0 .. 1) */
static int pic_mid(int kind)
{
    return kind == PK_FM || kind == PK_SUB || kind == PK_DETUNE || kind == PK_NOISE || kind == PK_SNARE ||
           kind == PK_TONEHZ || kind == PK_CLICK || kind == PK_RUMBLE || kind == PK_GLIDE || kind == PK_RING ||
           kind == PK_BELL || kind == PK_CLUSTER || kind == PK_SOURCE || kind == PK_MOTION || kind == PK_DRONE;
}
static int pic_foot(int kind) { return kind == PK_HOLD || kind == PK_ROOM || kind == PK_DUCK || kind == PK_COLOR || kind == PK_ACCENT; }

/* a fixed noise for the pictures, -1 .. 1, one a pixel */
static float pic_nz(float u)
{
    uint32_t h = (uint32_t)(u * 4093.0f) * 2654435761u;
    h ^= h >> 15, h *= 2246822519u, h ^= h >> 13;
    return (float)(h & 1023u) * (1.0f / 511.5f) - 1.0f;
}

/* the hats' squares as k_metal adds them, at its first set's ratios: 1 .. -1 as more of the six are high */
static float pic_cluster(float u)
{
    static const float R[6] = {1.0f, 1.483f, 1.8f, 2.546f, 2.631f, 3.897f};
    int k, n = 0;
    for (k = 0; k < 6; k++) {
        const float p = 3.0f * R[k] * u;
        n += p - (float)(int)p < 0.5f;
    }
    return 1.0f - (float)n * (1.0f / 3.0f);
}

/* the value's place among the eight (the first with this picture: one a track) */
static int pic_e(int kind, int t)
{
    int k;
    for (k = 0; k < 8; k++)
        if (PIC[t][k] == kind)
            return k;
    return 0;
}

/* ATMOS's SOURCE: where it stands (0 noise, 1 saws, 2 pad, 3 glass) and its blends, as k_atmos */
static void pic_source(float sr, float *m, float *u, float *g)
{
    *m = sr < 0.5f ? 2.0f * sr : 1.0f;
    *u = sr <= 0.5f ? 0.0f : sr >= 0.75f ? 1.0f : 4.0f * (sr - 0.5f);
    *g = sr <= 0.75f ? 0.0f : 4.0f * (sr - 0.75f);
}

/* what a value does, u (0 .. 1) across its picture, from the eight values e: a sound's wave about the middle, or a
 * shape from the foot; each after the voice's law, drawn larger where the change is small (DETUNE's beats) */
static float pic_val(int kind, int t, const uint8_t *e, float u)
{
    const float x = (float)e[pic_e(kind, t)] * 0.01f, tau = 6.2831853f;
    switch (kind) {
    case PK_FM: {                      /* the carrier, two cycles, bent by its modulator (METAL's at RATIO) */
        const float i = t == T_KICK ? 1.6f * x * x : t == T_LOW ? 3.0f * x * x : t == T_TOM ? 2.0f * x * x : 6.0f * x,
                    r = t == T_METAL ? wz_partial(t, e, 0) : 1.0f;
        return fm_sinf(tau * 2.0f * u + i * fm_sinf(tau * 2.0f * r * u));
    }
    case PK_SUB:                       /* the wave, and a sine an octave under it */
        return 0.55f * wz_wave(t, e, 4.0f * u - (float)(int)(4.0f * u)) + 0.45f * x * fm_sinf(tau * 2.0f * u);
    case PK_DETUNE: {                  /* two oscillators apart: their beats (drawn ten times as wide) */
        const float d = (t == T_LOW ? 0.012f : t == T_LOOP ? 0.015f : 0.02f) * 10.0f * x;
        return 0.5f * (fm_sinf(tau * 6.0f * u) + fm_sinf(tau * 6.0f * (1.0f + d) * u));
    }
    case PK_NOISE:                     /* the tone, noise over it */
        return (1.0f - 0.6f * x) * fm_sinf(tau * 3.0f * u) + 0.8f * x * pic_nz(u);
    case PK_SNARE:                     /* the clap's noise, the snare's tone under it */
        return 0.45f * pic_nz(u) * fm_expf(-6.0f * u) + 0.75f * x * fm_sinf(tau * 5.0f * u) * fm_expf(-2.5f * u);
    case PK_TONEHZ:                    /* CLAP's BODY: the snare's tone at its pitch (120 .. 320 Hz: 3 .. 8 cycles) */
        return 0.8f * fm_sinf(tau * (120.0f + 200.0f * x) * (1.0f / 40.0f) * u);
    case PK_CLICK: {                   /* KICK's first 30 ms: the click bends the sine and a little noise on its start */
        const float tone = 1.6f * (float)e[3] * (float)e[3] * 0.0001f, i = tone + 2.0f * x * fm_expf(-9.0f * u),
                    ph = tau * 1.5f * u;
        return fm_sinf(ph + i * fm_sinf(ph)) * 0.8f + (u < 0.13f ? 0.5f * x * pic_nz(u) * (1.0f - u / 0.13f) : 0.0f);
    }
    case PK_RUMBLE:                    /* the kick, and the low smear after it */
        return 0.7f * fm_expf(-6.0f * u) * fm_sinf(tau * 2.5f * u) +
               0.6f * x * (1.0f - fm_expf(-15.0f * u)) * fm_expf(-1.2f * u) * fm_sinf(tau * 1.3f * u + 1.0f);
    case PK_GLIDE: {                   /* the pitch over 300 ms, a step up then down: how it slides */
        const float tc = x > 0.01f ? (0.003f + (t == T_LOW ? 0.15f : 0.12f) * x) / 0.3f : 0.0f;
        float y1;
        if (u < 0.1f)
            return -0.6f;
        y1 = tc > 0.0f ? 0.6f - 1.2f * fm_expf(-(u - 0.1f) / tc) : 0.6f;
        if (u < 0.55f)
            return y1;
        y1 = tc > 0.0f ? 0.6f - 1.2f * fm_expf(-0.45f / tc) : 0.6f;
        return tc > 0.0f ? -0.6f + (y1 + 0.6f) * fm_expf(-(u - 0.55f) / tc) : -0.6f;
    }
    case PK_RING:                      /* TOM's ring: the tone ringing on */
        return 0.85f * fm_sinf(tau * 5.0f * u) * fm_expf(-u / (0.06f + 0.9f * x * x + 0.02f));
    case PK_BELL:                      /* the hats' squares, a bell's partial over them */
        return 0.35f * pic_cluster(u) * fm_expf(-4.0f * u) +
               0.6f * x * fm_sinf(tau * 6.0f * u + 0.6f * fm_sinf(tau * 6.0f * 2.76f * u)) * fm_expf(-1.5f * u);
    case PK_CLUSTER:                   /* the hats' METAL: the squares .. noise */
        return 0.8f * ((1.0f - x) * pic_cluster(u) + x * pic_nz(u));
    case PK_SOURCE: {                  /* ATMOS's SOURCE: noise .. saws .. pad .. glass, two cycles */
        float m, uu, g, ph = 2.0f * u - (float)(int)(2.0f * u), saw, pad, gl;
        pic_source(x, &m, &uu, &g);
        saw = 2.0f * ph - 1.0f;
        pad = 0.75f * (fm_sinf(tau * ph) + 0.3f * fm_sinf(2.0f * tau * ph) + 0.1f * fm_sinf(3.0f * tau * ph));
        gl = 0.7f * fm_sinf(tau * ph) + 0.3f * fm_sinf(7.0f * tau * ph);
        return 0.8f * ((1.0f - m) * pic_nz(u) + m * ((1.0f - g) * ((1.0f - uu) * saw + uu * pad) + g * gl));
    }
    case PK_MOTION: {                  /* how the band-passes sway over ten seconds */
        const float rate = 0.02f + 0.5f * x * x;
        return 0.8f * fm_sinf(tau * rate * 10.0f * u);
    }
    case PK_DRONE:                     /* the drone low and steady, the air over it as it is less */
        return 0.8f * x * fm_sinf(tau * 2.0f * u) + 0.25f * (1.0f - x) * pic_nz(u);
    case PK_DUCK: {                    /* the other tracks' level over two beats, under each kick */
        const float b = 2.0f * u - (float)(int)(2.0f * u), d = b < 0.03f ? b / 0.03f : fm_expf(-(b - 0.03f) * 8.0f);
        return 1.0f - 0.8f * x * d;
    }
    case PK_COLOR: {                   /* CLAP's noise, its band (TONE) and the brightness COLOR adds: 100 Hz .. 16 kHz */
        const float f0 = 600.0f * fm_exp2f(2.3f * (float)e[0] * 0.01f), f = 100.0f * fm_exp2f(7.32f * u), r = f / f0,
                    q = 1.6f, bp = 1.0f / fm_sqrtf(1.0f + q * q * (r - 1.0f / r) * (r - 1.0f / r)),
                    hp = r * r / fm_sqrtf((1.0f - r * r) * (1.0f - r * r) + r * r / (q * q)),
                    db = 20.0f * fm_log2f(2.0f * bp + 0.6f * x * hp + 1e-4f) * 0.30103f;
        return (db + 30.0f) / 42.0f;
    }
    case PK_ACCENT: {                  /* LOOP's notes, the accented ones (the 2nd and 6th) up */
        const int i = (int)(u * 8.0f);
        const float in = u * 8.0f - (float)i;
        if (in > 0.7f)
            return 0.0f;
        return i == 1 || i == 5 ? 0.4f + 0.55f * x : 0.4f;
    }
    default: return 0.0f;
    }
}


/* a curve picture's heights, one a pixel (n of them) for the eight values e: from the foot (0 .. PH - 1), or about the
 * middle (+-(PH / 2 - 2)) for the waves and the curves */
static void pic_curve(int kind, int t, const uint8_t *e, int n, int8_t *y)
{
    int i;
    wz_filt_t f;
    if (kind == PK_FILT || kind == PK_FILT2 || kind == PK_PEAK || kind == PK_DARK) {
        wz_filter(t, e, kind == PK_DARK, &f);
        for (i = 0; i < n; i++) {      /* (20 Hz .. 18 kHz, or three octaves either side of it; -36 .. +24 dB) */
            const float u = (float)i / (float)(n - 1),
                        hz = kind == PK_PEAK ? f.hz * fm_exp2f(6.0f * u - 3.0f) : 20.0f * fm_exp2f(9.8138f * u),
                        db = wz_filter_db(&f, hz);
            y[i] = (int8_t)clampi((int)((db + 36.0f) * (float)(PH - 1) / 60.0f + 0.5f), 0, PH - 1);
        }
    } else if (kind == PK_BURST2 || kind == PK_HOLD || kind == PK_ROOM) {   /* CLAP: its first 120 ms; KICK's HOLD,
                                        * CLAP's ROOM: the sound's first 600 ms */
        const float span = kind == PK_BURST2 ? 0.12f : 0.6f;
        uint8_t par[WZ_NPAR];
        wz_env_t en;
        for (i = 0; i < WZ_NPAR; i++)
            par[i] = sel_tr()->par[i];
        for (i = 0; i < 8; i++)
            par[P_E0 + i] = e[i];
        wz_env(t, par, &en);
        for (i = 0; i < n; i++)
            y[i] = (int8_t)clampi((int)((float)(PH - 1) * wz_env_amp(&en, span * ((float)i + 0.5f) / (float)n) + 0.5f),
                                  0, PH - 1);
    } else if (pic_foot(kind)) {
        for (i = 0; i < n; i++)
            y[i] = (int8_t)clampi((int)((float)(PH - 1) * pic_val(kind, t, e, (float)i / (float)(n - 1)) + 0.5f), 0,
                                  PH - 1);
    } else {                           /* about the middle */
        float v[112], top = 0.0f;
        const int m = PH / 2 - 2, g = kind == PK_GRIT, hold = kind == PK_STAIR ? wz_hold((float)e[7] * 0.01f) : 1;
        const int step = hold > 1 ? (hold * 3) / 2 : 1;
        for (i = 0; i < n && i < 112; i++) {
            const float u = (float)i / (float)(n - 1);
            if (kind == PK_WAVE)
                v[i] = wz_wave(t, e, u);
            else if (kind == PK_STAIR)  /* (a cycle, each sample held) */
                v[i] = fm_sinf(6.2831853f * (float)((i / step) * step) / (float)n);
            else if (pic_mid(kind))
                v[i] = pic_val(kind, t, e, u);
            else                        /* DRIVE, GRIT: out against in, -1 .. 1 */
                v[i] = wz_shape(g, (float)e[g ? 7 : DRIVE_E[t]] * 0.01f, 2.0f * u - 1.0f);
            top = fm_maxf(top, fm_fabsf(v[i]));
        }
        if (kind != PK_WAVE)
            top = fm_maxf(top, 1.0f);   /* (the curves at their own size: DRIVE keeps the loudness) */
        for (i = 0; i < n && i < 112; i++)
            y[i] = (int8_t)(int)(v[i] / (top > 0.0f ? top : 1.0f) * (float)m + (v[i] < 0.0f ? -0.5f : 0.5f));
    }
}

/* a line through y from the foot b (b - y) */
static void pic_line(int x, int n, int b, const int8_t *y, uint16_t c)
{
    int i, prev = y[0];
    for (i = 0; i < n; i++) {
        const int a = y[i], lo = a < prev ? a : prev, hi = a < prev ? prev : a;
        cv_rect(x + i, b - hi, 1, hi - lo + 1, c);
        prev = a;
    }
}

static void time_text(float s, char *out);   /* (below) */

/* a frequency: 350 HZ, 1.2 KHZ, 12 KHZ */
static void hz_text(float hz, char *out)
{
    out[0] = 0;
    if (hz < 999.5f)
        int_cat(out, (int32_t)(hz + 0.5f)), text_cat(out, " HZ");
    else if (hz < 9950.0f) {
        const int32_t d = (int32_t)(hz * 0.01f + 0.5f);
        int_cat(out, d / 10), text_cat(out, "."), int_cat(out, d % 10), text_cat(out, " KHZ");
    } else
        int_cat(out, (int32_t)(hz * 0.001f + 0.5f)), text_cat(out, " KHZ");
}

/* EDIT 1, EDIT 2: the track's sound as it plays at the top (a sample in six, from a rising crossing, its scale following
 * its loudest), and over each of the page's four knobs a picture of what it does, from the values as they play now (the
 * locks, the LFO, the hands' sweeps) bright, as set faint where they differ: the filter's curve over its cutoff (and its
 * RES where that is the next knob; else RES's peak alone), WAVE a cycle, DRIVE and GRIT their curve (the hats' GRIT a
 * cycle held, ATMOS's its crackles), a pitch its note, STAB's CHORD its notes on the keys (as many as VOICES), VOICES
 * their count, SPREAD how far each hit may stand from the track's place, CLAP's SPREAD and BURSTS its bursts, the
 * other choices their places, the rest a bar */
static void draw_edit(uint32_t now)
{
    enum { SX = 8, SW = 224, SY = 22, SH = 40, MID = SY + SH / 2 };
    static int8_t frame[WZ_SCOPE_N], cy[2][4][112];
    static uint8_t key[2][12] = {{255}, {255}};   /* (what each curve was drawn from: the live values, the set) */
    static int pk = 16;
    const wz_track_t *tr = sel_tr();
    const int nxt = track_next(ui.track), t = ui.track, c0 = ui.page == PG_EDIT2 ? 4 : 0;
    uint8_t L[8], S[8];
    int k, i, from = 0, top = 0, prev = 0, same = 1, fresh[2] = {0, 0};
    char txt[24];
    draw_track_title();
    if (wz_scope_ready) {
        for (i = 0; i < WZ_SCOPE_N; i++)
            frame[i] = wz_scope[i];
        wz_scope_ready = 0;
    }
    for (i = 1; i < WZ_SCOPE_N - SW; i++)   /* (the first rising crossing) */
        if (frame[i - 1] < 0 && frame[i] >= 0) {
            from = i;
            break;
        }
    for (i = 0; i < SW; i++) {
        int a = frame[from + i] < 0 ? -frame[from + i] : frame[from + i];
        top = a > top ? a : top;
    }
    pk = top > pk ? top : pk - (pk >> 5) > 16 ? pk - (pk >> 5) : 16;
    cv_rect(SX, MID, SW, 1, C_LANE);
    for (i = 0; i < SW; i++) {
        int y = frame[from + i] * (SH / 2 - 1) / pk, y0 = i ? prev : y;
        cv_rect(SX + i, MID - (y > y0 ? y : y0), 1, (y > y0 ? y - y0 : y0 - y) + 1, C_ORANGE);
        prev = y;
    }
    for (k = 0; k < 8; k++) {          /* (as set, or within 1 of it, or the next song's shown: as set) */
        const int v = tr->par[P_E0 + k], lv = wz_st.live[t][k];
        S[k] = (uint8_t)v;
        L[k] = (uint8_t)(nxt || (lv - v < 2 && v - lv < 2) ? v : lv);
        same &= L[k] == S[k];
    }
    for (i = 0; i < 2; i++) {
        const uint8_t *e = i ? S : L;
        fresh[i] = key[i][0] != (uint8_t)t || key[i][1] != (uint8_t)c0 || key[i][10] != tr->par[P_ATK] ||
                   key[i][11] != tr->par[P_DEC];   /* (CLAP's bursts: its ATTACK and DECAY too) */
        key[i][0] = (uint8_t)t, key[i][1] = (uint8_t)c0, key[i][10] = tr->par[P_ATK], key[i][11] = tr->par[P_DEC];
        for (k = 0; k < 8; k++)
            fresh[i] |= key[i][2 + k] != e[k], key[i][2 + k] = e[k];
    }
    for (k = 0; k < 4; k++) {
        const int kind = PIC[t][c0 + k], wide = pic_wide(kind), x = 6 + k * 59, w = wide ? PW + 59 : PW,
                  hot = now - ui.turned_at[k] < 600u || (wide && k < 3 && now - ui.turned_at[k + 1] < 600u),
                  lv = L[c0 + k], v = S[c0 + k], foot = PY + PH - 1, mid = PY + PH / 2;
        const uint16_t on = hot ? C_HOT : C_ORANGE, dim = mix565(C_LANE, C_ORANGE, 70);
        if (kind == PK_NONE)
            continue;
        txt[0] = 0;
        const int filt = kind == PK_FILT || kind == PK_FILT2 || kind == PK_PEAK || kind == PK_DARK;
        if (filt || kind == PK_BURST2 || pic_foot(kind)) {
            if (fresh[0])
                pic_curve(kind, t, L, w, cy[0][k]);
            if (fresh[1])
                pic_curve(kind, t, S, w, cy[1][k]);
            if (filt)                   /* (0 dB) */
                cv_rect(x, foot - 36 * (PH - 1) / 60, w, 1, C_LANE);
            for (i = 0; i < w; i++)
                cv_rect(x + i, foot - cy[0][k][i], 1, cy[0][k][i] + 1, dim);
            if (!same)
                pic_line(x, w, foot, cy[1][k], C_STEEL);
            pic_line(x, w, foot, cy[0][k], on);
            if (filt && kind != PK_PEAK) {   /* (its frequency under the cutoff's knob) */
                wz_filt_t f;
                wz_filter(t, L, kind == PK_DARK, &f);
                hz_text(f.hz, txt);
            }
            if (kind == PK_FILT2 || kind == PK_PEAK) {    /* (its peak's height under RES) */
                int hi = 0;
                char u[16];
                for (i = 0; i < w; i++)
                    hi = cy[0][k][i] > hi ? cy[0][k][i] : hi;
                hi = hi * 60 / (PH - 1) - 36;
                u[0] = 0;
                text_cat(u, hi >= 0 ? "+" : "-"), int_cat(u, hi >= 0 ? hi : -hi), text_cat(u, " DB");
                cv_text(kind == PK_FILT2 ? x + 59 : x, PY + PH + 5, &FONT_T, u, hot ? C_HOT : C_LABEL);
            }
        } else if (kind == PK_WAVE || kind == PK_DRIVE || kind == PK_GRIT || kind == PK_STAIR || pic_mid(kind)) {
            const float xv = (float)lv * 0.01f;
            if (fresh[0])
                pic_curve(kind, t, L, w, cy[0][k]);
            if (fresh[1])
                pic_curve(kind, t, S, w, cy[1][k]);
            cv_rect(x, mid, w, 1, C_LANE);
            if (kind == PK_DRIVE || kind == PK_GRIT)
                cv_rect(x + w / 2, PY + 2, 1, PH - 4, C_LANE);
            if (!same)
                pic_line(x, w, mid, cy[1][k], C_STEEL);
            pic_line(x, w, mid, cy[0][k], on);
            if (kind == PK_TONEHZ)      /* (what each says under it: the tone's pitch, the slide's time, the source,
                                         * the sway's period) */
                hz_text(120.0f + 200.0f * xv, txt);
            else if (kind == PK_GLIDE)
                time_text(xv > 0.01f ? 0.003f + (t == T_LOW ? 0.15f : 0.12f) * xv : 0.0f, txt);
            else if (kind == PK_SOURCE) {
                static const char *const SN[4] = {"NOISE", "SAWS", "PAD", "GLASS"};
                text_cat(txt, SN[xv < 0.25f ? 0 : xv < 0.625f ? 1 : xv < 0.875f ? 2 : 3]);
            } else if (kind == PK_MOTION)
                time_text(1.0f / (0.02f + 0.5f * xv * xv), txt);
        } else if (kind == PK_DOTS) {  /* ATMOS's GRIT: its crackles, as many as it is */
            uint32_t h = 0x9E3779B9u;
            cv_rect(x, mid, w, 1, C_LANE);
            for (i = 0; i < lv * 3 / 5; i++) {
                int a;
                h = h * 1664525u + 1013904223u;
                a = 2 + (int)((h >> 20) % (uint32_t)(PH / 2 - 3));
                cv_rect(x + (int)((h >> 8) % (uint32_t)w), mid - a, 1, 2 * a + 1, on);
            }
        } else if (kind == PK_NOTE) {  /* a pitch: its note, its frequency */
            const float hz = wz_tune(t, L);
            const int n = (int)(69.0f + 12.0f * fm_log2f(hz / 440.0f) + 0.5f);
            txt[0] = 0;
            text_cat(txt, NOTE_NAME[n % 12]), int_cat(txt, n / 12 - 1);
            cv_text(x + 2, PY + 10, &FONT_B, txt, on);
            hz_text(hz, txt);
        } else if (kind == PK_KEYS) {  /* STAB's CHORD: its notes over the root on two octaves of keys */
            const int nl = 1 + bin(L[4], 4), ns = 1 + bin(S[4], 4), chl = bin(lv, 8), chs = bin(v, 8);
            for (i = 0; i < 25; i++) {
                const int blk = (0x54A >> (i % 12)) & 1, kx = x + 1 + i * 2 + i / 12;   /* (the octaves apart) */
                int n, lit = 0, set = 0;
                for (n = 0; n < nl; n++)
                    lit |= wz_chord(chl, n) == i;
                for (n = 0; n < ns; n++)
                    set |= wz_chord(chs, n) == i;
                if (lit)                /* (a key 2 px: the white ones a faint ground, the black ones short and dark) */
                    cv_rect(kx, PY + 4, 2, blk ? PH - 18 : PH - 8, on);
                else
                    cv_rect(kx, PY + 4, 2, blk ? PH - 18 : PH - 8, blk ? C_DARK : C_LANE);
                if (set && !lit)
                    cv_rect(kx, PY + PH - 3, 2, 2, C_STEEL);
            }
        } else if (kind == PK_COUNT) { /* VOICES: how many notes sound, each a saw */
            const int nl = 1 + bin(lv, 4), ns = 1 + bin(v, 4);
            for (i = 0; i < 4; i++) {
                int j;
                for (j = 0; j < 10; j++) {
                    const int hh = 2 + j * 18 / 9;
                    cv_rect(x + 2 + i * 13 + j, PY + PH - 8 - hh, 1, hh, i < nl ? on : C_LANE);
                }
                if (i == ns - 1 && ns != nl)
                    cv_rect(x + 2 + i * 13, PY + PH - 4, 10, 1, C_STEEL);
            }
        } else if (kind == PK_WIDTH) { /* SPREAD: how far from the track's place each hit may stand */
            const int pc = x + tr->par[P_PAN] * (w - 1) / 100, sl = lv * 6 * (w - 1) / 2000, ss = v * 6 * (w - 1) / 2000;
            cv_rect(x, mid, w, 1, C_STEEL);
            cv_rect(clampi(pc - sl, x, x + w - 1), mid - 5, clampi(pc + sl, x, x + w - 1) - clampi(pc - sl, x, x + w - 1) + 1,
                    11, dim);
            if (!same && ss != sl) {
                cv_rect(clampi(pc - ss, x, x + w - 1), mid - 7, 1, 15, C_STEEL);
                cv_rect(clampi(pc + ss, x, x + w - 1), mid - 7, 1, 15, C_STEEL);
            }
            cv_rect(pc, mid - 9, 1, 19, on);
            cv_text(x, PY + PH + 5, &FONT_T, "L", C_STEEL);
            cv_text(x + w - text_w(&FONT_T, "R"), PY + PH + 5, &FONT_T, "R", C_STEEL);
        } else if (kind == PK_PLACES) { /* a choice: its places, the one playing lit, the set one marked */
            const int n = par_places(t, P_E0 + c0 + k), at = bin(lv, n), set = bin(v, n), bw = (w + 2) / n;
            for (i = 0; i < n; i++) {
                cv_rect(x + i * bw, mid - 4, bw - 2, 8, i == at ? on : C_LANE);
                if (i == set && set != at)
                    cv_rect(x + i * bw, mid + 6, bw - 2, 1, C_STEEL);
            }
        } else if (kind == PK_RATIO) { /* the hats' PITCH: their six squares (and the bell's partial, as loud as
                                        * BELL) on 200 Hz .. 5 kHz, its ratio under it */
            const int32_t r = (int32_t)(wz_tune(t, L) * 100.0f + 0.5f);
            cv_rect(x, foot, w, 1, C_LANE);
            for (i = 0; i < 7; i++) {
                const float hs = i < 6 ? wz_partial(t, S, i) : 2637.0f * wz_tune(t, S),
                            hl = i < 6 ? wz_partial(t, L, i) : 2637.0f * wz_tune(t, L);
                const int xl = x + clampi((int)(fm_log2f(hl / 200.0f) / 4.644f * (float)(w - 1) + 0.5f), 0, w - 1),
                          xs = x + clampi((int)(fm_log2f(hs / 200.0f) / 4.644f * (float)(w - 1) + 0.5f), 0, w - 1),
                          hh = i < 6 ? PH - 10 : (PH - 10) * L[4] / 100;
                if (!same && xs != xl)
                    cv_rect(xs, foot - (PH - 10), 1, PH - 10, C_STEEL);
                if (hh > 0)
                    cv_rect(xl, foot - hh, 1, hh, i < 6 ? on : dim);
            }
            text_cat(txt, "X"), int_cat(txt, r / 100), text_cat(txt, "."), int_cat(txt, r % 100 / 10), int_cat(txt, r % 10);
        } else if (kind == PK_MRATIO) { /* METAL's RATIO: the carrier and its sidebands, 1 +- n x RATIO apart, taller
                                         * with INDEX; the ratio under it */
            const float rl = wz_partial(t, L, 0), rs = wz_partial(t, S, 0), ix = (float)L[2] * 0.01f;
            const int32_t r = (int32_t)(rl * 100.0f + 0.5f);
            int n;
            cv_rect(x, foot, w, 1, C_LANE);
            for (n = -3; n <= 3; n++) {
                const float fl = fm_fabsf(1.0f + (float)n * rl), fs = fm_fabsf(1.0f + (float)n * rs);
                const int xl = x + clampi((int)(fl / 14.0f * (float)(w - 1) + 0.5f), 0, w - 1),
                          xs = x + clampi((int)(fs / 14.0f * (float)(w - 1) + 0.5f), 0, w - 1),
                          a = n < 0 ? -n : n,
                          hh = n ? (int)((float)(PH - 8) * (0.15f + 0.7f * ix) * fm_exp2f(-0.7f * (float)(a - 1)))
                                 : PH - 6;
                if (!same && xs != xl)
                    cv_rect(xs, foot - 6, 1, 6, C_STEEL);
                cv_rect(xl, foot - hh, n ? 1 : 2, hh, n ? dim : on);
                if (n)
                    cv_rect(xl, foot - hh, 1, 2, on);
            }
            text_cat(txt, "X"), int_cat(txt, r / 100), text_cat(txt, "."), int_cat(txt, r % 100 / 10), int_cat(txt, r % 10);
        } else {                       /* a bar */
            draw_bar(x, mid - 4, w, 8, lv, 100, hot ? heat(210 + lv / 2) : heat(70 + lv * 140 / 100));
            if (lv != v)
                cv_rect(x + clampi(v, 0, 100) * (w - 1) / 100, mid - 7, 1, 15, C_STEEL);
        }
        if (txt[0])
            cv_text(x, PY + PH + 5, &FONT_T, txt, hot ? C_HOT : C_LABEL);
    }
}

/* a sound page: four gauges, hot as they are turned */
static void draw_gauges(uint32_t now, int y0)
{
    int k;
    char t[16];
    for (k = 0; k < 4; k++) {
        int p = knob_par(ui.page, k), y = y0 + k * 19, v = p >= 0 ? sel_tr()->par[p] : 0;
        int hot = now - ui.turned_at[k] < 600u;
        cv_text(8, y, &FONT_T, knob_label(ui.page, k), hot ? C_HOT : C_LABEL);
        if (p == P_LSHAPE || p == P_LDEST || p == P_LSHAPE2 || p == P_LDEST2) {   /* a choice: its places, the
                                                                                     * chosen one lit */
            int n = p == P_LSHAPE || p == P_LSHAPE2 ? WZ_NLSHAPE : WZ_NLDEST, at = bin(v, n), i, w = (110 + 2) / n;
            for (i = 0; i < n; i++)    /* (a goal the track has not: a dash) */
                if (n == WZ_NLDEST && i != at && !wz_lfo_has(ui.track, i))
                    cv_rect(76 + i * w, y + 5, w - 2, 2, C_LANE);
                else
                    cv_rect(76 + i * w, y + 3, w - 2, 6, i == at ? (hot ? C_HOT : C_ORANGE) : C_LANE);
        } else
            draw_bar(76, y + 3, 110, 6, v, 100, hot ? heat(210 + v / 2) : heat(70 + v * 140 / 100));
        knob_text(ui.page, k, t);
        cv_text(194, y, &FONT_T, t, hot ? C_HOT : C_ORANGE);
    }
}

/* a time in ms, or seconds from one */
static void time_text(float s, char *out)
{
    out[0] = 0;
    if (s < 0.9995f)
        int_cat(out, (int32_t)(s * 1000.0f + 0.5f)), text_cat(out, " MS");
    else if (s < 9.95f) {
        int32_t d = (int32_t)(s * 10.0f + 0.5f);
        int_cat(out, d / 10), text_cat(out, "."), int_cat(out, d % 10), text_cat(out, " S");
    } else
        int_cat(out, (int32_t)(s + 0.5f)), text_cat(out, " S");
}

/* a time in the music at the tempo now: sixteenths, beats or bars, a decimal ("" under a tenth of a sixteenth) */
static void beat_text(float s, char *out)
{
    float n = s * wz_st.bpm_now * (4.0f / 60.0f), u = 1.0f;
    const char *nm = " 16THS";
    int32_t d;
    out[0] = 0;
    if (n < 0.05f)
        return;
    if (n >= 16.0f)
        u = 16.0f, nm = " BARS";
    else if (n >= 4.0f)
        u = 4.0f, nm = " BEATS";
    d = (int32_t)(n / u * 10.0f + 0.5f);
    int_cat(out, d / 10), text_cat(out, "."), int_cat(out, d % 10), text_cat(out, nm);
}

/* ENV 2's or 3's height at s seconds (0..1): a straight rise over its ATTACK, then the fall, as the voices' menv */
static float menv_at(const wz_menv_t *m, float s)
{
    return s < m->atk ? s / m->atk : fm_expf(-(s - m->atk) / m->tau);
}

/* ENV 1, 2, 3: the envelopes as the voice plays them, over a window of the music (a sixteenth .. sixteen bars) that
 * glides to a new length rather than jumping (and holds a while as the sound shortens), its grid (16ths, beats, bars,
 * four bars) fading in as there is room: the level filled, ENV 2 a line and ENV 3 a dashed one over it (the page's
 * bright), their keys at the top right (LEVEL and the targets); the line where the track sounds now. Above the knobs
 * ATTACK and DECAY in time and in the music, on every page; ENV 2 and 3 how far (in its unit) and the target among
 * the track's */
static void draw_env(uint32_t now)
{
    enum { X0 = 8, W = 224, Y0 = 26, YB = 106, H = YB - Y0 };
    static int for_ = -1, ww;          /* (the window's track and page; its length, 2^ww sixteenths, and the one shown
                                        * on its way there, 2^lw) */
    static float lw;
    static uint32_t at;
    const wz_track_t *tr = sel_tr();
    const int me = ui.page == PG_ENV2 ? 0 : ui.page == PG_ENV3 ? 1 : -1;
    static const uint8_t GRID[4] = {1, 4, 16, 64};
    wz_env_t e;
    float len, mlen[2], sp16 = 15.0f / (wz_st.bpm_now > 1.0f ? wz_st.bpm_now : 120.0f), win, w16, vt, need;
    int i, j, w, g;
    char t[24];
    wz_env(ui.track, tr->par, &e);
    len = wz_env_len(&e);
    need = len;
    for (j = 0; j < 2; j++) {
        mlen[j] = e.m[j].atk + 3.454f * e.m[j].tau;   /* (30 dB on its way down: settled) */
        if (e.m[j].far != 0.0f)
            need = fm_maxf(need, mlen[j]);
    }
    for (w = 0; w < 8 && (float)(1 << w) * sp16 < 1.15f * need; w++)
        ;
    if (for_ != ui.track * 32 + ui.page) {   /* (another track or page: at once) */
        for_ = ui.track * 32 + ui.page;
        ww = w, lw = (float)w;
    } else {
        const float dt = (float)(now - at), k = 1.0f - fm_expf(-dt * (1.0f / 90.0f));
        if (w > ww || need < 0.3f * (float)(1 << ww) * sp16)
            ww = w;
        lw += ((float)ww - lw) * k;
        if (fm_fabsf((float)ww - lw) < 0.01f)
            lw = (float)ww;
    }
    at = now;
    w16 = fm_exp2f(lw);
    win = w16 * sp16;
    for (g = 0; g < 4; g++) {          /* the grid, fine to coarse; each fades in from 4 px apart to 10 */
        const float px = (float)W * (float)GRID[g] / w16, a = fm_minf(fm_maxf((px - 4.0f) / 6.0f, 0.0f), 1.0f);
        const uint16_t c = mix565(C_BLACK, g >= 2 ? mix565(C_LANE, C_STEEL, g == 3 ? 150 : 90) : C_LANE,
                                  (int)(a * 255.0f));
        if (a <= 0.0f)
            continue;
        for (i = 0; (float)(i * GRID[g]) <= w16; i++)
            cv_rect(X0 + (int)((float)(i * GRID[g]) / w16 * (float)(W - 1)), Y0, 1, H, c);
    }
    for (i = 0; i < W; i++) {          /* the level */
        float s = ((float)i + 0.5f) * win / (float)W;
        int y = (int)((float)H * wz_env_amp(&e, s) + 0.5f);
        if (y > 0)
            cv_rect(X0 + i, YB - y, 1, y, me < 0 ? heat(70 + y * 160 / H) : mix565(C_LANE, heat(70 + y * 160 / H), 150));
    }
    for (j = 1; j >= 0; j--) {         /* ENV 3 under ENV 2; the page's on top */
        const int jj = me == 1 ? 1 - j : j;   /* (the page's last) */
        const wz_menv_t *m = &e.m[jj];
        const uint16_t c = jj == me ? C_LABEL : C_STEEL;
        int prev = -1;
        if (m->far == 0.0f)
            continue;
        for (i = 0; i < W; i++) {
            float s = ((float)i + 0.5f) * win / (float)W;
            int y = (int)((float)(H - 4) * fm_fabsf(m->far / m->full) * menv_at(m, s) + 0.5f),
                y0 = prev < 0 ? y : prev;
            if (jj == 0 || (i % 7) < 4)   /* (ENV 3 dashed) */
                cv_rect(X0 + i, YB - (y > y0 ? y : y0) - 1, 1, (y > y0 ? y - y0 : y0 - y) + 2, c);
            prev = y;
        }
    }
    cv_rect(X0, YB, W, 1, C_STEEL);
    cv_rect(X0 + (int)(fm_minf(len / win, 1.0f) * (float)(W - 2)), YB + 1, 2, 4, C_ORANGE);   /* its length */
    cv_text(X0 + W - text_w(&FONT_T, RATE_NAME[ww]), Y0, &FONT_T, RATE_NAME[ww], C_STEEL);
    for (j = -1; j < 2; j++) {         /* (the keys, under the window's name, on a black ground: the level, the lines) */
        const char *nm = j < 0 ? "LEVEL" : e.m[j].target;
        const int y = Y0 + 25 + j * 12, kx = X0 + W - text_w(&FONT_T, nm);
        const uint16_t c = j < 0 ? (me < 0 ? C_LABEL : C_STEEL) : e.m[j].far == 0.0f ? C_FAINT : j == me ? C_LABEL
                                                                                                   : C_STEEL;
        cv_rect(kx - 20, y - 1, X0 + W - kx + 20, 12, C_BLACK);
        if (j < 0)
            cv_rect(kx - 17, y + 2, 12, 7, me < 0 ? heat(200) : mix565(C_LANE, heat(200), 150));
        else
            for (i = 0; i < 12; i++)
                if (j == 0 || (i % 7) < 4)
                    cv_rect(kx - 17 + i, y + 5, 1, 2, c);
        cv_text(kx, y, &FONT_T, nm, c);
    }
    vt = wz_st.vt[ui.track];
    if (vt >= 0.0f && vt < win && !track_next(ui.track))   /* (the next song's values shown: not its line) */
        cv_rect(X0 + (int)(vt / win * (float)W), Y0, 1, H, C_HOT);
    for (i = 0; i < 4; i++) {          /* above each knob */
        const int x = 6 + i * 59, hot = now - ui.turned_at[i] < 600u;
        const wz_menv_t *m = me < 0 ? 0 : &e.m[me];
        char u[24];
        t[0] = u[0] = 0;
        if (i < 2) {                   /* ATTACK, DECAY (the whole length) */
            const float s = i == 0 ? (m ? m->atk : e.atk) : m ? mlen[me] : len;
            time_text(s, t);
            beat_text(s, u);
        } else if (!m)                 /* (ENV 1: its target fixed, the level) */
            continue;
        else if (i == 3) {             /* TARGET: the track's targets as places, the chosen lit */
            const int n = wz_targets(ui.track), bw = (52 + 2) / n;
            int k;
            for (k = 0; k < n; k++)
                cv_rect(x + k * bw, 117, bw - 2, 6, k == m->tg ? (hot ? C_HOT : C_ORANGE) : C_LANE);
            continue;
        } else {                       /* AMOUNT: how far at the peak */
            const int32_t d = (int32_t)(fm_fabsf(m->far) * (m->dec ? 10.0f : 1.0f) + 0.5f);
            text_cat(t, m->far < 0.0f ? "-" : "+");
            if (m->dec)
                int_cat(t, d / 10), text_cat(t, "."), int_cat(t, d % 10);
            else
                int_cat(t, d);
            if (m->unit[0])
                text_cat(t, " "), text_cat(t, m->unit);
        }
        cv_text(x, 114, &FONT_T, t, hot ? C_HOT : C_ORANGE);
        cv_text(x, 127, &FONT_T, u, hot ? C_HOT : C_LABEL);
    }
}

/* LFO 1 or 2: its shape, four cycles, taller as it is deeper; the other one, if it moves anything, dotted behind it */
static void draw_lfo(int w)
{
    const wz_track_t *tr = sel_tr();
    int i, j, py;                      /* (py: the last dot's y, to join the next to it) */
    cv_rect(20, 51, 200, 1, C_FAINT);
    for (j = 1; j >= 0; j--) {         /* (the other first: this one over it) */
        const int base = (w ^ j) ? P_LRATE2 : P_LRATE, shape = bin(tr->par[base + 1], 6), depth = tr->par[base + 3];
        if (j && !depth)
            continue;
        py = 0;
        for (i = 0; i < 200; i++) {
            float ph = (float)(i % 50) / 50.0f, v;
            int y, lo, hi, yy;
            if (j && i % 3)
                continue;
            switch (shape) {
            case LS_SINE: v = fm_sinf(ph * 6.2831853f); break;
            case LS_TRI: v = ph < 0.5f ? 4.0f * ph - 1.0f : 3.0f - 4.0f * ph; break;
            case LS_DOWN: v = 1.0f - 2.0f * ph; break;
            case LS_UP: v = 2.0f * ph - 1.0f; break;
            case LS_SQUARE: v = ph < 0.5f ? 1.0f : -1.0f; break;
            default: v = (float)(((i / 12) * 7919) % 200 - 100) * 0.01f; break;
            }
            y = 50 - (int)(v * 16.0f * (0.15f + 0.85f * (float)depth * 0.01f));
            if (!i)
                py = y;
            lo = y < py ? y : py;
            hi = y < py ? py : y;
            if (j)                     /* (dotted, turning its corners: a dot every 3 down the jump) */
                for (yy = lo; yy <= hi; yy += 3)
                    cv_rect(20 + i, yy, 2, 2, C_STEEL);
            else                       /* (joined: the filled run from the last dot) */
                cv_rect(20 + i, lo, 1, hi - lo + 2, heat(140 + depth));
            py = y;
        }
    }
}

/* MIX: the selected track's name and its window's steps above, as on the other sound pages; under them the eleven
 * side by side, each LEVEL's line over its meter (the selected one's at the step chosen, as it will play) */
enum { MX_Y = 29, MX_H = 100 };
static void draw_mix(void)
{
    int t;
    draw_track_title();
    for (t = 0; t < WZ_NTRACK; t++) {
        const wz_track_t *tr = t == ui.track ? sel_tr() : trk(t);
        int x = 6 + t * 21, sel = t == ui.track, lv = tr->par[P_LEVEL], m = wz_st.meter[t];
        int mu = (int)((wz.mute >> t) & 1u), out = !mu && (int)((wz_st.amute >> t) & 1u);
        /* (as on FX: muted dark, the hands keeping it out a dim ground of its colour; the selected one bright, steel
         * warmed by its colour) */
        const int ly = MX_Y + MX_H - lv * (MX_H - 2) / 100 - 2;   /* (LEVEL's line; above it, the strip near black) */
        const uint16_t g = mu ? C_DARK : out ? mix565(C_DARK, TEMPER[GROUP[t]], 16)
                                       : sel ? mix565(mix565(C_LANE, TEMPER[GROUP[t]], 70), C_LABEL, 90) : lane_ground(t);
        cv_rect(x, MX_Y, 17, MX_H, g);
        cv_rect(x, MX_Y, 17, ly - MX_Y, mix565(g, C_BLACK, sel ? 200 : 215));
        if (!mu)
            cv_rect(x + 2, MX_Y + MX_H - m * MX_H / 255, 6, m * MX_H / 255, out ? C_FAINT : heat(100 + m / 2));
        cv_rect(x + 10, ly, 5, 2, sel ? C_HOT : mu ? C_FAINT : C_LABEL);
        cv_text(x + 1, MX_Y + MX_H + 4, &FONT_T, SHORT[t], sel ? C_HOT : mu ? C_FAINT : out ? C_STEEL : C_LABEL);
        if (sel)
            cv_rect(x, MX_Y - 3, 17, 2, C_ORANGE);
        if (mu)                        /* (muted: a bar across the strip's foot, so it reads without the colours) */
            cv_rect(x, MX_Y + MX_H, 17, 1, C_FAINT);
    }
}

/* FX and MASTER: the mutes, in the black keys' order */
static void draw_mutes(void)
{
    int t;
    for (t = 0; t < WZ_NTRACK; t++) {
        int x = 6 + t * 21, mu = (int)((wz.mute >> t) & 1u), out = (int)((wz_st.amute >> t) & 1u), m = wz_st.meter[t];
        cv_rect(x, 104, 19, 18, mu ? C_DARK : out ? mix565(C_DARK, TEMPER[GROUP[t]], 16) : mix565(C_LANE, heat(60 + m / 2), m));
        cv_rect(x, 121, 19, 1, mu ? C_DARK : mix565(C_LANE, TEMPER[GROUP[t]], out ? 50 : 120));
        cv_text(x + 3, 107, &FONT_T, SHORT[t], mu ? C_FAINT : out ? C_STEEL : m > 140 ? C_HOT : C_LABEL);
    }
}

/* MASTER: above, the mix's curve from 20 Hz to 20 kHz as FILTER and TONE shape it (-24 .. +12 dB, a faint line at
 * 0), and behind it the tracks where they sit, low to high, as loud as they play now (their meters), through the
 * curve: what FILTER and TONE take away shows; WIDTH's spread from left to right (a point: mono); the mutes; above K3
 * and K4, how far GLUE turns the mix down now (12 dB) */
/* where each track sits: its middle (octaves above 20 Hz) and half its width (octaves) */
static const uint8_t SIT_O8[WZ_NTRACK][2] = {   /* (in eighths of an octave) */
    {11, 10}, {17, 11}, {50, 13}, {72, 10}, {69, 11}, {67, 13}, {28, 10}, {58, 13}, {48, 16}, {39, 13}, {54, 20}};
static void draw_master(void)
{
    enum { X0 = 8, W = 224, Y0 = 6, H = 66 };
    const float m = (float)wz.mst[0], lpc = m < 45.0f ? (45.0f - m) / 45.0f : 0.0f,
                hpc = m > 55.0f ? (m - 55.0f) / 45.0f : 0.0f, tilt = ((float)wz.mst[1] - 50.0f) * 0.02f,
                gh = fm_exp2f(0.75f * tilt), gl = 1.0f / gh;
    const int hot1 = plat_ms() - ui.turned_at[0] < 600u || plat_ms() - ui.turned_at[1] < 600u;
    wz_filt_t lp = {WZ_F_LP, 18000.0f * fm_exp2f(-6.9f * lpc), 0.9f + 1.2f * lpc, 0.0f, 0.0f},
              hp = {WZ_F_HP, 20.0f * fm_exp2f(7.0f * hpc), 0.8f + 0.6f * hpc, 0.0f, 0.0f};
    int i, py = -1, w, x, t;
    static const uint16_t TICK[3] = {100, 1000, 10000};
    static float dbs[W];
    for (i = 0; i < W; i++) {
        const float hz = 20.0f * fm_exp2f(9.9658f * (float)i / (float)(W - 1)), xx = hz / 700.0f,
                    d = 1.0f / (1.0f + xx * xx), re = gh + (gl - gh) * d, im = -(gl - gh) * xx * d;
        float db = 3.0103f * fm_log2f(re * re + im * im);
        if (lpc > 0.0f)
            db += wz_filter_db(&lp, hz);
        if (hpc > 0.0f)
            db += wz_filter_db(&hp, hz);
        dbs[i] = db;
        {                              /* (the tracks here: each a hill, together as one; through the curve) */
            const float o8 = 8.0f * 9.9658f * (float)i / (float)(W - 1);
            float none = 1.0f, a;
            int h;
            for (t = 0; t < WZ_NTRACK; t++) {
                const float d = (o8 - (float)SIT_O8[t][0]) / (float)SIT_O8[t][1];
                if (d > -1.0f && d < 1.0f && wz_st.meter[t])
                    none *= 1.0f - (float)wz_st.meter[t] * (1.0f / 255.0f) * (1.0f - d * d) * (1.0f - d * d);
            }
            a = fm_minf(1.5f * (1.0f - none) * fm_minf(fm_exp2f(db * 0.1661f), 1.4f), 1.0f);
            h = clampi((int)(a * (float)(H - 4)), 0, H - 2);
            if (h > 0)
                cv_rect(X0 + i, Y0 + H - h, 1, h, mix565(C_BLACK, heat(50 + (int)(a * 130.0f)), 185));
        }
    }
    cv_rect(X0, Y0 + H * 12 / 36, W, 1, C_FAINT);   /* (0 dB) */
    for (i = 0; i < 3; i++) {
        x = X0 + (int)((float)W * fm_log2f((float)TICK[i] / 20.0f) / 9.9658f);
        cv_rect(x, Y0, 1, H, C_LANE);
    }
    for (i = 0; i < W; i++) {
        const float db = dbs[i];
        const int y = Y0 + clampi((int)((12.0f - db) * (float)(H - 1) / 36.0f + 0.5f), 0, H - 1);
        if (py >= 0 && py != y)        /* (a steep fall drawn whole) */
            cv_rect(X0 + i, py < y ? py : y, 1, (py < y ? y - py : py - y) + 1, hot1 ? C_HOT : C_ORANGE);
        cv_rect(X0 + i, y, 1, 2, hot1 ? C_HOT : C_ORANGE);
        py = y;
    }
    cv_text(6, 82, &FONT_T, "WIDTH", C_LABEL);
    x = 52 + 90;                       /* (the middle of 52 .. 232) */
    cv_rect(52, 86, 180, 4, C_LANE);
    w = wz.mst[3] * 90 / 100;
    cv_rect(x - w, 86, 2 * w, 4, plat_ms() - ui.turned_at[3] < 600u ? C_HOT : heat(90 + wz.mst[3]));
    cv_rect(x - 1, 84, 2, 8, C_STEEL);
    draw_mutes();
    {
        const int gm = wz.mst[2] ? wz_st.glue_m : 0, x0 = 124 + text_w(&FONT_T, "GLUE") + 6, gw = 124 + 106 - x0;
        cv_text(124, 129, &FONT_T, "GLUE", C_LABEL);
        cv_rect(x0, 133, gw, 4, C_LANE);
        cv_rect(x0, 133, gw * gm / 255, 4, heat(90 + gm / 2));
    }
}

static void draw_fx(int rev)          /* DELAY (0) or REVERB (1) */
{
    static const char *const ROW[4] = {"REPEAT", "FILTER", "SPACE", "TENSION"};
    int r, c;
    uint32_t held = wz.fx_held | wz.fx_latch | wz_st.fx_auto;
    for (r = 0; r < 4; r++) {
        int y = 4 + r * 24;
        cv_text(6, y + 4, &FONT_T, ROW[r], C_LABEL);
        for (c = 0; c < 4; c++) {
            int id = r * 4 + c, on = (int)((held >> id) & 1u), x = 62 + c * 44;
            cv_rect(x, y, 42, 20, on ? heat(230) : mix565(C_LANE, C_STEEL, 70));
            if (on && (wz.fx_latch >> id & 1u)) {   /* kept on: a thin dark frame inside the lit cell */
                uint16_t fr = mix565(heat(230), C_BLACK, 150);
                cv_rect(x + 2, y + 2, 38, 1, fr);
                cv_rect(x + 2, y + 17, 38, 1, fr);
                cv_rect(x + 2, y + 3, 1, 14, fr);
                cv_rect(x + 39, y + 3, 1, 14, fr);
            }
            cv_text(x + (42 - text_w(&FONT_T, wz_fx_name(id))) / 2, y + 4, &FONT_T, wz_fx_name(id),
                    on ? C_BLACK : C_LABEL);
        }
    }
    draw_mutes();
    {                                  /* above the knobs: what comes back from the page's effect now (nothing sent to
                                        * it: nothing to hear) */
        const char *g = rev ? "REVERB" : "DELAY";
        const int m = rev ? wz_st.rev_m : wz_st.echo_m, x0 = 6 + text_w(&FONT_T, g) + 6, w = 234 - x0;
        cv_text(6, 129, &FONT_T, g, C_LABEL);
        cv_rect(x0, 133, w, 4, C_LANE);
        cv_rect(x0, 133, w * m / 255, 4, heat(90 + m / 2));
    }
}

/* STEP, LOCK and ARP's notes, above: the selected track whole, small, as on TRIG (four rows of sixteen, the steps it
 * has not a faint outline, the window's row bright with a long orange line, the selected step framed orange where the
 * page chooses one, the one playing white-hot); its name on the left. Gives where the page's detail below begins */
static int draw_seq_whole(int framed)
{
    enum { Y0 = 3, WR = 8 };           /* a row: 6 high and a gap of 2 */
    const wz_track_t *tr = sel_tr();
    int r, s, len = tr->len ? tr->len : 16, rows = (len + 15) / 16, pos = wz_st.pos[ui.track];
    int win = ui.win[ui.track], muted = track_out(ui.track);
    cv_rect(0, Y0, 2, 4 * WR - 2, C_ORANGE);
    cv_text(5, Y0 - 1, &FONT_T, wz_track_name(ui.track), muted ? C_STEEL : C_HOT);
    if (track_next(ui.track))
        cv_text(5, Y0 + 11, &FONT_T, "NEXT", C_LABEL);
    for (r = 0; r < 4; r++) {
        int ry = Y0 + r * WR, cur = r == win;
        if (cur)
            cv_rect(37, ry, 2, WR - 2, C_ORANGE);
        else if (r < rows)
            cv_rect(37, ry + 2, 2, 2, C_STEEL);
        for (s = 0; s < 16; s++) {
            int idx = r * 16 + s, x = 44 + s * 12;
            const wz_step_t *st = &tr->step[idx];
            uint16_t c;
            if (idx >= len) {          /* (a step it has not: an outline) */
                uint16_t o = RGB(26, 28, 32);
                cv_rect(x + 1, ry, 10, 1, o), cv_rect(x + 1, ry + WR - 3, 10, 1, o);
                cv_rect(x + 1, ry, 1, WR - 2, o), cv_rect(x + 10, ry, 1, WR - 2, o);
                continue;
            }
            c = slot_col(ui.track, s, muted);
            if (st->v & WZ_ON)
                c = idx == pos && wz.playing && !muted ? C_HOT : tile_col(st->v & 127, muted);
            else if (idx == pos && wz.playing)
                c = mix565(c, C_LABEL, 30);
            if (!cur && c != C_HOT)
                c = mix565(c, C_BLACK, 110);
            cv_rect(x + 1, ry, 10, WR - 2, c);
            if (idx == len - 1)        /* the end */
                cv_rect(x + 11, ry, 2, WR - 2, C_ORANGE);
            if (framed && idx == ui.step) {   /* the selected step: framed */
                cv_rect(x, ry - 1, 12, 1, C_ORANGE), cv_rect(x, ry + WR - 2, 12, 1, C_ORANGE);
                cv_rect(x, ry - 1, 1, WR, C_ORANGE), cv_rect(x + 11, ry - 1, 1, WR, C_ORANGE);
            }
        }
    }
    cv_rect(0, Y0 + 4 * WR + 1, 240, 1, C_FAINT);
    return Y0 + 4 * WR + 5;
}

/* STEP: under the track whole, the window's sixteen steps large, a bar as tall as each is loud (a roll notched, a
 * chance a line across its top as long as the chance), the selected step framed orange; on the left which step */
static void draw_step(void)
{
    const wz_track_t *tr = sel_tr();
    int s, win = ui.win[ui.track], len = tr->len ? tr->len : 16, muted = track_out(ui.track);
    int top = draw_seq_whole(1), bot = 134, H = bot - top;
    char t[24];
    for (s = 0; s < 16; s++) {
        int idx = win * 16 + s, x = 44 + s * 12;
        const wz_step_t *st = &tr->step[idx];
        if (idx >= len) {
            uint16_t o = RGB(26, 28, 32);
            cv_rect(x + 1, top, 10, 1, o), cv_rect(x + 1, bot - 1, 10, 1, o);
            cv_rect(x + 1, top, 1, H, o), cv_rect(x + 10, top, 1, H, o);
            continue;
        }
        cv_rect(x + 1, top, 10, H, slot_col(ui.track, s, muted));
        if (st->v & WZ_ON) {
            int v = st->v & 127, h = 4 + (H - 4) * v / 127, r = st->ratchet ? st->ratchet : 1, k;
            cv_rect(x + 1, bot - h, 10, h,
                    idx == wz_st.pos[ui.track] && wz.playing && !muted ? C_HOT : tile_col(v, muted));
            for (k = 1; k < r; k++)
                cv_rect(x + 1, bot - h + h * k / r, 10, 1, C_BLACK);
            if (st->chance < 100)
                cv_rect(x + 1, bot - h, 10 * st->chance / 100, 2, C_ORANGE);
        }
        if (idx == ui.step) {          /* the selected step: framed */
            cv_rect(x - 1, top - 2, 14, 1, C_ORANGE), cv_rect(x - 1, bot + 1, 14, 1, C_ORANGE);
            cv_rect(x - 1, top - 2, 1, H + 4, C_ORANGE), cv_rect(x + 12, top - 2, 1, H + 4, C_ORANGE);
        }
    }
    cv_text(5, top, &FONT_T, "STEP", C_LABEL);
    t[0] = 0;
    int_cat(t, ui.step + 1);
    text_cat(t, "/");
    int_cat(t, len);
    cv_text(5, top + 12, &FONT_T, t, C_HOT);
}

/* LOCK 1..4, a lane each: under the track whole, the window's sixteen steps large (a step with a note on a brighter
 * ground), a locked step a bar as high as its lock (a shape being poured orange), the track's own value (what a step
 * not locked plays) a dotted line across; the selected step framed. On the left the step, and how many of the track's
 * steps the lane locks. Locking nothing yet: how to choose what */
static void draw_lock(uint32_t now, int l)
{
    const wz_track_t *tr = sel_tr();
    const int lp = tr->lock_par[l], has = lp < WZ_NPAR, live = has && fill_live(l), win = ui.win[ui.track],
              len = tr->len ? tr->len : 16, muted = track_out(ui.track), top = draw_seq_whole(1) + 2, bot = 134,
              H = bot - top, hot = now - ui.turned_at[0] < 600u || now - ui.turned_at[3] < 600u;
    int s, i, m = 0;
    char t[24];
    for (s = 0; s < 16; s++) {
        const int idx = win * 16 + s, x = 44 + s * 12, v = has ? tr->lock[l][idx] : WZ_NOLOCK;
        if (idx >= len) {
            const uint16_t o = RGB(26, 28, 32);
            cv_rect(x + 1, top, 10, 1, o), cv_rect(x + 1, bot - 1, 10, 1, o);
            cv_rect(x + 1, top, 1, H, o), cv_rect(x + 10, top, 1, H, o);
            continue;
        }
        cv_rect(x + 1, top, 10, H, (tr->step[idx].v & WZ_ON) ? slot_col(ui.track, s, muted)
                                                              : mix565(slot_col(ui.track, s, muted), C_BLACK, 150));
        if (v != WZ_NOLOCK) {
            const int h = 2 + (H - 2) * v / 100;
            cv_rect(x + 1, bot - h, 10, h, live ? C_ORANGE : hot ? RGB(198, 203, 210) : mix565(C_STEEL, C_LABEL, 110));
        }
        if (wz.playing && idx == wz_st.pos[ui.track])
            cv_rect(x + 1, top, 10, 2, C_HOT);
        if (idx == ui.step) {
            cv_rect(x - 1, top - 2, 14, 1, C_ORANGE), cv_rect(x - 1, bot + 1, 14, 1, C_ORANGE);
            cv_rect(x - 1, top - 2, 1, H + 4, C_ORANGE), cv_rect(x + 12, top - 2, 1, H + 4, C_ORANGE);
        }
    }
    cv_text(5, top, &FONT_T, "STEP", C_LABEL);
    t[0] = 0;
    int_cat(t, ui.step + 1);
    text_cat(t, "/");
    int_cat(t, len);
    cv_text(5, top + 12, &FONT_T, t, C_HOT);
    if (!has) {
        static const char *const HINT[2] = {"NOTHING LOCKED", "DEST CHOOSES WHAT"};
        const int w = text_w(&FONT_T, HINT[1]) + 12;
        cv_rect(44 + (192 - w) / 2, top + H / 2 - 16, w, 32, C_BLACK);
        for (i = 0; i < 2; i++)
            cv_text(44 + (192 - text_w(&FONT_T, HINT[i])) / 2, top + H / 2 - 12 + i * 14, &FONT_T, HINT[i],
                    i ? C_LABEL : C_STEEL);
        return;
    }
    {                                  /* (the track's own value) */
        const int y = bot - 2 - (H - 2) * tr->par[lp] / 100;
        for (s = 44; s < 44 + 16 * 12 && s < 44 + (len - win * 16) * 12; s += 4)
            cv_rect(s, y, 2, 1, C_HOT);
    }
    for (i = 0; i < len; i++)
        m += tr->lock[l][i] != WZ_NOLOCK;
    cv_text(5, top + 34, &FONT_T, "LOCKED", C_LABEL);
    t[0] = 0;
    int_cat(t, m);
    cv_text(5, top + 46, &FONT_T, t, m ? C_HOT : C_STEEL);
}

/* seconds as m:ss (90:00), or with hours h:mm:ss */
static void clock_cat(char *t, uint32_t s, int hours)
{
    const uint32_t m = s / 60u % 60u, x = s % 60u;
    if (hours) {
        int_cat(t, (int32_t)(s / 3600u));
        text_cat(t, m < 10u ? ":0" : ":");
    }
    int_cat(t, (int32_t)(hours ? m : s / 60u));
    text_cat(t, x < 10u ? ":0" : ":");
    int_cat(t, (int32_t)x);
}

/* AUTO PLAY's songs in the set so far: where on the arc each began (in rounds of it: endless, an hour a round, the
 * rounds counted here) and its style, for AUTO's strip under the arc, as the columns (LENGTH turned in a set moves
 * the arc still to come, not where the songs played began); kept a frame at a time (set_log), a new set starting it
 * again */
static void set_log(void)
{
    const int run = wz.mode == MODE_AUTO && wz.playing;
    const uint8_t sn = wz_st.song_n;
    const uint32_t sec = wz_st.set_sec;
    const float p = wz_st.set_pos;
    if (!run) {
        setlog.song = 0;
        return;
    }
    if (!setlog.song || sec < setlog.sec)   /* (a new set; its first frame may still show the last set's time) */
        setlog.n = 0, setlog.laps = 0, setlog.song = 0;
    else if (p < setlog.p - 0.5f)      /* (endless: the next hour) */
        setlog.laps++;
    setlog.sec = sec, setlog.p = p;
    if (!sn || sn == setlog.song)      /* (the count is a byte: 0 once in 256 songs, the song before going on) */
        return;
    if (setlog.n == SET_LOG) {         /* (a long one: the oldest go) */
        int i;
        for (i = 1; i < SET_LOG; i++)  /* (no memmove on the device) */
            setlog.at[i - 1] = setlog.at[i], setlog.style[i - 1] = setlog.style[i];
        setlog.n--;
    }
    setlog.at[setlog.n] = (float)setlog.laps + p;
    setlog.style[setlog.n++] = cur_song()->style;
    setlog.song = sn;
}

/* AUTO and AUTO ARC, the same on both: at the top the set's song (blending: into which) and its time; under it the
 * set's arc, sixteen columns (each a sixteenth of the set; endless, of an hour, round and round) and the line the
 * hands read through them; where the set is now, the columns gone hot; under them the set's songs so far, a mark
 * where each began, the one playing orange, and the set's start and end. AUTO ARC frames a column (chosen >= 0, hot
 * while turned) and gives its time */
enum { AR_X0 = 8, AR_CW = 14, AR_W = 16 * AR_CW, AR_Y1 = 116, AR_HT = 95 };
static const uint16_t SET_LEN_S[WZ_NLEN] = {1800, 2700, 3600, 5400, 7200, 3600};
static void arc_head(void)
{
    const int run = wz.mode == MODE_AUTO && wz.playing, endless = wz.auto_len % WZ_NLEN == LEN_ENDLESS;
    char t[40];
    t[0] = 0;
    text_cat(t, "SONG ");
    int_cat(t, wz_st.song_n ? wz_st.song_n : 1);
    if (wz_st.moving && wz.mode == MODE_AUTO) {   /* (blending into the next) */
        text_cat(t, " > ");
        int_cat(t, (wz_st.song_n ? wz_st.song_n : 1) + 1);
        text_cat(t, "   ");
        text_cat(t, wz_style_name(wz_song[wz_st.move_dst & 1u].style));
    } else {
        text_cat(t, "   ");
        text_cat(t, wz_style_name(cur_song()->style));
    }
    cv_text(AR_X0, 2, &FONT_XS, t, C_ORANGE);
    t[0] = 0;
    clock_cat(t, run ? wz_st.set_sec : 0u, endless);
    if (!endless) {
        text_cat(t, " / ");
        clock_cat(t, SET_LEN_S[wz.auto_len % WZ_NLEN], 0);
    }
    cv_text(AR_X0 + AR_W - text_w(&FONT_XS, t), 2, &FONT_XS, t, C_LABEL);
}
#define AR_BACK C_DARK
static void arc_columns(int y1, int ht, int chosen, int hot)
{
    const int run = wz.mode == MODE_AUTO && wz.playing;
    const float pos = run ? wz_st.set_pos : -1.0f;
    int i, py = -1;
    for (i = 0; i < 16; i++) {
        const int x = AR_X0 + i * AR_CW, h = 2 + wz.arc[i] * (ht - 2) / 100,
                  gone = pos >= 0.0f && (float)(i + 1) <= pos * 16.0f;
        cv_rect(x + 1, y1 - ht, AR_CW - 2, ht, i == chosen ? mix565(C_LANE, C_STEEL, 60) : AR_BACK);
        cv_rect(x + 1, y1 - h, AR_CW - 2, h, i == chosen ? (hot ? C_HOT : C_ORANGE)
                                             : gone ? heat(110 + wz.arc[i] * 140 / 100) : mix565(C_LANE, C_STEEL, 150));
    }
    for (i = 0; i < AR_W; i++) {       /* (the line through them) */
        const int y = y1 - 2 - (int)(wz_arc_at(wz.arc, ((float)i + 0.5f) / (float)AR_W) * (float)(ht - 2));
        if (py >= 0 && py != y)
            cv_rect(AR_X0 + i, py < y ? py : y, 1, (py < y ? y - py : py - y) + 1, C_LABEL);
        cv_rect(AR_X0 + i, y, 1, 1, C_LABEL);
        py = y;
    }
    if (pos >= 0.0f)                   /* (now) */
        cv_rect(AR_X0 + (int)(pos * (float)AR_W), y1 - ht - 4, 1, ht + 6, C_HOT);
}
static void arc_foot(int y1)           /* the songs so far (endless: the hour now in, as the columns); start, end */
{
    const int run = wz.mode == MODE_AUTO && wz.playing, sy = y1 + 3;
    char t[24];
    int i;
    cv_rect(AR_X0, sy, AR_W, 3, C_LANE);
    if (run) {
        const float base = (float)setlog.laps, now = base + wz_st.set_pos;
        for (i = 0; i < setlog.n; i++) {
            const float a = setlog.at[i], b = i + 1 < setlog.n ? setlog.at[i + 1] : now;
            int32_t xa, xb;
            if (b < base)
                continue;
            xa = AR_X0 + (int32_t)(((a > base ? a : base) - base) * (float)AR_W);
            xb = AR_X0 + (int32_t)((b - base) * (float)AR_W);
            if (xb > AR_X0 + AR_W)
                xb = AR_X0 + AR_W;
            if (xa > xb)
                xa = xb;
            cv_rect(xa, sy, xb - xa > 1 ? xb - xa : 1, 3, i + 1 == setlog.n ? C_ORANGE
                                                          : mix565(C_LANE, C_STEEL, (i & 1) ? 110 : 60));
            if (a >= base)
                cv_rect(xa, sy - 2, 1, 7, C_LABEL);
        }
    }
    t[0] = 0;
    clock_cat(t, 0, 0);
    cv_text(AR_X0, y1 + 10, &FONT_T, t, C_STEEL);
    t[0] = 0;
    clock_cat(t, SET_LEN_S[wz.auto_len % WZ_NLEN], 0);
    if (wz.auto_len % WZ_NLEN == LEN_ENDLESS)
        text_cat(t, " ...");
    cv_text(AR_X0 + AR_W - text_w(&FONT_T, t), y1 + 10, &FONT_T, t, C_STEEL);
}

static void draw_auto(void)
{
    arc_head();
    arc_columns(AR_Y1, AR_HT, -1, 0);
    arc_foot(AR_Y1);
}

static void draw_arc(void)
{
    const int c = ui.arc_col & 15, hot = plat_ms() - ui.turned_at[1] < 600u;
    const uint32_t len = SET_LEN_S[wz.auto_len % WZ_NLEN];
    char t[32];
    arc_head();
    arc_columns(AR_Y1, AR_HT, c, hot);
    arc_foot(AR_Y1);
    t[0] = 0;
    clock_cat(t, len * (uint32_t)c / 16u, 0);
    text_cat(t, " - ");
    clock_cat(t, len * (uint32_t)(c + 1) / 16u, 0);
    cv_text(AR_X0 + (AR_W - text_w(&FONT_T, t)) / 2, AR_Y1 + 10, &FONT_T, t, C_ORANGE);
}

/* ARP on a drum, ARP 2: its bars, one row each (the last, VARY's, in orange), each step's height its velocity; the
 * window's row (the white keys', SELECT's) on a lighter ground */
static void draw_part(void)
{
    const wz_track_t *tr = sel_tr();
    int len = tr->len ? tr->len : 16, rows = (len + 15) / 16, rh = clampi(80 / rows, 20, 44), r, q;
    char t[24];
    draw_track_title();
    for (r = 0; r < rows; r++) {
        int y = 38 + r * rh;
        const int win = rows > 1 && r == ui.win[ui.track];
        if (win)
            cv_rect(20, y, 200, rh - 1, C_LANE);
        t[0] = 0;
        int_cat(t, r + 1);
        cv_text(6, y + rh - 15, &FONT_T, t, r == rows - 1 && rows > 1 ? C_ORANGE : win ? C_LABEL : C_STEEL);
        for (q = 0; q < 16 && r * 16 + q < len; q++) {
            const wz_step_t *st = &tr->step[r * 16 + q];
            int x = 22 + q * 12 + (q >> 2) * 3, i = r * 16 + q;
            cv_rect(x, y + rh - 3, 10, 1, (q & 3) == 0 ? C_STEEL : win ? C_FAINT : C_LANE);
            if (st->v & WZ_ON) {
                int v = st->v & 127, h = 2 + (rh - 7) * v / 127;
                cv_rect(x, y + rh - 4 - h, 10, h, i == wz_st.pos[ui.track] && wz.playing ? C_HOT : heat(80 + v));
                if (st->ratchet > 1)   /* (a roll: a notch across it) */
                    cv_rect(x, y + rh - 4 - h / 2, 10, 1, C_BLACK);
            }
        }
    }
    t[0] = 0;
    text_cat(t, wz_style_name(sel_song()->style));
    {
        int32_t x = cv_text(8, 122, &FONT_XS, t, C_ORANGE);
        const part_t *p = part_of(ui.track);
        if (p && p->idx && p->from != sel_song()->style) {   /* (NEW's part from a style near it) */
            t[0] = 0;
            text_cat(t, "FROM ");
            text_cat(t, wz_style_name(p->from));
            cv_text(x + 10, 122, &FONT_XS, t, C_STEEL);
        }
    }
}

/* ARP on a pitched track: above, the track whole as on SEQ; below, the window's sixteen notes, each under its step,
 * against the root's octaves (a faint line each, named as the engine plays them; the scale's other notes no line): a step
 * that sounds an orange dash, white-hot as it plays, one that does not a steel tick */
static void draw_arp(void)
{
    const wz_track_t *tr = sel_tr();
    const wz_song_t *sg = sel_song();
    int top = draw_seq_whole(0), mid = top + 44, s, n, win = ui.win[ui.track], root = sg->root % 12u;
    int len = tr->len ? tr->len : 16;
    char t[24];
    for (n = -20; n <= 19; n++) {      /* (two a semitone, the root at mid) */
        int pc = (n % 12 + 12) % 12, y = mid - n * 2;
        if (pc == 0) {                 /* (the octave the track's root sits in, as the engine plays it) */
            int base = ui.track == T_LOW || ui.track == T_ATMOS ? 36 : 48;
            if (ui.track != T_STAB && root > 5)
                base -= 12;
            t[0] = 0;
            text_cat(t, NOTE_NAME[root]);
            int_cat(t, (base + root + n) / 12 - 1);
            cv_rect(43, y, 195, 1, n == 0 ? C_STEEL : C_FAINT);
            cv_text(5, y - 5, &FONT_T, t, n == 0 ? C_LABEL : C_STEEL);
        }
    }
    for (s = 0; s < 16; s++) {
        int idx = win * 16 + s, x = 44 + s * 12, y;
        if (idx >= len)
            continue;
        y = clampi(mid - tr->step[idx].note * 2, mid - 40, mid + 42);
        if (tr->step[idx].v & WZ_ON)
            cv_rect(x + 1, y - 1, 10, 3, idx == wz_st.pos[ui.track] && wz.playing ? C_HOT : C_ORANGE);
        else
            cv_rect(x + 4, y, 4, 1, C_STEEL);
    }
}

/* GLO's last minute: each second's LOAD and PEAK (permille), the newest at ld_w - 1 */
enum { LD_N = 56 };
static uint16_t ld_avg[LD_N], ld_pk[LD_N];
static uint8_t ld_w, ld_n;

static void draw_glo(void)
{
    char t[24];
    int i;
    static const char *const LN[3] = {"LOAD", "PEAK", "MAX"};   /* (MAX: PEAK's highest since PLAY, on any page) */
    const uint32_t lv[3] = {ui.load_avg, ui.load_peak, ui.load_max};
    for (i = 0; i < 3; i++) {
        cv_text(8 + i * 56, 2, &FONT_T, LN[i], C_LABEL);
        int_text((int32_t)(lv[i] / 10u), t);
        text_cat(t, "%");
        cv_text(8 + i * 56, 14, &FONT_M, t, i && lv[i] > 700u ? C_ORANGE : C_HOT);
    }
    cv_text(176, 6, &FONT_T, wz_two_used() ? "2 CORES" : "1 CORE", C_LABEL);
    int_text((int32_t)plat_xruns(), t);
    text_cat(t, " XRUN");
    cv_text(176, 20, &FONT_T, t, C_LABEL);
    for (i = 0; i < WZ_NTRACK + 1; i++) {   /* each track's share, and the bus's (% x10 of a block) */
        int x = 8 + (i % 6) * 38, y = 50 + (i / 6) * 32, v = (int)ui.part[i == WZ_NTRACK ? WZ_TICK_BUS : i];
        cv_text(x, y, &FONT_T, i == WZ_NTRACK ? "BUS" : wz_track_name(i), C_LABEL);
        int_text(v / 10, t);
        text_cat(t, ".");
        int_cat(t, v % 10);
        cv_text(x, y + 13, &FONT_T, t, C_ORANGE);
    }
    {                                  /* the last minute: a bar a second, LOAD, PEAK a mark over it (orange; over
                                        * 90 %, hot); the line at 90 %; the newest at the right */
        enum { GX = 8, GY = 118, GH = 22 };   /* (under BLOCKS OVER 90 %, not behind it) */
        cv_rect(GX, GY + GH, LD_N * 4, 1, C_FAINT);
        for (i = 0; i < LD_N * 4; i += 3)
            cv_rect(GX + i, GY + GH - GH * 9 / 10, 1, 1, C_STEEL);
        for (i = 0; i < ld_n; i++) {
            const int k = (ld_w + LD_N - ld_n + i) % LD_N, x = GX + (LD_N - ld_n + i) * 4,
                      a = ld_avg[k] > 1000u ? 1000 : ld_avg[k], p = ld_pk[k] > 1000u ? 1000 : ld_pk[k],
                      ha = a * GH / 1000, hp = p * GH / 1000;
            if (ha > 0)
                cv_rect(x, GY + GH - ha, 3, ha, heat(70 + a * 160 / 1000));
            cv_rect(x, GY + GH - hp - 1, 3, 1, p > 900 ? C_HOT : C_ORANGE);
        }
    }
    if (st_over) {                     /* (blocks the render took over 90 % of: none, nothing shown) */
        t[0] = 0;
        int_text((int32_t)st_over, t);
        text_cat(t, " BLOCKS OVER 90%");
        cv_text(8, 105, &FONT_T, t, C_ORANGE);
    }
}

/* the lists' columns (PRESETS' and SAVE's): the name, a saved song's style (or NEW SONG, EMPTY), its key, its tempo */
enum { LIST_STYLE_X = 76, LIST_KEY_X = 110 };
/* SAVE's list: the eight USER slots, the one chosen on an ember band with a mark at its left; each its name, and its
 * song's style, key and tempo, or EMPTY; the song playing's name orange; under them, what SAVE does there */
static void draw_save(void)
{
    const char *playing = cur_song()->name;
    const int sel_has = user_has[ui.save_slot];
    int i;
    int32_t x;
    for (i = 0; i < NUSER; i++) {
        const int y = i * 16, sel = i == ui.save_slot;
        const uint16_t dim = sel ? C_LABEL : mix565(C_STEEL, C_LABEL, 128);
        char nm[12], t[24];
        int k;
        user_title(i, nm);
        for (k = 0; nm[k] && nm[k] == playing[k]; k++)
            ;
        if (sel) {
            cv_rect(0, y, 230, 16, mix565(C_BLACK, C_EMBER, 80));
            cv_rect(0, y, 3, 16, C_ORANGE);
        }
        cv_text(10, y + 1, &FONT_XS, nm, sel ? C_HOT : !nm[k] && !playing[k] ? C_ORANGE : C_LABEL);
        if (!user_has[i]) {
            cv_text(LIST_STYLE_X, y + 1, &FONT_XS, "EMPTY", mix565(C_BLACK, dim, 150));
            continue;
        }
        cv_text(LIST_STYLE_X, y + 1, &FONT_XS, STYLE_ABBR[user_style[i]], dim);
        if (rinfo[i].ok != 1)          /* (not yet found: a frame or two) */
            continue;
        text_cpy(t, NOTE_NAME[rinfo[i].root], 24);
        text_cat(t, " ");
        text_cat(t, wz_scale_name(rinfo[i].scale));
        cv_text(LIST_KEY_X, y + 1, &FONT_XS, t, dim);
        int_text((rinfo[i].bpm10 + 5) / 10, t);
        cv_text(226 - text_w(&FONT_XS, t), y + 1, &FONT_XS, t, dim);
    }
    x = cv_text(10, 131, &FONT_T, "SAVE:", C_STEEL);
    x = cv_text(x + 4, 131, &FONT_T, sel_has ? "OVERWRITE" : "SAVE HERE", sel_has ? C_HOT : C_ORANGE);
    if (sel_has) {
        x = cv_text(x + 12, 131, &FONT_T, "HOLD SAVE:", C_STEEL);
        cv_text(x + 4, 131, &FONT_T, "CLEAR", C_ORANGE);
    }
}

/* PRESETS' list: seven songs around the one chosen (on an ember band, a mark at its left), each its name, key and
 * tempo; the song playing's name orange; at the right, where the seven are in the whole list; under them, what takes
 * it */
/* PRESETS' map, over three rows of the list right of the names (not the chosen row, nor the next): the song chosen
 * against the one playing. Left, the dots: every song found so far, placed from the middle (the song playing) along
 * the two ways the presets differ most (MAP_AXIS): right hotter (busier, more driven, faster), up wetter (more of the
 * sends, more of the pitched tracks, LOW busier, slower); as near as the chosen one is, so near the map looks
 * (the chosen one MAP_FIT of the way to the edge, between MAP_ZMIN and MAP_ZMAX), those past the edge not drawn; the
 * chosen one hot, a line to it. All glide (MAP_GLIDE_MS): the chosen dot and the zoom from song to song, the whole
 * map when the song playing changes (a move, a song taken: from where it was last drawn).
 * Right, how it moves, two columns of four: TEMPO (from the tempo now), BUSY, DRIVE, SWING, SPACE (the sends), LOW
 * (its hits) from the middle line, right up; KEY, its scale's notes the one then has not, and PARTS, the tracks that
 * start or stop, a cell each */
enum { MAP_X = 56, MAP_W = 174, MAP_H = 52, MAP_HW = 22, MAP_HH = 21, MAP_CX = 81, MAP_BW = 12 };
#define MAP_FIT 0.7f                   /* (the chosen dot: this much of the way from the middle to the edge) */
#define MAP_ZMIN 5.0f                  /* (px per the presets' spread: all the presets on the map, from any of them) */
#define MAP_ZMAX 60.0f                 /* (the closest: about the five nearest on the map) */
#define MAP_GLIDE_MS 40.0f             /* (the glides' pace: a step's share of the way dt / (dt + this)) */
/* the map's axes (tools/map_axes.py: the presets' first two principal components, each over the presets' spread):
 * each the sum of a place's busy, pitched share (%), DRIVE, sends, LOW's hits, tempo and SWING times these */
static const float MAP_AXIS[2][7] = {
    {0.02147f, 0.01842f, 0.02101f, -0.01712f, 0.07374f, 0.04715f, -0.00931f},
    {-0.00178f, 0.04332f, 0.00042f, 0.18752f, 0.10991f, -0.06902f, 0.00073f},
};
static struct {
    float vx, vy, cx, cy, lz;          /* the middle as drawn (gliding to the song playing's place), the chosen dot,
                                        * the zoom (log2, px per the presets' spread) */
    uint32_t at;                       /* (the last frame's time) */
    uint8_t live, seen, cur;           /* the list shown last frame; the middle ever drawn; the chosen dot */
} mapv;
static int row_place(int p, place_t *pl)   /* row p's place (BACK: the song kept), 0 none (yet) */
{
    if (p == P_BACK) {
        if (!back_has)
            return 0;
        place_of(&song_back, pl);
        return 1;
    }
    if (p < 0 || p >= NPRESET || rinfo[p].ok != 1)
        return 0;
    pl->busy10 = rinfo[p].busy10, pl->bpm10 = pl->tempo10 = rinfo[p].bpm10, pl->share = rinfo[p].share;
    pl->drive = rinfo[p].drive, pl->root = rinfo[p].root, pl->scale = rinfo[p].scale;
    pl->swing = rinfo[p].swing, pl->space = rinfo[p].space, pl->low10 = rinfo[p].low10, pl->parts = rinfo[p].parts;
    return 1;
}
static void map_at(const place_t *pl, float *ax, float *ay)   /* pl on the map's axes (in the presets' spreads) */
{
    const float f[7] = {(float)pl->busy10 * 0.1f, (float)pl->share, (float)pl->drive, (float)pl->space,
                        (float)pl->low10 * 0.1f, (float)pl->bpm10 * 0.1f, (float)pl->swing};
    int i;
    *ax = *ay = 0.0f;
    for (i = 0; i < 7; i++) {
        *ax += MAP_AXIS[0][i] * f[i];
        *ay += MAP_AXIS[1][i] * f[i];
    }
}
static float map_zoom(void)   /* the zoom for the chosen song (px per the presets' spread; none: as drawn) */
{
    place_t c;
    float ax, ay, bx, by, d;
    if (!row_place(ui.preset, &c))
        return fm_exp2f(mapv.lz);
    map_at(&c, &ax, &ay);
    map_at(&map_base, &bx, &by);
    d = fm_maxf(fm_fabsf(ax - bx) / (float)MAP_HW, fm_fabsf(ay - by) / (float)MAP_HH);   /* (the edge it nears) */
    return d * MAP_ZMAX < MAP_FIT ? MAP_ZMAX : fm_maxf(MAP_FIT / d, MAP_ZMIN);
}
static int map_px(float d) { d = fm_clampf(d, -999.0f, 999.0f); return (int)(d < 0.0f ? d - 0.5f : d + 0.5f); }
static void map_xy(const place_t *pl, int *x, int *y)   /* pl's dot from the middle, the song playing (settled) */
{
    float ax, ay, bx, by, z = map_zoom();
    map_at(pl, &ax, &ay);
    map_at(&map_base, &bx, &by);
    *x = map_px((ax - bx) * z);
    *y = -map_px((ay - by) * z);
}
static float map_glide(float v, float to, float a) { v += (to - v) * a; return fm_fabsf(to - v) < 0.004f ? to : v; }
/* each frame: the middle, the song as it plays; the drawn middle and chosen dot a step on toward theirs (the first
 * time, at once) */
static void map_frame(uint32_t now)
{
    place_t c;
    float bx, by, dt, a;
    if (!ui.list_open) {
        mapv.live = 0;
        return;
    }
    dt = mapv.live ? (float)(now - mapv.at) : 0.0f;   /* (the list just shown: no step yet) */
    if (dt > 100.0f)
        dt = 100.0f;
    a = dt / (dt + MAP_GLIDE_MS);
    mapv.live = 1;
    mapv.at = now;
    place_of(0, &map_base);
    map_at(&map_base, &bx, &by);
    if (!mapv.seen)
        mapv.vx = bx, mapv.vy = by, mapv.lz = fm_log2f(MAP_ZMAX), mapv.seen = 1;
    mapv.vx = map_glide(mapv.vx, bx, a);
    mapv.vy = map_glide(mapv.vy, by, a);
    mapv.lz = map_glide(mapv.lz, fm_log2f(map_zoom()), a);
    if (row_place(ui.preset, &c)) {
        float cx, cy;
        map_at(&c, &cx, &cy);
        if (!mapv.cur)
            mapv.cx = cx, mapv.cy = cy, mapv.cur = 1;
        mapv.cx = map_glide(mapv.cx, cx, a);
        mapv.cy = map_glide(mapv.cy, cy, a);
    }
}
static int map_cells(unsigned m)   /* (the bits set) */
{
    int k = 0;
    for (; m; m &= m - 1u)
        k++;
    return k;
}
static uint16_t key_notes(int root, int scale)   /* the scale's pitch classes, a bit each */
{
    int8_t n[7];
    uint16_t m = 0;
    int i;
    wz_scale_notes(scale, n);
    for (i = 0; i < 7; i++)
        m |= (uint16_t)(1u << (unsigned)((root + n[i] + 120) % 12));
    return m;
}
static int map_key(const place_t *pl)   /* KEY: pl's notes the middle's scale has not (0..7) */
{
    return map_cells((unsigned)(key_notes(pl->root, pl->scale) & ~key_notes(map_base.root, map_base.scale)));
}
static int map_bar(int d, int full) { return clampi(d * MAP_BW / full, -MAP_BW, MAP_BW); }
/* meter i (0..7: TEMPO BUSY DRIVE KEY, SWING SPACE LOW PARTS) of the chosen song c: a bar's length from the middle,
 * or the cells lit */
static int map_meter(int i, const place_t *c)
{
    const place_t *b = &map_base;
    switch (i) {
    case 0: return map_bar((int)c->bpm10 - (int)b->tempo10, 120);   /* (12 BPM, from the tempo now) */
    case 1: return map_bar((int)c->busy10 - (int)b->busy10, 250);
    case 2: return map_bar((int)c->drive - (int)b->drive, 30);
    case 3: return map_key(c);
    case 4: return map_bar((int)c->swing - (int)b->swing, 40);
    case 5: return map_bar((int)c->space - (int)b->space, 10);
    case 6: return map_bar((int)c->low10 - (int)b->low10, 80);
    default: return map_cells((unsigned)(c->parts ^ b->parts));
    }
}
static void draw_map(int sel)
{
    static const char *const NAME[8] = {"TEMPO", "BUSY", "DRIVE", "KEY", "SWING", "SPACE", "LOW", "PARTS"};
    static const int16_t LX[2] = {107, 167}, BX[2] = {150, 209};   /* (each column's labels, its bars' middle) */
    const int y0 = sel <= 2 ? 72 : 0, cy = y0 + 1 + MAP_H / 2;   /* (the chosen row third: the last three; near the end,
                                                                  * the first three) */
    const uint16_t grid = mix565(C_DARK, C_FAINT, 150), dim = mix565(C_STEEL, C_LABEL, 128);
    place_t c, q;
    float ax, ay;
    const float z = fm_exp2f(mapv.lz);
    int has = row_place(ui.preset, &c), p, x, y, i;
    cv_rect(MAP_X, y0 + 1, MAP_W, MAP_H, C_FAINT);
    cv_rect(MAP_X + 1, y0 + 2, MAP_W - 2, MAP_H - 2, C_DARK);
    cv_rect(MAP_CX - MAP_HW, cy, 2 * MAP_HW + 1, 1, grid);
    cv_rect(MAP_CX, cy - MAP_HH, 1, 2 * MAP_HH + 1, grid);
    for (p = 0; p < NPRESET; p++)
        if (row_place(p, &q)) {
            map_at(&q, &ax, &ay);
            x = map_px((ax - mapv.vx) * z), y = -map_px((ay - mapv.vy) * z);
            if (x >= -MAP_HW && x <= MAP_HW && y >= -MAP_HH && y <= MAP_HH)   /* (past the edge: not drawn) */
                cv_rect(MAP_CX + x, cy + y, 2, 2, C_STEEL);
        }
    cv_rect(MAP_CX - 2, cy - 2, 5, 5, C_LABEL);   /* (the middle: a ring) */
    cv_rect(MAP_CX - 1, cy - 1, 3, 3, C_DARK);
    if (has) {
        if (mapv.cur)                  /* (gliding: where it is drawn) */
            ax = mapv.cx, ay = mapv.cy;
        else
            map_at(&c, &ax, &ay);
        x = clampi(map_px((ax - mapv.vx) * z), -MAP_HW, MAP_HW);   /* (gliding out ahead of the zoom: the edge) */
        y = clampi(-map_px((ay - mapv.vy) * z), -MAP_HH, MAP_HH);
        cv_line(MAP_CX, cy, MAP_CX + x, cy + y, C_ORANGE);
        cv_rect(MAP_CX + x - 1, cy + y - 1, 3, 3, C_HOT);
    }
    for (i = 0; i < 8; i++) {
        const int col = i / 4, ty = y0 + 3 + (i % 4) * 12, by = ty + 4, bx = BX[col];
        const int v = has ? map_meter(i, &c) : 0;
        cv_text(LX[col], ty, &FONT_T, NAME[i], dim);
        if (i == 3 || i == 7) {        /* (KEY, PARTS: seven cells; PARTS' last for seven or more) */
            int j;
            for (j = 0; j < 7; j++)
                cv_rect(bx - MAP_BW - 1 + j * 4, by, 3, 5, j < v ? C_ORANGE : C_FAINT);
            continue;
        }
        cv_rect(bx - MAP_BW, by + 2, 2 * MAP_BW + 1, 1, C_FAINT);
        cv_rect(bx, by - 1, 1, 7, C_STEEL);
        if (v > 0)
            cv_rect(bx + 1, by, v, 5, C_ORANGE);
        else if (v < 0)
            cv_rect(bx + v, by, -v, 5, C_ORANGE);
    }
}
static void draw_presets(void)
{
    int lo = back_has ? P_BACK : 0, n = NPRESET - lo, top = clampi(ui.preset - 2, lo, NPRESET - 7), i;   /* (chosen: the third row) */
    const char *playing = cur_song()->name;
    for (i = 0; i < 7; i++) {
        int p = top + i, y = i * 18, sel = p == ui.preset, root = 0, scale = 0, bpm10 = 0, known = 0, k;
        char nm[16], t[24];
        uint16_t dim = sel ? C_LABEL : mix565(C_STEEL, C_LABEL, 128);
        if (sel) {
            cv_rect(0, y, 230, 17, mix565(C_BLACK, C_EMBER, 80));
            cv_rect(0, y, 3, 17, C_ORANGE);
        }
        if (p == P_BACK)
            text_cpy(nm, "BACK", 16);
        else
            preset_title(p, nm);
        for (k = 0; p != P_BACK && nm[k] && nm[k] == playing[k]; k++)
            ;
        cv_text(10, sel ? y + 1 : y + 2, sel ? &FONT_B : &FONT_XS, nm,
                    sel ? C_HOT : p != P_BACK && !nm[k] && !playing[k] ? C_ORANGE : C_LABEL);
        if (p >= 0 && p < NUSER && user_has[p])   /* (a saved song's style, its name being its slot) */
            cv_text(LIST_STYLE_X, y + 2, &FONT_XS, STYLE_ABBR[user_style[p]], dim);
        if (p == P_BACK) {
            root = song_back.root % 12u, scale = song_back.scale, bpm10 = song_back.bpm10, known = 1;
        } else if (p < NUSER && !user_has[p]) {
            cv_text(LIST_STYLE_X, y + 2, &FONT_XS, "NEW SONG", dim);
            continue;
        } else if (rinfo[p].ok == 1)
            root = rinfo[p].root, scale = rinfo[p].scale, bpm10 = rinfo[p].bpm10, known = 1;
        if (!known)                    /* (not yet found: a frame or two) */
            continue;
        text_cpy(t, NOTE_NAME[root], 24);
        text_cat(t, " ");
        text_cat(t, wz_scale_name(scale));
        cv_text(LIST_KEY_X, y + 2, &FONT_XS, t, dim);
        int_text((bpm10 + 5) / 10, t);
        cv_text(226 - text_w(&FONT_XS, t), y + 2, &FONT_XS, t, dim);
    }
    {                                  /* where the seven are among them all */
        int h = 124 * 7 / n < 6 ? 6 : 124 * 7 / n;
        cv_rect(235, 1, 1, 124, C_FAINT);
        cv_rect(234, 1 + (top - lo) * (124 - h) / (n - 7), 3, h, C_ORANGE);
    }
    {                                  /* (what takes it, as SAVE's list says what SAVE does) */
        int32_t x = cv_text(10, 131, &FONT_T, "ANY KEY:", C_STEEL);
        cv_text(x + 4, 131, &FONT_T, "LOAD", C_ORANGE);
    }
    draw_map(ui.preset - top);
}

/* HOME while SPACE or DRIVE is turned (and a moment after), over the lanes: what the knob does.
 * SPACE: a hit and what comes back of it, the echo's repeats (FX's FEEDBACK) and the reverb's tail (FX's SIZE), as
 * high as SPACE sends and returns them (none at 0); under it the echo and the reverb coming back now, as on FX.
 * DRIVE: the curve the whole mix goes through (in across, out up; the straight line: as it is), and a loud wave
 * through it, flattened as DRIVE pushes it */
/* (wz.c's clip3) */
static float soft3(float x) { return x > 1.5f ? 1.0f : x < -1.5f ? -1.0f : x - 0.148148148f * x * x * x; }
static void draw_home_pic(void)
{
    const int k = ui.home_pic, v = wz.macro[k];
    int32_t i, x;
    cv_text(8, 2, &FONT_XS, k == 1 ? "SPACE" : "DRIVE", C_ORANGE);
    cv_text(8 + text_w(&FONT_XS, "SPACE") + 10, 6, &FONT_T, k == 1 ? "THE DELAY AND REVERB OF THE MIX" :
            "THE WHOLE MIX PUSHED HARDER", C_LABEL);
    if (k == 1) {
        const float ret = v >= 50 ? 0.4f + 1.2f * (float)v * 0.01f : (float)v * 0.02f,
                    amt = ret * (v > 50 ? 1.0f + (float)(v - 50) * 0.02f : 1.0f),
                    fb = 0.85f * (float)wz.fxk[1] * 0.01f, len = 30.0f + 1.4f * (float)wz.fxk[2];
        const int32_t base = 104, eh = (int32_t)(70.0f * fm_minf(0.3f * amt, 1.0f)),
                      rh = (int32_t)(70.0f * fm_minf(0.25f * amt, 1.0f));
        float tap = (float)eh;
        cv_rect(8, base, 224, 1, C_FAINT);
        for (x = 20; x < 232; x++) {   /* (the reverb's tail) */
            const int32_t h = (int32_t)((float)rh * fm_exp2f(-(float)(x - 20) / len * 1.4427f));
            if (h > 0)
                cv_rect(x, base - h, 1, h, heat(70 + h));
        }
        for (x = 14 + 26, i = 0; x < 228 && tap >= 1.0f; x += 26, i++, tap *= fb)   /* (the echo's repeats) */
            cv_rect(x, base - (int32_t)tap, 3, (int32_t)tap, heat(150 + (int)tap));
        cv_rect(12, base - 72, 3, 72, C_HOT);   /* (the hit) */
        for (i = 0; i < 2; i++) {      /* (what comes back now, as on FX) */
            static const char *const GRP[2] = {"DELAY", "REVERB"};
            const int32_t gx = 6 + i * 118, m = i ? wz_st.rev_m : wz_st.echo_m,
                          x0 = gx + text_w(&FONT_T, GRP[i]) + 6, w = gx + 106 - x0;
            cv_text(gx, 120, &FONT_T, GRP[i], C_LABEL);
            cv_rect(x0, 124, w, 4, C_LANE);
            cv_rect(x0, 124, w * m / 255, 4, heat(90 + m / 2));
        }
        return;
    }
    {
        enum { CX = 64, CY = 74, CH = 46, WX = 128, WW = 104 };
        const float drv = (float)v * 0.01f, md = v > 30 ? (float)(v - 30) * (1.0f / 70.0f) : 0.0f,
                    mdg = 1.0f + 0.6f * md, mdo = (1.0f + 0.25f * md) / mdg, mdw = md * (2.0f - md);
        int32_t py = 0, pw = 0;
        cv_rect(CX - CH, CY, 2 * CH, 1, C_FAINT);
        cv_rect(CX, CY - CH, 1, 2 * CH, C_FAINT);
        cv_rect(WX, CY, WW, 1, C_FAINT);
        for (i = -CH; i <= CH; i++) {  /* (the curve: the drums' drive, then the mix's; in -1.6 .. 1.6) */
            const float in = (float)i * (1.6f / (float)CH),
                        d = soft3((1.0f + 1.5f * drv) * in) / (1.0f + 0.5f * drv),
                        o = d + mdw * (soft3(mdg * d) * mdo - d);   /* (as the bus: blended in) */
            const int32_t y = CY - (int32_t)(o * ((float)CH / 1.6f));
            cv_rect(CX + i, CY - i, 1, 1, C_STEEL);   /* (as it is) */
            if (i > -CH)
                cv_rect(CX + i, py < y ? py : y, 2, (py < y ? y - py : py - y) + 2, C_ORANGE);
            py = y;
        }
        for (i = 0; i < WW; i++) {     /* (a loud wave, and what comes out) */
            const float in = 1.5f * fm_sinf((float)i * (6.2831853f / (float)WW)),
                        d = soft3((1.0f + 1.5f * drv) * in) / (1.0f + 0.5f * drv),
                        o = d + mdw * (soft3(mdg * d) * mdo - d);   /* (as the bus: blended in) */
            const int32_t yi = CY - (int32_t)(in * ((float)CH / 1.6f)), y = CY - (int32_t)(o * ((float)CH / 1.6f));
            cv_rect(WX + i, yi, 1, 1, C_STEEL);
            if (i)
                cv_rect(WX + i, pw < y ? pw : y, 2, (pw < y ? y - pw : pw - y) + 2, C_HOT);
            pw = y;
        }
        cv_text(CX - CH, CY + CH + 4, &FONT_T, "IN > OUT", C_STEEL);
        cv_text(WX, CY + CH + 4, &FONT_T, "A LOUD WAVE", C_STEEL);
    }
}

static void draw_main(uint32_t now)
{
    const int listed = ui.list_open;
    wz.scope_t = (uint8_t)(!listed && !ui.save_open && (ui.page == PG_EDIT1 || ui.page == PG_EDIT2) ? ui.track : 255);
    cv_begin(240, 144, C_BLACK);
    if (ui.save_open) {
        draw_save();
        cv_blit(0, 32);
        return;
    }
    if (listed) {
        draw_presets();
        cv_blit(0, 32);
        return;
    }
    if (ui.page == PG_HOME && ui.home_pic && now - ui.home_pic_at < 1200u) {
        draw_home_pic();
        cv_blit(0, 32);
        return;
    }
    switch (ui.page) {
    case PG_HOME: draw_lanes(now, 5, 12); break;
    case PG_TRIG: draw_trig(now); break;
    case PG_AUTO: draw_auto(); break;
    case PG_STEP: draw_step(); break;
    case PG_LOCK: case PG_LOCK2: case PG_LOCK3: case PG_LOCK4: draw_lock(now, lock_lane(ui.page)); break;
    case PG_EDIT1: case PG_EDIT2: draw_edit(now); break;
    case PG_ENV: case PG_ENV2: case PG_ENV3: draw_track_title(); draw_env(now); break;
    case PG_LFO: case PG_LFO2: draw_track_title(); draw_lfo(ui.page == PG_LFO2); draw_gauges(now, 72); break;
    case PG_MIX: draw_mix(); break;
    case PG_FX: case PG_REVERB: draw_fx(ui.page == PG_REVERB); break;
    case PG_MASTER: draw_master(); break;
    case PG_ARC: draw_arc(); break;
    case PG_ARP:
        if (pitched(ui.track))
            draw_arp();
        else
            draw_part();
        break;
    case PG_ARP2: draw_part(); break;
    default: draw_glo(); break;
    }
    cv_blit(0, 32);
}

/* ---------------------------------------------------------------- intro --- */
/* the boot's pass through the mill, 3.6 s (any key, button or knob ends it, and does what it does): two steel rolls
 * turning, the name cold above them; a glowing slab comes in from the left on a table of rollers, is bitten and leaves
 * the rolls as a thin strip on another, white-hot at the bite and cooling to its end, sparks thrown off; the name's
 * letters heat white as the pass goes under them and cool to orange; TECHNO under the rolls; it all fades, then the
 * pages. The white keys' lights follow the heat. The splash is its frame at 0.4 s, so the boot's screen runs on into it
 */
enum { INTRO_FROM = 400, INTRO_MS = 3600, INTRO_FADE = 3250, INTRO_CALM = 250, IN_GAP = 126, IN_R = 30,
       IN_TOUCH = 1020, IN_BITE = 1100 };   /* (the slab's front at the rolls' faces, x 104; at the bite, x 120) */
static uint32_t intro_t0, intro_ev;    /* (its start; the touches counted then: one more ends it) */

static void intro_start(void)
{
    intro_on = 1, intro_t0 = plat_ms() - INTRO_FROM, intro_ev = in_events;
}
static int32_t in_oy;                  /* (the band drawn: its first screen row) */
static uint32_t in_fade;               /* (the whole picture's light, 0..255) */
static uint16_t in_c(uint16_t c) { return in_fade >= 255u ? c : mix565(C_BLACK, c, (int)in_fade); }
static void in_rect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t c) { cv_rect(x, y - in_oy, w, h, in_c(c)); }

/* where the pass has got to over the name (its heat's front, a screen x) */
static int32_t in_front(uint32_t t) { return t < 700u ? -1000 : (int32_t)((t - 700u) * 3u / 10u) + 20; }

/* a roll: a steel disc lit from above, its face's three marks turning (dir: which way), the strip's glow on its edge
 * at the bite (glow 0..255, below: the lower roll) */
static void in_roll(int32_t cy, float ang, int below, int glow)
{
    int32_t y, k;
    for (y = -IN_R; y <= IN_R; y++) {
        int32_t hw = 0, r2 = IN_R * IN_R - y * y, lit = below ? 150 - (y + IN_R) * 80 / (2 * IN_R)
                                                              : 230 - (y + IN_R) * 160 / (2 * IN_R);
        uint16_t c;
        while ((hw + 1) * (hw + 1) <= r2)
            hw++;
        c = mix565(C_FAINT, C_LABEL, lit < 0 ? 0 : lit > 255 ? 255 : lit);
        if (glow && (below ? y < -IN_R + 10 : y > IN_R - 10))   /* (the bite's heat on its edge) */
            c = mix565(c, C_ORANGE, glow * (10 - (below ? y + IN_R : IN_R - y)) / 14);
        in_rect(120 - hw, cy + y, 2 * hw + 1, 1, hw > 1 ? C_FAINT : C_DARK);
        if (hw > 2)
            in_rect(120 - hw + 1, cy + y, 2 * hw - 1, 1, c);
    }
    for (k = 0; k < 64; k++) {         /* (a groove round the face, and its six bolts turning) */
        const float a = (float)k * 0.0981748f;
        in_rect(120 + (int32_t)(fm_cosf(a) * (float)(IN_R - 11)), cy + (int32_t)(fm_sinf(a) * (float)(IN_R - 11)), 1,
                1, C_STEEL);
    }
    for (k = 0; k < 6; k++) {
        const float a = ang + (float)k * 1.0471976f;
        in_rect(119 + (int32_t)(fm_cosf(a) * (float)(IN_R - 6)), cy - 1 + (int32_t)(fm_sinf(a) * (float)(IN_R - 6)),
                3, 3, C_DARK);
    }
    for (y = -6; y <= 6; y++) {        /* (the axle) */
        int32_t hw = 0;
        while ((hw + 1) * (hw + 1) <= 36 - y * y)
            hw++;
        in_rect(120 - hw, cy + y, 2 * hw + 1, 1, y < -2 ? C_STEEL : C_DARK);
    }
}

/* the table: a run of rollers from x0 to x1, their tops at y top (where the steel lies on them) */
static void in_table(int32_t x0, int32_t x1, int32_t top)
{
    int32_t x;
    for (x = x0; x + 7 <= x1; x += 13) {   /* (a disc of 7, lit from above, its axle dark) */
        in_rect(x + 2, top, 3, 1, mix565(C_STEEL, C_LABEL, 150));
        in_rect(x + 1, top + 1, 5, 1, mix565(C_STEEL, C_LABEL, 80));
        in_rect(x, top + 2, 7, 3, C_STEEL);
        in_rect(x + 1, top + 5, 5, 1, mix565(C_STEEL, C_FAINT, 140));
        in_rect(x + 2, top + 6, 3, 1, C_FAINT);
        in_rect(x + 3, top + 3, 1, 1, C_DARK);
    }
}

static void intro_band(uint32_t t)
{
    const float ang = (float)t * 0.0055f;
    const int32_t front = in_front(t), slab = t < 300u ? -200 : (int32_t)((t - 300u) / 5u) - 40,
                  strip = t < IN_BITE ? 120 : 120 + (int32_t)((t - IN_BITE) * 2u / 5u);   /* (out twice as fast) */
    const int glow = t < IN_TOUCH ? 0 : t < IN_TOUCH + 240u ? (int)((t - IN_TOUCH) * 255u / 240u) : 255;
    const char *const NAME = "WALZWERK";
    int32_t x, i, nx;
    char ch[2] = {0, 0};
    in_table(3, 92, IN_GAP + 8);       /* (the tables: the slab's in, under its foot; the strip's out) */
    in_table(146, 240, IN_GAP + 2);
    for (x = 0; x < slab && x < 120; x++) {   /* (the slab: thick, hotter towards the rolls, lit along its top; from */
        const int h = x < 104 ? 150 + (int)x * 50 / 104 : 200 + (int)(x - 104) * 55 / 16;   /* 104 between the */
        in_rect(x, IN_GAP - 7, 1, 15, heat(h));            /* rolls, drawn over it: it thins to the strip at the bite) */
        in_rect(x, IN_GAP - 7, 1, 1, heat(h + 40));
        in_rect(x, IN_GAP + 7, 1, 1, heat(h - 50));
    }
    for (x = 120; x < strip && x < 240; x++) {   /* (the strip: white at the bite, cooling to its end) */
        const int32_t h = 255 - (x - 120) * 3 / 2;
        in_rect(x, IN_GAP - 2, 1, 4, heat(h < 70 ? 70 : h));
    }
    in_roll(IN_GAP - 2 - IN_R, -ang, 0, glow);   /* (the upper anticlockwise, the lower clockwise: at the bite both */
    in_roll(IN_GAP + 2 + IN_R, ang, 1, glow);    /* faces move right, carrying the strip out) */
    if (slab > 104) {                  /* (the bite: a white-hot glow, as far as the steel has come) */
        const int32_t reach = slab < 120 ? slab : strip;
        int32_t dy;
        for (dy = -5; dy <= 5; dy++) {
            const int32_t hw = 14 - dy * dy / 2, x0 = 121 - hw / 2, x1 = x0 + hw < reach ? x0 + hw : reach;
            if (x1 > x0)
                in_rect(x0, IN_GAP + dy, x1 - x0, 1, heat(255 - (dy < 0 ? -dy : dy) * 30));
        }
    }
    for (i = 0; i < 128; i++) {        /* (sparks off the bite, until the fade: a burst as it bites, then fours; most
                                        * thrown out with the strip and up, some low, a few back over the upper roll;
                                        * each a streak, cooling as it falls) */
        const uint32_t hsh = (uint32_t)i * 2654435761u,
                       born = i < 16 ? IN_BITE + (uint32_t)i * 5u
                                     : IN_BITE + 90u + (uint32_t)((i - 16) >> 2) * 76u + ((hsh >> 8) & 31u);
        if (t > born && t - born < 700u) {
            const float a = (float)(t - born), u1 = (float)(hsh >> 24) * (1.0f / 256.0f),
                        u2 = (float)((hsh >> 16) & 255u) * (1.0f / 256.0f),
                        vx = (i % 7) == 5 ? -(0.05f + 0.12f * u1) : 0.07f + 0.33f * u1,
                        vy = (i & 3) == 3 ? 0.05f * u2 : -(0.05f + 0.32f * u2);
            const int32_t h = 290 - (int32_t)(a * 0.32f);
            int32_t k;
            if (h < 60)
                continue;
            for (k = 3; k >= 0; k--) {     /* (its streak: where it was 7, 14, 21 ms ago, cooler) */
                const float b = a > (float)(k * 7) ? a - (float)(k * 7) : 0.0f;
                in_rect(124 + (int32_t)(vx * b), IN_GAP + (int32_t)(vy * b + 0.00045f * b * b), k ? 1 : (i & 1) + 1,
                        k ? 1 : (i & 2) ? 2 : 1, heat(h - k * 45));
            }
        }
    }
    nx = (240 - text_w(&FONT_L, NAME)) / 2;   /* (the name: cold steel, heated letter by letter as the pass goes) */
    for (i = 0; NAME[i]; i++) {
        const int32_t w = text_w(&FONT_L, (ch[0] = NAME[i], ch)), mid = nx + w / 2;
        uint16_t c = C_FAINT;
        if (front > mid) {
            const int32_t age = (front - mid) * 10 / 3, h = 255 - (age > 900 ? 900 : age) * 45 / 900;
            c = age < 120 ? mix565(C_FAINT, C_HOT, (int)(age * 255 / 120)) : heat((int)h);
        }
        if (in_oy == 0)
            cv_text(nx, 18, &FONT_L, ch, in_c(c));
        nx += w;
    }
    if (in_oy == 120 && t > 1500u) {   /* (TECHNO, under the rolls) */
        const int32_t w = text_w(&FONT_XS, "TECHNO");
        cv_text((240 - w) / 2, 206 - 120, &FONT_XS, "TECHNO",
                in_c(mix565(C_BLACK, C_LABEL, t > 1900u ? 255 : (int)((t - 1500u) * 255u / 400u))));
    }
}

/* the intro's frame at t ms: the screen in two bands; the white keys lit where the heat is */
static void intro_draw(uint32_t t)
{
    uint32_t keys = 0, dimk = 0;
    int32_t i, front = in_front(t);
    in_fade = t < INTRO_FADE ? 255u : t < INTRO_MS ? (INTRO_MS - t) * 255u / (INTRO_MS - INTRO_FADE) : 0u;
    for (in_oy = 0; in_oy < 240; in_oy += 120) {
        cv_begin(240, 120, C_BLACK);
        intro_band(t);
        cv_blit(0, (uint32_t)in_oy);
    }
    in_oy = 0, in_fade = 255u;
    for (i = 0; i < 16; i++) {         /* (a key a fifteenth of the screen: lit as the front passes, then dim) */
        const int32_t kx = 8 + i * 15;
        if (front > kx && front - kx < 75 && t < INTRO_FADE)
            keys |= 1u << WK[i];
        else if (front > kx && t < INTRO_FADE)
            dimk |= 1u << WK[i];
    }
    plat_lights(0, keys, 0, dimk, set.lights);
}

/* the boot's screen: the intro's frame at 0.4 s (the rolls, the name cold) */
void app_splash(void) { intro_draw(INTRO_FROM); }

/* a sound page with a step chosen: the page and its knobs drawn from the track as that step plays it, its locks over its
 * values (sel_tr() while drawing; the track itself untouched) */
static wz_track_t step_view;
static void view_step(void)
{
    const wz_track_t *tr = trk(ui.track);
    const int s = ui.sound_step - 1;
    int l;
    view_tr = 0;
    if (!sound_page(ui.page) || !ui.sound_step || s >= part_len(tr))
        return;
    step_view = *tr;
    for (l = 0; l < WZ_NLOCK; l++)
        if (tr->lock_par[l] < WZ_NPAR && tr->lock[l][s] != WZ_NOLOCK)
            step_view.par[tr->lock_par[l]] = tr->lock[l][s];
    view_tr = &step_view;
}

/* the rule and the knobs: the page, where it is among its button's, the track; the four values */
static void draw_knobs(uint32_t now)
{
    int k, p, n = 0, at = 0;
    int32_t x;
    char t[24];
    cv_begin(240, 64, C_BLACK);
    for (p = 0; p < NPAGE; p++)
        if (page_here(p, PAGE_BTN[ui.page])) {
            if (page_ord(p) < page_ord(ui.page))
                at++;
            n++;
        }
    cv_rect(0, 6, 240, 1, C_FAINT);
    cv_rect(4, 0, text_w(&FONT_T, PAGE_NAME[ui.page]) + 8, 13, C_BLACK);
    x = cv_text(8, 0, &FONT_T, PAGE_NAME[ui.page], C_ORANGE);
    for (k = 0; n > 1 && k < n; k++)
        cv_rect(x + 6 + k * 9, 3, 6, 5, k == at ? C_ORANGE : C_STEEL);
    if (windowed()) {
        t[0] = 0;
        int_text(ui.win[ui.track] * 16 + 1, t);
        text_cat(t, "-");
        int_cat(t, ui.win[ui.track] * 16 + 16 < part_len(sel_tr()) ? ui.win[ui.track] * 16 + 16 : part_len(sel_tr()));
        cv_rect(x + 8 + n * 9, 0, text_w(&FONT_T, t) + 6, 13, C_BLACK);
        cv_text(x + 11 + n * 9, 0, &FONT_T, t, C_LABEL);
    } else if (sound_page(ui.page) && ui.sound_step) {   /* (the step the knobs lock) */
        t[0] = 0;
        text_cat(t, "STEP ");
        int_cat(t, ui.sound_step);
        cv_rect(x + 8 + n * 9, 0, text_w(&FONT_T, t) + 6, 13, C_BLACK);
        cv_text(x + 11 + n * 9, 0, &FONT_T, t, C_HOT);
    }
    if (rec.state)
        cv_rect(150, 2, 8, 8, rec.state == 2 || (now / 250u) & 1u ? C_ORANGE : C_EMBER);
    if (ui.page != PG_AUTO && ui.page != PG_ARC && ui.page != PG_GLO && PAGE_BTN[ui.page] != B_FX) {
        /* (the track, where the page is about one) */
        cv_rect(228 - text_w(&FONT_T, wz_track_name(ui.track)), 0, text_w(&FONT_T, wz_track_name(ui.track)) + 12, 13,
                C_BLACK);
        cv_text(232 - text_w(&FONT_T, wz_track_name(ui.track)), 0, &FONT_T, wz_track_name(ui.track), C_HOT);
    }
    for (k = 0; k < 4; k++) {
        int hot = now - ui.turned_at[k] < 600u;
        const char *lab = knob_label(ui.page, k);
        const int fixed = (ui.page == PG_ENV && k == 3) ||   /* (ENV 1's target: the level, not turned; LOCK's knobs
                                                                * but DEST while it locks nothing) */
                          (lock_lane(ui.page) >= 0 && k != 2 && sel_tr()->lock_par[lock_lane(ui.page)] >= WZ_NPAR);
        const int pk = knob_par(ui.page, k),   /* (a step chosen: a value it does not lock, the track's, steel) */
                  unlocked = ui.sound_step && pk >= 0 && step_lock(sel_tr(), pk, ui.sound_step - 1) < 0;
        const uint16_t c = lock_lane(ui.page) >= 0 && k == 2 && dest_mine(lock_lane(ui.page))
                               ? ((now / 160u) & 1u ? C_HOT : C_STEEL)   /* (DEST waiting: blinking) */
                           : fixed || unlocked ? C_STEEL : hot ? C_HOT : C_ORANGE;
        x = 6 + k * 59;
        if (!lab[0])
            continue;
        cv_text(x, 18, &FONT_T, lab, fixed ? C_STEEL : C_LABEL);
        knob_text(ui.page, k, t);
        /* (a long value in the small letters: a gap kept to the next knob's) */
        if (text_w(&FONT_B, t) <= 52)
            cv_text(x, 34, &FONT_B, t, c);
        else
            cv_text(x, 37, &FONT_T, t, c);
    }
    cv_blit(0, 176);
}

/* ---------------------------------------------------------------- lights --- */
/* the white keys' lights on a page about SEQ's window: the window's steps on (on a LOCK page, locked) lit, the others
 * dim, the step playing flipped */
static void win_lights(uint32_t *keys, uint32_t *dimk)
{
    const wz_track_t *tr = sel_tr();
    const int l = lock_lane(ui.page), lk = l >= 0 && tr->lock_par[l] < WZ_NPAR;
    int i;
    for (i = 0; i < 16; i++) {
        int idx = ui.win[ui.track] * 16 + i;
        if (idx < tr->len && (lk ? tr->lock[l][idx] != WZ_NOLOCK : (tr->step[idx].v & WZ_ON) != 0))
            *keys |= 1u << WK[i];
        else if (idx < tr->len)
            *dimk |= 1u << WK[i];
        if (wz.playing && idx == wz_st.pos[ui.track])
            *keys ^= 1u << WK[i];
    }
}

static void lights(uint32_t now)
{
    uint32_t b = 1u << PAGE_BTN[ui.page], keys = 0, dimk = 0, dimb = 0;
    int i;
    /* (PLAY waiting for the beat to stop: flickering; for the phrase's end: blinking with the beats) */
    if (wz.playing && !(wz.stop_beat && (now / 60u) & 1u) && !(wz.stop_phrase && (wz_st.s16 & 3u) >= 2u))
        b |= 1u << B_PLAY;
    if (rec.state == 2 || (rec.state == 1 && (now / 200u) & 1u))
        b |= 1u << B_REC;
    if (ui.save_open)                  /* (SAVE's list: SAVE lit, to press again) */
        b |= 1u << B_SAVE;
    if (PAGE_BTN[ui.page] == B_FX || ui.page == PG_MIX) {
        if (ui.page != PG_MIX)
            for (i = 0; i < 16; i++) {
                if ((wz.fx_held | wz.fx_latch | wz_st.fx_auto) >> i & 1u)
                    keys |= 1u << WK[i];
                else if ((i & 3) == 0)
                    dimk |= 1u << WK[i];
            }
        for (i = 0; i < WZ_NTRACK; i++)
            if (!(wz.mute >> i & 1u))
                keys |= 1u << BK[i];
        if (ui.page == PG_MIX) {       /* (the white keys the window's steps; the selected track's black key blinking
                                        * with the beat: lit .. dim, or dim .. dark muted) */
            const uint32_t on = wz.playing ? (wz_st.s16 & 3u) < 2u
                                           : !((uint32_t)((float)now * wz_st.bpm_now * (2.0f / 60000.0f)) & 1u);
            const uint32_t k = 1u << BK[ui.track];
            win_lights(&keys, &dimk);
            if (!on) {
                if (keys & k)
                    keys &= ~k, dimk |= k;
                else
                    dimk &= ~k;
            } else if (!(keys & k))
                dimk |= k;
        }
    } else {
        keys |= 1u << BK[ui.track];
        for (i = 0; i < WZ_NTRACK; i++)
            if (i != ui.track)
                dimk |= 1u << BK[i];
        if (ui.page == PG_TRIG || ui.page == PG_STEP || lock_lane(ui.page) >= 0 || trig_keys(ui.page))
            win_lights(&keys, &dimk);
        else if (ui.page == PG_HOME)
            for (i = 0; i < 4; i++)
                dimk |= 1u << WK[i];
        else if (ui.page == PG_ARC) {  /* (the column chosen lit, the others dim) */
            for (i = 0; i < 16; i++) {
                if (i == ui.arc_col)
                    keys |= 1u << WK[i];
                else
                    dimk |= 1u << WK[i];
            }
        }
    }
    for (i = 0; i < NB; i++)
        if (i != B_PLAY)
            dimb |= 1u << i;
    plat_lights(b, keys, set.lights ? dimb : 0u, set.lights ? dimk : 0u, set.lights);
}

/* ------------------------------------------------------------------ frame --- */
void app_ui_init(void)
{
    touch_on(1);
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
    lcd_fill(0, 0, 240, 240, C_BLACK);   /* (the host's scripts: no splash, no intro; the command intro starts it) */
#else
    static int again;                  /* (called again after a restore, an install, an OTA that came back: their
                                        * messages, not the intro) */
    if (again)
        intro_on = 0, lcd_fill(0, 0, 240, 240, C_BLACK);
    else
        intro_start();                 /* (the splash runs on into the intro; the browser's too) */
    again = 1;
#endif
}

void app_init(void)
{
    int t;
    wz_init();
    settings_load();
    settings_apply();
    user_scan();
    ui.preset = set.preset < NPRESET ? set.preset : NUSER;
    if (ui.preset < NUSER && user_has[ui.preset] && user_load(ui.preset, &song_io) == 0)
        wz_song[0] = song_io;
    else {
        if (ui.preset < NUSER)
            ui.preset = NUSER;
        gen_preset(&wz_song[0], ui.preset);
    }
    for (t = 0; t < WZ_NTRACK; t++)
        wz_src[t] = 0;
    wz.bpm = (float)wz_song[0].bpm10 * 0.1f;
    ui.track = T_KICK;
    ui.arp_range = 1;
    for (t = 0; t < WZ_NTRACK; t++) {
        int l;
        for (l = 0; l < WZ_NLOCK; l++)
            ui.lval[t][l] = WZ_NOLOCK, ui.ldepth[t][l] = 50;
    }
    cpu2_ok = plat_cpu2_set(1) == 0;
    (void)cpu2_ok;
}

/* backup and restore over USB (device/backup.c; app.h APP_BACKUP_*). Nothing waits to be saved (SAVE saves at once):
 * no flush. A restore only while stopped; then the settings and the USER slots as at power-on, the song playing
 * kept as it is (saved or not), a list open closed */
int app_backup_playing(void) { return wz.playing != 0; }
void app_backup_flush(void) {}
void app_backup_hold(int on) { backup_on = (uint8_t)(on != 0); }
void app_backup_restored(void)
{
    const int was = wz.mode;
    lists_close();
    settings_load();
    settings_apply();
    if (wz.mode != was)
        stop_held_off();
    user_scan();
}

/* the hands asked for a song: made into the slot no track plays */
static void songs_frame(void)
{
    if (wz_want_song == 1) {
        int slot = wz_free_slot();
        if (slot >= 0) {
            if (wz.mode != MODE_AUTO)  /* (NEXT: the song it replaces kept as BACK) */
                back_keep();
            song_gen[slot]++;
            wz_gen(&wz_song[slot], wz_want_style, wz_want_root, wz_want_bpm10, wz_want_seed);
            songs_born = (uint16_t)(songs_born % 9999u + 1u);
            song_title(wz_song[slot].name, wz_song[slot].style, songs_born, 1);
            wz_song_ready();
        }
    }
}

void app_frame(void)
{
    uint32_t now = plat_ms(), t;
    seq_fit();                         /* (a song loaded or moved to may have changed the track's length) */
    input();
    if (intro_on) {                    /* (the intro, until it ends or anything is touched) */
        if (now - intro_t0 < INTRO_FROM + INTRO_CALM)   /* (its first moments: the keys' readings settling, nothing
                                                         * ends it) */
            intro_ev = in_events;
        if (in_events == intro_ev && now - intro_t0 < INTRO_MS) {   /* (touches are mostly read between frames) */
            intro_draw(now - intro_t0);
            return;
        }
        intro_on = 0;
        lcd_fill(0, 0, 240, 240, C_BLACK);
    }
    if (ui.page != PG_STEP)            /* (STEP's toggle: only for a step its key chose there) */
        ui.step_keyed = 0;
    rec_frame();
    if (dpend.on && now - dpend.at >= (uint32_t)DEST_MS)   /* (LOCK's DEST: the pause after the last notch) */
        dest_take();
    songs_frame();
    set_log();
    list_fill(now);
    map_frame(now);
    ann_tick(now);
    for (t = 0; t < WZ_NTRACK; t++)
        if (wz_st.hits[t] != ui.hit_seen[t]) {
            ui.hit_seen[t] = wz_st.hits[t];
            ui.hit_at[t] = now;
        }
    if (now - ui.shown_at >= 1000u) {  /* once a second: the load */
        uint32_t n = st_n, k, budget = APP_BLOCK * 1000000u / 44100u * PLAT_TICKS_PER_US;
        ui.load_avg = n ? st_sum / n : 0u;
        ui.load_peak = st_peak;
        ld_avg[ld_w] = (uint16_t)(ui.load_avg > 1000u ? 1000u : ui.load_avg);   /* (GLO's last minute) */
        ld_pk[ld_w] = (uint16_t)(st_peak > 1000u ? 1000u : st_peak);
        ld_w = (uint8_t)((ld_w + 1u) % LD_N);
        if (ld_n < LD_N)
            ld_n++;
        if (wz.playing && st_peak > ui.load_max)
            ui.load_max = st_peak;
        for (k = 0; k < WZ_NTRACK + 2u; k++) {
            uint32_t tk = wz_st.ticks[k];
            wz_st.ticks[k] = 0;
#ifdef PLAT_HOST
            host_ticks[k] += tk;
#endif
            ui.part[k] = n ? tk / n * 1000u / budget : 0u;
        }
        st_sum = st_n = 0;
        st_peak = 0;
        ui.shown_at = now;
    }
    lights(now);
    draw_header(now);
    view_step();
    draw_main(now);
    draw_knobs(now);
    view_tr = 0;
}

#ifdef PLAT_HOST
static void dump_song(const wz_song_t *s)
{
    int t, i, p;
    printf("song %s  style %s  root %s  scale %s  bpm %d.%d  swing %d\n", s->name, wz_style_name(s->style),
           NOTE_NAME[s->root % 12u], wz_scale_name(s->scale), s->bpm10 / 10, s->bpm10 % 10, s->swing);
    for (t = 0; t < WZ_NTRACK; t++) {
        const wz_track_t *tr = &s->tr[t];
        int any = 0;
        printf("%-6s len %2d late %2d |", wz_track_name(t), tr->len, tr->late);
        for (i = 0; i < tr->len; i++) {
            const wz_step_t *st = &tr->step[i];
            int v = st->v & 127;
            any |= st->v & WZ_ON;
            printf("%s%c", i % 4 ? "" : (i ? " " : ""), !(st->v & WZ_ON) ? '.' : st->chance < 100 ? '?' :
                   st->ratchet > 1 ? 'r' : v >= 105 ? 'X' : v >= 80 ? 'x' : 'o');
        }
        printf("|\n");
        if (!any)
            continue;
        printf("       notes");
        for (i = 0; i < tr->len; i++)
            if (tr->step[i].v & WZ_ON)
                printf(" %d", tr->step[i].note);
        printf("\n       sound");
        for (p = 0; p < WZ_NPAR; p++)
            printf(" %s %d", wz_par_name(t, p), tr->par[p]);
        printf("\n");
        for (p = 0; p < WZ_NLOCK; p++)
            if (tr->lock_par[p] != WZ_NOLOCK) {
                printf("       lock %s:", wz_par_name(t, tr->lock_par[p]));
                for (i = 0; i < tr->len; i++)
                    printf(tr->lock[p][i] == WZ_NOLOCK ? " -" : " %d", tr->lock[p][i]);
                printf("\n");
            }
    }
}
int app_host_cmd(const char *cmd, const char *a, const char *b, const char *c, const char *d)
{
    (void)c, (void)d;
    if (!strcmp(cmd, "dump")) {
        dump_song(cur_song());
        return 1;
    }
    if (!strcmp(cmd, "presetdump")) {  /* every style's songs by k, as PRESETS makes them (tools/calm_order.py) */
        int st, k;
        for (st = 0; st < WZ_NSTYLE; st++)
            for (k = 0; k < NGEN; k++) {
                gen_style_k(&song_io, st, k);
                printf("preset %d %d\n", st, k);
                dump_song(&song_io);
            }
        return 1;
    }
    if (!strcmp(cmd, "presetplaces")) {  /* every preset's place on PRESETS' map, from its score (tools/song_map.py),
                                          * then as the map keeps it (tools/map_axes.py) */
        int p;
        for (p = NUSER; p < NPRESET; p++) {
            char nm[16];
            score_t o;
            place_t pl;
            gen_preset(&song_io, p);
            score_of(&song_io, &o);
            place_of(&song_io, &pl);
            preset_title(p, nm);
            printf("place %s busy %.2f drums %.2f pitched %.2f drive %.1f space %.1f low %.2f parts %u | busy10 %u "
                   "share %u drive %u space %u low10 %u bpm10 %u swing %u\n", nm,
                   (double)o.busy, (double)o.drums, (double)o.pitched, (double)o.drive, (double)o.space,
                   (double)o.low, o.parts, (unsigned)pl.busy10, (unsigned)pl.share, (unsigned)pl.drive,
                   (unsigned)pl.space, (unsigned)pl.low10, (unsigned)pl.bpm10, (unsigned)pl.swing);
        }
        return 1;
    }
    if (!strcmp(cmd, "preset") && a) {   /* PRESETS turned to the song named a (HYP-15, USER-2, BACK) and a key pressed */
        int p;
        for (p = P_BACK; p < NPRESET; p++) {
            char nm[16];
            if (p == P_BACK)
                text_cpy(nm, "BACK", 16);
            else
                preset_title(p, nm);
            if (!strcmp(nm, a)) {
                preset_turn(p, plat_ms());
                list_take();
                return 1;
            }
        }
        return 0;
    }
    if (!strcmp(cmd, "presetrows")) {  /* PRESETS' list as it would show, every preset: name, key, tempo */
        int p;
        for (p = NUSER; p < NPRESET; p++) {
            char nm[16];
            rinfo_fill(p);
            preset_title(p, nm);
            printf("row %s %s %s %d\n", nm, NOTE_NAME[rinfo[p].root], wz_scale_name(rinfo[p].scale),
                   rinfo[p].bpm10 / 10);
        }
        return 1;
    }
    if (!strcmp(cmd, "cpu")) {         /* each track's share of the voices' and the bus's time so far, and the two
                                        * cores' halves as the render splits them */
        uint64_t all = 0, c0 = 0, c1 = 0;
        int k;
        for (k = 0; k < WZ_NTRACK + 2; k++)
            if (k != WZ_NTRACK)
                all += host_ticks[k];
        for (k = 0; k < WZ_NTRACK; k++) {
            printf("cpu %-6s %5.1f%%\n", wz_track_name(k), all ? 100.0 * (double)host_ticks[k] / (double)all : 0.0);
            if (k >= T_RIDE)
                c1 += host_ticks[k];
            else
                c0 += host_ticks[k];
        }
        printf("cpu BUS    %5.1f%%\ncpu core 0 (KICK..OPEN + BUS) %5.1f%%, core 1 (RIDE..ATMOS) %5.1f%%\n",
               all ? 100.0 * (double)host_ticks[WZ_TICK_BUS] / (double)all : 0.0,
               all ? 100.0 * (double)(c0 + host_ticks[WZ_TICK_BUS]) / (double)all : 0.0,
               all ? 100.0 * (double)c1 / (double)all : 0.0);
        printf("cpu ticks %llu\n", (unsigned long long)all);   /* (the whole, to set songs against each other) */
        return 1;
    }
    if (!strcmp(cmd, "oldsave")) {     /* oldsave U E5 [FORM]: U's saved song as an older build saved it: its form
                                        * FORM (0: before SOURCE, E5 the AIR; 1: before the pad and glass, E5 SOURCE's
                                        * old 0..100; 2: before ENV 2's target and ENV 3), each track's 20 values and
                                        * the old magic; 3: with the ENVs' VELs, 4: before LFO 2, each track's 27
                                        * values and theirs; in halves of the old length */
        static uint8_t old[OLD_SONG(WZ_NPAR_V3)];
        const uint8_t *nw = (const uint8_t *)&song_io;
        int u = a ? atoi(a) - 1 : 0, t, np;
        uint32_t len;
        if (u < 0 || u >= NUSER || user_load(u, &song_io) != 0)
            return printf("oldsave: no song in U%d\n", u + 1), 1;
        song_io.ver = (uint8_t)(c ? atoi(c) : 0);
        song_io.tr[T_ATMOS].par[P_E5] = (uint8_t)(b ? atoi(b) : 30);
        np = song_io.ver >= 3 ? WZ_NPAR_V3 : WZ_NPAR_V2;
        len = OLD_SONG(np);
        song_io.magic = song_io.ver >= 3 ? WZ_SONG_MAGIC_V3 : WZ_SONG_MAGIC_V2;
        for (t = 0; t < (int)offsetof(wz_song_t, tr); t++)
            old[t] = nw[t];
        for (t = 0; t < WZ_NTRACK; t++) {
            const uint8_t *src = nw + offsetof(wz_song_t, tr) + (uint32_t)t * (uint32_t)sizeof(wz_track_t);
            uint8_t *dst = old + offsetof(wz_song_t, tr) + (uint32_t)t * OLD_TRACK(np);
            uint32_t i;
            for (i = 0; i < (uint32_t)np; i++)
                dst[i] = src[i];
            for (i = 0; i < OLD_TRACK(np) - (uint32_t)np; i++)
                dst[np + i] = src[WZ_NPAR + i];
        }
        plat_store_save((uint32_t)(OBJ_SONG0 + 2 * u), old, len / 2u);
        plat_store_save((uint32_t)(OBJ_SONG0 + 2 * u + 1), old + len / 2u, len - len / 2u);
        return 1;
    }
    if (!strcmp(cmd, "oldset")) {      /* oldset [FORM]: the saved settings as an older build saved them (FORM 2, the
                                        * default: WZS2, LENGTH 30, 60, 90, endless; 1: WZS1 too); then reboot */
        settings_t o;
        const int f = a ? atoi(a) : 2;
        if (plat_store_load(OBJ_SETTINGS, &o, sizeof o) < SET_LEN_V1)
            return printf("oldset: no settings saved\n"), 1;
        o.auto_len = o.auto_len == LEN_30 ? 0u : o.auto_len == LEN_90 ? 2u : o.auto_len == LEN_ENDLESS ? 3u : 1u;
        o.magic = f == 1 ? SET_MAGIC_V1 : SET_MAGIC_V2;
        plat_store_save(OBJ_SETTINGS, &o, sizeof o);
        return 1;
    }
    if (!strcmp(cmd, "splash")) {      /* the boot's screen, drawn now (the host boots without it) */
        app_splash();
        return 1;
    }
    if (!strcmp(cmd, "intro")) {       /* the intro from its start, as at boot (the host boots without it) */
        intro_start();
        return 1;
    }
    if (!strcmp(cmd, "wild")) {        /* wild SEED: both songs' every value, step and lock at random, often at its
                                        * ends, notes to +-24, the macros, MASTER, the held effects and AUTO PLAY's arc
                                        * too (a stress test) */
        uint32_t r = (uint32_t)atoi(a) * 2654435761u + 1u;
        int sl, t, i, k;
#define RND() (r = r * 1664525u + 1013904223u, r >> 8)
#define WILD() ((int)(RND() % 3u) == 0 ? 0 : (int)(RND() % 3u) == 0 ? 100 : (int)(RND() % 101u))
        for (sl = 0; sl < 2; sl++)
            for (t = 0; t < WZ_NTRACK; t++) {
                wz_track_t *tr = &wz_song[sl].tr[t];
                for (k = 0; k < WZ_NPAR; k++)
                    tr->par[k] = (uint8_t)WILD();
                tr->len = (uint8_t)(1 + RND() % WZ_STEPS);
                tr->late = (uint8_t)(RND() % 51u);
                for (i = 0; i < WZ_STEPS; i++) {
                    uint32_t on = RND() & 1u ? WZ_ON : 0u;
                    tr->step[i].v = (uint8_t)(on | (1u + RND() % 127u));
                    tr->step[i].chance = (uint8_t)(RND() % 101u);
                    tr->step[i].ratchet = (uint8_t)(1u + RND() % 4u);
                    tr->step[i].note = (int8_t)((int)(RND() % 49u) - 24);
                }
                for (k = 0; k < WZ_NLOCK; k++) {
                    tr->lock_par[k] = RND() & 1u ? (uint8_t)(RND() % WZ_NPAR) : WZ_NOLOCK;
                    for (i = 0; i < WZ_STEPS; i++)
                        tr->lock[k][i] = RND() % 3u ? WZ_NOLOCK : (uint8_t)WILD();
                }
                wz_song[sl].swing = (uint8_t)(RND() % 101u);
                wz_song[sl].root = (uint8_t)(RND() % 12u);
                wz_song[sl].scale = (uint8_t)(RND() % WZ_NSCALE);
            }
        for (k = 0; k < 4; k++) {
            wz.macro[k] = (uint8_t)WILD();
            wz.fxk[k] = (uint8_t)WILD();
            wz.fxk[4 + k] = (uint8_t)WILD();
            wz.mst[k] = (uint8_t)WILD();
        }
        wz.fx_held = RND() % 4u ? 0u : (uint32_t)(RND() & 0xFFFFu);
        wz.bpm = (float)(60 + RND() % 121u);
        for (i = 0; i < 16; i++)       /* (AUTO PLAY's arc, drawn) */
            arc_drawn[i] = wz.arc[i] = (uint8_t)WILD();
        arc_has = 1, arc_shape = ARC_DRAWN;
        arc_take();
#undef WILD
#undef RND
        return 1;
    }
    if (!strcmp(cmd, "lockall")) {     /* lockall LANE PAR SEED: every track's lane LANE on value PAR (-1: the track's
                                        * TONE, -2: its DRIVE, its TONE for ATMOS), every step locked at random (as
                                        * LOCK's SHAPE RANDOM, DEPTH all the way): the slot playing (tools/wz_backup.py's
                                        * test songs) */
        const int l = atoi(a) & (WZ_NLOCK - 1), pa = atoi(b);
        uint32_t r = (uint32_t)atoi(c) * 2654435761u + 7u;
        int t, i;
        for (t = 0; t < WZ_NTRACK; t++) {
            wz_track_t *tr = &wz_song[wz_src[t] & 1u].tr[t];
            const int d = wz_drive_par(t);
            tr->lock_par[l] = (uint8_t)(pa >= 0 ? pa % WZ_NPAR : pa == -2 && d >= 0 ? d : wz_tone_par(t));
            for (i = 0; i < WZ_STEPS; i++)
                r = r * 1664525u + 1013904223u, tr->lock[l][i] = (uint8_t)((r >> 8) % 101u);
        }
        return 1;
    }
    if (!strcmp(cmd, "gen")) {         /* gen STYLE SEED: into the slot playing (stopped) */
        int t;
        song_gen[0]++;
        wz_gen(&wz_song[0], atoi(a), 9, 1300, (uint32_t)atoi(b));
        song_title(wz_song[0].name, wz_song[0].style, atoi(b) % 100, 1);   /* (named as a song NEXT made: the
                                                                            * manual's pictures) */
        for (t = 0; t < WZ_NTRACK; t++)
            wz_src[t] = 0;
        return 1;
    }
    return 0;
}

int app_expect(const char *what, int *got)
{
    if (!strcmp(what, "page"))
        *got = ui.page;
    else if (!strcmp(what, "nonfinite"))  /* samples not finite out of the engine so far */
        *got = (int)host_nonfinite;
    else if (!strcmp(what, "track"))
        *got = ui.track;
    else if (!strcmp(what, "playing"))
        *got = wz.playing;
    else if (!strcmp(what, "stopheld"))   /* (STOP held for the phrase's end) */
        *got = wz.stop_phrase;
    else if (!strcmp(what, "mode"))
        *got = wz.mode;
    else if (!strcmp(what, "bar"))
        *got = (int)wz_st.bar;
    else if (!strcmp(what, "style"))      /* the song playing's style */
        *got = cur_song()->style;
    else if (!strcmp(what, "named") || !strcmp(what, "nextnamed") || !strcmp(what, "headname") ||
             !strcmp(what, "headnext")) {
        /* the name's number (HYP-09 9, HYP-N3 -3, USER-2 102) of the song playing (the kick's), the other slot's (waiting
         * or coming in), or the header's two (head_songs: 0 none after the >) */
        const wz_song_t *hs, *ho;
        const char *n;
        head_songs(&hs, &ho);
        n = what[0] == 'n' && what[1] == 'e' ? wz_song[1u - (wz_src[T_KICK] & 1u)].name
            : what[0] == 'n'                 ? cur_song()->name
            : what[4] == 'n' && what[5] == 'a' ? hs->name
            : ho                             ? ho->name
                                             : "";
        while (*n && *n != '-' && *n != 'U')
            n++;
        *got = *n == 'U' ? 100 + atoi(n + 5) : *n && n[1] == 'N' ? -atoi(n + 2) : *n ? atoi(n + 1) : 0;
    } else if (!strcmp(what, "headlit")) {   /* the header's > and next song drawn now (in a move: blinking) */
        const wz_song_t *hs, *ho;
        head_songs(&hs, &ho);
        *got = ho && head_next_lit();
    } else if (!strcmp(what, "waiting"))  /* a song in the other slot, its move not begun */
        *got = wz_song_waiting();
    else if (!strcmp(what, "phrase") || !strcmp(what, "phrasemark")) {   /* the phrase's bar playing (0..), or 1 when
                                                                         * a song comes in at its end */
        int len, at, mark = wz_phrase(&len, &at);
        *got = what[6] ? mark : at;
    } else if (!strcmp(what, "saveopen"))   /* SAVE's list on the page */
        *got = ui.save_open;
    else if (!strcmp(what, "saveslot"))   /* SAVE's list's slot (0: USER-1) */
        *got = ui.save_slot;
    else if (!strcmp(what, "users")) {    /* the USER slots with a song, a bit each (1: USER-1) */
        int u;
        *got = 0;
        for (u = 0; u < NUSER; u++)
            *got |= user_has[u] << u;
    } else if (!strcmp(what, "list"))     /* PRESETS' list on the page */
        *got = ui.list_open;
    else if (!strcmp(what, "rowroot") || !strcmp(what, "rowscale")) {   /* the list's chosen row: its root (0..11)
                                                                       * or scale; -1 not found yet */
        int p = ui.preset, r = what[3] == 'r';
        if (p == P_BACK)
            *got = r ? song_back.root % 12u : song_back.scale;
        else
            *got = p < 0 || rinfo[p].ok != 1 ? -1 : r ? rinfo[p].root : rinfo[p].scale;
    } else if (!strcmp(what, "mapmove")) {   /* PRESETS' map still gliding (its middle, its zoom or the chosen dot) */
        place_t c;
        float bx, by, cx, cy;
        map_at(&map_base, &bx, &by);
        *got = mapv.vx != bx || mapv.vy != by || mapv.lz != fm_log2f(map_zoom());
        if (row_place(ui.preset, &c)) {
            map_at(&c, &cx, &cy);
            *got |= mapv.cx != cx || mapv.cy != cy;
        }
    } else if (!strcmp(what, "mapdots") || !strcmp(what, "mapzoom")) {   /* PRESETS' map, settled: the dots on it
                                                                       * (the rest past its edge); its zoom (px per
                                                                       * the presets' spread) */
        place_t q;
        int p, x, y;
        *got = (int)(map_zoom() + 0.5f);
        if (what[3] == 'd')
            for (*got = 0, p = 0; p < NPRESET; p++)
                if (row_place(p, &q)) {
                    map_xy(&q, &x, &y);
                    *got += x >= -MAP_HW && x <= MAP_HW && y >= -MAP_HH && y <= MAP_HH;
                }
    } else if (!strcmp(what, "mapn")) {   /* PRESETS' map: the rows found (its dots) */
        int p;
        *got = 0;
        for (p = 0; p < NPRESET; p++)
            *got += rinfo[p].ok == 1;
    } else if (!strncmp(what, "map", 3)) {   /* the chosen song on it: mapx, mapy its dot from the middle; maptempo,
                                              * mapbusy, mapdrive, mapkey, mapswing, mapspace, maplow, mapparts its
                                              * meters (a bar's length, the cells lit) (99: no dot). mapx, mapy:
                                              * where it settles */
        static const char *const M[8] = {"tempo", "busy", "drive", "key", "swing", "space", "low", "parts"};
        place_t c;
        int x, y, i;
        if (!row_place(ui.preset, &c))
            *got = 99;
        else {
            map_xy(&c, &x, &y);
            *got = !strcmp(what, "mapx") ? x : !strcmp(what, "mapy") ? y : -999;
            for (i = 0; i < 8; i++)
                if (!strcmp(what + 3, M[i]))
                    *got = map_meter(i, &c);
        }
    } else if (!strcmp(what, "pending"))  /* PRESETS' song chosen, not yet taken (a move under way) */
        *got = preset_pending(plat_ms());
    else if (!strcmp(what, "source"))   /* the song playing's ATMOS SOURCE */
        *got = cur_song()->tr[T_ATMOS].par[P_E5];
    else if (!strcmp(what, "song"))
        *got = wz_st.song_n;
    else if (!strcmp(what, "moving"))
        *got = wz_st.moving;
    else if (!strcmp(what, "slots")) {    /* the tracks playing from the second slot, a bit each */
        int t;
        *got = 0;
        for (t = 0; t < WZ_NTRACK; t++)
            *got |= (int)(wz_src[t] & 1u) << t;
    }
    else if (!strcmp(what, "amute"))
        *got = (int)wz_st.amute;
    else if (!strcmp(what, "out"))        /* the hands keep the selected track out */
        *got = (int)((wz_st.amute >> ui.track) & 1u);
    else if (!strcmp(what, "kick_out"))   /* the hands keep the kick out (a break) */
        *got = (int)(wz_st.amute & 1u);
    else if (!strcmp(what, "step"))
        *got = ui.step;
    else if (!strcmp(what, "win"))       /* SEQ's window on the selected track */
        *got = ui.win[ui.track];
    else if (!strcmp(what, "steps")) {  /* the selected track's first sixteen steps on, as bits */
        int i, m = 0;
        for (i = 0; i < 16; i++)
            if (sel_tr()->step[i].v & WZ_ON)
                m |= 1 << i;
        *got = m;
    } else if (!strncmp(what, "on", 2) && what[2] >= '0' && what[2] <= '9')   /* the selected track's step n on */
        *got = (sel_tr()->step[atoi(what + 2) & (WZ_STEPS - 1)].v & WZ_ON) != 0;
    else if (!strncmp(what, "par", 3) && what[3] >= '0' && what[3] <= '3' && !what[4])   /* K1..K4's value */
        *got = knob_par(ui.page, what[3] - '0') >= 0 ? sel_tr()->par[knob_par(ui.page, what[3] - '0')] : -1;
    else if (!strncmp(what, "place", 5) && what[5] >= '0' && what[5] <= '3' && !what[6]) {   /* its place, a choice */
        const int p = knob_par(ui.page, what[5] - '0'), n = p >= 0 ? par_places(ui.track, p) : 0;
        *got = n ? bin(sel_tr()->par[p], n) : -1;
    }
    else if (!strcmp(what, "ldest"))      /* the track's LFO 1 goal (LD_*), as the engine reads it */
        *got = bin(sel_tr()->par[P_LDEST], WZ_NLDEST);
    else if (!strcmp(what, "echo"))       /* FX's K1 TIME: its place as the engine reads it, and its value (echov) */
        *got = echo_bin(wz.fxk[0]);
    else if (!strcmp(what, "echov"))
        *got = wz.fxk[0];
    else if (!strcmp(what, "lockv"))      /* LOCK: the selected step's value in the selected lane (-1: none) */
        *got = sel_tr()->lock[ui.lane][ui.step] == WZ_NOLOCK ? -1 : sel_tr()->lock[ui.lane][ui.step];
    else if (!strcmp(what, "lanelocks")) { /* LOCK: the selected lane's steps locked */
        int i, m = 0;
        for (i = 0; i < WZ_STEPS; i++)
            m += sel_tr()->lock[ui.lane][i] != WZ_NOLOCK;
        *got = m;
    } else if (!strcmp(what, "notesum")) { /* the selected track's notes, summed over its 64 steps, + 10000 */
        int i, m = 10000;
        for (i = 0; i < WZ_STEPS; i++)
            m += sel_tr()->step[i].note;
        *got = m;
    } else if (!strncmp(what, "live", 4) && what[4] >= '0' && what[4] <= '7' && !what[5])   /* the selected track's
                                                                                              * value as it plays */
        *got = wz_st.live[ui.track][what[4] - '0'];
    else if (!strncmp(what, "lock", 4) && what[4] >= '0' && what[4] <= '3' && !what[5])   /* lane n's parameter */
        *got = sel_tr()->lock_par[what[4] - '0'] == WZ_NOLOCK ? -1 : sel_tr()->lock_par[what[4] - '0'];
    else if (!strcmp(what, "lval"))       /* LOCK: VALUE, SHAPE (live), DEPTH of the page's lane; the LOCK pages */
        *got = lock_value(ui.lane);
    else if (!strcmp(what, "lshape"))
        *got = fill_live(ui.lane) ? lfill.shape : LF_NONE;
    else if (!strcmp(what, "ldepth"))
        *got = ui.ldepth[ui.track][ui.lane];
    else if (!strcmp(what, "lockpages")) {
        int p, m = 0;
        for (p = 0; p < NPAGE; p++)
            m += lock_lane(p) >= 0 && page_here(p, B_SEQ);
        *got = m;
    }
    else if (!strcmp(what, "rec"))
        *got = rec.state;
    else if (!strcmp(what, "fx"))
        *got = (int)(wz.fx_held | wz.fx_latch | wz_st.fx_auto);
    else if (!strcmp(what, "hits"))       /* ARP on a drum: the selected track's hits, its length, a sum of its */
        *got = part_hits(sel_tr());       /* pattern (steps and rolls and notes), ACCENT's and VARY's values, NEW's turn */
    else if (!strcmp(what, "len"))
        *got = part_len(sel_tr());
    else if (!strcmp(what, "preset"))     /* where PRESETS stands, the AUTO page's SEED, HOME's K1 */
        *got = ui.preset;
    else if (!strcmp(what, "seed"))
        *got = wz.auto_seed;
    else if (!strncmp(what, "macro", 5) && what[5] >= '0' && what[5] <= '2' && !what[6])   /* HOME's K1..K3 */
        *got = wz.macro[what[5] - '0'];
    else if (!strncmp(what, "fxk", 3) && what[3] >= '0' && what[3] <= '7' && !what[4])   /* DELAY's and REVERB's */
        *got = wz.fxk[what[3] - '0'];
    else if (!strncmp(what, "mst", 3) && what[3] >= '0' && what[3] <= '3' && !what[4])   /* MASTER's four */
        *got = wz.mst[what[3] - '0'];
    else if (!strcmp(what, "gluem"))      /* GLUE's turn down now (0..255: 12 dB) */
        *got = wz_st.glue_m;
    else if (!strcmp(what, "arccol"))     /* ARC: the column chosen */
        *got = ui.arc_col;
    else if (!strcmp(what, "sstep"))      /* a sound page: the step SELECT chose, + 1 (0: ALL) */
        *got = ui.sound_step;
    else if (!strncmp(what, "slock", 5) && what[5] >= '0' && what[5] <= '3' && !what[6]) {   /* K1..K4's value's lock
                                                                                              * on it (-1: none) */
        const int p = knob_par(ui.page, what[5] - '0');
        *got = p >= 0 && ui.sound_step ? step_lock(sel_tr(), p, ui.sound_step - 1) : -1;
    }
    else if (!strcmp(what, "arcshape"))   /* ARC: SHAPE's place (-1: DRAWN) */
        *got = arc_shape;
    else if (!strcmp(what, "intro"))      /* the boot's intro playing */
        *got = intro_on;
    else if (!strcmp(what, "setlogn"))    /* AUTO's strip: the songs logged in the set */
        *got = setlog.n;
    else if (!strcmp(what, "setlog0"))    /* AUTO's strip: where the first began, in 1000ths of the arc */
        *got = setlog.n ? (int32_t)(setlog.at[0] * 1000.0f + 0.5f) : -1;
    else if (!strncmp(what, "arc", 3) && what[3] >= '0' && what[3] <= '9' &&
             (!what[4] || (what[4] >= '0' && what[4] <= '9' && !what[5])))   /* arc0..arc15: a column's height */
        *got = wz.arc[atoi(what + 3) & 15];
    else if (!strcmp(what, "setsec"))     /* AUTO PLAY: the set's seconds so far */
        *got = (int)wz_st.set_sec;
    else if (!strcmp(what, "setpos"))     /* where it is on its arc, 0..1000 */
        *got = (int)(wz_st.set_pos * 1000.0f);
    else if (!strcmp(what, "patsum")) {
        int i, m = 0;
        for (i = 0; i < WZ_STEPS; i++) {
            const wz_step_t *st = &sel_tr()->step[i];
            m += (i + 1) * ((st->v & WZ_ON ? 1000 : 0) + (st->v & 127) + 3 * st->ratchet + 7 * st->note);
        }
        *got = m;
    } else if (!strcmp(what, "accent"))   /* (ACCENT's and VARY's turns from the track's own part) */
        *got = part_of(ui.track) ? part_of(ui.track)->acc : 0;
    else if (!strcmp(what, "vary"))
        *got = part_of(ui.track) ? part_of(ui.track)->vary_got : 0;
    else if (!strcmp(what, "newidx"))
        *got = part_idx();
    else if (!strcmp(what, "notesback"))  /* ARP's NEW on a pitched track: notes before to go back to */
        *got = notes_of(ui.track) != 0;
    else if (!strcmp(what, "latch"))
        *got = (int)wz.fx_latch;
    else if (!strcmp(what, "mute"))
        *got = (int)wz.mute;
    else if (!strcmp(what, "section"))
        *got = wz_st.section;
    else if (!strcmp(what, "e16q"))       /* the sixteenth the steps play, in its beat (0..3; REPEAT 3/16: never 3) */
        *got = (int)(wz_st.e16 & 3u);
    else if (!strcmp(what, "e16b"))       /* the sixteenth the steps play, in its bar (0..15) */
        *got = (int)(wz_st.e16 & 15u);
    else if (!strcmp(what, "marks"))      /* the hands' phrase marks so far */
        *got = wz_marks();
    else if (!strcmp(what, "turns"))      /* the hands' turns of 32 bars so far */
        *got = wz_turns(0);
    else if (!strcmp(what, "trades"))     /* the parts traded at them */
        *got = wz_turns(1);
    else if (!strcmp(what, "hands"))      /* AUTO's MOVES */
        *got = wz.auto_fx;
    else if (!strcmp(what, "bpm10"))      /* the tempo asked for, x10 */
        *got = (int)(wz.bpm * 10.0f + 0.5f);
    else if (!strcmp(what, "autolen"))    /* AUTO's LENGTH: its place (LEN_*) */
        *got = wz.auto_len;
    else if (!strcmp(what, "setlen"))     /* AUTO PLAY's set: its length, s (0: endless) */
        *got = (int)wz_st.set_len;
    else if (!strcmp(what, "hold"))       /* GLO's BPM: 1 HOLD */
        *got = wz.tempo_hold;
    else if (!strcmp(what, "tempoto10"))  /* where the hands carry the tempo, x10 (0: they don't) */
        *got = (int)(wz_st.tempo_to * 10.0f + 0.5f);
    else if (!strcmp(what, "songbpm10"))  /* the song the kick plays: its own tempo, x10 */
        *got = (int)wz_song[wz_src[T_KICK] & 1u].bpm10;
    else if (!strcmp(what, "p16q"))       /* the sixteenth the clock last played, in its beat (0..3) */
        *got = (int)((wz_st.s16 + 3u) & 3u);
    else if (!strcmp(what, "load"))
        *got = (int)st_last;
    else if (!strcmp(what, "peak"))
        *got = (int)ui.load_peak;
    else
        return 0;
    return 1;
}
#endif
