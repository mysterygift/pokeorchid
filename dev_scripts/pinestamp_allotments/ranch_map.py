"""Pinestamp Ranch (farm phase 8): its tileset, put together in memory, and the layouts drawn from it.

The farm's tileset had 34 tiles left after phase 7, so the ranch gets a copy without the crops, beds and greenhouse. Whatever both maps show keeps
its slot and its block id, so they still agree where they meet (the farm's 8 west columns, the ranch's 8 east ones).

usage: .venv/bin/python -B dev_scripts/pinestamp_allotments/ranch_map.py   -> what each piece costs. mock_phase8.py draws the sheets"""
import sys
from world import *                                                         # noqa: F401,F403
import world as Wd
import ranch_art as A
import depth
from core import G3
from farm2 import grass

KIT_F = KIT["pinestamp_allotments"]
KEEP = ("Log house, 5 wide", "Log house, 4 wide", "Barn", "Tool shed", "Hay bale", "Bale stack", "Round bale", "Rain butt", "Sacks of seed", "Plot marker", "Hand pump",
        "Fence, left", "Fence, ew", "Fence, right", "Fence, ns", "Fence round a bed, 10 x 8")
SEAM = 8                                                                    # columns of the farm that the ranch's east edge shows
BARN_PAL = 11                                                               # on the farm only crops use it
OVER, SOLID, WALL, FLAT = (0x0000, 0, 3), (0x1000, 1, 0), (0x0000, 1, 0), (0x1000, 0, 3)     # layer, collision, elevation
mid = lambda c: int(c.split("/")[0], 16)                                     # noqa: E731


def farm_blocks():
    """what shows over the seam, from every state of the farm"""
    import struct
    s = set()
    for l in ("PinestampAllotments", "PinestampAllotments_Cleared", "PinestampAllotments_Built"):
        raw = open(os.path.join(ROOT, "data/layouts", l, "map.bin"), "rb").read(); d = struct.unpack("<%dH" % (len(raw) // 2), raw)
        s |= {d[y * 48 + x] & 1023 for y in range(42) for x in range(SEAM)}
    return {m for m in s if m > 511}


class Ranch:
    """the farm's tileset cut down, with the new pieces packed into the gaps"""
    def __init__(self):
        self.pair = tsio.Pair("primary/general", "secondary/pinestamp_allotments"); s = self.s = self.pair.s
        self.keep = {mid(c) for n in KEEP for r in KIT_F["prefabs"][n] for c in r if mid(c) > 511} | farm_blocks()
        self.used = {e & 1023 for m in self.keep for e in s.metatiles[m - 512] if e & 1023 > 511}
        self.kept = len(self.used)
        blank = [[0] * 8 for _ in range(8)]
        s.tiles = [t if 512 + i in self.used else blank for i, t in enumerate(s.tiles)]
        s.metatiles = [m if 512 + i in self.keep else (0,) * 8 for i, m in enumerate(s.metatiles)]
        s.attrs = [a if 512 + i in self.keep else 0 for i, a in enumerate(s.attrs)]
        if BARN_PAL in {e >> 12 for m in self.keep for e in s.metatiles[m - 512] if e & 1023 > 511}:
            print("palette %d still shows at the seam" % BARN_PAL)
        p12 = s.pals[12]; s.pals[BARN_PAL] = [A.COOL[k] if (k := {v: k for k, v in A.P12.items()}.get(c)) in ("a", "b", "c") else c for c in p12]
        self.index = {}
        anim = {*range(432, 462), *range(464, 474), *range(480, 490), *range(496, 502), *range(508, 512)}
        for i in list(range(512)) + sorted(self.used):
            t = tuple(map(tuple, self.pair.tile(i)))
            if i not in anim and any(map(any, t)):
                self.index.setdefault(t, i)
        self.free = [512 + i for i in range(1, 496) if 512 + i not in self.used]
        self.gaps = [512 + i for i in range(1, 512) if 512 + i not in self.keep]
        self.cells, self.kit, self.count = {}, {}, {}
        for n in KEEP:
            self.kit[n] = KIT_F["prefabs"][n]
        for n, (a, base, pal) in A.pieces().items():
            self.add(n, a, base, pal)

    def entry(self, px, pal):
        if not any(c for r in px for c in r):
            return None
        cols = self.pair.pal(12 if pal == BARN_PAL else pal)                     # drawn in the barn's reds, shown in palette 11's blues
        k = tuple(tuple(cols.index(c, 1) if c else 0 for c in r) for r in px)               # a colour that isn't in the palette stops here
        h = tuple(r[::-1] for r in k)
        for v, f in ((k, 0), (h, 1 << 10), (k[::-1], 1 << 11), (h[::-1], 3 << 10)):
            if v in self.index:
                return self.index[v] | f | pal << 12
        i = self.free.pop(0); self.s.tiles[i - 512] = [list(r) for r in k]; self.index[k] = i
        return i | pal << 12

    def add(self, name, a, base, pal):
        before = len(self.free), len(self.gaps); rows = []
        shade = {c for c in depth.ground_shadow(*base, 3) if 0 <= c[0] < a.w and 0 <= c[1] < a.h and a.px[c[1]][c[0]] is None} if base else set()
        w, h = a.w // 16, a.h // 16
        for cy in range(h):
            row = []
            for cx in range(w):
                lo, hi = [], []
                for q in range(4):
                    x0, y0 = cx * 16 + q % 2 * 8, cy * 16 + q // 2 * 8; px = [[a.px[y0 + j][x0 + i] for i in range(8)] for j in range(8)]
                    flat = name == "Worn grass"
                    if flat:
                        px = [[c or grass(x0 + i, y0 + j) for i, c in enumerate(r)] for j, r in enumerate(px)]
                    dark = any((x0 + i, y0 + j) in shade for i in range(8) for j in range(8))
                    g = self.entry([[G3 if (x0 + i, y0 + j) in shade else grass(x0 + i, y0 + j) for i in range(8)] for j in range(8)], 2) if dark else self.pair.meta(GRASS)[q]
                    e = self.entry(px, pal)
                    lo.append(e if flat else g); hi.append(0 if flat or e is None else e)
                kind = FLAT if name == "Worn grass" else SOLID if cy == h - 1 or (h == 2 and name == "Hay rack" and cy) else OVER if cy == 0 and h > 1 else WALL
                if not any(hi) and kind != FLAT:
                    kind = FLAT
                if name == "Gate, open":
                    kind = SOLID
                key = tuple(lo + hi), kind[0]
                if key not in self.cells:
                    m = self.gaps.pop(0); self.cells[key] = m; self.s.metatiles[m - 512], self.s.attrs[m - 512] = key
                row.append("%#05x/%d/%d" % ((self.cells[key],) + kind[1:]) if any(hi) or dark or kind == FLAT else "0x001/0/3")
            rows.append(row)
        self.kit[name] = rows; self.count[name] = before[0] - len(self.free), before[1] - len(self.gaps)


class RanchWorld(World):
    def __init__(self, tiles):
        super().__init__(48, 42); self.t = tiles; self.pair = tiles.pair; self.placed = []

    def piece(self, name, x, y, skip_grass=False):
        for j, r in enumerate(self.t.kit[name]):
            for i, c in enumerate(r):
                if mid(c) != GRASS:
                    self.set(x + i, y + j, mid(c))
        self.placed.append((name, x, y))

    def worn(self, x0, y0, x1, y1):
        K_ = self.t.kit["Worn grass"]
        for x in range(x0, x1 + 1):
            for y in range(y0, y1 + 1):
                if self.g.get((x, y)) == GRASS:
                    self.set(x, y, mid(K_[0 if y == y0 else 2 if y == y1 else 1][0 if x == x0 else 2 if x == x1 else 1]))

    def paddock(self, x0, y0, x1, y1, gate, side="s", leaves="open"):
        """a fence with a gate two cells wide at gate, gate + 1"""
        w = RanchWorld.Dummy(self); pen(w, x0, y0, x1, y1, gate, side)
        y = y0 if side == "n" else y1
        K_ = self.t.kit
        left, right, ns = (mid(K_["Fence, " + k][0][0]) for k in ("left", "right", "ns"))
        self.set(gate - 1, y, right), self.set(gate + 2, y, left)
        if leaves == "shut":
            self.piece("Gate, shut", gate, y)
        else:
            self.set(gate, y, GRASS), self.set(gate + 1, y, GRASS)
            d = 1 if side == "n" else -1
            self.piece("Gate, open", gate - 1, y + d), self.piece("Gate, open", gate + 2, y + d)

    class Dummy:
        def __init__(self, w):
            self.w = w

        def set(self, x, y, m):
            self.w.set(x, y, m)


HERD = (("wooloo", "left"), ("wooloo", "down"), ("mareep", "right"), ("miltank", "left"), ("ponyta", "left"), ("ponyta", "down"))


def base(t, roads, trees, flowers, banks=(), fences=()):
    w = RanchWorld(t); w.road(roads)
    e = [(x, 0) for x in range(0, 48, 2)] + [(x, 40) for x in range(0, 48, 2)] + [(0, y) for y in range(2, 40, 2)] + [(46, y) for y in range(2, 40, 2) if y not in (14, 16)]
    w.trees(e + [c for c in trees if c not in e])
    for b in banks:
        strip_of(w, *b)
    for f in fences:
        fence(w, *f)
    for c in flowers:
        if w.g.get(c) == GRASS:
            w.set(*c, 4)
    return w


def animals(w, cells):
    for (n, f), (x, y) in zip(HERD, cells):
        w.mon(n, x, y, f)


def layout_a(t, stage):
    """the yard on a low bank along the top, paddocks below: the plan approved in December, tidied up"""
    full, first = stage == "full", stage != "open"
    roads = [(22 if not full else 5, 15, 47, 16), (28, 11, 36, 12), (34, 13, 35, 14)]
    if full:
        roads += [(4, 8, 24, 9), (14, 10, 15, 14), (36, 8, 41, 9), (35, 8, 36, 12), (21, 17, 22, 31), (23, 30, 33, 31)]
    trees = [(2, 2), (24, 2), (26, 2), (24, 4), (26, 4), (28, 2), (34, 2), (44, 2), (44, 4), (42, 2), (44, 10), (44, 12), (2, 14), (2, 36), (2, 38), (4, 38), (44, 18), (44, 36), (44, 38), (42, 38), (40, 10), (30, 2), (32, 2),
             (42, 20), (26, 6), (16, 2), (12, 2), (14, 2), (2, 12)]
    if not full:
        trees += [(4, 2), (6, 4), (8, 2), (10, 4), (4, 6), (8, 6), (18, 2), (20, 4), (22, 6), (12, 6), (4, 10), (10, 10), (14, 8), (18, 8), (6, 14), (12, 14), (16, 12), (4, 18), (8, 20), (12, 24), (4, 26), (16, 20), (6, 32),
                  (14, 32), (10, 36), (18, 28), (18, 36), (26, 34), (34, 36), (36, 2), (38, 4)]
    else:
        trees += [(12, 24), (2, 32), (4, 34), (6, 36), (22, 36), (24, 34), (14, 36), (38, 2)]
    w = base(t, roads, trees, [(24, 9), (25, 11), (27, 18), (38, 11), (39, 13), (31, 13), (6, 33), (9, 32), (12, 35), (16, 33), (24, 28), (25, 33), (41, 31), (42, 32), (24, 18), (40, 17), (23, 13)],
             [(26, 33, 13), (36, 39, 13)] + ([(4, 13, 13), (16, 23, 13)] if full else []), [(37, 39, 12)] + ([(4, 12, 12), (17, 23, 12)] if full else []))
    P_ = w.piece
    P_("Barn, open" if first else "Barn", 28, 6); P_("Round bale", 33, 8); w.set(43, 14, SIGN)
    if first:
        w.paddock(25, 19, 40, 29, 31, "n"); P_("Feed bin", 27, 9); P_("Bale stack", 26, 13)
        w.worn(31, 22, 35, 25); w.worn(36, 25, 38, 27); P_("Hay rack", 37, 20); P_("Trough, full", 27, 21); P_("Sign, fleece", 34, 18); P_("Rain butt", 26, 26)
        animals(w, [(33, 23), (35, 25), (29, 25), (38, 25), (31, 27), (36, 22)] if full else [(33, 23), (35, 25)])
    else:
        P_("Plot marker", 32, 19); w.trees([(26, 24), (36, 24)])
    if full:
        P_("Big barn", 3, 3); P_("Bale stack", 10, 6); P_("Tool shed", 12, 4); P_("Nest", 15, 8 - 1); P_("Sign, egg", 11, 10); P_("Milking shed", 18, 3); P_("Milk churn", 17, 7); P_("Milk churn", 23, 7)
        P_("Log house, 5 wide", 36, 4); P_("Sign, bed", 34, 7); P_("Hand pump", 37, 10)
        w.paddock(4, 19, 18, 30, 11, "n"); w.worn(8, 21, 13, 24); w.worn(13, 26, 16, 28); pond(w, 6, 26, 10, 28); P_("Trough, full", 15, 21); P_("Hay rack", 5, 20); P_("Sign, fleece", 14, 18)
        w.road([(30, 34, 37, 36)]); pen(w, 28, 32, 39, 38, 33, "n")
        P_("Sign, rosette", 35, 31)
    w.who("expert_m", 37, 17, "left") if first else w.who("expert_m", 34, 17, "down")
    w.player(32, 21 if first else 18, "right" if first else "up")
    return w


def layout_b(t, stage):
    """one wide farmyard with a building on every side, like a village square; paddocks south of it"""
    full, first = stage == "full", stage != "open"
    roads = [(24 if not full else 12, 15, 47, 16), (26, 10, 33, 16)]
    if full:
        roads += [(12, 11, 33, 16), (17, 8, 24, 10), (4, 14, 11, 15), (34, 12, 41, 13), (22, 17, 23, 34)]
    trees = [(2, 2), (4, 2), (6, 2), (2, 4), (2, 6), (12, 2), (14, 2), (24, 2), (24, 4), (34, 2), (34, 4), (44, 2), (44, 4), (42, 2), (44, 10), (44, 12), (44, 18), (42, 18), (2, 16), (2, 34), (2, 36), (2, 38), (44, 36), (44, 38), (42, 38), (10, 4), (12, 4), (8, 6), (38, 5), (40, 5)]
    if not full:
        trees += [(6, 6), (16, 4), (20, 2), (20, 6), (12, 8), (4, 10), (8, 12), (16, 10), (20, 12), (12, 14), (18, 16), (6, 18), (10, 22), (16, 22), (4, 26), (14, 28), (20, 26), (8, 32), (18, 34), (24, 36), (30, 34), (36, 34), (36, 8)]
    else:
        trees += [(4, 34), (12, 24), (36, 34), (38, 36), (10, 36), (34, 22)]
    w = base(t, roads, trees, [(25, 9), (34, 13), (35, 14), (10, 11), (11, 9), (3, 17), (21, 18), (24, 18), (25, 33), (40, 33), (41, 34), (6, 33), (8, 34), (42, 14), (43, 17)], [], [(36, 41, 14)] if False else [])
    P_ = w.piece
    P_("Barn, open" if first else "Barn", 27, 5); w.set(42, 14, SIGN); P_("Round bale", 32, 8)
    if first:
        w.paddock(26, 19, 41, 31, 30, "n"); P_("Feed bin", 26, 8); w.worn(29, 21, 34, 24); w.worn(36, 25, 39, 28); P_("Trough, full", 37, 21); P_("Hay rack", 27, 25); P_("Sign, fleece", 33, 18); P_("Rain butt", 40, 28)
        animals(w, [(32, 23), (34, 24), (37, 27), (31, 28), (38, 24), (35, 29)] if full else [(32, 23), (34, 24)])
    else:
        P_("Plot marker", 31, 19); w.trees([(28, 26), (36, 24)])
    if full:
        P_("Milking shed", 18, 3); P_("Milk churn", 17, 7); P_("Milk churn", 23, 7); P_("Big barn", 4, 9); P_("Bale stack", 2, 12); P_("Log house, 5 wide", 35, 8); P_("Sign, bed", 40, 11); P_("Tool shed", 13, 7); P_("Nest", 16, 10); P_("Sign, egg", 12, 10)
        P_("Hand pump", 25, 8); w.misc("tractor", 290, 15, 2); w.misc("wagon", 226, 14, 0)
        w.paddock(4, 19, 19, 31, 12, "n"); w.worn(7, 21, 13, 25); w.worn(14, 27, 17, 29); P_("Trough, full", 15, 21); P_("Hay rack", 5, 20); pond(w, 5, 27, 9, 29); P_("Sign, fleece", 15, 18)
        w.road([(17, 35, 28, 36)]); pen(w, 15, 33, 30, 38, 22, "n"); w.set(23, 33, SAND + 1); w.set(22, 33, SAND - 1); w.set(24, 33, mid(t.kit["Fence, left"][0][0])); w.set(22, 34, SAND), w.set(23, 34, SAND); w.set(22, 35, SAND), w.set(23, 35, SAND)
        P_("Sign, rosette", 20, 32)
    w.who("expert_m", 35, 17, "left") if first else w.who("expert_m", 33, 18, "left")
    w.player(31, 21 if first else 18, "right" if first else "up")
    return w


def layout_c(t, stage):
    """a lane through meadows: the first paddock runs along the road as you come in, the barns stand back round a yard to the west"""
    full, first = stage == "full", stage != "open"
    roads = [(14 if not full else 6, 15, 47, 16), (14, 10, 21, 16)]
    if full:
        roads += [(4, 10, 21, 11), (6, 12, 7, 28), (8, 27, 20, 28), (30, 17, 31, 20), (26, 21, 37, 22), (26, 23, 27, 25)]
    trees = [(2, 2), (22, 2), (24, 2), (44, 2), (44, 4), (44, 12), (42, 2), (2, 14), (2, 16), (2, 36), (2, 38), (44, 18), (44, 20), (44, 38), (42, 38), (44, 36), (2, 8), (22, 4), (40, 2), (12, 2), (26, 2), (28, 2), (36, 2)]
    if not full:
        trees += [(4, 4), (6, 8), (10, 6), (4, 12), (10, 12), (6, 20), (12, 18), (4, 24), (10, 26), (18, 22), (16, 30), (6, 32), (22, 28), (28, 24), (34, 20), (38, 26), (30, 32), (38, 34), (24, 36), (14, 36), (26, 18)]
    else:
        trees += [(2, 20), (2, 26), (22, 22), (40, 24), (42, 24), (2, 32), (4, 34)]
    w = base(t, roads, trees, [(23, 12), (24, 14), (12, 12), (42, 14), (38, 17), (23, 19), (26, 19), (9, 13), (10, 21), (36, 18), (25, 30), (5, 30)], [(8, 13, 18), (16, 25, 18)] if full else [(16, 25, 18)], [])
    P_ = w.piece
    P_("Barn, open" if first else "Barn", 15, 5); P_("Round bale", 20, 8); w.set(43, 17, SIGN)
    if first:
        w.paddock(25, 4, 41, 13, 30, "s"); P_("Feed bin", 14, 8); w.worn(28, 7, 33, 10); w.worn(36, 6, 39, 9); P_("Trough, full", 26, 6); P_("Hay rack", 34, 5); P_("Sign, fleece", 33, 14); P_("Rain butt", 26, 11)
        animals(w, [(31, 9), (33, 10), (28, 8), (38, 10), (36, 8), (28, 11)] if full else [(31, 9), (33, 10)])
    else:
        P_("Plot marker", 31, 13); w.trees([(28, 6), (36, 8)])
    if full:
        P_("Big barn", 4, 5); P_("Bale stack", 12, 7); P_("Milking shed", 9, 20 + 2); P_("Milk churn", 8, 26); P_("Tool shed", 17, 23); P_("Nest", 16, 26); P_("Sign, egg", 20, 26); P_("Log house, 5 wide", 28, 17 + 1 + 0) if False else None
        P_("Log house, 5 wide", 33, 17); P_("Sign, bed", 32, 19)
        w.paddock(23, 27, 41, 38, 27, "n"); w.worn(26, 29, 32, 32); w.worn(34, 33, 38, 36); P_("Trough, full", 34, 29); P_("Hay rack", 38, 28); pond(w, 26, 34, 30, 36); P_("Sign, fleece", 30, 26)
        w.road([(8, 33, 17, 36)]); pen(w, 6, 31, 19, 38, 12, "n"); P_("Sign, rosette", 14, 30); P_("Hand pump", 22, 9)
    w.who("expert_m", 34, 15, "left") if first else w.who("expert_m", 33, 15, "left")
    w.player(31, 11 if first else 15, "up")
    return w


if __name__ == "__main__":
    t = Ranch()
    print("kept %d tiles, %d blocks; now %d tiles and %d blocks free" % (t.kept, len(t.keep), len(t.free), len(t.gaps)))
    for n, c in t.count.items():
        print("  %-20s %3d tiles %3d blocks" % (n, *c))
