/* Native checks on Plank AMP. They test the AUDIO, not the readback: a knob
 * that reads back correctly and changes nothing is the failure these exist
 * to catch. The input is Plank playing a bass line, at its own level.
 *   build/amp_test [calibrate]   - calibrate prints each voice's level */
#include "../src/dsp/amp_plugin.cpp"
#include <vector>
#include <ctime>

static audio_fx_api_v2_t *api; static void *inst; static int fails = 0;
static void check(bool ok, const char *what) { printf("%s  %s\n", ok ? "ok  " : "FAIL", what); if (!ok) fails++; }

/* Plank itself, Plank PLAYER's Motown walk over Am and F
 * (tests/fixtures/plank_line.wav, 4 s, mono), looped to length and scaled to
 * a peak — by default its own, -9 dBFS. */
static std::vector<int16_t> chord(double seconds, double peak_db = -9.0) {
    static std::vector<int16_t> fx;
    if (fx.empty()) {
        FILE *f = fopen("tests/fixtures/plank_line.wav", "rb");
        if (!f) { printf("FAIL  tests/fixtures/plank_line.wav missing (run from the repo root)\n"); exit(1); }
        fseek(f, 44, SEEK_SET); int16_t v; while (fread(&v, 2, 1, f) == 1) fx.push_back(v); fclose(f);
    }
    int pk = 1; for (int16_t v : fx) pk = abs(v) > pk ? abs(v) : pk;
    float g = (float)(pow(10.0, peak_db / 20.0) * 32767.0 / pk);
    size_t n = (size_t)(seconds * 44100);
    std::vector<int16_t> s(2 * n);
    for (size_t i = 0; i < n; i++) s[2 * i] = s[2 * i + 1] = (int16_t)lrintf(fx[i % fx.size()] * g);
    return s;
}
static void fresh() { if (inst) api->destroy_instance(inst); inst = api->create_instance(NULL, NULL); }
static std::vector<int16_t> run(std::vector<int16_t> x) {
    for (size_t i = 0; i < x.size(); i += 256)          /* the last block may be short */
        api->process_block(inst, &x[i], (int)((x.size() - i) / 2 < 128 ? (x.size() - i) / 2 : 128));
    return x;
}
static double rms_db(const std::vector<int16_t> &x, int ch = 0, size_t from = 0) {
    double s = 0; size_t n = 0; for (size_t i = 2 * from + ch; i < x.size(); i += 2, n++) s += (double)x[i] * x[i];
    return 10 * log10(s / (n + 1) / (32768.0 * 32768.0) + 1e-30);
}
/* loudness while the chord is being played: its first half second */
static double body_db(const std::vector<int16_t> &x) { std::vector<int16_t> h(x.begin(), x.begin() + 2 * 22050); return rms_db(h); }
static double peak_db(const std::vector<int16_t> &x) { int p = 1; for (int16_t v : x) p = abs(v) > p ? abs(v) : p; return 20 * log10(p / 32768.0); }
/* energy in a band, from a Hann-windowed spectrum averaged over 4096-point frames */
static void fft(std::vector<double> &re, std::vector<double> &im) {
    size_t n = re.size();
    for (size_t i = 1, j = 0; i < n; i++) { size_t bit = n >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) { std::swap(re[i], re[j]); std::swap(im[i], im[j]); } }
    for (size_t len = 2; len <= n; len <<= 1) { double a = -2 * M_PI / len;
        for (size_t i = 0; i < n; i += len) for (size_t k = 0; k < len / 2; k++) {
            double wr = cos(a * k), wi = sin(a * k), xr = re[i + k + len / 2] * wr - im[i + k + len / 2] * wi, xi = re[i + k + len / 2] * wi + im[i + k + len / 2] * wr;
            re[i + k + len / 2] = re[i + k] - xr; im[i + k + len / 2] = im[i + k] - xi; re[i + k] += xr; im[i + k] += xi; } }
}
static double band_db(const std::vector<int16_t> &x, double lo, double hi, int ch = 0) {
    const size_t N = 4096; double s = 0; int frames = 0;
    for (size_t off = 0; 2 * (off + N) <= x.size(); off += N / 2, frames++) {
        std::vector<double> re(N), im(N, 0.0);
        for (size_t i = 0; i < N; i++) re[i] = x[2 * (off + i) + ch] / 32768.0 * (0.5 - 0.5 * cos(2 * M_PI * i / (N - 1)));
        fft(re, im);
        for (size_t k = (size_t)(lo * N / 44100); k <= (size_t)(hi * N / 44100) && k < N / 2; k++) s += re[k] * re[k] + im[k] * im[k];
    }
    return 10 * log10(s / (frames + 1) + 1e-30);
}
static std::vector<int16_t> take(const char *k1, const char *v1, const char *k2 = NULL, const char *v2 = NULL) {
    fresh(); if (k1) api->set_param(inst, k1, v1); if (k2) api->set_param(inst, k2, v2);
    return run(chord(2.0));
}

int main(int argc, char **argv) {
    api = move_audio_fx_init_v2(NULL);
    const char *voices[6] = {"Clean", "Vintage", "SVT", "SansAmp", "Glass", "Sub"};
    auto base = [&](const char *voice) { fresh(); api->set_param(inst, "voice", voice); api->set_param(inst, "blend", "0"); api->set_param(inst, "comp", "0"); };

    if (argc > 1 && !strcmp(argv[1], "calibrate")) {
        for (int v = 0; v < 6; v++) { base(voices[v]); auto y = run(chord(2.0));
            base(voices[v]); api->set_param(inst, "blend", "100"); auto d = run(chord(2.0));
            printf("%-9s first 0.5 s %6.1f dBFS RMS  peak %6.1f dBFS  trim now %+.1f  lows %.1f vs DI %.1f  match now %+.1f\n", voices[v], body_db(y), peak_db(y), kVoiceTrimDb[v],
                   band_db(y, 35, 120), band_db(d, 35, 120), kDiMatchDb[v]); }
        return 0;
    }
    printf("-- Plank AMP --\n");
    fresh(); { std::vector<int16_t> z(2 * 44100, 0); auto y = run(z); bool zero = true; for (int16_t v : y) if (v) zero = false;
      check(zero, "silence in, silence out (exactly)"); }

    double lv[6], pk[6];
    for (int v = 0; v < 6; v++) { base(voices[v]); auto y = run(chord(2.0)); lv[v] = body_db(y); pk[v] = peak_db(y); }
    double lo = 1e9, hi = -1e9; for (int v = 0; v < 6; v++) { lo = fmin(lo, lv[v]); hi = fmax(hi, lv[v]); }
    printf("      (voices at Gain 50, Blend 0, Comp 0: %.1f %.1f %.1f %.1f %.1f %.1f dBFS RMS)\n", lv[0], lv[1], lv[2], lv[3], lv[4], lv[5]);
    check(hi - lo < 3.0, "switching voice at the same Gain keeps the loudness within 3 dB");
    check(fabs(lv[0] + 18.0) < 3.0, "Plank's line comes out around -18 dBFS RMS");
    { double dl[6]; for (int v = 0; v < 6; v++) { fresh(); api->set_param(inst, "voice", voices[v]); auto y = run(chord(2.0)); dl[v] = body_db(y); if (peak_db(y) > -0.5) pk[v] = 0; }
      double l2 = 1e9, h2 = -1e9; for (int v = 0; v < 6; v++) { l2 = fmin(l2, dl[v]); h2 = fmax(h2, dl[v]); }
      printf("      (at the defaults, Blend 50 Comp 30: %.1f %.1f %.1f %.1f %.1f %.1f)\n", dl[0], dl[1], dl[2], dl[3], dl[4], dl[5]);
      check(h2 - l2 < 4.0, "... and at the defaults (Blend, Comp in) within 4 dB"); }
    bool headroom = true; for (int v = 0; v < 6; v++) if (pk[v] > -0.5) headroom = false;
    check(headroom, "no voice reaches full scale at the defaults");

    /* distortion, on a sine at a bass's A (110 Hz): what is not the fundamental, against it */
    auto thd = [&](const char *voice, const char *gain) {
        base(voice); api->set_param(inst, "gain", gain); api->set_param(inst, "cab", "DI");
        std::vector<int16_t> x(2 * 88200); for (size_t i = 0; i < x.size() / 2; i++) x[2 * i] = x[2 * i + 1] = (int16_t)(0.15 * 32767 * sin(2 * M_PI * 110.0 * i / 44100));
        auto y = run(x); return band_db(y, 180, 8000) - band_db(y, 100, 120); };
    for (int v = 0; v < 6; v++) {
        double lo10 = thd(voices[v], "10"), hi90 = thd(voices[v], "90");
        char what[96]; snprintf(what, sizeof what, "%s: more Gain, more distortion (harmonics %.0f -> %.0f dB)", voices[v], lo10, hi90);
        check(hi90 > lo10 + 3, what);
    }
    /* The tone controls, measured on the amp alone (DI): a cabinet's scoop and
     * cone comb would weigh the bands by where it puts them. */
    for (int v = 0; v < 6; v++) {
        base(voices[v]); api->set_param(inst, "cab", "DI"); api->set_param(inst, "bass", "0"); auto a = run(chord(2.0));
        base(voices[v]); api->set_param(inst, "cab", "DI"); api->set_param(inst, "bass", "100"); auto b = run(chord(2.0));
        char w[80]; snprintf(w, sizeof w, "%s: Bass moves the lows (%.1f dB)", voices[v], band_db(b, 60, 200) - band_db(a, 60, 200));
        check(band_db(b, 60, 200) - band_db(a, 60, 200) > 4, w);
        base(voices[v]); api->set_param(inst, "cab", "DI"); api->set_param(inst, "treble", "0"); a = run(chord(2.0));
        base(voices[v]); api->set_param(inst, "cab", "DI"); api->set_param(inst, "treble", "100"); b = run(chord(2.0));
        snprintf(w, sizeof w, "%s: Treble moves the top (%.1f dB)", voices[v], band_db(b, 1500, 5000) - band_db(a, 1500, 5000));
        check(band_db(b, 1500, 5000) - band_db(a, 1500, 5000) > 3, w);
        base(voices[v]); api->set_param(inst, "cab", "DI"); api->set_param(inst, "mid", "0"); a = run(chord(2.0));
        base(voices[v]); api->set_param(inst, "cab", "DI"); api->set_param(inst, "mid", "100"); b = run(chord(2.0));
        /* SansAmp's Mid knob is the pedal's Presence: a high-mid control */
        double mlo = v == 3 ? 1200 : 300, mhi = v == 3 ? 4000 : 1200;
        snprintf(w, sizeof w, "%s: Mid moves the %s (%.1f dB)", voices[v], v == 3 ? "presence" : "middle", band_db(b, mlo, mhi) - band_db(a, mlo, mhi));
        check(band_db(b, mlo, mhi) - band_db(a, mlo, mhi) > 2, w);
    }
    /* Blend: the amp's lows crossfade to a clean DI's. At 0 the amp is as it
     * was; the top never moves; nothing cancels on the way across; and a
     * cabinet that rolls off the bottom gets it back. */
    for (int v = 0; v < 6; v++) {
        double l[3], t[3]; const char *bl[3] = {"0", "50", "100"};
        for (int k = 0; k < 3; k++) { fresh(); api->set_param(inst, "voice", voices[v]); api->set_param(inst, "blend", bl[k]); auto y = run(chord(2.0)); l[k] = band_db(y, 35, 120); t[k] = band_db(y, 1500, 5000); }
        char w[128]; snprintf(w, sizeof w, "%s: Blend crossfades the lows (%.1f / %.1f / %.1f dB), never a hole, top steady", voices[v], l[0], l[1], l[2]);
        check(l[1] > fmin(l[0], l[2]) - 2.0 && fabs(l[2] - l[0]) < 6.0 && fabs(t[2] - t[0]) < 0.5 && fabs(t[1] - t[0]) < 0.5, w);
    }
    /* The cabinets are bass cabinets: each keeps the bottom octave (a
     * guitar cabinet's IR lost 18-23 dB at 40-60 Hz against 300 Hz; the real
     * sealed 8x10 the 8x10 is fitted to loses ~10), and a 15" gives up the
     * top long before a 10" does. Measured on sines through Clean. */
    {
        auto sine_db = [&](const char *cab, double hz) {
            base("Clean"); api->set_param(inst, "cab", cab); api->set_param(inst, "gain", "20");
            std::vector<int16_t> x(2 * 44100); for (size_t i = 0; i < x.size() / 2; i++) x[2 * i] = x[2 * i + 1] = (int16_t)(0.05 * 32767 * sin(2 * M_PI * hz * i / 44100));
            auto y = run(x); return band_db(y, hz * 0.9, hz * 1.1); };
        const char *cabs[3] = {"8x10", "4x10", "1x15"};
        double top[3];
        for (int c = 0; c < 3; c++) {
            double d50 = sine_db(cabs[c], 50) - sine_db("DI", 50), d300 = sine_db(cabs[c], 300) - sine_db("DI", 300);
            top[c] = sine_db(cabs[c], 4000) - sine_db("DI", 4000);
            char w[128]; snprintf(w, sizeof w, "%s keeps the bottom octave (50 Hz %+.1f dB against 300 Hz %+.1f dB)", cabs[c], d50, d300);
            check(d50 > d300 - 13.0, w);
        }
        char w[128]; snprintf(w, sizeof w, "a 15\" gives up the top long before a 10\" (4 kHz: 1x15 %.1f, 4x10 %.1f, 8x10 %.1f dB)", top[2], top[1], top[0]);
        check(top[2] < top[1] - 10 && top[2] < top[0] - 6, w);
    }
    {   /* on a driven voice, Blend 100 makes the lows clean: a low sine's harmonics
         * below the crossover drop */
        auto lowthd = [&](const char *blend) {
            fresh(); api->set_param(inst, "voice", "Glass"); api->set_param(inst, "gain", "80"); api->set_param(inst, "blend", blend); api->set_param(inst, "cab", "DI"); api->set_param(inst, "comp", "0");
            std::vector<int16_t> x(2 * 88200); for (size_t i = 0; i < x.size() / 2; i++) x[2 * i] = x[2 * i + 1] = (int16_t)(0.15 * 32767 * sin(2 * M_PI * 41.2 * i / 44100));
            auto y = run(x); return band_db(y, 38, 45) - band_db(y, 75, 130); };
        double d0 = lowthd("0"), d100 = lowthd("100");
        char w[96]; snprintf(w, sizeof w, "Glass: Blend 100 puts a clean fundamental under it (fund/harm %.1f -> %.1f dB)", d0, d100);
        check(d100 > d0 + 6, w); }
    /* Comp: loud and soft playing come out closer together */
    {
        auto x = chord(4.0);
        for (size_t i = 0; i < x.size() / 2; i++) if ((i / 22050) & 1) { x[2 * i] /= 6; x[2 * i + 1] /= 6; }   /* half-second phrases, loud then 16 dB down */
        auto spread = [&](const char *comp) {
            base("Clean"); api->set_param(inst, "comp", comp); api->set_param(inst, "cab", "DI");
            auto y = run(x); double l = 0, s = 0;
            for (int ph = 1; ph < 8; ph++) { std::vector<int16_t> seg(y.begin() + 2 * (ph * 22050 + 4410), y.begin() + 2 * (ph + 1) * 22050);
                if (ph & 1) s += rms_db(seg); else l += rms_db(seg); }
            return (l / 3) - (s / 4); };
        double d0 = spread("0"), d100 = spread("100"), d50 = spread("50");
        char w[96]; snprintf(w, sizeof w, "Comp evens the playing out (loud-soft %.1f dB -> %.1f at 50 -> %.1f at 100)", d0, d50, d100);
        check(d100 < d0 - 5 && d50 < d0 - 2, w);
    }
    { fresh(); api->set_param(inst, "cab", "DI"); auto none = run(chord(2.0));
      fresh(); api->set_param(inst, "cab", "8x10"); auto c4 = run(chord(2.0));
      fresh(); api->set_param(inst, "cab", "1x15"); auto c15 = run(chord(2.0));
      check(band_db(none, 7500, 15000) - band_db(c4, 7500, 15000) > 6, "a cabinet rolls off the fizz the DI keeps");
      check(fabs(band_db(c15, 2000, 6000) - band_db(c4, 2000, 6000)) > 1, "the cabinets differ"); }
    { fresh(); auto a = run(chord(2.0)); fresh(); api->set_param(inst, "level", "-12"); auto b = run(chord(2.0));
      check(fabs((rms_db(a) - rms_db(b)) - 12.0) < 0.5, "Level -12 dB is 12 dB down"); }
    { fresh(); auto y = run(chord(1.0)); bool same = true; for (size_t i = 0; i < y.size(); i += 2) if (y[i] != y[i + 1]) same = false;
      check(same, "Width 0, Room 0: mono out, both channels identical"); }
    /* Width: stereo above 250 Hz, the low end in the middle */
    { fresh(); api->set_param(inst, "width", "50"); auto y = run(chord(2.0));
      double side = 0, mid = 0; for (size_t i = 0; i < y.size(); i += 2) { double l = y[i], r = y[i + 1]; side += (l - r) * (l - r); mid += (l + r) * (l + r); }
      check(side > mid * 0.01, "Width 50: the two channels differ");
      std::vector<int16_t> S(y.size()); for (size_t i = 0; i < y.size(); i += 2) S[i] = S[i + 1] = (int16_t)((y[i] - y[i + 1]) / 2);
      printf("      (Width 50, side under the left ear: 40-120 Hz %.1f dB, 1-4 kHz %.1f dB)\n", band_db(y, 40, 120) - band_db(S, 40, 120), band_db(y, 1000, 4000) - band_db(S, 1000, 4000));
      check(band_db(y, 40, 120) - band_db(S, 40, 120) > 20, "Width: the low end stays in the middle"); }
    /* Room: a tail after the note, stereo, the lows left dry, nothing at 0 */
    { auto chord_then_rest = [&]() { auto x = chord(1.0); x.resize(x.size() + 2 * 44100, 0); return x; };
      fresh(); auto d = run(chord_then_rest());
      fresh(); api->set_param(inst, "room", "60"); auto r = run(chord_then_rest());
      auto tail_db = [&](const std::vector<int16_t> &y) { double e = 0; size_t a0 = 2 * (size_t)(1.08 * 44100), a1 = 2 * (size_t)(1.3 * 44100); for (size_t i = a0; i < a1; i++) e += (double)y[i] * y[i]; return 10 * log10(e / (a1 - a0) + 1e-9); };
      printf("      (Room 60: the 80-300 ms after the note %.1f dB vs dry %.1f dB; body %+.1f dB)\n", tail_db(r), tail_db(d), rms_db(r) - rms_db(d));
      check(tail_db(r) > tail_db(d) + 10, "Room: a tail after the note");
      bool differ = false; for (size_t i = 0; i < r.size(); i += 2) if (r[i] != r[i + 1]) { differ = true; break; }
      check(differ, "Room: stereo");
      check(fabs(band_db(r, 40, 100) - band_db(d, 40, 100)) < 0.5, "Room: the lows stay dry");
      check(rms_db(r) - rms_db(d) < 2.0, "Room 60 adds space, not much level");
      fresh(); api->set_param(inst, "room", "60"); run(chord(1.0)); api->set_param(inst, "room", "0");
      std::vector<int16_t> z(2 * 44100, 0); auto y = run(z); bool zero = true; for (size_t i = 2 * 4410; i < y.size(); i++) if (y[i]) zero = false;
      check(zero, "Room 0: out of the circuit"); }

    fresh(); api->set_param(inst, "voice", "SansAmp"); api->set_param(inst, "treble", "77"); api->set_param(inst, "blend", "30");
    char st[1024]; api->get_param(inst, "state", st, sizeof st);
    fresh(); api->set_param(inst, "state", st); char b[64];
    api->get_param(inst, "voice", b, sizeof b); bool v_ok = !strcmp(b, "SansAmp");
    api->get_param(inst, "treble", b, sizeof b); bool t_ok = atoi(b) == 77;
    api->get_param(inst, "blend", b, sizeof b);
    check(v_ok && t_ok && atoi(b) == 30, "state: voice, an EQ setting and Blend come back");
    api->set_param(inst, "cab", "3"); api->get_param(inst, "cab", b, sizeof b); check(!strcmp(b, "1x15"), "an enum is accepted by index and read back by name");
    check(api->get_param(inst, "nope", b, sizeof b) < 0, "an unknown key reads back negative");
    { char big[8192]; int n = api->get_param(inst, "chain_params", big, sizeof big); check(n > 0 && big[n - 1] == ']', "chain_params is complete"); }
    { fresh(); api->set_param(inst, "voice", "Glass"); api->set_param(inst, "gain", "100"); api->set_param(inst, "bass", "100");
      api->set_param(inst, "treble", "100"); api->set_param(inst, "blend", "100"); api->set_param(inst, "comp", "100"); api->set_param(inst, "level", "12");
      auto y = run(chord(2.0, 0.0)); bool finite = true; for (int16_t v : y) if (v == -32768) finite = false;
      check(finite, "everything at maximum: clipped at full scale, never wrapped"); }

    /* MIDI: Plank PLAYER's presets set the amp */
    { fresh(); char b3[64];
      uint8_t m[][3] = {{0xB0, 85, 5}, {0xB0, 86, 76}, {0xB0, 12, 64}, {0xB0, 9, 127}, {0xB0, 15, 0}, {0xB0, 14, 3}, {0x90, 60, 100}};
      for (auto &q : m) move_audio_fx_on_midi(inst, q, 3, 0);
      api->get_param(inst, "voice", b3, sizeof b3); bool v_ok = !strcmp(b3, "Sub");
      api->get_param(inst, "gain", b3, sizeof b3); bool g_ok = atoi(b3) == 60;
      api->get_param(inst, "blend", b3, sizeof b3); bool bl_ok = atoi(b3) == 100;
      api->get_param(inst, "comp", b3, sizeof b3); bool c_ok = atoi(b3) == 0;
      api->get_param(inst, "cab", b3, sizeof b3); bool cab_ok = !strcmp(b3, "1x15");
      api->get_param(inst, "level", b3, sizeof b3);
      check(v_ok && g_ok && bl_ok && c_ok && cab_ok && atoi(b3) == -6, "CCs set Voice, Gain, Blend, Comp, Cab and Level; a note changes nothing"); }

    /* cost: the dearest voice with everything in */
    fresh(); api->set_param(inst, "voice", "Glass"); api->set_param(inst, "cab", "4x10");
    auto x = chord(20.0); clock_t t0 = clock(); run(x); double cpu = (double)(clock() - t0) / CLOCKS_PER_SEC;
    printf("amp: %.0fx realtime on this machine (%.0f us per 128-frame block)\n", 20.0 / cpu, cpu / (20.0 * 44100 / 128) * 1e6);

    printf(fails ? "\n%d FAILED\n" : "\nall passed\n", fails);
    return fails ? 1 : 0;
}
