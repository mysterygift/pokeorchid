"""G13 (the Unown, Cynthia and the Alph Key): new art for Seven Island's Tanoby chambers, MOCKUPS ONLY until the owner
picks. Every piece is drawn over the installed tile it replaces, in that tile's own palette, so an install is a repack:

  niche(chamber, v)   a back-wall niche that has lit up: one for each of the chamber's letters you've caught
  tablet(letter, v)   a gold tablet with an Unown letter cut in it, set in a maze wall; they appear when a chamber wakes
  light(v)            the glowing light on the Heart's floor that the ring of Unown circles (3 x 3 metatiles)
  doorway(v)          the Viapois eye slab once it has sunk: the way down to the Heart
  key_icon(v)         the Alph Key's Bag icon (24 x 24)

v = 1 is the first pass, v = 2 the perspective, colour and shading pass. Palettes are gTileset_TanobyChamber's (9 or
11 for the niches, 12 for the tablets, 8 and 9 for the floor), so nothing new is added to any palette.
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import maprender as M  # noqa: E402

P = M.Pair("gTileset_General", "gTileset_TanobyChamber")

# the niche's lower metatile in each chamber (east to west), and its palette
NICHE = {"MONEAN": 0x3BE, "LIPTOO": 0x3F4, "WEEPTH": 0x3FB, "DILFORD": 0x399, "SCUFIB": 0x394, "RIXY": 0x38C,
         "VIAPOIS": 0x388}
NICHE_TOP = 0x3B8
EYE_SLAB = 0x3A9

# colours (all in palettes 9, 11 and 12 already)
CREAM = (248, 248, 224)   # 9/11 idx 8
PALE = (230, 222, 164)    # 9/11 idx 2, 12 idx 6
GOLD = (213, 189, 106)    # 9/11 idx 5, 12 idx 12
GOLD2 = (197, 172, 106)   # 9/11 idx 7, 12 idx 8
OCHRE = (172, 148, 74)    # 9/11 idx 3, 12 idx 9
RECESS = (128, 96, 80)    # 9/11 idx 4
SHADE = (131, 106, 106)   # 9/11 idx 10
DEEP = (90, 74, 82)       # 9/11 idx 13
INK = (72, 56, 64)        # 9/11 idx 1
YELLOW = (238, 230, 139)  # 9 idx 9, 12 idx 10
SLATE = (90, 90, 115)     # 12 idx 4
NAVY = (65, 74, 106)      # 12 idx 5
FROST = (222, 230, 238)   # 12 idx 1


def _copy(mid):
    return P.metatile(mid).copy()


def _colours(im):
    return {im.getpixel((x, y)) for y in range(im.height) for x in range(im.width)}


# ------------------------------------------------------------------ the niches
def niche(chamber, v):
    """lower half of a lit niche. The recess (4 px in from each side, rows 2-13) fills with light from the gem"""
    im = _copy(NICHE[chamber])
    px = im.load()
    if v == 1:
        for y in range(2, 14):
            for x in range(6, 10):
                px[x, y] = PALE
        for y in range(6, 10):
            for x in range(7, 9):
                px[x, y] = CREAM
        return im
    # V2: the gem stays and is the light: brightest round it, falling off to gold, and the lintel keeps a strip of
    # shadow because the light is down in the niche. The frame's inner edges and the sill catch it.
    gem = [(x, y) for y in range(6, 10) for x in range(6, 10) if px[x, y] not in (RECESS, SHADE, DEEP, INK)]
    gx = sum(x for x, _ in gem) / len(gem) if gem else 7.5
    gy = sum(y for _, y in gem) / len(gem) if gem else 7.5
    for y in range(2, 14):
        for x in range(6, 10):
            if (x, y) in gem:
                continue
            d = ((x - gx) ** 2 + ((y - gy) / 2.2) ** 2) ** .5
            px[x, y] = SHADE if y == 2 else GOLD2 if y == 3 else CREAM if d < 1.6 else PALE if d < 2.7 else GOLD
    for y in range(4, 14):
        for x in (5, 10):
            if px[x, y] == SHADE:
                px[x, y] = GOLD2 if x == 5 else OCHRE
    for x in range(6, 10):
        px[x, 14] = GOLD
    return im


def niche_top(v):
    """the cap over a lit niche: the light shows at the opening's top edge only on the second pass"""
    im = _copy(NICHE_TOP)
    if v == 2:
        px = im.load()
        for x in range(6, 10):
            if px[x, 15] == INK:
                px[x, 15] = DEEP
    return im


# ------------------------------------------------------------------ Unown letters (G12's 5 x 5 style, eye = o)
GLYPH = {
    "A": [".###.", "#.o.#", "#####", "#...#", "#...#"],
    "B": ["####.", "#.o.#", "####.", "#...#", "####."],
    "C": [".####", "#....", "#.o..", "#....", ".####"],
    "D": ["####.", "#...#", "#.o.#", "#...#", "####."],
    "E": ["#####", "#....", "#o##.", "#....", "#####"],
    "F": ["#####", "#....", "#o##.", "#....", "#...."],
    "G": [".####", "#....", "#.o##", "#...#", ".###."],
    "H": ["#...#", "#...#", "##o##", "#...#", "#...#"],
    "I": ["###", ".o.", ".#.", ".#.", "###"],
    "J": ["..###", "...#.", ".o.#.", "#..#.", ".##.."],
    "K": ["#...#", "#..#.", "#o#..", "#..#.", "#...#"],
    "L": ["#....", "#....", "#.o..", "#....", "#####"],
    "M": ["#...#", "##.##", "#.o.#", "#...#", "#...#"],
    "N": ["#...#", "##..#", "#.o.#", "#..##", "#...#"],
    "O": [".###.", "#...#", "#.o.#", "#...#", ".###."],
    "P": ["####.", "#.o.#", "####.", "#....", "#...."],
    "Q": [".###.", "#...#", "#.o.#", "#..#.", ".##.#"],
    "R": ["####.", "#.o.#", "####.", "#..#.", "#...#"],
    "S": [".####", "#....", ".#o#.", "....#", "####."],
    "T": ["#####", "..#..", ".#o#.", "..#..", "..#.."],
    "U": ["#...#", "#...#", "#.o.#", "#...#", ".###."],
    "V": ["#...#", "#...#", ".#o#.", ".#.#.", "..#.."],
    "W": ["#...#", "#...#", "#.o.#", "##.##", "#...#"],
    "X": ["#...#", ".#.#.", "..o..", ".#.#.", "#...#"],
    "Y": ["#...#", ".#.#.", "..o..", "..#..", "..#.."],
    "Z": ["#####", "...#.", "..o..", ".#...", "#####"],
    "!": [".#.", ".#.", ".o.", "...", ".#."],
    "?": [".###.", "#...#", "..o#.", ".....", "..#.."],
}

# the letters behind each door (src/tanoby_delta.c), east to west
LETTERS = {"MONEAN": "A?", "LIPTOO": "CDHOU", "WEEPTH": "NSEI", "DILFORD": "PLJRQ", "SCUFIB": "YTGFK", "RIXY": "VWXMB",
           "VIAPOIS": "Z!"}
ORDER = ["MONEAN", "LIPTOO", "WEEPTH", "DILFORD", "SCUFIB", "RIXY", "VIAPOIS"]


def tablet(letter, v):
    """the eye slab's frame with a letter in place of the eye"""
    im = _copy(EYE_SLAB)
    px = im.load()
    for y in range(3, 10):                    # clear the eye (panel rows 2-10, cols 1-14)
        for x in range(2, 14):
            px[x, y] = PALE
    rows = GLYPH[letter]
    w = len(rows[0])
    x0, y0 = 8 - (w + 1) // 2 + (1 if w == 3 else 0), 4
    if v == 1:
        for j, r in enumerate(rows):
            for i, c in enumerate(r):
                if c == "#":
                    px[x0 + i, y0 + j] = NAVY
                elif c == "o":
                    px[x0 + i, y0 + j] = SLATE
        return im
    # V2: the panel is set back a little (a shadow under the top band), the letter is cut: dark in the groove, the
    # groove's lower edge catching the light, and the eye is a polished boss in the middle
    for x in range(1, 15):
        px[x, 2] = GOLD2
    for x in range(1, 15):
        px[x, 3] = GOLD if px[x, 3] == PALE else px[x, 3]
    for j, r in enumerate(rows):
        for i, c in enumerate(r):
            if c == "#":
                px[x0 + i, y0 + j] = NAVY
    for j, r in enumerate(rows):
        for i, c in enumerate(r):
            below = rows[j + 1][i] if j + 1 < len(rows) else "."
            if c == "#" and below == "." and px[x0 + i, y0 + j + 1] == PALE:
                px[x0 + i, y0 + j + 1] = YELLOW
            right = r[i + 1] if i + 1 < len(r) else "."
            if c == "#" and right == "." and px[x0 + i + 1, y0 + j] == PALE:
                px[x0 + i + 1, y0 + j] = GOLD
            if c == "o":
                px[x0 + i, y0 + j] = FROST
    return im


# ------------------------------------------------------------------ the Heart's light
FLOOR = 0x3C9                                  # the chambers' plain floor


def light(v):
    """3 x 3 metatiles of floor, the light in the middle one"""
    base = Image.new("RGB", (48, 48))
    f = _copy(FLOOR)
    for j in range(3):
        for i in range(3):
            base.paste(f, (i * 16, j * 16))
    px = base.load()
    floor = _colours(f)
    if v == 1:
        for y in range(16, 32):
            for x in range(16, 32):
                d = ((x - 23.5) ** 2 + (y - 23.5) ** 2) ** .5
                if d < 3:
                    px[x, y] = CREAM
                elif d < 6:
                    px[x, y] = YELLOW
                elif d < 7.5:
                    px[x, y] = GOLD
        return base
    # V2: a low round dais of the maze's grey stone, seen from above (top in full, side below, lit from the top
    # left), with a ball of white light floating over it and a halo dotted round it. Palette 8, like the floor.
    WHITE, ICE, SKY, STONE, STONE2, STONE3, SAND = (222, 230, 238), (189, 205, 230), (156, 180, 222), (148, 148, 172), \
        (115, 115, 148), (98, 98, 123), (213, 197, 131)
    cx, cy, rx, ry, side = 23.5, 27.0, 10.5, 5.0, 4
    ell = lambda x, y, ox=0, oy=0, k=1.0: ((x - cx - ox) / (rx * k)) ** 2 + ((y - cy - oy) / (ry * k)) ** 2
    for y in range(48):                       # the floor shadow, right and below
        for x in range(48):
            if ell(x, y, 2, side + 2) <= 1 and ell(x, y, 0, side) > 1 and ell(x, y) > 1:
                px[x, y] = SAND
    for y in range(48):                       # the side
        for x in range(48):
            if any(ell(x, y - s) <= 1 for s in range(side + 1)) and ell(x, y) > 1:
                px[x, y] = STONE if x < cx - 4 else STONE2 if x < cx + 5 else STONE3
    for y in range(48):                       # the top
        for x in range(48):
            e = ell(x, y)
            if e <= 1:
                px[x, y] = STONE if e > .78 and (x - cx) + (y - cy) * 2 > 0 else ICE if e > .78 else ICE
                if e < .3:
                    px[x, y] = WHITE
    for y in range(48):                       # the light: a ball over the middle, rim in sky blue
        for x in range(48):
            d = ((x - cx) ** 2 + (y - (cy - 8)) ** 2) ** .5
            if d < 2.2:
                px[x, y] = WHITE
            elif d < 3.6:
                px[x, y] = ICE
            elif d < 4.4:
                px[x, y] = SKY
            elif d < 7.5 and (x + y) % 3 == 0 and px[x, y] in floor:
                px[x, y] = WHITE
    return base


# ------------------------------------------------------------------ the way down
DELTA_DOOR = 0x3A6


def doorway(v):
    if v == 1:
        return _copy(DELTA_DOOR)
    # V2: the eye slab's frame stays, its panel has gone down into the floor: a dark opening with three steps going
    # down, each tread lit at its front edge, the deepest one lost in the dark
    im = _copy(EYE_SLAB)
    px = im.load()
    for y in range(2, 15):
        for x in range(2, 14):
            px[x, y] = INK
    for k, (y, c) in enumerate(((12, GOLD2), (9, OCHRE), (6, SHADE))):
        for x in range(2 + k, 14 - k):
            px[x, y] = c
            px[x, y + 1] = DEEP if k < 2 else INK
    for y in range(2, 15):
        px[2, y] = GOLD if px[2, y] == INK else px[2, y]
        px[13, y] = OCHRE if px[13, y] == INK else px[13, y]
    return im


# ------------------------------------------------------------------ the Bag icon
def key_icon(v):
    """24 x 24 on transparent. v = 0: the Key to Room 1's icon as it is (no new art). 1, 2: an old stone key with the
    Unown eye in its bow"""
    if v == 0:
        src = Image.open(os.path.join(M.ROOT, "graphics/items/icons/key_to_room_1.png"))
        pal = [tuple(map(int, l.split())) for l in open(os.path.join(M.ROOT, "graphics/items/icon_palettes/key.pal")).read().split("\n")[3:19]]
        out = Image.new("RGBA", src.size, (0, 0, 0, 0))
        sp, op = src.convert("P").load(), out.load()
        for y in range(src.height):
            for x in range(src.width):
                if sp[x, y]:
                    op[x, y] = pal[sp[x, y]] + (255,)
        return out
    out = Image.new("RGBA", (24, 24), (0, 0, 0, 0))
    px = out.load()
    stone = [(222, 213, 189), (189, 180, 156), (148, 139, 115), (98, 90, 82), (57, 49, 57)]
    eye = [(255, 255, 255), (123, 189, 222), (57, 98, 156)]

    def put(x, y, c):
        if 0 <= x < 24 and 0 <= y < 24:
            px[x, y] = c + (255,)
    # the bow: a ring, 11 across, upper left; the shaft runs down to the right; two teeth
    cx, cy = 8, 8
    for y in range(24):
        for x in range(24):
            d = ((x - cx) ** 2 + (y - cy) ** 2) ** .5
            if 3.2 <= d < 6.2:
                lit = (x - cx) + (y - cy) < -2
                put(x, y, stone[0] if lit and v == 2 else stone[1] if v == 2 or lit else stone[1])
                if v == 2 and (x - cx) + (y - cy) > 4:
                    put(x, y, stone[2])
    for y in range(24):                        # the shaft, three pixels across, and two teeth
        for x in range(24):
            t = ((x - 12) + (y - 12)) / 2
            off = ((x - 12) - (y - 12)) / 2 ** .5
            if 0 <= t <= 9 and abs(off) <= 1.3:
                put(x, y, stone[1] if off < 0 or v == 1 else stone[2])
    for (x, y) in ((18, 21), (19, 22), (17, 22), (20, 19), (21, 20), (21, 18)):
        put(x, y, stone[2])
    for y in range(24):                        # sel-out: ink only right and below
        for x in range(24):
            if px[x, y][3] == 0:
                continue
            r = x + 1 < 24 and px[x + 1, y][3] == 0
            d = y + 1 < 24 and px[x, y + 1][3] == 0
            if r or d:
                px[x, y] = (stone[4] if v == 1 else stone[3]) + (255,)
    for (x, y) in ((cx - 1, cy), (cx, cy), (cx + 1, cy), (cx, cy - 1), (cx, cy + 1)):
        put(x, y, eye[1])
    put(cx, cy, eye[2])
    if v == 2:
        put(cx - 1, cy - 1, eye[0])
    return out
