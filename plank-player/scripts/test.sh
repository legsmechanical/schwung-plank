#!/usr/bin/env bash
set -e
cd "$(dirname "$0")/.."
mkdir -p build
python3 tools/patterns.py >/dev/null
python3 tools/gen_presets.py >/dev/null
python3 -c "
import json
def walk(n):
    for l in n.get('lines', []):
        assert len(l) <= 20 and l.isascii(), 'help.json line too long or not ASCII: ' + repr(l)
    for c in n.get('children', []): walk(c)
walk(json.load(open('src/help.json')))"
"${CXX:-c++}" -std=c++17 -O2 -D_GNU_SOURCE -rdynamic -Isrc/dsp tests/player_test.cpp -o build/player_test -lm -ldl
exec ./build/player_test
