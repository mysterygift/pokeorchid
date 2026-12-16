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


def garden(cw, ch, rocks):
    """cw x ch cells. rocks: (x, y, kind) in 8 px steps"""
    w, h = cw * 16, ch * 16
    a = Art(w, h)
    for y in range(h):
        for x in range(w):
            c = D if y % 4 == 3 else L if y % 4 == 0 else E
            for rx, ry, kind in rocks:
                R = 24 if kind == "big" else 16
                d = math.hypot(x + .5 - rx * 8, (y + .5 - ry * 8) * 1.2)
                if d < R - 1:
                    k = int(d) % 4
                    c = D if k == 2 else L if k == 3 else E
            a.put(x, y, c)
    for rx, ry, kind in rocks:
        r = 15 if kind == "big" else 10
        for y in range(h):                                  # the moss it stands in
            for x in range(w):
                X, Y = x + .5 - rx * 8, (y + .5 - ry * 8) * 1.35
                d = math.hypot(X, Y) + (.9 if int(math.atan2(abs(Y), abs(X)) * 7) % 2 else 0)
                if d < r:
                    a.put(x, y, GR[2] if d > r - 1.2 and Y > 0 else GR[1] if d > r - 2.6 or (x * 3 + y * 5) % 11 == 0 else GR[0])
        t = ROCKS[kind].split()
        for j, q in enumerate(t):
            for i, k in enumerate(q):
                if k != ".":
                    a.put(rx * 8 - len(q) // 2 + i, ry * 8 - len(t) + (5 if kind == "big" else 3) + j, K[k])
    for y in range(h):                                      # the kerb: its whole top, a lit edge, its face to the south, its shade inside
        for x in range(w):
            n, s, l, rr = y, h - 1 - y, x, w - 1 - x
            m = min(l, rr)
            c = None
            if min(m, n, s) == 0:
                c = K["n"] if s == 0 else K["s"]
            elif s < 3:
                c = K["g"]
            elif m < 4 or n < 4 or s < 6:
                c = W if n == 1 or m == 1 else L if not (n == 3 or m == 3 or s == 3) else D
            elif n == 4 or m == 4:
                c = K["u"]
            if c:
                a.put(x, y, c)
    for q in ((0, 0), (w - 1, 0), (0, h - 1), (w - 1, h - 1)):
        a.px[q[1]][q[0]] = K["g"]
    return a


FRONT = garden(5, 5, [(3, 4, "small"), (6, 6, "big")])
SIDE = garden(3, 10, [(3, 4, "big"), (2, 10, "small"), (3, 16, "big")])
