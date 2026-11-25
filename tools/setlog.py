#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 hacha
"""An AUTO PLAY set's bar log (WZ_LOG=1 on the host) summed up: where the arrangement changes (bar mod 8, outside the
   moves), the songs' lengths, the moves' lengths, breaks, the effects the hands played (bits OR-ed over each bar).
   tools/setlog.py LOG"""
import re, sys, collections
rows = []
for line in open(sys.argv[1]):
    m = re.match(r'bar\s+(\d+) song\s+(\d+)\.\s*(\d+)/\s*(\d+) (\S) (\S{11}) mv(\d) fx (\S+) bpm ([\d.]+)(?: (\S+))?', line)
    if m:
        rows.append(m.groups())
chg = collections.Counter()
for a, b in zip(rows, rows[1:]):
    if a[6] == '0' and b[6] == '0' and a[5] != b[5] and a[1] == b[1]:
        chg[int(b[0]) % 8] += 1
print("arrangement changes by bar mod 8 (outside moves):", dict(sorted(chg.items())))
songs = collections.OrderedDict()
for r in rows:
    songs.setdefault(r[1], []).append(r)
print("songs:", len(songs), " bars each:", [len(v) for v in songs.values()])
moves, run = [], 0
for r in rows:
    if r[6] == '1':
        run += 1
    elif run:
        moves.append(run); run = 0
print("moves (bars):", moves)
brk, run = [], 0
for r in rows:
    if r[4] == 'B':
        run += 1
    elif run:
        brk.append(run); run = 0
print("breaks (bars):", brk, " songs with a break:", sum(1 for v in songs.values() if any(x[4] == 'B' for x in v)))
fx = collections.Counter()
NAMES = "1/4 1/8 1/16 1/32 LP HP BAND LOWCUT THROW WASH DUB FREEZE RISER ROLL GATE CRUSH".split()
for r in rows:
    v = int(r[7], 16)
    for i in range(16):
        if v >> i & 1:
            fx[NAMES[i]] += 1
print("effect bars:", dict(fx))
print("bpm path:", [songs[k][0][8] for k in songs])
runs = []                              # the longest stretch of a song's groove with no part coming or going
for v in songs.values():
    best = run = 0; prev = None
    for r in v:
        if r[4] == 'G' and r[6] == '0' and r[5] == prev:
            run += 1
        else:
            run = 1 if r[4] == 'G' else 0
        prev = r[5]; best = max(best, run)
    runs.append(best)
print("longest unchanged groove per song (bars):", runs)
steps, lowcut, run = [], [], None       # each move: its tempo change, and whether a bar of LOW CUT came in it
for r in rows:
    if r[6] == '1':
        if run is None:
            run = [float(r[8]), float(r[8]), 0]
        run[1] = float(r[8]); run[2] |= (int(r[7], 16) >> 7) & 1
    elif run is not None:
        steps.append(round(run[1] - run[0], 1)); lowcut.append(run[2]); run = None
print("tempo change per move:", steps, " moves with LOW CUT: %d/%d" % (sum(lowcut), len(lowcut)))
if any(len(r) > 9 and r[9] for r in rows):
    print("styles:", [songs[k][0][9] for k in songs])
