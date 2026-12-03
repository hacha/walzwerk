#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 hacha
"""PRESETS' map's two axes: the two directions the 96 presets spread most along (principal components of their seven
   measures, each over its spread), from each preset's place as the map keeps it (the host's presetplaces). Across,
   hotter (busier, more driven, faster); up, wetter (more of the sends, more of the pitched tracks). Each scaled so the
   96 spread an SD of 1 along it; printed as app.c's MAP_AXIS.
     tools/map_axes.py            the table, and the zooms the presets call for (MAP_ZMIN, MAP_ZMAX)
     tools/map_axes.py --check    exit 1 if app.c's table is not this one (./build.sh --host first)"""
import os, re, subprocess, sys, tempfile
import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HOST = os.path.join(ROOT, "app", "build", "host", "walzwerk_host")
APP = os.path.join(ROOT, "app", "app.c")
KEYS = ["busy10", "share", "drive", "space", "low10", "bpm10", "swing"]
UNIT = [10, 1, 1, 1, 10, 10, 1]        # (busy, LOW's hits and the tempo kept x10)
HW, HH = 22, 21                        # (the map's half width and height, app.c's MAP_HW MAP_HH)
FIT = 0.7                              # (app.c's MAP_FIT: the chosen dot this much of the way to the edge)


def places():
    with tempfile.TemporaryDirectory() as d:
        p = os.path.join(d, "s.txt")
        with open(p, "w") as f:
            f.write("wait 2500\npresetplaces\n")
        out = subprocess.run([HOST, p, d], capture_output=True, text=True, check=True).stdout
    names, rows = [], []
    for ln in out.splitlines():
        if not ln.startswith("place "):
            continue
        s = ln.split("|")[1].split()
        v = dict(zip(s[0::2], map(int, s[1::2])))
        names.append(ln.split()[1])
        rows.append([v[k] / u for k, u in zip(KEYS, UNIT)])
    if len(rows) != 96:
        sys.exit(f"map_axes: {len(rows)} presets from the host, not 96")
    return names, np.array(rows)


def axes(X):
    sd = X.std(0)
    Z = (X - X.mean(0)) / sd
    w, v = np.linalg.eigh(np.cov(Z.T, bias=True))
    o = np.argsort(w)[::-1]
    w, v = w[o], v[:, o]
    a = np.zeros((2, len(KEYS)))
    for j, (k, sign) in enumerate(((0, 1), (3, 1))):   # (across: busy to the right; up: the sends upward)
        vj = v[:, j] * (1 if v[k, j] * sign > 0 else -1)
        a[j] = vj / sd / np.sqrt(w[j])
    return a, w / w.sum()


def zooms(A):
    """from every preset as the middle: the zoom (px per the presets' spread) that puts its n-th nearest MAP_FIT of the
       way to the edge, and the one that has every preset on the map"""
    c = np.maximum(np.abs(A[:, None, 0] - A[None, :, 0]) / HW, np.abs(A[:, None, 1] - A[None, :, 1]) / HH)
    far = c.max(1)
    np.fill_diagonal(c, np.inf)
    near = np.sort(c, 1)
    for n in (1, 5, 10, 20, 95):
        z = FIT / near[:, n - 1]
        print(f"the {n}th nearest at {FIT}: zoom median {np.median(z):.1f} (from {z.min():.1f} to {z.max():.1f})")
    print(f"all on the map: zoom at most {(1 / far).min():.2f}")


def table(a):
    rows = ",\n".join("    {" + ", ".join(f"{x:.5f}f" for x in r) + "}" for r in a)
    return f"static const float MAP_AXIS[2][7] = {{\n{rows},\n}};"


def main():
    if not os.path.exists(HOST):
        sys.exit("map_axes: no host build (./build.sh --host)")
    names, X = places()
    a, share = axes(X)
    if "--check" in sys.argv:
        m = re.search(r"MAP_AXIS\[2\]\[7\] = \{(.*?)\n\};", open(APP).read(), re.S)
        got = np.array([float(x) for x in re.findall(r"(-?[\d.]+)f", m[1])]).reshape(2, -1) if m else None
        if got is None or got.shape != a.shape or np.abs(got - a).max() > 1e-4:
            print("map_axes: app.c's MAP_AXIS is not the presets' (tools/map_axes.py prints it)")
            print(table(a))
            sys.exit(1)
        print("map_axes: ok")
        return
    print(table(a))
    print(f"/* across {share[0]:.0%} of the spread, up {share[1]:.0%} */")
    A = (X - X.mean(0)) @ a.T
    zooms(A)
    for st in ("HYP", "DEEP", "GRV", "IND", "ACID", "MIN"):
        i = [n.startswith(st + "-") for n in names]
        print(f"{st:5s} across {A[i, 0].mean():+.2f}  up {A[i, 1].mean():+.2f}")


main()
