"""Install the approved city: gTileset_JuranCity, the 76 by 52 layout, its people and signs. Close Porymap first.

The tileset starts as gTileset_TosaPort's copy: every block and tile the old town uses keeps its id and slot (Route 310 draws Juran's top rows with
TosaPort's, so they must agree); everything else is dropped, and the new art goes in the gaps. gTileset_TosaPort itself isn't touched.
Palettes 8, 10 and 12, which the old town never used, become the casino's velvet, the towers' glass and the flats. Tiles 496-511 are for opening doors.

usage: .venv/bin/python -B dev_scripts/juran_city/install.py [--check]"""
import json
import os
import struct
import sys
from collections import Counter

from PIL import Image

import city as C
import kit
from kit import ROOT

TOSA, RUST, W, H, GRASS = C.TOSA, C.RUST, C.W, C.H, C.GRASS
OUT = os.path.join(ROOT, "data/tilesets/secondary/juran_city")
LAYOUT = os.path.join(ROOT, "data/layouts/JuranCity")
SLOT = {"velvet": 8, "glass": 10, "flats": 12}
GLOW = {"velvet": "CmYW", "glass": "cCY", "flats": "c"}       # what stays lit at night
NORMAL, COVERED, DOOR = 0x0000, 0x1000, 0x60                      # MB_NON_ANIMATED_DOOR
FRONT, STAFF = (55, 24), (48, 17)                                 # the casino's doors
REF = os.path.join(kit.HERE, "ref", "JuranCity_60x46.bin")        # the town as it was


def variants(t):
    h = tuple(r[::-1] for r in t)
    return [(t, 0), (h, 1 << 10), (t[::-1], 1 << 11), (h[::-1], 3 << 10)]


class Pack:
    def __init__(self, city):
        self.tiles, self.meta, self.attrs = [None] * 512, {}, {}
        self.index, self.cells = {}, {}
        for i, t in enumerate(TOSA.p.tiles):                      # General's own cost nothing, unless they move
            t = tuple(map(tuple, t))
            if any(map(any, t)) and not (432 <= i < 462 or 464 <= i < 474 or 480 <= i < 490 or 496 <= i < 502 or 508 <= i):
                self.index.setdefault(t, i)
        for m in sorted({v for r in city.m for v in r if v >= 512}):
            self.meta[m], self.attrs[m] = tuple(TOSA.meta(m)), TOSA.attr(m)
            for e in TOSA.meta(m):
                n = e & 0x3FF
                if n >= 512:
                    self.tiles[n - 512] = tuple(map(tuple, TOSA.tile(n)))
        for i, t in enumerate(self.tiles):
            if t and any(map(any, t)):
                self.index.setdefault(t, 512 + i)
        self.tiles[0] = self.tiles[0] or ((0,) * 8,) * 8
        self.kept = sum(t is not None for t in self.tiles)
        self.pals = {n: list(TOSA.pal(n)) for n in range(16)}
        for k, n in SLOT.items():
            # colour 0 is never drawn: it's the lamplight that GLOW's colours turn at night
            self.pals[n] = [(248, 184, 56)] + list(kit.PALS[k].values())
        used = {c for m in self.meta.values() for e in m if e >> 12 == 6 for r in TOSA.tile(e & 0x3FF) for c in r}
        spare = [i for i in range(1, 16) if i not in used and self.pals[6][i] not in C.PAVE.values()]
        print("palette 6, colours the town never uses:", spare)
        self.pals[6][spare[0]] = C.PAVE["c"]                      # the shaded joints between paving slabs

    def entry(self, px, pals):
        """an 8 by 8 block of colours (0 clear) -> a map entry"""
        cols = {c for r in px for c in r if c}
        fit = [n for n in pals if cols <= set(self.pals[n][1:])]
        assert fit, (cols, pals)
        n = fit[0]
        t = tuple(tuple(self.pals[n].index(c, 1) if c else 0 for c in r) for r in px)
        for v, f in variants(t):
            if v in self.index:
                return self.index[v] | f | n << 12
        i = next((i for i in range(1, 496) if self.tiles[i] is None), None)
        assert i, "no tiles left"
        self.tiles[i], self.index[t] = t, 512 + i
        return 512 + i | n << 12

    def block(self, entries, attr):
        key = (tuple(entries), attr)
        if key not in self.cells:
            i = next(i for i in range(513, 1024) if i not in self.meta)
            self.meta[i], self.attrs[i], self.cells[key] = key[0], attr, i
        return self.cells[key]


def stacks(city):
    """what lies on each 8 by 8 of the map, lowest first: (palettes it may use, its pixels, which thing)"""
    out = {}
    for k, (_, kind, a, x, y) in enumerate(sorted(city.things, key=lambda t: t[0])):
        if kind == "lamp":
            for j, m in enumerate((0x212, 0x21A)):
                im = Image.new("RGBA", (16, 16))
                px = im.load()
                for li in (0, 1):
                    for q in range(4):
                        e = RUST.meta(m)[li * 4 + q]
                        if e >> 12 == 5:
                            t = RUST.tile(e & 0x3FF)
                            for v in range(8):
                                for u in range(8):
                                    c = t[7 - v if e & 0x800 else v][7 - u if e & 0x400 else u]
                                    if c:
                                        px[q % 2 * 8 + u, q // 2 * 8 + v] = RUST.pal(5)[c] + (255,)
                for q in range(4):
                    t = [[px[q % 2 * 8 + u, q // 2 * 8 + v][:3] if px[q % 2 * 8 + u, q // 2 * 8 + v][3] else 0 for u in range(8)] for v in range(8)]
                    if any(map(any, t)):
                        out.setdefault((x // 8 + q % 2, y // 8 + j * 2 + q // 2), []).append(((5,), t, k))
        elif kind == "cv":
            for ty in range(a.h // 8):
                for tx in range(a.w // 8):
                    t = [[a.px[ty * 8 + j][tx * 8 + i] or 0 for i in range(8)] for j in range(8)]
                    if any(map(any, t)):
                        out.setdefault((x // 8 + tx, y // 8 + ty), []).append(((SLOT[a.name],), t, k))
    return out


def solid(t):
    return all(map(all, t))


def build():
    c = C.City("C")
    things = sorted(c.things, key=lambda t: t[0])
    p, st = Pack(c), stacks(c)
    ground, _ = c.render(), None
    floor = c.floor.load()
    raw = struct.unpack("<2760H", open(REF, "rb").read())
    usual = {}
    for v in raw:
        usual.setdefault(v & 0x3FF, Counter())[v >> 10] += 1
    out, tops = [], set()
    for y in range(H):
        for x in range(W):
            m, here = c.m[y][x], [st.get((x * 2 + q % 2, y * 2 + q // 2), []) for q in range(4)]
            laid = (x, y) in c.pave and m == GRASS
            if not any(here) and not laid:
                old = raw[y * 60 + x] if x < 60 and y < 46 else None
                out.append(old if old is not None and old & 0x3FF == m else m | usual[m].most_common(1)[0][0] << 10 if m != GRASS else GRASS | 3 << 12)
                continue
            assert not any(e & 0x3FF for e in TOSA.meta(m)[4:]), (x, y, m)
            low, high = [], []
            for q in range(4):
                s = list(here[q])
                full = [i for i, v in enumerate(s) if solid(v[1])]
                if full:
                    s = s[full[-1]:]
                    base = p.entry(s[0][1], s[0][0])
                    s = s[1:]
                elif laid:
                    X, Y = x * 16 + q % 2 * 8, y * 16 + q // 2 * 8
                    base = p.entry([[floor[X + i, Y + j] for i in range(8)] for j in range(8)], (6,))
                else:
                    base = TOSA.meta(m)[q]
                while len(s) > 1:                                 # one palette twice over is one tile
                    assert s[0][0] == s[1][0], (x, y, [v[0] for v in s])
                    s[:2] = [(s[0][0], [[b or a for a, b in zip(r, u)] for r, u in zip(s[0][1], s[1][1])], s[1][2])]
                low.append(base), high.append(p.entry(s[0][1], s[0][0]) if s else 0)
            own = {v[2] for s in here for v in s}
            over = bool(own)                                      # is it only the top of something thin, to walk behind?
            for k in own:
                _, kind, a, tx, ty = things[k]
                row = y - ty // 16
                if kind == "lamp" or a.cw == 1:
                    over &= row == 0
                else:
                    n = sum(bool(a.px[row * 16 + j][x * 16 - tx + i]) for j in range(16) for i in range(16))
                    over &= row < 2 and n < 80 and not any(a.px[j][x * 16 - tx + i] for j in range(row * 16) for i in range(16) if n >= 40)
            if (x, y) in (FRONT, STAFF):
                attr, cell = COVERED | DOOR, 0
            elif not own:
                attr, cell = COVERED, 3 << 2
            elif over:
                attr, cell = NORMAL, 3 << 2
                tops.add((x, y))
            else:
                attr, cell = COVERED, 1
            out.append(p.block(low + high, attr) | cell << 10)
    return c, p, out, tops


def write(p, out):
    for x, y in (FRONT, STAFF):                                  # shut in the map: JuranCasino_SetCityDoors opens them as the story goes
        out[y * W + x] = out[y * W + x] & ~0xC00 | 0x400
    os.makedirs(OUT + "/palettes", exist_ok=True)
    im = Image.new("P", (128, 256), 0)
    im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
    dot = im.load()
    for n, t in enumerate(p.tiles):
        for j in range(8):
            for i in range(8):
                dot[n % 16 * 8 + i, n // 16 * 8 + j] = t[j][i] if t else 0
    im.save(OUT + "/tiles.png", bits=4)
    open(OUT + "/metatiles.bin", "wb").write(struct.pack("<4096H", *(e for m in range(512, 1024) for e in p.meta.get(m, (0,) * 8))))
    open(OUT + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *(p.attrs.get(m, 0) for m in range(512, 1024))))
    for n in range(16):
        open(OUT + "/palettes/%02d.pal" % n, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(q) for q in p.pals[n]))
    src = os.path.join(ROOT, "data/tilesets/secondary/tosa_port/palettes/11.pla")
    open(OUT + "/palettes/11.pla", "w").write(open(src).read())
    for k, n in SLOT.items():
        open(OUT + "/palettes/%02d.pla" % n, "w").write("# %s: lit at night\n0\n" % k + "".join("%d\n" % (list(kit.PALS[k]).index(ch) + 1) for ch in GLOW[k]))
    open(LAYOUT + "/map.bin", "wb").write(struct.pack("<%dH" % len(out), *out))
    f = os.path.join(ROOT, "data/layouts/layouts.json")
    s = open(f).read()
    a = s.index('"id": "LAYOUT_JURAN_CITY",')
    b = s.index("}", a)
    e = s[a:b].replace('"width": 60', '"width": %d' % W).replace('"height": 46', '"height": %d' % H).replace('"gTileset_TosaPort"', '"gTileset_JuranCity"')
    open(f, "w").write(s[:a] + e + s[b:])


def check(c, out, tops):
    """draw it back out of the files and compare with the mockup; then walk the whole town from the station"""
    new = kit.Pair("primary/general", "secondary/juran_city")
    raw = struct.unpack("<%dH" % (W * H), open(LAYOUT + "/map.bin", "rb").read())
    assert list(raw) == out
    im = Image.new("RGB", (W * 16, H * 16))
    for i, v in enumerate(raw):
        new.render_meta(im, v & 0x3FF, i % W * 16, i // W * 16)
    a, b = im.load(), c.render().load()
    bad = {(x // 16, y // 16) for y in range(H * 16) for x in range(W * 16) if a[x, y] != b[x, y]}
    print("cells that don't match the drawing:", len(bad), sorted(bad)[:12])
    free = {(i % W, i // W) for i, v in enumerate(raw) if not v >> 10 & 3}
    seen, todo = {(31, 14)}, [(31, 14)]
    while todo:
        x, y = todo.pop()
        for n in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if n in free and n not in seen:
                seen.add(n), todo.append(n)
    print("can walk to", len(seen), "cells; edges of the map reached:", sorted((x, y) for x, y in seen if x in (0, W - 1) or y in (0, H - 1)))
    print("doors reached:", (FRONT[0], FRONT[1] + 1) in seen, (STAFF[0], STAFF[1] + 1) in seen, "| walk behind:", sorted(tops))
    print("can't reach:", len([q for q in free - seen if 3 < q[1] < H - 4 and 2 < q[0] < W - 4]), sorted(q for q in free - seen if 3 < q[1] < H - 4 and 2 < q[0] < W - 4)[:30])
    im.save(os.path.join(kit.HERE, "mockups", "4_installed.png"))
    over = im.convert("RGB")
    d = over.load()
    for x, y in seen:
        for i in range(16):
            for j in range(16):
                if (i + j) % 4 == 0:
                    d[x * 16 + i, y * 16 + j] = (255, 0, 0)
    if len(sys.argv) > 2:
        over.save(sys.argv[2])


if __name__ == "__main__":
    c, p, out, tops = build()
    if "--check" not in sys.argv:
        write(p, out)
    check(c, out, tops)
    print("tiles", sum(t is not None for t in p.tiles), "of 496 (", p.kept, "kept ), blocks", len(p.meta), "of 512")
