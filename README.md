# CHONK AMP

A light bass amp and speaker cabinet for Schwung / Move, as an audio effect.
Built to sit behind [CHONK](https://github.com/legsmechanical/schwung-chonk)
and CHONK PLAYER; any bass works.

The amps are [Guitarix](https://guitarix.org)'s tube stages and tone stacks
(GPL-2.0-or-later; see `src/dsp/gx/COPYING.guitarix`), arranged as six bass
voices in `src/dsp/faust/amp_*.dsp` and run at twice the sample rate. Glass is
our own: a CMOS bass drive in the manner of a Darkglass Microtubes, its CD4049
inverter modelled from Köper & Holters' measured MOSFET model ("Taming the Red
Llama", DAFx-20, CC BY 3.0; `tools/gen_cmos.py`).

The cabinets are models, not recordings (`src/dsp/bass_cabs.h`): no freely
licensed bass-cab IRs exist, and guitar cabinets lose the bottom octave. Each is
built from bass speakers' published data — the box's low end (sealed 8x10,
ported 4x10 and 1x15), the cone's break-up and roll-off, the box resonance.

| Voice | | for |
|---|---|---|
| Clean | a modern clean head | funk, disco, slap, country |
| Vintage | a flip-top valve amp | Motown, soul, reggae, jazz |
| Rock | an all-valve rock stack | rock, punk, metal |
| Grit | a tube-emulating drive | post-punk, goth, garage, new wave |
| Glass | a Microtubes-style CMOS bass drive | metal, hardcore, modern rock |
| Sub | round and deep | dub, hip-hop, house |

Knobs: Voice, Gain (drive, not volume), Bass, Mid, Treble, **Blend**, **Comp**,
Cab (DI, 8x10, 4x10, 1x15); Level in the list.

- **Comp** — a compressor in front of the amp.
- **Blend** — a 200 Hz crossover: below it the amp's lows crossfade to a clean
  DI's, above it always the amp. Every voice and cabinet shifts the low end's
  phase its own way (a delay of up to 20 ms and several all-pass turns), so the
  DI is given the same phase (`tools/phase_probe.cpp` measures it,
  `tools/fit_phase.py` fits `src/dsp/phase_fit.h`); across every voice,
  cabinet and Bass setting the crossfade never dips more than about 1 dB.

CHONK PLAYER's presets set the amp with CCs 85 voice, 86 gain, 87 bass, 89 mid,
90 treble, 9 blend, 15 comp, 14 cab, 12 level.

    ./scripts/test.sh            # native tests (audio, not readback)
    ./scripts/test.sh calibrate  # per-voice loudness and DI match
    ./scripts/build.sh           # Move build (Docker) -> dist/chonk-amp
    ./scripts/install.sh         # copy to the Move (restarts nothing)

GPL-3.0-or-later.
