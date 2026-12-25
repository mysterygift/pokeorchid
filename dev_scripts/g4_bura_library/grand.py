"""G4 round 2: four grand red-brick libraries for Bura's north-west corner, built as solids (tile_depth/depth.Stage).

Every colour is from palette 9 of gTileset_BuraCity (Tosa Port's terracotta palette, already in the set), so none of
them needs a new palette:

    brick      bh 246,180,131   b 230,139,98    bs 189,106,82   dp 123,98,65
    stone      w 238,246,230    c 246,230,172   t 222,180,115   td 197,131,65
    copper     gh 205,222,172   g 131,172,123   gd 90,115,98
    glass      lh 189,197,246   l 123,148,246   ld 82,123,180   n 65,74,106

    A  portico   11 x 6: a temple front of four columns and a pediment over wide steps, a copper hipped roof behind
    B  dome      13 x 7: a brick drum and copper dome over the middle, a gabled porch, a low wing each side
    C  pavilions 13 x 6: a long hall of tall arched windows between two taller corner pavilions (Stamford Road)
    D  clock     11 x 7: a clock tower with a copper cupola over the door, a wing of arched windows each side

build(kind, v) returns the building at 1x (RGBA). v=1 is the first pass (the solids with flat colours per face);
v=2 is the perspective, shading and colour pass (coursing, lit bevels, roof rolls, recessed glass, shadows under the
eaves and porches, coloured outlines). The door is always the middle cell of the bottom row: one metatile.
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(__file__)
sys.path.insert(0, os.path.join(HERE, "..", "tile_depth"))
sys.path.insert(0, os.path.join(HERE, "..", "g3_city_hall"))
import depth  # noqa: E402
from common import sign_letters  # noqa: E402

chamfer, Stage = depth.chamfer, depth.Stage

P = dict(bh=(246, 180, 131), b=(230, 139, 98), bs=(189, 106, 82), dp=(123, 98, 65),
         w=(238, 246, 230), c=(246, 230, 172), t=(222, 180, 115), td=(197, 131, 65),
         gh=(205, 222, 172), g=(131, 172, 123), gd=(90, 115, 98),
         lh=(189, 197, 246), l=(123, 148, 246), ld=(82, 123, 180), n=(65, 74, 106))
SIZES = dict(A=(11, 6), B=(13, 7), C=(13, 6), D=(11, 7))
NAMES = dict(A="portico", B="dome", C="pavilions", D="clock tower")
WORD = "ilmu"          # in the invented letters; Malay for knowledge (nobody can read it)


class Art:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = [[None] * w for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c

    def image(self):
        im = Image.new("RGBA", (self.w, self.h), (0, 0, 0, 0))
        a = im.load()
        for y in range(self.h):
            for x in range(self.w):
                if self.px[y][x] is not None:
                    a[x, y] = self.px[y][x] + (255,)
        return im


def rect(x0, x1, y0, y1):
    return {(x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}


# ------------------------------------------------------------------------------------------------ faces
def brick(v, z_top, band=2):
    """brick sides: lit left bevel, front, dark right bevel; V2 has courses (4 px, joints staggered every 8) and a
    shadow under the eave"""
    face = {"l": P["bh"], "f": P["b"], "r": P["bs"]}
    joint = {"l": P["b"], "f": P["bs"], "r": P["dp"]}

    def side(x, z, f):
        if v == 1:
            return face[f]
        if z >= z_top - band:
            return joint[f]
        if z % 4 == 3 or (x + 4 * ((z // 4) % 2)) % 8 == 0:
            return joint[f]
        return face[f]
    return side


def stone(v, h, joints=16):
    """cream stone sides (plinths, bands, entablatures): coping lit, foot dark in V2"""
    face = {"l": P["w"], "f": P["c"], "r": P["t"]}
    dark = {"l": P["c"], "f": P["t"], "r": P["td"]}

    def side(x, z, f):
        if v == 1:
            return face[f]
        if z == h - 1:
            return P["w"] if f != "r" else P["c"]
        if z == 0:
            return dark[f] if f != "r" else P["dp"]
        if joints and f == "f" and x % joints == 0:
            return dark[f]
        return face[f]
    return side


def stone_top(v, joints=16):
    def top(x, y):
        if v == 2 and joints and (x % joints == 0 or y % 8 == 0):
            return P["t"]
        return P["c"]
    return top


# ------------------------------------------------------------------------------------------------ parts
def plinth(st, v, x0, x1, back, h, cut, steps=None):
    """a stone platform with its whole top; steps (sx0, sx1) cut into the front: 2 px treads, 2 px risers"""
    m = chamfer(x0, x1, back, 0, cut)
    n = h // 2
    if steps:
        sx0, sx1 = steps
        m -= rect(sx0, sx1, -2 * n + 1, 0)
    st.block(m, 0, h, stone_top(v), stone(v, h))
    if steps:
        for i in range(n):
            z = 2 * (i + 1)
            st.block(rect(sx0, sx1, -2 * n + 1, -2 * i), 0, z,
                     lambda x, y: P["w"] if v == 2 else P["c"],
                     lambda x, zz, f, i=i: (P["t"] if zz < 2 * i + 1 or v == 1 else P["c"]) if v == 2 else P["t"])
        # cheek walls each side of the steps
        for cx in (sx0 - 3, sx1 + 1):
            st.block(rect(cx, cx + 2, -2 * n + 1, 0), 0, h + 1, lambda x, y: P["c"], stone(v, h + 1, 0))


def walls(st, v, mask, z0, z1, band=2):
    st.block(mask, z0, z1, P["bs"], brick(v, z1, band))


def hip(st, v, x0, x1, y0, y1, ze, rise, cut, ridge=None, eave=True):
    """a copper hipped roof over the plan x0..x1, y0..y1 (corners cut); `ridge`: half length of the ridge (default: so
    every slope is about as steep). Seen from the front: the front slope in full, both hips, a sliver of back slope"""
    cx, cy = (x0 + x1 + 1) / 2, (y0 + y1 + 1) / 2
    W, D = (x1 - x0 + 1) / 2, (y1 - y0 + 1) / 2
    r = max(0, W - D) if ridge is None else ridge

    def parts(x, y):
        X, Y = x + .5 - cx, y + .5 - cy
        f = abs(Y) / D
        s = max(0, (abs(X) - r) / (W - r)) if W > r else 1
        return X, Y, f, s

    def height(x, y):
        X, Y, f, s = parts(x, y)
        return ze + rise * (1 - min(1, max(f, s)))

    def colour(x, y, z):
        X, Y, f, s = parts(x, y)
        if v == 2 and abs(f - s) * D < 1.0 and max(f, s) < .97:   # the hips: a lit capping
            return P["gh"] if X < 0 else P["g"]
        if s > f:                                                 # the side slopes
            if X < 0:
                return P["gh"] if v == 1 or (y % 4) else P["g"]
            return P["gd"] if v == 1 or (y % 4) else P["n"]
        if Y < 0:                                                 # back slope, tilted away
            return P["gd"] if v == 2 else P["g"]
        if v == 1:
            return P["g"]
        if f > .9:
            return P["gd"]
        i = int(x) % 4
        return (P["gh"], P["g"], P["g"], P["gd"])[i]

    def edge(x, k):
        if not eave:
            return None
        if v == 1:
            return P["c"] if k == 1 else None
        return {1: P["w"], 2: P["t"], 3: P["dp"]}.get(k)
    st.surface(chamfer(x0, x1, y0, y1, cut), height, colour, edge)


def gable(st, v, cx, hw, yf, yb, zb, rise, tympanum=True, word=False):
    """a pediment: the triangle facing us at yf, its roof running back to yb"""
    def height(x, y):
        return zb + rise * max(0, 1 - abs(x + .5 - cx) / hw)

    def colour(x, y, z):
        if x + .5 < cx:
            return P["gh"] if v == 1 or y % 4 else P["g"]
        return P["g"] if v == 1 or y % 4 else P["gd"]
    st.surface(rect(int(cx - hw), int(cx + hw) - 1, yb, yf - 1), height, colour)
    for x in range(int(cx - hw), int(cx + hw)):
        top = int(height(x, yf))
        for z in range(zb, top + 1):
            edge = top - z
            if edge <= 1:
                c = (P["w"] if x + .5 < cx else P["c"]) if v == 2 else P["c"]
                if edge == 1 and v == 2:
                    c = P["t"]
            elif z <= zb + 1:
                c = P["c"] if v == 1 else (P["w"] if z == zb + 1 else P["t"])
            else:
                c = P["t"] if (tympanum and v == 2) else P["c"]
            st.dot(x, yf, z, c)


def letters(st, x, y, ztop, word, col):
    font = sign_letters()
    for ch in word:
        g = font[ch]
        for gy, line in enumerate(g):
            for gx, c in enumerate(line):
                if c == "#":
                    st.dot(x + gx, y, ztop - gy, col)
        x += len(g[0]) + 1
    return x


def word_width(word):
    font = sign_letters()
    return sum(len(font[ch][0]) + 1 for ch in word) - 1


def window(st, v, x0, yf, zb, w=10, h=18, arch=True, sill=True):
    """a tall window on a front at plane yf: foot at height zb. V1: frame and glass. V2: the glass set back (shadow
    along the top and left), a pale upper pane, a glint, a lit frame, a sill"""
    r = w // 2
    cx = (w - 1) / 2

    def inside(i, k):          # k counts down from the top
        if not arch or k >= r:
            return 0 <= i < w
        dy = r - k - .5
        return (i - cx) ** 2 + dy ** 2 <= (r + .1) ** 2
    for k in range(h):
        for i in range(w):
            if not inside(i, k):
                continue
            edge = not inside(i - 1, k) or not inside(i + 1, k) or not inside(i, k - 1) or k == h - 1
            z = zb + h - 1 - k
            if edge:
                lit = not inside(i - 1, k) or not inside(i, k - 1)
                c = P["c"] if v == 1 or lit else P["t"]
            elif v == 1:
                c = P["c"] if i == r or k == h // 2 else P["l"]
            else:
                if not inside(i - 2, k) or not inside(i, k - 2):
                    c = P["ld"]                             # the reveal's shadow
                elif i == r or k == h // 2 + 1:
                    c = P["c"]                              # mullion and transom
                elif k < h // 2 + 1:
                    c = P["lh"] if (i + k) % 7 not in (0, 1) or i > r else P["w"]
                else:
                    c = P["l"]
            st.dot(x0 + i, yf, z, c)
    if sill:
        for i in range(-1, w + 1):
            st.dot(x0 + i, yf + 1, zb, P["w"] if v == 2 else P["c"])
            if v == 2:
                st.dot(x0 + i, yf + 1, zb - 1, P["t"] if i < w else P["td"])


def doorway(st, v, cx, yf, zb, w=12, h=20):
    """the open door, one metatile: a dark opening under a round arch, a stone surround with a keystone"""
    x0 = int(cx - w / 2)
    r = w // 2
    for k in range(-2, h + 2):
        for i in range(-2, w + 2):
            X = i - (w - 1) / 2
            z = zb + h - 1 - k
            top = h - 1 - k                      # height above the sill, for the arch
            inner = abs(X) <= w / 2 - .5 and (k >= r or (X ** 2 + (r - k - .5) ** 2) <= r * r)
            outer = abs(X) <= w / 2 + 1.5 and (k >= r - 2 or (X ** 2 + (r - k + 1.5) ** 2) <= (r + 2) ** 2)
            if k > h - 1:
                continue
            if inner:
                c = P["n"]
                if v == 2 and (k == h - 1):
                    c = P["dp"]                  # the floor inside, lit a little
            elif outer:
                c = (P["w"] if X < 0 else P["t"]) if v == 2 else P["c"]
                if v == 2 and abs(X) < 1.5 and k < 0:
                    c = P["w"]                   # the keystone
            else:
                continue
            st.dot(x0 + i, yf, z, c)
        _ = top


def column(st, v, cx, y, z0, z1):
    prof = [5, 4] + [3] * (z1 - z0 - 5) + [4, 5, 5]
    cols = [P["c"], P["t"]] if v == 1 else [P["w"], P["c"], P["c"], P["t"], P["td"]]
    depth.turned(st, cx, y, prof, z0, cols, squash=.62)


def shade_front(a, ground, x0, x1, yf, z0, z1, dark):
    """darken a front between z0 and z1 at plane yf (under a porch), on the art itself"""
    for x in range(x0, x1 + 1):
        for z in range(z0, z1):
            sy = ground + yf - z
            if 0 <= sy < a.h and 0 <= x < a.w and a.px[sy][x] is not None:
                a.px[sy][x] = dark.get(a.px[sy][x], a.px[sy][x])


DARKER = {P["b"]: P["bs"], P["bh"]: P["b"], P["bs"]: P["dp"], P["c"]: P["t"], P["w"]: P["c"], P["t"]: P["td"],
          P["td"]: P["dp"], P["lh"]: P["l"], P["l"]: P["ld"], P["ld"]: P["n"], P["g"]: P["gd"], P["gh"]: P["g"]}
OUT_DARK = {P["b"]: P["bs"], P["bs"]: P["dp"], P["bh"]: P["b"], P["c"]: P["t"], P["w"]: P["t"], P["t"]: P["td"],
            P["g"]: P["gd"], P["gh"]: P["g"], P["gd"]: P["n"], P["l"]: P["ld"], P["lh"]: P["l"]}
OUT_LIT = {P["g"]: P["gh"], P["gd"]: P["g"], P["t"]: P["c"]}


# ------------------------------------------------------------------------------------------------ the four
def portico(v):
    W, H = SIZES["A"]
    a = Art(W * 16, H * 16)
    g = a.h - 1
    st = Stage(a, g)
    cx = W * 8
    plinth(st, v, 2, a.w - 3, -58, 6, 5, steps=(cx - 26, cx + 25))
    walls(st, v, chamfer(6, a.w - 7, -54, -14, 6), 6, 30)
    for wx in (14, 34, a.w - 24, a.w - 44):
        window(st, v, wx, -14, 10, 10, 16)
    hip(st, v, 3, a.w - 4, -64, -10, 30, 22, 8)
    # the portico: four columns on the platform, an entablature with the name, a pediment
    if v == 2:
        shade_front(a, g, cx - 34, cx + 33, -14, 6, 30, DARKER)
    doorway(st, v, cx, -14, 6, 12, 18)
    for dx in (-27, -11, 11, 27):
        column(st, v, cx + dx - .5, -7, 6, 28)
    st.block(rect(cx - 35, cx + 34, -16, -4), 28, 36, P["c"], stone(v, 8, 0))
    ww = word_width(WORD)
    letters(st, cx - ww // 2, -4, 35 - 0, WORD, P["td"] if v == 2 else P["t"])
    gable(st, v, cx, 37, -4, -26, 36, 13)
    if v == 2:
        depth.sel_out(a, OUT_DARK, OUT_LIT)
    return a.image()


def dome(v):
    W, H = SIZES["B"]
    a = Art(W * 16, H * 16)
    g = a.h - 1
    st = Stage(a, g)
    cx = W * 8
    plinth(st, v, 2, a.w - 3, -60, 6, 5, steps=(cx - 18, cx + 17))
    # the wings
    walls(st, v, chamfer(6, a.w - 7, -54, -12, 6), 6, 24)
    for wx in (14, 32, 50, a.w - 24, a.w - 42, a.w - 60):
        window(st, v, wx, -12, 9, 10, 12)
    hip(st, v, 3, a.w - 4, -58, -8, 24, 12, 8)
    # the drum and dome, set back over the middle
    R = 25
    dy = -32

    def drum_paint(x, y, z, i):
        if v == 1:
            if y > dy and z in range(40, 50) and (int(x - cx) + 100) % 14 in range(4, 10):
                return P["l"]
            return None
        X = x + .5 - cx
        if y > dy and 40 <= z < 50 and (int(X) + 100) % 14 in range(4, 10):
            return P["ld"] if (int(X) + 100) % 14 == 4 or z == 49 else (P["lh"] if z > 45 else P["l"])
        if z == 52 or z == 34:
            return None
        if z % 4 == 3:
            return P["bs"] if i < 3 else P["dp"]
        return None
    depth.turned(st, cx, dy, [R] * 18, 34, [P["bh"], P["b"], P["b"], P["bs"]] if v == 2 else [P["b"]],
                 paint=drum_paint)
    depth.turned(st, cx, dy, [R + 2, R + 2], 52, [P["w"], P["c"], P["c"], P["t"]] if v == 2 else [P["c"]])
    prof = [int(round((R - 1) * (1 - (k / 17) ** 2) ** .5)) + 1 for k in range(17)]

    def ribs(x, y, z, i):
        if v == 2 and y > dy and (int(x - cx) + 100) % 9 == 0 and i > 0:
            return P["gd"] if i > 2 else P["g"]
        return None
    depth.turned(st, cx, dy, prof, 54, [P["gh"], P["gh"], P["g"], P["g"], P["gd"]] if v == 2 else [P["g"]],
                 paint=ribs)
    depth.turned(st, cx, dy, [4, 4, 4, 3, 2, 1], 71, [P["w"], P["c"], P["t"]] if v == 2 else [P["c"]])
    # the porch: a gabled front on the platform
    walls(st, v, chamfer(cx - 22, cx + 21, -40, -8, 3), 6, 30)
    doorway(st, v, cx, -8, 6, 12, 18)
    st.block(rect(cx - 24, cx + 23, -42, -6), 30, 34, P["c"], stone(v, 4, 0))
    ww = word_width(WORD)
    gable(st, v, cx, 25, -6, -30, 34, 11)
    letters(st, cx - ww // 2, -6, 33 + 9, WORD, P["td"] if v == 2 else P["t"])
    if v == 2:
        depth.sel_out(a, OUT_DARK, OUT_LIT)
    return a.image()


def pavilions(v):
    W, H = SIZES["C"]
    a = Art(W * 16, H * 16)
    g = a.h - 1
    st = Stage(a, g)
    cx = W * 8
    plinth(st, v, 2, a.w - 3, -62, 4, 4, steps=(cx - 14, cx + 13))
    # the long hall between the pavilions
    walls(st, v, chamfer(40, a.w - 41, -56, -16, 3), 4, 30)
    for wx in (52, 68, a.w - 62, a.w - 78):
        window(st, v, wx, -16, 7, 10, 19)
    hip(st, v, 36, a.w - 37, -62, -12, 30, 18, 6)
    # the pavilions: taller, set forward, a pyramid roof each
    for px0 in (4, a.w - 53):
        walls(st, v, chamfer(px0, px0 + 48, -54, -4, 5), 4, 38)
        # a stone band at the first floor, quoins in V2
        st.block({(x, y) for x, y in chamfer(px0, px0 + 48, -54, -4, 5)}, 20, 22, P["c"], stone(v, 2, 0))
        window(st, v, px0 + 19, -4, 6, 11, 12)
        window(st, v, px0 + 19, -4, 24, 11, 12, arch=True)
        hip(st, v, px0 - 3, px0 + 51, -58, 0, 38, 20, 8, ridge=0)
        depth.turned(st, px0 + 24, -29, [3, 3, 2, 2, 1], 58, [P["w"], P["c"], P["t"]] if v == 2 else [P["c"]])
    # the porch in the middle: a round-arched door under a parapet with the name
    walls(st, v, chamfer(cx - 18, cx + 17, -30, -8, 2), 4, 28)
    doorway(st, v, cx, -8, 4, 12, 20)
    st.block(rect(cx - 20, cx + 19, -32, -6), 28, 32, P["c"], stone(v, 4, 0))
    ww = word_width(WORD)
    gable(st, v, cx, 22, -6, -30, 32, 12)
    letters(st, cx - ww // 2, -6, 32 + 9, WORD, P["td"] if v == 2 else P["t"])
    if v == 2:
        depth.sel_out(a, OUT_DARK, OUT_LIT)
    return a.image()


def clock(v):
    W, H = SIZES["D"]
    a = Art(W * 16, H * 16)
    g = a.h - 1
    st = Stage(a, g)
    cx = W * 8
    plinth(st, v, 2, a.w - 3, -54, 6, 5, steps=(cx - 18, cx + 17))
    walls(st, v, chamfer(6, a.w - 7, -48, -10, 6), 6, 26)
    for wx in (14, 32, a.w - 24, a.w - 42):
        window(st, v, wx, -10, 10, 10, 13)
    hip(st, v, 3, a.w - 4, -54, -6, 26, 13, 8)
    # the tower
    tw = chamfer(cx - 22, cx + 21, -40, -6, 4)
    walls(st, v, tw, 6, 70, band=0)
    for z0 in (28, 68):
        st.block(chamfer(cx - 24, cx + 23, -42, -4, 4), z0, z0 + 3, P["c"], stone(v, 3, 0))
    doorway(st, v, cx, -6, 6, 12, 18)
    window(st, v, cx - 5, -6, 33, 10, 12)
    # the clock face
    cz = 57
    for i in range(-8, 9):
        for k in range(-8, 9):
            d = (i * i + k * k) ** .5
            if d > 8.4:
                continue
            if d > 6.8:
                c = (P["w"] if i < 0 or k > 0 else P["t"]) if v == 2 else P["c"]
            else:
                c = P["w"]
                if v == 2 and d > 5.6 and (i * k == 0 or abs(i) == abs(k)):
                    c = P["n"]
                if v == 2 and ((i == 0 and 0 <= k <= 5) or (k == 0 and 0 <= i <= 4)):
                    c = P["n"]
                if v == 1 and ((i == 0 and 0 <= k <= 4) or (k == 0 and 0 <= i <= 3)):
                    c = P["n"]
            st.dot(cx - 1 + i, -6, cz + k, c)
    # the cupola: a stone deck, an octagon of copper, a lantern
    hip(st, v, cx - 25, cx + 24, -44, -2, 71, 11, 10, ridge=0)
    depth.turned(st, cx - .5, -23, [4, 4, 3, 2, 1], 82, [P["w"], P["c"], P["t"], P["td"]] if v == 2
                 else [P["c"]])
    if v == 2:
        depth.sel_out(a, OUT_DARK, OUT_LIT)
    return a.image()


BUILD = dict(A=portico, B=dome, C=pavilions, D=clock)


def build(kind, v=2):
    return BUILD[kind](v)
