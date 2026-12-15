"""On-device check of the Plank suite (Plank + Plank PLAYER + Plank AMP) in a
real stock-Schwung chain, through the schwung test bus. Uses SLOT 0: whatever
synth is there is saved (module + state, to a file on the device), the slot is
emptied for the test, and the synth is put back and its state compared after.

    ssh ableton@move.local 'SCHWUNG_TEST_PORT=47779 nohup setsid \\
        /data/UserData/schwung/bin/schwung-testd > /data/UserData/testd.log 2>&1 < /dev/null &'
    ssh -f -N -L 47779:127.0.0.1:47779 ableton@move.local
    SCHWUNG_TEST_PORT=47779 PYTHONPATH=<schwung>/tools/pytest-schwung/src python3 tests/device_check.py

Notes reach the synth on CABLE 2, channel 1. Slot 0 must receive on channel 1
and have no MIDI or audio effects in it (the check refuses otherwise).
"""
import re, subprocess, sys, time
from schwung_bus.client import SchwungBus

fails = 0
def check(ok, what):
    global fails
    print(("ok    " if ok else "FAIL  ") + what, flush=True)
    if not ok: fails += 1

def rd(bus, key, tries=8):
    for _ in range(tries):
        try: return bus.get_param(key, overtake=False).strip()
        except Exception: bus.wait_frame(4)
    return None

def put(bus, key, val):
    for _ in range(5):
        try: bus.set_param(key, val, overtake=False); return
        except Exception: bus.wait_frame(4)
    raise RuntimeError("could not set " + key)

def note(bus, n, on, vel=100):
    bus.inject_midi(bytes([0x29, 0x90, n, vel]) if on else bytes([0x28, 0x80, n, 0]))
    bus.wait_frame(3)

def ssh(cmd):
    return subprocess.run(["ssh", "-o", "BatchMode=yes", "ableton@move.local", cmd],
                          capture_output=True, text=True, stdin=subprocess.DEVNULL).stdout

def slot0_synth_us(seconds):
    time.sleep(seconds)
    log = ssh("tail -n 4000 /data/UserData/schwung/debug.log | grep 'Slot synth max' | tail -n 3")
    return [int(m) for m in re.findall(r"Slot synth max\(us\): s0=(\d+)", log)]

def wait_for(bus, key, pred, frames=60):
    v = None
    for _ in range(frames):
        bus.wait_frame(5)
        v = rd(bus, key, tries=1)
        if v is not None and pred(v): return v
    return v

SAVE = "/data/UserData/plank_check_slot0.json"

def near(v, want, tol=0.6):
    """A 0-100 setting sent as a 0-127 CC comes back as 40.157, not 40."""
    try: return abs(float(v) - want) <= tol
    except (TypeError, ValueError): return False

with SchwungBus() as bus:
    if rd(bus, "midi_fx_count") not in ("0", None) or rd(bus, "fx1_module") not in ("", None) or rd(bus, "fx2_module") not in ("", None):
        print("slot 0 has effects in it — refusing to touch it"); sys.exit(2)
    if rd(bus, "slot:receive_channel") != "1":
        print("slot 0 does not receive on channel 1"); sys.exit(2)
    was = rd(bus, "synth_module") or ""
    if was:
        bus.dump_param_to_file("synth:state", SAVE, overtake=False)
        before = ssh("md5sum < %s" % SAVE).split()[0]
        print("      slot 0 had %s; its state saved to %s (md5 %s)" % (was, SAVE, before))
    try:
        put(bus, "synth:module", "")
        bus.wait_frame(30)

        # ---- Plank alone ----
        put(bus, "synth:module", "plank")
        hier = wait_for(bus, "synth:ui_hierarchy", lambda v: "Plank" in v)
        check(bool(hier and "Plank" in hier), "Plank loads into a stock slot and serves its pages")
        # The stock host never unloads a synth's library: a Plank loaded
        # before an install keeps running the OLD code until the host restarts.
        rx = rd(bus, "synth:rx_debug")
        if rx is None:
            print("\nPLANK on the device is an older build still loaded in the host (no rx_debug).\n"
                  "Restart the host, then run this again."); raise SystemExit(3)
        note(bus, 52, True, 110); bus.wait_frame(20)
        us = slot0_synth_us(6)
        print("      slot 0 synth peak per block, a note ringing: %s us" % us)
        check(bool(us) and max(us) < 600, "one string stays well inside the block budget on the device")
        note(bus, 52, False); bus.wait_frame(20)
        put(bus, "synth:ring", "0"); put(bus, "synth:tone", "50"); bus.wait_frame(10)
        # Brightness (CC 116), not Tone (CC 105): stock's chain takes CCs 102-109
        # from OUTSIDE the slot as absolute knob automation before the MIDI FX and
        # the synth (chain_midi.c, "consumed even if unmapped"). PLAYER's own
        # 102-109 come after that and do arrive (Style Sound below proves 105).
        put(bus, "synth:bright", "50"); bus.wait_frame(10)
        bus.inject_midi(bytes([0x2B, 0xB0, 116, 127])); bus.wait_frame(10)
        check(near(rd(bus, "synth:bright"), 100), "a protocol CC on cable 2 overrides a setting (Brightness reads %s)" % rd(bus, "synth:bright"))
        bus.inject_midi(bytes([0x2B, 0xB0, 119, 0])); bus.wait_frame(10)
        check(near(rd(bus, "synth:bright"), 50), "... and CC 119 hands it back (%s)" % rd(bus, "synth:bright"))
        check(rd(bus, "synth:ring") == "0.000", "a setting can be written and read back")

        # ---- Plank PLAYER in front ----
        put(bus, "midi_fx1:module", "plank-player")
        ok = wait_for(bus, "midi_fx_count", lambda v: v == "1") == "1"
        check(ok, "Plank PLAYER loads as the slot's MIDI effect")
        put(bus, "midi_fx1:mode", "Pattern"); put(bus, "midi_fx1:style", "Dub"); bus.wait_frame(20)
        check(rd(bus, "midi_fx1:pattern") == "1A" and rd(bus, "midi_fx1:groove") == "1A Deep Line", "Style Dub brings its first pattern (1A, Groove 1A Deep Line)")
        bus.wait_frame(20)
        check(near(rd(bus, "synth:ring"), 40), "the style's feel reaches Plank as an override (Ring reads %s, what plays)" % rd(bus, "synth:ring"))
        put(bus, "midi_fx1:style", "Root Rock"); bus.wait_frame(20)
        for n in (52, 56, 59): note(bus, n, True)
        bus.wait_frame(120)               # ~2 s of the line; Plank has no gate readout, the ear checks it
        check(rd(bus, "synth:style") == "2", "Root Rock: Plank is told to use a pick (Style reads Pick)")
        for n in (52, 56, 59): note(bus, n, False)
        bus.wait_frame(40)

        put(bus, "midi_fx1:mode", "Shape"); put(bus, "midi_fx1:style", "Slap"); bus.wait_frame(10)
        bus.wait_frame(10)
        check(rd(bus, "synth:style") == "3", "Shape, Slap: Plank is told to slap (Style reads Slap)")
        print("      player key from the host: %s, tempo %s" % (rd(bus, "midi_fx1:key_now"), rd(bus, "midi_fx1:tempo_now")))
        check(rd(bus, "midi_fx1:key_now") not in (None, ""), "the player reads a key (Move's, or Off when the host gives none)")

        # ---- Plank AMP after it, and a built-in preset that sets all three ----
        put(bus, "fx1:module", "plank-amp")
        v = wait_for(bus, "fx1:voice", lambda v: v != "")
        check(v == "SVT", "Plank AMP loads after them on its default voice (%s)" % v)
        n = rd(bus, "midi_fx1:preset_count")
        check(n is not None and int(n) >= 30, "PLAYER serves its built-in presets (%s)" % n)
        put(bus, "midi_fx1:preset", "Dub Pressure"); bus.wait_frame(30)
        check(rd(bus, "midi_fx1:preset_name") == "Dub Pressure" and near(rd(bus, "synth:tone"), 20),
              "a preset loads: PLAYER on it, Plank's tone set (%s)" % rd(bus, "synth:tone"))
        note(bus, 45, True, 110); bus.wait_frame(30); note(bus, 45, False); bus.wait_frame(30)
        check(rd(bus, "fx1:voice") == "Sub" and rd(bus, "fx1:cab") == "1x15",
              "... and the first note takes its amp to Plank AMP (voice %s, cab %s)" % (rd(bus, "fx1:voice"), rd(bus, "fx1:cab")))

        # ---- Style Sound: a style sets bass + amp like its first preset (Goth Melody) ----
        # Bass from PLAYER's tick (reaches the synth at once); amp with the next
        # note through process_midi (on stock, tick output never reaches audio FX).
        put(bus, "midi_fx1:style_snd", "On"); put(bus, "midi_fx1:style", "Goth"); bus.wait_frame(30)
        check(near(rd(bus, "synth:tone"), 80), "Style Sound: Goth sets Plank's tone at once (%s, was 20)" % rd(bus, "synth:tone"))
        check(rd(bus, "fx1:voice") == "Sub", "... and holds the amp until a note (voice %s)" % rd(bus, "fx1:voice"))
        note(bus, 45, True, 110); bus.wait_frame(30); note(bus, 45, False); bus.wait_frame(30)
        check(rd(bus, "fx1:voice") == "SansAmp" and rd(bus, "fx1:cab") == "4x10" and near(rd(bus, "fx1:gain"), 30),
              "... then the note takes Goth's amp to Plank AMP (voice %s, cab %s, gain %s)" % (rd(bus, "fx1:voice"), rd(bus, "fx1:cab"), rd(bus, "fx1:gain")))
        put(bus, "midi_fx1:style_snd", "Off"); put(bus, "midi_fx1:style", "Funk"); bus.wait_frame(30)
        note(bus, 45, True, 110); bus.wait_frame(30); note(bus, 45, False); bus.wait_frame(30)
        check(near(rd(bus, "synth:tone"), 80) and rd(bus, "fx1:voice") == "SansAmp" and rd(bus, "fx1:cab") == "4x10",
              "Style Sound Off: Funk changes neither bass nor amp (tone %s, voice %s, cab %s)" % (rd(bus, "synth:tone"), rd(bus, "fx1:voice"), rd(bus, "fx1:cab")))
        put(bus, "midi_fx1:mode", "Off"); bus.wait_frame(20)
        check(rd(bus, "synth:tone") == "50.000" and rd(bus, "synth:ring") == "0.000", "Mode Off hands Plank its own settings back")
    finally:
        put(bus, "fx1:module", "")
        put(bus, "midi_fx1:module", "")
        put(bus, "synth:module", "")
        bus.wait_frame(30)
        if was:
            put(bus, "synth:module", was)
            wait_for(bus, "synth_module", lambda v: v == was)
            bus.wait_frame(30)
            bus.set_param_from_file("synth:state", SAVE, overtake=False)
            bus.wait_frame(30)
            bus.dump_param_to_file("synth:state", SAVE + ".after", overtake=False)
            after = ssh("md5sum < %s.after" % SAVE).split()[0]
            check(rd(bus, "synth_module") == was and after == before, "slot 0 has %s back, its state identical (md5 %s)" % (was, after))
            ssh("rm -f %s.after" % SAVE)
        check(rd(bus, "midi_fx_count") in ("0", None) and rd(bus, "fx1_module") in ("", None), "slot 0 has no effects left in it")

print("\n%d FAILED" % fails if fails else "\nall passed")
sys.exit(1 if fails else 0)
