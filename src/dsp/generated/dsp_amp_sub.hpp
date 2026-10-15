/* ------------------------------------------------------------
name: "amp_sub"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_Amp_sub -es 1 -mcd 16 -mdd 1024 -mdy 33 -double -ftz 0
------------------------------------------------------------ */

#ifndef  __DSP_Amp_sub_H__
#define  __DSP_Amp_sub_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include "valve.h"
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
#define FAUSTCLASS DSP_Amp_sub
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

static double DSP_Amp_sub_faustpower2_f(double value) {
	return value * value;
}
static double DSP_Amp_sub_faustpower3_f(double value) {
	return value * value * value;
}

class DSP_Amp_sub : public dsp {
	
 private:
	
	int fSampleRate;
	double fConst0;
	double fConst1;
	double fConst2;
	double fConst3;
	double fConst4;
	double fConst5;
	double fConst6;
	double fConst7;
	double fConst8;
	double fConst9;
	double fConst10;
	FAUSTFLOAT fCheckbox0;
	double fConst11;
	double fConst12;
	double fConst13;
	double fConst14;
	double fConst15;
	double fConst16;
	double fConst17;
	FAUSTFLOAT fVslider0;
	FAUSTFLOAT fVslider1;
	double fConst18;
	double fConst19;
	FAUSTFLOAT fVslider2;
	double fConst20;
	double fConst21;
	double fConst22;
	double fConst23;
	double fConst24;
	double fConst25;
	double fConst26;
	double fConst27;
	double fConst28;
	double fConst29;
	double fConst30;
	double fConst31;
	double fConst32;
	double fRec20[3];
	double fConst33;
	FAUSTFLOAT fHslider0;
	double fConst34;
	double fRec21[2];
	double fVec0[2];
	double fRec19[2];
	double fRec18[3];
	double fVec1[2];
	double fConst35;
	double fRec16[2];
	double fRec17[2];
	double fConst36;
	double fRec15[2];
	double fConst37;
	double fConst38;
	double fConst39;
	double fRec22[2];
	double fVec2[2];
	double fRec14[2];
	double fRec13[2];
	double fRec12[3];
	double fVec3[2];
	double fConst40;
	double fRec10[2];
	double fRec11[2];
	double fRec9[2];
	double fRec23[2];
	double fRec8[4];
	double fVec4[2];
	double fRec7[2];
	double fRec6[3];
	double fVec5[2];
	double fRec4[2];
	double fRec5[2];
	double fRec3[2];
	double fRec24[2];
	double fVec6[2];
	double fRec26[2];
	double fRec27[2];
	double fRec25[2];
	double fRec28[2];
	double fConst41;
	double fConst42;
	double fConst43;
	double fRec2[3];
	double fVec7[2];
	double fRec1[2];
	double fConst44;
	double fConst45;
	double fRec0[3];
	double fRec30[2];
	double fRec29[3];
	
 public:
	DSP_Amp_sub() {
	}
	
	DSP_Amp_sub(const DSP_Amp_sub&) = default;
	
	virtual ~DSP_Amp_sub() = default;
	
	DSP_Amp_sub& operator=(const DSP_Amp_sub&) = default;
	
	void metadata(Meta* m) { 
		m->declare("analyzers.lib/name", "Faust Analyzer Library");
		m->declare("analyzers.lib/version", "1.4.0");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_Amp_sub -es 1 -mcd 16 -mdd 1024 -mdy 33 -double -ftz 0");
		m->declare("filename", "amp_sub.dsp");
		m->declare("filters.lib/dcblockerat:author", "Julius O. Smith III");
		m->declare("filters.lib/dcblockerat:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/dcblockerat:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/filterbank:author", "Julius O. Smith III");
		m->declare("filters.lib/filterbank:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/filterbank:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/low_shelf:author", "Julius O. Smith III");
		m->declare("filters.lib/low_shelf:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/low_shelf:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass0_highpass1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowshelf:author", "Julius O. Smith III");
		m->declare("filters.lib/lowshelf:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowshelf:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/pole:author", "Julius O. Smith III");
		m->declare("filters.lib/pole:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/pole:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "LicenseRef-STK-4.3");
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
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "amp_sub");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.7.0");
		m->declare("tonestack.dsp/id", "tonestack_imp");
	}

	virtual int getNumInputs() {
		return 1;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int sample_rate) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, static_cast<double>(fSampleRate)));
		fConst1 = std::tan(282.7433388230814 / fConst0);
		fConst2 = 1.0 / fConst1;
		fConst3 = 1.0 / ((fConst2 + 1.0000000000000004) / fConst1 + 1.0);
		fConst4 = 1.0 / DSP_Amp_sub_faustpower2_f(fConst1);
		fConst5 = 1.0 / (fConst2 + 1.0);
		fConst6 = 1.0 - fConst2;
		fConst7 = std::tan(2827.4333882308138 / fConst0);
		fConst8 = 1.0 / fConst7;
		fConst9 = (fConst8 + 1.414213562373095) / fConst7 + 1.0;
		fConst10 = 1.0 / (fConst1 * fConst9);
		fConst11 = std::tan(97.38937226128358 / fConst0);
		fConst12 = 1.0 / fConst11;
		fConst13 = 1.0 / (fConst12 + 1.0);
		fConst14 = 0.025 / fConst11;
		fConst15 = 1.0 / std::tan(20517.741620594938 / fConst0);
		fConst16 = 1.0 / (fConst15 + 1.0);
		fConst17 = 2.0 * fConst0;
		fConst18 = DSP_Amp_sub_faustpower2_f(fConst17);
		fConst19 = DSP_Amp_sub_faustpower3_f(fConst17);
		fConst20 = 3.0 * fConst19;
		fConst21 = 1.0 / std::tan(414.6902302738527 / fConst0);
		fConst22 = 1.0 / (fConst21 + 1.0);
		fConst23 = 1.0 - fConst15;
		fConst24 = 1.0 / std::tan(270.1769682087222 / fConst0);
		fConst25 = 1.0 / (fConst24 + 1.0);
		fConst26 = std::tan(5654.8667764616275 / fConst0);
		fConst27 = 1.0 / fConst26;
		fConst28 = (fConst27 + 1.414213562373095) / fConst26 + 1.0;
		fConst29 = 0.9302847925323914 / fConst28;
		fConst30 = 1.0 / fConst28;
		fConst31 = (fConst27 + -1.414213562373095) / fConst26 + 1.0;
		fConst32 = 2.0 * (1.0 - 1.0 / DSP_Amp_sub_faustpower2_f(fConst26));
		fConst33 = 0.441 / fConst0;
		fConst34 = 1.0 - 44.1 / fConst0;
		fConst35 = 1.0 - fConst24;
		fConst36 = 1.0 - fConst12;
		fConst37 = 3.141592653589793 / fConst0;
		fConst38 = 1.0 / (fConst37 + 1.0);
		fConst39 = 1.0 - fConst37;
		fConst40 = 1.0 - fConst21;
		fConst41 = 1.0 / fConst9;
		fConst42 = (fConst8 + -1.414213562373095) / fConst7 + 1.0;
		fConst43 = 2.0 * (1.0 - 1.0 / DSP_Amp_sub_faustpower2_f(fConst7));
		fConst44 = (fConst2 + -1.0000000000000004) / fConst1 + 1.0;
		fConst45 = 2.0 * (1.0 - fConst4);
	}
	
	virtual void instanceResetUserInterface() {
		fCheckbox0 = static_cast<FAUSTFLOAT>(0.0);
		fVslider0 = static_cast<FAUSTFLOAT>(0.5);
		fVslider1 = static_cast<FAUSTFLOAT>(0.5);
		fVslider2 = static_cast<FAUSTFLOAT>(0.5);
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 3; l0 = faust_wrap_add(l0, 1)) {
			fRec20[l0] = 0.0;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fRec21[l1] = 0.0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fVec0[l2] = 0.0;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec19[l3] = 0.0;
		}
		for (int l4 = 0; l4 < 3; l4 = faust_wrap_add(l4, 1)) {
			fRec18[l4] = 0.0;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fVec1[l5] = 0.0;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec16[l6] = 0.0;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec17[l7] = 0.0;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec15[l8] = 0.0;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec22[l9] = 0.0;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fVec2[l10] = 0.0;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec14[l11] = 0.0;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec13[l12] = 0.0;
		}
		for (int l13 = 0; l13 < 3; l13 = faust_wrap_add(l13, 1)) {
			fRec12[l13] = 0.0;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fVec3[l14] = 0.0;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec10[l15] = 0.0;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec11[l16] = 0.0;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec9[l17] = 0.0;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec23[l18] = 0.0;
		}
		for (int l19 = 0; l19 < 4; l19 = faust_wrap_add(l19, 1)) {
			fRec8[l19] = 0.0;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fVec4[l20] = 0.0;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec7[l21] = 0.0;
		}
		for (int l22 = 0; l22 < 3; l22 = faust_wrap_add(l22, 1)) {
			fRec6[l22] = 0.0;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fVec5[l23] = 0.0;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec4[l24] = 0.0;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec5[l25] = 0.0;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec3[l26] = 0.0;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec24[l27] = 0.0;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fVec6[l28] = 0.0;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec26[l29] = 0.0;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec27[l30] = 0.0;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec25[l31] = 0.0;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec28[l32] = 0.0;
		}
		for (int l33 = 0; l33 < 3; l33 = faust_wrap_add(l33, 1)) {
			fRec2[l33] = 0.0;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fVec7[l34] = 0.0;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fRec1[l35] = 0.0;
		}
		for (int l36 = 0; l36 < 3; l36 = faust_wrap_add(l36, 1)) {
			fRec0[l36] = 0.0;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fRec30[l37] = 0.0;
		}
		for (int l38 = 0; l38 < 3; l38 = faust_wrap_add(l38, 1)) {
			fRec29[l38] = 0.0;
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
	
	virtual DSP_Amp_sub* clone() {
		return new DSP_Amp_sub(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("amp_sub");
		ui_interface->declare(&fCheckbox0, "alias", "");
		ui_interface->declare(&fCheckbox0, "tooltip", "Allow frequencies below 31Hz");
		ui_interface->addCheckButton(".amp.highgain", &fCheckbox0);
		ui_interface->declare(&fVslider1, "alias", "");
		ui_interface->addVerticalSlider(".amp.tonestack.Bass", &fVslider1, FAUSTFLOAT(0.5), FAUSTFLOAT(0.0), FAUSTFLOAT(1.0), FAUSTFLOAT(0.01));
		ui_interface->declare(&fVslider0, "alias", "");
		ui_interface->addVerticalSlider(".amp.tonestack.Middle", &fVslider0, FAUSTFLOAT(0.5), FAUSTFLOAT(0.0), FAUSTFLOAT(1.0), FAUSTFLOAT(0.01));
		ui_interface->declare(&fVslider2, "alias", "");
		ui_interface->addVerticalSlider(".amp.tonestack.Treble", &fVslider2, FAUSTFLOAT(0.5), FAUSTFLOAT(0.0), FAUSTFLOAT(1.0), FAUSTFLOAT(0.01));
		ui_interface->addHorizontalSlider("Gain", &fHslider0, FAUSTFLOAT(5e+01), FAUSTFLOAT(0.0), FAUSTFLOAT(1e+02), FAUSTFLOAT(0.1));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		int iSlow0 = static_cast<int>(static_cast<double>(fCheckbox0));
		double fSlow1 = static_cast<double>(fVslider0);
		double fSlow2 = 0.0005 * fSlow1;
		double fSlow3 = std::exp(3.4 * (static_cast<double>(fVslider1) + -1.0));
		double fSlow4 = 0.02025 * fSlow3;
		double fSlow5 = fConst17 * (fSlow2 + fSlow4 + 0.0028087500000000005);
		double fSlow6 = 2.5312500000000006e-07 * fSlow1;
		double fSlow7 = fConst18 * (fSlow1 * (1.0125e-05 * fSlow3 + -2.75625e-07 - fSlow6) + 2.4210000000000004e-05 * fSlow3 + 7.4525e-07);
		double fSlow8 = fSlow5 + fSlow7;
		double fSlow9 = 7.650000000000002e-10 * fSlow3 - 1.9125000000000002e-11 * fSlow1;
		double fSlow10 = 1.4000000000000001e-09 * fSlow3;
		double fSlow11 = fConst19 * (fSlow1 * (fSlow9 + -1.5875000000000007e-11) + fSlow10 + 3.500000000000001e-11);
		double fSlow12 = -1.0 - (fSlow8 + fSlow11);
		double fSlow13 = 0.6585911971499788 / fSlow12;
		double fSlow14 = static_cast<double>(fVslider2);
		double fSlow15 = fConst18 * (1.4e-07 * fSlow14 + fSlow1 * (2.8437500000000003e-07 - fSlow6) + fSlow3 * (1.0125e-05 * fSlow1 + 1.8100000000000002e-06) + 4.525e-08);
		double fSlow16 = fSlow1 * (fSlow9 + 1.9125000000000002e-11) + fSlow14 * (fSlow10 + 3.500000000000001e-11 * (1.0 - fSlow1));
		double fSlow17 = fConst20 * fSlow16;
		double fSlow18 = fConst17 * (fSlow4 + fSlow2 + 6.25e-05 * fSlow14 + 0.00050625);
		double fSlow19 = fSlow15 + fSlow17 - fSlow18;
		double fSlow20 = fConst33 * static_cast<double>(fHslider0);
		double fSlow21 = 1.0 / fSlow12;
		double fSlow22 = fSlow7 - (fSlow5 + 3.0 * (1.0 - fSlow11));
		double fSlow23 = fSlow8 - 3.0 * (fSlow11 + 1.0);
		double fSlow24 = fSlow5 + fSlow11 + (-1.0 - fSlow7);
		double fSlow25 = fSlow18 + fSlow15;
		double fSlow26 = fSlow25 - fSlow17;
		double fSlow27 = fConst19 * fSlow16;
		double fSlow28 = fSlow18 + fSlow27 - fSlow15;
		double fSlow29 = fSlow25 + fSlow27;
		double fSlow30 = 0.7079457843841379 / fSlow12;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec20[0] = static_cast<double>(input0[i0]) - fConst30 * (fConst31 * fRec20[2] + fConst32 * fRec20[1]);
			fRec21[0] = fSlow20 + fConst34 * fRec21[1];
			double fTemp0 = 3e+01 * fRec21[0];
			double fTemp1 = (fRec20[2] + fRec20[0] + 2.0 * fRec20[1]) * std::pow(1e+01, 0.05 * (-8.0 + fTemp0));
			fVec0[0] = fTemp1;
			fRec19[0] = fConst29 * (fTemp1 + fVec0[1]) - 0.8605695850647829 * fRec19[1];
			fRec18[0] = fRec19[0] - (1.8405051250752198 * fRec18[1] + 0.8612942439318627 * fRec18[2]);
			double fTemp2 = 1.8508996845035413 * fRec18[1] + 0.9254498422517706 * (fRec18[2] + fRec18[0]);
			double fTemp3 = fTemp2 / (1e+05 + Ranode(TUBE_TABLE_12AU7_68k, fRec17[1]));
			fVec1[0] = fTemp3;
			fRec16[0] = fConst25 * (2.7e+03 * (fTemp3 + fVec1[1]) - fConst35 * fRec16[1]);
			fRec17[0] = -112.26066666666668 + Ftube(TUBE_TABLE_12AU7_68k, -3.718962 + fTemp2 + fRec16[0]);
			double fTemp4 = fRec17[0] - fRec17[1];
			fRec15[0] = fConst13 * (fConst14 * fTemp4 - fConst36 * fRec15[1]);
			fRec22[0] = fConst38 * (fConst39 * fRec22[1] + 0.025 * fTemp4);
			double fTemp5 = ((iSlow0) ? fRec22[0] : fRec15[0]);
			fVec2[0] = fTemp5;
			fRec14[0] = -(fConst16 * (fConst23 * fRec14[1] - (fTemp5 + fVec2[1])));
			fRec13[0] = 0.9302847925323914 * (fRec14[1] + fRec14[0]) - 0.8605695850647829 * fRec13[1];
			fRec12[0] = fRec13[0] - (1.8405051250752198 * fRec12[1] + 0.8612942439318627 * fRec12[2]);
			double fTemp6 = 1.8508996845035413 * fRec12[1] + 0.9254498422517706 * (fRec12[2] + fRec12[0]);
			double fTemp7 = fTemp6 / (1e+05 + Ranode(TUBE_TABLE_12AU7_250k, fRec11[1]));
			fVec3[0] = fTemp7;
			fRec10[0] = fConst22 * (1.5e+03 * (fTemp7 + fVec3[1]) - fConst40 * fRec10[1]);
			fRec11[0] = -95.67706666666666 + Ftube(TUBE_TABLE_12AU7_250k, -2.314844 + fTemp6 + fRec10[0]);
			double fTemp8 = fRec11[0] - fRec11[1];
			fRec9[0] = fConst13 * (fConst14 * fTemp8 - fConst36 * fRec9[1]);
			fRec23[0] = fConst38 * (fConst39 * fRec23[1] + 0.025 * fTemp8);
			fRec8[0] = 2.0 * ((iSlow0) ? fRec23[0] : fRec9[0]) - fSlow21 * (fSlow22 * fRec8[1] + fSlow23 * fRec8[2] + fSlow24 * fRec8[3]);
			double fTemp9 = fSlow19 * fRec8[1] + fSlow26 * fRec8[2] + fSlow28 * fRec8[3] - fSlow29 * fRec8[0];
			fVec4[0] = fSlow30 * fTemp9;
			fRec7[0] = fSlow13 * fTemp9 + 0.9302847925323914 * fVec4[1] - 0.8605695850647829 * fRec7[1];
			fRec6[0] = fRec7[0] - (1.8405051250752198 * fRec6[1] + 0.8612942439318627 * fRec6[2]);
			double fTemp10 = 1.8508996845035413 * fRec6[1] + 0.9254498422517706 * (fRec6[2] + fRec6[0]);
			double fTemp11 = fTemp10 / (1e+05 + Ranode(TUBE_TABLE_6V6_250k, fRec5[1]));
			fVec5[0] = fTemp11;
			fRec4[0] = fConst16 * (4.1e+02 * (fTemp11 + fVec5[1]) - fConst23 * fRec4[1]);
			fRec5[0] = -110.3119512195122 + Ftube(TUBE_TABLE_6V6_250k, -0.572721 + fTemp10 + fRec4[0]);
			double fTemp12 = fRec5[0] - fRec5[1];
			fRec3[0] = fConst13 * (fConst14 * fTemp12 - fConst36 * fRec3[1]);
			fRec24[0] = fConst38 * (fConst39 * fRec24[1] + 0.025 * fTemp12);
			double fTemp13 = fTemp10 / (1e+05 + Ranode(TUBE_TABLE_6V6_68k, fRec27[1]));
			fVec6[0] = fTemp13;
			fRec26[0] = fConst16 * (4.1e+02 * (fTemp13 + fVec6[1]) - fConst23 * fRec26[1]);
			fRec27[0] = -108.22585365853661 + Ftube(TUBE_TABLE_6V6_68k, -0.581274 + fTemp10 + fRec26[0]);
			double fTemp14 = fRec27[0] - fRec27[1];
			fRec25[0] = fConst13 * (fConst14 * fTemp14 - fConst36 * fRec25[1]);
			fRec28[0] = fConst38 * (fConst39 * fRec28[1] + 0.025 * fTemp14);
			fRec2[0] = std::min<double>(0.7, ((iSlow0) ? fRec24[0] : fRec3[0])) + std::max<double>(-0.75, ((iSlow0) ? fRec28[0] : fRec25[0])) - fConst41 * (fConst42 * fRec2[2] + fConst43 * fRec2[1]);
			double fTemp15 = fRec2[2] + fRec2[0] + 2.0 * fRec2[1];
			fVec7[0] = fTemp15;
			fRec1[0] = -(fConst5 * (fConst6 * fRec1[1] - fConst10 * (fTemp15 - fVec7[1])));
			fRec0[0] = fRec1[0] - fConst3 * (fConst44 * fRec0[2] + fConst45 * fRec0[1]);
			fRec30[0] = -(fConst5 * (fConst6 * fRec30[1] - fConst41 * (fTemp15 + fVec7[1])));
			fRec29[0] = fRec30[0] - fConst3 * (fConst44 * fRec29[2] + fConst45 * fRec29[1]);
			output0[i0] = static_cast<FAUSTFLOAT>(fConst3 * (fConst4 * (fRec0[2] + (fRec0[0] - 2.0 * fRec0[1])) + 1.5848931924611136 * (fRec29[2] + fRec29[0] + 2.0 * fRec29[1])) * std::pow(1e+01, -(0.045 * (-15.0 + fTemp0))));
			fRec20[2] = fRec20[1];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fVec0[1] = fVec0[0];
			fRec19[1] = fRec19[0];
			fRec18[2] = fRec18[1];
			fRec18[1] = fRec18[0];
			fVec1[1] = fVec1[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec15[1] = fRec15[0];
			fRec22[1] = fRec22[0];
			fVec2[1] = fVec2[0];
			fRec14[1] = fRec14[0];
			fRec13[1] = fRec13[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fVec3[1] = fVec3[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec9[1] = fRec9[0];
			fRec23[1] = fRec23[0];
			for (int j0 = 3; j0 > 0; j0 = faust_wrap_sub(j0, 1)) {
				fRec8[j0] = fRec8[faust_wrap_sub(j0, 1)];
			}
			fVec4[1] = fVec4[0];
			fRec7[1] = fRec7[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fVec5[1] = fVec5[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fRec24[1] = fRec24[0];
			fVec6[1] = fVec6[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec28[1] = fRec28[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fVec7[1] = fVec7[0];
			fRec1[1] = fRec1[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
			fRec30[1] = fRec30[0];
			fRec29[2] = fRec29[1];
			fRec29[1] = fRec29[0];
		}
	}

};

#endif
