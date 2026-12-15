# Plank — a bass suite for Schwung

Three modules for Ableton Move (stock Schwung and dAVEBOx), each in its own
folder with its own build, tests and history:

| Folder | Module | What it is |
|---|---|---|
| [`plank/`](plank/) | **Plank** (`sound_generator`) | a physically modeled electric bass — a port of Punk Labs' OneTrick CHONK (GPL-3.0-or-later), with a control protocol Plank PLAYER drives |
| [`plank-player/`](plank-player/) | **Plank PLAYER** (`midi_fx`) | the bass player: Shape and Pattern modes, 30 styles, 264 patterns, 38 presets that set the whole rig |
| [`plank-amp/`](plank-amp/) | **Plank AMP** (`audio_fx`) | a bass amp: Ampeg SVT preamp (GxSVT), SansAmp Bass Driver (Bass21), Glass (a Microtubes-style CMOS drive), Clean, Vintage, Sub; bass cabinets modeled from speaker data; Comp and Blend |

Chain: Plank PLAYER -> Plank -> Plank AMP.

## How the suite works together

```
your notes ─► Plank PLAYER ──notes + how to play them──► Plank ──audio──► Plank AMP
                  │                                                           ▲
                  └──────────── amp settings, with the next note ─────────────┘
```

- **Plank PLAYER is the bass player.** It makes no sound. It sends Plank notes, plus controls
  that say how to play each one: finger, pick or slap, stroke direction, palm mute, ghost note,
  pop, hammer-on or slide. In **Shape** mode it reshapes what you play; in **Pattern** mode it
  plays a bass line over the chord you hold.
- **Plank is the bass.** One modeled string, Punk Labs' OneTrick CHONK model. It plays fine on
  its own too, with articulation pads below its range.
- **Plank AMP is the amp and cabinet.** It works on any bass, and PLAYER can set it.

**Who owns a setting.** A PLAYER style sets Plank's feel as overrides. Plank's knobs show what is
playing; turn one and it is yours again, and it is saved with the set. PLAYER's Mode Off hands
every setting back.

**Presets come in two banks.**
- **PLAYER's** (38, its Presets page) set the whole chain: style and pattern, Plank's sound, and
  Plank AMP's. The amp changes with the first note you play after loading one.
- **Plank's own** (9, its root page) are Punk Labs' basses, for playing it without PLAYER.

**Style Sound** (On by default): choosing a style in PLAYER also sets the bass at once and the
amp with your next note, the way that style's first preset does.

**Why the amp waits for a note.** Schwung passes a MIDI effect's output to the audio effect only
alongside notes, so PLAYER sends the amp's settings with the next note it plays.

**dAVEBOx:** set PLAYER's Position to **Post**. dAVEBOx records notes, not the controls PLAYER
sends with them, so in Pre a recording loses the slides, ghosts and mutes.

## Parameters

### Plank PLAYER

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
| | **Key**, **Scale** | Host follows the set's; or pick one. They fill in the 3rds and 7ths a chord does not give |
| | **Swing On** | Swing 16ths or 8ths |
| | **Change At** | When a style or pattern change made while playing lands: Now to 1 bar |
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

### Plank

| Page | Setting | What it does |
|---|---|---|
| Plank | **Pickup Pos** | Where the pickup sits: low is fat and neck-ish, high nasal and bridge-ish |
| | **Brightness** | How bright the string is |
| | **Tone** | The passive tone control |
| | **Thump** | The body of the attack |
| | **Sustain** | How long a held note rings |
| | **Ring** | How far letting go damps the string: 0 stops it dead, 100 lets it ring out |
| | **Saturation**, **Volume** | Output drive and level (also on Output) |
| Attack | **Style** | Off, Finger, Pick or Slap. A style only replaces Strike Hard with a set value |
| | **Strike Hard** | Soft to hard attack |
| | **Mute** | Palm mute: damped, dull, with extra thump |
| | **Alt Pick** | Notes alternate down and up; a rest of about a second starts on a downstroke |
| | **Pick Depth** | How different an upstroke sounds from a downstroke |
| | **Noise** | The hands' own sounds: finger and pick noise, fret clank, slide rub. 0 is clean |
| Fretting | **Legato** | Glides between held notes and takes the pluck out |
| | **Glide**, **Glide Time** | Slides between held notes, keeping the pluck, over this time |
| | **Frets** | A glide walks up the frets (on) or slides smoothly (off) |
| | **Retrigger** | On: every note re-plucks. Off: a same-velocity note re-pitches the ringing string |
| | **Slide Time** | Milliseconds per fret a slide takes |
| Output | **Volume**, **Pan**, **Saturation** | Level, position and drive |
| | **EQ** | Five bands: 100 Hz, 250 Hz, 500 Hz, 1.5 kHz, 3 kHz |
| MIDI | **Fine Tune** | ±100 cents |
| | **Bend Range** | Pitch-wheel range, up to 12 semitones |
| | **AT Range** | How far aftertouch bends, −2 to +2 semitones |
| | **Vel Sens** | How far velocity moves the sound; at 0 every note plays as 80 |

Playing range is C3 to G6. The octave below holds articulation pads (Mute, slides, Finger, Pick,
Slap, Legato, Ring, Alt Pick), and playing hard (velocity 108 and up) slaps.

### Plank AMP

| Setting | What it does |
|---|---|
| **Voice** | Clean, Vintage (a warm valve preamp), SVT (an Ampeg SVT preamp), SansAmp (a Tech 21 Bass Driver DI; Mid is its Presence), Glass (a Microtubes-style drive), Sub (round and deep). Matched in loudness |
| **Gain** | Drive, not volume |
| **Bass**, **Mid**, **Treble** | The voice's tone stack |
| **Blend** | Below 200 Hz, fades the amp's lows to a clean DI while the grit stays on top |
| **Comp** | A compressor in front of the amp |
| **Cab** | DI (none), 8x10, 4x10 or 1x15 |
| **Level** | Output level, −24 to +12 dB |
| **Width** | Stereo above 250 Hz; the lows stay centered |
| **Room** | The room the cabinet is played in. 0 is dry; the lows stay dry |

## Install

From Schwung Manager (`move.local:7700`), install **Plank PLAYER**: it brings **Plank** and
**Plank AMP** with it. Then put Plank PLAYER in a slot's MIDI effect, Plank in its instrument
and Plank AMP in its audio effect, and load one of Plank PLAYER's presets. Each module's
README has the same guide, for that module alone.

## Building from source

    cd plank && ./scripts/test.sh && ./scripts/build.sh && ./scripts/install.sh
    cd plank-player && ./scripts/test.sh && ./scripts/build.sh && ./scripts/install.sh
    cd plank-amp && ./scripts/test.sh && ./scripts/build.sh && ./scripts/install.sh

Plank was developed as CHONK (`legsmechanical/schwung-chonk`, whose 0.1.0
release stays as it was); this repository carries on from its `suite` branch.

## Releasing

All three modules share one version. Set it in each `*/src/module.json`, commit,
and push a tag `vX.Y.Z`: `.github/workflows/release.yml` tests and builds the
three, attaches `<id>-module.tar.gz` for each, and points `release.json` at
them.

## Catalog

One repository, three catalog modules (the shape Schwung's catalog uses for
Smack and Maze). [`catalog-entries.json`](catalog-entries.json) holds the
three entries for the Schwung catalog. Plank PLAYER's names the other two in
`requires_modules`, so installing it from Schwung Manager installs Plank
and Plank AMP first; each can still be installed on its own.
`requires_modules` is read from the catalog only, not from this repository, so
it takes effect once those entries are in the catalog.

GPL-3.0-or-later. Third-party code keeps its own terms — see each folder's
README (OneTrick CHONK, Guitarix, GxSVT, Bass21's AGPL-3.0 DSP file).
