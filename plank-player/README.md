# Plank PLAYER

A bass player for [Plank](https://github.com/legsmechanical/schwung-plank), as a
Schwung MIDI effect. Put it in front of Plank (and Plank AMP after it).

- **Shape** — you play; PLAYER plays it the way the Style's bassist would:
  finger, pick or slap, stroke direction, palm muting, dead notes, pops, and
  hammer-ons and slides through a line you play legato.
- **Pattern** — hold a chord; PLAYER plays a bass line for it in time. The
  lowest note held is the root (a slash chord gets its slash); the chord's own
  third, fifth and seventh are used where it has them, else the song's key's.
- **Off** — notes pass straight through.

30 styles, 264 patterns (`tools/patterns.py`), 38 built-in presets that set the
whole rig: PLAYER, Plank's tone and Plank AMP (`tools/gen_presets.py`).

PLAYER drives Plank through Plank's control protocol (CCs before each note:
stroke, ghost, palm mute, slap, hammer-on/slide, slide-in, fall-off; feel
overrides that are never saved into Plank). It needs Plank from the `suite`
branch or later.

## Build, test, listen

    ./scripts/test.sh                  # native tests
    ./scripts/build.sh                 # Move build (Docker) -> dist/plank-player
    ./scripts/install.sh               # copy to the Move (restarts nothing)
    python3 tools/render_all.py        # every pattern through Plank, checked note by note

GPL-3.0-or-later.
