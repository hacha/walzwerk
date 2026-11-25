#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 hacha
"""A render's long-term spectrum in octave bands (dB against the loudest band), per minute-long window and overall,
   and its tilt (dB per octave from 63 Hz to 8 kHz): tools/spectrum.py FILE.wav [MINUTES]"""
import sys, wave
import numpy as np
w = wave.open(sys.argv[1]); sr = w.getframerate(); ch = w.getnchannels()
mins = int(sys.argv[2]) if len(sys.argv) > 2 else 6
bands = [31, 63, 125, 250, 500, 1000, 2000, 4000, 8000, 16000]
N = 8192
total = np.zeros(N // 2 + 1); cnt = 0
fr = np.fft.rfftfreq(N, 1 / sr)
def octs(p):
    return np.array([p[(fr >= b / 2 ** .5) & (fr < b * 2 ** .5)].sum() for b in bands])
rows = []
for m in range(mins):
    w.setpos(int(m * 60 * sr) + int(20 * sr)) if m * 60 * sr + 20 * sr < w.getnframes() else None
    raw = w.readframes(int(20 * sr))
    if len(raw) < N * 4:
        break
    a = np.frombuffer(raw, dtype=np.int16).reshape(-1, ch).astype(np.float32).mean(1) / 32768
    p = np.zeros(N // 2 + 1)
    for i in range(0, len(a) - N, N // 2):
        p += np.abs(np.fft.rfft(a[i:i + N] * np.hanning(N))) ** 2
    total += p; cnt += 1
    rows.append(octs(p))
print("min  " + " ".join(f"{b:>6}" for b in bands) + "   tilt")
def show(lbl, o):
    d = 10 * np.log10(o / o.max() + 1e-12)
    x = np.log2(np.array(bands[1:9])); y = d[1:9]
    tilt = np.polyfit(x, y, 1)[0]
    print(f"{lbl:<4} " + " ".join(f"{v:6.1f}" for v in d) + f"  {tilt:5.1f}")
for i, o in enumerate(rows):
    show(str(i), o)
show("all", octs(total))
