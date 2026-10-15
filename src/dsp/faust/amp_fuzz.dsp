// Fuzz: everything above 150 Hz driven into the feedback cascade, the Mesa's
// stack with the mids scooped. Blend puts the clean lows back under it, as a
// modern bass drive does. Hardcore, doom, thrash, fuzz.
import("voices.lib");
process = fi.highpass(2, 150) : drive(18, 46, 0.25)
        : axcascade : miller : ax3
        : ts[tse = ts.ts.mesa;] : pushpull(ba.db2linear(-6))
        : fi.peak_eq_cq(-5, 450, 0.8) : depth(6)
        : makeup(18, 46, 0.25);
