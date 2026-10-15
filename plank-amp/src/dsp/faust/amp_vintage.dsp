// Vintage: a flip-top valve bass amp. A 12AX7 into a 12AU7, the Ampeg stack,
// a round bump at 100 Hz and the top rolled away. Motown, soul, reggae, jazz.
import("voices.lib");
process = fi.lowpass(2, 5000) : drive(-2, 30, 0.7) : ax1 : miller : au2
        : ts[tse = ts.ts.ampeg;] : pushpull(ba.db2linear(-2))
        : fi.peak_eq_cq(3, 100, 0.8) : fi.lowpass(2, 4500) : depth(4)
        : makeup(-2, 30, 0.7);
