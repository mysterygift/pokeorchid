"""Zen gardens for the League's grounds (the owner, 16 December 2026): raked gravel in a stone kerb, rings raked round mossy rocks.
Gravel, kerb and rocks are palette 8, the moss is palette 12's green. Ring centres sit on tile corners, so a ring costs a quarter of its tiles."""
import math

from building import Stage
from fronts import GR, K, Art, solid

E, L, D, W = K["E"], K["W"], K["e"], K["y"]
ROCKS = {                                                  # drawn 3/4: lit top left, whole top showing, dark foot
    "big": """
........NNNNNN........
......NNeeeeggNN......
....NNeeEEeeeeggNN....
...NeeEEEEEeeeegggN...
..NeeEEEEEeeeegggssN..
..NeEEEEeeeegeegggsN..
.NeeEEeeeeeggggeggssN.
.NeeEeeeegggggggggssN.
.NggeeeegggsgggggsssN.
NgggggggggssssgggsssnN
NggsggggsssggsssssssnN
NgssssgssssssssssssnnN
NnssssssssnnsssssnnnnN
.NnnnssssnnnnnnsnnnnN.
..NNnnnnnnnnnnnnnnNN..
....NNNNNNNNNNNNNN....""",
    "small": """
.....NNNN.....
...NNeeggNN...
..NeeEEeeggN..
.NeeEEeeegggN.
.NeEeeegggssN.
NggeeegggsgssN
NggggggssssssN
NnssggssssssnN
.NnnssssssnnN.
..NNNNNNNNNN..""",
}


def path_cell(tosa, m):
    """one of General's sand path blocks, as its palette 5 slots: 15 grass, 14 the rim, 13 the shaded sand by it, 11 and 12 sand"""
    out = [[0] * 16 for _ in range(16)]
    for q, e in enumerate(tosa.meta(m)[:4]):
        t = tosa.tile(e & 0x3FF)
        for y in range(8):
            for x in range(8):
                out[q // 2 * 8 + y][q % 2 * 8 + x] = t[7 - y if e & 0x800 else y][7 - x if e & 0x400 else x]
    return out


def field(tosa, cells, rocks, w, h):
    """raked gravel over these cells, in the shape of General's sand path, so it ends in the same soft edge of grass.
    rocks: (x, y, kind) in 8 px steps. -> (gravel, rocks and moss, the cells you can't walk on)"""
    a, top = Art(w, h), Art(w, h)
    for cx, cy in cells:
        n, s, l, r = (cx, cy - 1) in cells, (cx, cy + 1) in cells, (cx - 1, cy) in cells, (cx + 1, cy) in cells
        t = path_cell(tosa, 0x118 + (0 if not n else 16 if not s else 8) + (0 if not l else 2 if not r else 1))
        edge = not (n and s and l and r)
        for j in range(16):
            for i in range(16):
                x, y, v = cx * 16 + i, cy * 16 + j, t[j][i]
                if v == 15:
                    continue
                c = D if y % 4 == 3 else L if y % 4 == 0 else E
                for rx, ry, kind in rocks:
                    d = math.hypot(x + .5 - rx * 8, (y + .5 - ry * 8) * 1.2)
                    if d < (31 if kind == "big" else 19):
                        c = (E, E, D, L)[int(d) % 4]
                a.put(x, y, K["u"] if v == 14 else D if v == 13 and edge else c)
    solidc = set()
    for rx, ry, kind in rocks:
        r = 15 if kind == "big" else 10
        for y in range(ry * 8 - 16, ry * 8 + 16):           # the moss it stands in
            for x in range(rx * 8 - 16, rx * 8 + 16):
                X, Y = x + .5 - rx * 8, (y + .5 - ry * 8) * 1.35
                d = math.hypot(X, Y) + (.9 if int(math.atan2(abs(Y), abs(X)) * 7) % 2 else 0)
                if d < r:
                    top.put(x, y, GR[2] if d > r - 1.2 and Y > 0 else GR[1] if d > r - 2.6 or ((x - rx * 8) * 3 + (y - ry * 8) * 5) % 11 == 0 else GR[0])
        t = ROCKS[kind].split()
        for j, q in enumerate(t):
            for i, k in enumerate(q):
                if k != ".":
                    top.put(rx * 8 - len(q) // 2 + i, ry * 8 - len(t) + (5 if kind == "big" else 3) + j, K[k])
        got = {}
        for y in range(ry * 8 - 16, ry * 8 + 16):
            for x in range(rx * 8 - 16, rx * 8 + 16):
                if top.px[y][x]:
                    got[x // 16, y // 16] = got.get((x // 16, y // 16), 0) + 1
        solidc |= {k for k, v in got.items() if v > 50}
    return a, top, solidc


def walk(x0, x1, y0, y1, w, h):
    """the avenue: dressed slabs a cell deep, laid half over half, with a kerb down each side"""
    a = Art(w, h)
    for y in range(y0 * 16, y1 * 16):
        for x in range(x0 * 16, x1 * 16):
            u, v = min(x - x0 * 16, x1 * 16 - 1 - x), y % 8
            j = (x - x0 * 16 - 8 + (4 if y // 8 % 2 else 12)) % 16
            c = K["o"] if v == 7 or j == 15 else K["y"] if v == 0 or j == 0 else K["O"]
            if u < 4:
                c = (K["s"], K["W"], K["E"], K["g"])[u] if y % 16 != 15 else K["g"]
            a.put(x, y, c)
    return a


SHADE = {K["W"]: K["e"], K["E"]: K["a"], K["e"]: K["b"], K["u"]: K["g"], K["O"]: K["o"], K["o"]: K["b"], K["g"]: K["s"], K["s"]: K["n"]}


def cast(grounds, plan, reach):
    """a tall building's shade on the ground, as in Juran City: its foot dragged right and down at 45 degrees"""
    for x, y in {(x + k, y + k) for x, y in plan for k in range(1, reach + 1)}:
        for a in grounds:
            if a.px[y][x]:
                a.px[y][x] = SHADE[a.px[y][x]]


def moss(gravel, rocks):
    """the rocks share the gravel's palette, so they go into it; what's left is the moss, in the roofs' palette"""
    out = Art(rocks.w, rocks.h)
    for y in range(rocks.h):
        for x in range(rocks.w):
            c = rocks.px[y][x]
            if c in GR:
                out.px[y][x] = c
            elif c:
                gravel.px[y][x] = c
    return out
