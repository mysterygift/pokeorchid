"""The Power Plant's new outdoor pieces. v1 = first pass (flat front elevations), v2 = second pass: solids built from their footprint
(tile_depth.Stage), full tops, light from the top left, outlines in the piece's own ramp. Colours: General's palettes 1, 4 and 5 only,
the ones the approved turbines use."""
import math, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "tile_depth"))
import depth
from PIL import Image

WHITE, PALE, MIST, HAZE = (255, 255, 255), (222, 230, 238), (189, 205, 230), (156, 180, 222)
GREY, SLATE, STEEL, NAVY = (131, 131, 139), (98, 98, 123), (65, 74, 106), (41, 49, 90)
SKY, SKY_D = (115, 189, 246), (98, 172, 238)
PEACH, CORAL, BRICK, RED = (255, 189, 131), (238, 148, 115), (222, 106, 98), (205, 65, 82)
YEL, YEL_D, INK = (248, 208, 48), (200, 144, 24), (40, 40, 48)
GRASS_SH = (65, 180, 131)
LIT = {WHITE: HAZE, PALE: HAZE, MIST: GREY, HAZE: GREY, GREY: SLATE, SLATE: STEEL, CORAL: BRICK, BRICK: RED, RED: RED, YEL: YEL_D, PEACH: CORAL, SKY: SLATE, SKY_D: SLATE}
DEEP = {WHITE: SLATE, PALE: SLATE, MIST: SLATE, HAZE: STEEL, GREY: STEEL, SLATE: NAVY, STEEL: NAVY, CORAL: RED, BRICK: RED, RED: RED, YEL: YEL_D, YEL_D: INK, PEACH: RED, SKY: STEEL, SKY_D: STEEL}


class Art:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = [[None] * w for _ in range(h)]
        self.shadow = set()

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)

    def image(self):
        im = Image.new("RGBA", (self.w, self.h), (0, 0, 0, 0))
        for y in range(self.h):
            for x in range(self.w):
                if self.px[y][x]:
                    im.putpixel((x, y), self.px[y][x][:3] + (255,))
        return im

    def rows(self, x, y, rows, key):
        for j, r in enumerate(rows.split()):
            for i, ch in enumerate(r):
                if ch != ".":
                    self.put(x + i, y + j, key[ch])


def outline(a, foot=None):
    """a ring outside the piece, coloured from what it goes round: soft on the lit top and left, deep on the right and below"""
    ring = {}
    for y in range(a.h):
        for x in range(a.w):
            c = a.px[y][x]
            if c:
                for i, j, d in ((-1, 0, 0), (0, -1, 0), (1, 0, 1), (0, 1, 1)):
                    if 0 <= x + i < a.w and 0 <= y + j < a.h and a.px[y + j][x + i] is None and ring.get((x + i, y + j), (0, -1))[1] < d:
                        ring[x + i, y + j] = c, d
    for (x, y), (c, d) in ring.items():
        a.px[y][x] = (DEEP if d else LIT).get(c, c)
    return a


def ink(a, warm=False):
    """third pass, matched to vanilla's machines (the owner's pick, 17 December 2026): the edge is slate, a step softer along the top and left.
    warm: slate all round, but red pieces keep a red edge. It changes colours only, never the shape"""
    full = {(x, y) for y in range(a.h) for x in range(a.w) if a.px[y][x]}
    for x, y in full:
        east, west = (x + 1, y) not in full or (x, y + 1) not in full, (x - 1, y) not in full or (x, y - 1) not in full
        if warm and (east or west): a.px[y][x] = RED if a.px[y][x][0] > a.px[y][x][2] + 60 else STEEL
        elif east: a.px[y][x] = STEEL
        elif west: a.px[y][x] = SLATE
    return a


DARK = {STEEL: (32, 32, 48), SLATE: (41, 49, 90)}                       # B1F: slate is its floor's own colour


def ink_out(a, open_="", low=False, skip=lambda x, y: False):
    """the edge a piece shows to the outside (not its mesh or gaps) goes to slate; red parts keep a red edge. open_: sides where it joins the next one"""
    at = lambda x, y: 0 <= x < a.w and 0 <= y < a.h and a.px[y][x]
    out = {(x, y) for x in range(-1, a.w + 1) for y in range(-1, a.h + 1) if not (0 <= x < a.w and 0 <= y < a.h)}; todo = list(out)
    while todo:
        x, y = todo.pop()
        for q in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= q[0] < a.w and 0 <= q[1] < a.h and q not in out and not at(*q): out.add(q); todo.append(q)
    side = {"n": lambda x, y: y < 0, "s": lambda x, y: y >= a.h, "w": lambda x, y: x < 0, "e": lambda x, y: x >= a.w}
    edge = [(x, y) for y in range(a.h) for x in range(a.w) if at(x, y) and any(q in out and not any(side[s](*q) for s in open_) for q in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))]
    for x, y in edge:
        if not skip(x, y): a.px[y][x] = RED if a.px[y][x][0] > a.px[y][x][2] + 60 else DARK[STEEL] if low else STEEL
    return a


def lamp(a):
    """the bulb on top keeps its colour: the rows above the case"""
    top = min(y for y in range(a.h) if sum(1 for c in a.px[y] if c) > 4); return lambda x, y: y < top


def ovalmask(cx, cy, r, sq=.62):
    return {(x, y) for x in range(int(cx - r - 2), int(cx + r + 3)) for y in range(int(cy - r - 2), int(cy + r + 3))
            if ((x + .5 - cx) / r) ** 2 + ((y + .5 - cy) / (r * sq)) ** 2 <= 1}


# ------------------------------------------------------------------ storage tank, 4 x 5 cells, base 4 x 3
def tank_v1():
    a = Art(64, 80)
    a.rect(4, 20, 59, 75, PALE); a.rect(44, 20, 59, 75, MIST); a.rect(4, 40, 59, 47, SKY_D)
    a.rect(4, 16, 59, 20, WHITE)
    a.rect(28, 22, 34, 75, GREY)
    for y in range(24, 75, 4): a.rect(29, y, 33, y, WHITE)
    for x0, x1, y in ((4, 59, 15), (4, 59, 76)): a.rect(x0, y, x1, y, NAVY)
    a.rect(3, 16, 3, 75, NAVY); a.rect(60, 16, 60, 75, NAVY)
    return a


def tank_v2(band=(SKY, SKY_D), third=True):
    a = Art(64, 80); st = depth.Stage(a, 0)
    cx, cy, R, H = 32, 58, 28, 34
    ramp = [WHITE, PALE, PALE, MIST, HAZE]
    def wall(x, z):
        u = (x + .5 - cx) / R
        i = 0 if u < -.72 else 1 if u < .28 else 3 if u < .74 else 4
        c = ramp[i]
        if 20 <= z <= 25: c = band[0] if u < .28 else band[1]
        if z in (19, 26): c = {WHITE: MIST, PALE: MIST, MIST: HAZE, HAZE: GREY}[c]
        if z == 11 or z == 31: c = {WHITE: PALE, PALE: MIST, MIST: HAZE, HAZE: GREY}.get(c, c)          # the plates' seams
        if x in (12, 33, 47) and (z < 11 or 26 < z < 31) or x in (25, 41, 54) and 11 < z < 19: c = {WHITE: PALE, PALE: MIST, MIST: HAZE, HAZE: GREY}.get(c, c)
        if z < 3: c = {WHITE: MIST, PALE: HAZE, MIST: GREY, HAZE: SLATE}.get(c, c)
        if z == 1 and x % 5 == 2: c = {MIST: GREY, HAZE: SLATE, GREY: STEEL, SLATE: STEEL}.get(c, c)    # bolts round the foot
        return c
    base = ovalmask(cx, cy, R)
    st.block(base, 0, H, MIST, lambda x, z, f: wall(x, z))
    # rim, then the lid a step in and lower, its whole oval seen
    lid, inner, hatch = ovalmask(cx, cy, R - 3), ovalmask(cx, cy, R - 4), ovalmask(cx + 9, cy + 2, 6)
    for x, y in base:
        st.dot(x, y, H, WHITE if y < cy + 4 and x < cx + 18 else PALE)
    for x, y in lid:
        st.dot(x, y, H, GREY if (x, y - 1) not in lid or (x - 1, y) not in lid and y < cy else PALE if x + y * 1.4 < cx + cy * 1.4 + 14 else MIST)
    for x, y in hatch:
        st.dot(x, y, H + 2, HAZE if (x + 1, y) not in hatch else WHITE if y < cy + 1 else PALE)
    for x in {x for x, _ in hatch}:
        y = max(q for p, q in hatch if p == x)
        for z in (H, H + 1): st.dot(x, y, z, GREY)
    for x in range(39, 47):                                                                             # the outlet, with its flange
        for z in range(4, 12):
            d = math.hypot(x - 42.5, z - 7.5)
            if d < 4.2:
                y = max(q for p, q in base if p == x) + 1
                st.dot(x, y, z, STEEL if d < 1.6 else GREY if d < 2.6 else (PALE if x + (12 - z) < 46 else HAZE) if d < 3.6 else SLATE)
    # ladder on the front, following the curve
    for z in range(1, H + 3):
        for x in range(18, 24):
            y = max(q for p, q in base if p == x) + 1
            if x in (18, 23): st.dot(x, y, z, SLATE)
            elif z % 4 == 1: st.dot(x, y, z, GREY)
    outline(a)
    if third: ink(a)
    a.shadow = {(x + 4, y + 3) for x, y in base} | {(x + 2, y + 2) for x, y in base}
    return a


# ------------------------------------------------------------------ pipes: 16 x 16, colour = lit .. dark
PIPE = [WHITE, PALE, MIST, HAZE, SLATE]
HOT = [PEACH, CORAL, BRICK, RED, RED]


def pipe_v1(kind, cols=PIPE):
    a = Art(16, 16)
    if kind == "h": a.rect(0, 5, 15, 10, cols[1]); a.rect(0, 4, 15, 4, NAVY); a.rect(0, 11, 15, 11, NAVY)
    if kind == "v": a.rect(5, 0, 10, 15, cols[1]); a.rect(4, 0, 4, 15, NAVY); a.rect(11, 0, 11, 15, NAVY)
    return a


def pipe_v2(kind, cols=PIPE, foot=False, valve=False, collar=False, third=False):
    """h, v, and elbows named by the two sides they join (es, ws, en, wn). The pipe lies on saddles 3 px off the ground"""
    a = Art(16, 16)
    dk = DEEP[cols[3]] if cols is PIPE else (131, 40, 60)
    dk = STEEL if cols is PIPE else RED
    hp = [cols[0], cols[1], cols[1], cols[2], cols[3], cols[4]]             # a level pipe: rows top to bottom
    vp = [cols[1], cols[0], cols[1], cols[1], cols[2], cols[3]]             # going away from you: columns left to right
    def hor(x0, x1):
        for x in range(x0, x1 + 1):
            a.put(x, 3, LIT[cols[2]] if cols is PIPE else RED)
            for k, c in enumerate(hp): a.put(x, 4 + k, c)
            a.put(x, 10, dk)
            a.shadow |= {(x, 11), (x, 12), (x, 13)}
    def ver(y0, y1):
        for y in range(y0, y1 + 1):
            a.put(4, y, LIT[cols[2]] if cols is PIPE else RED)
            for k, c in enumerate(vp): a.put(5 + k, y, c)
            a.put(11, y, dk)
            a.shadow |= {(12, y), (13, y)}
    if kind == "h": hor(0, 15)
    elif kind == "v": ver(0, 15)
    else:
        # quarter bend: distance from the corner the two sides share
        ox = 16 if "e" in kind else -1; oy = 16 if "s" in kind else -1
        for y in range(16):
            for x in range(16):
                d = math.hypot(x - ox + (.5 if ox < 0 else -.5) * 0, (y - oy))
                t = d - (5.2 if True else 0)
                if 0 <= t < 8:
                    lit = {"es": 7 - t, "ws": 7 - t, "en": t, "wn": t}[kind]   # which rim faces the light
                    k = int(lit if "s" in kind else lit)
                    c = [LIT[cols[2]] if cols is PIPE else RED, cols[0], cols[1], cols[1], cols[2], cols[3], cols[4], dk][max(0, min(7, int(k)))]
                    a.put(x, y, c)
        a.shadow |= {(x + 2, y + 2) for y in range(14) for x in range(14) if a.px[y][x]}
    if collar:
        if kind == "h":
            for x in (6, 7, 8): 
                a.put(x, 2, GREY)
                for k, c in enumerate([PALE, MIST, MIST, HAZE, GREY, SLATE]): a.put(x, 3 + k + (k > 3), c)
                a.put(x, 10, SLATE); a.put(x, 11, NAVY)
        else:
            for y in (6, 7, 8):
                for k, c in enumerate([GREY, PALE, PALE, MIST, MIST, HAZE, GREY, SLATE, NAVY]): a.put(4 + k - (k == 0), y, c)
    if foot:
        if kind == "h":
            for x in (3, 4, 11, 12): a.put(x, 11, SLATE); a.put(x, 12, NAVY)
        else:
            for x in (3, 12): a.put(x, 8, SLATE); a.put(x, 9, NAVY)
    if valve:
        a.rows(3, 0, "..rrrrr.. .rppppcr. rp.www.cr rp.wgw.cr rc.ggg.br .rccccbr. ..rrrrr..".replace(" ", " "), {"r": RED, "p": PEACH, "c": CORAL, "b": BRICK, "w": PALE, "g": GREY})
    if third: ink_out(a, {"h": "ew", "v": "ns"}.get(kind, kind))
    return a


# ------------------------------------------------------------------ transformer, 3 x 4 cells, base 3 x 2
def transformer_v1():
    a = Art(48, 64)
    a.rect(4, 24, 43, 59, HAZE)
    for x in range(8, 42, 5): a.rect(x, 30, x + 1, 56, SLATE)
    for x in (11, 23, 35): a.rect(x - 2, 8, x + 1, 23, WHITE)
    a.rect(3, 24, 3, 60, NAVY); a.rect(44, 24, 44, 60, NAVY); a.rect(3, 23, 44, 23, NAVY); a.rect(3, 60, 44, 60, NAVY)
    return a


def transformer_v2(blown=False, third=True):
    a = Art(48, 64); st = depth.Stage(a, 0)
    top, f = (SLATE, STEEL) if blown else (MIST, PALE)
    body = depth.chamfer(5, 42, 36, 57, 5)
    def side(x, z, face):
        if z < 2: return STEEL
        if face == "l": return GREY if blown else PALE
        if face == "r": return STEEL if blown else GREY
        fin = (x - 9) % 5
        if z > 19 or z < 4: return SLATE if blown else HAZE
        return (STEEL if fin < 2 else GREY if fin == 2 else SLATE) if blown else (SLATE if fin == 4 else PALE if fin == 0 else HAZE if fin < 3 else GREY)
    st.block(body, 0, 23, lambda x, y: (SLATE if blown else MIST if y > 38 and x < 38 else HAZE), side)
    for x, y in depth.chamfer(8, 39, 39, 53, 4):                       # the lid's raised panel
        st.dot(x, y, 24, STEEL if blown and (x * 7 + y * 5) % 11 < 4 else SLATE if blown else PALE)
    if not blown:
        for x in range(12, 37, 6): st.dot(x, 56, 23, GREY)                # bolts along the lid, lugs at its corners
        for x in (7, 8, 39, 40): st.dot(x, 47, 24, SLATE); st.dot(x, 47, 25, GREY)
        for x, z in ((34, 15), (35, 15), (33, 14), (36, 14), (33, 13), (36, 13), (34, 12), (35, 12)): st.dot(x, 59, z, SLATE)
        for x, z, c in ((34, 14, WHITE), (35, 14, WHITE), (34, 13, WHITE), (35, 13, RED)): st.dot(x, 59, z, c)
    for n, cx in enumerate((14, 24, 34)):                              # bushings: stacked discs
        if blown and n == 1: continue
        prof = []
        for k in range(17 if not (blown and n == 2) else 8): prof.append(4.2 if k % 4 < 2 else 2.8)
        prof += [1.6, 1.6, 1.6]
        depth.turned(st, cx, 45, prof, 24, [PEACH, CORAL, BRICK, RED] if not blown else [GREY, SLATE, STEEL, STEEL],
                     paint=lambda x, y, z, i, b=blown: (STEEL if b else RED) if (z - 24) % 4 == 3 and z < 41 else None)
    if not blown:
        for y, r in enumerate(("yyyyyyy", "yykkyyy", "ykkyyyy", "ykkkkyy", "yyykkyy", "yykkyyy", "yykyyyy")):
            for x, ch in enumerate(r): st.dot(21 + x, 60, 15 - y, {"y": YEL, "k": INK}[ch])
    else:
        for x, y in ovalmask(24, 46, 8):
            st.dot(x, y, 25, INK if ((x - 24) / 6) ** 2 + ((y - 46) / 3.6) ** 2 < 1 else STEEL)
    outline(a)
    if third and not blown: ink(a, warm=True)
    a.shadow = {(x + 4, y + 3) for x, y in body} | {(x + 2, y + 2) for x, y in body}
    return a


FLAME = ["....r...", "...rr...", "..rcr.r.", "..rccrr.", ".rrcpcr.", ".rcpycr.", "rrcyypcr", "rcpyyycr", "rcyywycr", "rcpywypr", ".rcyyyr.", "..rrrr.."]


def flame(big=1, flip=False):
    a = Art(8, 12)
    for y, r in enumerate(FLAME):
        for x, ch in enumerate(r[::-1] if flip else r):
            if ch != ".": a.put(x, y, {"r": RED, "c": CORAL, "p": PEACH, "y": YEL, "w": WHITE}[ch])
    return a


# ------------------------------------------------------------------ the narrow beam (one cell), and its end plate
def beam_v1(kind):
    a = Art(16, 16)
    if kind == "h": a.rect(0, 6, 15, 10, HAZE); a.rect(0, 5, 15, 5, NAVY); a.rect(0, 11, 15, 11, NAVY)
    else: a.rect(5, 0, 10, 15, HAZE); a.rect(4, 0, 4, 15, NAVY); a.rect(11, 0, 11, 15, NAVY)
    return a


def beam_v2(kind, post=False, end=None):
    """an I-beam: the top flange you walk on (6 px), its front edge, the web in shade and the bottom flange. Yellow paint every cell. The walkway
    sits under the player's soles (rows 13 and 14, columns 4 to 11; the owner picked it from mockups/beam_height.png), so "h" hangs 3 px into the cell below"""
    if kind == "h":
        rows = [GREY, PALE, MIST, MIST, MIST, HAZE, GREY, STEEL, SLATE, NAVY]; a = Art(16, 29 if post else 19)
        for x in range(16):
            for k, c in enumerate(rows): a.put(x, 9 + k, c)
        for x in (7, 8):
            for y in (10, 11, 12, 13): a.put(x, y, YEL)
            a.put(x, 14, YEL_D)
        for x in (2, 13): a.put(x, 11, GREY); a.put(x, 13, GREY)              # rivets
        for x in (0, 15): a.put(x, 16, SLATE)                               # web stiffener
        a.shadow = {(x, y) for x in range(16) for y in (19, 20)}
        if post:
            for y in range(18, 29):
                for x, c in ((6, GREY), (7, MIST), (8, HAZE), (9, SLATE)): a.put(x, y, c)
            a.rect(5, 26, 10, 26, SLATE); a.rect(5, 27, 10, 27, NAVY); a.rect(6, 28, 9, 28, NAVY)
    else:
        a = Art(16, 16)
        for y in range(16):
            for k, c in enumerate([GREY, PALE, MIST, MIST, MIST, MIST, HAZE, SLATE]): a.put(4 + k, y, c)
        for y in (7, 8):
            for x in range(5, 11): a.put(x, y, YEL if x < 10 else YEL_D)
        for y in (2, 13): a.put(6, y, GREY); a.put(9, y, GREY)
        a.shadow = {(x, y) for x in (12, 13, 14) for y in range(16)}
    return a


# ------------------------------------------------------------------ the power gate: two posts with lamps, a sliding mesh. across = opening runs left to right (2 cells) or away from you (2 cells)
def gate_v2(across=True, is_open=False, third=False):
    lamp = ((168, 240, 120), (64, 168, 72)) if is_open else (BRICK, RED)
    lamp = (SKY, SKY_D) if is_open else (BRICK, RED)
    if across:
        a = Art(64, 32); st = depth.Stage(a, 0)
        for cx in (8, 55):
            st.block(depth.chamfer(cx - 4, cx + 4, 20, 27, 2), 0, 17, MIST, lambda x, z, f, cx=cx: (YEL if (x - cx + z) % 8 < 4 else INK) if 3 < z < 13 and f == "f" else PALE if f == "l" else GREY if f == "r" else HAZE)
            for x in range(cx - 1, cx + 2):
                for y in range(22, 25): st.dot(x, y, 19, lamp[0] if x < cx + 1 else lamp[1])
                st.dot(x, 25, 18, lamp[1])
        x0, x1 = (13, 50) if not is_open else (44, 50)
        for x in range(x0, x1 + 1):
            for z in range(1, 15):
                edge = z in (1, 2, 13, 14) or x in (x0, x1) or (x - x0) % 12 == 0
                c = (WHITE if z == 14 else HAZE if z in (2, 13) else GREY) if edge else SLATE if (x + z) % 4 == 0 or (x - z) % 4 == 0 else None
                st.dot(x, 24, z, c)
    else:
        a = Art(16, 64); st = depth.Stage(a, 0)
        for cy in (14, 60):
            st.block(depth.chamfer(3, 11, cy - 7, cy, 2), 0, 12, MIST, lambda x, z, f: (YEL if (x + z) % 8 < 4 else INK) if 2 < z < 9 and f == "f" else PALE if f == "l" else GREY if f == "r" else HAZE)
            for x in range(6, 9):
                for y in range(cy - 5, cy - 2): st.dot(x, y, 14, lamp[0] if x < 8 else lamp[1])
                st.dot(x, cy - 2, 13, lamp[1])
        if not is_open:
            for y in range(15, 54):
                for x, c in ((6, GREY), (7, WHITE), (8, HAZE), (9, SLATE)): st.dot(x, y, 9, c)
                if y % 12 == 3:
                    for z in range(9): st.dot(7, y, z, SLATE); st.dot(8, y, z, STEEL)
    outline(a)
    if third: ink_out(a)
    return a


# ------------------------------------------------------------------ the switchboard that feeds a gate (1 x 2, base 1 x 1)
def panel_v2(state=0, third=False):
    """state 0 off (red), 1 on (blue)"""
    a = Art(16, 32); st = depth.Stage(a, 0)
    st.block(depth.chamfer(2, 13, 21, 28, 2), 0, 18, MIST, lambda x, z, f: STEEL if z < 2 else PALE if f == "l" else GREY if f == "r" else HAZE)
    for x in range(4, 12):
        for z in range(8, 16): st.dot(x, 29, z, STEEL if x in (4, 11) or z in (8, 15) else NAVY)
    col = (SKY, WHITE) if state else (RED, CORAL)
    for x, z in ((8, 14), (7, 13), (6, 12), (7, 12), (8, 12), (9, 12), (8, 11), (7, 10), (6, 9)): st.dot(x, 29, z, col[0])
    st.dot(8, 14, 13, col[1])
    for x in (5, 6): st.dot(x, 29, 5, YEL if state else SLATE)
    for x in (9, 10): st.dot(x, 29, 5, SLATE if state else BRICK)
    outline(a)
    if third: ink_out(a, skip=lamp(a))                                    # the Station, the Hall and the yard have it; B1F is still to come
    a.shadow = {(x + 3, y + 2) for x, y in depth.chamfer(2, 13, 21, 28, 2)}
    return a


def gate_v1():
    """first pass: a flat striped bar between two posts, seen dead from the front"""
    a = Art(64, 26)
    for x in (2, 54): a.rect(x, 4, x + 7, 24, HAZE); a.rect(x, 4, x + 7, 5, STEEL)
    for x in range(10, 54):
        for y in range(11, 17): a.put(x, y, YEL if (x // 4) % 2 else STEEL)
    return a


def panel_v1():
    """first pass: the front of a box and nothing else"""
    a = Art(16, 26); a.rect(2, 6, 13, 24, MIST); a.rect(4, 9, 11, 15, STEEL); a.rect(5, 18, 7, 19, RED if "RED" in globals() else YEL)
    return a


def sheet(path):
    import ppkit as kit
    ground = kit.tile_img("ChanguAirport", 577), kit.tile_img("TosaPort", 1), kit.tile_img("TosaPort", 368)
    def on(a, g, pad=0):
        im = Image.new("RGB", (a.w + 16, a.h + 8))
        for y in range(0, im.height, 16):
            for x in range(0, im.width, 16): im.paste(ground[g], (x, y))
        lay(im, a, 4, 4)
        return im
    items = [("tank", tank_v1(), tank_v2(), 0), ("transformer", transformer_v1(), transformer_v2(), 0)]
    W = 1010; out = Image.new("RGB", (W, 560), (34, 38, 46))
    from PIL import ImageDraw
    d = ImageDraw.Draw(out); x = 8
    strip = lambda f, kinds: [f(k) for k in kinds]
    d.text((8, 2), "FIRST PASS", fill=(255, 255, 255)); d.text((8, 282), "SECOND PASS: built from the footprint, full tops, lit from the top left", fill=(255, 255, 255))
    for n, v1, v2, g in items:
        for y, v in ((14, v1), (294, v2)):
            im = on(v, g).resize(((v.w + 16) * 3, (v.h + 8) * 3), 0); out.paste(im, (x, y))
        x += im.width + 8
    def row(pieces, g, y, x):
        n = max(p.h for _, _, p in pieces) ; w = max(q + p.w for q, _, p in pieces) + 8
        im = Image.new("RGB", (w, 80))
        for yy in range(0, 80, 16):
            for xx in range(0, w, 16): im.paste(ground[g], (xx, yy))
        for q, r, p in pieces: lay(im, p, q + 4, r)
        out.paste(im.resize((w * 3, 240), 0), (x, y))
    row([(0, 16, pipe_v1("h")), (16, 16, pipe_v1("h")), (32, 16, pipe_v1("h")), (48, 32, pipe_v1("v")), (48, 48, pipe_v1("v")), (0, 48, beam_v1("h")), (16, 48, beam_v1("h")), (32, 48, beam_v1("h"))], 2, 14, x)
    row([(0, 4, pipe_v2("h", collar=True)), (16, 4, pipe_v2("h", foot=True)), (32, 4, pipe_v2("h")), (48, 4, pipe_v2("ws")), (48, 20, pipe_v2("v", collar=True)), (48, 36, pipe_v2("v")), (48, 52, pipe_v2("v", valve=True)), (0, 40, beam_v2("h")), (16, 40, beam_v2("h", post=True)), (32, 40, beam_v2("h"))], 2, 294, x)
    x += 240
    row([(0, 16, gate_v1())], 0, 14, x); row([(0, 4, gate_v2()), (0, 40, gate_v2(is_open=True))], 0, 294, x); x += 224
    row([(0, 30, panel_v1())], 0, 14, x); row([(0, 8, panel_v2(0)), (0, 44, panel_v2(1))], 0, 294, x)
    out.save(path)


def lay(im, a, x, y, shade=None):
    """draw a piece on a picture: its shadow drops the ground one step, then the piece"""
    px = im.load()
    for i, j in a.shadow:
        if 0 <= x + i < im.width and 0 <= y + j < im.height and not (0 <= i < a.w and 0 <= j < a.h and a.px[j][i]):
            c = px[x + i, y + j][:3]
            px[x + i, y + j] = SHADE.get(c, c)
    for j in range(a.h):
        for i in range(a.w):
            if a.px[j][i] and 0 <= x + i < im.width and 0 <= y + j < im.height:
                px[x + i, y + j] = a.px[j][i]


SHADE = {}


def learn(base, dark):
    SHADE[base] = dark


# ground colours and the same ground in shade, all from the palettes the ground already uses
for b, d in (((115, 197, 164), (65, 180, 131)), ((164, 213, 197), (65, 180, 131)), ((123, 131, 156), (98, 98, 123)), ((98, 98, 123), (65, 74, 106)),
             ((82, 106, 213), (57, 82, 156)), ((106, 131, 213), (65, 90, 189)), ((139, 164, 222), (82, 106, 213)), ((65, 90, 189), (57, 82, 156)), ((205, 205, 222), (197, 180, 222)), ((230, 230, 238), (205, 205, 222)), ((222, 213, 238), (197, 180, 222)), ((197, 180, 222), (164, 156, 164))):
    learn(b, d)

if __name__ == "__main__":
    sheet(sys.argv[1])
