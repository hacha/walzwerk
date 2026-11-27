#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 hacha
"""PRESETS' order in each style, the quietest first (app.c's PRESET_K). Each style's sixteen songs as the host makes
   them (its presetdump: ./build.sh --host first), each scored: its hits a sixteen steps, every track but ATMOS (X 1,
   x .7, a ghost o .35, a chance ? .5, a roll r 1), plus 0.3 x its tracks' DRIVE (the mean over the eleven, a track
   without one 0); the lowest first, ties by k.
     tools/calm_order.py           each style's order and scores, and the table
     tools/calm_order.py --check   exit 1 when app.c's table is not this one
     tools/calm_order.py --write   write it into app.c"""
import os, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HOST = os.path.join(ROOT, "app", "build", "host", "walzwerk_host")
APP = os.path.join(ROOT, "app", "app.c")
STYLES = ["HYPNOTIC", "DEEP", "HARD GROOVE", "INDUSTRIAL", "ACID", "MINIMAL"]   # (ST_* order)
W = {"X": 1.0, "x": 0.7, "o": 0.35, "?": 0.5, "r": 1.0}


def dumps():
    with tempfile.TemporaryDirectory() as d:
        script = os.path.join(d, "dump.txt")
        with open(script, "w") as f:
            f.write("wait 2500\npresetdump\n")
        out = subprocess.run([HOST, script, d], capture_output=True, text=True, check=True).stdout
    songs, cur, last = {}, None, None
    for ln in out.splitlines():
        m = re.match(r"preset (\d+) (\d+)$", ln)
        if m:
            cur = songs.setdefault((int(m[1]), int(m[2])), {})
            continue
        m = re.match(r"(\w+)\s+len\s+(\d+)\s+late\s+-?\d+ \|(.*)\|", ln)
        if m and cur is not None:
            last = m[1]
            cur[last] = {"len": int(m[2]), "pat": m[3].replace(" ", ""), "drive": 0}
            continue
        s = ln.split()
        if s[:1] == ["sound"] and cur is not None and last:
            m = re.search(r"\bDRIVE (\d+)", ln)
            if m:
                cur[last]["drive"] = int(m[1])
    return songs


def score(tracks):
    dens = sum(sum(W.get(c, 0.0) for c in t["pat"]) / max(t["len"], 1) * 16
               for n, t in tracks.items() if n != "ATMOS")
    return dens + 0.3 * sum(t["drive"] for t in tracks.values()) / len(tracks)


def main():
    songs = dumps()
    if len(songs) != 96:
        sys.exit(f"calm_order: {len(songs)} songs from the host, not 96")
    table = []
    for st in range(6):
        ks = sorted(range(16), key=lambda k: (score(songs[(st, k)]), k))
        table.append(ks)
        if len(sys.argv) < 2:
            print(f"{STYLES[st]:<12}", " ".join(f"{k}({score(songs[(st, k)]):.0f})" for k in ks))
    body = "\n".join("    {" + ", ".join(str(k) for k in ks) + "},   /* " + STYLES[st] + " */"
                     for st, ks in enumerate(table))
    src = open(APP).read()
    m = re.search(r"(PRESET_K\[WZ_NSTYLE\]\[NGEN\] = \{\n)(.*?)(\n\};)", src, re.S)
    if not m:
        sys.exit("calm_order: no PRESET_K in app.c")
    if "--check" in sys.argv:
        same = re.sub(r"\s+", "", m[2]) == re.sub(r"\s+", "", body)
        print("calm_order: app.c's table " + ("is" if same else "is NOT") + " the songs' order")
        sys.exit(0 if same else 1)
    if "--write" in sys.argv:
        open(APP, "w").write(src[:m.start(2)] + body + src[m.end(2):])
        print("calm_order: written into app.c")
    else:
        print(body)


main()
