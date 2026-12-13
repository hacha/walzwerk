# Walzwerk

![The start-up screen: WALZWERK in orange letters at the top, two steel rolls with a glowing strip running out between them, sparks, and TECHNO below](manual/img/screen-start.png "Walzwerk")

Walzwerk is a techno groovebox for the M-VAVE FM-1 that plays along with you. You write the parts and shape their
sound, down to a single step; Walzwerk keeps the music moving. It brings parts in and takes them out, marks the
phrases and throws effects, and, if you let it, blends one song into the next for a whole set. Eleven tracks (a kick,
a bass, percussion, a hypnotic line, chords and a held atmosphere) and six styles, from sparse minimal and deep
hypnotic to acid, hard groove and industrial. How much it does is up to you, and you can step in at any moment.

![The HOME page while it plays: the song GRV-03, the mode MANUAL and the tempo 133 in the header, eleven lanes of steps from KICK to ATMOS with the KICK lane selected, a few steps glowing orange, and the four knobs Energy 0, Space 50, Drive 30 and Mode MANUAL](manual/img/screen-home.png "HOME, playing")

This is version {{VERSION}}. It reads nothing another firmware saved (projects, presets, samples), so back that up
first. You install it at your own risk, and the installer can put M-VAVE's own firmware back.

- [Try it in the browser](emu/). Play it right here, with sound. It runs the same code as the FM-1, so you don't
  need one.
- [Install](install/) it from Chrome or Edge, with the FM-1 connected by USB.
- The [Manual](manual/) explains the screen, the controls, the tracks and styles, the modes, AUTO PLAY and the effects.
- [Download {{PKG}}](firmware/{{PKG}}) to use the command-line installer: `python3 base/tools/fm1_install.py {{PKG}}` (in the source).
- The [Source](https://github.com/hacha/walzwerk) is under GPL-3.0-only. It's built on fm1-base (MPL-2.0) and
  felucca-bsp, which come from Felucca by Leo Kuroshita, Hügelton Instruments, and it was started from fm1-base's
  template by Charles Vestal. The screen font is Barlow Semi Condensed (SIL Open Font License 1.1).

M-VAVE and FM-1 are trademarks of their owners. Walzwerk is not affiliated with M-VAVE.
