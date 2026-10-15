"""Renders every built-in preset through PLANK PLAYER -> PLANK -> PLANK AMP and
writes tools/preset_levels.json: the amp Level (dB) that brings each to the
same loudness, keeping 1.5 dB of headroom. Loudness is how loud the NOTES are (the 90th percentile of
50 ms RMS windows), so a sparse groove is not mistaken for a quiet sound.
    python3 tools/level_presets.py && python3 tools/gen_presets.py"""
import json, os, re, subprocess, wave
import numpy as np
here = os.path.dirname(os.path.abspath(__file__)); os.chdir(os.path.join(here, ".."))
TARGET = -15.0
def presets():
    src = open("src/dsp/presets.h").read()
    return [(m.group(1), json.loads(json.loads('"' + m.group(2) + '"'))) for m in re.finditer(r'\{"([^"]+)", "((?:[^"\\]|\\.)*)"\}', src)]
def loudness(name):
    ev, raw, wav = "build/lv_ev.txt", "build/lv.raw", "build/lv.wav"
    subprocess.run(["./build/scenario", ev, "preset:" + name, "100", "4", "45,48,52", "41,45,48", "48,52,55", "43,47,50"], check=True)
    subprocess.run(["../plank/build/render_events", ev, raw, "100"], check=True)
    subprocess.run(["../plank-amp/build/render_events", ev, raw, wav], check=True)
    w = wave.open(wav); x = np.frombuffer(w.readframes(w.getnframes()), dtype=np.int16)[::2].astype(float) / 32768; w.close()
    x = x[: int(9.6 * 44100)]
    n = 2205; win = np.sqrt([np.mean(x[i:i + n] ** 2) for i in range(0, len(x) - n, n)])
    return 20 * np.log10(np.percentile(win, 90) + 1e-9), 20 * np.log10(np.abs(x).max() + 1e-9)
if __name__ == "__main__":
    os.makedirs("build", exist_ok=True)
    # the presets are compiled into the scenario tool: rebuild it from presets.h as it is now
    subprocess.run(["c++", "-std=c++17", "-O2", "-D_GNU_SOURCE", "-Isrc/dsp", "tools/scenario.cpp", "-o", "build/scenario", "-lm", "-ldl"], check=True)
    out = {}
    for name, st in presets():
        cur = st.get("a_level", 0)
        l, pk = loudness(name)
        # ... but never closer than 1.5 dB to full scale (a slap's pops peak hard)
        new = int(min(round(cur + TARGET - l), cur + (-1.5 - pk) // 1))
        new = max(-24, min(12, new))
        out[name] = new
        print("%-20s %-8s loud %6.1f  peak %6.1f  level %+d -> %+d" % (name, st["sty"], l, pk, cur, new))
    json.dump(out, open("tools/preset_levels.json", "w"), indent=1)
