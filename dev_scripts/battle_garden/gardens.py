"""The Battle Garden as a walk through gardens (docs/orchid/battle_garden_and_cassia.md, route A): mockups, nothing installed.

Four gardens to catch in, one after another through moon gates, then the pavilion where each battle is fought, and the
glasshouse where Linden waits. Every cell is a real metatile where one exists, read from the maps that already use it:
  General             grass, tall and long grass, flowers, sand paths, trees, jungle canopy (Holon's Mirage Forest), water
  Tosa Reserve shrines (Kantu Falls)   benches, stone lanterns, wooden footbridges, rocks in the water, the falls
  Moongrove Gym       willows standing in water, lily pads
New pieces (moon gate wall, lotus, orchid beds and arches, pavilion, glasshouse) are drawn below, each twice: V1 a first pass,
V2 with the perspective and shading pass (dev_scripts/tile_depth/depth.py). The maps use V2.

    .venv/bin/python -B dev_scripts/battle_garden/gardens.py      -> mockups/gardens_*.png
"""
import os
import sys
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
for d in ("rail_tileset", "tile_depth", "tosa_reserve_tileset"):
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts", d))
os.chdir(ROOT)
from tsio import Pair                      # noqa: E402
import depth                               # noqa: E402
import solid as SO                         # noqa: E402
import temples as T                        # noqa: E402
from props import Art                      # noqa: E402

OUT = os.path.join(HERE, "mockups")
GEN = Pair("primary/general", "secondary/tosa_reserve_shrines")
MOON = Pair("primary/general", "secondary/moongrove_gym")

# ------------------------------------------------------------------ colours, all from palettes already in the game
WHITE, NAVY = T.WHITE, T.NAVY
G1, G2, G3, G4, G5, G6 = T.G1, T.G2, T.G3, T.G4, T.G5, T.G6
PLASTER = [(255, 255, 255), (238, 238, 230), (222, 222, 213), (197, 197, 189), (164, 164, 164)]
TILE = [(172, 197, 230), (156, 164, 189), (131, 131, 139), (98, 98, 123), (65, 74, 106)]      # grey-blue roof tiles
GRASS = [(156, 222, 156), (115, 197, 164), (82, 172, 131), (57, 139, 98), (32, 98, 74)]
LEAF = [(189, 238, 106), (148, 213, 82), (98, 180, 65), (57, 139, 49), (32, 98, 41)]
PINK = [(255, 230, 238), (255, 197, 222), (238, 148, 189), (205, 98, 156), (148, 57, 115)]   # lotus
ORCHID = [(246, 222, 255), (222, 164, 238), (189, 115, 213), (148, 74, 172), (98, 41, 123)]  # Vanda Miss Joaquim
YELLOW = [(255, 246, 156), (246, 213, 82), (213, 164, 41)]
GLASS = [(222, 246, 246), (189, 230, 238), (156, 205, 222), (115, 172, 197), (82, 131, 164)]
FRAME = [(255, 255, 255), (222, 230, 238), (172, 189, 205), (115, 131, 156), (65, 74, 106)]
VOID = (24, 24, 32)                                                  # open doorways, as in the game's dark doors
FLOOR = [(164, 164, 164), (131, 131, 139), (98, 98, 123), (65, 74, 106), (41, 49, 90)]   # the gateway floor, near to far
STONE = [(222, 222, 213), (197, 197, 189), (164, 164, 164), (131, 131, 139), (98, 98, 123)]


def tile_img(pair, n):
    im = Image.new("RGB", (16, 16))
    pair.render_meta(im, n, 0, 0)
    return im


def art_img(a, scale=1):
    im = Image.new("RGBA", (a.w, a.h), (0, 0, 0, 0))
    px = im.load()
    for y in range(a.h):
        for x in range(a.w):
            if a.px[y][x] is not None:
                px[x, y] = a.px[y][x] + (255,)
    return im.resize((a.w * scale, a.h * scale), Image.NEAREST) if scale > 1 else im


# ------------------------------------------------------------------ existing pieces, by metatile id
SAND = dict(TL=0x118, T=0x119, TR=0x11A, L=0x120, M=0x121, R=0x122, BL=0x128, B=0x129, BR=0x12A)
PIECES = {
    "bench": (GEN, [[0x300, 0x301, 0x302], [0x308, 0x309, 0x30A]]),
    "bench2": (GEN, [[0x303, 0x304, 0x305], [0x30B, 0x30C, 0x30D]]),
    "bench_v": (GEN, [[0x306], [0x30E]]),
    "lantern": (GEN, [[0x206], [0x20E]]),
    "rocks": (GEN, [[0x150, 0x151], [0x158, 0x159]]),
    "willow": (MOON, [[0x20B, 0x20C, 0x20D], [0x211, 0x212, 0x213], [0x217, 0x218, 0x219]]),
    "roots": (MOON, [[0x223, 0x224], [0x226, 0x227]]),
    "pad": (MOON, [[0x228]]),
    "sign": (GEN, [[0x01B]]),
}


def bridge_h(n):
    return (GEN, [[0x318] + [0x319 if i % 2 == 0 else 0x321 for i in range(n - 2)] + [0x324]])


def bridge_v(n):
    return (GEN, [[0x325]] + [[0x32D]] * (n - 2) + [[0x335]])


class Garden:
    """a map in the making: ground from a text grid, then pieces and drawings over it. What is under each cell (base), which
    drawing covers each pixel (art) and which pixels are shadow (shade) are kept for install_gardens.py"""
    SPRITES = True                                       # the mockups show people; the installer turns them off
    GROUND = {".": 0x001, ",": 0x00D, ";": 0x015, "f": 0x004, "W": 0x001, "o": 0x00D}

    def __init__(self, name, rows, wall=4, sides=True, bottom=2):
        rows = list(rows)
        if sides:                                        # a wall cell down each side
            rows = ["|" + r + "|" for r in rows]
        last = rows[-1]
        rows = ["." * len(rows[0])] * wall + rows + ["".join(c if c == "s" else "|" if c == "|" else "." for c in last)] * bottom
        self.ox, self.bottom = (1 if sides else 0), bottom
        for r in rows:
            assert len(r) == len(rows[0]), (name, r)
        self.name, self.rows, self.wall = name, rows, wall
        self.w, self.h = len(self.rows[0]), len(self.rows)
        self.img = Image.new("RGBA", (self.w * 16, self.h * 16))
        self.base = [[None] * self.w for _ in range(self.h)]
        self.art, self.shade = {}, set()
        self.used = {"existing": set(), "new": set()}
        for y in range(self.h):
            for x in range(self.w):
                self.meta(x, y, self.ground(x, y))

    def at(self, x, y):
        return self.rows[y][x] if 0 <= x < self.w and 0 <= y < self.h else None

    def ground(self, x, y):
        c = self.at(x, y)
        if c == "s":
            n, s, w, e = (self.at(x, y - 1) == "s" or y == self.wall, self.at(x, y + 1) == "s" or y == self.h - 1,
                          self.at(x - 1, y) == "s", self.at(x + 1, y) == "s")                   # runs on through the gates
            k = ("T" if not n else "B" if not s else "") + ("L" if not w else "R" if not e else "")
            return SAND[k or "M"]
        if c in "wB":
            land = lambda i, j: self.at(x + i, y + j) not in ("w", "B", None)  # noqa: E731
            n, w, e = land(0, -1), land(-1, 0), land(1, 0)
            return 0x198 if n and w else 0x19A if n and e else 0x189 if n else 0x190 if w else 0x192 if e else 0x170
        if c == "c":
            return 0x07C
        if c == "T":                                     # jungle canopy: its own top and foot rows where it meets the ground
            if self.at(x, y + 1) not in ("T", None):
                return 0x016
            return 0x0C6
        if c in "YG":                                    # General's round trees, two by two, tops on odd rows (under the wall)
            return [[0x1D4, 0x1D5], [0x1DC, 0x1DD]][(y - self.wall) % 2][(x - self.ox) % 2] if c == "Y" else 0x001
        return self.GROUND.get(c, 0x001)

    def meta(self, x, y, n, pair=GEN):
        im = Image.new("RGB", (16, 16))
        pair.render_meta(im, n, 0, 0)
        self.img.paste(im, (x * 16, y * 16))
        self.base[y][x] = (pair, n)

    def put(self, name, x, y, piece=None):
        pair, grid = piece or PIECES[name]
        x += self.ox
        for j, row in enumerate(grid):
            for i, n in enumerate(row):
                if n is not None:
                    self.meta(x + i, y + j, n, pair)
        self.used["existing"].add(name)

    def draw(self, name, a, px, py, shade=(), absolute=False):
        """a new drawing (Art), pasted at pixel px, py (inside the side walls unless absolute), with its shadow as a darkening of
        what is under it"""
        if not absolute:
            px += self.ox * 16
        if shade:
            sh = Image.new("RGBA", self.img.size, (0, 0, 0, 0))
            p = sh.load()
            for x, y in shade:
                if 0 <= px + x < self.img.width and 0 <= py + y < self.img.height:
                    p[px + x, py + y] = (24, 32, 64, 70)
                    self.shade.add((px + x, py + y))
            self.img.alpha_composite(sh)
        self.img.alpha_composite(art_img(a), (px, py))
        for y in range(a.h):
            for x in range(a.w):
                if a.px[y][x] is not None and 0 <= px + x < self.img.width and 0 <= py + y < self.img.height:
                    self.art[(px + x, py + y)] = name
        self.used["new"].add(name)

    def sprite(self, path, x, y, frame=0):
        if not self.SPRITES:
            return
        im = Image.open(path).convert("RGBA")
        pal = Image.open(path)
        idx = pal.load()
        im = im.crop((frame * 16, 0, frame * 16 + 16, 32))
        p = im.load()
        for j in range(32):
            for i in range(16):
                if idx[frame * 16 + i, j] == 0:
                    p[i, j] = (0, 0, 0, 0)
        self.img.alpha_composite(im, ((x + self.ox) * 16, (y + self.wall) * 16 - 16))


# ================================================================== new pieces. v2 = the perspective and shading pass
def font_glyphs():
    g, cur = {}, None
    for line in open(os.path.join(ROOT, "dev_scripts", "gateways", "sign_font.txt")):
        line = line.rstrip("\n")
        if line.startswith("//") or not line:
            continue
        if line.startswith(":"):
            cur = line[1:]; g[cur] = []
        elif cur:
            g[cur].append(line)
    return g


GLYPHS = font_glyphs()


def plaque(a, cx, y, word, v2):
    """a name board in the invented script: gold letters on dark wood, rows 2 and 5 of each letter dropped to fit"""
    rows = [[r for k, r in enumerate(GLYPHS[ch]) if k not in (2, 5)] for ch in word]
    w = sum(len(r[0]) for r in rows) + len(rows) - 1 + 4
    x0 = cx - w // 2
    wood, rim, gold = (106, 90, 90), (65, 57, 49), (255, 197, 148)
    for j in range(9):
        for i in range(w):
            e = i in (0, w - 1) or j in (0, 8)
            a.put(x0 + i, y + j, rim if e else wood)
    if v2:
        for i in range(1, w - 1):
            a.put(x0 + i, y + 1, (164, 98, 90))                     # lit top inside the rim
        for j in range(9):
            a.put(x0 + w, y + j + 1, PLASTER[3])                    # its shadow on the wall
        for i in range(1, w + 1):
            a.put(x0 + i, y + 9, PLASTER[3])
    x = x0 + 2
    for r in rows:
        for j, line in enumerate(r):
            for i, ch in enumerate(line):
                if ch == "#":
                    a.put(x + i, y + 2 + j, gold)
        x += len(r[0]) + 1


def moon_wall(width, gates, v2=True, word="aeo"):
    """a whitewashed garden wall with a grey tiled coping, four cells high, and a round moon gate centred on each x in gates,
    wide enough to walk through (the ground cuts the circle). Through each gate, the next garden: its trees, lawn and path.
    v2: the coping's rolls and tile ends shaded, the eave's shadow on the plaster, the surround lit top-left, the gateway's
    floor (the wall's thickness, foreshortened) as paving, and the wall's shadow on the ground in front"""
    H = 64
    sand = tile_img(GEN, SAND["M"]).getpixel((8, 8)), tile_img(GEN, SAND["M"]).getpixel((3, 5))
    a = Art(width, H)
    for x in range(width):
        i = x % 4
        a.put(x, 0, TILE[1]), a.put(x, 1, TILE[0] if v2 else TILE[1])
        for y in range(2, 7):
            a.put(x, y, ((TILE[0], TILE[1], TILE[2], TILE[3])[i] if y > 2 else TILE[1]) if v2 else (TILE[1] if i else TILE[3]))
        a.put(x, 7, (TILE[1] if i in (1, 2) else TILE[3]) if v2 else TILE[3])
        for y in range(8, H - 4):
            a.put(x, y, (PLASTER[3] if y < 10 else PLASTER[2] if y < 11 else PLASTER[1] if y < H - 8 else PLASTER[2]) if v2 else PLASTER[1])
        for y in range(H - 4, H):
            c = STONE[1] if y == H - 4 else STONE[3] if y == H - 1 else STONE[2]
            if (x + (6 if y > H - 3 else 0)) % 12 == 0 and H - 4 < y < H - 1:
                c = STONE[3]
            a.put(x, y, c)
    shadow = {(x, y) for x in range(width) for y in (H, H + 1)} if v2 else set()
    R, cy = 21, 46
    for gx in gates:
        for y in range(cy - R - 3, H):
            for x in range(gx - R - 3, gx + R + 3):
                dx, dy = x + .5 - gx, y + .5 - cy
                d = (dx * dx + dy * dy) ** .5
                if d < R:                                            # the opening: dark, its floor lit where our light reaches in
                    up = H - 1 - y
                    c = VOID
                    if v2:
                        for k, q in enumerate(FLOOR):
                            if up < (k + 1) * 2:
                                c = q
                                break
                    elif up < 3:
                        c = STONE[3]
                    a.put(x, y, c)
                    shadow.discard((x, y))
                elif d < R + 3 and y < H - 4:                        # the surround, a ring of grey tile
                    c = (TILE[0] if d > R + 2 and (dx < 0 and dy < 0) else TILE[1] if dx + dy < 0 else TILE[3] if dx > 0 and dy > 0 else TILE[2]) if v2 else TILE[2]
                    a.put(x, y, c)
        for y in (H, H + 1):
            for x in range(gx - 12, gx + 12):
                shadow.discard((x, y))
        plaque(a, gx, 13, word, v2)
    return a, shadow


def lotus(kind, v2=True):
    """16 x 16, over water. kind: 'flower' (pad and an open lotus), 'bud' (two pads and a bud), 'leaf' (a leaf held up on its stalk)"""
    a = Art(16, 16)
    shade = set()

    def pad(cx, cy, w, h, notch=True):
        m = depth.oval(w, h)
        for x, y in m:
            X, Y = cx - w // 2 + x, cy - h // 2 + y
            if notch and x >= w // 2 and abs(y - h // 2) <= x - w // 2 - 1 and y <= h // 2:
                continue
            if v2:
                edge = (x + 1, y) not in m or (x, y + 1) not in m
                lit = (x - 1, y) not in m or (x, y - 1) not in m
                c = LEAF[3] if edge else LEAF[1] if lit else LEAF[2]
                if not edge and (x + y) % 4 == 0 and abs(y - h // 2) < 2:
                    c = LEAF[1]                                      # veins
            else:
                c = LEAF[2] if (x + 1, y) in m and (x, y + 1) in m else LEAF[3]
            a.put(X, Y, c)
            if v2:
                shade.add((X + 1, Y + 1))

    def bloom(cx, by, big=True):
        rows = (["..p.p..", ".pPpPp.", "pPPyPPp", ".pqqqp.", "..qqq.."] if big else ["..p..", ".pPp.", ".pqp.", "..q.."])
        key = dict(p=PINK[2] if v2 else PINK[1], P=PINK[0] if v2 else PINK[1], q=PINK[3] if v2 else PINK[2], y=YELLOW[1])
        w = len(rows[0])
        for j, r in enumerate(rows):
            for i, ch in enumerate(r):
                if ch != ".":
                    c = key[ch]
                    if not v2 and (i == 0 or i == w - 1 or j == len(rows) - 1):
                        c = PINK[3]
                    a.put(cx - w // 2 + i, by - len(rows) + 1 + j, c)
    if kind == "flower":
        pad(8, 10, 13, 7)
        bloom(8, 9)
    elif kind == "bud":
        pad(5, 11, 8, 5)
        pad(11, 6, 8, 5, notch=False)
        for y in range(7, 11):
            a.put(10, y, LEAF[3])
        bloom(10, 7, big=False)
    else:
        for y in range(8, 14):                                       # stalk
            a.put(8, y, LEAF[3] if v2 else LEAF[3])
        m = depth.oval(13, 7)
        for x, y in m:
            X, Y = 2 + x, 2 + y
            rim = (x + 1, y) not in m or (x - 1, y) not in m or (x, y + 1) not in m or (x, y - 1) not in m
            if v2:
                cup = ((x - 6) ** 2 / 20 + (y - 3) ** 2 / 4) < 1     # the cup, darker inside
                c = LEAF[0] if rim and y < 3 else LEAF[3] if rim else LEAF[3] if cup and x > 6 else LEAF[2] if cup else LEAF[1]
            else:
                c = LEAF[3] if rim else LEAF[2]
            a.put(X, Y, c)
        if v2:
            for x in range(4, 14):
                shade.add((x + 1, 14))
                shade.add((x, 15))
    return a, shade


def orchid_tuft(seed, v2=True):
    """a clump of orchids on the lawn, 16 x 16 (not grass you catch in): strap leaves at the foot, two arching sprays of Vanda
    flowers, violet petals round a darker lip. v2: lit petals on the left, the leaves in three greens, a shadow on the grass"""
    import random
    r = random.Random(seed)
    a = Art(16, 16)
    shade = set()
    for i, (x, h) in enumerate(((4, 4), (6, 5), (8, 6), (10, 5), (12, 4))):  # strap leaves
        for k in range(h):
            a.put(x + (k // 3) * (1 if x > 8 else -1 if x < 8 else 0), 15 - k, (LEAF[1] if k > h - 3 else LEAF[2]) if v2 else LEAF[2])
        if v2:
            shade.add((x + 1, 15))
    FL = [".PP.", "PPpP", "Pqqp", ".pp."]
    for k, (sx, top) in enumerate(((5, 2 + r.randint(0, 2)), (11, 1 + r.randint(0, 2)))):
        for y in range(top + 3, 12):
            a.put(sx, y, LEAF[3])
        for n, fy in enumerate((top, top + 4)):
            fx = sx - 2 + (n if k else -n)
            for j, row in enumerate(FL):
                for i, ch in enumerate(row):
                    if ch == ".":
                        continue
                    c = {"P": ORCHID[1], "p": ORCHID[2], "q": ORCHID[4]}[ch]
                    if not v2:
                        c = ORCHID[1] if ch != "q" else ORCHID[3]
                    elif ch == "P" and (i == 0 or j == 0):
                        c = ORCHID[0]
                    a.put(fx + i, fy + j, c)
            if v2:
                shade.add((fx + 4, fy + 2)), shade.add((fx + 3, fy + 4))
    return a, shade


def orchid_arch(v2=True):
    """a white iron arch over a two-wide path, hung with orchids: 48 x 48, walked under. v2 shows the tunnel's depth: the back
    arch, the slats between, and the posts' shadows"""
    a = Art(48, 52)
    shadow = set()

    def arc(dy, cols, thick=3):
        for x in range(4, 44):
            X = (x + .5 - 24) / 19.5
            top = 6 + dy + int(round(14 * (X * X) ** 1.2))
            for k in range(thick):
                c = cols[min(k, len(cols) - 1)]
                a.put(x, top + k, c)
        for px in (4, 41):                                          # posts
            for y in range(6 + dy + 14, 48 + dy):
                for i in range(3):
                    a.put(px + i, y, cols[i] if v2 else cols[0])
    if v2:
        arc(-8, [FRAME[2], FRAME[3], FRAME[4]])                      # the back arch, farther away
        for x in range(6, 42, 4):                                    # slats over the top, seen from above
            X = (x + .5 - 24) / 19.5
            t0 = 6 + int(round(14 * (X * X) ** 1.2))
            for y in range(t0 - 7, t0):
                a.put(x, y, FRAME[2])
        arc(0, [FRAME[0], FRAME[1], FRAME[3]])
        for px in (4, 41):
            for y in range(48, 51):
                for i in range(3, 6):
                    shadow.add((px + i, y))
    else:
        arc(0, [FRAME[1], FRAME[1], FRAME[3]])
    import random
    r = random.Random(7)
    for x in range(5, 43, 3):                                        # orchids hanging from the arch
        X = (x + .5 - 24) / 19.5
        t0 = 6 + int(round(14 * (X * X) ** 1.2))
        n = r.randint(2, 4)
        for j in range(n):
            y = t0 + 2 + j * 3
            a.put(x, y, LEAF[3])
            for i, (dx, dy, c) in enumerate(((0, 1, ORCHID[1]), (-1, 2, ORCHID[0] if v2 else ORCHID[1]), (1, 2, ORCHID[2] if v2 else ORCHID[1]),
                                             (0, 2, ORCHID[4]), (0, 3, ORCHID[3] if v2 else ORCHID[1]))):
                a.put(x + dx, y + dy, c)
        if v2:
            for k in range(-1, 2):
                a.put(x + k, t0 - 2, LEAF[2] if k else LEAF[1])      # leaves along the top
                a.put(x + k, t0 - 1, LEAF[3])
    return a, shadow


def pavilion(v2=True):
    """an open eight-pillared ting on a stone plinth: red columns, a green glazed hipped roof, a ridge with swept ends.
    Built from the shrines' own solids (tosa_reserve_tileset/solid.py). v1 is the same plan with flat colours"""
    c = dict(T.C["forest"])
    c["col"] = ((222, 106, 98), (205, 65, 82), (106, 90, 90))
    c["stone"] = [(222, 222, 213), (197, 197, 189), (164, 164, 164), (131, 131, 139), (98, 98, 123), (65, 74, 106)]
    c["base"] = ((57, 139, 49), (24, 98, 74), (32, 57, 41))         # green glaze between the rolls, not red
    a = Art(80, 80)
    st = depth.Stage(a, 79)
    SO.plinth(st, c, W=34, back=-38, h=5, cut=6, cx=40, step=8)
    for x in (12, 64):
        SO.column(st, c, x, -30, 5, 30)
    for x in (12, 64):
        SO.column(st, c, x, -6, 5, 30)
    SO.hip(st, c, 40, -18, 37, 18, 10, 30, 13, 5)
    SO.ridge(st, c, 40, -18, 9, 42, 5, 3, 4)
    SO.outline(a, c, 40)
    if not v2:                                                      # first pass: one colour per part, no shading
        flat = {}
        for ramp in (c["roll"], c["cap"], c["col"], c["stone"], c["base"]):
            for q in ramp:
                flat[q] = ramp[1] if len(ramp) > 1 else ramp[0]
        for y in range(a.h):
            for x in range(a.w):
                if a.px[y][x] in flat:
                    a.px[y][x] = flat[a.px[y][x]]
    return a


def glass_wall(width, v2=True):
    """the glasshouse's back wall seen from inside: white frames every 16 px, tall panes, the roof's ribs springing at the top, a
    stone planter wall at the foot. v2: reflections, the palms outside as shadows, the frames lit on their left"""
    a = Art(width, 48)
    for x in range(width):
        for y in range(48):
            if y < 6:                                                # the vault's ribs, curving away overhead
                c = FRAME[1] if (x % 16 in (0, 1) or y in (0, 5)) else GLASS[1]
            elif y >= 41:
                c = STONE[1] if y == 41 else STONE[3] if y == 47 else STONE[2]
            elif x % 16 in (0, 1) or y in (6, 23):
                c = (FRAME[0] if x % 16 == 0 or y == 6 else FRAME[2]) if v2 else FRAME[1]
            else:
                c = GLASS[2] if v2 else GLASS[1]
                if v2:
                    if (x + y) % 16 < 2 and y < 36:
                        c = GLASS[0]                                 # reflections, repeating every pane so the tiles do too
                    elif 12 < y < 40 and x % 16 >= 9 and y > 26 + (x % 16 - 9):
                        c = GLASS[3]                                 # palms outside
                    elif y > 37:
                        c = GLASS[3]
            a.put(x, y, c)
    return a


# ================================================================== sheets
def on(ground, a, shade=(), dark=70):
    """a drawing over a ground image (RGB), with its shadow as a darkening"""
    im = ground.convert("RGBA").copy()
    if shade:
        sh = Image.new("RGBA", im.size, (0, 0, 0, 0))
        p = sh.load()
        for x, y in shade:
            if 0 <= x < im.width and 0 <= y < im.height:
                p[x, y] = (24, 32, 64, dark)
        im.alpha_composite(sh)
    im.alpha_composite(art_img(a))
    return im


def ground_img(w, h, n, pair=GEN):
    im = Image.new("RGB", (w, h))
    for y in range(0, h, 16):
        for x in range(0, w, 16):
            pair.render_meta(im, n, x, y)
    return im


def font(n):
    return ImageFont.load_default(size=n)


def report(im):
    """unique 8 x 8 tiles (flips merged), colours, and the most colours in one tile (15 at most, with 0 transparent)"""
    im = im.convert("RGBA")
    seen, most, cols = set(), 0, set()
    for ty in range(0, im.height - im.height % 8, 8):
        for tx in range(0, im.width - im.width % 8, 8):
            t = tuple(tuple(im.getpixel((tx + i, ty + j)) for i in range(8)) for j in range(8))
            c = {p for r in t for p in r}
            cols |= c
            most = max(most, len(c))
            forms = (t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1]))
            if not any(x in seen for x in forms):
                seen.add(t)
    return len(seen), len(cols), most


def pieces_sheet():
    rows = []
    for v in (False, True):
        w, sh = moon_wall(96, [48], v)
        cells = [("Moon gate wall", on(ground_img(96, 80, 0x001), w, sh)),
                 ("Lotus", on(ground_img(16, 16, 0x170), *lotus("flower", v))),
                 ("Bud", on(ground_img(16, 16, 0x170), *lotus("bud", v))),
                 ("Leaf", on(ground_img(16, 16, 0x170), *lotus("leaf", v))),
                 ("Orchids", on(ground_img(32, 16, 0x001), *orchid_pair(v))),
                 ("Orchid arch", on(path_img(48, 64), *orchid_arch(v))),
                 ("Pavilion", on(ground_img(80, 80, 0x001), pavilion(v))),
                 ("Glasshouse wall", on(ground_img(64, 48, 0x001), glass_wall(64, v))),
                 ("Glass side", on(ground_img(32, 64, 0x001), glass_side(64, False, v))),
                 ("Side wall", on(ground_img(32, 64, 0x001), side_wall(64, v), {(16 + i, y) for i in range(3) for y in range(64)} if v else ())),
                 ("Near wall, gateway", on(path_img(80, 48), *bottom_wall(80, 16, 48, v)))]
        rows.append(cells)
    S = 3
    colw = [max(130, max(r[i][1].width for r in rows) * S + 24) for i in range(len(rows[0]))]
    H = sum(max(c[1].height for c in r) * S + 60 for r in rows) + 90
    sheet = Image.new("RGB", (sum(colw) + 120, H), (34, 49, 42))
    d = ImageDraw.Draw(sheet)
    d.text((16, 12), "The Battle Garden: new pieces", fill=(238, 244, 232), font=font(24))
    d.text((16, 44), "Everything else in the gardens is existing tiles. V1 is the first pass, V2 the perspective and shading pass the maps use. "
                     "Counts are for V2 on the ground shown, 8 x 8 tiles with flips merged.",
           fill=(180, 198, 186), font=font(14))
    y = 80
    for name, r in zip(("V1", "V2"), rows):
        d.text((16, y + 20), name, fill=(248, 216, 120), font=font(18))
        x = 120
        for i, (cap, im) in enumerate(r):
            d.text((x, y), cap, fill=(238, 244, 232), font=font(13))
            if name == "V2":
                n, c, m = report(im)
                d.text((x, y + 22 + im.height * S), "%d tiles, %d colours\nmost in one tile: %d" % (n, c, m), fill=(180, 198, 186), font=font(12))
            sheet.paste(im.resize((im.width * S, im.height * S), Image.NEAREST), (x, y + 18), im.resize((im.width * S, im.height * S), Image.NEAREST))
            x += colw[i]
        y += max(c[1].height for c in r) * S + 60
    sheet.save(os.path.join(OUT, "gardens_pieces.png"))
    return sheet


def orchid_pair(v2):
    a, sh = Art(32, 16), set()
    for k in (0, 1):
        t, s = orchid_tuft(k + 1, v2)
        a.blit(t, k * 16, 0)
        sh |= {(x + k * 16, y) for x, y in s}
    return a, sh


def path_img(w, h):
    rows = ["." + "s" * 2 + "."] * (h // 16)
    im = Image.new("RGB", (w, h))
    for y in range(h // 16):
        for x in range(w // 16):
            k = ("T" if y == 0 else "B" if y == h // 16 - 1 else "") + ("L" if x == 1 else "R" if x == 2 else "")
            n = SAND.get(k or "M") if x in (1, 2) else 0x001
            if x in (1, 2) and k in ("T", "B"):
                n = SAND["M"]
            GEN.render_meta(im, n if x in (1, 2) else 0x001, x * 16, y * 16)
    return im


def glass_side(h, right=False, v2=True):
    """the glasshouse's side wall, 32 px wide, running from the back wall to the front: panes seen at a slant, a planter at the foot"""
    a = Art(32, h)
    for y in range(h):
        for x in range(32):
            X = 31 - x if right else x
            if X > 25:
                c = STONE[1] if X == 26 else STONE[2]               # the planter's kerb along the inside
            elif y % 32 in (0, 1) or X in (0, 24, 25):
                c = (FRAME[0] if (y % 32 == 0 or X == 24) else FRAME[2]) if v2 else FRAME[1]
            else:
                c = GLASS[2] if v2 else GLASS[1]
                if v2 and (X + y) % 16 < 2:
                    c = GLASS[0]
                elif v2 and X < 10:
                    c = GLASS[3]                                     # the far edge, darker
            a.put(x, y, c)
    return a


def side_wall(h, v2=True):
    """a side wall seen from above: it runs away from us edge-on, so only its tiled top shows, 16 px across. v2: the ridge, rolls
    running across each slope, the west slope lit and the east one in shade, round tile ends along both eaves"""
    a = Art(16, h)
    for y in range(h):
        i = y % 4
        for x in range(16):
            if not v2:
                c = TILE[3] if x in (0, 15) else TILE[0] if x in (7, 8) else TILE[1] if i else TILE[2]
            elif x == 0 or x == 15:
                c = TILE[1] if i in (1, 2) else TILE[3]                 # tile ends
            elif x in (7, 8):
                c = TILE[0] if x == 7 else TILE[1]                       # ridge
            elif x < 7:
                c = (TILE[0], TILE[1], TILE[1], TILE[2])[i]              # lit slope
            else:
                c = (TILE[1], TILE[2], TILE[3], TILE[3])[i]              # shaded slope
            a.put(x, y, c)
    return a


def bottom_wall(width, g0, g1, v2=True):
    """the near wall and its gateway, as solids (depth.Stage): a wall 6 px thick and 16 high under a ridged tile coping, and two
    square piers either side of the way out, standing 3 px proud of the wall's face on both sides and 10 px above it, each with a
    hipped tile cap. The wall's coping runs into the piers' sides, the piers shade the wall and the ground to their right.
    v1: the same solids, one colour to a face. Returns the drawing and its ground shadow"""
    A = 48
    a = Art(width, A)
    g = A - 3
    st = depth.Stage(a, g)
    Hw, Hp = 16, 26
    piers = [(g0 - 16, g0 - 1), (g1, g1 + 15)]
    inside = lambda x: any(p0 - 1 <= x <= p1 + 1 for p0, p1 in piers) or g0 <= x < g1  # noqa: E731

    def face(x, z, _):
        if z < 3:
            return STONE[3] if z == 0 or (v2 and x % 12 == 0) else STONE[2]
        if not v2:
            return PLASTER[1]
        return PLASTER[3] if z >= Hw - 2 else PLASTER[2] if z == Hw - 3 else PLASTER[1]
    wall = {(x, y) for x in range(width) for y in range(-7, -1) if not inside(x)}
    st.block(wall, 0, Hw, PLASTER[2], face)

    def cop_h(x, y):
        return Hw + 4 - abs(y + 4.5) * .75

    def cop_c(x, y, z):
        if not v2:
            return TILE[1] if y >= -5 else TILE[2]
        if abs(y + 4.5) < 1:
            return TILE[0]
        if y < -4.5:
            return TILE[2]
        return (TILE[0], TILE[1], TILE[2], TILE[3])[x % 4]
    cop = {(x, y) for x in range(width) for y in range(-9, 0) if not inside(x)}
    st.surface(cop, cop_h, cop_c, lambda x, n: ((TILE[1] if x % 4 in (1, 2) else TILE[3]) if v2 else TILE[3]) if n == 1 else None)

    for p0, p1 in piers:
        def pface(x, z, _, p0=p0, p1=p1):
            if z < 4:
                return STONE[3] if z == 0 else STONE[1] if z == 3 else STONE[2]
            if not v2:
                return PLASTER[1]
            if z >= Hp - 2:
                return PLASTER[3]                                  # under the cap
            return PLASTER[0] if x < p0 + 4 else PLASTER[2] if x > p1 - 3 else PLASTER[1]
        st.block({(x, y) for x in range(p0, p1 + 1) for y in range(-10, 1)}, 0, Hp, PLASTER[2], pface)
        W, D, cx, cy = (p1 - p0 + 3) / 2, 7.5, (p0 + p1 + 1) / 2, -4.5

        def cap_h(x, y, cx=cx):
            X, Y = abs(x + .5 - cx) / W, abs(y + .5 - cy) / D
            return Hp + 1 + 4 * (1 - max(X, Y))

        def cap_c(x, y, z, cx=cx):
            X, Y = (x + .5 - cx) / W, (y + .5 - cy) / D
            if not v2:
                return TILE[1]
            if abs(abs(X) - abs(Y)) < .09:
                return TILE[0] if X < 0 else TILE[2]                # the hip ridges
            if abs(X) > abs(Y):
                return TILE[0] if X < 0 else TILE[3]
            if Y < 0:
                return TILE[2]
            return (TILE[0], TILE[1], TILE[1], TILE[2])[x % 4]
        st.surface(depth.chamfer(p0 - 1, p1 + 1, -12, 3, 1), cap_h, cap_c, lambda x, n: TILE[3] if n == 1 else None)
        if v2:                                                      # a small ball on top
            for x, z, c in ((-1, 0, TILE[0]), (0, 0, TILE[1]), (-1, 1, TILE[0]), (0, 1, TILE[2])):
                st.dot(int(cx) + x, int(cy), Hp + 6 + z, c)
    sh = set()
    if v2:
        for p0, p1 in piers:                                       # shade to the right of each pier: on the wall, or the ground
            for x in range(p1 + 1, p1 + 4):
                for y in range(A):
                    c = a.get(x, y)
                    if c in (PLASTER[1], PLASTER[2]):
                        a.put(x, y, PLASTER[3])
                    elif c is None and y > g - 12:
                        sh.add((x, y))
    return a, sh


def glass_front(width, g0, g1, v2=True):
    """the glasshouse's near side, from inside: the rail along its top, panes, the kerb, and a doorway with a white frame"""
    a = Art(width, 32)
    for x in range(width):
        door = g0 <= x < g1
        for y in range(32):
            if door:
                if x in (g0, g0 + 1, g1 - 2, g1 - 1) or y < 3:
                    a.put(x, y, FRAME[0] if (x in (g0, g1 - 2) or y == 0) else FRAME[2])
                continue
            if y < 3:
                c = FRAME[0] if y == 0 else FRAME[1] if v2 else FRAME[1]
            elif y >= 26:
                c = STONE[1] if y == 26 else STONE[3] if y == 31 else STONE[2]
            elif x % 16 in (0, 1):
                c = (FRAME[0] if x % 16 == 0 else FRAME[2]) if v2 else FRAME[1]
            else:
                c = GLASS[2] if v2 else GLASS[1]
                if v2 and (x + y) % 16 < 2:
                    c = GLASS[0]
            a.put(x, y, c)
    return a


# ------------------------------------------------------------------ the six maps, 24 x 19 (three rows of wall at the top)
MEADOW = [
    "YY,,,,,,...ss...,,,,,,YY",
    "YY,,,,,,,..ss..,,,,,,,YY",
    "YYf,,,,,,..ss..,,,,,,fYY",
    "YYff,,,,...ss...,,,,ffYY",
    "YY.........ss.........YY",
    "YY.........ss.........YY",
    "YY..YY.....ss.....YY..YY",
    "YY..YY.ssssssssss.YY..YY",
    "YY,,,,.ssssssssss.,,,,YY",
    "YY,,,,,....ss....,,,,,YY",
    "YY,,,,,,...ss...,,,,,,YY",
    "YYf,,,,,...ss...,,,,,fYY",
    "YYff,,,....ss....,,,ffYY",
    "YY.ff......ss......ff.YY",
    "YYYYYYYYYY.ss.YYYYYYYYYY",
    "YYYYYYYYYY.ss.YYYYYYYYYY"]
LOTUS = [
    "YY,,,,,,...ss...,,,,,,YY",
    "YY,,,,,....ss....,,,,,YY",
    "YY;;.wwwwwwBwwwwwww.;;YY",
    "YY;wwwwwwwwBwwwwwwwww;YY",
    "YY.wwwwwwwwBwwwwwwwww.YY",
    "YY.wwwwwwwwBwwwwwwwww.YY",
    "YY.wwwwwwwwBwwwwwwwww.YY",
    "YY;wwwwwwwwBwwwwwwwww;YY",
    "YY;;wwwwwwwBwwwwwwww;;YY",
    "YY,,,.wwwwwBwwwwww.,,,YY",
    "YY,,,,,....ss....,,,,,YY",
    "YY,,,,,,...ss...,,,,,,YY",
    "YYf,,,,....ss....,,,,fYY",
    "YYff.......ss.......ffYY",
    "YYYYYYYYYY.ss.YYYYYYYYYY",
    "YYYYYYYYYY.ss.YYYYYYYYYY"]
RAIN = [
    "TTTTTTT;;;.ss.;;;;;TTTTT",
    "TTTTTT;;;;.ss.;;;;;;TTTT",
    "TTcccccc;;;ss;;;;;;;;TTT",
    "TTcccccc;;;ss;;;ff;;;;TT",
    "TTcccccc;;.ss.;;;;;;;;TT",
    "TTwwwwwwww.ss.;;;;;;;;TT",
    "TTwwwwwwwwwBwwwwwwwwwwTT",
    "TTwwwwwwwwwBwwwwwwwwwwTT",
    "TT;;;;;ff..ss...;;;;;;TT",
    "TT;;TTT;;..ss..;;TTT;;TT",
    "TT;;TTT;;..ss..;;TTT;;TT",
    "TTT;;;;;;..ss..;;;;;;TTT",
    "TTTT;;ff...ss...ff;;TTTT",
    "TTTTT;;;;..ss..;;;;TTTTT",
    "TTTTTTTTTT.ss.TTTTTTTTTT",
    "TTTTTTTTTT.ss.TTTTTTTTTT"]
ORCHIDS = [
    "YY.........ss.........YY",
    "YY.ooooooo.ss.ooooooo.YY",
    "YY.o,,,,,o.ss.o,,,,,o.YY",
    "YY.o,,,,,,.ss.,,,,,,o.YY",
    "YY.o,,,,,o.ss.o,,,,,o.YY",
    "YY.ooooooo.ss.ooooooo.YY",
    "YY.........ss.........YY",
    "YY.ssssssssssssssssss.YY",
    "YY.........ss.........YY",
    "YY.ooooooo.ss.ooooooo.YY",
    "YY.o,,,,,,.ss.,,,,,,o.YY",
    "YY.o,,,,,o.ss.o,,,,,o.YY",
    "YY.ooooooo.ss.ooooooo.YY",
    "YY.........ss.........YY",
    "YYYYYYYYYY.ss.YYYYYYYYYY",
    "YYYYYYYYYY.ss.YYYYYYYYYY"]
PAVILION = [
    "YYwwwww............ss.YY",
    "YYwwwww............ss.YY",
    "YYwwwww............ss.YY",
    "YYwwwww............ss.YY",
    "YYwwww.............ss.YY",
    "YY;;...ssssssssssssss.YY",
    "YY;;...ssssssssssssss.YY",
    "YY;;...ssssssssss.....YY",
    "YY,,...ssssssssss..,,,YY",
    "YY,,,..ssssssssss..,,,YY",
    "YYf,,..ssssssssss..,,fYY",
    "YYff.......ss.......ffYY",
    "YY.........ss.........YY",
    "YY.ff......ss......ff.YY",
    "YYYYYYYYYY.ss.YYYYYYYYYY",
    "YYYYYYYYYY.ss.YYYYYYYYYY"]
GLASS_H = [
    "GG;;;;cccccccccccc;;;;GG",
    "GG;;;;cccccccccccc;;;;GG",
    "GG;;;;cccccccccccc;;;;GG",
    "GG;;;wwwwwwwwwwwwww;;;GG",
    "GG;;;;wwwwwwwwwwww;;;;GG",
    "GG;;;;;;..ssss..;;;;;;GG",
    "GG;;;;;.ssssssss.;;;;;GG",
    "GG;;;;;.ssssssss.;;;;;GG",
    "GGff;;;..ssssss..;;;ffGG",
    "GG;;;;;;...ss...;;;;;;GG",
    "GG;;;;;;...ss...;;;;;;GG",
    "GG;;;;;....ss....;;;;;GG",
    "GGff;;.....ss.....;;ffGG",
    "GG.........ss.........GG",
    "GG;;;;;;;;.ss.;;;;;;;;GG",
    "GG;;;;;;;;.ss.;;;;;;;;GG"]

PEOPLE = os.path.join(ROOT, "graphics", "object_events", "pics", "people")
PLAYER = os.path.join(PEOPLE, "brendan", "walking.png")


def falls(g, x0, w, top, rows):
    """General's waterfall down a cliff: lip, fall, foot in the water below"""
    g.put("falls", x0, top + g.wall, (GEN, [[0x0BB] + [0x0B3] * (w - 2) + [0x0BC]] + [[0x0B9] * w] * (rows - 1) + [[0x0C1] * w]))


def lotus_at(g, cells):
    for k, (x, y) in enumerate(cells):
        a, sh = lotus(("flower", "bud", "leaf", "flower")[k % 4])
        g.draw("lotus", a, x * 16, (y + 4) * 16, sh)


def orchids(g):
    for y, r in enumerate(g.rows):
        for x, ch in enumerate(r):
            if ch == "o":
                a, sh = orchid_tuft(x * 31 + y * 7)
                g.draw("orchids", a, x * 16, y * 16, sh, absolute=True)


def gate(g, gx=None, word="aeo"):
    w, sh = moon_wall(g.w * 16, [g.w * 8 if gx is None else gx + g.ox * 16], word=word)
    g.draw("moon gate wall", w, 0, 0, sh, absolute=True)
    enclose(g)


def gap_of(g):
    """the pixel columns of the way out at the foot of the map (the path's cells in the last row)"""
    xs = [x for x, c in enumerate(g.rows[-1]) if c == "s"]
    return xs[0] * 16, (xs[-1] + 1) * 16


def enclose(g, v2=True):
    """the side walls' copings from the top wall to the bottom, then the bottom wall with its gateway"""
    H = g.h * 16
    side = side_wall(H, v2)
    for x in (0, g.w * 16 - 16):
        sh = {(16 + i, y) for i in range(3) for y in range(64, H - 32)} if x == 0 and v2 else set()
        g.draw("side and bottom walls", side, x, 0, sh, absolute=True)
    a, sh = bottom_wall(g.w * 16, *gap_of(g), v2=v2)
    g.draw("side and bottom walls", a, 0, H - a.h, sh, absolute=True)


def build():
    out = []
    g = Garden("1  Meadow", MEADOW)
    gate(g)
    g.put("bench", 6, 8), g.put("bench2", 15, 8)
    g.put("lantern", 10, 16), g.put("lantern", 13, 16)
    g.put("sign", 13, 17)
    g.sprite(PLAYER, 11, 14, 1)
    out.append((g, "Tall grass in drifts either side of a sand path, flowers along the edges, benches by a little square."))

    g = Garden("2  Lotus pond", LOTUS)
    gate(g)
    g.put("bridge", 11, 5, bridge_v(10))
    g.put("willow", 3, 7), g.put("willow", 17, 7)
    g.put("roots", 7, 10), g.put("rocks", 15, 11)
    for x, y in ((6, 3), (9, 2), (14, 3), (20, 6), (9, 8), (18, 8), (9, 5), (4, 6)):
        g.put("pad", x, y + 4)
    lotus_at(g, [(7, 3), (15, 3), (5, 7), (14, 7), (6, 8), (17, 9), (10, 5), (13, 4)])
    g.sprite(PLAYER, 11, 12, 1)
    out.append((g, "A pond filling the garden, crossed by the Kantu Falls footbridge. Willows and lily pads from Moongrove; "
                   "new lotus. Long grass on the banks; you can fish or Surf here too."))

    g = Garden("3  Rainforest", RAIN)
    gate(g)
    falls(g, 3, 4, 2, 3)
    g.put("bridge", 11, 9, bridge_v(4))
    g.put("rocks", 17, 10)
    g.sprite(PLAYER, 11, 12, 1)
    out.append((g, "Jungle canopy all round, long grass, a waterfall into a pool and a stream crossed on a boardwalk."))

    g = Garden("4  Orchid garden", ORCHIDS)
    gate(g)
    orchids(g)
    g.put("lantern", 10, 8), g.put("lantern", 13, 8)
    a, sh = orchid_arch()
    g.draw("orchid arch", a, 168, (9 + 4) * 16 - 4, sh)
    g.sprite(PLAYER, 11, 14, 1)
    out.append((g, "The rarest last: four beds of tall grass ringed by Vanda orchids, an orchid arch over the path."))

    g = Garden("5  Pavilion (battles)", PAVILION)
    gate(g, 320, "ie")
    g.put("willow", 3, 5)
    g.put("lantern", 8, 7), g.put("lantern", 15, 7)
    g.put("bench", 17, 15)
    g.draw("pavilion", pavilion(), 152, 64)
    g.sprite(os.path.join(PEOPLE, "picnicker.png"), 11, 6, 0)
    g.sprite(PLAYER, 12, 9, 1)
    out.append((g, "You pick your team here, then battle on the terrace in front of the pavilion. The far gate opens to the "
                   "glasshouse after the sixth win."))

    g = Garden("6  Glasshouse (Linden)", GLASS_H, wall=3, sides=False)
    g.draw("glasshouse wall", glass_wall(g.w * 16), 0, 0)
    g.draw("glasshouse wall", glass_side(g.h * 16 - 48 - 32), 0, 48)
    g.draw("glasshouse wall", glass_side(g.h * 16 - 48 - 32, True), g.w * 16 - 32, 48)
    g.draw("glasshouse front", glass_front(g.w * 16, *gap_of(g)), 0, g.h * 16 - 32, absolute=True)
    mist(g)
    falls(g, 10, 4, 0, 3)
    g.sprite(os.path.join(PEOPLE, "linden.png"), 11, 6, 0)
    g.sprite(PLAYER, 11, 12, 1)
    out.append((g, "Indoors and misty, like the Cloud Forest: a rock wall with a fall, ferns, and Linden waiting on the paving."))
    return out


def mist(g):
    """the glasshouse's mist: soft white bands drifting across, thickest by the fall. Mockups only: the game leaves it out, as both of its fogs wash the glasshouse out"""
    if not g.SPRITES:
        return
    import math
    m = Image.new("RGBA", g.img.size, (0, 0, 0, 0))
    p = m.load()
    for y in range(48, g.img.height):
        for x in range(32, g.img.width - 32):
            v = math.sin(x / 23 + y / 41) + math.sin(x / 11 - y / 17) * .5 + (1.2 if 40 < y < 120 and 120 < x < 264 else 0)
            if v > 1.1:
                p[x, y] = (255, 255, 255, 60 if v > 1.6 else 32)
    g.img.alpha_composite(m)


def overview(maps, S=2):
    W, H = maps[0][0].img.size
    cols = 3
    sheet = Image.new("RGB", (cols * (W * S + 30) + 30, 110 + 2 * (H * S + 120)), (34, 49, 42))
    d = ImageDraw.Draw(sheet)
    d.text((30, 18), "The Battle Garden: route A, catch first then battle", fill=(238, 244, 232), font=font(28))
    d.text((30, 58), "Each garden is its own map, walled all round and joined by moon gates. Existing tiles throughout; new pieces (on the pieces "
                     "sheet) are the moon gate, lotus, orchids, orchid arch, pavilion, glass and the walls.", fill=(180, 198, 186), font=font(16))
    for k, (g, note) in enumerate(maps):
        x = 30 + (k % cols) * (W * S + 30)
        y = 110 + (k // cols) * (H * S + 120)
        d.text((x, y), g.name, fill=(248, 216, 120), font=font(22))
        im = g.img.resize((W * S, H * S), Image.NEAREST)
        sheet.paste(im, (x, y + 32), im)
        words, line, ly = note.split(), "", y + 40 + H * S
        for wd in words:
            if d.textlength(line + " " + wd, font=font(15)) > W * S:
                d.text((x, ly), line, fill=(200, 214, 204), font=font(15)); line, ly = wd, ly + 20
            else:
                line = (line + " " + wd).strip()
        d.text((x, ly), line, fill=(200, 214, 204), font=font(15))
    sheet.save(os.path.join(OUT, "gardens_route_a.png"))
    for g, _ in maps:
        name = g.name.split()[1].lower()
        g.img.resize((W * 3, H * 3), Image.NEAREST).save(os.path.join(OUT, f"garden_{name}.png"))
    return sheet


if __name__ == "__main__":
    pieces_sheet()
    overview(build())
