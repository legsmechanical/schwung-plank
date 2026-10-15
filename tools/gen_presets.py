"""CHONK PLAYER's built-in presets — the source of truth for src/dsp/presets.h.

    python3 tools/gen_presets.py

Each preset is a whole rig: the bassist (style and pattern), the bass (CHONK's
pickup, tone, brightness, thump — sent as overrides, never saved into CHONK)
and the amp (CHONK AMP, sent with the first note). Several presets per style
on different grooves, so a song can move between them.

CHONK AMP voices: 0 Clean, 1 Vintage, 2 Rock, 3 Grit, 4 Fuzz, 5 Sub
CHONK AMP cabs:   0 DI, 1 4x10, 2 2x10, 3 1x15, 4 Bassman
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
def amp(voice, gain=40, bass=55, mid=50, treble=50, blend=50, comp=40, cab=1, level=0):
    return dict(voice=voice, gain=gain, bass=bass, mid=mid, treble=treble, blend=blend, comp=comp, cab=cab, level=level)

# (name, style, pattern, bass, amp)
PRESETS = [
 ("Rock Solid",       "Root Rock",   "1A Root 8ths",       "pbass",  amp(2, 45, 55, 55, 50, 60, 45, 1)),
 ("Rock Walk-Up",     "Root Rock",   "4A Walk-Up",         "pbass",  amp(2, 45, 55, 55, 50, 60, 45, 1)),
 ("Rock Octaves",     "Root Rock",   "3A Driving Octaves", "bright", amp(2, 55, 50, 60, 55, 55, 50, 1)),
 ("Punk Downstrokes", "Punk",        "1A Downpicked 8ths", "bright", amp(3, 55, 50, 60, 60, 45, 50, 1)),
 ("Punk Stops",       "Punk",        "3A Stop Hits",       "bright", amp(3, 55, 50, 60, 60, 45, 50, 1)),
 ("Hardcore Rumble",  "Hardcore",    "1A 16th Downpicking","bright", amp(4, 55, 55, 55, 55, 50, 60, 1, -3)),
 ("Post-Punk Hook",   "Post-Punk",   "1A High Melody",     "bright", amp(1, 40, 40, 55, 70, 60, 50, 2)),
 ("Post-Punk Drive",  "Post-Punk",   "2A Driving 8ths",    "bright", amp(3, 45, 45, 60, 65, 50, 50, 2)),
 ("Motorik Engine",   "Motorik",     "1A Motorik 8ths",    "pbass",  amp(1, 35, 55, 55, 50, 60, 55, 1)),
 ("New Wave Pulse",   "New Wave",    "1A Muted 8ths",      "bright", amp(0, 25, 50, 50, 60, 60, 60, 2)),
 ("Goth Melody",      "Goth",        "1A High Melody",     "bright", amp(3, 40, 45, 60, 70, 55, 45, 2)),
 ("Indie Counter",    "Indie",       "2A Melodic Counter", "jazz",   amp(1, 30, 55, 50, 55, 60, 45, 2)),
 ("Garage Stomp",     "Garage",      "2A Stomp",           "pbass",  amp(3, 50, 55, 60, 55, 50, 40, 1)),
 ("Metal Gallop",     "Gallop",      "1A Gallop",          "bright", amp(3, 50, 50, 55, 65, 55, 55, 1)),
 ("Doom Crawl",       "Doom",        "2A Crawl",           "dark",   amp(4, 70, 65, 45, 40, 60, 40, 1)),
 ("Thrash Pedal",     "Thrash",      "1A 16th Pedal",      "bright", amp(3, 60, 50, 50, 65, 50, 60, 1)),
 ("Motown Walk",      "Motown",      "1A Syncopated Walk", "flat",   amp(1, 30, 60, 50, 35, 70, 45, 3)),
 ("Motown Two-Feel",  "Motown",      "2A Two-Feel",        "flat",   amp(1, 30, 60, 50, 35, 70, 45, 3)),
 ("Stax Pocket",      "Stax",        "1A Pocket",          "pbass",  amp(1, 35, 60, 50, 40, 65, 45, 3)),
 ("Funk on the One",  "Funk",        "1A On the One",      "jazz",   amp(0, 30, 60, 45, 60, 60, 55, 2)),
 ("Funk Slinky",      "Funk",        "4A Slinky",          "jazz",   amp(0, 30, 60, 45, 60, 60, 55, 2)),
 ("Slap Octaves",     "Slap",        "1A Thumb-Pop Octaves","slap",  amp(0, 25, 65, 35, 70, 60, 65, 4)),
 ("Slap Ghosts",      "Slap",        "3A Ghosted Groove",  "slap",   amp(0, 25, 65, 35, 70, 60, 65, 4)),
 ("Disco Octaves",    "Disco",       "1A Octaves",         "jazz",   amp(0, 25, 55, 50, 60, 60, 55, 2)),
 ("Chic Walk",        "Disco",       "3A Chic Walk",       "jazz",   amp(0, 25, 55, 50, 60, 60, 55, 2)),
 ("Afrobeat Ostinato","Afrobeat",    "1A Ostinato",        "pbass",  amp(1, 30, 60, 55, 45, 65, 45, 3)),
 ("Minneapolis Pump", "Minneapolis", "2A Octave Pump",     "bright", amp(3, 35, 60, 45, 60, 55, 60, 0)),
 ("One Drop",         "One Drop",    "1A One Drop Line",   "dark",   amp(5, 30, 70, 45, 30, 70, 45, 3)),
 ("Dub Pressure",     "Dub",         "1A Deep Line",       "dark",   amp(5, 35, 75, 40, 25, 75, 50, 3)),
 ("Ska Walk",         "Ska",         "1A Walking Ska",     "pbass",  amp(1, 30, 55, 55, 50, 60, 40, 3)),
 ("Blues Shuffle",    "Blues",       "1A Shuffle Walk",    "pbass",  amp(1, 40, 60, 55, 45, 60, 40, 3)),
 ("Country Two-Beat", "Country",     "1A Two-Beat",        "pbass",  amp(0, 25, 55, 50, 50, 60, 40, 3)),
 ("Upright Walk",     "Walking",     "1A Walking",         "dark",   amp(0, 20, 60, 50, 35, 65, 35, 0)),
 ("Bossa Nova",       "Bossa",       "1A Bossa",           "dark",   amp(0, 20, 60, 45, 35, 65, 35, 0)),
 ("Tumbao",           "Tumbao",      "1A Tumbao",          "pbass",  amp(0, 25, 60, 50, 40, 60, 40, 3)),
 ("House Off-beat",   "House",       "1A Off-beat",        "jazz",   amp(5, 30, 65, 45, 45, 65, 60, 0)),
 ("Hip-Hop Sub",      "Hip-Hop",     "1A Sub Hold",        "dark",   amp(5, 35, 80, 35, 25, 80, 55, 0)),
 ("Hip-Hop Slide",    "Hip-Hop",     "3A Slide Sub",       "dark",   amp(5, 35, 80, 35, 25, 80, 55, 0)),
]

here = os.path.dirname(os.path.abspath(__file__))
names = set()
rows = []
for name, style, pat, bass, a in PRESETS:
    assert len(name) <= 20 and name not in names, name
    names.add(name)
    st = {"v": 1, "sty": style, "pat": pat, "mode": 2}
    for k, v in BASS[bass].items(): st["b_" + k] = v
    for k, v in a.items(): st["a_" + k] = v
    rows.append((name, json.dumps(st, separators=(",", ":"))))

with open(os.path.join(here, "..", "src", "dsp", "presets.h"), "w") as f:
    f.write("/* Generated by tools/gen_presets.py — edit the table there, not here.\n")
    f.write(" * CHONK PLAYER's built-in presets: each is a PLAYER state (style, pattern,\n")
    f.write(" * and the bass b_* and amp a_* it sets). */\n")
    f.write("static const struct { const char *name; const char *state; } kPresets[] = {\n")
    for name, js in rows:
        f.write("    {%s, %s},\n" % (json.dumps(name), json.dumps(js)))
    f.write("};\n#define N_PRESETS ((int)(sizeof(kPresets) / sizeof(kPresets[0])))\n")
print("%d presets" % len(rows))
