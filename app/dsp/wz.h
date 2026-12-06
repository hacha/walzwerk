/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha */
/* Walzwerk's engine: eleven techno tracks, their sequencer, the bus, and the hands that play them (FLOW, AUTO PLAY).
 *
 * A song is eleven tracks, each its sound (WZ_NPAR values, 0..100), its pattern (up to 64 sixteenths: on, velocity,
 * chance, ratchet, note) and its locks (four lanes, a parameter's value at each step), with a tempo, a root and a
 * scale. Two songs live in memory (wz_song[0] and [1]); each track plays from one of them (wz_src[t]), so a set
 * moves from one song to the next a part at a time, as a DJ does with two records, with one voice a track.
 *
 * Threads: wz_render() runs in the audio interrupt, and with it the sequencer and the hands (at each bar). The UI
 * (main loop) writes the songs' values and the controls in wz (single bytes and words: no locks), and asks for a
 * new song with wz_gen_* when the hands want one (wz_want_song). */
#pragma once
#include <stdint.h>

#define WZ_SR 44100.0f
#define WZ_NTRACK 11
enum { T_KICK, T_LOW, T_CLAP, T_HAT, T_OPEN, T_RIDE, T_TOM, T_METAL, T_LOOP, T_STAB, T_ATMOS };
#define WZ_STEPS 64
#define WZ_NLOCK 4                     /* lock lanes a track */
#define WZ_NOLOCK 0xFFu

/* a track's values: EDIT's eight (two pages), ENV's (ENV 1: ATTACK, DECAY, VEL; ENV 2 and 3: an envelope each,
 * AMOUNT, TIME, TARGET, VEL), LFO 1's four, MIX's four; the ones after REVERB came with ENV 2's target and ENV 3 (form
 * 3), LFO 2's last (form 5): the older ones keep their numbers, locks name them */
enum {
    P_E0, P_E1, P_E2, P_E3, P_E4, P_E5, P_E6, P_E7,
    P_ATK, P_DEC, P_MOD, P_MTIME,
    P_LRATE, P_LSHAPE, P_LDEST, P_LDEPTH,
    P_LEVEL, P_PAN, P_ECHO, P_REVERB,
    P_FREE,                            /* (unused: form 3's ENV 1 VEL, let go in form 4) */
    P_MTGT, P_MATK,                    /* ENV 2's target (a place of the track's, wz_target), its ATTACK */
    P_MOD2, P_MTIME2, P_MTGT2, P_MATK2,   /* ENV 3: the same four */
    P_LRATE2, P_LSHAPE2, P_LDEST2, P_LDEPTH2,   /* LFO 2: as LFO 1's (on the same goal, the two add) */
    WZ_NPAR
};
enum { LD_TONE, LD_DECAY, LD_PITCH, LD_LEVEL, LD_PAN, LD_ECHO, LD_MOD, LD_DRIVE, LD_REVERB, LD_RES, LD_WAVE,
       WZ_NLDEST };                    /* the LFOs' goals (RES and WAVE: not on every track, wz_lfo_has) */
enum { LS_SINE, LS_TRI, LS_DOWN, LS_UP, LS_SQUARE, LS_RANDOM, WZ_NLSHAPE };

typedef struct {
    uint8_t v;                         /* bit 7 on; 0..127 the velocity (kept while off) */
    uint8_t chance;                    /* 0..100 % */
    uint8_t ratchet;                   /* 1..4 hits in the sixteenth */
    int8_t note;                       /* semitones from the song's root (a drum: its pitch moved) */
} wz_step_t;
#define WZ_ON 0x80u

typedef struct {
    uint8_t par[WZ_NPAR];
    uint8_t len;                       /* 1..64 */
    uint8_t late;                      /* 0..50: the track pushed later, % of a sixteenth */
    uint8_t lock_par[WZ_NLOCK];        /* the parameter each lane locks (WZ_NOLOCK: none) */
    uint8_t rsv[2];
    wz_step_t step[WZ_STEPS];
    uint8_t lock[WZ_NLOCK][WZ_STEPS];  /* 0..100, WZ_NOLOCK: the step not locked */
} wz_track_t;

enum { ST_HYPNOTIC, ST_DEEP, ST_GROOVE, ST_INDUSTRIAL, ST_ACID, ST_MINIMAL, WZ_NSTYLE };
enum { SC_MINOR, SC_PHRYGIAN, SC_DORIAN, SC_HARMONIC, SC_PENTA, WZ_NSCALE };
#define WZ_SONG_MAGIC 0x33575A57u      /* "WZW3": form 5, each track's values 31 (an older build finds no song) */
#define WZ_SONG_MAGIC_V3 0x32575A57u   /* "WZW2": forms 3..4, 27 values a track */
#define WZ_SONG_MAGIC_V2 0x31575A57u   /* "WZW1": forms 0..2, 20 values a track */
#define WZ_SONG_VER 6                  /* 6: the LFOs' goals eleven (were eight); 5: LFO 2 (P_LRATE2..); 4: the ENVs' VELs gone, ENV 2's and 3's ATTACK in
                                        * their places; 3: ENV 2's target, ENV 3, the velocities (P_FREE..); 2: ATMOS's
                                        * SOURCE on past the saws, to the pad and glass (1: 0..100 noise .. saws; 0:
                                        * AIR) */
#define WZ_NPAR_V3 27                  /* (a track's values in forms 3..4) */
#define WZ_NPAR_V2 20                  /* (a track's values in forms 0..2) */
typedef struct {
    uint32_t magic;
    uint16_t bpm10;                    /* the tempo x10 */
    uint16_t seed;
    uint8_t style, root, scale, swing; /* root 0..11 (C..B); swing 0..100 */
    uint8_t number;                    /* the song's number in the set (0: not AUTO PLAY's) */
    uint8_t ver;                       /* the form it was saved in (WZ_SONG_VER) */
    uint8_t rsv[2];
    char name[12];
    wz_track_t tr[WZ_NTRACK];
} wz_song_t;

extern wz_song_t wz_song[2];
extern volatile uint8_t wz_src[WZ_NTRACK];   /* the song each track plays from */

/* the hands: how much the machine plays (HOME's K4) */
enum { MODE_HAND, MODE_FLOW, MODE_AUTO, WZ_NMODE };
enum { LEN_30, LEN_45, LEN_60, LEN_90, LEN_120, LEN_ENDLESS, WZ_NLEN };   /* AUTO PLAY's LENGTH (wz.auto_len) */

/* the performance's sixteen (FX's white keys), held: bit i */
enum {
    FX_R4, FX_R8, FX_R16, FX_R3,       /* REPEAT: the sequencer loops the last 1/4, 1/8, 1/16 beat; 3/16, the last beat's
                                        * first three sixteenths, round against the four */
    FX_LP, FX_HP, FX_FLANGER, FX_LOWCUT,   /* FILTER */
    FX_THROW, FX_WASH, FX_DUB, FX_FREEZE,   /* SPACE */
    FX_RISER, FX_ROLL, FX_GATE, FX_CRUSH,   /* TENSION */
    WZ_NFX
};

typedef struct {
    volatile int playing;
    volatile uint8_t stop_beat;        /* STOP asked: the music stops at the next beat (the engine clears it) */
    volatile uint8_t stop_phrase;      /* STOP held: the music stops where the phrase ends (wz_phrase; the engine
                                        * clears it) */
    volatile int mode;                 /* MODE_* */
    volatile float bpm;                /* the tempo the hands or GLO ask for (glided to) */
    volatile uint8_t macro[4];         /* HOME: energy (50 as the hands play; under it the later parts go, over it
                                        * they come sooner), space, drive, (unused) */
    volatile uint8_t mst[4];           /* MASTER: filter (50 open), tone (50 flat), glue (0 none), width (50 as it
                                        * is) */
    volatile uint8_t fxk[8];           /* the FX pages' knobs: the delay's time and feedback, the reverb's size and
                                        * rumble; then the delay's tone and width, the reverb's pre-delay (ms) and
                                        * tone */
    volatile uint32_t fx_held;         /* the performance's held keys (bit FX_*), the hand's */
    volatile uint32_t fx_latch;        /* the keys kept on (FX button held, key pressed), bit FX_*; STOP clears them */
    volatile uint32_t mute;            /* the hand's mutes (FX's black keys), 1 << T_* (and the parts the hands had
                                        * out when MANUAL took over: the engine's, at that bar) */
    volatile int8_t audition;          /* a key's test hit on the selected track: the note + 1 (0 none), taken */
    volatile uint8_t audition_track, audition_vel;
    volatile uint8_t cue;              /* HOME's keys: CUE_* asked, taken at the next bar */
    volatile uint8_t auto_len;         /* AUTO PLAY's length: 0 30 min, 1 45, 2 60, 3 90, 4 120, 5 endless (turned in
                                        * a set: from the next bar, the arc from where it is stretched or squeezed
                                        * to the new end) */
    volatile uint8_t arc[16];          /* AUTO PLAY's arc: its height (0..100) at each sixteenth of the set (endless: of
                                        * an hour, again and again): the next songs' styles and tempos follow it */
    volatile uint16_t auto_seed;       /* 0: a new one each start */
    volatile uint32_t stir;            /* the UI's clock at each PLAY: NEW's sets differ from boot to boot */
    volatile uint8_t auto_start;       /* the style it starts in */
    volatile uint8_t auto_fx;          /* how much it plays the effects (0..100) */
    volatile uint8_t tempo_hold;       /* GLO's BPM: 0 AUTO (a move glides to the next song's tempo), 1 HOLD (only
                                        * TEMPO moves it: the songs keep their own, played at this one) */
    volatile uint16_t tempo_nudged;    /* TEMPO turned while the hands carry the tempo (wz_st.tempo_to): its tenths,
                                        * summed (the UI's alone; the engine moves the glide by each change, where it
                                        * goes too) */
    volatile uint8_t lights_unused;
    volatile int two;                  /* hand half the voices to the second core (when it runs) */
    volatile uint8_t scope_t;          /* the track whose sound wz_scope takes (EDIT open; 255: none) */
} wz_ctl_t;
extern wz_ctl_t wz;
enum { CUE_NONE, CUE_FILL, CUE_BREAK, CUE_DROP, CUE_NEXT };

/* what the UI reads */
typedef struct {
    volatile uint32_t s16;             /* sixteenths since PLAY */
    volatile uint32_t e16;             /* the sixteenth the steps play (s16, or the REPEAT's loop of it) */
    volatile uint32_t bar;             /* bars since PLAY */
    volatile uint8_t pos[WZ_NTRACK];   /* each track's step now */
    volatile uint32_t hits[WZ_NTRACK]; /* each track's hits (a change: it sounded) */
    volatile uint8_t meter[WZ_NTRACK]; /* each track's level, 0..255 (held a while) */
    volatile uint32_t amute;           /* the hands' mutes (the arrangement), 1 << T_* */
    volatile uint32_t fx_auto;         /* the effects the hands play now (bit FX_*) */
    volatile float vt[WZ_NTRACK];      /* each voice's time since its hit, s (< 0: silent; ENV's line) */
    volatile uint8_t live[WZ_NTRACK][8];   /* each track's eight sound values as they play now (the locks, the LFO,
                                            * the hands' sweeps), 0..100 (EDIT's marks) */
    volatile uint8_t echo_m, rev_m;    /* what comes back from the echo, and the reverb with the rumble: 0..255 (held a
                                        * while; FX shows them) */
    volatile uint8_t glue_m;           /* how far MASTER's GLUE turns the mix down now: 0..255 for 0..12 dB (held a
                                        * while) */
    volatile uint8_t xf[WZ_NTRACK];    /* 0..255: each track's high-pass, the hands playing it thin (coming back
                                        * into the arrangement, or in a move) */
    volatile uint8_t section;          /* SEC_* */
    volatile uint8_t song_n;           /* AUTO PLAY: the song number in the set (1..) */
    volatile uint32_t set_sec;         /* AUTO PLAY: seconds since it began */
    volatile uint32_t set_len;         /* its length, s (0: endless) */
    volatile float set_pos;            /* where it is on the arc (0..1: endless, within the hour) */
    volatile uint16_t set_seed;        /* its number (SEED's: NEW's too, to play it again) */
    volatile uint8_t moving;           /* a move to the other song under way */
    volatile uint8_t move_dst;         /* its slot */
    volatile float bpm_now;
    volatile float tempo_to;           /* where the hands carry the tempo (a move's glide, the set's last bars); 0: they
                                        * don't */
    volatile uint32_t ticks[WZ_NTRACK + 2];   /* the render's time, each track's, the voices' extra, the bus's
                                               * (plat_ticks24: the UI takes and clears them) */
} wz_stat_t;
extern wz_stat_t wz_st;
#define WZ_SCOPE_N 400                 /* wz.scope_t's sound, a sample in six (54 ms): EDIT's picture */
extern volatile int8_t wz_scope[WZ_SCOPE_N];
extern volatile uint8_t wz_scope_ready; /* 1: a frame in wz_scope (the UI takes it and clears this) */
enum { SEC_GROOVE, SEC_BREAK, SEC_BUILD, SEC_INTRO, SEC_OUTRO, SEC_MOVE };
#define WZ_TICK_BUS (WZ_NTRACK + 1)

void wz_init(void);
void wz_settings_defaults(void);
void wz_render(float *l, float *r, uint32_t n);
int wz_two_used(void);

/* songs: the hands ask for one (main loop answers with wz_gen into the free slot, then wz_song_ready) */
extern volatile uint8_t wz_want_song;  /* 1: the hands wait for a song in the other slot */
extern volatile uint8_t wz_want_style, wz_want_root;
extern volatile uint16_t wz_want_bpm10, wz_want_seed;
void wz_gen(wz_song_t *s, int style, int root, int bpm10, uint32_t seed);   /* gen.c */
void wz_gen_part(wz_track_t *out, int style, int scale, int root, int t, uint32_t seed);   /* gen.c: one track's
                                                                                      * part */
/* TUNE's pitch, Hz, at p (TUNE / 100): the kick's and the toms' (voices.inc plays them, gen.c tunes them to the key;
 * fastmath.h where they are used) */
#define WZ_KICK_HZ(p) (38.0f + 32.0f * (p))
#define WZ_TOM_HZ(p) (60.0f * fm_exp2f(2.3f * (p)))
void wz_song_ready(void);
void wz_song_unready(void);            /* the other slot about to be written again: no move to it yet */              /* the other slot holds the new song */
int wz_free_slot(void);                /* the slot no track plays from (-1: both in use) */
int wz_song_waiting(void);             /* a song in the other slot, its move not begun */
int wz_phrase(int *len, int *at);      /* the phrase's bars and the one playing; 1: a song comes in at its end */
int wz_marks(void);                    /* (the host's: the hands' phrase marks so far) */
int wz_turns(int trades);              /* (the host's: the hands' turns of 32 bars so far; 1: the parts traded) */
float wz_arc_at(const volatile uint8_t *arc, float p);   /* an arc's height at p (0..1 of the set): 0..1 */
void wz_arc_shape(volatile uint8_t *arc, int shape);   /* ARC_*'s sixteen heights into arc */
enum { ARC_ARC, ARC_RISE, ARC_EARLY, ARC_TWO, ARC_WAVE, ARC_FLAT, WZ_NARC };
void wz_move_to_other(int bars);       /* move to the song in the other slot, part by part, over about bars */

/* the user's edits: what AUTO PLAY leaves alone for a while */
void wz_touched(int track);

/* names and ranges */
const char *wz_track_name(int t);
const char *wz_par_name(int t, int p);
int wz_par_default(int t, int p);
int wz_targets(int t);                 /* ENV 2 and 3's targets for track t: how many (P_MTGT's places) */
const char *wz_target_name(int t, int i);
const char *wz_style_name(int s);
const char *wz_scale_name(int s);
const char *wz_fx_name(int i);
int wz_tone_par(int t);                /* the parameter LD_TONE moves (the track's filter or brightness) */
int wz_lfo_has(int t, int d);          /* track t's LFOs can go to goal d (RES: those with one; WAVE: LOW, METAL, LOOP,
                                        * STAB) */
const char *wz_lfo_goal(int t, int d);   /* goal d's name on track t (WAVE: METAL's INDEX) */

/* a track's envelopes as its voice plays them (ENV's pictures): from its values (0..100) */
typedef struct {
    float far, full, tau, atk;         /* how far at its peak (in its unit), at AMOUNT 100; its time constant (s);
                                        * its ATTACK (s: the rise to the peak, then the fall) */
    int tg, dec;                       /* its target's place; the decimals its far is shown with */
    const char *target, *unit;         /* what it moves (wz_target_name); "OCT" or "" */
} wz_menv_t;
typedef struct {
    float atk, hold, tau;              /* s: the attack, KICK's hold, the decay's time constant */
    float burst, spread, room, room_tau;   /* CLAP: its bursts' end and each burst (s), its room's level and time */
    wz_menv_t m[2];                    /* ENV 2, ENV 3 */
} wz_env_t;
void wz_env(int t, const uint8_t *par, wz_env_t *o);
float wz_env_amp(const wz_env_t *o, float s);   /* the level s seconds in, 0..1 */
float wz_env_len(const wz_env_t *o);   /* s until it is 30 dB down */
void wz_defaults(wz_track_t *tr, int t);

/* EDIT's pictures: a track's sound from its eight values (0..100, as they play), as its voice makes it */
enum { WZ_F_NONE, WZ_F_LP, WZ_F_HP, WZ_F_RIDE, WZ_F_CLAP, WZ_F_BPDRY, WZ_F_BP2 };
typedef struct {
    uint8_t form;                      /* WZ_F_: low-pass, high-pass, RIDE's band and high, CLAP's band and COLOR,
                                        * METAL's band over the dry, ATMOS's two bands */
    float hz, q, hz2, mix;             /* its frequency and q; ATMOS's second band; CLAP's COLOR */
} wz_filt_t;
void wz_filter(int t, const uint8_t *e8, int dark, wz_filt_t *f);   /* the track's filter (dark: ATMOS's DARK) */
float wz_filter_db(const wz_filt_t *f, float hz);   /* its gain at hz, in dB */
float wz_wave(int t, const uint8_t *e8, float ph);   /* LOW's, LOOP's and STAB's oscillator at ph (0..1 of a cycle) */
float wz_shape(int grit, float v, float x);   /* DRIVE's curve at x for v (0..1); grit: KICK's and TOM's GRIT's */
int wz_hold(float grit);               /* the hats' GRIT: each sample held this many */
float wz_tune(int t, const uint8_t *e8);   /* KICK's and TOM's TUNE, METAL's PITCH in Hz; the hats' PITCH a ratio */
float wz_partial(int t, const uint8_t *e8, int k);   /* the hats' square k (0..5) in Hz at their PITCH; METAL's RATIO */
int wz_chord(int ch, int i);           /* STAB's chord ch (0..7): its i-th note (0..3), semitones over the root */
void wz_scale_notes(int scale, int8_t out[7]);
int wz_drive_par(int t);               /* the track's DRIVE: its place in par[] (-1: ATMOS, whose GRIT it is not) */
