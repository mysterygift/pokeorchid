"""Pinestamp v1 mockup sheets. usage: .venv/bin/python dev_scripts/pinestamp_tileset/mockups.py"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from core import *  # noqa
import town as T
import stalls as F
import farm as A
import sheet as Z
OUT = os.path.join(HERE, "mockups")
FILES = {"festival": "4_festival_in_place.png", "allotments": "5_allotments_scene.png"}
TAG = ""                                                    # mockups2.py draws the same scenes with the V2 pieces
RIG = [("trailer", 320, 128), ("tractor", 368, 112)]        # pixels


def on(w, h, *things, sand=(), people=(), over=()):
    """things: (name, art, px x, px y); people: (file, cell x, cell y, frame) drawn after things that are behind them"""
    im = Z.ground(w, h, set(sand))
    for n, a, x, y in things:
        Z.check(n, a); Z.paste(im, a, x, y)
    for q in people:
        Z.npc(im, *q)
    for n, a, x, y in over:
        Z.check(n, a); Z.paste(im, a, x, y)
    return im


def sheet_town():
    cells = []
    for w in WOODS:
        cells.append((w + (" (used in the rest of the mockups)" if w == WOOD else ""),
                      on(12, 6, *( [("houses", T.house(5, w), 16, 16), ("houses", T.house(4, w), 112, 16)] if w == WOOD else []),
                         people=[("woman_1.png", 5, 5)])))
        if w != WOOD:
            im = cells[-1][1]; Z.paste(im, T.house(5, w), 16, 16); Z.paste(im, T.house(4, w), 112, 16); Z.npc(im, "woman_1.png", 5, 5)
    cells.append(("Power line, east to west: plain pole, transformer, street lamp",
                  on(19, 6, ("power lines", T.line(8, ["plain", "transformer", "lamp"]), 16, 16), people=[("hiker.png", 6, 4)])))
    ns = on(5, 11, ("power lines", T.wire_ns(6), 32, 24), ("power lines", T.pole(), 32, 8), ("power lines", T.pole(), 32, 104), people=[("camper.png", 3, 8)])
    cells.append(("North to south", ns))
    cells.append(("Lanterns, 5 cells apart", on(13, 4, over=[("lanterns", T.string(5, poles=3), 16, 16)], people=[("woman_1.png", 4, 2), ("hiker.png", 8, 3)])))
    cells.append(("Bunting on the same poles", on(8, 4, ("bunting", T.string(5, "bunting"), 16, 16))))
    cells.append(("Lanterns north to south", on(4, 8, ("lanterns", T.string_ns(5), 16, 8))))
    cells.append(("Tosa Reserve benches, as they are", on(11, 4, ("benches", T.lift(T.RES, T.BENCHES["back"]), 16, 16),
                 ("benches", T.lift(T.RES, T.BENCHES["front"]), 72, 16), ("benches", T.lift(T.RES, T.BENCHES["sides"]), 128, 16))))
    Z.board(os.path.join(OUT, "1_town.png"), "Pinestamp: houses, power lines, lanterns, benches", "Houses are Verdanturf's, 1:1, with only the four log colours changed", cells)


def sheet_stalls():
    cells = []
    who = ["woman_1.png", "cook.png", "hiker.png", "man_3.png", "girl_1.png", "maniac.png", "expert_f.png", "fat_man.png", "beauty.png", "gentleman.png", "chef.png"]
    for k, (cap, f) in enumerate(F.STALLS):
        a = f()
        im = Z.ground(5, 6)
        Z.check("stall: " + cap, a); Z.paste(im, a, 16, 16)
        Z.npc(im, who[k], 2, 3)                                       # the vendor, then the roof and the counter over them
        top = Art(48, 64)
        for y in list(range(0, 28)) + list(range(43, 64)):
            top.px[y] = a.px[y]
        Z.paste(im, top, 16, 16)
        cells.append((cap, im))
    for cap, f in F.SMALL:
        cells.append((cap, on(5 if "mat" in cap else 4, 5, ("stall: " + cap, f(), 16, 16))))
    cells.append(("Packed up, on days with no market", on(5, 6, ("stall: packed", F.packed(), 16, 16))))
    cells.append(("Harvest gate", on(7, 5, people=[("girl_1.png", 3, 4)], over=[("harvest gate", F.arch(), 16, 8)])))
    cells.append(("Giant pumpkin winner", on(4, 5, ("giant pumpkin", F.giant_pumpkin(), 16, 24))))
    cells.append(("Festival drum", on(4, 5, ("drum", F.drum(), 16, 24))))
    Z.board(os.path.join(OUT, "2_stalls.png"), "Pinestamp: festival and market stalls", "Vendors stand inside, between the roof and the counter", cells)


def sheet_farm():
    cells = []
    im = on(7, 5, ("soil", A.soil(5, 3), 16, 16)); cells.append(("Tilled soil", im))
    cells.append(("Just watered", on(5, 5, ("soil", A.soil(3, 3, True), 16, 16))))
    cs = A.crops()
    im = Z.ground(13, 6); Z.paste(im, Z.check("soil", A.soil(11, 4)), 16, 16)
    for k, (n, a) in enumerate(cs[:7]):
        Z.check("crops", a)
        for d in (0,):
            Z.paste(im, a, 16 + 16 * (k + 2 * 0) + (k > 0) * 0, 16 * 2); Z.paste(im, a, 16 + 16 * k, 16 * 4)
    for k, (n, a) in enumerate(cs[7:]):
        Z.check("crops", a); Z.paste(im, a, 16 * (9 + k), 16); Z.paste(im, a, 16 * (9 + k), 48)
    cells.append(("Seedlings, young, carrots, pak choi, cabbage, pumpkin, strawberry; sweetcorn, tomatoes, aubergines", im))
    cells.append(("Scarecrows", on(5, 4, ("scarecrow", A.scarecrow(), 16, 16), ("scarecrow", A.scarecrow("pumpkin"), 48, 16))))
    cells.append(("Tractor, side and front, with trailer", on(12, 5, ("tractor", A.trailer(), 8, 32), ("tractor", A.tractor(), 56, 16), ("tractor", A.tractor_front(), 128, 16), people=[("hiker.png", 10, 3)])))
    cells.append(("Hay bales", on(8, 4, ("hay", A.bales(), 16, 32), ("hay", A.bales(3), 40, 16), ("hay", A.round_bale(), 80, 16))))
    cells.append(("Tool shed", on(5, 6, ("sheds", A.tool_shed(), 16, 16), people=[("woman_1.png", 3, 5)])))
    cells.append(("Barn", on(7, 7, ("barn", A.barn(), 16, 16), people=[("camper.png", 5, 6)])))
    cells.append(("Greenhouse", on(5, 6, ("greenhouse", A.greenhouse(), 16, 16))))
    things, x = [], 8
    caps = []
    for n, a in A.small():
        things.append(("yard", a, x, 40 - a.h + 8)); x += a.w + 8; caps.append(n.lower())
    cells.append((", ".join(caps).capitalize(), on((x + 15) // 16, 4, *things)))
    cells.append(("Allotment fence", on(9, 6, ("fence", A.fence_run(7, 4), 16, 16))))
    Z.board(os.path.join(OUT, "3_farm.png"), "Pinestamp: allotments and farm", "Crops sit in the top layer over any soil; tall ones cover a walker's feet from behind", cells)


def real_map(changes):
    """Pinestamp as it is in the repo, with some cells changed. Read only"""
    import struct
    raw = open(os.path.join(ROOT, "data/layouts/PinestampTown/map.bin"), "rb").read()
    g = [list(r) for r in zip(*[iter(c & 0x3FF for c in struct.unpack("<896H", raw[:1792]))] * 32)]
    changes(g)
    im = Z.Image.new("RGB", (512, 448))
    for y, r in enumerate(g):
        for x, c in enumerate(r):
            Z.GEN.render_meta(im, c, x * 16, y * 16)
    return im


def sand(g, cells):
    for x, y in cells:
        n, s, e, w = [(x + i, y + j) in cells or (0 <= y + j < 28 and 0 <= x + i < 32 and 0x118 <= g[y + j][x + i] <= 0x12A)
                      for i, j in ((0, -1), (0, 1), (1, 0), (-1, 0))]
        g[y][x] = 0x121 + (0 if n and s else -8 if not n else 8) + (0 if e and w else -1 if not w else 1)


def standing(im, a, who, x, y):
    """a stall at cell x, y with its vendor"""
    Z.paste(im, a, x * 16, y * 16)
    Z.npc(im, who, x + 1, y + 2)
    top = Art(48, 64)
    for j in list(range(0, 28)) + list(range(43, 64)):
        top.px[j] = a.px[j]
    Z.paste(im, top, x * 16, y * 16)


def sheet_festival():
    def ch(g):
        for x0, x1, y0, y1 in ((8, 12, 6, 9), (7, 7, 8, 9), (18, 22, 4, 7), (12, 15, 14, 17), (8, 9, 20, 21), (26, 27, 11, 15)):
            for y in range(y0, y1 + 1):
                for x in range(x0, x1 + 1):
                    g[y][x] = 1
        area = {(x, y) for x in range(4, 26) for y in range(9, 13)} | {(x, y) for x in range(13, 26) for y in range(9, 14)}
        for x, y in list(area) + [(4, 11)]:
            g[y][x] = 1
        sand(g, area)
        for x in (16, 17):
            g[8][x] = 0x120 + 2 * (x - 16)
            g[9][x] = g[13][x] = 0x121
    im = real_map(ch)
    put = lambda a, x, y: Z.paste(im, a, x * 16, y * 16)
    put(T.house(5), 5, 5), put(T.house(5), 19, 2), put(T.house(4), 12, 14)
    S = {n: f for n, f in F.STALLS}; M = {n: f for n, f in F.SMALL}
    for n, who, x in (("Harvest vegetables", "woman_1.png", 10), ("Satay grill", "cook.png", 13), ("Festival masks", "maniac.png", 18),
                      ("Candyfloss", "girl_1.png", 21), ("Coconut and sugarcane", "fat_man.png", 24)):
        standing(im, S[n](), who, x, 8)
    put(M["Shaved ice cart"](), 5, 9), put(M["Kueh cart"](), 8, 9)
    put(M["Pottery mat"](), 18, 20)
    put(F.giant_pumpkin(), 4, 13)
    put(T.lift(T.RES, T.BENCHES["back"]), 8, 20)
    for w, x, y in (("lass.png", 12, 12), ("hiker.png", 15, 13), ("gentleman.png", 19, 12), ("little_boy.png", 21, 13), ("boy_1.png", 6, 12),
                    ("expert_f.png", 9, 12), ("beauty.png", 16, 10), ("camper.png", 17, 19)):
        Z.npc(im, w, x, y)
    put(T.string(5, poles=3), 13, 12), put(F.arch(), 14, 3)
    put(T.line(7, ["plain", "transformer", "lamp"]), 7, 18)
    Z.board(os.path.join(OUT, FILES["festival"]), "Harvest festival, on the real Pinestamp map" + TAG,
            "Mockup only. Log houses replace the three tiled ones; the sand square is widened for the stalls", [("", im)], scale=3, width=1600)


def sheet_allotments():
    W, H = 32, 22
    path = {(x, y) for x in range(W) for y in (10, 11)} | {(x, y) for x in (15, 16) for y in range(5, 12)}
    im = Z.ground(W, H, path)
    put = lambda a, x, y: Z.paste(im, a, x * 16, y * 16)
    put(A.barn(), 13, 1), put(A.tool_shed(), 2, 5), put(A.greenhouse(), 6, 5), put(T.house(5), 27, 5)
    put(A.round_bale(), 19, 4), put(A.bales(3), 10, 4)
    for n, x, y in RIG:
        Z.paste(im, getattr(A, n)(), x, y)
    cr = dict(A.crops())

    def plot(x, y, w, h, rows, wet=False):
        put(A.fence_run(w + 2, h + 3), x - 1, y - 1)
        put(A.soil(w, h, wet), x, y)
        for j, n in enumerate(rows):
            for i in range(w):
                if n:
                    put(cr[n], x + i, y + j - (cr[n].h > 16))
    plot(2, 14, 7, 4, ["Cabbage", "Carrots", None, "Sweetcorn"])
    plot(13, 14, 7, 4, ["Seedlings", "Young plants", "Strawberries", None], True)
    plot(24, 14, 7, 4, ["Pumpkins", "Pak choi", None, "Tomatoes on canes"])
    put(A.scarecrow(), 5, 15), put(A.scarecrow("pumpkin"), 27, 15), Z.npc(im, "expert_m.png", 16, 17)
    it = dict(A.small())
    for n, x, y in (("Compost bay", 10, 14), ("Rain butt", 10, 16), ("Wheelbarrow", 21, 18), ("Hand pump", 21, 14), ("Spade and fork", 22, 15),
                    ("Crate of tomatoes", 5, 8), ("Crate of squash", 9, 8), ("Milk churn", 12, 5), ("Sacks of seed", 18, 5),
                    ("Plot marker", 4, 18), ("Plot marker", 15, 18), ("Plot marker", 26, 18)):
        if n in it:                                                         # V2 has no milk churn
            put(it[n], x, y)
    Z.npc(im, "hiker.png", 12, 11), Z.npc(im, "woman_1.png", 24, 11)
    put(T.line(9, ["lamp", "plain", "plain", "plain"]), 1, 9)
    Z.board(os.path.join(OUT, FILES["allotments"]), "The allotments" + TAG, "Mockup only: a made-up layout to show the pieces together", [("", im)], scale=3, width=1600)


def budget():
    """unique tiles per group, and the two-tileset split"""
    G = Z.KEYS
    u = lambda names: len(set().union(*(G[n] for n in names)))
    stalls = [n for n in G if n.startswith("stall")]
    FEST = ["harvest gate", "giant pumpkin", "drum"]
    town = ["houses", "power lines", "lanterns", "bunting", "benches"]
    farm = ["soil", "crops", "scarecrow", "tractor", "hay", "sheds", "barn", "greenhouse", "yard", "fence"]
    print("everything", u(list(G)))
    print("town pieces", u(town), " town + all stalls + festival", u(town + stalls + FEST))
    print("farm alone", u(farm), " farm + houses, power, benches", u(farm + ["houses", "power lines", "benches"]))
    base = town + stalls + FEST
    for n in stalls + FEST + ["bunting"]:
        print("   without", n, u([k for k in base if k != n]))
    out = ["drum", "stall: Allotment surplus mat", "stall: Flowers"]
    print("town, all stalls and festival, less", out, u([k for k in base if k not in out]))


if __name__ == "__main__":
    which = sys.argv[1:]
    for n, f in (("town", sheet_town), ("stalls", sheet_stalls), ("farm", sheet_farm), ("festival", sheet_festival), ("allotments", sheet_allotments)):
        if not which or n in which:
            f()
    print(Z.BY, len(Z.TILES)); print("clashes", len(Z.BAD)); [print(b) for b in Z.BAD[:40]]
    if not which:
        budget()
