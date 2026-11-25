#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 hacha
"""The tracks' balance from tests/balance.txt's WAVs: each track's RMS (dB) relative to the kick, song by song,
   and the median. tools/balance.py DIR"""
import sys, wave, glob, os
import numpy as np
names = ["kick", "low", "clap", "hat", "open", "ride", "tom", "metal", "loop", "stab", "atmos", "all"]
d = sys.argv[1]
def rms(f):
    w = wave.open(f)
    a = np.frombuffer(w.readframes(w.getnframes()), dtype=np.int16).astype(np.float32) / 32768.0
    return 20 * np.log10(max(np.sqrt((a ** 2).mean()), 1e-9))
tags = sorted({os.path.basename(f).split("_")[1] for f in glob.glob(d + "/bal_*_kick.wav")})
print("song   " + " ".join(f"{n:>6}" for n in names))
res = {n: [] for n in names}
for t in tags:
    k = rms(f"{d}/bal_{t}_kick.wav")
    row = []
    for n in names:
        r = rms(f"{d}/bal_{t}_{n}.wav")
        rel = r - k if n != "kick" else r
        row.append(rel)
        if r > -75:
            res[n].append(rel)
    print(f"{t:6} " + " ".join(f"{x:6.1f}" for x in row))
print("median " + " ".join(f"{np.median(res[n]) if res[n] else float('nan'):6.1f}" for n in names))
