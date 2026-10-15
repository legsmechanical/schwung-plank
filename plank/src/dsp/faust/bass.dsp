/*
   ┏━━━┓╱╱╱╱╱┏┓╱╱┏┓╱╱╱╱╱┏┓╱╱
   ┃┏━┓┃╱╱╱╱╱┃┃╱╱┃┃╱╱╱╱╱┃┃╱╱╱
   ┃┗━┛┣┓┏┳━━┫┃┏┓┃┃╱╱┏━━┫┗━┳━━┓
   ┃┏━━┫┃┃┃┏┓┃┗┛┃┃┃╱┏┫┏┓┃┏┓┃━━┫
   ┃┃╱╱┃┗┛┃┃┃┃┏┓┃┃┗━┛┃┏┓┃┗┛┣━━┃
   ┗┛╱╱┗━━┻┛┗┻┛┗┛┗━━━┻┛┗┻━━┻━━┛
    ━━━━━━━━━━━━━━━━━━━━━━━━━━

    Copyright (c) 2024 Punk Labs LLC

    This section is part of OneTrick CHONK

    OneTrick CHONK is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by the Free
    Software Foundation, either version 3 of the License, or (at your option)
    any later version.

    OneTrick CHONK is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
    more details.

    You should have received a copy of the GNU General Public License along with
    OneTrick CHONK.  If not, see <http://www.gnu.org/licenses/>.
*/

declare name "OneTrick CHONK Bass";
declare author "Punk Labs LLC";
declare copyright "2024 Punk Labs LLC";
declare version "1.0";

import("onetrick.lib");
import("params.lib");


// env = en.ar(20/1000, 150/1000, ot.input.trigger) * ot.input.velocity;
// osc = os.osc(ot.input.freq/2) * 0.5;
// bass = osc * env;

// The hands' strengths (Noise), at Noise 50. Against fingerEnergy's scale.
FINGER_HISS = 0.010;   // fingertip on the windings as it plucks
SLIDE_RUB = 0.020;     // a sliding finger on roundwound strings: the zzzip
SHIFT_SQUEAK = 0.016;  // the hand moving to a new position drags along them
LIFT_RUB = 0.006;      // ... and lifting off rubs as it goes
LIFT = 0.030;          // a finger lifting off a fretted string flicks it
HAMMER_THUD = 0.012;   // the fingertip hitting the fret under a hammer-on
BUZZ = 0.35;           // a hard pluck slaps the string into the frets
BUZZ_AT = 0.45;        // ... past this fraction of the pluck's size

bass = result with {
    /*
        Low E: 41Hz
        High C on a 6 string 24th fret: 523
    */
    minNote = 24; // 28=Low E, 26=Drop D, 24=Drop C
    maxNote = 67; // High G, hitting waveguide limit w/ current arrangement...
    key = max(0, ot.input.key-24);
    trigger = ba.if((key>=minNote)*(key<=maxNote), ot.input.trigger, 0);
    // sizeBridgeToNut=89/100;
    minFreq = ba.midikey2hz(minNote);
    maxFreq = ba.midikey2hz(maxNote);
    maxSegmentLength = pm.f2l(minFreq);
    stringSegment(samples) = pm.waveguide(pm.l2s(maxSegmentLength), samples);

    slideKey = ot.timer.whileHeldScaledCumulative(articulationSlide!=0, ot.input.trigger, articulationSlide);

    // TODO: We shouldn't change bounceEfficienty, we should mute where we pick!
    //bounceEfficiencyOpen = 0.995;
    stringNote01 = stringNote : it.remap(minNote, maxNote, 0, 1);
    stringFreq01 = stringFreq : it.remap(ba.midikey2hz(minNote), ba.midikey2hz(maxNote), 0, 1);
    sustainTerm = it.interpolate_linear(sustain, 0.98, 1);
    bounceEfficiencyOpen = it.interpolate_linear(stringFreq01, 0.9945, 0.9999) * sustainTerm * deadTerm;
    bounceEfficiencyMuted = 0.5;
    articulationMuteTerm = it.interpolate_linear(articulationMute, 1, it.interpolate_linear(stringFreq01, 0.75, 0.95));
    // ── SCHWUNG PORT ADDITION (not upstream) ──────────────────────────────
    // The released string damps to bounceEfficiencyRelease instead of straight
    // to bounceEfficiencyMuted.
    //
    // The knob is GEOMETRIC IN THE DECAY RATE, which is the same as linear in
    // the LOG OF THE RING TIME: every step multiplies the ring by the same
    // ratio, so it moves evenly from one end to the other.
    //
    // ⚠ This first interpolated the log of the two EFFICIENCIES, which is
    // linear in the RATE — and ring time is 1/rate, so the time came out a
    // hyperbola: 7x the minimum at 90% of the knob, then a 47x jump in the
    // last tenth. Both endpoints measured correctly either way, which is why
    // the tests were green; it simply played dead. Josh, on the device: "ring
    // seems to have very little effect until you get very near its max".
    //
    // The endpoints are still exact: ringTerm 0 gives bounceEfficiencyMuted,
    // upstream's release, and ringTerm 1 gives the OPEN efficiency, so a fully
    // rung note decays exactly as a held one does.
    ringRateMuted = max(1e-6, 0 - log(bounceEfficiencyMuted));
    ringRateOpen  = max(1e-6, 0 - log(bounceEfficiencyOpen*articulationMuteTerm));
    bounceEfficiencyRelease = exp(0 - exp(it.interpolate_linear(ringTerm, log(ringRateMuted), log(ringRateOpen))));
    bounceEfficiency = it.interpolate_linear(ot.input.gate : ot.smoothParamFast, bounceEfficiencyRelease,  bounceEfficiencyOpen*articulationMuteTerm) : ba.line(2/1000*ma.SR);

    stringThicknessDamping = stringNote : it.remap(minNote+6, maxNote-6, 0, 1) : max(0) : min(1) : it.interpolate_linear(_, 0.75, 1);
    stringCutoff = ot.interpolate_freq(stringBrightness, 8000, 12000) * stringThicknessDamping * (1-articulationMute*0.70);


    // stringFilter = fi.lowpass(1, stringCutoff);
    stringFilter = ot.filter.pinking(it.interpolate_linear(stringBrightness, 0.1, 0.04));
    
    //stringFilter = seq(i, 2, pm.bridgeFilter(stringBrightness * 0.5, 0));
    //stringFilter = fi.svf.lp(stringCutoff*1.27201964951, 0.57735026919);
    // SCHWUNG PORT ADDITION: the corners move with the pick direction.
    transientFilter = fi.highpass(1, pickClickHP) : fi.lowpass(1, pickClickLP);
    bridgeFilter = stringFilter;
    nutFilter = stringFilter;
    toneFilter = fi.lowpass(1, toneKnob); // Passive bass: 1st order LPF

    shift = ot.input.pitchShiftSmooth(midiPitchWheelRange)+((ot.input.aftertouch*midiAftertouchRange) : ot.smoothParamFast);
    clampNote = max(minNote) : min(maxNote);
    // ── SCHWUNG PORT ADDITION (not upstream) ──────────────────────────────
    // Was: interpolate_linear(articulationLegato+(abs(slideKey)>0.1), ...) --
    // fretting was welded to Legato and to the slide pads, and gliding was
    // welded to Legato. Both are now switches of their own (params.lib).
    // articulationFrets defaults ON and glideTerm = max(legato, glide), so
    // every combination that existed before behaves as it did.
    quantizeFrets = _ <: it.interpolate_linear(articulationFrets, _, ot.quantizeFrets);
    // SCHWUNG PORT ADDITION: a slide moves at so many ms PER FRET (Slide_Rate,
    // set by the wrapper for a slide), so a long one takes longer, as a hand
    // does; the glide after it only rounds off the arrival. 0 = no limit.
    ratelimit(r) = step ~ _ with { step(y, x) = y + max(0 - r, min(r, x - y)); };
    slideRate = ba.if(slideMsPerFret > 0, 1/(max(0.0002, slideMsPerFret)*ma.SR), 128);   // semitones per sample
    stringSlide = ratelimit(slideRate) : ot.smoothT60_WithoutWake(glideTerm*glideTime) : +(slideKey) : quantizeFrets;
    // stringSlide = ba.line(articulationLegato * 80/1000*ma.SR) : quantizeFrets;
    // ── SCHWUNG PORT ADDITION: a hammer-on or pull-off does not travel ────
    // The finger lands on (or leaves) the fret and the string's speaking
    // length changes at once. smoothWaveguide's "2 ms" is a 2 ms TIME
    // CONSTANT (onetrick's timeScale is 1): ~9 ms to settle, which made every
    // note change a little bend. Only a glide or a slide travels now; any
    // other change settles in 0.15 ms, which still keeps the delay-line jump
    // from clicking. smoothT60 (not si.smooth) for its reset on wake.
    hammerMode = glideTerm*glideTime < 0.002;
    pitchTau = ba.if(hammerMode, 0.00015, 0.002);
    stringNote = key : stringSlide : +(shift) : clampNote : ot.smoothT60(pitchTau);
    stringFreq = ba.midikey2hz(stringNote) * fineTune; // Smooth prevents accidental pops/brightness
    stringLength = pm.f2l(stringFreq)/2;

    // Single pickup Fenders are at about 20% pos
    // P-Bass: High strings at 14%, Low at 18%
    // String length is 34in-35in or 86cm-89cm
    pickupPosCM = it.interpolate_linear(pickupPos01, 12, 20);
    pickupPos = it.interpolate_linear(stringNote01, pickupPosCM*3, pickupPosCM) / 100;


    pickSpeed = ot.input.velocity;
    fingerTravel01 = pickSpeed;
    fingerTravel01Pow = 1-(1-fingerTravel01)*(1-fingerTravel01);
    //fingerTravel01 = pow(pickSpeed, 0.75);
    //fingerTravel01 = 1-(1-pickSpeed)*(1-pickSpeed);
    fingerTravel = it.interpolate_linear(fingerTravel01, 0.2, 1.0);// * it.interpolate_linear(stringNote01, 1, 0.4); //String moves less at higher frequencies

    //fingerEnergy = ot.ar(it.interpolate_linear(pickSpeed, 1.5, 0.2)/1000, 20/1000, trigger) * fingerTravel : ot.filterTriggerClicks(trigger) : /(4);
    // SCHWUNG PORT ADDITION: pickEnergy trims the upstroke, pickSign sets which
    // way the string is pushed. Only the PLUCK is trimmed -- fingerTravel is
    // also the energy budget strikePickup meters against, and trimming that
    // would quietly change how hard the string can be driven at all.
    fingerEnergy = ot.stringPluck(stringFreq, fingerTravel*pickEnergy/3*strengthVar, trigger) * pickSign;

    // TODO: Come up with a nicer exciter...
    // fingerEnergy = ot.ar(it.interpolate_linear(pickSpeed, 0.15, 0.02)/stringFreq, 1/stringFreq*4, trigger) * os.osc(stringFreq) * 0.25;


    clickVolume = pow(pickSpeed, 1.5);
    strikeHardnessAdjusted = it.interpolate_linear(articulationStyleAmount, strikeHardness, articulationStyleHardness) * clickVolume;
    transientEnv = ot.ar(0.2/1000, it.interpolate_linear(strikeHardnessAdjusted, 2, 8)/1000*pickClickDecay, trigger) * strikeHardnessAdjusted * 1.0;
    transientEnergy = ot.noise * transientEnv : transientFilter : *(pickSign);

    bounce(efficiency, signal) = result with {
        // TODO: Nonlinear efficiency?
        result = signal * efficiency;
    };

    // ── SCHWUNG PORT ADDITION: the hands (Noise, params.lib) ─────────────
    // Each is a few multiplies and a filter, and each is * hands, so Noise 0
    // is upstream's string exactly. Strengths are against fingerEnergy's
    // scale (a full pluck injects ~1/3).
    hands = handsNoise * 2;                              // 50% = 1
    rnd(i) = no.noises(5, i) : ba.sAndH(trigger);       // per pluck, -1..1
    gate = ot.input.gate;
    // Strength: no two plucks the same (+-1.5 dB at 50).
    strengthVar = ba.db2linear(1.5 * hands * rnd(0));
    // Dead notes: now and then the fretting finger is a little off the fret
    // or the string is half-damped by the other hand, and the note dies fast.
    // ~8% of plucks at 50, ~16% at 100; how dead varies.
    deadNote = (rnd(1) > 1 - 0.16*hands);
    deadTerm = 1 - deadNote * (0.004 + 0.004*abs(rnd(2)));
    // The windings: roundwound strings hiss under a moving finger.
    handNoise = no.noise;                                // one source for all of it
    rubBand = handNoise : fi.bandpass(1, 700, 3500);
    keyAtPick = key : ba.sAndH(trigger');
    trigEdge = trigger;
    shiftTrig = trigEdge * (abs(key - keyAtPick) >= 3);  // re-plucked elsewhere: the hand moved
    gateFall = (gate < 0.5) * (gate' >= 0.5);
    keyMoved = (key != key') * (gate >= 0.5) * (1 - trigger);
    hammerOnTrig = keyMoved * hammerMode;                 // a hammer-on / pull-off: no pluck, no glide
    slideSpeed = abs(stringNote - stringNote') * ma.SR : si.smooth(ba.tau2pole(0.01));   // st/s
    rubAmt = SLIDE_RUB * min(1, slideSpeed/40) * (1 - hammerMode)
           + SHIFT_SQUEAK * en.ar(0.006, 0.07, shiftTrig) * (0.5 + 0.5*rnd(3))
           + LIFT_RUB * en.ar(0.001, 0.035, gateFall)
           + FINGER_HISS * en.ar(0.0005, 0.012, trigger) * pickSpeed;
    handsExcite = (rubBand * rubAmt
           + LIFT * en.ar(0.0003, 0.002, gateFall) : fi.lowpass(1, 900))
           + (handNoise : fi.lowpass(1, 1800)) * en.ar(0.0002, 0.005, hammerOnTrig) * HAMMER_THUD * (1 + 0.4*rnd(4));
    handsEnergy = handsExcite * hands;
    // Fret clank: a hard pluck swings the string into the frets. Soft-clipping
    // the wave at the bridge past a fraction of the pluck's own size, only
    // above ~60% velocity: it clanks while the note is big, then lets go.
    buzzAmt = BUZZ * hands * max(0, pickSpeed - 0.6) / 0.4;
    buzzAt = BUZZ_AT * fingerTravel / 3;
    buzz(x) = x - buzzAmt*(x - max(0 - buzzAt, min(buzzAt, x)));

    bridge = pm.lTermination(_
        : bounce(-bounceEfficiency)
        : bridgeFilter
        : buzz
        , pm.basicBlock);
    
    nut = pm.rTermination(pm.basicBlock, _
        : bounce(-bounceEfficiency)
        : nutFilter
        );
    

    //pickup(amount, x, y, s) = x, y, s+(x+y)*amount;
    pickup = pm.out;
    // excite = fingerEnergy + transientEnergy;
    // strike(pos01, excite) = (+(excite), +(excite:delay), _) with {
    //     fromPos = 0 / 100;
    //     toPos = 40 / 100;
    //     maxDelayS = pm.l2s(max(fromPos, toPos));
    //     delay = de.fdelay(maxDelayS, pm.l2s(it.interpolate_linear(pos01, fromPos, toPos)));
    // };
    //strike = pm.in; // Keep it simple
    strikePickup(thump, click, left, right, output) = (result_left, result_right, result_output) with {
        result_left = left + finalExcite + handsEnergy;
        result_right = right + finalExcite + handsEnergy;
        currentEnergy = (left+right):an.amp_follower(10/1000) :*(3);
        energyRequired01 = fingerTravel-currentEnergy : it.remap(-0.1, 0.1, 0, 1) : max(0) : min(1);
        appliedThump = thump * energyRequired01;
        appliedClick = click * energyRequired01*(1-articulationLegato);
        finalExcite = appliedThump+appliedClick;
        extraThump = it.interpolate_linear(articulationMute, mixThump, 1.5) * fingerTravel01Pow;
        result_output = left+right+(finalExcite+appliedClick+(appliedThump*extraThump))*(1-articulationLegato) + handsEnergy*0.5;
    };

    // If we need to limit the energy, we should do it in strike to reduce latency
    // limitString(left, right, out) = left+correction, right+correction, out with {
    //     total_energy = left+right;
    //     clamped_energy = total_energy : max(-1) : min(1);
    //     correction = (clamped_energy - total_energy) / 2;
    // };
    
    // This is an estimate from observation...
    butterworth1PoleLowpassCorrection(cutoff) = ((ma.log2(cutoff)-12)*0.333-0.75);
    // sampleCorrection = -4.5 + butterworth1PoleLowpassCorrection(stringCutoff)*2;
    pinkingCorrection(brightness) = brightness*0.3;
    sampleCorrection = -5.05 + pinkingCorrection(stringBrightness);

    output = result with {
        chain = pm.chain(
            bridge
            : stringSegment(pm.l2s(pickupPos))
            : strikePickup(fingerEnergy, transientEnergy) // Controllable
            : stringSegment(pm.l2s(stringLength)-pm.l2s(pickupPos) + sampleCorrection)
            : nut
        );
        result = pm.endChain(chain);
    };

    //spectral_tilt = fi.spectral_tilt(0, 20, 5000, -1/2);

    bassFix = fi.peak_eq_cq(6, 31, 0.5) : *(ba.db2linear(-3));

    result = output : ot.filterString : bassFix : toneFilter : ot.dcblocker; // : fi.highpass(4, 1000);
};


process = bass : si.bus(1);
