#!/usr/bin/env python3
"""Install the Battle Park as a theme park: its own pair of tilesets and a new 64 x 76 layout. Close Porymap first.

The drawing is bigisland.park(). Every piece keeps the tiles and layers of the map it came from, and only the ground under it changes, so it
costs no new tiles unless the old ground was painted into it.

The park only meets other maps through doors, so it has a primary of its own too: gTileset_BattleParkPrimary is gTileset_General with the
pieces the park doesn't use taken out and the park's tiles in their slots. General's pieces keep their numbers. Palette 6 is free, for the
Ferris wheel.

usage: .venv/bin/python -B dev_scripts/battle_resort/install_park.py [--dry]"""
import os
import struct
import sys
from collections import Counter

import bigisland as B
import mockups as m
from install_coast import layout, picture
from PIL import Image

PRI, SEC = "data/tilesets/primary/battle_park", "data/tilesets/secondary/battle_park"
BF, BW, FEST, PINE, SLATE, TOSA = ("gTileset_" + n for n in ("BattleFrontierOutsideEast", "BattleFrontierOutsideWest", "PinestampFestival", "Pinestamp", "Slateport", "TosaPort"))
# whose palettes go where. General's blue and yellow (4) is the Mart's, and there's no Mart here
SLOT = {(t, n): n for t in (BF, BW) for n in (9, 10, 11, 12)} | {(t, n): s for t in (FEST, PINE) for n, s in ((8, 8), (9, 7), (10, 4))}
SOLID, GROUND, COVERED = 1 << 10, 3 << 12, 0x1000
ANIMATED = {*range(432, 462), *range(464, 474), *range(480, 490), *range(496, 502), *range(508, 512)}
DOORS = {"factory": (11, 38), "spire": (31, 16), "dungeon": (52, 18), "club": (10, 18), "market": (51, 54), "garden": (53, 36), "centre": (14, 57), "gateway": (31, 71)}
HEDGE, FOOT, BLOOM, SIGN = 14, 22, 4, 3

full = lambda t: all(map(all, t))
some = lambda t: any(map(any, t))


def colours(pr, e):
    t, p = pr.tile(e & 1023), pr.pal(e >> 12)
    return [[tuple(p[c]) if (c := t[7 - j if e & 0x800 else j][7 - i if e & 0x400 else i]) else 0 for i in range(8)] for j in range(8)]


def over(a, b):
    return [[y or x for x, y in zip(r, s)] for r, s in zip(a, b)]


class Set:
    def __init__(self, wanted=()):
        self.gen = m.pair(BF)
        self.tiles = {512: ((0,) * 8,) * 8}
        self.index, self.blocks, self.ids, self.kept = {}, {}, {}, set()
        self.pals = [list(self.gen.pal(n)) for n in range(16)]
        for (t, n), s in SLOT.items():
            if t in (FEST, BF):
                self.pals[s] = list(m.pair(t).pal(n))
        self.used = set(ANIMATED) | {0} | set(wanted)
        for i in range(512):
            if i not in ANIMATED:
                self.index.setdefault(tuple(map(tuple, self.gen.tile(i))), i)
        self.by, self.shared = Counter(), set()

    def tile(self, n):
        return self.tiles.get(n) or self.gen.tile(n)

    def pal(self, n):
        return self.pals[n]

    def meta(self, v):
        return self.blocks[v][0] if v in self.blocks else self.gen.meta(v)

    def general(self, mt):
        """one of General's own blocks, at its own number"""
        if mt not in self.kept:
            self.kept.add(mt)
            for e in self.gen.meta(mt):
                assert e & 1023 < 512 and e & 1023 not in self.tiles, mt
                self.used.add(e & 1023)
        return mt

    def place(self, t, pal, who):
        t = tuple(map(tuple, t))
        h = tuple(r[::-1] for r in t)
        for v, f in ((t, 0), (h, 0x400), (t[::-1], 0x800), (h[::-1], 0xC00)):
            i = self.index.get(v)
            if i is not None:
                self.used.add(i)
                if i < 512 and i not in self.tiles:
                    self.shared.add(i)
                return i | f | pal << 12
        i = next((i for i in range(513, 1008) if i not in self.tiles), None) or next(i for i in range(1, 512) if i not in self.used and i not in self.tiles)
        self.index = {k: v for k, v in self.index.items() if v != i} if i < 512 else self.index
        self.tiles[i], self.index[t] = t, i
        self.used.add(i)
        self.by[who] += 1
        return i | pal << 12

    def old(self, ts, e, who):
        """a source map's own tile, in its own palette"""
        pr, p = m.pair(ts), e >> 12
        if not some(pr.tile(e & 1023)):
            return 0
        if e & 1023 in ANIMATED:
            return e
        if p > 5 and (ts, p) not in SLOT:                         # its palette isn't here: the same colours out of another
            return self.new(colours(pr, e), who, True)
        t = pr.tile(e & 1023)
        return self.place([[t[7 - j if e & 0x800 else j][7 - i if e & 0x400 else i] for i in range(8)] for j in range(8)], p if p < 6 else SLOT[ts, p], who)

    def new(self, px, who, near=False):
        cs = {c for r in px for c in r if c}
        fit = [n for n in (*range(6), *range(7, 13)) if cs <= set(map(tuple, self.pals[n][1:]))]
        if not fit:
            if not near:
                return None
            d = lambda a, b: sum((x - y) ** 2 for x, y in zip(a, b))
            n = min((*range(6), *range(7, 13)), key=lambda n: sum(min(d(c, k) for k in self.pals[n][1:]) for c in cs))
            px = [[c and min(map(tuple, self.pals[n][1:]), key=lambda k: d(c, k)) for c in r] for r in px]
            fit = [n]
        p = [tuple(c) for c in self.pals[fit[0]]]
        return self.place([[p.index(tuple(c), 1) if c else 0 for c in r] for r in px], fit[0], who)

    def block(self, es, attr):
        k = tuple(es), attr
        if k not in self.ids:
            self.ids[k] = i = 513 + len(self.ids)
            self.blocks[i] = k
        return self.ids[k]


def ground(r, x, y):
    """the block under everything: a General one, or the chequered paving (its number in gTileset_BattleFrontierOutsideEast)"""
    if (x, y) in r.top_ids:
        return r.top_ids[x, y]
    ch = r.g[y][x]
    if ch == "f":
        last = y + 1 < r.h and r.g[y + 1][x] != "f"
        return (468, 469, 484, 485)[y % 2 * 2 + x % 2] - (8 if last and y % 2 else 0)
    if ch == "a":
        o = lambda i, j: 0 <= x + i < r.w and 0 <= y + j < r.h and r.at(x + i, y + j) not in "ac"
        return (272 if o(0, 1) else 256 if o(0, -1) else 264) + (0 if o(-1, 0) else 2 if o(1, 0) else 1)
    return 1


def on_top(x, y, who, mt):
    """squares that the old maps let people walk behind, which here would put them on top of the building"""
    if 23 <= x <= 39 and y < 18:                                  # the Spire: its forecourt is open, its brick isn't
        return not 26 <= x <= 36
    return 4 <= x <= 18 and y < 39 or 47 <= x <= 58 and y == 32 or who == "SNAKE" and 944 <= mt <= 1019 and not (x == 52 and y > 17)


def own(s, mt):
    """a General block that draws only with General's tiles"""
    return mt < 512 and all(e & 1023 < 512 and e >> 12 < 6 or not e & 1023 for e in s.gen.meta(mt))


def lay(wanted=()):
    """wanted: General's tiles that the pieces turn out to share, so nothing is put over them"""
    r, s, bad = B.park(), Set(wanted), Counter()
    names = {id(v): k for k, v in vars(B).items() if isinstance(v, Image.Image)}
    single = {B.cut(B.meta(i)).tobytes(): i for i in (HEDGE, FOOT, BLOOM, SIGN, 198, 23)}
    g = [[0] * r.w for _ in range(r.h)]
    # General's own pieces first, so their slots are spoken for
    for y in range(r.h):
        for x in range(r.w):
            b = ground(r, x, y)
            if b < 512:
                g[y][x] = s.general(b) | (SOLID if b > 460 else GROUND)
    for x, y in sorted(r.tr, key=lambda t: t[1]):                  # free-standing trees
        for j, row in enumerate(((462, 463), (468, 469), (476, 477))):
            for i, v in enumerate(row):
                if y + j >= r.h:
                    continue
                under = g[y + j][x + i] & 1023
                if j == 0 and under in (476, 477, 484, 485):       # its top against the foot of the tree behind
                    v = 484 + i
                g[y + j][x + i] = s.general(v) | (GROUND if v < 464 else SOLID)
    pieces = []
    for im, x0, y0, how in r.pieces:
        if im.size == (32, 32) and getattr(im, "src", None) is None:
            continue                                               # the Pokémon, who are people, not ground
        mt = single.get(im.tobytes()) if im.size == (16, 16) else None
        if mt and ground(r, int(x0), int(y0)) == 1:
            g[int(y0)][int(x0)] = s.general(mt) | (GROUND if mt == BLOOM else SOLID)
        else:
            if mt:                                                 # a sign on the path
                im.src = BF, [[(mt, False)]]
            pieces.append((im, int(x0), int(y0)))
    for im, x0, y0 in pieces:                                      # General's blocks inside the pieces
        for j, row in enumerate(im.src[1]):
            for i, (mt, walk) in enumerate(row):
                if own(s, mt):
                    s.general(mt)
    for (x, y), mt in r.top_ids.items():
        if mt > 511:
            g[y][x] = s.block([s.old(BF, e, "paving") for e in m.pair(BF).meta(mt)], 0) | GROUND
    for im, x0, y0 in sorted(pieces, key=lambda t: t[2] * 16 + t[0].height):
        ts, rows = im.src
        pr, p, who = m.pair(ts), im.convert("RGBA").load(), names.get(id(im), f"{ts[9:]} {rows[0][0][0]}")
        for j, row in enumerate(rows):
            for i, (mt, walk) in enumerate(row):
                x, y = x0 + i, y0 + j
                if not any(p[i * 16 + a, j * 16 + b][3] for a in range(16) for b in range(16)):
                    continue
                if own(s, mt) and ground(r, x, y) == 1 and who not in ("ARCH", "FLAG"):
                    g[y][x] = mt | (GROUND if walk and not on_top(x, y, who, mt) else SOLID)
                    continue
                below, me, out = s.meta(g[y][x] & 1023), pr.meta(mt), []
                shade = ts == PINE and j == 0                      # a parasol: people walk behind it
                over_people = shade or walk and not pr.attr(mt) & 0xF000 and who in ("ARCH", "FLAG")
                for q in range(4):
                    X, Y = i * 16 + q % 2 * 8, j * 16 + q // 2 * 8
                    lf = [[p[X + a, Y + b][:3] if p[X + a, Y + b][3] else 0 for a in range(8)] for b in range(8)]
                    gr = over(colours(s, below[q]), colours(s, below[q + 4])) if below[q + 4] & 1023 else colours(s, below[q])
                    b, t = colours(pr, me[q]), colours(pr, me[q + 4])
                    want = over(gr, lf)
                    if not some(lf):
                        out.append((below[q], below[q + 4]))
                        continue
                    if below[q + 4] & 1023:
                        print("  two things at", (x, y), who)
                    if over(gr, t) == want:
                        out.append((below[q], s.old(ts, me[q + 4], who)))
                    elif over(b, t) == want and not over_people:
                        out.append((s.old(ts, me[q + 4], who), 0) if full(t) else (s.old(ts, me[q], who), s.old(ts, me[q + 4], who)))
                    else:
                        e = s.new(lf, who)
                        low = s.new([[0 if u else c for c, u in zip(*z)] for z in zip(want, t)], who) if e is None and some(t) else None
                        if low is not None:                        # two palettes: the lower one painted with its new ground
                            out.append((low, s.old(ts, me[q + 4], who)))
                            continue
                        if e is None:
                            bad[who] += 1
                            e = s.new(lf, who, True)
                        out.append((e, 0) if full(lf) and not over_people else (below[q], e))
                walk = walk and not on_top(x, y, who, mt) or shade
                attr = pr.attr(mt) & 0xFF | (0 if over_people else COVERED)
                g[y][x] = s.block([a for a, _ in out] + [b for _, b in out], attr) | (GROUND if walk else SOLID)
    g[37][51], g[38][51] = g[37][55], SIGN | SOLID                 # the Garden's sign stood in a hole in its decking
    for n, (x, y) in DOORS.items():
        c = g[y][x]
        a = s.blocks[c & 1023][1] if c & 1023 in s.blocks else s.gen.attr(c & 1023)
        assert a & 0xFF in (0x60, 0x65, 0x69), (n, hex(a), c & 1023)
        g[y][x] = c & 1023 | (SOLID if a & 0xFF == 0x69 else GROUND if a & 0xFF == 0x65 else 0)
        print(f"  {n:8} {x, y} block {hex(c & 1023)} behaviour {hex(a & 0xFF)}")
    for i in (468, 469, 484, 485):
        s.general(i)
    return r, s, g, bad


def tileset(out, tiles, metas, attrs, pals):
    os.makedirs(out + "/palettes", exist_ok=True)
    im = Image.new("P", (128, 256), 0)
    im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
    px = im.load()
    for n, t in enumerate(tiles):
        for j in range(8):
            for i in range(8):
                px[n % 16 * 8 + i, n // 16 * 8 + j] = t[j][i] if t else 0
    im.save(out + "/tiles.png", bits=4)
    open(out + "/metatiles.bin", "wb").write(struct.pack("<4096H", *(e for v in metas for e in v)))
    open(out + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *attrs))
    for n in range(16):
        open(out + "/palettes/%02d.pal" % n, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in pals[n]))


def main():
    s = lay()[1]
    r, s, g, bad = lay({i for i in s.used if i < 512 and i not in s.tiles} | {i for i in s.shared})
    keep = {e & 1023 for mt in s.kept for e in s.gen.meta(mt)}
    assert not keep & set(s.tiles), "a kept General block lost a tile"
    print("secondary tiles", sum(512 <= i for i in s.tiles), "of 496, in General's slots", sum(i < 512 for i in s.tiles), "with", 512 - len(s.used & set(range(512))), "left | blocks", len(s.blocks))
    print("matched to near colours:", dict(bad))
    print(s.by.most_common())
    use = Counter(e >> 12 for k, _ in s.blocks.values() for e in k if e & 1023) + Counter(e >> 12 for mt in s.kept for e in s.gen.meta(mt) if e & 1023)
    print("palettes", sorted(use.items()))
    if "--dry" not in sys.argv and open("data/layouts/layouts.json").read().count("gTileset_BattleParkPrimary"):
        raise SystemExit("already installed: edit the park in Porymap instead")
    root = "" if "--dry" not in sys.argv else os.environ.get("DRY", "/private/tmp") + "/"
    blank = (0,) * 8
    tileset(root + PRI, [s.tiles.get(i) or (s.gen.tile(i) if i in s.used else None) for i in range(512)],
            [s.gen.meta(i) if i in s.kept else blank for i in range(512)], [s.gen.attr(i) if i in s.kept else 0 for i in range(512)], s.pals)
    tileset(root + SEC, [s.tiles.get(i) for i in range(512, 1024)], [s.blocks[i][0] if i in s.blocks else blank for i in range(512, 1024)],
            [s.blocks[i][1] if i in s.blocks else 0 for i in range(512, 1024)], s.pals)
    import tsio
    old = tsio.ROOT
    if root:
        tsio.ROOT = root
        os.makedirs(root + "data/tilesets", exist_ok=True)
    im = picture(g, "secondary/battle_park", "primary/battle_park")
    tsio.ROOT = old
    im.save((root or "") + ("park.png" if root else m.OUT + "installed_PoketopiaPark.png"))
    r.pp = []
    r.ov = [o for o in r.ov if not (o[0].size == (32, 32) and o[1] % 16)]
    want = r.draw()
    a, b = im.load(), want.convert("RGB").load()
    diff = Counter((x // 16, y // 16) for y in range(im.height) for x in range(im.width) if a[x, y] != b[x, y])
    print("squares unlike the drawing", len(diff), sorted(diff.items(), key=lambda t: t[0][::-1])[:80])
    if not root:
        layout("PoketopiaPark", g)


if __name__ == "__main__":
    main()
