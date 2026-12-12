#!/usr/bin/env python3
"""gTileset_Gateway: the two rooms every gateway map shares, and the scrolling sign in the east-west one.

The floor plans, collision and exits are FireRed's Saffron City gates. The art is Emerald's route gate
(gTileset_Shop: walls, counters, plants, clock, poster, red mat) with a plain cream floor, FireRed's blue rug, and a
doorway, side-exit mats and counter ends drawn here. Each room is painted as two pixel layers (under / over
the player), then cut into metatiles and packed into palettes 6-12.

The sign (east-west only) is 12 x 2 tiles of VRAM at a fixed place, tiles SIGN_TILE on. Its message is drawn once per
pixel of shift (8 times), so src/tileset_anims.c scrolls it by copying from a moving offset: see
QueueAnimTiles_Gateway_Sign, whose sizes must match SIGN_W and MESSAGE_W here. The writing is invented: glyphs in
sign_font.txt, message in MESSAGE.

Writes data/tilesets/secondary/gateway (anim/sign.png included) and the layouts
  data/layouts/Gateway_NorthSouth (9x10)   exits (4,1) and (4,9)
  data/layouts/Gateway_EastWest   (13x9)   exits (1,5) and (11,5)

Running it again overwrites both layouts and the tileset, Porymap edits included, so it asks for --force.

usage: .venv/bin/python dev_scripts/gateways/tileset.py [--force]
"""
import os
import shutil
import struct
import sys

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
P = lambda *p: os.path.join(ROOT, *p)
OUT = P("data/tilesets/secondary/gateway")
FIRST_PAL, MAX_PALS = 6, 7

SIGN_TILE, SIGN_W, MESSAGE_W = 1, 12, 48            # first tile, visible tiles, message length in tiles
SIGN_AT = (56, 8)                                   # pixel position of the first scrolling tile in the room

rgb = lambda r, g, b: (r, g, b, 255)
BLACK, OUTLINE, GREY, MID, WHITE = rgb(0, 0, 0), rgb(82, 82, 106), rgb(139, 139, 139), rgb(180, 180, 164), rgb(255, 255, 255)
FLOOR, SHADE = rgb(246, 230, 172), rgb(222, 197, 131)
PANEL, DOT, AMBER, GREEN = rgb(24, 24, 41), rgb(41, 41, 65), rgb(255, 172, 49), rgb(115, 230, 106)
AMBER_GAP = rgb(106, 74, 41)                        # every other pixel of a letter, so its strokes read as LED dots
INKS = {"a": (AMBER, AMBER_GAP), "g": (GREEN, GREEN)}

# Collision and behaviour. '.' floor  '#' wall or black  'C' counter  'P' plant (solid)
# N door (non-animated)  S / W / E arrow warps
NORTH_SOUTH = """
#########
###.N.###
P.C...C.P
P.C...C.P
..C...C..
P.C...C.P
P.C...C.P
..C...C..
P.C...C.P
P.C.S.C.P""".split()
EAST_WEST = """
#############
#P#########P#
#P.........P#
#.CCCCCCCCC.#
#...........#
#W.........E#
#...........#
#PCCCCCCCCCP#
#P.........P#""".split()
BEHAVIOUR = {"C": 0x80, "N": 0x60, "E": 0x62, "W": 0x63, "S": 0x65}


class Tiles:
    """A primary + secondary tileset pair, read as RGBA images."""

    def __init__(self, primary, secondary, split, primary_pals):
        dirs = [P("data/tilesets/primary", primary), P("data/tilesets/secondary", secondary)]
        self.split = split
        self.img = [Image.open(os.path.join(d, "tiles.png")) for d in dirs]
        self.px = [im.load() for im in self.img]
        self.meta = [open(os.path.join(d, "metatiles.bin"), "rb").read() for d in dirs]
        self.pals = []
        for i in range(13):
            path = os.path.join(dirs[i >= primary_pals], "palettes", "%02d.pal" % i)
            self.pals.append([rgb(*map(int, line.split())) for line in open(path).read().split("\n")[3:19]])

    def tile(self, entry):
        n = entry & 0x3FF
        bank, n = (0, n) if n < self.split else (1, n - self.split)
        cols = self.img[bank].width // 8
        out = Image.new("RGBA", (8, 8))
        for y in range(8):
            for x in range(8):
                v = self.px[bank][n % cols * 8 + x, n // cols * 8 + y] & 15
                if v:
                    out.putpixel((7 - x if entry & 0x400 else x, 7 - y if entry & 0x800 else y), self.pals[entry >> 12][v])
        return out

    def layer(self, m, n):
        bank, k = (0, m) if m < self.split else (1, m - self.split)
        out = Image.new("RGBA", (16, 16))
        for i, e in enumerate(struct.unpack_from("<4H", self.meta[bank], k * 16 + n * 8)):
            out.paste(self.tile(e), (i % 2 * 8, i // 2 * 8))
        return out

    def __call__(self, m):
        out = self.layer(m, 0)
        out.alpha_composite(self.layer(m, 1))
        return out


class Room:
    def __init__(self, plan, em):
        self.plan, self.em = plan, em
        self.w, self.h = len(plan[0]), len(plan)
        self.under = Image.new("RGBA", (self.w * 16, self.h * 16), BLACK)
        self.over = Image.new("RGBA", self.under.size)

    def put(self, m, x, y):
        self.under.alpha_composite(self.em(m), (x * 16, y * 16))

    def fill(self, box, colour):
        ImageDraw.Draw(self.under).rectangle((box[0], box[1], box[2] - 1, box[3] - 1), fill=colour)

    def wall(self, x0, x1, clock, poster):
        for x in range(x0, x1):
            self.put(0x288, x, 0)
            self.put(0x290, x, 1)
        for x, upper, lower in ((clock, 0x28D, 0x295), (poster, 0x28B, 0x293)):
            self.put(upper, x, 0)
            self.put(lower, x, 1)

    def plant(self, x, y):
        """leaves over the player, pot under"""
        self.over.alpha_composite(self.em.layer(0x26C, 1), (x * 16, y * 16))
        self.under.alpha_composite(self.em.layer(0x274, 1), (x * 16, y * 16 + 16))

    def mat(self, x, y, w, h):
        """Emerald's red exit mat (2 x 1 metatiles) stretched to w x h pixels"""
        src = Image.new("RGBA", (32, 16))
        src.paste(self.em(0x216), (0, 0))
        src.paste(self.em(0x217), (16, 0))
        for j in range(h):
            for i in range(w):
                sx = i if i < 8 else 31 - (w - 1 - i) if w - 1 - i < 8 else 12
                sy = j if j < 6 else 15 - (h - 1 - j) if h - 1 - j < 6 else 8
                self.under.putpixel((x + i, y + j), src.getpixel((sx, sy)))

    def counter(self, y, x0, x1):
        """free-standing horizontal counter; its back edge covers whoever stands behind it"""
        left, right = x0 * 16, x1 * 16 - 1
        self.fill((left + 4, y * 16 + 16, right + 1, y * 16 + 24), SHADE)
        body = Image.new("RGBA", (right + 1 - left, 20))
        for x in range(x1 - x0):
            body.paste(self.em(0x299).crop((0, 12, 16, 16)), (x * 16, 0))
            body.paste(self.em(0x2A1), (x * 16, 4))
        for j in range(20):
            for edge, inner in ((0, 1), (right - left, right - left - 1)):
                body.putpixel((edge, j), OUTLINE)
                if 0 < j < 11:
                    body.putpixel((inner, j), WHITE)
        self.over.paste(body.crop((0, 0, body.width, 4)), (left, y * 16 - 4))
        self.under.paste(body.crop((0, 4, body.width, 20)), (left, y * 16))


def north_south(em, fr):
    r = Room(NORTH_SOUTH, em)
    r.fill((0, 32, 144, 160), FLOOR)
    r.fill((0, 32, 144, 40), SHADE)
    for x in (0, 48, 112):
        r.fill((x, 32, x + 8, 160), SHADE)
    r.wall(0, 9, 1, 7)
    for x in (2, 6):
        r.put(0x29C, x, 1)
        for y in range(2, 9):
            r.put(0x2D0, x, y)
        r.put(0x2D1, x, 9)
    r.fill((56, 9, 88, 32), OUTLINE)                                                # doorway
    r.fill((57, 10, 87, 12), WHITE)
    for x in (57, 84):
        r.fill((x, 12, x + 3, 29), MID)
        r.fill((x, 29, x + 3, 32), GREY)
    r.fill((60, 30, 84, 32), GREY)
    rug = [[0x31B, 0x2C2, 0x29B]] + [[0x31E, 0x2CB, 0x2C4]] * 3 + [[0x323, 0x2CA, 0x2A3]]
    for y, row in enumerate(rug):
        for x, m in enumerate(row):
            r.under.alpha_composite(fr.layer(m, 1), (48 + x * 16, 48 + y * 16))
    for x in (0, 8):
        for y in (2, 5, 8):
            r.plant(x, y)
    r.mat(56, 144, 32, 16)
    return r


def east_west(em, fr, sign):
    r = Room(EAST_WEST, em)
    r.fill((16, 32, 192, 144), FLOOR)
    r.fill((16, 32, 192, 40), SHADE)
    r.fill((16, 32, 24, 144), SHADE)
    r.wall(1, 12, 2, 10)
    r.counter(3, 2, 11)
    r.counter(7, 2, 11)
    for y, (left, mid, right) in enumerate(((0x328, 0x327, 0x329), (0x32C, 0x2CB, 0x32D), (0x32A, 0x326, 0x32B))):
        for x in range(7):                                                          # rug; its last 4 rows are counter
            m = left if x == 0 else right if x == 6 else mid
            r.under.paste(fr(m).crop((0, 0, 16, 12 if y == 2 else 16)), (48 + x * 16, 64 + y * 16))
    r.fill((48, 108, 160, 112), FLOOR)
    for x in (1, 11):
        r.plant(x, 1)
        r.plant(x, 7)
        r.mat(x * 16, 76, 16, 24)
    sign.mount(r)
    return r


class Sign:
    """LED sign: 15 rows tall plus a row of shadow, scrolling between two end caps"""
    # ink letter, then glyph names from sign_font.txt; _ is a space
    MESSAGE = [("g", "RIGHT"), ("a", "_kavo_tesun_"), ("g", "LEFT"), ("a", "_mirel_dofa_"),
               ("g", "RIGHT"), ("a", "_nusha_kerit_ova_"), ("g", "LEFT"), ("a", "_selun_tami_dor_")]

    def __init__(self):
        self.glyphs, name = {}, None
        for line in open(os.path.join(HERE, "sign_font.txt")).read().split("\n"):
            if line.startswith(":"):
                name = line[1:]
                self.glyphs[name] = []
            elif name and line and not line.startswith("//"):
                self.glyphs[name].append(line)
        w = MESSAGE_W * 8
        self.text, x = {}, 0                                                        # (x, y) -> colour
        parts = []
        for ink, word in self.MESSAGE:
            parts += [(ink, word)] if word in self.glyphs else [(ink, c) for c in word]
        natural = sum(5 if c == "_" else len(self.glyphs[c][0]) + 1 for _, c in parts)
        assert natural <= w, "message is %d pixels, room for %d" % (natural, w)
        spaces = [i for i, (_, c) in enumerate(parts) if c == "_"]
        extra = {i: (w - natural) * (n + 1) // len(spaces) - (w - natural) * n // len(spaces) for n, i in enumerate(spaces)}
        for i, (ink, c) in enumerate(parts):
            if c == "_":
                x += 5 + extra[i]
                continue
            for gy, row in enumerate(self.glyphs[c]):
                for gx, v in enumerate(row):
                    if v != ".":
                        self.text[x + gx, 4 + gy] = INKS[ink][(gx + gy) % 2]
            x += len(self.glyphs[c][0]) + 1

    def rows(self, shift, width):
        """the scrolling part, message moved left by shift, width pixels"""
        im = Image.new("RGBA", (width, 16), PANEL)
        for y, c in ((0, OUTLINE), (1, WHITE), (13, GREY), (14, OUTLINE), (15, MID)):
            ImageDraw.Draw(im).line((0, y, width - 1, y), fill=c)
        for y in range(2, 13):
            for x in range(width):
                c = self.text.get(((x + shift) % (MESSAGE_W * 8), y))
                if c or (x % 2 == 0 and y % 2 == 0):
                    im.putpixel((x, y), c or DOT)
        return im

    def mount(self, room):
        x0, y0 = SIGN_AT
        room.under.paste(self.rows(0, SIGN_W * 8), SIGN_AT)
        for edge, step in ((x0 - 1, -1), (x0 + SIGN_W * 8, 1)):                     # caps: 4 pixels, rounded
            for i, c in enumerate((PANEL, WHITE if step < 0 else GREY, OUTLINE)):
                for y in range(16):
                    if i == 2 and y in (0, 14):
                        continue
                    v = {0: OUTLINE, 1: WHITE, 13: GREY, 14: OUTLINE, 15: MID}.get(y, c) if i < 2 else MID if y == 15 else c
                    room.under.putpixel((edge + step * i, y0 + y), v)


def flips(t):
    for v in (0, 1):
        for h in (0, 1):
            rows = t[::-1] if v else t
            yield h << 10 | v << 11, tuple(tuple(r[::-1]) if h else tuple(r) for r in rows)


def cut(im, x, y):
    """8x8 tile of colours at pixel x, y; None where transparent"""
    px = im.load()
    return tuple(tuple(px[x + i, y + j][:3] if px[x + i, y + j][3] else None for i in range(8)) for j in range(8))


def save_tiles(tiles, per_row, path):
    im = Image.new("P", (per_row * 8, (len(tiles) + per_row - 1) // per_row * 8))
    im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
    for i, t in enumerate(tiles):
        for y, r in enumerate(t):
            for x, v in enumerate(r):
                im.putpixel((i % per_row * 8 + x, i // per_row * 8 + y), v)
    im.save(path, bits=4)


def main():
    if os.path.exists(OUT) and "--force" not in sys.argv:
        sys.exit("data/tilesets/secondary/gateway exists; --force overwrites it and both layouts")
    em = Tiles("building", "shop", 512, 6)
    fr = Tiles("building_frlg", "generic_building_2_frlg", 640, 7)
    sign = Sign()
    rooms = {"NorthSouth": north_south(em, fr), "EastWest": east_west(em, fr, sign)}
    strip = [sign.rows(shift, (MESSAGE_W + SIGN_W) * 8) for shift in range(8)]
    strip = [cut(im, x * 8, y) for im in strip for y in (0, 8) for x in range(MESSAGE_W + SIGN_W)]

    # palettes; everything on the sign has to share one
    colours = lambda t: frozenset(c for r in t for c in r if c)
    sign_set = frozenset().union(*map(colours, strip))
    sets = {sign_set} | {colours(cut(layer, x, y)) for r in rooms.values() for layer in (r.under, r.over)
                         for y in range(0, r.h * 16, 8) for x in range(0, r.w * 16, 8)} - {frozenset()}
    pals = []
    for s in sorted(sets, key=lambda s: (-len(s), sorted(s))):
        assert len(s) <= 15, "%d colours in one tile" % len(s)
        fits = [p for p in pals if len(set(p) | s) <= 15]
        best = max(fits, key=lambda p: (len(set(p) & s), -len(p)), default=None)
        if best is None:
            best = []
            pals.append(best)
        best.extend(sorted(s - set(best)))
    assert len(pals) <= MAX_PALS, "%d palettes" % len(pals)

    tiles, index = [], {}
    pal_of = lambda s: next(i for i, p in enumerate(pals) if s <= set(p))
    def indexed(t, n):
        return tuple(tuple(pals[n].index(c) + 1 if c else 0 for c in r) for r in t)
    def add(t):
        tiles.append(t)
        for flip, f in flips(t):
            index.setdefault(f, len(tiles) - 1 | flip)
    add(((0,) * 8,) * 8)
    sign_pal = pal_of(sign_set)
    strip = [indexed(t, sign_pal) for t in strip]
    tiles += strip[:SIGN_W] + strip[MESSAGE_W + SIGN_W:MESSAGE_W + SIGN_W * 2]      # never shared: they get overwritten

    def entry(t, at):
        if at:                                                                      # cell of the scrolling part
            return 0x200 + SIGN_TILE + at[1] * SIGN_W + at[0] | FIRST_PAL + sign_pal << 12
        s = colours(t)
        if not s:
            return 0
        n = pal_of(s)
        t = indexed(t, n)
        if t not in index:
            add(t)
        return 0x200 + (index[t] & 0x3FF) | index[t] & 0xC00 | FIRST_PAL + n << 12

    metas = []
    def metatile(room, x, y):
        out = []
        for layer in (room.under, room.over):
            for j in (0, 8):
                for i in (0, 8):
                    px, py = x * 16 + i, y * 16 + j
                    sx, sy = (px - SIGN_AT[0]) // 8, (py - SIGN_AT[1]) // 8
                    live = room is rooms["EastWest"] and layer is room.under and 0 <= sx < SIGN_W and 0 <= sy < 2
                    out.append(entry(cut(layer, px, py), (sx, sy) if live else None))
        m = (tuple(out), BEHAVIOUR.get(room.plan[y][x], 0))                         # layer type normal: over = above player
        if m not in metas:
            metas.append(m)
        return 0x200 + metas.index(m)

    black = metatile(rooms["EastWest"], 0, 0)                                       # 0x200
    maps = {name: [metatile(r, x, y) | (r.plan[y][x] in "#CP") << 10 | (0 if r.plan[y][x] in "#CP" else 3) << 12
                   for y in range(r.h) for x in range(r.w)] for name, r in rooms.items()}

    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(os.path.join(OUT, "palettes"))
    os.makedirs(os.path.join(OUT, "anim"))
    save_tiles(tiles, 16, os.path.join(OUT, "tiles.png"))
    save_tiles(strip, MESSAGE_W + SIGN_W, os.path.join(OUT, "anim", "sign.png"))
    for i in range(16):
        cols = pals[i - FIRST_PAL] if 0 <= i - FIRST_PAL < len(pals) else []
        cols = [(0, 0, 0)] + cols + [(0, 0, 0)] * (15 - len(cols))
        with open(os.path.join(OUT, "palettes", "%02d.pal" % i), "w", newline="") as f:
            f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cols))
    open(os.path.join(OUT, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *m) for m, _ in metas))
    open(os.path.join(OUT, "metatile_attributes.bin"), "wb").write(b"".join(struct.pack("<H", b) for _, b in metas))
    for name, cells in maps.items():
        d = P("data/layouts/Gateway_" + name)
        os.makedirs(d, exist_ok=True)
        open(os.path.join(d, "map.bin"), "wb").write(struct.pack("<%dH" % len(cells), *cells))
        open(os.path.join(d, "border.bin"), "wb").write(struct.pack("<4H", *[black | 1 << 10] * 4))
    print("%d metatiles, %d tiles, palettes of %s colours" % (len(metas), len(tiles), [len(p) for p in pals]))


if __name__ == "__main__":
    main()
