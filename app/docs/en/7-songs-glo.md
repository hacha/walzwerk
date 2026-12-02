# Walzwerk — Songs and GLO

[Contents](../MANUAL.md) · Previous: [ARP](6-arp.md) · [日本語](../ja/7-songs-glo.md)

## Songs

**PRESETS** chooses a song: U1 to U8 are your saved songs, then come 16 songs for each style (MIN-01 to MIN-16, and so
on). The quiet come first: the styles go MINIMAL, DEEP, HYPNOTIC, ACID, HARD GROOVE, INDUSTRIAL, and within each the
songs go from the quietest to the busiest. Turn it, and a moment after you stop, the song is taken. While you turn it,
the page lists your choice and the songs either side of it, each with its key and tempo. The song playing is orange, and
the mark at the right shows where you are in the whole list. Press HOME while the list shows and nothing is taken: the
song playing goes on, and HOME opens. That is how you take back a turn made by mistake. While the music plays, the song
comes in from the next phrase, a part at a time. Until it begins, its name shows dim after a `>` in the header; turn
PRESETS again meanwhile and your new choice takes its place. A song chosen while another is coming in waits for that one
to finish, then for the next phrase (until then, dim as a third name in the header); HOME cancels it then too. While the
music is stopped, the song is loaded at once. The song you had is replaced, but not lost: turn PRESETS left of U1 to
BACK and take it, and it comes back as you left it. BACK keeps only the last song replaced, and only until you switch
off, so save what you want to keep.

An empty U slot shows NEW SONG. Take it and you get an empty song with the sounds of the style that plays: only the kick,
on every beat. Write your own from there.

**SAVE** on any page but GLO saves the song as it plays into the U slot that PRESETS shows, and the song is then called
by its slot (U1 to U8). If PRESETS shows a style song, it goes into the first empty U slot. If all eight are full, SAVE
says so and saves nothing: choose the slot to write over with PRESETS and press SAVE while the list shows. SAVE on GLO
keeps the settings (see GLO below).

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

---

## Licence

Walzwerk is GPL-3.0-only. It is built on fm1-base and felucca-bsp, which come from Felucca by Leo Kuroshita, Hügelton
Instruments, and it was started from fm1-base's template by Charles Vestal.

M-VAVE and FM-1 are trademarks of their owners. Walzwerk is not affiliated with M-VAVE.

---

[Contents](../MANUAL.md) · Previous: [ARP](6-arp.md) · [日本語](../ja/7-songs-glo.md)
