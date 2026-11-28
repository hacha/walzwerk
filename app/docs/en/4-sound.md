# Walzwerk — Shaping the sound

[Contents](../MANUAL.md) · Previous: [SEQ](3-seq.md) · Next: [FX](5-fx.md) · [日本語](../ja/4-sound.md)

On EDIT, ENV, LFO and MIX, the knobs belong to the selected track. The white keys play the selected track, in its
scale (see [ARP](6-arp.md)). The 8th white key is the root; on the drum tracks the keys tune the hit by the same steps. You
can hear what you do, also while the music is stopped.

## EDIT

![The EDIT 1 page: the track ATMOS, its sound as a swinging line at the top, under it its eight values as bars, the bright four on the left (COLOR, MOTION, DRONE and RES) and the dim four of EDIT 2 on the right (TUNE, SOURCE, DARK and GRIT), COLOR's bar short of the thin mark where it is set; below, the knobs Color 61, Motion 8, Drone 74 and Res 16](../img/screen-edit1.png "EDIT 1")

EDIT has two pages of four knobs each, eight sound values for each track. At the top is the track's sound as it plays,
a line that swings with it. Under it are all eight values: EDIT 1's four on the left, EDIT 2's four on the right, the
page you are on bright and the other dim. The knobs turn the bright four, and their numbers are under the knobs.

Each bar shows its value as it plays now. When a step's lock, the LFO or the hands move it, the bar moves with it and a
thin mark stays where you set it. A value that is a choice (STAB's CHORD and VOICES, LOOP's OCTAVE, CLAP's BURSTS,
ATMOS's TUNE: the drone's second note, FIFTH, OCTAVE, FOURTH, SEVENTH, THIRD or UNISON) shows its places instead: the
one playing is lit, with a line under the one you set when they differ. Each notch of its knob moves it one place, on
LOCK too. The names differ from track to track.

| Track | EDIT 1 | EDIT 2 | ENV: K3, K4 |
| --- | --- | --- | --- |
| KICK | TUNE, DRIVE, CLICK, TONE | HOLD, RUMBLE, DUCK, GRIT | PUNCH, SWEEP |
| LOW | WAVE, CUTOFF, RES, DRIVE | FM, SUB, DETUNE, GLIDE | ENV AMT, ENV TIME |
| CLAP | TONE, SPREAD, BURSTS, DRIVE | SNARE, BODY, COLOR, ROOM | BEND, BEND TIME |
| HAT, OPEN, RIDE | TONE, METAL, RES, PITCH | BELL, DRIVE, SPREAD, GRIT | SWEEP, SWP TIME |
| TOM | TUNE, TONE, NOISE, DRIVE | LOWPASS, SPREAD, RING, GRIT | BEND, BEND TIME |
| METAL | PITCH, RATIO, INDEX, NOISE | FILTER, RES, DRIVE, SPREAD | STRIKE, STRK TIME |
| LOOP | WAVE, CUTOFF, RES, DRIVE | DETUNE, OCTAVE, ACCENT, GLIDE | ENV AMT, ENV TIME |
| STAB | CHORD, CUTOFF, RES, DETUNE | VOICES, SPREAD, DRIVE, WAVE | ENV AMT, ENV TIME |
| ATMOS | COLOR, MOTION, DRONE, RES | TUNE, SOURCE, DARK, GRIT | BLOOM, BLM TIME |

ATMOS's SOURCE is what goes through its two swaying filters: at 0 noise, a wind; at 50 the drone's own two saws, a voice
or a ringing; at 75 each saw spread into three, a pad; at 100 glass, a tone like a bell. Between two of them it blends.
From 50 up the drone is made of the same tone. A step that comes while ATMOS still sounds changes its note without starting the sound
again: it swells on from where it is, so a chord changes under it without a gap.

## ENV

![The ENV page: the track LOW, the shape of its sound over an eighth with its cutoff's line over it, above the knobs 0 MS, 194 MS and 1.7 16THS, +2.6 OCT and CUTOFF, 100 MS and 0.9 16THS, and the knobs Attack 0, Decay 17, Env Amt 51 and Env Time 26](../img/screen-env.png "ENV")

The shape of the sound as the track plays it, over a stretch of the music: from a sixteenth to sixteen bars, as long as
the sound needs, with its sixteenths, beats or bars marked and its length at the top right. ATTACK and DECAY are the
same for every track. The other two knobs set the envelope that moves the track's pitch or its filter: how far it moves
and how long it takes. It is the light line over the shape, and what it moves is named beside the track's name. The
orange mark under the shape is where the sound has died away, and a bright line runs across it each time the track
sounds.

Above each knob is what it means: for ATTACK, DECAY and the last knob how long, in milliseconds or seconds and in
sixteenths, beats or bars at the tempo now (DECAY's is how long the sound lasts); for the third how far the line moves
(in octaves) and what it moves. The knobs' names are in the last column of the table above.

## LFO

![The LFO page: the track HAT, a wave above, and the knobs Rate 8 BARS, Shape TRI, Dest TONE and Depth 10](../img/screen-lfo.png "LFO")

A slow movement for the selected track, in time with the music.

- **K1 RATE.** From a sixteenth step to 16 bars.
- **K2 SHAPE.** SINE, TRI, DOWN, UP, SQUARE or RANDOM.
- **K3 DEST.** Where it goes: TONE, DECAY, PITCH, LEVEL, PAN, ECHO, MOD or DRIVE.
- **K4 DEPTH.** How much.

## MIX

![The MIX page: the eleven channels side by side with their levels and meters, the track HAT selected, and the knobs Level 50, Pan R15, Echo 5 and Reverb 10](../img/screen-mix.png "MIX")

The eleven channels side by side, each with its meter. The knobs are for the selected track, which ALGORITHM picks. The black keys mute and unmute the tracks, as on FX: a channel you muted goes dark, one the hands are keeping out is dim, and the selected one keeps its orange mark on top.

- **K1 LEVEL.** How loud it is.
- **K2 PAN.** Where it stands, L, C or R.
- **K3 ECHO.** How much of it goes into the echo.
- **K4 REVERB.** How much of it goes into the reverb.

---

[Contents](../MANUAL.md) · Previous: [SEQ](3-seq.md) · Next: [FX](5-fx.md) · [日本語](../ja/4-sound.md)
