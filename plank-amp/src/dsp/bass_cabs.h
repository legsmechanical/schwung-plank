/*
 * Plank AMP's bass cabinets: models, not recordings.
 *
 * There are no freely licensed bass-cabinet impulse responses to be had (the
 * 8x10 packs are commercial or of unknown origin), and the guitar cabinets
 * Guitarix has fall away below 80 Hz — a bass's whole bottom octave. So each
 * cabinet here is built from what its speakers' published data says, as a
 * short chain of biquads:
 *
 *   1. The low end — the box physics. A sealed box is a 2nd-order high-pass
 *      at the box's resonance fc with its Qtc; a ported box is 4th-order,
 *      tuned near the driver's resonance. This part is the one the data pins
 *      down, and it is the part a guitar IR gets wrong.
 *   2. The top — the cone. A 10" bass driver is usable to about 4-5 kHz, a
 *      15" to about 2 kHz (Eminence's usable ranges: Legend BP1525 35 Hz -
 *      2.1 kHz, Delta Pro-15A 54 Hz - 4.2 kHz), past which it breaks up: a
 *      peak where the cone stops moving as one piece, a dip after it, then
 *      a steep fall.
 *   3. The box — the low-mid resonance an 8x10's big sealed cabinet thumps
 *      with, a 4x10's punch, a 1x15's boxy scoop.
 *
 * The 8x10's shape is FITTED (13 sections, 0.4 dB rms) to the averaged,
 * 1/6-octave-smoothed response of reference captures of a real Ampeg 8x10
 * (SM57 and AKG C4033, two positions each; not part of this repository):
 * the broad 90-300 Hz hump, the scoop to -6 dB at 900 Hz, the comb of the
 * cones from 1 to 2 kHz, the presence at 3 kHz, and the cliff at 6-7 kHz.
 * The 4x10 and 1x15 have no captures to fit; they are the 8x10 moved by
 * physics — a ported box underneath, less box thump, and for the 15" the
 * cone's modes a 10"-to-15" size ratio lower (x0.62).
 *
 * The biquads carry the shape; a short FIR after them (bass_cab_tex.h,
 * tools/gen_cabs.py) carries the grain — cone break-up modes and the box's
 * reflections — which is what makes a cabinet sound like a box in a room
 * rather than an EQ. Each cabinet is level-matched over 100 Hz - 2 kHz at
 * create, so changing cabinet changes the tone, not the loudness.
 */
#pragma once
#include <cmath>
#include "bass_cab_tex.h"

enum { BQ_HP, BQ_LP, BQ_PEAK, BQ_LOWSHELF };
typedef struct { int type; double f, q, db; } bq_spec_t;
typedef struct { const char *name; int n; bq_spec_t s[14]; } cab_spec_t;

static const cab_spec_t kBassCabs[] = {
    /* 8x10, sealed (the classic 810), fitted. Several sections lean on each
     * other (the two broad lifts at 115 and 310 Hz make one hump), so read
     * them as a whole, not one by one. */
    {"8x10", 13, {
        {BQ_HP, 44.2, 0.840, 0},
        {BQ_HP, 71.2, 1.178, 0},
        {BQ_PEAK, 115.4, 0.652, 8.00},
        {BQ_PEAK, 310.1, 0.748, 7.97},
        {BQ_PEAK, 908.8, 6.204, -3.68},
        {BQ_PEAK, 1310.9, 7.031, 3.59},
        {BQ_PEAK, 1841.9, 8.000, -7.98},
        {BQ_PEAK, 2297.0, 0.849, 6.56},
        {BQ_PEAK, 3133.5, 4.749, 8.00},
        {BQ_PEAK, 3378.9, 8.000, -4.82},
        {BQ_PEAK, 5773.7, 6.067, 8.00},
        {BQ_LP, 5576.2, 0.500, 0},
        {BQ_LP, 5000.0, 1.776, 0},
    }},
    /* 4x10, ported: the same 10" cones in a smaller box tuned ~48 Hz, a
     * 4th-order Butterworth high-pass (sections Q 0.54 and 1.31) — deeper
     * than the sealed 8x10, less of its low-mid thump (310 Hz +5 not +8),
     * and fewer cones to comb: shallower notches, a little more bark. */
    {"4x10", 13, {
        {BQ_HP, 48.0, 0.541, 0},
        {BQ_HP, 48.0, 1.307, 0},
        {BQ_PEAK, 105.0, 0.700, 6.50},
        {BQ_PEAK, 310.0, 0.748, 5.00},
        {BQ_PEAK, 950.0, 6.000, -2.50},
        {BQ_PEAK, 1390.0, 7.000, 3.00},
        {BQ_PEAK, 1950.0, 8.000, -5.50},
        {BQ_PEAK, 2297.0, 0.849, 6.00},
        {BQ_PEAK, 3133.5, 4.749, 8.00},
        {BQ_PEAK, 3500.0, 8.000, -4.00},
        {BQ_PEAK, 5773.7, 6.067, 7.00},
        {BQ_LP, 5800.0, 0.500, 0},
        {BQ_LP, 5200.0, 1.776, 0},
    }},
    /* 1x15, ported: one 15" (Legend BP1525: Fs 32 Hz, Qts 0.48) tuned ~40
     * Hz with a softer alignment (Q 0.5 and 1.0: rounder, longer bottom); a
     * boxy scoop at ~500 Hz; the 8x10's cone modes x0.62 for the bigger
     * cone, so it breaks up and falls away sooner: gone by 4 kHz, as Eminence
     * rate a 15" bass driver usable to ~2 kHz. */
    {"1x15", 14, {
        {BQ_HP, 40.0, 0.500, 0},
        {BQ_HP, 40.0, 1.000, 0},
        {BQ_PEAK, 95.0, 0.700, 8.00},
        {BQ_PEAK, 260.0, 0.800, 5.00},
        {BQ_PEAK, 500.0, 1.200, -4.00},
        {BQ_PEAK, 563.0, 6.204, -3.00},
        {BQ_PEAK, 813.0, 7.031, 3.00},
        {BQ_PEAK, 1142.0, 8.000, -6.50},
        {BQ_PEAK, 1424.0, 0.849, 6.50},
        {BQ_PEAK, 1943.0, 4.749, 7.00},
        {BQ_PEAK, 2095.0, 8.000, -4.50},
        {BQ_PEAK, 2900.0, 6.067, 5.00},
        {BQ_LP, 3000.0, 0.500, 0},
        {BQ_LP, 2700.0, 1.776, 0},
    }},
};
#define N_BASS_CABS ((int)(sizeof(kBassCabs) / sizeof(kBassCabs[0])))
#define CAB_MAX_BQ 14

typedef struct { double b0, b1, b2, a1, a2; } bq_coef_t;

/* RBJ cookbook biquads. */
static bq_coef_t bq_make(const bq_spec_t *s, double sr) {
    double w = 2.0 * M_PI * s->f / sr, cs = cos(w), sn = sin(w), al = sn / (2.0 * s->q);
    double A = pow(10.0, s->db / 40.0);
    double b0, b1, b2, a0, a1, a2;
    switch (s->type) {
        case BQ_HP:   b0 = (1 + cs) / 2; b1 = -(1 + cs); b2 = b0; a0 = 1 + al; a1 = -2 * cs; a2 = 1 - al; break;
        case BQ_LP:   b0 = (1 - cs) / 2; b1 = 1 - cs; b2 = b0; a0 = 1 + al; a1 = -2 * cs; a2 = 1 - al; break;
        case BQ_PEAK: b0 = 1 + al * A; b1 = -2 * cs; b2 = 1 - al * A; a0 = 1 + al / A; a1 = -2 * cs; a2 = 1 - al / A; break;
        default: {   /* low shelf, S = 1 */
            double sq = 2 * sqrt(A) * al;
            b0 = A * ((A + 1) - (A - 1) * cs + sq); b1 = 2 * A * ((A - 1) - (A + 1) * cs); b2 = A * ((A + 1) - (A - 1) * cs - sq);
            a0 = (A + 1) + (A - 1) * cs + sq; a1 = -2 * ((A - 1) + (A + 1) * cs); a2 = (A + 1) + (A - 1) * cs - sq;
        }
    }
    bq_coef_t c = {b0 / a0, b1 / a0, b2 / a0, a1 / a0, a2 / a0};
    return c;
}

/* |H| of a chain at f, for level matching. */
static double cab_mag(const bq_coef_t *c, int n, double f, double sr) {
    double w = 2.0 * M_PI * f / sr, m = 1.0;
    double cr1 = cos(w), ci1 = -sin(w), cr2 = cos(2 * w), ci2 = -sin(2 * w);
    for (int k = 0; k < n; k++) {
        double nr = c[k].b0 + c[k].b1 * cr1 + c[k].b2 * cr2, ni = c[k].b1 * ci1 + c[k].b2 * ci2;
        double dr = 1.0 + c[k].a1 * cr1 + c[k].a2 * cr2, di = c[k].a1 * ci1 + c[k].a2 * ci2;
        m *= sqrt((nr * nr + ni * ni) / (dr * dr + di * di));
    }
    return m;
}

/* The gain that makes a chain average 0 dB over 100 Hz - 2 kHz (in power, on
 * a log grid) — the same match tools/gen_cabs.py gave the recorded ones. */
static double cab_norm(const bq_coef_t *c, int n, double sr) {
    double p = 0; int k = 0;
    for (double f = 100.0; f <= 2000.0; f *= 1.05, k++) { double m = cab_mag(c, n, f, sr); p += m * m; }
    return 1.0 / sqrt(p / k);
}
