# Plank AMP

A light bass amp and speaker cabinet for Schwung / Move, as an audio effect.
Built to sit behind [Plank](../plank)
and Plank PLAYER; any bass works.

## User guide

**Set it up.** Put Plank AMP in the audio effect of a slot playing **Plank**, or any bass. Plank
PLAYER's presets, and its styles with Style Sound on, set the amp too: it changes with the next
note you play.

**Knobs**: Voice · Gain · Bass · Mid · Treble · Blend · Comp · Cab, and **Level**, **Width** and
**Room** in the list.

| Voice | Sounds like |
|---|---|
| Clean | a clean bass head |
| Vintage | a warm valve preamp |
| SVT | an Ampeg SVT preamp |
| SansAmp | a Tech 21 SansAmp Bass Driver DI (Mid is its Presence) |
| Glass | a CMOS bass drive in the Darkglass Microtubes manner |
| Sub | round and deep |

Every knob is described under **Parameters** below.

## How it fits the suite

```
your notes ─► Plank PLAYER ──notes + how to play them──► Plank ──audio──► Plank AMP
                  │                                                           ▲
                  └──────────── amp settings, with the next note ─────────────┘
```

- **Plank AMP is the amp and cabinet.** It works on any bass; Plank is what it was voiced for.
- **Plank PLAYER can set it.** PLAYER's presets, and its styles with Style Sound on, carry a
  voice, gain, EQ, blend, compression, cabinet and level for the amp.
- **Why it changes on the next note.** Schwung passes a MIDI effect's output to the audio effect
  only alongside notes, so PLAYER sends the amp's settings with the next note it plays. Load a
  preset, play, and the amp follows.
- Its own knobs are always yours: PLAYER sends the settings once, so a knob you turn stays put.

## Parameters

| Setting | What it does |
|---|---|
| **Voice** | Clean (a clean bass head), Vintage (a warm valve preamp), SVT (an Ampeg SVT preamp), SansAmp (a Tech 21 Bass Driver DI; Mid is its Presence), Glass (a Microtubes-style CMOS drive), Sub (round and deep). Matched in loudness, so changing voice changes the character, not the level |
| **Gain** | Drive, not volume (on SansAmp its Drive, on SVT its Volume) |
| **Bass**, **Mid**, **Treble** | The voice's tone stack |
| **Blend** | Below 200 Hz, fades the amp's lows to a clean DI as you turn it up, while the grit stays on top, like a blend pedal in front of the cabinet |
| **Comp** | A compressor in front of the amp |
| **Cab** | DI (none), 8x10, 4x10 or 1x15. The 1x15 gives up the top early |
| **Level** | Output level, −24 to +12 dB |
| **Width** | Stereo above 250 Hz; the lows stay centered |
| **Room** | The room the cabinet is played in. 0 is dry; the lows always stay dry |

---

The voices come from four open-source sources:

| Voice | What it is | Source |
|---|---|---|
| Clean | a clean bass head | Guitarix tube stages + Bassman tone stack (`faust/amp_clean.dsp`) |
| Vintage | a warm valve preamp | Guitarix tube stages + Ampeg VL-501 stack (`faust/amp_vintage.dsp`) |
| **SVT** | the Ampeg SVT preamp, bright channel (61XX) | [GxSVT.lv2](https://github.com/brummer10/GxSVT.lv2), Hermann Meyer, GPL-3.0 — `src/dsp/gxsvt/`, verbatim |
| **SansAmp** | the Tech 21 SansAmp Bass Driver DI v1 | [Bass21](https://github.com/jpcima/Bass21), Jean Pierre Cimalando & Julien Taverna — `faust/bass21.dsp`, verbatim (that file declares AGPL-3.0-or-later; combined under GPLv3 §13) |
| **Glass** | a CMOS bass drive in the Microtubes manner (ours; no Darkglass schematic is public) | built from Darkglass's published description; CD4049 modeled from Köper & Holters, "Taming the Red Llama", DAFx-20 (CC BY 3.0) — `tools/gen_cmos.py` |
| Sub | round and deep | Guitarix stages, low-passed |

Guitarix: GPL-2.0-or-later, `src/dsp/gx/COPYING.guitarix`. Everything runs at
twice the sample rate. (GxVBassPreAmp, a Vox Venue Bass model, was tried for
Vintage and dropped: unstable above 48 kHz, and drifting on low notes below.)

The cabinets are models, not recordings (`src/dsp/bass_cabs.h`): no freely
licensed bass-cab IRs exist, and guitar cabinets lose the bottom octave. Each is
built from bass speakers' published data — the box's low end (sealed 8x10,
ported 4x10 and 1x15), the cone's break-up and roll-off, the box resonance.


**How Blend stays in phase.** Blend is a 200 Hz crossover: below it the amp's
lows crossfade to a clean DI's, above it always the amp. Every voice and cabinet shifts the low end's
  phase its own way (a delay of up to 20 ms and several all-pass turns), so the
  DI is given the same phase (`tools/phase_probe.cpp` measures it,
  `tools/fit_phase.py` fits `src/dsp/phase_fit.h`); across every voice,
  cabinet and Bass setting the crossfade never dips more than about 1 dB.

Plank PLAYER's presets set the amp with CCs 85 voice, 86 gain, 87 bass, 89 mid,
90 treble, 9 blend, 15 comp, 14 cab, 12 level.

    ./scripts/test.sh            # native tests (audio, not readback)
    ./scripts/test.sh calibrate  # per-voice loudness and DI match
    ./scripts/build.sh           # Move build (Docker) -> dist/plank-amp
    ./scripts/install.sh         # copy to the Move (restarts nothing)

GPL-3.0-or-later.
