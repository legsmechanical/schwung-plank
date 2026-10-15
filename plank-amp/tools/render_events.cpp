/* Puts a mono int16 render (CHONK's, from its tests/render_events) through
 * CHONK AMP, applying the CCs in the event file at their frames — CHONK
 * PLAYER's presets set the amp that way — and writes a 16-bit stereo WAV.
 *   render_events events.txt in.raw out.wav [key=value ...] */
#include "../src/dsp/amp_plugin.cpp"
#include <vector>
int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: render_events events.txt in.raw out.wav [key=value ...]\n"); return 2; }
    audio_fx_api_v2_t *api = move_audio_fx_init_v2(NULL);
    void *inst = api->create_instance(NULL, NULL);
    for (int i = 4; i < argc; i++) { char k[64]; const char *eq = strchr(argv[i], '='); if (!eq) continue;
        snprintf(k, sizeof k, "%.*s", (int)(eq - argv[i]), argv[i]); api->set_param(inst, k, eq + 1); }
    struct E { long fr; int s, a, b; }; std::vector<E> ev; E e;
    FILE *f = fopen(argv[1], "r"); while (fscanf(f, "%ld %d %d %d", &e.fr, &e.s, &e.a, &e.b) == 4) ev.push_back(e); fclose(f);
    std::vector<int16_t> x; f = fopen(argv[2], "rb"); int16_t v; while (fread(&v, 2, 1, f) == 1) x.push_back(v); fclose(f);
    std::vector<int16_t> st(2 * x.size()); for (size_t i = 0; i < x.size(); i++) st[2 * i] = st[2 * i + 1] = x[i];
    size_t k = 0;
    for (size_t i = 0; i < x.size(); i += 128) {
        while (k < ev.size() && ev[k].fr <= (long)i) { uint8_t m[3] = {(uint8_t)ev[k].s, (uint8_t)ev[k].a, (uint8_t)ev[k].b}; move_audio_fx_on_midi(inst, m, 3, 0); k++; }
        int n = (int)(x.size() - i < 128 ? x.size() - i : 128);
        api->process_block(inst, &st[2 * i], n);
    }
    FILE *o = fopen(argv[3], "wb");
    uint32_t data = (uint32_t)(st.size() * 2), riff = 36 + data, sr = 44100, br = 44100 * 4, sixteen = 16;
    uint16_t pcm = 1, ch = 2, ba = 4, bits = 16;
    fwrite("RIFF", 1, 4, o); fwrite(&riff, 4, 1, o); fwrite("WAVEfmt ", 1, 8, o); fwrite(&sixteen, 4, 1, o);
    fwrite(&pcm, 2, 1, o); fwrite(&ch, 2, 1, o); fwrite(&sr, 4, 1, o); fwrite(&br, 4, 1, o); fwrite(&ba, 2, 1, o); fwrite(&bits, 2, 1, o);
    fwrite("data", 1, 4, o); fwrite(&data, 4, 1, o); fwrite(st.data(), 2, st.size(), o); fclose(o);
    return 0;
}
