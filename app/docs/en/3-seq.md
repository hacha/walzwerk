# Walzwerk — SEQ

[Contents](../MANUAL.md) · Previous: [HOME](2-home.md) · Next: [Shaping the sound](4-sound.md) · [日本語](../ja/3-seq.md)

The SEQ button has three pages: TRIG, STEP and LOCK. They work on the selected track (ALGORITHM or a black key picks it).
They share the window, the sixteen steps the white keys work on, and the chosen step, which STEP and LOCK open on. While
one song is blended into the next, the tracks go over one by one: a track that has gone over before the kick shows NEXT
under its name (NEXT SONG on the sound pages).

## TRIG

![The TRIG page: every track as a thin strip at the top, and below them the LOW track, its 64 steps in four rows with the first (1-16) bright, and the knobs Length 64, Rotate < >, Late 0 and Swing 39](../img/screen-trig.png "TRIG")

Above, every track is small, a thin strip each in the order of HOME, going on with the music; the selected one has an
orange mark. Below is the selected track whole, in four rows of sixteen steps (the 64 a track can have), each step a
bar as tall as it is loud (a roll is notched). Steps the track does not have are faint outlines, so a longer length
fills them in place, and an orange line marks the end. The window, the row the white keys work on, is bright, with a
long orange line beside it; the track's other rows are dim, with a short line.

The white keys switch the steps of the window on and off. SELECT moves the window to the next 16 steps when the track
is longer than 16. A short white line under a step of the window marks the chosen step.

- **K1 LENGTH.** How many steps the track has, 1 to 64.
- **K2 ROTATE.** Turn it either way to shift the pattern by a step.
- **K3 LATE.** Pushes the whole track behind the beat, 0 to 50 (at 50, half a sixteenth).
- **K4 SWING.** The swing of the song.

## STEP

![The STEP page: the track LOW whole and small at the top, below it its first sixteen steps as bars with step 6 framed in orange, 6/64 on the left, and the knobs Velocity 100, Chance 100%, Ratchet 1 and Note 0](../img/screen-step.png "STEP")

At the top is the whole track, small, as on TRIG: four rows of sixteen, the window's row bright, the selected step
framed. Below are the window's sixteen steps, large, each a bar as tall as it is loud (a roll is notched, and a chance is
an orange line across the top, as long as the chance). On the left, the selected step and the track's length (6/64).

Choose a step with SELECT, or a white key. The selected step is framed in orange, and the knobs are for that step.
Press the selected step's white key again to switch the step on or off. The knobs change a step that is off too, but you
hear it only once the step is on.

- **K1 VELOCITY.** How hard it sounds.
- **K2 CHANCE.** How often it sounds, in percent.
- **K3 RATCHET.** How many hits it is split into, 1 to 4.
- **K4 NOTE.** The note, in semitones up or down from the track's root note (see [ARP](6-arp.md)).

## LOCK

![The LOCK page: the track LOW whole and small at the top, below it four empty lanes with step 6 outlined, and the knobs Param NONE, Value -, Clear LANE and Lane 1](../img/screen-lock.png "LOCK")

A lock gives one step its own value for one of the sound's values (see [Shaping the sound](4-sound.md)). A track can lock up to four
values, one in each lane. The white keys or SELECT choose the step; SELECT goes on into the next 16 steps. K4 chooses
the lane.

At the top is the whole track, as on STEP. Below are the four lanes for the window: each shows the value it locks, the
selected step's value on the right, and a bar for each step as high as its lock. The selected lane is bright, with a
long orange line on its left, and the selected step is outlined in orange.

- **K1 PARAM.** Which value the lane locks. The steps keep their values when you change it.
- **K2 VALUE.** The value of this step. A step with no lock takes one when you turn it up. Turn it down past 0 and
  the step has no lock again.
- **K3 CLEAR.** Turn it on, a few notches, to clear the lane. A small nudge does nothing.
- **K4 LANE.** Which lane, 1 to 4.

## REC

Tap REC and, from the next bar, for one turn of the selected track's pattern, the values you turn on EDIT, ENV, LFO and
MIX are written into that track's steps as locks. Each step keeps its own value. Tap REC again to stop. Tapped while
the music is stopped, REC waits for PLAY. If the hands move that track over to the next song, REC stops.

On TRIG, while REC is recording, the white keys put hits on the step that is playing, with the strength you play them. Tracks
that play notes take the note of the key.

Hold REC for a moment (under a second) to clear the selected track's locks. The LOCK page shows them.

---

[Contents](../MANUAL.md) · Previous: [HOME](2-home.md) · Next: [Shaping the sound](4-sound.md) · [日本語](../ja/3-seq.md)
