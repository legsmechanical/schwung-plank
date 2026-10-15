// SansAmp: the Tech 21 SansAmp Bass Driver DI (version 1), as modelled
// circuit by circuit in Bass21 (Jean Pierre Cimalando, circuit analysis with
// Julien Taverna; https://github.com/jpcima/Bass21). bass21.dsp is their file,
// verbatim; its header declares AGPL-3.0-or-later (the repository's LICENSE,
// copied as LICENSE.bass21, is GPL-3.0). GPLv3 section 13 allows it to be
// combined with this GPL-3.0-or-later module; that file keeps its own terms.
//
// The pedal's knobs on the amp's: Gain is Drive, Bass and Treble are its
// Bass and Treble, Mid is its Presence (a high-mid control on the real pedal).
// Pregain at the plug-in's maximum (2.0: a hot bass into the pedal), its own Blend all the way to
// the drive and Level fixed: the amp's Blend
// and Level do those jobs, and the trim matches its loudness to the others.
import("stdfaust.lib");
b21 = library("bass21.dsp");

gainK = hslider("Gain", 50, 0, 100, 0.1) / 100;
bassK = vslider(".amp.tonestack.Bass", 0.5, 0, 1, 0.01);
midK = vslider(".amp.tonestack.Middle", 0.5, 0, 1, 0.01);
trebK = vslider(".amp.tonestack.Treble", 0.5, 0, 1, 0.01);

process = b21.bass21(2.0, 0.5, 1.0, midK : si.smoo, gainK : si.smoo, bassK : si.smoo, trebK : si.smoo)
        : *(ba.db2linear(0 - (gainK - 0.5) * sansMakeup));
// Drive turns the pedal up as well as dirtier; this pulls it back by the
// measured amount (tools/voice_map) so Gain stays a drive knob.
sansMakeup = 4.7;
