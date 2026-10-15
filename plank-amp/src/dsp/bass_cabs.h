/*
 * PLANK AMP's bass cabinets: models, not recordings.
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
 * Judgement, not measurement, past the first step: the break-up peaks and
 * box resonances are where those cabinets are known to put them, not
 * captures of any particular one. Each is level-matched over 100 Hz - 2 kHz
 * at create, so changing cabinet changes the tone, not the loudness.
 */
#pragma once
#include <cmath>

enum { BQ_HP, BQ_LP, BQ_PEAK, BQ_LOWSHELF };
typedef struct { int type; double f, q, db; } bq_spec_t;
typedef struct { const char *name; int n; bq_spec_t s[8]; } cab_spec_t;

static const cab_spec_t kBassCabs[] = {
    /* 8x10, sealed (the classic 810): eight 10" drivers, Legend B810 class
     * (Fs 52 Hz, Qts 0.65) in one large sealed box: fc ~58 Hz, Qtc ~0.85 — a
     * little hump just above it. The big box thumps at ~220 Hz; eight cones
     * comb at the microphone, so the top falls sooner than one 10" does. */
    {"8x10", 7, {
        {BQ_HP, 58.0, 0.85, 0},
        {BQ_PEAK, 220.0, 1.0, 2.5},
        {BQ_PEAK, 2400.0, 2.0, 3.0},          /* break-up */
        {BQ_PEAK, 3400.0, 3.0, -5.0},         /* ... and the hole after it */
        {BQ_LP, 4200.0, 0.9, 0},
        {BQ_LP, 5500.0, 0.7, 0},
        {BQ_PEAK, 900.0, 1.4, -1.5},
    }},
    /* 4x10, ported: four 10" drivers, tuned ~48 Hz, a 4th-order Butterworth
     * high-pass (two sections, Q 0.54 and 1.31). The 4x10's punch around
     * 100 Hz, and the bark of a single 10" breaking up at ~2.8 kHz. */
    {"4x10", 7, {
        {BQ_HP, 48.0, 0.541, 0},
        {BQ_HP, 48.0, 1.307, 0},
        {BQ_PEAK, 110.0, 1.2, 1.5},
        {BQ_PEAK, 2800.0, 2.0, 3.5},
        {BQ_PEAK, 3900.0, 3.0, -4.0},
        {BQ_LP, 4800.0, 0.9, 0},
        {BQ_LP, 6500.0, 0.7, 0},
    }},
    /* 1x15, ported: one 15" (Legend BP1525: Fs 32 Hz, Qts 0.48), tuned ~40
     * Hz with a softer alignment (sections Q 0.5 and 1.0: rounder, longer
     * bottom). The boxy scoop at ~400 Hz, a 15" breaking up at ~1.2 kHz and
     * gone by 2.5. */
    {"1x15", 8, {
        {BQ_HP, 40.0, 0.5, 0},
        {BQ_HP, 40.0, 1.0, 0},
        {BQ_PEAK, 85.0, 1.0, 2.0},
        {BQ_PEAK, 400.0, 1.2, -3.0},
        {BQ_PEAK, 1250.0, 1.5, 3.0},
        {BQ_PEAK, 1900.0, 2.5, -5.0},
        {BQ_LP, 2300.0, 0.8, 0},
        {BQ_LP, 3000.0, 0.7, 0},
    }},
};
#define N_BASS_CABS ((int)(sizeof(kBassCabs) / sizeof(kBassCabs[0])))
#define CAB_MAX_BQ 8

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
