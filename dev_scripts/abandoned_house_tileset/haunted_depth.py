"""Depth pass for haunted.py: the same pieces as solids seen from above and in front (tile_depth/depth.py, and "Depth pass"
in the gen3-building-tiles skill). Same method as the hawker centre, the cargo hall and the control tower.

What changed: whole top faces (7-8 px on the cabinets) with a light lip where they turn over; shelves set back, books with
their page tops showing; the sheeted chair built from back, seat and arms; the candelabra on a round foot; frames and
boards stand off the wall; and a 2 px shadow on the floor, right and below, in the floorboards' own shade.

The television has two states, off and on, which differ only in two tiles of the lower cell.
Pictures are 16 x 32 (upper cell, lower cell). Floor pieces put the upper cell over a wall or over more floor.
"""
import os
import sys

import haunted as H

C = {**H.INK, "W": (238, 238, 213)}                                  # wax and the lit side of the sheet

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tile_depth"))
import depth                                                          # noqa: E402
from depth import extrude, oval                                       # noqa: E402

# the two palettes the new art adds: wood, books, television / brass, candles, portrait
PALETTES = ("abcdKkRrmSsEeYX", "abcdKkSsgWYzLBX")
FLOOR = {}                                                            # (x, y) -> floorboard colour; build.py fills it in
DARKER = {"a": "b", "b": "c", "c": "d"}


class Pic:
    def __init__(self, h=32):
        self.w, self.h = 16, h
        self.px = [[None] * 16 for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = C[c] if isinstance(c, str) else c

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)
        return self

    def rows(self, x, y, text):
        for j, r in enumerate(text.split()):
            for i, c in enumerate(r):
                if c != ".":
                    self.put(x + i, y + j, c)
        return self


def floor_shadow(a, mask):
    """one step darker floorboards under mask. Lower cell only: the upper one may hang over a wall"""
    step = {C[k]: C[v] for k, v in DARKER.items()}
    for x, y in mask:
        if 16 <= y < 32 and 0 <= x < 16:
            a.px[y][x] = step[FLOOR[x, y - 16]]


def cabinet(a, x, y, w, d, h, top, lip, front, lit="d", dark="K"):
    """square-cornered: whole top face, light lip, plain front, outline mid-tone on the lit side and ink on the other"""
    a.rect(x, y, x + w - 1, y + d + h - 1, dark).rect(x, y, x + w - 2, y, lit).rect(x, y, x, y + d + h - 2, lit)
    a.rect(x + 1, y + 1, x + w - 2, y + d - 2, top).rect(x + 1, y + d - 1, x + w - 2, y + d - 1, lip)
    return a.rect(x + 1, y + d, x + w - 2, y + d + h - 2, front)


# ------------------------------------------------------------------ television
OFF = """
KkkKKKKKKK
kkKKKKKKKK
kKKKKKKKKK
KKKKKKKKKK
KKKKKKKKKK
KKKKKKKKKk
"""
ON = """
KKEEEEEEKK
EKKEEEEKKE
EEXKEEKXEE
EEEEEEEEEE
eKSKSKSKKe
KeKKKKKKeK
"""


def television(on=False):
    a = Pic()
    floor_shadow(a, depth.ground_shadow(0, 17, 13, 29, 2))
    cabinet(a, 0, 8, 14, 8, 14, "b", "a", "c")
    a.rect(1, 9, 12, 9, "c")                                                       # the back of the top, furthest from the light
    a.rect(1, 16, 12, 16, "d")                                                     # shade under the lip
    # the tube sits back in a dark surround, with a lit sill in front of it
    a.rect(1, 17, 12, 23, "K").rows(1, 18, ON if on else OFF)
    a.rect(11, 17, 12, 23, "c").rect(11, 17, 11, 23, "K").put(12, 18, "S"), a.put(12, 19, "d")
    a.put(12, 21, "S"), a.put(12, 22, "d")
    a.rect(1, 24, 12, 24, "a").rect(1, 25, 12, 25, "c")
    for x in range(2, 12, 2):                                                      # speaker slots
        a.rect(x, 26, x, 27, "d")
    a.rect(1, 28, 12, 28, "d")
    a.rect(1, 30, 2, 30, "K").rect(11, 30, 12, 30, "K")                             # feet, in its own shadow
    # aerial: a round base on the top, ears leaning back past it
    for k in range(6):
        a.put(5 - k, 11 - k - (k > 3), "S"), a.put(5 - k, 12 - k - (k > 3), "k")
    for k in range(7):
        a.put(8 + k * 5 // 6, 11 - k, "S"), a.put(9 + k * 5 // 6, 11 - k, "k")
    return a.rows(4, 11, ".kkkk. kssskK .KKKK.")


# ------------------------------------------------------------------ bookcase
def bookcase(watched=False):
    a = Pic()
    floor_shadow(a, depth.ground_shadow(0, 17, 14, 30, 1))
    cabinet(a, 0, 0, 15, 8, 23, "b", "a", "c")
    a.rect(1, 1, 13, 1, "c")
    for y in (9, 18):                                                              # openings: dark under the plank, back panel,
        a.rect(1, y - 1, 13, y - 1, "d").rect(2, y, 12, y + 6, "K")                # then the shelf seen from above and its edge
        a.rect(2, y + 7, 12, y + 7, "a").rect(1, y + 7, 1, y + 7, "b")
    # books: page tops seen from above, then the spine, lit on the left
    a.rows(2, 10, "SS...S..... Rr.SSk.SS.. RrSEekSRrS. RrEEekkRrkk YYEEekkYYkk RrEEekkRrkk")
    if watched:
        a.rows(2, 19, "........... ........SS. .X....X.Rr. .XX..XXsRr. .......SRr. .......sRr.")
    else:                                                                          # a skull, a pile lying flat
        a.rows(2, 19, "........... .SSS....SS. SSSSs...Rr. SKSKs.EERr. .SSs.EEERr. .sks.eeeRr.")
    return a.rect(1, 26, 13, 26, "d").rect(1, 27, 13, 28, "c").rect(1, 29, 13, 29, "d")


# ------------------------------------------------------------------ armchair under a dust sheet
SHEET = """
..kkkkkkkkkk..
.kWWWWWWWWWSK.
.kWWWWWWWWWSK.
.kSWWWWWWWSsK.
.kSSSSSSSSSsK.
.kSSSSSSSSSsK.
kkkssssssssKKK
kWkkkkkkkkkKWK
kWkWWWWWWWSKWK
kWkWWWWWWWSKWK
kWkWWWWWWWSKWK
kWkWWWWWWWSKWK
kSkSSSSSSSsKSK
kSkkkkkkkkkKSK
kSSSsSSSSsSSgK
kSSsSSSsSSSsgK
kSsgSSsgSSsggK
KgKKsgKKgsKKgK
.K..KK..KK..K.
"""                                                                   # back: top, front; seat and arms; cushion; the skirt
HOLLOWS = """
.kSSgkSkgSSsK.
.kSgkkSkkgSsK.
"""


def armchair(watched=False):
    a = Pic()
    floor_shadow(a, depth.ground_shadow(0, 17, 13, 29, 2))
    a.rows(0, 11, SHEET)
    return a.rows(0, 14, HOLLOWS) if watched else a


# ------------------------------------------------------------------ candelabra
def candelabra(frame=0):
    a = Pic()
    floor_shadow(a, {(x + 5, y + 27) for x, y in oval(10, 4)})
    extrude(a, 3, 25, oval(10, 4), 1, ["Y"], ["z"], "z", "K")                     # round foot, lit on the left
    a.rect(5, 26, 6, 26, "a")
    a.rect(6, 17, 6, 26, "a").rect(7, 17, 7, 26, "Y").rect(8, 17, 8, 26, "z").rect(9, 17, 9, 25, "K")      # stem
    # arms: down from the outer pans and round into the stem, lit on top, ink underneath
    a.rows(0, 16, """
.aYK..aYzK..aYK.
.aYK..aYzK..aYK.
.zaYK.aYzK.aYzK.
..zaaaYYzaaYzK..
...KzYYYYYzKK...
....KKaYzKK.....
.....aYYzzK.....""")
    a.rows(5, 13, ".aaaa. aYYYYK .KKKK."), a.rows(0, 14, ".aaa. aYYYK .KKK."), a.rows(11, 14, ".aaa. aYYYK .KKK.")  # drip pans
    return a.rows(0, 8, FLAMES[frame])


FLAMES = ["""
.......B........
..B...BLB....B..
.BLB..BLB...BLB.
..L....L.....L..
.WWk..WWSk..WWk.
.WSk..WSSk..WSk.
.WSk..WSSk..WSk.
""", """
......B.........
.B....BLB.....B.
.BLB..BLB...BLB.
..L....L.....L..
.WWk..WWSk..WWk.
.WSk..WSSk..WSk.
.WSk..WSSk..WSk.
"""]


# ------------------------------------------------------------------ on the wall: lit frame, 1-2 px of shadow on the panels
PORTRAIT = """
.ddddddddddddd..
.daaaaaaaaaaYdd.
.daYzzzzzzzYYKd.
.dazKKKKKKKaYKd.
.dazKKdddKKaYKd.
.dazKdddddKaYKd.
.dazKdaaadKaYKd.
.dazKa%a%aKaYKd.
.dazKaaaabKaYKd.
.dazKKaddKKaYKd.
.dazKKabbKKaYKd.
.dazkkSWSkkaYKd.
.daaaaaaaaaaYKd.
.dYYYYYYYYYYYKd.
.dKKKKKKKKKKKKd.
..ddddddddddddd.
"""
WINDOW = """
..dddddddddddd..
.dbbbbbbbbbbbcd.
.dbKKKKKcKKKKcd.
.dbKkKKKcKkKaaab
.dbkKKKKcaaabbbd
.dbKKKaaabbbdddK
.daaaabbbdddKKcd
aabbbbdddKKKKKcd
bbdddddKcKKKKKcd
dddKkKKKcKKkKKcd
aaaaaaaaaaaaaaab
bdbbbbbbbbbbbdbd
dddddddddddddddK
.daaaaaaaaaaaac.
.dbbbbbbbbbbbbd.
..dddddddddddddd
"""


def hung(text):
    a = Pic()
    for j, r in enumerate(text.split()):
        for i, c in enumerate(r):
            if c != ".":
                a.put(i, 8 + j, c)
    return a


def portrait(watching=False):
    return hung(PORTRAIT.replace("%", "X" if watching else "K"))


def pieces():
    return {
        "tv off": television(), "tv on": television(True),
        "portrait": portrait(), "portrait watching": portrait(True),
        "candelabra": candelabra(), "candelabra 2": candelabra(1),
        "bookcase": bookcase(), "bookcase watching": bookcase(True),
        "armchair": armchair(), "armchair watching": armchair(True),
        "boarded window": hung(WINDOW),
    }


def cells(name):
    """(upper, lower) cell, each four 64-colour tiles"""
    px = pieces()[name].px
    return [[tuple(px[c * 16 + q // 2 * 8 + y][q % 2 * 8 + x] for y in range(8) for x in range(8)) for q in range(4)] for c in (0, 1)]


eyes = H.eyes
