/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha */
/* Walzwerk: the app's half of the contract with fm1-base (device/unity.c, host/plat_host.c). Its shape follows
 * fm1-base's template and RhinoTiger's app.h. */
#pragma once
#include <stdint.h>
#include "plat.h"

#define APP_NAME "WALZWERK"
#define APP_SPLASH_RGB RGB(255, 110, 30)
#define APP_BLOCK 256u                   /* frames per audio block: 5.8 ms at 44.1 kHz */
#define APP_OVERLOAD                     /* app_overload: the render over 90 % of its time (counted, shown on GLO) */
#define APP_TOUCH                        /* velocity and pressure from the keys (lib/touch.h): a step's velocity */
#define APP_SPLASH                       /* app_splash: the name over a glowing strip between two rolls, at boot */

/* the store: the settings, the panel calibration (the platform's), and eight songs of two halves each */
enum { OBJ_SETTINGS, OBJ_PANEL, OBJ_SONG0, OBJ_NOBJ = OBJ_SONG0 + 16 };
#define APP_STORE_MAP {0xFC000u, 0xDC000u, 0x97000u, 0x99000u, 0x9B000u, 0x9D000u, 0x9F000u, 0xA1000u, 0xA3000u, \
                       0xA5000u, 0xA7000u, 0xA9000u, 0xAB000u, 0xAD000u, 0xAF000u, 0xB1000u, 0xB3000u, 0xB5000u}

/* the contract: the platform calls these */
void app_init(void);
void app_render(int32_t *lr, uint32_t n, uint32_t master_q12);
void app_panic(void);
void app_ui_init(void);
void app_frame(void);
void app_input_only(void);
void app_say(const char *a, const char *b);
void app_overload(void);
void app_splash(void);

/* the host simulator's checks: page, track, playing, mode, bar, song, moving, amute, out, step, steps, par, lock, rec,
 * fx, mute, set, load, peak, nonfinite (samples not finite out of the engine), lockv, lanelocks, notesum */
#define APP_HOST_EXPECT
int app_expect(const char *what, int *got);
/* the host's own commands: "dump" (the song playing, as text: its tracks' steps and sounds), "splash" (the boot's screen), "gen STYLE SEED" (a song
 * made into the slot playing, stopped), "wild SEED" (both songs' every value, step and lock at random: a stress test) */
#define APP_HOST_CMD
int app_host_cmd(const char *cmd, const char *a, const char *b, const char *c, const char *d);
