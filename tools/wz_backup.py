#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 hacha
"""Walzwerk's backups over USB-MIDI (fm1-base's tools/fm1_backup.py, with Walzwerk's magic and parts), and a USER
slot copied from one backup into another.

    python3 tools/wz_backup.py backup FILE [--port NAME]           the FM-1's settings and USER slots into FILE
    python3 tools/wz_backup.py restore FILE [--yes] [--port NAME]  FILE put back: stopped, SEL on the FM-1 says yes
    python3 tools/wz_backup.py info FILE                           what FILE holds, slot by slot
    python3 tools/wz_backup.py copy FROM N INTO M OUT [--over]     FROM's USER-N as USER-M of INTO, written to OUT
                                                                   (INTO's settings and other slots as they are;
                                                                   USER-M must be empty there, or --over)

The test songs for LOAD and PEAK: ./test.sh stressslot writes app/build/host/stress.wzb (USER-7: many locks,
USER-8: everything at random); copy them into a backup of the FM-1's own, then restore that.
Needs mido with python-rtmidi for backup and restore (as fm1-base's tools/fm1_install.py)."""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "base", "tools"))
import fm1_backup as B  # noqa: E402

NUSER = 8
OBJ_SETTINGS, OBJ_SONG0 = 0, 2                 # app.h: OBJ_SETTINGS, OBJ_PANEL, OBJ_SONG0 (two halves a slot)
STYLES = ["HYPNOTIC", "DEEP", "HARD GROOVE", "INDUSTRIAL", "ACID", "MINIMAL"]
SONG_MAGIC = b"WZW3"                           # wz.h WZ_SONG_MAGIC (form 5); WZW1, WZW2: older forms
NTRACK, NPAR, NLOCK, STEPS, NOLOCK = 11, 31, 4, 64, 0xFF
HEAD = 28                                      # wz_song_t before tr[]: magic .. name[12]
TRACK = NPAR + 1 + 1 + NLOCK + 2 + STEPS * 4 + NLOCK * STEPS   # wz_track_t


def name(obj):
    if obj == OBJ_SETTINGS:
        return "SETTINGS"
    u, half = divmod(obj - OBJ_SONG0, 2)
    return f"USER-{u + 1}{'ab'[half]}" if 0 <= u < NUSER else f"object {obj}"


KIND = B.Kind(magic=b"WZBK", version=1, objs=[OBJ_SETTINGS] + list(range(OBJ_SONG0, OBJ_SONG0 + 2 * NUSER)),
              names=name, identity="FM-1_1614", name="Walzwerk")


def read(path):
    with open(path, "rb") as f:
        image, _ = B.split(f.read())
    return B.parse(image, KIND)


def slot(objs, u):
    """USER-(u+1)'s two halves: (a, b), b"" each when empty"""
    d = dict(objs)
    return d[OBJ_SONG0 + 2 * u], d[OBJ_SONG0 + 2 * u + 1]


def describe(a, b):
    """a slot's song in a line"""
    if not a:
        return "-"
    song = a + b
    magic = song[:4]
    if magic != SONG_MAGIC:
        return f"a song of an older form ({magic.decode('latin-1')}, {len(song)} bytes)"
    if len(song) < HEAD + NTRACK * TRACK:
        return f"a song cut short ({len(song)} bytes)"
    bpm10, = struct.unpack_from("<H", song, 4)
    style = song[8]
    on = locked = lanes = 0
    for t in range(NTRACK):
        tr = song[HEAD + t * TRACK:HEAD + (t + 1) * TRACK]
        ln = max(1, min(STEPS, tr[NPAR]))
        lp = tr[NPAR + 2:NPAR + 2 + NLOCK]
        steps = tr[NPAR + 2 + NLOCK + 2:NPAR + 2 + NLOCK + 2 + STEPS * 4]
        locks = tr[NPAR + 2 + NLOCK + 2 + STEPS * 4:]
        on += sum(1 for i in range(ln) if steps[4 * i] & 0x80)
        for k in range(NLOCK):
            if lp[k] < NPAR:
                lanes += 1
                locked += sum(1 for i in range(STEPS) if locks[k * STEPS + i] != NOLOCK)
    return (f"{STYLES[style] if style < len(STYLES) else '?'}, {bpm10 / 10:.1f} BPM, {on} steps on, "
            f"{lanes} lanes, {locked} steps locked")


def info(path):
    flags, objs = read(path)
    print(f"{path}: a Walzwerk backup" + (" (taken while playing: what was not saved left out)" if flags & 1 else ""))
    d = dict(objs)
    print(f"  SETTINGS  {'saved' if d[OBJ_SETTINGS] else '- (as new)'}")
    for u in range(NUSER):
        print(f"  USER-{u + 1}    {describe(*slot(objs, u))}")
    return 0


def copy(src, n, dst, m, out, over=False):
    if not (1 <= n <= NUSER and 1 <= m <= NUSER):
        raise B.BackupError(f"the slots are USER-1 to USER-{NUSER}")
    if os.path.abspath(out) in (os.path.abspath(src), os.path.abspath(dst)):
        raise B.BackupError("OUT must be a new file (FROM and INTO stay as they are)")
    _, sobjs = read(src)
    flags, dobjs = read(dst)
    a, b = slot(sobjs, n - 1)
    if not a:
        raise B.BackupError(f"{src}: USER-{n} is empty")
    if slot(dobjs, m - 1)[0] and not over:
        raise B.BackupError(f"{dst}: USER-{m} holds a song ({describe(*slot(dobjs, m - 1))}): another slot, or --over")
    new = {OBJ_SONG0 + 2 * (m - 1): a, OBJ_SONG0 + 2 * (m - 1) + 1: b}
    objs = [(o, new.get(o, d)) for o, d in dobjs]
    image = B.build(objs, flags=flags, kind=KIND)
    B.parse(image, KIND)
    with open(out, "wb") as f:
        f.write(image)
    print(f"{out}: {dst} with {src}'s USER-{n} as USER-{m} ({describe(a, b)})")
    return 0


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if not argv:
        print(__doc__)
        return 2
    try:
        if argv and argv[0] == "info" and len(argv) == 2:
            return info(argv[1])
        if argv and argv[0] == "copy":
            rest = [a for a in argv[1:] if a != "--over"]
            if len(rest) != 5:
                print(__doc__, file=sys.stderr)
                return 2
            return copy(rest[0], int(rest[1]), rest[2], int(rest[3]), rest[4], "--over" in argv)
    except (OSError, ValueError, B.BackupError) as e:
        print(f"error: {e}", file=sys.stderr)
        return 2
    return B.main(argv, kind=KIND, description=__doc__)


if __name__ == "__main__":
    sys.exit(main())
