# Plank — a bass suite for Schwung

Three modules for Ableton Move (stock Schwung and dAVEBOx), each in its own
folder with its own build, tests and history:

| Folder | Module | What it is |
|---|---|---|
| [`plank/`](plank/) | **Plank** (`sound_generator`) | a physically modelled electric bass — a port of Punk Labs' OneTrick CHONK (GPL-3.0-or-later), with a control protocol Plank PLAYER drives |
| [`plank-player/`](plank-player/) | **Plank PLAYER** (`midi_fx`) | the bass player: Shape and Pattern modes, 30 styles, 264 patterns, 38 presets that set the whole rig |
| [`plank-amp/`](plank-amp/) | **Plank AMP** (`audio_fx`) | a bass amp: Ampeg SVT preamp (GxSVT), SansAmp Bass Driver (Bass21), Glass (a Microtubes-style CMOS drive), Clean, Vintage, Sub; bass cabinets modeled from speaker data; Comp and Blend |

Chain: Plank PLAYER -> Plank -> Plank AMP.

## Install

From Schwung Manager (`move.local:7700`), install **Plank PLAYER**: it brings **Plank** and
**Plank AMP** with it. Then put Plank PLAYER in a slot's MIDI effect, Plank in its instrument
and Plank AMP in its audio effect, and load one of Plank PLAYER's presets. Each module's
README opens with a short user guide.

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
