# PLANK AMP

A light bass amp and speaker cabinet for Schwung / Move, as an audio effect.
Built to sit behind [PLANK](https://github.com/legsmechanical/schwung-plank)
and PLANK PLAYER; any bass works.

The voices come from four open-source sources:

| Voice | What it is | Source |
|---|---|---|
| Clean | a clean bass head | Guitarix tube stages + Bassman tone stack (`faust/amp_clean.dsp`) |
| Vintage | a warm valve preamp | Guitarix tube stages + Ampeg VL-501 stack (`faust/amp_vintage.dsp`) |
| **SVT** | the Ampeg SVT preamp, bright channel (61XX) | [GxSVT.lv2](https://github.com/brummer10/GxSVT.lv2), Hermann Meyer, GPL-3.0 — `src/dsp/gxsvt/`, verbatim |
| **SansAmp** | the Tech 21 SansAmp Bass Driver DI v1 | [Bass21](https://github.com/jpcima/Bass21), Jean Pierre Cimalando & Julien Taverna — `faust/bass21.dsp`, verbatim (that file declares AGPL-3.0-or-later; combined under GPLv3 §13) |
| **Glass** | a CMOS bass drive in the Microtubes manner (ours; no Darkglass schematic is public) | built from Darkglass's published description; CD4049 modelled from Köper & Holters, "Taming the Red Llama", DAFx-20 (CC BY 3.0) — `tools/gen_cmos.py` |
| Sub | round and deep | Guitarix stages, low-passed |

Guitarix: GPL-2.0-or-later, `src/dsp/gx/COPYING.guitarix`. Everything runs at
twice the sample rate. (GxVBassPreAmp, a Vox Venue Bass model, was tried for
Vintage and dropped: unstable above 48 kHz, and drifting on low notes below.)

The cabinets are models, not recordings (`src/dsp/bass_cabs.h`): no freely
licensed bass-cab IRs exist, and guitar cabinets lose the bottom octave. Each is
built from bass speakers' published data — the box's low end (sealed 8x10,
ported 4x10 and 1x15), the cone's break-up and roll-off, the box resonance.


Knobs: Voice, Gain (drive, not volume; on SansAmp its Drive, on SVT its Volume), Bass, Mid, Treble, **Blend**, **Comp**,
Cab (DI, 8x10, 4x10, 1x15); Level in the list.

- **Comp** — a compressor in front of the amp.
- **Blend** — a 200 Hz crossover: below it the amp's lows crossfade to a clean
  DI's, above it always the amp. Every voice and cabinet shifts the low end's
  phase its own way (a delay of up to 20 ms and several all-pass turns), so the
  DI is given the same phase (`tools/phase_probe.cpp` measures it,
  `tools/fit_phase.py` fits `src/dsp/phase_fit.h`); across every voice,
  cabinet and Bass setting the crossfade never dips more than about 1 dB.

PLANK PLAYER's presets set the amp with CCs 85 voice, 86 gain, 87 bass, 89 mid,
90 treble, 9 blend, 15 comp, 14 cab, 12 level.

    ./scripts/test.sh            # native tests (audio, not readback)
    ./scripts/test.sh calibrate  # per-voice loudness and DI match
    ./scripts/build.sh           # Move build (Docker) -> dist/plank-amp
    ./scripts/install.sh         # copy to the Move (restarts nothing)

GPL-3.0-or-later.
