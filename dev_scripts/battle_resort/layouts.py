#!/usr/bin/env python3
"""Battle Resort, round 2: a terraced islet. Land, cliffs, gardens and people come from tilesets already in the game; the buildings are houses.py's.
Drafts only: writes PNGs into mockups/ and touches nothing else.

.venv/bin/python -B dev_scripts/battle_resort/layouts.py [a b quiet route island houses ...]"""
import sys

import houses
import mockups as m
from mockups import FONT, SMALL, grab, key_grass, meta, person, sheet, tag
from PIL import Image, ImageDraw, ImageOps

VV, TR, PN, SL, TP = ("gTileset_" + n for n in ("VictoryVillage", "TosaReserve", "Pinestamp", "Slateport", "TosaPort"))
GRASS = [(115, 197, 164), (164, 213, 197)]


def cut(im):
    """a piece without the grass round it"""
    o = im.convert("RGBA")
    o.putalpha(key_grass(im))
    return o


def sand_off(im):
    o = im.convert("RGBA")
    px = o.load()
    sand = {p for i in (289, 290) for _, p in meta(i).getcolors(99)}
    for y in range(o.height):
        for x in range(o.width):
            if px[x, y][:3] in sand:
                px[x, y] = (0, 0, 0, 0)
    return o


def recolour(im, table):
    o = im.copy()
    px = o.load()
    for y in range(o.height):
        for x in range(o.width):
            if px[x, y][3] and px[x, y][:3] in table:
                px[x, y] = table[px[x, y][:3]] + (255,)
    return o


TREE = cut(m.TREE[0])
_g = sorted({p[:3] for _, p in TREE.getcolors(999) if p[3] and p[1] > p[0] and p[1] > p[2]}, key=sum)
_r = [(98, 49, 65), (131, 49, 74), (189, 65, 74), (205, 98, 90), (238, 148, 115), (255, 189, 131)]       # reds from Juran City and Tosa Reserve
MAPLE = recolour(TREE, {g: _r[min(len(_r) - 1, i * len(_r) // len(_g))] for i, g in enumerate(_g)})
ROCK = {"big": [[636, 637], [648, 649]], "small": [[642, 643], [654, 656]]}
LANTERN = cut(grab("KantuFalls", 15, 74, 1, 2))
BENCH = cut(Image.merge("RGB", sheet(TR, 8, 16, 3, 1).split()))
def afloat(im):
    """a boat without the patch of sea it was drawn on: that sea's colours, flooded in from the edges"""
    o = im.convert("RGBA")
    px, sea = o.load(), {p for _, p in im.crop((0, 0, 10, 8)).getcolors(99)}
    todo = [(x, y) for x in range(o.width) for y in range(o.height) if x in (0, o.width - 1) or y in (0, o.height - 1)]
    while todo:
        x, y = todo.pop()
        if 0 <= x < o.width and 0 <= y < o.height and px[x, y][3] and px[x, y][:3] in sea:
            px[x, y] = (0, 0, 0, 0)
            todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    return o


YACHT = afloat(sheet(SL, 8, 19, 3, 2))
PALACE = cut(grab("PoketopiaPark", 22, 23, 11, 7))               # the Battle Palace's own exterior, for the ribbon syndicate
for _x in (0, 16, 32, 48, 112, 128, 144, 160):                       # its last row is only the porch: leave the plaza and the half palms
    PALACE.paste((0, 0, 0, 0), (_x, 96, _x + 16, 112))
STALL = [cut(sheet(PN, 0, r0, 3, 4)) for r0 in (10, 19)]
BUSH, HEDGE = meta(579, VV), meta(14)
PARASOL = [sand_off(sheet(SL, c, 14, 2, 2)) for c in (2, 4, 6)]
TABLE = [cut(Image.merge("RGB", sheet(PN, c, r0, 2, 2).split())) for c, r0 in ((6, 9), (6, 14))]        # parasol tables, red and blue
TOWEL = [sand_off(sheet(SL, c, 14, 1, 2)) for c in (0, 1)]


class Islet(m.Draft):
    def __init__(self, w, h):
        super().__init__(w, h, "w")
        self.cl, self.top, self.ov = {}, {}, []

    def land(self, rows, ch="."):
        for y0, y1, x0, x1 in rows:
            self.box(ch, x0, y0, x1, y1)

    def terrace(self, cols, face, top=0):
        """higher ground. cols: (x0, x1, last row of the flat top). Its cliff stands `face` rows below that"""
        bot = {x: b for x0, x1, b in cols for x in range(x0, x1 + 1)}
        tp = {x: top if isinstance(top, int) else top(x) for x in bot}
        F = {(x, y) for x, b in bot.items() for y in range(tp[x], b + face + 1)}
        for x, b in bot.items():
            for y in range(tp[x], b + face + 1):
                self.cl.pop((x, y), None)
                l, r = (x - 1, y) in F, (x + 1, y) in F
                if y > b:
                    last = y == b + face
                    if not l:
                        t = 120 if last else 112
                    elif not r:
                        t = 122 if last else 114
                    else:
                        t = 121 if last else 124
                    self.cl[x, y] = t
                else:
                    if not l:
                        self.cl[x, y] = 112
                    elif not r:
                        self.cl[x, y] = 114
                    elif y > bot[x - 1]:                         # the neighbour's cliff runs into this higher ground's side
                        self.cl[x, y] = 137 if y == bot[x - 1] + 1 else 123
                    elif y > bot[x + 1]:
                        self.cl[x, y] = 116 if y == bot[x + 1] + 1 else 125
        self.bot = bot

    def steps(self, x, y0, y1):
        for y in range(y0, y1 + 1):
            self.cl[x, y], self.cl[x + 1, y] = 175, 207

    def fall(self, x, y0, y1, w=3):
        for i in range(w):
            for y in range(y0, y1 + 1):
                self.cl[x + i, y] = 179 if y == y0 else 193 if y == y1 else 185

    def put(self, name, x, y):
        cv = getattr(houses, name)() if not name.startswith("house") else houses.house(name[5:], name == "housegrey")
        self.ov.append((cv.image(), x * 16, y * 16, cv.shade))

    def prop(self, im, x, y):
        self.ov.append((im.convert("RGBA"), int(x * 16), int(y * 16), None))

    def rock(self, x, y, size="small"):
        for j, row in enumerate(ROCK[size]):
            for i, t in enumerate(row):
                self.top[x + i, y + j] = meta(t, VV)

    def cell(self, x, y):
        a, ch = self.at, self.g[y][x]
        if ch == "w":
            dry = lambda i, j: 0 <= x + i < self.w and 0 <= y + j < self.h and a(x + i, y + j) in ".cr"
            n, l, r = dry(0, -1), dry(-1, 0), dry(1, 0)
            k = 392 if n and l else 394 if n and r else 393 if n else 400 if l else 402 if r else 408 if dry(-1, -1) else 410 if dry(1, -1) else 368
            return meta(k)
        if ch == "r":
            o = lambda i, j: a(x + i, y + j) != "r"
            t = 614 if o(0, -1) and (o(1, 0) or o(-1, 0)) else 667 if o(0, 1) and (o(1, 0) or o(-1, 0)) else 613 if o(0, -1) else 666 if o(0, 1) else 644 if o(1, 0) or o(-1, 0) else 641
            im = meta(t, VV)
            return ImageOps.mirror(im) if o(-1, 0) and t in (614, 667, 644) else im
        if ch == "b":
            o = lambda i, j: a(x + i, y + j) not in "bB"
            c = 0 if o(-1, 0) else 2 if o(1, 0) else 1
            return meta((984 if o(0, -1) else 990 if o(0, 1) else 987) + c, TP)
        if ch == "B":                                            # the deck's front, its posts in the water
            im = meta(368).copy()
            t = cut(meta(994 + x % 3, TP))
            im.paste(t, (0, 0), t)
            return im
        return super().cell(x, y)

    def draw(self):
        im = Image.new("RGB", (self.w * 16, self.h * 16))
        for y in range(self.h):
            for x in range(self.w):
                t = self.cl.get((x, y))
                im.paste(self.top.get((x, y)) or (meta(t) if t else self.cell(x, y)), (x * 16, y * 16))
        px = im.load()
        for _, ox, oy, sh in self.ov:
            for x, y in sh or ():
                if 0 <= ox + x < im.width and 0 <= oy + y < im.height:
                    px[ox + x, oy + y] = tuple(v * 3 // 4 for v in px[ox + x, oy + y])
        things = [(oy + i.height - (0 if s is None else 12), i, ox, oy) for i, ox, oy, s in self.ov] + [((y + 3) * 16, TREE, x * 16, y * 16) for x, y in self.tr]
        for p in self.pp:
            s = person(p[0])
            if s:
                things.append((p[2] * 16 + 17, s, int(p[1] * 16) + 8 - s.width // 2, int(p[2] * 16) + 16 - s.height))
        for _, i, x, y in sorted(things, key=lambda t: t[0]):
            im.paste(i, (x, y), i)
        return im

    def maple(self, x, y):
        self.prop(MAPLE, x, y)


CROWD = ["tourist_m", "tourist_f", "lass", "rich_boy", "beauty", "pokefan_f", "pokefan_m", "gentleman", "expert_f", "artist", "cameraman", "influencer", "woman_5", "reporter_f", "twin", "little_boy"]


def scatter(r, trees=(), maples=(), lanterns=(), hedges=(), flowers=()):
    for t in trees:
        r.tree(*t)
    for t in maples:
        r.maple(*t)
    for x, y in lanterns:
        r.prop(LANTERN, x, y - 1)
    for x0, x1, y in hedges:
        for x in range(x0, x1 + 1):
            r.prop(cut(HEDGE), x, y - 1), r.prop(cut(meta(22)), x, y)
    for x, y in flowers:
        r.prop(cut(meta(4)), x, y)


def pier(r, x0, x1, y0, y1, posts=None):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            r.g[y][x] = "b"
    for x in posts or ():
        r.g[y1 + 1][x] = "B"


def stones(r, pts):
    for x, y in pts:
        r.prop(cut(meta(583, VV)), x, y)


def cafe_front(r, x, y, full=True):
    """what makes a house the cafe: parasol tables outside it"""
    for i, dx in enumerate((0, 2) if full else (0,)):
        r.prop(TABLE[i], x + dx, y)


def layout_a(full=True):
    """A. The hillside: one climb from the beach, back and forth, every house on a step of its own, the villa at the top"""
    r = Islet(58, 68)
    r.land([(2, 3, 25, 45), (4, 5, 22, 49), (6, 8, 13, 51), (9, 13, 9, 52), (14, 24, 7, 53), (25, 40, 5, 54), (41, 50, 4, 54), (51, 54, 6, 53)])
    r.land([(52, 53, 5, 54), (54, 55, 4, 53), (56, 57, 6, 50), (58, 58, 8, 46), (59, 59, 12, 42), (60, 60, 24, 38)], "s")
    r.terrace([(6, 13, 49), (14, 21, 51), (22, 31, 49), (32, 41, 51), (42, 53, 48)], 2, 25)
    r.terrace([(7, 12, 35), (13, 20, 37), (21, 28, 34), (29, 39, 36), (40, 51, 33)], 2, 14)
    r.terrace([(9, 14, 20), (15, 22, 21)], 3, lambda x: 9 if x < 13 else 6)
    r.terrace([(25, 30, 16), (31, 41, 18), (42, 50, 17)], 5, lambda x: 2 if x < 46 else 4 if x < 50 else 6)
    # the way up: beach, street, upper street, then left to the hall's knoll or right to the villa's hill
    r.box("c", 27, 52, 28, 59).box("c", 12, 47, 48, 48).box("c", 26, 45, 27, 47).box("c", 47, 45, 48, 48).box("c", 17, 40, 18, 47)
    r.box("c", 17, 33, 18, 37).box("c", 11, 33, 45, 34).box("c", 24, 32, 25, 33).box("c", 19, 25, 20, 33)
    r.box("c", 13, 18, 20, 19).box("c", 19, 18, 20, 21).box("c", 19, 25, 28, 25).box("c", 27, 22, 28, 25)
    r.steps(27, 50, 51), r.steps(17, 38, 39), r.steps(19, 22, 24), r.steps(27, 17, 21)
    for y in (33, 34):
        for x in range(40, 47):
            r.g[y][x] = "c" if y == 33 else "."
    r.box("r", 26, 13, 39, 16)
    stones(r, ((27, 16), (28, 15), (29, 14), (30, 14), (31, 13)))
    r.put("villa", 26, 4), r.put("pool", 41, 10)
    r.put("housewhite", 10, 11)
    r.put("housewhite", 8, 26), r.put("housegrey", 21, 25), r.put("housewhite", 31, 27), r.prop(PALACE, 40, 26)
    r.put("housegrey", 9, 40), r.put("housewhite", 23, 38), r.put("housegrey", 34, 40), r.put("housewhite", 44, 38)
    r.rock(35, 14, "big"), r.rock(32, 15)
    r.box("r", 30, 41, 33, 45), r.rock(31, 42, "big")
    r.box("r", 15, 28, 16, 32), r.rock(15, 29)
    scatter(r, [(23, 6), (24, 9), (47, 5), (49, 7), (52, 12), (8, 14), (6, 20), (8, 21), (12, 8), (16, 7), (18, 9), (20, 12), (6, 28), (5, 33), (5, 43), (52, 27), (51, 22), (53, 33), (52, 44), (42, 43), (20, 43), (38, 22), (36, 23), (30, 24)],
            [(39, 13.4), (21, 16), (29, 34), (51, 38), (14, 24), (6, 45)],
            [(26, 13), (39, 13), (26, 22), (29, 22), (12, 19), (18, 25), (16, 33), (27, 33), (39, 33), (16, 47), (25, 47), (39, 47), (26, 53), (29, 53), (49, 47)],
            [(32, 36, 18), (43, 46, 17), (8, 9, 35), (31, 33, 36), (36, 38, 36), (14, 16, 51), (19, 21, 51), (34, 36, 51)],
            [(10, 20), (21, 20), (14, 36), (15, 37), (22, 34), (47, 33), (8, 48), (9, 49), (31, 49), (40, 50), (41, 50), (43, 48), (25, 12), (40, 8), (42, 8)])
    cafe_front(r, 9, 45 + 2, full)
    pier(r, 0, 6, 54, 55, range(0, 4)), r.prop(YACHT, 0, 51.5)
    pier(r, 26, 29, 59, 67)
    for x, y, i in ((11, 55, 0), (38, 54, 1), (44, 55, 2)) + (((8, 54, 1), (16, 56, 2), (21, 54, 0), (33, 56, 0), (48, 53, 1)) if full else ()):
        r.prop(PARASOL[i], x, y)
    who = [("sailor", 5, 54), ("gentleman", 22, 48), ("brendan/walking", 27, 58)]
    if full:
        r.prop(YACHT, 0, 58), r.prop(YACHT, 50, 61)
        who += [(n, x, y) for n, (x, y) in zip(CROWD, ((29, 55), (36, 48), (41, 47), (14, 19), (17, 19), (21, 26), (33, 34), (43, 33), (15, 49), (31, 57), (19, 29), (33, 14), (46, 48), (25, 25), (30, 47), (39, 34)))]
        who += [("tuber_f", 14, 57), ("tuber_m", 36, 57), ("swimmer_f_land", 9, 57), ("swimmer_m_land", 41, 57), ("swimmer_f_water", 19, 63), ("swimmer_m_water", 37, 64), ("rower_fisherman", 10, 64)]
    r.pp = who
    later = lambda a, b: a if full else b
    tags = [(32.5, 2.3, "Villa de Pula"), (45.5, 8.7, "Pool"), (13.5, 9.6, later("Contest hall", "Shut house")), (11.5, 24.7, later("Furniture dealer", "Shut house")), (45.5, 24.6, later("Ribbon syndicate", "Shut palace")),
            (24.5, 23.6, "Holiday house"), (34.5, 25.7, "Holiday house"), (12.5, 38.7, "Café"), (26.5, 36.7, "Inn"), (37.5, 38.7, "Exchange Corner"), (47.5, 36.7, "Holiday house"), (3, 57.2, "Jetty"), (28, 66.5, "Boardwalk to Corral City")]
    return r, tags


def layout_b(full=True):
    """B. The cove: the villa alone on its headland, the town stepping up the far side of the water, a stream falling between them"""
    r = Islet(66, 64)
    r.land([(2, 3, 9, 27), (2, 3, 49, 60), (4, 5, 7, 61), (6, 8, 5, 62), (9, 26, 4, 63), (27, 35, 5, 62), (36, 41, 7, 60), (42, 44, 33, 60), (45, 51, 38, 59)])
    r.land([(39, 41, 14, 35), (42, 43, 9, 25), (44, 44, 11, 22), (45, 45, 13, 18), (42, 45, 33, 39), (46, 50, 36, 41), (51, 53, 38, 57), (54, 55, 41, 54), (56, 56, 44, 49)], "s")
    r.terrace([(33, 40, 36), (41, 49, 38), (50, 60, 37)], 2, 10)
    r.terrace([(33, 38, 20), (39, 46, 22), (47, 62, 25)], 3, lambda x: 4 if x < 61 else 6 if x < 62 else 9)
    r.terrace([(47, 50, 12), (51, 60, 13)], 3, lambda x: 2 if 49 <= x < 60 else 4)
    r.terrace([(5, 12, 21), (13, 21, 23), (22, 28, 20)], 5, lambda x: 2 if 8 < x < 28 else 6)
    # a pond at the back, a fall, a stream to the cove
    r.box("w", 29, 6, 31, 12).box("w", 29, 18, 31, 43).box("w", 30, 4, 32, 7).box("w", 28, 42, 32, 46)
    r.fall(29, 12, 17)
    # ways
    r.box("c", 43, 41, 44, 56).box("c", 43, 50, 51, 51).box("c", 24, 40, 44, 41).box("c", 24, 26, 25, 41)
    r.box("c", 37, 35, 54, 36).box("c", 43, 35, 44, 38).box("c", 48, 29, 49, 36)
    r.box("c", 36, 19, 37, 20).box("c", 36, 20, 49, 21).box("c", 48, 16, 49, 25).box("c", 48, 24, 55, 25)
    r.box("c", 48, 11, 55, 12).box("c", 24, 17, 25, 20)
    r.steps(43, 39, 40), r.steps(48, 26, 28), r.steps(48, 13, 15), r.steps(24, 21, 25)
    for x in (29, 30, 31):
        r.top[x, 40], r.top[x, 41] = meta(985, TP), meta(991, TP)
    r.box("r", 8, 14, 23, 18)
    stones(r, ((23, 17), (22, 16), (21, 15), (20, 15), (19, 14), (17, 14), (15, 14), (14, 14)))
    r.put("villa", 7, 4), r.put("pool", 20, 8)
    r.put("housewhite", 51, 4)
    r.put("housegrey", 34, 12), r.put("housewhite", 41, 13), r.prop(PALACE, 50, 18)
    r.put("housewhite", 34, 27), r.put("housegrey", 41, 27), r.put("housewhite", 51, 28)
    r.put("housegrey", 48, 43)
    r.rock(17, 16, "big"), r.rock(10, 16)
    r.box("r", 40, 46, 42, 50), r.rock(40, 47)
    scatter(r, [(5, 10), (26, 3), (5, 27), (7, 31), (9, 28), (8, 36), (12, 31), (18, 30), (15, 28), (12, 36), (26, 28), (21, 33), (26, 33), (18, 36), (38, 6), (41, 7), (44, 5), (35, 7), (58, 4), (59, 30), (59, 34), (56, 43), (57, 47), (45, 10), (33, 24)],
            [(5, 17), (45, 8), (32, 34), (22, 28), (59, 9), (46, 45)],
            [(8, 14), (19, 19), (23, 27), (26, 39), (28, 40), (32, 40), (42, 43), (39, 34), (47, 34), (50, 34), (47, 24), (35, 20), (47, 11), (42, 52), (45, 52)],
            [(10, 12, 21), (13, 16, 22), (56, 59, 13), (40, 42, 22), (35, 36, 36), (51, 53, 37)],
            [(17, 23), (18, 23), (20, 23), (33, 20), (34, 19), (45, 22), (46, 22), (41, 37), (45, 38), (46, 38), (55, 37), (27, 18), (27, 19), (7, 20)])
    cafe_front(r, 53, 50, full)
    pier(r, 2, 9, 42, 43, range(2, 7)), r.prop(YACHT, 2, 39.5)
    pier(r, 43, 46, 56, 63)
    r.g[56][42] = r.g[56][47] = "s"
    for x, y, i in ((34, 43, 0), (18, 41, 1)) + (((38, 51, 2), (21, 39, 0), (12, 42, 2), (40, 53, 1), (50, 52, 0)) if full else ()):
        r.prop(PARASOL[i], x, y)
    who = [("sailor", 8, 42), ("gentleman", 41, 36), ("brendan/walking", 44, 58)]
    if full:
        r.prop(YACHT, 24, 49), r.prop(YACHT, 30, 56), r.prop(YACHT, 1, 47)
        who += [(n, x, y) for n, (x, y) in zip(CROWD, ((44, 47), (46, 51), (51, 51), (38, 36), (50, 12), (53, 12), (42, 21), (55, 25), (37, 41), (48, 33), (47, 21), (12, 16), (33, 41), (25, 35), (45, 54), (53, 35)))]
        who += [("tuber_f", 24, 43), ("tuber_m", 35, 46), ("swimmer_f_land", 38, 49), ("swimmer_m_land", 15, 43), ("swimmer_f_water", 29, 47), ("swimmer_m_water", 33, 51), ("rower_fisherman", 14, 53)]
    r.pp = who
    later = lambda a, b: a if full else b
    tags = [(13.5, 2.4, "Villa de Pula"), (24.5, 6.7, "Pool"), (54.5, 2.6, later("Contest hall", "Shut house")), (37.5, 10.7, "Inn"), (44.5, 11.7, "Holiday house"), (55.5, 16.7, later("Ribbon syndicate", "Shut palace")),
            (37.5, 25.7, later("Furniture dealer", "Shut house")), (44.5, 25.7, "Exchange Corner"), (54.5, 26.6, "Holiday house"), (51.5, 41.6, "Café"), (5.5, 44.4, "Jetty"), (45, 62.4, "Boardwalk to Corral City")]
    return r, tags


def titled(im, text, tags=(), scale=1):
    o = Image.new("RGB", (im.width * scale, im.height * scale + 30), (20, 30, 28))
    o.paste(im.resize((im.width * scale, im.height * scale), 0), (0, 30))
    d = ImageDraw.Draw(o)
    d.text((8, 6), text, font=FONT, fill="white")
    for x, y, t in tags:
        tag(d, int(x * 16 * scale), int(y * 16 * scale) + 30, t, SMALL)
    return o


def save(im, name):
    im.save(m.OUT + name + ".png")
    print(name, im.size)


def route():
    """The boardwalk: from Corral City's beach east over the sea, then north to the resort. Two ways round a lagoon half way"""
    r = Islet(58, 58)
    r.land([(30, 39, 0, 4), (35, 39, 5, 7)])
    r.land([(40, 42, 0, 10), (43, 43, 0, 7), (38, 39, 8, 9)], "s")
    r.land([(15, 22, 8, 19), (17, 21, 6, 21)], "s")                # a sandbar to rest on
    r.land([(17, 19, 10, 16)])
    W = [(8, 40, 22, 43), (18, 35, 27, 47),                         # off the beach to the market deck
         (27, 44, 46, 46), (44, 34, 47, 46),                        # the long way round the lagoon
         (24, 22, 27, 35), (24, 22, 40, 25),                        # the short way, past the sandbar
         (38, 19, 51, 34), (43, 8, 46, 19), (34, 8, 46, 11), (34, 0, 37, 8),   # the big deck, then the dog-leg north
         (20, 19, 24, 20), (21, 47, 23, 54), (52, 26, 55, 27), (47, 10, 53, 11)]     # spurs: sandbar, fishing pier, boat moorings
    for x0, y0, x1, y1 in W:
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                r.g[y][x] = "b"
    for y in range(r.h - 1):
        for x in range(r.w):
            if r.g[y][x] == "b" and r.g[y + 1][x] == "w":
                r.g[y + 1][x] = "B"
    for x in (43, 44, 45, 46):                                       # a planted bed in the big deck
        for y in (25, 26, 27):
            r.g[y][x] = "r"
    r.rock(44, 25), r.prop(STALL[0], 19, 34), r.prop(STALL[1], 23, 34)
    for i, (x, y) in enumerate(((19, 44), (25, 43), (39, 20), (48, 20), (39, 30), (49, 30))):
        r.prop(TABLE[i % 2], x, y)
    for x, y, i in ((2, 40, 0), (6, 41, 2), (17, 18, 1), (8, 19, 0)):
        r.prop(PARASOL[i], x, y)
    for x, y in ((8, 39), (24, 30), (27, 30), (38, 18), (51, 18), (34, 3), (37, 3), (43, 14), (46, 14), (34, 43), (40, 43)):
        r.prop(LANTERN, x, y - 1)
    scatter(r, [(0, 30), (2, 30), (0, 33), (2, 33), (10, 15), (13, 14), (1, 36)], flowers=((11, 19), (14, 19), (5, 36), (4, 38)))
    for x, y in ((53, 24), (53, 8.2), (15, 50), (3, 50), (52, 44), (14, 5)):
        r.prop(YACHT, x, y)
    for x, y in ((30, 38), (39, 37), (33, 30), (50, 51), (11, 28), (27, 13)):
        r.prop(cut(meta(224 + (x + y) % 2)), x, y)
    T = [("sailor", 13, 41), ("swimmer_f_land", 22, 50), ("tuber_m", 30, 45), ("rich_boy", 37, 44), ("beauty", 45, 40), ("fisherman", 22, 54), ("tuber_f", 26, 28), ("lass", 32, 23), ("gentleman", 44, 15), ("pokefan_m", 38, 9), ("expert_m", 36, 5),
         ("swimmer_f_water", 34, 34), ("swimmer_m_water", 37, 40), ("swimmer_f_water", 52, 38), ("swimmer_m_water", 30, 16), ("rower_fisherman", 12, 48), ("rower_hiker", 33, 51), ("swimmer_m_land", 12, 21)]
    H = [("pokefan_f", 20, 39), ("twin", 21, 39), ("tourist_m", 25, 39), ("tourist_f", 26, 40), ("woman_5", 21, 43), ("little_boy", 41, 22), ("influencer", 47, 23), ("cameraman", 49, 24), ("artist", 42, 31), ("reporter_f", 46, 31), ("expert_f", 41, 27), ("tuber_f", 9, 41), ("tourist_f", 52, 10), ("sailor", 54, 25)]
    r.pp = T + H + [("brendan/walking", 10, 42)]
    return r, T, H


def route_sheet():
    r, T, H = route()
    im = titled(r.draw(), "The boardwalk route: yellow dots are trainers, the rest are holidaymakers on their way to and from the resort",
                [(35.5, 0.2, "To Battle Resort"), (2.6, 43.4, "To Corral City"), (22.5, 32.6, "Snack stalls"), (44.5, 17.4, "The big deck"), (36, 48, "The long way round"), (29.6, 26.6, "The short way"),
                 (13.5, 23.4, "Sandbar"), (22, 56, "Fishing pier"), (53.5, 28.4, "Moorings")])
    d = ImageDraw.Draw(im)
    for _, x, y in T:
        d.ellipse((x * 16 + 4, y * 16 + 8, x * 16 + 11, y * 16 + 15), fill=(255, 222, 66), outline=(90, 60, 0))
    return im


def island():
    """The whole island at 4 px a tile, with layout B"""
    S, W, H = 4, 242, 150
    R = route()[0].draw()
    im = Image.new("RGB", (W * S, H * S + 30), (79, 108, 214))
    d = ImageDraw.Draw(im)

    def put(src, x, y):
        im.paste(src.resize((src.width // 16 * S, src.height // 16 * S), Image.BOX), (x * S, y * S + 30))
    res = layout_b()[0].draw()
    C = (128, 98)                                               # Corral City: its beach, row 33, meets the route's row 40
    RT = (C[0] + 44, C[1] + 33 - 40)
    RS = (RT[0] - (43 - 34), RT[1] - res.height // 16)
    P = dict(gate=(56, 108), park=(60, 58), coast=(88, 104), corral=C, route=RT, resort=RS)
    for n, a in (("PoketopiaGate", "gate"), ("PoketopiaPark", "park"), ("CorralCity", "corral")):
        put(render(n), *P[a])
    put(m.coast("road").draw(), *P["coast"]), put(R, *RT), put(res, *RS)

    def dots(a, b):
        n = max(1, int(max(abs(b[0] - a[0]), abs(b[1] - a[1])) / 2))
        for i in range(n + 1):
            x, y = (a[0] + (b[0] - a[0]) * i / n) * S, (a[1] + (b[1] - a[1]) * i / n) * S + 30
            d.ellipse((x - 2.5, y - 2.5, x + 2.5, y + 2.5), fill=(255, 235, 120), outline=(60, 40, 0))
    dots((81, 115), (88, 99)), dots((106, 97), (138, 103))
    tag(d, 122 * S, 89 * S + 30, "Night Safari lodge", SMALL, bg=(70, 40, 90))
    for n, w, t in (("gate", 32, "Pokétopia Gate"), ("park", 56, "Battle Park"), ("coast", 40, "Coast road (new)"), ("corral", 44, "Corral City"), ("route", 58, "Boardwalk (new)"), ("resort", res.width // 16, "Battle Resort (new)")):
        tag(d, int((P[n][0] + w / 2) * S), max(P[n][1] * S + 34, 36), t, FONT, bg=(168, 62, 10) if "new" in t else (20, 30, 28))
    d.rectangle((0, 0, im.width, 29), fill=(20, 30, 28))
    d.text((8, 6), "Walk from the Gate to Corral City, then along the boardwalk to the resort. Dotted lines are doors", font=SMALL, fill="white")
    return im


_R = {}


def render(n):
    if n not in _R:
        _R[n] = m.render_map(n)
    return _R[n]


def buildings():
    """the three designs, and the Battle Palace for the syndicate, at 3x on grass with someone for scale"""
    r = m.Draft(31, 20)
    im = r.draw()
    for n, x, y, t in (("villa", 1, 1, 0), ("pool", 15, 4, 0), ("housewhite", 1, 11, 0), ("housegrey", 9, 11, 0)):
        cv = getattr(houses, n)() if n in ("villa", "pool") else houses.house(n[5:], n == "housegrey")
        px = im.load()
        for a, b in cv.shade:
            if x * 16 + a < im.width and y * 16 + b < im.height:
                px[x * 16 + a, y * 16 + b] = tuple(v * 3 // 4 for v in px[x * 16 + a, y * 16 + b])
        i = cv.image()
        im.paste(i, (x * 16, y * 16), i)
    im.paste(PALACE, (18 * 16, 12 * 16), PALACE)
    for n, x, y in (("gentleman", 10, 9), ("brendan/walking", 5, 18), ("lass", 13, 18), ("artist", 25, 18)):
        i = person(n)
        im.paste(i, (x * 16, y * 16 + 16 - i.height), i)
    return titled(im, "The buildings (3x)", [(7.5, .2, "Villa de Pula"), (19.5, 3, "Its pool"), (4.5, 10.2, "House, white"), (12.5, 10.2, "House, grey"), (23.5, 11, "Ribbon syndicate (the Battle Palace)")], 2)


def stages(f):
    a, b = (f(x) for x in (False, True))
    a, b = titled(a[0].draw(), "The day you get the keys", a[1]), titled(b[0].draw(), "Every room of the villa furnished", b[1])
    o = Image.new("RGB", (a.width * 2 + 12, a.height), "white")
    o.paste(a, (0, 0)), o.paste(b, (a.width + 12, 0))
    return o


def main(which):
    if "houses" in which:
        save(buildings(), "r2_0_buildings")
    if "a" in which:
        r, t = layout_a()
        save(titled(r.draw(), "A. The hillside: one climb back and forth from the beach, the villa on its own hill at the top", t), "r2_1_layout_a")
    if "b" in which:
        r, t = layout_b()
        save(titled(r.draw(), "B. The cove: the villa alone on its headland, the town stepping up across the water", t), "r2_2_layout_b")
    if "quiet" in which:
        save(stages(layout_b), "r2_3_quiet_to_full")
    if "route" in which:
        save(route_sheet(), "r2_4_boardwalk")
    if "island" in which:
        save(island(), "r2_5_island")


if __name__ == "__main__":
    main(sys.argv[1:] or ["houses", "a", "b", "quiet", "route", "island"])
