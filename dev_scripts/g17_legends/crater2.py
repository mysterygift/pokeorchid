"""G17, second pass (26 December, the owner's request: "make the crater look more dramatic"). Read only: draws the mockups.

The first crater was a plain sandy room with a 2 x 2 rock at the south end. This one is an impact:

  - the meteorite is bigger (3 x 3 squares) and sits sunk in its own pit, whose back wall you can see from the camera
  - the sand is pushed up in a ring round the pit, then scorched darker and darker towards it, with dark streaks thrown
    out across the floor and cracks running from the pit's lip
  - pieces of the meteorite lie about the floor (four you can't walk through, the rest small enough to step over)
  - the crater walls nearest the pit are sooted: General's own wall tiles in two darker copies of their palette

  V1  the first pass: the shapes, flat colours, nothing glowing
  V2  the depth and colour pass: the bowl lit as a hollow (shadow under the north wall, light on the far side), the pit's back
      wall shaded across, the meteorite and the cracks nearest it still glowing, embers in the pit, ash, shadows under the pieces

The puzzle's squares (Birth Island's floor and a square round it, x 8-18, y 7-16) stay open sand: only colours change there.
The map grows two rows south (26 x 26) to make room for the pit. It needs a tileset of its own (gTileset_MeteorCrater), as
gTileset_SeviiIslands has no metatiles left; the crater is reached only by a warp, so nothing else has to match it.

usage: .venv/bin/python -B dev_scripts/g17_legends/crater2.py      -> mockups/g17_5_crater_v1_v2.png, g17_6_pit_close.png
"""
import math, os, sys
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'train_ui'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'tile_depth'))
import depth                                # noqa: E402
import walls                                # noqa: E402
from render_layout import Tilesets          # noqa: E402

# ------------------------------------------------------------------ the map
W, H = 26, 26
MOUTH = (13, 3)
SPANS = {4: (11, 15), 5: (8, 18), 6: (6, 20), 18: (6, 20), 19: (6, 20), 20: (7, 19), 21: (8, 18), 22: (10, 16)}
for _y in range(7, 18):
    SPANS[_y] = (5, 21)
FLOOR = {(x, y) for y, (a, b) in SPANS.items() for x in range(a, b + 1)}
PUZZLE = {(x, y) for x in range(8, 19) for y in range(7, 17)}          # Birth Island's floor and a square round it
METEOR = (12, 18)                                                       # top-left of the 3 x 3 meteorite
CHUNKS = [(7, 18), (19, 19), (20, 9), (6, 12)]                         # meteorite pieces you can't walk through
CX, CY = 13 * 16 + 8, 19 * 16 + 10                                      # the impact, in pixels (the pit's middle)
PIT_RX, PIT_RY = 54, 33
ROCK, SAND_ID = 0x071, 0x124

# ------------------------------------------------------------------ colours (Gen 3 values: General's sand and iron, Fallarbor's
# scorched browns and ash, Lavaridge's lava)
SAND = [(238, 230, 164), (222, 205, 131), (213, 180, 106), (205, 156, 82)]
CHAR = [(172, 131, 74), (148, 98, 57), (115, 74, 41), (82, 49, 32), (57, 32, 24)]
ASH = [(189, 180, 164), (148, 139, 123)]
GLOW = [(255, 230, 139), (246, 148, 0), (205, 49, 0)]
HOT = (255, 255, 213)
IRON = [(255, 255, 255), (222, 230, 238), (189, 205, 230), (156, 180, 222), (131, 131, 139), (98, 98, 123), (65, 74, 106),
        (41, 49, 90)]
WHITE, GLINT, LIT, LIT2, MAIN, SHADE, DARK, INK = IRON
CHAIN = SAND + CHAR                                                     # light to dark: one step darker = the next one


def darker(c, n=1):
    if c in CHAIN:
        return CHAIN[min(len(CHAIN) - 1, CHAIN.index(c) + n)]
    return c


def lighter(c, n=1):
    if c in CHAIN:
        return CHAIN[max(0, CHAIN.index(c) - n)]
    return c


# the new palettes, slots 6 to 10 (0 is transparent)
PALS = {
    6: [(115, 197, 164)] + SAND + CHAR + ASH + GLOW + [HOT],                                       # the ground
    7: [(115, 197, 164)] + IRON + CHAR[2:] + GLOW + [ASH[0]],                                          # the meteorite in its pit
    8: [(115, 197, 164)] + [GLINT, LIT, LIT2, MAIN, SHADE, DARK, INK] + SAND + CHAR[:4],     # pieces lying on the sand
}


def gba(c):
    return tuple(int(round(v * 31 / 255)) * 255 // 31 for v in c)


def soot_pal(pal, t):
    """General's rock palette (3) drawn darker and browner: the walls nearest the pit"""
    return [pal[0]] + [gba(tuple(a + (b - a) * t for a, b in zip(c, (74, 41, 32)))) for c in pal[1:]]


# ------------------------------------------------------------------ noise
def hsh(x, y, s=0):
    n = (x * 374761393 + y * 668265263 + s * 982451653) & 0xffffffff
    n = ((n ^ (n >> 13)) * 1274126177) & 0xffffffff
    return ((n ^ (n >> 16)) & 0xffff) / 65535


def vnoise(x, y, f, s=0):
    X, Y = x / f, y / f
    x0, y0 = math.floor(X), math.floor(Y)
    fx, fy = X - x0, Y - y0
    sx, sy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
    a, b, c, d = hsh(x0, y0, s), hsh(x0 + 1, y0, s), hsh(x0, y0 + 1, s), hsh(x0 + 1, y0 + 1, s)
    return a + (b - a) * sx + (c - a) * sy + (a - b - c + d) * sx * sy


# ------------------------------------------------------------------ the canvas
class Canvas:
    def __init__(self, ts, soot):
        self.w, self.h = W * 16, H * 16
        self.px = [[None] * self.w for _ in range(self.h)]
        self.quad_pal = {}                                  # (qx, qy) -> palette override for General wall quadrants
        self.ids = [[ROCK] * W for _ in range(H)]
        for (x, y) in FLOOR:
            self.ids[y][x] = SAND_ID
        frame, missing = walls.pick(FLOOR, W, H)
        assert not missing, missing
        for (x, y), v in frame.items():
            self.ids[y][x] = v
        mx, my = MOUTH
        self.ids[my][mx], self.ids[my - 1][mx] = 0x0A7, 0x09F
        self.ts = ts
        self.pal3 = {1: soot_pal(ts.pals[3], .32), 2: soot_pal(ts.pals[3], .58)}
        for y in range(H):
            for x in range(W):
                self.paint_general(x, y, soot)
        self.floor_px = {(x, y) for y in range(self.h) for x in range(self.w) if (x // 16, y // 16) in FLOOR}

    def soot_level(self, qx, qy):
        d = math.hypot((qx * 8 + 4 - CX) / 1.15, qy * 8 + 4 - CY) / 16
        d += (vnoise(qx, qy, 2.5, 7) - .5) * 2.2
        return 2 if d < 5.6 else 1 if d < 8.2 else 0

    def paint_general(self, x, y, soot):
        mid = self.ids[y][x]
        e = self.ts.pmeta[mid]
        for layer in range(2):
            for q in range(4):
                v = e[layer * 4 + q]
                t, hf, vf, pal = v & 0x3FF, (v >> 10) & 1, (v >> 11) & 1, v >> 12
                tile = self.ts.ptiles[t]
                qx, qy = x * 2 + (q & 1), y * 2 + (q >> 1)
                cols = self.ts.pals[pal]
                if False:
                    lv = self.soot_level(qx, qy)
                    if lv:
                        cols = self.pal3[lv]
                        self.quad_pal[qx, qy] = 9 + lv - 1
                for j in range(8):
                    for i in range(8):
                        c = tile[7 - j if vf else j][7 - i if hf else i]
                        if c == 0 and layer == 1:
                            continue
                        self.px[qy * 8 + j][qx * 8 + i] = cols[c]

    def get(self, x, y):
        return self.px[y][x] if 0 <= x < self.w and 0 <= y < self.h else None

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h and c is not None:
            self.px[y][x] = c

    def on_floor(self, x, y):
        return (x, y) in self.floor_px


# ------------------------------------------------------------------ the pieces
def pit_e(x, y):
    """the pit's ellipse distance: < 1 inside"""
    return math.hypot((x + .5 - CX) / PIT_RX, (y + .5 - CY) / PIT_RY) + (vnoise(x, y, 7, 40) - .5) * .09


def scorch(a, v2):
    """sand darker and darker towards the pit, with a ragged edge"""
    for (x, y) in a.floor_px:
        d = math.hypot((x + .5 - CX) / 150, (y + .5 - CY) / 118)
        d += (vnoise(x, y, 13, 1) - .5) * .24 + (vnoise(x, y, 5, 2) - .5) * .05
        n = 0
        for edge, k in SCORCH:
            if d < edge:
                n = k
        if n:
            a.px[y][x] = darker(a.px[y][x], n)


SCORCH = ((1.0, 1), (.66, 2), (.47, 4))
RAYS = [(-160, .75), (-134, .9), (-111, 1.0), (-88, .85), (-66, 1.0), (-43, .85), (-18, .6)]


def rays(a, v2):
    """streaks of dark thrown out from the pit, fanned mostly north (the floor is that way)"""
    hit = {}
    for k, (ang, reach) in enumerate(RAYS):
        dx, dy = math.cos(math.radians(ang)), math.sin(math.radians(ang)) * .8
        r0, r1 = 62, 62 + 180 * reach
        for s in range(int(r0 * 2), int(r1 * 2)):
            r = s / 2
            t = (r - r0) / (r1 - r0)
            if vnoise(r, k * 37, 9, 3) < .28 + .3 * t:
                continue                                        # broken, more so towards the end
            wdt = 7 * (1 - t) + 1.2
            px, py = CX + dx * r, CY + dy * r
            for j in range(-6, 7):
                if abs(j) > wdt / 2:
                    continue
                x, y = int(px - dy * j), int(py + dx * j)
                n = 2 if t < .25 and abs(j) < wdt / 4 else 1
                if v2 and abs(j) > wdt / 2 - 1 and t > .4:
                    n = 0 if (x + y) % 2 else 1                 # a soft edge where it thins
                hit[x, y] = max(hit.get((x, y), 0), n)
    for (x, y), n in hit.items():
        if a.on_floor(x, y) and n:
            a.px[y][x] = darker(a.px[y][x], n)


def cracks(a, v2):
    """cracks running out from the pit's lip: 1 px dark, the lit lip under them; in V2 the nearest part still glows"""
    out = []
    for k, ang in enumerate((-150, -108, -72, -30, 8, 168, 140, 40)):
        r = 1.08
        x, y = CX + math.cos(math.radians(ang)) * PIT_RX * r, CY + math.sin(math.radians(ang)) * PIT_RY * r
        heading = math.radians(ang)
        n = int(26 + 30 * hsh(k, 5, 4))
        pts = []
        for s in range(n):
            heading += (hsh(k, s, 5) - .5) * .9
            x += math.cos(heading)
            y += math.sin(heading) * .8
            pts.append((int(round(x)), int(round(y)), s / n))
            if s == n // 2 and hsh(k, 9, 6) > .4:                # a branch
                bh, bx, by = heading + (.8 if k % 2 else -.8), x, y
                for b in range(int(n * .4)):
                    bh += (hsh(k, b, 7) - .5) * .7
                    bx += math.cos(bh)
                    by += math.sin(bh) * .8
                    pts.append((int(round(bx)), int(round(by)), .5 + .5 * b / n))
        out.append(pts)
    for pts in out:
        for x, y, t in pts:
            if not a.on_floor(x, y) or pit_e(x, y) < 1.0:
                continue
            c = CHAR[3] if t < .6 else CHAR[2]
            if v2 and t < .22:
                c = GLOW[1] if t < .1 else GLOW[2]
            a.put(x, y, c)
            under = a.get(x, y + 1)
            if under in CHAIN and not (v2 and t < .22):
                a.put(x, y + 1, lighter(under, 2))
            elif v2 and t < .22 and under in CHAIN:
                a.put(x, y + 1, GLOW[2] if t < .1 else CHAR[3])


def rim(a, v2):
    """the sand thrown up round the pit: a raised ring, lit on its far (north) slope, shaded on the slope facing you"""
    for (x, y) in a.floor_px:
        e = pit_e(x, y)
        e2 = e + (vnoise(x, y, 6, 8) - .5) * .16
        if 1.0 <= e2 < 1.34:
            c = a.px[y][x]
            south = y + .5 > CY
            if not v2:
                a.px[y][x] = lighter(c, 2)
                if south and e2 > 1.26:
                    a.px[y][x] = darker(c, 1)
            else:
                lit = (y + .5 - CY) / PIT_RY < -.2 or (x + .5 - CX) / PIT_RX < -.55
                a.px[y][x] = lighter(c, 3 if lit and e2 < 1.2 else 2)
                if south and e2 > 1.22:
                    a.px[y][x] = darker(c, 2 if e2 > 1.29 else 1)
                elif not south and e2 > 1.29:
                    a.px[y][x] = lighter(c, 1)


def pit(a, v2):
    """the hole: its back (north) wall faces the camera and shows as a face of burnt earth; the floor is ash and char"""
    face = {}
    inside = {(x, y) for (x, y) in a.floor_px if pit_e(x, y) < 1.0}
    tops = {}
    for (x, y) in inside:
        tops[x] = min(y, tops.get(x, y))
    for (x, y) in inside:
        dx = (x + .5 - CX) / PIT_RX
        ytop = tops[x]
        fh = 3 + 12 * math.sqrt(max(0, 1 - dx * dx))
        k = y - ytop
        if k < 1:
            c = SAND[1] if not v2 else SAND[0] if dx > -.3 else SAND[1]
        elif k < fh:
            band = k / fh
            c = CHAR[0] if band < .25 else CHAR[1] if band < .55 else CHAR[2] if band < .85 else CHAR[3]
            if v2:
                # the wall's left end faces away from the light, its right end towards it: a slanting, ragged change
                s_ = dx + (band - .5) * .25 + (vnoise(x, y, 3, 41) - .5) * .3
                c = darker(c, 1) if s_ < -.3 else lighter(c, 1) if s_ > .5 and band < .6 else c
            face[x, y] = 1
        else:
            c = CHAR[3]
            if v2 and k < fh + 5 + 3 * vnoise(x, 0, 5, 42):
                c = CHAR[4]                                                # the back wall's shadow on the pit floor
            if hsh(x % 16, y % 16, 11) > (.975 if v2 else .97):       # repeats every square, so the tiles do too
                c = ASH[0]
        a.px[y][x] = c
    # the near lip: the edge of the rim you look over
    for (x, y) in a.floor_px:
        e = pit_e(x, y)
        if 1.0 <= e < 1.06 and y + .5 > CY:
            a.px[y][x] = SAND[0] if v2 else SAND[1]
    return face


def rock(a, cx, cy, prof, squash, cols, ink, dark, bite=True, paint=None):
    """a rounded rock seen from above and in front (depth.turned), knocked out of round: a bite off the right shoulder, a flat
    lit facet on the left. Ink only along the bottom, the next darkest on the right. Returns {pixel: colour}"""
    class Grab:
        def __init__(s): s.px = {}
        def put(s, x, y, c): s.px[x, y] = c
    g = Grab()
    st = depth.Stage(g, cy)
    depth.turned(st, cx, 0, prof, 0, cols, squash=squash, paint=paint)
    out = dict(g.px)
    top = min(y for _, y in out)
    r = max(prof)
    if bite:
        b = r * .35
        for (x, y) in list(out):
            if x > cx + b and y < top + b and (x - cx - b) + (top + b - y) > b:
                del out[x, y]
        for (x, y), c in list(out.items()):
            if cx - r * .8 < x < cx - r * .38 and top + r * .38 < y < top + r * .8 and c in cols[1:3]:
                out[x, y] = cols[0]
    for (x, y) in list(out):
        if (x, y + 1) not in out:
            out[x, y] = ink
        elif (x + 1, y) not in out:
            out[x, y] = dark
    for (x, y), c in out.items():
        a.put(x, y, c)
    return out


def dents(a, drawn, spots, v2, glow=False):
    """regmaglypts: the thumbprint dents of a meteorite's skin, ovals you look down into (dark far side, lit near lip)"""
    for (x0, y0, w, h) in spots:
        m = depth.oval(w, h)
        for x, y in m:
            if (x0 + x, y0 + y) not in drawn:
                continue
            c = DARK if y < h / 2 else SHADE
            if glow and v2 and y >= h / 2 and w >= 5:
                c = GLOW[2]
            a.put(x0 + x, y0 + y, c)
        for x, y in depth.ring(m):
            if y >= h - 1 and (x0 + x, y0 + y + 1) in drawn:
                a.put(x0 + x, y0 + y + 1, LIT)


def meteorite(a, v2):
    cx, cy = CX, CY + 10
    prof = [21, 21.5, 21.6, 21.4, 21, 20.4, 19.6, 18.6, 17.4, 16, 14.4, 12.6, 10.4, 7.8, 4.6]
    cols = [LIT2, MAIN, MAIN, SHADE, DARK]
    if v2:
        cols = [LIT, LIT2, MAIN, SHADE, DARK]
    drawn = rock(a, cx, cy, prof, .62, cols, INK, DARK)
    top = min(y for _, y in drawn)
    dents(a, drawn, [(cx - 14, top + 4, 6, 3), (cx - 4, top + 2, 5, 3), (cx + 4, top + 7, 7, 4), (cx - 8, top + 11, 4, 2),
                     (cx + 12, top + 14, 4, 3), (cx - 17, top + 16, 5, 2), (cx - 1, top + 18, 3, 2)], v2)
    a.put(cx - 12, top + 1, WHITE if v2 else GLINT)
    a.put(cx - 11, top + 1, GLINT)
    if v2:
        # seams still glowing: a crooked line down its face and one across the top, orange in the middle, red at the edges
        for k, (x, y, ang, n) in enumerate(((cx + 13, top + 9, 115, 22), (cx - 6, top + 15, 70, 11), (cx + 6, top + 19, 20, 7))):
            h_ = math.radians(ang)
            for i in range(n):
                h_ += (hsh(k, i, 50) - .5) * 1.1
                x += math.cos(h_)
                y += math.sin(h_)
                X, Y = int(round(x)), int(round(y))
                if (X, Y) in drawn and drawn[X, Y] != INK:
                    a.put(X, Y, GLOW[2] if i < 2 or i > n - 3 else GLOW[1])
                    if 3 < i < n - 4 and (X + 1, Y) in drawn and drawn[X + 1, Y] != INK:
                        a.put(X + 1, Y, GLOW[2])
                    if k == 0 and i == n // 2:
                        a.put(X, Y, GLOW[0])
    # sunk: the near lip of the pit runs over its foot
    for (x, y) in a.floor_px:
        e = pit_e(x, y)
        if y > CY + 14 and 0.92 <= e < 1.0 and (x, y) in drawn:
            a.put(x, y, CHAR[3] if v2 else CHAR[2])
    for (x, y) in a.floor_px:
        e = pit_e(x, y)
        if 1.0 <= e < 1.06 and y + .5 > CY:
            a.put(x, y, SAND[0] if v2 else SAND[1])
    return drawn


def pit_glow(a, drawn):
    """V2: the pit floor round the meteorite's foot still hot, embers dotted further out"""
    foot = {}
    for (x, y) in drawn:
        foot[x] = max(y, foot.get(x, y))
    for (x, y) in a.floor_px:
        if pit_e(x, y) >= .97 or (x, y) in drawn:
            continue
        c = a.px[y][x]
        if c not in (CHAR[4], CHAR[3], ASH[0], ASH[1]):
            continue
        near = min((math.hypot(x - fx, (y - fy) * 1.8) for fx, fy in foot.items() if abs(fx - x) < 8), default=99)
        if near < 1.5:
            a.px[y][x] = GLOW[1]
        elif near < 3:
            a.px[y][x] = GLOW[2]
        elif hsh(x % 16, y % 16, 13) > .98:
            a.px[y][x] = GLOW[2] if hsh(x % 16, y % 16, 14) > .3 else GLOW[1]


# Meteor Falls' crater (gTileset_MeteorFalls metatiles 0x282 0x283 / 0x28A 0x28B), its palette 8 indices: b is the cave floor,
# a one step lighter, c d e one, two and three darker. Laid on the sand as those same steps of whatever ground is under it.
MF_CRATER = """
bbbbbbbbbbbbbbbbbbbbbcbbbbbbbbbb bbbbbbcbbbbcccccccddccbbbbbbbbbb bbbbbbbccccbbbbbbbbbddcdbbcbbbbb bbbcbbbccbbbbbbbbbbbbbdccccdbbbb
bbbbcccbbbbcdeeeeedcbbbbddbbbbbc bbbbbcbbcdeeeeeeeeeeedcbbccbbccc bbbbbbbceeeeeeeeeeeeeeecbbbccecc bbbbcbceeeeeedededeeeeeecbcceedb
bbddbbdeeededededededeeeebbeeedc ccccbbeeedededddddddeddeecbcdddb dddbbceedededdddcdcdcdcddebbcccb cccbbeededcbbedcdcdcdcccdcbbcccb
bbbbbeeeddbeedcdcdccccccddbbbbcc bbbbbeeddddcdcdcdccccccccdbbccdd bbebbdedddcdcdcccccbbecccdbbeeee eedbbceddcdcccccccceedccdbbceeee
bddbbcdddcccccccccccccccdbbddeed cdccbbcddcccccccccccccccbbbbddbb dccbbbbeccccccccccccccccbbccbddb ccbbbbbbdcccbdcccccccccbbbdcbbdd
cbbbcebbbccceeccccccccbbbdedcbbd bbbcdddbbbbbcccccccbbbbbcdeeecbb bbcddeedcbbbbbbbbbbbbbcccdcdeecb ccddeeeedccbbbbbbbbbcdedcccdcdeb
bcedeeeeccddcccbbcedcccdcccbeeed cddedeedcededdcccdedccccdcccbddb bcedecdcceeeeecccdeedcccdcbccdbb bbcbccbcdeeeeecccdeeddcccdbbbbbb
bbbcbcbcededeecccddeddccccdbbbbb bbbbcbccdededecccdeddcbbcbcbbbbb bbbbbbbcddedcdcccddddccbbbbbbbbb bbbbbbbbbcdccccccddccbbbbbbbbbbb
""".split()
MF_STEP = {'a': -1, 'b': 0, 'c': 1, 'd': 2, 'e': 3}


def mf_crater(a, x0, y0):
    """the crater's bowl only (its middle 26 px): the cave's loose stones in the corners are left out"""
    for j, row in enumerate(MF_CRATER):
        for i, ch in enumerate(row):
            if math.hypot(i - 15.5, (j - 14.5) * 1.05) > 13.5 + 1.5 * vnoise(i, j, 3, 60):
                continue
            x, y = x0 + i, y0 + j
            if a.on_floor(x, y) and MF_STEP[ch]:
                c = a.px[y][x]
                c2 = darker(c, MF_STEP[ch]) if MF_STEP[ch] > 0 else lighter(c, 1)
                a.px[y][x] = CHAR[3] if c2 == CHAR[4] else c2


def chunks(a, v2):
    """four pieces too big to walk through, and small ones to step over"""
    shade = set()
    for (x, y) in CHUNKS:
        mf_crater(a, x * 16 + 8 - 16, y * 16 + 8 - 17)
    for i, (x, y) in enumerate(CHUNKS):
        cx, cy = x * 16 + 8, y * 16 + 4          # half a square up: sat in its crater
        if v2:
            shade |= {(cx - 6 + i + 2, cy - 2 + j) for i, j in depth.oval(14, 6)}
    if v2:
        for (x, y) in shade:
            if a.on_floor(x, y):
                a.px[y][x] = darker(a.px[y][x], 1)
    for i, (x, y) in enumerate(CHUNKS):
        cx, cy = x * 16 + 8, y * 16 + 4          # half a square up: sat in its crater
        prof = [7, 7.2, 7, 6.6, 6, 5.2, 4, 2.4] if i % 2 else [6.5, 6.8, 6.6, 6.2, 5.4, 4.4, 3]
        cols = [LIT2, MAIN, MAIN, SHADE, DARK] if v2 else [MAIN, MAIN, SHADE, DARK, DARK]
        d = rock(a, cx, cy, prof, .6, cols, INK, DARK, bite=bool(i % 2))
        top = min(y for _, y in d)
        a.put(cx - 3, top + 1, GLINT)
        dents(a, d, [(cx - 1, top + 3, 3, 2)], v2)
    # pebbles: 2-4 px, thicker nearer the pit, never in the pit
    rnd = 0
    for k in range(200):
        x = int(CX + (hsh(k, 1, 20) - .5) * 300)
        y = int(CY + (hsh(k, 2, 20) - .5) * 220)
        d = math.hypot((x - CX) / 150, (y - CY) / 118)
        if d > hsh(k, 3, 20) * 1.1 or pit_e(x, y) < 1.4 or not a.on_floor(x, y) or not a.on_floor(x + 3, y + 3):
            continue
        if any(abs(x - (cx * 16 + 8)) < 18 and abs(y - (cy * 16 + 8)) < 18 for cx, cy in CHUNKS):
            continue
        rnd += 1
        if rnd > 16:
            break
        big = hsh(k, 4, 20) > .6
        if v2:
            a.put(x + 1, y + 1 + big, darker(a.get(x + 1, y + 1 + big), 1))
            if big: a.put(x + 2, y + 2, darker(a.get(x + 2, y + 2), 1))
        a.put(x, y, MAIN if v2 else SHADE)
        if big:
            a.put(x + 1, y, SHADE)
            a.put(x, y + 1, DARK)
            a.put(x + 1, y + 1, INK)
        else:
            a.put(x, y + 1, DARK)
        for tx, ty in {((x + i) // 8, (y + j) // 8) for i in range(3) for j in range(3)}:   # no ash in a pebble's tile (palette 8)
            for j in range(8):
                for i in range(8):
                    if a.get(tx * 8 + i, ty * 8 + j) in ASH:
                        a.px[ty * 8 + j][tx * 8 + i] = CHAR[1]


def bowl(a):
    """V2: the crater lit as a hollow: the slope under the north and west walls in shadow, the far slope catching the light"""
    for (x, y) in list(a.floor_px):
        up = next((k for k in range(1, 6) if not a.on_floor(x, y - k)), None)
        if up is not None:
            n = 1
            if up > 3 and (x + y) % 2:
                n = 0
            a.px[y][x] = darker(a.px[y][x], n)


def ash(a):
    """V2: flecks of pale ash on the darkest ground"""
    for (x, y) in a.floor_px:
        c = a.px[y][x]
        if c in CHAR[1:] and pit_e(x, y) > 1.4 and hsh(x % 16, y % 16, 30) > .975:
            a.px[y][x] = ASH[0] if hsh(x % 16, y % 16, 31) > .5 else ASH[1]


def draw(v, ts):
    v2 = v == 2
    a = Canvas(ts, soot=True)
    scorch(a, v2)
    rays(a, v2)
    if v2:
        bowl(a)
    rim(a, v2)
    cracks(a, v2)
    pit(a, v2)
    if v2:
        ash(a)
    chunks(a, v2)
    drawn = meteorite(a, v2)
    if v2:
        pit_glow(a, drawn)
    return a


def solid():
    """squares you can't walk on: outside the floor, the pit, the meteorite, the four big pieces"""
    s = {(x, y) for y in range(H) for x in range(W) if (x, y) not in FLOOR}
    for (x, y) in FLOOR:
        if pit_e(x * 16 + 8, y * 16 + 8) < 1.12:
            s.add((x, y))
    s |= {(METEOR[0] + i, METEOR[1] + j) for i in range(3) for j in range(3)}
    s |= set(CHUNKS)
    s.discard(MOUTH)
    return s


# ------------------------------------------------------------------ checks: tiles, palettes, clashes
def check(a, ts):
    """new 8 x 8 tiles (flips merged), metatiles, and palette clashes, for the whole map as it would be packed"""
    plain = Canvas(ts, soot=True)
    tiles, clashes, pals_used, metas = {}, [], set(), set()
    for cy in range(H):
        for cx in range(W):
            cell = []
            for q in range(4):
                qx, qy = cx * 2 + (q & 1), cy * 2 + (q >> 1)
                t = tuple(tuple(a.px[qy * 8 + j][qx * 8 + i] for i in range(8)) for j in range(8))
                p = tuple(tuple(plain.px[qy * 8 + j][qx * 8 + i] for i in range(8)) for j in range(8))
                if t == p:
                    cell.append(('general', a.quad_pal.get((qx, qy))))          # General's own tile, maybe in a soot palette
                    if (qx, qy) in a.quad_pal:
                        pals_used.add(a.quad_pal[qx, qy])
                    continue
                cols = {c for r in t for c in r}
                pal = next((n for n, P in PALS.items() if cols <= set(P[1:])), None)
                if pal is None:
                    clashes.append(((qx, qy), [c for c in cols if not any(c in P for P in PALS.values())][:3]))
                    continue
                pals_used.add(pal)
                idx = tuple(tuple(PALS[pal].index(c) for c in r) for r in t)
                forms = [idx, tuple(r[::-1] for r in idx), idx[::-1], tuple(r[::-1] for r in idx[::-1])]
                tiles.setdefault(min(forms), (qx, qy))
                cell.append(min(forms))
            if any(c != ('general', None) for c in cell):
                metas.add((a.ids[cy][cx], tuple(cell)))
    return len(tiles), len(metas), sorted(pals_used), clashes


# ------------------------------------------------------------------ the sheet
S = 2
try:
    FONT = ImageFont.truetype('/System/Library/Fonts/Supplemental/Arial.ttf', 15)
    BIG = ImageFont.truetype('/System/Library/Fonts/Supplemental/Arial Bold.ttf', 20)
except OSError:
    FONT = BIG = ImageFont.load_default()


def image(a):
    im = Image.new('RGB', (a.w, a.h))
    im.putdata([a.px[y][x] for y in range(a.h) for x in range(a.w)])
    return im


def scene(a, scale=S, crop=None):
    import sheets
    import crater_map as C
    im = image(a).convert('RGBA')
    if crop:
        im = im.crop(crop)
    im = im.resize((im.width * scale, im.height * scale), Image.NEAREST)
    ox, oy = (crop[0], crop[1]) if crop else (0, 0)

    def place(s, x, y):
        s = s.resize((s.width * scale, s.height * scale), Image.NEAREST)
        im.paste(s, ((x * 16 + 8 - ox) * scale - s.width // 2, ((y + 1) * 16 - oy) * scale - s.height), s)
    place(sheets.triangle(), *C.SPOTS[0])
    if not crop:
        place(sheets.player(), MOUTH[0], MOUTH[1] + 1)
    else:
        place(sheets.spr('graphics/object_events/pics/people/brendan/walking.png', None, 16, 32, 0), 13, 16)
    return im.convert('RGB')


def old_crater(ts):
    import sheets
    import crater_map as C
    import meteor as M
    im = sheets.render(C.grid(), ts, sheets.meteor_cells(M.v2(), M.RING)).convert('RGBA')
    im2 = Image.new('RGBA', (W * 16, H * 16), (20, 20, 24, 255))
    im2.paste(im, (0, 0))
    im2 = im2.resize((im2.width * S, im2.height * S), Image.NEAREST)
    s = sheets.triangle().resize((32, 64), Image.NEAREST)
    im2.paste(s, (C.SPOTS[0][0] * 32 + 16 - 16, (C.SPOTS[0][1] + 1) * 32 - 64), s)
    s = sheets.player().resize((32, 64), Image.NEAREST)
    im2.paste(s, (C.MOUTH[0] * 32, (C.MOUTH[1] + 2) * 32 - 64), s)
    return im2.convert('RGB')


def panel(img, label):
    p = Image.new('RGB', (img.width, img.height + 30), (30, 30, 34))
    p.paste(img, (0, 30))
    ImageDraw.Draw(p).text((6, 6), label, font=FONT, fill=(255, 235, 120))
    return p


def sheet(panels, head, sub, gap=16):
    w = sum(p.width for p in panels) + gap * (len(panels) + 1)
    h = max(p.height for p in panels) + 80 + gap
    im = Image.new('RGB', (w, h), (20, 20, 24))
    d = ImageDraw.Draw(im)
    d.text((16, 10), head, font=BIG, fill=(255, 255, 255))
    d.text((16, 38), sub, font=FONT, fill=(220, 220, 220))
    x = gap
    for p in panels:
        im.paste(p, (x, 70))
        x += p.width + gap
    return im


def main():
    ts = Tilesets('gTileset_General', 'gTileset_SeviiIslands')
    out = os.path.join(HERE, 'mockups')
    arts, notes = {}, {}
    for v in (1, 2):
        a = draw(v, ts)
        n, m, pals, cl = check(a, ts)
        arts[v] = a
        notes[v] = '%d new tiles, %d metatiles, palettes %s, %d clashes' % (n, m, ','.join(map(str, pals)), len(cl))
        print('V%d' % v, notes[v], cl[:5])
    sheet([panel(old_crater(ts), 'Now (on dev): the V2 rock on plain sand, 26 x 24'),
           panel(scene(arts[1]), 'V1  first pass: %s' % notes[1]),
           panel(scene(arts[2]), 'V2  depth and colour pass: %s' % notes[2])],
          'G17  The crater, second pass: an impact, not a sandpit (26 x 26, General + its own tileset gTileset_MeteorCrater)',
          'A 3 x 3 meteorite sunk in a pit you can see into; sand thrown up round it and scorched towards it; streaks, cracks, pieces, '
          'Meteor Falls craters under the pieces. The puzzle squares stay open; budget 495 tiles, 512 metatiles, palettes 6-12.') \
        .save(os.path.join(out, 'g17_5_crater_v1_v2.png'))
    box = (6 * 16, 14 * 16, 21 * 16, 24 * 16)
    sheet([panel(scene(arts[1], 4, box), 'V1'), panel(scene(arts[2], 4, box), 'V2')],
          'G17  The pit, close up (4x)', 'V2: the back wall shaded across, the meteorite\'s seams and the pit floor at its foot still glowing, '
          'embers, ash, shadows under the pieces.').save(os.path.join(out, 'g17_6_pit_close.png'))
    # collision, for checking: red = can't walk
    im = scene(arts[2]).convert('RGBA')
    ov = Image.new('RGBA', im.size)
    d = ImageDraw.Draw(ov)
    for (x, y) in solid():
        if (x, y) in FLOOR or (x, y) == MOUTH:
            d.rectangle((x * 32, y * 32, x * 32 + 31, y * 32 + 31), fill=(255, 0, 0, 90))
    for (x, y) in PUZZLE:
        d.rectangle((x * 32, y * 32, x * 32 + 31, y * 32 + 31), outline=(80, 200, 255, 120))
    Image.alpha_composite(im, ov).convert('RGB').save('/private/tmp/claude-501/s/379805948776/scratchpad/g17_collision.png')
    print('wrote', out)


if __name__ == '__main__':
    main()
