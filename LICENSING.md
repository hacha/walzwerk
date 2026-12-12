# Licensing

Walzwerk as a whole is distributed under **GPL-3.0-only** (LICENSE). Its parts keep their own notices:

| Part | From | Licence |
| --- | --- | --- |
| `app/app.c`, `app/app.h`, `app/dsp/` (`wz.c`, `wz.h`, `gen.c`, `hands.inc`, `voices.inc`), `app/words.tsv`, `app/tests/`, `tools/`, `mirror.sh`, `serve.sh`, `site.sh`, `install.sh`, `test.sh` | Walzwerk, by hacha | GPL-3.0-only |
| `app/docs/` (the manuals and their screenshots), `app/site/` (the site's colours `theme.css` and `theme.py`, `pages.py`), `app/fm1.toml`, `fmhub.json`, `firmware.json`, `PROGRESS.md`, `README.md` | Walzwerk, by hacha | GPL-3.0-only |
| `build.sh` | [AMB-1](https://github.com/charlesvestal/fm1-amb)'s by Charles Vestal, its name changed | MPL-2.0 |
| `.github/workflows/release.yml` | [fm1-base](https://github.com/charlesvestal/fm1-base)'s template by Charles Vestal (after X0X's and Melodee's), filled in | MPL-2.0 |
| `base/` (submodule) | [a fork of fm1-base](https://github.com/hacha/fm1-base) (branch `rhinotiger`): fm1-base by Charles Vestal plus one change ("MASTER read before the audio starts"), on felucca-bsp from [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita | MPL-2.0 |

`app/app.c` started from fm1-base's template app (MPL-2.0) by way of RhinoTiger's, and was rewritten; a few of its
idioms remain (`app_say()`, the keys' edges). `app/app.h` follows fm1-base's template and
RhinoTiger's `app.h` (also by hacha) in its shape. fm1-base says of its template: changes to its files are published
under MPL-2.0, your own files may use any licence.

MPL-2.0 is file-level: the MPL files stay MPL-2.0 (changes to them too) and may be combined with GPL code
(MPL-2.0 section 3.3).

## Third-party material

| What | Licence | Where |
| --- | --- | --- |
| Fonts: Barlow Semi Condensed (The Barlow Project Authors), drawn on the screen and built into the firmware. Terminus (Dimitar Toshkov Zhekov) is in the same folder but is not used by this build's default font set | SIL OFL 1.1 | `base/assets/fonts/`, with their licences (`Barlow-OFL.txt`, `Terminus-LICENSE.txt`) |
| JieLi AC79 SDK: `uboot.boot`, `cfg_tool.bin`, `eq_cfg_hw.bin` are read from your SDK checkout at build time and placed in the package; no SDK files are in this tree | Apache-2.0 | <https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK> |

The site's pages ask Google Fonts for Barlow Semi Condensed, IBM Plex Sans and Noto Sans JP when they are opened; no
font file is in this tree or in the firmware package.

## Trademarks

"M-VAVE" and "FM-1" are trademarks of their respective owners, used here only to say what hardware Walzwerk runs on.
"Felucca" and "Hügelton Instruments" are names of Hügelton Instruments. Walzwerk is independent firmware; it is not
affiliated with, endorsed by or supported by any of them.

## Radio

Walzwerk never enables the Bluetooth / Wi-Fi radio of the hardware (`ble = false` in `app/fm1.toml`).
