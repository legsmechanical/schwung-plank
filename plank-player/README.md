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

Every knob is described under **Parameters** below.

## How it fits the suite

```
your notes ─► Plank PLAYER ──notes + how to play them──► Plank ──audio──► Plank AMP
                  │                                                           ▲
                  └──────────── amp settings, with the next note ─────────────┘
```

- **Plank PLAYER is the bass player.** It makes no sound. It sends Plank notes, plus controls
  that say how to play each one: finger, pick or slap, stroke direction, palm mute, ghost note,
  pop, hammer-on or slide. Plank does the playing; PLAYER decides what is played.
- **Who owns a setting.** A style sets Plank's feel as overrides. Plank's knobs show what is
  playing; turn one there and it is yours again. Mode Off hands every setting back.
- **Two preset banks.** PLAYER's 38 set the whole chain: style and pattern, Plank's sound and
  Plank AMP's. Plank's own 9 are Punk Labs' basses, for playing it without PLAYER.
- **Style Sound** (On by default): choosing a style also sets the bass at once and the amp with
  your next note, the way that style's first preset does.
- **Why the amp waits for a note.** Schwung passes a MIDI effect's output to the audio effect
  only alongside notes, so PLAYER sends Plank AMP's settings with the next note it plays.

## Parameters

| Page | Setting | What it does |
|---|---|---|
| Main | **Mode** | Off: notes pass through. Shape: you play, it plays it the Style's way. Pattern: hold a chord, it plays a bass line |
| | **Style** | The genre (30: rock, punk, post-punk, goth, metal, Motown, funk, slap, disco, reggae, dub, blues, country, walking, bossa, house, hip-hop…). Sets technique, note length, muting and feel |
| | **Pattern** | A code, 1A to 4D: groove number and variation (A main, B busier, C sparser, D a break). A code the style lacks rests (`---`) |
| | (pattern name) | The same choice, by name from the style's list ("1A Root Pulse") |
| | **Intensity** | Below 50 thins the weak notes; above 50 walks into the next bar |
| | **Swing** | How far the off-beats are pushed late |
| | **Style Sound** | On: a style also sets the bass and the amp |
| | **Latch** | Pattern keeps playing after you let go |
| Song | **Tempo From** | Host (the set's tempo) or Manual |
| | **Tempo** | The tempo when Manual, or when nothing is running |
| | **Key**, **Scale** | Host follows the set's (Move's, or dAVEBOx's); or pick one. They fill in the 3rds and 7ths a chord does not give |
| | **Swing On** | Swing 16ths or 8ths |
| | **Change At** | When a style or pattern change made while playing lands: Now to 1 bar |
| | **Speed** | Plays the pattern at /4, /2, x1 (the default), x2 or x4 its written speed: each detent doubles or halves it, so x2 turns a part in 8ths into 16ths. Swing and Change At stay on the song's beat. Choosing a preset puts it back to x1 |
| Hands | **Technique** | Finger, Pick or Slap |
| | **Picking** | Alternate, Down Only, or follow the beat in 8ths or 16ths |
| | **Register** | Where the root sits: As Played, Low (the E string), Deep (a 5-string's low B), Mid (up the neck) |
| | **Note Length** | How much of its step a pattern note lasts |
| | **Legato** | Shape: a note played while the last is held is a hammer-on |
| | **Slides** | Legato steps wider than a whole tone slide |
| | **Humanize** | Varies the pattern's velocities |
| Touch | **Palm Mute** | How hard muted notes are damped (0 is off) |
| | **Mute Rule** | Which notes are muted: none, all, or the weak ones (below Accent Vel) |
| | **Accent Vel** | Notes at or above this velocity are accents and ring open |
| | **Ghosts** | Notes softer than Ghost Vel become dead notes |
| | **Ghost Vel** | The velocity under which a note is a ghost |
| | **Pop Above** | Shape with Slap: notes from here up are popped instead of thumbed |

---

In Pattern, a slash chord gets its slash as the root.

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
