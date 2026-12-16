"""The inside of the farm cottage: log walls, boards, and what's fixed to the spot (the bed, the work table, the furniture catalogue on its
shelf, the stove, and the kitchen that takes the firewood's place). Walnut, the same as the town's log houses.

The bed, the bookcase and the sink are Hoenn's own (gTileset_GenericBuilding) with a colour-for-colour swap, the window and the posts are cut from
the log house, and the rest is new. Nothing here touches a tileset or a map: cottage_install.py does that.
Run:   .venv/bin/python -B dev_scripts/pinestamp_allotments/cottage_art.py   -> mockups/cottage_inside_v1_*.png
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
for d in ("pinestamp_tileset", "rail_tileset", "tile_depth"):
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts", d))
import town                                                             # noqa: E402
import tsio                                                             # noqa: E402
from core import P, Art                                                 # noqa: E402
from PIL import Image, ImageDraw, ImageFont                             # noqa: E402

BLACK = (0, 0, 0)
L, M, D, K = (205, 156, 115), (172, 115, 82), (131, 82, 65), (90, 57, 57)
F1, F2, F3 = (238, 205, 164), (230, 189, 148), (205, 156, 115)      # the floor: paler than the walls, and closer together
P8, P9, P10 = P[8], P[9], P[10]
HOUSE = town.house(5)
A_, B_, C_ = (131, 131, 139), (98, 98, 123), (65, 74, 106)

PALS = {                                                                # slot 0 is see-through
    6: [L, M, D, K, F1, F2, BLACK, None, None, None, (82, 82, 82), (115, 115, 115)],      # the last two shade the inside of a tent
    7: [L, M, D, K, A_, B_, C_, (222, 230, 238), (189, 205, 230), (156, 180, 222), (115, 189, 246), (98, 172, 238)],
    8: list(P8.values()),
    9: list(P9.values()),
    10: list(P10.values()),
}


def art(text, pal, w=None):
    rows = text.split("\n")
    rows = [r for r in rows if r.strip()]
    a = Art(w or max(len(r) for r in rows), len(rows))
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            if c not in ". ":
                a.put(x, y, pal[c])
    return a


# ---------------------------------------------------------------- walls and floor

WALL_ROWS = "KLMMDK" + "LMMDK" * 4 + "KDMDKK"                           # a beam, four logs, a skirting board


def wall():
    a = Art(16, 32)
    k = {"L": L, "M": M, "D": D, "K": K}
    for y, c in enumerate(WALL_ROWS):
        for x in range(16):
            a.put(x, y, k[c])
    for x, y in ((3, 8), (4, 8), (11, 13), (12, 13), (6, 18), (7, 18), (13, 23), (14, 23)):       # grain
        a.put(x, y, D)
    for x, y in ((9, 7), (10, 7), (2, 12), (14, 17), (4, 22)):
        a.put(x, y, L)
    return a


def floor(variant=0):
    """long boards running away from the camera, two to a cell"""
    a = Art(16, 16)
    for y in range(16):
        for x in range(16):
            b = x % 8
            a.put(x, y, F3 if b == 7 else F1 if b == 0 else F2)
    joints = {0: (), 1: ((0, 9),), 2: ((8, 4),)}[variant]
    for x0, y0 in joints:
        for x in range(x0, x0 + 7):
            a.put(x, y0, F3); a.put(x, y0 + 1, F1)
        a.put(x0 + 3, y0 - 2, F3)
    return a


def post():
    """a post from the log house, over the wall's full height"""
    a = Art(8, 32)
    for y in range(32):
        r = 60 if y >= 30 else 59 if y >= 29 else 40 + y % 16
        for x in range(8):
            a.put(x, y, HOUSE.px[r][8 + x])
    return a


def window():
    a = Art(14, 15)
    for y in range(12):
        for x in range(12):
            a.put(x + 1, y, HOUSE.px[41 + y][18 + x])
    for x in range(14):                                                 # a sill, with its shadow
        a.put(x, 12, L); a.put(x, 13, M); a.put(x, 14, K)
    return a


GRAIN = {(5, 4), (5, 5), (5, 6), (9, 13), (9, 14), (9, 15), (9, 16), (6, 20), (6, 21)}


def partition(h):
    """a log wall seen from above, running away from the camera, with the logs' ends at the near side. h: its length in cells"""
    a = Art(16, h * 16)
    top = h * 16 - 22
    for y in range(h * 16):
        for x in range(16):
            if y < top:
                a.put(x, y, K if x in (0, 15) else L if x in (1, 2) else D if x in (13, 14) or (x, y % 24) in GRAIN else M)
            else:
                a.put(x, y, K)
    for i in range(4):                                                  # four log ends
        y0 = top + 1 + i * 5
        for y in range(4):
            for x in range(2, 14):
                if (x in (2, 13)) and y in (0, 3):
                    continue
                a.put(x, y0 + y, L if y == 0 else M)
        for x in range(6, 10):
            a.put(x, y0 + 1, D); a.put(x, y0 + 2, L)
    for x in range(1, 15):
        a.put(x, top - 1, L)
    return a


# ---------------------------------------------------------------- what's fixed

def cut(ids, key, skip):
    """a piece of Hoenn's house tiles, colour for colour. key(c, x, y) -> the new colour or None"""
    g = tsio.Pair("primary/building", "secondary/generic_building")
    im = Image.new("RGB", (len(ids[0]) * 16, len(ids) * 16))
    for y, r in enumerate(ids):
        for x, m in enumerate(r):
            g.render_meta(im, m, x * 16, y * 16)
    a = Art(im.width, im.height)
    for y in range(im.height):
        for x in range(im.width):
            if not skip(x, y):
                a.put(x, y, key(im.getpixel((x, y)), x, y))
    return a


INK_ = (65, 74, 106)


def bed():
    top = [(6, 23), (5, 24), (4, 25)] + [(3, 26)] * 5 + [(4, 25)] + [(4, 25)] + [(4, 25)] + [(3, 26)] * 14 + [(4, 25)] * 2 + [(4, 25)] * 2 + [(4, 25)]
    edge = {0: (7, 23), 1: (6, 24), 2: (5, 25)}

    def skip(x, y):
        if y >= 31:
            return True
        if y in edge:
            return not edge[y][0] <= x <= edge[y][1]
        if y in (28, 29, 30):
            return not (6 <= x <= 25) if y == 28 else not (6 <= x <= 8 or 22 <= x <= 25) if y == 30 else not (6 <= x <= 25)
        return not 5 <= x <= 26

    def key(c, x, y):
        quilt = 11 <= y <= 26
        if c in ((189, 180, 49), (156, 148, 16), (222, 213, 82)):
            return None
        return {INK_: P9["c"] if quilt and 5 < x < 26 else P9["K"], (164, 164, 255): P9["a"], (131, 139, 230): P9["b"], (115, 115, 164): P9["c"],
                (189, 189, 164): P9["D"] if quilt else P9["L"] if y < 3 or y > 26 else P9["M"], (139, 139, 139): P9["D"],
                (255, 255, 255): P9["w"], (230, 222, 246): P9["s"]}[c]
    return cut([[0x25a, 0x25b], [0x262, 0x263]], key, skip)


BOOKS = [P8["b"], P8["y"], P8["e"], P8["c"], P8["x"], P8["f"]]


def bookcase():
    """the furniture catalogue lies open on top"""
    def skip(x, y):
        return y < 11 or y >= 40 or (y == 11 and 4 <= x < 28)

    def key(c, x, y):
        if c == (255, 255, 255):
            return P8["L"]
        if c in ((172, 222, 230), (98, 156, 139)):
            return P8["M"]
        if c == (123, 180, 189):
            return P8["D"]
        if c == INK_:
            return P8["K"]
        return BOOKS[(x // 3 + (y // 9) * 2) % 6]
    a = cut([[0x26e, 0x26f], [0x276, 0x277], [0x27e, 0x27f]], key, skip)
    book = art("""
..iiiii.iiiii..
.iwwwwwiwwwwwi.
.iwbbwwiwyyywi.
iwwbbwswsyyywwi
iwwwwwswswwwwwi
iswwwssisswwwsi
.iiiiiiiiiiiii.
""", P8)
    return a.blit(book, 8, 10)


def table():
    """planks on a solid frame, with a plane and a saw"""
    a = Art(32, 32)
    for y in range(2, 22):
        for x in range(1, 31):
            e = P8["K"] if y == 2 or x in (1, 30) else P8["M"] if x == 29 else P8["L"]
            a.put(x, y, e)
    for y in (8, 14):
        for x in range(2, 30):
            a.put(x, y, P8["M"])
    for x, y in ((9, 5), (10, 5), (22, 11), (23, 11), (6, 18), (7, 18), (17, 18)):
        a.put(x, y, P8["M"])
    for x in range(2, 30):
        a.put(x, 21, P8["M"])
    for y in range(22, 27):
        for x in range(1, 31):
            a.put(x, y, P8["K"] if y in (22, 26) or x in (1, 30) else P8["D"])
    for y in range(27, 31):
        for x0 in (2, 26):
            for x in range(x0, x0 + 4):
                a.put(x, y, P8["K"] if x in (x0, x0 + 3) or y == 30 else P8["D"])
    a.blit(art("""
....KK....
...KddK...
.KKKKKKKK.
KeeedeeefK
KfffffffcK
.KKKKKKKK.
""", dict(P8, d=P8["M"], e=P8["L"], f=P8["D"], c=P8["K"])), 4, 9)
    a.blit(art("""
.ii...........
iddiiiiiiiii..
idxxxxxxxxxxi.
iddxxxxxxxxxxi
.iiyiyiyiyiyii
""", dict(P8, d=P8["f"])), 15, 11)
    return a


PIPE = "\n".join(["........iyxyi..."] * 14)
STOVE = """
.......iiyxyii..
..iiiiiiiiiiiii.
.iyyyyyyiyyyyyyi
.iyxxxxyyyyyyyyi
.iyxxyyyyyyyyyyi
.iyyyyyyyyyyyyyi
.iiiiiiiiiiiiiii
.iyyyyyyyyyyyyyi
.iyiiiiiiiiiiiyi
.iyi1111111111yi
.iyi1111111111yi
.iyi2222222222yi
.iyi3333333333yi
.iyiiiiiiiiiiiyi
.iyyyyyxxxyyyyyi
.iyyyyyyyyyyyyyi
.iiiiiiiiiiiiiii
..ii.........ii.
..ii.........ii.
"""


def stove(lit):
    a = art(PIPE + "\n" + STOVE, dict(P8, **{"1": P8["i"], "2": P8["i"], "3": P8["K"]}), 16)
    o = Art(16, 40)
    o.blit(a, 0, 40 - a.h)
    if lit:
        fire = """
iffeffeffi
feedeeddef
edwdddwdde
bebeebebeb
"""
        o.blit(art(fire, P8), 4, 40 - len(STOVE.split()) + 9)
        kettle = """
...iii...
..i...i..
..ibbbi..
c.babbbc.
ccabbbbbc
.cabbbbbc
..cbbbbbc
..cccccc.
"""
        o.blit(art(kettle, P8), 1, 14)
    return o


def firewood():
    """cut logs, stacked two deep where the kitchen will go"""
    end = """
.KKKK.
KLLLMK
KLMDMK
KLDMMK
KMMMDK
.KKKK.
"""
    a = Art(32, 40)
    log = art(end, P8)
    for n, y0, x0 in ((5, 34, 1), (4, 29, 4), (3, 24, 7)):
        for i in range(n):
            a.blit(log, x0 + i * 6 + (0 if n != 5 else 0), y0)
    return a


def counter():
    """a sink and a hob over walnut cupboards"""
    def skip(x, y):
        return y < 16 or y >= 40 or (y == 21 and x in (0, 31)) or (y == 38 and (x < 2 or x > 29)) or (33 <= y <= 37 and x in (0, 31))

    def key(c, x, y):
        if y < 21 and c == (213, 213, 180):
            return None
        if y < 32:
            return {(213, 213, 180): P8["s"], (255, 255, 255): P8["w"], INK_: P8["i"], (180, 180, 164): P8["x"], (189, 189, 164): P8["x"],
                    (123, 123, 131): P8["y"]}[c]
        return {INK_: P8["K"], (172, 139, 57): P8["M"], (148, 115, 41): P8["D"], (213, 180, 131): P8["L"], (213, 197, 74): P8["L"],
                (156, 148, 16): None, (189, 180, 49): None}.get(c, P8["K"])
    a = cut([[0x205, 0x205], [0x26c, 0x26d], [0x274, 0x275]], key, skip)
    pan = """
...iiiiii..
..iabbbbci.
iiibbeebci.
..ibeebbci.
..iccccci..
...iiiii...
"""
    return a.blit(art(pan, P8), 17, 21)


def shelf():
    """over the counter: jars and bowls"""
    return art("""
..ii..iii..........iii..iii.
.ixxiibbbi..iiii..iwwwiieeei
.ixxiibabi.iyxxyi.iwswiiedei
.ixxiibbbi.iyyyyi.iwwwiieeei
LLLLLLLLLLLLLLLLLLLLLLLLLLLL
KKKKKKKKKKKKKKKKKKKKKKKKKKKK
.K........................K.
""", P8)


def mat():
    a = Art(32, 16)
    for y in range(2, 15):
        for x in range(1, 31):
            c = "f" if y in (2, 14) or x in (1, 30) else "e" if (x // 2 + y) % 4 else "d"
            a.put(x, y, P8[c])
    return a


# ---------------------------------------------------------------- the room plans

class Room:
    """w by h cells. what: for every cell, 'v' nothing, 'w' wall (two rows), '.' floor"""

    def __init__(self, plan):
        self.plan = [r for r in plan.split()]
        self.w, self.h = len(self.plan[0]), len(self.plan)
        self.back, self.front = Art(self.w * 16, self.h * 16), Art(self.w * 16, self.h * 16)
        wa = wall()
        for y, r in enumerate(self.plan):
            for x, c in enumerate(r):
                if c == "w":
                    self.back.blit(part(wa, 0, (0 if y == 0 or self.plan[y - 1][x] != "w" else 16)), x * 16, y * 16)
                elif c in ".,;":
                    self.back.blit(floor(".,;".index(c)), x * 16, y * 16)
                else:
                    self.back.rect(x * 16, y * 16, x * 16 + 15, y * 16 + 15, BLACK)

    def put(self, a, x, y):
        self.front.blit(a, x, y)
        return self

    def image(self):
        im = Image.new("RGB", (self.w * 16, self.h * 16))
        for a in (self.back, self.front):
            for y in range(a.h):
                for x in range(a.w):
                    if a.px[y][x]:
                        im.putpixel((x, y), a.px[y][x])
        return im


def part(a, x0, y0, w=16, h=16):
    o = Art(w, h)
    for y in range(h):
        for x in range(w):
            o.put(x, y, a.get(x0 + x, y0 + y))
    return o


MAIN = ["wwwwwwwwww", "wwwwwwwwww", "..........", "...,......", "......;...", ".;........", ".......,..", "..,.......", "..........", ]


def fittings(r, x0, kitchen, bed_at=None):
    """the main room's, with its left edge at cell x0"""
    px = x0 * 16
    r.put(bookcase(), px + 16, 0)
    r.put(window(), px + 49, 7)
    r.put(stove(kitchen), px + 64, 0)
    if kitchen:
        r.put(counter(), px + 80, 0); r.put(shelf(), px + 82, 6)
    else:
        r.put(firewood(), px + 80, 0)
    if bed_at is None:
        r.put(bed(), px + 128, 32)
    r.put(table(), px + 128, 80)
    r.put(mat(), px + 64, 128)
    r.put(post(), px + 152, 0)


def start(kitchen):
    r = Room("\n".join(MAIN))
    r.put(post(), 0, 0)
    fittings(r, 0, kitchen)
    return r


WING = ["wwwwww", "wwwwww", "......", ".,....", "....;.", "......", "..;...", "......", ".....,", "......", ".;....", "......"]


def plan_a(kitchen):
    """the wing opened right up: one big room"""
    r = Room("\n".join(WING[y] + (MAIN[y] if y < 9 else "v" * 10) for y in range(12)))
    r.put(post(), 0, 0); r.put(window(), 17, 7); r.put(window(), 65, 7)
    r.put(post(), 96, 0)                                                # where the start room has its corner, so only the wing changes
    fittings(r, 6, kitchen)
    return r


def plan_b(kitchen):
    """the wing as a bedroom, behind a log wall"""
    r = Room("\n".join(WING[y] + (MAIN[y] if y < 9 else "v" * 10) for y in range(12)))
    r.put(post(), 0, 0); r.put(window(), 17, 7); r.put(window(), 49, 7)
    r.put(partition(5), 80, 0)
    r.put(bed(), 0, 32)
    fittings(r, 6, kitchen, bed_at=0)
    return r


# ---------------------------------------------------------------- into tiles

BASE = {"wall": (516, 517, 532, 533), "poster": (576, 577, 592, 593), "floor": (548, 549, 564, 565)}     # the secret base's own tiles that
                                                                        # its decoration blocks are drawn over: logs and boards go in their place


def base_tiles():
    """tile id -> its pixels, for the secret base's own blocks (all in palette 6)"""
    out = {}
    for k, a in (("wall", part(wall(), 0, 16)), ("poster", part(wall(), 0, 16)), ("floor", floor())):
        for i, t in enumerate(BASE[k]):
            out[t] = quant(a, (i % 2) * 8, (i // 2) * 8)[1]
    return out


def quant(a, x0, y0):
    """8 by 8 pixels as (palette, indices), or None if empty; raises if no palette has all the colours"""
    px = [[a.get(x0 + x, y0 + y) for x in range(8)] for y in range(8)]
    cols = {c for r in px for c in r if c}
    if not cols:
        return None
    for n, p in PALS.items():
        if cols <= set(p):
            return n, tuple(tuple(p.index(c) + 1 if c else 0 for c in r) for r in px)
    raise ValueError("no palette for %s" % sorted(cols))


class Packer:
    """Rooms -> blocks. free: the tile ids it may use; first: the id of its first block"""

    def __init__(self, free, first=0x344, keep=None):
        self.free, self.first = list(free), first
        self.tiles = {}                                                 # pixels -> entry without palette
        self.used, self.blocks, self.clash = {}, {}, []
        for t, q in (keep or {}).items():
            self.learn(t, q)

    def learn(self, t, q):
        for f, v in enumerate((q, tuple(r[::-1] for r in q), q[::-1], tuple(r[::-1] for r in q[::-1]))):
            self.tiles.setdefault(v, t | f << 10)

    def entry(self, a, x, y):
        try:
            q = quant(a, x, y)
        except ValueError as e:
            self.clash.append((x, y, str(e)))
            return 0
        if q is None:
            return 0
        if q[1] not in self.tiles:
            t = self.free.pop(0)
            self.used[t] = q[1]
            self.learn(t, q[1])
        return self.tiles[q[1]] | q[0] << 12

    def room(self, r):
        """-> the room as rows of block ids"""
        out = []
        for cy in range(r.h):
            row = []
            for cx in range(r.w):
                m = tuple(self.entry(a, cx * 16 + i % 2 * 8, cy * 16 + i // 2 * 8) for a in (r.back, r.front) for i in range(4))
                row.append(self.blocks.setdefault(m, self.first + len(self.blocks)))
            out.append(row)
        return out


# ---------------------------------------------------------------- mockups

class CaveSet(tsio.Tileset):
    """the red cave secret base (its blocks are one folder up), with logs and boards for its rock"""

    def __init__(self):
        sb = os.path.join(ROOT, "data/tilesets/secondary/secret_base")
        im = Image.open(os.path.join(sb, "red_cave/tiles.png"))
        self.tiles = [[[im.getpixel((x + i, y + j)) & 15 for i in range(8)] for j in range(8)] for y in range(0, im.height, 8) for x in range(0, im.width, 8)]
        self.tiles += [[[0] * 8] * 8] * (512 - len(self.tiles))
        self.pals = [tsio.load_pal(os.path.join(sb, "red_cave/palettes/%02d.pal" % i)) for i in range(16)]
        raw = open(os.path.join(sb, "metatiles.bin"), "rb").read()
        self.metatiles = [struct.unpack_from("<8H", raw, i) for i in range(0, len(raw), 16)]
        raw = open(os.path.join(sb, "metatile_attributes.bin"), "rb").read()
        self.attrs = list(struct.unpack("<%dH" % (len(raw) // 2), raw))


FIRST_FREE = 512 + 83                                                   # the red cave has 83 tiles


def pair(pk=None):
    """the game's view of it, in memory only"""
    p = tsio.Pair("primary/secret_base")
    p.s = CaveSet()
    for n, c in PALS.items():
        p.s.pals[n] = ([(0, 0, 0)] + [q or (0, 0, 0) for q in c] + [(0, 0, 0)] * 16)[:16]
    for t, q in list(base_tiles().items()) + list(pk.used.items() if pk else ()):
        p.s.tiles[t - 512] = q
    if pk:
        p.s.metatiles += list(pk.blocks)
    return p


def decor_table():
    """decoration name -> (rows of block ids), read from the game's own data"""
    import re
    lab = dict(re.findall(r"#define METATILE_SecretBase_(\w+)\s+(0x[0-9A-Fa-f]+)", open(os.path.join(ROOT, "include/constants/metatile_labels.h")).read()))
    shapes = dict(re.findall(r"\.id = DECOR_(\w+),.*?\.shape = DECORSHAPE_(\dx\d)", open(os.path.join(ROOT, "src/data/decoration/header.h")).read(), re.S))
    out = {}
    for n, body in re.findall(r"DecorGfx_(\w+)\[\] = \{(.*?)\};", open(os.path.join(ROOT, "src/data/decoration/tiles.h")).read(), re.S):
        ids = [int(lab[t], 16) for t in re.findall(r"DECOR_TILE\((\w+)\)", body) if t in lab]
        if n in shapes and ids:
            w = int(shapes[n][0])
            out[n] = [ids[i:i + w] for i in range(0, len(ids), w)]
    return out


def player(im, x, y):
    s = Image.open(os.path.join(ROOT, "graphics/object_events/pics/people/brendan/walking.png")).crop((0, 0, 16, 32))
    sprite(im, s, x * 16, y * 16 - 16)


def sprite(im, s, x, y):
    pal = s.getpalette()
    for j in range(s.height):
        for i in range(s.width):
            c = s.getpixel((i, j))
            if c:
                im.putpixel((x + i, y + j), tuple(pal[c * 3:c * 3 + 3]))


def font(n):
    return ImageFont.truetype("/System/Library/Fonts/Supplemental/Arial Bold.ttf", n)


def furnished(p, grid, things, who):
    """grid: rows of block ids. things: (decoration, x of its left, y of its foot) or (doll, x, y)"""
    table = decor_table()
    im = Image.new("RGB", (len(grid[0]) * 16, len(grid) * 16))
    for y, r in enumerate(grid):
        for x, m in enumerate(r):
            p.render_meta(im, m, x * 16, y * 16)
    dolls = []
    for n, x, y in things:
        if n not in table:
            dolls.append((n, x, y))
            continue
        rows = table[n]
        for j, r in enumerate(rows):
            for i, m in enumerate(r):
                cy = y - len(rows) + 1 + j
                p.render_meta(im, m + (1 if cy < 2 and "POSTER" not in n else 0), (x + i) * 16, cy * 16)
    for n, x, y in dolls:
        s = Image.open(os.path.join(ROOT, "graphics/object_events/pics/dolls/%s.png" % n))
        sprite(im, s, x * 16 + 8 - s.width // 2, y * 16 + 16 - s.height - (4 if s.height == 16 else 0))
    player(im, *who)
    return im


def mockups(out):
    pk = Packer(range(FIRST_FREE, 1024), keep=base_tiles())
    rooms = {"start": start(False), "kitchen": start(True), "a": plan_a(True), "a0": plan_a(False), "b": plan_b(True)}
    ids, n = {}, {}
    for k, r in rooms.items():
        ids[k] = pk.room(r)
        n[k] = (len(pk.used), len(pk.blocks))
    p = pair(pk)
    for k, r in rooms.items():                                          # what the game would draw must be what was drawn
        a, b = r.image(), Image.new("RGB", (r.w * 16, r.h * 16))
        for y, row in enumerate(ids[k]):
            for x, m in enumerate(row):
                p.render_meta(b, m, x * 16, y * 16)
        print(k, n[k], "same" if a.tobytes() == b.tobytes() else "DIFFERENT")
    print("clashes", pk.clash, "palettes", sorted({m >> 12 for b in pk.blocks for m in b if m}))
    return pk, p, ids


def panel(title, note, im, scale=3):
    o = Image.new("RGB", (im.width * scale + 24, im.height * scale + 74), (38, 42, 54))
    d = ImageDraw.Draw(o)
    d.text((12, 8), title, font=font(22), fill=(255, 255, 255))
    d.text((12, 37), note, font=font(14), fill=(190, 198, 214))
    o.paste(im.resize((im.width * scale, im.height * scale), 0), (12, 62))
    return o


def stack(rows, path):
    hs = [max(i.height for i in r) for r in rows]
    o = Image.new("RGB", (max(sum(i.width for i in r) for r in rows), sum(hs)), (38, 42, 54))
    y = 0
    for r, h in zip(rows, hs):
        x = 0
        for i in r:
            o.paste(i, (x, y)); x += i.width
        y += h
    o.save(path)


if __name__ == "__main__":
    S = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "mockups")
    os.makedirs(S, exist_ok=True)
    pk, p, g = mockups(S)
    f1 = [("SKY_POSTER", 7, 1), ("RED_PLANT", 0, 3), ("RAGGED_DESK", 1, 6), ("RAGGED_CHAIR", 2, 7), ("pikachu_doll", 1, 5), ("TROPICAL_PLANT", 0, 8),
          ("CUTE_TV", 7, 2)]
    m1 = [("SKY_POSTER", 13, 1), ("KISS_POSTER", 2, 1), ("SURF_MAT", 1, 6), ("BIG_PLANT", 0, 11), ("RAGGED_DESK", 2, 9), ("RAGGED_CHAIR", 3, 10),
          ("pikachu_doll", 2, 8), ("big_snorlax_doll", 1, 3), ("RED_PLANT", 5, 3), ("COLORFUL_PLANT", 6, 8), ("CUTE_TV", 13, 2), ("SMALL_DESK", 15, 8), ("skitty_doll", 15, 8)]
    m2 = [("SKY_POSTER", 13, 1), ("SURF_MAT", 1, 6), ("BIG_PLANT", 0, 11), ("RAGGED_DESK", 8, 6), ("RAGGED_CHAIR", 9, 7), ("pikachu_doll", 8, 5), ("RED_PLANT", 4, 3),
          ("big_snorlax_doll", 1, 9), ("COLORFUL_PLANT", 6, 8), ("CUTE_TV", 14, 2), ("SMALL_DESK", 15, 8), ("skitty_doll", 15, 8)]
    stack([[panel("Start: one room", "Bed, work table, catalogue shelf, cold stove. Walls and floor empty.", furnished(p, g["start"], [], (4, 6))),
            panel("With the kitchen", "The stove is lit; a sink and hob take the firewood's place.", furnished(p, g["kitchen"], [], (5, 4))),
            panel("Furnished", "With the game's own decorations, as the player might lay them out.", furnished(p, g["kitchen"], f1, (4, 4)))]],
          os.path.join(S, "cottage_inside_v1_start.png"))
    stack([[panel("Extension A: open wing", "One big L-shaped room. The bed stays where it was.", furnished(p, g["a"], [], (8, 6))),
            panel("Extension A, furnished", "The kitchen is drawn in all four: it's bought separately.", furnished(p, g["a"], m1, (9, 5)))],
           [panel("Extension B: bedroom wing", "A log wall with a way through. The bed moves into the wing.", furnished(p, g["b"], [], (8, 6))),
            panel("Extension B, furnished", "%d new tiles of %d free, %d blocks, %d palettes, %d clashes (both plans)." % (len(pk.used), 1024 - FIRST_FREE, len(pk.blocks), 4, len(pk.clash)), furnished(p, g["b"], m2, (4, 7)))]],
          os.path.join(S, "cottage_inside_v1_extension.png"))
