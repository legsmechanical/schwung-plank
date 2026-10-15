/* For preset tuning: each voice's distortion against Gain (a 110 Hz sine at a
 * bass's level, harmonics 180 Hz-8 kHz against the fundamental, DI cab), and
 * how far each tone knob moves its band at Gain 50 on the fixture line. */
#include "../src/dsp/amp_plugin.cpp"
#include <vector>
static audio_fx_api_v2_t *api;
static std::vector<int16_t> run(void *in, std::vector<int16_t> x) {
    for (size_t i = 0; i < x.size(); i += 256) api->process_block(in, &x[i], (int)((x.size() - i) / 2 < 128 ? (x.size() - i) / 2 : 128));
    return x;
}
static double band(const std::vector<int16_t> &x, double lo, double hi) {
    const size_t N = 4096; double s = 0; int fr = 0;
    for (size_t off = 0; 2 * (off + N) <= x.size(); off += N / 2, fr++) {
        for (size_t k = (size_t)(lo * N / 44100); k <= (size_t)(hi * N / 44100); k++) {
            double re = 0, im = 0;
            for (size_t i = 0; i < N; i += 1) { double w = (0.5 - 0.5 * cos(2 * M_PI * i / (N - 1))) * x[2 * (off + i)] / 32768.0; re += w * cos(2 * M_PI * k * i / N); im -= w * sin(2 * M_PI * k * i / N); }
            s += re * re + im * im;
        }
        if (fr > 2) { fr++; break; }
    }
    return 10 * log10(s / fr + 1e-30);
}
int level_main();
int thd_main() {
    api = move_audio_fx_init_v2(NULL);
    const char *v[6] = {"Clean", "Vintage", "SVT", "SansAmp", "Glass", "Sub"};
    printf("THD (dB) vs Gain:      0    20    40    60    80   100\n");
    for (int k = 0; k < 6; k++) {
        printf("%-8s           ", v[k]);
        for (int g = 0; g <= 100; g += 20) {
            void *in = api->create_instance(NULL, NULL);
            char b[8]; snprintf(b, 8, "%d", g);
            api->set_param(in, "voice", v[k]); api->set_param(in, "gain", b); api->set_param(in, "cab", "DI");
            api->set_param(in, "blend", "0"); api->set_param(in, "comp", "0");
            std::vector<int16_t> x(2 * 44100 / 2); for (size_t i = 0; i < x.size() / 2; i++) x[2 * i] = x[2 * i + 1] = (int16_t)(0.15 * 32767 * sin(2 * M_PI * 110.0 * i / 44100));
            auto y = run(in, x); y.erase(y.begin(), y.begin() + 2 * 8192);
            printf(" %5.0f", band(y, 180, 4000) - band(y, 100, 120));
            api->destroy_instance(in);
        }
        printf("\n");
    }
}
/* level vs Gain on the fixture */
static std::vector<int16_t> fixture() {
    std::vector<int16_t> fx; FILE *f = fopen("tests/fixtures/plank_line.wav", "rb"); fseek(f, 44, SEEK_SET);
    int16_t v; while (fread(&v, 2, 1, f) == 1) fx.push_back(v); fclose(f);
    std::vector<int16_t> s(2 * fx.size()); for (size_t i = 0; i < fx.size(); i++) s[2 * i] = s[2 * i + 1] = fx[i];
    return s;
}
int level_main() {
    api = move_audio_fx_init_v2(NULL);
    const char *v[6] = {"Clean", "Vintage", "SVT", "SansAmp", "Glass", "Sub"};
    auto x = fixture();
    printf("RMS (dBFS) vs Gain:    0    20    40    60    80   100\n");
    for (int k = 0; k < 6; k++) {
        printf("%-8s           ", v[k]);
        for (int g = 0; g <= 100; g += 20) {
            void *in = api->create_instance(NULL, NULL); char b[8]; snprintf(b, 8, "%d", g);
            api->set_param(in, "voice", v[k]); api->set_param(in, "gain", b); api->set_param(in, "blend", "0"); api->set_param(in, "comp", "0");
            auto y = run(in, x); double s = 0; for (size_t i = 0; i < y.size(); i += 2) s += (double)y[i] * y[i];
            printf(" %5.1f", 10 * log10(s / (y.size() / 2) / (32768.0 * 32768.0)));
            api->destroy_instance(in);
        }
        printf("\n");
    }
    return 0;
}
int main(int argc, char **argv) { if (argc > 1) return level_main(); return thd_main(); }
