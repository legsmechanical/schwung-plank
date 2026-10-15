/*
 * SVT: the preamp of an Ampeg SVT bass amp, bright channel (61XX series), as
 * modelled by Hermann Meyer in GxSVT.lv2 (https://github.com/brummer10/GxSVT.lv2,
 * GPL-3.0, commit f69e9235, 2023-03-08): src/dsp/gxsvt/, its stages copied
 * verbatim. Each stage is a circuit discretised by Guitarix's DK builder and
 * computes at whatever rate it is given, so it runs at PLANK AMP's 2x rate
 * like the Faust voices.
 *
 * GxSVT's chain is input stage -> volume (+ Ultra Lo / Ultra Hi switch
 * variants) -> Bass/Treble -> Middle (three frequency variants) -> output
 * stage -> power valves -> cabinet. Used here at its defaults — switches in
 * their first positions, which is the SVT's own flat setting — and without
 * GxSVT's cabinet: PLANK AMP's bass cabinets follow every voice.
 *
 * Wrapped as the same `dsp` the Faust voices are, so the wrapper drives it
 * the same way: Gain is the SVT's volume (which IS its gain: the preamp
 * overdrives as it goes up), Bass / Middle / Treble its tone controls.
 */
#pragma once
#include <cstdint>
#include <cmath>
#include "faust_shim.h"

/* What the dsp2cc-generated stages expect from Guitarix's build. */
#ifndef always_inline
#define always_inline inline __attribute__((always_inline))
#endif
#ifndef __rt_func
#define __rt_func
#endif
#ifndef N_
#define N_(s) (s)
#endif
/* Guitarix's own min/max take mixed types (min(192000, max(1, rate))). */
namespace gxsvt_compat {
template <class A, class B> static inline auto max(A a, B b) -> decltype(a + b) { return a > b ? a : b; }
template <class A, class B> static inline auto min(A a, B b) -> decltype(a + b) { return a < b ? a : b; }
}
using gxsvt_compat::min; using gxsvt_compat::max;
template <int N> static inline double faustpower(double x) { double r = 1.0; for (int i = 0; i < N; i++) r *= x; return r; }

typedef enum { EFFECTS_OUTPUT, EFFECTS_INPUT, BYPASS, BASS, MIDDLE, TREBLE, VOLUME,
               LOWSWITCH, MIDSWITCH, HIGHSWITCH, CABSWITCH } PortIndex;
#include "gxsvt/gx_pluginlv2.h"
#include "gxsvt/ampegsvtp1.cc"
#include "gxsvt/ampegsvtp2.cc"
#include "gxsvt/ampegsvtp3.cc"
#include "gxsvt/ampegsvtp4_1.cc"
#include "gxsvt/ampegsvtp5.cc"
#include "gxsvt/valve.cc"

class SvtVoice : public dsp {
    PluginLV2 *p1, *p2, *p3, *p4, *p5, *pv;
    float bass = 0.5f, middle = 0.5f, treble = 0.5f, volume = 0.5f;
    float gain_pct = 50.0f;                  /* the wrapper's Gain zone, 0..100 */
    int sr = 88200;
  public:
    SvtVoice() {
        p1 = ampegsvtp1::plugin(); p2 = ampegsvtp2::plugin(); p3 = ampegsvtp3::plugin();
        p4 = ampegsvtp4_1::plugin(); p5 = ampegsvtp5::plugin(); pv = valve::plugin();
        p2->connect_ports(VOLUME, &volume, p2);
        p3->connect_ports(BASS, &bass, p3);
        p3->connect_ports(TREBLE, &treble, p3);
        p4->connect_ports(MIDDLE, &middle, p4);
    }
    ~SvtVoice() {
        PluginLV2 *all[6] = {p1, p2, p3, p4, p5, pv};
        for (PluginLV2 *p : all) p->delete_instance(p);
    }
    int getNumInputs() override { return 1; }
    int getNumOutputs() override { return 1; }
    void buildUserInterface(UI *ui) override {
        ui->openVerticalBox("svt");
        ui->addHorizontalSlider("Gain", &gain_pct, 50, 0, 100, 0.1f);
        ui->addVerticalSlider(".amp.tonestack.Bass", &bass, 0.5f, 0, 1, 0.01f);
        ui->addVerticalSlider(".amp.tonestack.Middle", &middle, 0.5f, 0, 1, 0.01f);
        ui->addVerticalSlider(".amp.tonestack.Treble", &treble, 0.5f, 0, 1, 0.01f);
        ui->closeBox();
    }
    int getSampleRate() override { return sr; }
    void init(int rate) override { instanceInit(rate); }
    void instanceInit(int rate) override { instanceConstants(rate); instanceClear(); }
    void instanceConstants(int rate) override {
        sr = rate;
        PluginLV2 *all[6] = {p1, p2, p3, p4, p5, pv};
        for (PluginLV2 *p : all) p->set_samplerate((uint32_t)rate, p);
    }
    void instanceResetUserInterface() override {}
    void instanceClear() override {
        PluginLV2 *all[6] = {p1, p2, p3, p4, p5, pv};
        for (PluginLV2 *p : all) if (p->clear_state) p->clear_state(p);
    }
    dsp *clone() override { return new SvtVoice(); }
    void metadata(Meta *) override {}
    void compute(int n, FAUSTFLOAT **in, FAUSTFLOAT **out) override {
        volume = gain_pct / 100.0f;
        if (out[0] != in[0]) memcpy(out[0], in[0], sizeof(float) * (size_t)n);
        float *b = out[0];
        p1->mono_audio(n, b, b, p1);
        p2->mono_audio(n, b, b, p2);
        p3->mono_audio(n, b, b, p3);
        p4->mono_audio(n, b, b, p4);
        p5->mono_audio(n, b, b, p5);
        pv->mono_audio(n, b, b, pv);
    }
};
