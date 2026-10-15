/* Prints, per voice and cabinet, the phase of the amp's low band against the
 * DI's (all-passes off), sine by sine: what tools/fit_phase.py fits. */
#include "../src/dsp/amp_plugin.cpp"
#include <vector>
static double phase_at(audio_fx_api_v2_t *api, int v, int c, const char *blend, double hz) {
    void *in = api->create_instance(NULL, NULL);
    char b[8];
    snprintf(b, sizeof b, "%d", v); api->set_param(in, "voice", b);
    snprintf(b, sizeof b, "%d", c); api->set_param(in, "cab", b);
    api->set_param(in, "blend", blend); api->set_param(in, "comp", "0"); api->set_param(in, "_no_ap", "1");
    int N = 44100; std::vector<int16_t> x(2 * N);
    for (int i = 0; i < N; i++) x[2 * i] = x[2 * i + 1] = (int16_t)(0.05 * 32767 * sin(2 * M_PI * hz * i / 44100));
    for (int i = 0; i < N; i += 128) api->process_block(in, &x[2 * i], 128);
    double cs = 0, sn = 0;
    for (int i = N / 2; i < N; i++) { double y = x[2 * i]; cs += y * sin(2 * M_PI * hz * i / 44100); sn += y * cos(2 * M_PI * hz * i / 44100); }
    api->destroy_instance(in);
    return atan2(sn, cs);
}
int main() {
    audio_fx_api_v2_t *api = move_audio_fx_init_v2(NULL);
    for (int v = 0; v < N_VOICES; v++) for (int c = 0; c < N_CABS; c++) {
        printf("%d %d", v, c);
        for (double hz = 30; hz <= 180; hz += 10) printf(" %.0f:%.4f", hz, phase_at(api, v, c, "0", hz) - phase_at(api, v, c, "100", hz));
        printf("\n");
    }
}
