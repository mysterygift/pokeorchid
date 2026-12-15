"""Pinestamp V2: perspective, shading and outline pass. V1 beside V2, then both scenes again.
usage: .venv/bin/python dev_scripts/pinestamp_tileset/mockups2.py   -> mockups/v2_*.png and a tile count"""
import sys, os
from types import SimpleNamespace as NS
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from core import *  # noqa
import town as T1, town2 as T2, stalls as S1, stalls2 as S2, farm as F1, farm2 as F2, solid, vehicles as V
import sheet as Z
import mockups as M

OUT = M.OUT
WHO = ["woman_1.png", "cook.png", "hiker.png", "man_3.png", "girl_1.png", "maniac.png", "expert_f.png", "fat_man.png", "beauty.png", "gentleman.png", "chef.png"]


def lit(name, a):
    """a piece with its shadow on the grass"""
    return Art(a.w, a.h).blit(F2.ground(name, a)).blit(a)


def layers(b, f):
    """a stall as the game stores it: (bottom, top). The outer 8 px columns hold ground underneath, so there the post goes in the top"""
    lo, hi = Art(b.w, b.h), Art(b.w, b.h)
    for ty in range(0, b.h, 8):
        for tx in range(0, b.w, 8):
            cell = [(tx + i, ty + j) for i in range(8) for j in range(8)]
            opaque = all(f.px[y][x] for x, y in cell)
            solid_ = all(b.px[y][x] for x, y in cell)
            for x, y in cell:
                if opaque or solid_:
                    hi.px[y][x] = f.px[y][x]
                    lo.px[y][x] = None if opaque else b.px[y][x]
                else:
                    hi.px[y][x] = f.px[y][x] or b.px[y][x]
    return lo, hi


def two(a, b, w=None, h=None, dx=8, dy=8, people=()):
    """V1 | V2 on grass. people: (file, cell x, cell y)"""
    w = w or -(-(max(a.w, b.w) + dx + 8) // 16); h = h or -(-(max(a.h, b.h) + dy + 8) // 16)
    im = Z.Image.new("RGB", (w * 32 + 2, h * 16), Z.BG)
    for k, q in enumerate((a, b)):
        g = Z.ground(w, h); Z.paste(g, q, dx, dy)
        for n, x, y in people:
            Z.npc(g, n, x, y)
        im.paste(g, (k * (w * 16 + 2), 0))
    return im


def serve(s, who, v2):
    """a stall with its vendor inside, 5 x 6 cells"""
    im = Z.ground(5, 6)
    if v2:
        Z.paste(im, s[0], 16, 16); Z.npc(im, who, 2, 3); Z.paste(im, s[1], 16, 16)
    else:
        M.standing(im, s, who, 1, 1)
    return im


def join(a, b):
    im = Z.Image.new("RGB", (a.width + b.width + 2, a.height), Z.BG)
    im.paste(a, (0, 0)); im.paste(b, (a.width + 2, 0))
    return im


SUB = "Left: V1. Right: V2. "


def sheet_buildings():
    c = []
    for cap, a, n, b in (("Barn", F1.barn(), "barn", solid.barn()), ("Tool shed", F1.tool_shed(), "tool shed", solid.tool_shed()),
                         ("Greenhouse", F1.greenhouse(), "greenhouse", solid.greenhouse())):
        c.append((cap, two(a, lit(n, b), a.w // 16 + 2, a.h // 16 + 2, 16, 16, [("woman_1.png", a.w // 16, a.h // 16 + 1)])))
    c.append(("Power poles: plain, transformer, lamp", two(T1.line(6, ["plain", "transformer", "lamp"]), T2.line(6, ["plain", "transformer", "lamp"]))))
    c.append(("Lanterns", two(T1.string(5), T2.string(5)))), c.append(("Bunting", two(T1.string(5, "bunting"), T2.string(5, "bunting"))))
    c.append(("North to south", two(T1.string_ns(4), T2.string_ns(4))))
    c.append(("Harvest gate", two(S1.arch(), S2.arch())))
    c.append(("Giant pumpkin", two(S1.giant_pumpkin(), lit("pumpkin", S2.giant_pumpkin()))))
    Z.board(os.path.join(OUT, "v2_1_buildings_town.png"), "Pinestamp V2: buildings, poles, lanterns, festival pieces",
            SUB + "Rebuilt as solids from their footprints: roofs in full, corners cut, shadows on the grass. Houses and benches are unchanged", c, 3, 1700)


def sheet_stalls():
    c = [(n, join(serve(f(), WHO[k], False), serve(S2.STALLS[k][1](), WHO[k], True))) for k, (n, f) in enumerate(S1.STALLS)]
    c += [(n, two(f(), S2.SMALL[k][1]())) for k, (n, f) in enumerate(S1.SMALL)]
    c.append(("Packed up", two(S1.packed(), S2.packed(), 5, 6, 16, 16)))
    Z.board(os.path.join(OUT, "v2_2_stalls.png"), "Pinestamp V2: stalls", SUB + "Hipped roofs, rear wall set back, counters with cut corners and their whole top showing", c, 3, 1500)


def beds(mod):
    cs = [c for c in mod.crops() if c[0] != "Wheat"]; a = F1.soil(8, 4)
    for i, (n, q) in enumerate(cs[:7]):
        a.blit(q, 16 * i, 16)
    for i, (n, q) in enumerate(cs[7:]):
        for k in (0, 1):
            a.blit(q, 16 * (i + 4 * k) + 8, 30)
    return a


def plant(im, x, y, back, front, wet=(), sprinklers=True):
    """a working bed whose ring of rim starts at cell x, y; back and front: six crop names or None"""
    cr = dict(F2.crops()); w = len(back)
    Z.paste(im, F2.bed(w, wet), x * 16, y * 16)
    for j, row in ((2, back), (4, front)):
        for i, n in enumerate(row):
            if n:
                Z.paste(im, cr[n], (x + 1 + i) * 16, (y + j + 1) * 16 - cr[n].h)
    if sprinklers:
        Z.paste(im, F2.sprinkler(), x * 16, (y + 1) * 16), Z.paste(im, F2.sprinkler(), (x + w + 1) * 16, (y + 1) * 16)
    return im


FULL = {(i, j) for i in range(6) for j in (1, 3)}


def sheet_beds():
    c, bare = [], [None] * 6
    im = Z.ground(5, 3); [Z.paste(im, F2.plot(), 16 + 16 * k, 16) for k in range(3)]; [Z.paste(im, F2.wheat(), 16 + 16 * k, 16) for k in range(3)]
    c.append(("Ripe wheat", im))
    im = Z.ground(5, 3); [Z.paste(im, F2.trodden(), 16 + 16 * k, 16) for k in range(3)]; c.append(("Trodden furrow", im))
    im = Z.ground(3, 3); Z.paste(im, F2.sprinkler(), 16, 16); c.append(("Sprinkler", im))
    im = Z.ground(7, 3)
    for k, (a, wet) in enumerate(((F2.plot(), 0), (F2.plot(True), 1))):
        Z.paste(im, a, 16 + 48 * k, 16), Z.paste(im, a, 32 + 48 * k, 16)
    c.append(("Plot: dry, watered", im))
    c.append(("1. New bed", plant(Z.ground(10, 8), 1, 1, bare, bare, sprinklers=False)))
    im = plant(Z.ground(10, 8), 1, 1, ["Seedlings"] * 4 + [None] * 2, ["Seedlings", "Young plants", "Young plants", "Seedlings", None, None],
               {(0, 1), (1, 1), (2, 1), (0, 3), (1, 3)}, False)
    Z.npc(im, "woman_1.png", 5, 4); c.append(("2. Part planted, five plots watered by hand", im))
    im = plant(Z.ground(10, 8), 1, 1, ["Wheat"] * 3 + ["Sweetcorn"] * 3, ["Cabbage", "Pumpkins", "Carrots", "Pak choi", "Strawberries", "Aubergines"], FULL)
    c.append(("3. Ripe, with sprinklers", im))
    im = plant(Z.ground(10, 8), 1, 1, ["Wheat"] * 6, ["Tomatoes on canes"] * 3 + ["Wheat"] * 3, FULL)
    Z.npc(im, "woman_1.png", 3, 4), Z.npc(im, "expert_m.png", 6, 4); c.append(("4. Tall crops in front: you stand behind them", im))
    Z.board(os.path.join(OUT, "v2_7_working_bed.png"), "Pinestamp: the missing farm tiles",
            "Ridged soil is for planting, pale trodden soil is for walking. Each bed has 12 plots, as in the allotments plan", c, 4, 1330)


def berry(im, name, cx, cy):
    """a ripe berry tree in the NPC palette the game gives it (the PNGs are only grey placeholders)"""
    n = {"oran": 1, "leppa": 2}.get(name, 3)
    pal = [tuple(map(int, l.split())) for l in open(os.path.join(ROOT, "graphics/object_events/palettes/npc_%d.pal" % n)).read().split("\n")[3:19]]
    f = Z.Image.open(os.path.join(ROOT, "graphics/object_events/pics/berry_trees", name + ".png")).crop((80, 0, 96, 32))
    for y in range(32):
        for x in range(16):
            i = f.getpixel((x, y))
            if i:
                im.putpixel((cx * 16 + x, cy * 16 - 16 + y), pal[i % 16])


def sheet_plan():
    """the allotments as the plan sketches them: 40 x 28"""
    W, H = 40, 28
    path = {(x, y) for x in range(W) for y in (8, 9)} | {(x, y) for x in (16, 17) for y in (7, 8)}
    im = Z.ground(W, H, path); put = lambda a, x, y: Z.paste(im, a, x * 16, y * 16)
    put(lit("barn", solid.barn()), 14, 2), put(lit("tool shed", solid.tool_shed()), 2, 3), put(lit("greenhouse", solid.greenhouse()), 7, 3), put(T1.house(5), 33, 3)
    put(lit("bales 3", F2.bales(3)), 11, 5), put(lit("round bale", F2.round_bale()), 20, 5)
    for k, b in enumerate(("oran", "pecha", "leppa", "cheri", "sitrus", "lum")):                          # the berry patch, General's own soil
        x, y = 25 + 2 * (k % 3), 3 + 2 * (k // 3)
        Z.GEN.render_meta(im, 0x10c, x * 16, y * 16); berry(im, b, x, y)
    it = {n: lit(n, a) for n, a in F2.small()}
    for n, x, y in (("Compost bay", 12, 12), ("Rain butt", 12, 14), ("Hand pump", 26, 12), ("Spade and fork", 27, 14), ("Wheelbarrow", 26, 17), ("Crate of tomatoes", 5, 6),
                    ("Crate of squash", 10, 6), ("Sacks of seed", 19, 6), ("Plot marker", 5, 19), ("Plot marker", 19, 19), ("Plot marker", 33, 19)):
        put(it[n], x, y)
    B = [(1, 11, ["Wheat"] * 6, ["Cabbage"] * 3 + ["Carrots"] * 3, FULL),
         (15, 11, ["Sweetcorn"] * 6, ["Pumpkins"] * 3 + ["Strawberries"] * 3, FULL),
         (29, 11, ["Young plants"] * 6, ["Seedlings"] * 4 + [None] * 2, {(i, 1) for i in range(6)} | {(0, 3), (1, 3)}),
         (15, 20, ["Tomatoes on canes"] * 3 + ["Aubergines"] * 3, ["Pak choi"] * 6, set())]
    for k, (x, y, a, b, wet) in enumerate(B):
        put(F2.fence_run(10, 8), x, y); plant(im, x + 1, y + 1, a, b, wet, k < 2)
    put(F2.scarecrow(), 12, 18), put(F2.scarecrow("pumpkin"), 26, 20)
    Z.paste(im, V.wagon_side(), 316, 100), Z.paste(im, V.tractor_side(), 366, 100)
    Z.npc(im, "expert_m.png", 12, 9), Z.npc(im, "woman_1.png", 34, 15), Z.npc(im, "hiker.png", 28, 9)
    Z.board(os.path.join(OUT, "v2_6_allotments_scene.png"), "The allotments: V2", "Mockup only: a 40 x 28 map following the sketch in the allotments plan", [("", im)], scale=3, width=1960)


def sheet_farm():
    c = [("Crops (on V1 soil)", two(beds(F1), beds(F2))), ("Soil: V2 is a working bed", two(F1.soil(8, 4), F2.bed(6)))]
    c += [("Scarecrow", two(F1.scarecrow(), lit("scarecrow", F2.scarecrow()))), ("Pumpkin head", two(F1.scarecrow("p"), lit("scarecrow", F2.scarecrow("p"))))]
    c += [("Hay bale", two(F1.bales(), lit("bales 1", F2.bales()))), ("Bale stack", two(F1.bales(3), lit("bales 3", F2.bales(3)))),
          ("Round bale", two(F1.round_bale(), lit("round bale", F2.round_bale())))]
    v1 = dict(F1.small())
    c += [(n, two(v1[n], lit(n, a))) for n, a in F2.small()]
    c.append(("Fence", two(F1.fence_run(5, 4), F2.fence_run(5, 4))))
    Z.board(os.path.join(OUT, "v2_3_farm.png"), "Pinestamp V2: allotments", SUB + "Ridges with rounded ends, tops you look down into, soft shadows on grass", c, 4, 1700)


def sheet_vehicles():
    im = Z.ground(17, 5); [Z.paste(im, f, 2 + 66 * k, 12) for k, f in enumerate([g() for _, g in V.TRACTOR_FRAMES] + [V.tractor_side().flip()])]
    c = [("V1, drawn as tiles", M.on(9, 5, ("v1", F1.trailer(), 8, 32), ("v1", F1.tractor(), 56, 16), ("v1", F1.tractor_front(), 108, 16))),
         ("V2 tractor, as a sprite: south, north, east, west (mirrored)", im)]
    im = Z.ground(17, 5); [Z.paste(im, f(), 2 + 66 * k, 12) for k, (_, f) in enumerate(V.WAGON_FRAMES)]
    c.append(("V2 wagon: loaded and empty, side and end", im))
    im = Z.ground(10, 5); Z.npc(im, "hiker.png", 0, 3), Z.paste(im, V.wagon_side(), 18, 12), Z.paste(im, V.tractor_side(), 68, 12), Z.npc(im, "woman_1.png", 8, 3)
    c.append(("Hitched", im))
    Z.board(os.path.join(OUT, "v2_4_tractor_wagon.png"), "Pinestamp V2: tractor and wagon sprites", "64 x 64 frames, each with its own 15 colours", c, 4, 1200)


def standing(im, s, who, x, y):
    Z.paste(im, s[0], x * 16, y * 16); Z.npc(im, who, x + 1, y + 2); Z.paste(im, s[1], x * 16, y * 16)


def scenes():
    keep = M.standing
    M.T = NS(house=T1.house, lift=T1.lift, RES=T1.RES, BENCHES=T1.BENCHES, string=T2.string, line=T2.line)
    M.F = NS(STALLS=S2.STALLS, SMALL=S2.SMALL, giant_pumpkin=lambda: lit("pumpkin", S2.giant_pumpkin()), arch=S2.arch)
    M.A = NS(barn=lambda: lit("barn", solid.barn()), tool_shed=lambda: lit("tool shed", solid.tool_shed()), greenhouse=lambda: lit("greenhouse", solid.greenhouse()),
             round_bale=lambda: lit("round bale", F2.round_bale()), bales=lambda n: lit("bales 3", F2.bales(3)), trailer=V.wagon_side, tractor=V.tractor_side,
             crops=F2.crops, soil=F2.soil, fence_run=F2.fence_run, scarecrow=F2.scarecrow, small=lambda: [(n, lit(n, a)) for n, a in F2.small()])
    M.standing, M.TAG = standing, ": V2"
    M.FILES = {"festival": "v2_5_festival_in_place.png", "allotments": "v2_6_allotments_scene.png"}
    M.RIG = [("trailer", 322, 100), ("tractor", 372, 100)]
    M.sheet_festival()
    M.standing = keep


def budget():
    for s in (Z.TILES, Z.BAD, Z.BY, Z.KEYS, Z.USED):
        s.clear()
    ck = Z.check
    ck("houses", T1.house(5)), ck("houses", T1.house(4))
    for b in T1.BENCHES.values():
        ck("benches", T1.lift(T1.RES, b))
    ck("power lines", T2.line(8, ["plain", "transformer", "lamp"])), ck("power lines", T2.wire_ns(1))
    ck("lanterns", T2.string(5, poles=3)), ck("lanterns", T2.string_ns(4)), ck("bunting", T2.string(5, "bunting"))
    for n, f in S2.STALLS:
        for a in layers(*f()):
            ck("stall: " + n, a)
    for n, f in S2.SMALL:
        ck("stall: " + n, f())
    ck("stall: packed", S2.packed()), ck("harvest gate", S2.arch())

    def g(group, name, a):
        ck(group, a), ck(group, F2.ground(name, a))
    g("giant pumpkin", "pumpkin", S2.giant_pumpkin())
    ck("soil", F2.bed(6, FULL)), ck("soil", F2.bed(6)), ck("sprinkler", F2.sprinkler()), ck("wheat", F2.wheat())
    for _, a in F2.crops():
        ck("crops", a)
    for k in ("straw", "pumpkin"):
        g("scarecrow", "scarecrow", F2.scarecrow(k))
    g("hay", "bales 1", F2.bales()), g("hay", "bales 3", F2.bales(3)), g("hay", "round bale", F2.round_bale())
    g("sheds", "tool shed", solid.tool_shed()), g("barn", "barn", solid.barn()), g("greenhouse", "greenhouse", solid.greenhouse())
    for n, a in F2.small():
        g("yard", n, a)
    ck("fence", F2.fence_run(7, 4))
    G = Z.KEYS
    u = lambda names: len(set().union(*(G[n] for n in names)))
    stalls = [n for n in G if n.startswith("stall")]
    town = ["houses", "power lines", "lanterns", "bunting", "benches"]
    fest = ["harvest gate", "giant pumpkin"]
    farm = ["soil", "crops", "wheat", "sprinkler", "scarecrow", "hay", "sheds", "barn", "greenhouse", "yard", "fence"]
    print({n: len(k) for n, k in G.items()})
    print("palettes", sorted(Z.USED), "clashes", len(Z.BAD)); [print("  ", b) for b in Z.BAD[:12]]
    print("everything", u(list(G)), "| town + stalls + festival", u(town + stalls + fest), "| farm + houses, power, benches", u(farm + ["houses", "power lines", "benches"]))
    # sets follow docs/orchid/pinestamp_allotments.md: the town map must hold every stall that can stand there on a market day
    st = lambda *k: ["stall: " + n for n in k]
    market = st("Harvest vegetables", "Bakery", "Honey and jam", "Kueh cart", "Allotment surplus mat", "packed",
                "Satay grill", "Flowers", "Coconut and sugarcane", "Shaved ice cart")
    shows = st("Goldeen scooping", "Candyfloss", "Festival masks", "Ring toss and prizes") + fest + ["bunting"]
    rest = st("Sweetcorn, aubergine and squash", "Pottery mat")
    core_ = ["houses", "power lines", "lanterns", "benches"]
    print("town, all market stalls", u(core_ + market), "| with sweetcorn and pottery", u(core_ + market + rest))
    print("festival games and sweets", u(core_ + shows), "| with the vegetable, satay, coconut and surplus stands",
          u(core_ + shows + st("Harvest vegetables", "Satay grill", "Coconut and sugarcane", "Allotment surplus mat")))
    allot = farm + ["houses", "power lines", "benches"]
    print("allotments", u(allot), "| no benches", u(farm + ["houses", "power lines"]), "| no benches or power lines", u(farm + ["houses"]))


if __name__ == "__main__":
    sheet_buildings(), sheet_stalls(), sheet_farm(), sheet_vehicles(), sheet_beds(), sheet_plan(), scenes(), V.save(), budget()
