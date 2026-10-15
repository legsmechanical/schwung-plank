// Grit: a tube-emulating overdrive in front of the desk. The lows trimmed
// before the drive so it stays tight, a push at 900 Hz, three 12AX7s, the
// JCM800's stack. Post-punk, goth, garage, new wave.
import("voices.lib");
process = fi.highpass(1, 60) : fi.peak_eq_cq(6, 900, 0.7) : drive(8, 40, 0.35)
        : ax1 : miller : ax2 : miller : ax3
        : ts[tse = ts.ts.jcm800;] : pushpull(ba.db2linear(-4))
        : depth(6)
        : makeup(8, 40, 0.35);
