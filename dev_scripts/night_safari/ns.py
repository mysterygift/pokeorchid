"""Night Safari rework: shared pieces for the mockups (and later the install).

A map is drawn as a Board: a height grid (0 ground, 1 hill, 2 high hill), a ground grid (grass, sand path,
pale path, road, water) and a list of things placed on top. `Board.cells()` turns that into a grid of cells,
each a stack of metatile references from General, Battle Garden, Tosa Reserve or the new art (art.py), plus
whether it can be walked on. Nothing here writes to the game.

    import ns; b = ns.Board(40, 32); b.hill(...); ...; ns.render(b.cells()).save(path)
"""
import math
import os
import sys
from collections import deque

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
from tsio import Pair  # noqa: E402

_PAIRS = {}


def pair(src):
    if src not in _PAIRS:
        _PAIRS[src] = Pair("primary/general", {"g": "secondary/tosa_port", "bg": "secondary/battle_garden",
                                                "tr": "secondary/tosa_reserve"}[src])
    return _PAIRS[src]


# Battle Garden's water is a darker blue than General's ponds: its blues are mapped onto General's
BG_WATER = {(56, 80, 152): (74, 115, 172), (72, 112, 168): (82, 139, 197), (104, 128, 208): (115, 189, 246),
            (168, 192, 224): (189, 205, 230), (82, 106, 213): (115, 189, 246), (106, 131, 213): (189, 205, 230)}

_IMG = {}


def meta_rgba(src, mid):
    """a metatile as a 16x16 RGBA image; colour 0 of the bottom layer stays opaque, as in the game"""
    key = (src, mid)
    if key in _IMG:
        return _IMG[key]
    p = pair(src)
    im = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
    px = im.load()
    m = p.meta(mid)
    for layer in range(2):
        for q in range(4):
            e = m[layer * 4 + q]
            t = p.tile(e & 0x3FF)
            hf, vf, pal = e >> 10 & 1, e >> 11 & 1, e >> 12
            cols = p.pal(pal)
            for y in range(8):
                for x in range(8):
                    c = t[7 - y if vf else y][7 - x if hf else x]
                    if c == 0 and layer > 0:
                        continue
                    if c == 0 and layer == 0 and pal >= 6 and src != "g":
                        # bottom-layer transparency in a secondary piece: fall back to colour 0 of pal 0
                        rgb = p.pal(0)[0]
                    else:
                        rgb = cols[c]
                    if src == "bg":
                        rgb = BG_WATER.get(rgb, rgb)
                    px[(q % 2) * 8 + x, (q // 2) * 8 + y] = rgb + (255,)
    _IMG[key] = im
    return im


NEW = {}  # name -> 16x16 RGBA overlay (art.py fills it)


def layer_img(ref):
    if ref[0] == "n":
        return NEW[ref[1]]
    return meta_rgba(ref[0], ref[1])


def cell_img(stack):
    im = Image.new("RGBA", (16, 16), (255, 0, 255, 255))
    for ref in stack:
        im.alpha_composite(layer_img(ref))
    return im


# ---------------------------------------------------------------- General's pieces
G = dict(
    grass=0x001, grass2=0x002, tall=0x00D, long=0x015, flowers=0x004,
    # sand path autotile (TL T TR / L M R / BL B BR)
    sand=[[0x118, 0x119, 0x11A], [0x120, 0x121, 0x122], [0x128, 0x129, 0x12A]],
    pale=[[0x1D0, 0x1D1, 0x1D2], [0x1D8, 0x1D9, 0x1DA], [0x1E0, 0x1E1, 0x1E2]],
    # hill on grass: outer ring, fill, and the two concave corners at the foot
    h1=dict(nw=0x068, n=0x069, ne=0x06A, w=0x070, m=0x071, e=0x072, sw=0x078, s=0x079, se=0x07A,
            csw=0x089, cse=0x074, cnw=0x071, cne=0x071),
    # a higher step on top of a hill
    h2=dict(nw=0x06B, n=0x06C, ne=0x06D, w=0x073, m=0x071, e=0x075, sw=0x07B, s=0x07C, se=0x07D,
            csw=0x089, cse=0x074, cnw=0x0DB, cne=0x0DC),
    stairs=0x0AF,
    boulder_g=[[0x083, 0x084], [0x08B, 0x08C]], boulder_h=[[0x093, 0x094], [0x09B, 0x09C]],
    rock=0x0E0,
    ledge_s=0x087, ledge_w=0x085, ledge_e=0x086,
    # surfable pond with an earth rim
    pond=dict(nw=0x0B0, n=0x0B1, ne=0x0B2, w=0x0B8, m=0x0A1, e=0x0BA, sw=0x0C0, s=0x0C1, se=0x0C2),
    falls=[0x0B3, 0x0B9, 0x0BB, 0x0BC],
    tree=[[0x00E, 0x00F], [0x016, 0x017]],
    forest_top=(0x1CE, 0x1CF), forest_a=(0x1D4, 0x1D5), forest_b=(0x1E4, 0x1E5), forest_foot=(0x1DC, 0x1DD),
)

WALK = "walk"
BLOCK = "block"
WATER = "water"


class Board:
    def __init__(self, w, h, fill="grass"):
        self.w, self.h = w, h
        self.hgt = [[0] * w for _ in range(h)]
        self.ground = [[fill] * w for _ in range(h)]   # grass, sand, pale, road, water, forest
        self.veg = [[None] * w for _ in range(h)]       # tall, long, fern, flowers
        self.props = {}                                  # (x, y) -> (stack, passable)  drawn over the autotile
        self.stairs = set()
        self.notes = {}                                  # (x, y) -> label for the key

    # ------------------------------------------------ painting
    def inb(self, x, y):
        return 0 <= x < self.w and 0 <= y < self.h

    def rect(self, grid, x0, y0, x1, y1, v):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if self.inb(x, y):
                    getattr(self, grid)[y][x] = v

    def blob(self, grid, cx, cy, rx, ry, v, wob=0.0, seed=1):
        for y in range(int(cy - ry - 2), int(cy + ry + 3)):
            for x in range(int(cx - rx - 2), int(cx + rx + 3)):
                a = math.atan2(y - cy, x - cx)
                r = 1 + wob * math.sin(3 * a + seed) * math.cos(2 * a - seed * .7)
                if ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= r * r and self.inb(x, y):
                    getattr(self, grid)[y][x] = v

    def poly(self, grid, pts, v):
        xs = [p[0] for p in pts]; ys = [p[1] for p in pts]
        for y in range(min(ys), max(ys) + 1):
            for x in range(min(xs), max(xs) + 1):
                if self.inb(x, y) and _inside(x + .5, y + .5, pts):
                    getattr(self, grid)[y][x] = v

    def line(self, grid, pts, width, v):
        """a run of cells `width` wide along straight legs between points (axis-aligned legs read best)"""
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            n = max(abs(x1 - x0), abs(y1 - y0), 1)
            for i in range(n + 1):
                x = round(x0 + (x1 - x0) * i / n); y = round(y0 + (y1 - y0) * i / n)
                for dy in range(width):
                    for dx in range(width):
                        if self.inb(x + dx, y + dy):
                            getattr(self, grid)[y + dy][x + dx] = v

    def put(self, x, y, stack, passable=False, note=None):
        self.props[(x, y)] = (stack, passable)
        if note:
            self.notes[(x, y)] = note

    # ------------------------------------------------ autotile
    def _hgt(self, x, y):
        if not self.inb(x, y):
            x = min(max(x, 0), self.w - 1); y = min(max(y, 0), self.h - 1)
        return self.hgt[y][x]

    def _hill_piece(self, x, y):
        """the cliff/fill piece for a hill cell, or None for ground"""
        h = self.hgt[y][x]
        if h <= 0:
            return None
        t = G["h1"] if h == 1 else G["h2"]
        up = lambda dx, dy: self._hgt(x + dx, y + dy) >= h  # noqa: E731
        n, s, w, e = up(0, -1), up(0, 1), up(-1, 0), up(1, 0)
        if not n and not w: return t["nw"], False
        if not n and not e: return t["ne"], False
        if not s and not w: return t["sw"], False
        if not s and not e: return t["se"], False
        if not n: return t["n"], False
        if not s: return t["s"], False
        if not w: return t["w"], False
        if not e: return t["e"], False
        if not up(-1, 1): return t["csw"], False
        if not up(1, 1): return t["cse"], False
        if not up(-1, -1): return t["cnw"], h == 1
        if not up(1, -1): return t["cne"], h == 1
        return t["m"], True

    def _auto9(self, x, y, kind, table):
        same = lambda dx, dy: (not self.inb(x + dx, y + dy)) or self.ground[y + dy][x + dx] == kind  # noqa: E731
        r = 0 if not same(0, -1) else (2 if not same(0, 1) else 1)
        c = 0 if not same(-1, 0) else (2 if not same(1, 0) else 1)
        return table[r][c]

    def _pond(self, x, y):
        same = lambda dx, dy: (not self.inb(x + dx, y + dy)) or self.ground[y + dy][x + dx] == "water"  # noqa: E731
        t = G["pond"]
        n, w, e = same(0, -1), same(-1, 0), same(1, 0)
        # the south bank is drawn in the grass below (shore()), so the last water row is an open row
        k = ("n" if not n else "") + ("w" if not w else "e" if not e else "")
        return t.get(k or "m", t["m"])

    def _shore(self, x, y):
        """grass right under water: the bank's rim along its top"""
        wat = lambda dx, dy: self.inb(x + dx, y + dy) and self.ground[y + dy][x + dx] == "water"  # noqa: E731
        if not wat(0, -1):
            return None
        if not wat(-1, -1):
            return 0x0D3
        if not wat(1, -1):
            return 0x0D4
        return 0x002

    def stair(self, x, y, tier=None, reach=5):
        """stairs on the nearest south face to (x, y) (of the given step, if tier is given), with walkable
        rock above and ground below"""
        best = None
        for yy in range(max(0, y - reach), min(self.h - 1, y + reach + 1)):
            for xx in range(max(0, x - reach), min(self.w, x + reach + 1)):
                if tier and self.hgt[yy][xx] != tier:
                    continue
                hp = self._hill_piece(xx, yy)
                if not (hp and hp[0] in (G["h1"]["s"], G["h2"]["s"])):
                    continue
                up = self._hill_piece(xx, yy - 1)
                if not (up and up[1]) or self.hgt[yy + 1][xx] >= self.hgt[yy][xx]:
                    continue
                d = abs(xx - x) + abs(yy - y)
                if best is None or d < best[0]:
                    best = (d, xx, yy)
        if not best:
            raise ValueError("no south face near %d,%d" % (x, y))
        self.stairs.add(best[1:])
        return best[1:]

    def tidy_forest(self, kind="forest"):
        """forest comes in whole trees: pairs of columns (even, odd), and at least two rows"""
        for y in range(self.h):
            for x in range(0, self.w - 1, 2):
                a, c = self.ground[y][x] == kind, self.ground[y][x + 1] == kind
                if a != c:
                    self.ground[y][x] = self.ground[y][x + 1] = kind
        for x in range(self.w):
            y = 0
            while y < self.h:
                if self.ground[y][x] == kind:
                    y1 = y
                    while y1 + 1 < self.h and self.ground[y1 + 1][x] == kind:
                        y1 += 1
                    if y1 == y and 0 < y < self.h - 1:
                        self.ground[y][x] = "grass"
                    y = y1 + 1
                else:
                    y += 1

    def smooth(self, rounds=4):
        """hills can't be thinner than 2 cells: drop cells that aren't in any 2x2 block at their height"""
        for _ in range(rounds):
            drop = []
            for y in range(self.h):
                for x in range(self.w):
                    hh = self.hgt[y][x]
                    if hh <= 0:
                        continue
                    ok = any(all(self._hgt(x + ax + i, y + ay + j) >= hh for i in (0, 1) for j in (0, 1))
                             for ax in (-1, 0) for ay in (-1, 0))
                    if not ok:
                        drop.append((x, y, hh - 1))
            for x, y, v in drop:
                self.hgt[y][x] = v
            if not drop:
                break

    def _forest(self, x, y):
        f = lambda dx, dy: (not self.inb(x + dx, y + dy)) or self.ground[y + dy][x + dx] == "forest"  # noqa: E731
        col = x % 2
        # trees are 2 cells wide on even columns and 2 rows tall; the canopy rows repeat a, b
        if not f(0, -1):
            above = self.ground[y - 1][x]
            if self.hgt[y - 1][x] >= 1:
                return (0x1EE, 0x1EF)[col]
            return G["forest_top"][col]
        if not f(0, 1):
            return G["forest_foot"][col]
        return (G["forest_a"] if (y % 2 == 0) else G["forest_b"])[col]

    def cells(self):
        """grid of (stack, kind) where kind is WALK / BLOCK / WATER"""
        out = []
        for y in range(self.h):
            row = []
            for x in range(self.w):
                g = self.ground[y][x]
                stack, kind = [], WALK
                hp = self._hill_piece(x, y)
                if hp:
                    mid, ok = hp
                    if mid == 0x071 and ok:
                        r = (x * 7919 + y * 104729) % 23
                        mid = {0: 0x0B4, 1: 0x0B6, 2: 0x0BE, 3: 0x0BF}.get(r, mid)
                    stack = [("g", mid)]
                    kind = WALK if ok else BLOCK
                    if (x, y) in self.stairs:
                        stack, kind = [("g", G["stairs"])], WALK
                elif g == "water":
                    stack, kind = [("g", self._pond(x, y))], WATER
                elif g == "forest":
                    stack, kind = [("g", self._forest(x, y))], BLOCK
                elif g == "jungle":
                    j = lambda dx, dy: (not self.inb(x + dx, y + dy)) or self.ground[y + dy][x + dx] == "jungle"  # noqa
                    stack, kind = [("g", 0x0C6 if j(0, 1) else (0x016, 0x017)[x % 2])], BLOCK
                elif g in ("sand", "pale"):
                    stack = [("g", self._auto9(x, y, g, G[g]))]
                elif g == "road":
                    stack = [("n", road_piece(self, x, y))]
                else:
                    sh = self._shore(x, y)
                    stack = [("g", sh if sh else G["grass"])]
                v = self.veg[y][x]
                if v and kind == WALK and not hp:
                    stack = [VEG[v]]
                if (x, y) in self.props:
                    st, passable = self.props[(x, y)]
                    stack = stack + list(st[1:]) if st and st[0] == "+" else list(st)
                    if passable is not None:          # None: keep what the ground below says
                        kind = passable if isinstance(passable, str) else (WALK if passable else BLOCK)
                row.append((stack, kind))
            out.append(row)
        return out


VEG = {"tall": ("g", 0x00D), "long": ("g", 0x015), "fern": ("bg", 0x215), "flowers": ("bg", 0x25F),
       "orchid": ("bg", 0x260), "jungle": ("bg", 0x259)}


def road_piece(b, x, y):
    same = lambda dx, dy: (not b.inb(x + dx, y + dy)) or b.ground[y + dy][x + dx] == "road"  # noqa: E731
    n, s, w, e = same(0, -1), same(0, 1), same(-1, 0), same(1, 0)
    k = ("n" if not n else "s" if not s else "") + ("w" if not w else "e" if not e else "")
    if not k:
        if not same(-1, -1): k = "inw"
        elif not same(1, -1): k = "ine"
        elif not same(-1, 1): k = "isw"
        elif not same(1, 1): k = "ise"
    return "road_" + (k or "m")


def _inside(x, y, pts):
    c = False
    for (x0, y0), (x1, y1) in zip(pts, pts[1:] + pts[:1]):
        if (y0 > y) != (y1 > y) and x < (x1 - x0) * (y - y0) / (y1 - y0) + x0:
            c = not c
    return c


def render(cells, scale=1):
    h, w = len(cells), len(cells[0])
    im = Image.new("RGBA", (w * 16, h * 16))
    for y, row in enumerate(cells):
        for x, (stack, _) in enumerate(row):
            im.paste(cell_img(stack), (x * 16, y * 16))
    if scale != 1:
        im = im.resize((im.width * scale, im.height * scale), Image.NEAREST)
    return im


def beam_cells(b):
    """{(x, y): "ew" or "ns"} for the board's rope bridges (kit.bridge_ew / bridge_ns)"""
    out = {}
    for d, a0, a1, fixed, windy in getattr(b, "beams", []):
        for t in range(a0, a1 + 1):
            out[(t, fixed) if d == "ew" else (fixed, t)] = d
    return out


def crossings(b, cells):
    """bridge cells with walkable path on both sides, across the bridge: people on the path go underneath
    (install.py puts them at elevation 15; src/beams.c)"""
    beams = beam_cells(b)

    def walk(x, y):
        return 0 <= y < len(cells) and 0 <= x < len(cells[0]) and cells[y][x][1] == WALK and (x, y) not in beams
    out = set()
    for d, a0, a1, fixed, windy in getattr(b, "beams", []):
        for t in range(a0, a1 + 1):
            x, y = (t, fixed) if d == "ew" else (fixed, t)
            side = [(x, y - 1), (x, y + 1)] if d == "ew" else [(x - 1, y), (x + 1, y)]
            if all(walk(*c) for c in side):
                assert t not in (a0, a1), (getattr(b, "name", "?"), "a crossing next to a landing", x, y)
                out.add((x, y))
    return out


def reach(cells, start, b=None):
    """cells reachable on foot from start (water and blocked cells stop it). With the board, as the game has its
    bridges: you only go along a beam, never on or off it across its length, and pass under it where it crosses a path"""
    h, w = len(cells), len(cells[0])
    beams = beam_cells(b) if b is not None else {}
    under = crossings(b, cells) if b is not None else set()

    def across(p, dx, dy):              # a move across a beam's length
        return beams.get(p) == ("ew" if dy else "ns")
    s0 = (start, False)                 # (cell, up on a bridge's deck)
    seen = {s0}
    q = deque([s0])
    while q:
        (x, y), deck = q.popleft()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, ny = x + dx, y + dy
            if not (0 <= nx < w and 0 <= ny < h):
                continue
            if cells[ny][nx][1] == "ledge" and dy == 1:     # hop down a ledge
                ny += 1
                if not (ny < h) or cells[ny][nx][1] != WALK:
                    continue
            if cells[ny][nx][1] != WALK:
                continue
            p, n = (x, y), (nx, ny)
            nd = deck
            if beams:
                if deck or (p not in under and p in beams):
                    if across(p, dx, dy) or (n in beams and across(n, dx, dy)):
                        continue
                    nd = n in beams
                elif n in beams:
                    if n in under and across(n, dx, dy):
                        nd = False              # walking on underneath
                    elif across(n, dx, dy):
                        continue
                    elif n in under or p in under:
                        continue                # under a bridge, the deck beside you is overhead
                    else:
                        nd = True
            s = (n, nd)
            if s not in seen:
                seen.add(s); q.append(s)
    return {p for p, _ in seen}
