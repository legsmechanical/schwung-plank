/* Native tests for Plank PLAYER: drive it with a mock transport and check the
 * MIDI it sends — when, what, and in what order. */
#include "../src/dsp/player.cpp"
#include <vector>
#include <string>

static int g_info_ok = 0; static int g_info_root = -1; static char g_info_scale[24] = "";
extern "C" int schwung_move_info(move_info_t *out, size_t cap) {
    if (!g_info_ok) return 0;
    memset(out, 0, cap); out->size = sizeof(move_info_t); out->version = 1; out->valid = 1;
    out->root_note = (int8_t)g_info_root; strncpy(out->scale, g_info_scale, sizeof out->scale - 1);
    return 1;
}

struct Ev { double beat; uint8_t s, a, b; };
static midi_fx_api_v1_t *api; static void *inst; static int fails = 0, checks = 0;
static double g_beat = -1.0; static double g_bpm = 120.0; static double g_clock = 0.0;
static std::vector<Ev> evs;
static host_api_v1_t host;

static void check(bool ok, const char *what) { checks++; printf("%s  %s\n", ok ? "ok  " : "FAIL", what); if (!ok) fails++; }
static void fresh(bool transport = true) {
    if (inst) api->destroy_instance(inst);
    inst = api->create_instance(NULL, NULL); evs.clear();
    g_beat = transport ? 0.0 : -1.0; g_clock = 0.0;
}
static void send(uint8_t s, uint8_t a, uint8_t b) {
    uint8_t in[3] = {s, a, b}, out[16][3]; int lens[16];
    int n = api->process_midi(inst, in, 3, out, lens, 16);
    for (int i = 0; i < n; i++) evs.push_back({g_beat < 0 ? g_clock : g_beat, out[i][0], out[i][1], out[i][2]});
}
static void run(double beats) {
    double per_block = 128.0 / 44100.0 * g_bpm / 60.0;
    for (double b = 0; b < beats; b += per_block) {
        uint8_t out[16][3]; int lens[16];
        int n = api->tick(inst, 128, 44100, out, lens, 16);
        if (n > 16) { printf("FAIL  more than 16 messages in one block\n"); fails++; }
        for (int i = 0; i < n; i++) evs.push_back({g_beat < 0 ? g_clock : g_beat, out[i][0], out[i][1], out[i][2]});
        if (g_beat >= 0) g_beat += per_block;
        g_clock += per_block;
    }
}
static std::vector<Ev> ons() { std::vector<Ev> v; for (auto &e : evs) if ((e.s & 0xF0) == 0x90 && e.b > 0) v.push_back(e); return v; }
static int count(uint8_t st, int a = -1, int b = -1) {
    int n = 0; for (auto &e : evs) if ((e.s & 0xF0) == st && (a < 0 || e.a == a) && (b < 0 || e.b == b)) n++; return n;
}
static int last_cc(int num) { int v = -1; for (auto &e : evs) if ((e.s & 0xF0) == 0xB0 && e.a == num) v = e.b; return v; }
static void chord_on(std::vector<int> c, int vel = 100) { for (int n : c) send(0x90, (uint8_t)n, (uint8_t)vel); }
static void chord_off(std::vector<int> c) { for (int n : c) send(0x80, (uint8_t)n, 0); }
static bool balanced() {
    int on[128] = {0};
    for (auto &e : evs) { if ((e.s & 0xF0) == 0x90 && e.b > 0) on[e.a]++; if ((e.s & 0xF0) == 0x80) on[e.a] = 0; }
    for (int i = 0; i < 128; i++) if (on[i]) return false;
    return true;
}
/* The most notes ever sounding at once (a bass: 1, or 2 for a beat of legato). */
static int max_poly() {
    int on[128] = {0}, cur = 0, mx = 0;
    for (auto &e : evs) {
        if ((e.s & 0xF0) == 0x90 && e.b > 0) { if (!on[e.a]) cur++; on[e.a] = 1; }
        if ((e.s & 0xF0) == 0x80 && on[e.a]) { on[e.a] = 0; cur--; }
        if (cur > mx) mx = cur;
    }
    return mx;
}
static std::string gp(const char *k) { char b[65536]; int n = api->get_param(inst, k, b, sizeof b); return n < 0 ? "<err>" : std::string(b); }

int main() {
    memset(&host, 0, sizeof host); host.sample_rate = 44100;
    host.get_beat_position = []() -> double { return g_beat; };
    api = move_midi_fx_init(&host);
    const std::vector<int> E = {52, 56, 59}, C = {48, 52, 55}, Cm = {48, 51, 55};

    /* ---- Root Rock 1A: root 8ths on the transport, placed low ---- */
    fresh(); api->set_param(inst, "pattern", "Root Rock: 1A Root 8ths"); api->set_param(inst, "intensity", "100");
    chord_on(E); run(2.0);
    auto o = ons();
    bool eighths = o.size() >= 4; for (size_t i = 1; i < o.size(); i++) if (fabs(o[i].beat - o[i - 1].beat - 0.5) > 0.03) eighths = false;
    check(eighths, "Root Rock 1A: a note every eighth, on the transport");
    bool roots = !o.empty(); for (auto &e : o) if (e.a != 52) roots = false;
    check(roots, "... every one the root, E on the bottom string (52)");
    check(max_poly() == 1, "... one note at a time");
    check(last_cc(CC_TECH) == TECH_PICK, "... and Plank is told the style's technique (a pick)");
    chord_off(E); run(0.5);
    size_t after = evs.size(); run(1.0);
    check(balanced() && evs.size() == after, "letting go stops it, and every note is released");

    /* ---- Register: C held anywhere plays C on the bottom string's reach ---- */
    fresh(); api->set_param(inst, "pattern", "Root Rock: 1A Root 8ths"); chord_on({72, 76, 79}); run(1.0);
    check(!ons().empty() && ons()[0].a == 60, "Register Low: a C chord high up is played from C (60)");
    fresh(); api->set_param(inst, "pattern", "Root Rock: 1A Root 8ths"); api->set_param(inst, "register", "As Played"); chord_on({72, 76, 79}); run(1.0);
    check(!ons().empty() && ons()[0].a == 72, "Register As Played: the lowest held note itself");
    fresh(); api->set_param(inst, "pattern", "Root Rock: 1A Root 8ths"); chord_on({55, 60, 64}); run(1.0);
    check(!ons().empty() && ons()[0].a == 55, "a slash chord (G under C) is played from its bass note");

    /* ---- Punk: every stroke down; Intensity 0 thins the weak notes ---- */
    fresh(); api->set_param(inst, "pattern", "Punk: 1A Downpicked 8ths"); api->set_param(inst, "intensity", "100"); chord_on(E); run(4.0);
    check(count(0xB0, CC_STROKE, 127) == 0 && count(0xB0, CC_STROKE, 1) >= 4, "Punk: every note a downstroke");
    size_t all = ons().size();
    fresh(); api->set_param(inst, "pattern", "Punk: 1A Downpicked 8ths"); api->set_param(inst, "intensity", "0"); chord_on(E); run(4.0);
    check(ons().size() < all && ons().size() >= 2, "Intensity 0 drops the weak notes, keeps the accents");
    fresh(); api->set_param(inst, "pattern", "Root Rock: 1A Root 8ths"); chord_on(E); run(2.0);
    check(count(0xB0, CC_STROKE, 127) >= 1 && count(0xB0, CC_STROKE, 1) >= 1, "Alternate picking: down and up strokes");
    fresh(); api->set_param(inst, "pattern", "Funk: 1A On the One"); chord_on(E); run(2.0);
    check(count(0xB0, CC_STROKE) == 0, "fingers send no strokes");

    /* ---- Chord degrees: what is held, else the key, else a default ---- */
    fresh(); api->set_param(inst, "pattern", "Walking: 1A Walking"); chord_on(Cm); run(2.0);
    o = ons();
    check(o.size() >= 2 && o[0].a == 60 && o[1].a == 63, "Walking over C minor: root then its MINOR third (held)");
    fresh(); api->set_param(inst, "pattern", "Walking: 1A Walking"); api->set_param(inst, "key", "Off"); chord_on({48}); run(2.0);
    o = ons();
    check(o.size() >= 2 && o[1].a == 64, "... over a lone C with no key: a major third");
    fresh(); api->set_param(inst, "pattern", "Walking: 1A Walking"); api->set_param(inst, "key", "C"); api->set_param(inst, "scale", "Minor");
    chord_on({48}); run(2.0);
    o = ons();
    check(o.size() >= 2 && o[1].a == 63, "... in C minor: the key's third");
    fresh(); api->set_param(inst, "pattern", "Walking: 1A Walking"); chord_on(C); run(4.5);
    o = ons();
    /* R 3 5 a | 8 ...: the approach on beat 4 is a half step under the octave */
    check(o.size() >= 5 && o[3].a == 71 && o[4].a == 72, "a chromatic approach leads into the next note (B into C)");
    check(fabs(o[1].beat - o[0].beat - 1.0) < 0.03, "Walking: quarter notes");

    /* ---- Funk: dead notes, short notes, a hammer-on ---- */
    fresh(); api->set_param(inst, "pattern", "Funk: 1A On the One"); api->set_param(inst, "intensity", "100"); chord_on(E); run(4.0);
    check(count(0xB0, CC_GHOST, 127) >= 2, "Funk: dead notes are sent as ghosts");
    check(last_cc(CC_TECH) == TECH_FINGER, "Funk: fingers");
    {   /* Note Length 55: the root on the one stops before the next note */
        double on1 = -1, off1 = -1, next = -1;
        for (auto &e : evs) {
            if ((e.s & 0xF0) == 0x90 && e.b > 0) { if (on1 < 0) on1 = e.beat; else if (next < 0) next = e.beat; }
            if ((e.s & 0xF0) == 0x80 && on1 >= 0 && off1 < 0) off1 = e.beat;
        }
        check(off1 > on1 && off1 < next - 0.05, "Funk: Note Length lets go before the next note");
    }
    fresh(); api->set_param(inst, "pattern", "Funk: 3B Syncopated Ghosts"); api->set_param(inst, "intensity", "100"); chord_on(E); run(4.0);
    {
        bool order = false;
        for (size_t i = 0; i + 2 < evs.size(); i++)
            if ((evs[i].s & 0xF0) == 0xB0 && evs[i].a == CC_LEGATO_NEXT && evs[i].b == 1) {
                size_t j = i + 1; while (j < evs.size() && (evs[j].s & 0xF0) == 0xB0) j++;
                if (j + 1 < evs.size() && (evs[j].s & 0xF0) == 0x90 && (evs[j + 1].s & 0xF0) == 0x80) order = true;
            }
        check(order, "a hammer-on: CC 28, the new note, THEN the old one let go");
    }
    check(max_poly() <= 2, "... never more than the two notes of a hammer");

    /* ---- Slap: technique, pops ---- */
    fresh(); api->set_param(inst, "pattern", "Slap: 1A Thumb-Pop Octaves"); chord_on(E); run(2.0);
    check(last_cc(CC_TECH) == TECH_SLAP, "Slap: Plank is told to slap");
    bool pops = false; for (auto &e : ons()) if (e.a == 64 && e.b == 127) pops = true;
    check(pops, "... the octave is popped (as hard as the hand goes)");

    /* ---- Slides and fall-offs ---- */
    fresh(); api->set_param(inst, "pattern", "Hip-Hop: 3A Slide Sub"); chord_on(E); run(4.0);
    check(count(0xB0, CC_LEGATO_NEXT, 64) >= 1, "Hip-Hop 3A: a slide up to the octave");
    fresh(); api->set_param(inst, "pattern", "Hip-Hop: 3A Slide Sub"); api->set_param(inst, "slides", "Off"); chord_on(E); run(4.0);
    check(count(0xB0, CC_LEGATO_NEXT, 64) == 0, "... Slides Off plays it without");
    fresh(); api->set_param(inst, "pattern", "Funk: 4A Slinky"); chord_on(E); run(4.0);
    check(count(0xB0, CC_FALL, 127) >= 1, "Funk 4A: a fall-off");

    /* ---- Style and Pattern: codes, groove names, bar quantize ---- */
    fresh(); api->set_param(inst, "style", "Disco");
    check(gp("pattern") == "1A" && gp("groove") == "1A Octaves", "Style brings its first pattern (code + Groove)");
    /* Pattern: the fixed sixteen, kept as set; a code the style lacks is
     * EMPTY -- it rests and reads "---", never a neighbour in disguise. */
    api->set_param(inst, "pattern", "4D");
    check(gp("pattern") == "4D" && gp("groove") == "---", "a code the style lacks is kept, and reads ---");
    api->set_param(inst, "pattern", "1D");
    check(gp("pattern") == "1D" && gp("groove") == "1D Octaves", "a code the style has plays as is");
    api->set_param(inst, "pattern", "7");
    check(gp("pattern") == "2D" && gp("groove") == "---", "a bare number is one of the sixteen (dAVEBOx automation): 7 = 2D, empty in Disco");
    api->set_param(inst, "pattern", "12");
    check(gp("pattern") == "4A" && gp("groove") == "---", "12 = 4A: Disco has none");
    {
        std::string st = gp("state");
        check(st.find("\"pat\":\"4A\"") != std::string::npos, "an empty code saves as its code");
        fresh(); api->set_param(inst, "state", st.c_str());
        check(gp("pattern") == "4A" && gp("groove") == "---", "... and loads back empty");
        api->set_param(inst, "style", "Disco");
    }
    api->set_param(inst, "style", "Root Rock"); api->set_param(inst, "pattern", "12");
    check(gp("groove").substr(0, 2) == "4A", "... Root Rock has 4A and plays it");
    api->set_param(inst, "style", "Disco");
    api->set_param(inst, "pattern", "2A");
    check(gp("groove") == "2A Synco Octaves", "Groove reads the pattern's full name");
    api->set_param(inst, "groove", "3B Chic Walk");
    check(gp("pattern") == "3B", "Groove chooses a pattern by its full name");
    api->set_param(inst, "groove", "1");
    check(gp("pattern") == "1B", "... or by its index in the style's list");
    api->set_param(inst, "groove", "8");
    check(gp("pattern") == "3B", "... (Disco 8 = 3B)");
    api->set_param(inst, "groove", "99");
    check(gp("pattern") == "3C", "... past the end, the style's last");
    api->set_param(inst, "groove", "1");
    api->set_param(inst, "groove", "1A Root 8ths");
    check(gp("pattern") == "1B", "... and ignores another style's name");
    api->set_param(inst, "pattern", "2A");
    {
        std::string cp = gp("chain_params"), h = gp("ui_hierarchy");
        size_t at = cp.find("\"key\":\"pattern\""), end = cp.find(']', at);
        std::string opts = cp.substr(at, end - at);
        check(opts.find("\"3D\"") != std::string::npos && opts.find("\"4D\"") != std::string::npos,
              "Pattern lists all sixteen codes in every style (a value means one code)");
        at = cp.find("\"key\":\"groove\""); end = cp.find(']', at);
        std::string g = cp.substr(at, end - at);
        check(g.find("\"3C Chic Walk\"") != std::string::npos && g.find("\"3D") == std::string::npos,
              "Groove lists only the style's own patterns, by full name");
        check(cp.find("custom:plankpattern") != std::string::npos && h.find("custom:plankpattern") != std::string::npos,
              "Pattern and Groove declare the two-cell widget");
        fresh(); run(2.0);
        check(gp("is_loading") == "0", "is_loading is served, and 0 when nothing changed");
        api->set_param(inst, "style", "Funk");
        check(gp("is_loading") == "1", "a Style change raises is_loading (the hosts re-read the Groove list)");
        run(1.0);
        check(gp("is_loading") == "0", "... and drops it");
        cp = gp("chain_params"); at = cp.find("\"key\":\"groove\""); g = cp.substr(at, cp.find(']', at) - at);
        check(g.find("\"4C ") != std::string::npos && g.find("\"4D ") == std::string::npos, "... which is Funk's (to 4C)");
    }
    /* An empty code plays nothing -- and lets go at its bar line. */
    fresh(); api->set_param(inst, "style", "Disco"); api->set_param(inst, "pattern", "4D"); chord_on(E); run(4.0);
    check(ons().empty(), "an empty code plays nothing");
    fresh(); api->set_param(inst, "style", "Disco"); api->set_param(inst, "pattern", "1A"); chord_on(E); run(2.0);
    api->set_param(inst, "pattern", "4D");
    { size_t m0 = evs.size(); run(6.0);
      bool on_after_bar = false, off = false;
      for (size_t i = m0; i < evs.size(); i++) {
          bool on = (evs[i].s & 0xF0) == 0x90 && evs[i].b > 0;
          if (on && evs[i].beat >= 4.0 - 1e-6) on_after_bar = true;
          if (!on && ((evs[i].s & 0xF0) == 0x80 || (evs[i].s & 0xF0) == 0x90)) off = true;
      }
      check(!on_after_bar && off, "... switching to one rests from the bar line, notes released"); }
    api->set_param(inst, "pattern", "2A"); { size_t m0 = evs.size(); run(4.0);
      bool back = false; for (size_t i = m0; i < evs.size(); i++) if ((evs[i].s & 0xF0) == 0x90 && evs[i].b > 0) back = true;
      check(back, "... and a real code plays again from the next bar"); }
    /* A change that lands just AFTER the bar line (its first 16th: automation
     * written after this block's tick) is this bar's, not the next one's. */
    fresh(); api->set_param(inst, "style", "Disco"); api->set_param(inst, "pattern", "1A"); chord_on(E); run(4.05);
    api->set_param(inst, "pattern", "4D");
    { size_t m0 = evs.size(); run(3.8);
      bool on_in_bar = false; for (size_t i = m0; i < evs.size(); i++) if ((evs[i].s & 0xF0) == 0x90 && evs[i].b > 0) on_in_bar = true;
      check(!on_in_bar, "a Pattern change just after the bar line (its first 16th) plays in THIS bar, not a bar late"); }
    /* Change At, the same choices as dAVEBOx's Launch. 1/4: the next beat. Disco 1A
     * plays, 4D is empty (rests): the switch is when the notes stop. */
    {
        auto last_on = [](size_t from) { double t = -1; for (size_t i = from; i < evs.size(); i++) if ((evs[i].s & 0xF0) == 0x90 && evs[i].b > 0) t = evs[i].beat; return t; };
        fresh(); api->set_param(inst, "change_q", "1/4"); api->set_param(inst, "style", "Disco"); api->set_param(inst, "pattern", "1A"); chord_on(E); run(2.3);
        api->set_param(inst, "pattern", "4D");                  /* mid-beat */
        size_t m0 = evs.size(); run(3.0);
        double t = last_on(m0);
        check(t < 3.0 - 1e-6, "Change At 1/4: a mid-beat change takes effect at the next BEAT (no notes from beat 3), not the next half bar or bar");
        fresh(); api->set_param(inst, "change_q", "1/4"); api->set_param(inst, "style", "Disco"); api->set_param(inst, "pattern", "1A"); chord_on(E); run(2.05);
        api->set_param(inst, "pattern", "4D");                  /* just after the beat-2 line */
        m0 = evs.size(); run(3.0);
        check(last_on(m0) < 0, "... and one just after a beat line takes that beat");
        fresh(); check(gp("change_q") == "1-bar" || atoi(gp("change_q").c_str()) == 5, "Change At defaults to 1-bar (as before)");
        std::string hj = gp("ui_hierarchy");
        size_t song = hj.find("\"song\":"), hands = hj.find("\"hands\":"), sk = hj.find("\"swing_on\",\"change_q\",\"speed\"]", song);
        check(sk != std::string::npos && sk < hands, "Change At and Speed are on the Song page (knobs 6 and 7)");
    }
    /* ---- Speed: the pattern's steps at /4 .. x4 ---- */
    {
        auto onsets = [](size_t from) { std::vector<double> v; for (size_t i = from; i < evs.size(); i++)
            if ((evs[i].s & 0xF0) == 0x90 && evs[i].b > 0 && (v.empty() || evs[i].beat - v.back() > 0.05)) v.push_back(evs[i].beat); return v; };
        auto even = [](const std::vector<double> &v, double gap, int need) {
            if ((int)v.size() < need) return false;
            for (size_t i = 0; i < v.size(); i++) {
                if (fabs(v[i] / gap - floor(v[i] / gap + 0.5)) * gap > 0.02) return false;            /* on its grid */
                if (i && fabs(v[i] - v[i - 1] - gap) > 0.02) return false;                              /* no gaps, no doubles */
            }
            return true; };
        char gv[16];
        fresh(); api->get_param(inst, "speed", gv, sizeof gv);
        check(!strcmp(gv, "x1") || atoi(gv) == 2, "Speed defaults to x1");
        const char *sp[4] = {"/2", "x1", "x2", "x4"}; const double gap[4] = {1.0, 0.5, 0.25, 0.125};
        for (int k = 0; k < 4; k++) {
            fresh(); api->set_param(inst, "speed", sp[k]); api->set_param(inst, "pattern", "Root Rock: 1A Root 8ths"); chord_on(E); run(4.0);
            char what[96]; snprintf(what, sizeof what, "Speed %s: an 8ths pattern hits every %g beat, on the grid", sp[k], gap[k]);
            check(even(onsets(0), gap[k], (int)(3.5 / gap[k])), what);
            chord_off(E); run(0.5);
        }
        fresh(); api->set_param(inst, "speed", "/4"); api->set_param(inst, "pattern", "Root Rock: 1A Root 8ths"); chord_on(E); run(8.0);
        check(even(onsets(0), 2.0, 4), "Speed /4: every half bar");
        fresh(false); api->set_param(inst, "speed", "x2"); api->set_param(inst, "pattern", "Root Rock: 1A Root 8ths"); chord_on(E); run(2.0);
        check(even(onsets(0), 0.25, 7), "Speed x2 with no transport: 16ths on its own clock");
        /* turned while it plays: the next step on the new grid, no burst */
        fresh(); api->set_param(inst, "pattern", "Root Rock: 1A Root 8ths"); chord_on(E); run(2.1);
        api->set_param(inst, "speed", "x2"); size_t m = evs.size(); run(1.9);
        std::vector<double> after = onsets(m);
        check(!after.empty() && after[0] > 2.1 && after[0] < 2.26 && even(after, 0.25, 7), "turning Speed while it plays moves to the new grid at once, with no burst");
        /* Change At stays in the song's bars at any Speed */
        const char *cs[2] = {"x2", "/2"};
        for (int k = 0; k < 2; k++) {
            fresh(); api->set_param(inst, "speed", cs[k]); api->set_param(inst, "style", "Disco"); api->set_param(inst, "pattern", "1A");
            chord_on(E); run(2.3);
            api->set_param(inst, "pattern", "4D");                /* a code the style lacks: rests */
            size_t m2 = evs.size(); run(3.5);
            std::vector<double> v = onsets(m2);
            bool played_on = !v.empty() && v.back() > 2.9, stopped = true;
            for (double b : v) if (b > 4.0 - 1e-6) stopped = false;
            char what[96]; snprintf(what, sizeof what, "Speed %s: a change lands on the bar line (Change At 1-bar), not a bar early or late", cs[k]);
            check(played_on && stopped, what);
        }
        std::string st; { char b[8192]; api->set_param(inst, "speed", "x4"); api->get_param(inst, "state", b, sizeof b); st = b; }
        fresh(); api->set_param(inst, "state", st.c_str()); api->get_param(inst, "speed", gv, sizeof gv);
        check(!strcmp(gv, "x4") || atoi(gv) == 4, "Speed is saved with the set");
        api->set_param(inst, "preset", "0"); api->get_param(inst, "speed", gv, sizeof gv);
        check(!strcmp(gv, "x1") || atoi(gv) == 2, "a preset puts Speed back to x1");
    }

    fresh(); api->set_param(inst, "pattern", "Root Rock: 1A Root 8ths"); chord_on(E); run(1.0);
    api->set_param(inst, "pattern", "Root Rock: 3A Driving Octaves");
    size_t m = evs.size(); run(2.75);
    bool still = true; for (size_t i = m; i < evs.size(); i++) if ((evs[i].s & 0xF0) == 0x90 && evs[i].b > 0 && evs[i].beat < 3.95 && evs[i].a != 52) still = false;
    check(still, "a new pattern waits for the bar line");
    m = evs.size(); run(1.0);
    bool oct = false; for (size_t i = m; i < evs.size(); i++) if ((evs[i].s & 0xF0) == 0x90 && evs[i].a == 64) oct = true;
    check(oct, "... and plays from it");

    /* ---- Every pattern: plays, stays in Plank's range, lets go ---- */
    {
        int bad_range = 0, bad_bal = 0, silent = 0, bad_poly = 0;
        for (int i = 0; i < N_PATTERNS; i++) {
            fresh();
            char full[96]; snprintf(full, sizeof full, "%s: %s", kPatterns[i].style, kPatterns[i].name);
            api->set_param(inst, "pattern", full);
            api->set_param(inst, "intensity", "100");
            chord_on({45, 48, 52, 55});     /* Am7 */
            run(8.0); chord_off({45, 48, 52, 55}); run(1.0);
            if (ons().empty()) { silent++; printf("        silent: %s\n", full); }
            for (auto &e : ons()) if (e.a < PLANK_LO || e.a > PLANK_HI) { bad_range++; printf("        out of range %d: %s\n", e.a, full); break; }
            if (!balanced()) { bad_bal++; printf("        unbalanced: %s\n", full); }
            if (max_poly() > 2) { bad_poly++; printf("        poly %d: %s\n", max_poly(), full); }
        }
        char what[96]; snprintf(what, sizeof what, "all %d patterns play, in range, mono, and let go", N_PATTERNS);
        check(!bad_range && !bad_bal && !silent && !bad_poly, what);
    }

    /* ---- Shape ---- */
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Funk"); run(0.1);
    chord_on(C); run(0.25);
    o = ons();
    check(o.size() == 1 && o[0].a == 48, "Shape: a chord plays its lowest note only");
    chord_off(C); run(0.25); evs.clear();
    send(0x90, 52, 100); run(0.5); send(0x90, 54, 100); run(0.25); send(0x80, 52, 0); run(0.25);
    check(count(0xB0, CC_LEGATO_NEXT, 1) == 1, "Shape: a note played over a held one a step away is hammered");
    send(0x90, 59, 100); run(0.25); send(0x80, 54, 0); run(0.25);
    check(count(0xB0, CC_LEGATO_NEXT, 64) == 1, "... a fifth away, slid");
    send(0x80, 59, 0); run(0.25);
    send(0x90, 52, 30); run(0.25); send(0x80, 52, 0); run(0.25);
    check(count(0xB0, CC_GHOST, 127) == 1, "... a soft note is a dead note (Ghosts)");
    check(balanced(), "... and everything is let go");
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Slap"); run(0.1);
    send(0x90, 72, 90); run(0.25); send(0x80, 72, 0); send(0x90, 52, 90); run(0.25); send(0x80, 52, 0); run(0.1);
    o = ons();
    check(o.size() == 2 && o[0].b == 120 && o[1].b == 90, "Shape Slap: high notes popped, low ones thumbed");
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Funk"); run(0.1);
    send(0x90, 40, 100); run(0.25);
    o = ons();
    check(o.size() == 1 && o[0].a == 52, "Shape: a note below Plank's range is played an octave up");
    send(0x80, 40, 0); run(0.25);
    check(balanced(), "... and let go by the key that played it");
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Motown"); run(0.1);
    send(0x90, 52, 100); run(1.2); send(0x90, 54, 100); run(0.25); send(0x80, 52, 0); send(0x80, 54, 0); run(0.25);
    check(count(0xB0, CC_LEGATO_NEXT) == 0 && ons().size() == 2, "Shape: a hammer-on a beat late on a muted string is picked instead");
    fresh(); api->set_param(inst, "mode", "Shape"); api->set_param(inst, "style", "Slap"); run(0.1);
    send(0x90, 72, 90); run(0.25); send(0x80, 72, 0); run(0.1);
    api->set_param(inst, "mode", "Off"); evs.clear(); run(0.1);
    check(count(0xB0, CC_CLEAR) == 1, "Mode Off hands Plank its own settings back (CC 119)");
    send(0x90, 50, 99);
    check(evs.size() == 2 && evs.back().a == 50 && evs.back().b == 99, "... and passes notes straight through");

    /* ---- Presets ---- */
    fresh();
    check(atoi(gp("preset_count").c_str()) == N_PRESETS && N_PRESETS >= 30, "the built-in presets are served");
    {
        int bad = 0;
        for (int k = 0; k < N_PRESETS; k++) {
            api->set_param(inst, "preset", kPresets[k].name);
            std::string st = gp("state");
            char want[96]; snprintf(want, sizeof want, "\"prs\":\"%s\"", kPresets[k].name);
            if (st.find(want) == std::string::npos || gp("preset_name") != kPresets[k].name) { bad++; printf("        preset did not load: %s\n", kPresets[k].name); }
            const char *q = strstr(kPresets[k].state, "\"pat\":\"");
            std::string pat(q + 7, strchr(q + 7, '"'));
            if (gp("groove") != pat) { bad++; printf("        preset %s plays %s %s\n", kPresets[k].name, gp("pattern").c_str(), gp("groove").c_str()); }
        }
        check(!bad, "every preset loads its style and pattern");
    }
    fresh(); api->set_param(inst, "preset", "Dub Pressure"); run(0.1);
    check(last_cc(105) == (20 * 127 + 50) / 100, "a preset sets the bass (Plank's tone, as an override)");
    evs.clear(); chord_on(E);
    check(count(0xB0, 85, 5) == 1 && count(0xB0, 14, 3) == 1, "... and the amp with the next note (voice Sub, 1x15)");
    evs.clear(); chord_off(E); chord_on(E);
    check(count(0xB0, 85) == 0, "... once");

    /* ---- State ---- */
    fresh(); api->set_param(inst, "style", "Motown"); api->set_param(inst, "pattern", "2A"); api->set_param(inst, "length", "70");
    std::string st = gp("state");
    fresh(); api->set_param(inst, "state", st.c_str());
    check(gp("style") == std::to_string(style_by_name("Motown")) && gp("groove").substr(3) == "Two-Feel" && gp("length") == "70",
          "state round-trips style, pattern and an edit after them");

    /* ---- Free-running, no transport ---- */
    fresh(false); api->set_param(inst, "pattern", "Root Rock: 1A Root 8ths"); chord_on(E); run(2.0);
    check(ons().size() >= 3, "with no transport it runs on its own clock");

    /* ---- The pages ---- */
    std::string h = gp("ui_hierarchy");
    check(h.find("\"root\":{\"label\":\"Plank PLAYER\",\"list_param\":\"preset\",\"count_param\":\"preset_count\",\"name_param\":\"preset_name\"") != std::string::npos
          && h.find("\"presets\"") == std::string::npos && h.find("\"touch\"") != std::string::npos,
          "the presets are on root (the first page); song, hands, touch below it");

    /* ---- Style Sound: a style sends its first preset's bass and amp ---- */
    {
        auto first = [](const char *style) -> const char * {
            char k[48]; snprintf(k, sizeof k, "\"sty\":\"%s\"", style);
            for (int j = 0; j < N_PRESETS; j++) if (strstr(kPresets[j].state, k)) return kPresets[j].state;
            return NULL; };
        auto num = [](const char *st, const char *key) { const char *q = strstr(st, key); return q ? atoi(q + strlen(key)) : -999; };
        player_t *pp;
        fresh(); run(0.05); pp = (player_t *)inst;
        check(last_cc(20) < 0 && !pp->amp_pending, "a NEW PLAYER does not retune the bass or amp it is put in front of");
        const char *rr = first("Root Rock");
        fresh(); api->set_param(inst, "style", "Root Rock"); run(0.05); pp = (player_t *)inst;
        check(rr && last_cc(20) == (num(rr, "\"b_pickup\":") * 127 + 50) / 100, "Style Sound on (default): Root Rock sends its first preset's bass from tick (Pickup)");
        check(pp->amp_pending && pp->amp[1] == num(rr, "\"a_gain\":"), "... and arms its amp for the next note (its Gain)");
        size_t m0 = evs.size(); send(0x90, 40, 100); run(0.02);
        int g86 = -1; for (size_t i = m0; i < evs.size(); i++) if ((evs[i].s & 0xF0) == 0xB0 && evs[i].a == 86) g86 = evs[i].b;
        check(g86 >= 0, "... which the next note carries (CC 86)");
        send(0x80, 40, 0); run(0.05);
        fresh(); api->set_param(inst, "style_snd", "Off"); api->set_param(inst, "style", "Root Rock"); run(0.05); pp = (player_t *)inst;
        check(last_cc(20) < 0 && !pp->amp_pending, "Style Sound Off: a style sends no bass and no amp");
        fresh(); api->set_param(inst, "style", "Literal"); run(0.05); pp = (player_t *)inst;
        check(last_cc(20) < 0 && !pp->amp_pending, "a style with no preset of its own (Literal) sends nothing");
        std::string hj = gp("ui_hierarchy");
        size_t root = hj.find("\"root\":"), hands = hj.find("\"hands\":"), touch = hj.find("\"touch\":");
        size_t rk = hj.find("\"style_snd\",\"latch\"", root), hk = hj.find("\"slides\",\"humanize\"]", hands);
        check(rk != std::string::npos && rk < hands, "Style Sound is on the main page, where Humanize was (knob 7)");
        check(hk != std::string::npos && hk < touch, "Humanize moved to Hands (knob 7)");
    }

    /* ---- Scale has its own Host ---- */
    fresh(); g_info_ok = 1; g_info_root = 4; strcpy(g_info_scale, "Minor"); run(0.2);
    check(gp("key_now") == "E Minor", "Key Host + Scale Host (the defaults): the set's E minor");
    api->set_param(inst, "key", "D"); check(gp("key_now") == "D Minor", "Key D by hand, Scale Host: the set's scale on D");
    api->set_param(inst, "key", "Host"); api->set_param(inst, "scale", "Dorian");
    check(gp("key_now") == "E Dorian", "Key Host, Scale Dorian by hand: the set's root, dorian");
    g_info_ok = 0;
    fresh(); api->set_param(inst, "key", "G"); check(gp("key_now") == "G Major", "Key by hand, Scale Host, no host scale: major (the old default)");
    fresh(); api->set_param(inst, "state", "{\"v\":1,\"sty\":\"Root Rock\",\"pat\":\"1A Root 8ths\",\"key\":0,\"scale\":3}");
    check(val((player_t *)inst, "scale") == 0, "v1, Key Host: Scale Host");
    fresh(); api->set_param(inst, "state", "{\"v\":1,\"sty\":\"Root Rock\",\"pat\":\"1A Root 8ths\",\"key\":9,\"scale\":1}");
    check(gp("key_now") == "G Minor", "v1, Key G + Scale Minor (index 1): still G minor");
    {
        std::string st2 = gp("state");
        check(st2.find("\"v\":2") != std::string::npos && st2.find("\"scale\":2") != std::string::npos, "saved as v2, Minor at its new place (2)");
        fresh(); api->set_param(inst, "state", st2.c_str());
        check(gp("key_now") == "G Minor", "... and a v2 state is not migrated twice");
    }

    printf("\n%d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}
