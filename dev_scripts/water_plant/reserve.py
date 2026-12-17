"""The North Tosa Reserve: a well at each pond, and the south pond a little lower for good (docs/orchid/water_plant.md). Mockups only.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/reserve.py"""
import json

import falls as F
import wart_gen3 as wart
from falls import AP, CG, TP, kit

PA = "pinestamp_allotments"
TR = "tosa_reserve"
PREFABS = json.load(open("dev_scripts/pinestamp_tileset/kit.json"))["pinestamp_allotments"]["prefabs"]
X0, Y0, X1, Y1 = 15, 42, 35, 58
POND = {(x, y) for x in range(22, 28) for y in range(48, 54)} - {(x, y) for x in (22, 23) for y in (48, 49)}
GRASS_TO_EARTH = {(115, 197, 164): (156, 115, 115), (164, 213, 197): (189, 148, 139), (65, 180, 131): (131, 90, 90), (24, 164, 106): (98, 65, 82)}
WELL = 29, 49                                                       # the top left of a well's 5 x 5 square


class Reserve(kit.Room):
    def __init__(self):
        g, s, sec = kit.grid("NorthTosaReserve")
        super().__init__(X1 - X0 + 1, Y1 - Y0 + 1, sec, 0x001)
        for y in range(Y0, Y1 + 1):
            for x in range(X0, X1 + 1):
                self.block(x - X0, y - Y0, g[y][x], s[y][x])


def b(m, x, y, n, solid=None, sec=None):
    m.block(x - X0, y - Y0, n, solid, sec)


def put(m, im, x, y, name, solid=None, dx=0, dy=0):
    F.ex.put(m, im, (x - X0) * 16 + dx, (y - Y0) * 16 + dy, name, solid=solid)


def earth(m, cells):
    """bare earth over any shape of squares. General has its outside corners only, so an inside corner stays plain"""
    for x, y in cells:
        u, d, l, r = (x, y - 1) in cells, (x, y + 1) in cells, (x - 1, y) in cells, (x + 1, y) in cells
        b(m, x, y, F.EARTH_IDS[1 if u and d else 0 if d else 2, 1 if l and r else 0 if r else 2], False)


def low_pond(m):
    """one ring smaller. The ring it lost is mud, with the pond's own bank moved in"""
    earth(m, POND)
    for x in range(22, 28):                                         # the old bank's foot
        b(m, x, 54, 0x001, False)
    rows = {50: (0x0B0, 0x0B1, 0x0B1, 0x0B2), 51: (0x0B8, 0x0A1, 0x0A1, 0x0BA), 52: (0x0B8, 0x0A1, 0x0A1, 0x0BA), 53: (0x002,) * 4}
    for y, r in rows.items():
        for i, n in enumerate(r):
            im = kit.meta(TR, n)
            if n in (0x0B0, 0x0B2, 0x002):                         # corners and the foot show grass behind the bank: here that's mud
                k = kit.lift(im, [kit.meta(TR, 0x001)])
                put(m, kit.recolour(k, GRASS_TO_EARTH), 23 + i, y, ("mud bank", n))
            else:
                b(m, 23 + i, y, n)
            m.solid[y - Y0][23 + i - X0] = y < 53


def who(m, name, x, y, f="down"):
    m.who(kit.person(name, f), x - X0, y - Y0)


def prefab(m, name, x, y):
    for j, r in enumerate(PREFABS[name]):
        for i, c in enumerate(r):
            n, col, _ = c.split("/")
            b(m, x + i, y + j, int(n, 16), col == "1", PA)


def clear(m):
    """the grass a well stands on"""
    for x in range(WELL[0], WELL[0] + 6):
        for y in range(WELL[1] - 1, WELL[1] + 6):
            b(m, x, y, 0x001, False)


def brim(m):
    """stage 5: meltwater. Every pond is over its near edge"""
    for x in range(22, 28):
        b(m, x, 54, 0x0D0 if x == 22 else 0x0D2 if x == 27 else 0x0D1, True)
        b(m, x, 55, 0x0D8 if x == 22 else 0x0DA if x == 27 else 0x0D9, True)


def filled(m):
    """stage 7: the well is a patch of turned earth again, with saplings, flowers and a low log round it"""
    x, y = WELL
    clear(m)
    earth(m, {(x + i, y + j) for i in range(1, 5) for j in (2, 3)})
    for i in (1, 3):
        for v, w in ((0, 0x1CE), (1, 0x1DC)):
            b(m, x + i, y + v, w, v == 1), b(m, x + i + 1, y + v, w + 1, v == 1)
    for i, j, n in ((0, 1, 0x004), (5, 1, 0x004), (0, 3, 0x025), (5, 3, 0x025), (1, 4, 0x004), (4, 4, 0x004), (0, 2, 0x00D), (5, 2, 0x00D)):
        b(m, x + i, y + j, n, n == 0x025)


def stage(n):
    m = Reserve()
    x, y = WELL
    who(m, "pokemon_ranger_m", 17, 46, "right")
    who(m, "scientist_1", 20, 47, "right")
    if n == 1:
        who(m, "expert_m", 24, 47, "left"), who(m, "expert_f", 22, 47, "right")
        return m
    if n == 0:
        return m
    if n == 7:
        low_pond(m), filled(m)
        for q, u, v in (("lotad", 25, 52), ("lotad", 28, 52)):
            m.who(kit.pokemon(q), u - X0, v - Y0)
        who(m, "pokemon_ranger_f", 28, 50, "right"), who(m, "little_boy", 31, 54, "up"), who(m, "little_girl", 32, 54, "up")
        return m
    if n == 2:
        clear(m)
        for i in (0, 2, 4):
            b(m, x + i, y + 4, 0x2EC, True, TP), b(m, x + i, y, 0x2EC, True, TP)
        for i, j in ((0, 2), (4, 2)):
            b(m, x + i, y + j, 0x2EE, True, TP)
        put(m, wart.peg(), x + 2, y + 2, ("peg",))
        who(m, "construction_worker", x + 1, y + 2, "right")
        return m
    brim(m) if n == 5 else low_pond(m)
    if n == 3:
        clear(m)
        earth(m, {(x + i, y + j) for i in range(5) for j in range(5)})
        put(m, wart.shaft(), x + 1, y, ("shaft",), solid=["###"] * 3, dx=0, dy=8)
        put(m, wart.heap(), x + 3, y - 1, ("heap",), dx=6, dy=10)
        for i, (q, r) in enumerate(((0x2D5, 0x2DD), (0x2D6, 0x2DE), (0x2D7, 0x2DF))):
            for j, k in enumerate((q, r)):
                im = kit.lift(kit.meta(AP, k), [kit.meta(AP, 0x241), kit.meta(AP, 0x001)])
                m.im.alpha_composite(im, ((22 + i - X0) * 16, (55 + j - Y0) * 16)), m.count(AP, k)
        who(m, "construction_worker", x, y + 3, "right"), who(m, "construction_worker", x + 4, y + 3, "left")
    else:
        clear(m)
        prefab(m, "Tool shed", x, y - 1)
        prefab(m, "Hand pump", x + 4, y + 1)
        for i in range(6):
            b(m, x + i, y + 5, 0x2A8 if i == 0 else 0x2AA if i == 5 else 0x2A9, True, PA) if i != 2 else b(m, x + i, y + 5, 0x001, False)
    return m


if __name__ == "__main__":
    names = {1: "1. The petition: officials with a map", 2: "2. Approved: a spot marked out", 3: "3. Digging. The pond has dropped a ring", 4: "4. The well works, and the pond stays low", 5: "5. Meltwater: the pond is warm and over its edge", 7: "7. The well is filled in and planted. The pond stays a little low"}
    kit.sheet("03_reserve_stages.png", "North Tosa Reserve: the south pond and its well", [(t, stage(i).render()) for i, t in names.items()], 2, 3, (
        "The other two ponds get the same well and don't drop. Stage 6 looks like 4, with the pump off. Nothing here is in the game.",))
