"""Kantu Falls, look C, set into the land (docs/orchid/water_plant.md). Mockups only: nothing here changes the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/falls_site.py

The pump house stands in the corner between the cliff and the pool, the beds step down the slope beside it and run off into the river, and Route 304's road,
which stops at the border today, comes in to the stairs and the door. Almost all of it is the map's own tileset: pond banks, ledges, road, decks, thatch."""
import falls as F
import wart_gen3 as W
from falls import AP, SH, TP, kit, who

X0, X1, BACK, FOOT = 41, 47, 43, 50                                 # the building, its back row and its front wall's bottom row
F.Y1 = 62                                                       # falls.py stops three rows short of the river
BED = (49, 52), (44, 47), (49, 51)                                  # columns, then the upper bed's rows and the lower one's
STEP, YARD = 48, (52, 53)                                           # the row with the step in it, and the yard
LIGHT = kit.meta(SH, 0x0A1)


def b(m, x, y, n, solid=None, sec=None):
    if F.X0 <= x <= F.X1 and F.Y0 <= y <= F.Y1:
        F.b(m, x, y, n, solid, sec)


def lay(m, cells, ids, solid=False):
    """an autotile with nine pieces: corners on the outside, plain middles for inside corners"""
    for x, y in cells:
        u, d, l, r = (x, y - 1) in cells, (x, y + 1) in cells, (x - 1, y) in cells or x - 1 < F.X0, (x + 1, y) in cells or x + 1 > 64
        b(m, x, y, ids[(1 if u and d else 0 if d else 2) * 3 + (1 if l and r else 0 if r else 2)], solid)


SAND = (0x118, 0x119, 0x11A, 0x120, 0x121, 0x122, 0x128, 0x129, 0x12A)
EARTH = (0x103, 0x104, 0x105, 0x10B, 0x10C, 0x10D, 0x113, 0x114, 0x115)
PALE = (0x1D0, 0x1D1, 0x1D2, 0x1D8, 0x1D9, 0x1DA, 0x1E0, 0x1E1, 0x1E2)
DEEP = {(115, 189, 246): (82, 106, 213), (74, 115, 172): (41, 65, 139)}


def water_colours():
    from collections import Counter
    return [c for c, _ in Counter(kit.meta(SH, 0x0B1).convert("RGB").get_flattened_data()).most_common(8)]


def pond(m, cells, dry=False, on_earth=False):
    """General's pond: the far bank shows its side, the near one is hidden. dry: the same banks, with earth where the water was"""
    for x, y in cells:
        u, l, r = (x, y - 1) in cells, (x - 1, y) in cells, (x + 1, y) in cells
        n = (0x0B8, 0x0A1, 0x0BA)[0 if not l else 2 if not r else 1] if u else (0x0B0, 0x0B1, 0x0B2)[0 if not l else 2 if not r else 1]
        if dry:
            im = kit.recolour(kit.meta(SH, n), {**DUG, **SOIL} if on_earth else DUG)
            F.put(m, im, x, y, ("dug", n, on_earth), solid=["#"])
        else:
            b(m, x, y, n, True)


_w = kit.meta(SH, 0x0A1).convert("RGB").getpixel((8, 8))
_d = kit.meta(SH, 0x0B1).convert("RGB").getpixel((8, 7))
DUG = {_w: W.E2, _d: W.E3}
SOIL = {(115, 197, 164): W.E2, (164, 213, 197): W.E1, (65, 180, 131): W.E3, (24, 164, 106): W.E4}


BROOK = [(x, y) for y, xs in ((54, (49, 50)), (55, (49, 50)), (56, (48, 49, 50)), (57, (48, 49)), (58, (47, 48, 49)), (59, (47, 48)), (60, (48,))) for x in xs]


def brook(m, dry=False):
    """from the culvert under the road down to the river, winding. The river's own blue, with the pool's banks"""
    cells = set(BROOK)
    for x, y in BROOK:
        u, l, r = (x, y - 1) in cells, (x - 1, y) in cells or y == 60, (x + 1, y) in cells or y == 60
        n = (0x190 if not l else 0x192 if not r else 0x170) if u else (0x188 if not l else 0x18A if not r else 0x189)
        if dry:
            F.put(m, kit.recolour(kit.meta(SH, n), {**DUG, **DEEPS}), x, y, ("dug brook", n), solid=["#"])
        else:
            b(m, x, y, n, True)


DEEPS = {kit.meta(SH, 0x170).convert("RGB").getpixel(q): W.E2 for q in ((0, 0), (5, 5), (8, 3), (3, 9))}
DEEPS.update({c: W.E2 for c in set(kit.meta(SH, 0x170).convert("RGB").get_flattened_data())})
DEEPS.update({c: W.E3 for c in set(kit.meta(SH, 0x171).convert("RGB").get_flattened_data()) if c not in DEEPS})


ROUTE304 = True                                                 # Route 304's road carries on to the stairs, at every stage (the owner: "Yes to all")


def road(m, to_yard=True):
    if not ROUTE304 and not to_yard:
        return set()
    cells = {(x, y) for x in range(53, 65 if ROUTE304 else 56) for y in (40, 41)} | {(x, 39) for x in (53, 54)}
    if to_yard:
        cells |= {(x, y) for x in (54, 55) for y in range(40, 48)} | {(x, y) for x in (55, 56) for y in range(47, 54)} | {(x, y) for x in range(X0, 57) for y in YARD}
    lay(m, cells, SAND)
    for x in (53, 54):                                             # up to the foot of the stairs
        b(m, x, 39, 0x121 if False else (0x120 if x == 53 else 0x122), False)
    return cells


def ledge(m, x0, x1, y):
    for x in range(x0, x1 + 1):
        b(m, x, y, 0x087 if x < x1 else 0x0D6, True)


def green(m):
    """what grows there already, and where it's put back"""
    for x, y, n in ((41, 42, 0x025), (42, 42, 0x004), (43, 42, 0x025), (48, 42, 0x004)):
        b(m, x, y, n, n != 4)


def shell(m, cols=None, thatch=False):
    F.shell(m, X0, X1, FOOT, roof=4)
    for x in (X0 + 1, X1 - 1):
        F.put(m, W.window(), x, FOOT - 1, ("window",), dy=-2)
    F.roof_bits(m, FOOT, ((X0 + 1, 0x3A6), (X1 - 1, 0x3A6)))


def half(m, roofed=0):
    """walls up, no roof. roofed: how many columns of it are on"""
    import front
    w = X1 - X0 + 1
    F.put(m, W.open_top(w * 16, 5 * 16 + 8), X0, BACK, ("open top",))
    for i in range(w):
        e, x = 0 if i == 0 else 2 if i == w - 1 else 1, X0 + i
        for y, t in ((FOOT, (0x3A2, 0x3A3, 0x3A4)), (FOOT - 1, (0x39F, 0x3A0, 0x3A1))):
            b(m, x, y, t[e], True, TP)
        for q in (0, 1):
            front.quad(m, (x - F.X0) * 2 + q, (FOOT - 1 - F.Y0) * 2, TP, (0x39F, 0x3A0, 0x3A1)[e], 2 + q)
        for y in range(BACK, FOOT - 1):
            m.solid[y - F.Y0][x - F.X0] = True
    F.put(m, W.wall_top(w * 16), X0, FOOT - 2, ("wall top",))
    F.put(m, W.doorway(), X0 + 2, FOOT - 1, ("doorway",))
    if roofed:
        own = m.im.copy()
        F.shell(m, X0, X1, FOOT, roof=4)
        cut = ((X0 + roofed - F.X0) * 16 - 1, (BACK - F.Y0) * 16, (X1 + 1 - F.X0) * 16, (FOOT + 1 - F.Y0) * 16)
        m.im.paste(own.crop(cut), cut[:2])
        lo = ((X0 - F.X0) * 16, (FOOT - 1 - F.Y0) * 16, (X1 + 1 - F.X0) * 16, (FOOT + 1 - F.Y0) * 16)
        m.im.paste(own.crop(lo), lo[:2])
        from PIL import ImageDraw
        ImageDraw.Draw(m.im).line((cut[0], cut[1] + 12, cut[0], (FOOT - 3 - F.Y0) * 16 + 4), fill=W.INK + (255,))


def scaffold(m, x, y=FOOT - 2):
    F.put(m, W.g3.scaffold(), x, y, ("scaffold",), dy=4)


def pipe(m):
    F.put(m, W.headwall(), 45, 41, ("headwall",), dy=2, dx=4, solid=["###", "###"])


def beds(m, state):
    """state: dug, wet (filling by itself) or pond (the visitor centre's)"""
    cols = range(BED[0][0], BED[0][1] + 1)
    for rows in BED[1:]:
        pond(m, {(x, y) for x in cols for y in range(rows[0], rows[1] + 1)}, state == "dug")
    for x in cols:
        b(m, x, STEP, 0x087, True)
    b(m, BED[0][1] + 1, STEP, 0x0D6, True)
    b(m, BED[0][0] - 1, STEP, 0x0D5, True)
    F.put(m, W.weir("dry" if state == "dug" else "full"), 49, STEP - 1, ("weir", state == "dug"), dx=8, dy=6)
    brook(m, state == "dug")
    F.put(m, W.culvert("dry" if state == "dug" else "wet"), 49, 54, ("culvert", state == "dug"), dy=-4)
    F.put(m, W.sluice(), 50, YARD[0] - 1, ("sluice",), dy=3)


# (48, 40) is the hopping stone in the pool. With the intake in, a surfer couldn't get past it to the falls
FLOOD = [(x, 42) for x in range(44, 49)] + [(48, 40), (39, 57), (40, 57), (38, 57), (42, 58), (43, 58), (45, 59), (46, 59), (47, 59), (39, 50), (38, 51), (37, 52), (36, 53), (48, 60)]


def flood(m):
    """stage 5: the pool is over its near edge and the river over its bank"""
    for x, y in FLOOD:
        b(m, x, y, 0x170, True)


def cargo(m, *q):
    for x, y, n in q:
        F.cargo(m, x, y, n)


def lorry(m, x, y):
    for i, (q, r) in enumerate(((0x2D5, 0x2DD), (0x2D6, 0x2DE), (0x2D7, 0x2DF))):
        for j, k in enumerate((q, r)):
            im = kit.lift(kit.meta(AP, k), [kit.meta(AP, 0x241), kit.meta(AP, 0x001)])
            m.im.alpha_composite(im, ((x + i - F.X0) * 16, (y + j - F.Y0) * 16)), m.count(AP, k)
            m.solid[y + j - F.Y0][x + i - F.X0] = True


def bench(m):
    for i, n in enumerate((0x308, 0x309, 0x30A)):
        b(m, 56 + i, 43, n, True)


def tree(m, x, y):
    for i, n in ((0, 0x1CE), (1, 0x1CF)):
        b(m, x + i, y, n, False), b(m, x + i, y + 1, n + 14, True)


def stage(n, people=True):
    m = F.Falls()
    P = (lambda *k, **kw: who(m, *k, **kw)) if people else (lambda *k, **kw: None)
    if n < 2:
        m = F.stage(n, "C", people)
        road(m, False)
        return m
    if n == 2:
        road(m, False)                                             # Route 304 shows the last seven columns, so they look the same at every stage
        for x, y in ((X0, BACK), (X0 + 3, BACK), (X1, BACK), (X0, FOOT), (X0 + 3, FOOT), (X1, FOOT), (49, 44), (52, 44), (49, 50), (52, 50)):
            F.put(m, W.peg(), x, y, ("peg",), solid=["#"])
        for x, y, w in ((X0, BACK, 3), (X0 + 3, BACK, 3), (X0, FOOT, 3), (X0 + 3, FOOT, 3), (49, 44, 3), (49, 50, 3)):
            F.put(m, W.string(w * 16 - 6), x, y, ("string", w), dx=11)
        for x in range(X0, 53, 3):
            b(m, x, 52, 0x2EC, True, TP)
            b(m, x + 1, 52, 0x2EC, True, TP) if x < 52 else None
        for y in (43, 46, 49):
            b(m, 54, y, 0x2EE, True, TP)
        P("scientist_1", 44, 47, "right"), P("construction_worker", 46, 47, "left"), P("expert_f", 50, 54, "up")
        return m
    green(m)
    if n == 3:
        road(m)
        lay(m, {(x, y) for x in range(X0, 53) for y in range(BACK, YARD[0])}, EARTH)
        pond(m, {(x, y) for x in range(X0 + 1, X1) for y in range(BACK + 1, FOOT)}, True, True)
        for y in (46, 48):
            for x in (42, 44):
                F.put(m, W.footing(), x, y, ("footing",), dx=8, dy=-4)
        pond(m, {(x, y) for x in (49, 50, 51) for y in (45, 46)}, True, True)
        F.put(m, W.heap(), 49, 48, ("heap",), dy=-4, solid=["##"] * 2), F.put(m, W.heap(), 51, 49, ("heap",), dy=-4, solid=["##"] * 2)
        cargo(m, (X0, 51, 0x25A), (42, 51, 0x25A), (47, 51, 0x285))
        lorry(m, 50, 52)
        for y in (43, 46, 49):
            b(m, 57, y, 0x2EE, True, TP)
        P("construction_worker", 45, 51, "up"), P("construction_worker", 48, 47, "right"), P("construction_worker", 48, 53, "right"), P("hiker", 58, 47, "left")
        return m
    if n == 7:
        return centre(m, P)
    road(m)
    lay(m, {(x, y) for x in range(X0, 49) for y in range(BACK, YARD[0])}, EARTH)
    beds(m, "dug" if n == 4 else "wet")
    half(m, 0 if n == 4 else 4)
    if n == 5:
        flood(m)
    pipe(m)
    if n < 6:
        scaffold(m, X0), scaffold(m, X1 - 1)
        cargo(m, (X0, 52, 0x25A), (X0, 53, 0x25A), (48, 50, 0x285), (48, 51, 0x286))
    if n == 4:
        for y in (43, 46, 49):
            b(m, 53, y, 0x2EE, True, TP)
        P("construction_worker", 43, 52, "up"), P("construction_worker", 46, 52, "left"), P("construction_worker", 54, 50, "left"), P("old_woman", 58, 47, "left"), P("hiker", 50, 42, "up")
    elif n == 5:
        for x in (43, 44, 45):
            b(m, x, 51, 0x2EC, True, TP)
        P("construction_worker", 51, 52, "up"), P("scientist_1", 50, 42, "left"), P("old_woman", 51, 43, "left"), P("construction_worker", 47, 53, "right")
    else:
        scaffold(m, X1 - 1)
        for x in (42, 43, 44, 45, 46):
            b(m, x, 52, 0x2EC, True, TP)
        b(m, 47, 54, 0x01B, True)
        P("pokemon_ranger_m", 48, 54, "up"), P("old_woman", 46, 55, "up")
    return m


def centre(m, P):
    """stage 7: the visitor centre. The map's own thatch, timber and decks go on the front, and the beds are ponds"""
    road(m)
    beds(m, "pond")
    shell(m)
    porch(m)
    for x, y, n in ((49, 46, 0x330), (52, 45, 0x331), (51, 46, 0x330), (50, 45, 0x332), (51, 45, 0x333), (50, 50, 0x330), (52, 50, 0x331), (49, 51, 0x333), (52, 51, 0x332)):
        F.over(m, x, y, n, SH, True, [LIGHT])
    for i, n in enumerate((0x355, 0x356)):                         # the Reserve's own map board
        b(m, 47 + i, 54, n, True), b(m, 47 + i, 55, (0x35D, 0x35E)[i], True)
    for x, y in ((52, 55), (54, 56), (56, 55), (52, 58), (43, 56)):
        tree(m, x, y)
    for x, y in ((48, 44), (48, 46), (53, 45), (53, 50), (48, 49), (41, 54), (45, 54), (57, 44), (57, 46), (53, 54)):
        b(m, x, y, 0x004, False)
    for x, y in ((48, 45), (48, 50), (53, 43), (53, 47), (41, 51), (47, 51), (43, 54), (57, 45), (46, 54)):
        b(m, x, y, 0x025, True)
    for i, n in enumerate((0x314, 0x315, 0x316)):
        b(m, 50 + i, 43, n, True)
    b(m, 51, 57, 0x317, True), b(m, 56, 59, 0x227, True), b(m, 45, 57, 0x217, True)
    for x, y in ((45, 56), (45, 58), (46, 57), (54, 58), (55, 58), (55, 59), (57, 57), (56, 57)):
        b(m, x, y, 0x00D, False)
    P("pokemon_ranger_f", 46, 52, "right"), P("boy_1", 51, 52, "up"), P("girl_1", 52, 52, "up"), P("woman_2", 53, 53, "left"), P("little_boy", 47, 52, "left"), P("picnicker", 47, 56, "up"), P("camper", 57, 49, "left")
    for n, x, y in (("lotad", 50, 46), ("marill", 51, 50)):
        im = kit.pokemon(n)
        m.who(im, x - F.X0, y - F.Y0)
    return m


def porch(m):
    """five squares of thatch on timber posts over the doors"""
    y = FOOT - 3
    for j, r in enumerate(((0x350, 0x351, 0x352, 0x353, 0x354), (0x358, 0x359, 0x35A, 0x35B, 0x35C))):
        for i, n in enumerate(r):
            F.over(m, X0 + 1 + i, y + j, n, SH)
    F.put(m, W.lodge(), X0 + 1, y + 2, ("lodge",), solid=["#####", "##.##"])


def crop(m, x0=38, y0=38, x1=62, y1=61):
    return m.render().crop(((x0 - F.X0) * 16, (y0 - F.Y0) * 16, (x1 + 1 - F.X0) * 16, (min(y1, F.Y1) + 1 - F.Y0) * 16))


NAMES = ("2. Approved: pegs, tape and barriers", "3. Digging: the footings, the first bed, and a track down to the yard", "4. Building: walls up, the beds dug, the intake in the pool",
         "5. The warm river: half the roof on, pool and river over their banks, the beds fill by themselves", "6. The rally: nobody's building. A Ranger and a board", "7. The visitor centre: thatch, timber and two ponds")

if __name__ == "__main__":
    kit.sheet("13_site_in_the_land.png", "Kantu Falls: look C, set into the land", [(t, crop(stage(int(t[0])))) for t in NAMES], 2, 2, (
        "It stands in the corner between the cliff and the pool. The beds step down the slope beside it and run off into the river.", "The road is Route 304's, which stops at the border today. It would reach the stairs from the start. Nothing here is in the game."))
    for n in range(2, 8):                                          # the bridge over the river to the stairs, the door, the pool, and the road out
        got = stage(n, False).reach((37 - F.X0, 56 - F.Y0))
        bad = [q for q in ((53, 39), (44, 51 if n == 7 else 53), (49, 42), (64, 41)) if (q[0] - F.X0, q[1] - F.Y0) not in got]
        print("stage", n, "cut off:", bad)
    m = stage(7, False)
    print("reused, new, palettes, blocks:", m.budget())
