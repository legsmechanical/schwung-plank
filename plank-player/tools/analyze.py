"""Checks a render against its events: every plucked note-on should sound, at
its pitch. usage: analyze.py events.txt render.raw"""
import sys, numpy as np
ev = [tuple(map(int, l.split())) for l in open(sys.argv[1])]
x = np.fromfile(sys.argv[2], dtype=np.int16).astype(np.float64) / 32768
SR = 44100
def f0(seg):
    seg = seg - seg.mean()
    if np.sqrt((seg**2).mean()) < 1e-3: return 0
    c = np.correlate(seg, seg, 'full')[len(seg)-1:]
    lo, hi = SR // 400, SR // 25
    lag = lo + np.argmax(c[lo:hi])
    # prefer the shortest lag within 90% of the best (avoid octave errors)
    for L in range(lo, hi):
        if c[L] > 0.9 * c[lag] and c[L] >= c[L-1] and c[L] >= c[L+1]: lag = L; break
    return SR / lag
pend = {}
bad = 0; n = 0
for i, (fr, s, a, b) in enumerate(ev):
    st = s & 0xF0
    if st == 0xB0: pend[a] = b; continue
    if st != 0x90 or b == 0: continue
    n += 1
    leg = pend.get(28, 0); ghost = pend.get(31, 0)
    pend.pop(28, None); pend.pop(31, None); pend.pop(34, None); pend.pop(35, None)
    nxt = next((e[0] for e in ev[i+1:] if (e[1] & 0xF0) == 0x90 and e[3] > 0), fr + SR)
    start = fr + (SR * 250 // 1000 if leg else 441)   # a slide is measured once it has arrived
    seg = x[start: min(start + 4096, nxt)]
    want = 440 * 2 ** ((a - 24 - 69) / 12)
    pk = np.abs(x[fr: fr + 2205]).max() if fr + 2205 < len(x) else 0
    got = f0(seg) if len(seg) > 2000 and not ghost else 0
    cents = 1200 * np.log2(got / want) if got else None
    flag = ''
    if pk < 0.01 and not ghost: flag += ' QUIET'
    ratio = got / want if got else 0
    harmonic = ratio > 1.5 and abs(ratio - round(ratio)) < 0.04   # caught a harmonic, not the note
    if cents is not None and not harmonic and abs(((cents + 600) % 1200) - 600) > 60: flag += ' PITCH'
    if flag: bad += 1
    if flag or '-v' in sys.argv:
        print('%6.2fs note %d vel %d leg %d ghost %d peak %.3f f0 %.1f want %.1f%s' % (fr / SR, a, b, leg, ghost, pk, got, want, flag))
print('%d notes, %d flagged' % (n, bad))
