"""Renders every built-in preset through PLANK PLAYER -> PLANK -> PLANK AMP
over Am F C G (a bar each), grouped into a few WAVs, with an index of
where each starts: build/audition/AUDITION.md. Needs build/scenario,
../plank/build/render_events and ../plank-amp/build/render_events."""
import json, os, re, subprocess, wave
import numpy as np
here = os.path.dirname(os.path.abspath(__file__))
os.chdir(os.path.join(here, ".."))
src = open("src/dsp/presets.h").read()
presets = [(m.group(1), json.loads(json.loads('"' + m.group(2) + '"'))) for m in re.finditer(r'\{"([^"]+)", "((?:[^"\\]|\\.)*)"\}', src)]
TEMPO = {"Punk": 165, "Hardcore": 180, "Thrash": 170, "Gallop": 150, "Doom": 68, "Dub": 75, "One Drop": 76,
         "Hip-Hop": 88, "House": 122, "Disco": 116, "Walking": 132, "Bossa": 128, "Tumbao": 100, "Motorik": 132,
         "Blues": 96, "Country": 120, "Ska": 140, "Minneapolis": 112, "Afrobeat": 108, "Slap": 100, "Funk": 100}
GROUPS = [("1 Rock, punk, post-punk, metal", ["Root Rock", "Punk", "Hardcore", "Post-Punk", "Motorik", "New Wave", "Goth", "Indie", "Garage", "Gallop", "Doom", "Thrash"]),
          ("2 Soul, funk, slap, disco", ["Motown", "Stax", "Funk", "Slap", "Disco", "Afrobeat", "Minneapolis"]),
          ("3 Reggae, roots, jazz, latin", ["One Drop", "Dub", "Ska", "Blues", "Country", "Walking", "Bossa", "Tumbao"]),
          ("4 Electronic", ["House", "Hip-Hop"])]
os.makedirs("build/audition", exist_ok=True)
md = ["# PLANK suite audition", "", "Each preset plays Am F C G, a bar each: PLANK PLAYER -> PLANK -> PLANK AMP.", ""]
for title, styles in GROUPS:
    pcm = []; t = 0.0; levels = levels if "levels" in dir() else []
    md += ["## " + title, "", "| at | preset | style, pattern | amp | tempo |", "|---|---|---|---|---|"]
    for name, st in presets:
        if st["sty"] not in styles: continue
        bpm = TEMPO.get(st["sty"], 100)
        ev, raw, wav = "build/audition/ev.txt", "build/audition/x.raw", "build/audition/x.wav"
        subprocess.run(["./build/scenario", ev, "preset:" + name, str(bpm), "4", "45,48,52", "41,45,48", "48,52,55", "43,47,50"], check=True)
        subprocess.run(["../plank/build/render_events", ev, raw, str(bpm)], check=True)
        subprocess.run(["../plank-amp/build/render_events", ev, raw, wav], check=True)
        w = wave.open(wav); x = np.frombuffer(w.readframes(w.getnframes()), dtype=np.int16).reshape(-1, 2); w.close()
        x = x[: int((4 * 4 * 60 / bpm + 1.0) * 44100)]
        r = 10 * np.log10((x.astype(float) ** 2).mean() / 32768 ** 2); pk = 20 * np.log10(np.abs(x).max() / 32768)
        levels.append((name, r, pk))
        VOICES = ["Clean", "Vintage", "SVT", "SansAmp", "Glass", "Sub"]; CABS = ["DI", "8x10", "4x10", "1x15"]
        ampdesc = "%s, Gain %d, %s" % (VOICES[st["a_voice"]], st["a_gain"], CABS[st["a_cab"]])
        md.append("| %d:%04.1f | %s | %s %s | %s | %d |" % (t // 60, t % 60, name, st["sty"], st["pat"], ampdesc, bpm))
        pcm.append(x); pcm.append(np.zeros((22050, 2), dtype=np.int16)); t += (len(x) + 22050) / 44100
    out = "build/audition/%s_%s.wav" % (title.split()[0], "_".join(title.split()[1:]).replace(",", ""))
    w = wave.open(out, "wb"); w.setnchannels(2); w.setsampwidth(2); w.setframerate(44100); w.writeframes(np.concatenate(pcm).tobytes()); w.close()
    md += ["", "`%s` — %.0f s" % (os.path.basename(out), t), ""]
for f in ("ev.txt", "x.raw", "x.wav"): os.remove("build/audition/" + f)
open("build/audition/AUDITION.md", "w").write("\n".join(md) + "\n")
print("\n".join(md))
for n, r, pk in levels: print("%-20s rms %6.1f  peak %6.1f dBFS" % (n, r, pk))
