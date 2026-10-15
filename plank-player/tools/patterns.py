"""CHONK PLAYER's pattern library — the source of truth for src/dsp/patterns.h.

    python3 tools/patterns.py        (writes src/dsp/patterns.h)

Each style has grooves (numbered) and variations of each (lettered): A the
main line, B busier, C sparser, D a break. Shown as "1A Root 8ths". Steps are
16ths, one or two bars, in CHONK PLAYER's token language (src/dsp/player.cpp):

  R r   the root, accent / weak               1-9   a chord degree: 1 root,
  L l   the fifth BELOW the root                      2 ninth, 3 third, 4 fourth,
  O o   the octave, accent / weak                     5 fifth, 6 sixth, 7 seventh,
  T t   slap: thumb on the root                       8 octave, 9 ninth up
  P p   slap: pop the octave                   a A   a chromatic approach to the
  x X   a dead note                                   next note, from below / above
  .     let it ring                            -     stop (a rest)

  modifiers, in front of a step and taking no time:
  ~ hammer from the note before   ^ slide from the note before   / slide in
  \\ fall off when let go          ' short   > accent   ? optional (weak)

Spaces are for reading and are removed. swing > 0 swings the off-16ths;
< 0 swings the off-eighths by -swing (66 = a triplet shuffle).
"""
import os

SH = -66   # a shuffle

# style -> [(groove name, [(letter, steps), ...], swing)]
LIB = {
 "Natural": [
  ("Root Pulse",  [("A", "R... r... R... r..."), ("B", "R.r. R.r. R.r. R.r."), ("C", "R... .... R... ...."), ("D", "R... .... R.-. R-R-")], 0),
  ("Root-Fifth",  [("A", "R... 5... R... 5..."), ("B", "R..r 5... R..r 5.a."), ("C", "R... .... 5... ....")], 0),
  ("Octave Walk", [("A", "R... 5... 8... 5..."), ("B", "R.5. 8.5. R.5. 8.a."), ("C", "R... .... 8... ....")], 0),
 ],
 "Root Rock": [
  ("Root 8ths",        [("A", "R.r. r.r. R.r. r.r."), ("B", "R.r. r.r. R.r. r.5."), ("C", "R... r.r. R... r.r."), ("D", "R.r. r.r. R.-. R-R-")], 0),
  ("Root-Fifth 8ths",  [("A", "R.r. 5.5. R.r. 5.5."), ("B", "R.r. 5.5. R.r. 5.a."), ("C", "R... 5... R... 5...")], 0),
  ("Driving Octaves",  [("A", "R.o. R.o. R.o. R.o."), ("B", "R.o. R.o. R.o. 5.o."), ("C", "R... O... R... O...")], 0),
  ("Walk-Up",          [("A", "R.r. r.r. R.r. r.r. R.r. r.r. 3.3. 5.a."), ("B", "R.r. r.r. R.r. 3.4. R.r. r.r. 5.6. 7.a."),
                        ("C", "R... .... R... .... R... .... 3... 5..."), ("D", "R.r. r.r. R.r. r.r. R.r. r.r. \\R... ....")], 0),
 ],
 "Punk": [
  ("Downpicked 8ths", [("A", "R.r. r.r. R.r. r.r."), ("B", "RrRr RrRr R.r. r.r."), ("C", "R.r. r.r. R.r. 5.5."), ("D", "R.r. r.r. R-R- R-R-")], 0),
  ("Root-Octave",     [("A", "R.r. O.o. R.r. O.o."), ("B", "R.r. O.o. R.r. 5.5."), ("C", "R... O... R... O...")], 0),
  ("Stop Hits",       [("A", "R-.. R-.. R-.. R.r."), ("B", "R-R- ..R- R-.. R.r."), ("C", "R--- .... R--- ....")], 0),
 ],
 "Hardcore": [
  ("16th Downpicking", [("A", "RrRr RrRr RrRr RrRr"), ("B", "RrRr RrRr RrRr 5555"), ("C", "R-Rr R-Rr R-Rr R-Rr"), ("D", "RrRr RrRr ---- ----")], 0),
  ("Half-time Mosh",   [("A", "R... ..R. ..R. ...."), ("B", "R..r R..r R..r R.rr"), ("C", "R... .... R... -...")], 0),
  ("Stop-Start",       [("A", "RrRr RrRr ---- ----"), ("B", "RrRr ---- RrRr ----"), ("C", "R--- R--- R--- RrRr")], 0),
 ],
 "Post-Punk": [
  ("High Melody",   [("A", "R.5. 8.5. 3.5. 8.7. R.5. 8.5. 3.2. R..."), ("B", "R.5. 8.5. 3.5. 8.7. 8.7. 5.3. 2.3. R.a."),
                     ("C", "R... 5... 8... 5... 3... .... 2... ....")], 0),
  ("Driving 8ths",  [("A", "R.r. R.r. 5.5. 3.3."), ("B", "R.r. R.r. 5.5. 3.a."), ("C", "R... R... 5... 3...")], 0),
  ("Disco-Punk",    [("A", "R... .O.. R.r. .O.."), ("B", "R..r .O.r R.r. .O.o"), ("C", "R... .... R... .O..")], 0),
 ],
 "Motorik": [
  ("Motorik 8ths", [("A", "R.r. r.r. R.r. r.r."), ("B", "R.r. r.r. R.r. 5.r."), ("C", "R.r. r.r. R.r. ----")], 0),
  ("Pulse 16ths",  [("A", "Rrrr Rrrr Rrrr Rrrr"), ("B", "Rrrr Rrrr Rrrr 5555"), ("C", "R.rr R.rr R.rr R.rr")], 0),
 ],
 "New Wave": [
  ("Muted 8ths",       [("A", "R.r. r.r. R.r. r.r."), ("B", "R.r. r.r. R.r. 5.a."), ("C", "R... r.r. R... r.r."), ("D", "R.r. r.r. R-.. R---")], 0),
  ("Octave Bounce",    [("A", "R.o. R.o. 5.o. 5.o."), ("B", "R.o. R.o. 5.o. 3.o."), ("C", "R... O... R... O...")], 0),
  ("Syncopated",       [("A", "R..r ..r. R..r ..5."), ("B", "R..r ..rr R..r .5a."), ("C", "R... ..r. R... ....")], 0),
 ],
 "Goth": [
  ("High Melody",  [("A", "R... 5... 8... 7... 6... 5... 3... 2..."), ("B", "R.5. 8.5. 7.5. 8.7. 6.5. 3.5. 2.3. 5.a."),
                    ("C", "R... .... 8... .... 6... .... 5... ....")], 0),
  ("Driving 8ths", [("A", "R.r. R.r. 5.5. 3.3."), ("B", "R.r. R.r. 5.5. 3.a."), ("C", "R... R... 5... 3...")], 0),
  ("Tribal",       [("A", "R..R ..R. R..R ..R."), ("B", "R..R ..R. R..R .5a."), ("C", "R... ..R. .... ....")], 0),
 ],
 "Indie": [
  ("Eighths",          [("A", "R.r. r.r. 5.r. r.r."), ("B", "R.r. r.r. 5.r. 3.a."), ("C", "R... .... 5... ....")], 0),
  ("Melodic Counter",  [("A", "R... 3.5. 8... 5.3. 2... 3.5. R... ...."), ("B", "R..3 .5.8 ..5. 3.2. R..3 .5.6 5... 3.a."),
                        ("C", "R... .... 5... .... 3... .... R... ....")], 0),
  ("Dance-Punk",       [("A", "R.O. R.O. R.O. R.O."), ("B", "R.Oo R.O. R.Oo 5.O."), ("C", "R... O... R... O...")], 0),
 ],
 "Garage": [
  ("Root 8ths",  [("A", "R.r. r.r. R.r. r.r."), ("B", "R.r. r.r. R.r. 5.a."), ("C", "R... R... R... R...")], 0),
  ("Stomp",      [("A", "R..r R..r R..r R..r"), ("B", "R..r R..r R..r 5.a."), ("C", "R... R... R... R...")], SH),
  ("Riff",       [("A", "R.R. 3.4. 5.5. 4.3."), ("B", "R.R. 3.4. 5.5. 6.a."), ("C", "R... 3... 5... ....")], 0),
 ],
 "Gallop": [
  ("Gallop",          [("A", "R.rr R.rr R.rr R.rr"), ("B", "R.rr R.rr R.rr 5.?5?5"), ("C", "R... R.rr R... R.rr"), ("D", "R.rr R.rr R-R- R---")], 0),
  ("Reverse Gallop",  [("A", "RrR. RrR. RrR. RrR."), ("B", "RrR. RrR. RrR. 5?55."), ("C", "RrR. .... RrR. ....")], 0),
  ("Melodic Gallop",  [("A", "R.rr R.rr 5.?5?5 3.?3?3"), ("B", "R.rr 3.?3?3 5.?5?5 8.?8?8"), ("C", "R.rr R... 5.?5?5 5...")], 0),
 ],
 "Doom": [
  ("Slow Riff",     [("A", "R... .... ..r. ^5... 4... .... 3... ...."), ("B", "R... ..r. ..r. ^5... 4... ^3... 2... a..."),
                     ("C", "R... .... .... .... ^5... .... .... ....")], 0),
  ("Crawl",         [("A", "R... .... .... .... R... .... \\5... ...."), ("B", "R... .... ..r. .... R... .... ^4... ^3..."),
                     ("C", "R... .... .... .... .... .... .... ....")], 0),
 ],
 "Thrash": [
  ("16th Pedal", [("A", "RrRr RrRr RrRr RrRr"), ("B", "RrRr RrRr RrRr 5r3r"), ("C", "R-Rr R-Rr R-Rr R-Rr"), ("D", "RrRr RrRr R--- R---")], 0),
  ("Gallop",     [("A", "R.rr R.rr R.rr R.rr"), ("B", "R.rr R.rr 5.55 4.44"), ("C", "R.rr R... R.rr R...")], 0),
  ("Stop-Start", [("A", "RrRr R--- RrRr R---"), ("B", "RrRr R-R- RrRr R-RR"), ("C", "R--- R--- R--- RrRr")], 0),
 ],
 "Motown": [
  ("Syncopated Walk", [("A", "R..r .5.6 8..5 .3.a"), ("B", "R.xr .5x6 8..5 x3.a"), ("C", "R... .5.. 8... 5..."), ("D", "R..r .5.6 8.-- ----")], 0),
  ("Two-Feel",        [("A", "R... ..5. R... ..5."), ("B", "R..a 5..a R..5 3.a."), ("C", "R... .... 5... ....")], 0),
  ("Eighth Drive",    [("A", "R.r. R.r. R.r. R.r."), ("B", "R.r. 5.5. 6.6. 5.a."), ("C", "R... R... R... R...")], 0),
 ],
 "Stax": [
  ("Pocket",       [("A", "R..r ..5. R..r ..a."), ("B", "R..r .x5. R..r 5.a."), ("C", "R... ..5. R... ....")], 0),
  ("Blues Walk",   [("A", "R... 3... 5... 6... 7... 6... 5... 3..."), ("B", "R..R 3..3 5..5 6..6 7..7 6..6 5..5 3.a."),
                    ("C", "R... .... 5... .... 7... .... 5... ....")], 0),
 ],
 "Funk": [
  ("On the One",       [("A", "R..x x.Rx .x5. x8x."), ("B", "R.xr x.Rx 7x5. x8xa"), ("C", "R... ..R. .... 8..."), ("D", "R..x x.Rx --.. ----")], 0),
  ("16th Octaves",     [("A", "R.o. .o.R .o.. o.7."), ("B", "R.oo .oxR .o.x o.7a"), ("C", "R... .O.. R... .O..")], 0),
  ("Syncopated Ghosts", [("A", "R.xx R.x5 .xR. x7x5"), ("B", "Rxxx R.x5 xxR. x7~8x"), ("C", "R... R... .... 7...")], 0),
  ("Slinky",           [("A", "R... ..^5. .7.8 .\\5.."), ("B", "R..x ..^5. x7.8 x\\5.x"), ("C", "R... .... .... .5..")], 0),
 ],
 "Slap": [
  ("Thumb-Pop Octaves", [("A", "T.P. t.P. T.P. t.Pt"), ("B", "TxPx TxPx T.Px tPxp"), ("C", "T... P... T... P..."), ("D", "T.P. T.P. T--- ----")], 0),
  ("Thumb Runs",        [("A", "T.tt P.T. t.T. P.tP"), ("B", "T.tt PxT. t.T. PxtP"), ("C", "T... P.T. .... P...")], 0),
  ("Ghosted Groove",    [("A", "T.xt xPx. T.xt xPxP"), ("B", "TxxT xPxt TxxT xPxP"), ("C", "T... xP.. T... xP..")], 0),
 ],
 "Disco": [
  ("Octaves",            [("A", "R.O. R.O. R.O. R.O."), ("B", "R.O. R.O. R.O. 5.O."), ("C", "R... O... R... O..."), ("D", "R.O. R.O. R.-. R-R-")], 0),
  ("Synco Octaves",      [("A", "R.OR .OR. O.R. O.Oo"), ("B", "R.OR .OR. O.R. 5.7a"), ("C", "R... .O.. R... .O..")], 0),
  ("Chic Walk",          [("A", "R.rr .r.R ..5. 6.7."), ("B", "R.rr .x.R .x5. 6.7a"), ("C", "R... ...R .... 5...")], 0),
 ],
 "Afrobeat": [
  ("Ostinato", [("A", "R..5 ..R. 7..5 .R.. R..5 ..R. 4..3 .2.."), ("B", "R..5 .xR. 7..5 xR.x R..5 .xR. 4..3 x2.a"),
                ("C", "R... ..R. .... .R.. R... ..R. .... ....")], 0),
  ("Sparse",   [("A", "R... ..5. .R.. 7..."), ("B", "R..x ..5. .R.x 7.a."), ("C", "R... .... .R.. ....")], 0),
 ],
 "Minneapolis": [
  ("16th Synth Line", [("A", "RrRr .rR. RrRr .r5."), ("B", "RrRr .rR. RrRr .57a"), ("C", "R.r. ..R. R.r. ..5.")], 0),
  ("Octave Pump",     [("A", "R.Oo R.Oo R.Oo R.Oo"), ("B", "R.Oo R.Oo R.Oo 5.7."), ("C", "R... O... R... O...")], 0),
  ("Stabs",           [("A", "R-.. ..R- .R-. R-.."), ("B", "R-.R -.R- .R-. R-5-"), ("C", "R--- .... R--- ....")], 0),
 ],
 "One Drop": [
  ("One Drop Line", [("A", ".... R..R 5... 3... .... R..5 6... 5..."), ("B", ".... R.RR 5..3 .3.. .... R..5 6..5 3.a."),
                     ("C", ".... R... 5... .... .... R... 5... ....")], 0),
  ("Steppers",      [("A", "R.R. R.R. R.R. R.R."), ("B", "R.R. R.R. 5.5. 3.3."), ("C", "R... R... R... R...")], 0),
 ],
 "Dub": [
  ("Deep Line",  [("A", "R... ..R. ..5. .... 3... ..R. .... ...."), ("B", "R... ..R. ..5. ..3. R... ..R. .... ..a."),
                  ("C", "R... .... .... .... R... .... .... ....")], 0),
  ("Half-time",  [("A", "R... .... ..R. ...."), ("B", "R... .... ..R. ..5."), ("C", "R... .... .... ....")], 0),
  ("Echo Hits",  [("A", "R..R ..R. .... ...."), ("B", "R..R ..R. .... ..^5."), ("C", "R... .... .... ....")], 0),
 ],
 "Ska": [
  ("Walking Ska", [("A", "R... 3... 5... 6..."), ("B", "R.r. 3.3. 5.5. 6.a."), ("C", "R... .... 5... ....")], 0),
  ("Rocksteady",  [("A", "R... ..r. 5... ..r."), ("B", "R..r ..r. 5..5 ..a."), ("C", "R... .... 5... ....")], 0),
 ],
 "Blues": [
  ("Shuffle Walk", [("A", "R.3. 5.6. 7.6. 5.3."), ("B", "R.3. 5.6. 8.7. 6.a."), ("C", "R... 5... 6... 5..."), ("D", "R.3. 5.6. R-.. ----")], SH),
  ("Boogie",       [("A", "R.R. 5.5. 6.6. 5.5."), ("B", "R.R. 5.5. 6.6. 7.a."), ("C", "R... 5... 6... 5...")], SH),
  ("Slow Blues",   [("A", "R... ..r. 5... ..a."), ("B", "R..r ..r. 5..5 6.a."), ("C", "R... .... 5... ....")], SH),
 ],
 "Country": [
  ("Two-Beat",    [("A", "R... .... L... ...."), ("B", "R... .... L... a..."), ("C", "R... .... .... ....")], 0),
  ("Train Beat",  [("A", "R.r. L.l. R.r. L.l."), ("B", "R.r. L.l. R.r. 3.a."), ("C", "R... L... R... L...")], 0),
  ("Walk-Down",   [("A", "R... .... L... .... R... 7... 6... 5..."), ("B", "R... .... L... a... R... 7... 6... a..."),
                   ("C", "R... .... L... .... R... .... L... ....")], 0),
 ],
 "Walking": [
  ("Walking",   [("A", "R... 3... 5... a... 8... 5... 3... a..."), ("B", "R... 2... 3... 5... 6... 5... 3... a..."),
                 ("C", "R... .... 5... .... R... .... 5... a..."), ("D", "R... 3... 5... 6... 8... 7... 5... a...")], SH),
  ("Two Feel",  [("A", "R... .... L... ...."), ("B", "R... .... L... a..."), ("C", "R... .... .... ....")], SH),
 ],
 "Bossa": [
  ("Bossa",   [("A", "R... ..L. .... ..L. R... ..L. .... ..a."), ("B", "R... ..L. ..L. ..R. R... ..L. ..5. ..a."),
               ("C", "R... .... L... .... R... .... L... ....")], 0),
  ("Samba",   [("A", "R..L R..L R..L R..L"), ("B", "R..L R..L R..L 5..a"), ("C", "R... L... R... L...")], 0),
 ],
 "Tumbao": [
  ("Tumbao",      [("A", ".... ..L. .... R..."), ("B", ".... ..L. ..R. R..."), ("C", ".... ..L. .... ....")], 0),
  ("Anticipated", [("A", "R... ..5. .... ..R."), ("B", "R..5 ..5. ..R. ..R."), ("C", "R... .... .... ..R.")], 0),
 ],
 "House": [
  ("Off-beat",       [("A", "..R. ..R. ..R. ..R."), ("B", "..R. ..R. ..Ro ..R."), ("C", "..R. .... ..R. ...."), ("D", "..R. ..R. ---- ----")], 0),
  ("Octave Pump",    [("A", "R.O. R.O. R.O. R.O."), ("B", "R.Oo R.O. R.Oo R.O."), ("C", "R... O... R... O...")], 0),
  ("Syncopated",     [("A", "R..R ..R. .R.. R.R."), ("B", "R..R ..R. .R.5 R.7."), ("C", "R... ..R. .... ....")], 0),
 ],
 "Hip-Hop": [
  ("Sub Hold",   [("A", "R... .... .... .... ..R. .... 5... ...."), ("B", "R... .... ..R. .... ..R. .... ^5... ..a."),
                  ("C", "R... .... .... .... .... .... .... ....")], 0),
  ("Bounce",     [("A", "R..R ..R. .... R..."), ("B", "R..R ..R. ..R. R.5."), ("C", "R... ..R. .... ....")], 0),
  ("Slide Sub",  [("A", "R... .... ^8... ...."), ("B", "R... ..R. ^8... ^5..."), ("C", "R... .... .... ^8...")], 0),
 ],
}

def c(s): return '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'
STEPS = set("RrLlOoTtPpxXaA123456789.-")
MODS = set("~^/\\'>?")
out, names = [], set()
for style, grooves in LIB.items():
    for g, (gname, vars_, swing) in enumerate(grooves, 1):
        assert g <= 4, (style, gname)
        letters = [l for l, _ in vars_]
        assert letters[0] == "A", (style, gname)
        for letter, steps in vars_:
            st = steps.replace(" ", "")
            toks = [ch for ch in st if ch not in MODS]
            assert len(toks) in (16, 32), (style, gname, letter, len(toks))
            assert set(st) <= STEPS | MODS, (style, gname, letter, set(st) - STEPS - MODS)
            assert any(t not in ".-" for t in toks), (style, gname, letter)
            assert st[-1] not in MODS, (style, gname, letter, "a modifier needs a step after it")
            for i, ch in enumerate(st):           # a modifier modifies a NOTE
                if ch in MODS:
                    j = i + 1
                    while st[j] in MODS: j += 1
                    assert st[j] not in ".-", (style, gname, letter, "modifier on", st[j])
            name = "%d%s %s" % (g, letter, gname)
            assert len(name) <= 20, (style, name, "too long for the screen")
            assert (style, name) not in names; names.add((style, name))
            out.append((name, st, style, swing))

counts = {}
for _, _, style, _ in out: counts[style] = counts.get(style, 0) + 1

here = os.path.dirname(os.path.abspath(__file__))
with open(os.path.join(here, "..", "src", "dsp", "patterns.h"), "w") as f:
    f.write("/* Generated by tools/patterns.py — edit the library there, not here. */\n")
    f.write("static const pattern_t kPatterns[] = {\n")
    for name, st, style, swing in out:
        f.write("    {%-26s %-46s %-16s %4d},\n" % (c(name) + ",", c(st) + ",", c(style) + ",", swing))
    f.write("};\n")
print("%d patterns, %d styles; most in one style: %d (%s)" % (len(out), len(counts), max(counts.values()), max(counts, key=counts.get)))
