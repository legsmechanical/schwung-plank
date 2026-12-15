# Plank PLAYER

A bass player for [Plank](../plank), as a
Schwung MIDI effect. Put it in front of Plank (and Plank AMP after it).

## User guide

**Set it up.** Put Plank PLAYER in a slot's MIDI effect, **Plank** in its instrument and **Plank
AMP** in its audio effect. Installing Plank PLAYER from Schwung Manager installs the other two.
In dAVEBOx, set the MIDI effect's Position to **Post**: dAVEBOx records notes, not the controls
PLAYER sends with them, so in Pre a recording loses the slides, ghosts and mutes.

**Start from a preset.** The Presets page holds 38 whole rigs: a style, a pattern, the bass's
sound and Plank AMP's. The amp changes with the first note you play after loading one.

**Mode** (knob 1)
- **Shape**: you play, and PLAYER plays it the way the Style's bassist would: finger, pick or
  slap, stroke direction, palm muting, dead notes, pops, and hammer-ons and slides through a
  line you play legato.
- **Pattern**: hold a chord and it plays a bass line for it, in time with the transport (or at
  its own Tempo when nothing is running). The lowest note you hold is the root; the chord's own
  3rd, 5th and 7th are used where it has them, else the key's. **Latch** keeps it playing after
  you let go.
- **Off**: notes pass straight through.

**Style** (knob 2) is the genre: rock, punk, post-punk, goth, metal, Motown, funk, slap, disco,
reggae, dub, blues, country, walking, bossa, house, hip-hop and more. It sets finger, pick or
slap, note length, muting and the bass's feel. With **Style Sound** On (the default), choosing a
style also sets the bass's sound at once and the amp's with your next note, the way that style's
first preset does.

**Pattern** (knobs 3 and 4) is a code, 1A to 4D: the number is the groove and the letter its
variation (A the main line, B busier, C sparser, D a break). A code the style does not have
rests and reads `---`. Knob 4, beside it, is the same choice by name ("1A Root Pulse"). A change
made while it plays waits for the next bar (**Change At** on the Song page sets that).

Style and the pattern name open as a list: hold the knob and click the jog.

**Pages**

| Page | Knobs |
|---|---|
| Plank PLAYER | Mode · Style · Pattern · (its name) · Intensity · Swing · Style Sound · Latch |
| Song | Tempo From · Tempo · Key · Scale · Swing On · Change At |
| Hands | Technique · Picking · Register · Note Length · Legato · Slides · Humanize |
| Touch | Palm Mute · Mute Rule · Accent Vel · Ghosts · Ghost Vel · Pop Above |

- **Intensity**: below 50 thins the weak notes, above 50 walks into the next bar.
- **Key** and **Scale** on Host follow the set's key and scale (Move's, or dAVEBOx's); they fill
  in the 3rds and 7ths a chord does not give.
- **Register**: where the root sits. Low is the E string, Deep a 5-string's low B, Mid up the
  neck; As Played keeps your octave.
- **Pop Above**: in Shape with Slap, notes from here up are popped instead of thumbed.

---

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
overrides that are never saved into Plank).

## Build, test, listen

    ./scripts/test.sh                  # native tests
    ./scripts/build.sh                 # Move build (Docker) -> dist/plank-player
    ./scripts/install.sh               # copy to the Move (restarts nothing)
    python3 tools/render_all.py        # every pattern through Plank, checked note by note

GPL-3.0-or-later.
