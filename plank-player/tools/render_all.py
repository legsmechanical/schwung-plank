"""Renders every pattern through CHONK over a progression and checks each
note sounded at its pitch (tools/analyze.py). Needs build/scenario and
../schwung-chonk/build/render_events.
    python3 tools/render_all.py [substring]"""
import re, subprocess, sys
src = open('src/dsp/patterns.h').read()
pats = re.findall(r'\{"([^"]+)",\s+"((?:[^"\\]|\\.)*)",\s+"([^"]+)",\s+(-?\d+)\}', src)
only = sys.argv[1] if len(sys.argv) > 1 else ''
tot = flagged = 0
worst = []
for name, steps, style, sw in pats:
    full = f"{style}: {name}"
    if only not in full: continue
    tag = re.sub(r'[^A-Za-z0-9]+', '_', full)
    ev, raw = f"build/all/{tag}.txt", f"build/all/{tag}.raw"
    subprocess.run(["./build/scenario", ev, full, "100", "8", "45,48,52", "41,45,48", "48,52,55", "43,47,50"], check=True)
    subprocess.run(["../schwung-chonk/build/render_events", ev, raw, "100"], check=True)
    out = subprocess.run(["python3", "tools/analyze.py", ev, raw], capture_output=True, text=True).stdout
    m = re.search(r'(\d+) notes, (\d+) flagged', out)
    n, f = int(m.group(1)), int(m.group(2))
    tot += n; flagged += f
    if f: worst.append((f, n, full, out.strip().splitlines()[:-1]))
print(len(pats), "patterns,", tot, "notes,", flagged, "flagged")
for w in sorted(worst, reverse=True):
    print(w[2], "%d/%d" % (w[0], w[1]))
    for l in w[3][:4]: print("   ", l.strip())
