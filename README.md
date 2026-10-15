# PLANK — a bass suite for Schwung

Three modules for Ableton Move (stock Schwung and dAVEBOx), each in its own
folder with its own build, tests and history:

| Folder | Module | What it is |
|---|---|---|
| [`plank/`](plank/) | **PLANK** (`sound_generator`) | a physically modelled electric bass — a port of Punk Labs' OneTrick CHONK (GPL-3.0-or-later), with a control protocol PLANK PLAYER drives |
| [`plank-player/`](plank-player/) | **PLANK PLAYER** (`midi_fx`) | the bass player: Shape and Pattern modes, 30 styles, 264 patterns, 38 presets that set the whole rig |
| [`plank-amp/`](plank-amp/) | **PLANK AMP** (`audio_fx`) | a bass amp: Ampeg SVT preamp (GxSVT), SansAmp Bass Driver (Bass21), Glass (a Microtubes-style CMOS drive), Clean, Vintage, Sub; bass cabinets modelled from speaker data; Comp and Blend |

Chain: PLANK PLAYER -> PLANK -> PLANK AMP.

    cd plank && ./scripts/test.sh && ./scripts/build.sh && ./scripts/install.sh
    cd plank-player && ./scripts/test.sh && ./scripts/build.sh && ./scripts/install.sh
    cd plank-amp && ./scripts/test.sh && ./scripts/build.sh && ./scripts/install.sh

PLANK was developed as CHONK (`legsmechanical/schwung-chonk`, whose 0.1.0
release stays as it was); this repository carries on from its `suite` branch.

GPL-3.0-or-later. Third-party code keeps its own terms — see each folder's
README (OneTrick CHONK, Guitarix, GxSVT, Bass21's AGPL-3.0 DSP file).
