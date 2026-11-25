/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 hacha */
/* Walzwerk: the app's half of the contract with fm1-base (device/unity.c, host/plat_host.c). For now the CPU bench:
 * eleven tracks and the bus (dsp/bench.c), the render's load on the screen. Its shape follows fm1-base's template. */
#pragma once
#include <stdint.h>
#include "plat.h"

#define APP_NAME "WALZWERK"
#define APP_SPLASH_RGB RGB(255, 110, 30)
#define APP_BLOCK 256u                   /* frames per audio block: 5.8 ms at 44.1 kHz */
#define APP_OVERLOAD                     /* app_overload: the render over 90 % of its time (counted here) */
#define APP_TOUCH                        /* velocity and pressure from the keys (lib/touch.h): as the real one will */

/* the store: nothing of the bench's own is saved; the panel calibration (the platform's) */
enum { OBJ_SETTINGS, OBJ_PANEL, OBJ_NOBJ };
#define APP_STORE_MAP {0xFC000u, 0xDC000u}

/* the contract: the platform calls these */
void app_init(void);
void app_render(int32_t *lr, uint32_t n, uint32_t master_q12);
void app_panic(void);
void app_ui_init(void);
void app_frame(void);
void app_input_only(void);
void app_say(const char *a, const char *b);
void app_overload(void);

/* the host simulator's checks: load (the last block's %, x10), peak, max, two, on */
#define APP_HOST_EXPECT
int app_expect(const char *what, int *got);
