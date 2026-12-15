"""Bura City Gym (Maria, cats): the new furniture, drawn as solids with dev_scripts/tile_depth/depth.py.

Nothing here writes to the game. mockups.py lays the rooms out; an installer would pack the same pieces.
Every piece is built from parts. A part is drawn alone, its silhouette gets a selective outline (its own darker shade at the
top and left, the darkest tone right and below), and parts are laid over one another from back to front.
Plan coordinates: x across, y towards the camera, z up; screen row = y - z. Light from the top left, flat shading.
"""
import math
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "tile_depth"))
import depth  # noqa: E402
import tsio  # noqa: E402

# ------------------------------------------------------------------ colours: every one from a vanilla interior palette
INK = (65, 74, 106)                                                      # the fan club's own outline
SISAL = [(255, 213, 164), (246, 189, 131), (205, 164, 106), (139, 106, 65)]    # day care wood
PINK = [(246, 205, 238), (230, 164, 205), (213, 123, 172), (148, 123, 180)]    # the rug and quilt in May's room
GREEN = [(189, 230, 148), (139, 205, 123), (106, 131, 98)]               # the fan club's sofas
WHITE = [(246, 246, 255), (205, 197, 213), (156, 156, 164)]              # the fan club's glass table
GLASS = [(222, 230, 255), (172, 205, 213)]
CORAL = [(255, 148, 131), (238, 131, 106), (205, 106, 106)]              # the fan club's carpet
GOLD = [(255, 238, 131), (255, 197, 74), (230, 148, 32)]                 # the quilt in Brendan's room
BLUE = [(189, 189, 246), (148, 148, 197), (98, 98, 197)]


class Layer:
    """RGBA drawing over the room, plus the floor cells it puts in shade"""

    def __init__(self, w, h):
        self.im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
        self.px = self.im.load()
        self.w, self.h = w, h
        self.shadow = set()

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[x, y] = tuple(c) + (255,)


def part(layer, draw, lit, dark, box=None):
    """draw(stage) alone, outline its silhouette, lay it over the layer"""
    tmp = Layer(layer.w, layer.h)
    st = depth.Stage(tmp, 0)
    draw(st)
    cells = {k for k in st.near if 0 <= k[0] < layer.w and 0 <= k[1] < layer.h}
    for x, y in cells:
        out = [n for n in ((-1, 0), (0, -1), (1, 0), (0, 1)) if (x + n[0], y + n[1]) not in cells]
        if out:
            tmp.put(x, y, dark if (1, 0) in out or (0, 1) in out else lit)
    layer.im.alpha_composite(tmp.im)
    return cells


def shadow_oval(layer, cx, cy, rx, ry, dx=3, dy=2):
    layer.shadow |= {(int(cx + dx + i), int(cy + dy + j)) for i in range(-int(rx), int(rx) + 1) for j in range(-int(ry), int(ry) + 1)
                     if (i / rx) ** 2 + (j / ry) ** 2 <= 1}


def shadow_plan(layer, plan, dx=3, dy=2):
    layer.shadow |= {(x + i, y + j) for x, y in plan for i, j in ((dx, 1), (1, dy), (dx - 1, dy))}


def oval_plan(cx, cy, rx, ry):
    return {(x, y) for x in range(int(cx - rx - 1), int(cx + rx + 2)) for y in range(int(cy - ry - 1), int(cy + ry + 2))
            if ((x + .5 - cx) / rx) ** 2 + ((y + .5 - cy) / ry) ** 2 <= 1}


# ------------------------------------------------------------------ parts
def post(layer, x, y, z0, z1, r=4.2):
    """a scratching post: rope wound round it, each turn 3 px, sagging in front because every slice is an oval"""
    def rope(px, py, z, i):
        i = min(i, 2)
        return SISAL[min(3, i + 1)] if z % 3 == 0 else SISAL[i]
    part(layer, lambda st: depth.turned(st, x, y, [r] * (z1 - z0), z0, SISAL[:3], paint=rope), SISAL[2], SISAL[3])


def pad(layer, x, y, z, rx=13, ry=8, t=5, plush=PINK):
    """a round perch at height z: a fat plush rim and the dip a cat sleeps in"""
    plan = oval_plan(x, y, rx, ry)

    def top(px, py):
        v = ((px + .5 - x) / rx) ** 2 + ((py + .5 - y) / ry) ** 2
        if v < .5:
            return plush[1] if (py - y) > -ry * .35 else plush[2]       # the dip: its back edge is in the rim's shade
        return plush[0]
    part(layer, lambda st: st.block(plan, z - t, z, top, lambda px, pz, f: plush[1] if pz >= z - t + 2 and px < x + rx * .4 else plush[2]),
         plush[2], INK)


def board(layer, x0, x1, y0, y1, h=4, plush=WHITE, cut=4):
    """the tree's base: a carpeted board"""
    plan = depth.chamfer(x0, x1, y0, y1, cut)
    shadow_plan(layer, plan)

    def top(px, py):
        return plush[0]
    part(layer, lambda st: st.block(plan, 0, h, top, lambda px, pz, f: plush[1] if f != "r" and pz >= 1 else plush[2]), plush[1], INK)


def house(layer, x, y, z0, w=24, d=15, h=18, plush=GREEN, roof=None):
    """a cube to hide in: round door, 3/4 view with both bevels showing"""
    x0, x1, y0, y1 = int(x - w // 2), int(x - w // 2 + w - 1), int(y - d // 2), int(y - d // 2 + d - 1)
    plan = depth.chamfer(x0, x1, y0, y1, 4)
    roof = roof or plush
    zc, hr = z0 + (h - 3) / 2, 5.6

    def side(px, z, f):
        if f == "f":
            v = ((px + .5 - x) ** 2 + (z + .5 - zc) ** 2) ** .5
            if v < hr - 1:
                return INK
            if v < hr + .6:
                return plush[0]
        if z >= z0 + h - 3:
            return roof[1]
        return plush[0] if f == "l" else plush[2] if f == "r" else plush[1]

    def top(px, py):
        e = min(px - x0, x1 - px, py - y0, y1 - py)
        return roof[0] if e < 3 else roof[1]
    part(layer, lambda st: st.block(plan, z0, z0 + h, top, side), plush[2], INK)


def toy(layer, x, y, z, drop=9):
    """a ball on a string"""
    for k in range(drop):
        layer.put(x, y - z + k, WHITE[2])
    for j, r in enumerate((".rr.", "Rrrd", "rrrd", ".dd.")):
        for i, ch in enumerate(r):
            if ch != ".":
                layer.put(x - 1 + i, y - z + drop + j, {"R": PINK[0], "r": PINK[1], "d": PINK[2]}[ch])


# ------------------------------------------------------------------ cat trees. (c, r): the cell under the base's middle / left
def scratch_post(layer, c, r, plush=PINK):
    """one cell, two tall: a post with a plush cap on a square board"""
    x, y = c * 16 + 8, r * 16 + 8
    board(layer, x - 8, x + 7, y - 4, y + 6, 3, cut=2)
    post(layer, x, y, 3, 18)
    pad(layer, x, y, 21, 7.5, 4.6, 4, plush)


def tree_small(layer, c, r, a=PINK, b=GREEN, flip=False):
    """2 cells wide, 3 tall with its cat: a house on the board, a perch on a post beside it. Perches: cell (c, r-1)... see PERCH"""
    k = -1 if flip else 1
    x = c * 16 + 16
    y = r * 16 + 5
    board(layer, x - 16, x + 15, y - 8, y + 8)
    post(layer, x + 8 * k, y - 1, 4, 22)
    house(layer, x - 8 * k, y + 1, 4, 17, 13, 12, b)
    pad(layer, x + 8 * k, y - 1, 27, 9.5, 6.5, 5, a)


def tree_tall(layer, c, r, a=PINK, b=GREEN, flip=False, top=42):
    """3 cells wide, 4-5 tall: a house with a roof to sit on, a tall post with the high perch, a short step between"""
    k = -1 if flip else 1
    x = c * 16 + 24
    y = r * 16 + 4
    board(layer, x - 23, x + 22, y - 9, y + 9)
    post(layer, x + 16 * k, y - 2, 4, top - 4, 4.6)
    post(layer, x + 1 * k, y - 3, 4, 26)
    pad(layer, x + 2 * k, y - 3, 30, 9, 6, 4, a)
    house(layer, x - 13 * k, y + 1, 4, 22, 15, 17, b)
    pad(layer, x + 16 * k, y - 2, top, 13, 8, 5, a)
    toy(layer, x + 9 * k, y + 4, top - 5, 8)


def bridge(layer, x0, x1, y, z, sag=3, plush=PINK):
    """a cat bridge overhead: slats on two ropes between perches. x in px, y the plan line, z the deck's height"""
    def low(x):
        t = (x - x0) / (x1 - x0)
        return int(round(sag * 4 * t * (1 - t)))

    def rail(st, yy, h):
        for x in range(x0, x1 + 1):
            st.dot(x, yy, z + h - low(x), SISAL[2])
            st.dot(x, yy, z + h - 1 - low(x), SISAL[3])
    d = 5
    layer.shadow |= {(x, y + j) for x in range(x0 + 3, x1 - 1) for j in range(-d + 2, d + 2)}
    st = depth.Stage(layer, 0)
    rail(st, y - d, 7)
    for x in range(x0, x1 + 1):
        m = (x - x0) % 8
        for yy in range(y - d, y + d + 1):
            if m == 7:
                c = SISAL[3]
            else:
                c = SISAL[0] if m == 0 or yy == y - d else SISAL[1]
            st.dot(x, yy, z - low(x), c)
        for j in (1, 2, 3):
            st.dot(x, y + d, z - j - low(x), SISAL[3] if m == 7 or j == 3 else SISAL[2])
    for x in range(x0 + 11, x1 - 4, 16):
        for yy in (y - d, y + d):
            for h in range(1, 7):
                st.dot(x, yy, z + h - low(x), SISAL[3])
    rail(st, y + d, 7)


def shelf(layer, c, y, w=2, plush=PINK):
    """a wall shelf for a cat: a padded board on the wall, top seen from above"""
    x0, x1 = c * 16 + 1, (c + w) * 16 - 2
    plan = depth.chamfer(x0, x1, y - 7, y, 2)
    part(layer, lambda st: st.block(plan, 0, 4, lambda px, py: plush[0] if min(px - x0, x1 - px, y - py, py - y + 7) < 2 else plush[1],
                                    lambda px, z, f: plush[2]), plush[2], INK)


# ------------------------------------------------------------------ the gachapon
CAPS = [CORAL, GOLD, BLUE]
TURNS = [45, 180, 270, 315, 90, 135, 0, 225, 315, 45, 0, 270]        # no two neighbours lie the same way up


def capsule(layer, x, y, col, turn, clip):
    """a Poké Ball 10 px across that has rolled to rest `turn` degrees round: coloured half, seam with its button, white half.
    Each half is edged in its own darker shade, so a pile of them still reads ball by ball"""
    t = math.radians(turn)
    ux, uy = math.sin(t), -math.cos(t)                                      # towards the coloured half
    inside = lambda i, j: (i + .5) ** 2 + (j + .5) ** 2 <= 23
    for i in range(-5, 5):
        for j in range(-5, 5):
            if not inside(i, j) or (x + i, y + j) not in clip:
                continue
            a, b = i + .5, j + .5
            h, along, lit = a * ux + b * uy, abs(a * uy - b * ux), a + b
            rim = not all(inside(i + m, j + n) for m, n in ((-1, 0), (1, 0), (0, -1), (0, 1)))
            if turn % 90 == 0:
                h += .5                                                     # on the pixel row, not between two
            if along < 1.1 and abs(h) < (1.1 if turn % 90 == 0 else .8):
                c = WHITE[0]                                                # the button
            elif abs(h) < .4:
                c = INK
            elif h > 0:
                c = col[2] if rim else col[0] if lit < -1.5 else col[1]
            else:
                c = WHITE[2] if rim else WHITE[0] if lit < 2.5 else WHITE[1]
            layer.put(x + i, y + j, c)


def gachapon(layer, c, r):
    """3 cells wide, 4 tall: a cat-eared globe of capsules on a red cabinet with a coin slot, a crank and a chute"""
    x, y = c * 16 + 8, r * 16 + 5
    plan = depth.chamfer(x - 20, x + 19, y - 10, y + 9, 5)
    foot = depth.chamfer(x - 21, x + 20, y - 11, y + 10, 5)
    shadow_plan(layer, foot, 4, 3)
    part(layer, lambda st: st.block(foot, 0, 4, WHITE[1], lambda px, z, f: WHITE[2]), WHITE[2], INK)
    h = 25

    def side(px, z, f):
        if z >= 4 + h - 3:
            return WHITE[0] if f == "l" else WHITE[1]
        return GOLD[0] if f == "l" else GOLD[2] if f == "r" else GOLD[1]
    part(layer, lambda st: st.block(plan, 4, 4 + h, lambda px, py: WHITE[0], side), GOLD[2], INK)
    fy = y + 9                                                              # the front face's plane
    def face(rows, px, z, key):
        for j, row in enumerate(rows):
            for i, ch in enumerate(row):
                if ch != ".":
                    layer.put(px + i, fy - z + j, key[ch])
    k = {"w": WHITE[0], "l": WHITE[1], "g": WHITE[2], "i": INK, "y": CORAL[0], "o": CORAL[1], "b": CORAL[2], "r": CORAL[0], "d": CORAL[2]}
    face(["..lllll..", ".lwwwwwg.", "lwwwgwwwg", "lwwwgwwwg", "lggggggwg", "lwwwgwwwg", "lwwwgwwwg", ".lwwwwwg.", "..ggggg.."], x - 13, 24, k)   # crank
    face(["iiiiiiiii", "ilwwwwwgi", "ilwiiiwgi", "ilwwwwwgi", "iiiiiiiii"], x + 3, 23, k)                                                  # coin slot
    face([".ooooooo.", "oyyyyyyyb", "oyyyyyyyb", ".bbbbbbb."], x + 3, 16, k)                                                              # price plate
    face([".iiiiiiiiiiiiii.", "iiiiiiiiiiiiiiii", "iiiiirrriiiiiiii", "iiiirrrrriiiiiii", "iiiiwwwwwiiiiiii", "iggggwwwgggggggi", ".llllllllllllll."], x - 8, 10, k)  # chute
    # the globe: a sphere is a circle from anywhere
    R, gx, gy = 19, x, fy - 4 - h - 13
    cells = {(i, j) for i in range(gx - R - 1, gx + R + 1) for j in range(gy - R - 1, gy + R + 1)
             if (i + .5 - gx) ** 2 + (j + .5 - gy) ** 2 <= R * R}
    collar = oval_plan(x, y, 16, 9.5)
    part(layer, lambda st: st.block(collar, 4 + h, 4 + h + 4, WHITE[1], lambda px, z, f: WHITE[1] if px < x + 6 else WHITE[2]), WHITE[2], INK)
    tmp = Layer(layer.w, layer.h)
    for i, j in cells:
        tmp.put(i, j, GLASS[0] if i - gx + j - gy < 4 else GLASS[1])
    n = 0
    for row, (dy, xs) in enumerate(((-5, (-5, 5)), (2, (-11, 0, 11)), (9, (-14, -5, 5, 14)), (15, (-9, 0, 9)))):
        for dx in xs:
            capsule(tmp, gx + dx, gy + dy, CAPS[(n + row) % 3], TURNS[n % len(TURNS)], cells)
            n += 1
    for i, j in cells:
        out = [m for m in ((-1, 0), (0, -1), (1, 0), (0, 1)) if (i + m[0], j + m[1]) not in cells]
        if out:
            tmp.put(i, j, INK if (1, 0) in out or (0, 1) in out else BLUE[0])
    for i, j in ((-12, -9), (-12, -8), (-11, -10), (-11, -11), (-10, -12), (-9, -13), (-13, -7), (-12, -10), (-11, -12), (-10, -13)):
        tmp.put(gx + i, gy + j, WHITE[0])
    layer.im.alpha_composite(tmp.im)
    # ears on the globe's shoulders, then a small lid on top
    for sx in (-1, 1):
        ear = {}
        for j in range(12):                                                 # a triangle leaning outwards
            mid = gx + sx * (12.5 - j * .25)
            half = .4 + j * .55
            for i in range(int(round(mid - half)), int(round(mid + half)) + 1):
                ear[(i, gy - R - 4 + j)] = CORAL[0] if abs(i - mid) < half - 2 and j > 3 else GOLD[1]
        ear = {k: v for k, v in ear.items() if k not in cells}
        for i, j in ear:
            out = [m for m in ((-1, 0), (0, -1), (1, 0)) if (i + m[0], j + m[1]) not in ear and (i + m[0], j + m[1]) not in cells]
            layer.put(i, j, (INK if (1, 0) in out else GOLD[2]) if out else ear[(i, j)])
    lz = y - gy + R - 3
    lid = oval_plan(x, y, 9, 4)
    part(layer, lambda st: st.block(lid, lz, lz + 3, lambda px, py: GOLD[0] if px < x + 2 else GOLD[1],
                                    lambda px, z, f: GOLD[1] if px < x + 3 else GOLD[2]), GOLD[2], INK)


# ------------------------------------------------------------------ Maria's arena: a giant cat bed
def rounded(cx, cy, rx, ry, qx, qy):
    """a rectangle with oval corners qx by qy: its straight runs repeat, so a big bed costs few tiles"""
    out = set()
    for x in range(int(cx - rx), int(cx + rx) + 1):
        for y in range(int(cy - ry), int(cy + ry) + 1):
            dx, dy = abs(x + .5 - cx), abs(y + .5 - cy)
            if dx > rx or dy > ry:
                continue
            u, v = max(0, dx - (rx - qx)) / qx, max(0, dy - (ry - qy)) / qy
            if u * u + v * v <= 1:
                out.add((x, y))
    return out


PAW = ["......##....##......", ".....####..####.....", ".....####..####.....", ".##..####..####..##.", "####..##....##..####", "####............####",
       ".##....######....##.", ".....##########.....", "....############....", "....############....", ".....####..####....."]


def cat_bed(layer, front, x0, y0, x1, y1, plush=PINK, inner=WHITE, gap=True, H=9, rim=11):
    """cells x0..x1, y0..y1: a fat rolled rim round a flat cushion with a paw print; the way in is a dip in the front rim"""
    cx, cy = (x0 + x1 + 1) * 8, (y0 + y1 + 1) * 8 + 5
    rx, ry = (x1 - x0 + 1) * 8 - 1, (y1 - y0 + 1) * 8 - 5
    QX, QY = 40, 30
    inset = lambda k: rounded(cx, cy, rx - k, ry - k * .72, QX - k, QY - k * .72)
    out, ins = inset(0), inset(rim)
    gapx = range(cx - 12, cx + 12)
    shadow_plan(layer, out, 4, 3)
    mid = inset(rim / 2)
    floor = ins | mid | {p for p in out if gap and p[0] in gapx and p[1] > cy}
    for x, y in floor:
        sh = y < cy and (x, y - 5) not in ins or x < cx and (x - 4, y) not in ins and y < cy + ry * .6
        layer.put(x, y, inner[1] if sh else inner[0])
    px, py = cx - 20, int(cy - 9)
    for j, row in enumerate(PAW):
        for i, ch in enumerate(row):
            if ch == "#":
                for a in (0, 1):
                    for b in (0, 1):
                        layer.put(px + i * 2 + a, py + int(j * 1.7) + b, plush[0])

    def roll(st, south):
        """the rim as a fat roll: one ring per pixel of height, its two sides closing in on the middle as it rises"""
        for z in range(H + 1):
            k = rim / 2 * (1 - math.sqrt(max(0, 1 - (z / H) ** 2)))
            for x, y in inset(k) - inset(rim - k):
                if (y > cy) != south or (gap and south and x in gapx):
                    continue
                nx = math.copysign(max(0, abs(x + .5 - cx) - (rx - QX)) / QX, x - cx)
                ny = math.copysign(max(0, abs(y + .5 - cy) - (ry - QY)) / QY, y - cy)
                outer = (x, y) not in mid
                f = (ny if outer else -ny) + .55 * (nx if outer else -nx)           # how far this spot leans away from the light
                v = f * (1 - z / H) ** .8
                st.dot(x, y, z, plush[2] if v > .34 else plush[1] if v > .02 or z < H - 2 and v > -.12 else plush[0])
    tmp = Layer(layer.w, layer.h)                                            # one outline round the whole roll
    keep = []

    def whole(st):
        roll(st, False), roll(st, True)
        keep.append(dict(st.near))
    part(tmp, whole, plush[2], INK)
    for x in range(1, tmp.w - 1):                                           # stray one-pixel runs where the corners begin
        for y in range(1, tmp.h - 1):
            u, v, c = tmp.px[x, y - 1], tmp.px[x, y + 1], tmp.px[x, y]
            if c != u and u == v and c[:3] in plush[:3] and u[:3] in plush[:3]:
                tmp.px[x, y] = u
    for x in range(tmp.w):                                                  # the far half meets the cushion in shade, not ink
        for y in range(min(int(cy), tmp.h)):
            if tmp.px[x, y][:3] == INK and tmp.px[x, y][3]:
                tmp.put(x, y, plush[-1])
    layer.im.alpha_composite(tmp.im)
    for (x, y), plan_y in keep[0].items():                                  # the near half also draws over anyone in the bed
        if plan_y > cy + 4 and 0 <= x < tmp.w and 0 <= y < tmp.h:
            front.put(x, y, tmp.px[x, y][:3])


# ------------------------------------------------------------------ walk-on furniture (option B)
def platform(layer, x0, y0, x1, y1, z=16, plush=GREEN, posts=True, stairs=None):
    """a carpeted deck covering cells x0..x1, y0..y1 on the screen, standing z px up on scratching posts"""
    px0, px1, py0, py1 = x0 * 16, x1 * 16 + 15, y0 * 16 + z, y1 * 16 + 15 + z
    plan = depth.chamfer(px0, px1, py0, py1, 3)
    layer.shadow |= {(x + 4, y + 1) for x, y in plan if y > py1 - 12}
    under = {(x, y) for x in range(px0 + 3, px1 - 2) for y in range(py1 - 8, py1 + 1)}
    layer.shadow |= under
    if posts:
        for x in [px0 + 6, px1 - 5] + ([(px0 + px1 + 1) // 2] if x1 - x0 > 2 else []):
            post(layer, x, py1 - 4, 0, z - 4, 3.8)

    def top(x, y):
        e = min(x - px0, px1 - x, y - py0, py1 - y)
        return plush[0] if 2 <= e < 4 else plush[1]
    part(layer, lambda st: st.block(plan, z - 5, z, top, lambda x, zz, f: plush[2]), plush[2], INK)


def ramp(layer, c, r, n=2, plush=GREEN):
    """carpeted steps down from a platform's front edge: column c, from row r, n cells long"""
    x0, x1 = c * 16 + 1, c * 16 + 14
    y0, y1 = r * 16, (r + n) * 16 - 3
    steps = n * 4
    layer.shadow |= {(x + 3, y) for x in range(x0, x1 + 1) for y in range(y0 + 4, y1 + 2)}
    for x in range(x0, x1 + 1):
        for y in range(y0, y1 + 1):
            t = (y - y0) % 4
            layer.put(x, y, plush[2] if t == 3 else plush[0] if t == 0 else plush[1])
    for y in range(y0, y1 + 1):
        layer.put(x0, y, plush[2]), layer.put(x1, y, INK)
    for x in range(x0, x1 + 1):
        layer.put(x, y1, INK)


def deck_h(layer, x0, x1, row, z=16):
    """a slatted bridge to walk on, left to right, covering cells x0..x1 of one row"""
    _deck(layer, x0 * 16, x1 * 16 + 15, row * 16, False, z)


def deck_v(layer, col, y0, y1, z=16):
    _deck(layer, y0 * 16, y1 * 16 + 15, col * 16, True, z)


def _deck(layer, a0, a1, b, vert, z):
    for a in range(a0, a1 + 1):
        m = (a - a0) % 8
        for k in range(16):
            edge = k in (0, 1, 14, 15)
            c = SISAL[3] if m == 7 else SISAL[0] if m == 0 else SISAL[1]
            if edge:
                c = SISAL[3] if k in (0, 15) else SISAL[2]
            x, y = (b + k, a) if vert else (a, b + k)
            layer.put(x, y, c)
            if k == 15 and not vert:
                for j in (1, 2, 3):
                    layer.put(x, y + j, SISAL[2] if j < 3 else SISAL[3])
            layer.shadow.add((x + 2, y + z))


# ------------------------------------------------------------------ small things
def bowl(layer, c, r, food=GOLD):
    x, y = c * 16 + 8, r * 16 + 2
    plan = oval_plan(x, y, 7, 4.5)
    shadow_plan(layer, plan, 2, 2)
    part(layer, lambda st: st.block(plan, 0, 4, lambda px, py: food[2] if ((px + .5 - x) / 7) ** 2 + ((py + .5 - y) / 4.5) ** 2 < .5 else GLASS[0],
                                    lambda px, z, f: BLUE[0] if px < x + 2 else BLUE[1]), BLUE[1], INK)


def yarn(layer, c, r, col=BLUE, dx=0):
    x, y = c * 16 + 8 + dx, r * 16 + 2
    shadow_oval(layer, x, y + 1, 5, 2.5, 2, 1)
    rows = ["..1111..", ".100211.", "10021112", "10211212", "12112122", "11221222", ".222122.", "..2222.."]
    for j, s in enumerate(rows):
        for i, ch in enumerate(s):
            if ch != ".":
                layer.put(x - 4 + i, y - 5 + j, col[int(ch)])
    for i, j in enumerate((2, 3, 3, 2, 1, 1, 2)):
        layer.put(x + 4 + i, y + j - 1, col[2])
