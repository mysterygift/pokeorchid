"""Kantu Falls at every stage, and three looks for the new water plant (docs/orchid/water_plant.md). Mockups only: nothing here changes the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/falls.py

Painted with the Desalination Plant's kit out of the installed tilesets, on the real map's own squares. New art is in art.py."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(1, os.path.join(HERE, "..", "desalination_plant"))
import kit  # noqa: E402
import exterior as ex  # noqa: E402
import art_depth  # noqa: E402
import wart  # noqa: E402
from PIL import Image  # noqa: E402

kit.OUT = os.path.join(HERE, "mockups")
kit.PALS["courtney"] = "courtney"
AP, TP, SH, CG = "changu_airport", "tosa_port", "tosa_reserve_shrines", "changu_cargo"
X0, Y0, X1, Y1 = 36, 34, 64, 59                                    # the part of the map that's drawn
B0, B1, FOOT = 45, 57, 53                                          # the building: 13 wide, its front wall's bottom row
MID = (B0 + B1) // 2
LX0, LX1, LY0, LY1 = 44, 57, 45, 55                                # what may be built on


class Falls(kit.Room):
    """the map's own squares, with its own numbers: m.at(x, y) is a square of KantuFalls"""

    def __init__(self):
        g, s, sec = kit.grid("KantuFalls")
        super().__init__(X1 - X0 + 1, Y1 - Y0 + 1, sec, 0x001)
        for y in range(Y0, Y1 + 1):
            for x in range(X0, X1 + 1):
                self.block(x - X0, y - Y0, g[y][x], s[y][x])
        for x, y in ((44, 43), (44, 44), (43, 46), (43, 47)):      # the two benches, put back where each stage wants them
            self.block(x - X0, y - Y0, 0x001, False)
        self.base = {}


def bench(m):
    """where the benches go: facing the pool, clear of the way to the stairs"""
    for x, y in ((43, 43), (43, 46)):
        m.block(x - X0, y - Y0, 0x307, True), m.block(x - X0, y + 1 - Y0, 0x30F, True)


def b(m, x, y, n, solid=None, sec=None):
    m.block(x - X0, y - Y0, n, solid, sec)


def put(m, im, x, y, name, solid=None, dx=0, dy=0, top=False):
    ex.put(m, im, (x - X0) * 16 + dx, (y - Y0) * 16 + dy, name, solid=solid, top=top)


def over(m, x, y, n, sec, solid=True, grounds=None):
    m.over(x - X0, y - Y0, n, sec, grounds or [kit.meta(sec, 0x001)], solid)


def cargo(m, x, y, n, solid=True):
    im = kit.lift(kit.meta(CG, n), [kit.meta(CG, 0x2A7), kit.meta(AP, 0x241)])
    m.im.alpha_composite(im, ((x - X0) * 16, (y - Y0) * 16))
    m.count(CG, n)
    m.solid[y - Y0][x - X0] = solid


def who(m, name, x, y, f="down", solid=True, **k):
    m.who(kit.person(name, f, **k), x - X0, y - Y0, solid)


def concrete(m, cells):
    own, m.sec = m.sec, AP                                           # the airport's paving, by its own numbers
    ex.apron(m, {(x - X0, y - Y0) for x, y in cells})
    m.sec = own


EARTH_IDS = {(0, 0): 0x103, (0, 1): 0x104, (0, 2): 0x105, (1, 0): 0x10B, (1, 1): 0x10C, (1, 2): 0x10D, (2, 0): 0x113, (2, 1): 0x114, (2, 2): 0x115}


def earth(m, x0, y0, x1, y1):
    """General's bare earth, with its own edges"""
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            b(m, x, y, EARTH_IDS[0 if y == y0 else 2 if y == y1 else 1, 0 if x == x0 else 2 if x == x1 else 1], False)


# ------------------------------------------------------------------ the building
def shell(m, x0, x1, foot, roof=5, top=None):
    """Tosa Port's warehouse: roof, eave, louvres, a ribbed row, the foot"""
    w = x1 - x0 + 1
    import front
    for i in range(w):
        e = 0 if i == 0 else 2 if i == w - 1 else 1
        x = x0 + i
        b(m, x, foot, (0x3A2, 0x3A3, 0x3A4)[e], True, TP)
        b(m, x, foot - 1, (0x39F, 0x3A0, 0x3A1)[e], True, TP)
        for q in (0, 1):
            front.quad(m, (x - X0) * 2 + q, (foot - 1 - Y0) * 2, TP, (0x39F, 0x3A0, 0x3A1)[e], 2 + q)
        b(m, x, foot - 2, (0x39F, 0x3A0, 0x3A1)[e], True, TP)
        b(m, x, foot - 3, (0x39C, 0x39D, 0x39E)[e], True, TP)
        for j in range(roof):
            b(m, x, foot - 4 - j, (0x399, 0x39A, 0x39B)[e], True, TP)
    put(m, wart.roof_back(w * 16), x0, foot - 3 - roof, ("roof back", w))


def windows(m, xs, foot, lit):
    for x in xs:
        put(m, wart.window(lit), x, foot - 1, ("window", lit), dy=-2)


def roof_bits(m, foot, xs):
    for x, n in xs:
        b(m, x, foot - 5, n, True, TP)


def look_a(m, state):
    """A: the warehouse, with a white entrance let into the middle"""
    shell(m, B0, B1, FOOT)
    windows(m, [B0 + 1, B0 + 2, B0 + 3, B1 - 3, B1 - 2, B1 - 1], FOOT, state == "open")
    roof_bits(m, FOOT, ((B0 + 2, 0x3A6), (B0 + 4, 0x3A5), (B1 - 4, 0x3A5), (B1 - 2, 0x3A6)))
    put(m, wart.entrance(state), MID - 2, FOOT - 3, ("entrance", state), dx=8, solid=None)


def look_b(m, state):
    """B: the same, with the waterfall temple's hall as its entrance"""
    shell(m, B0, B1, FOOT)
    windows(m, [B0 + 1, B0 + 2, B1 - 2, B1 - 1], FOOT, state == "open")
    roof_bits(m, FOOT, ((B0 + 1, 0x3A6), (B0 + 2, 0x3A5), (B1 - 2, 0x3A5), (B1 - 1, 0x3A6)))
    for j, r in enumerate((range(0x208, 0x20D), range(0x210, 0x215), range(0x218, 0x21D), range(0x220, 0x225), range(0x228, 0x22D), range(0x230, 0x235))):
        for i, n in enumerate(r):
            x, y = MID - 2 + i, FOOT - 4 + j
            im = kit.lift(kit.meta(SH, n), [kit.meta(SH, 0x001)])
            p = im.load()
            for v in range(16):
                for u in range(16):                                 # its shadow was on grass
                    if p[u, v][3] and p[u, v][:3] in ((65, 180, 131), (24, 164, 106)):
                        g = m.im.getpixel(((x - X0) * 16 + u, (y - Y0) * 16 + v))[:3]
                        p[u, v] = tuple(ex.SHADE.get(g, wart.DARKER.get(g, g))) + (255,)
            m.im.alpha_composite(im, ((x - X0) * 16, (y - Y0) * 16))
            m.count(SH, n)
            m.solid[y - Y0][x - X0] = True


def look_c(m, state):
    """C: a small pump house, and two open filter beds beside it"""
    x1 = B0 + 6
    shell(m, B0, x1, FOOT, roof=4)
    windows(m, [B0 + 1, x1 - 1], FOOT, state == "open")
    roof_bits(m, FOOT, ((B0 + 1, 0x3A6), (x1 - 1, 0x3A6)))
    put(m, wart.entrance(state), B0 + 1, FOOT - 3, ("entrance", state), dx=8)
    beds(m, "fresh")


def beds(m, state):
    """look C's two filter beds, with paving under them"""
    x1 = B0 + 6
    concrete(m, {(x, y) for x in range(x1 + 1, B1 + 1) for y in range(46, 56)} | {(x, y) for x in range(B0, x1 + 1) for y in (FOOT + 1, FOOT + 2)})
    for y in (46, 50):
        ex._basin(m, x1 + 1 - X0, y - Y0, B1 - x1, 4, state)


LOOKS = {"A": look_a, "B": look_b, "C": look_c}


def forecourt(m, look):
    if look != "C":                                                  # C's paving runs on under its filter beds
        concrete(m, {(x, y) for x in range(B0, B1 + 1) for y in (FOOT + 1, FOOT + 2)})


def intake(m, y1=44):
    """the pipe from the pool under the fall to the back of the building"""
    ex.pipeline(m, art_depth, [(x - X0, y - Y0) for x, y in ((48, 42), (48, y1))], foot=9)


# ------------------------------------------------------------------ the stages
def cone(m, x, y):
    b(m, x, y, 0x2EE, True, TP)


def barrier(m, x, y):
    b(m, x, y, 0x2EC, True, TP)


def stage(n, look="B", people=True):
    m = Falls()
    if n < 2:
        m = Falls()
        for x, y in ((44, 43), (43, 46)):
            b(m, x, y, 0x307, True), b(m, x, y + 1, 0x30F, True)
        if n == 1:
            b(m, 54, 41, 0x01B, True)
            who(m, "expert_m", 55, 42, "left") if people else None
        return m
    bench(m)
    if n == 2:
        for x in range(LX0, LX1 + 1):
            for y in (LY0, LY1):
                if (x - LX0) % 4 in (0, 1) and x < LX1:
                    barrier(m, x, y)
                elif (x - LX0) % 4 == 2:
                    cone(m, x, y)
        for y in range(LY0 + 2, LY1, 2):
            cone(m, LX0, y), cone(m, LX1, y)
        for x, y in ((46, 47), (50, 47), (54, 47), (46, 53), (50, 53), (54, 53)):
            put(m, wart.peg(), x, y, ("peg",), solid=["#"])
        put(m, wart.string(8 * 16), 46, 47, ("string",), dx=8)
        put(m, wart.string(8 * 16), 46, 53, ("string",), dx=8)
        if people:
            who(m, "scientist_1", 48, 50, "right"), who(m, "construction_worker", 50, 50, "left"), who(m, "expert_f", 47, 56, "up")
    elif n == 3:
        earth(m, LX0, LY0, LX1, LY1)
        put(m, wart.trench(9, 5), 47, 47, ("trench",), solid=["#" * 9] * 5)
        for x, y, k in ((45, 46, 0x25A), (45, 47, 0x25A), (45, 48, 0x25B), (56, 46, 0x285), (56, 47, 0x285)):
            cargo(m, x, y, k)
        put(m, wart.heap(), 45, 50, ("heap",), solid=["##"] * 2), put(m, wart.heap(), 56 - 1, 49, ("heap",), solid=None, dx=8)
        for i, (q, r) in enumerate(((0x2D5, 0x2DD), (0x2D6, 0x2DE), (0x2D7, 0x2DF))):
            for j, k in enumerate((q, r)):
                im = kit.lift(kit.meta(AP, k), [kit.meta(AP, 0x241), kit.meta(AP, 0x001)])
                m.im.alpha_composite(im, ((53 + i - X0) * 16, (53 + j - Y0) * 16)), m.count(AP, k)
                m.solid[53 + j - Y0][53 + i - X0] = True
        for x in range(LX0, LX1 + 1, 3):
            barrier(m, x, LY1 + 1 - 0) if x not in (50,) else None
        if people:
            who(m, "construction_worker", 49, 53, "up"), who(m, "construction_worker", 46, 53, "right"), who(m, "construction_worker", 52, 52, "left"), who(m, "construction_worker", 57, 51, "left")
            who(m, "hiker", 48, 57, "up")
    elif n == 4:
        earth(m, B0, FOOT - 1, B1, LY1)
        half_built(m, look)
        intake(m, 45 if look == "C" else 44)
        for x, y, k in ((45, 55, 0x25A), (46, 55, 0x25A), (56, 55, 0x285), (57, 55, 0x286)) if look != "C" else ((45, 55, 0x25A), (46, 55, 0x25A), (54, 55, 0x285), (55, 55, 0x286)):
            cargo(m, x, y, k)
        for x in (47, 49, 53, 55):
            cone(m, x, LY1 + 1)
        if people:
            who(m, "construction_worker", 47, 54, "up"), who(m, "construction_worker", 54, 54, "left"), who(m, "construction_worker", 50, 54, "down")
            who(m, "old_woman", 50, 57, "up")
    else:
        forecourt(m, look)
        LOOKS[look](m, "open" if n == 7 else "shut")
        intake(m, 45 if look == "C" else 44)
        if n < 7:
            for x in range(B0, B1 + 1, 2):
                cone(m, x, LY1 + 1)
            if n == 6:
                for x in range(B0, B1 + 1, 2):
                    b(m, x, LY1 + 1, 0x001, False)
                b(m, MID - 2, LY1 + 1, 0x01B, True)
        else:
            b(m, MID - 3, LY1 + 1, 0x003, True)
            for x in (B0, B0 + 1, B1 - 1, B1):
                b(m, x, LY1 + 1, 0x004, False)
        if people:
            if n == 5:
                who(m, "construction_worker", 47, 55, "right"), who(m, "scientist_1", 49, 43, "up"), who(m, "old_woman", 47, 43, "up")
            if n == 7:
                who(m, "scientist_1", 53, 55, "left"), who(m, "expert_f", 49, 55, "right"), who(m, "old_woman", 47, 56, "up")
    return m


def half_built(m, look):
    """stage 4: the walls are up and the roof isn't on. You look down into it. In look C the filter beds are dug and still dry"""
    import front
    w, up = (7, 7) if look == "C" else (13, 8)                       # how wide, and how many rows up the back wall is
    if look == "C":
        beds(m, "dry")
        earth(m, B0, FOOT, B0 + 6, LY1)
    put(m, wart.open_top(w * 16, (up - 2) * 16 + 8), B0, FOOT - up, ("open top", w))
    for i in range(w):
        e = 0 if i == 0 else 2 if i == w - 1 else 1
        x = B0 + i
        b(m, x, FOOT, (0x3A2, 0x3A3, 0x3A4)[e], True, TP)
        b(m, x, FOOT - 1, (0x39F, 0x3A0, 0x3A1)[e], True, TP)
        for q in (0, 1):
            front.quad(m, (x - X0) * 2 + q, (FOOT - 1 - Y0) * 2, TP, (0x39F, 0x3A0, 0x3A1)[e], 2 + q)
        for j in range(FOOT - up, FOOT - 1):
            m.solid[j - Y0][x - X0] = True
    put(m, wart.wall_top(w * 16), B0, FOOT - 2, ("wall top", w))
    put(m, wart.doorway(), B0 + w // 2 - 1, FOOT - 1, ("doorway",))
    if look == "C":
        put(m, wart.scaffold(2), B0, FOOT - 2, ("scaffold",), dy=-4, dx=4)
        put(m, wart.scaffold(2), B0 + 5, FOOT - 2, ("scaffold",), dy=-4, dx=-4)
    else:
        put(m, wart.scaffold(4), B0 + 1, FOOT - 2, ("scaffold",), dy=-4)
        put(m, wart.scaffold(3), B1 - 3, FOOT - 2, ("scaffold",), dy=-4)


def crop(m, x0=41, y0=38, x1=62, y1=58):
    return m.render().crop(((x0 - X0) * 16, (y0 - Y0) * 16, (x1 + 1 - X0) * 16, (y1 + 1 - Y0) * 16))


if __name__ == "__main__":
    which = sys.argv[1:] or ["looks", "stages"]
    if "looks" in which:
        cells = [("%s, %s" % (k, t), crop(stage(7, k))) for k, t in (("A", "a white entrance"), ("B", "the temple's hall as the entrance"), ("C", "a pump house and two open filter beds"))]
        kit.sheet("01_plant_looks.png", "The new water plant at Kantu Falls: three looks, on opening day", cells, 2, 3, (
            "All three use Tosa Port's blue warehouse, so it's clearly about water and clearly not the old plant's brick.",))
    if "stages" in which:
        L = os.environ.get("LOOK", "C")
        names = ("1. The petition: a second board", "2. Approved: pegs, string, cones", "3. Digging: bare earth, the trench, a lorry", "4. Building: walls up, no roof, the pipe from the pool is in",
                 "5. Finished, cones still out. The river is warm", "7. Open: windows lit, doors open, flowers")
        kit.sheet("02_falls_stages.png", "Kantu Falls, stage by stage (look %s; 1 to 3 are the same for all three)" % L, [(t, crop(stage(int(t[0]), L))) for t in names], 2, 3)
