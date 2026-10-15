/* ------------------------------------------------------------
name: "amp_sansamp"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_Amp_sansamp -es 1 -mcd 16 -mdd 1024 -mdy 33 -double -ftz 0
------------------------------------------------------------ */

#ifndef  __DSP_Amp_sansamp_H__
#define  __DSP_Amp_sansamp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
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
#define FAUSTCLASS DSP_Amp_sansamp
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

class DSP_Amp_sansampSIG0 {
	
  private:
	
	int iRec0[2];
	int fSampleRate;
	
  public:
	
	int getNumInputsDSP_Amp_sansampSIG0() {
		return 0;
	}
	int getNumOutputsDSP_Amp_sansampSIG0() {
		return 1;
	}
	
	void instanceInitDSP_Amp_sansampSIG0(int sample_rate) {
		fSampleRate = sample_rate;
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			iRec0[l0] = 0;
		}
	}
	
	void fillDSP_Amp_sansampSIG0(int count, double* table) {
		for (int i1 = 0; i1 < count; i1 = faust_wrap_add(i1, 1)) {
			iRec0[0] = faust_wrap_add(1, iRec0[1]);
			table[i1] = tanh(-4.0 + 0.06299212598425197 * static_cast<double>(iRec0[1]));
			iRec0[1] = iRec0[0];
		}
	}

};

static DSP_Amp_sansampSIG0* newDSP_Amp_sansampSIG0() { return (DSP_Amp_sansampSIG0*)new DSP_Amp_sansampSIG0(); }
static void deleteDSP_Amp_sansampSIG0(DSP_Amp_sansampSIG0* dsp) { delete dsp; }

static double ftbl0DSP_Amp_sansampSIG0[128];
static double DSP_Amp_sansamp_faustpower2_f(double value) {
	return value * value;
}

class DSP_Amp_sansamp : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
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
	double fConst11;
	double fConst12;
	double fConst13;
	double fConst14;
	double fConst15;
	double fConst16;
	double fConst17;
	double fRec7[4];
	double fConst18;
	double fConst19;
	double fConst20;
	double fConst21;
	double fConst22;
	FAUSTFLOAT fVslider0;
	double fConst23;
	double fRec8[2];
	double fVec0[2];
	double fVec1[2];
	double fConst24;
	double fConst25;
	double fVec2[2];
	double fRec6[2];
	double fConst26;
	double fConst27;
	double fRec9[2];
	double fVec3[2];
	double fVec4[2];
	double fVec5[2];
	double fRec5[2];
	double fConst28;
	double fConst29;
	double fConst30;
	double fConst31;
	double fConst32;
	double fRec4[4];
	double fConst33;
	double fConst34;
	double fConst35;
	double fVec6[2];
	double fVec7[2];
	double fConst36;
	double fConst37;
	double fConst38;
	double fRec3[2];
	double fConst39;
	double fVec8[2];
	double fConst40;
	double fRec2[2];
	FAUSTFLOAT fVslider1;
	double fRec10[2];
	FAUSTFLOAT fVslider2;
	double fRec11[2];
	double fConst41;
	double fConst42;
	double fConst43;
	double fConst44;
	double fRec1[7];
	double fConst45;
	double fConst46;
	double fConst47;
	double fConst48;
	
 public:
	DSP_Amp_sansamp() {
	}
	
	DSP_Amp_sansamp(const DSP_Amp_sansamp&) = default;
	
	virtual ~DSP_Amp_sansamp() = default;
	
	DSP_Amp_sansamp& operator=(const DSP_Amp_sansamp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("bass21.dsp/author", "JPC");
		m->declare("bass21.dsp/license", "AGPL-3.0-or-later");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_Amp_sansamp -es 1 -mcd 16 -mdd 1024 -mdy 33 -double -ftz 0");
		m->declare("filename", "amp_sansamp.dsp");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/tf22t:author", "Julius O. Smith III");
		m->declare("filters.lib/tf22t:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf22t:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf3:author", "Julius O. Smith III");
		m->declare("filters.lib/tf3:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf3:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/version", "1.9.0");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "amp_sansamp");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.7.0");
	}

	virtual int getNumInputs() {
		return 1;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int sample_rate) {
		DSP_Amp_sansampSIG0* sig0 = newDSP_Amp_sansampSIG0();
		sig0->instanceInitDSP_Amp_sansampSIG0(sample_rate);
		sig0->fillDSP_Amp_sansampSIG0(128, ftbl0DSP_Amp_sansampSIG0);
		deleteDSP_Amp_sansampSIG0(sig0);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, static_cast<double>(fSampleRate)));
		fConst1 = 1.13256e-08 * fConst0;
		fConst2 = 1.0 / (fConst0 * (fConst1 + 0.000144) + 1.0);
		fConst3 = 5.641504e-07 * fConst0;
		fConst4 = 1.0 / (fConst0 * (fConst3 + 0.0029236) + 1.0);
		fConst5 = fConst0 * (fConst3 + -0.0029236) + 1.0;
		fConst6 = 3.5923641600000005e-07 * fConst0;
		fConst7 = fConst0 * (fConst0 * (fConst6 + 0.0036168492799999994) + 118.46632000000001) + 3.2e+04;
		fConst8 = (fConst0 * (fConst3 + -0.0008556) + 1.0) / fConst7;
		fConst9 = 20.68 * fConst0;
		fConst10 = fConst9 + 2.2e+04;
		fConst11 = 4.1229056e-10 * fConst0;
		fConst12 = 1.0 / (fConst0 * (fConst0 * (fConst11 + 5.3921472e-06) + 0.006529599999999999) + 1.0);
		fConst13 = fConst0 * (fConst0 * (fConst11 + 2.8110719999999996e-07) + 0.0021295999999999997) + 1.0;
		fConst14 = 1.23687168e-09 * fConst0;
		fConst15 = fConst0 * (fConst0 * (-5.3921472e-06 - fConst14) + 0.006529599999999999) + 3.0;
		fConst16 = fConst0 * (fConst0 * (fConst14 + -5.3921472e-06) + -0.006529599999999999) + 3.0;
		fConst17 = fConst0 * (fConst0 * (5.3921472e-06 - fConst11) + -0.006529599999999999) + 1.0;
		fConst18 = fConst0 * (fConst0 * (-2.8110719999999996e-07 - fConst14) + 0.0021295999999999997) + 3.0;
		fConst19 = fConst0 * (fConst0 * (fConst14 + -2.8110719999999996e-07) + -0.0021295999999999997) + 3.0;
		fConst20 = fConst0 * (fConst0 * (2.8110719999999996e-07 - fConst11) + -0.0021295999999999997) + 1.0;
		fConst21 = 2.904e-12 * fConst0;
		fConst22 = 44.1 / fConst0;
		fConst23 = 1.0 - fConst22;
		fConst24 = DSP_Amp_sansamp_faustpower2_f(fConst0);
		fConst25 = 5.808e-12 * fConst24;
		fConst26 = 0.0001452 * fConst0;
		fConst27 = 0.441 / fConst0;
		fConst28 = 1.0 / fConst7;
		fConst29 = 1.0777092480000002e-06 * fConst0;
		fConst30 = fConst0 * (fConst0 * (-0.0036168492799999994 - fConst29) + 118.46632000000001) + 9.6e+04;
		fConst31 = fConst0 * (fConst0 * (fConst29 + -0.0036168492799999994) + -118.46632000000001) + 9.6e+04;
		fConst32 = fConst0 * (fConst0 * (0.0036168492799999994 - fConst6) + -118.46632000000001) + 3.2e+04;
		fConst33 = fConst9 + 6.6e+04;
		fConst34 = 6.6e+04 - fConst9;
		fConst35 = 2.2e+04 - fConst9;
		fConst36 = 2.0 - 1.1283008e-06 * fConst24;
		fConst37 = fConst36 / fConst7;
		fConst38 = (fConst0 * (fConst3 + 0.0008556) + 1.0) / fConst7;
		fConst39 = fConst0 * (fConst1 + -0.000144) + 1.0;
		fConst40 = 2.0 - 2.26512e-08 * fConst24;
		fConst41 = 1.8399743999999998e-15 * fConst0;
		fConst42 = 4.599936e-15 * fConst0;
		fConst43 = 6.133248e-15 * fConst24;
		fConst44 = 3.066624e-16 * fConst0;
		fConst45 = 1.5487999999999999e-10 * fConst0;
		fConst46 = 6.195199999999999e-10 * fConst0;
		fConst47 = 7.743999999999999e-10 * fConst0;
		fConst48 = 64.0 * fConst24;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01);
		fVslider0 = static_cast<FAUSTFLOAT>(0.5);
		fVslider1 = static_cast<FAUSTFLOAT>(0.5);
		fVslider2 = static_cast<FAUSTFLOAT>(0.5);
	}
	
	virtual void instanceClear() {
		for (int l1 = 0; l1 < 4; l1 = faust_wrap_add(l1, 1)) {
			fRec7[l1] = 0.0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec8[l2] = 0.0;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fVec0[l3] = 0.0;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fVec1[l4] = 0.0;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fVec2[l5] = 0.0;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec6[l6] = 0.0;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec9[l7] = 0.0;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fVec3[l8] = 0.0;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fVec4[l9] = 0.0;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fVec5[l10] = 0.0;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec5[l11] = 0.0;
		}
		for (int l12 = 0; l12 < 4; l12 = faust_wrap_add(l12, 1)) {
			fRec4[l12] = 0.0;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fVec6[l13] = 0.0;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fVec7[l14] = 0.0;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec3[l15] = 0.0;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fVec8[l16] = 0.0;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec2[l17] = 0.0;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec10[l18] = 0.0;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec11[l19] = 0.0;
		}
		for (int l20 = 0; l20 < 7; l20 = faust_wrap_add(l20, 1)) {
			fRec1[l20] = 0.0;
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
	
	virtual DSP_Amp_sansamp* clone() {
		return new DSP_Amp_sansamp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("amp_sansamp");
		ui_interface->addVerticalSlider(".amp.tonestack.Bass", &fVslider1, FAUSTFLOAT(0.5), FAUSTFLOAT(0.0), FAUSTFLOAT(1.0), FAUSTFLOAT(0.01));
		ui_interface->addVerticalSlider(".amp.tonestack.Middle", &fVslider0, FAUSTFLOAT(0.5), FAUSTFLOAT(0.0), FAUSTFLOAT(1.0), FAUSTFLOAT(0.01));
		ui_interface->addVerticalSlider(".amp.tonestack.Treble", &fVslider2, FAUSTFLOAT(0.5), FAUSTFLOAT(0.0), FAUSTFLOAT(1.0), FAUSTFLOAT(0.01));
		ui_interface->addHorizontalSlider("Gain", &fHslider0, FAUSTFLOAT(5e+01), FAUSTFLOAT(0.0), FAUSTFLOAT(1e+02), FAUSTFLOAT(0.1));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		double fSlow0 = static_cast<double>(fHslider0);
		double fSlow1 = std::pow(1e+01, -(0.23500000000000001 * (0.01 * fSlow0 + -0.5)));
		double fSlow2 = fConst22 * static_cast<double>(fVslider0);
		double fSlow3 = fConst27 * fSlow0;
		double fSlow4 = fConst22 * static_cast<double>(fVslider1);
		double fSlow5 = fConst22 * static_cast<double>(fVslider2);
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec7[0] = 2.0 * static_cast<double>(input0[i0]) - fConst12 * (fConst15 * fRec7[1] + fConst16 * fRec7[2] + fConst17 * fRec7[3]);
			double fTemp0 = fConst13 * fRec7[0] + fConst18 * fRec7[1] + fConst19 * fRec7[2] + fConst20 * fRec7[3];
			fRec8[0] = fSlow2 + fConst23 * fRec8[1];
			double fTemp1 = 3.3e+03 + 1e+05 * (1.0 - fRec8[0]);
			double fTemp2 = fConst21 * fTemp1;
			double fTemp3 = 1e-08 * fTemp1;
			double fTemp4 = 2.0 * (0.0033726 + fTemp3);
			double fTemp5 = 2.0 * (7.26e-05 + fTemp3);
			double fTemp6 = 1.0 + fConst0 * (fTemp5 + fTemp2);
			fVec0[0] = fTemp0 * (1.0 + fConst0 * (fTemp2 - fTemp4)) / fTemp6;
			fVec1[0] = fConst12 * fVec0[1] - fRec6[1] * (1.0 + fConst0 * (fTemp2 - fTemp5)) / fTemp6;
			double fTemp7 = 2.0 - fConst25 * fTemp1;
			fVec2[0] = fTemp7 * fTemp0 / fTemp6;
			fRec6[0] = fVec1[1] + fConst12 * fVec2[1] - (fRec6[1] * fTemp7 - fConst12 * fTemp0 * (1.0 + fConst0 * (fTemp2 + fTemp4))) / fTemp6;
			double fTemp8 = std::min<double>(127.0, std::max<double>(0.0, 15.875 * (4.0 + fRec6[0])));
			int iTemp9 = static_cast<int>(fTemp8);
			double fTemp10 = ftbl0DSP_Amp_sansampSIG0[iTemp9];
			double fTemp11 = fTemp10 + (fTemp8 - static_cast<double>(iTemp9)) * (ftbl0DSP_Amp_sansampSIG0[std::min<int>(127, faust_wrap_add(1, iTemp9))] - fTemp10);
			fRec9[0] = fSlow3 + fConst23 * fRec9[1];
			double fTemp12 = 1e+05 * (1.0 - fRec9[0]);
			double fTemp13 = 3.3e+03 + fTemp12;
			double fTemp14 = fConst26 * fTemp13;
			double fTemp15 = fTemp12 + fTemp14;
			double fTemp16 = 3.3e+03 + fTemp15;
			fVec3[0] = fTemp11 * (3.333e+05 - fTemp14 + fTemp12) / fTemp16;
			fVec4[0] = fVec3[1] - fRec5[1] * (3.3e+03 - fTemp14 + fTemp12) / fTemp16;
			fVec5[0] = fTemp11 * (3.333e+05 + fTemp12) / fTemp16;
			fRec5[0] = fVec4[1] + fTemp11 * (3.333e+05 + fTemp15) / fTemp16 - 2.0 * (fRec5[1] * fTemp13 / fTemp16 - fVec5[1]);
			double fTemp17 = std::min<double>(127.0, std::max<double>(0.0, 15.875 * (4.0 + fRec5[0])));
			int iTemp18 = static_cast<int>(fTemp17);
			double fTemp19 = ftbl0DSP_Amp_sansampSIG0[iTemp18];
			fRec4[0] = fTemp19 + (fTemp17 - static_cast<double>(iTemp18)) * (ftbl0DSP_Amp_sansampSIG0[std::min<int>(127, faust_wrap_add(1, iTemp18))] - fTemp19) - fConst28 * (fConst30 * fRec4[1] + fConst31 * fRec4[2] + fConst32 * fRec4[3]);
			double fTemp20 = fConst10 * fRec4[0] + fConst33 * fRec4[1] + fConst34 * fRec4[2] + fConst35 * fRec4[3];
			fVec6[0] = fTemp20;
			fVec7[0] = fConst5 * fRec3[1] - fConst8 * fVec6[1];
			fRec3[0] = -(fConst4 * (fVec7[1] + fConst36 * fRec3[1] - fConst37 * fVec6[1] - fConst38 * fTemp20));
			fVec8[0] = fConst39 * fRec2[1] - fRec3[1];
			fRec2[0] = fConst2 * (fRec3[0] + (2.0 * fRec3[1] - (fVec8[1] + fConst40 * fRec2[1])));
			double fTemp21 = std::min<double>(127.0, std::max<double>(0.0, 15.875 * (4.0 - 1.1 * fRec2[0])));
			int iTemp22 = static_cast<int>(fTemp21);
			double fTemp23 = ftbl0DSP_Amp_sansampSIG0[iTemp22];
			fRec10[0] = fSlow4 + fConst23 * fRec10[1];
			double fTemp24 = 1.0 - fRec10[0];
			fRec11[0] = fSlow5 + fConst23 * fRec11[1];
			double fTemp25 = 1.0 - fRec11[0];
			double fTemp26 = DSP_Amp_sansamp_faustpower2_f(fTemp25);
			double fTemp27 = 9.70022536 + fTemp24 * (56.4053622 + (fTemp24 * (-44.752179999999996 + 0.1 * fTemp25) + 0.1 * fTemp26 - 2.2 * fTemp25)) + fTemp25 * (2.097 - 1.12 * fTemp25);
			double fTemp28 = 8.0 * fTemp27;
			double fTemp29 = fTemp25 * (1.0 - fTemp25);
			double fTemp30 = 7.1874e-14 + fTemp24 * (1.7117815307999998e-10 + fTemp24 * (-1.7117815307999998e-10 + fTemp25 * (-6.468955239999999e-09 + 5.017434399999999e-09 * fTemp25)) - 5.017434399999999e-09 * fTemp26 + 6.468955239999999e-09 * fTemp25) + 2.1780000000000002e-12 * fTemp29;
			double fTemp31 = 128.0 * fTemp30;
			double fTemp32 = fRec10[0] * fTemp24;
			double fTemp33 = fTemp32 * (33.0 + 1e+03 * fTemp29);
			double fTemp34 = fConst41 * fTemp33;
			double fTemp35 = 7.76231214e-08 + fTemp24 * (8.888281802399999e-06 + fTemp24 * (-8.888281802399999e-06 + fTemp25 * (-3.6639636e-05 + 2.7857060000000002e-05 * fTemp25)) - 2.7857060000000002e-05 * fTemp26 + 3.6639636e-05 * fTemp25) + fTemp25 * (2.9348242e-06 - 2.275042e-06 * fTemp25);
			double fTemp36 = 32.0 * fTemp35;
			double fTemp37 = 6094.88 + fTemp24 * (11210.1 - 1.32e+03 * fTemp24);
			double fTemp38 = 8.0 * fTemp37;
			double fTemp39 = 1.12e+06 - 1e+05 * fTemp24;
			double fTemp40 = 6.0 * fTemp39;
			double fTemp41 = 1.6e+02 * fTemp30;
			double fTemp42 = fConst42 * fTemp33;
			double fTemp43 = 16.0 * fTemp35;
			double fTemp44 = 0.003730485099 + fTemp24 * (0.04915614836 + fTemp24 * (-0.04882625726 + fTemp25 * (-0.0111287 + 0.00122 * fTemp25)) - 0.0112167 * fTemp26 + 0.0211254 * fTemp25) + fTemp25 * (0.005770601 - 0.00347796 * fTemp25);
			double fTemp45 = 24.0 * fTemp44;
			double fTemp46 = 4.0 * fTemp27;
			double fTemp47 = 1e+01 * fTemp37;
			double fTemp48 = 15.0 * fTemp39;
			double fTemp49 = fConst44 * fTemp33;
			double fTemp50 = 32.0 * fTemp30;
			double fTemp51 = 8.0 * fTemp44;
			double fTemp52 = 2.0 * fTemp37;
			double fTemp53 = fTemp39 + fConst0 * (fConst0 * (fConst0 * (fConst0 * (fConst0 * (fTemp50 + fTemp49) + fTemp43) + fTemp51) + fTemp46) + fTemp52);
			fRec1[0] = fTemp23 + (fTemp21 - static_cast<double>(iTemp22)) * (ftbl0DSP_Amp_sansampSIG0[std::min<int>(127, faust_wrap_add(1, iTemp22))] - fTemp23) - (fRec1[1] * (fConst0 * (fConst0 * (fTemp28 - fConst24 * (fConst0 * (fTemp31 + fTemp34) + fTemp36)) + fTemp38) + fTemp40) + fRec1[2] * (fConst0 * (fConst0 * (fConst0 * (fConst0 * (fConst0 * (fTemp41 + fTemp42) - fTemp43) - fTemp45) - fTemp46) + fTemp47) + fTemp48) + fRec1[3] * (fConst24 * (fConst24 * (64.0 * fTemp35 - fConst43 * fTemp33) - 16.0 * fTemp27) + 2e+01 * fTemp39) + fRec1[4] * (fTemp48 + fConst0 * (fConst0 * (fConst0 * (fTemp45 + fConst0 * (fConst0 * (fTemp42 - fTemp41) - fTemp43)) - fTemp46) - fTemp47)) + fRec1[5] * (fTemp40 + fConst0 * (fConst0 * (fTemp28 + fConst24 * (fConst0 * (fTemp31 - fTemp34) - fTemp36)) - fTemp38)) + fRec1[6] * (fTemp39 + fConst0 * (fConst0 * (fTemp46 + fConst0 * (fConst0 * (fTemp43 + fConst0 * (fTemp49 - fTemp50)) - fTemp51)) - fTemp52))) / fTemp53;
			double fTemp54 = -7.326e-07 + fTemp24 * (-1.613744e-05 + (fTemp24 * (1.613744e-05 + fTemp25 * (1.32e-05 - 2.2e-05 * fTemp25)) + 2.2e-05 * fTemp26 - 1.32e-05 * fTemp25)) + fTemp25 * (-1.54e-06 + 2.2e-06 * fTemp25);
			double fTemp55 = 16.0 * fTemp54;
			double fTemp56 = fTemp32 * (333.0 + fTemp25 * (7e+02 - 1e+03 * fTemp25));
			double fTemp57 = fConst45 * fTemp56;
			double fTemp58 = -0.0056682 + fTemp24 * (-0.046762 + fTemp24 * (0.047092 - 0.01 * fTemp25) - 0.01 * fTemp26 + 0.02 * fTemp25) + fTemp25 * (-0.0087 + 0.011 * fTemp25);
			double fTemp59 = 8.0 * fTemp58;
			double fTemp60 = -16.226 + fTemp24 * (-21.34 + 32.0 * fTemp24);
			double fTemp61 = 4.0 * fTemp60;
			double fTemp62 = -1.1e+04 + 1e+04 * fTemp24;
			double fTemp63 = 2.0 * fTemp62;
			double fTemp64 = fConst46 * fTemp56;
			double fTemp65 = 32.0 * fTemp54;
			double fTemp66 = 8.0 * fTemp60;
			double fTemp67 = 8.0 * fTemp62;
			double fTemp68 = 1e+01 * fTemp62;
			double fTemp69 = fConst47 * fTemp56;
			double fTemp70 = 24.0 * fTemp58;
			double fTemp71 = std::min<double>(127.0, std::max<double>(0.0, 15.875 * (4.0 + fConst0 * ((fRec1[0] * (fConst0 * (fConst0 * (fConst0 * (fTemp55 - fTemp57) + fTemp59) + fTemp61) + fTemp63) + fRec1[1] * (fConst0 * (fConst24 * (fTemp64 - fTemp65) + fTemp66) + fTemp67) + fRec1[2] * (fTemp68 - fConst0 * (fTemp61 + fConst0 * (fConst0 * (fTemp55 + fTemp69) + fTemp70))) + fConst0 * fRec1[3] * (fConst48 * fTemp54 - 16.0 * fTemp60) + fRec1[4] * (fConst0 * (fConst0 * (fTemp70 + fConst0 * (fTemp69 - fTemp55)) - fTemp61) - fTemp68) + fRec1[5] * (fConst0 * (fTemp66 - fConst24 * (fTemp65 + fTemp64)) - fTemp67) + fRec1[6] * (fConst0 * (fTemp61 + fConst0 * (fConst0 * (fTemp55 + fTemp57) - fTemp59)) - fTemp63)) / fTemp53))));
			int iTemp72 = static_cast<int>(fTemp71);
			double fTemp73 = ftbl0DSP_Amp_sansampSIG0[iTemp72];
			output0[i0] = static_cast<FAUSTFLOAT>(fSlow1 * (fTemp73 + (fTemp71 - static_cast<double>(iTemp72)) * (ftbl0DSP_Amp_sansampSIG0[std::min<int>(127, faust_wrap_add(1, iTemp72))] - fTemp73)));
			for (int j0 = 3; j0 > 0; j0 = faust_wrap_sub(j0, 1)) {
				fRec7[j0] = fRec7[faust_wrap_sub(j0, 1)];
			}
			fRec8[1] = fRec8[0];
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			fVec2[1] = fVec2[0];
			fRec6[1] = fRec6[0];
			fRec9[1] = fRec9[0];
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			fVec5[1] = fVec5[0];
			fRec5[1] = fRec5[0];
			for (int j1 = 3; j1 > 0; j1 = faust_wrap_sub(j1, 1)) {
				fRec4[j1] = fRec4[faust_wrap_sub(j1, 1)];
			}
			fVec6[1] = fVec6[0];
			fVec7[1] = fVec7[0];
			fRec3[1] = fRec3[0];
			fVec8[1] = fVec8[0];
			fRec2[1] = fRec2[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			for (int j2 = 6; j2 > 0; j2 = faust_wrap_sub(j2, 1)) {
				fRec1[j2] = fRec1[faust_wrap_sub(j2, 1)];
			}
		}
	}

};

#endif
