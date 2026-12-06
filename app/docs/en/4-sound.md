# Walzwerk — Shaping the sound

[Contents](../MANUAL.md) · Previous: [SEQ](3-seq.md) · Next: [FX](5-fx.md) · [日本語](../ja/4-sound.md)

On EDIT, ENV, LFO and MIX, the knobs belong to the selected track. On all four the white keys work as on TRIG: they
switch the steps of the window on and off (see [SEQ](3-seq.md)).

## One step's value

On EDIT, ENV, LFO and MIX, SELECT chooses a step of the selected track, so that the knobs can give that one step its own
value (a lock).

SELECT's leftmost place is ALL: no step is chosen, and the knobs change the track's own values, as they always have.
Turn it right to choose a step: from ALL, the first notch goes to the first step of the window shown, and the next
notches go on step by step, up to the track's last step; turned fast, it moves further with each notch. Turn it left
past step 1 to go back to ALL. Opening another page, or choosing another track, puts SELECT back to ALL too.

The 16 steps of the window show to the right of the track's name, whether a step is chosen or not: the steps with a note
glowing, a mark above each step where one of this page's values is locked, a tick under the step that is playing, and
the chosen step bright. It is TRIG's window: it does not move with the music, only when SELECT moves it, here or on
TRIG. To its left is a small row for each window of 16 steps the track has (up to four): the one shown is white-hot, and
a small tick marks the one playing, so you can see where you are in the whole pattern. Where the track's name is long,
NEXT SONG shows as NEXT.

With a step chosen, the line above the knobs shows STEP and its number, such as STEP 5.

The knobs now set that step's value. It starts from the track's value, and the track's own value stays as it is. The
pictures and the values show the step as it will play. A value that is not locked on that step is grey, since it is the
track's value; once you turn it, it is locked on the step and turns orange.

A lock goes into one of the track's LOCK lanes (the same as on the [LOCK](3-seq.md) pages and for REC): the lane that
already locks that value, or else the first lane that locks nothing. A track can lock four values at most; turn a fifth
and the screen says LOCKS FULL (4), and nothing changes. To take locks off, hold REC for a moment with the step chosen:
the locks of this page's values on that step go (with no step chosen, holding REC clears all of the track's locks). Or
tap the white key of a locked step on the LOCK pages. Tapping REC, to record, puts SELECT back to ALL, so the knobs'
turns are recorded.

The white keys switch the window's steps on and off, as on TRIG, and their lights show the steps. With a step chosen, a
key switches its step and leaves the chosen step as it is. While REC is recording this track, a key puts a hit on the
step that is playing (see [SEQ](3-seq.md)).

## EDIT

![The EDIT 1 page: the track STAB, its sound as a swinging line at the top; under it, over each knob, a picture: the chord's four notes lit on two octaves of keys, the filter's curve over CUTOFF and RES with 1.1 KHZ and +3 DB under it and a faint curve where it is set, DETUNE's two oscillators swelling; below, the knobs Chord SUS, Cutoff 40, Res 34 and Detune 30; to the right of the track's name, the strip of the window's 16 steps with the window rows beside it](../img/screen-edit1.png "EDIT 1")

EDIT has two pages of four knobs each, eight sound values for each track. At the top is the track's sound as it plays,
a line that swings with it. Under it, over each knob, is a picture of what the knob does to the sound:

- **A filter** (CUTOFF, CLAP's and the hats' TONE, ATMOS's COLOR, FILTER, LOWPASS, DARK): its curve, low sounds on the left and high ones on the
  right, its frequency under it. Where RES is the next knob, the curve spans both, and under RES is how high its peak
  rises. Where RES is further away, RES has its own picture: the peak alone.
- **WAVE:** one cycle of the wave. SUB adds a wave an octave under it. DETUNE shows the slow swell of two
  oscillators set apart, drawn wider than it is. FM, KICK's and TOM's TONE and METAL's INDEX show the wave bent by
  the one that moves it.
- **DRIVE, and GRIT on KICK and TOM:** how the sound is bent, what goes in across and what comes out up. GRIT on HAT,
  OPEN and RIDE shows a wave made coarse; on ATMOS, its crackles.
- **A pitch** (KICK's and TOM's TUNE, METAL's PITCH): its note and frequency.
- **The partials:** the hats' PITCH, their six tones (and BELL's) from low to high, with how far it is raised or
  lowered, as a multiple, under it; METAL's RATIO, its tone and the ones around it, the ratio under it.
- **STAB's CHORD:** its notes over the root on two octaves of keys, as many as VOICES lets sound. VOICES shows how many.
- **SPREAD:** how far each hit may stand from the track's place, between L and R. CLAP's SPREAD and BURSTS show its
  bursts one after another, over its first eighth of a second.
- **The other choices** (LOOP's OCTAVE, ATMOS's TUNE): their places, the one playing lit.
- **A sound's start and tail:** KICK's CLICK (its first 30 ms), HOLD (its first 0.6 s) and RUMBLE (the low smear
  after it); CLAP's SNARE (the tone under its noise), BODY (that tone's pitch, under it) and ROOM (its first 0.6 s);
  TOM's RING; the hats' BELL over their tone.
- **Noise:** TOM's and METAL's NOISE, and the hats' METAL: how much noise is in the tone. CLAP's COLOR: its noise
  from low to high, how bright.
- **GLIDE:** the pitch sliding up and down again, how long it takes under it.
- **DUCK:** how the other tracks dip under two kicks. **LOOP's ACCENT:** its accented notes against the others.
- **ATMOS:** MOTION how its sound sways over ten seconds (how long one sway takes, under it); DRONE the low tone under
  the air; SOURCE its wave, from noise to saws, pad and glass (which, under it).

The pictures move with the sound. When a step's lock, the LFO or the hands move a value, its picture follows, and a
faint one stays where you set it. A value that is a choice (STAB's CHORD and VOICES, LOOP's OCTAVE, CLAP's BURSTS,
ATMOS's TUNE: the drone's second note, FIFTH, OCTAVE, FOURTH, SEVENTH, THIRD or UNISON) moves one place with each notch
of its knob, on LOCK too. The names differ from track to track.

| Track | EDIT 1 | EDIT 2 | ENV 2, ENV 3: TARGET |
| --- | --- | --- | --- |
| KICK | TUNE, DRIVE, CLICK, TONE | HOLD, RUMBLE, DUCK, GRIT | PITCH, TONE, DRIVE |
| LOW | WAVE, CUTOFF, RES, DRIVE | FM, SUB, DETUNE, GLIDE | CUTOFF, PITCH, DRIVE |
| CLAP | TONE, SPREAD, BURSTS, DRIVE | SNARE, BODY, COLOR, ROOM | PITCH, TONE, DRIVE |
| HAT, OPEN, RIDE | TONE, METAL, RES, PITCH | BELL, DRIVE, SPREAD, GRIT | TONE, PITCH, DRIVE |
| TOM | TUNE, TONE, NOISE, DRIVE | LOWPASS, SPREAD, RING, GRIT | PITCH, LOWPASS, DRIVE |
| METAL | PITCH, RATIO, INDEX, NOISE | FILTER, RES, DRIVE, SPREAD | INDEX, PITCH, FILTER, DRIVE |
| LOOP | WAVE, CUTOFF, RES, DRIVE | DETUNE, OCTAVE, ACCENT, GLIDE | CUTOFF, PITCH, DRIVE |
| STAB | CHORD, CUTOFF, RES, DETUNE | VOICES, SPREAD, DRIVE, WAVE | CUTOFF, PITCH, DRIVE |
| ATMOS | COLOR, MOTION, DRONE, RES | TUNE, SOURCE, DARK, GRIT | COLOR, PITCH, DRONE |

ATMOS's SOURCE is what goes through its two swaying filters: at 0 noise, a wind; at 50 the drone's own two saws, a voice
or a ringing; at 75 each saw spread into three, a pad; at 100 glass, a tone like a bell. Between two of them it blends.
From 50 up the drone is made of the same tone. A step that comes while ATMOS still sounds changes its note without starting the sound
again: it swells on from where it is, so a chord changes under it without a gap.

## ENV

![The ENV 2 page: the track LOW, the shape of its sound over an eighth, its cutoff's line rising and falling over it and a dashed line for its pitch; at the top right the keys LEVEL, CUTOFF and PITCH; above the knobs 19 MS and 0.2 16THS, 119 MS and 1.0 16THS, +2.6 OCT, and the three targets with the first lit; the knobs Attack 25, Decay 26, Amount 51 and Target CUTOFF; to the right of the track's name, the strip of the window's 16 steps with the window rows beside it](../img/screen-env.png "ENV 2")

ENV has three pages; press ENV again, or OCT- or OCT+, to go from one to the next. On all three, K1 is ATTACK and K2 is
DECAY. Each page shows the shape of the sound as the track plays it, over a stretch of the music: from a sixteenth to
sixteen bars, as long as the sound needs, with its sixteenths, beats or bars marked and its length at the top right. As
the sound gets longer or shorter, the stretch widens or narrows smoothly. The orange mark under the shape is where the
sound has died away, and a bright line runs across it each time the track sounds.

The filled shape is the level, ENV 1. Over it are ENV 2, a line, and ENV 3, a dashed one. Each rises over its ATTACK as
high as its AMOUNT, then falls back over its DECAY. The keys at the top right name them: LEVEL, then what ENV 2 and
ENV 3 move. The page you are on is bright.

- **ENV 1.** The level: ATTACK and DECAY, the same for every track. A step's velocity sets how loud it is. TARGET is
  always LEVEL, so it is grey and does not turn.
- **ENV 2 and ENV 3.** Two envelopes that work alike. ATTACK is how long it takes to rise (at 0 it starts at its
  highest), DECAY how long it takes to fall back, AMOUNT how far it moves, and TARGET what it moves (the track's choices
  are in the last column of the table above). A new song has ENV 2 on the track's first choice and ENV 3 on its second,
  ENV 3 at AMOUNT 0. When both move the same thing, they add up.

Above each knob is what it means. ATTACK and DECAY show how long, in milliseconds or seconds and in sixteenths, beats or
bars at the tempo now (DECAY's is how long the whole shape lasts). AMOUNT shows how far and what it moves: octaves for a
pitch or a filter; for DRIVE and DRONE how much is added to them; for KICK's TONE and METAL's INDEX how much harsher the
tone gets. TARGET shows the track's choices, the chosen one lit.

## LFO

![The LFO 1 page: the track HAT, a wave above, and the knobs Rate 8 BARS, Shape TRI, Dest TONE and Depth 10; to the right of the track's name, the strip of the window's 16 steps with the window rows beside it](../img/screen-lfo.png "LFO 1")

A slow movement for the selected track, in time with the music. The LFO button opens LFO 1; press LFO again, or OCT- or
OCT+, for LFO 2.

- **K1 RATE.** From a sixteenth step to 16 bars.
- **K2 SHAPE.** SINE, TRI, DOWN, UP, SQUARE or RANDOM.
- **K3 DEST.** Where it goes: TONE, DECAY, PITCH, LEVEL, PAN, DELAY, MOD, DRIVE, REVERB, RES or WAVE. REVERB swings the
  track's reverb send up from where MIX sets it, as DELAY does. RES moves the filter's resonance, on the tracks that have
  one: LOW, HAT, OPEN, RIDE, METAL, LOOP, STAB and ATMOS. WAVE sweeps the sound's waveform on LOW, LOOP and STAB; on
  METAL the same place reads INDEX and sweeps how bright its FM sound is. Turning DEST passes over a goal the track
  doesn't have; on the gauge such a place is a short dash.
- **K4 DEPTH.** How much.

![The LFO 2 page: the track HAT, LFO 2's square wave above with LFO 1's wave dotted in grey, and the knobs Rate 1/2, Shape SQUARE, Dest LEVEL and Depth 40; to the right of the track's name, the strip of the window's 16 steps with the window rows beside it](../img/screen-lfo2.png "LFO 2")

LFO 2 has the same four knobs, with the same choices, for the same selected track. A new song's LFO 2 is still, at
DEPTH 0. When both LFOs go to the same DEST, their movements add up. Each page shows its own LFO's wave; when the other
LFO is moving (its DEPTH above 0), its wave is shown too, dotted in grey. LFO 2's values can be locked like the others
(LFO2 RATE, LFO2 SHP, LFO2 DEST and LFO2 DPT on [LOCK](3-seq.md)), and they are saved with the song.

## MIX

![The MIX page: the track name HAT at the top with the strip of the window's 16 steps, the eleven channels side by side below it with their levels and meters, and the knobs Level 50, Pan R15, Delay 5 and Reverb 10](../img/screen-mix.png "MIX")

Press SEL for MIX. At the top are the selected track's name and the strip of the window's 16 steps, as on EDIT, ENV and LFO (see One step's value above); below them are the eleven channels side by side, each with its meter. Above its level a channel is darker, so the levels read as heights. The knobs are for the selected track. The white keys switch the window's steps on and off, as on TRIG. With a step chosen, the selected track's channel shows its level as that step will play it; the other channels show their tracks' own levels. A black key picks the track; press the selected track's key again to mute or unmute it. Its light blinks with the beat, and the other tracks' keys are lit unless they are muted. A channel you muted goes dark, one the hands are keeping out is dim, and the selected one keeps its orange mark on top.

- **K1 LEVEL.** How loud it is.
- **K2 PAN.** Where it stands, L, C or R.
- **K3 DELAY.** How much of it goes into the delay.
- **K4 REVERB.** How much of it goes into the reverb.

---

[Contents](../MANUAL.md) · Previous: [SEQ](3-seq.md) · Next: [FX](5-fx.md) · [日本語](../ja/4-sound.md)
