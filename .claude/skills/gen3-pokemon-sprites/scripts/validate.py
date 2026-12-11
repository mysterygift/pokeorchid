#!/usr/bin/env python3
"""Check finished designs against the measured Gen 1-3 ranges and the balance rules.

    .venv/bin/python .claude/skills/gen3-pokemon-sprites/scripts/validate.py DESIGN_DIR [DESIGN_DIR ...]

Each DESIGN_DIR holds front.png, back.png, normal.pal, shiny.pal, icon.png, species.json
(as written by spritekit.Design.save). Pass a whole evolution line together so the stage-to-stage
checks run. FAIL = must fix (the game or the style breaks). WARN = outside the range 80% of
vanilla sprites sit in: fix it, or say in the design notes why this one is an exception.
"""
import json
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from corpus import Sprite, load_pal, pixels  # noqa: E402
from study_corpus import measure  # noqa: E402

# measured on the 385 vanilla species: (chain length, stage) -> 10/25/50/75/90th percentiles
SIZE = {  # front sprite height in px
    (1, 0): (36, 45, 53, 61, 63), (2, 0): (28, 33, 39, 43, 50), (2, 1): (42, 48, 54, 59, 62),
    (3, 0): (29, 33, 37, 40, 44), (3, 1): (40, 44, 48, 54, 58), (3, 2): (46, 51, 59, 62, 64),
}
AREA = {
    (1, 0): (700, 1000, 1421, 1924, 2300), (2, 0): (560, 704, 827, 1013, 1250),
    (2, 1): (1050, 1286, 1470, 1893, 2200), (3, 0): (520, 652, 773, 890, 1050),
    (3, 1): (900, 1087, 1306, 1562, 1800), (3, 2): (1300, 1525, 2016, 2405, 2700),
}
BST = {
    (1, 0): (245, 377, 440, 485, 525), (2, 0): (237, 265, 305, 330, 355),
    (2, 1): (405, 440, 467, 495, 510), (3, 0): (220, 280, 300, 314, 330),
    (3, 1): (340, 365, 405, 420, 465), (3, 2): (479, 490, 518, 530, 600),
}
EXP_RATIO = {(1, 0): (0.30, 0.42), (2, 0): (0.17, 0.24), (2, 1): (0.32, 0.40),
             (3, 0): (0.17, 0.24), (3, 1): (0.30, 0.40), (3, 2): (0.42, 0.53)}
STATS = ("hp", "atk", "def", "spa", "spd", "spe")


class Report:
    def __init__(self, name):
        self.name, self.fails, self.warns, self.notes = name, [], [], []

    def fail(self, m):
        self.fails.append(m)

    def warn(self, m):
        self.warns.append(m)

    def note(self, m):
        self.notes.append(m)

    def show(self):
        st = "FAIL" if self.fails else ("WARN" if self.warns else "OK")
        print("== %s: %s" % (self.name, st))
        for m in self.fails:
            print("  FAIL", m)
        for m in self.warns:
            print("  WARN", m)
        for m in self.notes:
            print("  ..  ", m)


def band(r, label, v, rng, unit=""):
    p10, p25, p50, p75, p90 = rng
    if v < p10 or v > p90:
        r.warn("%s %s%s outside vanilla 10-90%% band %s-%s (median %s)" % (label, v, unit, p10, p90, p50))
    else:
        r.note("%s %s%s (vanilla median %s)" % (label, v, unit, p50))


def check_sprites(dirpath, meta, r):
    pal = load_pal(os.path.join(dirpath, "normal.pal"))
    spal = load_pal(os.path.join(dirpath, "shiny.pal"))
    imgs = {}
    for kind in ("front", "back"):
        im = Image.open(os.path.join(dirpath, kind + ".png"))
        if im.mode != "P":
            r.fail("%s.png is %s, must be indexed (P)" % (kind, im.mode))
            return
        if im.size != (64, 64):
            r.fail("%s.png is %sx%s, must be 64x64" % (kind, *im.size))
            return
        if max(pixels(im)) > 15:
            r.fail("%s.png uses palette index > 15" % kind)
        imgs[kind] = Sprite(im, pal, 0)
    if len(pal) != 16 or len(spal) != 16:
        r.fail("palettes must have 16 entries")
    used = set(v for s in imgs.values() for row in s.px for v in row) - {0}
    if pal[0] in [pal[i] for i in used]:
        r.fail("transparent colour (index 0) is also used as a visible colour")
    for i in used:
        if i < len(spal) and spal[i] == (0, 0, 0) and pal[i] != (0, 0, 0):
            r.warn("shiny palette slot %d is empty" % i)
    if len(used) < 8:
        r.warn("only %d colours used: vanilla sprites use 10-15" % len(used))
    f, b = measure(imgs["front"]), measure(imgs["back"])
    key = (meta.get("chain", 1), meta.get("stage", 0))
    if meta.get("legendary"):
        key = (1, 0)
    if key in SIZE:
        band(r, "front height", f["h"], SIZE[key], "px")
        band(r, "front area", f["area"], AREA[key], "px")
    # composition
    for w in meta.get("warnings", []):            # recorded by the 3D renderer
        r.warn("render: " + w)
    x0, y0, x1, y1 = f["bbox"]
    if x0 == 0 or x1 == 63:
        r.warn("front touches the %s edge (x=%d..%d): something is clipped - lower height= or "
               "pull the limb/tail in" % ("left" if x0 == 0 else "right", x0, x1))
    if y0 == 0:
        r.warn("front touches the top edge: clipped")
    if not (24 <= f["cx"] <= 40):
        r.warn("front not centred: mass centre x=%s (vanilla 29-34)" % f["cx"])
    if f["bbox"][0] == 0 and f["bbox"][2] == 63 and f["h"] < 40:
        r.warn("front touches both side edges: very wide")
    # outline and light
    if f["edge_lum_top"] is not None and f["edge_lum_bottom"] is not None:
        if f["edge_lum_top"] - f["edge_lum_bottom"] < 12:
            r.warn("outline not selective: top edges lum %s vs bottom %s (vanilla 82 vs 40)" % (
                f["edge_lum_top"], f["edge_lum_bottom"]))
    if f["darkest_lum"] > 40:
        r.warn("darkest colour lum %s: vanilla outlines are near-black (16,16,16)" % f["darkest_lum"])
    q = [f["q_" + k] for k in ("TL", "TR", "BL", "BR")]
    if None not in q and q[3] - q[0] > 15:
        r.warn("light not from the top-left: TL %s <= BR %s" % (q[0], q[3]))
    if f["checker_2x2"] > 80:
        r.warn("heavy dithering (%d checker blocks; vanilla median 19)" % f["checker_2x2"])
    if f["lone_px"] > 110:
        r.warn("noisy: %d lone pixels (vanilla median 53)" % f["lone_px"])
    # back sprite
    ratio = b["area"] / max(1, f["area"])
    if ratio < 0.75:
        r.warn("back smaller than front (area ratio %.2f, vanilla median 1.22): the back view is the closer camera" % ratio)
    if ratio > 1.9:
        r.warn("back much bigger than front (area ratio %.2f, vanilla 90th pct 1.73): shrink the back" % ratio)
    if b["bbox"][3] < 48:
        r.warn("back sprite bottom at y=%d: vanilla backs sit low (median 54) or are cut by the bottom edge" % b["bbox"][3])
    r.note("front %sx%s area %s, back %sx%s area %s (ratio %.2f), %d colours" % (
        f["w"], f["h"], f["area"], b["w"], b["h"], b["area"], ratio, len(used)))


def check_stats(meta, r):
    s = meta.get("stats")
    if not s:
        r.warn("no stats in species.json")
        return None
    vals = [s[k] for k in STATS]
    bst = sum(vals)
    key = (meta.get("chain", 1), meta.get("stage", 0))
    if meta.get("legendary"):
        if not 570 <= bst <= 680:
            r.warn("legendary BST %d (vanilla 580-680)" % bst)
    elif key in BST:
        band(r, "BST", bst, BST[key])
    if min(vals) < 15 or (max(vals) > 150 and not meta.get("legendary")):
        r.warn("extreme stat %s" % dict(zip(STATS, vals)))
    if max(vals) / bst > 0.32:
        r.warn("one stat is %.0f%% of the total (vanilla 90th pct 30%%)" % (100 * max(vals) / bst))
    exp = meta.get("expYield")
    if exp and key in EXP_RATIO and not meta.get("legendary"):
        lo, hi = EXP_RATIO[key]
        if not lo * bst <= exp <= hi * bst:
            r.warn("expYield %d: expected %d-%d for this stage" % (exp, lo * bst, hi * bst))
    cr = meta.get("catchRate")
    if cr is not None:
        stage, chain = meta.get("stage", 0), meta.get("chain", 1)
        if stage == chain - 1 and chain > 1 and cr > 120:
            r.warn("final stage catchRate %d (vanilla finals 45-75)" % cr)
    for k in ("types", "abilities", "category", "dex", "height", "weight", "growthRate", "eggGroups"):
        if k not in meta:
            r.warn("species.json missing %s" % k)
    if "dex" in meta:
        lines = meta["dex"].split("\n")
        if len(lines) > 4 or any(len(x) > 42 for x in lines):
            r.warn("dex text must be at most 4 lines of 42 characters")
    t = meta.get("types", [])
    if len(t) > 2 or not t:
        r.fail("types must be 1 or 2 entries")
    return bst


def main():
    dirs = sys.argv[1:]
    if not dirs:
        print(__doc__)
        sys.exit(2)
    metas, bsts, worst = {}, {}, 0
    for d in dirs:
        meta = json.load(open(os.path.join(d, "species.json")))
        r = Report(meta.get("name", d))
        check_sprites(d, meta, r)
        bsts[meta.get("name")] = check_stats(meta, r)
        metas[meta.get("name")] = (meta, r)
        r.show()
        worst = max(worst, 2 if r.fails else (1 if r.warns else 0))
    # evolution lines
    for name, (meta, r) in metas.items():
        evo = meta.get("evolves")
        if evo and evo.get("to") in bsts and bsts[name] and bsts[evo["to"]]:
            gain = bsts[evo["to"]] - bsts[name]
            if not 80 <= gain <= 220:
                print("  WARN %s -> %s gains %d BST (vanilla +100..+200)" % (name, evo["to"], gain))
            lvl = evo.get("level")
            enc = meta.get("levels")
            if lvl and enc and isinstance(enc, list) and enc[0] >= lvl:
                print("  WARN %s is met at Lv %d but evolves at %d" % (name, enc[0], lvl))
    sys.exit(1 if worst == 2 else 0)


if __name__ == "__main__":
    main()
