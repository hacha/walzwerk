#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 hacha
"""A random script for the host simulator: presses, turns, keys held and let go, REC held, SAVE, waits (short and up
   to a move's length). tools/fuzz.py SEED [N] > fuzz.txt, then app/build/host/walzwerk_host fuzz.txt OUTDIR; best on
   a build with UBSan: a wrapper cc that adds -fsanitize=undefined,bounds -fno-sanitize-recover=undefined,bounds
   -fno-sanitize=float-divide-by-zero,shift-base, as CC=... ./build.sh --host (ASan hangs at start on recent macOS).
   Its partner for the sound: app/tests/wild.txt (every value at random, often at its ends)."""
import random, sys
random.seed(int(sys.argv[1]) if len(sys.argv) > 1 else 1)
n = int(sys.argv[2]) if len(sys.argv) > 2 else 5000
B = ["FX", "SEL", "ENV", "LFO", "EDIT", "GLO", "HOME", "ARP", "SEQ", "PLAY", "REC", "OCT-", "OCT+", "SAVE"]
E = ["SELECT", "ALGO", "PRESET", "K1", "K2", "K3", "K4"]
L = ["wait 500", "tap PLAY"]
held = set()
for _ in range(n):
    r = random.random()
    if r < 0.22:
        L.append("tap " + random.choice(B))
    elif r < 0.50:
        L.append(f"turn {random.choice(E)} {random.choice([-40, -5, -1, 1, 3, 40])}")
    elif r < 0.68:
        L.append("tapkey " + (f"w{random.randrange(16)}" if random.random() < 0.6 else f"b{random.randrange(11)}"))
    elif r < 0.76:
        k = f"w{random.randrange(16)}"
        L.append(f"key {k} {'up' if k in held else 'down'}")
        held ^= {k}
    elif r < 0.78:
        L += ["press REC", "wait 900", "release REC"]
    else:
        L.append(f"wait {random.choice([30, 200, 800, 3000, 12000])}")
L += [f"key {k} up" for k in sorted(held)] + ["wait 2000"]
print("\n".join(L))
