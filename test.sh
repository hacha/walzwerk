#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 hacha
# Build the host simulator and run the scripts in app/tests (by default the quick ones: first, edit, pages, flow, auto,
# basics, wild, fixes, latch, arp, bounds, styles, moves, phrase, list, head, places, spin, stop, lfo2, master, arc, space,
# intro, setlog, cancel, rep3, marks, tempo, lengths, goals, fxpages, takeover, turns, lockpages, glide, save, map, steplock,
# backup; or the ones named), judged by the exit code: 0 passed, 1 an expectation failed, 2 the script itself is wrong.
# The long renders (auto60, autolen, setend, balance, solo, hits) and stressslot (the test songs for LOAD and PEAK,
# tools/wz_backup.py) run only when named; tools/levels.py, balance.py,
# spectrum.py and hit.py read their WAVs.
# Usage: ./test.sh [name ...]      e.g. ./test.sh edit flow
set -e
cd "$(dirname "$0")"
./build.sh --host >/dev/null
set +e
OUT=app/build/host
fails=0
[ $# -eq 0 ] && set -- first edit pages flow auto basics wild fixes latch arp bounds styles moves phrase list head places spin stop lfo2 master arc space intro setlog cancel rep3 marks tempo lengths goals fxpages takeover turns lockpages glide save map steplock backup
for t in "$@"; do
    log=$("$OUT/walzwerk_host" "app/tests/$t.txt" "$OUT" 2>&1)
    rc=$?
    oks=$(printf '%s\n' "$log" | grep -c '^  ok')
    case $rc in
    0) echo "ok    $t ($oks checks)" ;;
    1) echo "FAIL  $t"; printf '%s\n' "$log" | grep FAIL; fails=$((fails + 1)) ;;
    *) echo "ERROR $t (exit $rc)"; printf '%s\n' "$log" | tail -3; fails=$((fails + 1)) ;;
    esac
done
[ $fails -eq 0 ] && echo "all passed" || { echo "$fails failed"; exit 1; }
