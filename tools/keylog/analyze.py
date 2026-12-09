#!/usr/bin/env python3
"""Summarizes Ferris key logs written by record.sh.

Usage: analyze.py [LOG ...]   (default: every log in ~/.local/share/ferris-keylog)
"""

import collections
import glob
import os
import sys

# Must match `enum layers` and `enum custom_keycodes` in keymap.c.
LAYERS = ["QWERTY", "NAV", "SYM", "NUM", "ADJUST", "WIN", "GAME", "GAME_ESC", "LEADER", "TABS"]
CUSTOM = ["MY_ARR", "MY_LANG", "LEAD_RAYCAST", "LEAD_EXIT", "LEAD_VOICE", "LEAD_TABS", "LEAD_NUM", "LEAD_SAVE", "LEAD_BUILD"]

# LAYOUT_split_3x5_2 order -> matrix (row, col), from the keyboard's info.json.
MATRIX = [(0, 4), (0, 3), (0, 2), (0, 1), (0, 0), (4, 0), (4, 1), (4, 2), (4, 3), (4, 4),
          (1, 4), (1, 3), (1, 2), (1, 1), (1, 0), (5, 0), (5, 1), (5, 2), (5, 3), (5, 4),
          (2, 4), (2, 3), (2, 2), (2, 1), (2, 0), (6, 0), (6, 1), (6, 2), (6, 3), (6, 4),
          (3, 1), (3, 0), (7, 0), (7, 1)]
BASE = list("qwertyuiopasdfghjkl;zxcvbnm,./") + ["BSPC", "LANG/NAV", "SPC/SYM", "OSM_SFT"]
FINGERS = ["Lp", "Lr", "Lm", "Li", "Li", "Ri", "Ri", "Rm", "Rr", "Rp"]
POS = {}
for i, rc in enumerate(MATRIX):
    finger = FINGERS[i % 10] if i < 30 else ("Lt" if i < 32 else "Rt")
    POS[rc] = (BASE[i], finger)

BASIC = {0x28: "ENT", 0x29: "ESC", 0x2A: "BSPC", 0x2B: "TAB", 0x2C: "SPC", 0x2D: "-", 0x2E: "=", 0x2F: "[",
         0x30: "]", 0x31: "\\", 0x33: ";", 0x34: "'", 0x35: "`", 0x36: ",", 0x37: ".", 0x38: "/",
         0x4A: "HOME", 0x4B: "PGUP", 0x4C: "DEL", 0x4D: "END", 0x4E: "PGDN",
         0x4F: "RIGHT", 0x50: "LEFT", 0x51: "DOWN", 0x52: "UP", 0xE1: "LSFT", 0xE0: "LCTL"}
BASIC.update({0x04 + i: chr(ord("a") + i) for i in range(26)})
BASIC.update({0x1E + i: str((i + 1) % 10) for i in range(10)})
MODS = [(0x01, "C"), (0x02, "S"), (0x04, "A"), (0x08, "G")]
DIGITS = {0x1E + i for i in range(10)}
BSPC = 0x2A
MY_LANG = 0x7E40 + CUSTOM.index("MY_LANG")


def mods_name(m):
    prefix = "R" if m & 0x10 else ""
    return prefix + "".join(n for bit, n in MODS if m & bit)


def kc_name(kc):
    if kc < 0x100:
        return BASIC.get(kc, f"0x{kc:02X}")
    if kc < 0x2000:
        return f"{mods_name(kc >> 8)}({kc_name(kc & 0xFF)})"
    if 0x4000 <= kc < 0x5000:
        return f"LT({LAYERS[(kc >> 8) & 0xF]},{kc_name(kc & 0xFF)})"
    if 0x5000 <= kc < 0x5200:
        return f"LM({LAYERS[(kc >> 5) & 0xF]},{mods_name(kc & 0x1F)})"
    if 0x5200 <= kc < 0x5220:
        return f"TO({LAYERS[kc & 0x1F]})"
    if 0x5220 <= kc < 0x5240:
        return f"MO({LAYERS[kc & 0x1F]})"
    if 0x52A0 <= kc < 0x52C0:
        return f"OSM({mods_name(kc & 0x1F)})"
    if kc == 0x7842:
        return "RGB_TOGGLE"
    if kc == 0x7C79:
        return "REPEAT"
    if kc == 0x7C73:
        return "CAPS_WORD"
    if 0x7E40 <= kc < 0x7E40 + len(CUSTOM):
        return CUSTOM[kc - 0x7E40]
    return f"0x{kc:04X}"


def tapped_code(kc, tap_count):
    """The keycode a key produced: the tap code of a tapped LT, else itself."""
    if 0x4000 <= kc < 0x5000 and tap_count:
        # An LT without a tap code is the NAV thumb, whose tap switches the language.
        return kc & 0xFF or MY_LANG
    return kc


def load(paths):
    events = []
    for path in paths:
        with open(path) as f:
            for line in f:
                parts = line.split()
                if len(parts) != 9 or parts[0] != "kl":
                    continue
                _, t, row, col, layer, action, taps, kc, kind = parts
                events.append(dict(t=int(t), rc=(int(row), int(col)), layer=int(layer), pressed=action == "p",
                                   taps=int(taps), kc=int(kc, 16), combo=kind == "c"))
    return events


def section(title):
    print(f"\n== {title}")


def top(counter, total, n=15):
    for key, count in counter.most_common(n):
        print(f"  {count:7d}  {100 * count / total:5.1f}%  {key}")


def main():
    paths = sys.argv[1:] or sorted(glob.glob(os.path.expanduser("~/.local/share/ferris-keylog/*.log")))
    events = load(paths)
    if not events:
        sys.exit("no events")

    # A tap-hold key is resolved on release, so its release event carries the decision.
    strokes = []  # one entry per produced key: (event, code)
    holds = collections.Counter()
    taps = collections.Counter()
    for e in events:
        is_dual = 0x4000 <= e["kc"] < 0x5000
        if is_dual and not e["pressed"]:
            (taps if e["taps"] else holds)[kc_name(e["kc"])] += 1
        if e["pressed"] and not (is_dual and not e["taps"]):
            strokes.append((e, tapped_code(e["kc"], e["taps"])))
    total = len(strokes)
    print(f"{total} keystrokes from {len(paths)} log(s)")

    section("Layers (keystrokes typed on each)")
    top(collections.Counter(LAYERS[e["layer"]] for e, _ in strokes), total)

    section("Top keys")
    top(collections.Counter(kc_name(c) for _, c in strokes), total, 25)

    section("Physical keys (base-layer label, finger)")
    top(collections.Counter(f"{POS.get(e['rc'], ('?', '?'))[0]:8} {POS.get(e['rc'], ('?', '?'))[1]}"
                            for e, _ in strokes if not e["combo"]), total, 34)

    section("Combos")
    top(collections.Counter(kc_name(c) for e, c in strokes if e["combo"]), total, 30)

    section("Dual-role keys: taps vs holds")
    for name in sorted(set(taps) | set(holds)):
        print(f"  {name:20} taps {taps[name]:6d}  holds {holds[name]:6d}")

    section("Deleting")
    codes = [c for _, c in strokes]
    bspc = codes.count(BSPC)
    word = codes.count(0x0400 | BSPC)
    print(f"  Backspace {bspc} ({100 * bspc / total:.1f}% of keystrokes), Alt+Backspace {word}")
    runs = collections.Counter()
    before = collections.Counter()
    run = 0
    for i, c in enumerate(codes):
        if c == BSPC:
            if run == 0 and i > 0:
                before[kc_name(codes[i - 1])] += 1
            run += 1
        elif run:
            runs[min(run, 10)] += 1
            run = 0
    print("  Backspace run lengths (10 = 10+):", dict(sorted(runs.items())))
    print("  Key typed right before a Backspace run:")
    top(before, max(sum(before.values()), 1), 10)

    section("Digits: how they are typed")
    methods = collections.Counter()
    for e, c in strokes:
        if c in DIGITS:
            if e["combo"]:
                methods["NAV + key combo"] += 1
            else:
                methods[f"{LAYERS[e['layer']]} layer"] += 1
    top(methods, max(sum(methods.values()), 1))
    digit_runs = collections.Counter()
    run = 0
    for c in codes + [0]:
        if c in DIGITS:
            run += 1
        elif run:
            digit_runs[min(run, 6)] += 1
            run = 0
    print("  Digit run lengths (6 = 6+):", dict(sorted(digit_runs.items())))

    section("Same-finger bigrams on the base layer")
    sfb = collections.Counter()
    prev = None
    for e, _ in strokes:
        cur = POS.get(e["rc"]) if not e["combo"] and e["layer"] == 0 else None
        if prev and cur and prev[1] == cur[1] and prev[0] != cur[0] and cur[1][1] != "t":
            sfb[prev[0] + cur[0]] += 1
        prev = cur
    top(sfb, total, 15)


if __name__ == "__main__":
    main()
