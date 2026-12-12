# Walzwerk

![Walzwerk](app/docs/img/screen-start.png)

A techno groovebox for the M-VAVE FM-1 that plays along with you.

You write the parts and shape their sound, down to a single step; Walzwerk keeps the music moving: it brings parts in
and takes them out, marks the phrases, throws effects and, if you let it, blends one song into the next for a whole
set. How much it does is up to you, and you can step in at any moment. Eleven tracks (a kick, a bass, percussion, a
hypnotic line, chords and a held atmosphere) and six styles, from sparse minimal and deep hypnotic to acid, hard groove
and industrial. The manual: [app/docs/MANUAL.md](app/docs/MANUAL.md) (日本語:
[app/docs/MANUAL.ja.md](app/docs/MANUAL.ja.md)); as a web page: `./site.sh --preview`.

**Version 1.0.** It reads nothing another firmware saved (projects, presets, samples), and that may not be there
when you go back to it: back it up first.

## Get it

- Download: the package (`walzwerk-X.Y.fwsc`) is on [GitHub Releases](https://github.com/hacha/walzwerk/releases).
  It is built there from this source, and signed so that you can check it.
- The web page, with the manual and an emulator to try it in the browser: https://hacha.github.io/walzwerk/
- Install: connect the FM-1 by USB and open the install page, https://hacha.github.io/walzwerk/install/, in Chrome or
  Edge. It writes the package for you. From a clone, `./install.sh` does the same.
- Back up your songs and settings before you install (`tools/wz_backup.py`, below).

## Build

```sh
./build.sh --host                     # host simulator (a C compiler is enough)
./test.sh                             # the quick host tests (the list is in test.sh)
./test.sh auto60 balance              # the long renders
./build.sh --web && ./serve.sh        # the emulator in the browser: http://localhost:8000/ (needs Emscripten)
./build.sh                            # device firmware: app/build/walzwerk.fwsc
./install.sh                          # write it to an FM-1 connected by USB
python3 tools/wz_backup.py backup F   # the FM-1's USER slots and settings into a file (also restore, info, copy)
./mirror.sh [port]                    # the FM-1's screen live in Chrome or Edge over USB (port 8123 if none)
```

The tests write WAVs into `app/build/host`. `tools/` has scripts that analyse them: `levels.py`, `balance.py`,
`spectrum.py` and `hit.py`; `setlog.py` sums up an AUTO PLAY set's bar log (`WZ_LOG=1`); `fuzz.py` writes random
scripts for the host (best on a build with UBSan, see its top).
The host's own commands (`dump`, `gen`, `wild`, `lockall`, `cpu`, `splash`) and checks are listed in `app/app.h`.

## Licence

GPL-3.0-only (see LICENSE; LICENSING.md says what is under which licence). Built on
[fm1-base](https://github.com/charlesvestal/fm1-base) by Charles Vestal (MPL-2.0; the app started from its template
app) and felucca-bsp, from [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita, Hügelton Instruments. See
`base/LICENSING.md` and `base/CREDITS.md`. "M-VAVE" and "FM-1" are trademarks of their owners; Walzwerk is independent
firmware, not affiliated with or endorsed by them.
