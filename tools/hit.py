#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 hacha
"""A solo track's first hit: its pitch over time (zero crossings), its level's fall (ms to -6/-20/-40 dB), its
   spectral centroid. tools/hit.py FILE.wav"""
import sys, wave
import numpy as np
w = wave.open(sys.argv[1]); sr = w.getframerate()
a = np.frombuffer(w.readframes(w.getnframes()), dtype=np.int16).reshape(-1, w.getnchannels()).astype(np.float32).mean(1) / 32768
env = np.abs(a)
on = int(np.argmax(env > env.max() * 0.2))
seg = a[on:on + int(sr * 0.6)]
# envelope (5 ms RMS)
hop = int(sr * 0.005)
rms = np.array([np.sqrt((seg[i:i + hop] ** 2).mean()) for i in range(0, len(seg) - hop, hop)])
pk = rms.max()
def t_to(db):
    idx = np.where(rms < pk * 10 ** (db / 20))[0]
    idx = idx[idx > np.argmax(rms)]
    return idx[0] * 5 if len(idx) else None
zc = np.where(np.diff(np.signbit(seg)))[0]
pitch = []
for ms in (5, 15, 30, 60, 100, 200):
    i0 = int(sr * ms / 1000)
    z = zc[(zc > i0) & (zc < i0 + int(sr * 0.03))]
    pitch.append((ms, sr / (2 * np.mean(np.diff(z))) if len(z) > 2 else 0))
sp = np.abs(np.fft.rfft(seg * np.hanning(len(seg)))); fr = np.fft.rfftfreq(len(seg), 1 / sr)
print(f"pitch " + " ".join(f"{ms}ms:{p:.0f}Hz" for ms, p in pitch))
print(f"fall  -6dB {t_to(-6)} ms, -20dB {t_to(-20)} ms, -40dB {t_to(-40)} ms; centroid {(sp * fr).sum() / sp.sum():.0f} Hz")
