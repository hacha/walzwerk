/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha */
/* Walzwerk's hands, included by wz.c: what the machine plays itself (wz.mode).
 *   HAND  nothing: the patterns as they are
 *   FLOW  the song arranged: parts in and out at the phrases (an energy that rises, plateaus, breaks, peaks and
 *         falls), fills at the phrases' ends, a part's tone swept slowly, now and then an effect, a mark at eight
 *         bars and a turn at thirty-two
 *   AUTO  FLOW, and a set: the songs one after another (the main loop makes each, gen.c), each move to the next one
 *         a part at a time over about 48 bars as a DJ blends two records (the hats first, then the percussion, the
 *         loop and the chords, the bass and the kick last; with a song whose line is its bass, the line with them),
 *         the styles and the tempo carried along the set's arc (wz.arc), its time counted in seconds
 * All of it at the bars and the sixteenths, in the audio interrupt. A part the user turned is left as it is for a
 * while (wz_touched: two phrases). */

volatile uint8_t wz_want_song, wz_want_style, wz_want_root;
volatile uint16_t wz_want_bpm10, wz_want_seed;
static volatile uint8_t song_ready;

static struct {
    uint32_t bar;                      /* bars since PLAY */
    uint32_t song_bar;                 /* bars into the song the kick plays */
    uint32_t song_len;                 /* its planned bars (a multiple of 8) */
    int brk_at, brk_len;               /* its break: the phrase it starts at (-1 none), its phrases */
    float thr[WZ_NTRACK];              /* the energy each part comes in at */
    float energy;                      /* the phrase's (the song's plan, a cue's) */
    float e_off;                       /* what HOME's ENERGY and the set's arc put on it, as the parts were last
                                        * chosen */
    float e_knob;                      /* ENERGY's part of it (turned: the parts chosen again at the next bar) */
    uint32_t mcut;                     /* MANUAL: the parts ENERGY lets go now */
    int in_break, cue_break, cue_drop, cue_fill, cue_next;
    int sweep_t;                       /* the part whose tone the hands sweep */
    float sweep_ph, sweep_d;
    /* a move to the other song */
    int moving;
    uint32_t mv_bar, mv_len;           /* bars into it, its bars */
    uint32_t mv_glide;                 /* the bars the tempo is carried over */
    int16_t swap_at[WZ_NTRACK];        /* the bar of the move each part goes over (-1 done or none) */
    int line_low;                      /* a song of the two without a bass: its line is the low end, over with it */
    uint8_t dst;                       /* the slot it moves to */
    float bpm_from, bpm_to;
    /* AUTO PLAY's set */
    int set_on;
    float set_s;                       /* its seconds so far */
    uint32_t len_s;                    /* its length, s (0: endless) */
    uint8_t len_was;                   /* the LENGTH it plays to (wz.auto_len: turned, the arc anchored anew) */
    float a_t, a_p;                    /* the arc's anchor: at second a_t it was at a_p; from there to the end (endless:
                                        * an hour a round) */
    int song_n, asked;
    int ending;                        /* the set's last song: it plays out, thinning, and the set stops at its end */
    int cut;                           /* LENGTH turned short of the time played: the song asked for not taken */
    uint16_t set_seed;
    int fx_from, fx_hold_until;        /* the hands' effect: the sixteenths it is held over (until 0: none) */
    uint32_t fx_bits;
    int dropping;                      /* DROP asked: the phrase it lands on at full energy */
    uint32_t kick_mv;                  /* the move's bar the kick went over at (the new song's bar 32) */
    uint32_t wave_ofs;                 /* the song's own place in the energy's wave */
    int next_quick;                    /* the set's next move quick (from its SEED) */
    int acid_n;                        /* the set's last acid song (its number; 0: none yet) */
    float end_bpm;                     /* the set's last song: its tempo as it began to end */
    int mark;                          /* the phrase's mark on this bar, its last beat (MK_*; 0 none) */
    int mv_held;                       /* the move keeps the tempo (HOLD as it began, or turned on in it) */
    int mode_was;                      /* the mode the last bar played in */
    uint32_t taken;                    /* MANUAL taken over playing: the parts the hands had out, muted for the hand
                                        * (those still muted go back to the hands with FLOW or AUTO) */
    int turn;                          /* the turn of 32 bars over the section's last two (TN_*; 0 none) */
    uint32_t turn_r;                   /* its draw (the trade's too) */
    uint32_t turn_bits, turn_from, turn_until;   /* its effects, the sixteenths they are held over (until 0: none) */
    int turn_t;                        /* the part it opens (TN_OPEN) */
    float turn_base;                   /* that part's tone as the sweep has it */
    int sw_in, sw_out;                 /* the parts traded at a turn: each comes in at the other's energy */
    uint32_t sw_until;                 /* the song's bar the trade ends at (0: none) */
    uint32_t ph_mute;                  /* the parts out as the last phrase began */
    int same_n;                        /* the phrases begun since the parts last changed */
} H;
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
static uint32_t log_fx;                /* (the host's log: the hands' effects over the bar) */
#endif
static uint32_t fx_snap;               /* the hands' LP or HP let go a sixteenth before the phrase: it opens in that
                                        * sixteenth (wz.c), open as the phrase's first kick lands */

void wz_touched(int track)
{
    if (track >= 0 && track < WZ_NTRACK)
        touched_at[track] = H.bar + 1u;   /* (+1: 0 is "never") */
}
static int touched_lately(int t) { return touched_at[t] && H.bar + 1u - touched_at[t] < 16u; }

int wz_free_slot(void)
{
    int t, s = wz_src[0] & 1;
    for (t = 1; t < WZ_NTRACK; t++)
        if ((wz_src[t] & 1) != s)
            return -1;
    return H.moving ? -1 : 1 - s;
}
void wz_song_unready(void) { song_ready = 0; }   /* (the main loop: the other slot about to be written again) */
void wz_song_ready(void)
{
    song_ready = 1;
    wz_want_song = 0;
}
int wz_song_waiting(void) { return song_ready && !H.moving; }

/* the UI's phrase: its bars (eight, HAND's four), the one playing, and 1 when a song waits to come in at its end */
int wz_phrase(int *len, int *at)
{
    int hand = wz.mode == MODE_HAND;
    uint32_t l = hand ? 4u : 8u, n = hand ? H.bar : H.song_bar;   /* (both count the bar under way) */
    *len = (int)l;
    *at = (int)((n + l - 1u) % l);
    if (!song_ready || H.moving)
        return 0;
    if (hand || !H.set_on)
        return 1;
    n = (n + l - 1u) / l * l;          /* (the next phrase's first bar: a set's own next song only near this one's end) */
    return n + 48u >= H.song_len || H.cue_next || !H.asked;
}

/* the sixteenth about to sound begins a phrase (wz_phrase's): STOP held waits for it */
static int phrase_turns(void)
{
    const int hand = wz.mode == MODE_HAND;
    const uint32_t l = hand ? 4u : 8u, n = hand ? H.bar : H.song_bar;   /* (the bar ending: its phrase's last?) */
    return s16 && (s16 & 15u) == 0u && n % l == 0u;
}

/* the parts' entries per style (the energy each comes in at) */
static const float THR[WZ_NSTYLE][WZ_NTRACK] = {
    /*            KICK  LOW   CLAP  HAT   OPEN  RIDE  TOM   METAL LOOP  STAB  ATMOS */
    /* HYPNOTIC */ {0.0f, 0.2f, 0.6f, 0.15f, 0.5f, 0.7f, 0.8f, 0.75f, 0.3f, 0.85f, 0.0f},
    /* DEEP     */ {0.0f, 0.25f, 0.5f, 0.2f, 0.55f, 0.75f, 0.85f, 0.9f, 0.5f, 0.3f, 0.0f},
    /* GROOVE   */ {0.0f, 0.3f, 0.45f, 0.1f, 0.72f, 0.75f, 0.25f, 0.55f, 0.5f, 0.8f, 0.3f},
    /* INDUSTR. */ {0.0f, 0.2f, 0.5f, 0.25f, 0.72f, 0.75f, 0.45f, 0.3f, 0.72f, 0.85f, 0.1f},
    /* ACID     */ {0.0f, 0.25f, 0.5f, 0.15f, 0.7f, 0.8f, 0.85f, 0.85f, 0.3f, 0.9f, 0.3f},
    /* MINIMAL  */ {0.0f, 0.25f, 0.45f, 0.1f, 0.72f, 0.8f, 0.35f, 0.68f, 0.55f, 0.8f, 0.25f},
};

static int has_notes(const wz_track_t *tr)
{
    uint32_t i;
    for (i = 0; i < tr->len && i < WZ_STEPS; i++)
        if (tr->step[i].v & WZ_ON)
            return 1;
    return 0;
}

/* a song begins (at song_bar): its plan */
static void song_plan(int slot, uint32_t at_bar)
{
    const wz_song_t *s = &wz_song[slot];
    int t, st = s->style < WZ_NSTYLE ? s->style : 0;
    uint32_t r = (uint32_t)s->seed * 2654435761u + 1u +
                 (H.set_on ? (uint32_t)H.set_seed * 977u + (uint32_t)H.song_n : H.bar) * 40503u;
    /* (FLOW's next round: another plan; a set's: from its SEED, the same again) */
    r ^= r >> 16;                      /* (mixed: the songs' lengths and breaks not in step with each other) */
    r *= 0x7FEB352Du;
    r ^= r >> 15;
    H.song_bar = at_bar;
    H.sw_until = 0;
    H.song_len = 176u + 8u * (r % 5u);  /* 176..208 bars: five to six and a half minutes */
    H.brk_at = (r >> 8) % 100u < 45u ? (int)(8 + (r >> 16) % 3u) : -1;   /* (a break in about half the songs, in
                                                                          * their first half: a long run after) */
    H.wave_ofs = (r >> 28) & 3u;
    H.brk_len = 1 + (int)((r >> 20) & 1u);
    for (t = 0; t < WZ_NTRACK; t++) {
        r = r * 1664525u + 1013904223u;
        H.thr[t] = t == T_KICK ? 0.0f : THR[st][t] + ((float)(r >> 24) * (1.0f / 255.0f) - 0.5f) * 0.2f;
    }
    {                                  /* one part, at least, comes and goes with the wave (in at its 0.80 and 0.87,
                                        * out at 0.72 and 0.77): the percussion's nearest, else the loop's or the
                                        * chord's; else a song of the same parts for minutes */
        static const uint8_t TG[6] = {T_OPEN, T_RIDE, T_TOM, T_METAL, T_LOOP, T_STAB};
        int i, best = -1;
        float bd = 9.0f;
        for (i = 0; i < 6; i++) {
            float d = H.thr[TG[i]] - 0.79f;
            d = d < 0.0f ? -d : d;
            if (i == 4 && best >= 0)
                break;
            if (has_notes(&s->tr[TG[i]]) && H.thr[TG[i]] >= 0.65f && d < bd)   /* (not a part of the middle
                                                                                 * energies: DEEP's open hat) */
                bd = d, best = TG[i];
        }
        if (best >= 0)
            H.thr[best] = 0.79f;
    }
    {                                  /* the part whose tone sweeps: the loop, the chords or the hats */
        static const uint8_t SW[4] = {T_LOOP, T_STAB, T_HAT, T_METAL};
        H.sweep_t = SW[(r >> 12) & 3u];
        if (!has_notes(&s->tr[H.sweep_t]))
            H.sweep_t = T_LOOP;
        H.sweep_ph = 0.0f;
        H.sweep_d = 0.15f + (float)((r >> 4) & 7u) * 0.03f;
        if (st == ST_ACID && has_notes(&s->tr[T_LOOP]))   /* (ACID: the line's, further: a hand on its filter) */
            H.sweep_t = T_LOOP, H.sweep_d += 0.15f;
    }
}

/* the energy at a phrase of the song (0..1) */
static float energy_at(uint32_t ph, uint32_t nph)
{
    static const float INTRO[4] = {0.2f, 0.36f, 0.52f, 0.66f};
    static const float WAVE[4] = {0.0f, 0.08f, 0.15f, 0.05f};
    if (ph < 4u)
        return INTRO[ph];
    if (H.brk_at >= 0 && (int)ph >= H.brk_at && (int)ph < H.brk_at + H.brk_len)
        return 0.4f;
    if (H.brk_at >= 0 && (int)ph == H.brk_at + H.brk_len)
        return 1.0f;
    if (ph + 4u >= nph && H.ending) {  /* the set's end: down to the kick and the air */
        static const float END[4] = {0.62f, 0.44f, 0.24f, 0.06f};   /* (a few parts a phrase) */
        return END[ph + 4u - nph < 4u ? ph + 4u - nph : 3u];
    }
    if (ph + 4u >= nph)
        return 0.75f - 0.12f * (float)(ph + 4u - nph);
    return 0.72f + WAVE[((ph >> 1) + H.wave_ofs) & 3u] + (H.brk_at >= 0 && (int)ph > H.brk_at ? 0.06f : 0.0f);
}

/* HOME's ENERGY on the phrase's energy: 50 nothing, 0 -0.4 (the later parts out), 100 +0.4 (they come sooner) */
static float energy_off(void) { return ((float)wz.macro[0] - 50.0f) * 0.008f; }
static float set_place(void);
/* AUTO PLAY's arc on it too, a little: -0.12 at its foot, +0.12 at its top (at each phrase) */
static float arc_off(void) { return H.set_on ? (wz_arc_at(wz.arc, set_place()) - 0.5f) * 0.24f : 0.0f; }

/* a part coming back in: from thin, opening over two bars */
static void part_in(int t)
{
    xh[t] = xh_t[t] > 0.3f ? xh[t] : 0.35f;
    xh_t[t] = 0.0f;
    xh_rate[t] = (float)MAXN / (sp16 * 32.0f) * 0.35f;
}

/* who plays at the phrase's energy with ENERGY on it (the moving parts left to the move) */
static void parts(void)
{
    int t;
    uint32_t ph = H.song_bar / 8u, m = 0;
    const float en = fm_maxf(H.energy + H.e_off, 0.05f);   /* (the kick, whatever: thresholds of 0 stay in) */
    for (t = 0; t < WZ_NTRACK; t++) {
        const int sw = H.sw_until > H.song_bar;   /* (a trade: the two parts' entries swapped) */
        int out = en < (sw && t == H.sw_in ? H.thr[H.sw_out] : sw && t == H.sw_out ? H.thr[H.sw_in] : H.thr[t]);
        if (H.moving && wz_src[t] == H.dst) {   /* gone over to the next song: the move's */
            m |= amute & (1u << t);
            continue;
        }
        if (H.in_break && (t == T_KICK || t == T_LOW))
            out = 1;
        if (ph == 0u && t == T_LOW)    /* (a song from its start: the kick and the hats first, the bass waits a
                                        * phrase, as a record's intro for the mix) */
            out = 1;
        if (H.in_break && (t == T_ATMOS || t == T_STAB))
            out = 0;
        if (touched_lately(t) && !(H.in_break && (t == T_KICK || t == T_LOW)))
            out = 0;                   /* edited by the user: it plays, as written (but for a break's low end) */
        if (out)
            m |= 1u << t;
        else if (amute >> t & 1u)      /* coming in */
            part_in(t);
    }
    amute = m;
}

/* MANUAL: ENERGY under 50 lets the parts go from the last to come in (the song's plan's order: at 0 the kick and what
 * comes in with it), a part being edited aside; over 50 nothing more (all plays) */
static uint32_t manual_cut(void)
{
    const float en = 0.95f + ((float)wz.macro[0] - 50.0f) * 0.019f;
    uint32_t m = 0;
    int t;
    if (wz.macro[0] >= 50)
        return 0;
    for (t = 1; t < WZ_NTRACK; t++)
        if (H.thr[t] > en && !touched_lately(t))
            m |= 1u << t;
    return m;
}

/* the arrangement for this phrase: its energy, a break, who plays */
static void arrange(void)
{
    int t;
    uint32_t ph = H.song_bar / 8u, nph = H.song_len / 8u;
    H.energy = energy_at(ph, nph);
    if (H.energy < 0.05f)
        H.energy = 0.05f;              /* (the kick, whatever: thresholds of 0 stay in) */
    H.in_break = H.brk_at >= 0 && (int)ph >= H.brk_at && (int)ph < H.brk_at + H.brk_len;
    if (H.in_break) {                  /* (a planned break only with something to play over it, as below: not in a
                                        * song of the kick alone, as a new one starts, nor one of parts that need
                                        * more energy than a break's) */
        int rest = 0;
        for (t = 0; t < WZ_NTRACK; t++)
            if (t != T_KICK && t != T_LOW && has_notes(TR(t)) && !(wz.mute >> t & 1u) &&
                (t == T_ATMOS || t == T_STAB || H.energy >= H.thr[t] || touched_lately(t)))
                rest = 1;
        H.in_break = rest;
    }
    if (H.cue_break && ++H.cue_break > (wz.mode == MODE_AUTO ? 3 : 5))
        H.cue_break = 0, H.dropping = 1;   /* (the hand's break: two phrases in AUTO, four else, then the drop) */
    if (H.cue_break)
        H.in_break = 1, H.energy = 0.4f;
    if (H.dropping)
        H.in_break = 0, H.energy = 1.0f, H.dropping = 0;
    if (H.in_break || ph + 4u >= nph)
        H.sw_until = 0;                /* (a trade: over with a break or the outro) */
    H.e_knob = energy_off();
    H.e_off = H.e_knob + arc_off();
    parts();
    wz_st.section = H.moving ? SEC_MOVE : H.in_break ? SEC_BREAK : ph < 4u ? SEC_INTRO
                    : ph + 4u >= nph ? SEC_OUTRO : SEC_GROOVE;
}

/* a move to the other slot: each part's bar */
void wz_move_to_other(int bars)
{
    int t, from = wz_src[T_KICK] & 1, to = 1 - from;
    const wz_song_t *a = &wz_song[from], *b = &wz_song[to];
    H.sw_until = 0;
    uint32_t q = bars >= 32 ? 8u : bars >= 16 ? 4u : 2u;   /* a phase's bars */
    static const uint8_t PHASE[WZ_NTRACK] = {5, 5, 2, 1, 1, 1, 2, 2, 3, 3, 3};   /* (the bass and the kick over
                                                                                * together: a DJ's low swap) */
    static const uint8_t QUICK[WZ_NTRACK] = {3, 3, 2, 1, 1, 1, 2, 2, 2, 2, 2};   /* (into a hard song, now and
                                                                                * then: quicker, as DJs mix those) */
    const uint8_t *ph = PHASE;
    if (H.moving)
        return;
    if (q == 8u && (b->style == ST_GROOVE || b->style == ST_INDUSTRIAL) && (H.set_on ? H.next_quick : (int)(rnd() & 1u)))
        ph = QUICK;
    H.line_low = !has_notes(&a->tr[T_LOW]) || !has_notes(&b->tr[T_LOW]);   /* (an acid song whose line is the bass:
                                                                            * the other's bass neither under it nor
                                                                            * before the kick) */
    for (t = 0; t < WZ_NTRACK; t++) {
        int a_on = has_notes(&a->tr[t]) && !(amute >> t & 1u), b_on = has_notes(&b->tr[t]);
        if (!a_on && !b_on)
            H.swap_at[t] = 0;          /* (silent in both: over at once) */
        else if (H.line_low && (t == T_LOW || t == T_LOOP))
            H.swap_at[t] = (int16_t)(ph[T_LOW] * q);   /* the low end's bar */
        else if (!a_on)
            H.swap_at[t] = 0;          /* the other song's part comes in over this one at once */
        else
            H.swap_at[t] = (int16_t)(ph[t] * q);
    }
    H.moving = 1;
    H.mv_bar = 0;
    H.mv_len = 6u * q;
    H.mv_glide = H.swap_at[T_KICK] > 0 && (uint32_t)H.swap_at[T_KICK] < 4u * q ? (uint32_t)H.swap_at[T_KICK] : 4u * q;
    H.dst = (uint8_t)to;
    wz_st.move_dst = (uint8_t)to;
    H.bpm_from = clampf(wz.bpm, 60.0f, 180.0f);   /* (the tempo playing: GLO may have moved it) */
    H.mv_held = wz.tempo_hold;
    H.bpm_to = (float)b->bpm10 * 0.1f;
    wz_st.moving = 1;
}

/* the move, at each bar */
static void move_bar(void)
{
    int t, done = 1;
    uint32_t q = H.mv_len / 6u;
    if (wz.tempo_hold)
        H.mv_held = 1;                 /* (HOLD turned on in the move: the tempo stays from here; off in it, it
                                        * stays till the next move) */
    if ((wz.mode == MODE_AUTO || wz.mode == MODE_FLOW) && !H.mv_held) {   /* the tempo carried over the first two
                                                                         * thirds (or up to the kick's bar, if
                                                                         * that comes sooner) */
        float f = clampf((float)H.mv_bar / (float)(H.mv_glide ? H.mv_glide : 4u * q), 0.0f, 1.0f);
        if (H.bpm_to > 40.0f)
            wz.bpm = H.bpm_from + (H.bpm_to - H.bpm_from) * f;
    }
    for (t = 0; t < WZ_NTRACK; t++) {
        int at = H.swap_at[t], low = t == T_KICK || t == T_LOW || (t == T_LOOP && H.line_low);
        if (at < 0)
            continue;
        done = 0;
        if ((int)H.mv_bar + (int)q / 2 == at && !low) {   /* leaving: thinner, an echo thrown */
            xh_t[t] = 0.45f;
            xh_rate[t] = (float)MAXN / (sp16 * 16.0f * (float)(q / 2u ? q / 2u : 1u)) * 0.45f;
        }
        if ((int)H.mv_bar == at) {
            if (touched_lately(t) && H.mv_bar < H.mv_len + 16u) {
                H.swap_at[t] = (int16_t)(at + 8);
                continue;
            }
            if (!low && has_notes(TR(t)) && !(amute >> t & 1u))
                send_add[t] = 0.5f;    /* the last of it into the echo */
            wz_src[t] = H.dst;
            V[t].choke = 0;
            if (t == T_KICK)
                H.kick_mv = H.mv_bar;
            if (low) {                 /* the low end at a phrase: straight over */
                xh[t] = xh_t[t] = 0.0f;
            } else {                   /* the newcomer: thin, opening over the phase */
                xh[t] = 0.55f;
                xh_t[t] = 0.0f;
                xh_rate[t] = (float)MAXN / (sp16 * 16.0f * (float)q) * 0.55f;
            }
            if (THR[wz_song[H.dst].style % WZ_NSTYLE][t] > 0.75f && t != T_KICK)   /* (the new song's later parts
                                                                                    * wait for its arrangement) */
                amute |= 1u << t;
            else
                amute &= ~(1u << t);
            H.swap_at[t] = -1;
        }
    }
    H.mv_bar++;
    if (done) {                        /* over: the new song is the song */
        if ((wz.mode == MODE_AUTO || wz.mode == MODE_FLOW) && H.bpm_to > 40.0f && !H.mv_held)
            wz.bpm = H.bpm_to;         /* (at its own tempo) */
        wz_st.section = SEC_GROOVE;    /* (its fifth phrase: past its intro, before any break) */
        H.moving = 0;
        wz_st.moving = 0;
        song_ready = 0;
        song_plan(H.dst, 0);
        H.song_bar = 4u * 8u + (H.mv_bar - 1u - H.kick_mv);   /* (its intro played under the move; its bar 32 the
                                                               * one the kick went over at: the phrases in step) */
        H.asked = 0;
        if (H.set_on)
            H.song_n++;
        wz_st.song_n = (uint8_t)H.song_n;
    }
}

/* an arc's height at p: its sixteen heights at their sixteenths' middles, a line between (the ends held) */
float wz_arc_at(const volatile uint8_t *arc, float p)
{
    float x = p * 16.0f - 0.5f;
    int i;
    if (x <= 0.0f)
        return (float)arc[0] * 0.01f;
    if (x >= 15.0f)
        return (float)arc[15] * 0.01f;
    i = (int)x;
    return ((float)arc[i] + (x - (float)i) * (float)(arc[i + 1] - arc[i])) * 0.01f;
}

/* ARC's shapes: the set's arc (up to two thirds in, then down), a rise to the end, an early peak and a long fall, two
 * peaks, waves (three), flat */
void wz_arc_shape(volatile uint8_t *arc, int shape)
{
    static const uint8_t TWO[16] = {10, 30, 55, 80, 95, 85, 65, 50, 45, 55, 75, 92, 100, 80, 45, 15};
    int i;
    for (i = 0; i < 16; i++) {
        const float p = ((float)i + 0.5f) / 16.0f;
        float h;
        switch (shape) {
        case ARC_RISE: h = 0.05f + 0.95f * p; break;
        case ARC_EARLY: h = p < 0.3f ? p / 0.3f : 1.0f - 0.9f * (p - 0.3f) / 0.7f; break;
        case ARC_TWO: h = (float)TWO[i] * 0.01f; break;
        case ARC_WAVE: h = 0.15f + 0.35f * (1.0f - fm_cosf(6.2831853f * 3.0f * p)); break;
        case ARC_FLAT: h = 0.55f; break;
        default: h = p < 0.65f ? p / 0.65f : (1.0f - p) / 0.35f; break;
        }
        arc[i] = (uint8_t)clamp((int)(h * 100.0f + 0.5f), 0, 100);
    }
}

/* where the set is on its arc (0..1): from the anchor to the end; endless, round each hour */
static float set_place(void)
{
    if (!H.len_s) {
        const float p = H.a_p + (H.set_s - H.a_t) * (1.0f / 3600.0f);
        return p - (float)(int)p;
    }
    if (H.set_s >= (float)H.len_s || (float)H.len_s - H.a_t < 1.0f)
        return 1.0f;
    return H.a_p + (H.set_s - H.a_t) / ((float)H.len_s - H.a_t) * (1.0f - H.a_p);
}

/* AUTO PLAY: the next song's style and tempo, along the set's arc */
static void ask_next(void)
{
    float arc;
    uint32_t r = rnd();
    if (H.set_on) {                    /* (the set's path from its SEED: a number plays the same set again) */
        r = (uint32_t)H.set_seed * 2654435761u + (uint32_t)H.song_n * 0x9E3779B9u;
        r ^= r >> 16;
        r *= 0x7FEB352Du;
        r ^= r >> 15;
        r *= 0x846CA68Bu;
        r ^= r >> 16;
    }
    int st, cur = SG(T_KICK)->style, root = SG(T_KICK)->root;
    if (!H.set_on) {                   /* FLOW's or HAND's NEXT: the same style and tempo, a related key */
        static const int8_t MOVE[4] = {0, 7, 5, -2};
        wz_want_style = (uint8_t)cur;
        wz_want_root = (uint8_t)((root + MOVE[(r >> 12) % 4u] + 12) % 12);
        wz_want_bpm10 = SG(T_KICK)->bpm10;
        wz_want_seed = (uint16_t)(r >> 3);
        wz_want_song = 1;
        H.asked = 1;
        return;
    }
    arc = wz_arc_at(wz.arc, set_place());   /* (ARC's: by default up to two thirds in, then down) */
    {                                  /* (each stage's styles: minimal now and then at the ends, acid now and then
                                        * in the middle and at the peak) */
        static const uint8_t LOWS[5] = {ST_HYPNOTIC, ST_DEEP, ST_HYPNOTIC, ST_DEEP, ST_MINIMAL};
        static const uint8_t MIDS[7] = {ST_HYPNOTIC, ST_GROOVE, 0xFF, ST_HYPNOTIC, ST_GROOVE, 0xFF, ST_ACID};
        static const uint8_t PEAKS[6] = {ST_INDUSTRIAL, ST_GROOVE, ST_INDUSTRIAL, ST_GROOVE, ST_ACID, ST_INDUSTRIAL};
        st = arc < 0.3f ? LOWS[r % 5u] : arc < 0.7f ? MIDS[r % 7u] : PEAKS[r % 6u];
        if (st == 0xFF)                /* (the same style again) */
            st = cur;
    }
    if (st == cur && (r >> 8) % 3u == 0u)   /* (another style now and then, but of the set's stage) */
        st = arc < 0.3f ? (st == ST_DEEP ? ST_HYPNOTIC : ST_DEEP)
           : arc < 0.7f ? (st == ST_GROOVE ? ST_HYPNOTIC : ST_GROOVE)
                        : (st == ST_GROOVE ? ST_INDUSTRIAL : ST_GROOVE);
    if (st == ST_ACID && H.acid_n && H.song_n + 1 - H.acid_n < 5)   /* (acid seldom: four songs between, at least) */
        st = arc < 0.7f ? ST_GROOVE : ST_INDUSTRIAL;
    if (st == ST_ACID)
        H.acid_n = H.song_n + 1;
    {                                  /* the key: the same, a fifth, a fourth or the relative's */
        static const int8_t MOVE[6] = {0, 7, 5, 0, -2, 3};
        root = (root + MOVE[(r >> 12) % 6u] + 12) % 12;
    }
    wz_want_style = (uint8_t)st;
    wz_want_root = (uint8_t)root;
    H.next_quick = (int)((r >> 24) & 1u);
    {                                  /* the tempo: the set's arc, within 2 BPM of the song playing's own (not of
                                        * the tempo playing: one TEMPO moved, or HOLD held, the set's goes on under
                                        * it, and the next move glides back to it in AUTO) */
        int want = (int)(10.0f * (128.0f + 10.0f * arc + (float)((r >> 16) % 3u) - 1.0f)),
            now = SG(T_KICK)->bpm10 >= 600u && SG(T_KICK)->bpm10 <= 1800u ? (int)SG(T_KICK)->bpm10 : 1280;
        want = want > now + 20 ? now + 20 : want < now - 20 ? now - 20 : want;
        wz_want_bpm10 = (uint16_t)want;
    }
    wz_want_seed = (uint16_t)(H.set_seed + (uint16_t)H.song_n * 7919u);
    wz_want_song = 1;
    H.asked = 1;
}

static const uint16_t LEN_S[WZ_NLEN] = {1800, 2700, 3600, 5400, 7200, 0};   /* LENGTH's seconds (0: endless) */

static void set_begin(void)
{
    H.set_on = 1;
    H.ending = 0;
    H.cut = 0;
    H.set_s = 0.0f;
    H.len_was = wz.auto_len % WZ_NLEN;
    H.len_s = LEN_S[H.len_was];
    H.a_t = H.a_p = 0.0f;
    H.song_n = 1;
    H.asked = 0;
    H.acid_n = SG(T_KICK)->style == ST_ACID ? 1 : 0;
    H.set_seed = wz.auto_seed ? wz.auto_seed : (uint16_t)(((rnd() ^ wz.stir * 0x9E3779B9u) >> 7) % 999u + 1u);
    /* (NEW: 1..999 too, from the engine's chances and the time of PLAY: the AUTO page shows it, to play the set
     * again by its number) */
    wz_st.set_seed = H.set_seed;
    wz_st.song_n = 1;
    wz_st.set_len = H.len_s;
}

/* LENGTH turned in a set: the arc from where it is now to the new end (endless: on from here, an hour a round); short
 * of the time played, the song playing is the last (a song asked for not taken); long enough again, the set goes on */
static void set_length(void)
{
    const float p = set_place();
    H.len_was = wz.auto_len % WZ_NLEN;
    H.len_s = LEN_S[H.len_was];
    H.a_t = H.set_s;
    H.a_p = p >= 1.0f ? 0.999f : p;
    wz_st.set_len = H.len_s;
    if (H.ending && (!H.len_s || (float)H.len_s > H.set_s + 240.0f)) {   /* (four minutes and more: room for a song) */
        H.ending = 0;
        H.cut = 0;
    }
}

static void hand_fx_off(void);

/* the phrases marked: on the eighth bar of sixteen (the sixteenth has its fill and the hands' effects), now and then a
 * small mark on the last beat, so that the eight bars are heard; how often and which by the style (the quiet ones
 * seldom and small), times MOVES (50 as here, 0 none); none in a move (its parts change at each phrase already) */
enum { MK_NONE, MK_FILL, MK_KICK, MK_HATS, MK_TOPS, MK_LIFT, MK_THROW };
static const uint8_t MARK_P[WZ_NSTYLE] = {25, 40, 70, 60, 50, 30};   /* (HYP DEEP GRV IND ACID MIN, at MOVES 50) */
static const uint8_t MARK_K[WZ_NSTYLE][4] = {   /* (one of four) */
    {MK_HATS, MK_HATS, MK_LIFT, MK_TOPS},   /* HYPNOTIC: the hats or the tops out a beat, the swept part opened */
    {MK_HATS, MK_THROW, MK_HATS, MK_THROW},   /* DEEP: the hats out a beat, the chord thrown into the echo */
    {MK_FILL, MK_FILL, MK_KICK, MK_FILL},   /* GROOVE: a fill, or the low end out a beat */
    {MK_KICK, MK_KICK, MK_FILL, MK_KICK},   /* INDUSTRIAL: the low end out a beat, or a fill */
    {MK_LIFT, MK_LIFT, MK_KICK, MK_LIFT},   /* ACID: the line opened over the last two beats, or the low end out */
    {MK_TOPS, MK_TOPS, MK_THROW, MK_TOPS},   /* MINIMAL: the clicks out a beat, or the chord into the echo */
};
#ifdef PLAT_HOST
static int marks_n;
int wz_marks(void) { return marks_n; }
#endif
static void hand_mark(void)
{
    const int st = SG(T_KICK)->style % WZ_NSTYLE;
    const uint32_t ph = H.song_bar / 8u, nph = H.song_len / 8u;
    uint32_t r, p;
    H.mark = MK_NONE;
    if (wz.mode == MODE_HAND || H.fx_hold_until || H.cue_break || H.cue_drop || H.dropping || H.in_break)
        return;                        /* (a bar with the hands' effect, or a break: as it is) */
    if (H.moving || (H.song_bar % 16u) != 7u || ph < 4u || ph + 4u >= nph)
        return;                        /* (not in a move, the intro nor the outro: their phrases change already) */
    r = (uint32_t)SG(T_KICK)->seed * 2654435761u ^ H.bar * 0x85EBCA6Bu ^ 0x9E3779B9u;   /* (not rnd(): the hands'
                                                                                       * draws as they were) */
    r ^= r >> 16;
    r *= 0x7FEB352Du;
    r ^= r >> 15;
    r *= 0x846CA68Bu;
    r ^= r >> 16;
    p = (uint32_t)MARK_P[st] * (uint32_t)wz.auto_fx / 50u;
    if (r % 100u >= p)
        return;
    H.mark = MARK_K[st][(r >> 8) & 3u];
#ifdef PLAT_HOST
    marks_n++;
#endif
}
/* the tracks a mark leaves out over the last beat (those playing, not one being edited) */
static uint32_t mark_mask(void)
{
    uint32_t m = H.mark == MK_KICK ? (1u << T_KICK) | (1u << T_LOW)
               : H.mark == MK_HATS ? (1u << T_HAT) | (1u << T_OPEN) | (1u << T_RIDE)
               : H.mark == MK_TOPS ? (1u << T_HAT) | (1u << T_OPEN) | (1u << T_RIDE) | (1u << T_METAL) | (1u << T_TOM)
               : 0u;
    int t;
    for (t = 0; t < WZ_NTRACK; t++)
        if (touched_lately(t))
            m &= ~(1u << t);
    return m;
}
/* a part a mark works on (the swept one opened; the chord, else the loop or the metal, thrown): -1 none playing */
static int mark_part(int a, int b)
{
    if (has_notes(TR(a)) && !((wz.mute | amute) >> a & 1u) && !touched_lately(a))
        return a;
    if (has_notes(TR(b)) && !((wz.mute | amute) >> b & 1u) && !touched_lately(b))
        return b;
    return -1;
}

/* the sections turned: at the end of thirty-two bars, now and then, something bigger than a phrase's fill or mark,
 * over its last two bars (the hands' own effects silent under it), and the next section a little other: two parts
 * traded, the one out comes in and one playing goes, for its 32 bars. How often and which by the style, times MOVES;
 * none in a move, the intro, the outro, by a break or the set's end. Its draws its own (not rnd(): no turn drawn, the
 * song as it was) */
enum { TN_NONE, TN_DROP, TN_STRIP, TN_WASH, TN_OPEN };
/*   DROP   the low end out over the last bar, the riser over both, a fill on the last beat: it drops back in
 *   STRIP  all but the kick and the bass (and the air) out over both bars
 *   WASH   the low end out over the last bar in the reverb's wash, the chord thrown into the echo on its last beat
 *   OPEN   the swept part (ACID: the line) opened over both bars, the riser with it; shut at once at the turn */
static const uint8_t TURN_P[WZ_NSTYLE] = {35, 35, 55, 55, 50, 30};   /* (HYP DEEP GRV IND ACID MIN, at MOVES 50) */
static const uint8_t TURN_K[WZ_NSTYLE][4] = {   /* (one of four) */
    {TN_STRIP, TN_STRIP, TN_OPEN, TN_DROP},   /* HYPNOTIC */
    {TN_WASH, TN_WASH, TN_STRIP, TN_OPEN},   /* DEEP */
    {TN_DROP, TN_DROP, TN_STRIP, TN_DROP},   /* GROOVE */
    {TN_DROP, TN_DROP, TN_WASH, TN_DROP},   /* INDUSTRIAL */
    {TN_OPEN, TN_OPEN, TN_DROP, TN_STRIP},   /* ACID */
    {TN_STRIP, TN_WASH, TN_STRIP, TN_STRIP},   /* MINIMAL */
};
#ifdef PLAT_HOST
static int turns_n, trades_n;
int wz_turns(int trades) { return trades ? trades_n : turns_n; }
#endif
/* the tracks out (low: the kick and the bass; else all but them and the air), not one being edited */
static uint32_t turn_mask(int low)
{
    uint32_t m = low ? (1u << T_KICK) | (1u << T_LOW)
                     : ((1u << WZ_NTRACK) - 1u) & ~((1u << T_KICK) | (1u << T_LOW) | (1u << T_ATMOS));
    int t;
    for (t = 0; t < WZ_NTRACK; t++)
        if (touched_lately(t))
            m &= ~(1u << t);
    return m;
}
static void turn_off(void)
{
    fx_auto &= ~H.turn_bits;
    H.turn_bits = 0;
    H.turn_until = 0;
    H.turn = TN_NONE;
    turn_out = 0;
}
/* a bar begins (the song's bar about to play: song_bar): the turn's two bars, after the hands' effects were drawn */
static void hand_turn(void)
{
    const int st = SG(T_KICK)->style % WZ_NSTYLE;
    const uint32_t at = H.song_bar % 32u, pb = (H.song_bar + 2u) / 8u, nph = H.song_len / 8u;
    uint32_t r, p;
    if (at == 31u && H.turn) {         /* the last bar */
        if (H.turn == TN_DROP || H.turn == TN_WASH)
            turn_out = turn_mask(1);
        if (H.turn == TN_OPEN && H.turn_t >= 0)   /* (the sweep just set its tone: opened as far again) */
            tone_off[H.turn_t] = H.turn_base + 0.45f * 0.5f;
        if (H.turn == TN_WASH) {
            H.turn_from = s16;
            H.turn_bits = 1u << FX_WASH;
            H.turn_until = s16 + 16u;
        }
        return;
    }
    if (at != 30u)
        return;
    if (H.cue_break || H.cue_drop || H.dropping || H.in_break || H.moving || H.ending || H.cue_next || song_ready)
        return;                        /* (a cue, a break, a move or a song waiting for one, the set's end: as it is) */
    if (pb <= 4u || pb + (H.set_on ? 6u : 4u) >= nph)
        return;                        /* (the intro, the outro; in a set the bars its move may begin at) */
    if (H.brk_at >= 0 && (int)pb >= H.brk_at && (int)pb <= H.brk_at + H.brk_len)
        return;                        /* (a break begins there, or drops: its own riser and fill) */
    r = (uint32_t)SG(T_KICK)->seed * 0x9E3779B1u ^ H.bar * 0xC2B2AE35u ^ 0x27D4EB2Fu;
    r ^= r >> 16;
    r *= 0x7FEB352Du;
    r ^= r >> 15;
    r *= 0x846CA68Bu;
    r ^= r >> 16;
    p = (uint32_t)TURN_P[st] * (uint32_t)wz.auto_fx / 50u;
    if (r % 100u >= p)
        return;
    H.turn = TURN_K[st][(r >> 8) & 3u];
    H.turn_r = r;
#ifdef PLAT_HOST
    turns_n++;
#endif
    if (H.turn == TN_STRIP)
        turn_out = turn_mask(0);
    if (H.turn == TN_OPEN) {
        int t = SG(T_KICK)->style == ST_ACID && has_notes(TR(T_LOOP)) ? T_LOOP : H.sweep_t;
        H.turn_t = has_notes(TR(t)) && !((wz.mute | amute) >> t & 1u) && !touched_lately(t) ? t : -1;
        H.turn_base = tone_off[t];
        if (H.turn_t < 0)
            H.turn = TN_DROP;          /* (nothing to open playing: the drop) */
    }
    if (H.turn == TN_DROP || H.turn == TN_OPEN) {
        H.turn_from = s16;
        H.turn_bits = 1u << FX_RISER;
        H.turn_until = s16 + 32u;
        wz_st.section = SEC_BUILD;
    }
}
/* the section's end (before its next is arranged): the turn over, two parts traded for the next 32 bars (one out
 * comes in, one playing goes; not the kick, the bass nor the air, nor one being edited or muted) */
static void turn_end(void)
{
    uint32_t in = 0, out = 0, r = H.turn_r >> 12;
    int t, ni = 0, no = 0;
    turn_off();
    if (song_ready || H.cue_next || H.cue_break || H.cue_drop)
        return;
    for (t = 0; t < WZ_NTRACK; t++) {
        if (t == T_KICK || t == T_LOW || t == T_ATMOS || !has_notes(TR(t)) || (wz.mute >> t & 1u) ||
            touched_lately(t))
            continue;
        if (amute >> t & 1u)
            in |= 1u << t, ni++;
        else
            out |= 1u << t, no++;
    }
    if (!ni || !no)
        return;
    ni = (int)(r % (uint32_t)ni);
    no = (int)((r >> 8) % (uint32_t)no);
    for (t = 0; t < WZ_NTRACK; t++) {
        if ((in >> t & 1u) && ni-- == 0)
            H.sw_in = t;
        if ((out >> t & 1u) && no-- == 0)
            H.sw_out = t;
    }
    H.sw_until = H.song_bar + 32u;
#ifdef PLAT_HOST
    trades_n++;
#endif
}

/* the effects the hands play now and then (AUTO's MOVES, auto_fx: how often, in FLOW too) */
static void hand_fx(void)
{
    int often = wz.auto_fx;
    uint32_t inbar = H.song_bar % 16u;
    int brk_end = H.in_break && !H.cue_break && H.brk_at >= 0 && (H.song_bar % 8u) == 6u &&
                  (int)(H.song_bar / 8u) + 1 == H.brk_at + H.brk_len;
    int brk_start = H.in_break && !H.cue_break && H.brk_at >= 0 && H.song_bar == (uint32_t)H.brk_at * 8u;
    int deep = SG(T_KICK)->style == ST_DEEP || SG(T_KICK)->style == ST_MINIMAL;   /* (their throws: dub) */
    int calm = deep || SG(T_KICK)->style == ST_HYPNOTIC;   /* (no gate, few repeats: a throw or a sweep instead) */
    int coin;
    if (H.fx_hold_until && H.fx_hold_until <= (int)s16 + 1)   /* (one to its bar's end: off now, as hands_step would) */
        hand_fx_off();
    if (H.fx_hold_until)
        return;
    if (brk_start && often > 0 && rnd() % 100u < 60u) {   /* a break's first bars: the space washed (the kick's gap
                                                           * filled with its tail), two, four in the calm styles */
        H.fx_from = (int)s16;
        H.fx_bits = 1u << FX_WASH;
        H.fx_hold_until = (int)(s16 + (calm ? 64u : 32u));
        return;
    }
    if (brk_end && often > 0) {        /* a break's last two bars: the riser */
        H.fx_from = (int)s16;
        H.fx_bits = 1u << FX_RISER;
        H.fx_hold_until = (int)(s16 + 32u);
        if (!H.moving)
            wz_st.section = SEC_BUILD;
        return;
    }
    if (H.moving && often > 0 && H.swap_at[T_KICK] >= 0 && H.mv_bar == (uint32_t)H.swap_at[T_KICK] &&
        !touched_lately(T_KICK) && !touched_lately(T_LOW)) {   /* (a kick or a bass being edited: no cut; the
                                                                * kick's swap waits, and an edit plays as written) */
        H.fx_from = (int)s16;          /* the bar before the low swap: the lows cut, as a DJ does */
        H.fx_bits = 1u << FX_LOWCUT;
        H.fx_hold_until = (int)(s16 + 16u);
        return;
    }
    {
        const uint32_t r0 = rnd();     /* (its high bits: the long wash's coin, below; one draw, the hands' chances
                                        * kept) */
        if ((int)(r0 % 100u) >= often)
            return;
        coin = (int)(r0 >> 24 & 1u);
    }
    H.fx_from = (int)s16;
    if (inbar == 14u && !(H.moving && H.swap_at[T_KICK] == (int16_t)(H.mv_bar + 1u)) && rnd() % 3u == 0u) {   /* now and then two bars: a throw or a sweep into the phrase */
        uint32_t k = rnd() % 3u;
        H.fx_bits = k == 0 ? 1u << FX_THROW : k == 1 ? 1u << FX_LP : 1u << FX_HP;
        H.fx_hold_until = (int)(s16 + 32u);
    } else if (inbar == 15u) {  /* a phrase's last bar: a throw, a sweep or a repeat */
        uint32_t r = rnd(), k = r % 4u, r3 = (r >> 2) & 1u;   /* (one draw: the hands' chances kept) */
        if (k == 3u && calm && ((r >> 3) & 3u) != 0u)
            k = (r >> 5) % 3u;         /* (HYPNOTIC, DEEP, MINIMAL: a repeat one time in four, else a throw or a
                                        * sweep) */
        H.fx_bits = k == 0 ? (deep ? 1u << FX_DUB : 1u << FX_THROW)   /* (DEEP: the dub throw, darker) */
                  : k == 1 ? 1u << FX_LP : k == 2 ? 1u << FX_HP : r3 ? 1u << FX_R3 : 1u << FX_R8;
        H.fx_hold_until = (int)(s16 + 16u);
        if (k == 3)                    /* (the repeat: 1/8 the bar's last beat only; 3/16 its second half, the
                                        * kick rolling in threes into the phrase) */
            H.fx_from = (int)(s16 + (r3 ? 8u : 12u));
    } else if (inbar == 7u) {          /* the gate: a beat, two, or the bar's second half into the phrase, in
                                        * eighths as the key (one draw, as before: the hands' chances kept) */
        uint32_t g = rnd();
        if (g % 4u == 0u && !calm) {   /* (not in the calm styles) */
            uint32_t len = (g >> 3) % 3u;
            H.fx_bits = 1u << FX_GATE;
            H.fx_from = (int)s16 + (len == 2u ? 9 : 1);   /* (+1: hands_step sets it a sixteenth ahead) */
            H.fx_hold_until = (int)s16 + (len == 0u ? 5 : len == 1u ? 9 : 17);
        }
    } else if ((inbar & 7u) == 6u && H.same_n >= 2 && !H.moving && !H.in_break && coin) {
        H.fx_bits = 1u << FX_WASH;     /* the same parts for a while (two phrases and more): the room washed over
                                        * the phrase's last two bars, a longer while of it (then two phrases more
                                        * before another) */
        H.fx_hold_until = (int)(s16 + 32u);
        H.same_n = 0;
    }
}
static void hand_fx_off(void)
{
    fx_snap |= fx_auto & H.fx_bits & ((1u << FX_LP) | (1u << FX_HP));
    fx_auto &= ~H.fx_bits;
    H.fx_hold_until = 0;
    H.fx_bits = 0;
}

static void hands_init(void)
{
    int t;
    for (t = 0; t < WZ_NTRACK; t++)
        H.swap_at[t] = -1;
    H.song_len = 192;
    H.brk_at = -1;
}

static void hands_stop(void)
{
    int t;
    H.bar = 0;
    wz_st.tempo_to = 0.0f;
    for (t = 0; t < WZ_NTRACK; t++)    /* (the bars count again from 0) */
        touched_at[t] = 0;
    H.set_on = 0;
    H.ending = 0;
    H.in_break = 0;
    H.cue_break = H.cue_drop = H.cue_fill = H.cue_next = 0;
    H.dropping = 0;
    fx_auto = 0;
    fx_snap = 0;
    H.fx_hold_until = 0;
    H.fx_bits = 0;
    H.same_n = 0;
    H.mark = MK_NONE;
    mark_out = 0;
    turn_off();
    H.sw_until = 0;
    H.mv_held = 0;
    if (H.moving) {                    /* a move stopped half way: every part back in the song the kick plays */
        for (t = 0; t < WZ_NTRACK; t++)
            wz_src[t] = wz_src[T_KICK];
        H.moving = 0;
    }
    for (t = 0; t < WZ_NTRACK; t++)
        H.swap_at[t] = -1;
    wz_st.moving = 0;
    song_ready = 0;
    wz_want_song = 0;
    H.asked = 0;
    wz_st.set_sec = 0;
    wz_st.set_pos = 0.0f;
    H.cut = 0;
    wz_st.song_n = 1;
    fill_on = 0;
    amute = 0;
    H.mcut = 0;
    for (t = 0; t < WZ_NTRACK; t++) {
        tone_off[t] = 0.0f;
        xh_t[t] = 0.0f;
    }
    wz_st.amute = 0;
    wz_st.fx_auto = 0;
    wz_st.section = SEC_GROOVE;
}

/* TEMPO turned while the hands carry the tempo (wz.tempo_nudged, in tenths): the tempo moves by as much and so does
 * the glide, where it goes too (a move's, the set's last bars'); each block, before the tempo glides */
static uint16_t nudge_seen;
static void tempo_nudge(void)
{
    const uint16_t sent = wz.tempo_nudged;
    const float d = 0.1f * (float)(int16_t)(uint16_t)(sent - nudge_seen);
    if (sent == nudge_seen)
        return;
    nudge_seen = sent;
    wz.bpm = clampf(wz.bpm + d, 60.0f, 180.0f);
    if (H.moving) {
        H.bpm_from = clampf(H.bpm_from + d, 60.0f, 180.0f);
        if (H.bpm_to > 40.0f)
            H.bpm_to = clampf(H.bpm_to + d, 60.0f, 180.0f);
    }
    if (H.ending)
        H.end_bpm = clampf(H.end_bpm + d, 60.0f, 180.0f);
    if (wz_st.tempo_to > 0.0f)
        wz_st.tempo_to = clampf(wz_st.tempo_to + d, 60.0f, 180.0f);
}

/* a bar begins */
static void hands_bar(void)
{
    int mode = wz.mode, t;
    float tto = 0.0f;                  /* where the hands carry the tempo this bar (0: they don't) */
    if (mode == MODE_AUTO && H.set_on &&
        ((H.ending && H.song_bar >= H.song_len) || (H.len_s && H.set_s >= (float)H.len_s + 300.0f))) {
        set_ended = 1;
        wz.playing = 0;                /* the set's end, where the next bar would begin: the last one played whole (the
                                        * echo and the reverb ring on) */
        return;
    }
    if (H.bar == 0u)                   /* PLAY: the song from its start */
        song_plan(wz_src[T_KICK] & 1, 0);
    if (wz.cue) {
        switch (wz.cue) {
        case CUE_FILL: H.cue_fill = 1; break;
        case CUE_BREAK: H.cue_break = 1; break;
        case CUE_DROP: H.cue_drop = 1; break;
        case CUE_NEXT: H.cue_next = 1; break;
        default: break;
        }
        wz.cue = CUE_NONE;
    }
    if (mode == MODE_HAND && H.mode_was != MODE_HAND) {   /* MANUAL now: nothing comes in by itself; what the hands
                                                           * had out stays out, as the hand's mutes (the black keys
                                                           * bring it back) */
        H.taken = amute & ~wz.mute;
        wz.mute |= H.taken;
    } else if (mode != MODE_HAND && H.mode_was == MODE_HAND) {   /* the hands again: the parts left muted theirs */
        const uint32_t back = H.taken & wz.mute;
        wz.mute &= ~back;
        amute |= back;
        H.taken = 0;
    }
    H.taken &= wz.mute;                /* (one the hand brought back: the hand's) */
    H.mode_was = mode;
    if (mode == MODE_AUTO && !H.set_on)
        set_begin();
    if (mode != MODE_AUTO)
        H.set_on = 0;
    if (mode != MODE_HAND)
        H.mcut = 0;
    if (!H.set_on && H.cue_next && !H.asked && !song_ready && !H.moving)
        ask_next();                    /* NEXT outside a set: a song like this one */
    if (mode == MODE_HAND) {           /* the hand's: all plays as it is (but what ENERGY lets go) */
        const uint32_t was = H.mcut;
        if (H.turn)
            turn_off();
        H.sw_until = 0;
        amute = H.mcut = manual_cut();
        for (t = 0; t < WZ_NTRACK; t++)
            if ((was & ~amute) >> t & 1u)
                part_in(t);
        for (t = 0; t < WZ_NTRACK; t++)
            tone_off[t] = 0.0f;
        if (H.fx_bits)
            hand_fx_off();
        if (H.cue_break)
            amute = (1u << T_KICK) | (1u << T_LOW);
        if (H.cue_drop)
            H.cue_break = 0, H.cue_drop = 0, amute = 0;
    } else {
        if (H.cue_drop && (H.song_bar % 4u) == 0u) {   /* a drop asked: on the next four bars, as a phrase's first
                                                         * bar at full energy (the four-bar parts kept in step) */
            uint32_t ph;
            if ((H.song_bar % 8u) != 0u)
                H.song_bar = (H.song_bar / 8u + 1u) * 8u;
            ph = H.song_bar / 8u;
            if (H.brk_at >= 0 && (int)ph > H.brk_at && (int)ph < H.brk_at + H.brk_len)
                H.brk_len = (int)ph - H.brk_at;   /* (a planned break cut short here) */
            H.cue_drop = 0;
            H.cue_break = 0;
            H.dropping = 1;
        }
        if (H.turn && (H.cue_break || H.cue_drop || H.dropping))
            turn_off();                /* (a cue: the hand's, not the turn's) */
        if (!H.set_on && !H.moving && H.song_bar >= H.song_len) {
            song_plan(wz_src[T_KICK] & 1, 4u * 8u);   /* FLOW: the song goes round again, past its intro */
        }
        if (H.turn && (H.song_bar % 32u) == 0u)
            turn_end();
        if ((H.song_bar % 8u) == 0u || (H.cue_break == 1 && (H.song_bar % 4u) == 0u))
            arrange();                 /* (each phrase; the hand's BREAK on the next four bars) */
        if ((H.song_bar % 8u) == 0u) {   /* (how long the same parts have played) */
            H.same_n = amute == H.ph_mute && !H.in_break && !H.turn ? H.same_n + 1 : 0;
            H.ph_mute = amute;
        }
        else if (fm_fabsf(energy_off() - H.e_knob) > 0.01f) {   /* ENERGY turned: who plays, again, from this bar */
            H.e_off += energy_off() - H.e_knob;
            H.e_knob = energy_off();
            parts();
        }
        for (t = 0; t < WZ_NTRACK; t++)   /* a track the user edits comes in on the next bar, not the next phrase */
            if (touched_lately(t) && (amute >> t & 1u) && !(H.moving && wz_src[t] == H.dst) &&
                !(H.in_break && (t == T_KICK || t == T_LOW))) {
                amute &= ~(1u << t);
                xh_t[t] = 0.0f;        /* (full, at once: it is being worked on) */
            }
        {                              /* a tone swept slowly: a sine of 32 bars */
            H.sweep_ph += 1.0f / 32.0f;
            if (H.sweep_ph >= 1.0f)
                H.sweep_ph -= 1.0f;
            for (t = 0; t < WZ_NTRACK; t++)
                tone_off[t] = t == H.sweep_t && !touched_lately(t) ? H.sweep_d * tsin01(H.sweep_ph) : 0.0f;
        }
        if (H.set_on && wz.auto_len % WZ_NLEN != H.len_was)
            set_length();
        if (H.set_on && H.len_s && !H.ending && !H.moving && (!H.asked || (float)H.len_s <= H.set_s)) {
            /* the last song: the next would have under 96 bars before the set's end, so this one plays to it (48
             * bars at least: its outro); LENGTH turned short of the time played: this one, the next not taken */
            uint32_t left = (float)H.len_s > H.set_s
                                ? (uint32_t)(((float)H.len_s - H.set_s) * clampf(wz.bpm, 60.0f, 180.0f) / 240.0f)
                                : 0u,
                     rest = H.song_len > H.song_bar ? H.song_len - H.song_bar : 0u;
            if (left < rest + 96u) {
                H.cut = H.asked;
                H.song_len = (H.song_bar + (left > 48u ? left : 48u) + 7u) / 8u * 8u;
                H.ending = 1;
                H.end_bpm = clampf(wz.bpm, 60.0f, 180.0f);
                if (H.brk_at >= 0 && (uint32_t)(H.brk_at + H.brk_len + 4) * 8u > H.song_len)
                    H.brk_at = -1;     /* (no break inside the outro) */
            }
        }
        if (H.set_on) {
            if (!H.asked && !song_ready && !H.moving && !H.ending && (H.song_bar + 56u >= H.song_len || H.cue_next))
                ask_next();
            /* the hands' song near this one's end (or NEXT); a song PRESETS gave (not asked for) from the next phrase */
            if (song_ready && !H.moving && (H.song_bar % 8u) == 0u && !(H.cut && H.asked) &&
                (H.song_bar + 48u >= H.song_len || H.cue_next || !H.asked)) {
                wz_move_to_other(H.asked ? 48 : 32);
                H.cue_next = 0;
                H.ending = 0;          /* (a song given at the end: the set goes on with it) */
            }
        } else if (song_ready && !H.moving && (H.song_bar % 8u) == 0u) {
            wz_move_to_other(H.asked ? 32 : 16);   /* PRESETS' song (or NEXT's), from the next phrase */
            H.cue_next = 0;
        }
        if (H.set_on && H.ending && (wz.tempo_hold || H.song_bar + 64u < H.song_len))
            H.end_bpm = clampf(wz.bpm, 60.0f, 180.0f);   /* (HOLD, or before the last 64 bars: as it is, TEMPO's turns
                                                         * kept; let go, from there) */
        else if (H.set_on && H.ending && !H.moving && H.song_len >= 64u && H.song_bar + 64u >= H.song_len) {
            /* the set's last 64 bars: the tempo eases down, 4 BPM at most (not under 126) */
            float to = H.end_bpm - 4.0f < 126.0f ? (H.end_bpm < 126.0f ? H.end_bpm : 126.0f) : H.end_bpm - 4.0f;
            wz.bpm = H.end_bpm + (to - H.end_bpm) * clampf((float)(H.song_bar + 64u - H.song_len) / 64.0f, 0.0f, 1.0f);
            tto = to;
        }
        if (H.moving)
            move_bar();
        hand_fx();
        hand_mark();
        hand_turn();
        H.song_bar++;
        if (H.set_on) {                /* (the bar about to play counted: the time at its end) */
            H.set_s += 16.0f * sp16 * (1.0f / WZ_SR);
            wz_st.set_sec = (uint32_t)H.set_s;
            wz_st.set_pos = set_place();
        }
    }
    if (mode == MODE_HAND && song_ready && !H.moving && (H.bar % 4u) == 0u) {
        wz_move_to_other(16);
        H.cue_next = 0;
    }
    if (mode == MODE_HAND && H.moving)
        move_bar();
    if (H.moving && (mode == MODE_AUTO || mode == MODE_FLOW) && !H.mv_held && H.bpm_to > 40.0f)
        tto = H.bpm_to;                /* (the move's glide, and its bars after it, held at the new song's) */
    wz_st.tempo_to = tto;
    H.bar++;
    wz_st.amute = amute;
    wz_st.fx_auto = fx_auto;
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
    {                                  /* the host's log, a line a bar: WZ_LOG=1 */
        static int log_on = -1;
        if (log_on < 0)
            log_on = getenv("WZ_LOG") != 0;
        if (log_on) {
            static const char SEC[] = "GBbIOM";
            char m[WZ_NTRACK + 1];
            for (t = 0; t < WZ_NTRACK; t++)
                m[t] = (amute >> t & 1u) ? '.' : (wz_src[t] != wz_src[T_KICK] ? 'n' : "KLCHORTMPSA"[t]);
            m[WZ_NTRACK] = 0;
            static char line[96];      /* (a bar's line printed as the next begins: the effects over all of it) */
            static unsigned line_fx;
            if (line[0])
                printf(line, line_fx | log_fx);
            static const char *const STY[WZ_NSTYLE] = {"HYP", "DEEP", "GRV", "IND", "ACID", "MIN"};
            snprintf(line, sizeof line, "bar %4u song %u.%3u/%3u %c %s mv%d fx %%04x bpm %.1f %s mk %c tn %c\n",
                     H.bar - 1u, (unsigned)H.song_n, H.song_bar, H.song_len, SEC[wz_st.section % 6u], m, H.moving,
                     (double)bpm_now, STY[SG(T_KICK)->style % WZ_NSTYLE], "-FKHTLE"[H.mark % 7],
                     "-DSWO"[H.turn % 5]);
            line_fx = (unsigned)fx_auto;
            log_fx = 0;
        }
    }
#endif
}

/* each sixteenth: the fill's beat */
static void hands_step(void)
{
    uint32_t in_bar = (s16 + 1u) & 15u;   /* the next sixteenth's place in its bar */
    int phrase_end = ((H.song_bar % 16u) == 0u);   /* (song_bar already counts the bar under way) */
    if (in_bar == 12u) {
        int want = H.cue_fill;
        if (wz.mode != MODE_HAND && phrase_end && !H.moving)
            want = want || (rnd() % 100u) < 55u || (H.brk_at >= 0 && (int)(H.song_bar / 8u) == H.brk_at);
        if (wz.mode != MODE_HAND && H.brk_at >= 0 && (H.song_bar % 8u) == 0u &&
            (int)(H.song_bar / 8u) == H.brk_at + H.brk_len)
            want = 1;                  /* (the bar before the drop: always a fill) */
        if (wz.mode != MODE_HAND && H.cue_drop && (H.song_bar % 4u) == 0u)
            want = 1;                  /* (and before a drop asked for) */
        if (H.mark == MK_FILL)
            want = 1;                  /* (the phrase's mark: a fill) */
        if (H.turn == TN_DROP && (H.song_bar % 32u) == 0u)
            want = 1;                  /* (the turn's drop: a fill into it) */
        fill_on = want;
        H.cue_fill = 0;
        mark_out = mark_mask();        /* (or a part out) */
        if (H.mark == MK_THROW || (H.turn == TN_WASH && (H.song_bar % 32u) == 0u)) {   /* (or the chord's last
                                                                                     * beat into the echo) */
            int t = mark_part(T_STAB, SG(T_KICK)->style == ST_MINIMAL ? T_METAL : T_LOOP);
            if (t >= 0)
                send_add[t] = 0.6f;
        }
    } else if (in_bar == 8u && H.mark == MK_LIFT) {   /* (or the swept part opened over the last two beats: the
                                                       * next bar's sweep puts it back) */
        int t = mark_part(SG(T_KICK)->style == ST_ACID ? T_LOOP : H.sweep_t, T_LOOP);
        if (t >= 0)
            tone_off[t] += 0.2f;
    } else if (in_bar == 0u)
        fill_on = 0, mark_out = 0, H.mark = MK_NONE;
    if (H.fx_hold_until) {             /* the hands' effect, from its sixteenth to its last */
        int nx = (int)(s16 + 1u);
        if (nx >= H.fx_hold_until)
            hand_fx_off();
        else if (nx >= H.fx_from && !H.turn)   /* (a turn's bars: the hands' effects drawn, not played) */
            fx_auto |= H.fx_bits;
        wz_st.fx_auto = fx_auto;
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
        log_fx |= fx_auto;
#endif
    }
    if (H.turn_until) {                /* the turn's effects, from their sixteenth to the section's end */
        const uint32_t nx = s16 + 1u;
        if (nx >= H.turn_until) {
            fx_auto &= ~H.turn_bits;
            H.turn_bits = 0;
            H.turn_until = 0;
        } else if (nx >= H.turn_from)
            fx_auto |= H.turn_bits;
        wz_st.fx_auto = fx_auto;
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
        log_fx |= fx_auto;
#endif
    }
    if (H.turn == TN_OPEN && H.turn_t >= 0 && H.turn_until) {   /* (the part opened, over the two bars) */
        const uint32_t k = s16 + 1u - (H.turn_until - 32u);
        tone_off[H.turn_t] = H.turn_base + 0.45f * fm_minf((float)k * (1.0f / 32.0f), 1.0f);
    }
    {                                  /* REPEAT: the hand's held repeat, or the hands' (the longest held) */
        uint32_t held = wz.fx_held | wz.fx_latch | fx_auto,
                 len = held & (1u << FX_R4) ? 4u : held & (1u << FX_R3) ? 3u : held & (1u << FX_R8) ? 2u
                     : held & (1u << FX_R16) ? 1u : 0u, grid = len == 3u ? 4u : len;   /* (3/16: from a beat) */
        if (len && !rep_on) {
            rep_on = 1;
            rep_len = len;
            rep_ph = (s16 + 1u) / grid * grid;   /* (the last whole one; from the first sixteenth, the start) */
            rep_base = rep_ph >= grid ? rep_ph - grid : 0u;
        } else if (!len)
            rep_on = 0;
        else
            rep_len = len;
    }
}

/* a fill's sixteenth for a part: 1 struck (rat, note, vel set), -1 silent, 0 as it was */
static int fill_hit(int t, uint32_t st, int *rat, int *note, int *vel)
{
    uint32_t k = st & 3u;
    int roll = ((wz.fx_held | wz.fx_latch | fx_auto) & (1u << FX_ROLL)) != 0;
    switch (t) {
    case T_KICK: return roll ? 0 : -1;
    case T_CLAP:
        if (!has_notes(TR(T_CLAP)) || (amute >> T_CLAP & 1u))
            return 0;
        *rat = roll && (st & 8u) ? 2 : 1;
        *vel = 50 + (int)k * 20;
        return 1;
    case T_TOM:
        if (roll || !has_notes(TR(T_TOM)))
            return 0;
        {
            static const int8_t DOWN[4] = {7, 5, 3, 0};   /* (down the scale, every one's: the fifth to the root) */
            *note += DOWN[k];
        }
        *vel = 90;
        return 1;
    case T_OPEN: return k == 2u ? 1 : -1;
    case T_LOW: return roll ? 0 : -1;
    default: return 0;
    }
}
