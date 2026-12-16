"""Senoko City Gym (Mo, Electric), round 1 mockups: the board the sheets are painted on, and the new art.

Everything that exists already is drawn from the installed metatiles: gTileset_General (grass, sea, trees, fences), Changu Airport's
cargo hall, hidden base and tower (walls, shutters, generator, racks, consoles, weather post). New art takes its colours from the
palettes of those sets, so nothing here needs a colour the game doesn't have. check() proves that per 8x8 tile.
"""
import json
import math
import os
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import tsio  # noqa: E402

PAIRS = {n: tsio.Pair("primary/general", "secondary/changu_" + n) for n in ("cargo", "base", "tower")}
PAIRS["port"] = tsio.Pair("primary/general", "secondary/tosa_port")
KIT = json.load(open(os.path.join(ROOT, "dev_scripts/airport_ops_tileset/kit.json")))
PICS = os.path.join(ROOT, "graphics", "object_events", "pics")
T = 16


# ------------------------------------------------------------------ metatiles
_cache = {}


def meta(pair, n):
    """one metatile as RGBA"""
    if (pair, n) not in _cache:
        im = Image.new("RGB", (T, T))
        PAIRS[pair].render_meta(im, n & 0x3FF, 0, 0)
        _cache[pair, n] = im.convert("RGBA")
    return _cache[pair, n]


def piece(kind, name):
    rows = [[int(c, 16) & 0x3FF for c in r.split()] for r in KIT[kind][name]]
    im = Image.new("RGBA", (len(rows[0]) * T, len(rows) * T))
    for j, r in enumerate(rows):
        for i, v in enumerate(r):
            im.paste(meta(kind, v), (i * T, j * T))
    return im


def lift(im, ground):
    """the piece without its floor: every pixel equal to the ground tile's is dropped"""
    g, out, p = ground.load(), im.copy(), None
    p = out.load()
    for y in range(im.height):
        for x in range(im.width):
            if p[x, y][:3] == g[x % T, y % T][:3]:
                p[x, y] = (0, 0, 0, 0)
    return out


PAL = {"worker_m": "npc_white", "worker_f": "npc_green", "scientist_1": "npc_3", "construction_worker": "npc_construction_worker", "port_worker": "npc_blue", "mo": "mo",
       "camper": "npc_3", "picnicker": "npc_3", "man_3": "npc_2", "devon_employee": "npc_2", "gentleman": "npc_3", "pokemon_ranger_m": "npc_white",
       "pokemon_ranger_f": "npc_white", "gym_guy": "npc_pink", "man_5": "npc_2", "executive": "npc_white", "brendan/walking": "brendan", "boy_3": "npc_4", "girl_3": "npc_2", "running_triathlete_f": "npc_2"}


def person(name="brendan/walking", facing="down"):
    """a standing frame in the palette the game gives that sprite"""
    im = Image.open(os.path.join(PICS, "people", name + ".png"))
    i, h = {"down": 0, "up": 1, "left": 2, "right": 2}[facing], im.height
    cols = tsio.load_pal(os.path.join(PICS, "..", "palettes", PAL.get(name, "npc_1") + ".pal"))
    out = Image.new("RGBA", (16, h), (0, 0, 0, 0))
    for y in range(h):
        for x in range(16):
            v = im.getpixel((i * 16 + x, y)) & 15
            if v:
                out.putpixel((x, y), cols[v] + (255,))
    return out.transpose(Image.FLIP_LEFT_RIGHT) if facing == "right" else out


def pokemon(name, frame=0):
    """overworld sprite of a species with its own palette"""
    d = os.path.join(ROOT, "graphics", "pokemon", name)
    im = Image.open(os.path.join(d, "overworld.png"))
    h = im.height
    c = im.crop((frame * h, 0, frame * h + h, h))
    cols = tsio.load_pal(os.path.join(d, "overworld_normal.pal"))
    out = Image.new("RGBA", c.size, (0, 0, 0, 0))
    for y in range(h):
        for x in range(h):
            v = c.getpixel((x, y))
            if v:
                out.putpixel((x, y), cols[v] + (255,))
    return out


# ------------------------------------------------------------------ palettes: what an 8x8 tile may use
def pal(kind, n):
    return tuple(PAIRS[kind].pal(n)[1:])


GENERAL = [pal("port", n) for n in range(6)]
_steel = [(248, 248, 248), (200, 208, 216), (160, 168, 184), (96, 104, 128), (72, 72, 96), (32, 32, 48)]
_orange = [(248, 168, 88), (224, 112, 48), (160, 72, 48)]
GATES_1 = tuple(_steel + _orange + [(248, 144, 120), (232, 80, 72), (152, 56, 64), (152, 208, 248), (72, 136, 208), (48, 88, 152)])
GATES_2 = tuple(_steel + _orange + [(248, 232, 136), (248, 208, 88), (200, 144, 56), (144, 216, 120), (72, 160, 88), (40, 104, 72)])
CART = ((255, 255, 255), (222, 230, 238), (189, 205, 230), (156, 180, 222), (131, 131, 139), (98, 98, 123), (65, 74, 106),
        (222, 148, 115), (164, 98, 90), (106, 90, 90), (65, 57, 49), (248, 232, 136), (248, 208, 88), (200, 144, 56))
SETS = {"B": [pal("cargo", 6), pal("cargo", 7), pal("cargo", 8), pal("base", 6), GATES_1, GATES_2],
        "A": [pal("tower", 10), pal("tower", 12), GATES_1, GATES_2, CART]}
_snap, MOVED = {}, {}


def snap(im, option):
    """every 8x8 tile on the one palette of the option that suits it best. MOVED keeps the tiles whose colours had to change, and by how much"""
    out = im.copy()
    for y in range(0, im.height, 8):
        for x in range(0, im.width, 8):
            t = im.crop((x, y, x + 8, y + 8))
            if not t.getextrema()[3][1]:
                continue
            k = (option, t.tobytes())
            if k not in _snap:
                cols = [(n, c[:3]) for n, c in t.getcolors() if c[3]]
                best = None
                for q in GENERAL + SETS[option]:
                    m, err = {}, 0
                    for n, c in cols:
                        e = min(q, key=lambda v: sum((i - j) ** 2 for i, j in zip(v, c)))
                        m[c] = e
                        err += n * sum((i - j) ** 2 for i, j in zip(e, c))
                    if best is None or err < best[0]:
                        best = err, m
                    if err == 0:
                        break
                u = t.copy()
                p = u.load()
                if best[0]:
                    for j in range(8):
                        for i in range(8):
                            if p[i, j][3]:
                                p[i, j] = best[1][p[i, j][:3]] + (255,)
                MOVED[k] = best[0] / 64
                _snap[k] = u
            out.paste(_snap[k], (x, y))
    return out


# ------------------------------------------------------------------ the board
class Board:
    """w x h metatiles. ground: opaque cells; art: [(image, px, py)] new or lifted pieces, under people; top: the same, over them"""

    def __init__(self, w, h, fill, option=None):
        self.w, self.h, self.option = w, h, option
        self.g = Image.new("RGBA", (w * T, h * T))
        self.art, self.top, self.people = [], [], []
        for y in range(h):
            for x in range(w):
                self.g.paste(fill, (x * T, y * T))

    def cell(self, x, y, im):
        self.g.paste(im, (x * T, y * T))

    def put(self, im, px, py, top=False):
        (self.top if top else self.art).append((im, int(px), int(py)))

    def who(self, im, x, y):
        self.people.append((y, im, x * T + 8 - im.width // 2, y * T + 16 - im.height - (2 if im.height <= 32 and im.width == 16 else 0)))

    def layers(self):
        """what the map holds: an opaque layer and one over it, people between. A cell with art under and over them keeps the under part
        in the opaque layer"""
        clear = lambda: Image.new("RGBA", self.g.size, (0, 0, 0, 0))
        under, over, g = clear(), clear(), self.g.copy()
        for a, x, y in self.art:
            under.paste(a, (x, y), a)
        for a, x, y in self.top:
            over.paste(a, (x, y), a)
        if not self.option:
            return g, under, over
        for y in range(0, g.height, 16):                  # two layers per cell only
            for x in range(0, g.width, 16):
                box = (x, y, x + 16, y + 16)
                if over.crop(box).getextrema()[3][1] and under.crop(box).getextrema()[3][1]:
                    u = under.crop(box)
                    g.paste(u, box[:2], u)
                    under.paste((0, 0, 0, 0), box)
        return snap(g, self.option), snap(under, self.option), snap(over, self.option)

    def render(self, people=True):
        im, under, over = self.layers()
        im.alpha_composite(under)
        if people:
            for _, a, x, y in sorted(self.people, key=lambda q: q[0]):
                im.paste(a, (x, y), a)
        im.alpha_composite(over)
        return im


# ------------------------------------------------------------------ colours of the new art, by the palette that holds them
WHITE, PALE, MIST, HAZE, GREY, SLATE, NAVY = ((255, 255, 255), (222, 230, 238), (189, 205, 230), (156, 180, 222), (131, 131, 139), (98, 98, 123),
                                              (65, 74, 106))                                                    # General palette 1
ORANGE, CORAL, RED = (255, 189, 131), (238, 148, 115), (205, 65, 82)
G0, G1, G2 = (115, 197, 164), (65, 180, 131), (164, 213, 197)                                                  # grass, its dark fleck and its light one
COL = {                                                # light, mid, dark
    "red": ((248, 144, 120), (232, 80, 72), (152, 56, 64)),
    "blue": ((152, 208, 248), (72, 136, 208), (48, 88, 152)),
    "yellow": ((248, 232, 136), (248, 208, 88), (200, 144, 56)),
    "green": ((144, 216, 120), (72, 160, 88), (40, 104, 72)),
    "aqua": ((200, 208, 216), (120, 232, 240), (48, 144, 192)),
}


def new(w=T, h=T):
    return Image.new("RGBA", (w, h), (0, 0, 0, 0))


def a4(c):
    return c + (255,)


# ------------------------------------------------------------------ the turbine
TW, TH = 64, 80                                        # picture size; the mast stands on the cell whose bottom centre is (32, 78)


def turbine(face="S", frame=0, colour=None, mast=36, blade=21, spin=False):
    """a wind turbine seen the way the game's camera sees things: screen row = plan y - height. Facing S or N the blades are a full
    disc, facing E or W they are edge on. frame 0..3: the blades 30 degrees on each time."""
    im = new(TW, TH)
    p = im.load()
    cx, gy = 32, 74
    near = {}

    def dot(x, y, z, c, d=0):
        X, Y = int(round(cx + x)), int(round(gy + y - z))
        if 0 <= X < TW and 0 <= Y < TH and near.get((X, Y), -1e9) <= y + d:
            near[X, Y] = y + d
            p[X, Y] = a4(c)
    # concrete foot with the colour band
    lt, md, dk = BAND[colour] if colour else (PALE, MIST, HAZE)
    for y in range(-3, 4):
        for x in range(-7, 7):
            if (x + .5) ** 2 / 49 + (y + .0) ** 2 / 11 <= 1:
                for z in range(0, 3):
                    dot(x, y, z, SLATE if x > 3 else GREY)
                dot(x, y, 3, PALE if x + y < -2 else MIST if x < 4 else HAZE)
    # mast
    for z in range(4, mast):
        r = 3.4 - 1.3 * z / mast
        band = 6 <= z <= 10
        for i in range(int(-r - 1), int(r + 2)):
            if abs(i + .5) <= r + .5:
                v = (i + .5) / r
                c = (lt if v < -.3 else md if v < .45 else dk) if band and colour else (WHITE if v < -.35 else PALE if v < .25 else HAZE if v < .75 else GREY)
                dot(i, 2, z, c)
    ux, uy = {"S": (0, 1), "N": (0, -1), "E": (1, 0), "W": (-1, 0)}[face]
    # nacelle: a level box along the axis
    for k in range(-7, 5):
        for s in range(-3, 4):
            for t in range(0, 6):
                x, y = ux * k + uy * s, uy * k + ux * s
                edge = t == 5 or (uy and False)
                dot(x, y, mast + t, WHITE if edge else (PALE if x < 2 else HAZE), 2)
    hx, hy, hz = ux * 6, uy * 6, mast + 3
    ang = frame * 30 + 18
    for b in range(3):
        a = math.radians(ang + b * 120)
        ca, sa = math.cos(a), math.sin(a)
        for k in range(0, blade * 2):
            q = k / 2
            wd = 2.6 * (1 - q / blade) + 1.2 if q > 4 else 1.4
            for n in range(int(-wd * 2), int(wd * 2) + 1):
                m = n / 2 + wd * .35                        # the blade is wider behind its leading edge
                u, v = ca * q - sa * m * .9, sa * q + ca * m * .9
                tip = q > blade - 5
                c = (RED if n > 0 else CORAL) if tip else (WHITE if n < -wd * .3 else PALE if n < wd * .9 else HAZE)
                if uy:
                    dot(u, hy + uy, hz + v, c, 1 if uy > 0 else -1)
                else:
                    dot(hx + ux + m * .35, u * .55, hz + v * .9, c, 8)
    for z in range(-2, 3):
        for s in range(-2, 3):
            if z * z + s * s <= 5 and uy >= 0:
                if uy:
                    dot(s, hy + 2, hz + z, GREY if z < 0 or s > 1 else MIST, 4)
                else:
                    dot(hx + ux * 2 + (s * .6), 1, hz + z, GREY if z < 0 else MIST, 10)
    # coloured outline: slate on the lit side, navy on the far side
    full = {(x, y) for y in range(TH) for x in range(TW) if p[x, y][3]}
    ring = {}
    for x, y in full:
        for i, j in ((1, 0), (0, 1), (-1, 0), (0, -1)):
            if (x + i, y + j) not in full:
                ring[x + i, y + j] = max(ring.get((x + i, y + j), 0), 2 if (i, j) in ((1, 0), (0, 1)) else 1)
    for (x, y), k in ring.items():
        if 0 <= x < TW and 0 <= y < TH:
            p[x, y] = a4(SLATE if k == 1 else NAVY)
    if spin:                                                # two thin arcs of air at the rim
        for a in range(0, 360, 3):
            if a % 120 < 34:
                r = blade + 2
                u, v = math.cos(math.radians(a + ang + 40)) * r, math.sin(math.radians(a + ang + 40)) * r
                X, Y = int(round(cx + u)), int(round(gy + hy - hz - v))
                if uy and 0 <= X < TW and 0 <= Y < TH and not p[X, Y][3]:
                    p[X, Y] = a4(WHITE)
        if ux:                                              # edge on: air streaks past the blades, and the lamp on the nacelle is lit
            X = int(cx + hx + ux * 5)
            for k, (o, n) in enumerate(((-blade + 2, 7), (-3, 9), (blade - 8, 7))):
                for q in range(n):
                    x, y = X + ux * (2 * (k % 2)), int(gy - hz + o + q)
                    if 0 <= x < TW and not p[x, y][3]:
                        p[x, y] = a4(WHITE)
            for q in range(4):
                p[cx - ux * 4 + q % 2, int(gy - mast - 6) + q // 2] = a4((248, 208, 48))
    return im


# ------------------------------------------------------------------ wind
def combed(d, frame=0):
    """open grass with the wind over it: light and dark streaks running downwind (0 north, 1 east, 2 south, 3 west)"""
    im = Image.new("RGBA", (T, T), a4(G0))
    p = im.load()
    rows = ["..LLLLLLLLLL....", "LLDDDDDDDDDDLL..", "..............L.", "............LL..", "................", "LLLL......LLLLLL",
            "DDDDLL..LLDDDDDD", "......LL........", "................", "....LLLLLLLLL...", "LLLLDDDDDDDDDLLL", "D.............DD", "................",
            "..LLLLLL....LLLL", "LLDDDDDDLLLLDDDD", "................"]
    for across, r in enumerate(rows):
        for k, c in enumerate(r):
            if c != ".":
                x, y = (k + frame * 4) % T, across
                X, Y = {1: (x, y), 3: (15 - x, y), 2: (y, x), 0: (y, 15 - x)}[d]
                p[X, Y] = a4(G2 if c == "L" else G1)
    return im


def boulder():
    """the game's own Strength boulder, its browns swapped one for one for General palette 3's rock colours"""
    im = Image.open(os.path.join(PICS, "misc", "pushable_boulder.png")).convert("RGB")
    cols = sorted({c for _, c in im.getcolors()} - {im.getpixel((0, 0))}, key=sum)
    ramp = [(98, 65, 82), (131, 90, 90), (156, 115, 115), (189, 148, 139), (222, 180, 164), (238, 213, 205)]
    m = {c: ramp[min(len(ramp) - 1, round(i * (len(ramp) - 1) / max(1, len(cols) - 1)))] for i, c in enumerate(cols)}
    out = new()
    for y in range(16):
        for x in range(16):
            c = im.getpixel((x, y))
            if c in m:
                out.putpixel((x, y), a4(m[c]))
    return out


def rail(v):
    """sleepers and two rails on grass"""
    im = new()
    d = ImageDraw.Draw(im)
    for k in (1, 9):
        if v:
            d.rectangle((2, k, 13, k + 3), fill=a4((156, 115, 115))), d.line((2, k + 4, 13, k + 4), fill=a4((98, 65, 82)))
        else:
            d.rectangle((k, 4, k + 3, 13), fill=a4((156, 115, 115))), d.line((k, 14, k + 3, 14), fill=a4((98, 65, 82)))
    for k in (4, 11) if v else (6, 11):
        d.line((k, 0, k, 15) if v else (0, k, 15, k), fill=a4((213, 213, 213)))
        d.line((k + 1, 0, k + 1, 15) if v else (0, k + 1, 15, k + 1), fill=a4((131, 131, 139)))
    return im


def sail_cart():
    """a flat wagon with a square sail, 16x28: it stands on one cell and its sail rises over the next"""
    im = new(16, 30)
    d = ImageDraw.Draw(im)
    d.rectangle((1, 17, 14, 23), fill=a4((222, 148, 115))), d.rectangle((1, 24, 14, 27), fill=a4((164, 98, 90)))
    d.line((1, 20, 14, 20), fill=a4((164, 98, 90))), d.rectangle((2, 27, 4, 29), fill=a4((65, 57, 49))), d.rectangle((11, 27, 13, 29), fill=a4((65, 57, 49)))
    d.line((0, 17, 0, 27), fill=a4((106, 90, 90))), d.line((15, 17, 15, 27), fill=a4((65, 57, 49))), d.line((1, 28, 14, 28), fill=a4((65, 57, 49))) if False else None
    d.rectangle((7, 0, 8, 20), fill=a4((106, 90, 90)))
    d.rectangle((2, 2, 13, 14), fill=a4(WHITE)), d.rectangle((10, 2, 13, 14), fill=a4(PALE)), d.rectangle((2, 12, 13, 14), fill=a4(MIST))
    d.rectangle((1, 1, 14, 1), fill=a4(GREY)), d.rectangle((1, 15, 14, 15), fill=a4(SLATE)), d.line((1, 2, 1, 14), fill=a4(GREY)), d.line((14, 2, 14, 14), fill=a4(SLATE))
    d.polygon([(8, 4), (5, 9), (8, 9), (6, 13), (11, 7), (8, 7), (9, 4)], fill=a4((248, 208, 48)))
    return im


# ------------------------------------------------------------------ gates, sockets, cables
STEEL = ((200, 208, 216), (160, 168, 184), (96, 104, 128), (72, 72, 96))            # the hidden base's generator greys


def gate(colour, is_open, across="h"):
    """one-cell barrier between two lamp posts. across h: the bar runs left to right (you walk north or south through it)"""
    lt, md, dk = COL[colour]
    im = new(16, 22)                                       # 6 px rise over the cell above
    d = ImageDraw.Draw(im)
    L, M, D, K = [a4(c) for c in STEEL]

    def post(x, y):
        d.rectangle((x, y + 2, x + 3, y + 12), fill=M), d.line((x, y + 2, x, y + 12), fill=L), d.line((x + 3, y + 2, x + 3, y + 12), fill=D)
        d.rectangle((x, y - 1, x + 3, y + 2), fill=a4(md if not is_open else lt)), d.line((x, y - 1, x + 2, y - 1), fill=a4(lt if not is_open else WHITE))
        d.line((x, y + 13, x + 3, y + 13), fill=K), d.line((x + 3, y, x + 3, y + 2), fill=a4(dk))
    if across == "h":
        if not is_open:
            for x in range(4, 12):
                for y in range(9, 16):
                    c = L if y == 9 else K if y == 15 else a4(md if ((x + y) // 3) % 2 else (248, 248, 248))
                    im.putpixel((x, y), c)
        post(0, 6), post(12, 6)
    else:
        def stub(y):
            d.rectangle((6, y + 2, 9, y + 7), fill=M), d.line((6, y + 2, 6, y + 7), fill=L), d.line((9, y + 2, 9, y + 7), fill=D), d.line((6, y + 8, 9, y + 8), fill=K)
            d.rectangle((6, y - 1, 9, y + 2), fill=a4(lt if is_open else md)), d.line((6, y - 1, 8, y - 1), fill=a4(WHITE if is_open else lt)), d.line((9, y, 9, y + 2), fill=a4(dk))
        stub(1)
        if not is_open:                                    # the bar seen end on: its top, running from post to post
            for y in range(3, 16):
                for x in range(5, 11):
                    im.putpixel((x, y), L if x == 5 else K if x == 10 else a4(md if (y // 3) % 2 else (248, 248, 248)))
        stub(13)
    return im


def socket(colour, live=False):
    """a floor hatch with its colour round it. Live: the plug is in and the ring is lit"""
    lt, md, dk = COL[colour]
    im = new()
    d = ImageDraw.Draw(im)
    d.rectangle((1, 1, 14, 14), fill=a4(STEEL[3]))
    d.rectangle((2, 2, 13, 13), fill=a4(lt if live else md)), d.line((2, 13, 13, 13), fill=a4(dk)), d.line((13, 3, 13, 13), fill=a4(dk))
    d.rectangle((4, 4, 11, 11), fill=a4(STEEL[2])), d.line((4, 4, 11, 4), fill=a4(STEEL[3])), d.line((4, 4, 4, 11), fill=a4(STEEL[3]))
    if live:
        d.rectangle((5, 5, 10, 10), fill=a4((248, 248, 248))), d.rectangle((5, 9, 10, 10), fill=a4(STEEL[1]))
        d.polygon([(8, 5), (6, 8), (8, 8), (7, 10), (10, 7), (8, 7)], fill=a4((248, 168, 88)))
    else:
        for x in (6, 9):
            d.rectangle((x, 6, x, 9), fill=a4((32, 32, 48)))
    return im


CABLE = {"orange": ((248, 168, 88), (224, 112, 48), (160, 72, 48)), "white": ((248, 248, 248), (200, 208, 216), (96, 104, 128)),
         "navy": ((152, 208, 248), (72, 72, 96), (32, 32, 48))}
BAND = {"orange": (ORANGE, CORAL, RED), "white": (WHITE, PALE, HAZE), "navy": (SLATE, NAVY, (41, 49, 90)), "red": (CORAL, (222, 106, 98), RED),
        "blue": ((115, 189, 246), (98, 172, 238), SLATE), "yellow": (WHITE, (248, 208, 88), (200, 144, 56)), "green": (PALE, MIST, HAZE)}


def cable(colour, sides):
    """a cable lying on one cell. sides: two of N E S W, or one for an end"""
    lt, md, dk = CABLE[colour]
    im = new()
    p = im.load()
    body = set()
    for s in sides:
        for k in range(0, 9):
            for w in range(4):
                body.add({"N": (6 + w, k), "S": (6 + w, 15 - k), "W": (k, 6 + w), "E": (15 - k, 6 + w)}[s])
    if set(sides) in ({"N", "E"}, {"N", "W"}, {"S", "E"}, {"S", "W"}):                           # round the bend
        cx, cy = (9 if "E" in sides else 6), (9 if "S" in sides else 6)
        ox, oy = (6 if "E" in sides else 9), (6 if "S" in sides else 9)
        body.discard((ox, oy))
    for x, y in body:
        if (x, y - 1) not in body and "y" != 0 and y - 1 >= 0 or (x - 1, y) not in body and x > 0:
            c = lt
        elif (x + 1, y) not in body and x < 15 or (x, y + 1) not in body and y < 15:
            c = dk
        else:
            c = md
        p[x, y] = a4(c)
    for x, y in sorted(body):                                                                   # shadow on the deck
        for q in ((x + 1, y + 1),):
            if q not in body and q[0] < 16 and q[1] < 16:
                p[q] = a4((72, 72, 96))
    return im


def plug(colour):
    """the plug in the player's hand, drawn at the feet"""
    lt, md, dk = CABLE[colour]
    im = new(8, 8)
    d = ImageDraw.Draw(im)
    d.rectangle((1, 1, 6, 5), fill=a4(md)), d.line((1, 1, 6, 1), fill=a4(lt)), d.line((1, 6, 6, 6), fill=a4(dk)), d.rectangle((2, 7, 2, 7), fill=a4(STEEL[0])), d.rectangle((5, 7, 5, 7), fill=a4(STEEL[0]))
    return im


# ------------------------------------------------------------------ sheets
BG, FG, DIM, HEAD = (30, 32, 42), (236, 236, 240), (164, 170, 190), (248, 208, 120)


def font(n, bold=False):
    for f in ("/System/Library/Fonts/HelveticaNeue.ttc",):
        try:
            return ImageFont.truetype(f, n, index=1 if bold else 0)
        except OSError:
            pass
    return ImageFont.load_default(size=n)


class Sheet:
    def __init__(self, w, h, title, sub):
        self.im = Image.new("RGB", (w, h), BG)
        self.d = ImageDraw.Draw(self.im)
        self.d.text((28, 18), title, fill=FG, font=font(40, True))
        self.d.text((28, 70), sub, fill=DIM, font=font(22))

    def pic(self, im, x, y, k=3, caption=None):
        if caption:
            self.d.text((x, y), caption, fill=FG, font=font(22, True))
            y += 32
        self.im.paste(im.convert("RGB").resize((im.width * k, im.height * k), Image.NEAREST), (x, y))
        return x, y

    def notes(self, x, y, w, blocks, size=20):
        f, b = font(size), font(size + 2, True)
        for head, lines in blocks:
            self.d.text((x, y), head, fill=HEAD, font=b)
            y += size + 12
            for t in lines:
                self.d.ellipse((x + 2, y + size // 2 - 1, x + 7, y + size // 2 + 4), fill=FG)
                row = ""
                for word in t.split():
                    if self.d.textlength(row + " " + word, font=f) > w - 18 and row:
                        self.d.text((x + 18, y), row, fill=FG, font=f)
                        y, row = y + size + 6, word
                    else:
                        row = (row + " " + word).strip()
                self.d.text((x + 18, y), row, fill=FG, font=f)
                y += size + 11
            y += 12
        return y

    def tag(self, x, y, t, fill=(30, 32, 42), ink=FG, r=13):
        self.d.ellipse((x - r, y - r, x + r, y + r), fill=fill, outline=(255, 255, 255))
        f = font(r + 4, True)
        self.d.text((x, y), t, fill=ink, font=f, anchor="mm")

    def label(self, x, y, t, size=16):
        f = font(size, True)
        w = self.d.textlength(t, font=f)
        self.d.rectangle((x - w / 2 - 5, y - size / 2 - 4, x + w / 2 + 5, y + size / 2 + 4), fill=(24, 26, 36))
        self.d.text((x, y), t, fill=FG, font=f, anchor="mm")

    def line(self, pts, col=(255, 255, 255), w=5):
        self.d.line(pts, fill=(20, 22, 30), width=w + 4, joint="curve")
        self.d.line(pts, fill=col, width=w, joint="curve")

    def save(self, name):
        p = os.path.join(HERE, "mockups", name)
        self.im.save(p, optimize=True)
        print("wrote", p, self.im.size)


# ------------------------------------------------------------------ budget and palette check
def tiles_of(im, seen=None):
    """unique 8x8 tiles of an RGBA picture, flips merged, with the colours each uses"""
    out = {} if seen is None else seen
    im = im.convert("RGBA")
    for y in range(0, im.height - im.height % 8, 8):
        for x in range(0, im.width - im.width % 8, 8):
            t = im.crop((x, y, x + 8, y + 8))
            if not t.getextrema()[3][1]:
                continue
            k = min(t.tobytes(), t.transpose(0).tobytes(), t.transpose(1).tobytes(), t.transpose(0).transpose(1).tobytes())
            out[k] = {c[:3] for _, c in t.getcolors() if c[3]}
    return out
