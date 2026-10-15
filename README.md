# CHONK PLAYER

A bass player for [CHONK](https://github.com/legsmechanical/schwung-chonk), as a
Schwung MIDI effect. Put it in front of CHONK (and CHONK AMP after it).

- **Shape** — you play; PLAYER plays it the way the Style's bassist would:
  finger, pick or slap, stroke direction, palm muting, dead notes, pops, and
  hammer-ons and slides through a line you play legato.
- **Pattern** — hold a chord; PLAYER plays a bass line for it in time. The
  lowest note held is the root (a slash chord gets its slash); the chord's own
  third, fifth and seventh are used where it has them, else the song's key's.
- **Off** — notes pass straight through.

30 styles, 264 patterns (`tools/patterns.py`), 38 built-in presets that set the
whole rig: PLAYER, CHONK's tone and CHONK AMP (`tools/gen_presets.py`).

PLAYER drives CHONK through CHONK's control protocol (CCs before each note:
stroke, ghost, palm mute, slap, hammer-on/slide, slide-in, fall-off; feel
overrides that are never saved into CHONK). It needs CHONK from the `suite`
branch or later.

## Build, test, listen

    ./scripts/test.sh                  # native tests
    ./scripts/build.sh                 # Move build (Docker) -> dist/chonk-player
    ./scripts/install.sh               # copy to the Move (restarts nothing)
    python3 tools/render_all.py        # every pattern through CHONK, checked note by note

GPL-3.0-or-later.
