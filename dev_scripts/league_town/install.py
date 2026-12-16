"""Install the approved League town: gTileset_VictoryVillage, the layout and the events on it. Close Porymap first.

The tileset starts with the pieces of gTileset_TosaPort that the town used, at the same ids and slots; gTileset_TosaPort itself isn't touched.
Palettes 8, 10 and 12, which the town never used, are the palace's walls and the gate, Ever Grande's flowers, and the palace's roofs. The
flowers keep their own slots (224-255), so InitTilesetAnim_EverGrande makes them sway. Tiles 496-511 are for opening doors.

usage: .venv/bin/python -B dev_scripts/league_town/install.py [--check] [walk.png]"""
import glob
import json
import os
import struct
import sys
from collections import Counter

from PIL import Image

import hill
import fronts
from building import KEYS, OLD, ROOT, STONE, HERE, Pair
from hill import EG, EGB, GRASS, TOSA, W, H

NAME, LAYOUT_ID = "victory_village", "LAYOUT_POKEMON_LEAGUE"
OUT = os.path.join(ROOT, "data/tilesets/secondary", NAME)
LAYOUT = os.path.join(ROOT, "data/layouts/PokemonLeague")
LOOK = "galleries"
NORMAL, COVERED, DOOR_ATTR = 0x0000, 0x1000, 0x1069                 # 0x69: MB_ANIMATED_DOOR
SLOT = {"walls": 8, "gate": 8, "roofs": 12, "gravel": 8, "moss": 12, "statue": 3}
DOOR_ID = 0x21D                                                  # METATILE_VictoryVillage_Door_PokemonLeague, as in Ever Grande
FLOWERS = range(224, 256)


def variants(t):
    h = tuple(r[::-1] for r in t)
    return [(t, 0), (h, 1 << 10), (t[::-1], 1 << 11), (h[::-1], 3 << 10)]


def usual():
    """the collision and elevation each block of General most often has, on the maps that use it"""
    out = {}
    for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]:
        if l.get("primary_tileset") == "gTileset_General" and l["id"] != LAYOUT_ID:
            for (v,) in struct.iter_unpack("<H", open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read()):
                if v & 0x3FF < 512:
                    out.setdefault(v & 0x3FF, Counter())[v >> 10] += 1
    return {k: c.most_common(1)[0][0] for k, c in out.items()}


class Pack:
    def __init__(self, t):
        self.tiles, self.meta, self.attrs, self.index, self.cells, self.snapped = [None] * 512, {}, {}, {}, {}, 0
        for i, q in enumerate(TOSA.p.tiles):
            q = tuple(map(tuple, q))
            if any(map(any, q)) and not (432 <= i < 462 or 464 <= i < 474 or 480 <= i < 490 or 496 <= i < 502 or 508 <= i):
                self.index.setdefault(q, i)
        for m in sorted({v for r in t.m for v in r if 512 <= v < EGB}):
            self.meta[m], self.attrs[m] = tuple(TOSA.meta(m)), TOSA.attr(m)
            for e in TOSA.meta(m):
                if e & 0x3FF >= 512:
                    self.tiles[(e & 0x3FF) - 512] = tuple(map(tuple, TOSA.tile(e & 0x3FF)))
        self.kept = sum(q is not None for q in self.tiles)
        for i, q in enumerate(self.tiles):
            if q and any(map(any, q)):
                self.index.setdefault(q, 512 + i)
        for i in FLOWERS:
            assert self.tiles[i] is None
            self.tiles[i] = tuple(map(tuple, EG.tile(512 + i)))
        self.tiles[0] = self.tiles[0] or ((0,) * 8,) * 8
        self.pals = {n: list(TOSA.pal(n)) for n in range(16)}
        lamp = (248, 184, 56)
        self.pals[8] = [lamp] + [STONE[k] for k in KEYS]
        self.pals[10] = list(EG.pal(10))
        cols = sorted({c for r in palace.roofs(LOOK).px for c in r if c}, key=sum, reverse=True)
        self.pals[12] = [(0, 0, 0)] + cols + [(0, 0, 0)] * (15 - len(cols))

    def entry(self, px, n):
        q = tuple(tuple(self.pals[n].index(c, 1) if c else 0 for c in r) for r in px)
        if not any(map(any, q)):
            return 0
        for v, f in variants(q):
            if v in self.index:
                return self.index[v] | f | n << 12
        i = next((i for i in range(1, 496) if self.tiles[i] is None), None)
        assert i, "no tiles left"
        self.tiles[i], self.index[q] = q, 512 + i
        return 512 + i | n << 12

    def snap(self, px, n):
        near = lambda c: min(self.pals[n][1:], key=lambda p: sum((a - b) ** 2 for a, b in zip(p, c)))
        return [[c and (c if c in self.pals[n][1:] else near(c)) for c in r] for r in px]

    def block(self, entries, attr, at=None):
        key = (tuple(entries), attr)
        if key not in self.cells:
            i = at or next(i for i in range(513, 1024) if i not in self.meta and i != DOOR_ID)
            self.meta[i], self.attrs[i], self.cells[key] = key[0], attr, i
        return self.cells[key]


def solid(px):
    return all(map(all, px))


def build():
    t = hill.Map(LOOK)
    p, bits, out = Pack(t), usual(), []
    stack = {}
    for name, a, X, Y in t.things:
        for ty in range(a.h // 8):
            for tx in range(a.w // 8):
                px = [[a.px[ty * 8 + j][tx * 8 + i] or 0 for i in range(8)] for j in range(8)]
                if any(map(any, px)):
                    stack.setdefault((X * 2 + tx, Y * 2 + ty), []).append((name, px))
    for y in range(H):
        for x in range(W):
            m = t.m[y][x]
            here = [stack.get((x * 2 + q % 2, y * 2 + q // 2), []) for q in range(4)]
            own = {n for s in here for n, _ in s}
            if m >= EGB:
                assert not own, (x, y)
                e = EG.meta(m - EGB)
                bush = m == EGB + 0x23B
                out.append(p.block(e, COVERED if bush else EG.attr(m - EGB)) | (1 if bush else 3 << 2) << 10)
                continue
            if not own:
                if (x, y) in t.src and t.old[t.src[x, y][1]][t.src[x, y][0]] & 0x3FF == m:
                    out.append(t.old[t.src[x, y][1]][t.src[x, y][0]])
                elif m != GRASS and (x < 8 or x > 35 or y < 4):      # no squeezing behind the trees at the sides
                    out.append(m | 1 << 10 if 0x1CE <= m <= 0x1E5 else m | bits[m] << 10)
                else:
                    out.append(m | (3 << 2 if m == GRASS or m >= 512 else bits[m]) << 10)
                continue
            ground = TOSA.meta(m)
            assert not any(e & 0x3FF for e in ground[4:]), (x, y, hex(m))
            dx, dy = x - t.PAL[0], y - t.PAL[1]
            eave = own == {"roofs"} and not palace.OVER <= dx < palace.CW - palace.OVER
            over = "gate" in own or eave                          # drawn over your head
            low, high = [], []
            for q in range(4):
                s = [(SLOT[n], px) for n, px in here[q]]
                if len(s) == 2 and not over and solid([[a or b for a, b in zip(u, v)] for u, v in zip(s[0][1], s[1][1])]):
                    low.append(p.entry(*s[0][::-1])), high.append(p.entry(*s[1][::-1]))
                    continue
                if len(s) == 2:                                   # ground, wall and roof on one tile: the smaller piece borrows the other's colours
                    n = max(s, key=lambda v: sum(map(bool, sum(v[1], []))))[0]
                    both = [[b or a for a, b in zip(u, v)] for u, v in zip(p.snap(s[0][1], n), p.snap(s[1][1], n))]
                    s, p.snapped = [(n, both)], p.snapped + 1
                if not s:
                    low.append(ground[q]), high.append(0)
                elif solid(s[0][1]) and not over:
                    low.append(p.entry(s[0][1], s[0][0])), high.append(0)
                else:
                    low.append(ground[q]), high.append(p.entry(s[0][1], s[0][0]))
            attr, cell, at = NORMAL if over else COVERED, 1, None
            if "gate" in own:
                gx, gy = x - hill.GATE[0], y - hill.GATE[1]
                cell = 1 if gx in (0, 6) and gy in (3, 4) else 3 << 2
                if cell == 1 and gy == 4:
                    attr = COVERED
            elif (x, y) == hill.DOOR:
                attr, at = DOOR_ATTR, DOOR_ID
            elif dy > palace.DOOR[1] and dy - palace.ROOF >= 0:
                old = OLD[palace.ROWS[dy - palace.ROOF] * 40 + palace.COLS[dx - palace.OVER]]
                cell = 1 if old >> 10 & 3 else 3 << 2
            out.append(p.block(low + high, attr, at) | cell << 10)
    return t, p, out


def write(p, out):
    os.makedirs(OUT + "/palettes", exist_ok=True)
    im = Image.new("P", (128, 256), 0)
    im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
    dot = im.load()
    for n, q in enumerate(p.tiles):
        for j in range(8):
            for i in range(8):
                dot[n % 16 * 8 + i, n // 16 * 8 + j] = q[j][i] if q else 0
    im.save(OUT + "/tiles.png", bits=4)
    open(OUT + "/metatiles.bin", "wb").write(struct.pack("<4096H", *(e for m in range(512, 1024) for e in p.meta.get(m, (0,) * 8))))
    open(OUT + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *(p.attrs.get(m, 0) for m in range(512, 1024))))
    for n in range(16):
        open(OUT + "/palettes/%02d.pal" % n, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(q) for q in p.pals[n]))
    src = os.path.join(ROOT, "data/tilesets/secondary/tosa_port/palettes/")
    for f in glob.glob(src + "*.pla"):
        if int(os.path.basename(f)[:2]) in (6, 7, 9, 11):
            open(OUT + "/palettes/" + os.path.basename(f), "w").write(open(f).read())
    open(OUT + "/palettes/08.pla", "w").write("# the palace's windows: lit at night\n0\n" + "".join("%d\n" % (KEYS.index(k) + 1) for k in "ck"))
    open(LAYOUT + "/map.bin", "wb").write(struct.pack("<%dH" % len(out), *out))
    f = os.path.join(ROOT, "data/layouts/layouts.json")
    s = open(f).read()
    a = s.index('"id": "%s",' % LAYOUT_ID)
    b = s.index("}", a)
    import re
    e = re.sub(r'"width": \d+', '"width": %d' % W, s[a:b], count=1)
    e = re.sub(r'"height": \d+', '"height": %d' % H, e, count=1)
    e = re.sub(r'"secondary_tileset": "\w+"', '"secondary_tileset": "gTileset_VictoryVillage"', e)
    open(f, "w").write(s[:a] + e + s[b:])


def check(t, p, out):
    """draw it back out of the files and compare with the mockup, then walk it from the station"""
    new = Pair("primary/general", "secondary/" + NAME)
    raw = struct.unpack("<%dH" % (W * H), open(LAYOUT + "/map.bin", "rb").read())
    assert list(raw) == out, "the map has been edited since: look before installing again"
    im = Image.new("RGB", (W * 16, H * 16))
    for i, v in enumerate(raw):
        new.render_meta(im, v & 0x3FF, i % W * 16, i // W * 16)
    a, b = im.load(), t.render().load()
    bad = Counter((x // 16, y // 16) for y in range(H * 16) for x in range(W * 16) if a[x, y] != b[x, y])
    print("pixels that don't match the drawing:", sum(bad.values()), dict(bad.most_common(12)), "| tiles that borrowed colours:", p.snapped)
    free = {(i % W, i // W) for i, v in enumerate(raw) if not v >> 10 & 3}
    start = t.START
    seen, todo = {start}, [start]
    while todo:
        x, y = todo.pop()
        for n in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if n in free and n not in seen:
                seen.add(n), todo.append(n)
    print("can walk to", len(seen), "cells; map edges reached:", sorted(q for q in seen if q[0] in (0, W - 1) or q[1] in (0, H - 1)))
    print("the League's door:", (hill.DOOR[0], hill.DOOR[1] + 1) in seen)
    j = json.load(open(os.path.join(ROOT, "data/maps/PokemonLeague/map.json")))
    for w in j["warp_events"]:
        v = raw[w["y"] * W + w["x"]]
        print("warp", w["x"], w["y"], w["dest_map"], hex(new.attr(v & 0x3FF)), "reached" if (w["x"], w["y"] + 1) in seen else "NOT REACHED")
    for o in j["object_events"]:
        if (o["x"], o["y"]) not in seen:
            print("nobody can stand at", o["x"], o["y"], o["script"])
    im.save(os.path.join(HERE, "mockups", "installed.png"))
    d = im.load()
    for x, y in seen:
        for i in range(0, 16, 3):
            for j in range(0, 16, 3):
                d[x * 16 + i, y * 16 + j] = (255, 0, 255)
    paths = [v for v in sys.argv[1:] if not v.startswith("--")]
    if paths:
        im.save(paths[0])


if __name__ == "__main__":
    t, p, out = build()
    if "--check" not in sys.argv:
        write(p, out)
    check(t, p, out)
    print("tiles", sum(q is not None for q in p.tiles), "of 496 (", p.kept, "kept ), blocks", len(p.meta), "of 512")
