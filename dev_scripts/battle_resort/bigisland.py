#!/usr/bin/env python3
"""Pokétopia as one big island: the Battle Park joined by land, up an avenue from the coast road, with no lodge to pass through.
Drafts only. .venv/bin/python -B dev_scripts/battle_resort/bigisland.py"""
import json
import struct

import layouts as L
import mockups as m
from layouts import FONT, SMALL, Islet, meta, render, save, tag
from PIL import Image, ImageDraw

BF = "gTileset_BattleFrontierOutsideEast"
W_, E_ = "BattleFrontier_OutsideWest", "BattleFrontier_OutsideEast"    # the old Battle Frontier: nothing leads there now
FEST = "gTileset_PinestampFestival"
AV = (18, 22)                                                    # the avenue's columns on the road map
PK = (64, 76, 29)                                                # the Battle Park: width, height, the avenue's first column
S = 5                                                            # pixels a tile, on the overview
W, H = 206, 152
GATE, ROAD, CORRAL = (24, 108), (56, 90), (96, 98)
PARK = (ROAD[0] + AV[0] - PK[2], ROAD[1] - PK[1])
ROUTE = (CORRAL[0] + 44, CORRAL[1] - 7)


_B = {}


def blocks(name):
    """a map's layout entry and its raw cells"""
    if name not in _B:
        l = m.LAY[json.load(open(f"data/maps/{name}/map.json"))["layout"]]
        raw = open(l["blockdata_filepath"], "rb").read()
        _B[name] = l, struct.unpack("<%dH" % (l["width"] * l["height"]), raw[:l["width"] * l["height"] * 2])
    return _B[name]


def grab(name, x, y, w, h):
    """a piece of an installed map. .src remembers its blocks, for the installer: (tileset, rows of (block, walkable))"""
    im = render(name).crop((x * 16, y * 16, (x + w) * 16, (y + h) * 16))
    l, raw = blocks(name)
    im.src = l["secondary_tileset"], [[(raw[(y + j) * l["width"] + x + i] & 1023, not raw[(y + j) * l["width"] + x + i] >> 10 & 3) for i in range(w)] for j in range(h)]
    return im


def sheet(ts, c, r, w, h):
    im = m.sheet(ts, c, r, w, h)
    im.src = ts, [[(512 + (r + j) * 16 + c + i, False) for i in range(w)] for j in range(h)]
    return im


def cut(im):
    o = L.cut(im)
    o.src = getattr(im, "src", None)
    return o


def hcat(*ims):
    """pieces side by side"""
    o = Image.new("RGB", (sum(i.width for i in ims), ims[0].height))
    x = 0
    for i in ims:
        o.paste(i, (x, 0))
        x += i.width
    o.src = ims[0].src[0], [sum((i.src[1][j] for i in ims), []) for j in range(len(ims[0].src[1]))]
    return o


def lift(im, *ground, path=True):
    """a piece without the ground it was drawn on: the ground's colours, flooded in from the edges"""
    o = im.convert("RGBA")
    o.src = getattr(im, "src", None)
    px, g = o.load(), {p for t in (meta(1), *([meta(265)] if path else []), *ground) for _, p in t.getcolors(99)}
    todo = [(x, y) for x in range(o.width) for y in range(o.height) if x in (0, o.width - 1) or y in (0, o.height - 1)]
    while todo:
        x, y = todo.pop()
        if 0 <= x < o.width and 0 <= y < o.height and px[x, y][3] and px[x, y][:3] in g:
            px[x, y] = (0, 0, 0, 0)
            todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    return o


def blank(im, *boxes):
    for x0, y0, x1, y1 in boxes:
        im.paste((0, 0, 0, 0), (x0, y0, x1, y1))
    return im


def mon(n):
    im = Image.open(f"graphics/pokemon/{n}/overworld.png")
    f = im.crop((0, 0, im.height, im.height))
    k = f.convert("RGBA")
    a, b = f.load(), k.load()
    for y in range(k.height):
        for x in range(k.width):
            if a[x, y] == 0:
                b[x, y] = (0, 0, 0, 0)
    return k


def safari():
    """the Safari Zone building, as it stood on Route 121"""
    rows = ((808, 809, 809, 809, 810), (816, 817, 817, 817, 818), (824, 825, 825, 825, 826), (819, 804, 805, 806, 821), (834, 836, 813, 837, 835))
    im = Image.new("RGB", (80, 80))
    im.src = "gTileset_Lilycove", [[(t, False) for t in row] for row in rows]
    for y, row in enumerate(rows):
        for x, t in enumerate(row):
            im.paste(meta(t, "gTileset_Lilycove"), (x * 16, y * 16))
    return im


class Land(Islet):
    """keeps each piece's blocks for the installer, and adds 'a', the pale stone path that every tileset has, and 'f', close-set trees"""
    def prop(self, im, x, y, **how):
        self.pieces = getattr(self, "pieces", [])
        self.pieces.append((im, x, y, how))
        super().prop(im, x, y)

    def cell(self, x, y):
        ch = self.g[y][x]
        if ch == "a":
            o = lambda i, j: 0 <= x + i < self.w and 0 <= y + j < self.h and self.at(x + i, y + j) not in "ac"
            return meta((272 if o(0, 1) else 256 if o(0, -1) else 264) + (0 if o(-1, 0) else 2 if o(1, 0) else 1))
        if ch == "f":
            return meta((468, 469, 484, 485)[y % 2 * 2 + x % 2])
        return super().cell(x, y)


def gate():
    """Pokétopia Gate: the Safari Zone building where the Battle Park's lodge was"""
    im = render("PoketopiaGate").copy()
    for x in range(23, 30):
        im.paste(im.crop(((26 + x % 2) * 16, 16, (27 + x % 2) * 16, 32)), (x * 16, 16)) if x > 23 else None
        for y in range(2, 8):
            im.paste(meta(1), (x * 16, y * 16))
    im.paste(safari(), (23 * 16, 3 * 16))
    sign = cut(meta(3))
    im.paste(sign, (27 * 16, 8 * 16), sign)
    for x, y in ((28, 5),):
        im.paste(L.TREE, (x * 16, y * 16), L.TREE)
    return im


def park():
    """the Battle Park as a theme park: arches, a main street of stalls, a hub before the Spire, six attractions round it"""
    w, h, c = PK
    r = Land(w, h)
    r.top_ids = {}
    r.box(".", 0, 0, w - 1, h - 1)
    r.trees(0, 0, 1, h - 3), r.trees(w - 2, 0, w - 1, h - 3)
    r.box("f", 0, 0, w - 1, 1).box("f", 0, h - 4, c - 4, h - 1).box("f", c + 7, h - 4, w - 1, h - 1)
    # ways: in, main street, the hub, and a loop past every attraction
    r.box("a", c, h - 12, c + 4, h - 1).box("a", c - 5, 34, c + 9, h - 13).box(".", c, h - 4, c + 4, h - 1)
    r.prop(GATEHOUSE, c - 2, h - 5)
    r.box("a", 17, 18, 46, 33).box("a", 5, 20, 16, 23).box("a", 47, 22, 58, 25)
    r.box("a", 5, 42, c - 5, 45).box("a", c + 9, 42, 58, 45).box("a", 8, 38, 14, 42)
    r.box("a", 9, 58, c - 5, 61).box("a", c + 9, 56, 59, 63)
    check = [grab(E_, 54, 31, 2, 2).crop((i * 16, j * 16, i * 16 + 16, j * 16 + 16)) for j in (0, 1) for i in (0, 1)]
    for x in range(20, 44):
        for y in range(19, 33):
            r.top[x, y] = check[y % 2 * 2 + x % 2]
            r.top_ids[x, y] = (966, 965, 974, 973)[y % 2 * 2 + x % 2]
    for x in range(50, 55):
        for y in range(9, 22):
            r.top[x, y] = grab(W_, 41, 31, 1, 1)
            r.top_ids[x, y] = blocks(W_)[1][31 * blocks(W_)[0]["width"] + 41] & 1023
    # the attractions
    for im, x, y in ((grab("PoketopiaPark", 20, 2, 17, 16), 23, 2), (lift(DOME, *check), 4, 5), (SNAKE, 50, 8),
                     (GOLD, 4, 30), (grab("PoketopiaPark", 3, 24, 12, 7), 47, 31), (CENTRE, 12, 53), (TENT, 49, 52)):
        r.prop(im, x, y)
    # main street
    stalls = [cut(sheet(FEST, 0, y, 3, 2)) for y in (17, 23, 19, 21)]
    for i, y in enumerate((47, 50, 53, 56)):
        r.prop(stalls[i], c - 8, y), r.prop(stalls[(i + 2) % 4], c + 10, y - (y > 52) * 0)
    r.prop(BED, c - 2, 22), r.prop(BED3, c + 1, 48), r.prop(BED3, c + 1, 54)
    for y in (h - 14, 33):                                         # nothing of the park's own within eight rows of the join
        r.prop(ARCH, c, y)
    for x in (20, 24, 38, 42):
        r.prop(FLAG, x, 30)
    for y in (36, 41, 46, 51, 56):
        r.prop(FLAG, c - 4, y), r.prop(FLAG, c + 7, y)
    # the market: the big top and its food stalls
    for i, (x, y) in enumerate(((42, 58), (46, 58), (55, 58), (59, 58))):
        r.prop(cut(sheet(FEST, 8, (21, 10, 19, 23)[i], 3, 2)) if x < 58 else TABLE[0], x, y)
    for i, (x, y) in enumerate(((43, 61), (47, 61), (51, 61), (55, 61), (59, 61))):
        r.prop(TABLE[i % 2], x, y)
    # green things
    hedge, foot, bloom = cut(meta(14)), cut(meta(22)), cut(meta(4))

    def row(x0, x1, y, what="h"):
        for x in range(x0, x1 + 1):
            if what == "h":
                r.prop(hedge, x, y - 1), r.prop(foot, x, y)
            else:
                r.prop(bloom, x, y)
    row(4, 16, 4), row(47, 49, 9), row(56, 60, 9), row(4, 6, 25, "b"), row(14, 16, 25, "b"), row(48, 60, 28), row(48, 60, 29, "b"), row(5, 12, 47), row(5, 16, 48, "b"), row(15, 20, 47)
    row(45, 49, 48), row(54, 60, 48), row(45, 60, 49, "b"), row(2, c - 1, h - 11), row(c + 5, w - 3, h - 11), row(c - 8, c - 1, h - 10, "b"), row(c + 5, c + 12, h - 10, "b"), row(20, 22, 6), row(40, 44, 6), row(20, 22, 7, "b"), row(40, 44, 7, "b"), row(10, 22, 63, "b")
    for x, y0, y1 in ((48, 11, 21), (57, 11, 21), (c - 3, h - 4, h - 1)):     # the last is beside the gateway, where half a tree won't fit
        for y in range(y0, y1 + 1):
            r.prop(cut(meta(14 if y == y0 else 23 if y == y1 else 198)), x, y)
    for t in ((2, 8), (18, 11), (41, 11), (44, 13), (46, 14), (59, 14), (59, 18), (2, 26), (2, 50), (5, 51), (6, 61), (2, 61), (19, 49), (59, 52), (44, 51), (60, 39), (21, 11), (2, 38), (2, 14)):
        r.tree(*t)
    for i, (x, y) in enumerate(((27, 30), (35, 28), (33, 60))):
        r.prop(BALLOONS, x, y)
    for n, x, y in (("pikachu", 30, 40), ("ludicolo", 44, 43), ("jigglypuff", 17, 24)):
        r.prop(mon(n), x - .5, y - 1)
    for x, y in ((8, 19), (54, 22), (13, 39), (18, 58), (47, 55), (c - 1, h - 8)):
        r.prop(cut(meta(3)), x, y)
    who = ((31, 58), (25, 49), (36, 50), (34, 48), (27, 54), (24, 38), (35, 37), (29, 27), (39, 24), (22, 25), (13, 22), (10, 21), (52, 24), (55, 23), (12, 41), (20, 43), (53, 43), (49, 43), (45, 60), (54, 60), (50, 60), (24, 60), (33, 41), (31, 40), (41, 28), (57, 60))
    r.pp = [(n, x, y) for n, (x, y) in zip(L.CROWD * 2, who)] + [("expert_m", c + 5, h - 6), ("twin", 31, 40), ("little_boy", 29, 41), ("lass", 28, 31), ("rich_boy", 34, 61), ("brendan/walking", c + 2, h - 3)]
    return r


def road():
    """the coast road, grown north: the Gate on the left, Corral City on the right, the avenue up to the park"""
    r = Land(40, 50)
    r.box(".", 0, 0, 39, 49)
    r.box("w", 0, 43, 39, 49).box("s", 0, 39, 39, 42).box(".", 20, 39, 39, 40).box("s", 20, 41, 39, 44)
    r.box("c", 0, 32, 18, 33).box("c", 17, 28, 39, 29).box("c", 17, 28, 18, 33)
    a, b = AV
    r.box("a", a, 0, b, 27)
    r.box("f", 0, 0, 9, 7).box("f", 30, 0, 39, 7).box("f", 0, 18, 7, 23).box("f", 32, 18, 39, 21)
    r.terrace([(0, 11, 10), (12, 27, 12), (28, 39, 9)], 3)
    for x, flat in ((0, 10), (39, 9)):                           # the cliff runs on past the map's sides
        for y in range(flat + 1):
            del r.cl[x, y]
        for y in range(flat + 1, flat + 4):
            r.cl[x, y] = 121 if y == flat + 3 else 124
    for x in range(a, b + 1):
        for y in range(13, 16):
            r.cl[x, y] = 207 if x == b else 175
    for y in (3, 6, 9):
        r.tree(14, y), r.tree(25, y)
    for y in (17, 20, 23):
        r.tree(14, y), r.tree(25, y)
    hedge, foot, bloom = cut(meta(14)), cut(meta(22)), cut(meta(4))
    for x in (16, 17, 23, 24):
        r.prop(hedge, x, 11), r.prop(foot, x, 12), r.prop(bloom, x, 16)
    for t in ((4, 35), (11, 36), (22, 34), (28, 35), (34, 34), (4, 14), (9, 15), (29, 14), (35, 13), (10, 24), (29, 23)):
        r.tree(*t)
    for x in range(23, 34):
        for y in range(31, 34):
            r.prop(cut(meta(13)), x, y)
    for x, y, i in ((6, 39, 0), (14, 39, 1), (27, 41, 2)):
        r.prop(L.PARASOL[i], x, y)
    r.prop(cut(meta(3)), 16, 27)
    r.pp = [("pokefan_m", 12, 32), ("tourist_f", 19, 18), ("tourist_m", 20, 18), ("expert_m", 21, 5), ("lass", 30, 28), ("tuber_m", 18, 40), ("swimmer_m_land", 10, 40), ("rich_boy", 20, 23)]
    return r


def world():
    """everything at full size on one sheet. The wood between the maps is only their tree borders: nobody can walk in it"""
    r = Land(W, H)
    shore = ((11, 12, 56, 100), (13, 15, 50, 106), (16, 24, 45, 111), (25, 40, 42, 114), (41, 52, 40, 116), (53, 62, 36, 119), (63, 72, 32, 122), (73, 84, 27, 125), (85, 97, 21, 129), (98, 128, 19, 139), (129, 130, 20, 24))
    for y0, y1, x0, x1 in shore:
        r.box("s", x0 - 1, y0, x1 + 1, y1)
    r.box("s", 57, 10, 99, 10).box("s", 20, 129, 24, 131)
    for y0, y1, x0, x1 in shore[:-1]:
        r.box("f", x0 // 2 * 2 + 2, y0 + y0 % 2, x1 // 2 * 2 - 1, y1)
    im = r.draw()
    for src, at in ((gate(), GATE), (park().draw(), PARK), (road().draw(), ROAD), (render("CorralCity"), CORRAL), (L.route()[0].draw(), ROUTE), (L.layout_b()[0].draw(), (ROUTE[0] - 9, ROUTE[1] - 64))):
        im.paste(src, (at[0] * 16, at[1] * 16))
    return im


def gatehouse():
    """the back of the gateway: the way in from the avenue. The wood below hides its front"""
    rows = json.load(open("dev_scripts/station_gatehouse/kit.json"))["tosa"]["checkpoint_ns"]["rows"][:5]
    im = Image.new("RGBA", (144, 80))
    im.src = "gTileset_TosaPort", [[((v or 1) & 1023, bool(v) and not v >> 10 & 3) for v in row] for row in rows]
    for y, row in enumerate(rows):
        for x, v in enumerate(row):
            if v:
                im.paste(meta(v & 1023), (x * 16, y * 16))
    top = lift(im.crop((0, 0, 144, 16)))                           # the canopy, without its lawn
    im.paste(top, (0, 0))
    return im


GATEHOUSE, DOME, CENTRE = gatehouse(), grab(W_, 13, 4, 13, 14), grab("PoketopiaPark", 8, 35, 5, 5)
TABLE = [cut(sheet(L.PN, 6, r, 2, 2)) for r in (9, 14)]
TENT = cut(sheet("gTileset_Slateport", 1, 23, 5, 3))
_g = grab(W_, 25, 35, 1, 1)
ARCH = lift(grab(W_, 24, 45, 5, 6), _g, grab(W_, 25, 41, 1, 1), path=False)


def clear(im, seeds, colours):
    """see-through where these colours spread from these spots"""
    px, todo = im.load(), list(seeds)
    while todo:
        x, y = todo.pop()
        if 0 <= x < im.width and 0 <= y < im.height and px[x, y][3] and px[x, y][:3] in colours:
            px[x, y] = (0, 0, 0, 0)
            todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]


# the paving in the arch's opening and behind its top, so people show through
clear(ARCH, ((40, 60), (40, 18), (18, 18), (61, 18), (2, 34), (78, 34)), {p for _, p in meta(265).getcolors(99)})
BED, BED3 = (lift(hcat(*(grab(W_, x, 45, 1, 3) for x in (31, *[33] * n, 40))), _g) for n in (7, 1))
FLAG = lift(grab(E_, 1, 54, 2, 2))
GOLD = blank(lift(grab(W_, 4, 30, 15, 9), _g, meta(368)), (0, 0, 72, 8), (168, 0, 240, 8), (228, 0, 240, 24))       # the old Battle Factory
SNAKE = blank(lift(grab(W_, 40, 17, 5, 14), grab(W_, 41, 31, 1, 1)), (0, 0, 16, 48))                               # the old Battle Pike
BALLOONS = lift(sheet("gTileset_Slateport", 4, 20, 1, 1), meta(529))


def main():
    w = world()
    o = Image.new("RGB", (W * S, H * S + 30), (20, 30, 28))
    o.paste(w.resize((W * S, H * S), Image.BOX), (0, 30))
    d = ImageDraw.Draw(o)
    d.text((8, 6), "One big island: the avenue climbs from the coast road straight into the Battle Park. Every edge is open ground, with no doors", font=SMALL, fill="white")
    for x, y, t, new in ((PARK[0] + 31, PARK[1] - 3, "Battle Park", 1), (ROAD[0] + 20, ROAD[1] + 22, "Coast road and avenue (new)", 1), (GATE[0] + 14, GATE[1] + 1, "Pokétopia Gate", 0), (CORRAL[0] + 24, CORRAL[1] + 1, "Corral City", 0),
                         (ROUTE[0] + 28, ROUTE[1] + 12, "Boardwalk (new)", 1), (ROUTE[0] + 24, ROUTE[1] - 63, "Battle Resort (new)", 1), (GATE[0] + 25, GATE[1] + 9.5, "Night Safari entrance", 2)):
        tag(d, x * S, y * S + 30, t, FONT, bg=((20, 30, 28), (168, 62, 10), (70, 40, 90))[new])
    save(o, "r3_1_big_island")
    tags = [(31.5, 13.2, "Battle Spire"), (10.5, 3, "Battle Club"), (52.5, 6, "Battle Dungeon"), (11.5, 28.6, "Battle Factory"), (53, 29.6, "Battle Garden"), (51.5, 50.4, "Battle Market"), (14.5, 51.4, "First aid"), (31.5, 61, "The way in"), (31.5, 45, "Main street")]
    save(L.titled(park().draw(), "The Battle Park as a theme park: every piece is already in the game", tags), "r3_3_theme_park")
    save(L.titled(gate(), "Pokétopia Gate with the Safari Zone building", [(25.5, 1.4, "Night Safari")], 2), "r3_4_gate")
    x0, y0, x1, y1 = 50, 72, 104, 134
    c = L.titled(w.crop((x0 * 16, y0 * 16, x1 * 16, y1 * 16)), "The way in: from the coast road, up the avenue and the steps, to the Battle Park's open front",
                 [(26.5, 2.2, "Battle Park"), (26.5, 33.2, "Avenue"), (11, 53, "To the Gate"), (38, 44, "To Corral City")])
    save(c, "r3_2_avenue")


if __name__ == "__main__":
    main()
