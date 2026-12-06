# Walzwerk — HOME

[Contents](../MANUAL.md) · Previous: [Getting started](1-start.md) · Next: [SEQ](3-seq.md) · [日本語](../ja/2-home.md)

## HOME and the modes

HOME has the lanes and four knobs.

- **K1 ENERGY.** How much of the song plays. In the middle it shows 0; turned left it shows -1 to -50, turned right +1
  to +50. In FLOW and AUTO, turned up, the parts that wait for more energy come in sooner and more of the song plays;
  turned down, they drop out and the song thins. It answers from the next bar. In MANUAL, turned down, the tracks that
  need more energy fall silent, more of them the further you turn (the kick always stays); a track you have just
  edited keeps playing. Turned up does nothing in MANUAL. ENERGY is not kept: it is back at 0 every time the FM-1
  starts.
- **K2 SPACE.** How much delay and reverb the mix has, 0 to 100 (default 50). At 0 the mix is dry: no delay or reverb
  comes back. Up to 50 the delay and the reverb come back more and more, as each track sends them. Past 50, every track
  except the kick and the bass also sends more into them, so even dry parts get some room; at 100 the mix is very wet.
- **K3 DRIVE.** How hard the drums are driven, 0 to 100 (default 30). Past 30 the whole mix (the kick and the synths
  too) is driven as well, more and more as you turn, denser and rougher, without getting louder.
- **K4 MODE.** MANUAL, FLOW or AUTO.

While you turn SPACE or DRIVE, and for a moment after, the lanes give way to a picture of what it does. For SPACE it
is a hit and what comes back of it: the delay's repeats (as FEEDBACK on DELAY makes them) and the reverb's tail (as SIZE on REVERB
makes it), as high as SPACE lets them, with the DELAY and REVERB bars of FX under it. For DRIVE it is the curve the mix
goes through and a loud wave flattened by it.

The filter for the whole mix is on MASTER (see [MASTER](5-fx.md)).

### The three modes

- **MANUAL.** Everything plays as written. Nothing is changed for you. A song taken from PRESETS plays at the tempo
  already playing. If you switch to MANUAL from FLOW or AUTO while playing, the tracks the hands had taken out stay out,
  shown as muted, and you bring each back yourself with its black key on the [FX](5-fx.md) pages (on MIX, the selected
  track's key). Switch back to FLOW or AUTO and those tracks are the hands' again; a track you muted yourself stays
  muted.
- **FLOW** (the default). The hands arrange the song. From PLAY it starts with the kick and the hats (and the
  atmosphere, in HYPNOTIC and DEEP songs), the bass joining after a phrase. Parts come in and drop out with the
  phrases, there are breaks, there are fills before a new phrase, and now and then an effect. Other phrases are marked
  now and then too: a fill, the kick or the hats left out for the last beat, a part opening up, or a chord thrown into
  the delay (not while one song blends into the next). HYPNOTIC and MINIMAL songs mark them seldom and lightly, HARD
  GROOVE and INDUSTRIAL ones most often. At the end of every 32 bars (four phrases) the hands now and then make a
  bigger change over the section's last two bars: the kick and the bass drop out for the last bar while a RISER climbs
  and a fill leads back in; or everything but the kick, the bass and the atmosphere falls silent; or the kick and the
  bass fall away for the last bar into the reverb's WASH, and a chord is thrown into the delay on the last beat; or a
  part opens up under the RISER (in ACID songs the acid line) and snaps shut as the next section begins. After it,
  one part that was out comes in and one that was playing drops out for the next 32 bars. This does not happen in a
  song's intro or outro, around a break, while one song blends into the next, or at the end of an AUTO set. MINIMAL
  songs do it least, HYPNOTIC and DEEP seldom, ACID more, HARD GROOVE and INDUSTRIAL most; HYPNOTIC and MINIMAL mostly
  strip down, DEEP mostly washes, HARD GROOVE and INDUSTRIAL mostly drop out, ACID mostly opens the line. A phrase is
  eight bars, counted from the song's start (the line under the header shows it). When the song has played through,
  it goes round again.
- **AUTO.** AUTO PLAY, a DJ-like set of songs (see AUTO PLAY below).

If you edit a track while the hands play, it comes in from the next bar, and the hands leave it alone for a while
(16 bars).

### The white keys

On HOME the white keys 1 to 4 are:

| Key | What it does |
| --- | --- |
| 1 FILL | A fill at the end of the bar. |
| 2 BREAK | At the start of the next four bars the kick and the bass go, and in FLOW and AUTO so do the parts that need more energy. It ends by itself after a few phrases, or with DROP. |
| 3 DROP | At the start of the next four bars everything comes back at full strength. |
| 4 NEXT | A new song like this one, blended in (the one it replaces stays as PRESETS' BACK, see [Songs](7-songs-glo.md)). In AUTO, the next song of the set, now. |

The other white keys do nothing on HOME.

In MANUAL, BREAK and DROP work at the start of the next bar instead, and a break lasts until you press DROP. MANUAL's
phrase is four bars, counted from PLAY: a next song (PRESETS, NEXT) comes in from the next phrase.

---

## AUTO PLAY

AUTO PLAY is a DJ-like set. Press HOME again to reach the AUTO page. To start a set, turn MODE (K4, on HOME or on AUTO) to AUTO while the music plays, or set AUTO and press PLAY. The set begins at that point. Turn MODE to anything else and the set ends; the music keeps playing in that mode. PLAY stops the set too, and the next PLAY starts a new one.

![The AUTO page during a set: the header GRV-N4, AUTO and 133; the top line SONG 5 HARD GROOVE and 24:00 / 60:00; sixteen columns rising to a peak about two thirds along and then falling, those already played glowing orange and a line at now; under them a strip with a mark where each of the five songs began, the fifth in orange, and 0:00 and 60:00 at the ends; the knobs Length 60 MIN, Seed NEW 585, Hands 50 and Mode AUTO](../img/screen-auto.png "AUTO")

The top line is the same as on AUTO ARC: the song's number in the set and its style (while it blends into the next, SONG
1 > 2 and the next one's style), and on the right the time played and the length of the set (12:34 / 60:00, say; with
ENDLESS, the time with hours, 1:23:45, and no length). Then come the set's arc, the same sixteen columns as on AUTO ARC,
those already played lit and a line at now, and under the columns a strip with a mark where each song of the set began,
the one playing in orange. On every page, a thin line along the very top of the screen shows how far the set has gone
(see [The screen](1-start.md)).

- **K1 LENGTH.** The set lasts 30 MIN, 45 MIN, 60 MIN, 90 MIN or 120 MIN, or goes on without end (ENDLESS). It works
  while a set plays, too: the change takes effect at once, and the arc is stretched or squeezed from where the set is
  to the new end. If you turn it shorter than the time already played, the song playing becomes the last one and plays
  out. Turned to ENDLESS, the set simply goes on.
- **K2 SEED.** NEW plays a different set each time; while it plays, the knob shows its number (NEW 27, say). A number
  plays the same set again, if it starts from the same song. It counts from the next set you start.
- **K3 HANDS.** How often the hands play effects, mark phrases and make the bigger change every 32 bars (see FLOW
  above) in FLOW and AUTO, 0 to 100 (default 50; at 0 they do none of them). See [FX](5-fx.md).
- **K4 MODE.** As on HOME.

The columns are the set's arc: how its energy rises and falls over its length. You draw it yourself on the next page
(see AUTO ARC below). With ENDLESS, the arc goes round once an hour, and the strip shows the songs of the hour playing
now.

Songs follow one another. Each is blended into the next a part at a time over about a minute and a half (into a hard
groove or industrial song, sometimes in half that): hats first, then the percussion, the lines and chords, and last the
bass and the kick together, after a bar with the lows cut (in a song with no LOW, as some acid
songs are, the line is the bass: it changes over with them, so two basses never play at once). The tempo rises through the set and eases at the end (unless BPM on GLO holds it). The
styles move from deep and hypnotic (now and then minimal) towards hard groove and industrial, and back, with an acid
song now and then in the middle or at the peak. The last song plays out, thinning to
the kick (with the hats or the atmosphere, in some songs), and the set stops.

NEXT on HOME takes the next song of the set at once (see HOME and the modes above).

---

## AUTO ARC

![The AUTO ARC page during a set: the header HYP-N4, AUTO and 132; the top line SONG 5 HYPNOTIC and 21:33 / 60:00; sixteen columns rising to a peak about two thirds along and then falling, the columns already played glowing orange and a line at now, the twelfth column chosen in orange, a line running through the tops; under them the strip of the set's songs, 41:15 - 45:00 and 0:00 and 60:00 at the ends; the knobs Shape ARC, Height 80 and Mode AUTO](../img/screen-arc.png "AUTO ARC")

AUTO ARC is AUTO PLAY's arc, which you can draw: what this page draws only steers AUTO PLAY sets. Press HOME again on
AUTO (or press OCT+) to reach it; one more press goes back to HOME. The top line is the same as on AUTO: the song's
number in the set and its style, and on the right the set's clock, the time played and the length (21:33 / 60:00).

The arc has sixteen columns. Each column is a sixteenth of the set (with ENDLESS, a sixteenth of an hour, round and
round), and its height is the set's energy at that point. A line runs through the columns: that is what the set
follows. Where the arc is high, the set moves to faster tempos and harder styles; where it is low, to slower, deeper and
more hypnotic ones (see AUTO PLAY above: the styles and the tempo of each next song follow the arc). It also nudges the
energy of each phrase a little, so more or fewer parts play. Only the part still to come matters: changing a column
already played does nothing to the set.

The white keys 1 to 16 choose a column, and so does SELECT. Its key is lit, the others dim.

- **K1 SHAPE.** A ready-made arc, which replaces all sixteen columns: ARC (the default: it rises for about two thirds of
  the set, then falls), RISE (climbs to the end), EARLY (peaks early, about a third in, then falls away), TWO (two
  peaks), WAVE (three waves) or FLAT (level). Once you turn a column with HEIGHT, the arc is your own: the knob shows
  DRAWN, left of ARC. Turn SHAPE to another shape and back to DRAWN, and your arc comes back as you left it.
- **K2 HEIGHT.** The height of the chosen column, 0 to 100. Its neighbours follow, less the further away they are.
- **K4 MODE.** As on HOME.

The page shows the columns, the chosen one orange on a lighter ground, and the line. Below them are the strip of the
set's songs, as on AUTO, the start of the set (0:00), its end (60:00; with ENDLESS, 60:00 ...), and in orange the time
span of the chosen column (41:15 - 45:00, say). While a set plays, a line marks now, the columns already played glow,
and the ones to come are grey.

SAVE on GLO keeps the arc and the shape (see [GLO](7-songs-glo.md)).

---

[Contents](../MANUAL.md) · Previous: [Getting started](1-start.md) · Next: [SEQ](3-seq.md) · [日本語](../ja/2-home.md)
