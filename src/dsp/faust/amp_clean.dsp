// Clean: a modern clean bass head. Two 12AU7 stages (lots of headroom), the
// Bassman's stack, the power amp barely working. Funk, disco, slap, country.
import("voices.lib");
process = drive(-6, 26, 0.9) : au1 : miller : au2 : *(2.0)
        : ts[tse = ts.ts.bassman;] : pushpull(ba.db2linear(-3))
        : makeup(-6, 26, 0.9);
