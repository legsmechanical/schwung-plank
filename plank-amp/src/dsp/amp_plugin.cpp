/*
 * Plank AMP — a light bass amp and speaker cabinet for Schwung / Move. An
 * audio_fx, built to sit behind Plank (but any bass works).
 *
 * Six voices: an Ampeg SVT preamp (GxSVT, svt_voice.h), a SansAmp Bass
 * Driver (Bass21, faust/amp_sansamp.dsp), Glass (our CMOS drive,
 * faust/amp_glass.dsp), and Clean, Vintage and Sub on Guitarix's tube and
 * tone-stack models (https://guitarix.org; GPL-2.0-or-later). The Faust ones
 * are compiled to their own classes by scripts/gen_dsp.sh (generated/, never
 * hand-edited); only the voice in use runs — at TWICE the sample rate, between two half-band filters, so the
 * tubes alias less.
 *
 * What makes it a BASS amp, beyond the voicings:
 *   Comp    a compressor in front of the amp, the way a bass is almost
 *           always played into one.
 *   Blend   a crossover at 200 Hz: below it, the amp's lows crossfade to a
 *           clean DI's; above it, always the amp. A driven voice keeps its
 *           grit on top while the fundamental stays clean and whole, as a
 *           modern bass drive does it — and like one, it sits in front of
 *           the cabinet: the clean lows still go through the box.
 *           It is a crossfade, not a sum: each voice shifts the low end's
 *           phase its own way (measured -160..+135 degrees at 50 Hz), so a
 *           DI ADDED under the amp cancelled on some voices.
 *
 * Everything here runs on the audio callback: no allocation past
 * create_instance, no file I/O, no logging.
 */
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <new>

#include "faust_shim.h"
/* Guitarix marks its tables for a real-time memory section; nothing here needs it. */
#define __rt_data
#include "generated/dsp_amp_clean.hpp"
#include "generated/dsp_amp_vintage.hpp"
#include "svt_voice.h"           /* Ampeg SVT preamp: GxSVT, GPL-3.0 */
#include "generated/dsp_amp_sansamp.hpp"   /* SansAmp Bass Driver: Bass21 (bass21.dsp AGPL-3.0+) */
#include "generated/dsp_amp_glass.hpp"
#include "generated/dsp_amp_sub.hpp"
#include "bass_cabs.h"
#include "width.h"
#include "room.h"
/* The host headers are C11; its layout checks are static_assert in C++. */
#define _Static_assert static_assert
#include "audio_fx_api_v2.h"
#undef _Static_assert

#define AMP_SR     44100
#define AMP_BLOCK  128
#define DI_DELAY_MAX 1024              /* Blend's DI delay ring (see kPhaseFit) */

/* ======================================================================== *
 *  Parameters
 * ======================================================================== */
/* Six amps for the genres Plank PLAYER plays:
 *   Clean    a modern clean head       funk, disco, slap, country
 *   Vintage  a flip-top valve amp      Motown, soul, reggae, jazz
 *   SVT      an Ampeg SVT preamp (GxSVT, svt_voice.h)   rock, punk, metal, Motown
 *   SansAmp  a Tech 21 Bass Driver DI (Bass21, amp_sansamp.dsp)  post-punk, goth, garage, new wave
 *   Glass    a Microtubes-style CMOS bass drive (amp_glass.dsp)   metal, hardcore, modern
 *   Sub      round and deep            dub, hip-hop, house */
static const char *kVoiceOpts[] = {"Clean", "Vintage", "SVT", "SansAmp", "Glass", "Sub"};
#define N_VOICES 6
/* DI is no cabinet: the amp straight into the desk. */
/* The cabinets are models (bass_cabs.h): biquads for the shape, fitted to
 * reference captures of a real 8x10, then a short FIR for the grain — cone
 * break-up and the box's reflections (bass_cab_tex.h). Guitarix's are guitar
 * cabinets, gone below 80 Hz. */
static const char *kCabOpts[] = {"DI", "8x10", "4x10", "1x15"};
#define N_CABS 4
#define CAB_NONE 0

/* Each voice's output trim, so that switching voice at the same Gain is a
 * change of character, not of loudness: measured with tests/amp_test's Plank
 * line at Gain 50, the 4x10, flat EQ, Blend 0, Comp 0, to about -18 dBFS RMS
 * (scripts/test.sh calibrate). */
static const float kVoiceTrimDb[N_VOICES] = {10.9f, -4.8f, -4.9f, -1.2f, -8.4f, 12.8f};

enum Kind { K_ENUM, K_NUM };
typedef struct {
    const char *key, *name, *zone;    /* zone: the Faust slider, or NULL (the wrapper's) */
    Kind kind; float min, max, def; const char *unit;
} param_def_t;

static const param_def_t PARAMS[] = {
    {"voice",    "Voice",    NULL,                    K_ENUM,   0,   5,   2, NULL},
    {"gain",     "Gain",     "Gain",                  K_NUM,    0, 100,  50, "%"},
    {"bass",     "Bass",     ".amp.tonestack.Bass",   K_NUM,    0, 100,  50, "%"},
    {"mid",      "Mid",      ".amp.tonestack.Middle", K_NUM,    0, 100,  50, "%"},
    {"treble",   "Treble",   ".amp.tonestack.Treble", K_NUM,    0, 100,  50, "%"},
    {"blend",    "Blend",    NULL,                    K_NUM,    0, 100,  50, "%"},
    {"comp",     "Comp",     NULL,                    K_NUM,    0, 100,  30, "%"},
    {"cab",      "Cab",      NULL,                    K_ENUM,   0,   3,   1, NULL},
    {"level",    "Level",    NULL,       K_NUM,  -24,  12,   0, "dB"},
    /* Appended, so older state blobs keep their order. Width: the amp made
     * stereo above 250 Hz (width.h); Room: the space the cabinet is played
     * in (room.h). Both 0: mono and dry, one miked cabinet. */
    {"width",    "Width",    NULL,                    K_NUM,    0, 100,   0, "%"},
    {"room",     "Room",     NULL,                    K_NUM,    0, 100,   0, "%"},
};
#define N_PARAMS ((int)(sizeof(PARAMS) / sizeof(PARAMS[0])))

static int enum_opts(const char *key, const char *const **opts) {
    if (!strcmp(key, "voice")) { *opts = kVoiceOpts; return N_VOICES; }
    if (!strcmp(key, "cab"))   { *opts = kCabOpts;   return N_CABS; }
    *opts = NULL; return 0;
}
static int pidx(const char *key) {
    for (int i = 0; i < N_PARAMS; i++) if (!strcmp(PARAMS[i].key, key)) return i;
    return -1;
}

/* ======================================================================== *
 *  2x oversampling: one windowed-sinc half-band FIR each way
 * ======================================================================== */
#define HB 47                        /* taps; those an EVEN distance from the centre are zero */
typedef struct {
    float h[HB];
    float z[2 * HB]; int p;          /* doubled ring: a contiguous window, no wrap */
} halfband_t;

static void hb_init(halfband_t *f) {
    for (int i = 0; i < HB; i++) {
        int k = i - HB / 2;
        double s = k ? sin(M_PI * k / 2) / (M_PI * k) : 0.5;
        double w = 0.42 - 0.5 * cos(2 * M_PI * i / (HB - 1)) + 0.08 * cos(4 * M_PI * i / (HB - 1));
        f->h[i] = (float)(s * w);
    }
    memset(f->z, 0, sizeof f->z); f->p = 0;
}
static inline float hb_run(halfband_t *f, float x) {
    f->z[f->p] = f->z[f->p + HB] = x;
    const float *w = &f->z[f->p + 1];        /* oldest .. newest */
    float a = f->h[HB / 2] * w[HB / 2];
    for (int i = 0; i < HB; i += 2) a += f->h[i] * w[HB - 1 - i];   /* k = i - 23 odd */
    if (++f->p == HB) f->p = 0;
    return a;
}

/* ======================================================================== *
 *  Instance
 * ======================================================================== */
/* The five amps, behind one interface. */
static dsp *new_voice(int v) {
    switch (v) {
        case 0: return new (std::nothrow) DSP_Amp_clean();
        case 1: return new (std::nothrow) DSP_Amp_vintage();
        case 2: return new (std::nothrow) SvtVoice();
        case 3: return new (std::nothrow) DSP_Amp_sansamp();
        case 4: return new (std::nothrow) DSP_Amp_glass();
        default: return new (std::nothrow) DSP_Amp_sub();
    }
}

#define FADE      352                 /* a voice change crossfades over 8 ms */

typedef struct {
    dsp        *amp[N_VOICES];
    ZoneMap     zones[N_VOICES];
    float       value[N_PARAMS];
    halfband_t  up, down[N_VOICES];
    int         cur, prev, fade;      /* the amp playing, the one fading out, frames left */
    /* Blend: the crossover's filter states — DI low, amp low, amp high */
    float       zdl[2][2], zal[2][2], zah[2][2];
    float       blend_g;              /* Blend 0..1, approached across a block */
    float       ap_c[3], ap_z[3];     /* the DI's all-passes: coefficient, state */
    float       ap_sign; int ap_for;  /* ... for which voice*N_CABS+cab (-1: none yet) */
    int         ap_delay;             /* ... and the delay, in samples */
    float       dl[DI_DELAY_MAX]; int dl_pos;
    int         no_ap;                /* tests: measure without them */
    /* Comp: a feed-forward compressor in front of the amp */
    float       env;                  /* the level it follows, as power */
    float       comp_g;               /* the gain it applies now */
    int         cab;                  /* index into kBassCabs, or -1 for none (DI) */
    bq_coef_t   cab_c[CAB_MAX_BQ];    /* its biquads ... */
    double      cab_z[CAB_MAX_BQ][2]; /* ... their states (double: a 40 Hz high-pass at 44.1k) */
    int         cab_n;
    float       cab_g;                /* its level match */
    float       cab_rev[CAB_TEX_TAPS];      /* its texture FIR, reversed: a forward dot product */
    float       cab_hist[2 * CAB_TEX_TAPS]; int cab_pos;   /* doubled ring: a contiguous window */
    float       out_g;                /* the output gain, approached across a block */
    width_t     width;
    room_t      room;
    int         quiet;                /* blocks of silence in and out: stop computing */
    int         live;                 /* has played audio: a voice change crossfades */
} amp_t;

#define AMP_SLEEP_BLOCKS 172          /* ~0.5 s: past every tail the cabinet and filters have */

static float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
static float val(const amp_t *a, const char *key);

static void choose_cab(amp_t *a) {
    int c = (int)val(a, "cab");
    int m = c == CAB_NONE ? -1 : c - 1;
    if (m == a->cab) return;
    a->cab = m;
    a->cab_n = m < 0 ? 0 : kBassCabs[m].n;
    for (int k = 0; k < a->cab_n; k++) a->cab_c[k] = bq_make(&kBassCabs[m].s[k], AMP_SR);
    a->cab_g = m < 0 ? 1.0f : (float)cab_norm(a->cab_c, a->cab_n, AMP_SR);
    memset(a->cab_z, 0, sizeof a->cab_z);
    if (m >= 0) for (int k = 0; k < CAB_TEX_TAPS; k++) a->cab_rev[k] = kCabTex[m][CAB_TEX_TAPS - 1 - k];
    memset(a->cab_hist, 0, sizeof a->cab_hist); a->cab_pos = 0;
}

/* Blend's crossover: Linkwitz-Riley at 200 Hz (two Butterworth sections
 * each way), whose low and high halves sum flat. */
typedef struct { float b[3], a[2]; } bq_t;
static bq_t bq_design(int high) {
    double w = 2 * M_PI * 200.0 / AMP_SR, cs = cos(w), al = sin(w) / (2 * 0.70710678), a0 = 1 + al;
    bq_t q;
    if (high) { q.b[0] = (float)((1 + cs) / 2 / a0); q.b[1] = (float)(-(1 + cs) / a0); }
    else      { q.b[0] = (float)((1 - cs) / 2 / a0); q.b[1] = (float)((1 - cs) / a0); }
    q.b[2] = q.b[0]; q.a[0] = (float)(-2 * cs / a0); q.a[1] = (float)((1 - al) / a0);
    return q;
}
static inline float biquad(const bq_t *q, float *z, float x) {
    float y = q->b[0] * x + z[0];
    z[0] = q->b[1] * x - q->a[0] * y + z[1];
    z[1] = q->b[2] * x - q->a[1] * y;
    return y;
}
/* The DI's level against each voice's own lows (after its trim), so that
 * Blend changes how clean the bottom is, not how loud: measured on tests/
 * amp_test's Plank line, 35-120 Hz, Blend 0 against 100, the 4x10
 * (scripts/test.sh calibrate). A driven voice's lows do not follow its trim. */
/* ... and the DI's PHASE against theirs. Each voice and cabinet turns the
 * low end's phase its own way, and a crossfade between two signals out of
 * phase has a hole in the middle (measured 3-7 dB at Blend 50). So the DI
 * goes through what the amp does to the phase below the crossover: a polarity,
 * a delay (the driven voices hold their lows back as much as 10 ms) and up to
 * three first-order all-passes (corner Hz, 0 = none), fitted to the measured
 * phase over 30-180 Hz by tools/fit_phase.py. */
typedef struct { float sign; int delay; float fc[3]; } phase_fit_t;
#include "phase_fit.h"

static const float kDiMatchDb[N_VOICES] = {6.5f, 6.7f, 3.1f, 8.1f, 7.3f, 7.6f};

static void set_value(amp_t *a, int i, float v) {
    const param_def_t *p = &PARAMS[i];
    v = clampf(v, p->min, p->max);
    if (p->kind == K_ENUM) v = floorf(v + 0.5f);
    a->value[i] = v;
    a->quiet = 0;                     /* a change is worth hearing out */
    if (!strcmp(p->key, "voice") && (int)v != a->cur) {
        /* while playing, the amps crossfade; before anything has played (a
         * state being loaded) there is nothing to fade from */
        a->prev = a->cur; a->cur = (int)v; a->fade = a->live ? FADE : 0;
    }
    if (!strcmp(p->key, "voice") || !strcmp(p->key, "cab")) choose_cab(a);
    if (!p->zone) return;
    /* every amp gets every setting, so a voice change lands on the knobs as they are */
    float z = v / (strcmp(p->key, "gain") ? 100.0f : 1.0f);
    for (int k = 0; k < N_VOICES; k++) { FAUSTFLOAT *q = a->zones[k].find(p->zone); if (q) *q = (FAUSTFLOAT)z; }
}
static float val(const amp_t *a, const char *key) { return a->value[pidx(key)]; }

static float target_gain(const amp_t *a) {
    return powf(10.0f, (val(a, "level") + kVoiceTrimDb[(int)val(a, "voice")]) / 20.0f);
}
static const bq_t kLP = bq_design(0), kHP = bq_design(1);

static void amp_destroy(void *inst);

static void *amp_create(const char *dir, const char *cfg) {
    (void)dir; (void)cfg;
    amp_t *a = new (std::nothrow) amp_t();
    if (!a) return NULL;
    memset(a->value, 0, sizeof a->value);
    for (int k = 0; k < N_VOICES; k++) {
        a->amp[k] = new_voice(k);
        if (!a->amp[k]) { amp_destroy(a); return NULL; }
        a->amp[k]->init(2 * AMP_SR);
        a->amp[k]->buildUserInterface(&a->zones[k]);
        hb_init(&a->down[k]);
    }
    hb_init(&a->up);
    width_init(&a->width); room_init(&a->room);
    memset(a->zdl, 0, sizeof a->zdl); memset(a->zal, 0, sizeof a->zal); memset(a->zah, 0, sizeof a->zah);
    a->env = 0.0f; a->comp_g = 1.0f;
    memset(a->ap_z, 0, sizeof a->ap_z); a->ap_for = -2; a->no_ap = 0;
    memset(a->dl, 0, sizeof a->dl); a->dl_pos = 0; a->ap_delay = 0;
    a->cab = -2;
    a->cur = a->prev = (int)PARAMS[0].def; a->fade = 0;
    for (int i = 0; i < N_PARAMS; i++) set_value(a, i, PARAMS[i].def);
    a->cur = a->prev = (int)val(a, "voice"); a->fade = 0;
    a->out_g = target_gain(a);
    a->blend_g = val(a, "blend") / 100.0f;
    /* Run each amp on silence before it is heard: a tube stage starts from a
     * zero history, which is not where silence settles (each is biased off
     * centre), and a fresh amp put out a thump. */
    {
        float z[2 * AMP_BLOCK] = {0}, o[2 * AMP_BLOCK];
        for (int k = 0; k < N_VOICES; k++)
            for (int b = 0; b < 128; b++) { FAUSTFLOAT *ci[1] = {z}, *co[1] = {o}; a->amp[k]->compute(2 * AMP_BLOCK, ci, co); }
    }
    a->quiet = 0;
    return a;
}
static void amp_destroy(void *inst) {
    amp_t *a = (amp_t *)inst;
    if (!a) return;
    for (int k = 0; k < N_VOICES; k++) delete a->amp[k];
    delete a;
}

/* A ringing filter chain decays into denormals, which cost many times a
 * normal multiply on ARM. Flush them to zero for the duration of the block. */
#if defined(__aarch64__)
static inline uint64_t fpcr_get(void) { uint64_t v; __asm__ __volatile__("mrs %0, fpcr" : "=r"(v)); return v; }
static inline void fpcr_set(uint64_t v) { __asm__ __volatile__("msr fpcr, %0" : : "r"(v)); }
#define DENORMALS_OFF() uint64_t fpcr_saved = fpcr_get(); fpcr_set(fpcr_saved | (1ull << 24))
#define DENORMALS_RESTORE() fpcr_set(fpcr_saved)
#else
#define DENORMALS_OFF()
#define DENORMALS_RESTORE()
#endif

/* One amp on n frames: up to 2x, the amp, back down. */
static void run_amp(amp_t *a, int k, halfband_t *up, const float *x, float *y, int n, float *os) {
    for (int i = 0; i < n; i++) { os[2 * i] = hb_run(up, 2.0f * x[i]); os[2 * i + 1] = hb_run(up, 0.0f); }
    FAUSTFLOAT *ci[1] = {os}, *co[1] = {os};
    a->amp[k]->compute(2 * n, ci, co);
    for (int i = 0; i < n; i++) { hb_run(&a->down[k], os[2 * i]); y[i] = hb_run(&a->down[k], os[2 * i + 1]); }
}

static void amp_process(void *inst, int16_t *audio, int frames) {
    amp_t *a = (amp_t *)inst;
    if (!a || !audio || frames <= 0) return;
    DENORMALS_OFF();
    float x[AMP_BLOCK], y[AMP_BLOCK], y2[AMP_BLOCK], di[AMP_BLOCK];
    float os[2 * AMP_BLOCK];      /* Faust computes in double inside; its I/O is float */
    for (int off = 0; off < frames; off += AMP_BLOCK) {
        const int n = frames - off > AMP_BLOCK ? AMP_BLOCK : frames - off;
        int16_t *blk = audio + 2 * off;
        /* The amp is mono, like a guitar's cable: the two channels are summed. */
        int silent = 1;
        for (int i = 0; i < n; i++) {
            int s = blk[2 * i] + blk[2 * i + 1];
            if (s) silent = 0;
            x[i] = (float)s * (0.5f / 32768.0f);
        }
        if (silent && a->quiet >= AMP_SLEEP_BLOCKS) continue;   /* nothing in, nothing left ringing: the int16 stays 0 */
        a->live = 1;

        /* Comp: follow the level (3 ms up, 150 ms down) and pull everything
         * over the threshold down by the ratio, with makeup for half of what
         * it takes at the threshold. Comp 0 is out of the circuit. */
        const float comp = val(a, "comp") / 100.0f;
        if (comp > 0.0f) {
            const float thr_db = -14.0f - 22.0f * comp, ratio = 1.0f + 7.0f * comp;
            const float make_db = (-thr_db - 14.0f) * (1.0f - 1.0f / ratio) * 0.5f + 3.0f * comp;
            const float att = 1.0f - expf(-1.0f / (0.003f * AMP_SR)), rel = 1.0f - expf(-1.0f / (0.150f * AMP_SR));
            for (int i = 0; i < n; i++) {
                float p2 = x[i] * x[i];
                a->env += (p2 > a->env ? att : rel) * (p2 - a->env);
                if ((i & 7) == 0) {
                    float lvl = 10.0f * log10f(a->env + 1e-12f), over = lvl - thr_db;
                    float gr = over > 0.0f ? over * (1.0f - 1.0f / ratio) : 0.0f;
                    a->comp_g = powf(10.0f, (make_db - gr) / 20.0f);
                }
                x[i] *= a->comp_g;
            }
        }
        /* the DI's lows, at the level and the phase the amp's lows come out at */
        const float di_g = powf(10.0f, (kDiMatchDb[a->cur] + val(a, "level")) / 20.0f);
        const int fit = a->no_ap ? -1 : a->cur * N_CABS + (int)val(a, "cab");
        if (fit != a->ap_for) {
            a->ap_for = fit;
            const phase_fit_t *pf = fit < 0 ? NULL : &kPhaseFit[fit];
            a->ap_sign = pf ? pf->sign : 1.0f;
            a->ap_delay = pf ? pf->delay : 0;
            for (int k = 0; k < 3; k++) {
                float fc = pf ? pf->fc[k] : 0.0f;
                float t = fc > 0.0f ? tanf((float)M_PI * fc / AMP_SR) : 1.0f;
                a->ap_c[k] = fc > 0.0f ? (t - 1.0f) / (t + 1.0f) : 0.0f;   /* fc 0: c = 0 is a pure delay of 1 */
                if (fc <= 0.0f) a->ap_c[k] = 2.0f;                         /* marker: skip */
            }
        }
        for (int i = 0; i < n; i++) {
            float d = biquad(&kLP, a->zdl[1], biquad(&kLP, a->zdl[0], x[i] * di_g));
            for (int k = 0; k < 3; k++) {
                if (a->ap_c[k] > 1.5f) continue;
                /* y = c*x + z;  z = x - c*y   (H = (c + z^-1) / (1 + c z^-1)) */
                float yv = a->ap_c[k] * d + a->ap_z[k];
                a->ap_z[k] = d - a->ap_c[k] * yv;
                d = yv;
            }
            /* the delay: a ring the length of the longest */
            a->dl[a->dl_pos] = d;
            int rd = a->dl_pos - a->ap_delay; if (rd < 0) rd += DI_DELAY_MAX;
            d = a->dl[rd];
            if (++a->dl_pos == DI_DELAY_MAX) a->dl_pos = 0;
            di[i] = d * a->ap_sign;
        }

        if (a->fade > 0) {
            /* A voice change: both amps run, crossfaded, the upsampled input shared. */
            halfband_t up2 = a->up;
            run_amp(a, a->prev, &up2, x, y2, n, os);
            run_amp(a, a->cur, &a->up, x, y, n, os);
            for (int i = 0; i < n; i++) {
                float t = a->fade > 0 ? 1.0f - (float)a->fade / FADE : 1.0f;
                y[i] = y[i] * t + y2[i] * (1.0f - t);
                if (a->fade > 0) a->fade--;
            }
        } else {
            run_amp(a, a->cur, &a->up, x, y, n, os);
        }

        float peak = 0.0f;
        const float g_to = target_gain(a), g_inc = (g_to - a->out_g) / (float)n;
        const float b_to = val(a, "blend") / 100.0f, b_inc = (b_to - a->blend_g) / (float)n;
        float g = a->out_g, bl = a->blend_g;
        for (int i = 0; i < n; i++) {
            float v = y[i];
            /* Blend: the amp's lows crossfade to the DI's; its highs stay. In
             * FRONT of the cabinet, as a blend pedal sits in front of the amp's
             * speaker: the clean lows still go through the box. (Mixed after
             * it, they were a desk DI under the mic, and the low end — where
             * a cabinet is most itself — sounded like no cabinet at all.) */
            v *= g;
            float lo = biquad(&kLP, a->zal[1], biquad(&kLP, a->zal[0], v));
            float hi = biquad(&kHP, a->zah[1], biquad(&kHP, a->zah[0], v));
            v = hi + lo * (1.0f - bl) + di[i] * bl;
            /* the cabinet */
            if (a->cab >= 0) {
                double u = v;
                for (int k = 0; k < a->cab_n; k++) {          /* transposed direct form II */
                    const bq_coef_t *c = &a->cab_c[k]; double *z = a->cab_z[k];
                    double o = c->b0 * u + z[0];
                    z[0] = c->b1 * u - c->a1 * o + z[1];
                    z[1] = c->b2 * u - c->a2 * o;
                    u = o;
                }
                const int L = CAB_TEX_TAPS;               /* ... and its grain */
                a->cab_hist[a->cab_pos] = a->cab_hist[a->cab_pos + L] = (float)u * a->cab_g;
                const float *w = &a->cab_hist[a->cab_pos + 1];         /* oldest .. newest */
                float acc = 0.0f;
                for (int k = 0; k < L; k++) acc += a->cab_rev[k] * w[k];
                if (++a->cab_pos == L) a->cab_pos = 0;
                v = acc;
            }
            y[i] = v;
            g += g_inc; bl += b_inc;
        }
        a->out_g = g_to; a->blend_g = b_to;
        /* Width and Room: at 0 both, mono and dry, like one miked cabinet */
        float lr[2 * AMP_BLOCK];
        width_process(&a->width, val(a, "width"), y, lr, n);
        room_process(&a->room, val(a, "room"), y, lr, n);
        for (int i = 0; i < 2 * n; i++) {
            float m = fabsf(lr[i]); if (m > peak) peak = m;
            /* Hard clip at full scale: wrapping an int16 turns an overshoot into a click. */
            blk[i] = (int16_t)lrintf(clampf(lr[i], -1.0f, 1.0f) * 32767.0f);
        }
        if (silent && peak < 1.0e-5f) { if (a->quiet < AMP_SLEEP_BLOCKS) a->quiet++; }
        else a->quiet = 0;
    }
    DENORMALS_RESTORE();
}

/* ======================================================================== *
 *  Parameters, pages, state
 * ======================================================================== */
static int param_json(char *buf, int len, int i) {
    const param_def_t *d = &PARAMS[i];
    if (d->kind == K_ENUM) {
        const char *const *opts; int no = enum_opts(d->key, &opts);
        int n = snprintf(buf, len, "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"enum\",\"options\":[", d->key, d->name);
        for (int k = 0; k < no && n < len; k++) n += snprintf(buf + n, len - n, "%s\"%s\"", k ? "," : "", opts[k]);
        if (n < len) n += snprintf(buf + n, len - n, "],\"default\":\"%s\"}", opts[(int)d->def]);
        return n;
    }
    /* `max` is declared on percent params deliberately: without it the shared
     * formatter assumes 0..1 and renders 50 as 5000%. */
    return snprintf(buf, len, "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"int\",\"min\":%d,\"max\":%d,\"default\":%d,\"step\":1,\"unit\":\"%s\"}",
                    d->key, d->name, (int)d->min, (int)d->max, (int)d->def, d->unit);
}
static int build_params(char *buf, int len) {
    int n = snprintf(buf, len, "[");
    for (int i = 0; i < N_PARAMS && n < len - 512; i++) { if (i) n += snprintf(buf + n, len - n, ","); n += param_json(buf + n, len - n, i); }
    return n + snprintf(buf + n, len - n, "]");
}
/* One page. The eight knobs are the amp; Level, Width and Room are in the list below them. */
static int build_hierarchy(char *buf, int len) {
    int n = snprintf(buf, len, "{\"modes\":null,\"levels\":{\"root\":{\"label\":\"Plank AMP\",\"params\":");
    n += build_params(buf + n, len - n);
    return n + snprintf(buf + n, len - n, ",\"knobs\":[\"voice\",\"gain\",\"bass\",\"mid\",\"treble\",\"blend\",\"comp\",\"cab\"]}}}");
}

static void amp_set_param(void *inst, const char *key, const char *v) {
    amp_t *a = (amp_t *)inst;
    if (!a || !key || !v) return;
    if (!strcmp(key, "_no_ap")) { a->no_ap = atoi(v); return; }     /* tests only */
    if (!strcmp(key, "state")) {
        for (int i = 0; i < N_PARAMS; i++) {
            char s[32]; snprintf(s, sizeof s, "\"%s\":", PARAMS[i].key);
            const char *q = strstr(v, s);
            if (q) set_value(a, i, (float)atof(q + strlen(s)));
        }
        return;
    }
    int i = pidx(key);
    if (i < 0) return;
    if (PARAMS[i].kind == K_ENUM) {          /* the host speaks an enum by name or by index */
        const char *const *opts; int no = enum_opts(key, &opts);
        for (int k = 0; k < no; k++) if (!strcmp(v, opts[k])) { set_value(a, i, (float)k); return; }
    }
    char *end; float f = strtof(v, &end);
    if (end != v) set_value(a, i, f);
}

static int amp_get_param(void *inst, const char *key, char *buf, int len) {
    amp_t *a = (amp_t *)inst;
    if (!a || !key || !buf || len <= 0) return -1;
    if (!strcmp(key, "ui_hierarchy")) return build_hierarchy(buf, len);
    if (!strcmp(key, "chain_params")) return build_params(buf, len);
    if (!strcmp(key, "name")) return snprintf(buf, len, "Plank AMP");
    if (!strcmp(key, "state")) {
        int n = snprintf(buf, len, "{");
        for (int i = 0; i < N_PARAMS; i++) n += snprintf(buf + n, len - n, "%s\"%s\":%g", i ? "," : "", PARAMS[i].key, a->value[i]);
        return n + snprintf(buf + n, len - n, "}");
    }
    int i = pidx(key);
    if (i < 0) return -1;              /* NEGATIVE for an unknown key: 0 would claim the value is "" */
    if (PARAMS[i].kind == K_ENUM) { const char *const *opts; enum_opts(key, &opts); return snprintf(buf, len, "%s", opts[(int)a->value[i]]); }
    return snprintf(buf, len, "%g", a->value[i]);
}

/* MIDI: Plank PLAYER's presets set the amp with these CCs. Both hosts give
 * an audio effect, through move_audio_fx_on_midi, what a MIDI effect returns
 * when a note arrives — so PLAYER sends them with the first note after a
 * preset loads, before that note sounds. A CC here is the same as turning the
 * knob: it is saved with the set. Numbers Plank ignores. */
enum { AMP_CC_BLEND = 9, AMP_CC_LEVEL = 12, AMP_CC_CAB = 14, AMP_CC_COMP = 15, AMP_CC_ROOM = 16, AMP_CC_WIDTH = 17,
       AMP_CC_VOICE = 85, AMP_CC_GAIN = 86, AMP_CC_BASS = 87, AMP_CC_MID = 89, AMP_CC_TREBLE = 90 };

extern "C" void move_audio_fx_on_midi(void *inst, const uint8_t *msg, int len, int source) {
    amp_t *a = (amp_t *)inst;
    (void)source;
    if (!a || len < 3 || (msg[0] & 0xF0) != 0xB0) return;
    const float v = msg[2], pct = v * 100.0f / 127.0f;
    const char *key = NULL; float to = 0.0f;
    switch (msg[1]) {
        case AMP_CC_VOICE:    key = "voice";    to = v; break;
        case AMP_CC_CAB:      key = "cab";      to = v; break;
        case AMP_CC_ROOM:     key = "room";     to = pct; break;
        case AMP_CC_WIDTH:    key = "width";    to = pct; break;
        case AMP_CC_GAIN:     key = "gain";     to = pct; break;
        case AMP_CC_BASS:     key = "bass";     to = pct; break;
        case AMP_CC_MID:      key = "mid";      to = pct; break;
        case AMP_CC_TREBLE:   key = "treble";   to = pct; break;
        case AMP_CC_BLEND:    key = "blend";    to = pct; break;
        case AMP_CC_COMP:     key = "comp";     to = pct; break;
        case AMP_CC_LEVEL:    key = "level";    to = -24.0f + v * 36.0f / 127.0f; break;
        default: return;
    }
    set_value(a, pidx(key), floorf(to + 0.5f));
}

static audio_fx_api_v2_t g_api;

extern "C" audio_fx_api_v2_t *move_audio_fx_init_v2(const host_api_v1_t *host) {
    (void)host;
    memset(&g_api, 0, sizeof g_api);
    g_api.api_version      = AUDIO_FX_API_VERSION_2;
    g_api.create_instance  = amp_create;
    g_api.destroy_instance = amp_destroy;
    g_api.process_block    = amp_process;
    g_api.set_param        = amp_set_param;
    g_api.get_param        = amp_get_param;
    g_api.on_midi          = NULL;
    return &g_api;
}
