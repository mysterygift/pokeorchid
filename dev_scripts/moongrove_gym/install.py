"""Install the Moongrove City Gym (Tork): layout C, cut from the same code that drew the mockups (mockups.py, maze.py, art.py).

  data/tilesets/secondary/moongrove_gym/   over gTileset_General, whose animated sea it stands in
  data/layouts/MoongroveCity_Gym/          map.bin, border.bin
  (the boats and the trainers in them: sprites.py)

Every cell is the sea in the bottom layer and the scenery over it in the middle one, so all metatiles are COVERED: the fog sprites
lie under a tileset's top layer, and anything up there would stick out of the fog.
Tile slots 496-503 are the strong current, filled from Pacifidlog's own animation (TilesetAnim_MoongroveGym).
Colours: an 8x8 tile goes in the first of General's palettes 0-5 that holds all its colours; the rest are grouped into 6-12.

usage: .venv/bin/python dev_scripts/moongrove_gym/install.py   (close Porymap first)
"""

import os
import struct

from PIL import Image

import art
import maze
import mockups as mk

ROOT, M = art.ROOT, maze.C
TS = os.path.join(ROOT, "data", "tilesets", "secondary", "moongrove_gym")
LAYOUT = os.path.join(ROOT, "data", "layouts", "MoongroveCity_Gym")
COVERED, SOUTH_ARROW_WARP = 0x1000, 0x65
SEA_ATTR = art.GEN.attr(mk.WATER)
NEW_PALS = range(6, 13)
CURRENT_SLOT, TILES = 496, 504
W, H = M.w, M.h
DOORS = {(12, H - 1), (13, H - 1)}
STATUES = {(x, y) for x in (9, 16) for y in (H - 4, H - 3)}
LAND, WATER = 3, 1                                     # elevations


def solid(x, y):
    c = M.at(x, y)
    if c in "W#":
        return True
    if (x, y) in STATUES:
        return True
    return c in "Dd" and y >= 4 and x not in (12, 13)  # the deck's railing and what is under the boards


def flips(t):
    h = tuple(r[::-1] for r in t)
    return [(t, 0, 0), (h, 1, 0), (t[::-1], 0, 1), (h[::-1], 1, 1)]


class Pack:
    def __init__(self):
        self.pals = {i: list(art.GEN.p.pals[i]) for i in range(6)}
        self.tiles = [((0,) * 8,) * 8]
        self.known = {}
        for i, t in enumerate(art.GEN.p.tiles):
            if mk_static(i):
                for v, h, f in flips(tuple(tuple(r) for r in t)):
                    self.known.setdefault(v, (i, h, f))

    def palette_for(self, cols):
        return next((i for i, p in sorted(self.pals.items()) if cols <= set(p[1:16])), None)

    def group(self, sets):
        groups = []
        for s in sorted(set(sets), key=lambda s: (-len(s), sorted(s))):
            if self.palette_for(s) is not None:
                continue
            best = min((g for g in groups if len(g | s) <= 15), key=lambda g: len(g | s) - len(g), default=None)
            if best is None:
                assert len(groups) < len(NEW_PALS), "too many new palettes"
                groups.append(set(s))
            else:
                best |= s
        for i, g in zip(NEW_PALS, groups):
            self.pals[i] = [(0, 0, 0)] + sorted(g, key=lambda c: (-sum(c), c))

    def entry(self, q):
        cols = frozenset(c for r in q for c in r if c)
        if not cols:
            return 0
        p = self.palette_for(cols)
        idx = {c: self.pals[p].index(c, 1) for c in cols}
        t = tuple(tuple(idx[c] if c else 0 for c in r) for r in q)
        if t not in self.known:
            n = 512 + len(self.tiles)
            self.tiles.append(t)
            for v, h, f in flips(t):
                self.known.setdefault(v, (n, h, f))
        n, h, v = self.known[t]
        return n | h << 10 | v << 11 | p << 12


def mk_static(i):
    """General's tiles that never change: not the sea, shore, waterfall, flowers or the Centre sign's arrow"""
    return i not in range(432, 512) and i not in (167, 168)


def quads(a, x, y):
    return [tuple(tuple(a.px[y * 16 + j + qy][x * 16 + qx:x * 16 + qx + 8]) for j in range(8)) for qy in (0, 8) for qx in (0, 8)]


def build():
    a = mk.scenery(M)
    pack = Pack()
    cells = {(x, y): quads(a, x, y) for y in range(H) for x in range(W)}
    pack.group([frozenset(c for r in q for c in r if c) for qs in cells.values() for q in qs])
    metas, attrs, ids, grid = [], [], {}, [[0] * W for _ in range(H)]

    def meta(ent, at):
        key = tuple(ent), at
        if key not in ids:
            ids[key] = 0x200 + len(metas)
            metas.append(list(ent)), attrs.append(at)
        return ids[key]
    sea = list(art.GEN.meta(mk.WATER)[:4])
    black = meta([0] * 8, COVERED)                     # the border
    stream = {}
    for c, k, mb in (("^", 0, 0x52), ("v", 2, 0x53)):
        s = [512 + CURRENT_SLOT + k + i | 4 << 12 for i in (0, 1, 1, 0)]
        assert tuple(s) == mk.PAC.meta(mk.CURRENT[c])[:4] and mk.PAC.attr(mk.CURRENT[c]) == COVERED | mb
        stream[c] = s, COVERED | mb
    for (x, y), qs in cells.items():
        top = [pack.entry(q) for q in qs]
        under, at = stream.get(M.at(x, y), (sea, SEA_ATTR if M.wet(x, y) else COVERED))
        if (x, y) in DOORS:
            at = COVERED | SOUTH_ARROW_WARP
        grid[y][x] = mk.WATER if M.wet(x, y) and under is sea and not any(top) else meta(under + top, at)
    return dict(grid=grid, metas=metas, attrs=attrs, tiles=pack.tiles, pals=pack.pals, black=black)


def write_pal(path, cols):
    cols = [tuple(c) for c in cols][:16]
    cols += [(0, 0, 0)] * (16 - len(cols))
    open(path, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cols))


def write(k):
    os.makedirs(os.path.join(TS, "palettes"), exist_ok=True), os.makedirs(LAYOUT, exist_ok=True)
    for i in range(16):
        write_pal(os.path.join(TS, "palettes", "%02d.pal" % i), k["pals"].get(i, []))
    tiles = k["tiles"] + [k["tiles"][0]] * (CURRENT_SLOT - len(k["tiles"]))
    cur = Image.open(os.path.join(ROOT, "data/tilesets/secondary/pacifidlog/anim/water_currents/0.png"))
    tiles += [tuple(tuple(cur.getpixel((n % 2 * 8 + x, n // 2 * 8 + y)) & 15 for x in range(8)) for y in range(8)) for n in range(8)]
    assert len(tiles) == TILES
    img = Image.new("P", (128, (TILES + 15) // 16 * 8), 0)
    img.putpalette([v for i in range(16) for c in (list(k["pals"][6]) + [(0, 0, 0)] * 16)[:16] for v in c])
    px = img.load()
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[i % 16 * 8 + x, i // 16 * 8 + y] = t[y][x]
    img.save(os.path.join(TS, "tiles.png"), bits=4)
    open(os.path.join(TS, "metatiles.bin"), "wb").write(struct.pack("<%dH" % (8 * len(k["metas"])), *(e for m in k["metas"] for e in m)))
    open(os.path.join(TS, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(k["attrs"]), *k["attrs"]))
    cells = []
    for y in range(H):
        for x in range(W):
            b = solid(x, y)
            cells.append(k["grid"][y][x] | b << 10 | (0 if b else WATER if M.wet(x, y) else LAND) << 12)
    open(os.path.join(LAYOUT, "map.bin"), "wb").write(struct.pack("<%dH" % len(cells), *cells))
    open(os.path.join(LAYOUT, "border.bin"), "wb").write(struct.pack("<4H", *[k["black"]] * 4))


def render():
    """the room drawn back out of the installed files"""
    p = art.tsio.Pair("primary/general", "secondary/moongrove_gym")
    cells = struct.unpack("<%dH" % (W * H), open(os.path.join(LAYOUT, "map.bin"), "rb").read())
    im = Image.new("RGB", (W * 16, H * 16))
    for i, c in enumerate(cells):
        p.render_meta(im, c & 0x3FF, i % W * 16, i // W * 16)
    return im


if __name__ == "__main__":
    lines, bad = M.check()
    assert not bad, bad
    k = build()
    print("tiles %d + 8 animated | metatiles %d | new palettes %s" % (len(k["tiles"]), len(k["metas"]), [i for i in k["pals"] if i > 5]))
    assert len(k["tiles"]) <= CURRENT_SLOT and len(k["metas"]) <= 512
    write(k)
    print("installed render matches the mockup room" if render().tobytes() == mk.room(M, people=False).tobytes() else "installed render DIFFERS")
