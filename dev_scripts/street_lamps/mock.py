#!/usr/bin/env python3
"""Z7 street lamps and cones: V1 mockups on real maps, day and night. Nothing is installed.

usage: mock.py TREE OUTDIR        (TREE: `git archive origin/dev` extract; see README in this folder)

Sheets written to OUTDIR:
    z7_pieces.png       the supplied lamps and cone, cut as they are, on Tosa Port cobble and Timah grass
    z7_tosa_port.png    the jetty's two lamps, before / after, day and night
    z7_timah.png        Timah City's eight lamps, before / after, day and night
    z7_night_safari.png the Plaza's lamps as Rustboro's lamp in the Safari greens, before / after
    z7_cones.png        every cone metatile, before / after
and z7_report.txt with tile, metatile and palette counts per tileset.
"""
import os
import sys
from collections import defaultdict

from PIL import Image, ImageDraw

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pieces as P  # noqa: E402
import ts  # noqa: E402

SCALE = 3
SHADOW_RGB, SHADOW_A = (61, 61, 65), 0.5


def lum(c):
    return 0.30 * c[0] + 0.59 * c[1] + 0.11 * c[2]


def dist(a, b):
    return sum((a[k] - b[k]) ** 2 for k in range(3)) ** 0.5


def fit(src, pool):
    """Map src colours onto distinct pool entries, keeping light-to-dark order (monotone DP).

    pool: list of (key, colour). Returns {src colour: key}.
    """
    s = sorted(set(src), key=lum)
    p = sorted(pool, key=lambda kc: lum(kc[1]))
    n, m = len(s), len(p)
    INF = float("inf")
    best = [[INF] * (m + 1) for _ in range(n + 1)]
    take = [[False] * (m + 1) for _ in range(n + 1)]
    for j in range(m + 1):
        best[0][j] = 0
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            skip = best[i][j - 1]
            use = best[i - 1][j - 1] + dist(s[i - 1], p[j - 1][1])
            if use <= skip:
                best[i][j], take[i][j] = use, True
            else:
                best[i][j] = skip
    out, i, j = {}, n, m
    while i > 0:
        if take[i][j]:
            out[s[i - 1]] = p[j - 1][0]
            i, j = i - 1, j - 1
        else:
            j -= 1
    return out


class LampPalette:
    """A lamp's palette in one tileset: slot colours (existing + any vanilla colours put in free slots) and lights."""

    def __init__(self, n, base, lights, free, extra_pool=(), name=""):
        self.n, self.name = n, name
        self.cols = list(base)
        self.lights = set(lights)
        self.free = list(free)
        self.extra_pool = list(extra_pool)
        self.added = {}

    def map(self, src, lit=(), lit_slots=(), keep=()):
        """src colours -> slot index. Unlit colours fit over existing slots (and vanilla extras in free slots);
        lit colours take lit_slots, set to the nearest vanilla/existing colour."""
        skip = set(lit_slots) | {0}
        pool = [(i, c) for i, c in enumerate(self.cols) if i not in skip and i not in self.lights and (not keep or i in keep)]
        pool += [(("x", c), c) for c in self.extra_pool if c not in [pc for _, pc in pool]]
        m = fit([c for c in src if c not in lit], pool)
        out = {}
        for c, k in m.items():
            if isinstance(k, tuple):
                slot = self.free.pop(0)
                self.cols[slot] = k[1]
                self.added[slot] = k[1]
                k = slot
            out[c] = k
        everything = [c for c in self.cols if c != (0, 0, 0)] + self.extra_pool
        for c, slot in zip(sorted(lit, key=lum), lit_slots):
            near = min(everything, key=lambda e: dist(e, c))
            self.cols[slot] = near
            self.lights.add(slot)
            out[c] = slot
        return out


# --------------------------------------------------------------------------------------------------------- scene

class Scene:
    """A map area as an index buffer (palette key, index), lamps composited, then coloured for day or night."""

    def __init__(self, tree, layout, area, label):
        self.label = label
        L, self.w, self.h, self.cells = tree.layout(layout)
        self.pair = tree.pair(L["primary_tileset"], L["secondary_tileset"])
        self.secondary = L["secondary_tileset"]
        self.x0, self.y0, self.x1, self.y1 = area
        self.override = {}            # (x, y) -> metatile id, or ("bottom", id)
        self.placed = []              # (x, y, grid of None / SHADOW / (palkey, idx))
        self.lamp_pals = {}           # palkey -> LampPalette
        self.sprites = []             # (x px, y px, image) in map pixels
        self.notes = []
        self.moved = []               # (old base cell, new foot cell)

    # ---- ground
    def _ground(self):
        W, H = (self.x1 - self.x0) * 16, (self.y1 - self.y0) * 16
        buf = [[(0, 0)] * W for _ in range(H)]
        for y in range(self.y0, self.y1):
            for x in range(self.x0, self.x1):
                v = self.override.get((x, y), self.cells[y * self.w + x] & 0x3FF)
                layers, strip = (0, 1), None
                if isinstance(v, tuple):
                    if v[0] == "strip":                      # both layers, minus top-layer tiles in palette v[2]
                        strip, v = v[2], v[1]
                    else:
                        layers, v = (0,), v[1]
                m = self.pair.meta(v)
                for li in layers:
                    for q in range(4):
                        e = m[li * 4 + q]
                        t = self.pair.tile(e & 0x3FF)
                        hf, vf, pn = e >> 10 & 1, e >> 11 & 1, e >> 12
                        if li and strip is not None and pn == strip:
                            continue
                        ox, oy = (x - self.x0) * 16 + (q % 2) * 8, (y - self.y0) * 16 + (q // 2) * 8
                        for yy in range(8):
                            for xx in range(8):
                                c = t[(7 - yy if vf else yy) * 8 + (7 - xx if hf else xx)]
                                if c == 0 and li:
                                    continue
                                buf[oy + yy][ox + xx] = (pn, c)
        return buf

    def pal(self, key, night):
        if isinstance(key, str):
            lp = self.lamp_pals[key]
            cols, lights = lp.cols, lp.lights
        else:
            src = self.pair.p if key < 6 or self.pair.s is None else self.pair.s
            cols, lights = (self.pair.pal(key)), set(src.pla.get(key, []))
        return ts.night(cols, lights) if night else cols

    def shade(self, key, idx):
        """Ground colour under a 50% shadow, snapped to the ground's own palette."""
        cols = self.pal(key, False)
        c = cols[idx]
        want = tuple(c[k] * (1 - SHADOW_A) + SHADOW_RGB[k] * SHADOW_A for k in range(3))
        return key, min(range(1, 16), key=lambda i: dist(cols[i], want))

    def render(self, night=False, after=True):
        buf = self._ground() if after else self._before()
        if after:
            for x, y, grid in self.placed:
                ox, oy = (x - self.x0) * 16, (y - self.y0) * 16
                for yy in range(16):
                    for xx in range(16):
                        v = grid[yy][xx]
                        Y, X = oy + yy, ox + xx
                        if v is None or not (0 <= Y < len(buf) and 0 <= X < len(buf[0])):
                            continue
                        buf[Y][X] = self.shade(*buf[Y][X]) if v == P.SHADOW else v
        H, W = len(buf), len(buf[0])
        img = Image.new("RGB", (W, H))
        px = img.load()
        cache = {}
        for y in range(H):
            for x in range(W):
                k, i = buf[y][x]
                if k not in cache:
                    cache[k] = self.pal(k, night)
                px[x, y] = cache[k][i]
        for sx, sy, spr in self.sprites:
            s = spr if not night else tint(spr)
            img.paste(s, (sx - self.x0 * 16, sy - self.y0 * 16), s)
        return img

    def _before(self):
        saved, saved_ov = self.placed, self.override
        self.override = {}
        buf = self._ground()
        self.override = saved_ov
        return buf

    # ---- lamps
    def remove(self, cells, ground=None):
        """Old lamp cells: keep only their bottom layer (or draw another metatile there)."""
        for xy in cells:
            self.override[xy] = ground if ground is not None else ("bottom", self.cells[xy[1] * self.w + xy[0]] & 0x3FF)

    def place(self, x, y, cellmap, palkey, mapping):
        """cellmap {(col,row): 16x16 grid of None/SHADOW/(r,g,b)} with its top-left at map cell (x, y)."""
        for (c, r), g in cellmap.items():
            grid = [[None if v is None else P.SHADOW if v == P.SHADOW else (palkey, mapping[v]) for v in row] for row in g]
            self.placed.append((x + c, y + r, grid))
            cx, cy = x + c, y + r
            top = self.pair.meta(self.cells[cy * self.w + cx] & 0x3FF)[4:]
            if (cx, cy) not in self.override and any(e & 0x3FF for e in top):
                self.notes.append(f"({cx},{cy}) already has a top layer ({self.cells[cy * self.w + cx] & 0x3FF:#x}): merge")

    def player(self, x, y):
        self.sprites.append((x * 16, y * 16 - 16, PLAYER))


def tint(img):
    out = img.copy()
    px = out.load()
    for y in range(out.height):
        for x in range(out.width):
            r, g, b, a = px[x, y]
            if a:
                px[x, y] = (int(r * ts.TINT_NIGHT[0]), int(g * ts.TINT_NIGHT[1]), int(b * ts.TINT_NIGHT[2]), a)
    return out


PLAYER = None


def load_player(tree):
    global PLAYER
    im = Image.open(f"{tree.root}/graphics/object_events/pics/people/brendan/walking.png")
    fr = im.crop((0, 0, 16, 32)).convert("RGBA")
    pal = im.getpalette()[:3]
    px = fr.load()
    src = im.crop((0, 0, 16, 32)).load()
    for y in range(32):
        for x in range(16):
            if src[x, y] == 0:
                px[x, y] = (0, 0, 0, 0)
    PLAYER = fr


# --------------------------------------------------------------------------------------------------------- tiles

def flips(t):
    rows = [t[i * 8:i * 8 + 8] for i in range(8)]
    return min(tuple(v for r in rr for v in (r[::-1] if h else r)) for rr in (rows, rows[::-1]) for h in (0, 1))


def count_tiles(scenes):
    """Unique 8x8 tiles the new pieces need, per tileset: lamp tiles (top layer) and ground-with-shadow tiles."""
    per = defaultdict(lambda: (set(), set(), set()))
    for sc in scenes:
        lamp_t, shadow_t, metas = per[sc.secondary]
        ground = sc._ground()
        for x, y, grid in sc.placed:
            ox, oy = (x - sc.x0) * 16, (y - sc.y0) * 16
            key = []
            for q in range(4):
                qx, qy = (q % 2) * 8, (q // 2) * 8
                t = tuple(grid[qy + yy][qx + xx] for yy in range(8) for xx in range(8))
                lam = tuple(v[1] if isinstance(v, tuple) else 0 for v in t)
                if any(lam):
                    lamp_t.add(flips(lam))
                if P.SHADOW in t:
                    g = tuple(sc.shade(*ground[oy + qy + yy][ox + qx + xx]) if t[yy * 8 + xx] == P.SHADOW
                              else ground[oy + qy + yy][ox + qx + xx] for yy in range(8) for xx in range(8))
                    shadow_t.add(flips(tuple(k * 16 + i if isinstance(k, int) else i for k, i in g)))
                key.append(lam)
            metas.add((sc.cells[y * sc.w + x] & 0x3FF, tuple(key)))
    return per


# --------------------------------------------------------------------------------------------------------- output

def label(img, text, h=14):
    out = Image.new("RGB", (img.width, img.height + h), (255, 255, 255))
    out.paste(img, (0, h))
    ImageDraw.Draw(out).text((2, 1), text, fill=(0, 0, 0))
    return out


def grid_sheet(title, rows, path, gap=8, scale=SCALE):
    """rows: list of lists of (caption, image)."""
    rows = [[label(im.resize((im.width * scale, im.height * scale), Image.NEAREST), cap) for cap, im in r] for r in rows]
    W = max(sum(i.width for i in r) + gap * (len(r) + 1) for r in rows)
    H = sum(max(i.height for i in r) + gap for r in rows) + 30
    out = Image.new("RGB", (W, H), (238, 238, 238))
    d = ImageDraw.Draw(out)
    d.text((gap, 8), title, fill=(0, 0, 0))
    y = 26
    for r in rows:
        x = gap
        for im in r:
            out.paste(im, (x, y))
            x += im.width + gap
        y += max(i.height for i in r) + gap
    out.save(path)
    return path


def day_night(sc, cap):
    return [(f"{cap}: before, day", sc.render(False, False)), (f"after, day", sc.render(False)),
            (f"before, night", sc.render(True, False)), (f"after, night", sc.render(True))]


# --------------------------------------------------------------------------------------------------------- places

GENERAL_GREYS = [(255, 255, 255), (222, 230, 238), (189, 205, 230), (156, 180, 222), (131, 131, 139), (98, 98, 123),
                 (65, 74, 106), (41, 49, 90),                        # vanilla General palette 5
                 (213, 213, 213), (189, 189, 189), (164, 164, 164)]   # and palette 3's neutral greys
LAMP_SRC = P.METAL + [P.GLASS[0]]

CONES = {   # tileset: (cone metatiles, layout to show it in)
    "gTileset_ChanguAirport": ([0x2F0, 0x30F], "ChanguAirport_Layout"),
    "gTileset_ColdStorage": ([0x283, 0x284], "ColdStorageTest_Layout"),
    "gTileset_DesalinationPlant": ([0x214, 0x2EE, 0x2EF], "Route315_Layout"),
    "gTileset_DesalinationSite": ([0x293], "DesalinationPlant_Site_Layout"),
    "gTileset_InkaGym": ([0x2ED], None),
    "gTileset_KantuFallsBuilding": ([0x22F], "KantuFalls_Building_Layout"),
    "gTileset_KantuFallsDigging": ([0x20F], "KantuFalls_Pegs_Layout"),
    "gTileset_PowerPlantTurbines": ([0x29F], None),
    "gTileset_TosaPort": ([0x2EE, 0x2EF], "InkaCity_Layout"),
    "gTileset_TosaReserveWells": ([0x202], "NorthTosaReserve_Pegs_Layout"),
}


def find(sc, ids):
    return [(i % sc.w, i // sc.w) for i, v in enumerate(sc.cells) if v & 0x3FF in ids]


def tosa_port(tree):
    sc = Scene(tree, "TosaPort_Layout", (19, 26, 28, 38), "Tosa Port jetty")
    t = sc.pair.s
    lp = LampPalette(12, t.pals[12], t.pla.get(12, []), free=[], name="TosaPort pal 12")
    m = lp.map(LAMP_SRC + P.GLASS_LIT, lit=P.GLASS_LIT, lit_slots=(12, 15), keep={1, 2, 7, 8, 9, 10, 11})
    sc.lamp_pals["tp"] = lp
    # old lamps: right one (pole col 25 rows 30-31, head over 24,30); left one (pole col 22 rows 32-33, head over 23,32).
    # New ones keep the head where the old head was; the pole runs one cell lower, so the foot is a row further down.
    sc.remove([(24, 30), (23, 32)], ground=0x3C3)                 # plain jetty floor
    sc.remove([(25, 30), (25, 31)], ground=0x3CB)                 # plain right edge
    sc.remove([(22, 32), (22, 33)], ground=("bottom", 0x3BE))     # plain left edge (3BE without its pole)
    sc.place(24, 30, P.lamp("overhang left"), "tp", m)            # foot (25, 32)
    sc.place(22, 32, P.lamp("overhang right"), "tp", m)           # foot (22, 34)
    sc.player(23, 34)
    return sc, m, lp


def timah(tree, x0, y0, x1, y1, cap):
    sc = Scene(tree, "TimahCity_Layout", (x0, y0, x1, y1), cap)
    t = sc.pair.s
    lp = LampPalette(6, t.pals[6], t.pla.get(6, []), free=list(range(10, 16)), extra_pool=GENERAL_GREYS,
                     name="Lilycove pal 6")
    m = lp.map(LAMP_SRC + P.GLASS_LIT, lit=P.GLASS_LIT, lit_slots=(1, 2))
    sc.lamp_pals["ly"] = lp
    for bx, by in find(sc, {0x3C0}):                              # head right: pole x, head over x+1
        if x0 <= bx < x1 and y0 <= by < y1:
            sc.remove([(bx, by - 1), (bx + 1, by - 1), (bx, by)])
            sc.place(bx, by - 1, P.lamp("overhang right"), "ly", m)   # head where it was, foot one row lower
            sc.moved.append(((bx, by), (bx, by + 1)))
    for bx, by in find(sc, {0x3C3}):                              # head left: pole x, head over x-1
        if x0 <= bx < x1 and y0 <= by < y1:
            sc.remove([(bx - 1, by - 1), (bx, by - 1), (bx, by)])
            sc.place(bx - 1, by - 1, P.lamp("overhang left"), "ly", m)
            sc.moved.append(((bx, by), (bx, by + 1)))
    return sc, m, lp


def rustboro_lamp(tree):
    """Vanilla Rustboro lamp (1x2) as {(0,0),(0,1)} grids of pal-5 colours; ground shadow marked SHADOW."""
    p = tree.pair("gTileset_General", "gTileset_Rustboro")
    pal5 = p.pal(5)
    out = {}
    for row, mid in enumerate((0x212, 0x21A)):
        g = [[None] * 16 for _ in range(16)]
        for q in range(4):
            e = p.meta(mid)[4 + q]
            t = p.tile(e & 0x3FF)
            hf, vf = e >> 10 & 1, e >> 11 & 1
            for y in range(8):
                for x in range(8):
                    c = t[(7 - y if vf else y) * 8 + (7 - x if hf else x)]
                    if c:
                        Y, X = (q // 2) * 8 + y, (q % 2) * 8 + x
                        g[Y][X] = P.SHADOW if (row == 1 and c == 5 and Y >= 11 and X >= 11) else pal5[c]
        out[(0, row)] = g
    return out, pal5


def night_safari(tree):
    sc = Scene(tree, "NightSafari_Plaza_Layout", (5, 1, 36, 21), "Night Safari Plaza")
    t = sc.pair.s
    lp = LampPalette(12, t.pals[12], t.pla.get(12, []), free=[], name="NightSafari pal 12")
    sc.lamp_pals["ns"] = lp
    lamp, pal5 = rustboro_lamp(tree)
    # 1:1, dark to light: Rustboro's navy ramp onto the Safari greens; its two glass colours onto the Safari's lights
    m = {pal5[8]: 1, pal5[7]: 2, pal5[6]: 3, pal5[5]: 4, pal5[2]: 5, pal5[4]: 6}
    heads = {0x203, 0x204, 0x20E, 0x20F, 0x258, 0x259, 0x25E, 0x260, 0x261, 0x28D, 0x2AD}
    for x, y in find(sc, heads):
        if (x, y - 1) in [(a, b) for a, b in find(sc, heads)]:
            continue                                               # lower cell of a lamp found already
        here = sc.cells[y * sc.w + x] & 0x3FF
        sc.remove([(x, y)], ground=("strip", here, 12))            # head cell keeps its ground and pond edge, minus the lantern
        below = sc.cells[(y + 1) * sc.w + x] & 0x3FF
        sc.remove([(x, y + 1)], ground=("strip", below, 12))       # the base too (its ground is in the bottom layer)
        sc.place(x, y, lamp, "ns", m)
    return sc, m, lp


def cone_scenes(tree):
    out = []
    for tsname, (ids, layout) in CONES.items():
        if layout is None:
            continue
        sc = Scene(tree, layout, (0, 0, 1, 1), tsname[9:])
        pts = find(sc, set(ids))
        if not pts:
            continue
        x, y = pts[0]
        sc.x0, sc.y0 = max(0, x - 3), max(0, y - 2)
        sc.x1, sc.y1 = min(sc.w, sc.x0 + 7), min(sc.h, sc.y0 + 5)
        m = fit(P.CONE, [(i, c) for i, c in enumerate(sc.pair.pal(1)) if i])
        for cx, cy in pts:
            if sc.x0 <= cx < sc.x1 and sc.y0 <= cy < sc.y1:
                sc.remove([(cx, cy)])
                sc.place(cx, cy, {(0, 0): P.cell("cone")}, 1, m)
        out.append(sc)
    return out


# the sheet's own colours, for comparison: one palette holding the lamp and the cone (glass lit as elsewhere)
_RAW_COLS = [(248, 200, 40)] + P.METAL + P.GLASS + [c for c in P.CONE if c not in P.METAL]
RAW = LampPalette(0, _RAW_COLS + [(0, 0, 0)] * (16 - len(_RAW_COLS)), [0], free=[], name="sheet colours")
RAW.lights |= {_RAW_COLS.index(c) for c in P.GLASS_LIT}
RAW_MAP = {c: i for i, c in enumerate(_RAW_COLS) if i}


def pieces_sheet(tree, tp_map, tp_pal, ly_map, ly_pal):
    rows = []
    for layout, area, key, lp, m, cap, ground in (
            ("TosaPort_Layout", (0, 0, 13, 5), "tp", tp_pal, tp_map, "Tosa Port cobble, recoloured (palette 12)", 0x211),
            ("TimahCity_Layout", (0, 0, 13, 5), "ly", ly_pal, ly_map, "Timah grass, recoloured (Lilycove palette 6)", 0x001),
            ("TimahCity_Layout", (0, 0, 13, 5), "raw", RAW, None, "Timah grass, the sheet's own colours (cone V2)", 0x001)):
        sc = Scene(tree, layout, area, cap)
        sc.lamp_pals[key] = lp
        sc.override = {(x, y): ground for x in range(sc.x0, sc.x1) for y in range(sc.y0, sc.y1)}
        if m is None:
            m = RAW_MAP
        x, y = sc.x0 + 1, sc.y0 + 1
        sc.place(x, y, P.lamp("overhang left"), key, m)
        sc.place(x + 3, y, P.lamp("overhang right"), key, m)
        sc.place(x + 6, y, P.lamp("T double"), key, m)
        sc.player(x + 10, y + 2)
        if key == "raw":
            sc.place(x + 11, y + 2, {(0, 0): P.cell("cone")}, "raw", RAW_MAP)
        else:
            cone_m = fit(P.CONE, [(i, c) for i, c in enumerate(sc.pair.pal(1)) if i])
            sc.place(x + 11, y + 2, {(0, 0): P.cell("cone")}, 1, cone_m)
        rows.append([(cap + ", day", sc.render(False)), ("night", sc.render(True))])
        if key == "raw":
            sc.lamp_pals["raw"] = RAW
    return rows


def main():
    tree, out = ts.Tree(sys.argv[1]), sys.argv[2]
    os.makedirs(out, exist_ok=True)
    load_player(tree)
    report = []
    tp, tp_map, tp_pal = tosa_port(tree)
    tm_scenes = [timah(tree, 16, 5, 27, 12, "Timah Gym steps"), timah(tree, 11, 15, 19, 21, "Timah west"),
                 timah(tree, 30, 12, 38, 18, "Timah east"), timah(tree, 10, 25, 33, 36, "Timah south")]
    tm_scenes[0][0].player(21, 10)
    ns, ns_map, ns_pal = night_safari(tree)
    ns.player(19, 12)
    cones = cone_scenes(tree)
    ly_map, ly_pal = tm_scenes[0][1], tm_scenes[0][2]

    grid_sheet("Z7 V1: the supplied lamps and cone as they are (sheet halved to 1x), player for scale",
               pieces_sheet(tree, tp_map, tp_pal, ly_map, ly_pal), f"{out}/z7_pieces.png")
    grid_sheet("Z7 V1: Tosa Port jetty, both lamps swapped for the overhanging lamp (bases where they were)",
               [day_night(tp, "Tosa Port")[:2], day_night(tp, "Tosa Port")[2:]], f"{out}/z7_tosa_port.png")
    grid_sheet("Z7 V1: Timah City, the eight lamps swapped for the overhanging lamp (bases where they were)",
               [r for sc, _, _ in tm_scenes for r in (day_night(sc, sc.label)[:2], day_night(sc, sc.label)[2:])],
               f"{out}/z7_timah.png", scale=2)
    grid_sheet("Z7 V1: Night Safari Plaza, Rustboro's lamp in the Safari greens",
               [day_night(ns, "Plaza")[:2], day_night(ns, "Plaza")[2:]], f"{out}/z7_night_safari.png")
    grid_sheet("Z7 V1: the supplied cone in place of every cone (General palette 1, as today's cones)",
               [[(sc.label + ", before", sc.render(False, False)), ("after", sc.render(False))] for sc in cones[:5]]
               + [[(sc.label + ", before", sc.render(False, False)), ("after", sc.render(False))] for sc in cones[5:]],
               f"{out}/z7_cones.png")

    every = [tp] + [s for s, _, _ in tm_scenes] + [ns] + cones
    for tsname, (lamp_t, shadow_t, metas) in sorted(count_tiles(every).items()):
        report.append(f"{tsname}: {len(lamp_t)} lamp/cone tiles + {len(shadow_t)} ground-with-shadow tiles, "
                      f"{len(metas)} metatiles")
    old = {"gTileset_TosaPort": {0x3BE, 0x3BF, 0x3C4, 0x3C6, 0x3C9, 0x3CA},
           "gTileset_Lilycove": {0x3B8, 0x3B9, 0x3BA, 0x3BB, 0x3C0, 0x3C3},
           "gTileset_NightSafari": {0x203, 0x204, 0x20E, 0x20F, 0x258, 0x259, 0x25E, 0x260, 0x261, 0x28D, 0x2AD}}
    for tsname, ids in old.items():
        t = tree.ts(tsname)
        users = defaultdict(set)
        for mi, mt in enumerate(t.metas):
            for e in mt:
                if e & 0x3FF >= 512:
                    users[(e & 0x3FF) - 512].add(512 + mi)
        freed = [j for j, u in users.items() if u <= ids]
        report.append(f"{tsname}: the old lamps' {len(ids)} metatiles free {len(freed)} tiles used by nothing else")
    for lp in (tp_pal, ly_pal, ns_pal):
        report.append(f"{lp.name}: slots added {lp.added}, lights {sorted(lp.lights)}, "
                      f"light colours by day {[lp.cols[i] for i in sorted(lp.lights) if i]}")
    report.append(f"Tosa Port lamp colours -> pal 12 slots: {tp_map}")
    report.append(f"Timah lamp colours -> pal 6 slots: {ly_map}")
    for sc in every:
        for a, b in sc.moved:
            report.append(f"{sc.label}: lamp foot (solid) moves from {a} to {b}; {a} becomes walk-behind pole")
        for n in sorted(set(sc.notes)):
            report.append(f"{sc.label}: {n}")
    open(f"{out}/z7_report.txt", "w").write("\n".join(report) + "\n")
    print("\n".join(report))


if __name__ == "__main__":
    main()
