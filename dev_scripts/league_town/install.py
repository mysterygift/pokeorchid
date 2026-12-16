"""Install the approved League: the summit (gTileset_LeagueSummit) and Victory Village below it (gTileset_VictoryVillage), one drawing cut in two at
hill.SPLIT. The rows either side of the cut use General's tiles only, so the join can't be seen. Close Porymap first.

The village's tileset starts with the pieces of gTileset_TosaPort that the town used, at the same ids and slots; gTileset_TosaPort itself isn't
touched. Palette 8 is the plaster, stone and raked sand, 12 the roofs, 10 the Reserve's shrine pieces. Tiles 504-511 are for opening doors.

usage: .venv/bin/python -B dev_scripts/league_town/install.py [--check] [walk.png]"""
import glob
import json
import os
import re
import struct
import sys
from collections import Counter

from PIL import Image

import fronts
import hill
import village
from building import ROOT, STONE, STONE_KEYS, HERE, Pair
from hill import GRASS, PAL, SPLIT, TOSA, W, H

PARTS = (("league_summit", "LeagueSummit", "LAYOUT_POKEMON_LEAGUE_SUMMIT", "PokemonLeague_Summit", 0, SPLIT),
         ("victory_village", "VictoryVillage", "LAYOUT_POKEMON_LEAGUE", "PokemonLeague", SPLIT, H))
SEC = os.path.join(ROOT, "data/tilesets/secondary")
NORMAL, COVERED, DOOR_ATTR = 0x0000, 0x1000, 0x1069                 # 0x69: MB_ANIMATED_DOOR
PALETTE = {"ground": 8, "court": 8, "walls": 8, "gate": 8, "plaster": 8, "roofs": 12, "moss": 12, "tiles": 12, "statue": 3, "shrine": 10}
GROUND = ("ground", "court", "moss")                  # what lies under your feet
DOOR_ID = 0x21D                                                  # the red doors, in both tilesets
FLAT = 3 << 2


def variants(t):
    h = tuple(r[::-1] for r in t)
    return [(t, 0), (h, 1 << 10), (t[::-1], 1 << 11), (h[::-1], 3 << 10)]


def usual():
    """the collision and elevation each block of General most often has, on the maps that use it"""
    out = {}
    for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]:
        if l.get("primary_tileset") == "gTileset_General" and not l["id"].startswith("LAYOUT_POKEMON_LEAGUE"):
            for (v,) in struct.iter_unpack("<H", open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read()):
                if v & 0x3FF < 512:
                    out.setdefault(v & 0x3FF, Counter())[v >> 10] += 1
    return {k: c.most_common(1)[0][0] for k, c in out.items()}


class Pack:
    def __init__(self, t, y0, y1):
        self.thrifty, self.near = y0 == 0, 0                       # the summit is the one short of room
        self.tiles, self.meta, self.attrs, self.index, self.cells, self.snapped = [None] * 512, {}, {}, {}, {}, 0
        for i, q in enumerate(TOSA.p.tiles):
            q = tuple(map(tuple, q))
            if any(map(any, q)) and not (432 <= i < 462 or 464 <= i < 474 or 480 <= i < 490 or 496 <= i < 502 or 508 <= i):
                self.index.setdefault(q, i)
        for m in sorted({v for r in t.m[y0:y1] for v in r if v >= 512}):
            self.meta[m], self.attrs[m] = tuple(TOSA.meta(m)), TOSA.attr(m)
            for e in TOSA.meta(m):
                if e & 0x3FF >= 512:
                    self.tiles[(e & 0x3FF) - 512] = tuple(map(tuple, TOSA.tile(e & 0x3FF)))
        self.kept = sum(q is not None for q in self.tiles)
        for i, q in enumerate(self.tiles):
            if q and any(map(any, q)):
                self.index.setdefault(q, 512 + i)
        self.tiles[0] = self.tiles[0] or ((0,) * 8,) * 8
        self.pals = {n: list(TOSA.pal(n)) for n in range(16)}
        self.pals[8] = [(248, 184, 56)] + [STONE[k] for k in STONE_KEYS]
        self.pals[10] = [(0, 0, 0)] + village.P10 + [(0, 0, 0)] * (15 - len(village.P10))
        cols = sorted(fronts.P12, key=sum, reverse=True)
        assert len(cols) <= 15, len(cols)
        self.pals[12] = [(0, 0, 0)] + cols + [(0, 0, 0)] * (15 - len(cols))

    def entry(self, px, n):
        q = tuple(tuple(self.pals[n].index(c, 1) if c else 0 for c in r) for r in px)
        if not any(map(any, q)):
            return 0
        for v, f in variants(q):
            if v in self.index:
                return self.index[v] | f | n << 12
        if self.thrifty:                                          # one pixel out is near enough, if it isn't a hole
            for v, f in variants(q):
                for i, o in enumerate(self.tiles):
                    if o and sum(a != b for m, k in zip(o, v) for a, b in zip(m, k)) == 1 and all((a > 0) == (b > 0) for m, k in zip(o, v) for a, b in zip(m, k)):
                        self.near += 1
                        return 512 + i | f | n << 12
        i = next((i for i in range(1, 504) if self.tiles[i] is None), None)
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
            assert i not in self.meta, "two different doors"
            self.meta[i], self.attrs[i], self.cells[key] = key[0], attr, i
        return self.cells[key]


def over(a, b):
    return [[v or u for u, v in zip(p, q)] for p, q in zip(a, b)]


def full(px):
    return all(map(all, px))


def flatten(pieces):
    """[(palette, 8 x 8)] from the back to the front -> the fewest layers that look the same, neighbours in one palette run together"""
    out = []
    for n, px in pieces:
        if full(px):
            out = []
        if out and out[-1][0] == n:
            out[-1] = (n, over(out[-1][1], px))
        else:
            out.append((n, px))
    return out


def squash(p, layers, most):
    """too many palettes on one tile: the smallest piece borrows its neighbour's colours"""
    while len(layers) > most:
        i = min(range(len(layers)), key=lambda i: sum(map(bool, sum(layers[i][1], []))))
        j = i - 1 if i else 1
        n = layers[j][0]
        a, b = sorted((i, j))
        layers = flatten(layers[:a] + [(n, over(p.snap(layers[a][1], n), p.snap(layers[b][1], n)))] + layers[b + 1:])
        p.snapped += 1
    return layers


def part(box, x, y):
    return x - box[0], y - box[1]


def role(t, x, y, own, count):
    """-> (over your head?, attributes, collision and elevation)"""
    if (x, y) in t.doors:
        return False, DOOR_ATTR, 1
    for gx, gy in ((x - g[0], y - g[1]) for g in (hill.GATE, hill.VGATE)):
        if "gate" in own and 0 <= gx < 7 and 0 <= gy < 5:
            return (True, NORMAL, 1 if gy == 3 else FLAT) if not (gx in (0, 6) and gy == 4) and not (gx in (0, 6) and gy == 3) else (gy == 3, COVERED if gy == 4 else NORMAL, 1) if gx in (0, 6) else (True, NORMAL, FLAT)
    if "statue" in own:
        return (True, NORMAL, FLAT) if y in (hill.LIONS, t.lions[0][1]) else (False, COVERED, 1)
    if own & {"walls", "roofs"}:
        dx, dy = part(PAL, x, y)
        if 2 <= dx <= fronts.CW - 3 and dy <= 18 and not (dy in (16, 17) and 9 <= dx <= 11):
            return False, COVERED, 1
        if dy in (16, 17) and 9 <= dx <= 11:                   # the steps and the landing
            return False, COVERED, FLAT
        low = sum(map(bool, sum((count.get((x, y), [])), [])))
        return (False, COVERED, 1) if t.pot(x, y) else (True, NORMAL, FLAT)
    if own & {"plaster", "tiles"}:
        for hx, hy, n in t.halls:
            if 0 <= x - hx < n and 0 <= y - hy < 5:
                return (True, NORMAL, FLAT) if y == hy else (False, COVERED, 1)
    if "shrine" in own:                                         # the bottom row stands on the ground, the rest is over your head
        feet = (x, y) in t.posts or any(x - a in (0, 1) and y == b + 1 for a, b in t.shrines)
        return (False, COVERED, 1) if feet else (True, NORMAL, FLAT)
    return False, COVERED, 1 if (x, y) in t.rock_cells else FLAT


def build(t, y0, y1):
    p, bits, out = Pack(t, y0, y1), usual(), []
    mine = {}
    for r in t.old:
        for v in r:
            mine.setdefault(v & 0x3FF, v >> 10)
    stack = {}
    for name, a, X, Y in t.things:
        for ty in range(a.h // 8):
            for tx in range(a.w // 8):
                if y0 * 2 <= Y * 2 + ty < y1 * 2:
                    px = [[a.px[ty * 8 + j][tx * 8 + i] or 0 for i in range(8)] for j in range(8)]
                    if any(map(any, px)):
                        stack.setdefault((X * 2 + tx, Y * 2 + ty), []).append((name, px))
    for y in range(y0, y1):
        for x in range(W):
            m = t.m[y][x]
            here = [stack.get((x * 2 + q % 2, y * 2 + q // 2), []) for q in range(4)]
            own = {n for s in here for n, _ in s}
            if not own:
                if (x, y) in t.src and t.old[t.src[x, y][1]][t.src[x, y][0]] & 0x3FF == m:
                    out.append(t.old[t.src[x, y][1]][t.src[x, y][0]])
                elif m != GRASS and y < hill.UP + 12 and (x < 8 or x > 35 or y < 4) and m < 512:      # no squeezing behind the trees at the sides
                    out.append(m | 1 << 10 if 0x1CE <= m <= 0x1E5 else m | bits[m] << 10)
                else:
                    out.append(m | (FLAT if m == GRASS else mine[m] if m >= 512 else bits[m]) << 10)
                continue
            ground = TOSA.meta(m)
            assert not any(e & 0x3FF for e in ground[4:]), (x, y, hex(m))
            high_up, attr, cell = role(t, x, y, own, {})
            low, high = [], []
            for q in range(4):
                s = [(n, PALETTE[n], px) for n, px in here[q]]
                a = flatten([(k, px) for n, k, px in s if n in GROUND]) if high_up else []
                b = flatten([(k, px) for n, k, px in s if n not in GROUND]) if high_up else flatten([(k, px) for n, k, px in s])
                if high_up:
                    if b:
                        b = squash(p, b, 1)
                    if a:
                        if not full(a[0][1]):
                            assert not b or not any(map(any, b[0][1])), ("sand's edge under something", x, y)
                        a = squash(p, a, 1)
                    if a and not full(a[0][1]):
                        low.append(ground[q]), high.append(p.entry(a[0][1], a[0][0]))
                    else:
                        low.append(p.entry(a[0][1], a[0][0]) if a else ground[q]), high.append(p.entry(b[0][1], b[0][0]) if b else 0)
                    continue
                if not b:
                    low.append(ground[q]), high.append(0)
                    continue
                whole = full([[any(px[j][i] for _, px in b) for i in range(8)] for j in range(8)])
                b = squash(p, b, 2 if whole else 1)
                if whole:
                    low.append(p.entry(b[0][1], b[0][0])), high.append(p.entry(b[1][1], b[1][0]) if len(b) > 1 else 0)
                else:
                    low.append(ground[q]), high.append(p.entry(b[0][1], b[0][0]))
            out.append(p.block(low + high, attr, DOOR_ID if attr == DOOR_ATTR else None) | cell << 10)
    return p, out


def door_sheet(p, art, x, y):
    """three frames, 16 x 32 each, of the two leaves swinging in. art: the building; x, y: the door cell's top left, in its pixels"""
    base = [[art.px[y - 16 + j][x + i] for i in range(16)] for j in range(32)]
    assert full(base), "the door has a hole"
    dark = fronts.INK
    top = max(j for j in range(32) if base[j][3] in (fronts.GOLD, fronts.AMBER) and base[j][8] in (fronts.GOLD, fronts.AMBER) and base[j][1] in (fronts.GOLD, fronts.AMBER)) + 1
    frames = []
    for gap in (0, 4, 7):
        f = [r[:] for r in base]
        for j in range(top, 32):
            for i in range(16):
                k = i if i < 8 else 15 - i
                if k >= 8 - gap:
                    f[j][i] = dark
                elif gap:                                         # the leaf seen at a slant: its columns squeezed towards the hinge
                    u = min(7, k * 8 // (8 - gap))
                    f[j][i] = base[j][u if i < 8 else 15 - u]
        frames.append(f)
    im = Image.new("P", (16, 96))
    im.putpalette([v for c in p.pals[12] for v in c] + [0] * (768 - 48))
    for n, f in enumerate(frames):
        for j in range(32):
            for i in range(16):
                im.putpixel((i, n * 32 + j), p.pals[12].index(f[j][i], 1))
    return im


def write(p, out, name, layout, folder, h):
    d = os.path.join(SEC, name)
    os.makedirs(d + "/palettes", exist_ok=True)
    im = Image.new("P", (128, 256), 0)
    im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
    dot = im.load()
    for n, q in enumerate(p.tiles):
        for j in range(8):
            for i in range(8):
                dot[n % 16 * 8 + i, n // 16 * 8 + j] = q[j][i] if q else 0
    im.save(d + "/tiles.png", bits=4)
    open(d + "/metatiles.bin", "wb").write(struct.pack("<4096H", *(e for m in range(512, 1024) for e in p.meta.get(m, (0,) * 8))))
    open(d + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *(p.attrs.get(m, 0) for m in range(512, 1024))))
    for n in range(16):
        open(d + "/palettes/%02d.pal" % n, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(q) for q in p.pals[n]))
    for f in glob.glob(os.path.join(SEC, "tosa_port/palettes/*.pla")) if p.kept else ():
        if int(os.path.basename(f)[:2]) in (6, 7, 9, 11):
            open(d + "/palettes/" + os.path.basename(f), "w").write(open(f).read())
    open(d + "/palettes/08.pla", "w").write("# the round windows: lit at night\n0\n" + "".join("%d\n" % (STONE_KEYS.index(k) + 1) for k in "Nn"))
    lay = os.path.join(ROOT, "data/layouts", folder)
    os.makedirs(lay, exist_ok=True)
    open(lay + "/map.bin", "wb").write(struct.pack("<%dH" % len(out), *out))
    open(lay + "/border.bin", "wb").write(struct.pack("<4H", 0x1D4, 0x1D5, 0x1E4, 0x1E5))
    f = os.path.join(ROOT, "data/layouts/layouts.json")
    s = open(f).read()
    a = s.index('"id": "%s",' % layout)
    b = s.index("}", a)
    e = re.sub(r'"height": \d+', '"height": %d' % h, re.sub(r'"width": \d+', '"width": %d' % W, s[a:b], count=1), count=1)
    open(f, "w").write(s[:a] + e + s[b:])


def check(t, parts):
    """draw both maps back out of the files, compare with the drawing, then walk them from the station"""
    im, raw, pairs = Image.new("RGB", (W * 16, H * 16)), [], []
    for (name, _, _, folder, y0, y1), (p, out) in zip(PARTS, parts):
        new = Pair("primary/general", "secondary/" + name)
        v = struct.unpack("<%dH" % (W * (y1 - y0)), open(os.path.join(ROOT, "data/layouts", folder, "map.bin"), "rb").read())
        assert list(v) == out, folder + " has been edited since: look before installing again"
        for i, k in enumerate(v):
            new.render_meta(im, k & 0x3FF, i % W * 16, (y0 + i // W) * 16)
        raw += v
        pairs += [new] * (y1 - y0)
    a, b = im.load(), t.render().load()
    bad = Counter((x // 16, y // 16) for y in range(H * 16) for x in range(W * 16) if a[x, y] != b[x, y])
    print("pixels that don't match the drawing:", sum(bad.values()), dict(bad.most_common(12)), "| tiles that borrowed colours:", [p.snapped for p, _ in parts], "| one pixel out:", [p.near for p, _ in parts])
    print("own tiles within 8 rows of the join:", sorted({y for y in range(SPLIT - 8, SPLIT + 8) for x in range(W) if raw[y * W + x] & 0x3FF >= 512}))
    free = {(i % W, i // W) for i, v in enumerate(raw) if not v >> 10 & 3}
    seen, todo = {t.START}, [t.START]
    while todo:
        x, y = todo.pop()
        for n in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if n in free and n not in seen:
                seen.add(n), todo.append(n)
    print("can walk to", len(seen), "cells; map edges reached:", sorted(q for q in seen if q[0] in (0, W - 1) or q[1] in (0, H - 1)))
    for _, _, _, folder, y0, y1 in PARTS:
        f = os.path.join(ROOT, "data/maps", folder, "map.json")
        if not os.path.exists(f):
            continue
        j = json.load(open(f))
        for w in j["warp_events"]:
            y = w["y"] + y0
            print("warp", folder, w["x"], w["y"], w["dest_map"], hex(pairs[y].attr(raw[y * W + w["x"]] & 0x3FF)), "reached" if (w["x"], y + 1) in seen else "NOT REACHED")
        for o in j["object_events"]:
            if (o["x"], o["y"] + y0) not in seen:
                print("nobody can stand at", folder, o["x"], o["y"], o["script"])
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
    t = hill.Map()
    parts = [build(t, y0, y1) for *_, y0, y1 in PARTS]
    if "--check" not in sys.argv:
        for (name, _, layout, folder, y0, y1), (p, out) in zip(PARTS, parts):
            write(p, out, name, layout, folder, y1 - y0)
        doors = os.path.join(ROOT, "graphics/door_anims")
        door_sheet(parts[0][0], t.palace, 160, 240).save(doors + "/league_summit.png", bits=4)
        door_sheet(parts[1][0], village.LODGE, 32, 64).save(doors + "/victory_village.png", bits=4)
    check(t, parts)
    for (name, *_), (p, _) in zip(PARTS, parts):
        print(name, "tiles", sum(q is not None for q in p.tiles), "of 504 (", p.kept, "kept ), blocks", len(p.meta), "of 512")
