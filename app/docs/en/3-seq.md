# Walzwerk — SEQ

[Contents](../MANUAL.md) · Previous: [HOME](2-home.md) · Next: [Shaping the sound](4-sound.md) · [日本語](../ja/3-seq.md)

The SEQ button has six pages: TRIG, STEP, and LOCK 1 to LOCK 4. They work on the selected track (ALGORITHM or a black
key picks it). They share the window, the sixteen steps the white keys work on, and the chosen step, which STEP and the
LOCK pages open on. While one song is blended into the next, the tracks go over one by one: a track that has gone over
before the kick shows NEXT under its name (NEXT SONG on the sound pages).

## TRIG

![The TRIG page: every track as a thin strip at the top, and below them the LOW track, its 64 steps in four rows with the first (1-16) bright, and the knobs Length 64, Rotate < >, Late 0 and Swing 39](../img/screen-trig.png "TRIG")

Above, every track is small, a thin strip each in the order of HOME, going on with the music; the selected one has an
orange mark. Below is the selected track whole, in four rows of sixteen steps (the 64 a track can have), each step a
bar as tall as it is loud (a roll is notched). Steps the track does not have are faint outlines, so a longer length
fills them in place, and an orange line marks the end. The window, the row the white keys work on, is bright, with a
long orange line beside it; the track's other rows are dim, with a short line.

The white keys switch the steps of the window on and off. They do the same on EDIT, ENV, LFO and MIX and on ARP's
pages. SELECT moves the window to the next 16 steps when the track is longer than 16. A short white line under a step
of the window marks the chosen step.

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

![The LOCK 1 page in MANUAL mode: the track LOW whole and small at the top with step 15 framed; below it the window's sixteen steps large, with bars of different heights on steps 1, 4, 7, 9, 12 and 15 and a dotted line across at the track's own CUTOFF; STEP 15/64 and LOCKED 6 on the left; the knobs VALUE 56, SHAPE -, DEST CUTOFF and DEPTH 50](../img/screen-lock.png "LOCK")

A lock gives one step its own value for one of the sound's values (see [Shaping the sound](4-sound.md)). Each LOCK
page is one lane, so a track can lock up to four of its values, one on each page. There are always four LOCK pages. As
with REC, choosing a step with SELECT on a sound page and turning its knobs puts locks in the lanes too (see [Shaping
the sound](4-sound.md)).

At the top is the whole track, as on STEP. Below it are the window's 16 steps, large; a step with a note has a slightly
brighter ground. A locked step has a bar as high as its value. The dotted line across is the track's own value, which a
step without a lock plays. The chosen step is framed in orange. On the left are the step number and LOCKED, how many of
the track's steps the lane locks. While a shape is being poured (SHAPE), the bars are orange. A page that locks nothing
yet says NOTHING LOCKED and DEST CHOOSES WHAT.

Tapping the white key of a step without a lock stamps VALUE there. Tapping the key of a locked step takes its lock off.
Either way, that step becomes the chosen one. Until DEST is chosen, a key only chooses the step. The keys light for the
steps that are locked. SELECT moves the chosen step along the track and goes on into the next 16 steps; when it lands on
a locked step, VALUE takes that step's value.

- **K1 VALUE.** The value the white keys stamp. While the chosen step is locked, turning VALUE changes that step's lock
  too. While a shape is being poured, VALUE is the shape's middle. Values that are a choice (such as STAB's CHORD) move
  one place per notch.
- **K2 SHAPE.** Pours a shape over the lane, across every step of the track (not just the window), around VALUE and as
  wide as DEPTH. The thirteen shapes, in the order the knob goes through them:
    - UP: rises across the whole track.
    - DOWN: falls across the whole track.
    - ARCH: rises to the middle of the track and falls to its end.
    - SWELL: rises slowly, then faster toward the end (for build-ups).
    - SAW: rises over each bar, again and again.
    - SAW DN: falls over each bar, again and again.
    - STAIRS: a step up each beat, four steps a bar.
    - WAVE: rises and falls smoothly once a bar.
    - ZIGZAG: low and high, step by step.
    - BEAT: high on each beat, low between.
    - OFFBEAT: high on each offbeat eighth (the third sixteenth of each beat), low elsewhere.
    - RANDOM: values scattered at random.
    - DRIFT: wanders a little at a time, smoother than RANDOM.

  Turning onto RANDOM or DRIFT again from another shape gives new values. While the shape shows, turning VALUE or DEPTH
  reshapes it. Turning SHAPE back to - gives the lane back as it was before the pour. Tapping a key, or leaving the page
  or the track, keeps the pour as it is; SHAPE then shows - again. The shape isn't remembered, only the values it
  poured.
- **K3 DEST.** What the lane locks: any of the track's values, from EDIT, ENV, LFO and MIX. A value already locked by
  another LOCK page is passed over. While you turn it, the new name blinks and the lane goes on as it was; the new DEST
  takes hold a moment after the last notch. Turning back to what the lane already locks within that moment changes
  nothing, and the page's other knobs or a white key take the new DEST at once. Changing it keeps the steps' values, and
  VALUE starts again from the track's own value for the new one. Turn it back to NONE and the lane is emptied, its
  steps' values gone.
- **K4 DEPTH.** How wide SHAPE pours, 0 to 100.

## REC

Tap REC and, from the next bar, for one turn of the selected track's pattern, the values you turn on EDIT, ENV, LFO and
MIX are written into that track's steps as locks. Each step keeps its own value. Only that track is written: choose
another track meanwhile and its knobs change it as usual. A value goes to the LOCK page that already locks it, or else
to the first LOCK page that locks nothing; when all four lock other values, the screen says LOCKS FULL (4) and that
value is not written into the steps (the knob still changes the track's own value). Tapped while the music is stopped,
REC waits for PLAY. On a sound page, arming REC puts SELECT back to ALL, so the knobs' turns are recorded.

REC stops when the turn is done, when you tap REC again, when the music stops, or when the hands move that track over to
the next song.

On TRIG, and on EDIT, ENV, LFO, MIX and ARP's pages, while REC records the selected track, the white keys put hits on
the step that is playing, with the strength you play them. Tracks that play notes take the note of the key, in the
track's scale (see [ARP](6-arp.md)); the 8th white key is the root.

Hold REC for a moment (under a second) to clear the selected track's locks; that also stops REC. The LOCK pages show the
locks. On a sound page with a step chosen, the hold takes off only that step's locks of that page's values (see [Shaping
the sound](4-sound.md)).

---

[Contents](../MANUAL.md) · Previous: [HOME](2-home.md) · Next: [Shaping the sound](4-sound.md) · [日本語](../ja/3-seq.md)
