"""G13: installs the owner's picks (26 Dec 2026, "Yeah looks great V2 however I like the light from v1") into
gTileset_TanobyChamber, from the same code that drew the mockups (art.py), so nothing is redrawn:

  the lit niche (V2) and its cap, the 28 letter tablets (V2), the sunk slab / way down (V2), the Heart's light (V1)

The tileset already holds 512 metatiles and 512 tile slots, but most are Cave copies that nothing uses. A metatile id is
free when no layout on this tileset (nor its border) places it, no script or C file sets it, and no label names it;
a tile slot is free when no kept metatile draws it. --proof lists both. Each new piece starts from the metatile it was
drawn over (same layers and attribute): a changed pixel goes into the layer that showed it, in that layer's palette,
or the nearest palette that holds all the tile's colours. New tiles reuse any tile already there under a flip.

Writes tiles.png, metatiles.bin and metatile_attributes.bin, and include/constants/tanoby_unown.h. Palettes unchanged.
--check renders every new metatile back out of the files on disk and compares it with art.py pixel for pixel.

usage: .venv/bin/python -B dev_scripts/g13_unown/install_art.py [--proof] [--write] [--check]
"""
import glob
import json
import os
import re
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import art as A  # noqa: E402
import maprender as M  # noqa: E402

ROOT = M.ROOT
TS = os.path.join(ROOT, "data/tilesets/secondary/tanoby_chamber")
CONST = os.path.join(ROOT, "include/constants/tanoby_unown.h")
LETTERS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ!?"
SET_BY_G13 = "METATILE_TANOBY_"


def pieces():
    """(constant name or None, index, base metatile, 16 x 16 image, attribute or None = the base's)"""
    out = [("NICHE_LIT_TOP", 0, A.NICHE_TOP, A.niche_top(2), None)]
    for i, ch in enumerate(A.ORDER):
        out.append(("NICHE_LIT_FIRST", i, A.NICHE[ch], A.niche(ch, 2), None))
    for i, c in enumerate(LETTERS):
        out.append(("TABLET_FIRST", i, A.EYE_SLAB, A.tablet(c, 2), None))
    out.append(("LIGHT", 0, A.FLOOR, A.light(1).crop((16, 16, 32, 32)), None))
    out.append(("WAY_DOWN", 0, A.EYE_SLAB, A.doorway(2), "door"))
    return out


# ------------------------------------------------------------------ what's in use
def layouts():
    L = json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
    return [l for l in L if l and l.get("secondary_tileset") == "gTileset_TanobyChamber"]


def kept_metatiles():
    """{id: why} for every secondary id something places, sets or names"""
    keep = {}
    ours = layouts()
    for l in ours:
        for f in ("blockdata_filepath", "border_filepath"):
            b = open(os.path.join(ROOT, l[f]), "rb").read()
            for c in struct.unpack("<%dH" % (len(b) // 2), b):
                if c & 0x3FF >= 0x200:
                    keep.setdefault(c & 0x3FF, l["id"])
    ids = {l["id"] for l in ours}
    texts = []
    for d in glob.glob(os.path.join(ROOT, "data/maps/*")):
        mj = os.path.join(d, "map.json")
        if os.path.exists(mj) and json.load(open(mj)).get("layout") in ids:
            texts += glob.glob(os.path.join(d, "scripts.*"))
    texts += [f for f in glob.glob(os.path.join(ROOT, "data/scripts/*")) if re.search(r"tanoby|unown", f, re.I)]
    texts += [f for f in glob.glob(os.path.join(ROOT, "src/*.c")) if "anoby" in open(f, errors="ignore").read()]
    texts += [CONST]
    for f in texts:
        t = open(f, errors="ignore").read()
        if f == CONST:
            t = "\n".join(l for l in t.splitlines() if SET_BY_G13 not in l or "WAY_DOWN" in l)
        for m in re.finditer(r"\b0x0*([23][0-9A-Fa-f]{2})\b", t):
            v = int(m.group(1), 16)
            keep.setdefault(v, os.path.relpath(f, ROOT))
    labels = open(os.path.join(ROOT, "include/constants/metatile_labels.h")).read()
    assert "TanobyChamber" not in labels
    return keep


class Sheet:
    """gTileset_TanobyChamber in memory"""

    def __init__(self):
        im = Image.open(os.path.join(TS, "tiles.png"))
        self.png_pal = im.getpalette()
        px, (w, h) = im.load(), im.size
        self.tiles = [[[px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)] for y in range(8)]
                      for ty in range(h // 8) for tx in range(w // 8)]
        d = open(os.path.join(TS, "metatiles.bin"), "rb").read()
        e = struct.unpack("<%dH" % (len(d) // 2), d)
        self.metas = [list(e[i:i + 8]) for i in range(0, len(e), 8)]
        d = open(os.path.join(TS, "metatile_attributes.bin"), "rb").read()
        self.attrs = list(struct.unpack("<%dH" % (len(d) // 2), d))
        self.pair = M.Pair("gTileset_General", "gTileset_TanobyChamber")
        self.pals = self.pair.pals


def flips(t):
    t = tuple(tuple(r) for r in t)
    h = tuple(tuple(reversed(r)) for r in t)
    return {(0, 0): t, (1, 0): h, (0, 1): tuple(reversed(t)), (1, 1): tuple(reversed(h))}


def quad(pair, e):
    """an entry's 8x8 indices, flips applied"""
    t = pair.tile(e & 0x3FF)
    t = [list(r) for r in t]
    if e & 0x400:
        t = [list(reversed(r)) for r in t]
    if e & 0x800:
        t = list(reversed(t))
    return t


def index_of(pal, col):
    for i in range(1, 16):
        if pal[i] == col:
            return i
    return None


class Packer:
    def __init__(self):
        self.s = Sheet()
        self.keep = kept_metatiles()
        self.free_metas = [m for m in range(0x200, 0x200 + len(self.s.metas)) if m not in self.keep]
        used = {e & 0x3FF for m in self.keep if m >= 0x200 for e in self.s.metas[m - 0x200]}
        used |= {e & 0x3FF for m in range(len(self.s.pair.p.metas)) for e in self.s.pair.p.metas[m] if e & 0x3FF >= 512}
        self.free_tiles = [t for t in range(1, len(self.s.tiles)) if 512 + t not in used]
        self.index = {}
        for t in sorted(used):
            if t >= 512:
                for (h, v), f in flips(self.s.tiles[t - 512]).items():
                    self.index.setdefault(f, (t, h, v))
        self.new_tiles, self.placed = [], {}
        self.notes = []

    def add_tile(self, px):
        key = tuple(tuple(r) for r in px)
        if key not in self.index:
            slot = self.free_tiles.pop(0)
            self.s.tiles[slot] = [list(r) for r in key]
            self.new_tiles.append(slot)
            for (h, v), f in flips(key).items():
                self.index.setdefault(f, (512 + slot, h, v))
        t, h, v = self.index[key]
        return t | h << 10 | v << 11

    def fit(self, cols, prefer):
        """a palette holding every colour (index 1-15), the base's first"""
        for p in [prefer] + [p for p in range(16) if p != prefer]:
            if all(index_of(self.s.pals[p], c) for c in cols):
                return p
        return None

    def build(self, base, img):
        """the 8 entries of a metatile showing img, from base's. Per quadrant, the first of these that the palettes
        allow: changed pixels in the layer that showed them; changed pixels all in the bottom (the top keeps the
        rest); changed pixels all in the top, over the base's bottom"""
        ents = list(self.s.metas[base - 0x200])
        tgt = img.load()
        R8 = range(8)
        for q in range(4):
            ox, oy = (q & 1) * 8, (q >> 1) * 8
            eb, et = ents[q], ents[4 + q]
            b, t = quad(self.s.pair, eb), quad(self.s.pair, et)
            pb, pt = eb >> 12, et >> 12
            comp = [[self.s.pals[pt][t[y][x]] if t[y][x] else self.s.pals[pb][b[y][x]] for x in R8] for y in R8]
            want = [[tgt[ox + x, oy + y] for x in R8] for y in R8]
            if comp == want:
                continue
            chg = [[want[y][x] != comp[y][x] for x in R8] for y in R8]
            opaque = [[t[y][x] != 0 for x in R8] for y in R8]
            masks = [("as drawn", opaque, False),
                     ("changes in the bottom", [[opaque[y][x] and not chg[y][x] for x in R8] for y in R8], False),
                     ("changes in the top", [[opaque[y][x] or chg[y][x] for x in R8] for y in R8], True)]
            for why, top, keep_bottom in masks:
                tcols = {want[y][x] for y in R8 for x in R8 if top[y][x]}
                ptn = self.fit(tcols, pt) if tcols else pt
                if ptn is None:
                    continue
                if keep_bottom:
                    pbn, nb = pb, [list(r) for r in b]
                else:
                    bcols = {want[y][x] for y in R8 for x in R8 if not top[y][x]}
                    pbn = self.fit(bcols, pb)
                    if pbn is None:
                        continue
                    hid = lambda x, y: b[y][x] if pbn == pb else index_of(self.s.pals[pbn], next(iter(bcols)))
                    nb = [[hid(x, y) if top[y][x] else index_of(self.s.pals[pbn], want[y][x]) for x in R8] for y in R8]
                nt = [[index_of(self.s.pals[ptn], want[y][x]) if top[y][x] else 0 for x in R8] for y in R8]
                ents[q] = eb if keep_bottom else self.add_tile(nb) | pbn << 12
                ents[4 + q] = (self.add_tile(nt) | ptn << 12) if any(any(r) for r in nt) else 0
                if why != "as drawn":
                    self.notes.append("0x%03X q%d: %s" % (base, q, why))
                break
            else:
                raise SystemExit("0x%03X q%d: no palette holds its colours" % (base, q))
        return ents

    def run(self):
        ps = pieces()
        groups = {}
        for name, i, base, img, attr in ps:
            groups.setdefault(name, []).append((i, base, img, attr))
        # each group needs consecutive ids (FIRST + i)
        for name, items in groups.items():
            n = len(items)
            run = next(self.free_metas[k] for k in range(len(self.free_metas) - n + 1)
                       if self.free_metas[k + n - 1] - self.free_metas[k] == n - 1)
            for k in range(n):
                self.free_metas.remove(run + k)
            self.placed[name] = run
            for i, base, img, attr in items:
                m = run + i
                self.s.metas[m - 0x200] = self.build(base, img)
                self.s.attrs[m - 0x200] = self.s.attrs[A.DELTA_DOOR - 0x200] if attr == "door" else self.s.attrs[base - 0x200]
        return ps

    def write(self):
        n = len(self.s.tiles)
        im = Image.new("P", (128, (n + 15) // 16 * 8))
        im.putpalette(self.s.png_pal)
        px = im.load()
        for i, t in enumerate(self.s.tiles):
            for y in range(8):
                for x in range(8):
                    px[(i % 16) * 8 + x, (i // 16) * 8 + y] = t[y][x]
        im.save(os.path.join(TS, "tiles.png"), bits=4)
        open(os.path.join(TS, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *m) for m in self.s.metas))
        open(os.path.join(TS, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(self.s.attrs), *self.s.attrs))
        c = open(CONST).read()
        for name, v in self.placed.items():
            c, k = re.subn(r"(#define METATILE_TANOBY_%s\s+)0x[0-9A-Fa-f]+|(#define METATILE_TANOBY_%s\s+)0\b" % (name, name),
                           lambda m: (m.group(1) or m.group(2)) + "0x%03X" % v, c)
            assert k == 1, name
        open(CONST, "w").write(c)


def check(ps, placed):
    """render each new metatile from the files on disk and compare with art.py"""
    pair = M.Pair("gTileset_General", "gTileset_TanobyChamber")
    bad = []
    for name, i, base, img, attr in ps:
        if pair.metatile(placed[name] + i).tobytes() != img.convert("RGB").tobytes():
            bad.append("%s+%d" % (name, i))
    return bad


def main():
    pk = Packer()
    print("kept secondary metatiles:", len(pk.keep), "| free ids:", len(pk.free_metas), "| free tile slots:", len(pk.free_tiles))
    if "--proof" in sys.argv:
        print("  none of the free ids is placed by the %d layouts, set by a script or C, or named" % len(layouts()))
    ps = pk.run()
    print("placed:", {k: "0x%03X" % v for k, v in pk.placed.items()}, "| new tiles:", len(pk.new_tiles),
          "| tile slots left:", len(pk.free_tiles))
    for n in pk.notes:
        print("  note:", n)
    if "--write" in sys.argv:
        if re.search(r"METATILE_TANOBY_NICHE_LIT_FIRST\s+0x", open(CONST).read()):
            raise SystemExit("already installed: the ids in tanoby_unown.h would look free; edit in Porymap instead")
        pk.write()
        print("written")
    if "--check" in sys.argv:
        placed = {}
        c = open(CONST).read()
        for name in pk.placed:
            placed[name] = int(re.search(r"METATILE_TANOBY_%s\s+(0x[0-9A-Fa-f]+)" % name, c).group(1), 16)
        bad = check(ps, placed)
        print("render-back differs from art.py in:", bad or "none")


if __name__ == "__main__" and "--sheet" not in sys.argv:
    main()


def sheet():
    """the installed pieces where the game puts them (src/tanoby_delta.c's cells), rendered from the files on disk:
    every chamber awake, Viapois with the way down, the Heart with its light. -> mockups/g13_5_installed.png"""
    import heart as H
    c = open(CONST).read()
    get = lambda n: int(re.search(r"METATILE_TANOBY_%s\s+(0x[0-9A-Fa-f]+)" % n, c).group(1), 16)
    src = open(os.path.join(ROOT, "src/tanoby_delta.c")).read()
    niche_x = [int(v) for v in re.search(r"sNicheX\[\] = \{([^}]*)\}", src).group(1).split(",")]
    body = re.search(r"sTabletCells\[NUM_SEVII_CHAMBERS\]\[5\]\[2\] =\s*\{(.*?)\n\};", src, re.S).group(1)
    cells = [[tuple(map(int, p)) for p in re.findall(r"\{(\d+), (\d+)\}", l)] for l in body.splitlines() if "//" in l]
    ims = []
    for i, ch in enumerate(A.ORDER):
        lid = "LAYOUT_SEVEN_ISLAND_TANOBY_RUINS_%s_CHAMBER" % ch
        _, w, h, b = M.layout(lid)
        b = list(b)
        put = lambda x, y, m: b.__setitem__(y * w + x, (b[y * w + x] & ~0x3FF) | m)
        for x in niche_x:
            put(x, 0, get("NICHE_LIT_TOP"))
            put(x, 1, get("NICHE_LIT_FIRST") + i)
        for (x, y), letter in zip(cells[i], A.LETTERS[ch]):
            put(x, y, get("TABLET_FIRST") + LETTERS.index(letter))
        if ch == "VIAPOIS":
            put(11, 7, get("WAY_DOWN"))
        ims.append(M.render(lid, b)[0])
    _, w, h, b = M.layout("LAYOUT_SEVEN_ISLAND_TANOBY_RUINS_HEART")
    b = list(b)
    b[H.LIGHT[1] * w + H.LIGHT[0]] = (b[H.LIGHT[1] * w + H.LIGHT[0]] & ~0x3FF) | get("LIGHT")
    ims.append(M.render("LAYOUT_SEVEN_ISLAND_TANOBY_RUINS_HEART", b)[0])
    W = 4 * (ims[0].width + 8)
    rows = (len(ims) + 3) // 4
    out = Image.new("RGB", (W, rows * (ims[0].height + 8)), (32, 32, 40))
    for k, im in enumerate(ims):
        out.paste(im, ((k % 4) * (ims[0].width + 8), (k // 4) * (ims[0].height + 8)))
    out = out.resize((out.width * 2, out.height * 2), Image.NEAREST)
    p = os.path.join(HERE, "mockups", "g13_5_installed.png")
    out.save(p)
    return p


if __name__ == "__main__" and "--sheet" in sys.argv:
    print("sheet:", sheet())
