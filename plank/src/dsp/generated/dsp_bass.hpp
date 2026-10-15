/* ------------------------------------------------------------
author: "Punk Labs LLC"
copyright: "2024 Punk Labs LLC"
name: "OneTrick CHONK Bass"
version: "1.0"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_Bass -dtl 65536 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __DSP_Bass_H__
#define  __DSP_Bass_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>
#ifndef FAUST_INT_WRAP
#define FAUST_INT_WRAP
inline int faust_wrap_add(int a, int b) { return int((unsigned int)a + (unsigned int)b); }
inline int faust_wrap_sub(int a, int b) { return int((unsigned int)a - (unsigned int)b); }
inline int faust_wrap_mul(int a, int b) { return int((unsigned int)a * (unsigned int)b); }
#endif


#ifndef FAUSTCLASS 
#define FAUSTCLASS DSP_Bass
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

#if defined(_WIN32)
#define RESTRICT __restrict
#else
#define RESTRICT __restrict__
#endif

class DSP_BassSIG0 {
	
  private:
	
	int iVec12[2];
	int iRec36[2];
	int fSampleRate;
	
  public:
	
	int getNumInputsDSP_BassSIG0() {
		return 0;
	}
	int getNumOutputsDSP_BassSIG0() {
		return 1;
	}
	
	void instanceInitDSP_BassSIG0(int sample_rate) {
		fSampleRate = sample_rate;
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			iVec12[l39] = 0;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			iRec36[l40] = 0;
		}
	}
	
	void fillDSP_BassSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = faust_wrap_add(i1, 1)) {
			iVec12[0] = 1;
			iRec36[0] = (faust_wrap_add(iVec12[1], iRec36[1])) % 65536;
			table[i1] = std::sin(9.58738e-05f * static_cast<float>(iRec36[0]));
			iVec12[1] = iVec12[0];
			iRec36[1] = iRec36[0];
		}
	}

};

static DSP_BassSIG0* newDSP_BassSIG0() { return (DSP_BassSIG0*)new DSP_BassSIG0(); }
static void deleteDSP_BassSIG0(DSP_BassSIG0* dsp) { delete dsp; }

static float DSP_Bass_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0DSP_BassSIG0[65536];

class DSP_Bass : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	float fConst11;
	float fConst12;
	float fConst13;
	float fConst14;
	float fConst15;
	float fConst16;
	float fConst17;
	float fConst18;
	float fConst19;
	int iVec0[2];
	float fConst20;
	float fConst21;
	float fConst22;
	float fConst23;
	float fConst24;
	float fConst25;
	float fConst26;
	float fConst27;
	FAUSTFLOAT fEntry0;
	float fConst28;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fButton0;
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fButton1;
	float fConst29;
	float fRec18[2];
	FAUSTFLOAT fButton2;
	float fRec19[2];
	float fConst30;
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT fHslider3;
	float fRec20[2];
	FAUSTFLOAT fEntry2;
	FAUSTFLOAT fEntry3;
	float fVec2[2];
	float fRec22[2];
	float fRec21[2];
	FAUSTFLOAT fEntry4;
	FAUSTFLOAT fEntry5;
	FAUSTFLOAT fEntry6;
	float fVec3[2];
	float fVec4[2];
	float fRec23[2];
	FAUSTFLOAT fButton3;
	float fRec24[2];
	FAUSTFLOAT fEntry7;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fEntry8;
	float fConst31;
	float fRec25[2];
	float fRec17[2];
	int IOTA0;
	float fConst32;
	float fRec5[2];
	float fConst33;
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	FAUSTFLOAT fButton4;
	float fRec27[2];
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT fEntry9;
	FAUSTFLOAT fHslider8;
	float fRec28[2];
	int iVec5[2];
	int iRec30[2];
	float fRec29[2];
	FAUSTFLOAT fHslider9;
	float fRec31[2];
	FAUSTFLOAT fButton5;
	float fRec32[2];
	FAUSTFLOAT fButton6;
	float fVec6[2];
	float fRec33[2];
	float fVec7[2];
	float fConst34;
	float fRec34[2];
	float fRec26[2];
	float fVec8[2];
	float fRec6[2];
	float fVec9[2];
	float fRec7[2];
	FAUSTFLOAT fEntry10;
	float fRec35[2];
	float fRec8[8192];
	float fRec9[2];
	float fRec10[2];
	float fVec10[2];
	float fRec11[2];
	float fVec11[2];
	float fConst35;
	float fRec12[2];
	int iVec13[2];
	float fConst36;
	float fRec37[2];
	float fConst37;
	float fRec38[2];
	float fConst38;
	float fRec39[2];
	float fConst39;
	float fRec40[2];
	int iVec14[2];
	int iRec41[2];
	float fConst40;
	float fConst41;
	float fConst42;
	FAUSTFLOAT fHslider10;
	float fRec43[2];
	int iRec44[2];
	float fConst43;
	float fVec15[2];
	float fRec45[2];
	float fRec46[2];
	float fVec16[3];
	float fRec42[2];
	float fRec47[2];
	float fConst44;
	int iRec52[2];
	float fConst45;
	int iConst46;
	int iRec53[2];
	float fVec17[2];
	float fRec51[2];
	float fRec54[2];
	float fRec50[2];
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fButton7;
	float fRec55[2];
	FAUSTFLOAT fButton8;
	float fRec56[2];
	FAUSTFLOAT fButton9;
	float fRec57[2];
	float fConst47;
	float fRec58[2];
	float fConst48;
	float fVec18[2];
	float fRec59[2];
	float fVec19[2];
	float fRec49[2];
	float fRec48[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fConst52;
	float fConst53;
	float fConst54;
	float fConst55;
	float fConst56;
	float fConst57;
	float fConst58;
	float fConst59;
	float fConst60;
	float fConst61;
	float fConst62;
	float fRec61[3];
	float fConst63;
	float fRec62[2];
	float fConst64;
	float fConst65;
	float fRec64[2];
	int iVec20[2];
	int iRec63[2];
	float fConst66;
	float fRec65[2];
	float fConst67;
	float fConst68;
	int iVec21[2];
	int iRec66[2];
	float fConst69;
	float fConst70;
	float fConst71;
	int iRec67[2];
	float fConst72;
	float fConst73;
	float fConst74;
	float fConst75;
	float fVec22[2];
	float fRec60[2];
	float fConst76;
	float fConst77;
	float fConst78;
	float fRec68[2];
	int iVec23[2];
	int iRec69[2];
	float fConst79;
	float fRec70[2];
	float fRec13[8192];
	float fVec24[2];
	float fRec14[2];
	float fVec25[8192];
	float fRec15[2];
	float fRec16[8192];
	FAUSTFLOAT fHslider12;
	float fVec26[2];
	float fConst80;
	float fRec4[2];
	float fConst81;
	float fRec3[2];
	float fConst82;
	float fConst83;
	float fRec2[3];
	float fConst84;
	float fConst85;
	float fConst86;
	float fVec27[2];
	float fRec1[2];
	float fConst87;
	float fRec0[2];
	
 public:
	DSP_Bass() {
	}
	
	DSP_Bass(const DSP_Bass&) = default;
	
	virtual ~DSP_Bass() = default;
	
	DSP_Bass& operator=(const DSP_Bass&) = default;
	
	void metadata(Meta* m) { 
		m->declare("analyzers.lib/name", "Faust Analyzer Library");
		m->declare("analyzers.lib/version", "1.4.0");
		m->declare("author", "Punk Labs LLC");
		m->declare("basics.lib/downSample:author", "Romain Michon");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/sAndH:author", "Romain Michon");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_Bass -dtl 65536 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("copyright", "2024 Punk Labs LLC");
		m->declare("delays.lib/fdelay4:author", "Julius O. Smith III");
		m->declare("delays.lib/fdelayltv:author", "Julius O. Smith III");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "1.2.0");
		m->declare("envelopes.lib/ar:author", "Yann Orlarey, Stéphane Letz");
		m->declare("envelopes.lib/author", "GRAME");
		m->declare("envelopes.lib/copyright", "GRAME");
		m->declare("envelopes.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("envelopes.lib/name", "Faust Envelope Library");
		m->declare("envelopes.lib/version", "1.3.0");
		m->declare("filename", "bass.dsp");
		m->declare("filters.lib/bandpass0_bandstop1:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass0_bandstop1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass0_bandstop1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/bandpass:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/dcblockerat:author", "Julius O. Smith III");
		m->declare("filters.lib/dcblockerat:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/dcblockerat:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass0_highpass1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/peak_eq:author", "Julius O. Smith III");
		m->declare("filters.lib/peak_eq:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/peak_eq:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/peak_eq_cq:author", "Julius O. Smith III");
		m->declare("filters.lib/peak_eq_cq:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/peak_eq_cq:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/pole:author", "Julius O. Smith III");
		m->declare("filters.lib/pole:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/pole:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/spectral_tilt:author", "Julius O. Smith III");
		m->declare("filters.lib/spectral_tilt:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/spectral_tilt:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1sb:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1sb:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1sb:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf2:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf2s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2s:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/version", "1.9.0");
		m->declare("filters.lib/zero:author", "Julius O. Smith III");
		m->declare("filters.lib/zero:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/zero:license", "LicenseRef-STK-4.3");
		m->declare("interpolators.lib/interpolate_linear:author", "Stéphane Letz");
		m->declare("interpolators.lib/interpolate_linear:licence", "MIT");
		m->declare("interpolators.lib/name", "Faust Interpolator Library");
		m->declare("interpolators.lib/remap:author", "David Braun");
		m->declare("interpolators.lib/version", "1.6.0");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "OneTrick CHONK Bass");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "1.6.0");
		m->declare("onetrick.lib/copyright", "Copyright (c) 2023 Punk Labs LLC");
		m->declare("onetrick.lib/license", "GPLv3 (or later)");
		m->declare("onetrick.lib/name", "OneTrick DSP Library");
		m->declare("oscillators.lib/hs_oscsin:author", "Mike Olsen");
		m->declare("oscillators.lib/hs_phasor:author", "Mike Olsen, revised by Stéphane Letz");
		m->declare("oscillators.lib/name", "Faust Oscillator Library");
		m->declare("oscillators.lib/version", "1.8.0");
		m->declare("physmodels.lib/name", "Faust Physical Models Library");
		m->declare("physmodels.lib/version", "1.2.0");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("routes.lib/name", "Faust Signal Routing Library");
		m->declare("routes.lib/version", "1.4.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.7.0");
		m->declare("version", "1.0");
	}

	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int sample_rate) {
		DSP_BassSIG0* sig0 = newDSP_BassSIG0();
		sig0->instanceInitDSP_BassSIG0(sample_rate);
		sig0->fillDSP_BassSIG0(65536, ftbl0DSP_BassSIG0);
		deleteDSP_BassSIG0(sig0);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst1 = 62.831852f / fConst0;
		fConst2 = 1.0f / (fConst1 + 1.0f);
		fConst3 = 1382.3008f / fConst0;
		fConst4 = std::tan(97.38937f / fConst0);
		fConst5 = 1.0f / fConst4;
		fConst6 = fConst0 * std::sin(194.77875f / fConst0);
		fConst7 = 194.77875f / fConst6;
		fConst8 = (fConst5 + fConst7) / fConst4 + 1.0f;
		fConst9 = 0.70794576f / fConst8;
		fConst10 = 2.0f * (1.0f - 1.0f / DSP_Bass_faustpower2_f(fConst4));
		fConst11 = std::tan(20420.352f / fConst0);
		fConst12 = std::tan(46985.598f / fConst0);
		fConst13 = fConst11 / fConst12;
		fConst14 = 1.0f / std::tan(0.5f / fConst0);
		fConst15 = 6283.1855f / fConst0;
		fConst16 = std::tan(fConst15);
		fConst17 = 12566.371f * (fConst11 / fConst16);
		fConst18 = 1.0f / (fConst14 + fConst17);
		fConst19 = fConst17 - fConst14;
		fConst20 = std::tan(14457.107f / fConst0);
		fConst21 = fConst16 / fConst20;
		fConst22 = 12566.371f * (fConst12 / fConst16);
		fConst23 = fConst14 + fConst22;
		fConst24 = 1.0f / (fConst14 + 12566.371f);
		fConst25 = 12566.371f - fConst14;
		fConst26 = 12566.371f * (fConst20 / fConst16);
		fConst27 = fConst14 + fConst26;
		fConst28 = 2.9411765e-05f * fConst0;
		fConst29 = std::exp(-(1e+03f / fConst0));
		fConst30 = 1.0f / fConst0;
		fConst31 = std::exp(-(1e+02f / fConst0));
		fConst32 = 0.03057805f * fConst0;
		fConst33 = 12566.371f / fConst16;
		fConst34 = 0.002f * fConst0;
		fConst35 = 1.0f - fConst31;
		fConst36 = 4.4e+02f / fConst0;
		fConst37 = 8.8e+02f / fConst0;
		fConst38 = 1.32e+03f / fConst0;
		fConst39 = 1.76e+03f / fConst0;
		fConst40 = 0.0002f * fConst0;
		fConst41 = std::max<float>(1.0f, fConst40);
		fConst42 = 1.0f / fConst41;
		fConst43 = 0.0045454544f * fConst0;
		fConst44 = 3.1415927f / fConst0;
		fConst45 = fConst0 / std::min<float>(std::min<float>(4.8e+04f, fConst0), fConst0);
		iConst46 = static_cast<int>(fConst45);
		fConst47 = 5e+03f / fConst0;
		fConst48 = 0.001f * fConst0;
		fConst49 = 1.0f / std::tan(2827.4333f / fConst0);
		fConst50 = 1.0f / (fConst49 + 1.0f);
		fConst51 = 1.0f - fConst49;
		fConst52 = std::tan(10995.574f / fConst0);
		fConst53 = fConst0 * fConst52;
		fConst54 = DSP_Bass_faustpower2_f(std::sqrt(4.0f * DSP_Bass_faustpower2_f(fConst0) * std::tan(2199.1147f / fConst0) * fConst52));
		fConst55 = 2.0f * fConst53 - 0.5f * (fConst54 / fConst53);
		fConst56 = DSP_Bass_faustpower2_f(fConst30) * fConst54;
		fConst57 = 2.0f * (fConst55 / fConst0);
		fConst58 = fConst56 + fConst57 + 4.0f;
		fConst59 = 2.0f * (fConst55 / (fConst0 * fConst58));
		fConst60 = 1.0f / fConst58;
		fConst61 = 2.0f * fConst56 + -8.0f;
		fConst62 = fConst56 + (4.0f - fConst57);
		fConst63 = fConst0 * fConst35;
		fConst64 = std::max<float>(1.0f, 0.006f * fConst0);
		fConst65 = 1.0f / fConst64;
		fConst66 = 1.0f / std::max<float>(1.0f, 0.07f * fConst0);
		fConst67 = std::max<float>(1.0f, fConst48);
		fConst68 = 1.0f / fConst67;
		fConst69 = 1.0f / std::max<float>(1.0f, 0.035f * fConst0);
		fConst70 = std::max<float>(1.0f, 0.0005f * fConst0);
		fConst71 = 1.0f / fConst70;
		fConst72 = 1.0f / std::max<float>(1.0f, 0.012f * fConst0);
		fConst73 = std::max<float>(1.0f, 0.0003f * fConst0);
		fConst74 = 1.0f / fConst73;
		fConst75 = 1.0f / std::max<float>(1.0f, fConst34);
		fConst76 = 1.0f / std::tan(5654.8667f / fConst0);
		fConst77 = 1.0f / (fConst76 + 1.0f);
		fConst78 = 1.0f - fConst76;
		fConst79 = 1.0f / std::max<float>(1.0f, 0.005f * fConst0);
		fConst80 = fConst26 - fConst14;
		fConst81 = fConst22 - fConst14;
		fConst82 = 1.0f / fConst8;
		fConst83 = (fConst5 - fConst7) / fConst4 + 1.0f;
		fConst84 = 388.63467f / fConst6;
		fConst85 = (fConst5 + fConst84) / fConst4 + 1.0f;
		fConst86 = (fConst5 - fConst84) / fConst4 + 1.0f;
		fConst87 = 1.0f - fConst1;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01f);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider1 = static_cast<FAUSTFLOAT>(5e+01f);
		fButton0 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider2 = static_cast<FAUSTFLOAT>(35.0f);
		fButton1 = static_cast<FAUSTFLOAT>(0.0f);
		fButton2 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(1.0f);
		fEntry2 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(36.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry6 = static_cast<FAUSTFLOAT>(0.0f);
		fButton3 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry7 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider4 = static_cast<FAUSTFLOAT>(2.0f);
		fEntry8 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider6 = static_cast<FAUSTFLOAT>(0.0f);
		fButton4 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(1e+02f);
		fEntry9 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider8 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider9 = static_cast<FAUSTFLOAT>(5e+01f);
		fButton5 = static_cast<FAUSTFLOAT>(0.0f);
		fButton6 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry10 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider10 = static_cast<FAUSTFLOAT>(1e+02f);
		fHslider11 = static_cast<FAUSTFLOAT>(0.0f);
		fButton7 = static_cast<FAUSTFLOAT>(0.0f);
		fButton8 = static_cast<FAUSTFLOAT>(0.0f);
		fButton9 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider12 = static_cast<FAUSTFLOAT>(5e+01f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec18[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec19[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec20[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec22[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec21[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec23[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec24[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec25[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec17[l13] = 0.0f;
		}
		IOTA0 = 0;
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec5[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec27[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec28[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			iVec5[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			iRec30[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec29[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec31[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec32[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fVec6[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec33[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fVec7[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec34[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec26[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fVec8[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fRec6[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fVec9[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec7[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec35[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 8192; l32 = faust_wrap_add(l32, 1)) {
			fRec8[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec9[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec10[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fVec10[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			fRec11[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fVec11[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec12[l38] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			iVec13[l41] = 0;
		}
		for (int l42 = 0; l42 < 2; l42 = faust_wrap_add(l42, 1)) {
			fRec37[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fRec38[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec39[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			fRec40[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			iVec14[l46] = 0;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			iRec41[l47] = 0;
		}
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			fRec43[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			iRec44[l49] = 0;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fVec15[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = faust_wrap_add(l51, 1)) {
			fRec45[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			fRec46[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 3; l53 = faust_wrap_add(l53, 1)) {
			fVec16[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			fRec42[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			fRec47[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			iRec52[l56] = 0;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			iRec53[l57] = 0;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fVec17[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec51[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = faust_wrap_add(l60, 1)) {
			fRec54[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			fRec50[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			fRec55[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			fRec56[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			fRec57[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fRec58[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = faust_wrap_add(l66, 1)) {
			fVec18[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = faust_wrap_add(l67, 1)) {
			fRec59[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = faust_wrap_add(l68, 1)) {
			fVec19[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			fRec49[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = faust_wrap_add(l70, 1)) {
			fRec48[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 3; l71 = faust_wrap_add(l71, 1)) {
			fRec61[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = faust_wrap_add(l72, 1)) {
			fRec62[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = faust_wrap_add(l73, 1)) {
			fRec64[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = faust_wrap_add(l74, 1)) {
			iVec20[l74] = 0;
		}
		for (int l75 = 0; l75 < 2; l75 = faust_wrap_add(l75, 1)) {
			iRec63[l75] = 0;
		}
		for (int l76 = 0; l76 < 2; l76 = faust_wrap_add(l76, 1)) {
			fRec65[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = faust_wrap_add(l77, 1)) {
			iVec21[l77] = 0;
		}
		for (int l78 = 0; l78 < 2; l78 = faust_wrap_add(l78, 1)) {
			iRec66[l78] = 0;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			iRec67[l79] = 0;
		}
		for (int l80 = 0; l80 < 2; l80 = faust_wrap_add(l80, 1)) {
			fVec22[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = faust_wrap_add(l81, 1)) {
			fRec60[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = faust_wrap_add(l82, 1)) {
			fRec68[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = faust_wrap_add(l83, 1)) {
			iVec23[l83] = 0;
		}
		for (int l84 = 0; l84 < 2; l84 = faust_wrap_add(l84, 1)) {
			iRec69[l84] = 0;
		}
		for (int l85 = 0; l85 < 2; l85 = faust_wrap_add(l85, 1)) {
			fRec70[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 8192; l86 = faust_wrap_add(l86, 1)) {
			fRec13[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = faust_wrap_add(l87, 1)) {
			fVec24[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = faust_wrap_add(l88, 1)) {
			fRec14[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 8192; l89 = faust_wrap_add(l89, 1)) {
			fVec25[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = faust_wrap_add(l90, 1)) {
			fRec15[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 8192; l91 = faust_wrap_add(l91, 1)) {
			fRec16[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = faust_wrap_add(l92, 1)) {
			fVec26[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = faust_wrap_add(l93, 1)) {
			fRec4[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = faust_wrap_add(l94, 1)) {
			fRec3[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 3; l95 = faust_wrap_add(l95, 1)) {
			fRec2[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = faust_wrap_add(l96, 1)) {
			fVec27[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = faust_wrap_add(l97, 1)) {
			fRec1[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = faust_wrap_add(l98, 1)) {
			fRec0[l98] = 0.0f;
		}
	}
	
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	
	virtual DSP_Bass* clone() {
		return new DSP_Bass(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("OneTrick CHONK Bass");
		ui_interface->addNumEntry("Aftertouch", &fEntry1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("Articulation_Finger", &fButton9);
		ui_interface->addButton("Articulation_Frets", &fButton3);
		ui_interface->addButton("Articulation_Glide", &fButton2);
		ui_interface->addButton("Articulation_Legato", &fButton1);
		ui_interface->addButton("Articulation_Mute", &fButton5);
		ui_interface->addButton("Articulation_Pick", &fButton8);
		ui_interface->addButton("Articulation_Ring", &fButton4);
		ui_interface->addButton("Articulation_Slap", &fButton7);
		ui_interface->addNumEntry("Articulation_SlideDown", &fEntry5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("Articulation_SlideUp", &fEntry4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("ModWheel", &fEntry9, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Pick_Up", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("PitchWheel", &fEntry8, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Slide_Rate", &fEntry2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addNumEntry("Transpose", &fEntry7, FAUSTFLOAT(0.0f), FAUSTFLOAT(-48.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.001f));
		ui_interface->addNumEntry("Trigger", &fEntry6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("WakeUp", &fButton0);
		ui_interface->declare(&fHslider1, "210", "");
		ui_interface->declare(&fHslider1, "export", "Pickup Position");
		ui_interface->declare(&fHslider1, "group", "Bass");
		ui_interface->declare(&fHslider1, "unit", "%");
		ui_interface->addHorizontalSlider("Pickup_Position", &fHslider1, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider7, "220", "");
		ui_interface->declare(&fHslider7, "export", "Sustain");
		ui_interface->declare(&fHslider7, "group", "Bass");
		ui_interface->declare(&fHslider7, "unit", "%");
		ui_interface->addHorizontalSlider("Sustain", &fHslider7, FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider5, "230", "");
		ui_interface->declare(&fHslider5, "export", "String Brightness");
		ui_interface->declare(&fHslider5, "group", "Bass");
		ui_interface->declare(&fHslider5, "unit", "%");
		ui_interface->addHorizontalSlider("Brightness", &fHslider5, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider11, "240", "");
		ui_interface->declare(&fHslider11, "export", "Strike Hardness");
		ui_interface->declare(&fHslider11, "group", "Bass");
		ui_interface->declare(&fHslider11, "unit", "%");
		ui_interface->addHorizontalSlider("StrikeHardness", &fHslider11, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider12, "250", "");
		ui_interface->declare(&fHslider12, "export", "Thump");
		ui_interface->declare(&fHslider12, "group", "Bass");
		ui_interface->declare(&fHslider12, "unit", "%");
		ui_interface->addHorizontalSlider("Bass_Thump", &fHslider12, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider0, "260", "");
		ui_interface->declare(&fHslider0, "export", "Tone Knob");
		ui_interface->declare(&fHslider0, "group", "Bass");
		ui_interface->declare(&fHslider0, "unit", "%");
		ui_interface->addHorizontalSlider("Tone_Knob", &fHslider0, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider6, "270", "");
		ui_interface->declare(&fHslider6, "export", "Ring");
		ui_interface->declare(&fHslider6, "group", "Bass");
		ui_interface->declare(&fHslider6, "unit", "%");
		ui_interface->addHorizontalSlider("Ring", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider9, "275", "");
		ui_interface->declare(&fHslider9, "export", "Noise");
		ui_interface->declare(&fHslider9, "group", "Bass");
		ui_interface->declare(&fHslider9, "unit", "%");
		ui_interface->addHorizontalSlider("Noise", &fHslider9, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider2, "280", "");
		ui_interface->declare(&fHslider2, "export", "Glide Time");
		ui_interface->declare(&fHslider2, "group", "Bass");
		ui_interface->declare(&fHslider2, "unit", "ms");
		ui_interface->addHorizontalSlider("Glide_Time", &fHslider2, FAUSTFLOAT(35.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider10, "290", "");
		ui_interface->declare(&fHslider10, "export", "Pick Depth");
		ui_interface->declare(&fHslider10, "group", "Bass");
		ui_interface->declare(&fHslider10, "unit", "%");
		ui_interface->addHorizontalSlider("Pick_Depth", &fHslider10, FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider8, "310", "");
		ui_interface->declare(&fHslider8, "export", "Fine Tune");
		ui_interface->declare(&fHslider8, "group", "MIDI");
		ui_interface->declare(&fHslider8, "unit", "c");
		ui_interface->addHorizontalSlider("Fine_Tune", &fHslider8, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1e+02f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "320", "");
		ui_interface->declare(&fHslider3, "export", "Aftertouch Range");
		ui_interface->declare(&fHslider3, "group", "MIDI");
		ui_interface->declare(&fHslider3, "unit", "st");
		ui_interface->addHorizontalSlider("Midi_Afterouch_range", &fHslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(-2.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider4, "330", "");
		ui_interface->declare(&fHslider4, "export", "PitchWheel Range");
		ui_interface->declare(&fHslider4, "group", "MIDI");
		ui_interface->declare(&fHslider4, "unit", "st");
		ui_interface->addHorizontalSlider("Midi_PitchWheel_range", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("gain", &fEntry10, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("gate", &fButton6);
		ui_interface->addNumEntry("key", &fEntry3, FAUSTFLOAT(36.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(128.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = 1.0f / std::tan(fConst3 * std::pow(2.0f, 0.083333336f * (0.36706725f * static_cast<float>(fHslider0) + -6.630492f)));
		float fSlow1 = 1.0f / (fSlow0 + 1.0f);
		float fSlow2 = static_cast<float>(fEntry0);
		float fSlow3 = 1.0f - 2.0f * fSlow2;
		float fSlow4 = 0.08f * static_cast<float>(fHslider1);
		float fSlow5 = 3.0f * (fSlow4 + 12.0f);
		float fSlow6 = 0.023255814f * (fSlow4 + (12.0f - fSlow5));
		float fSlow7 = static_cast<float>(fButton0);
		float fSlow8 = 0.001f * static_cast<float>(fHslider2);
		float fSlow9 = static_cast<float>(fButton1);
		float fSlow10 = static_cast<float>(fButton2);
		float fSlow11 = static_cast<float>(fEntry1) * static_cast<float>(fHslider3);
		float fSlow12 = 0.001f * static_cast<float>(fEntry2);
		float fSlow13 = ((fSlow12 > 0.0f) ? fConst30 / std::max<float>(0.0002f, fSlow12) : 128.0f);
		float fSlow14 = std::max<float>(0.0f, static_cast<float>(fEntry3) + -24.0f);
		float fSlow15 = static_cast<float>(fEntry4) - static_cast<float>(fEntry5);
		float fSlow16 = 48.0f * fSlow15 * static_cast<float>(((48.0f * fSlow15) != 0.0f) > 0);
		float fSlow17 = static_cast<float>(fEntry6);
		float fSlow18 = static_cast<float>(fButton3);
		float fSlow19 = static_cast<float>(fEntry7) + static_cast<float>(fHslider4) * static_cast<float>(fEntry8);
		float fSlow20 = static_cast<float>(fHslider5);
		float fSlow21 = std::min<float>(0.0f, std::max<float>(-1.0f, -(0.1f - 0.0006f * fSlow20)));
		float fSlow22 = std::tan(fConst15 * std::pow(3.25f, -fSlow21));
		float fSlow23 = fConst33 * fSlow22;
		float fSlow24 = fConst14 + fSlow23;
		float fSlow25 = 0.01f * static_cast<float>(fHslider6);
		float fSlow26 = static_cast<float>(fButton4);
		float fSlow27 = 0.01f * static_cast<float>(fHslider7);
		float fSlow28 = 0.02f * (fSlow27 + static_cast<float>(fEntry9) * (-1.0f - fSlow27)) + 0.98f;
		float fSlow29 = 0.01f * static_cast<float>(fHslider8);
		int iSlow30 = (fSlow14 >= 24.0f) * (fSlow14 <= 67.0f);
		float fSlow31 = static_cast<float>(fHslider9);
		float fSlow32 = 1.0f - 0.0032f * fSlow31;
		float fSlow33 = static_cast<float>(fButton5);
		float fSlow34 = static_cast<float>(fButton6);
		float fSlow35 = fSlow23 - fConst14;
		float fSlow36 = std::tan(fConst15 * std::pow(3.25f, 1.0f - fSlow21));
		float fSlow37 = fConst33 * fSlow36;
		float fSlow38 = fConst16 * ((fConst14 + fSlow37) / fSlow22);
		float fSlow39 = fSlow37 - fConst14;
		float fSlow40 = fConst16 / fSlow22;
		float fSlow41 = fConst11 / fSlow36;
		float fSlow42 = 0.0175f * fSlow31;
		float fSlow43 = static_cast<float>(fEntry10);
		float fSlow44 = 0.003f * fSlow20;
		float fSlow45 = fSlow44 + -9.05f;
		float fSlow46 = fSlow44 + -6.549995f;
		float fSlow47 = fSlow44 + -8.05f;
		float fSlow48 = fSlow44 + -7.05f;
		float fSlow49 = fSlow44 + -6.05f;
		float fSlow50 = fSlow44 + -5.05f;
		float fSlow51 = static_cast<float>(fHslider10) * fSlow2;
		float fSlow52 = 0.33333334f * (1.0f - 0.0018f * fSlow51);
		float fSlow53 = 0.0015f * fSlow31;
		float fSlow54 = 1.0f / std::tan(fConst44 * (26.0f * fSlow51 + 3.75e+03f));
		float fSlow55 = 1.0f / (fSlow54 + 1.0f);
		float fSlow56 = 1.0f - fSlow54;
		float fSlow57 = 1.0f / std::tan(fConst44 * (2.4f * fSlow51 + 3e+02f));
		float fSlow58 = 1.0f / (fSlow57 + 1.0f);
		float fSlow59 = 1.0f - fSlow57;
		float fSlow60 = 0.01f * static_cast<float>(fHslider11);
		float fSlow61 = static_cast<float>(fButton7);
		float fSlow62 = static_cast<float>(fButton8);
		float fSlow63 = static_cast<float>(fButton9);
		float fSlow64 = fConst48 * std::max<float>(0.1f, 1.0f - 0.0038f * fSlow51);
		float fSlow65 = 0.02f * fSlow31;
		int iSlow66 = fSlow34 < 0.5f;
		int iSlow67 = fSlow34 >= 0.5f;
		float fSlow68 = 0.03f * static_cast<float>(fHslider12);
		float fSlow69 = 1.5f - fSlow68;
		float fSlow70 = 0.01f * fSlow31;
		float fSlow71 = 1.0f - fSlow0;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			fVec1[0] = fSlow7;
			float fTemp0 = static_cast<float>(fSlow7 <= fVec1[1]);
			float fTemp1 = 1.0f - fConst29 * fTemp0;
			fRec18[0] = fSlow9 * fTemp1 + fConst29 * fTemp0 * fRec18[1];
			fRec19[0] = fSlow10 * fTemp1 + fConst29 * fTemp0 * fRec19[1];
			float fTemp2 = fSlow8 * std::max<float>(fRec18[0], fRec19[0]);
			int iTemp3 = fTemp2 < 0.002f;
			float fTemp4 = ((iTemp3) ? 0.00015f : 0.002f);
			int iTemp5 = std::fabs(fTemp4) < 1.1920929e-07f;
			float fTemp6 = fTemp0 * ((iTemp5) ? 0.0f : std::exp(-(fConst30 / ((iTemp5) ? 1.0f : fTemp4))));
			fRec20[0] = fSlow11 * fTemp1 + fConst29 * fTemp0 * fRec20[1];
			int iTemp7 = std::fabs(fTemp2) < 1.1920929e-07f;
			float fTemp8 = ((iTemp7) ? 0.0f : std::exp(-(fConst30 / ((iTemp7) ? 1.0f : fTemp2))));
			fVec2[0] = fSlow14;
			fRec22[0] = fRec22[1] + std::max<float>(-fSlow13, std::min<float>(fSlow13, fSlow14 - fRec22[1]));
			fRec21[0] = (1.0f - fTemp8) * fRec22[0] + fTemp8 * fRec21[1];
			fVec3[0] = fSlow17;
			float fTemp9 = ((fSlow17 > fVec3[1]) ? fSlow17 : 0.0f);
			fVec4[0] = fTemp9;
			int iTemp10 = fTemp9 > fVec4[1];
			fRec23[0] = fSlow16 + fRec23[1] * static_cast<float>(iTemp10 == 0);
			float fTemp11 = fRec21[0] + fConst30 * fRec23[0];
			fRec24[0] = fSlow18 * fTemp1 + fConst29 * fTemp0 * fRec24[1];
			float fTemp12 = std::floor(fTemp11);
			float fTemp13 = fTemp11 - fTemp12;
			float fTemp14 = 1.0f - fConst31 * fTemp0;
			fRec25[0] = fSlow19 * fTemp14 + fConst31 * fTemp0 * fRec25[1];
			fRec17[0] = (1.0f - fTemp6) * std::min<float>(67.0f, std::max<float>(24.0f, fRec20[0] + fTemp11 + fRec24[0] * (fTemp12 + ((fTemp13 < 0.4125f) ? 0.0f : ((fTemp13 < 0.5875f) ? 5.714286f * (-0.4125f - fTemp12 + fTemp11) : 1.0f)) - fTemp11) + fRec25[0])) + fTemp6 * fRec17[1];
			float fTemp15 = fSlow5 + fSlow6 * (-24.0f + fRec17[0]);
			float fTemp16 = fConst28 * fTemp15;
			float fTemp17 = -1.499995f + fTemp16;
			float fTemp18 = std::floor(fTemp17);
			float fTemp19 = -4.0f - fTemp18 + fTemp16;
			float fTemp20 = -3.0f - fTemp18 + fTemp16;
			float fTemp21 = -2.0f - fTemp18 + fTemp16;
			int iTemp22 = static_cast<int>(fTemp17);
			int iTemp23 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst32, static_cast<float>(std::max<int>(0, iTemp22)))));
			float fTemp24 = -1.0f - fTemp18 + fTemp16;
			float fTemp25 = fTemp16 - fTemp18;
			int iTemp26 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst32, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp22))))));
			float fTemp27 = fTemp25 * fTemp24;
			int iTemp28 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst32, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp22))))));
			float fTemp29 = fTemp27 * fTemp21;
			int iTemp30 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst32, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp22))))));
			float fTemp31 = fTemp29 * fTemp20;
			int iTemp32 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst32, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp22))))));
			fRec5[0] = fTemp19 * (fTemp20 * (fTemp21 * (0.041666668f * fRec13[(faust_wrap_sub(IOTA0, iTemp23)) & 8191] * fTemp24 - 0.16666667f * fTemp25 * fRec13[(faust_wrap_sub(IOTA0, iTemp26)) & 8191]) + 0.25f * fTemp27 * fRec13[(faust_wrap_sub(IOTA0, iTemp28)) & 8191]) - 0.16666667f * fTemp29 * fRec13[(faust_wrap_sub(IOTA0, iTemp30)) & 8191]) + 0.041666668f * fTemp31 * fRec13[(faust_wrap_sub(IOTA0, iTemp32)) & 8191];
			fRec27[0] = fSlow26 * fTemp1 + fConst29 * fTemp0 * fRec27[1];
			fRec28[0] = fSlow29 * fTemp14 + fConst31 * fTemp0 * fRec28[1];
			float fTemp33 = std::pow(2.0f, 0.083333336f * (-69.0f + fRec17[0])) * std::pow(2.0f, 0.083333336f * fRec28[0]);
			float fTemp34 = -32.703197f + 4.4e+02f * fTemp33;
			int iTemp35 = ((iSlow30) ? iTemp10 : 0);
			iVec5[0] = iTemp35;
			int iTemp36 = faust_wrap_mul(1103515245, faust_wrap_add(12345, iRec30[1]));
			int iTemp37 = faust_wrap_mul(1103515245, faust_wrap_add(12345, iTemp36));
			int iTemp38 = faust_wrap_mul(1103515245, faust_wrap_add(12345, iTemp37));
			int iTemp39 = faust_wrap_mul(1103515245, faust_wrap_add(12345, iTemp38));
			iRec30[0] = faust_wrap_mul(1103515245, faust_wrap_add(12345, iTemp39));
			fRec29[0] = ((iTemp35) ? 4.656613e-10f * static_cast<float>(iTemp39) : fRec29[1]);
			fRec31[0] = ((iTemp35) ? 4.656613e-10f * static_cast<float>(iTemp38) : fRec31[1]);
			fRec32[0] = fSlow33 * fTemp1 + fConst29 * fTemp0 * fRec32[1];
			float fTemp40 = fSlow28 * (0.9945f + 1.5029548e-05f * fTemp34) * (1.0f - 0.004f * static_cast<float>(fRec29[0] > fSlow32) * (1.0f + std::fabs(fRec31[0]))) * (1.0f + fRec32[0] * (-0.25f + 0.00055664993f * fTemp34));
			float fTemp41 = std::exp(-(std::exp(-0.36651292f + std::max<float>(fSlow25, fRec27[0]) * (0.36651292f + std::log(std::max<float>(1e-06f, -(std::log(fTemp40))))))));
			fVec6[0] = fSlow34;
			fRec33[0] = fSlow34 * fTemp1 + fConst29 * fTemp0 * fRec33[1];
			float fTemp42 = fTemp41 + fRec33[0] * (fTemp40 - fTemp41);
			fVec7[0] = fTemp42;
			float fTemp43 = ((fTemp42 != fVec7[1]) ? fConst34 : -1.0f + fRec34[1]);
			fRec34[0] = fTemp43;
			fRec26[0] = ((fTemp43 > 0.0f) ? fRec26[1] + (fTemp42 - fRec26[1]) / fTemp43 : fTemp42);
			float fTemp44 = fRec10[1] * fRec26[0];
			fVec8[0] = fTemp44;
			fRec6[0] = -(fConst24 * (fSlow24 * fTemp44 + fSlow35 * fVec8[1] + fConst25 * fRec6[1]));
			fVec9[0] = fSlow40 * fRec6[0];
			fRec7[0] = -(fConst18 * (fConst19 * fRec7[1] - (fSlow38 * fRec6[0] + fSlow39 * fVec9[1])));
			float fTemp45 = fSlow41 * fRec7[0];
			fRec35[0] = ((iTemp10) ? fTemp9 : fRec35[1]);
			float fTemp46 = std::max<float>(fSlow43, fRec35[0]);
			float fTemp47 = 0.8f * fTemp46;
			float fTemp48 = 0.2f + fTemp47;
			float fTemp49 = 0.15f * fTemp48;
			fRec8[IOTA0 & 8191] = fTemp45 - fSlow42 * std::max<float>(0.0f, -0.6f + fTemp46) * (fTemp45 - std::max<float>(-fTemp49, std::min<float>(fTemp49, fTemp45)));
			float fTemp50 = fConst0 * (0.0011363636f / fTemp33 - 2.9411765e-05f * fTemp15);
			float fTemp51 = fSlow46 + fTemp50;
			float fTemp52 = std::floor(fTemp51);
			float fTemp53 = fSlow45 - fTemp52 + fTemp50;
			float fTemp54 = fSlow47 - fTemp52 + fTemp50;
			float fTemp55 = fSlow48 - fTemp52 + fTemp50;
			int iTemp56 = static_cast<int>(fTemp51);
			int iTemp57 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst32, static_cast<float>(std::max<int>(0, iTemp56)))));
			float fTemp58 = fSlow49 - fTemp52 + fTemp50;
			float fTemp59 = fSlow50 - fTemp52 + fTemp50;
			int iTemp60 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst32, static_cast<float>(std::max<int>(0, faust_wrap_add(1, iTemp56))))));
			float fTemp61 = fTemp59 * fTemp58;
			int iTemp62 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst32, static_cast<float>(std::max<int>(0, faust_wrap_add(2, iTemp56))))));
			float fTemp63 = fTemp61 * fTemp55;
			int iTemp64 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst32, static_cast<float>(std::max<int>(0, faust_wrap_add(3, iTemp56))))));
			float fTemp65 = fTemp63 * fTemp54;
			int iTemp66 = faust_wrap_add(1, static_cast<int>(std::min<float>(fConst32, static_cast<float>(std::max<int>(0, faust_wrap_add(4, iTemp56))))));
			fRec9[0] = fTemp53 * (fTemp54 * (fTemp55 * (0.041666668f * fRec16[(faust_wrap_sub(IOTA0, iTemp57)) & 8191] * fTemp58 - 0.16666667f * fTemp59 * fRec16[(faust_wrap_sub(IOTA0, iTemp60)) & 8191]) + 0.25f * fTemp61 * fRec16[(faust_wrap_sub(IOTA0, iTemp62)) & 8191]) - 0.16666667f * fTemp63 * fRec16[(faust_wrap_sub(IOTA0, iTemp64)) & 8191]) + 0.041666668f * fTemp65 * fRec16[(faust_wrap_sub(IOTA0, iTemp66)) & 8191];
			fRec10[0] = fRec5[1];
			float fTemp67 = fRec26[0] * fRec15[1];
			fVec10[0] = fTemp67;
			fRec11[0] = -(fConst24 * (fSlow24 * fTemp67 + fSlow35 * fVec10[1] + fConst25 * fRec11[1]));
			fVec11[0] = fTemp19 * (fTemp20 * (fTemp21 * (0.041666668f * fTemp24 * fRec8[(faust_wrap_sub(IOTA0, iTemp23)) & 8191] - 0.16666667f * fTemp25 * fRec8[(faust_wrap_sub(IOTA0, iTemp26)) & 8191]) + 0.25f * fTemp27 * fRec8[(faust_wrap_sub(IOTA0, iTemp28)) & 8191]) - 0.16666667f * fTemp29 * fRec8[(faust_wrap_sub(IOTA0, iTemp30)) & 8191]) + 0.041666668f * fTemp31 * fRec8[(faust_wrap_sub(IOTA0, iTemp32)) & 8191];
			float fTemp68 = fRec9[1] + fVec11[1];
			float fTemp69 = std::fabs(fTemp68);
			fRec12[0] = std::max<float>(fTemp69, fConst31 * fRec12[1] + fConst35 * fTemp69);
			float fTemp70 = std::min<float>(1.0f, std::max<float>(0.0f, 5.0f * (0.3f - 3.0f * fRec12[0] + fTemp47)));
			int iTemp71 = iTemp35 > iVec5[1];
			iVec13[0] = iTemp71;
			int iTemp72 = (faust_wrap_sub(1, iVec0[1])) | iTemp71;
			float fTemp73 = ((iTemp72) ? 0.0f : fRec37[1] + fConst36 * fTemp33);
			fRec37[0] = fTemp73 - std::floor(fTemp73);
			float fTemp74 = ((iTemp72) ? 0.0f : fRec38[1] + fConst37 * fTemp33);
			fRec38[0] = fTemp74 - std::floor(fTemp74);
			float fTemp75 = ((iTemp72) ? 0.0f : fRec39[1] + fConst38 * fTemp33);
			fRec39[0] = fTemp75 - std::floor(fTemp75);
			float fTemp76 = ((iTemp72) ? 0.0f : fRec40[1] + fConst39 * fTemp33);
			fRec40[0] = fTemp76 - std::floor(fTemp76);
			int iTemp77 = iTemp71 > iVec13[1];
			iVec14[0] = iTemp77;
			iRec41[0] = faust_wrap_add(iTemp77, faust_wrap_mul(faust_wrap_add(iRec41[1], iRec41[1] > 0), iTemp71 <= iVec13[1]));
			float fTemp78 = static_cast<float>(iRec41[0]);
			float fTemp79 = std::max<float>(0.0f, std::min<float>(fTemp78, 1.0f + fConst42 * (1.0f - fTemp78)));
			float fTemp80 = std::max<float>(std::min<float>(0.0005681818f / fTemp33, 0.002f), 0.00015f);
			float fTemp81 = fConst0 * fTemp80;
			fRec43[0] = ((iTemp77 > 0) ? fTemp81 : std::max<float>(0.0f, -1.0f + fRec43[1]));
			iRec44[0] = (iTemp77 > iVec14[1]) + faust_wrap_mul(faust_wrap_add(iRec44[1], iRec44[1] > 0), iTemp77 <= iVec14[1]);
			float fTemp82 = static_cast<float>(iRec44[0]);
			float fTemp83 = std::max<float>(1.0f, fTemp81);
			float fTemp84 = std::max<float>(0.0f, std::min<float>(fTemp82 / fTemp83, 1.0f + (fTemp83 - fTemp82) / std::max<float>(1.0f, fConst43 / fTemp33)));
			fVec15[0] = fTemp84;
			fRec45[0] = ((iTemp77) ? fVec15[1] : fRec45[1]);
			fRec46[0] = ((iTemp35) ? 4.656613e-10f * static_cast<float>(iRec30[0]) : fRec46[1]);
			float fTemp85 = fSlow52 * fTemp48 * (((fConst30 * (fRec43[0] / fTemp80)) > 0.0f) ? fTemp84 + fConst30 * (fRec43[0] * (fRec45[0] - fTemp84) / fTemp80) : fTemp84) * std::pow(1e+01f, fSlow53 * fRec46[0]);
			fVec16[0] = fTemp85;
			fRec42[0] = ((iTemp71) ? fVec16[1] : fRec42[1]);
			fRec47[0] = ((iTemp71) ? fVec16[1] - fVec16[2] : fRec47[1]);
			float fTemp86 = 1.0f - fTemp79;
			float fTemp87 = fTemp79 * (fRec42[0] + fConst40 * fRec47[0] * fTemp86);
			float fTemp88 = (ftbl0DSP_BassSIG0[static_cast<int>(65536.0f * fRec37[0])] + 0.5f * ftbl0DSP_BassSIG0[static_cast<int>(65536.0f * fRec38[0])] + 0.33333334f * ftbl0DSP_BassSIG0[static_cast<int>(65536.0f * fRec39[0])] + 0.25f * ftbl0DSP_BassSIG0[static_cast<int>(65536.0f * fRec40[0])]) * (fTemp87 + fTemp86 * (fTemp85 - fTemp87));
			iRec52[0] = faust_wrap_add(1, iRec52[1]);
			iRec53[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec53[1]));
			float fTemp89 = static_cast<float>(iRec53[0]);
			fVec17[0] = fTemp89;
			float fTemp90 = 4.656613e-10f * fTemp89;
			fRec51[0] = (((iRec52[1] % iConst46) == 0) ? fTemp90 : fRec51[1]);
			float fTemp91 = ((fRec51[0] != fRec51[1]) ? fConst45 : -1.0f + fRec54[1]);
			fRec54[0] = fTemp91;
			fRec50[0] = ((fTemp91 > 0.0f) ? fRec50[1] + (fRec51[0] - fRec50[1]) / fTemp91 : fRec51[0]);
			fRec55[0] = fSlow61 * fTemp1 + fConst29 * fTemp0 * fRec55[1];
			float fTemp92 = std::max<float>(std::pow(std::max<float>(0.0f, 6.6666665f * (-0.85f + fTemp46)), 1.5f), fRec55[0]);
			fRec56[0] = fSlow62 * fTemp1 + fConst29 * fTemp0 * fRec56[1];
			fRec57[0] = fSlow63 * fTemp1 + fConst29 * fTemp0 * fRec57[1];
			float fTemp93 = fSlow60 + std::max<float>(fTemp92, std::max<float>(fRec56[0], fRec57[0])) * (std::max<float>(0.5f * fRec56[0], fTemp92) - fSlow60);
			float fTemp94 = std::pow(fTemp46, 1.5f);
			fRec58[0] = ((iTemp71 > 0) ? fConst40 : std::max<float>(0.0f, -1.0f + fRec58[1]));
			float fTemp95 = std::max<float>(0.0f, std::min<float>(fConst42 * fTemp78, 1.0f + (fConst41 - fTemp78) / std::max<float>(1.0f, fSlow64 * (2.0f + 6.0f * fTemp93 * fTemp94))));
			fVec18[0] = fTemp95;
			fRec59[0] = ((iTemp71) ? fVec18[1] : fRec59[1]);
			float fTemp96 = fRec50[0] * fTemp93 * fTemp94 * (((fConst47 * fRec58[0]) > 0.0f) ? fTemp95 + fConst47 * fRec58[0] * (fRec59[0] - fTemp95) : fTemp95);
			fVec19[0] = fTemp96;
			fRec49[0] = -(fSlow58 * (fSlow59 * fRec49[1] - fSlow57 * (fTemp96 - fVec19[1])));
			fRec48[0] = -(fSlow55 * (fSlow56 * fRec48[1] - (fRec49[1] + fRec49[0])));
			float fTemp97 = 1.0f - fRec18[0];
			float fTemp98 = fRec48[0] * fTemp97;
			float fTemp99 = 0.4379562f * fTemp88 + fTemp98;
			float fTemp100 = fSlow3 * fTemp70 * fTemp99;
			fRec61[0] = fTemp90 - fConst60 * (fConst61 * fRec61[1] + fConst62 * fRec61[2]);
			fRec62[0] = fConst63 * std::fabs(fRec17[0] - fRec17[1]) + fConst31 * fRec62[1];
			fRec64[0] = ((iVec5[1]) ? fSlow14 : fRec64[1]);
			int iTemp101 = faust_wrap_mul(iTemp35, std::fabs(fSlow14 - fRec64[0]) >= 3.0f);
			iVec20[0] = iTemp101;
			iRec63[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec63[1], iRec63[1] > 0), iTemp101 <= iVec20[1]), iTemp101 > iVec20[1]);
			float fTemp102 = static_cast<float>(iRec63[0]);
			fRec65[0] = ((iTemp35) ? 4.656613e-10f * static_cast<float>(iTemp37) : fRec65[1]);
			int iTemp103 = faust_wrap_mul(iSlow66, fVec6[1] >= 0.5f);
			iVec21[0] = iTemp103;
			iRec66[0] = (iTemp103 > iVec21[1]) + faust_wrap_mul(faust_wrap_add(iRec66[1], iRec66[1] > 0), iTemp103 <= iVec21[1]);
			float fTemp104 = static_cast<float>(iRec66[0]);
			iRec67[0] = faust_wrap_add(iTemp71, faust_wrap_mul(faust_wrap_add(iRec67[1], iRec67[1] > 0), iTemp35 <= iVec5[1]));
			float fTemp105 = static_cast<float>(iRec67[0]);
			float fTemp106 = fConst59 * (fRec61[0] - fRec61[2]) * (0.02f * std::min<float>(1.0f, 0.025f * fRec62[0]) * static_cast<float>(faust_wrap_sub(1, iTemp3)) + 0.008f * std::max<float>(0.0f, std::min<float>(fConst65 * fTemp102, 1.0f + fConst66 * (fConst64 - fTemp102))) * (1.0f + fRec65[0]) + 0.006f * std::max<float>(0.0f, std::min<float>(fConst68 * fTemp104, 1.0f + fConst69 * (fConst67 - fTemp104))) + 0.01f * fTemp46 * std::max<float>(0.0f, std::min<float>(fConst71 * fTemp105, 1.0f + fConst72 * (fConst70 - fTemp105)))) + 0.03f * std::max<float>(0.0f, std::min<float>(fConst74 * fTemp104, 1.0f + fConst75 * (fConst73 - fTemp104)));
			fVec22[0] = fTemp106;
			fRec60[0] = -(fConst50 * (fConst51 * fRec60[1] - (fTemp106 + fVec22[1])));
			fRec68[0] = fConst77 * (4.656613e-10f * (fTemp89 + fVec17[1]) - fConst78 * fRec68[1]);
			int iTemp107 = faust_wrap_mul(iSlow67, faust_wrap_mul(faust_wrap_mul(iTemp3, fSlow14 != fVec2[1]), faust_wrap_sub(1, iTemp35)));
			iVec23[0] = iTemp107;
			iRec69[0] = faust_wrap_add(faust_wrap_mul(faust_wrap_add(iRec69[1], iRec69[1] > 0), iTemp107 <= iVec23[1]), iTemp107 > iVec23[1]);
			float fTemp108 = static_cast<float>(iRec69[0]);
			fRec70[0] = ((iTemp35) ? 4.656613e-10f * static_cast<float>(iTemp36) : fRec70[1]);
			float fTemp109 = fRec60[0] + 0.012f * fRec68[0] * std::max<float>(0.0f, std::min<float>(fConst42 * fTemp108, 1.0f + fConst79 * (fConst41 - fTemp108))) * (1.0f + 0.4f * fRec70[0]);
			float fTemp110 = fSlow65 * fTemp109;
			fRec13[IOTA0 & 8191] = fRec9[1] + fTemp100 + fTemp110;
			fVec24[0] = fSlow40 * fRec11[0];
			fRec14[0] = -(fConst18 * (fConst19 * fRec14[1] - (fSlow38 * fRec11[0] + fSlow39 * fVec24[1])));
			float fTemp111 = fTemp110 + fVec11[1] + fTemp100;
			fVec25[IOTA0 & 8191] = fTemp111;
			fRec15[0] = fTemp53 * (fTemp54 * (fTemp55 * (0.041666668f * fTemp58 * fVec25[(faust_wrap_sub(IOTA0, iTemp57)) & 8191] - 0.16666667f * fTemp59 * fVec25[(faust_wrap_sub(IOTA0, iTemp60)) & 8191]) + 0.25f * fTemp61 * fVec25[(faust_wrap_sub(IOTA0, iTemp62)) & 8191]) - 0.16666667f * fTemp63 * fVec25[(faust_wrap_sub(IOTA0, iTemp64)) & 8191]) + 0.041666668f * fTemp65 * fVec25[(faust_wrap_sub(IOTA0, iTemp66)) & 8191];
			fRec16[IOTA0 & 8191] = fSlow41 * fRec14[0];
			float fTemp112 = fSlow3 * fTemp70 * fTemp97 * (fTemp98 + fTemp99 + 0.4379562f * fTemp88 * (fSlow68 + fSlow69 * fRec32[0]) * (1.0f - DSP_Bass_faustpower2_f(1.0f - fTemp46))) + fTemp68 + fSlow70 * fTemp109;
			fVec26[0] = fTemp112;
			fRec4[0] = -(fConst24 * (fConst25 * fRec4[1] - (fConst27 * fTemp112 + fConst80 * fVec26[1])));
			fRec3[0] = -(fConst18 * (fConst19 * fRec3[1] - fConst21 * (fConst23 * fRec4[0] + fConst81 * fRec4[1])));
			float fTemp113 = fConst10 * fRec2[1];
			fRec2[0] = fConst13 * fRec3[0] - fConst82 * (fConst83 * fRec2[2] + fTemp113);
			float fTemp114 = fTemp113 + fConst85 * fRec2[0] + fConst86 * fRec2[2];
			fVec27[0] = fTemp114;
			fRec1[0] = fSlow1 * (fConst9 * (fTemp114 + fVec27[1]) - fSlow71 * fRec1[1]);
			fRec0[0] = fConst2 * (fRec1[0] - fRec1[1] + fConst87 * fRec0[1]);
			output0[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fVec2[1] = fVec2[0];
			fRec22[1] = fRec22[0];
			fRec21[1] = fRec21[0];
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec17[1] = fRec17[0];
			IOTA0 = faust_wrap_add(IOTA0, 1);
			fRec5[1] = fRec5[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			iVec5[1] = iVec5[0];
			iRec30[1] = iRec30[0];
			fRec29[1] = fRec29[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fVec6[1] = fVec6[0];
			fRec33[1] = fRec33[0];
			fVec7[1] = fVec7[0];
			fRec34[1] = fRec34[0];
			fRec26[1] = fRec26[0];
			fVec8[1] = fVec8[0];
			fRec6[1] = fRec6[0];
			fVec9[1] = fVec9[0];
			fRec7[1] = fRec7[0];
			fRec35[1] = fRec35[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fVec10[1] = fVec10[0];
			fRec11[1] = fRec11[0];
			fVec11[1] = fVec11[0];
			fRec12[1] = fRec12[0];
			iVec13[1] = iVec13[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			iVec14[1] = iVec14[0];
			iRec41[1] = iRec41[0];
			fRec43[1] = fRec43[0];
			iRec44[1] = iRec44[0];
			fVec15[1] = fVec15[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fVec16[2] = fVec16[1];
			fVec16[1] = fVec16[0];
			fRec42[1] = fRec42[0];
			fRec47[1] = fRec47[0];
			iRec52[1] = iRec52[0];
			iRec53[1] = iRec53[0];
			fVec17[1] = fVec17[0];
			fRec51[1] = fRec51[0];
			fRec54[1] = fRec54[0];
			fRec50[1] = fRec50[0];
			fRec55[1] = fRec55[0];
			fRec56[1] = fRec56[0];
			fRec57[1] = fRec57[0];
			fRec58[1] = fRec58[0];
			fVec18[1] = fVec18[0];
			fRec59[1] = fRec59[0];
			fVec19[1] = fVec19[0];
			fRec49[1] = fRec49[0];
			fRec48[1] = fRec48[0];
			fRec61[2] = fRec61[1];
			fRec61[1] = fRec61[0];
			fRec62[1] = fRec62[0];
			fRec64[1] = fRec64[0];
			iVec20[1] = iVec20[0];
			iRec63[1] = iRec63[0];
			fRec65[1] = fRec65[0];
			iVec21[1] = iVec21[0];
			iRec66[1] = iRec66[0];
			iRec67[1] = iRec67[0];
			fVec22[1] = fVec22[0];
			fRec60[1] = fRec60[0];
			fRec68[1] = fRec68[0];
			iVec23[1] = iVec23[0];
			iRec69[1] = iRec69[0];
			fRec70[1] = fRec70[0];
			fVec24[1] = fVec24[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fVec26[1] = fVec26[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fVec27[1] = fVec27[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}

};

#endif
