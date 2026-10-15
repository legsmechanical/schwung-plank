// Rock: an all-valve rock bass stack. Three stages, the Ampeg stack, the
// power amp pushed, the growl at 700 Hz a pick digs into. Rock, punk, metal.
import("voices.lib");
process = drive(2, 34, 0.55) : ax1 : miller : ax2 : miller : au2
        : ts[tse = ts.ts.ampeg;] : pushpull(ba.db2linear(0))
        : fi.peak_eq_cq(4, 700, 0.9) : depth(5)
        : makeup(2, 34, 0.55);
