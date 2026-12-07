# Walzwerk — Songs and GLO

[Contents](../MANUAL.md) · Previous: [ARP](6-arp.md) · [日本語](../ja/7-songs-glo.md)

## Songs

**PRESETS** chooses a song: USER-1 to USER-8 are your saved songs, then come 16 songs for each style (MIN-01 to MIN-16,
and so on). The quiet come first: the styles go MINIMAL, DEEP, HYPNOTIC, ACID, HARD GROOVE, INDUSTRIAL, and within each
the songs go from the quietest to the busiest. Turn it and the page lists your choice and the songs either side of it,
each with its key and tempo. The song playing is orange, and the mark at the right shows where you are in the whole
list. Under the list a line says ANY KEY: LOAD. Press any key, white or black, while the list shows, and the song you
chose is taken. That key does nothing else: no note, no cue, no step. While the music plays, the song comes in from the
next phrase, a part at a time. Until it begins, its name shows dim after a `>` in the header. A song chosen while
another is coming in waits for that one to finish, then for the next phrase (until then, dim as a third name in the
header); HOME cancels it then, and opens HOME.

Anything else closes the list and takes nothing: any button (HOME and SAVE too), or any knob but PRESETS. That button or
knob does nothing else: the page stays as it was and no value changes. Leave the list alone for about five seconds and
it closes by itself, taking nothing. Either way the song playing goes on, and PRESETS is back where it was.

While the list shows, a small panel sits over the right part of three of its rows, leaving the song you have chosen
and the one after it clear. The songs' names stay visible; only their key and tempo are hidden. It compares the chosen
song with the one playing, as a rough guide to how far the change goes. On the left is a map. The ring in the middle is
the song playing, and the grey dots are the other songs. Further right means hotter: busier, more driven and faster.
Further up means more echo and reverb, and more of the song in LOW, LOOP and STAB rather than the drums. The chosen
song is the bright dot, with a line to it from the ring. The map zooms to the chosen song: choose one close to the song
playing and it zooms in, spreading out the songs around them; choose a distant one and it zooms out until the whole set
fits. Songs beyond the edge are not drawn. The further it zooms out, the bigger the change. The dot and the zoom glide
as you turn, and when the song playing changes, the whole map glides until the new song is in the middle.

On the right are eight meters, in two columns of four. In the left column, TEMPO, BUSY and DRIVE each have a mark in the
middle. The bar grows to the right when the chosen song is faster, busier or more driven, and to the left when it is
slower, calmer or cleaner. TEMPO measures from the tempo in the header. KEY has seven cells, and each lit cell is a note
in the chosen song's scale that the playing song's scale does not have. None lit means the same notes; many lit means a
distant key. In the right column, SWING, SPACE and LOW also have a mark in the middle. The bar grows to the right when
the chosen song swings more, has more echo and reverb, or plays more notes in the LOW part, and to the left when it is
straighter, drier, or plays fewer. PARTS has seven cells, like KEY: each lit cell is a part that starts or stops playing
when you change to the chosen song. None lit means the same parts play; all seven lit means seven or more change. A full
bar is a big jump. An empty USER slot shows no dot and empty meters. BACK is compared like any other song.

![The PRESETS list showing ACID-11 to GRV-01 with ACID-13 chosen (G MINOR, 135) and ACID-14 under it (G MINOR, 136), and over the rows ACID-15 to GRV-01 a dark panel that starts right after their names, so the names still show: on its left a map with a square ring in the middle, grey dots gathered to the right of it and an orange line from the ring down and to the right to a bright dot, then two columns of meters: TEMPO with a bar to the right, BUSY and DRIVE with short bars to the right, and KEY with three of its seven cells lit; SWING with a full bar to the left, SPACE and LOW with bars to the left, and PARTS with five of its seven cells lit, and under the list ANY KEY: LOAD](../img/screen-presets.png "PRESETS")

Turn PRESETS again while a taken song is still waiting to come in, and the list shows again. Press a key and your new
choice takes the waiting song's place; close the list without a key and the waiting song goes on waiting.

While the music is stopped, the song is loaded at once. The song you had is replaced, but not lost: turn PRESETS left of
USER-1 to BACK and take it, and it comes back as you left it. BACK keeps only the last song replaced, and only until you
switch off, so save what you want to keep.

An empty USER slot shows NEW SONG. Take it and you get an empty song with the sounds of the style that plays: only the
kick, on every beat. Write your own from there.

**SAVE** on any page but GLO opens the SAVE list: the eight USER slots, each with its song's style, key and tempo, or
EMPTY. The song playing is orange, and SAVE stays lit while the list shows. It opens on the slot the song playing was
saved in, if it is one of yours. Otherwise it opens on the first empty slot, or on USER-1 if all eight are full. Turn
PRESETS to choose the slot; no song is taken while the list shows. The header says SAVE TO and the slot, or OVERWRITE
and the slot when it holds a song, and under the list a line says what SAVE does there: SAVE HERE, or OVERWRITE and HOLD
SAVE: CLEAR.

Press SAVE again and the song as it plays is saved in that slot, written over what was there, and is then called by it
(USER-1 to USER-8). Keep SAVE held for a moment while the list shows, and that slot is cleared. The song playing
goes on; save it again to keep it. Anything else only closes the list and saves nothing: another button (HOME too), a
key, or any knob but PRESETS. It does nothing else. Leave the list alone for about five seconds and it closes too,
saving nothing.

SAVE on GLO keeps the settings (see GLO below).

---

## GLO

![The GLO page (GLOBAL on the screen): LOAD 0%, PEAK 0% and MAX 0%, 2 CORES and 0 XRUN, the load of each track and of the bus, under them the last minute of the load, low and flat, and the knobs Tempo 133.0, BPM AUTO, Lights LOW and Swing 39](../img/screen-glo.png "GLO")

- **K1 TEMPO.** The tempo, 60 to 180 beats per minute, in steps of 0.1. Turn it quickly to move it further with each
  notch. In FLOW and AUTO, while one song blends into the next, the tempo glides to the new song's (with BPM on AUTO).
  When you take a song from PRESETS while the music plays, the tempo stays as it is until the new song begins to blend
  in, then glides to that song's over the blend (about half a minute). In MANUAL the tempo stays as it is, and the new
  song plays at the tempo already playing; turn TEMPO to change it. While the music is stopped, the song's tempo is set
  at once. Turn TEMPO while the tempo glides and the whole glide moves with it: the tempo and the tempo it is going to
  both move by the amount you turned. Turn it down by 2 during a glide towards 137, and the glide goes on towards 135;
  the new song then plays at 135. The same goes for the tempo easing down at the end of an AUTO PLAY set.
- **K2 BPM.** AUTO or HOLD. On AUTO each song brings its own tempo: TEMPO moves it until the next song comes in, from
  PRESETS, NEXT or AUTO PLAY, and then it goes to that song's. On HOLD only TEMPO moves it: every song that comes in
  plays at the tempo you set, so you can take a set on slower or faster than its songs. Turned back to AUTO, the tempo
  stays as it is until the next song comes in. The FM-1 always starts on AUTO. While it is on HOLD, a small padlock
  shows left of the tempo in the header.
- **K3 LIGHTS.** How brightly the buttons glow: OFF, LOW or HIGH.
- **K4 SWING.** The swing of the song.

LOAD and PEAK show how hard the FM-1 is working to make the sound, in all and for each track. MAX is the highest PEAK
since you last pressed PLAY, on whatever page you were, so you can play on other pages and read it here afterwards. If
they near 90%, the sound may break up. When it comes that close, a `!` shows in the header for a few seconds, on every
page, and this page counts the times over its graph (BLOCKS OVER 90%). XRUN counts the times the sound did break.

Under the tracks is the last minute, the newest second at the right: a bar for each second's LOAD and a mark over it
for its PEAK (orange; above 90%, bright), with a dotted line at 90%.

SAVE on this page keeps the settings: the mode, the AUTO settings, the arc (see [AUTO ARC](2-home.md)), the knobs of HOME
(SPACE and DRIVE) and the FX pages (DELAY, REVERB and MASTER), the lights, and the song to start with: the one PRESETS shows when you press SAVE. ENERGY is not kept: it is
back at 0 at every start.

Keep SAVE held on this page for a moment, and the settings go back to how a new FM-1 has them, now and at the
next start: the mode FLOW, the AUTO settings, the arc (a drawn arc is forgotten), SPACE and DRIVE, the knobs of DELAY,
REVERB and MASTER, LIGHTS LOW, and the song to start with MIN-01. The song playing and your saved songs stay as they
are. ENERGY is not touched.

---

## Backup

Walzwerk can keep everything it saves on a computer: the eight USER slots and the settings saved on GLO. Connect the
FM-1 by USB and, in Walzwerk's folder, run `python3 tools/wz_backup.py backup FILE` (it needs what `./install.sh`
needs). The music can go on playing. While the backup is being taken, SAVE saves nothing and the header says USB BACKUP
and SAVE AGAIN SOON; save again a moment later.

To put a backup back, stop the music and run `python3 tools/wz_backup.py restore FILE`. The FM-1 asks RESTORE FROM USB?
on its screen: press SEL, and all eight USER slots and the settings become the backup's (a slot that was empty in the
backup is emptied); press HOME, and nothing changes. The song playing stays as it is. If the music is playing, the FM-1
says STOP FIRST and nothing changes.

`python3 tools/wz_backup.py info FILE` lists what a backup holds, slot by slot. `copy` puts one USER slot of a backup
into another backup (run the tool without arguments to see how).

---

## The screen on a computer

Walzwerk can show the FM-1's screen on a computer, for showing it to others, such as in a demo. Connect the FM-1 by USB
and, in Walzwerk's folder, run `./mirror.sh`. It opens a page in Chrome or Edge (Safari can't be used). Press Connect on
the page. The screen and the panel then show live: the buttons and keys light up as they do on the FM-1.

The music plays as usual. The screen is sent after the music, so when the screen is very busy, the picture can lag a
moment behind. Refresh on the page asks for the whole screen again. Save PNG saves the screen as a picture.

To end, close the page and press Ctrl-C where you ran `./mirror.sh`.

---

## Licence

Walzwerk is GPL-3.0-only. It is built on fm1-base and felucca-bsp, which come from Felucca by Leo Kuroshita, Hügelton
Instruments, and it was started from fm1-base's template by Charles Vestal.

M-VAVE and FM-1 are trademarks of their owners. Walzwerk is not affiliated with M-VAVE.

---

[Contents](../MANUAL.md) · Previous: [ARP](6-arp.md) · [日本語](../ja/7-songs-glo.md)
