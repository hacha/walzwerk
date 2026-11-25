/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha */
/* Walzwerk's CPU bench: eleven techno tracks and the bus, about as heavy as the engine is meant to be, to read the
 * render's load on the FM-1 before the real engine is written.
 *
 * Each track is one voice (a new hit restarts it, no tail kept), STAB four notes at most. Every track goes through a
 * filter of its own (the DJ's high-pass, always on) and sends to the echo and the reverb; the kick also feeds a dark
 * rumble. The drums pass a drive, the rest is ducked by the kick.
 *
 * Threads: bn_render() runs in the audio interrupt; the UI sets the switches (single words). With the second core,
 * the render hands TOM, METAL, LOOP, STAB, ATMOS and the extra voices to it and does the rest itself. */
#pragma once
#include <stdint.h>

#define BN_SR 44100.0f
#define BN_NTRACK 11
enum { T_KICK, T_LOW, T_CLAP, T_HAT, T_OPEN, T_RIDE, T_TOM, T_METAL, T_LOOP, T_STAB, T_ATMOS };
const char *bn_track_name(int t);

#define BN_MAXEXTRA 8                  /* extra three-operator FM voices, to find the headroom */

typedef struct {
    volatile uint32_t on;              /* tracks heard, 1 << T_* */
    volatile int bpm;                  /* 100..180 */
    volatile int stress;               /* 0 a groove (hits come and go), 1 every track every sixteenth, 2 and ratchets */
    volatile int stab_notes;           /* 1..4 */
    volatile int fx;                   /* 0 none, 1 echo, 2 + reverb, 3 + rumble, drum drive and duck */
    volatile int extra;                /* 0..BN_MAXEXTRA */
    volatile int two;                  /* hand half to the second core (when it runs) */
    volatile int playing;
    volatile int sine;                 /* the oscillators' sine: 0 fastmath's (degree 13), 1 degree 7, 2 a table */
    volatile int fast;                 /* the voices as written for speed (bench_fast.inc; the table's sine) */
} bn_ctl_t;
extern bn_ctl_t bn;

void bn_init(void);
void bn_render(float *l, float *r, uint32_t n);   /* stereo, about -1..1 */
int bn_two_used(void);                 /* the last block went to two cores */

/* the render's time, counted in plat_ticks24 ticks: each track (its voice and strip), the extra voices, the bus. The
 * UI takes and clears them */
enum { BN_TICK_EXTRA = BN_NTRACK, BN_TICK_BUS, BN_NTICK };
extern volatile uint32_t bn_ticks[BN_NTICK];
