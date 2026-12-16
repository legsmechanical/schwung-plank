/*
 * Plank PLAYER — a bass player for Plank. A Schwung MIDI effect.
 *
 * Plank is the bass and the mechanics of the hands. PLAYER is the bassist: it
 * decides how a player in a genre (its Style) would play what you give it, and
 * tells Plank through notes plus Plank's control protocol (the table at the
 * top of Plank's plank_plugin.cpp). It never makes sound itself.
 *
 *   Shape    you play; PLAYER shapes it. Your notes keep their timing; the
 *            Style decides finger, pick or slap, stroke direction, which notes
 *            are muted, ghosted or popped, and carries hammer-ons and slides
 *            through a line you play legato.
 *   Pattern  hold a chord and PLAYER plays a bass line for it in time: the
 *            root it finds in what you hold, the chord tones around it.
 *   Off      notes pass straight through.
 *
 * The Style also sets the feel Plank plays with (technique, ring, sustain,
 * glide). Those are sent as OVERRIDES: they never change Plank's saved
 * settings, and Mode Off hands them back.
 *
 * Key and tempo come from the host by default and fall back to the manual
 * settings. The key only matters for which third, sixth and seventh a line
 * uses when the chord you hold does not say.
 *
 * Patterns are 16th-note step strings, one or two bars:
 *
 *   R r   the root, accent / weak               1-9   a chord degree: 1 root,
 *   L l   the fifth BELOW the root                      2 ninth, 3 third, 4 fourth,
 *   O o   the octave, accent / weak                     5 fifth, 6 sixth, 7 seventh,
 *   T t   slap: thumb on the root                       8 octave, 9 ninth up
 *   P p   slap: pop the octave                   a A   a chromatic approach to the
 *   x X   a dead note (fretting hand muting it)        next note, from below / above
 *   .     let it ring                            -     stop (a rest)
 *
 * and in front of a step, modifiers that take no time of their own:
 *
 *   ~  hammer on from the note before     ^  slide from the note before
 *   /  slide in from below                \  fall off when it is let go
 *   '  short (a quarter of its length)    >  accent       ?  optional (weak)
 *
 * Lowercase letters and '?' are the WEAK hits that Intensity thins out.
 */
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <new>

#include "move_info.h"

/* ---- host ABI (layout-identical to both hosts' plugin_api_v1.h) ---- */
typedef struct host_api_v1 {
    uint32_t api_version;
    int sample_rate;
    int frames_per_block;
    uint8_t *mapped_memory;
    int audio_out_offset;
    int audio_in_offset;
    void (*log)(const char *msg);
    int (*midi_send_internal)(const uint8_t *msg, int len);
    int (*midi_send_external)(const uint8_t *msg, int len);
    int (*get_clock_status)(void);
    void *mod_emit_value;
    void *mod_clear_source;
    void *mod_host_ctx;
    float (*get_bpm)(void);
    int (*midi_inject_to_move)(const uint8_t *msg, int len);
    int (*slot_recv_channel)(void *instance);
    double (*get_beat_position)(void);   /* +112; < 0 when no transport runs */
    void *reserved[8];                   /* both hosts: never call past here */
} host_api_v1_t;

typedef struct midi_fx_api_v1 {
    uint32_t api_version;
    void *(*create_instance)(const char *module_dir, const char *config_json);
    void (*destroy_instance)(void *instance);
    int (*process_midi)(void *instance, const uint8_t *in_msg, int in_len,
                        uint8_t out_msgs[][3], int out_lens[], int max_out);
    int (*tick)(void *instance, int frames, int sample_rate,
                uint8_t out_msgs[][3], int out_lens[], int max_out);
    void (*set_param)(void *instance, const char *key, const char *val);
    int (*get_param)(void *instance, const char *key, char *buf, int buf_len);
} midi_fx_api_v1_t;

static const host_api_v1_t *g_host = NULL;

/* ---- Plank's control protocol (plank_plugin.cpp) ---- */
enum { CC_STROKE = 21, CC_LEGATO_NEXT = 28, CC_GHOST = 31, CC_STYLE_NEXT = 32, CC_TECH = 33,
       CC_SLIDE_IN = 34, CC_FALL = 35, CC_NOTE_MUTE = 102, CC_SUSTAIN = 106, CC_RING = 107,
       CC_GLIDE_MS = 109, CC_FRETS = 112, CC_PICK_DEPTH = 25, CC_NOISE = 62, CC_SLIDE_MS = 61, CC_CLEAR = 119 };
enum { TECH_FINGER = 1, TECH_PICK = 2, TECH_SLAP = 3 };

#define FRAMES_PER_MS 44.1
#define GROUP_MS      30      /* notes starting this close together are one chord      */
#define SLIDE_MAX     12      /* the longest legato step a hand slides                 */
#define LEGATO_MS     350     /* a hammer-on or slide this soon after the pluck carries ... */
#define LEGATO_OPEN_MS 1000   /* ... and on an unmuted string, this long after it          */
#define ALT_RESET_MS  1000    /* a rest this long puts the pick back on a downstroke   */
#define PLANK_LO      48      /* Plank's playable window (its C1..G4)                  */
#define PLANK_HI      91

/* ======================================================================== *
 *  Styles: named settings of the bassist
 * ======================================================================== */
/* A style WRITES PLAYER's settings, like a preset for the player, so
 * everything it does is visible and editable afterwards. Every style starts
 * from kStyleBase, so switching style resets what the last one set. "Custom"
 * writes nothing. ring/sustain/glide_ms/depth/frets/noise are Plank's (feel):
 * noise is the hands — rough for punk and metal, tidy for disco and dub;
 * slide is Plank's Slide Time, ms per fret: slow drags for doom, dub, hip-hop. */
static const char *kStyleBase =
    "tech=0 stroke=0 register=1 length=90 legato=1 slides=1 mute=0 mute_rule=0 accent=100 "
    "ghost=0 ghost_vel=50 pop_split=64 "
    "ring=0 sustain=100 glide_ms=35 depth=100 frets=1 noise=50 slide=12";
static const struct { const char *name, *set; } kStyles[] = {
    {"Natural",       ""},
    {"Literal",       "register=0 length=100 legato=0 slides=0"},
    /* rock and punk */
    {"Root Rock",     "tech=1 length=85"},
    {"Punk",          "tech=1 stroke=1 length=80 noise=65"},
    {"Hardcore",      "tech=1 stroke=1 length=65 depth=150 noise=70"},
    {"Post-Punk",     "tech=1 register=3 length=95 ring=40"},
    {"Motorik",       "tech=1 length=75 noise=40"},
    {"New Wave",      "tech=1 length=60 mute=35 mute_rule=1 noise=45"},
    {"Goth",          "tech=1 register=3 length=100 ring=50"},
    {"Indie",         "tech=0 length=90 ring=20"},
    {"Garage",        "tech=1 stroke=2 length=85 noise=65"},
    /* metal */
    {"Gallop",        "tech=0 length=70"},
    {"Doom",          "tech=1 register=2 length=100 ring=60 glide_ms=80 noise=60 slide=30"},
    {"Thrash",        "tech=1 stroke=1 length=65 mute=40 mute_rule=2 noise=65"},
    /* soul and funk */
    {"Motown",        "tech=0 length=95 mute=25 mute_rule=1 ghost=1 ghost_vel=55 sustain=60 noise=45"},
    {"Stax",          "tech=0 length=70 mute=15 mute_rule=1 noise=50"},
    {"Funk",          "tech=0 length=55 ghost=1 ghost_vel=60 noise=55"},
    {"Slap",          "tech=2 length=45 ghost=1 ghost_vel=70 noise=60"},
    {"Disco",         "tech=0 length=50 noise=40"},
    {"Afrobeat",      "tech=0 length=60 ghost=1 ghost_vel=55"},
    {"Minneapolis",   "tech=0 length=40 register=3 noise=35"},
    /* reggae */
    {"One Drop",      "tech=0 length=90 ring=20 noise=35"},
    {"Dub",           "tech=0 register=2 length=100 ring=40 glide_ms=60 noise=25 slide=25"},
    {"Ska",           "tech=0 length=60 noise=45"},
    /* roots and jazz */
    {"Blues",         "tech=0 length=85 noise=60"},
    {"Country",       "tech=1 stroke=1 length=55 noise=55"},
    {"Walking",       "tech=0 length=95 mute=10 mute_rule=1 slides=0 noise=60"},
    {"Bossa",         "tech=0 length=80 mute=20 mute_rule=1 noise=40"},
    {"Tumbao",        "tech=0 length=95 noise=50"},
    /* electronic */
    {"House",         "tech=0 length=45 noise=20"},
    {"Hip-Hop",       "tech=0 register=2 length=100 sustain=100 glide_ms=90 noise=25 slide=35"},
    {"Custom",        NULL},
};
#define N_STYLES ((int)(sizeof(kStyles) / sizeof(kStyles[0])))
enum { S_NATURAL = 0, S_LITERAL };
#define S_CUSTOM (N_STYLES - 1)

static int style_by_name(const char *n) {
    for (int i = 0; i < N_STYLES; i++) if (!strcmp(kStyles[i].name, n)) return i;
    return -1;
}

/* ======================================================================== *
 *  Patterns
 * ======================================================================== */
/* The pattern library: src/dsp/patterns.h, generated by tools/patterns.py.
 * Each style has grooves (numbered) and variations of each (lettered: A the
 * main line, B busier, C sparser, D a break). The Pattern knob is the fixed
 * sixteen codes (a code the style lacks is EMPTY and rests, play_g); the
 * knob beside it (key "groove") lists the style's own patterns by name. The
 * hosts read a module's option lists when its editor opens and again on an
 * is_loading 1 -> 0 edge, so a Style change raises one (see set_value). */
typedef struct { const char *name; const char *steps; const char *style; int swing; } pattern_t;
#include "patterns.h"
#define N_PATTERNS ((int)(sizeof(kPatterns) / sizeof(kPatterns[0])))
#define N_CODES 16
static const char *kCodes[N_CODES] = {"1A", "1B", "1C", "1D", "2A", "2B", "2C", "2D",
                                      "3A", "3B", "3C", "3D", "4A", "4B", "4C", "4D"};
/* Built-in presets (tools/gen_presets.py): each a whole rig — style, pattern,
 * bass, amp — served like any module's factory presets on a Presets page. */
#include "presets.h"

/* A pattern parsed: per step, the token and its modifiers. */
#define MAX_STEPS 32
enum { M_HAMMER = 1, M_SLIDE = 2, M_SLIDE_IN = 4, M_FALL = 8, M_SHORT = 16, M_ACCENT = 32, M_OPT = 64 };
typedef struct { char tok[MAX_STEPS]; uint8_t mod[MAX_STEPS]; int len; } parsed_t;
static parsed_t g_parsed[N_PATTERNS];
static int g_pstyle[N_PATTERNS];

static int mod_of(char c) {
    switch (c) {
        case '~': return M_HAMMER;   case '^': return M_SLIDE;   case '/': return M_SLIDE_IN;
        case '\\': return M_FALL;    case '\'': return M_SHORT;  case '>': return M_ACCENT;
        case '?': return M_OPT;
    }
    return 0;
}
static void parse_patterns(void) {
    for (int i = 0; i < N_PATTERNS; i++) {
        parsed_t *pp = &g_parsed[i];
        memset(pp, 0, sizeof *pp);
        int m = 0;
        for (const char *s = kPatterns[i].steps; *s && pp->len < MAX_STEPS; s++) {
            if (*s == ' ') continue;
            int f = mod_of(*s);
            if (f) { m |= f; continue; }
            pp->tok[pp->len] = *s; pp->mod[pp->len] = (uint8_t)m; pp->len++; m = 0;
        }
        g_pstyle[i] = style_by_name(kPatterns[i].style);
    }
}

/* A style with none of its own (Literal, Custom) plays Natural's. */
static int style_has_patterns(int style) {
    for (int i = 0; i < N_PATTERNS; i++) if (g_pstyle[i] == style) return 1;
    return 0;
}
static int library_style(int style) { return style_has_patterns(style) ? style : S_NATURAL; }

static int find_code(int style, int code) {
    style = library_style(style);
    size_t n = strlen(kCodes[code]);
    for (int i = 0; i < N_PATTERNS; i++)
        if (g_pstyle[i] == style && !strncmp(kPatterns[i].name, kCodes[code], n) && kPatterns[i].name[n] == ' ')
            return i;
    return -1;
}
/* The pattern a code plays in a style, or -1: an EMPTY code, which plays
 * nothing. Pattern is the fixed sixteen codes, so a value means the same code
 * in every style -- what automation needs: it stores an option INDEX, and
 * dAVEBOx reads the option list once, at load. A code the style lacks rests,
 * and says so ("---"), rather than quietly playing a neighbour. */
static int play_g(int style, int code) {
    if (code < 0 || code > N_CODES - 1) return -1;
    return find_code(style, code);
}
#define EMPTY_NAME "---"
static int code_of(const char *name) {
    for (int c = 0; c < N_CODES; c++) {
        size_t n = strlen(kCodes[c]);
        if (!strncmp(name, kCodes[c], n) && name[n] == ' ') return c;
    }
    return -1;
}

/* ======================================================================== *
 *  Key and scale
 * ======================================================================== */
static const int kSteps[][7] = {
    {0, 2, 4, 5, 7, 9, 11},   /* 0 Major          */
    {0, 2, 3, 5, 7, 8, 10},   /* 1 Minor          */
    {0, 2, 3, 5, 7, 9, 10},   /* 2 Dorian         */
    {0, 1, 3, 5, 7, 8, 10},   /* 3 Phrygian       */
    {0, 2, 4, 6, 7, 9, 11},   /* 4 Lydian         */
    {0, 2, 4, 5, 7, 9, 10},   /* 5 Mixolydian     */
    {0, 1, 3, 5, 6, 8, 10},   /* 6 Locrian        */
    {0, 2, 3, 5, 7, 8, 11},   /* 7 Harmonic Minor */
    {0, 2, 3, 5, 7, 9, 11},   /* 8 Melodic Minor  */
    {0, 2, 4, 5, 7, 8, 11},   /* 9 Harmonic Major */
    {0, 1, 4, 5, 7, 8, 10},   /* 10 Phrygian Dominant */
    {0, 2, 4, 6, 7, 9, 10},   /* 11 Lydian Dominant   */
    {0, 1, 3, 4, 6, 8, 10},   /* 12 Super Locrian     */
};
static const char *kScaleOpts[] = {"Major", "Minor", "Dorian", "Phrygian", "Lydian", "Mixolydian", "Locrian",
                                   "Harmonic Minor", "Melodic Minor", "Pentatonic Major", "Pentatonic Minor",
                                   "Blues", "Whole Tone", "Diminished"};
#define N_SCALES 14
static const int kScaleParent[N_SCALES] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 0, 1, 1, -1, -1};
/* The Scale knob: Host (the set's scale, like Key's Host), then the fourteen.
 * Its value is the menu index, so a fixed scale is value - 1. Saved states
 * before v2 stored the scale without Host (migrated in "state"). */
static const char *kScaleMenu[N_SCALES + 1] = {"Host", "Major", "Minor", "Dorian", "Phrygian", "Lydian", "Mixolydian",
                                               "Locrian", "Harmonic Minor", "Melodic Minor", "Pentatonic Major",
                                               "Pentatonic Minor", "Blues", "Whole Tone", "Diminished"};

static int scale_by_name(const char *name) {
    static const struct { const char *n; int t; } k[] = {
        {"major", 0}, {"ionian", 0}, {"minor", 1}, {"aeolian", 1}, {"naturalminor", 1}, {"dorian", 2},
        {"phrygian", 3}, {"lydian", 4}, {"mixolydian", 5}, {"locrian", 6}, {"harmonicminor", 7},
        {"melodicminor", 8}, {"harmonicmajor", 9}, {"phrygiandominant", 10}, {"lydiandominant", 11},
        {"superlocrian", 12}, {"pentatonicmajor", 0}, {"majorpentatonic", 0}, {"pentatonicminor", 1},
        {"minorpentatonic", 1}, {"blues", 1}, {"minorblues", 1}, {"majorblues", 0},
    };
    char c[32]; int n = 0;
    for (const char *p = name; *p && n < 31; p++) if (isalnum((unsigned char)*p)) c[n++] = (char)tolower((unsigned char)*p);
    c[n] = 0;
    for (size_t i = 0; i < sizeof k / sizeof k[0]; i++) if (!strcmp(c, k[i].n)) return k[i].t;
    return -1;
}

/* ======================================================================== *
 *  Parameters
 * ======================================================================== */
enum Kind { K_INT, K_ENUM };
typedef struct { const char *key, *name; Kind kind; int min, max, def; const char *unit; } param_def_t;

/* Order is the order state is restored in: Style (which writes the settings
 * below it and picks its first pattern) comes before Pattern, and both before
 * what they write, so edits made after them survive a reload. */
static const param_def_t PARAMS[] = {
    {"mode",       "Mode",        K_ENUM,  0,   2,   2, NULL},
    {"style",      "Style",       K_ENUM,  0,   N_STYLES - 1, 0, NULL},
    {"pattern",    "Pattern",     K_ENUM,  0,   N_CODES - 1, 0, NULL},
    {"intensity",  "Intensity",   K_INT,   0, 100,  50, "%"},
    {"swing",      "Swing",       K_INT,   0,  75,   0, "%"},
    {"swing_on",   "Swing On",    K_ENUM,  0,   1,   0, NULL},
    {"humanize",   "Humanize",    K_INT,   0, 100,  30, "%"},
    {"latch",      "Latch",       K_ENUM,  0,   1,   0, NULL},
    /* 1 = choosing a Style also sends that style's sound: the bass and the
     * amp of its first built-in preset, exactly as choosing that preset does
     * (bass from tick, amp with the next note). Off: a style changes only how
     * the bass is played. */
    {"style_snd",  "Style Sound", K_ENUM,  0,   1,   1, NULL},
    /* the song */
    {"tempo_src",  "Tempo From",  K_ENUM,  0,   1,   0, NULL},
    {"bpm",        "Tempo",       K_INT,  40, 240, 120, "bpm"},
    {"key",        "Key",         K_ENUM,  0,  13,   0, NULL},
    /* When a Style or Pattern change made while playing takes effect: the
     * same choices as dAVEBOx's Launch. Default 1-bar. */
    {"change_q",   "Change At",   K_ENUM,  0,   5,   5, NULL},
    /* Speed: the pattern's steps at /4 .. x4 their length, so a part written
     * in 8ths can run in 16ths. Each detent doubles or halves. */
    {"speed",      "Speed",       K_ENUM,  0,   4,   2, NULL},
    {"scale",      "Scale",       K_ENUM,  0,  N_SCALES,     0, NULL},   /* 0 Host, then kScaleOpts */
    /* the hands */
    {"tech",       "Technique",   K_ENUM,  0,   2,   0, NULL},
    {"stroke",     "Picking",     K_ENUM,  0,   3,   0, NULL},
    {"register",   "Register",    K_ENUM,  0,   3,   1, NULL},
    {"length",     "Note Length", K_INT,  10, 100,  90, "%"},
    {"legato",     "Legato",      K_ENUM,  0,   1,   1, NULL},
    {"slides",     "Slides",      K_ENUM,  0,   1,   1, NULL},
    /* muting and touch */
    {"mute",       "Palm Mute",   K_INT,   0, 100,   0, "%"},
    {"mute_rule",  "Mute Rule",   K_ENUM,  0,   2,   0, NULL},
    {"accent",     "Accent Vel",  K_INT,   1, 127, 100, NULL},
    {"ghost",      "Ghosts",      K_ENUM,  0,   1,   0, NULL},
    {"ghost_vel",  "Ghost Vel",   K_INT,   1, 127,  50, NULL},
    {"pop_split",  "Pop Above",   K_INT,   0, 127,  64, NULL},
};
#define N_PARAMS ((int)(sizeof(PARAMS) / sizeof(PARAMS[0])))

static const char *kModeOpts[]     = {"Off", "Shape", "Pattern"};
static const char *kOffOn[]        = {"Off", "On"};
static const char *kSwingOpts[]    = {"16ths", "8ths"};
static const char *kTempoOpts[]    = {"Host", "Manual"};
static const char *kChangeQOpts[]  = {"Now", "1/16", "1/8", "1/4", "1/2", "1-bar"};
static const int   kChangeQSteps[] = {1, 1, 2, 4, 8, 16};   /* in 16ths; the PLAYER plays 16ths, so Now = 1/16 */
static const char *kSpeedOpts[]    = {"/4", "/2", "x1", "x2", "x4"};
static const char *kKeyOpts[]      = {"Host", "Off", "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
static const char *kTechOpts[]     = {"Finger", "Pick", "Slap"};
static const char *kStrokeOpts[]   = {"Alternate", "Down Only", "Beat 8ths", "Beat 16ths"};
static const char *kRegisterOpts[] = {"As Played", "Low", "Deep", "Mid"};
static const char *kMuteRuleOpts[] = {"None", "All Notes", "Weak Notes"};
static const char *kStyleOpts[N_STYLES];

static int enum_opts(const char *key, const char *const **opts) {
    static const struct { const char *key; const char *const *opts; int n; } t[] = {
        {"mode", kModeOpts, 3}, {"style", kStyleOpts, N_STYLES}, {"pattern", kCodes, N_CODES},
        {"latch", kOffOn, 2}, {"style_snd", kOffOn, 2}, {"swing_on", kSwingOpts, 2},
        {"tempo_src", kTempoOpts, 2}, {"key", kKeyOpts, 14}, {"change_q", kChangeQOpts, 6}, {"speed", kSpeedOpts, 5}, {"scale", kScaleMenu, N_SCALES + 1},
        {"tech", kTechOpts, 3}, {"stroke", kStrokeOpts, 4}, {"register", kRegisterOpts, 4},
        {"legato", kOffOn, 2}, {"slides", kOffOn, 2}, {"mute_rule", kMuteRuleOpts, 3}, {"ghost", kOffOn, 2},
    };
    for (size_t i = 0; i < sizeof t / sizeof t[0]; i++) if (!strcmp(key, t[i].key)) { *opts = t[i].opts; return t[i].n; }
    *opts = NULL; return 0;
}
static int pidx(const char *key) {
    for (int i = 0; i < N_PARAMS; i++) if (!strcmp(PARAMS[i].key, key)) return i;
    return -1;
}

/* The feel Plank is told to play with, as overrides. Technique is the one
 * PLAYER also shows: it is the player's decision, and it changes how PLAYER
 * plays (strokes for a pick, pops for slap). */
enum Scale7 { V_PCT, V_ONOFF, V_MS500, V_PCT200, V_TECH, V_SLIDE };
static const struct { const char *key; int cc; Scale7 how; } kFeel[] = {
    {"tech", CC_TECH, V_TECH},     {"ring", CC_RING, V_PCT},          {"sustain", CC_SUSTAIN, V_PCT},
    {"glide_ms", CC_GLIDE_MS, V_MS500}, {"depth", CC_PICK_DEPTH, V_PCT200}, {"frets", CC_FRETS, V_ONOFF},
    {"noise", CC_NOISE, V_PCT}, {"slide", CC_SLIDE_MS, V_SLIDE},
};
#define N_FEEL ((int)(sizeof(kFeel) / sizeof(kFeel[0])))
static_assert(sizeof(kFeel) / sizeof(kFeel[0]) <= 8, "player_t::feel holds 8");

/* A preset can carry the whole rig. The BASS settings go to Plank as
 * overrides from tick, like the feel. The AMP settings go to Plank AMP with
 * the next note after a preset loads: both hosts give an audio effect what a
 * MIDI effect returns when a note arrives (never what it sends from tick).
 * Saved in state as b_<key> and a_<key>; not on PLAYER's pages. */
static const struct { const char *key; int cc; } kBass[] = {     /* value 0..100 */
    {"pickup", 20}, {"tone", 105}, {"bright", 116}, {"thump", 117},
};
#define N_BASS ((int)(sizeof(kBass) / sizeof(kBass[0])))
static const struct { const char *key; int cc; int lo, hi; } kAmp[] = {      /* value lo..hi */
    {"voice", 85, 0, 5}, {"gain", 86, 0, 100}, {"bass", 87, 0, 100}, {"mid", 89, 0, 100},
    {"treble", 90, 0, 100}, {"blend", 9, 0, 100}, {"comp", 15, 0, 100}, {"cab", 14, 0, 4},
    {"level", 12, -24, 12}, {"width", 17, 0, 100}, {"room", 16, 0, 100},
};
#define N_AMP ((int)(sizeof(kAmp) / sizeof(kAmp[0])))
#define UNSET (-1000)
static int amp_cc_value(int k, int v) {
    if (!strcmp(kAmp[k].key, "voice") || !strcmp(kAmp[k].key, "cab")) return v;
    return ((v - kAmp[k].lo) * 127 * 2 + (kAmp[k].hi - kAmp[k].lo)) / (2 * (kAmp[k].hi - kAmp[k].lo));
}
static int feel_value(int v, Scale7 how) {
    switch (how) {
        case V_PCT:    return (v * 127 + 50) / 100;
        case V_ONOFF:  return v ? 127 : 0;
        case V_MS500:  return (v * 127 + 250) / 500;
        case V_PCT200: return (v * 127 + 100) / 200;
        case V_TECH:   return v + 1;                    /* Finger 1, Pick 2, Slap 3 */
        case V_SLIDE:  return ((v - 2) * 127 + 29) / 58;   /* Plank's 2..60 ms per fret */
    }
    return 0;
}

/* ======================================================================== *
 *  Instance
 * ======================================================================== */
#define MAX_NOTES 12
#define QUEUE     32

typedef struct { uint8_t on, note, vel; } ev_t;

typedef struct {
    int      value[N_PARAMS];
    int      mode_was;
    int      channel;
    uint64_t now;                             /* frames since create                 */
    uint64_t relist_until;                    /* is_loading reads 1 until then (Style changed) */
    int      ref[128];                        /* note-ons sent per note, not released */
    int      last_note;                       /* the note sounding (or last sounded), -1 */
    int      last_dead;                       /* ... and it was a dead note */
    /* Pattern */
    int      held[MAX_NOTES], nheld;          /* keys down now, ascending           */
    int      chord[MAX_NOTES], nchord;        /* what is being played (latched)     */
    int      playing;
    int      speed_was;                       /* Speed at the last pattern tick       */
    int64_t  next_step;                       /* absolute 16th index of the next hit */
    double   free_beat, last_beat;
    double   off_at;                          /* beat a note's length runs out, or -1 */
    int      play_g;                          /* the pattern PLAYING: a new Style or
                                                 Pattern takes over at the next bar */
    /* Shape */
    ev_t     queue[QUEUE]; int nqueue;
    int      sounding_of[128];                /* what each played note sounds as, -1 */
    uint64_t onset[128];
    int      down[MAX_NOTES], ndown;          /* played notes held, in press order  */
    int      group_active; uint64_t group_start;
    int      next_up;
    uint64_t idle_since;
    /* the feel the style sends Plank, and what is still to send */
    int      feel[8];       /* one per kFeel row: 8 now, all of it */
    uint32_t feel_dirty;
    /* the rig a preset carries (UNSET where it does not say) */
    int      bass[8], amp[12];
    uint32_t bass_dirty;
    int      amp_pending;
    int      preset;
    /* key */
    int      root, steps;
    int      info_tick;
    uint32_t rng;
} player_t;

static int val(const player_t *p, const char *key) { return p->value[pidx(key)]; }

static float rnd01(player_t *p) {
    uint32_t x = p->rng; x ^= x << 13; x ^= x >> 17; x ^= x << 5; p->rng = x;
    return (float)(x >> 8) / 16777216.0f;
}

static void set_value(player_t *p, int i, int v);

static int feel_index(const char *key) {
    for (int f = 0; f < N_FEEL; f++) if (!strcmp(kFeel[f].key, key)) return f;
    return -1;
}
static int feel_get(const player_t *p, int f) {
    return !strcmp(kFeel[f].key, "tech") ? val(p, "tech") : p->feel[f];
}

static void apply_style(player_t *p, int style) {
    if (style < 0 || style >= N_STYLES || !kStyles[style].set) return;   /* Custom */
    for (int pass = 0; pass < 2; pass++) {
        const char *s = pass ? kStyles[style].set : kStyleBase;
        while (*s) {
            while (*s == ' ') s++;
            char key[24]; int k = 0;
            while (*s && *s != '=' && k < 23) key[k++] = *s++;
            key[k] = 0;
            if (*s != '=') break;
            int v = atoi(++s);
            while (*s && *s != ' ') s++;
            int i = pidx(key), f = feel_index(key);
            if (i >= 0) set_value(p, i, v);
            else if (f >= 0) { p->feel[f] = v; p->feel_dirty |= 1u << f; }
        }
    }
}

/* Style Sound: the bass and amp of the style's first built-in preset, as that
 * preset would set them (bass from tick, amp with the next note). A style
 * with no preset of its own sends nothing. */
static void style_sound(player_t *p, int style) {
    if (style < 0 || style >= N_STYLES) return;
    char sty[48]; snprintf(sty, sizeof sty, "\"sty\":\"%s\"", kStyles[style].name);
    for (int j = 0; j < N_PRESETS; j++) {
        const char *st = kPresets[j].state;
        if (!strstr(st, sty)) continue;
        for (int g = 0; g < N_BASS; g++) {
            char k[24]; snprintf(k, sizeof k, "\"b_%s\":", kBass[g].key);
            const char *q = strstr(st, k);
            if (q) { p->bass[g] = atoi(q + strlen(k)); p->bass_dirty |= 1u << g; }
        }
        int any = 0;
        for (int a = 0; a < N_AMP; a++) {
            char k[24]; snprintf(k, sizeof k, "\"a_%s\":", kAmp[a].key);
            const char *q = strstr(st, k);
            if (q) { p->amp[a] = atoi(q + strlen(k)); any = 1; }
        }
        if (any) p->amp_pending = 1;
        return;
    }
}

static void set_value(player_t *p, int i, int v) {
    const param_def_t *d = &PARAMS[i];
    if (!strcmp(d->key, "pattern")) {
        /* Any of the sixteen is kept as set, even one the style lacks: that
         * one is empty and rests (play_g). */
        if (v < 0) v = 0;
        if (v > N_CODES - 1) v = N_CODES - 1;
    }
    if (v < d->min) v = d->min;
    if (v > d->max) v = d->max;
    p->value[i] = v;
    int f = feel_index(d->key);
    if (f >= 0) p->feel_dirty |= 1u << f;
    if (!strcmp(d->key, "style")) {
        /* The Groove list is the style's own patterns, so it changes with Style.
         * The hosts read option lists once, except on a module's is_loading
         * 1 -> 0 edge, which re-reads the whole contract: report "loading"
         * briefly, long enough for the host's poll (8 UI ticks) to see it. */
        p->relist_until = p->now + 18000;
        apply_style(p, v);
        set_value(p, pidx("pattern"), 0);
        /* A saved set or a preset restores its own sound right after this. */
        if (val(p, "style_snd")) style_sound(p, v);
    }
    if (!strcmp(d->key, "pattern")) {
        int g = play_g(val(p, "style"), v);
        if (g >= 0) {
            p->value[pidx("swing")] = abs(kPatterns[g].swing);
            p->value[pidx("swing_on")] = kPatterns[g].swing < 0 ? 1 : 0;
        }
    }
}

/* ---- the song: key and tempo ---- */
static void read_key(player_t *p) {
    int key = val(p, "key"), scale = val(p, "scale");
    p->root = -1; p->steps = -1;
    if (key == 1) return;                                       /* Off */
    /* Key and Scale each follow the host (Host) or are fixed. Not provided:
     * no key, and harmonies use parallel intervals. */
    move_info_t mi;
    int host = (key == 0 || scale == 0) && move_info_read(&mi) && mi.valid;
    int root = key >= 2 ? key - 2 : (host && mi.root_note >= 0 && mi.root_note <= 11 ? mi.root_note : -1);
    if (root < 0) return;
    int steps = scale >= 1 ? kScaleParent[scale - 1] : (host && mi.scale[0] ? scale_by_name(mi.scale) : -1);
    if (key == 0 && scale == 0 && steps < 0) return;            /* the host's scale has no seven notes */
    /* A key set by hand with Scale Host and no scale from the host: Major, the
     * Scale knob's own default before it had Host. */
    if (scale == 0 && steps < 0 && !(host && mi.scale[0])) steps = 0;
    p->root = root; p->steps = steps;
}

static double tempo(const player_t *p) {
    if (val(p, "tempo_src") == 0 && g_host && g_host->get_bpm) {
        float b = g_host->get_bpm();
        if (b > 20.0f && b < 400.0f) return b;
    }
    return val(p, "bpm");
}

/* ---- output ---- */
typedef struct { uint8_t (*msgs)[3]; int *lens; int n, max; } out_t;
static int emit(out_t *o, uint8_t a, uint8_t b, uint8_t c) {
    if (o->n >= o->max) return 0;
    o->msgs[o->n][0] = a; o->msgs[o->n][1] = b; o->msgs[o->n][2] = c; o->lens[o->n] = 3; o->n++;
    return 1;
}
static void cc(player_t *p, out_t *o, int num, int v) { emit(o, (uint8_t)(0xB0 | p->channel), (uint8_t)num, (uint8_t)v); }
static void sound_on(player_t *p, out_t *o, int n, int v) {
    if (n < 0 || n > 127) return;
    if (!emit(o, (uint8_t)(0x90 | p->channel), (uint8_t)n, (uint8_t)v)) return;
    p->ref[n]++;
    p->last_note = n;
}
static void release_note(player_t *p, out_t *o, int n) {
    if (n < 0 || n > 127 || p->ref[n] <= 0) return;
    p->ref[n] = 0; emit(o, (uint8_t)(0x80 | p->channel), (uint8_t)n, 0);
}
static void release_all(player_t *p, out_t *o) {
    for (int n = 0; n < 128; n++) release_note(p, o, n);
}
static int sounding(const player_t *p) {
    for (int n = 0; n < 128; n++) if (p->ref[n] > 0) return n;
    return -1;
}
static int mute_cc(const player_t *p) { int v = (val(p, "mute") * 127 + 50) / 100; return v < 1 ? 1 : v; }

static int clamp_bass(int n) {
    while (n < PLANK_LO) n += 12;
    while (n > PLANK_HI) n -= 12;
    return n;
}

/* Which way the pick goes for a new note.
 *   Alternate   alternates while you keep playing, down after a rest
 *   Down Only   every note down
 *   Beat 8ths   down on the beat and the "and"s' downs: an 8th pendulum
 *   Beat 16ths  a 16th pendulum
 * Only a pick has strokes; fingers and thumbs send none. */
static int stroke_cc(player_t *p, int64_t step) {
    if (val(p, "tech") != TECH_PICK - 1) return 0;
    int mode = val(p, "stroke");
    if (mode == 1) { p->next_up = 0; return 1; }
    int up;
    if (step >= 0 && mode >= 2) up = mode == 2 ? (int)((step / 2) & 1) : (int)(step & 1);
    else if (mode >= 2) {
        double bp = (g_host && g_host->get_beat_position) ? g_host->get_beat_position() : -1.0;
        int per = mode == 3 ? 4 : 2;
        up = bp >= 0.0 ? fmod(bp * per + 0.25, 2.0) >= 1.0 : p->next_up;
    } else up = p->next_up;
    p->next_up = !up;
    return up ? 127 : 1;
}

/* ======================================================================== *
 *  Shape: the bassist's hands on what you play
 * ======================================================================== */
static void drop_down(player_t *p, int note) {
    for (int i = 0; i < p->ndown; i++)
        if (p->down[i] == note) { memmove(&p->down[i], &p->down[i + 1], sizeof(int) * (size_t)(p->ndown - i - 1)); p->ndown--; return; }
}

static void shape_note_on(player_t *p, out_t *o, int key, int vel) {
    uint64_t window = (uint64_t)(GROUP_MS * FRAMES_PER_MS);
    /* Below Plank's lowest note there is no string: play it an octave up
     * rather than not at all. */
    int note = key;                       /* what sounds; `key` is what was played */
    while (note < PLANK_LO) note += 12;
    /* A bass is one string at a time: of a chord, the LOWEST note plays. A
     * note pressed with the last one is not a new note: if it is lower it
     * takes that one's place, otherwise it is held and silent. */
    if (p->group_active && p->now - p->group_start <= window && p->ndown > 0) {
        int prev = p->down[p->ndown - 1];
        if (p->sounding_of[prev] < 0 || note >= p->sounding_of[prev]) return;
        release_note(p, o, p->sounding_of[prev]);
        p->sounding_of[prev] = -1; drop_down(p, prev);
    }
    if (p->sounding_of[key] >= 0) { release_note(p, o, p->sounding_of[key]); p->sounding_of[key] = -1; drop_down(p, key); }
    p->group_active = 1; p->group_start = p->now;

    int tech = val(p, "tech") + 1;
    /* Legato: a note pressed while another is still held, and not with it, is
     * fretted from it — a hammer-on a step or two away, a slide further. */
    int prev = p->ndown > 0 ? p->down[p->ndown - 1] : -1;
    int legato = 0;
    int accent = vel >= val(p, "accent");
    int rule = val(p, "mute_rule");
    int muted = val(p, "mute") > 0 && (rule == 1 || (rule == 2 && !accent));
    /* ... while the string still has something to carry: a palm-muted note
     * is gone within a beat, and a hammer-on onto it is silence. Later than
     * that the hand picks again. */
    uint64_t alive = (uint64_t)((muted ? LEGATO_MS : LEGATO_OPEN_MS) * FRAMES_PER_MS);
    if (prev >= 0 && val(p, "legato") && p->sounding_of[prev] >= 0 && p->now - p->onset[prev] >= window
        && p->now - p->onset[prev] <= alive) {
        int d = abs(note - p->sounding_of[prev]);
        if (d > 0 && d <= 2) legato = 1;
        else if (d > 2 && d <= SLIDE_MAX && val(p, "slides")) legato = 64;
    }
    int ghost = val(p, "ghost") && vel < val(p, "ghost_vel");
    if (legato) {
        cc(p, o, CC_LEGATO_NEXT, legato);
        cc(p, o, CC_NOTE_MUTE, muted ? mute_cc(p) : 0);
    } else {
        /* A picked note on a one-string bass stops whatever was sounding —
         * sent first, so Plank sees the string let go and plucks again (it
         * does not re-pluck under a held note, as upstream does not). */
        for (int i = 0; i < p->ndown; i++) {
            int k = p->down[i];
            if (p->sounding_of[k] >= 0) { release_note(p, o, p->sounding_of[k]); p->sounding_of[k] = -1; }
        }
        int sc = stroke_cc(p, -1);
        if (sc) cc(p, o, CC_STROKE, sc);
        cc(p, o, CC_NOTE_MUTE, muted ? mute_cc(p) : 0);
        if (ghost) cc(p, o, CC_GHOST, 127);
        /* Slap: high notes are popped (the fingers pull the string and let it
         * snap), low ones thumbed; a pop is as hard as the hand goes. */
        if (tech == TECH_SLAP && note >= val(p, "pop_split") && !ghost) vel = vel < 120 ? 120 : vel;
    }
    sound_on(p, o, note, vel);
    p->sounding_of[key] = note;
    if (legato && prev >= 0) {            /* let go of the note it came from, after */
        int s = p->sounding_of[prev];
        if (s != note) release_note(p, o, s);
        p->sounding_of[prev] = -1;
    }
    p->onset[key] = p->now;
    if (p->ndown < MAX_NOTES) p->down[p->ndown++] = key;
}

static void shape_note_off(player_t *p, out_t *o, int note) {
    if (p->sounding_of[note] >= 0) release_note(p, o, p->sounding_of[note]);
    p->sounding_of[note] = -1;
    drop_down(p, note);
}

static void shape_tick(player_t *p, out_t *o) {
    int done = 0;
    for (; done < p->nqueue; done++) {
        if (o->max - o->n < 8) break;
        const ev_t *e = &p->queue[done];
        if (e->on) shape_note_on(p, o, e->note, e->vel);
        else shape_note_off(p, o, e->note);
    }
    memmove(p->queue, p->queue + done, sizeof(ev_t) * (size_t)(p->nqueue - done));
    p->nqueue -= done;
    if (p->ndown == 0) { if (!p->idle_since) p->idle_since = p->now; }
    else p->idle_since = 0;
    if (p->idle_since && p->now - p->idle_since >= (uint64_t)(ALT_RESET_MS * FRAMES_PER_MS)) p->next_up = 0;
}

/* ======================================================================== *
 *  Pattern: a bassist playing a line over the chord you hold
 * ======================================================================== */
static void sort_notes(int *v, int n) {
    for (int i = 1; i < n; i++) for (int j = i; j > 0 && v[j] < v[j - 1]; j--) { int t = v[j]; v[j] = v[j - 1]; v[j - 1] = t; }
}

/* The root the line is built on: the lowest note held — a bass player plays
 * the bass note, so a slash chord gets its slash — placed in the Register. */
static int line_root(const player_t *p) {
    int r = p->chord[0];
    switch (val(p, "register")) {
        case 1: r = 52 + ((r - 52) % 12 + 12) % 12; break;    /* Low: E..D# on the bottom string */
        case 2: r = 48 + ((r - 48) % 12 + 12) % 12; break;    /* Deep: C..B, a five-string's low reach */
        case 3: r = 64 + ((r - 64) % 12 + 12) % 12; break;    /* Mid: up the neck */
        default: break;
    }
    return clamp_bass(r);
}

/* A chord degree's interval above the root: what the chord you hold says,
 * else the song's key, else what a bass player assumes. */
static int has_pc(const player_t *p, int root, int iv) {
    for (int i = 0; i < p->nchord; i++) if (((p->chord[i] - root) % 12 + 12) % 12 == iv) return 1;
    return 0;
}
static int degree(const player_t *p, int deg) {
    int root = p->chord[0];
    static const int dflt[10] = {0, 0, 2, 4, 5, 7, 9, 10, 12, 14};
    static const int alts[10][3] = {{0}, {0}, {2, 1, 3}, {4, 3, -1}, {5, 6, -1}, {7, 6, 8}, {9, 8, -1}, {10, 11, 9}, {12}, {14, 13, 15}};
    if (deg <= 1) return 0;
    if (deg == 8) return 12;
    /* the chord */
    for (int k = 0; k < 3; k++) {
        int iv = alts[deg][k];
        if (iv < 0) break;
        if (has_pc(p, root, iv % 12)) return iv;
    }
    /* the key */
    if (p->root >= 0 && p->steps >= 0) {
        const int *sc = kSteps[p->steps];
        int pc = ((root - p->root) % 12 + 12) % 12, at = -1;
        for (int i = 0; i < 7; i++) if (sc[i] == pc) at = i;
        if (at >= 0) {
            int d = deg == 9 ? 1 : deg - 1;               /* scale steps above the root */
            int iv = sc[(at + d) % 7] - pc;
            if (iv <= 0) iv += 12;
            return deg == 9 ? iv + 12 : iv;
        }
    }
    return dflt[deg];
}

static int vel_of(player_t *p, int base) {
    float h = (float)val(p, "humanize") / 100.0f;
    int v = base + (int)((rnd01(p) - 0.5f) * 2.0f * h * 14.0f);
    return v < 1 ? 1 : (v > 127 ? 127 : v);
}

static double steps_per_beat(const player_t *p);
/* The pitch a token plays, or -1 (it has none of its own). */
static int token_note(const player_t *p, char t) {
    int r = line_root(p);
    switch (t) {
        case 'R': case 'r': case 'T': case 't': case 'x': case 'X': return r;
        case 'O': case 'o': case 'P': case 'p': return clamp_bass(r + 12);
        case 'L': case 'l': return r - 5 >= PLANK_LO ? r - 5 : r + 7;
        default: break;
    }
    if (t >= '1' && t <= '9') {
        int n = r + degree(p, t - '0');
        return n > PLANK_HI ? n - 12 : n;
    }
    return -1;
}

static void play_step(player_t *p, out_t *o, const parsed_t *pp, int64_t step, double beat) {
    int i = (int)(step % pp->len);
    char t = pp->tok[i];
    int mod = pp->mod[i];
    if (t == '.') return;
    if (p->nchord == 0 || t == '-') { release_all(p, o); p->off_at = -1; return; }

    int weak = (t >= 'a' && t <= 'z' && t != 'a') || (mod & M_OPT);
    float inten = (float)val(p, "intensity") / 100.0f;
    if (weak && rnd01(p) > inten * 2.0f) return;

    int tech = val(p, "tech") + 1;
    int note;
    if (t == 'a' || t == 'A') {
        /* an approach: a half step from the next note the line plays */
        int nx = -1;
        for (int k = 1; k <= pp->len && nx < 0; k++) {
            char u = pp->tok[(i + k) % pp->len];
            if (u != 'a' && u != 'A') nx = token_note(p, u);
        }
        if (nx < 0) nx = line_root(p);
        note = nx + (t == 'a' ? -1 : 1);
        if (note < PLANK_LO) note += 2;
    } else note = token_note(p, t);
    if (note < 0) return;

    int accent = (t >= 'A' && t <= 'Z' && t != 'A') || (mod & M_ACCENT);
    int dead = (t == 'x' || t == 'X');
    int slap = (t == 'T' || t == 't' || t == 'P' || t == 'p');
    int pop = (t == 'P' || t == 'p');
    int base = accent ? 112 : (weak ? 80 : 96);
    if (dead) base = accent ? 96 : 70;
    if (pop) base = 127;
    if (step % 4 == 0 && !weak) base += 6;               /* the beat leans */

    int from = sounding(p);
    int legato = 0;
    /* Nothing carries out of a dead note: the string is stopped. */
    if (from >= 0 && from != note && abs(from - note) <= SLIDE_MAX && !p->last_dead) {
        if (mod & M_HAMMER) legato = 1;
        else if ((mod & M_SLIDE) && val(p, "slides")) legato = 64;
    }

    /* the per-note messages, then the note */
    if (!legato) {
        int sc = stroke_cc(p, step);
        if (sc) cc(p, o, CC_STROKE, sc);
    }
    int rule = val(p, "mute_rule");
    int muted = val(p, "mute") > 0 && (rule == 1 || (rule == 2 && !accent));
    cc(p, o, CC_NOTE_MUTE, muted ? mute_cc(p) : 0);
    if (dead) cc(p, o, CC_GHOST, 127);
    if (slap && tech != TECH_SLAP) cc(p, o, CC_STYLE_NEXT, TECH_SLAP);
    if (legato) cc(p, o, CC_LEGATO_NEXT, legato);
    else if ((mod & M_SLIDE_IN) && val(p, "slides")) cc(p, o, CC_SLIDE_IN, 3);
    if ((mod & M_FALL) && val(p, "slides")) cc(p, o, CC_FALL, 127);

    p->last_dead = dead;
    if (legato) {
        sound_on(p, o, note, vel_of(p, base));
        release_note(p, o, from);                         /* after: Plank keeps the string */
    } else {
        release_all(p, o);
        sound_on(p, o, note, vel_of(p, base));
    }

    /* How long it sounds: until the next thing the line does, times Note
     * Length ('-' and the next note end it anyway); short notes a quarter. */
    int gap = 1;
    while (gap < pp->len && pp->tok[(i + gap) % pp->len] == '.') gap++;
    double len = (double)val(p, "length") / 100.0;
    if (mod & M_SHORT) len *= 0.25;
    if (dead) len = len < 0.5 ? len : 0.5;
    /* ... but a note the next one hammers or slides from has to still be there. */
    if (gap < pp->len && (pp->mod[(i + gap) % pp->len] & (M_HAMMER | M_SLIDE))) len = 1.0;
    p->off_at = len >= 0.999 ? -1 : beat + gap / steps_per_beat(p) * len;
}

/* Where step k falls, in beats. Swing pushes the off-beats late. */
static double sixteenth_time(const player_t *p, int64_t k) {
    double t = (double)k * 0.25, sw = (double)val(p, "swing") / 100.0;
    if (val(p, "swing_on") == 1) { if (k % 4 == 2) t += sw * 0.25; }
    else if (k & 1) t += sw * 0.125;
    return t;
}

/* Speed as a power of two: -2 (/4) .. 2 (x4). A step is a 16th / 2^e. */
static int speed_e(const player_t *p) { return val(p, "speed") - 2; }
static double steps_per_beat(const player_t *p) { return ldexp(4.0, speed_e(p)); }

/* Where pattern step k falls, in beats, at Speed. Swing stays on the song's
 * 16ths and 8ths whatever the Speed: a step that lands on a 16th takes that
 * 16th's place, and a step between two (x2, x4) sits evenly between them. */
static double step_time(const player_t *p, int64_t k) {
    const int e = speed_e(p);
    if (e <= 0) return sixteenth_time(p, k << -e);
    const int64_t n = k >> e, f = k & ((1 << e) - 1);
    const double a = sixteenth_time(p, n);
    return f ? a + (sixteenth_time(p, n + 1) - a) * (double)f / (double)(1 << e) : a;
}

static void pattern_tick(player_t *p, out_t *o, int frames, double sr) {
    double bp = (g_host && g_host->get_beat_position) ? g_host->get_beat_position() : -1.0;
    int transport = bp >= 0.0;
    double step_beats = frames / sr * tempo(p) / 60.0;

    if (p->nchord == 0) {
        if (p->playing) { release_all(p, o); p->playing = 0; p->off_at = -1; }
        if (!transport) p->free_beat += step_beats;
        return;
    }
    if (!p->playing) {
        p->playing = 1;
        p->play_g = play_g(val(p, "style"), val(p, "pattern"));
        p->speed_was = val(p, "speed");
        if (transport) p->next_step = (int64_t)ceil(bp * steps_per_beat(p) - 1e-9);
        else { p->free_beat = 0.0; p->next_step = 0; }
        p->off_at = -1;
    }
    double now = transport ? bp : p->free_beat;
    if (val(p, "speed") != p->speed_was) {            /* a new Speed: the next step on its grid */
        p->speed_was = val(p, "speed");
        p->next_step = (int64_t)ceil(now * steps_per_beat(p) - 1e-9);
    }
    if (transport && (now < p->last_beat - 0.01 || now > step_time(p, p->next_step) + 1.0)) {
        p->next_step = (int64_t)ceil(now * steps_per_beat(p) - 1e-9);
        p->off_at = -1;
    }
    p->last_beat = now;

    /* a note's length ran out */
    if (p->off_at >= 0 && now + 1e-9 >= p->off_at) { release_all(p, o); p->off_at = -1; }

    /* Change At: a Style or Pattern change made while playing waits for the
     * next boundary (default the bar line, as a clip launch does). One that
     * arrives in a boundary's first 16th — its first hit played, nothing after
     * it yet — belongs to THAT boundary. A host writes automation between
     * blocks, and dAVEBOx renders its sequencer after every chain in the block:
     * a point on the line arrives just after this tick crossed it, and without
     * this it plays a whole unit late. */
    /* in steps: Change At counts the song's 16ths, whatever the Speed */
    const int q16 = kChangeQSteps[val(p, "change_q")], se = speed_e(p);
    const int q = se >= 0 ? q16 << se : ((q16 >> -se) > 0 ? q16 >> -se : 1);
    if (q > 1 && (p->next_step % q) == 1) p->play_g = play_g(val(p, "style"), val(p, "pattern"));

    int guard = 0;
    while (step_time(p, p->next_step) <= now + 1e-9 && guard++ < 4) {
        if ((p->next_step % q) == 0) p->play_g = play_g(val(p, "style"), val(p, "pattern"));
        if (p->play_g < 0) {
            /* An empty code: a bar of rest. Lets go of what was ringing. */
            if (sounding(p) >= 0) release_all(p, o);
            p->off_at = -1;
            p->next_step++;
            continue;
        }
        const parsed_t *pp = &g_parsed[p->play_g];
        int i = (int)(p->next_step % pp->len);
        /* A busier player walks into the next bar: a fill on the last 16th
         * before a new bar, where the line was resting or ringing. */
        const int64_t bar = (int64_t)(steps_per_beat(p) * 4.0 + 0.5);   /* steps in a bar */
        if (pp->tok[i] == '.' && (p->next_step + 1) % bar == 0 && val(p, "intensity") > 50
            && rnd01(p) < (val(p, "intensity") - 50) / 80.0f) {
            parsed_t fill = *pp; fill.tok[i] = 'a'; fill.mod[i] = 0;
            play_step(p, o, &fill, p->next_step, step_time(p, p->next_step));
        } else {
            play_step(p, o, pp, p->next_step, step_time(p, p->next_step));
        }
        p->next_step++;
    }
    if (!transport) p->free_beat += step_beats;
}

/* ======================================================================== *
 *  API
 * ======================================================================== */
static void *create_instance(const char *module_dir, const char *config_json) {
    (void)module_dir; (void)config_json;
    player_t *p = new (std::nothrow) player_t();
    if (!p) return NULL;
    for (int i = 0; i < N_STYLES; i++) kStyleOpts[i] = kStyles[i].name;
    parse_patterns();
    memset(p, 0, sizeof *p);
    for (int i = 0; i < N_PARAMS; i++) p->value[i] = PARAMS[i].def;
    /* Natural, but not its SOUND: a new PLAYER must not retune the bass and
     * amp it was put in front of; Style Sound answers a style the user chooses. */
    p->value[pidx("style_snd")] = 0;
    set_value(p, pidx("style"), 0);
    p->value[pidx("style_snd")] = PARAMS[pidx("style_snd")].def;
    p->mode_was = -1;
    p->last_beat = -1.0;
    p->off_at = -1.0;
    p->last_note = -1;
    for (int n = 0; n < 128; n++) p->sounding_of[n] = -1;
    p->feel_dirty = (1u << N_FEEL) - 1;
    for (int g = 0; g < N_BASS; g++) p->bass[g] = UNSET;
    for (int k = 0; k < N_AMP; k++) p->amp[k] = UNSET;
    p->preset = -1;
    p->rng = 0x2545F491u;
    read_key(p);
    return p;
}
static void destroy_instance(void *inst) { delete (player_t *)inst; }

static int process_midi(void *inst, const uint8_t *in, int len, uint8_t out_msgs[][3], int out_lens[], int max_out) {
    player_t *p = (player_t *)inst;
    if (!p || len < 1 || max_out < 1) return 0;
    uint8_t st = in[0] & 0xF0;
    int is_note = (st == 0x90 || st == 0x80) && len >= 3;
    int mode = val(p, "mode");
    if (mode == 0 || !is_note) {
        for (int i = 0; i < len && i < 3; i++) out_msgs[0][i] = in[i];
        out_lens[0] = len;
        return 1;
    }
    p->channel = in[0] & 0x0F;
    int note = in[1], on = (st == 0x90 && in[2] > 0);
    out_t o = {out_msgs, out_lens, 0, max_out};
    if (on && p->amp_pending) {
        for (int k = 0; k < N_AMP; k++)
            if (p->amp[k] != UNSET) cc(p, &o, kAmp[k].cc, amp_cc_value(k, p->amp[k]));
        p->amp_pending = 0;
    }
    if (mode == 1) {
        if (p->nqueue < QUEUE) p->queue[p->nqueue++] = (ev_t){(uint8_t)on, (uint8_t)note, in[2]};
        return o.n;
    }
    if (on) {
        if (p->nheld == 0 && val(p, "latch")) p->nchord = 0;
        if (p->nheld < MAX_NOTES) { p->held[p->nheld++] = note; sort_notes(p->held, p->nheld); }
        if (p->nchord < MAX_NOTES) {
            int dup = 0; for (int i = 0; i < p->nchord; i++) if (p->chord[i] == note) dup = 1;
            if (!dup) { p->chord[p->nchord++] = note; sort_notes(p->chord, p->nchord); }
        }
    } else {
        for (int i = 0; i < p->nheld; i++) if (p->held[i] == note) { p->held[i] = p->held[--p->nheld]; break; }
        sort_notes(p->held, p->nheld);
        if (!val(p, "latch")) {
            p->nchord = p->nheld;
            memcpy(p->chord, p->held, sizeof(int) * (size_t)p->nheld);
        }
    }
    return o.n;
}

static int tick(void *inst, int frames, int sample_rate, uint8_t out_msgs[][3], int out_lens[], int max_out) {
    player_t *p = (player_t *)inst;
    out_t o = {out_msgs, out_lens, 0, max_out};
    if (!p) return 0;
    double sr = sample_rate > 0 ? sample_rate : 44100;
    int mode = val(p, "mode");

    if (mode != p->mode_was) {
        if (p->mode_was >= 0) {
            release_all(p, &o);
            for (int n = 0; n < 128; n++) p->sounding_of[n] = -1;
            p->ndown = 0; p->nqueue = 0;
            p->nheld = p->nchord = 0; p->playing = 0;
        }
        if (mode == 0) { if (p->mode_was >= 0) cc(p, &o, CC_CLEAR, 0); }
        else { p->feel_dirty = (1u << N_FEEL) - 1; p->bass_dirty = (1u << N_BASS) - 1; }
        p->mode_was = mode;
    }
    if (++p->info_tick >= 32) { p->info_tick = 0; read_key(p); }

    if (mode == 1) shape_tick(p, &o);
    if (mode == 2) pattern_tick(p, &o, frames, sr);

    for (int g = 0; mode != 0 && p->bass_dirty && g < N_BASS && o.n < o.max; g++)
        if (p->bass_dirty & (1u << g)) {
            if (p->bass[g] != UNSET) cc(p, &o, kBass[g].cc, (p->bass[g] * 127 + 50) / 100);
            p->bass_dirty &= ~(1u << g);
        }
    for (int f = 0; mode != 0 && p->feel_dirty && f < N_FEEL && o.n < o.max; f++)
        if (p->feel_dirty & (1u << f)) {
            cc(p, &o, kFeel[f].cc, feel_value(feel_get(p, f), kFeel[f].how));
            p->feel_dirty &= ~(1u << f);
        }
    p->now += (uint64_t)frames;
    return o.n;
}

/* ---- parameters / hierarchy ---- */
/* One label for the pair: Pattern's cell says PATTRN (PATTERN does not fit a
 * cell; the host cuts it to PATTER), Groove's says nothing -- " " is a
 * declared short_name that draws blank, where "" would fall back to the name. */
static const char *kPatternViz = "\"short_name\":\"Pattrn\",\"viz\":{\"group\":\"pattern\",\"role\":\"code\",\"kind\":\"custom:plankpattern\"}";
static const char *kGrooveViz  = "\"short_name\":\" \",\"viz\":{\"group\":\"pattern\",\"role\":\"name\"}";
static int param_json(const player_t *p, char *buf, int len, int i) {
    const param_def_t *d = &PARAMS[i];
    if (!strcmp(d->key, "pattern")) {
        /* All sixteen, the same in every style: an automated value must mean
         * the same code whatever the style (play_g). The style's own list,
         * by name, is the next knob's. */
        int n = snprintf(buf, len, "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"enum\",\"options\":[", d->key, d->name);
        for (int c = 0; c < N_CODES && n < len; c++) n += snprintf(buf + n, len - n, "%s\"%s\"", c ? "," : "", kCodes[c]);
        if (n < len) n += snprintf(buf + n, len - n, "],\"default\":0,%s}", kPatternViz);
        return n;
    }
    if (d->kind == K_ENUM) {
        const char *const *opts; int no = enum_opts(d->key, &opts);
        int n = snprintf(buf, len, "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"enum\",\"options\":[", d->key, d->name);
        for (int k = 0; k < no && n < len; k++) n += snprintf(buf + n, len - n, "%s\"%s\"", k ? "," : "", opts[k]);
        if (n < len) n += snprintf(buf + n, len - n, "],\"default\":%d}", d->def);
        return n;
    }
    return snprintf(buf, len, "{\"key\":\"%s\",\"name\":\"%s\",\"type\":\"int\",\"min\":%d,\"max\":%d,\"default\":%d,\"step\":1%s%s%s}",
                    d->key, d->name, d->min, d->max, d->def, d->unit ? ",\"unit\":\"" : "", d->unit ? d->unit : "", d->unit ? "\"" : "");
}
/* Groove: the style's patterns by full name ("2A Synco Octaves"), a second
 * way to choose the same thing Pattern chooses. The two cells draw as ONE
 * widget (canvas.js, custom:plankpattern) with the name across both; a host
 * without module widgets draws them as two plain enum cells. */
static int groove_json(const player_t *p, char *buf, int len) {
    int n = snprintf(buf, len, "{\"key\":\"groove\",\"name\":\"Pattern\",\"type\":\"enum\",\"options\":[");
    for (int c = 0, k = 0; c < N_CODES && n < len; c++) {
        int g = find_code(val(p, "style"), c);
        if (g >= 0) n += snprintf(buf + n, len - n, "%s\"%s\"", k++ ? "," : "", kPatterns[g].name);
    }
    if (n < len) n += snprintf(buf + n, len - n, "],\"default\":0,%s}", kGrooveViz);
    return n;
}

static int build_params_json(const player_t *p, char *buf, int len) {
    int n = snprintf(buf, len, "[");
    for (int i = 0; i < N_PARAMS && n < len - 1024; i++) {
        if (i) n += snprintf(buf + n, len - n, ",");
        n += param_json(p, buf + n, len - n, i);
        if (!strcmp(PARAMS[i].key, "pattern")) { n += snprintf(buf + n, len - n, ","); n += groove_json(p, buf + n, len - n); }
    }
    n += snprintf(buf + n, len - n, "]");
    return n;
}

/* Pages. Each parameter is on exactly one page. */
static const struct { const char *id, *name; const char *keys[9]; } kPages[] = {
    {"root",  "Plank PLAYER", {"mode", "style", "pattern", "groove", "intensity", "swing", "style_snd", "latch", NULL}},
    {"song",  "Song",         {"tempo_src", "bpm", "key", "scale", "swing_on", "change_q", "speed", NULL}},
    {"hands", "Hands",        {"tech", "stroke", "register", "length", "legato", "slides", "humanize", NULL}},
    {"touch", "Touch",        {"mute", "mute_rule", "accent", "ghost", "ghost_vel", "pop_split", NULL}},
};
#define N_PAGES ((int)(sizeof(kPages) / sizeof(kPages[0])))

static int build_hierarchy(const player_t *p, char *buf, int len) {
    /* The built-in presets are on ROOT, so they are the first page: a level
     * that carries list_param / count_param is planned as its preset browser
     * first and its knobs after, and root is planned first. (They were a
     * level of their own, reached from root's menu: a page further in.) */
    int n = snprintf(buf, len, "{\"modes\":null,\"levels\":{");
    for (int g = 0; g < N_PAGES && n < len - 2048; g++) {
        n += snprintf(buf + n, len - n, "%s\"%s\":{\"%s\":\"%s\",%s\"params\":[", g ? "," : "", kPages[g].id,
                      g ? "name" : "label", kPages[g].name,
                      g ? "" : "\"list_param\":\"preset\",\"count_param\":\"preset_count\",\"name_param\":\"preset_name\",");
        int k = 0;
        for (; kPages[g].keys[k]; k++) {
            if (k) n += snprintf(buf + n, len - n, ",");
            if (!strcmp(kPages[g].keys[k], "groove")) n += groove_json(p, buf + n, len - n);
            else n += param_json(p, buf + n, len - n, pidx(kPages[g].keys[k]));
        }
        if (g == 0) {
            for (int s = 1; s < N_PAGES; s++)
                n += snprintf(buf + n, len - n, ",{\"level\":\"%s\",\"label\":\"%s\"}", kPages[s].id, kPages[s].name);
        }
        n += snprintf(buf + n, len - n, "],\"knobs\":[");
        for (int j = 0; j < k && j < 8; j++) n += snprintf(buf + n, len - n, "%s\"%s\"", j ? "," : "", kPages[g].keys[j]);
        n += snprintf(buf + n, len - n, "]}");
    }
    n += snprintf(buf + n, len - n, "}}");
    return n;
}

/* A pattern by name: one of the current style's ("1A Root 8ths"), or any
 * style's full "Style: 1A Root 8ths". Returns 1 if found. */
static int choose_pattern(player_t *p, int style, const char *name) {
    int c = code_of(name);
    if (c < 0 && strlen(name) == 2) for (int k = 0; k < N_CODES; k++) if (!strcmp(name, kCodes[k])) c = k;
    if (c < 0) return 0;
    int g = find_code(style, c);
    /* A bare code may be an empty one (a saved set can hold it); a full name
     * must be one of this style's. */
    if (strlen(name) > 2 && (g < 0 || strcmp(name, kPatterns[g].name))) return 0;
    if (val(p, "style") != style) set_value(p, pidx("style"), style);
    set_value(p, pidx("pattern"), c);
    return 1;
}
static int set_pattern_by_name(player_t *p, const char *v) {
    if (choose_pattern(p, val(p, "style"), v)) return 1;
    const char *colon = strstr(v, ": ");
    if (colon) {
        char st[32]; snprintf(st, sizeof st, "%.*s", (int)(colon - v), v);
        int style = style_by_name(st);
        if (style >= 0 && choose_pattern(p, style, colon + 2)) return 1;
    }
    return 0;
}

/* Groove by a bare number: an index into the list it publishes, the style's
 * own patterns (dAVEBOx automation writes an enum as its option index). Past
 * the end: the style's last. */
static void set_groove_by_index(player_t *p, const char *v) {
    char *end; long x = strtol(v, &end, 10);
    if (end == v || *end || x < 0) return;
    int style = val(p, "style"), last = -1;
    for (int c = 0, k = 0; c < N_CODES; c++) {
        if (find_code(style, c) < 0) continue;
        last = c;
        if (k++ == x) { set_value(p, pidx("pattern"), c); return; }
    }
    if (last >= 0) set_value(p, pidx("pattern"), last);
}

static int state_string(const char *json, const char *key, char *out, int len) {
    char k[40]; snprintf(k, sizeof k, "\"%s\":\"", key);
    const char *q = strstr(json, k);
    if (!q) return 0;
    q += strlen(k);
    int n = 0; while (q[n] && q[n] != '"' && n < len - 1) { out[n] = q[n]; n++; }
    out[n] = 0;
    return 1;
}

static void set_param(void *inst, const char *key, const char *v) {
    player_t *p = (player_t *)inst;
    if (!p || !key || !v) return;
    if (!strcmp(key, "state")) {
        /* Style and pattern are saved by NAME, so adding styles or patterns
         * never moves what a saved set plays. */
        int style = -1; char pat[64] = "", sty[32];
        if (state_string(v, "sty", sty, sizeof sty)) style = style_by_name(sty);
        state_string(v, "pat", pat, sizeof pat);
        if (style >= 0) set_value(p, pidx("style"), style);
        if (pat[0] && style >= 0) choose_pattern(p, style, pat);
        char prs[64]; p->preset = -1;
        if (state_string(v, "prs", prs, sizeof prs))
            for (int j = 0; j < N_PRESETS; j++) if (!strcmp(prs, kPresets[j].name)) p->preset = j;
        for (int g = 0; g < N_BASS; g++) {
            char k[24]; snprintf(k, sizeof k, "\"b_%s\":", kBass[g].key);
            const char *q = strstr(v, k);
            p->bass[g] = q ? atoi(q + strlen(k)) : UNSET;
            if (q) p->bass_dirty |= 1u << g;
        }
        int any_amp = 0;
        for (int k2 = 0; k2 < N_AMP; k2++) {
            char k[24]; snprintf(k, sizeof k, "\"a_%s\":", kAmp[k2].key);
            const char *q = strstr(v, k);
            p->amp[k2] = q ? atoi(q + strlen(k)) : UNSET;
            if (q) any_amp = 1;
        }
        p->amp_pending = any_amp;
        for (int i = 0; i < N_PARAMS; i++) {
            if (!strcmp(PARAMS[i].key, "style") || !strcmp(PARAMS[i].key, "pattern")) continue;
            char s[40]; snprintf(s, sizeof s, "\"%s\":", PARAMS[i].key);
            const char *q = strstr(v, s);
            if (!q) continue;
            set_value(p, i, atoi(q + strlen(s)));
        }
        /* v2 put Host at the top of the Scale menu. Before it, a fixed scale
         * was its index, and Key Host took the set's scale whatever the Scale
         * knob said — so that becomes Scale Host. */
        {
            const char *ver = strstr(v, "\"v\":");
            int version = ver ? atoi(ver + 4) : 1;
            const char *q = strstr(v, "\"scale\":");
            if (version < 2 && q) set_value(p, pidx("scale"), val(p, "key") == 0 ? 0 : atoi(q + 8) + 1);
        }
        read_key(p);
        return;
    }
    if (!strcmp(key, "preset")) {
        int k = -1;
        for (int j = 0; j < N_PRESETS; j++) if (!strcmp(v, kPresets[j].name)) k = j;
        if (k < 0) { char *end; long x = strtol(v, &end, 10); if (end != v) k = (int)x; }
        if (k < 0 || k >= N_PRESETS) return;
        set_param(inst, "state", kPresets[k].state);
        set_value(p, pidx("speed"), 2);               /* a preset plays its pattern as written: x1 */
        p->preset = k;
        return;
    }
    if (!strcmp(key, "groove")) {
        /* By full name, as the list offers it, or by index into it. */
        if (!choose_pattern(p, val(p, "style"), v)) set_groove_by_index(p, v);
        return;
    }
    int i = pidx(key);
    if (i < 0) return;
    if (!strcmp(key, "pattern")) {
        for (int c = 0; c < N_CODES; c++) if (!strcmp(v, kCodes[c])) { set_value(p, i, c); return; }
        if (!set_pattern_by_name(p, v)) set_value(p, i, atoi(v));
        return;
    }
    if (PARAMS[i].kind == K_ENUM) {
        const char *const *opts; int no = enum_opts(key, &opts);
        for (int k = 0; k < no; k++) if (!strcmp(v, opts[k])) { set_value(p, i, k); goto done; }
    }
    set_value(p, i, atoi(v));
done:
    if (!strcmp(key, "key") || !strcmp(key, "scale")) read_key(p);
}

static int get_param(void *inst, const char *key, char *buf, int len) {
    player_t *p = (player_t *)inst;
    if (!p || !key || !buf || len <= 0) return -1;
    if (!strcmp(key, "ui_hierarchy")) return build_hierarchy(p, buf, len);
    if (!strcmp(key, "chain_params")) return build_params_json(p, buf, len);
    if (!strcmp(key, "state")) {
        int g = play_g(val(p, "style"), val(p, "pattern"));
        int n = snprintf(buf, len, "{\"v\":2,\"sty\":\"%s\",\"pat\":\"%s\"", kStyles[val(p, "style")].name,
                         g >= 0 ? kPatterns[g].name : kCodes[val(p, "pattern")]);
        for (int i = 0; i < N_PARAMS; i++)
            if (strcmp(PARAMS[i].key, "style") && strcmp(PARAMS[i].key, "pattern"))
                n += snprintf(buf + n, len - n, ",\"%s\":%d", PARAMS[i].key, p->value[i]);
        if (p->preset >= 0) n += snprintf(buf + n, len - n, ",\"prs\":\"%s\"", kPresets[p->preset].name);
        for (int g = 0; g < N_BASS; g++)
            if (p->bass[g] != UNSET) n += snprintf(buf + n, len - n, ",\"b_%s\":%d", kBass[g].key, p->bass[g]);
        for (int k = 0; k < N_AMP; k++)
            if (p->amp[k] != UNSET) n += snprintf(buf + n, len - n, ",\"a_%s\":%d", kAmp[k].key, p->amp[k]);
        n += snprintf(buf + n, len - n, "}");
        return n;
    }
    if (!strcmp(key, "key_now")) {
        static const char *names[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
        static const char *tables[] = {"Major", "Minor", "Dorian", "Phrygian", "Lydian", "Mixolydian", "Locrian",
                                       "Harmonic Minor", "Melodic Minor", "Harmonic Major", "Phrygian Dominant",
                                       "Lydian Dominant", "Super Locrian"};
        if (p->root < 0 || p->steps < 0) return snprintf(buf, len, "Off");
        return snprintf(buf, len, "%s %s", names[p->root], tables[p->steps]);
    }
    if (!strcmp(key, "is_loading")) return snprintf(buf, len, "%d", p->now < p->relist_until ? 1 : 0);
    if (!strcmp(key, "tempo_now")) return snprintf(buf, len, "%.1f", tempo(p));
    if (!strcmp(key, "preset_count")) return snprintf(buf, len, "%d", N_PRESETS);
    if (!strcmp(key, "preset")) return snprintf(buf, len, "%d", p->preset < 0 ? 0 : p->preset);
    if (!strcmp(key, "preset_name")) return snprintf(buf, len, "%s", p->preset < 0 ? "-" : kPresets[p->preset].name);
    if (!strcmp(key, "groove")) {
        int g = play_g(val(p, "style"), val(p, "pattern"));
        return snprintf(buf, len, "%s", g >= 0 ? kPatterns[g].name : EMPTY_NAME);
    }
    int i = pidx(key);
    if (i < 0) return -1;
    if (!strcmp(key, "pattern")) return snprintf(buf, len, "%s", kCodes[p->value[i]]);
    return snprintf(buf, len, "%d", p->value[i]);
}

static midi_fx_api_v1_t g_api = {1, create_instance, destroy_instance, process_midi, tick, set_param, get_param};

extern "C" midi_fx_api_v1_t *move_midi_fx_init(const host_api_v1_t *host) {
    g_host = host;
    return &g_api;
}
