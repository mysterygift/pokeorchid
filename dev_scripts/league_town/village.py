"""Victory Village (the owner, 16 December 2026): houses under the palace's roofs, a practice court, a little raked garden, stone lanterns, the fire
temple's spirit houses and the Arcanine. No markets, stalls or bunting here (the owner). Palette 8 plaster and stone, 12 roofs and timber, 10 the shrine
pieces, 3 the statues."""
from contextlib import contextmanager

import fronts as F
import zen
from building import Stage, chamfer
from fronts import K, Art



def inked(a):
    """the Reserve's own pieces as installed there, in palette 10"""
    b = Art(a.w, a.h)
    b.px = [[c and tuple(c) for c in r] for r in a.px]
    return b


# the fire temple's spirit house (the owner's pick), and the Reserve's stone lantern in that shrine's own colours
F.solid.INKED["fire"] = dict(zip("123456", [(156, 180, 222), (156, 180, 222), (131, 131, 139), (98, 98, 123), (65, 74, 106), (41, 49, 90)]),
                             r=(238, 148, 115), s=(205, 65, 82), t=(205, 65, 82), u=(131, 49, 74), U=(65, 74, 106), x=(41, 49, 90),
                             g=(255, 255, 255), G=(255, 189, 131), h=(238, 148, 115), o=(98, 98, 123), P=(156, 180, 222))
LANTERN, SHRINE = inked(F.solid.stone_lantern("fire")), inked(F.solid.wide())
P10 = sorted({c for a in (LANTERN, SHRINE) for r in a.px for c in r if c}, key=sum, reverse=True)
assert len(P10) <= 15


@contextmanager
def frame(w, g):
    """fronts.py draws round its own middle: move that for a smaller building"""
    was = F.W, F.CX, F.G
    F.W, F.CX, F.G = w, w // 2, g
    yield
    F.W, F.CX, F.G = was


def hall(cells, windows=(), lamps=(), posts=True):
    """one storey, `cells` wide and five rows tall with the top row over your head. The door is in the middle"""
    w, g = cells * 16, 79
    with frame(w, g):
        cx, half = w // 2, w // 2 - 6
        a = Art(w, 80)
        st = Stage(a, g)

        def paint(x, k, f):
            X = abs(x + .5 - cx)
            if f == "f" and X < 16:
                return F.MID
            if posts and X > half - 11 and f == "f" and k > 4:                  # corner posts
                return F.DEEP if X > half - 9 else F.HI
            if k > 24 and f == "f":
                return F.PLASTER[2]
            return F.dado(x, k + (2 if k > 5 else 0), f) if k < 8 else None
        F.wall(st, half, -26, 0, 0, 36, paint, 4)
        for x in windows:
            for s in (-1, 1):
                F.round_window(st, cx + s * x, 1, 17 + 8)
        F.doors(st, 1, 0, h=22)
        r = Art(w, 80)
        s2 = Stage(r, g)
        s2.near = dict(st.near)
        F.hip(s2, cx, -13, cx, 21, cx - 18, 36, 15, 4, 1.3, 4)
        F.ridge(s2, cx, -14, cx - 22, 49, 6, cx - 38, 2)
        for x in lamps:
            for s in (-1, 1):
                F.lantern(s2, cx + s * x, 8, 35)
    for y in range(80):
        for x in range(w):
            if r.px[y][x]:
                a.px[y][x] = r.px[y][x]
    return a


def court(tosa):
    """the practice court, 12 x 7: rolled clay with chalk lines and a Poké Ball in the middle, edged like General's sand"""
    w, h = 12, 7
    a = Art(w * 16, h * 16)
    for cy in range(h):
        for cx in range(w):
            t = zen.path_cell(tosa, 0x118 + (0 if cy == 0 else 16 if cy == h - 1 else 8) + (0 if cx == 0 else 2 if cx == w - 1 else 1))
            edge = cx in (0, w - 1) or cy in (0, h - 1)
            for j in range(16):
                for i in range(16):
                    v = t[j][i]
                    if v != 15:
                        a.put(cx * 16 + i, cy * 16 + j, K["o"] if v == 14 or v == 13 and edge else K["d"])
    x0, x1, y0, y1, mx, my = 8, w * 16 - 9, 8, h * 16 - 9, w * 8, h * 8
    for x in range(x0, x1 + 1):
        for y in range(y0, y1 + 1):
            X, Y = abs(x + .5 - mx), abs(y + .5 - my)
            r = (X * X + (Y * 1.25) ** 2) ** .5
            line = x - x0 < 2 or x1 - x < 2 or y - y0 < 2 or y1 - y < 2 or X < 1 and r > 25 or 23 < r <= 25 or 6 < r <= 8 or Y < 1 and 8 < r < 24
            box = (X > 60 and X < 62 and Y < 26) or (X >= 60 and 24 <= Y < 26)
            if line or box:
                a.put(x, y, K["W"])
    return a


LODGE = hall(5, lamps=(26,))
INN = hall(7, windows=(31,), lamps=())
HOUSE = hall(5, windows=(25,), posts=False)
