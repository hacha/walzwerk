#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 hacha
"""The 96 songs of PRESETS on a map: each measured from its score (the host's presetdump) and from its sound (16 bars
   rendered in MANUAL, everything as written), then drawn as six scatter plots, one a style, its sixteen in orange
   among the other eighty in grey, the axes chosen on the page; a table of every value under them.
     tools/song_map.py [OUT.html]      (./build.sh --host first; default build/map/songs.html)
     tools/song_map.py --json          the measurements only, as JSON on stdout"""
import json, os, re, subprocess, sys, tempfile, wave
from concurrent.futures import ThreadPoolExecutor
import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HOST = os.path.join(ROOT, "app", "build", "host", "walzwerk_host")
APP = os.path.join(ROOT, "app", "app.c")
STYLES = ["HYPNOTIC", "DEEP", "HARD GROOVE", "INDUSTRIAL", "ACID", "MINIMAL"]   # (ST_* order)
ABBR = ["HYP", "DEEP", "GRV", "IND", "ACID", "MIN"]
ORDER = [5, 1, 0, 4, 2, 3]                     # PRESETS' order of the styles (PRESET_STYLE)
W = {"X": 1.0, "x": 0.7, "o": 0.35, "?": 0.5, "r": 1.0}   # (tools/calm_order.py's weights)
DRUMS = ["KICK", "CLAP", "HAT", "OPEN", "RIDE", "TOM", "METAL"]
PITCHED = ["LOW", "LOOP", "STAB"]


def host(script, outdir):
    p = os.path.join(outdir, "s.txt")
    with open(p, "w") as f:
        f.write(script)
    return subprocess.run([HOST, p, outdir], capture_output=True, text=True, check=True).stdout


def dumps():
    with tempfile.TemporaryDirectory() as d:
        out = host("wait 2500\npresetdump\n", d)
    songs, cur, last = {}, None, None
    for ln in out.splitlines():
        m = re.match(r"preset (\d+) (\d+)$", ln)
        if m:
            cur = songs.setdefault((int(m[1]), int(m[2])), {"tracks": {}})
            continue
        if cur is None:
            continue
        m = re.match(r"song \S+\s+style .*? root (\S+)\s+scale (\S+)\s+bpm ([\d.]+)\s+swing (\d+)", ln)
        if m:
            cur.update(root=m[1], scale=m[2], bpm=float(m[3]), swing=int(m[4]))
            continue
        m = re.match(r"(\w+)\s+len\s+(\d+)\s+late\s+-?\d+ \|(.*)\|", ln)
        if m:
            last = m[1]
            cur["tracks"][last] = {"len": int(m[2]), "pat": m[3].replace(" ", ""), "drive": 0, "level": 0,
                                   "delay": 0, "reverb": 0}
            continue
        s = ln.split()
        if s[:1] == ["sound"] and last:
            t = cur["tracks"][last]
            for k, name in (("drive", "DRIVE"), ("level", "LEVEL"), ("delay", "DELAY"), ("reverb", "REVERB")):
                m = re.search(r"\b" + name + r" (\d+)", ln)
                if m:
                    t[k] = int(m[1])
    return songs


def places():
    """PRESET_K: each style's k at each place (the place: its number in PRESETS, 1..16)"""
    src = open(APP).read()
    m = re.search(r"PRESET_K\[WZ_NSTYLE\]\[NGEN\] = \{\n(.*?)\n\};", src, re.S)
    rows = re.findall(r"\{([\d,\s]+)\}", m[1])
    return [[int(x) for x in r.split(",")] for r in rows]


def hits(t):
    return sum(W.get(c, 0.0) for c in t["pat"]) / max(t["len"], 1) * 16


def from_score(s):
    tr = s["tracks"]
    on = [n for n, t in tr.items() if any(c != "." for c in t["pat"])]
    busy = sum(hits(t) for n, t in tr.items() if n != "ATMOS") + 0.3 * sum(t["drive"] for t in tr.values()) / len(tr)
    lv = sum(tr[n]["level"] for n in on) or 1
    return {
        "busy": round(busy, 2),
        "drums": round(sum(hits(tr[n]) for n in DRUMS if n in tr), 2),
        "pitched": round(sum(hits(tr[n]) for n in PITCHED if n in tr), 2),
        "tracks": len(on),
        "drive": round(sum(tr[n]["drive"] for n in on) / max(len(on), 1), 1),
        "space": round(sum(tr[n]["level"] * (tr[n]["delay"] + tr[n]["reverb"]) / 2 for n in on) / lv, 1),
        "swing": s["swing"],
        "on": on,
    }


def render(name, bpm):
    """16 bars of the song in MANUAL (from its second bar): its sound measured"""
    bar = 4 * 60000.0 / bpm
    with tempfile.TemporaryDirectory() as d:
        host(f"wait 2500\npreset {name}\nwait 500\nturn K4 -1\ntap PLAY\nwait {int(bar)}\nwav s.wav\n"
             f"wait {int(16 * bar)}\nwavstop\n", d)
        w = wave.open(os.path.join(d, "s.wav"))
        sr, ch = w.getframerate(), w.getnchannels()
        a = np.frombuffer(w.readframes(w.getnframes()), dtype=np.int16).reshape(-1, ch).astype(np.float64) / 32768
    l, r = a[:, 0], a[:, -1]
    mid, side = (l + r) / 2, (l - r) / 2
    n = 8192
    win = np.hanning(n)
    p = np.zeros(n // 2 + 1)
    for i in range(0, len(mid) - n, n // 2):
        p += np.abs(np.fft.rfft(mid[i:i + n] * win)) ** 2
    f = np.fft.rfftfreq(n, 1 / sr)
    band = (f >= 30) & (f <= 16000)
    return {
        "loud": round(10 * np.log10(np.mean(mid ** 2) + 1e-12), 1),
        "bright": round(10 * np.log10(p[f >= 2000].sum() / p[band].sum()), 1),
        "low": round(100 * float(p[(f >= 20) & (f < 120)].sum() / p[f >= 20].sum()), 1),
        "width": round(10 * np.log10((np.mean(side ** 2) + 1e-12) / (np.mean(mid ** 2) + 1e-12)), 1),
    }


def measure():
    songs, ks = dumps(), places()
    if len(songs) != 96:
        sys.exit(f"song_map: {len(songs)} songs from the host, not 96")
    rows = []
    for o, st in enumerate(ORDER):
        for place, k in enumerate(ks[st]):
            s = songs[(st, k)]
            rows.append(dict(name=f"{ABBR[st]}-{place + 1:02d}", style=STYLES[st], order=o * 16 + place, place=place + 1,
                             key=s["root"], scale=s["scale"], bpm=s["bpm"], **from_score(s)))
    with ThreadPoolExecutor(max_workers=6) as ex:
        for r, a in zip(rows, ex.map(lambda r: render(r["name"], r["bpm"]), rows)):
            r.update(a)
    return rows


def main():
    if not os.path.exists(HOST):
        sys.exit("song_map: no host build (./build.sh --host)")
    rows = measure()
    if "--json" in sys.argv:
        print(json.dumps(rows, indent=1))
        return
    out = next((a for a in sys.argv[1:] if not a.startswith("--")), os.path.join(ROOT, "build", "map", "songs.html"))
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    page = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "song_map.html")).read()
    with open(out, "w") as f:
        f.write(page.replace("/*DATA*/[]", json.dumps(rows, separators=(",", ":"))))
    print(f"song_map: {out}")


main()
