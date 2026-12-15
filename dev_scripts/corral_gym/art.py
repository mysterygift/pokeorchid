"""Corral City Gym art: the pool hall from the old Sootopolis Gym's tiles, the sea floor from gTileset_Underwater, the wreck from
the Abandoned Ship's, the water from gTileset_General. New drawing is only what those lack: the pool's edge, glass panes, the
wreck's hull. House depth pass: dev_scripts/tile_depth/depth.py."""
import os
import re
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "tile_depth"))
import depth  # noqa: E402
import tsio  # noqa: E402

HALL = tsio.Pair("primary/building", "secondary/sootopolis_gym")
SEA = tsio.Pair("primary/general", "secondary/underwater")
SHIP = tsio.Pair("primary/general", "secondary/inside_ship")
PICS = os.path.join(ROOT, "graphics", "object_events", "pics")

H7, H8 = HALL.s.pals[7], HALL.s.pals[8]
WHITE, PALE, GREY, MID, DARK, INK = H7[2], H7[3], H7[4], H7[6], H7[7], H7[8]
LILAC, PLUM = H7[9], H7[11]
WATER, DEEP, PATCH = 0x170, 0x171, 0x14F
S10 = SHIP.s.pals[10]
USED = set()                                                      # (tileset, tile, palette) of every vanilla tile placed


def meta(im, pair, n, x, y, layers=(0, 1)):
    pair.render_meta(im, n, x * 16, y * 16, layers)
    for e in pair.meta(n):
        if e & 0x3FF:
            USED.add((id(pair.p) if e & 0x3FF < 512 else id(pair.s), e & 0x3FF, e >> 12))


class Layer:
    def __init__(self, w, h):
        self.im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
        self.px = self.im.load()

    def put(self, x, y, c):
        if 0 <= x < self.im.width and 0 <= y < self.im.height:
            self.px[x, y] = tuple(c) + (255,)


# ------------------------------------------------------------------ the pool hall
def water_dark():
    im = Image.new("RGB", (16, 16))
    SEA.render_meta(im, DEEP, 0, 0)
    return im.getpixel((2, 2))


SHADE = water_dark()


def hall(p, glass=None):
    """the surface map. glass: the sea floor's picture, seen through glass floor cells"""
    im = Image.new("RGB", (p.w * 16, p.h * 16))
    solid = lambda x, y: p.t(x, y) == "#"
    for y in range(p.h):
        for x in range(p.w):
            c = p.t(x, y)
            if c in "wd":
                meta(im, SEA, PATCH if c == "d" else WATER, x, y)
            elif c == "f":
                meta(im, HALL, 0x23E, x, y)
            elif c == "g":
                im.paste(glass.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)), (x * 16, y * 16))
            else:
                meta(im, HALL, wall_tile(p, x, y), x, y)
    px = im.load()
    for y in range(p.h):                                          # where floor meets water: a lip, its front face, a shadow
        for x in range(p.w):
            X, Y = x * 16, y * 16
            if p.t(x, y) in "wd":
                up = p.t(x, y - 1)
                if up in "fg":
                    for i in range(16):
                        for j, col in enumerate((WHITE, PALE, GREY, MID, DARK, SHADE, SHADE)):
                            px[X + i, Y + j] = col
                elif up == "#":
                    for i in range(16):
                        for j in range(3):
                            px[X + i, Y + j] = SHADE
                top = 7 if up in "fg" else 3 if up == "#" else 0
                if p.t(x - 1, y) in "fg#":
                    for j in range(top, 16):
                        px[X, Y + j] = px[X + 1, Y + j] = SHADE
            elif c_in(p, x, y):
                if p.t(x + 1, y) in "wd":
                    for j in range(16):
                        px[X + 15, Y + j], px[X + 14, Y + j] = DARK, PALE
                if p.t(x - 1, y) in "wd":
                    for j in range(16):
                        px[X, Y + j], px[X + 1, Y + j] = MID, WHITE
                if p.t(x, y - 1) in "wd":
                    for i in range(16):
                        px[X + i, Y] = WHITE
    return im


def c_in(p, x, y):
    return p.t(x, y) in "fg"


def wall_tile(p, x, y):
    """the old Gym's stone walls: a white rim, a face below it, sloping sides two cells wide"""
    room = lambda a, b: p.t(x + a, y + b) != "#"
    if room(0, 1):                                                # face over the room
        if p.t(x, y - 1) == "#" or True:
            return 0x252
    if room(0, 2):
        return 0x24A
    if room(1, 0):
        return 0x24D
    if room(-1, 0):
        return 0x248
    if room(2, 0):
        return 0x244
    if room(-2, 0):
        return 0x241
    if room(1, 1):
        return 0x245
    if room(-1, 1):
        return 0x240
    if room(2, 1):
        return 0x244
    if room(-2, 1):
        return 0x241
    if room(1, 2):
        return 0x24A
    if room(-1, 2):
        return 0x24A
    if room(2, 2):
        return 0x23C
    if room(-2, 2):
        return 0x239
    if any(room(a, -1) for a in (-2, -1, 0, 1, 2)):
        return 0x24A
    if any(room(a, -2) for a in (-2, -1, 0, 1, 2)):
        return 0x220
    return 0x208


# ------------------------------------------------------------------ the sea floor
ROCK = {"": (0x213, 0x213), "S": (0x284, 0x21B), "N": (0x27C, 0x20B), "E": (0x28D, 0x211), "W": (0x28E, 0x210),
        "NE": (0x27E, 0x20C), "NW": (0x27D, 0x20A), "SW": (0x285, 0x21A), "SE": (0x286, 0x21C)}
CORNER = {(1, 1): 0x206, (-1, 1): 0x207, (1, -1): 0x223, (-1, -1): 0x222}
FLOOR = {".": 0x2A9, "o": 0x216, "X": 0x2A9, "s": 0x2A9, "v": 0x2A9}


def rock_tile(p, x, y):
    """the pieces Hoenn's own sea floor puts beside dark and beside lit floor (learned from the seven Underwater route maps)"""
    side = "".join(k for k, i, j in (("N", 0, -1), ("S", 0, 1), ("E", 1, 0), ("W", -1, 0)) if p.s(x + i, y + j) != "#")
    if side:
        near = [p.s(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1)]
        return ROCK[side][0 if any(c in ".Xsv" for c in near) else 1]
    for (i, j), m in CORNER.items():
        if p.s(x + i, y + j) != "#":
            return m
    return 0x213


def sea(p, weeds=()):
    im = Image.new("RGB", (p.w * 16, p.h * 16))
    for y in range(p.h):
        for x in range(p.w):
            c = p.s(x, y)
            meta(im, SEA, FLOOR[c] if c != "#" else rock_tile(p, x, y), x, y)
            if (x, y) in weeds and c in ".o":
                meta(im, SEA, 0x281 if c == "." else 0x201, x, y)
    return im


# ------------------------------------------------------------------ sprites
def frame(path, k, w, h=32, flip=False):
    im = Image.open(path)
    f = im.crop((k * w, 0, k * w + w, h))
    mask = Image.frombytes("L", f.size, bytes(255 if v else 0 for v in f.tobytes()))
    out = f.convert("RGBA")
    out.putalpha(mask)
    return out.transpose(0) if flip else out


FACES = {"down": 0, "up": 1, "left": 2, "right": 2}


def person(name, face):
    if name == "diver":                                           # the player underwater
        return frame(os.path.join(PICS, "people/brendan/underwater.png"), FACES[face], 32, flip=face == "right")
    if name == "surfer":
        f = frame(os.path.join(PICS, "people/brendan/surfing.png"), {"down": 0, "up": 2, "left": 4, "right": 4}[face], 32, flip=face == "right")
        b = frame(os.path.join(PICS, "misc/surf_blob.png"), {"down": 0, "up": 2, "left": 4, "right": 4}[face], 32, flip=face == "right")
        out = Image.new("RGBA", (32, 40))
        out.alpha_composite(b, (0, 8))
        out.alpha_composite(f, (0, 0))
        return out
    return frame(os.path.join(PICS, "people", name + ".png"), FACES[face], 16, flip=face == "right")


def put(im, spr, x, y, lift=0):
    """a sprite standing on cell (x, y): centred on it, feet on its bottom edge"""
    im.paste(spr, (x * 16 + 8 - spr.width // 2, y * 16 + 16 - spr.height - lift), spr)


def icon(name):
    im = Image.open(os.path.join(ROOT, "graphics", "items", "icons", name + ".png"))
    out = im.convert("RGBA")
    out.putalpha(Image.frombytes("L", im.size, bytes(255 if v else 0 for v in im.tobytes())))
    return out


# ------------------------------------------------------------------ the game's own text box
CHARS = {}
for line in open(os.path.join(ROOT, "charmap.txt"), encoding="utf-8"):
    m = re.match(r"^'(\\?.)'\s*=\s*([0-9A-F]{2})\s*(?:@.*)?$", line.strip())
    if m:
        CHARS.setdefault(m[1].replace("\\", ""), int(m[2], 16))
WIDTHS = [int(v) for v in re.findall(r"\d+", open(os.path.join(ROOT, "src", "fonts.c")).read().split("gFontNormalLatinGlyphWidths[] = {")[1].split("}")[0])]
GLYPHS = Image.open(os.path.join(ROOT, "graphics", "fonts", "latin_normal.png"))


def text(im, x, y, s, fg=(56, 56, 56), sh=(216, 216, 216)):
    px, g = im.load(), GLYPHS.load()
    for ch in s:
        n = CHARS[ch]
        for j in range(16):
            for i in range(WIDTHS[n]):
                v = g[n % 16 * 16 + i, n // 16 * 16 + j]
                if v in (1, 2):
                    px[x + i, y + j] = fg if v == 1 else sh
        x += WIDTHS[n]
    assert x < im.width - 6, s


def box(im, lines):
    """the frame this game uses (seen in the emulator): white, one dark rounded line"""
    from PIL import ImageDraw
    d = ImageDraw.Draw(im)
    d.rounded_rectangle((2, 114, 237, 157), 4, fill=(255, 255, 255), outline=(74, 82, 98))
    for i, l in enumerate(lines):
        text(im, 15, 121 + 16 * i, l)


def screen(im, x, y, pair, edge):
    """what the player sees standing on cell (x, y): 240 x 160, they are 112 px in and 72 down. edge: the map's border metatile"""
    out = Image.new("RGB", (240, 160))
    for j in range(-1, 11):
        for i in range(-1, 16):
            pair.render_meta(out, edge, i * 16, j * 16 + 8)
    out.paste(im, (112 - x * 16, 72 - y * 16))
    return out


# ------------------------------------------------------------------ furniture of the hall, all vanilla pieces
def lay(im, rows, x, y):
    for j, r in enumerate(rows):
        for i, n in enumerate(r):
            if n:
                meta(im, HALL, n, x + i, y + j)


DAIS = [(0x231, 0x22A, 0x22B, 0x22C, 0x236), (0x204, 0x232, 0x233, 0x234, 0x205)]
FALL = [(0x268, 0x269), (0x270, 0x271), (0x278, 0x279)]
STATUE = [(0x217,), (0x21F,)]


def dress(im, p, dais, falls, statues, mat, gates=()):
    lay(im, DAIS, dais, 2)
    for x in falls:
        lay(im, FALL, x, 0)
    for x, y in statues:
        lay(im, STATUE, x, y)
    for x, y in gates:                                            # pillars each side of a gap in a wall
        lay(im, [(0x23A,), (0x242,)], x - 1, y - 1)
        lay(im, [(0x23B,), (0x243,)], x + 1, y - 1)
    HALL.render_meta(im, 0x006, mat * 16 - 8, (p.h - 1) * 16)     # the mat, moved half a cell to centre it
    HALL.render_meta(im, 0x007, mat * 16 + 8, (p.h - 1) * 16)


# ------------------------------------------------------------------ glass floor (option B)
def glass(under):
    """the sea floor seen through panes two cells across: its own tiles in paler palettes, a steel frame and one glint on top"""
    im = under.copy()
    px = im.load()
    tint = H7[3]
    for y in range(im.height):
        for x in range(im.width):
            c = px[x, y]
            px[x, y] = tuple((a * 11 + b * 5) // 16 for a, b in zip(c, tint))
            i, j = x % 32, (y - 16) % 32
            if i == 0 or j == 0:
                px[x, y] = PALE
            elif i == 31 or j == 31:
                px[x, y] = MID
            elif 4 <= j <= 11 and i + j in (15, 16, 19):
                px[x, y] = tuple((a + b) // 2 for a, b in zip(px[x, y], WHITE))
    return im


DUSK = (57, 16, 139)                                              # the darkest violet of the sea floor's own rock


def shadow(im, x, y):
    """a diver seen from above through the glass"""
    px = im.load()
    for i, j in depth.oval(12, 8):
        X, Y = x * 16 + 2 + i, y * 16 + 5 + j
        px[X, Y] = tuple((a + 3 * b) // 4 for a, b in zip(px[X, Y], DUSK))


# ------------------------------------------------------------------ bubble vent (option C)
def vent(layer, x, y):
    """a crack in the sea floor with a raised lip, in the rock's own colours, and the weather's bubbles rising from it"""
    pal = SEA.s.pals[9]
    lit = sorted({c for c in SEA.s.pals[9][1:] + SEA.s.pals[11][1:]}, key=sum)
    dark, mid, pale = lit[0], lit[len(lit) // 2], lit[-2]
    X, Y = x * 16, y * 16
    for i, j in depth.oval(14, 9):
        layer.put(X + 1 + i, Y + 6 + j, pale if j < 5 else mid)
    for i, j in depth.oval(8, 4):
        layer.put(X + 4 + i, Y + 8 + j, dark)
    b = Image.open(os.path.join(ROOT, "graphics", "weather", "bubble.png"))
    big = b.crop((0, 0, 8, 8)).convert("RGBA")
    big.putalpha(Image.frombytes("L", (8, 8), bytes(255 if v else 0 for v in b.crop((0, 0, 8, 8)).tobytes())))
    for bx, by in ((2, 0), (8, -5), (4, -11)):
        layer.im.alpha_composite(big, (X + bx, max(0, Y + by)))


# ------------------------------------------------------------------ the wreck (option A)
TIMBER = [S10[8], S10[7], S10[12], S10[11], S10[6], S10[5], S10[1]]   # lit .. dark, the sunken ship's own colours


def wreck(im, p):
    """the Abandoned Ship's flooded cabins, lying open on the sea floor. Vanilla floor, portholes and broken planks; new: the
    hull round them, the bulkheads and the holes you swim in by, as solids in 3/4 view"""
    hull = [(x, y) for y in range(p.h) for x in range(p.w) if p.s(x, y) == "X"]
    x0, x1, y0, y1 = min(x for x, _ in hull), max(x for x, _ in hull), min(y for _, y in hull), max(y for _, y in hull)
    for y in range(y0 + 2, y1 + 1):
        for x in range(x0, x1 + 1):
            meta(im, SHIP, 0x2CF, x, y)
    for x, y in ((7, 15), (16, 12)):
        meta(im, SHIP, 0x2D0, x, y)
        meta(im, SHIP, 0x2D1, x + 1, y)
    for k, x in enumerate(range(x0, x1 + 1)):                     # back wall, as the ship's own rooms have it
        meta(im, SHIP, (0x2CC, 0x2CE, 0x2CD, 0x2CE)[k % 4], x, y0)
        meta(im, SHIP, (0x2D4, 0x2D6, 0x2D5, 0x2D7)[k % 4], x, y0 + 1)
    for x in (x0 + 2, x1 - 4):                                    # and where the planks have gone
        meta(im, SHIP, 0x2DB, x, y0 + 1)
    lay_ = Layer(im.width, im.height)
    st = depth.Stage(lay_, 0)
    H = 10

    def side(x, z, face):
        if z > H - 2:
            return TIMBER[1]
        if z < 1:
            return TIMBER[6]
        return TIMBER[5] if z % 4 == 0 or (x + z // 4 * 13) % 37 == 0 else TIMBER[4]

    def wall(ax, ay, bx, by):
        st.block({(x, y) for x in range(ax, bx + 1) for y in range(ay, by + 1)}, 0, H,
                 lambda x, y: TIMBER[0] if x == ax or y == ay else TIMBER[4] if x == bx or y % 19 == 7 and bx - ax < 12 or
                 x % 37 == 9 and bx - ax > 12 else TIMBER[1], side)
    ragged = (3, 0, 2, 4, 1, 3, 0, 2)
    for sx in (x0, x1):                                           # the two end walls, each with a hole knocked in it
        hole = next(y for y in range(y0, y1) if p.s(sx, y) == "s")
        a = sx * 16 + (5 if sx == x0 else 2)
        wall(a, (y0 + 1) * 16 + 10, a + 8, hole * 16 - 1 + 4)
        wall(a, hole * 16 + 19, a + 8, y1 * 16 + 12)
        for k in range(9):                                        # splintered ends
            for z in range(ragged[k % 8]):
                st.dot(a + k, hole * 16 + 4 + z, H - z, TIMBER[1])
    wall(x0 * 16 + 5, y1 * 16 + 4, x1 * 16 + 10, y1 * 16 + 12)    # the near side
    for x in range(x0 + 1, x1):                                   # bulkheads
        ys = [y for y in range(y0 + 2, y1) if p.s(x, y) == "X"]
        if ys:
            wall(x * 16 + 5, min(ys) * 16 + (4 if min(ys) > y0 + 2 else 2), x * 16 + 10, max(ys) * 16 + (15 if max(ys) < y1 - 1 else 18))
    # the floor outside the hull goes back to sand: only the cells' halves beyond the end walls
    sand = Image.new("RGB", (16, 16))
    SEA.render_meta(sand, 0x2A9, 0, 0)
    for y in range(y0, y1 + 1):
        im.paste(sand.crop((0, 0, 5, 16)), (x0 * 16, y * 16))
        im.paste(sand.crop((11, 0, 16, 16)), (x1 * 16 + 11, y * 16))
    for x in range(x0, x1 + 1):
        im.paste(sand.crop((0, 13, 16, 16)), (x * 16, y1 * 16 + 13))
    px, sp = im.load(), sand.load()
    for x in range(x0 * 16, x1 * 16 + 16):                        # above the rail and past the ends of the back wall: sand, not black
        for y in range(y0 * 16, y0 * 16 + 32):
            if px[x, y] == (0, 0, 0) or x < x0 * 16 + 5 or x > x1 * 16 + 10:
                px[x, y] = sp[x % 16, y % 16]
    out = im.convert("RGBA")
    out.alpha_composite(lay_.im)
    im.paste(out.convert("RGB"), (0, 0))
