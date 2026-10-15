"""Plank PLAYER's built-in presets — the source of truth for src/dsp/presets.h.

    python3 tools/gen_presets.py

Each preset is a whole rig: the bassist (style and pattern), the bass (Plank's
pickup, tone, brightness, thump — sent as overrides, never saved into Plank)
and the amp (Plank AMP, sent with the first note). Several presets per style
on different grooves, so a song can move between them.

Plank AMP voices and cabs by name (VOICE, CAB below); drive levels per voice in DRIVE.
"""
import json, os

# bass: pickup tone bright thump (0-100). amp: voice gain bass mid treble blend comp cab level
BASS = {
    "jazz":   dict(pickup=60, tone=60, bright=55, thump=50),   # bridge-ish, clear
    "pbass":  dict(pickup=40, tone=45, bright=45, thump=60),   # middle, round, thumpy
    "flat":   dict(pickup=35, tone=25, bright=25, thump=75),   # flatwounds under a foam mute
    "bright": dict(pickup=75, tone=80, bright=75, thump=40),   # bridge, roundwounds, pick attack
    "dark":   dict(pickup=20, tone=20, bright=20, thump=70),   # neck, tone rolled off
    "slap":   dict(pickup=55, tone=75, bright=85, thump=45),   # scooped, zingy
}
# Plank AMP's voices and how hard each is driven. Gain values per voice and
# drive level come from plank-amp/tools/voice_map (distortion against Gain:
# the same drive level is a different knob position on each voice).
VOICE = {"Clean": 0, "Vintage": 1, "SVT": 2, "SansAmp": 3, "Glass": 4, "Sub": 5}
DRIVE = {   # clean, warm, driven, heavy, filthy
    "Clean":   {"clean": 30, "warm": 70, "driven": 85, "heavy": 95, "filthy": 100},
    "Vintage": {"clean": 15, "warm": 40, "driven": 70, "heavy": 90, "filthy": 100},
    "SVT":     {"clean": 15, "warm": 45, "driven": 75, "heavy": 100, "filthy": 100},
    "SansAmp": {"clean": 0,  "warm": 30, "driven": 60, "heavy": 90, "filthy": 100},
    "Glass":   {"clean": 15, "warm": 35, "driven": 45, "heavy": 65, "filthy": 85},
    "Sub":     {"clean": 30, "warm": 70, "driven": 85, "heavy": 95, "filthy": 100},
}
# How far a tone intention moves each voice's knobs: the SVT's tone controls
# swing 25 dB end to end, Clean's a few — so the same "a bit more mid" is a
# small move on one and a large one on the other.
EQ_SCALE = {"Clean": 1.0, "Vintage": 1.0, "SVT": 0.35, "SansAmp": 0.7, "Glass": 0.6, "Sub": 1.0}
CAB = {"DI": 0, "8x10": 1, "4x10": 2, "1x15": 3}

def amp(voice, drive, bass=0, mid=0, treble=0, blend=50, comp=40, cab="8x10"):
    """bass/mid/treble: a tone intention, -20..+20 around flat."""
    k = EQ_SCALE[voice]
    eq = lambda x: int(round(max(0, min(100, 50 + x * k))))
    return dict(voice=VOICE[voice], gain=DRIVE[voice][drive], bass=eq(bass), mid=eq(mid), treble=eq(treble),
                blend=blend, comp=comp, cab=CAB[cab], level=0)

# Plank AMP's Room and Width, by style. A bass wants less room than a guitar
# (its lows stay dry in any case: the room is fed from 220 Hz up), and Width
# only where the bass is a voice of its own, as in post-punk and goth.
ROOM = {"Dub": 30, "One Drop": 25, "Doom": 25, "Goth": 30, "Post-Punk": 30, "Indie": 25,
        "Motown": 25, "Stax": 25, "Walking": 30, "Bossa": 25, "Tumbao": 25, "Blues": 25,
        "Country": 20, "Root Rock": 20, "Motorik": 20, "New Wave": 20, "Afrobeat": 20,
        "Garage": 20, "Ska": 20, "Punk": 15, "Hardcore": 12, "Gallop": 12, "Thrash": 12,
        "Funk": 15, "Slap": 15, "Disco": 15, "Minneapolis": 15, "House": 10, "Hip-Hop": 10}
WIDTH = {"Goth": 25, "Post-Punk": 20, "Dub": 15}

# (name, style, pattern, bass, amp)
PRESETS = [
 ("Rock Solid",       "Root Rock",   "1A Root 8ths",        "pbass",  amp("SVT", "warm", 5, 10, 0, 60, 45, "8x10")),
 ("Rock Walk-Up",     "Root Rock",   "4A Walk-Up",          "pbass",  amp("SVT", "warm", 5, 10, 0, 60, 45, "8x10")),
 ("Rock Octaves",     "Root Rock",   "3A Driving Octaves",  "bright", amp("SVT", "driven", 0, 10, 5, 55, 50, "8x10")),
 ("Punk Downstrokes", "Punk",        "1A Downpicked 8ths",  "bright", amp("SansAmp", "driven", 5, 5, 5, 50, 50, "8x10")),
 ("Punk Stops",       "Punk",        "3A Stop Hits",        "bright", amp("SansAmp", "driven", 5, 5, 5, 50, 50, "8x10")),
 ("Hardcore Rumble",  "Hardcore",    "1A 16th Downpicking", "bright", amp("Glass", "heavy", 5, 10, 0, 60, 60, "8x10")),
 ("Post-Punk Hook",   "Post-Punk",   "1A High Melody",      "bright", amp("SansAmp", "warm", -10, 5, 10, 55, 50, "4x10")),
 ("Post-Punk Drive",  "Post-Punk",   "2A Driving 8ths",     "bright", amp("SansAmp", "driven", -5, 10, 5, 50, 50, "4x10")),
 ("Motorik Engine",   "Motorik",     "1A Motorik 8ths",     "pbass",  amp("SVT", "warm", 5, 0, 0, 60, 55, "8x10")),
 ("New Wave Pulse",   "New Wave",    "1A Muted 8ths",       "bright", amp("Clean", "clean", -5, 0, 10, 60, 60, "4x10")),
 ("Goth Melody",      "Goth",        "1A High Melody",      "bright", amp("SansAmp", "warm", -10, 10, 10, 55, 45, "4x10")),
 ("Indie Counter",    "Indie",       "2A Melodic Counter",  "jazz",   amp("Vintage", "warm", 0, 5, 0, 60, 45, "4x10")),
 ("Garage Stomp",     "Garage",      "2A Stomp",            "pbass",  amp("SansAmp", "heavy", 5, 10, 0, 50, 40, "8x10")),
 ("Metal Gallop",     "Gallop",      "1A Gallop",           "bright", amp("Glass", "driven", 0, 10, 10, 60, 55, "8x10")),
 ("Doom Crawl",       "Doom",        "2A Crawl",            "dark",   amp("Glass", "filthy", 10, -5, -10, 70, 40, "8x10")),
 ("Thrash Pedal",     "Thrash",      "1A 16th Pedal",       "bright", amp("Glass", "heavy", 0, 5, 10, 55, 60, "8x10")),
 ("Motown Walk",      "Motown",      "1A Syncopated Walk",  "flat",   amp("Vintage", "clean", 10, 0, -15, 70, 45, "1x15")),
 ("Motown Two-Feel",  "Motown",      "2A Two-Feel",         "flat",   amp("Vintage", "clean", 10, 0, -15, 70, 45, "1x15")),
 ("Stax Pocket",      "Stax",        "1A Pocket",           "pbass",  amp("Vintage", "warm", 10, 0, -10, 65, 45, "1x15")),
 ("Funk on the One",  "Funk",        "1A On the One",       "jazz",   amp("Clean", "clean", 10, -5, 10, 60, 55, "4x10")),
 ("Funk Slinky",      "Funk",        "4A Slinky",           "jazz",   amp("Clean", "clean", 10, -5, 10, 60, 55, "4x10")),
 ("Slap Octaves",     "Slap",        "1A Thumb-Pop Octaves","slap",   amp("Clean", "clean", 15, -15, 20, 60, 65, "4x10")),
 ("Slap Ghosts",      "Slap",        "3A Ghosted Groove",   "slap",   amp("Clean", "clean", 15, -15, 20, 60, 65, "4x10")),
 ("Disco Octaves",    "Disco",       "1A Octaves",          "jazz",   amp("Clean", "clean", 5, 0, 10, 60, 55, "4x10")),
 ("Chic Walk",        "Disco",       "3A Chic Walk",        "jazz",   amp("Clean", "clean", 5, 0, 10, 60, 55, "4x10")),
 ("Afrobeat Ostinato","Afrobeat",    "1A Ostinato",         "pbass",  amp("Vintage", "warm", 10, 5, -5, 65, 45, "1x15")),
 ("Minneapolis Pump", "Minneapolis", "2A Octave Pump",      "bright", amp("SansAmp", "warm", 10, -5, 10, 55, 60, "DI")),
 ("One Drop",         "One Drop",    "1A One Drop Line",    "dark",   amp("Sub", "clean", 20, -5, -20, 70, 45, "1x15")),
 ("Dub Pressure",     "Dub",         "1A Deep Line",        "dark",   amp("Sub", "warm", 20, -10, -20, 75, 50, "1x15")),
 ("Ska Walk",         "Ska",         "1A Walking Ska",      "pbass",  amp("Vintage", "clean", 5, 5, 0, 60, 40, "1x15")),
 ("Blues Shuffle",    "Blues",       "1A Shuffle Walk",     "pbass",  amp("SVT", "warm", 10, 5, -5, 60, 40, "8x10")),
 ("Country Two-Beat", "Country",     "1A Two-Beat",         "pbass",  amp("Clean", "clean", 5, 0, 0, 60, 40, "1x15")),
 ("Upright Walk",     "Walking",     "1A Walking",          "dark",   amp("Vintage", "clean", 10, 0, -15, 65, 35, "DI")),
 ("Bossa Nova",       "Bossa",       "1A Bossa",            "dark",   amp("Vintage", "clean", 10, -5, -15, 65, 35, "DI")),
 ("Tumbao",           "Tumbao",      "1A Tumbao",           "pbass",  amp("Vintage", "clean", 10, 0, -5, 60, 40, "1x15")),
 ("House Off-beat",   "House",       "1A Off-beat",         "jazz",   amp("Sub", "clean", 15, -5, 0, 65, 60, "DI")),
 ("Hip-Hop Sub",      "Hip-Hop",     "1A Sub Hold",         "dark",   amp("Sub", "clean", 20, -10, -15, 80, 55, "DI")),
 ("Hip-Hop Slide",    "Hip-Hop",     "3A Slide Sub",        "dark",   amp("Sub", "clean", 20, -10, -15, 80, 55, "DI")),
]

# Each preset's Level, from rendering it (tools/level_presets.py writes
# tools/preset_levels.json): presets come out at about the same loudness.
_lv = os.path.join(os.path.dirname(os.path.abspath(__file__)), "preset_levels.json")
LEVELS = json.load(open(_lv)) if os.path.exists(_lv) else {}
PRESETS = [(n, st, pt, b, dict(a, level=LEVELS.get(n, 0))) for n, st, pt, b, a in PRESETS]

here = os.path.dirname(os.path.abspath(__file__))
names = set()
rows = []
for name, style, pat, bass, a in PRESETS:
    assert len(name) <= 20 and name not in names, name
    names.add(name)
    st = {"v": 1, "sty": style, "pat": pat, "mode": 2}
    for k, v in BASS[bass].items(): st["b_" + k] = v
    a = dict(a); a["width"] = WIDTH.get(style, 0); a["room"] = ROOM[style]
    for k, v in a.items(): st["a_" + k] = v
    rows.append((name, json.dumps(st, separators=(",", ":"))))

with open(os.path.join(here, "..", "src", "dsp", "presets.h"), "w") as f:
    f.write("/* Generated by tools/gen_presets.py — edit the table there, not here.\n")
    f.write(" * Plank PLAYER's built-in presets: each is a PLAYER state (style, pattern,\n")
    f.write(" * and the bass b_* and amp a_* it sets). */\n")
    f.write("static const struct { const char *name; const char *state; } kPresets[] = {\n")
    for name, js in rows:
        f.write("    {%s, %s},\n" % (json.dumps(name), json.dumps(js)))
    f.write("};\n#define N_PRESETS ((int)(sizeof(kPresets) / sizeof(kPresets[0])))\n")
print("%d presets" % len(rows))
