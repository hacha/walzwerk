# Walzwerk — Getting started

[Contents](../MANUAL.md) · Next: [HOME](2-home.md) · [日本語](../ja/1-start.md)

## Install

This is a development build. Build it from the source and write it to the FM-1: connect the FM-1 by USB and run
`./build.sh`, then `./install.sh`.

Walzwerk keeps only its own settings and songs. It doesn't read what the stock firmware saved, and that may not be there
when you go back to it, so back it up first.

To keep your own songs and settings on a computer, or to move them to another FM-1, see [Backup](7-songs-glo.md).

You install it at your own risk. To go back to the stock firmware, use M-VAVE's own firmware file through fm1-base's
installer.

---

## Starting up

Switch the FM-1 on, and press PLAY to start or stop the music.

![The start-up screen: WALZWERK in orange letters at the top, two steel rolls with a glowing strip running out between them, sparks, and TECHNO below](../img/screen-start.png "Starting up")

When it starts, Walzwerk shows its name for a moment: two steel rolls pressing a glowing strip. Press any key or button,
or turn any knob, to go straight on: that touch only ends it.

The first song is the first MINIMAL song, the quietest of them all (see Tracks and styles below), or the one you saved as the song to start with (see [GLO](7-songs-glo.md)).

Three ways to begin:

- **Listen.** Press PLAY. In FLOW, the mode it starts in unless you saved another on GLO (see [HOME and the modes](2-home.md)), the hands arrange the song as it plays. Turn PRESETS for
  another song, or press the white key 4 (NEXT) on HOME for a new one like it.
- **A set.** On HOME, turn K4 to AUTO and press PLAY. Songs follow one another until the set ends (see [AUTO PLAY](2-home.md)).
- **Your own.** Turn PRESETS to an empty USER slot (NEW SONG) and press a key: only the kick plays. Pick a track with
  a black key, press SEQ (see [Writing a pattern](3-seq.md)), and switch steps on with the white keys. Turn K4 on HOME
  to MANUAL if you want everything to play as you wrote it. Press SAVE to choose a USER slot to keep the song in.

---

## The screen

1. **The header.** The name of the song: a style prefix (HYP-, DEEP-, GRV-, IND-, ACID-, MIN-) and the song's place
   among that style's presets (HYP-09 is the ninth HYPNOTIC song in PRESETS), or, for a song NEXT or AUTO PLAY has
   just made, N and how many such songs have been made since power-on (HYP-N3 is the third), or USER-1 to USER-8 for
   your own.
   While a next song is lined up, it also shows `>` and that song's name in small type: dim while it waits for the
   phrase's end, bright and blinking with the beat once it is being blended in (see [AUTO PLAY](2-home.md) and
   [Songs](7-songs-glo.md)). At the right, the mode (see [HOME and the modes](2-home.md)) and the tempo in beats per
   minute; a small padlock just left of the tempo means GLO's BPM is on HOLD (see [Songs](7-songs-glo.md)). While the
   tempo glides to another tempo, a small orange arrow (up when it rises, down when it falls) and the tempo it is going
   to, in small orange figures, show right after the tempo (127 ▲137, say) and disappear when the tempo arrives. At the
   far right, after that, a small battery shows how much charge is left in four steps: three cells, two, one in orange,
   or an empty orange case. When the FM-1 is powered over USB, the battery's tip lights orange. While REC
   is recording, REC shows in place of the mode (see [REC](3-seq.md)). For a moment after you do something, a short
   message takes the header's place. While the music plays, the line under the header shows the phrase (see [HOME and
   the modes](2-home.md)), a segment a bar: the bars gone by in ember, the one playing in orange. When the next song
   comes in at the end of this phrase, a mark stands at the line's right end; when you have held PLAY to stop there, a
   small square. During an AUTO PLAY set, a thin line along the very top of the screen, on every page, shows how far the
   set has gone: orange up to now, dim for the rest, with a small gap where each song came in (with LENGTH at ENDLESS,
   how far into the current hour).
2. **The page.** What each page shows is described in its own section.
3. **The page bar.** The name of the page, and small squares for the pages of that button, with the shown one lit. On
   SEQ's and ARP's pages, the steps the window shows (1-16); on EDIT, ENV, LFO and MIX, while SELECT has chosen a step,
   STEP and its number (see [Shaping the sound](4-sound.md)). While REC is waiting or recording, a square that blinks or
   stays lit (see [REC](3-seq.md)). At the right, the selected track (not on AUTO, AUTO ARC, the FX pages and GLO).
4. **The knobs.** The name and the value of K1 to K4. A value turns white while you turn it.

The lanes of HOME are the heart of the screen: one lane for each of the eleven tracks, each with its steps from the
first, sixteen at a time. A track longer than sixteen shows the sixteen it is playing. A shorter one ends where its
slots end, with nothing after them, and goes round on its own. Each step has a dark slot, the first of each beat a little
lighter, and the one playing lighter still; a step with no hit is darker still; a step that sounds is a tile on it, brighter as it is louder. A step glows
white-hot in an orange ring as it sounds, and the one before it cools to ember. A track longer than sixteen has a short
line for each sixteen between its name and its steps: the sixteen it shows has a long one. The selected track has
a thin frame. A track that is out (you muted it, or the hands
left it out of the arrangement) has its name dimmed and its tiles faint.
A thin reddish grey line along the bottom of a lane means the track is playing thin, its low end cut away: the longer the
line, the thinner, and it shrinks as the track opens up again. It shows when the hands bring a part back into the
arrangement, and while the next song is blended in: a part about to go thins out first, and the new one comes in thin
and opens. The kick and the bass change straight over, so they have no line then.

![HOME during a break (see HOME and the modes): the names KICK and LOW are dimmed and their tiles faint, LOW is the selected track, and the other lanes go on](../img/screen-home_break.png "HOME, in a break")

---

## Controls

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
| SELECT | Moves along the selected track: the step on STEP and the LOCK pages, the window of 16 steps on TRIG and on ARP's pages (see [SEQ](3-seq.md)). The window follows the step. On AUTO ARC it chooses the column (see [AUTO ARC](2-home.md)). On EDIT, ENV, LFO and MIX it chooses a step, for the knobs to give it its own value (see [Shaping the sound](4-sound.md)). |
| ALGORITHM | Picks the track, on every page. |
| PRESETS | Shows the songs; press any key to take the one chosen. Anything else closes the list and takes nothing (see [Songs](7-songs-glo.md)). |
| K1 to K4 | The four knobs of the page that is shown. |
| OCT- · OCT+ | The previous (OCT-) or the next (OCT+) page of the button, on every page: on SEQ, for instance, they go round TRIG, STEP and the LOCK pages. After the last page comes the first again, and before the first, the last. They do nothing on a button with one page. |
| White keys | Their job depends on the page (see the pages). On TRIG, EDIT, ENV, LFO, MIX and ARP's pages they switch the window's steps on and off. |
| Black keys | Pick the track: KICK to ATMOS, from left to right. On MIX, the chosen track's key mutes and unmutes it (see [MIX](4-sound.md)). On the FX pages they mute and unmute the tracks instead, and ALGORITHM picks the track (see [FX](5-fx.md)). |
| SAVE | Opens the SAVE list to keep the song; on GLO, keeps the settings (see [Songs](7-songs-glo.md)). |
| REC | Writes what you turn into a track (see [REC](3-seq.md)). |
| PLAY | Plays or stops. It stops at the next beat: what is sounding fades away and the delay and the reverb ring on. While it waits, the PLAY light flickers; press PLAY again to stop at once. Hold PLAY for a moment while it plays, and it stops where the phrase ends instead (the line under the header): the PLAY light blinks with the beats, and a square marks the end of the line. Hold PLAY again, or ask for something else meanwhile (a cue on HOME, a song from PRESETS, another mode), and the music plays on; tap PLAY and it stops at the next beat. |

A value with many places (a sound's value, the songs in PRESETS, SEED, a step along the track) moves one place a notch
when you turn slowly, and further with each notch the faster you spin. A value that is a choice, and the tempo, always
move one place a notch.

No button needs to be held with another, except to keep an effect on (see [FX](5-fx.md)).

---

## Tracks and styles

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

[Contents](../MANUAL.md) · Next: [HOME](2-home.md) · [日本語](../ja/1-start.md)
