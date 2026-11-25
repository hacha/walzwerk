#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 hacha
"""A WAV's levels, a line each STEP seconds: RMS, peak, low (<150 Hz) and high (>4 kHz) share, and the clips.
   tools/levels.py FILE.wav [STEP]"""
import sys, wave
import numpy as np

w = wave.open(sys.argv[1])
step = float(sys.argv[2]) if len(sys.argv) > 2 else 60.0
sr, ch, n = w.getframerate(), w.getnchannels(), w.getnframes()
a = np.frombuffer(w.readframes(n), dtype=np.int16).reshape(-1, ch).astype(np.float32) / 32768.0
m = a.mean(axis=1)
hop = int(sr * step)
db = lambda x: 20 * np.log10(max(x, 1e-9))
print(f"{n / sr / 60:.1f} min, {ch} ch")
for i in range(0, len(m), hop):
    seg = m[i:i + hop]
    if len(seg) < sr:
        break
    f = np.abs(np.fft.rfft(seg[: 1 << int(np.log2(len(seg)))]))
    fr = np.fft.rfftfreq(1 << int(np.log2(len(seg))), 1 / sr)
    e = (f ** 2).sum() + 1e-12
    lo, hi = (f[fr < 150] ** 2).sum() / e, (f[fr > 4000] ** 2).sum() / e
    clips = int((np.abs(a[i:i + hop]) > 0.999).sum())
    print(f"{i / sr / 60:6.2f}  rms {db(np.sqrt((seg ** 2).mean())):6.1f}  peak {db(np.abs(seg).max()):6.1f}"
          f"  low {lo * 100:4.0f}%  high {hi * 100:5.1f}%  clips {clips}")
