"""Install the Corral City Gym (Marina): option B, "Through the glass", round 2 (plan_b2.py), cut from the code that drew the mockup.

  data/tilesets/secondary/corral_gym/       the hall: walls, floor, fittings and the glass floor. Pairs with gTileset_General, so
                                            the pools are General's own animated water with the pool's lip in the top layer
  data/layouts/CorralCity_Gym/              the hall
  data/layouts/Underwater_CorralCity_Gym/   the sea floor, in gTileset_Underwater as it stands (no new art)

The waterfalls' 20 tiles sit in slots 1-20 and are refreshed from the Sootopolis Gym's frames (InitTilesetAnim_CorralGym).
Everything is COVERED: people always stand in front.

usage: .venv/bin/python dev_scripts/corral_gym/install.py   (close Porymap first)
"""
import json
import os
import struct
import sys
from collections import Counter

from PIL import Image

import art
import plan_b2
from art import HALL, SEA

ROOT = art.ROOT
TS = os.path.join(ROOT, "data", "tilesets", "secondary", "corral_gym")
TOP = os.path.join(ROOT, "data", "layouts", "CorralCity_Gym")
DEEP = os.path.join(ROOT, "data", "layouts", "Underwater_CorralCity_Gym")
COVERED, SOUTH_ARROW_WARP = 0x1000, 0x65
DAIS, FALLS, STATUES, DOOR = 14, (6, 25), ((11, 41), (21, 41)), 16
FALL_SLOT = 1                                                     # tiles 1-20 of the tileset, as the frames' 4 x 5 tiles
FALL_SRC = 0x3D0
INTERCOMS = {"W2": (8, 20), "E2": (22, 20), "W3": (8, 8), "E3": (24, 8), "X": (26, 32), "M": (21, 1)}


def intercom(im, x, y):
    """a small speaker box with a call button, on the wall's face: how you get back to the lobby from a closed room"""
    px = im.load()
    X, Y = x * 16 + 3, y * 16 + 2
    for j in range(11):
        for i in range(10):
            edge = art.WHITE if j == 0 or i == 0 else art.MID if j == 10 or i == 9 else art.PALE
            px[X + i, Y + j] = edge
    for j in (2, 4):                                              # the speaker's slots
        for i in range(2, 8):
            px[X + i, Y + j] = art.DARK
    for j in range(6, 9):                                         # the button
        for i in range(4, 7):
            px[X + i, Y + j] = art.H7[12] if (i, j) != (4, 6) else art.H7[11]
    for i in range(1, 11):                                        # its shadow on the wall
        px[X + i, Y + 11] = art.H7[10]


def near(c):
    """the tinted colours as the GBA will hold them, so the installed room can be compared pixel for pixel"""
    return tuple(min(248, (v + 4) // 8 * 8) for v in c)


def picture(p):
    seen = art.sea(p)
    for d in p.divers:
        art.shadow(seen, d[0], d[1])
    pane = art.glass(seen)
    count = Counter()                                             # the glass takes one palette: its 15 commonest colours, the rest snapped
    for y in range(p.h):
        for x in range(p.w):
            if p.t(x, y) == "g":
                count.update(c if c in (art.PALE, art.MID) else near(c) for c in cell(pane, x, y).get_flattened_data())
    plain = {near(tuple((a * 11 + b * 5) // 16 for a, b in zip(c, art.H7[3]))) for c in set(art.sea(p).get_flattened_data())}
    must = [c for c in count if c in plain or c in (art.PALE, art.MID)]
    pal = must + [c for c, _ in count.most_common() if c not in must][:15 - len(must)]
    print("glass colours", len(count), "->", len(pal))
    snap = {c: min(pal, key=lambda q: sum((a - b) ** 2 for a, b in zip(c, q))) for c in count}
    pane.putdata([snap.get(c if c in (art.PALE, art.MID) else near(c), c) for c in pane.get_flattened_data()])
    im = art.hall(p, pane)
    art.dress(im, p, DAIS, (), STATUES, DOOR)
    for x, y in INTERCOMS.values():
        intercom(im, x, y)
    return im, pane


def flips(t):
    h = tuple(r[::-1] for r in t)
    return [(t, 0, 0), (h, 1, 0), (t[::-1], 0, 1), (h[::-1], 1, 1)]


class Pack:
    def __init__(self):
        self.pals = {i: list(SEA.pal(i)) for i in range(6)}
        self.pals.update({6: list(HALL.pal(6)), 7: list(HALL.pal(7)), 9: list(HALL.pal(9))})   # 6 must stay as it is: the falls
        self.tiles = [((0,) * 8,) * 8] + [tuple(tuple(r) for r in HALL.s.tiles[FALL_SRC - 512 + i]) for i in range(20)]
        self.known = {}

    def home(self, cols):
        return next((i for i in (7, 9, 6, 8, 10, 11, 12, 0, 1, 2, 3, 4, 5) if i in self.pals and cols <= set(self.pals[i][1:])), None)

    def group(self, sets):
        out = []
        for s in sorted(set(sets), key=lambda s: (-len(s), sorted(s))):
            if self.home(s) is None:
                best = min((g for g in out if len(g | s) <= 15), key=lambda g: len(g | s) - len(g), default=None)
                if best is None:
                    out.append(set(s))
                else:
                    best |= s
        if len(out) > 4:
            print(*(sorted(g) for g in out), sep="\n")
        assert len(out) <= 4, len(out)
        for i, g in zip((8, 10, 11, 12), out):
            self.pals[i] = [(0, 0, 0)] + sorted(g, key=lambda c: -sum(c))
        return len(out)

    def entry(self, q):
        px = [c if len(c) == 4 else c + (255,) for c in q.get_flattened_data()]
        cols = {c[:3] for c in px if c[3]}
        if not cols:
            return 0
        k = self.home(cols)
        pal = self.pals[k]
        t = tuple(tuple(pal.index(c[:3], 1) if c[3] else 0 for c in px[r * 8:r * 8 + 8]) for r in range(8))
        if t not in self.known:
            for v, h, f in flips(t):
                self.known.setdefault(v, (512 + len(self.tiles), h, f))
            self.tiles.append(t)
        n, h, v = self.known[t]
        return n | h << 10 | v << 11 | k << 12


def quads(im):
    return [im.crop((x, y, x + 8, y + 8)) for y in (0, 8) for x in (0, 8)]


def cell(im, x, y):
    return im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))


def over(got, base):
    """what has been drawn over base, on its own"""
    out = Image.new("RGBA", (16, 16))
    g, b, o = got.load(), base.load(), out.load()
    for j in range(16):
        for i in range(16):
            if g[i, j] != b[i, j]:
                o[i, j] = g[i, j] + (255,)
    return out


def build(p):
    im, pane = picture(p)
    falls = {(x + i, j): art.FALL[j][i] for x in FALLS for j in range(3) for i in range(2)}
    cells = {}
    for y in range(p.h):
        for x in range(p.w):
            c = p.t(x, y)
            if c in "wd":                                         # General's water below, whatever the pool's edge adds above
                n = art.PATCH if c == "d" else art.WATER
                base = Image.new("RGB", (16, 16))
                SEA.render_meta(base, n, 0, 0)
                lip = over(cell(im, x, y), base)
                cells[x, y] = (None, lip, SEA.meta(n)[:4], SEA.p.attrs[n] & 0xFF)
            elif (x, y) in falls:
                m = HALL.meta(falls[x, y])
                base = Image.new("RGB", (16, 16))
                HALL.render_meta(base, falls[x, y], 0, 0, (0,))
                top = [e and (e - FALL_SRC + FALL_SLOT + 512 if FALL_SRC <= e & 0x3FF < FALL_SRC + 20 else None) for e in m[4:]]
                assert None not in top
                cells[x, y] = (base, top, None, 0)
            else:
                base = Image.new("RGB", (16, 16))                 # fittings, edges and the intercoms go in the top layer
                if c == "g":
                    base = cell(pane, x, y)
                else:
                    HALL.render_meta(base, 0x23E if c == "f" else art.wall_tile(p, x, y), 0, 0)
                cells[x, y] = (base, over(cell(im, x, y), base), None, SOUTH_ARROW_WARP if (x, y) == (DOOR, p.h - 1) else 0)
    pack = Pack()
    sets = []
    for a, b, *_ in cells.values():
        for q in (quads(a) if a else []) + (quads(b) if isinstance(b, Image.Image) else []):
            s = frozenset(c[:3] for c in q.get_flattened_data() if len(c) == 3 or c[3])
            sets += [s] if s else []
    edge = Image.new("RGB", (16, 16))
    HALL.render_meta(edge, 0x208, 0, 0)
    sets += [frozenset(q.get_flattened_data()) for q in quads(edge)]
    new = pack.group(sets)
    metas, attrs, ids, grid = [[0] * 8], [0], {}, []
    for y in range(p.h):
        for x in range(p.w):
            a, b, under, mb = cells[x, y]
            low = list(under) if under else [pack.entry(q) for q in quads(a)]
            high = [pack.entry(q) for q in quads(b)] if isinstance(b, Image.Image) else b or [0] * 4
            key = tuple(low + high), COVERED | mb
            if under and not any(high):
                grid.append(art.PATCH if p.t(x, y) == "d" else art.WATER)     # plain water: General's own metatile
                continue
            if key not in ids:
                ids[key] = 512 + len(metas)
                metas.append(list(key[0]))
                attrs.append(key[1])
            grid.append(ids[key])
    base = Image.new("RGB", (16, 16))                             # the map's border: the same plain block the mockup had round it
    HALL.render_meta(base, 0x208, 0, 0)
    metas.append([pack.entry(q) for q in quads(base)] + [0] * 4)
    attrs.append(COVERED)
    print("tiles %d, metatiles %d, new palettes %d, palettes used %s" % (len(pack.tiles), len(metas), new, sorted({e >> 12 for m in metas for e in m if e})))
    assert len(pack.tiles) <= 512 and len(metas) <= 512
    return im, falls, pack, metas, attrs, grid


def solid(p, x, y):
    """what the hall's fittings block: Marina's dais but for its step, the statues"""
    if DAIS <= x <= DAIS + 4 and y in (2, 3):
        return x != DAIS + 2
    return any(x == a and y in (b, b + 1) for a, b in STATUES) or p.t(x, y) == "#"


def words(path, v):
    open(path, "wb").write(struct.pack("<%dH" % len(v), *v))


def write(p, pack, metas, attrs, grid):
    os.makedirs(os.path.join(TS, "palettes"), exist_ok=True)
    for i in range(16):
        cols = (pack.pals.get(i) or [(0, 0, 0)] * 16) + [(0, 0, 0)] * 16
        open(os.path.join(TS, "palettes", "%02d.pal" % i), "w", newline="").write(
            "JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in cols[:16]))
    n = len(pack.tiles)
    img = Image.new("P", (128, (n + 15) // 16 * 8), 0)
    img.putpalette([v for c in pack.pals[7] + [(0, 0, 0)] * 240 for v in c])
    px = img.load()
    for k, t in enumerate(pack.tiles):
        for y in range(8):
            for x in range(8):
                px[k % 16 * 8 + x, k // 16 * 8 + y] = t[y][x]
    img.save(os.path.join(TS, "tiles.png"), bits=4)
    words(os.path.join(TS, "metatiles.bin"), [e for m in metas for e in m])
    words(os.path.join(TS, "metatile_attributes.bin"), attrs)
    hall, deep = [], []
    for y in range(p.h):
        for x in range(p.w):
            b = solid(p, x, y)
            hall.append(grid[y * p.w + x] | b << 10 | (0 if b else 1 if p.t(x, y) in "wd" else 3) << 12)
            c = p.s(x, y)
            rock = c == "#"
            deep.append((art.rock_tile(p, x, y) if rock else art.FLOOR[c]) | rock << 10 | (0 if rock else 3) << 12)
    for d, v, edge in ((TOP, hall, 512 + len(metas) - 1), (DEEP, deep, 0x213)):
        os.makedirs(d, exist_ok=True)
        words(os.path.join(d, "map.bin"), v)
        words(os.path.join(d, "border.bin"), [edge | 1 << 10] * 4)


def render(where, second, p):
    import tsio
    pair = tsio.Pair("primary/general", second)
    raw = open(os.path.join(where, "map.bin"), "rb").read()
    im = Image.new("RGB", (p.w * 16, p.h * 16))
    for i, c in enumerate(struct.unpack("<%dH" % (len(raw) // 2), raw)):
        pair.render_meta(im, c & 0x3FF, i % p.w * 16, i // p.w * 16)
    return im


if __name__ == "__main__":
    p = plan_b2.plan()
    im, falls, pack, metas, attrs, grid = build(p)
    write(p, pack, metas, attrs, grid)
    for x in FALLS:
        art.lay(im, art.FALL, x, 0)
    got = render(TOP, "secondary/corral_gym", p)
    print("hall matches the mockup" if got.tobytes() == im.tobytes() else "hall DIFFERS")
    sea = render(DEEP, "secondary/underwater", p)
    print("sea floor matches the mockup" if sea.tobytes() == art.sea(p).tobytes() else "sea floor DIFFERS")
    both = Image.new("RGB", (im.width * 2 + 16, im.height))
    both.paste(got, (0, 0))
    both.paste(sea, (im.width + 16, 0))
    both.save(os.path.join(art.HERE, "mockups", "06_installed.png"))
    json.dump(dict(seed=p.seed, divers=p.divers, pools=p.pairs, tiles=len(pack.tiles), metatiles=len(metas)),
              open(os.path.join(art.HERE, "kit.json"), "w"), separators=(",", ":"))
