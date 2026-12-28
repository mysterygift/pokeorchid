"""Moongrove Marsh and its groves: tileset, layouts and the C table.

    .venv/bin/python dev_scripts/moongrove_marsh/build.py --preview <folder>
    .venv/bin/python dev_scripts/moongrove_marsh/build.py --write          (close Porymap first; never after editing the maps in it)

data/tilesets/secondary/moongrove_marsh   over gTileset_General.
  Tile slots 0x3F0-0x3F7 are the strong currents, animated by TilesetAnim_MoongroveGym.
  The metatiles, tiles and palettes 6 and 11 that Moongrove City's last eight columns use are copied into the slots they have in
  gTileset_TosaPort, since the city's drawn with this tileset while the player stands at the marsh's edge.
The map's drawn at low tide; at high tide src/moongrove_marsh.c floods it.
"""
import json
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
import marsh_art as A  # noqa: E402
import marsh_maze as Z  # noqa: E402
from marsh_art import GEN, Scene  # noqa: E402
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import tsio  # noqa: E402

TOSA = tsio.Pair("primary/general", "secondary/tosa_port")
PAC = tsio.Pair("primary/general", "secondary/pacifidlog")
CITY = [0x209, 0x20A, 0x219, 0x21A, 0x243, 0x24D, 0x2C1, 0x2C2, 0x2C9, 0x2CA, 0x2CB, 0x2CC, 0x2D1, 0x2D2]
CURRENT = {"^": 0x25C, "v": 0x26C, "<": 0x263, ">": 0x265}
COVERED, SEA = 0x1000, 0x170
MB_GRASS, MB_MUD, MB_GROTTO, MB_SOUTH_ARROW = 0x02, "MUD", "GROTTO", 0x65
TILES, CURRENT_SLOT = 504, 496
NAMES = ["MoongroveMarsh", "MoongroveMarsh_SpringGrove", "MoongroveMarsh_WreckGrove", "MoongroveMarsh_HollowGrove"]


def behaviour(name):
    """a behaviour's number, counted out of the enum"""
    n = -1
    for l in open(os.path.join(ROOT, "include/constants/metatile_behaviors.h")):
        l = l.split("//")[0].strip()
        if l.startswith("MB_") and l.endswith(","):
            n += 1
            if l[:-1] == name:
                return n
    raise KeyError(name)


# ------------------------------------------------------------------ the marsh
def marsh():
    m = Z.Marsh(Z.SEED)
    assert m.sound(), "somebody can get stuck"
    ground = dict(m.cell)
    for x in range(8, Z.OX):                                                # the bank runs along the whole west side
        for y in range(Z.H):
            ground[x, y] = "L"
    for x in range(8):
        for y in range(Z.H):
            ground[x, y] = "L"
    for y in range(22, 25):
        for x in range(3, 8):
            ground[x, y] = "T"
    for y in (16, 17, 18):
        for x in (6, 7, 8, 9):
            ground[x, y] = "T"
    for x, y in ((40, 34), (41, 34), (42, 34), (38, 33), (39, 33), (40, 33)):
        if m.cell[x, y] == "L":
            ground[x, y] = "T"
    s = Scene(Z.W, Z.H, ground)
    s.solid = {p for p, c in m.cell.items() if c == "#"}
    # General's forest, x 0-7, lined up with the city's own last trees
    for x in range(8):
        for y in range(Z.H):
            out = 2 if x < 2 else 0
            top, low = 16 + out, 24 if x < 2 else 26
            k = x % 2
            if y < top:
                s.base[x, y] = (0x1DC if y == top - 1 else 0x1E4 if y % 2 else 0x1D4) + k
            elif y >= low:
                s.base[x, y] = (0x1E4 if y % 2 else 0x1D4) + k
            elif y == low - 1:
                s.base[x, y] = 0x1CE + k
            elif y in (20, 21):
                s.base[x, y] = 0x119 if y == 20 else 0x129
    for x in range(8, 13):
        for y in (20, 21):
            s.base[x, y] = (0x119 if y == 20 else 0x129) + (x == 12)
    for y in list(range(0, 14)) + list(range(28, Z.H)):
        s.base[8, y] = 0x0F5 if y % 3 else 0x0F3
    s.base[5, 19], s.base[11, 19] = 0x003, 0x01B                            # the marsh's sign and the tide table
    s.solid |= {(5, 19), (11, 19)}
    s.shores()
    # willows: a line along the top, the maze's rows, a line along the bottom, the far edge
    s.trees(Z.OX, -1, Z.W - Z.OX)
    seams = {}
    for e, sq in m.banks().items():
        if m.jobs[e].startswith("grove"):
            x, y = min(sq)
            seams[y - 1] = seams.get(y - 1, []) + [x]
    ix, iy = min(m.island())
    seams.setdefault(iy - 1, []).append(ix + 2)
    for j, r in enumerate(m.b):
        y = Z.top(j) + Z.height(j) - 3
        i = 0
        while i < Z.BW:
            n = 0
            while i + n < Z.BW and r[i + n] == "#":
                n += 1
            if n:
                here = [x for x in seams.get(y + 2, ()) if Z.OX + i * 2 <= x < Z.OX + (i + n) * 2]
                a, end = Z.OX + i * 2, Z.OX + (i + n) * 2
                if i + n == Z.BW:
                    end += 2
                for x in here:                                              # leave the two trees of a seam to themselves
                    if x - 1 - a:
                        s.trees(a, y, x - 1 - a) if x - 1 - a > 1 else s.a.paste(A.SLIM, a * 16, y * 16)
                    a = x + 3
                if end - a:
                    s.trees(a, y, end - a)
                for x in here:
                    s.seam(x, y + 2)
            i += n or 1
    for j in range(Z.BH):                                                   # behind the last column, where a row ends in water
        if m.b[j][-1] != "#":
            s.trees(Z.W - 2, Z.top(j) + Z.height(j) - 3, 2)
    s.trees(Z.OX, Z.H - 2, Z.W - Z.OX)
    # lily pads and reeds in still water, off the straight line through
    dress = []
    for j in range(1, Z.BH, 2):
        for i in range(1, Z.BW, 2):
            if m.b[j][i] != ".":
                continue
            h = (i * 7 + j * 13 + i * j) % 11
            x, y = Z.OX + i * 2, Z.top(j)
            if h in (0, 1, 2):
                dress.append((x + h % 2, y + (h > 0), A.LILY[h % 2]))
            elif h in (5, 6) and m.b[j - 1][i] == "#":
                dress.append((x, y, A.REED[h % 2])), dress.append((x + 1, y, A.REED[(h + 1) % 2]))
    berths = {m.berth(sq) for e, sq in m.banks().items()} | {m.berth(m.island()), Z.MOORING}
    s.dress([d for d in dress if d[:2] not in berths])
    s.m = m
    return s


# ------------------------------------------------------------------ the groves: a clearing in the thick of the willows
SPRING = """
####################
####################
####################
####################
#######LLLLL########
#####LLLLLLLLL######
####LLLL....LLL#####
####LLL.....LLLL####
####LLL....LLLLL####
#####LLLLLLLLLT#####
#####TTLLLLLLTT#####
#######TLLLLT#######
#########LL#########
#########LL#########
#########LL#########
"""
WRECK = """
####################
####################
####################
#######......#######
#####..........#####
####......LLLL..####
####..LLLLLLLLL.####
####.LLLLLLLLLL.####
####..LLLLLLLL..####
#####..LLLLLL..#####
#####...LLLL...#####
#######..LL..#######
#########LL#########
#########LL#########
#########LL#########
"""
HOLLOW = """
####################
####################
####################
########LLLL########
######LLLLLLLL######
#####LLMMMMMMLL#####
#####LMMMMMMMMLL####
####LLMMMMMMMMLL####
####LLMMMMMMMLLL####
#####LLMMMMMLLL#####
#####TLLLLLLLLT#####
######TTLLLLTT######
#########LL#########
#########LL#########
#########LL#########
"""


def grove(rows, pads=()):
    rows = rows.split()
    w, h = len(rows[0]), len(rows)
    ground = {(x, y): rows[y][x] for x in range(w) for y in range(h)}
    s = Scene(w, h, ground)
    s.solid = {p for p, c in ground.items() if c == "#"}
    s.shores()
    for y in range(-2, h):                                                  # feet in every second row, and wherever the clearing starts below
        for x0 in range(w):
            if ground.get((x0, y + 2 if y + 2 < h else h - 1)) != "#" or x0 and ground.get((x0 - 1, min(y + 2, h - 1))) == "#":
                continue
            n = 0
            while ground.get((x0 + n, min(y + 2, h - 1))) == "#":
                n += 1
            if y % 2 and all(ground.get((x0 + i, y + 3), "#") == "#" for i in range(n)):
                continue
            if n > 1 and all(ground.get((x0 + i, yy), "#") == "#" for i in range(n) for yy in (y, y + 1)):
                s.trees(x0, y, n)
            else:
                for i in range(n):                                          # only where the crown doesn't lean over open ground
                    if i + 1 < n and all(ground.get((x0 + i + k, yy), "#") == "#" for k in (0, 1) for yy in (y, y + 1)):
                        s.a.paste(A.SLIM, (x0 + i) * 16, y * 16)
    s.dress(pads)
    return s


GROVES = [lambda: grove(SPRING, [(7, 7, A.LILY[0]), (9, 6, A.LILY[1]), (10, 8, A.LILY[0])]),
          lambda: grove(WRECK, [(5, 5, A.REED[0]), (6, 5, A.REED[1]), (13, 10, A.LILY[0]), (14, 6 + 3, A.REED[1])]),
          lambda: grove(HOLLOW)]


# ------------------------------------------------------------------ into tiles
def flips(t):
    h = tuple(r[::-1] for r in t)
    return [(t, 0, 0), (h, 1, 0), (t[::-1], 0, 1), (h[::-1], 1, 1)]


class Pack:
    NEW = (7, 8, 9, 10, 12)

    def __init__(self):
        self.pals = {i: list(GEN.p.pals[i]) for i in range(6)}
        self.pals[6], self.pals[11] = list(TOSA.s.pals[6]), list(TOSA.s.pals[11])
        self.tiles = {0: ((0,) * 8,) * 8}
        self.known, self.metas, self.attrs, self.ids = {}, {}, {}, {}
        for i, t in enumerate(GEN.p.tiles):
            if i not in range(432, 512) and i not in (167, 168):            # not the ones that move
                for v, h, f in flips(tuple(tuple(r) for r in t)):
                    self.known.setdefault(v, (i, h, f))
        for m in CITY:
            self.metas[m], self.attrs[m] = list(TOSA.meta(m)), TOSA.attr(m)
            for e in TOSA.meta(m):
                if e & 0x3FF >= 512:
                    t = tuple(tuple(r) for r in TOSA.tile(e & 0x3FF))
                    self.tiles[(e & 0x3FF) - 512] = t
                    for v, h, f in flips(t):
                        self.known.setdefault(v, (e & 0x3FF, h, f))
        self.next_tile, self.next_meta = 1, 0x200

    def palette_for(self, cols):
        return next((i for i, p in sorted(self.pals.items()) if cols <= set(p[1:16])), None)

    def group(self, sets):
        groups = []
        for s in sorted(set(sets), key=lambda s: (-len(s), sorted(s))):
            if self.palette_for(s) is not None:
                continue
            assert len(s) <= 15, len(s)
            best = min((g for g in groups if len(g | s) <= 15), key=lambda g: len(g | s) - len(g), default=None)
            if best is None:
                groups.append(set(s))
            else:
                best |= s
        assert len(groups) <= len(self.NEW), "%d new palettes" % len(groups)
        for i, g in zip(self.NEW, groups):
            self.pals[i] = [(0, 0, 0)] + sorted(g, key=lambda c: (-sum(c), c))

    def entry(self, q):
        cols = frozenset(c for r in q for c in r if c)
        if not cols:
            return 0
        p = self.palette_for(cols)
        t = tuple(tuple(self.pals[p].index(c, 1) if c else 0 for c in r) for r in q)
        if t not in self.known:
            while self.next_tile in self.tiles:
                self.next_tile += 1
            self.tiles[self.next_tile] = t
            for v, h, f in flips(t):
                self.known.setdefault(v, (512 + self.next_tile, h, f))
        n, h, v = self.known[t]
        return n | h << 10 | v << 11 | p << 12

    def meta(self, ent, at):
        key = tuple(ent), at
        if key not in self.ids:
            while self.next_meta in self.metas:
                self.next_meta += 1
            self.ids[key] = self.next_meta
            self.metas[self.next_meta], self.attrs[self.next_meta] = list(ent), at
        return self.ids[key]


def quads(a, x, y):
    return [tuple(tuple(a.px[y * 16 + j + qy][x * 16 + qx:x * 16 + qx + 8]) for j in range(8)) for qy in (0, 8) for qx in (0, 8)]


def build():
    scenes = [marsh()] + [g() for g in GROVES]
    mud, grotto = behaviour("MB_MARSH_MUD"), behaviour("MB_HIDDEN_GROTTO")
    P = Pack()
    shoal = A.shoal()
    thick = A.Art(32, 32)                                                   # the border: willows without end
    for x0, y0 in ((0, -32), (16, -16), (-16, -16), (0, 0), (16, 16), (-16, 16)):
        thick.paste(A.SLIM, x0, y0)
    arts = [s.a for s in scenes]
    sets = [frozenset(c for r in q for c in r if c) for s in scenes for y in range(s.h) for x in range(s.w) for q in quads(s.a, x, y)]
    sets += [frozenset(c for r in q for c in r if c) for a, n in ((shoal, 1), (thick, 2)) for y in range(n) for x in range(n) for q in quads(a, x, y)]
    P.group(sets)
    sea, seaat = list(GEN.meta(SEA)[:4]), GEN.attr(SEA)
    labels = {"Shoal": P.meta(sea + [P.entry(q) for q in quads(shoal, 0, 0)], seaat)}
    stream = {}
    for c, m in CURRENT.items():
        stream[c] = P.meta(list(PAC.meta(m)), PAC.attr(m))
        assert all(e & 0x3FF in range(1008, 1016) for e in PAC.meta(m)[:4])
        labels["Current_" + {"^": "North", "v": "South", "<": "West", ">": "East"}[c]] = stream[c]
    border = [P.meta(sea + [P.entry(q) for q in quads(thick, x, y)], COVERED) | 1 << 10 for y in (0, 1) for x in (0, 1)]
    for s in scenes:
        s.cells = []
        for y in range(s.h):
            for x in range(s.w):
                p, c = (x, y), s.g[x, y]
                solid = p in s.solid
                over = [P.entry(q) for q in quads(s.a, x, y)]
                arrow = s is not scenes[0] and y == s.h - 1 and not solid
                if p in s.base and not any(over) and not arrow:
                    m = s.base[p]
                elif not any(over) and not arrow:
                    m = stream.get(c, SEA)
                else:
                    at = COVERED
                    if p in s.seams:
                        at |= grotto
                    elif not solid:
                        at |= {"T": MB_GRASS}.get(c, 0) if c in "LT" else mud if c in "Mrlud" else seaat & 0xFF
                    if arrow:
                        at = COVERED | MB_SOUTH_ARROW
                    under = list(GEN.meta(s.base[p])[:4]) if p in s.base else list(GEN.meta(0x001)[:4]) if c in "LT" and not any(over) else sea
                    m = P.meta(under + over, at)
                wet = not solid and c in ".<>^v"
                s.cells.append(m | solid << 10 | (0 if solid and s is not scenes[0] else 1 if wet else 3) << 12)
    assert max(P.metas) < 0x400, "%d metatiles" % len(P.metas)
    assert max(P.tiles) < CURRENT_SLOT, "%d tiles" % len(P.tiles)
    return scenes, P, border, labels


def tide_table(s):
    """rows for src/data/moongrove_marsh.h: the races' squares, and where the boat waits for somebody coming out of a grove"""
    m = s.m
    races = [(x, y, Z.RACE[c]) for (x, y), c in sorted(m.cell.items()) if c in Z.RACE]
    return races


def render(scenes, P, border, folder, tide="low"):
    for s, name in zip(scenes, NAMES):
        im = Image.new("RGB", (s.w * 16, s.h * 16))
        P.draw = lambda im, m, ox, oy: draw(P, im, m, ox, oy)
        for i, c in enumerate(s.cells):
            draw(P, im, c & 0x3FF, i % s.w * 16, i // s.w * 16)
        im.save(os.path.join(folder, name + ".png"))


def draw(P, im, m, ox, oy):
    ent = GEN.p.metatiles[m] if m < 512 else P.metas[m]
    for k, e in enumerate(ent):
        n = e & 0x3FF
        t = GEN.p.tiles[n] if n < 512 else PAC.tile(n) if n >= 1008 else P.tiles.get(n - 512)
        if t is None:
            continue
        pal = P.pals.get(e >> 12) or [(255, 0, 255)] * 16
        for y in range(8):
            for x in range(8):
                c = t[7 - y if e >> 11 & 1 else y][7 - x if e >> 10 & 1 else x]
                if c:
                    im.putpixel((ox + k % 2 * 8 + x, oy + k // 2 % 2 * 8 + y), tuple(pal[c]))


if __name__ == "__main__":
    k = build()
    print("%d tiles, %d metatiles, palettes %s" % (len(k[1].tiles), len(k[1].metas), sorted(k[1].pals)))
    if "--preview" in sys.argv:
        render(*k[:3], sys.argv[sys.argv.index("--preview") + 1])
    if "--write" in sys.argv:
        import marsh_install
        marsh_install.write(*k)
