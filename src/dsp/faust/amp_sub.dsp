// Sub: round and deep. Clean 12AU7s, everything over 900 Hz rolled away, a
// shelf of extra weight at 90 Hz. Dub, hip-hop, house.
import("voices.lib");
process = fi.lowpass(2, 1800) : drive(-8, 22, 0.9) : au1 : miller : au2 : *(2.0)
        : ts[tse = ts.ts.bassman;] : pushpull(ba.db2linear(-3))
        : fi.lowpass(2, 900) : fi.low_shelf(4, 90)
        : makeup(-8, 22, 0.9);
