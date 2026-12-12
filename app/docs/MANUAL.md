# Walzwerk

[日本語](MANUAL.ja.md)

Walzwerk is a techno groovebox for the M-VAVE FM-1 that plays along with you. You write the parts and shape their
sound, down to a single step; Walzwerk keeps the music moving: it brings parts in and takes them out, marks the
phrases, throws effects and, if you let it, blends one song into the next for a whole set. You take the best of both:
what you do on purpose, and what it does by itself. How much it does is up to you, and you can step in at any moment:
MANUAL plays only what you wrote, FLOW arranges your song as it plays, and AUTO plays a DJ-like set of songs.

Eleven tracks play on a grid of sixteenth steps: a kick, a bass, percussion, a hypnotic line, chords and a held
atmosphere. Six styles, from sparse minimal and deep hypnotic to acid, hard groove and industrial, set what the
songs sound like.

![The HOME page while it plays: the song GRV-03, the mode MANUAL and the tempo 133 in the header, eleven lanes of steps from KICK to ATMOS with the KICK lane selected, a few steps glowing orange, and the four knobs Energy 0, Space 50, Drive 30 and Mode MANUAL](img/screen-home.png "HOME, playing")

## Contents

1. Install
2. Starting up
3. The screen
4. Controls
5. Tracks and styles
6. HOME and the modes
7. AUTO PLAY
8. AUTO ARC
9. SEQ
10. Shaping the sound
11. FX
12. ARP
13. Songs
14. GLO
15. Backup
16. The screen on a computer
17. Licence

---

## 1. Install

This is a development build. Build it from the source and write it to the FM-1: connect the FM-1 by USB and run
`./build.sh`, then `./install.sh`.

Walzwerk keeps only its own settings and songs. It doesn't read what the stock firmware saved, and that may not be there
when you go back to it, so back it up first.

To keep your own songs and settings on a computer, or to move them to another FM-1, see [Backup](#15-backup).

You install it at your own risk. To go back to the stock firmware, use M-VAVE's own firmware file through fm1-base's
installer.

---

## 2. Starting up

Switch the FM-1 on, and press PLAY/STOP to start or stop the music.

![The start-up screen: WALZWERK in orange letters at the top, two steel rolls with a glowing strip running out between them, sparks, and TECHNO below](img/screen-start.png "Starting up")

When it starts, Walzwerk shows its name for a moment: two steel rolls pressing a glowing strip. Press any key or button,
or turn any knob, to go straight on: that touch only ends it.

The first song is the first MINIMAL song, the quietest of them all (see [Tracks and styles](#5-tracks-and-styles)), or
the one you saved as the song to start with (see [GLO](#14-glo)).

### A few things to know

Walzwerk has many pages, but its controls keep a few habits everywhere. Knowing them, you can find your way on any page.

- **Each button opens what its print says.** Press the same button again for its next page. OCT+ does the same, and OCT-
  goes back a page.
- **K1 to K4, the four knobs on the right, always turn the four values shown along the bottom of the screen.** Their
  names change from page to page.
- **ALGORITHM picks the track, on every page.** The black keys pick it too, KICK to ATMOS from left to right. On the FX
  pages they mute and unmute the tracks instead, and on MIX the selected track's own key mutes and unmutes it.
- **SELECT moves along the selected track:** to a step, or to the next sixteen steps.
- **PRESETS always chooses a song.** Press any key to take it. (After SAVE, it chooses the USER slot to save into.)
- **The white keys do the page's own job.** They switch steps on and off on the pages with steps, give the cues (FILL,
  BREAK, DROP, NEXT) on HOME, and play the effects on FX.
- **No button needs to be held with another,** except to keep an effect on (see [FX](#11-fx)).

Everything else is in [Controls](#4-controls).

### Your first ten minutes

1. Switch the FM-1 on and press PLAY/STOP. It starts in FLOW, where Walzwerk arranges the song as it plays (on
   [GLO](#14-glo) you can make it start in another mode). Press PLAY/STOP again to stop (see [HOME and the
   modes](#6-home-and-the-modes)).
2. Turn PRESETS and press a key to hear another song, in any of the six styles (see [Songs](#13-songs)).
3. On HOME, press white key 2 (BREAK) and the kick and the bass drop out; press white key 3 (DROP) and everything comes
   back. White key 4 (NEXT) brings in a new song like this one (see [HOME and the modes](#6-home-and-the-modes)).
4. Press FX and hold a white key: the effect works for as long as you hold it (see [FX](#11-fx)).
5. Press EDIT, choose a track with a black key, and turn the knobs while the music plays to change its sound. Turn
   SELECT to choose one step and give it a value of its own (see [Shaping the sound](#10-shaping-the-sound)).
6. On HOME, turn K4 (MODE) to AUTO (press PLAY/STOP if the music is stopped) and songs follow one another, each blended
   into the next. Turn MODE to anything else to end the set (see [AUTO PLAY](#7-auto-play)).
7. Turn PRESETS to an empty USER slot (NEW SONG) and press a key, and only the kick plays. Pick a track with a black
   key, press SEQ, and on TRIG switch steps on with the white keys (see [SEQ](#9-seq)).
8. If you want everything to play just as you wrote it, turn K4 on HOME to MANUAL (see [HOME and the
   modes](#6-home-and-the-modes)).
9. Press SAVE, turn PRESETS to a USER slot, and press SAVE again to keep the song there (see [Songs](#13-songs)).

---

## 3. The screen

![The HOME page with its four parts numbered: 1 the header at the top, 2 the page itself (here the lanes of HOME), 3 the page bar with the page's name, 4 the knobs at the bottom](img/screen-parts.png "The parts of the screen")

1. **The header.** The top of the screen shows:

   - **The name of the song.** A style prefix (HYP-, DEEP-, GRV-, IND-, ACID-, MIN-) and the song's place among that
     style's presets (HYP-09 is the ninth HYPNOTIC song in PRESETS), or, for a song NEXT or AUTO PLAY has just made, N
     and how many such songs have been made since power-on (HYP-N3 is the third), or USER-1 to USER-8 for your own.
   - **The next song.** While a next song is lined up, `>` and that song's name in small type: dim while it waits for
     the phrase's end, bright and blinking with the beat once it is being blended in (see
     [AUTO PLAY](#7-auto-play) and [Songs](#13-songs)).
   - **The mode and the tempo.** At the right, the mode (see [HOME and the modes](#6-home-and-the-modes)) and the tempo
     in beats per minute.
   - **A small padlock.** Just left of the tempo, it means GLO's BPM is on HOLD (see [Songs](#13-songs)).
   - **A gliding tempo.** While the tempo glides to another tempo, a small orange arrow (up when it rises, down when it
     falls) and the tempo it is going to, in small orange figures, show right after the tempo (127 ▲137, say) and
     disappear when the tempo arrives.
   - **The battery.** At the far right, after that, a small battery shows how much charge is left in four steps: three
     cells, two, one in orange, or an empty orange case. When the FM-1 is powered over USB, the battery's tip lights
     orange.
   - **REC.** While REC is recording, REC shows in place of the mode (see [REC](#9-seq)).
   - **Messages.** For a moment after you do something, a short message takes the header's place.
   - **The phrase.** While the music plays, the line under the header shows the phrase (see [HOME and the
     modes](#6-home-and-the-modes)), a segment a bar: the bars gone by in ember, the one playing in orange. When the
     next song comes in at the end of this phrase, a mark stands at the line's right end; when you have held PLAY/STOP
     to stop there, a small square.
   - **The set's progress.** During an AUTO PLAY set, a thin line along the very top of the screen, on every page,
     shows how far the set has gone: orange up to now, dim for the rest, with a small gap where each song came in
     (with LENGTH at ENDLESS, how far into the current hour).
2. **The page.** What each page shows is described in its own section.
3. **The page bar.** The name of the page, and small squares for the pages of that button, with the shown one lit.

   On SEQ's and ARP's pages, the steps the window shows (1-16); on EDIT, ENV, LFO and MIX, while SELECT has chosen a
   step, STEP and its number (see [Shaping the sound](#10-shaping-the-sound)).

   While REC is waiting or recording, a square that blinks or stays lit (see [REC](#9-seq)). At the right, the selected
   track (not on AUTO, AUTO ARC, the FX pages and GLO).
4. **The knobs.** The name and the value of K1 to K4. A value turns white while you turn it.

The lanes of HOME are the heart of the screen: one lane for each of the eleven tracks, each with its steps from the
first, sixteen at a time.

- A track longer than sixteen shows the sixteen it is playing. A shorter one ends where its slots end, with nothing
  after them, and goes round on its own.
- Each step has a dark slot, the first of each beat a little lighter, and the one playing lighter still; a step with no
  hit is darker still.
- A step that sounds is a tile on it, brighter as it is louder.
- A step glows white-hot in an orange ring as it sounds, and the one before it cools to ember.
- A track longer than sixteen has a short line for each sixteen between its name and its steps: the sixteen it shows
  has a long one.
- The selected track has a thin frame.
- A track that is out (you muted it, or Walzwerk has left it out of the arrangement) has its name dimmed and its tiles
  faint.
- A thin reddish grey line along the bottom of a lane means the track is playing thin, its low end cut away: the longer
  the line, the thinner, and it shrinks as the track opens up again. It shows when Walzwerk brings a part back into the
  arrangement, and while the next song is blended in: a part about to go thin out first, and the new one comes in thin
  and opens.

  The kick and the bass change straight over, so they have no line then.

![HOME during a break (see HOME and the modes): the names KICK and LOW are dimmed and their tiles faint, LOW is the selected track, and the other lanes go on](img/screen-home_break.png "HOME, in a break")

---

## 4. Controls

**Every button opens what its print says.** Press it again, or press OCT+, for the button's next page; OCT- goes
back a page.
The button is lit while one of its pages shows.

| Button | Pages |
| --- | --- |
| HOME | HOME, AUTO, AUTO ARC |
| SEQ | TRIG, STEP, LOCK 1 to LOCK 4 |
| EDIT | EDIT 1, EDIT 2 |
| ENV | ENV 1, ENV 2, ENV 3 |
| LFO | LFO 1, LFO 2 |
| SEL | MIX |
| FX | DELAY, REVERB, MASTER |
| ARP | ARP, ARP 2 (ARP 2 on LOW, LOOP, STAB and ATMOS) |
| GLO | GLOBAL |

| Control | What it does |
| --- | --- |
| MASTER | The volume. (The MASTER page, for the sound of the whole mix, is the third page of FX.) |
| SELECT | Moves along the selected track: the step on STEP and the LOCK pages, the window of 16 steps on TRIG and on ARP's pages (see [SEQ](#9-seq)). The window follows the step. On AUTO ARC it chooses the column (see [AUTO ARC](#8-auto-arc)). On EDIT, ENV, LFO and MIX it chooses a step, for the knobs to give it its own value (see [Shaping the sound](#10-shaping-the-sound)). |
| ALGORITHM | Picks the track, on every page. |
| PRESETS | Shows the songs; press any key to take the one chosen. Anything else closes the list and takes nothing (see [Songs](#13-songs)). |
| K1 to K4 | The four knobs of the page that is shown. |
| OCT- · OCT+ | The previous (OCT-) or the next (OCT+) page of the button, on every page: on SEQ, for instance, they go round TRIG, STEP and the LOCK pages. After the last page comes the first again, and before the first, the last. They do nothing on a button with one page. |
| White keys | Their job depends on the page (see the pages). On TRIG, EDIT, ENV, LFO, MIX and ARP's pages they switch the window's steps on and off. |
| Black keys | Pick the track: KICK to ATMOS, from left to right. On MIX, the chosen track's key mutes and unmutes it (see [MIX](#10-shaping-the-sound)). On the FX pages they mute and unmute the tracks instead, and ALGORITHM picks the track (see [FX](#11-fx)). |
| SAVE | Opens the SAVE list to keep the song; on GLO, keeps the settings (see [Songs](#13-songs)). |
| REC | Writes what you turn into a track (see [REC](#9-seq)). |
| PLAY/STOP | Plays or stops. It stops at the next beat: what is sounding fades away and the delay and the reverb ring on. While it waits, the PLAY/STOP light flickers; press PLAY/STOP again to stop at once. Hold PLAY/STOP for a moment while it plays, and it stops where the phrase ends instead (the line under the header): the PLAY/STOP light blinks with the beats, and a square marks the end of the line. Hold PLAY/STOP again, or ask for something else meanwhile (a cue on HOME, a song from PRESETS, another mode), and the music plays on; tap PLAY/STOP and it stops at the next beat. |

A value with many places (a sound's value, the songs in PRESETS, SEED, a step along the track) moves one place a notch
when you turn slowly, and further with each notch the faster you spin. A value that is a choice, and the tempo, always
move one place a notch.

No button needs to be held with another, except to keep an effect on (see [FX](#11-fx)).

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
| ATMOS | A held sound, a different one from song to song: wind, a whistling wind, a dark drone, a drone with grit over it, a voice whose vowel turns, a ringing, a spread pad, or glass; the style makes some likelier than others. All but the winds often move between chords, a bar or two on each (the pad always does), their filters swaying in time with the bars. |

Every track can be 1 to 64 steps long, so lines of different lengths slip against each other.

In the songs Walzwerk makes, the kick and the toms are tuned to the song's key. In some songs (never ACID ones) the bass
moves too: for a bar or two it plays from another note of the scale, along with the atmosphere's or the chords' change
of chord when the song has one.

Every song has one of six styles:

- **HYPNOTIC.** A few notes repeating, slowly opening.
- **DEEP.** Dub chords thrown into the delay, offbeat hats and a softer kick.
- **HARD GROOVE.** Swung sixteenth hats, rolling toms and ghost kicks.
- **INDUSTRIAL.** A driven kick and bass, metallic hits and loops of odd lengths.
- **ACID.** A resonant line that squelches over a punchy kick and steady hats: its loud steps open further, some of its
  notes slide into the next, and its tone turns slowly. The bass plays where the line rests, or the line is the bass.
- **MINIMAL.** Few and small sounds: short clicks and ticks looping at lengths of their own and moving from side to
  side, a bass bouncing between the kicks, now and then a short chord into the delay. The small sounds sit a little
  behind the kick, each by its own amount.

---

## 6. HOME and the modes

![The HOME page while it plays: the song GRV-03, the mode MANUAL and the tempo 133 in the header, eleven lanes of steps from KICK to ATMOS with the KICK lane selected, a few steps glowing orange, and the four knobs Energy 0, Space 50, Drive 30 and Mode MANUAL](img/screen-home.png "HOME")

HOME has the lanes and four knobs.

- **K1 ENERGY.** How much of the song plays. In the middle it shows 0; turned left it shows -1 to -50, turned right +1
  to +50.

  In FLOW and AUTO, turned up, the parts that wait for more energy come in sooner and more of the song plays; turned
  down, they drop out and the song thins. It answers from the next bar.

  In MANUAL, turned down, the tracks that need more energy fall silent, more of them the further you turn (the kick
  always stays); a track you have just edited keeps playing. Turned up does nothing in MANUAL.

  ENERGY is not kept: it is back at 0 every time the FM-1 starts.
- **K2 SPACE.** How much delay and reverb the mix has, 0 to 100 (default 50). At 0 the mix is dry: no delay or reverb
  comes back.

  Up to 50 the delay and the reverb come back more and more, as each track sends them. Past 50, every track except the
  kick and the bass also sends more into them, so even dry parts get some room; at 100 the mix is very wet.
- **K3 DRIVE.** How hard the drums are driven, 0 to 100 (default 30). Past 30 the whole mix (the kick and the synths
  too) is driven as well, more and more as you turn, denser and rougher, without getting louder.
- **K4 MODE.** MANUAL, FLOW or AUTO.

While you turn SPACE or DRIVE, and for a moment after, the lanes give way to a picture of what it does. For SPACE it is
a hit and what comes back of it: the delay's repeats (as FEEDBACK on DELAY makes them) and the reverb's tail (as SIZE on
REVERB makes it), as high as SPACE lets them, with the DELAY and REVERB bars of FX under it.

For DRIVE it is the curve the mix goes through and a loud wave flattened by it.

The filter for the whole mix is on MASTER (see [MASTER](#11-fx)).

### The three modes

- **MANUAL.** Everything plays as written. Nothing is changed for you. A song taken from PRESETS plays at the tempo
  already playing.

  If you switch to MANUAL from FLOW or AUTO while playing, the tracks Walzwerk had taken out stay out, shown as muted,
  and you bring each back yourself with its black key on the [FX](#11-fx) pages (on MIX, the selected track's key).
  Switch back to FLOW or AUTO and those tracks are Walzwerk's again; a track you muted yourself stays muted.
- **FLOW** (the default). Walzwerk arranges the song.
    - It starts from PLAY/STOP with the kick and the hats (and the atmosphere, in HYPNOTIC and DEEP songs), the bass
      joining after a phrase.
    - Parts come in and drop out with the phrases, there are breaks, there are fills before a new phrase, and now and
      then an effect.
    - Other phrases are marked now and then too: a fill, the kick or the hats left out for the last beat, a part opening
      up, or a chord thrown into the delay (not while one song blends into the next).

      HYPNOTIC and MINIMAL songs mark them seldom and lightly, HARD GROOVE and INDUSTRIAL ones most often.
    - At the end of every 32 bars (four phrases) Walzwerk now and then makes a bigger change over the section's last
      two bars. It is one of four kinds:
        - the kick and the bass drop out for the last bar while a RISER climbs and a fill leads back in;
        - everything but the kick, the bass and the atmosphere falls silent;
        - the kick and the bass fall away for the last bar into the reverb's WASH, and a chord is thrown into the delay
          on the last beat;
        - a part opens up under the RISER (in ACID songs the acid line) and snaps shut as the next section begins.
    - This does not happen in a song's intro or outro, around a break, while one song blends into the next, or at the
      end of an AUTO set.
    - MINIMAL songs do it least, HYPNOTIC and DEEP seldom, ACID more, HARD GROOVE and INDUSTRIAL most; HYPNOTIC and
      MINIMAL mostly strip down, DEEP mostly washes, HARD GROOVE and INDUSTRIAL mostly drop out, ACID mostly opens the
      line.
    - After it, one part that was out comes in and one that was playing drops out for the next 32 bars.
    - A phrase is eight bars, counted from the song's start (the line under the header shows it).
    - When the song has played through, it goes round again.
- **AUTO.** AUTO PLAY, a DJ-like set of songs (see [AUTO PLAY](#7-auto-play)).

If you edit a track while Walzwerk arranges the song, it comes in from the next bar, and Walzwerk leaves it alone for
a while (16 bars).

### The white keys

On HOME the white keys 1 to 4 are:

| Key | What it does |
| --- | --- |
| 1 FILL | A fill at the end of the bar. |
| 2 BREAK | At the start of the next four bars the kick and the bass go, and in FLOW and AUTO so do the parts that need more energy. It ends by itself after a few phrases, or with DROP. |
| 3 DROP | At the start of the next four bars everything comes back at full strength. |
| 4 NEXT | A new song like this one, blended in (the one it replaces stays as PRESETS' BACK, see [Songs](#13-songs)). In AUTO, the next song of the set, now. |

The other white keys do nothing on HOME.

In MANUAL, BREAK and DROP work at the start of the next bar instead, and a break lasts until you press DROP. MANUAL's
phrase is four bars, counted from PLAY/STOP: a next song (PRESETS, NEXT) comes in from the next phrase.

---

## 7. AUTO PLAY

AUTO PLAY is a DJ-like set. Press HOME again to reach the AUTO page.

To start a set, turn MODE (K4, on HOME or on AUTO) to AUTO while the music plays, or set AUTO and press PLAY/STOP. The
set begins at that point.

Turn MODE to anything else and the set ends; the music keeps playing in that mode. PLAY/STOP stops the set too, and the
next PLAY/STOP starts a new one.

![The AUTO page during a set: the header GRV-N4, AUTO and 133; the top line SONG 5 HARD GROOVE and 24:00 / 60:00; sixteen columns rising to a peak about two thirds along and then falling, those already played glowing orange and a line at now; under them a strip with a mark where each of the five songs began, the fifth in orange, and 0:00 and 60:00 at the ends; the knobs Length 60 MIN, Seed NEW 585, Moves 50 and Mode AUTO](img/screen-auto.png "AUTO")

The top line is the same as on AUTO ARC: the song's number in the set and its style (while it blends into the next, SONG
1 > 2 and the next one's style), and on the right the time played and the length of the set (12:34 / 60:00, say; with
ENDLESS, the time with hours, 1:23:45, and no length).

Then come the set's arc, the same sixteen columns as on AUTO ARC, those already played lit and a line at now, and under
the columns a strip with a mark where each song of the set began, the one playing in orange.

On every page, a thin line along the very top of the screen shows how far the set has gone (see [The
screen](#3-the-screen)).

- **K1 LENGTH.** The set lasts 30 MIN, 45 MIN, 60 MIN, 90 MIN or 120 MIN, or goes on without end (ENDLESS). It works
  while a set plays, too: the change takes effect from the next bar, and the arc is stretched or squeezed from where
  the set is to the new end.

  If you turn it shorter than the time already played, the song playing becomes the last one and plays out. Turned to
  ENDLESS, the set simply goes on.
- **K2 SEED.** NEW plays a different set each time; while it plays, the knob shows its number (NEW 27, say). A number
  plays the same set again, if it starts from the same song. It counts from the next set you start.
- **K3 MOVES.** How much Walzwerk does by itself in FLOW and AUTO: how often it plays effects, marks phrases and makes
  the bigger change every 32 bars (see [HOME and the modes](#6-home-and-the-modes)), 0 to 100 (default 50; at 0 none of
  them). See [FX](#11-fx).
- **K4 MODE.** As on HOME.

The columns are the set's arc: how its energy rises and falls over its length. You draw it yourself on the next page
(see [AUTO ARC](#8-auto-arc)). With ENDLESS, the arc goes round once an hour, and the strip shows the songs of the hour
playing now.

Songs follow one another. Each is blended into the next a part at a time over about a minute and a half (into a hard
groove or industrial song, sometimes in half that): hats first, then the percussion, the lines and chords, and last the
bass and the kick together, after a bar with the lows cut (in a song with no LOW, as some acid songs are, the line is
the bass: it changes over with them, so two basses never play at once).

The tempo rises through the set and eases at the end (unless BPM on GLO holds it). The styles move from deep and
hypnotic (now and then minimal) towards hard groove and industrial, and back, with an acid song now and then in the
middle or at the peak.

The last song plays out, thinning to the kick (with the hats or the atmosphere, in some songs), and the set stops.

NEXT on HOME takes the next song of the set at once (see [HOME and the modes](#6-home-and-the-modes)).

---

## 8. AUTO ARC

![The AUTO ARC page during a set: the header HYP-N4, AUTO and 132; the top line SONG 5 HYPNOTIC and 21:33 / 60:00; sixteen columns rising to a peak about two thirds along and then falling, the columns already played glowing orange and a line at now, the twelfth column chosen in orange, a line running through the tops; under them the strip of the set's songs, 41:15 - 45:00 and 0:00 and 60:00 at the ends; the knobs Shape ARC, Height 80 and Mode AUTO](img/screen-arc.png "AUTO ARC")

AUTO ARC is AUTO PLAY's arc, which you can draw: what this page draws only steers AUTO PLAY sets. Press HOME again on
AUTO (or press OCT+) to reach it; one more press goes back to HOME.

The top line is the same as on AUTO: the song's number in the set and its style, and on the right the set's clock, the
time played and the length (21:33 / 60:00).

The arc has sixteen columns. Each column is a sixteenth of the set (with ENDLESS, a sixteenth of an hour, round and
round), and its height is the set's energy at that point. A line runs through the columns: that is what the set follows.

Where the arc is high, the set moves to faster tempos and harder styles; where it is low, to slower, deeper and more
hypnotic ones (see [AUTO PLAY](#7-auto-play): the styles and the tempo of each next song follow the arc). It also nudges
the energy of each phrase a little, so more or fewer parts play.

Only the part still to come matters: changing a column already played does nothing to the set.

The white keys 1 to 16 choose a column, and so does SELECT. Its key is lit, the others dim.

- **K1 SHAPE.** A ready-made arc, which replaces all sixteen columns: ARC (the default: it rises for about two thirds of
  the set, then falls), RISE (climbs to the end), EARLY (peaks early, about a third in, then falls away), TWO (two
  peaks), WAVE (three waves) or FLAT (level).

  Once you turn a column with HEIGHT, the arc is your own: the knob shows DRAWN, left of ARC. Turn SHAPE to another
  shape and back to DRAWN, and your arc comes back as you left it.
- **K2 HEIGHT.** The height of the chosen column, 0 to 100. Its neighbours follow, less the further away they are.
- **K4 MODE.** As on HOME.

The page shows the columns, the chosen one orange on a lighter ground, and the line. Below them are the strip of the
set's songs, as on AUTO, the start of the set (0:00), its end (60:00; with ENDLESS, 60:00 ...), and in orange the time
span of the chosen column (41:15 - 45:00, say).

While a set plays, a line marks now, the columns already played glow, and the ones to come are grey.

SAVE on GLO keeps the arc and the shape (see [GLO](#14-glo)).

---

## 9. SEQ

The SEQ button has six pages: TRIG, STEP, and LOCK 1 to LOCK 4. They work on the selected track (ALGORITHM or a black
key picks it). They share the window, the sixteen steps the white keys work on, and the chosen step, which STEP and the
LOCK pages open on.

While one song is blended into the next, the tracks go over one by one: a track that has gone over before the kick shows
NEXT under its name (NEXT SONG on the sound pages).

### TRIG

![The TRIG page: every track as a thin strip at the top, and below them the LOW track, its 64 steps in four rows with the first (1-16) bright, and the knobs Length 64, Rotate < >, Late 0 and Swing 39](img/screen-trig.png "TRIG")

Above, every track is small, a thin strip each in the order of HOME, going on with the music; the selected one has an
orange mark.

Below is the selected track whole, in four rows of sixteen steps (the 64 a track can have), each step a bar as tall as
it is loud (a roll is notched). Steps the track does not have are faint outlines, so a longer length fills them in
place, and an orange line marks the end.

The window, the row the white keys work on, is bright, with a long orange line beside it; the track's other rows are
dim, with a short line.

The white keys switch the steps of the window on and off. They do the same on EDIT, ENV, LFO and MIX and on ARP's pages.

SELECT moves the window to the next 16 steps when the track is longer than 16. A short white line under a step of the
window marks the chosen step.

- **K1 LENGTH.** How many steps the track has, 1 to 64.
- **K2 ROTATE.** Turn it either way to shift the pattern by a step.
- **K3 LATE.** Pushes the whole track behind the beat, 0 to 50 (at 50, half a sixteenth).
- **K4 SWING.** The swing of the song.

### STEP

![The STEP page: the track LOW whole and small at the top, below it its first sixteen steps as bars with step 6 framed in orange, 6/64 on the left, and the knobs Velocity 100, Chance 100%, Ratchet 1 and Note 0](img/screen-step.png "STEP")

At the top is the whole track, small, as on TRIG: four rows of sixteen, the window's row bright, the selected step
framed.

Below are the window's sixteen steps, large, each a bar as tall as it is loud (a roll is notched, and a chance is an
orange line across the top, as long as the chance). On the left, the selected step and the track's length (6/64).

Choose a step with SELECT, or a white key. The selected step is framed in orange, and the knobs are for that step.

Press the selected step's white key again to switch the step on or off. The knobs change a step that is off too, but you
hear it only once the step is on.

- **K1 VELOCITY.** How hard it sounds.
- **K2 CHANCE.** How often it sounds, in percent.
- **K3 RATCHET.** How many hits it is split into, 1 to 4.
- **K4 NOTE.** The note, in semitones up or down from the track's root note (see [ARP](#12-arp)).

### LOCK

![The LOCK 1 page in MANUAL mode: the track LOW whole and small at the top with step 15 framed; below it the window's sixteen steps large, with bars of different heights on steps 1, 4, 7, 9, 12 and 15 and a dotted line across at the track's own CUTOFF; STEP 15/64 and LOCKED 6 on the left; the knobs VALUE 56, SHAPE -, DEST CUTOFF and DEPTH 50](img/screen-lock.png "LOCK")

A lock gives one step its own value for one of the sound's values (see [Shaping the sound](#10-shaping-the-sound)). Each
LOCK page is one lane, so a track can lock up to four of its values, one on each page. There are always four LOCK pages.

As with REC, choosing a step with SELECT on a sound page and turning its knobs puts locks in the lanes too (see [Shaping
the sound](#10-shaping-the-sound)).

At the top is the whole track, as on STEP. Below it are the window's 16 steps, large; a step with a note has a slightly
brighter ground. A locked step has a bar as high as its value.

The dotted line across is the track's own value, which a step without a lock plays. The chosen step is framed in orange.
On the left are the step number and LOCKED, how many of the track's steps the lane locks.

While a shape is being poured (SHAPE), the bars are orange. A page that locks nothing yet says NOTHING LOCKED and DEST
CHOOSES WHAT.

Tapping the white key of a step without a lock stamps VALUE there. Tapping the key of a locked step takes its lock off.
Either way, that step becomes the chosen one.

Until DEST is chosen, a key only chooses the step. The keys light for the steps that are locked.

SELECT moves the chosen step along the track and goes on into the next 16 steps; when it lands on a locked step, VALUE
takes that step's value.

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
  reshapes it.

  Turning SHAPE back to - gives the lane back as it was before the pour.

  Tapping a key, or leaving the page or the track, keeps the pour as it is; SHAPE then shows - again. The shape isn't
  remembered, only the values it poured.
- **K3 DEST.** What the lane locks: any of the track's values, from EDIT, ENV, LFO and MIX. A value already locked by
  another LOCK page is passed over.

  While you turn it, the new name blinks and the lane goes on as it was; the new DEST takes hold a moment after the last
  notch. Turning back to what the lane already locks within that moment changes nothing, and the page's other knobs or a
  white key take the new DEST at once.

  Changing it keeps the steps' values, and VALUE starts again from the track's own value for the new one. Turn it back
  to NONE and the lane is emptied, its steps' values gone.
- **K4 DEPTH.** How wide SHAPE pours, 0 to 100.

### REC

Tap REC and, from the next bar, for one turn of the selected track's pattern, the values you turn on EDIT, ENV, LFO and
MIX are written into that track's steps as locks. Each step keeps its own value. Only that track is written: choose
another track meanwhile and its knobs change it as usual.

A value goes to the LOCK page that already locks it, or else to the first LOCK page that locks nothing; when all four
lock other values, the screen says LOCKS FULL (4) and that value is not written into the steps (the knob still changes
the track's own value).

Tapped while the music is stopped, REC waits for PLAY/STOP. On a sound page, arming REC puts SELECT back to ALL, so the
knobs' turns are recorded.

REC stops when the turn is done, when you tap REC again, when the music stops, or when Walzwerk moves that track over to
the next song.

On TRIG, and on EDIT, ENV, LFO, MIX and ARP's pages, while REC records the selected track, the white keys put hits on
the step that is playing, with the strength you play them. Tracks that play notes take the note of the key, in the
track's scale (see [ARP](#12-arp)); the 8th white key is the root.

Hold REC for a moment (under a second) to clear the selected track's locks; that also stops REC. The LOCK pages show the
locks. On a sound page with a step chosen, the hold takes off only that step's locks of that page's values (see [Shaping
the sound](#10-shaping-the-sound)).

---

## 10. Shaping the sound

On EDIT, ENV, LFO and MIX, the knobs belong to the selected track. On all four the white keys work as on TRIG: they
switch the steps of the window on and off (see [SEQ](#9-seq)).

### One step's value

On EDIT, ENV, LFO and MIX, SELECT chooses a step of the selected track, so that the knobs can give that one step its own
value (a lock).

SELECT's leftmost place is ALL: no step is chosen, and the knobs change the track's own values, as they always have.
Turn it right to choose a step: from ALL, the first notch goes to the first step of the window shown, and the next
notches go on step by step, up to the track's last step; turned fast, it moves further with each notch. Turn it left
past step 1 to go back to ALL.

Opening another page, or choosing another track, puts SELECT back to ALL too.

The 16 steps of the window show to the right of the track's name, whether a step is chosen or not: the steps with a note
glowing, a mark above each step where one of this page's values is locked, a tick under the step that is playing, and
the chosen step bright. It is TRIG's window: it does not move with the music, only when you move it with SELECT, here or
on SEQ's and ARP's pages.

To its left is a small row for each window of 16 steps the track has (up to four): the one shown is white-hot, and a
small tick marks the one playing, so you can see where you are in the whole pattern.

Where the track's name is long, NEXT SONG shows as NEXT.

With a step chosen, the line above the knobs shows STEP and its number, such as STEP 5.

The knobs now set that step's value. It starts from the track's value, and the track's own value stays as it is.

The pictures and the values show the step as it will play. A value that is not locked on that step is grey, since it is
the track's value; once you turn it, it is locked on the step and turns orange.

A lock goes into one of the track's LOCK lanes (the same as on the [LOCK](#9-seq) pages and for REC): the lane that
already locks that value, or else the first lane that locks nothing. A track can lock four values at most; turn a fifth
and the screen says LOCKS FULL (4), and nothing changes.

To take locks off, hold REC for a moment with the step chosen: the locks of this page's values on that step go (with no
step chosen, holding REC clears all of the track's locks). Or tap the white key of a locked step on the LOCK pages.

Tapping REC, to record, puts SELECT back to ALL, so the knobs' turns are recorded.

The white keys switch the window's steps on and off, as on TRIG, and their lights show the steps. With a step chosen, a
key switches its step and leaves the chosen step as it is.

While REC is recording this track, a key puts a hit on the step that is playing (see [SEQ](#9-seq)).

### EDIT

![The EDIT 1 page: the track STAB, its sound as a swinging line at the top; under it, over each knob, a picture: the chord's four notes lit on two octaves of keys, the filter's curve over CUTOFF and RES with 1.1 KHZ and +3 DB under it and a faint curve where it is set, DETUNE's two oscillators swelling; below, the knobs Chord SUS, Cutoff 40, Res 34 and Detune 30; to the right of the track's name, the strip of the window's 16 steps with the window rows beside it](img/screen-edit1.png "EDIT 1")

EDIT has two pages of four knobs each, eight sound values for each track. At the top is the track's sound as it plays,
a line that swings with it. Under it, over each knob, is a picture of what the knob does to the sound:

- **A filter** (CUTOFF, CLAP's and the hats' TONE, ATMOS's COLOR, FILTER, LOWPASS, DARK): its curve, low sounds on the
  left and high ones on the right, its frequency under it.

  Where RES is the next knob, the curve spans both, and under RES is how high its peak rises. Where RES is further away,
  RES has its own picture: the peak alone.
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
  bursts one after another.
- **The other choices** (LOOP's OCTAVE, ATMOS's TUNE): their places, the one playing lit.
- **A sound's start and tail:** KICK's CLICK (the very start of the hit), HOLD (the whole hit) and RUMBLE (the low smear
  after it); CLAP's SNARE (the tone under its noise), BODY (that tone's pitch, under it) and ROOM (the whole hit); TOM's
  RING; the hats' BELL over their tone.
- **Noise:** TOM's and METAL's NOISE, and the hats' METAL: how much noise is in the tone. CLAP's COLOR: its noise
  from low to high, how bright.
- **GLIDE:** the pitch sliding up and down again, how long it takes under it.
- **DUCK:** how the other tracks dip under two kicks. **LOOP's ACCENT:** its accented notes against the others.
- **ATMOS:** MOTION how its sound sways (how long one sway takes, under it); DRONE the low tone under the air; SOURCE
  its wave, from noise to saws, pad and glass (which, under it).

The pictures move with the sound. When a step's lock, the LFO or Walzwerk moves a value, its picture follows, and a
faint one stays where you set it.

A value that is a choice (STAB's CHORD and VOICES, LOOP's OCTAVE, CLAP's BURSTS, ATMOS's TUNE: the drone's second note,
FIFTH, OCTAVE, FOURTH, SEVENTH, THIRD or UNISON) moves one place with each notch of its knob, on LOCK too. The names
differ from track to track.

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
From 50 up the drone is made of the same tone.

A step that comes while ATMOS still sounds changes its note without starting the sound again: it swells on from where it
is, so a chord changes under it without a gap.

### ENV

![The ENV 2 page: the track LOW, the shape of its sound over an eighth, its cutoff's line rising and falling over it and a dashed line for its pitch; at the top right the keys LEVEL, CUTOFF and PITCH; above the knobs 19 MS and 0.2 16THS, 119 MS and 1.0 16THS, +2.6 OCT, and the three targets with the first lit; the knobs Attack 25, Decay 26, Amount 51 and Target CUTOFF; to the right of the track's name, the strip of the window's 16 steps with the window rows beside it](img/screen-env.png "ENV 2")

ENV has three pages; press ENV again, or OCT- or OCT+, to go from one to the next. On all three, K1 is ATTACK and K2 is
DECAY.

Each page shows the shape of the sound as the track plays it, over a stretch of the music: from a sixteenth to sixteen
bars, as long as the sound needs, with its sixteenths, beats or bars marked and its length at the top right. As the
sound gets longer or shorter, the stretch widens or narrows smoothly.

The orange mark under the shape is where the sound has died away, and a bright line runs across it each time the track
sounds.

The filled shape is the level, ENV 1. Over it are ENV 2, a line, and ENV 3, a dashed one. Each rises over its ATTACK as
high as its AMOUNT, then falls back over its DECAY.

The keys at the top right name them: LEVEL, then what ENV 2 and ENV 3 move. The page you are on is bright.

- **ENV 1.** The level: ATTACK and DECAY, the same for every track. A step's velocity sets how loud it is. TARGET is
  always LEVEL, so it is grey and does not turn.
- **ENV 2 and ENV 3.** Two envelopes that work alike. ATTACK is how long it takes to rise (at 0 it starts at its
  highest), DECAY how long it takes to fall back, AMOUNT how far it moves, and TARGET what it moves (the track's choices
  are in the last column of the table above).

  A new song has ENV 2 on the track's first choice and ENV 3 on its second, ENV 3 at AMOUNT 0. When both move the same
  thing, they add up.

Above each knob is what it means. ATTACK and DECAY show how long, in milliseconds or seconds and in sixteenths, beats or
bars at the tempo now (DECAY's is how long the whole shape lasts).

AMOUNT shows how far and what it moves: octaves for a pitch or a filter; for DRIVE and DRONE how much is added to them;
for KICK's TONE and METAL's INDEX how much harsher the tone gets. TARGET shows the track's choices, the chosen one lit.

### LFO

![The LFO 1 page: the track HAT, a wave above, and the knobs Rate 8 BARS, Shape TRI, Dest TONE and Depth 10; to the right of the track's name, the strip of the window's 16 steps with the window rows beside it](img/screen-lfo.png "LFO 1")

A slow movement for the selected track, in time with the music. The LFO button opens LFO 1; press LFO again, or OCT- or
OCT+, for LFO 2.

- **K1 RATE.** From a sixteenth step to 16 bars.
- **K2 SHAPE.** SINE, TRI, DOWN, UP, SQUARE or RANDOM.
- **K3 DEST.** Where it goes: TONE, DECAY, PITCH, LEVEL, PAN, DELAY, MOD, DRIVE, REVERB, RES or WAVE. REVERB swings the
  track's reverb send up from where MIX sets it, as DELAY does.

  RES moves the filter's resonance, on the tracks that have one: LOW, HAT, OPEN, RIDE, METAL, LOOP, STAB and ATMOS. WAVE
  sweeps the sound's waveform on LOW, LOOP and STAB; on METAL the same place reads INDEX and sweeps how bright its FM
  sound is.

  Turning DEST passes over a goal the track doesn't have; on the gauge such a place is a short dash.
- **K4 DEPTH.** How much.

![The LFO 2 page: the track HAT, LFO 2's square wave above with LFO 1's wave dotted in grey, and the knobs Rate 1/2, Shape SQUARE, Dest LEVEL and Depth 40; to the right of the track's name, the strip of the window's 16 steps with the window rows beside it](img/screen-lfo2.png "LFO 2")

LFO 2 has the same four knobs, with the same choices, for the same selected track. A new song's LFO 2 is still, at
DEPTH 0. When both LFOs go to the same DEST, their movements add up.

Each page shows its own LFO's wave; when the other LFO is moving (its DEPTH above 0), its wave is shown too, dotted in
grey.

LFO 2's values can be locked like the others (LFO2 RATE, LFO2 SHP, LFO2 DEST and LFO2 DPT on [LOCK](#9-seq)), and they
are saved with the song.

### MIX

![The MIX page: the track name HAT at the top with the strip of the window's 16 steps, the eleven channels side by side below it with their levels and meters, and the knobs Level 50, Pan R15, Delay 5 and Reverb 10](img/screen-mix.png "MIX")

Press SEL for MIX. At the top are the selected track's name and the strip of the window's 16 steps, as on EDIT, ENV and
LFO (see One step's value above); below them are the eleven channels side by side, each with its meter.

Above its level a channel is darker, so the levels read as heights. The knobs are for the selected track. The white keys
switch the window's steps on and off, as on TRIG.

With a step chosen, the selected track's channel shows its level as that step will play it; the other channels show
their tracks' own levels.

A black key picks the track; press the selected track's key again to mute or unmute it. Its light blinks with the beat,
and the other tracks' keys are lit unless they are muted.

A channel you muted goes dark, one Walzwerk is keeping out is dim, and the selected one keeps its orange mark on top.

- **K1 LEVEL.** How loud it is.
- **K2 PAN.** Where it stands, L, C or R.
- **K3 DELAY.** How much of it goes into the delay.
- **K4 REVERB.** How much of it goes into the reverb.

---

## 11. FX

![The DELAY page: sixteen effect pads in four rows, REPEAT, FILTER, SPACE and TENSION, with FLANGER and WASH lit, a strip of the eleven tracks below, the DELAY bar above the knobs, and the knobs Time 3/16, Feedback 45, Tone 50 and Width 100](img/screen-fx.png "DELAY")

FX has three pages: DELAY, REVERB and MASTER. Press FX (or OCT- or OCT+) to go round them: DELAY, REVERB, MASTER, and
back to DELAY. On all three, the white keys play the sixteen effects and the black keys mute and unmute the tracks.

### DELAY

The knobs set the delay of the whole mix. The bar above them shows how much comes back from it now. The tracks are heard
in it as much as they send to it (DELAY on [MIX](#10-shaping-the-sound)): with little sent, turning these knobs changes
little.

- **K1 TIME.** The time between the delay's repeats.
- **K2 FEEDBACK.** How long the delay goes on.
- **K3 TONE.** How bright the repeats are, 0 to 100: lower is darker, higher is brighter (50 is the middle).
- **K4 WIDTH.** Where the repeats sit, 0 to 100: at 0 they stay in the middle. Higher, the first repeat sounds on both
  sides (the right a little softer), and then the repeats bounce left and right in turn.

### REVERB

![The REVERB page: the same sixteen effect pads and the strip of the eleven tracks, the REVERB bar above the knobs, and the knobs Size 55, Pre-delay 20 ms, Tone 50 and Rumble 60](img/screen-reverb.png "REVERB")

The knobs set the reverb of the whole mix. The bar above them shows how much comes back from it now. As with the delay,
the tracks are heard in it as much as they send to it (REVERB on [MIX](#10-shaping-the-sound)).

- **K1 SIZE.** The size of the reverb.
- **K2 PRE-DELAY.** A gap before the reverb starts: OFF, or 1 to 100 ms.
- **K3 TONE.** How bright the reverb is, 0 to 100: lower is darker, higher is brighter (50 is the middle).
- **K4 RUMBLE.** The low tail of the reverb under the kick.

### The effects

The white keys are sixteen effects. Each one works while you hold it, and stops if you leave the FX pages for another
page.

To keep an effect on after you let go, hold the FX button and press its key (the page does not change then). Do the same
again to take it off, or press its key alone (it then stops when you let go of it).

An effect you kept stays on in the other pages too, and the top of the screen shows it: its name (for example HP), or FX
and how many (FX 2). Stopping the music takes them all off.

| Row | Key | What it does |
| --- | --- | --- |
| REPEAT | 1/4, 1/8, 1/16 | Repeats the last beat, eighth or sixteenth. |
| | 3/16 | Repeats the first three sixteenths of the last beat: the kick every three, rolling against the four. |
| FILTER | LP, HP | Filter the whole mix over a bar: LP darkens it, HP thins it. |
| | FLANGER | A jet-like whoosh over the whole mix, up and back down over two bars. |
| | LOW CUT | Takes the lows away. |
| SPACE | THROW | Sends everything but the kick and the bass into the delay, which rings on for a bar after you let go. |
| | WASH | Sends everything but the kick and the bass into a longer reverb, swelling in over a beat. |
| | DUB | Sends the parts (not the kick, the bass or the closed hat) into the delay, which spirals, darker and swaying, as loud as THROW's, and rings on for a bar after you let go. |
| | FREEZE | Catches the mix in the reverb and holds it. |
| TENSION | RISER | A noise rising over two bars. |
| | ROLL | A fill, a clap roll and toms, for as long as you hold it. |
| | GATE | Chops each eighth. Between the chops the sound falls silent, but the delay and the reverb ring on through them. |
| | CRUSH | A rougher, lo-fi sound. |

On the FX pages the black keys mute and unmute the tracks. The strip under the effects shows them: a track you muted is
dark, and a track Walzwerk keeps out for now is grey.

In FLOW and AUTO Walzwerk sometimes plays some of the effects itself, as often as MOVES on the AUTO page says (see
[AUTO PLAY](#7-auto-play)), and their keys light:

| Effect | When Walzwerk plays it |
| --- | --- |
| THROW, DUB, 1/8 | Near the end of a phrase. |
| 3/16 | Near the end of a phrase, over the second half of the phrase's last bar. |
| GATE | Near the end of a phrase, for a beat, two, or the second half of the bar. |
| LP, HP | Near the end of a phrase. They open fully again just before the next phrase's first kick. |
| WASH | As a break begins (for two bars, four in HYPNOTIC, DEEP and MINIMAL songs); over the last two bars of a phrase when the same parts have played for a while; and at the end of 32 bars when the kick and the bass fall away into the reverb. |
| RISER | As a break ends; and over the last two bars of 32 when Walzwerk drops the kick and the bass or opens a part. |
| LOW CUT | For the bar before the bass and the kick go over to the next song. |

In HYPNOTIC, DEEP and MINIMAL songs Walzwerk never uses GATE, and uses the repeats (1/8, 3/16) only now and then,
throwing or sweeping instead.

### MASTER

![The MASTER page: a curve over the low-to-high sounds, rising from the left, and behind it two glowing hills, the low one cut on its left by the curve, the WIDTH bar, the strip of the eleven tracks, the GLUE bar, and the knobs Filter HP 8, Tone BRIGHT 16, Glue 40 and Width 120%](img/screen-master.png "MASTER")

MASTER is FX's third page: press FX (or OCT- or OCT+) on REVERB to reach it, and press FX on MASTER to go back to DELAY.
Holding FX and pressing a white key keeps an effect on here too, and the page stays.

MASTER shapes the whole mix.

- **K1 FILTER.** Turned left a low-pass filter (LP 1 to 45), turned right a high-pass filter (HP 1 to 45). In the middle
  it is open (OPEN).
- **K2 TONE.** FLAT in the middle. Turned left it makes the whole mix darker (DARK 1 to 50), turned right brighter
  (BRIGHT 1 to 50).
- **K3 GLUE.** OFF at 0, up to 100. It holds the mix together and makes it denser and louder-sounding, the peaks pressed
  down. A bar under the strip shows how hard it is pressing.
- **K4 WIDTH.** How wide the stereo is: MONO at 0, 100% in the middle (as it is), up to 200%. The low end stays in the
  middle however wide it gets.

The page shows a curve of FILTER and TONE over the low-to-high sounds and, behind it, the tracks where they sit from low
to high, as loud as they play now and as the curve lets them through: what FILTER and TONE take away, you see go.

Then the WIDTH bar, the strip of the eleven tracks and the GLUE bar.

On MASTER the white keys play the sixteen effects exactly as on DELAY and REVERB (hold; FX and a key to keep), and the
black keys mute and unmute the tracks, as on DELAY and REVERB. An effect you hold or kept on another FX page goes on
when you move to MASTER.

SAVE on GLO keeps the knobs of DELAY, REVERB and MASTER (see [GLO](#14-glo)).

---

## 12. ARP

The pattern of the selected track, in the way that suits it. On LOW, LOOP, STAB and ATMOS there are two pages: ARP for
the notes and ARP 2 for the rhythm (press ARP again, or OCT+, for the second).

On the drums (KICK, CLAP, HAT, OPEN, RIDE, TOM and METAL) ARP is the rhythm. Choose a drum while on ARP 2 and you get
its ARP; choose LOW, LOOP, STAB or ATMOS again and you are back on ARP 2.

### The notes

![The ARP page: at the top the track LOW whole, small, in four rows with the first bright; under it the note of each of those 16 steps as a mark, with a faint line for the root of each octave, named A0, A1 and A2; and the knobs Root A, Scale PENTA, New TURN and Range 2 OCT](img/screen-arp.png "ARP: the notes")

On LOW, LOOP, STAB and ATMOS. At the top, the track whole, small, as on STEP and LOCK, with the window's row bright.

Under it, the note of each of the window's 16 steps, right under its step, against a faint line for the root of each
octave, named with the octave (A0, A1, A2). A step that plays is an orange mark, and one that does not is a short grey
line.

The window is the one SEQ's pages share: SELECT moves it here too. The white keys switch the window's steps on and off,
as on TRIG.

- **K1 ROOT.** The key of the song. Changing it transposes LOW, LOOP, STAB and ATMOS. TOM and METAL keep their tuning.
- **K2 SCALE.** MINOR, PHRYGIAN, DORIAN, HARMONIC or PENTA. Changing it moves the notes of LOW, LOOP, STAB and ATMOS
  into the new scale.
- **K3 NEW.** Turn it right to write new notes for the selected track from the scale, new ones each time. The rhythm
  stays.

  Turn it left to go back to the notes you had before the last new ones. The knob reads TURN. Once you change the rhythm
  (on ARP 2 or SEQ) or the scale, or another song comes in, there is nothing to go back to.
- **K4 RANGE.** How many octaves the notes NEW writes reach, 1 to 3.

### The rhythm

![The ARP page on a drum: the track HAT, its four bars one under another, each step a bar as tall as it is loud, the last bar's number 4 in orange, the style HARD GROOVE under them with FROM ACID in grey beside it, the second bar on a lighter ground and 17-32 on the rule over the knobs, and the knobs New 1/8, Density 64/64, Accent +2 and Vary 3](img/screen-arp-rhythm.png "ARP: the rhythm")

On ARP for KICK, CLAP, HAT, OPEN, RIDE, TOM and METAL, and on ARP 2 for LOW, LOOP, STAB and ATMOS.

The screen shows the track's bars one under another, each step as a bar as tall as it is loud. A roll has a notch across
it. When there is more than one bar, the last one's number is orange. Under them, the style of the song.

Here too SELECT moves the window, as on TRIG and on the notes' page: the window's bar row is drawn on a lighter ground,
and the rule over the knobs shows its range (for example 17-32). The white keys switch the window's steps on and off.

The four knobs start from the rhythm the track has when you first turn one of them, and each of them works from that
rhythm: turn a knob back and you are back where you were. Each track keeps its own.

If you change the rhythm on SEQ, record into it, write new notes on ARP, or another song comes in, the knobs start again
from the rhythm as it is then.

- **K1 NEW.** Turn it right for a new rhythm for the selected track, made the way the song's style makes it. Each notch
  gives another one; the knob shows which one and how many there are (2/5).

  When the style has few ways to play this track, or leaves it out, the rhythm comes from a style near it, and its name
  shows in grey under the bars (for example FROM DEEP). Turn it back until the knob reads TURN for the track's own
  rhythm.

  The sound stays as it was; on TOM, METAL, LOW, LOOP, STAB and ATMOS the new rhythm brings its own notes.
- **K2 DENSITY.** Turn left to take hits out, right to put them in, at the same place in every bar.

  The places the groove leans on (the kick's four beats, the clap's two and four, the open hat between the beats) go
  last; the first hits to come in are the backbone, then the ghost notes a style would add (the kick's just before the
  second and the fourth beat).

  On LOW and STAB the offbeats go last, on LOOP the first step, on ATMOS the start of the bar. The knob shows the hits
  and the steps (for example 12/16).
- **K3 ACCENT.** Turn right and the heavy places get louder and the others quieter; turn left for the other way round.
  The kick's four beats stay alike: only its ghost notes move.

  The knob shows how far it is turned (+2); it shows `-` when every hit sits on the same kind of place, as a clap only
  on two and four.
- **K4 VARY.** The last bar answers the first, like a fill. Each notch to the right changes one more step near its end,
  up to 8: a hit put in (louder toward the end of the bar), a hit rolled, or a ghost note left out.

  The kick keeps its beats; only the very last change leaves its fourth beat out. A part one bar long becomes four bars
  first.

  At 0 the part is as it was. On a part shorter than a bar, or one that does not end on a bar, the knob shows `-`.

While REC is recording this track, the white keys put hits on the step that is playing, as on TRIG (see
[SEQ](#9-seq)).

---

## 13. Songs

![The PRESETS list showing ACID-11 to GRV-01 with ACID-13 chosen (G MINOR, 135) and ACID-14 under it (G MINOR, 136), and over the rows ACID-15 to GRV-01 a dark panel that starts right after their names, so the names still show: on its left a map with a square ring in the middle, grey dots gathered to the right of it and an orange line from the ring down and to the right to a bright dot, then two columns of meters: TEMPO with a bar to the right, BUSY and DRIVE with short bars to the right, and KEY with three of its seven cells lit; SWING with a full bar to the left, SPACE and LOW with bars to the left, and PARTS with five of its seven cells lit, and under the list ANY KEY: LOAD](img/screen-presets.png "PRESETS")

### PRESETS

**PRESETS** chooses a song: USER-1 to USER-8 are your saved songs, then come 16 songs for each style (MIN-01 to MIN-16,
and so on). The quiet come first: the styles go MINIMAL, DEEP, HYPNOTIC, ACID, HARD GROOVE, INDUSTRIAL, and within each
the songs go from the quietest to the busiest.

Turn it and the page lists your choice and the songs either side of it, each with its key and tempo. The song playing is
orange, and the mark at the right shows where you are in the whole list.

Under the list a line says ANY KEY: LOAD. Press any key, white or black, while the list shows, and the song you chose is
taken. That key does nothing else: no note, no cue, no step.

Anything else closes the list and takes nothing: any button (HOME and SAVE too), or any knob but PRESETS. That button or
knob does nothing else: the page stays as it was and no value changes.

Leave the list alone for about five seconds and it closes by itself, taking nothing. Either way the song playing goes
on, and PRESETS is back where it was.

While the music plays, the song comes in from the next phrase, a part at a time. Until it begins, its name shows dim
after a `>` in the header.

A song chosen while another is coming in waits for that one to finish, then for the next phrase (until then, dim as a
third name in the header); HOME cancels it then, and opens HOME.

Turn PRESETS again while a taken song is still waiting to come in, and the list shows again. Press a key and your new
choice takes the waiting song's place; close the list without a key and the waiting song goes on waiting.

While the music is stopped, the song is loaded at once. The song you had is replaced, but not lost: turn PRESETS left of
USER-1 to BACK and take it, and it comes back as you left it.

BACK keeps only the last song replaced, and only until you switch off, so save what you want to keep.

An empty USER slot shows NEW SONG. Take it and you get an empty song with the sounds of the style that plays: only the
kick, on every beat. Write your own from there.

### Comparing songs

While the list shows, a small panel sits over the right part of three of its rows, leaving the song you have chosen and
the one after it clear. The songs' names stay visible; only their key and tempo are hidden. It compares the chosen song
with the one playing, as a rough guide to how far the change goes.

On the left is a map. The ring in the middle is the song playing, and the grey dots are the other songs.

Further right means hotter: busier, more driven and faster. Further up means more echo and reverb, and more of the song
in LOW, LOOP and STAB rather than the drums. The chosen song is the bright dot, with a line to it from the ring.

The map zooms to the chosen song: choose one close to the song playing and it zooms in, spreading out the songs around
them; choose a distant one and it zooms out until the whole set fits. Songs beyond the edge are not drawn. The further
it zooms out, the bigger the change.

The dot and the zoom glide as you turn, and when the song playing changes, the whole map glides until the new song is in
the middle.

On the right are eight meters, in two columns of four.

- **TEMPO, BUSY and DRIVE.** In the left column, each has a mark in the middle. The bar grows to the right when the
  chosen song is faster, busier or more driven, and to the left when it is slower, calmer or cleaner. TEMPO measures
  from the tempo in the header.
- **KEY.** It has seven cells, and each lit cell is a note in the chosen song's scale that the playing song's scale
  does not have. None lit means the same notes; many lit means a distant key.
- **SWING, SPACE and LOW.** In the right column, these also have a mark in the middle. The bar grows to the right when
  the chosen song swings more, has more echo and reverb, or plays more notes in the LOW part, and to the left when it
  is straighter, drier, or plays fewer.
- **PARTS.** It has seven cells, like KEY: each lit cell is a part that starts or stops playing when you change to the
  chosen song. None lit means the same parts play; all seven lit means seven or more change.
- **A full bar** is a big jump.
- **An empty USER slot** shows no dot and empty meters.
- **BACK** is compared like any other song.

### SAVE

**SAVE** on any page but GLO opens the SAVE list: the eight USER slots, each with its song's style, key and tempo, or
EMPTY. The song playing is orange, and SAVE stays lit while the list shows. It opens on the slot the song playing was
saved in, if it is one of yours.

Otherwise it opens on the first empty slot, or on USER-1 if all eight are full. Turn PRESETS to choose the slot; no song
is taken while the list shows.

The header says SAVE TO and the slot, or OVERWRITE and the slot when it holds a song, and under the list a line says
what SAVE does there: SAVE HERE, or OVERWRITE and HOLD SAVE: CLEAR.

Press SAVE again and the song as it plays is saved in that slot, written over what was there, and is then called by it
(USER-1 to USER-8). Keep SAVE held for a moment while the list shows, and that slot is cleared. The song playing goes
on; save it again to keep it.

Anything else only closes the list and saves nothing: another button (HOME too), a key, or any knob but PRESETS. It does
nothing else. Leave the list alone for about five seconds and it closes too, saving nothing.

SAVE on GLO keeps the settings (see [GLO](#14-glo)).

---

## 14. GLO

![The GLO page (GLOBAL on the screen): LOAD 0%, PEAK 0% and MAX 0%, 2 CORES and 0 XRUN, the load of each track and of the bus, under them the last minute of the load, low and flat, and the knobs Tempo 133.0, BPM AUTO, Lights LOW and Swing 39](img/screen-glo.png "GLO")

- **K1 TEMPO.** The tempo, 60 to 180 beats per minute, in steps of 0.1. Turn it quickly to move it further with each
  notch.

  In FLOW and AUTO, while one song blends into the next, the tempo glides to the new song's (with BPM on AUTO). When you
  take a song from PRESETS while the music plays, the tempo stays as it is until the new song begins to blend in, then
  glides to that song's over the blend (about half a minute).

  In MANUAL the tempo stays as it is, and the new song plays at the tempo already playing; turn TEMPO to change it.
  While the music is stopped, the song's tempo is set at once.

  Turn TEMPO while the tempo glides and the whole glide moves with it: the tempo and the tempo it is going to both move
  by the amount you turned. Turn it down by 2 during a glide towards 137, and the glide goes on towards 135; the new
  song then plays at 135. The same goes for the tempo easing down at the end of an AUTO PLAY set.
- **K2 BPM.** AUTO or HOLD. On AUTO each song brings its own tempo: TEMPO moves it until the next song comes in, from
  PRESETS, NEXT or AUTO PLAY, and then it goes to that song's.

  On HOLD only TEMPO moves it: every song that comes in plays at the tempo you set, so you can take a set on slower or
  faster than its songs. Turned back to AUTO, the tempo stays as it is until the next song comes in.

  The FM-1 always starts on AUTO. While it is on HOLD, a small padlock shows left of the tempo in the header.
- **K3 LIGHTS.** How brightly the buttons glow: OFF, LOW or HIGH.
- **K4 SWING.** The swing of the song.

LOAD and PEAK show how hard the FM-1 is working to make the sound, in all and for each track. MAX is the highest PEAK
since you last pressed PLAY/STOP, on whatever page you were, so you can play on other pages and read it here afterwards.

If they near 90%, the sound may break up. When it comes that close, a `!` shows in the header for a few seconds, on
every page, and this page counts the times over its graph (BLOCKS OVER 90%).

XRUN counts the times the sound did break.

Under the tracks is the last minute, the newest second at the right: a bar for each second's LOAD and a mark over it
for its PEAK (orange; above 90%, bright), with a dotted line at 90%.

SAVE on this page keeps the settings: the mode, the AUTO settings, the arc (see [AUTO ARC](#8-auto-arc)), the knobs of
HOME (SPACE and DRIVE) and the FX pages (DELAY, REVERB and MASTER), the lights, and the song to start with: the one
PRESETS shows when you press SAVE.

ENERGY is not kept: it is back at 0 at every start.

Keep SAVE held on this page for a moment, and the settings go back to how a new FM-1 has them, now and at the next
start: the mode FLOW, the AUTO settings, the arc (a drawn arc is forgotten), SPACE and DRIVE, the knobs of DELAY, REVERB
and MASTER, LIGHTS LOW, and the song to start with MIN-01.

The song playing and your saved songs stay as they are. ENERGY is not touched.

---

## 15. Backup

Walzwerk can keep everything it saves on a computer: the eight USER slots and the settings saved on GLO. Connect the
FM-1 by USB and, in Walzwerk's folder, run `python3 tools/wz_backup.py backup FILE` (it needs what `./install.sh`
needs).

The music can go on playing. While the backup is being taken, SAVE saves nothing and the header says USB BACKUP and SAVE
AGAIN SOON; save again a moment later.

To put a backup back, stop the music and run `python3 tools/wz_backup.py restore FILE`. The FM-1 asks RESTORE FROM USB?
on its screen: press SEL, and all eight USER slots and the settings become the backup's (a slot that was empty in the
backup is emptied); press HOME, or neither for a minute, and nothing changes.

The song playing stays as it is. If the music is playing, the FM-1 says STOP FIRST and nothing changes.

`python3 tools/wz_backup.py info FILE` lists what a backup holds, slot by slot. `copy` puts one USER slot of a backup
into another backup (run the tool without arguments to see how).

---

## 16. The screen on a computer

Walzwerk can show the FM-1's screen on a computer, for showing it to others, such as in a demo. Connect the FM-1 by USB
and, in Walzwerk's folder, run `./mirror.sh`. It opens a page in Chrome or Edge (Safari can't be used).

Press Connect on the page. The screen and the panel then show live: the buttons and keys light up as they do on the
FM-1.

The music plays as usual. The screen is sent after the music, so when the screen is very busy, the picture can lag a
moment behind. Refresh on the page asks for the whole screen again. Save PNG saves the screen as a picture.

To end, close the page and press Ctrl-C where you ran `./mirror.sh`.

---

## 17. Licence

Walzwerk is GPL-3.0-only. It is built on fm1-base and felucca-bsp, which come from Felucca by Leo Kuroshita, Hügelton
Instruments, and it was started from fm1-base's template by Charles Vestal.

M-VAVE and FM-1 are trademarks of their owners. Walzwerk is not affiliated with M-VAVE.
