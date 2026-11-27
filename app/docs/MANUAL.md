# Walzwerk

[日本語](MANUAL.ja.md)

Walzwerk is a techno groovebox and a generative techno player for the M-VAVE FM-1. Eleven tracks play on a grid of
sixteenth steps: a kick, a bass, percussion, a hypnotic line, chords and a held atmosphere. You can write every step
yourself, let "the hands" (see 6. HOME and the modes) arrange the song as it plays, or start AUTO PLAY and let a whole set of songs play out, one
blended into the next. Six styles, from sparse minimal and deep hypnotic to acid, hard and industrial, set what the songs sound like.

![The HOME page while it plays: the song GRV-01, the mode HAND and the tempo 133 in the header, eleven lanes of steps from KICK to ATMOS with the KICK lane selected, a few steps glowing orange, and the four knobs Filter OPEN, Space 50, Drive 30 and Mode HAND](img/screen-home.png "HOME, playing")

---

## Contents

1. Install
2. Starting up
3. The screen
4. Controls
5. Tracks and styles
6. HOME and the modes
7. AUTO PLAY
8. Writing a pattern
9. Shaping the sound
10. FX
11. ARP
12. GLO
13. Songs
14. Licence

---

## 1. Install

This is a development build. Build it from the source and write it to the FM-1: connect the FM-1 by USB and run
`./build.sh`, then `./install.sh`.

Walzwerk keeps only its own settings and songs. It doesn't read what the stock firmware saved, and that may not be there
when you go back to it, so back it up first.

You install it at your own risk. To go back to the stock firmware, use M-VAVE's own firmware file through fm1-base's
installer.

---

## 2. Starting up

Switch the FM-1 on, and press PLAY to start or stop the music.

The first song is the first HYPNOTIC song (see 5. Tracks and styles), or the one you saved as the song to start with (see 12. GLO).

Three ways to begin:

- **Listen.** Press PLAY. In FLOW, the mode it starts in (see 6. HOME and the modes), the hands arrange the song as it plays. Turn PRESETS for
  another song, or press the white key 4 (NEXT) on HOME for a new one like it.
- **A set.** On HOME, turn K4 to AUTO and press PLAY. Songs follow one another until the set ends (see 7. AUTO PLAY).
- **Your own.** Turn PRESETS to an empty U slot (NEW SONG): only the kick plays. Pick a track with a black key, press
  SEQ (see 8. Writing a pattern), and switch steps on with the white keys. Turn K4 on HOME to HAND if you want everything to play as you wrote
  it. Press SAVE to keep the song.

---

## 3. The screen

1. **The header.** The name of the song: a style prefix (HYP-, DEEP-, GRV-, IND-, ACID-, MIN-) and the song's place
   among that style's presets (HYP-09 is the ninth HYPNOTIC song in PRESETS), or, for a song NEXT or AUTO PLAY has
   just made, N and how many such songs have been made since power-on (HYP-N3 is the third), or U1 to U8 for your own.
   While one song is blended into the next, it also shows `>` and the next song's name in small type (see 7. AUTO
   PLAY). At the right, the mode (see 6. HOME and the modes) and the tempo in beats per minute. While REC is
   recording, REC shows in place of the mode (see 8.4). For a moment after you do something, a short message takes the
   header's place.
2. **The page.** What each page shows is described in its own section.
3. **The page bar.** The name of the page, and small squares for the pages of that button, with the shown one lit. On
   SEQ's pages and ARP's notes, the steps the window shows (1-16). While REC is waiting or recording, a square that blinks or stays lit
   (see 8.4). At the right, the selected track.
4. **The knobs.** The name and the value of K1 to K4. A value turns white while you turn it.

The lanes of HOME are the heart of the screen: one lane for each of the eleven tracks, each with its steps from the
first, sixteen at a time. A track longer than sixteen shows the sixteen it is playing. A shorter one ends where its
slots end, with a thin light line, and goes round on its own. Each step has a dark slot, the first of each beat a little
lighter, and the one playing lighter still; a step that sounds is a tile on it, brighter as it is louder. A step glows
white-hot in an orange ring as it sounds, and the one before it cools to ember. A track longer than sixteen has a short
line for each sixteen between its name and its steps: the sixteen it shows has a long one. The selected track has
a thin frame. A track that is out (you muted it, or the hands
left it out of the arrangement) has its name dimmed and its tiles faint.

![HOME during a break (see 6. HOME and the modes): the names KICK and LOW are dimmed and their tiles faint, LOW is the selected track, and the other lanes go on](img/screen-home_break.png "HOME, in a break")

---

## 4. Controls

**Every button opens what its print says.** Press it again, or press OCT- or OCT+, for the button's next page.
The button is lit while one of its pages shows.

| Button | Pages |
| --- | --- |
| HOME | HOME, AUTO |
| SEQ | TRIG, STEP, LOCK |
| EDIT | EDIT 1, EDIT 2 |
| ENV | ENV |
| LFO | LFO |
| SEL | MIX |
| FX | FX |
| ARP | ARP |
| GLO | GLO |

| Control | What it does |
| --- | --- |
| MASTER | The volume. |
| SELECT | Moves along the selected track: the step on STEP and LOCK, the window of 16 steps on TRIG and on ARP's notes. The window follows the step. |
| ALGORITHM | Picks the track, on every page. |
| PRESETS | Picks the song (see 13. Songs). |
| K1 to K4 | The four knobs of the page that is shown. |
| OCT- · OCT+ | The next or the previous page of the button, on every page: on SEQ, TRIG, STEP and LOCK. They do nothing on a button with one page. |
| White keys | Their job depends on the page (see the pages). |
| Black keys | Pick the track: KICK to ATMOS, from left to right. On FX and MIX they mute and unmute the tracks instead (see 9.4 MIX and 10. FX); there, ALGORITHM picks the track. |
| SAVE | Saves (see 13. Songs). |
| REC | Writes what you turn into a track (see 8.4). |
| PLAY | Plays or stops. |

No button needs to be held with another.

---

## 5. Tracks and styles

Walzwerk has eleven tracks:

| Track | What it plays |
| --- | --- |
| KICK | The kick. |
| LOW | The bass. |
| CLAP | The clap. |
| HAT | The closed hat. |
| OPEN | The open hat. On a step where it plays, the closed hat gives way. |
| RIDE | The ride. |
| TOM | The toms. |
| METAL | Struck metal and FM percussion. |
| LOOP | A hypnotic line of synth. |
| STAB | Chords. |
| ATMOS | A held sound, a different one from song to song: wind, a whistling wind, a dark drone, a drone with grit over it, a voice whose vowel turns, or a ringing. |

Every track can be 1 to 64 steps long, so lines of different lengths slip against each other.

Every song has one of six styles:

- **HYPNOTIC.** A few notes repeating, slowly opening.
- **DEEP.** Dub chords thrown into the echo, offbeat hats and a softer kick.
- **HARD GROOVE.** Swung sixteenth hats, rolling toms and ghost kicks.
- **INDUSTRIAL.** A driven kick and bass, metallic hits and loops of odd lengths.
- **ACID.** A resonant line that squelches over a punchy kick and steady hats: its loud steps open further, some of its
  notes slide into the next, and its tone turns slowly. The bass plays where the line rests, or the line is the bass.
- **MINIMAL.** Few and small sounds: short clicks and ticks looping at lengths of their own and moving from side to
  side, a bass bouncing between the kicks, now and then a short chord into the echo. The small sounds sit a little
  behind the kick, each by its own amount.

---

## 6. HOME and the modes

HOME has the lanes and four knobs.

- **K1 FILTER.** Turned left it is a low-pass filter, turned right a high-pass filter. In the middle it is open (OPEN).
- **K2 SPACE.** How much of the echo and the reverb comes back.
- **K3 DRIVE.** How hard the whole mix is driven.
- **K4 MODE.** HAND, FLOW or AUTO.

### The three modes

- **HAND.** Everything plays as written. Nothing is changed for you.
- **FLOW** (the default). The hands arrange the song. From PLAY it starts with the kick and the hats (and the atmosphere, in HYPNOTIC
  and DEEP songs), the bass joining after a phrase. Parts come in and drop out with the phrases, there are breaks,
  there are fills before a new phrase, and now and then an effect. When the song has played through, it goes round again.
- **AUTO.** AUTO PLAY, a DJ-like set of songs (see 7. AUTO PLAY).

If you edit a track while the hands play, it comes in from the next bar, and the hands leave it alone for a while
(16 bars).

### The white keys

On HOME the white keys 1 to 4 are:

| Key | What it does |
| --- | --- |
| 1 FILL | A fill at the end of the bar. |
| 2 BREAK | At the start of the next four bars the kick and the bass go, and in FLOW and AUTO so do the parts that need more energy. It ends by itself after a few phrases, or with DROP. |
| 3 DROP | At the start of the next four bars everything comes back at full strength. |
| 4 NEXT | A new song like this one, blended in (the one it replaces stays as PRESETS' BACK, see 13. Songs). In AUTO, the next song of the set, now. |

In HAND, BREAK and DROP work at the start of the next bar instead, and a break lasts until you press DROP.

---

## 7. AUTO PLAY

AUTO PLAY is a DJ-like set. Press HOME again to reach the AUTO page. To start a set, turn MODE (K4, on HOME or on AUTO) to AUTO while the music plays, or set AUTO and press PLAY. The set begins at that point. Turn MODE to anything else and the set ends; the music keeps playing in that mode. PLAY stops the set too, and the next PLAY starts a new one.

![The AUTO page: AUTO OFF, SONG 1 HARD GROOVE, 0 MIN, the shape of the set above, and the knobs Length 60 MIN, Seed NEW, Hands 50 and Mode HAND](img/screen-auto.png "AUTO")

The page shows the song's number in the set and its style (while it blends into the next, SONG 1 > 2 and the next
one's style), the minutes played, and the set's shape: its rise and fall, the part played lit.

- **K1 LENGTH.** The set lasts 30, 60 or 90 minutes, or goes on without end. It counts from the next set you start.
- **K2 SEED.** NEW plays a different set each time; while it plays, the knob shows its number (NEW 27, say). A number
  plays the same set again, if it starts from the same song. It counts from the next set you start.
- **K3 HANDS.** How often the hands play effects in AUTO, 0 to 100 (default 50; at 0 they play none). In FLOW they play
  them now and then, whatever it is set to. See 10. FX.
- **K4 MODE.** As on HOME.

The shape on the page is the set's arc: how its energy rises and falls over its length, lit where the set has already gone.

Songs follow one another. Each is blended into the next a part at a time over about a minute and a half (into a hard
groove or industrial song, sometimes in half that): hats first, then the percussion, the lines and chords, and last the
bass and the kick together, after a bar with the lows cut (a song without a bass, as some acid songs are, its line
the bass: the line goes with them, so two basses never play at once). The tempo rises through the set and eases at the end. The
styles move from deep and hypnotic (now and then minimal) towards hard groove and industrial, and back, with an acid
song now and then in the middle or at the peak. The last song plays out, thinning to
the kick (with the hats or the atmosphere, in some songs), and the set stops.

NEXT on HOME takes the next song of the set at once (see 6. HOME and the modes).

---

## 8. Writing a pattern

The SEQ button has three pages: TRIG, STEP and LOCK. They work on the selected track (ALGORITHM or a black key picks it).
They share the window, the sixteen steps the white keys work on, and the chosen step, which STEP and LOCK open on. While
one song is blended into the next, the tracks go over one by one: a track that has gone over before the kick shows NEXT
under its name (NEXT SONG on the sound pages).

### 8.1 TRIG

![The TRIG page: every track as a thin strip at the top, and below them the LOW track, its 64 steps in four rows with the first (1-16) bright, and the knobs Length 64, Rotate < >, Late 0 and Swing 39](img/screen-trig.png "TRIG")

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

### 8.2 STEP

![The STEP page: the track LOW whole and small at the top, below it its first sixteen steps as bars with step 6 framed in orange, 6/64 on the left, and the knobs Velocity 100, Chance 100%, Ratchet 1 and Note 0](img/screen-step.png "STEP")

At the top is the whole track, small, as on TRIG: four rows of sixteen, the window's row bright, the selected step
framed. Below are the window's sixteen steps, large, each a bar as tall as it is loud (a roll is notched, and a chance is
an orange line across the top, as long as the chance). On the left, the selected step and the track's length (6/64).

Choose a step with SELECT, or a white key. The selected step is framed in orange, and the knobs are for that step.
Press the selected step's white key again to switch the step on or off. The knobs change a step that is off too, but you
hear it only once the step is on.

- **K1 VELOCITY.** How hard it sounds.
- **K2 CHANCE.** How often it sounds, in percent.
- **K3 RATCHET.** How many hits it is split into, 1 to 4.
- **K4 NOTE.** The note, in semitones up or down from the track's root note (see 11. ARP).

### 8.3 LOCK

![The LOCK page: the track LOW whole and small at the top, below it four empty lanes with step 6 outlined, and the knobs Param NONE, Value -, Clear LANE and Lane 1](img/screen-lock.png "LOCK")

A lock gives one step its own value for one of the sound's values (see 9. Shaping the sound). A track can lock up to four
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

### 8.4 REC

Tap REC and, from the next bar, for one turn of the selected track's pattern, the values you turn on EDIT, ENV, LFO and
MIX are written into that track's steps as locks. Each step keeps its own value. Tap REC again to stop. Tapped while
the music is stopped, REC waits for PLAY. If the hands move that track over to the next song, REC stops.

On TRIG, while REC is recording, the white keys put hits on the step that is playing, with the strength you play them. Tracks
that play notes take the note of the key.

Hold REC for a moment (under a second) to clear the selected track's locks. The LOCK page shows them.

---

## 9. Shaping the sound

On EDIT, ENV, LFO and MIX, the knobs belong to the selected track. The white keys play the selected track, in its
scale (see 11. ARP). The 8th white key is the root; on the drum tracks the keys tune the hit by the same steps. You
can hear what you do, also while the music is stopped.

### 9.1 EDIT

![The EDIT 1 page: the track LOW with its eight sound values, the bright four on the left (WAVE 36, CUTOFF 46, RES 55 and DRIVE 34) and the dim four of EDIT 2 on the right (FM, SUB, DETUNE and GLIDE)](img/screen-edit1.png "EDIT 1")

EDIT has two pages of four knobs each, eight sound values for each track. The page shows all eight: EDIT 1's four on
the left, EDIT 2's four on the right, the page you are on bright and the other dim. The knobs turn the bright four. The
names differ from track to track.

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

ATMOS's SOURCE is what goes through its two swaying filters: to the left noise, a wind; to the right the drone's own
tone, a voice or a ringing.

### 9.2 ENV

![The ENV page: the track LOW, the shape of its envelope above, and the knobs Attack 0, Decay 17, Env Amt 51 and Env Time 26](img/screen-env.png "ENV")

The shape of the sound. ATTACK and DECAY are the same for every track. The other two knobs set the envelope that moves
the track's pitch or its filter: how far it moves and how long it takes. Their names are in the last column of the table
above.

### 9.3 LFO

![The LFO page: the track HAT, a wave above, and the knobs Rate 8 BARS, Shape TRI, Dest TONE and Depth 10](img/screen-lfo.png "LFO")

A slow movement for the selected track, in time with the music.

- **K1 RATE.** From a sixteenth step to 16 bars.
- **K2 SHAPE.** SINE, TRI, DOWN, UP, SQUARE or RANDOM.
- **K3 DEST.** Where it goes: TONE, DECAY, PITCH, LEVEL, PAN, ECHO, MOD or DRIVE.
- **K4 DEPTH.** How much.

### 9.4 MIX

![The MIX page: the eleven channels side by side with their levels and meters, the track HAT selected, and the knobs Level 50, Pan R15, Echo 5 and Reverb 10](img/screen-mix.png "MIX")

The eleven channels side by side, each with its meter. The knobs are for the selected track, which ALGORITHM picks. The black keys mute and unmute the tracks, as on FX: a channel you muted goes dark, one the hands are keeping out is dim, and the selected one keeps its orange mark on top.

- **K1 LEVEL.** How loud it is.
- **K2 PAN.** Where it stands, L, C or R.
- **K3 ECHO.** How much of it goes into the echo.
- **K4 REVERB.** How much of it goes into the reverb.

---

## 10. FX

![The FX page: sixteen effect pads in four rows, REPEAT, FILTER, SPACE and TENSION, with HP and WASH lit, a strip of the eleven tracks below with KI lit, and the knobs Time 3/16, Feedback 45, Size 55 and Rumble 60](img/screen-fx.png "FX")

The knobs set the echo and the reverb of the whole mix.

- **K1 TIME.** The time between the echo's repeats.
- **K2 FEEDBACK.** How long the echo goes on.
- **K3 SIZE.** The size of the reverb.
- **K4 RUMBLE.** The low tail of the reverb under the kick.

The white keys are sixteen effects. Each one works while you hold it, and stops if you leave the page.

To keep an effect on after you let go, hold the FX button and press its key. Do the same again to take it off, or press its key alone (it then stops when you let go of it). An effect you kept stays on in the other pages too, and the top of the screen shows it: its name (for example HP), or FX and how many (FX 2). Stopping the music takes them all off.

| Row | Key | What it does |
| --- | --- | --- |
| REPEAT | 1/4, 1/8, 1/16 | Repeats the last beat, eighth or sixteenth. |
| | 1/32 | Doubles the hits. |
| FILTER | LP, HP | Filter the whole mix over a bar: LP darkens it, HP thins it. |
| | BAND | Sweeps a band up over two bars. |
| | LOW CUT | Takes the lows away. |
| SPACE | THROW | Sends everything into the echo. |
| | WASH | Sends everything into a long reverb. |
| | DUB | Lets the echo spiral, darker. |
| | FREEZE | Holds the reverb as it is. |
| TENSION | RISER | A noise rising over two bars. |
| | ROLL | A fill, a clap roll and toms, for as long as you hold it. |
| | GATE | Chops each sixteenth. |
| | CRUSH | A rougher, lo-fi sound. |

On this page (and on MIX) the black keys mute and unmute the tracks. The strip under the effects shows them: a track you muted is
dark, and a track the hands keep out for now is grey.

In FLOW and AUTO the hands sometimes play some of the effects themselves, and their keys light: THROW, DUB, LP, HP,
1/8 or GATE near the end of a phrase, WASH as a break begins, RISER as it ends, and LOW CUT for the bar before the bass
and the kick go over to the next song.

---

## 11. ARP

The pattern of the selected track, in the way that suits it: on LOW, LOOP, STAB and ATMOS the notes, on the drums
(KICK, CLAP, HAT, OPEN, RIDE, TOM and METAL) the rhythm.

### The notes

![The ARP page: at the top the track LOW whole, small, in four rows with the first bright; under it the note of each of those 16 steps as a mark on the faint lines of the scale, the root's lines named A0, A1 and A2; and the knobs Root A, Scale PENTA, New TURN and Range 2 OCT](img/screen-arp.png "ARP: the notes")

On LOW, LOOP, STAB and ATMOS. At the top, the track whole, small, as on STEP and LOCK, with the window's row bright.
Under it, the note of each of the window's 16 steps, right under its step, on faint lines, one for each note of the
scale, with the root's lines brighter and named with their octave. A step that plays is an orange mark, and one that
does not is a short grey line. The window is the one SEQ's pages share: SELECT moves it here too.

- **K1 ROOT.** The key of the song. Changing it transposes LOW, LOOP, STAB and ATMOS. TOM and METAL keep their tuning.
- **K2 SCALE.** MINOR, PHRYGIAN, DORIAN, HARMONIC or PENTA. Changing it moves the notes of LOW, LOOP, STAB and ATMOS
  into the new scale.
- **K3 NEW.** Turn it to write new notes for the selected track from the scale. The rhythm stays. The knob reads TURN.
- **K4 RANGE.** How many octaves the notes NEW writes reach, 1 to 3.

### The rhythm

![The ARP page on a drum: the track HAT, its four bars one under another, each step a bar as tall as it is loud, the last bar's number 4 in orange, the style HARD GROOVE under them, and the knobs New 1/11, Density 64/64, Accent +2 and Vary 3](img/screen-arp-rhythm.png "ARP: the rhythm")

On KICK, CLAP, HAT, OPEN, RIDE, TOM and METAL. The screen shows the track's bars one under another, each step as a
bar as tall as it is loud. A roll has a notch across it. When there is more than one bar, the last one's number is
orange. Under them, the style of the song.

The four knobs start from the rhythm the track has when you first turn one of them, and each of them works from that
rhythm: turn a knob back and you are back where you were. Each track keeps its own. If you change the rhythm on SEQ,
record into it, or another song comes in, the knobs start again from the rhythm as it is then.

- **K1 NEW.** Turn it right for a new rhythm for the selected track, made the way the song's style makes it. Each
  notch gives another one; the knob shows which one and how many there are (2/5). When the style has few ways to play
  this track, or leaves it out, the rhythm comes from a style near it, and its name shows in grey under the bars (for
  example FROM DEEP). Turn it back until the knob reads TURN for the track's own rhythm. The sound stays as it was; on
  TOM and METAL the new rhythm brings its own notes.
- **K2 DENSITY.** Turn left to take hits out, right to put them in, at the same place in every bar. The places the
  groove leans on (the kick's four beats, the clap's two and four, the open hat between the beats) go last; the first
  hits to come in are the backbone, then the ghost notes a style would add (the kick's just before the second and the
  fourth beat). The knob shows the hits and the steps (for example 12/16).
- **K3 ACCENT.** Turn right and the heavy places get louder and the others quieter; turn left for the other way round.
  The kick's four beats stay alike: only its ghost notes move. The knob shows how far it is turned (+2); it shows `-`
  when every hit sits on the same kind of place, as a clap only on two and four.
- **K4 VARY.** The last bar answers the first, like a fill. Each notch to the right changes one more step near its end,
  up to 8: a hit put in (louder toward the end of the bar), a hit rolled, or a ghost note left out. The kick keeps its
  beats; only the very last change leaves its fourth beat out. A part one bar long becomes four bars first. At 0 the
  part is as it was. On a part shorter than a bar, or one that does not end on a bar, the knob shows `-`.

The white keys play the selected track.

---

## 12. GLO

![The GLO page: LOAD 0% and PEAK 0%, 2 CORES and 0 XRUN, the load of each track and of the bus, and the knobs Tempo 133.0, Swing 39 and Lights LOW](img/screen-glo.png "GLO")

- **K1 TEMPO.** The tempo, 80 to 180 beats per minute. In FLOW and AUTO, while one song blends into the next, the
  tempo glides to the new song's.
- **K2 SWING.** The swing of the song.
- **K3 LIGHTS.** How brightly the buttons glow: OFF, LOW or HIGH.

LOAD and PEAK show how hard the FM-1 is working to make the sound, in all and for each track. If they near 90%, the
sound may break up. When it comes that close, a `!` shows in the header for a few seconds, on every page, and the
bottom of this page counts the times (BLOCKS OVER 90%). XRUN counts the times the sound did break.

SAVE on this page keeps the settings: the mode, the AUTO settings, the knobs of HOME and FX, the lights, and the song to
start with (see 13. Songs).

---

## 13. Songs

**PRESETS** chooses a song: U1 to U8 are your saved songs, then come 16 songs for each style (HYP-01 to HYP-16, and so
on). Turn it, and a moment after you stop, the song is taken. While the music plays, the song comes in from the next
phrase, a part at a time. While it is stopped, the song is loaded at once. The song you had is replaced, but not lost:
turn PRESETS left of U1 to BACK and take it, and it comes back as you left it. BACK keeps only the last song replaced,
and only until you switch off, so save what you want to keep.

An empty U slot shows NEW SONG. Take it and you get an empty song with the sounds of the style that plays: only the kick,
on every beat. Write your own from there.

**SAVE** on any page but GLO saves the song as it plays into the U slot that PRESETS shows, and the song is then called
by its slot (U1 to U8). If PRESETS shows a style song, it goes into the first empty U slot. If all eight are full, SAVE
says so and saves nothing: choose the slot to write over with PRESETS, then press SAVE. SAVE on GLO keeps the settings
(see 12. GLO).

---

## 14. Licence

Walzwerk is GPL-3.0-only. It is built on fm1-base and felucca-bsp, which come from Felucca by Leo Kuroshita, Hügelton
Instruments, and it was started from fm1-base's template by Charles Vestal.

M-VAVE and FM-1 are trademarks of their owners. Walzwerk is not affiliated with M-VAVE.
