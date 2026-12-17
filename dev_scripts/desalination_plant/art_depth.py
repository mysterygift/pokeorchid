"""Desalination Plant, new tiles, SECOND PASS: perspective, shading and colour. Same names and footprints as art.py.

The house rules (skill gen3-building-tiles): seen from above and in front, so a pit shows its far wall and hides its near one, and a solid shows its whole
top over a shorter front. Light from the top left. Matte metal, coloured outlines, no black, flat shading."""
import math

import art
import depth
import kit
from art import (D, FRESH, G1, G2, G3, HOT, M, P, PINK, RED, ROSE, S, SEA, W, YEL, Art, new, over, rect)  # noqa: F401

MAROON, DARK = (139, 57, 49), (49, 49, 74)
BED, BED2 = G3, G2
# the plant's own palette: Facility's steel with a dark partner for its red and its hollows
PLANT = (W, P, M, S, D, G1, G2, G3, RED, MAROON, PINK, ROSE, HOT, YEL, DARK)


def water(state):
    if state:
        return art.water(state)
    a = Art(16, 16)                                                # wet concrete, with a thread of water left in the middle
    rect(a, 0, 0, 15, 15, BED)
    for x, y in ((2, 8), (3, 8), (4, 9), (9, 10), (10, 10), (13, 7), (6, 12), (12, 12)):
        a.put(x, y, S)
    for x, y in ((1, 6), (7, 8), (8, 8), (14, 11), (4, 12)):
        a.put(x, y, BED2)
    return a.image()


def channel_h(state, posts=False):
    """kerb, far wall, water, near kerb. Full, the water is nearly level with the kerb; empty, you see down to the bed"""
    a = Art(16, 16)
    rect(a, 0, 0, 15, 0, W), rect(a, 0, 1, 15, 1, P), rect(a, 0, 2, 15, 2, M)
    if state:
        rect(a, 0, 3, 15, 3, D), rect(a, 0, 4, 15, 4, D)
    else:
        rect(a, 0, 3, 15, 5, S), rect(a, 0, 6, 15, 6, D)
        for x in (3, 11):
            rect(a, x, 3, x, 5, D)
    rect(a, 0, 12, 15, 12, D), rect(a, 0, 13, 15, 13, W), rect(a, 0, 14, 15, 14, P), rect(a, 0, 15, 15, 15, S)
    return over(water(state), a)


def channel_v(state):
    a = Art(16, 16)
    rect(a, 0, 0, 0, 15, W), rect(a, 1, 0, 1, 15, P), rect(a, 2, 0, 2, 15, D)
    if not state:
        rect(a, 3, 0, 3, 15, S)
    else:
        rect(a, 3, 0, 3, 15, D)
    rect(a, 13, 0, 13, 15, M if state else G2), rect(a, 14, 0, 14, 15, P), rect(a, 15, 0, 15, 15, S)
    return over(water(state), a)


def chevrons(a, y0, y1, horiz=True):
    for y in range(y0, y1 + 1):
        for x in range(16):
            c = YEL if (x + y) // 3 % 2 else D
            a.put(*((x, y) if horiz else (y, x)), c)


def steps_h(state):
    """two treads down, the bed, two treads up: the far flight shows its treads and the near one is mostly hidden behind its own top"""
    if state:                                                      # drowned: only the striped kerb and one tread under the water
        c = SEA if state == "sea" else FRESH
        a = Art(16, 16)
        chevrons(a, 0, 1)
        rect(a, 0, 2, 15, 2, D), rect(a, 2, 3, 13, 4, c[4]), rect(a, 2, 5, 13, 5, c[0]), rect(a, 0, 12, 15, 12, D)
        chevrons(a, 13, 14)
        rect(a, 0, 15, 15, 15, S)
        return over(water(state), a)
    a = Art(16, 16)
    chevrons(a, 0, 1)
    rect(a, 0, 2, 15, 3, P), rect(a, 0, 4, 15, 4, S), rect(a, 0, 5, 15, 6, G1), rect(a, 0, 7, 15, 7, S)
    rect(a, 0, 11, 15, 11, G2), rect(a, 0, 12, 15, 12, P)
    chevrons(a, 13, 14)
    rect(a, 0, 15, 15, 15, S)
    for y in range(2, 13):
        a.put(0, y, D), a.put(15, y, D)
    return over(water(None), a)


def steps_v(state):
    a = Art(16, 16)
    chevrons(a, 0, 1, False)
    if state:
        c = SEA if state == "sea" else FRESH
        rect(a, 2, 0, 2, 15, D), rect(a, 3, 2, 4, 13, c[4]), rect(a, 5, 2, 5, 13, c[0]), rect(a, 12, 0, 12, 15, D)
    else:
        rect(a, 2, 0, 3, 15, P), rect(a, 4, 0, 4, 15, S), rect(a, 5, 0, 6, 15, G1), rect(a, 7, 0, 7, 15, S)
        rect(a, 10, 0, 10, 15, G2), rect(a, 11, 0, 11, 15, G1), rect(a, 12, 0, 12, 15, P)
        rect(a, 2, 0, 12, 0, D), rect(a, 2, 1, 12, 2, S)
    chevrons(a, 13, 14, False)
    rect(a, 15, 0, 15, 15, S)
    return over(water(state), a)


def basin(pos, a_state, b_state, sides="NESW"):
    """a round pit seen from above and in front: far wall showing, near wall hidden. The gate is a steel plate standing in it, so it has a top edge and a face.
    sides: where a channel joins it. The others are blanked off with a bolted plate"""
    im = new(48, 48)
    p = im.load()
    tex = {s: [[water(s).load()[x % 16, y % 16] for x in range(48)] for y in range(48)] for s in {a_state, b_state}}
    cx, cy, rx, ry = 23.5, 22.5, 23.5, 22.5
    half = lambda x, y: (x - cx) - (y - cy) * rx / ry if pos == 0 else -(x - cx) - (y - cy) * rx / ry       # > 0: the half with N
    inside = lambda x, y, k: ((x - cx) / (rx - k)) ** 2 + ((y - cy) / (ry - k)) ** 2 <= 1

    def put(x, y, c):
        if 0 <= x < 48 and 0 <= y < 48:
            p[int(x), int(y)] = tuple(c) + (255,)
    for y in range(48):
        for x in range(48):
            if inside(x, y - 2, 0) and not inside(x, y, 0):
                put(x, y, S)                                                        # the kerb's front
            if not inside(x, y, 0):
                continue
            st = a_state if half(x, y) > 0 else b_state
            if not inside(x, y, 3):                                                # kerb: lit round the top left, grey round the bottom right
                v = (x - cx) / rx + (y - cy) / ry
                put(x, y, (W if v < .2 else P) if inside(x, y, .9) else (P if v < .2 else M) if v < .9 else S)
                continue
            deep = 2 if st else 6
            if not inside(x, y - deep, 3):                                          # the far wall, and the waterline on it
                edge = inside(x, y - deep + 1, 3)
                put(x, y, D if st and edge else D if edge or not st and (x // 8 + y // 3) % 5 == 0 else S)
            elif not inside(x + 2, y, 3):
                put(x, y, D if st else S)
            else:
                p[x, y] = tex[st][y][x]
    # mouths: the kerb opens where the channels come in
    ch = {s: (channel_h(s).load(), channel_v(s).load()) for s in {a_state, b_state}}
    n_, s_ = a_state, b_state
    e_, w_ = (a_state, b_state) if pos == 0 else (b_state, a_state)
    for k in range(16):
        for d in range(5):
            if (3 <= k <= 12 or d < 1) and "N" in sides:
                p[16 + k, d] = ch[n_][1][k, d]
            if (3 <= k <= 12 or d < 1) and "S" in sides:
                p[16 + k, 47 - d] = ch[s_][1][k, 15 - d]
            if (4 <= k <= 11 or d < 1) and "W" in sides:
                p[d, 16 + k] = ch[w_][0][d, k]
            if (4 <= k <= 11 or d < 1) and "E" in sides:
                p[47 - d, 16 + k] = ch[e_][0][15 - d, k]
    for side, (x0, y0, w, h) in {"N": (18, 0, 12, 4), "S": (18, 43, 12, 4), "W": (0, 17, 4, 12), "E": (44, 17, 4, 12)}.items():
        if side not in sides:
            for y in range(h):
                for x in range(w):
                    e = x in (0, w - 1) or y == h - 1
                    put(x0 + x, y0 + y, S if e else P if y == 0 or x == 1 and w < h else M)
            for q in (2, max(w, h) - 4):
                put(x0 + (q if w > h else 2), y0 + (q if h > w else 2), D)
    # the gate: 5 px tall, 3 thick, with a hub on it
    run = range(-16, 17)
    for t in run:
        x, y = cx + t, cy + (t if pos == 0 else -t) * ry / rx * .96
        if not inside(x, y, 4):
            continue
        for h in range(0, 5):
            for q in (0, 1):
                put(x + q, y - h + 3, D if h == 0 else RED if t < 7 else MAROON)
        for q in range(0, 2):
            put(x + q, y - 2, ROSE if t < 4 else PINK), put(x + q, y - 1, PINK if t < 4 else RED)
    b = Art(48, 48)
    depth.extrude(b, 18, 12, depth.oval(12, 9), 5, [W, P, M], [M, G2, S], S, D, lip=P)
    depth.extrude(b, 21, 10, depth.oval(6, 4), 2, [ROSE, PINK], [RED, MAROON], RED, MAROON)
    im.alpha_composite(b.image())
    return im


def wheel(pos=0):
    """a hand wheel lying level on a pedestal: the rim is an oval you look down into, with the spokes turned to match the gate"""
    a = Art(16, 16)
    depth.extrude(a, 4, 9, depth.slab(8, 4), 3, [P, M], [M, G2, S], S, D, lip=P)
    rim, hole = depth.oval(14, 10), {(x + 3, y + 2) for x, y in depth.oval(8, 6)}
    for x, y in rim - hole:
        for k in (2, 1, 0):
            a.put(1 + x, y + k, MAROON if k else (PINK if x + y < 8 else HOT if x + y < 17 else RED))
    for t in range(-4, 5):
        x, y = 8 + t, 5 + round(t * .6) * (1 if pos == 0 else -1)
        a.put(x, y, HOT), a.put(x, y + 1, MAROON)
    for x, y in ((7, 4), (8, 4), (7, 5), (8, 5)):
        a.put(x, y, ROSE if y == 4 else RED)
    return a.image()


def grille(state):
    """1 x 2, on a wall: the mouth is set back under a lintel, and the water runs out of the dark"""
    a = Art(16, 32)
    rect(a, 0, 8, 15, 9, P), rect(a, 0, 10, 15, 11, G2), rect(a, 0, 12, 1, 31, P), rect(a, 2, 12, 2, 31, D), rect(a, 14, 12, 15, 31, S), rect(a, 2, 12, 13, 31, DARK)
    if state:
        c = SEA if state == "sea" else FRESH
        rect(a, 3, 24, 13, 31, c[3]), rect(a, 3, 24, 13, 24, c[0]), rect(a, 4, 27, 8, 27, c[1]), rect(a, 8, 29, 12, 29, c[1])
    else:
        rect(a, 3, 28, 13, 31, BED)
    for x in (4, 7, 10, 13):
        rect(a, x, 13, x, 30, G2), rect(a, x, 13, x, 14, P)
    return a.image()


def pipe_v():
    """a short length of upright pipe between two tanks, 2 blocks wide"""
    a = Art(32, 16)
    for x, c in zip(range(10, 22), (S, M, W, P, P, P, M, M, G2, G2, S, D)):
        rect(a, x, 0, x, 15, c)
    for y in (1, 12):
        rect(a, 8, y, 23, y, P), rect(a, 8, y + 1, 23, y + 1, M), rect(a, 8, y + 2, 23, y + 2, S)
    return a.image()


def glass(state):
    """a pipe along the wall: a round section, lit along the top, with a window in it"""
    a = Art(16, 16)
    for y, c in zip(range(3, 13), (S, M, W, P, P, M, G2, G2, S, D)):
        rect(a, 0, y, 15, y, c)
    for x in (0, 15):
        rect(a, x, 2, x, 13, S), rect(a, x, 3, x, 4, P)
    c = FRESH if state == "fresh" else SEA if state else [G2, G3, G3, S, S]
    rect(a, 3, 5, 12, 10, D), rect(a, 4, 6, 11, 9, c[2]), rect(a, 4, 6, 11, 6, c[4]), rect(a, 5, 7, 7, 7, c[0])
    return a.image()


hot = art.hot


# ------------------------------------------------------------------ outdoors
K1, ST, CON, EARTH, BRICK = art.K1, art.ST, art.CON, art.EARTH, art.BRICK
K = K1


def stack():
    """a round chimney, narrower at the top, red and white like the ones on Singapore's coast. The bands sag in front, and you look down its mouth"""
    a = Art(32, 96)
    st = depth.Stage(a, 88)
    n = 80
    prof = [9.2 - 2.6 * z / n for z in range(n)]
    for z in (n - 3, n - 2):
        prof[z] += 1
    white, red = [K["w"], K["p"], K["m"], K["h"], K["g"]], [K["c"], K["r"], K["d"], K["d"], K["d"]]

    def paint(x, y, z, i):
        if z >= n - 1:
            return None
        if z in (n - 3, n - 2):
            return [K["w"], K["p"], K["m"], K["h"], K["s"]][i]
        return (red if (z // 13) % 2 else white)[i]
    depth.turned(st, 16, 0, prof, 0, white, paint, squash=.5)
    top = prof[-1]
    for x in range(8, 25):                                          # the mouth
        for y in range(-5, 5):
            r = ((x + .5 - 16) / (top - 1)) ** 2 + ((y + .5) / (top * .5 - .8)) ** 2
            if r <= 1:
                st.dot(x, y, n - 1, K["n"] if y < 0 or x < 14 else K["s"])
    depth.sel_out(a, {K["w"]: K["h"], K["p"]: K["g"], K["m"]: K["g"], K["h"]: K["s"], K["g"]: K["s"], K["c"]: K["d"], K["r"]: K["d"], K["d"]: K["s"]}, {})
    # a ladder up the lit side
    for y in range(26, 92):
        if a.px[y][12]:
            a.put(12, y, K["g"]) if y % 3 else (a.put(11, y, K["s"]), a.put(12, y, K["s"]), a.put(13, y, K["s"]))
    # its foot: a round concrete ring, its top showing in front of the shaft, and a shadow to the right
    cx, cy, r = 15.5, 87, 12.5
    ring = lambda x, y, k=0: ((x - cx) / (r - k)) ** 2 + ((y - cy) / ((r - k) * .42)) ** 2 <= 1
    b = Art(32, 96)
    for x in range(32):
        ys = [y for y in range(78, 96) if ring(x, y)]
        for y in ys:
            b.put(x, y, K["p"] if x < 20 else K["m"])
        if ys:
            for k in (1, 2, 3):
                b.put(x, ys[-1] + k, (K["m"] if x < 9 else K["h"] if x < 22 else K["g"]) if k < 3 else K["s"])
            b.put(x, ys[-1], K["w"] if x < 20 else K["p"])
    for y in range(96):
        for x in range(32):
            if b.px[y][x] and (not a.px[y][x] or y > 89):
                inside = a.px[y][x] and ((x - cx) / 9.6) ** 2 + ((y - 86.5) / 4.6) ** 2 <= 1
                if not inside:
                    a.px[y][x] = b.px[y][x]
    for x in range(8, 24):                                           # where the shaft meets it
        ys = [y for y in range(80, 94) if ((x - cx) / 9.6) ** 2 + ((y - 86.5) / 4.6) ** 2 <= 1]
        if ys:
            a.put(x, ys[-1], K["s"])
    shade(a, {(x, y) for x in range(26, 32) for y in range(86, 95) if (x - 26) + abs(y - 90) < 6})
    return a.image()


def shade(a, cells):
    for x, y in cells:
        if 0 <= x < a.w and 0 <= y < a.h and a.px[y][x] is None:
            a.px[y][x] = SHADOW


SHADOW = (1, 2, 3)                                                  # stands for "the ground here, one step darker": put() in exterior.py works it out


def pipe(kind):
    """round, so it is lit along the top; running away from you it is lit on the left. Flanges where the lengths join"""
    a = Art(16, 16)
    hor = (ST[4], ST[1], ST[0], ST[1], ST[2], ST[2], ST[3], ST[3], ST[4], ST[5])                        # top .. bottom
    ver = (ST[4], ST[1], ST[0], ST[1], ST[2], ST[2], ST[2], ST[3], ST[3], ST[4], ST[5])

    def h(x0, x1):
        for i, c in enumerate(hor):
            rect(a, x0, 2 + i, x1, 2 + i, c)
        shade(a, {(x, y) for x in range(x0, x1 + 1) for y in (12, 13, 14)})

    def v(y0, y1):
        for i, c in enumerate(ver):
            rect(a, 2 + i, y0, 2 + i, y1, c)
        shade(a, {(x, y) for y in range(y0, y1 + 1) for x in (13, 14)})
    if kind == "h":
        h(0, 15)
    elif kind == "hf":                                              # with a flange and a concrete foot
        h(0, 15)
        rect(a, 5, 12, 11, 14, ST[4]), rect(a, 5, 12, 11, 12, ST[2]), rect(a, 5, 15, 11, 15, ST[5])
        rect(a, 7, 1, 8, 12, ST[2]), rect(a, 7, 1, 7, 5, ST[0]), rect(a, 9, 1, 9, 12, ST[4]), rect(a, 7, 12, 9, 12, ST[5])
    elif kind == "v":
        v(0, 15)
    elif kind == "vf":
        v(0, 15)
        rect(a, 1, 6, 13, 7, ST[2]), rect(a, 1, 6, 6, 6, ST[0]), rect(a, 1, 8, 13, 8, ST[4]), rect(a, 1, 9, 13, 9, ST[5])
    else:
        if "e" in kind:
            h(8, 15)
        if "w" in kind:
            h(0, 7)
        if "n" in kind:
            v(0, 6)
        if "s" in kind:
            v(8, 15)
        b = Art(16, 16)                                             # the bend is a ball joint: a dome a little wider than the pipe
        ball = {(x, y) for x, y in depth.oval(14, 14)}
        for x, y in ball:
            q = .5 * (x / 13) + .7 * (y / 13)
            b.put(1 + x, 0 + y, ST[0] if q < .28 else ST[1] if q < .45 else ST[2] if q < .75 else ST[3] if q < .98 else ST[4])
        for x, y in depth.ring(ball):
            b.put(1 + x, y, ST[4] if x + y < 13 else ST[5])
        for y in range(16):
            for x in range(16):
                if b.px[y][x]:
                    a.put(x, y, b.px[y][x])
        shade(a, {(x + 3, y + 2) for x, y in ball})
    return a.image()


def slab_block(st, x0, x1, y0, y1, z0, z1, tone, c=1):
    t = (CON[0], CON[1], CON[3], CON[4]) if tone == 0 else (CON[1], CON[2], CON[3], CON[4]) if tone == 1 else (CON[2], CON[3], CON[4], CON[5])
    st.block(depth.chamfer(x0, x1, y0, y1, c), z0, z1, lambda x, y: t[0] if y == y0 or x == x0 else t[1] if y < y1 else t[0],
             lambda x, z, f: t[3] if x >= x1 - 1 else t[2] if z > z0 or z0 else CON[5])


def rubble(k):
    """broken slabs piled up: each one a solid with its own top and front, the far ones first, with bent rods sticking out"""
    big = k < 2
    n = 32 if big else 16
    a = Art(n, n)
    st = depth.Stage(a, n - 12 if big else n - 7)
    R = {0: ((3, 14, -6, 0, 0, 7, 1), (13, 25, -5, 2, 0, 10, 0), (1, 9, 1, 6, 0, 4, 2), (10, 20, 2, 8, 0, 5, 1), (20, 29, 2, 8, 0, 6, 2), (6, 12, -3, 1, 7, 10, 0), (22, 25, 8, 10, 0, 2, 0)),
         1: ((5, 17, -6, 1, 0, 9, 0), (17, 27, -4, 1, 0, 6, 2), (2, 11, 2, 8, 0, 5, 2), (12, 22, 3, 9, 0, 3, 0), (22, 29, 3, 8, 0, 4, 1), (12, 19, -3, 1, 9, 12, 1), (6, 9, 8, 10, 0, 2, 1)),
         2: ((2, 9, -2, 2, 0, 5, 0), (8, 14, 0, 4, 0, 3, 2), (2, 6, 3, 6, 0, 2, 1)),
         3: ((1, 6, 0, 3, 0, 3, 1), (7, 14, -1, 4, 0, 4, 0), (4, 8, 4, 6, 0, 1, 2))}[k]
    for x0, x1, y0, y1, z0, z1, tone in R:
        slab_block(st, x0, x1, y0, y1, z0, z1, tone)
    if big:                                                          # rods: rust, and only where they stick out past the heap
        for pts in (((9, 8), (9, 4), (10, 2), (12, 1)), ((24, 9), (25, 5), (27, 3))) if k == 0 else (((15, 4), (14, 1), (12, 0)), ((24, 10), (26, 7), (26, 4), (28, 3))):
            for (x, y), (u, v) in zip(pts, pts[1:]):
                for t in range(8):
                    a.put(round(x + (u - x) * t / 7), round(y + (v - y) * t / 7), CON[5] if t % 8 == 7 else CON[4])
    full = {(x, y) for y in range(n) for x in range(n) if a.px[y][x]}
    low = {(x + 2, y + 1) for x, y in full if y > n // 2}
    shade(a, low)
    return a.image()


def fallen():
    """a stack lying on its side: a round section, lit along the top, the bands running round it, its open end towards the left"""
    a = Art(112, 32)
    n = 108
    for x in range(2, n):
        r = 9.5
        cy = 15
        for y in range(32):
            v = (y - cy) / r
            if abs(v) > 1:
                continue
            bx = x + int(3 * math.sqrt(max(0, 1 - v * v)))           # bands bulge towards the mouth
            white, red = [K["p"], K["w"], K["p"], K["m"], K["h"], K["g"], K["s"]], [K["r"], K["c"], K["r"], K["d"], K["d"], K["s"], K["n"]]
            i = 0 if v < -.82 else 1 if v < -.5 else 2 if v < -.1 else 3 if v < .25 else 4 if v < .55 else 5 if v < .85 else 6
            a.put(x, y, (red if ((bx + 4) // 16) % 2 else white)[i])
            if x > n - 8 and (y * 5 + 3) % 11 > (n - x) * 1.4:
                a.px[y][x] = None                                     # torn off ragged at the foot
    for x, y in depth.oval(8, 16):                                  # the mouth, black with soot
        q = ((2 * x + 1 - 8) / 8) ** 2 + ((2 * y + 1 - 16) / 16) ** 2
        a.put(x, 7 + y, K["n"] if q < .6 else K["p"] if x < 4 else K["s"])
    for x0 in (56,):                                              # where it broke its back
        for y in range(5, 27):
            j = x0 + (0, 1, 1, 2, 1, 0, -1, -1, 0, 1, 2, 2, 1, 0, 0, -1, -2, -1, 0, 1, 0, -1)[y - 5]
            if a.px[y][j]:
                a.put(j, y, K["n"]), a.put(j + 1, y, K["s"])
    shade(a, {(x, y) for x in range(5, n + 2) for y in range(20, 29)})
    return a.image()


def plaque():
    """second pass: a framed board standing off the wall: lit along the top and left, a shadow under it, the drop rounded"""
    N, B1, B2, B3, W1, P1, G = art.NV, art.B1, art.B2, art.B3, art.WH, art.PL, art.GY
    a = Art(48, 16)
    rect(a, 1, 1, 46, 13, N), rect(a, 1, 1, 46, 1, W1), rect(a, 1, 1, 1, 12, W1), rect(a, 2, 2, 45, 2, P1), rect(a, 46, 2, 46, 13, G), rect(a, 2, 12, 46, 12, G)
    rect(a, 3, 3, 44, 11, B1), rect(a, 3, 3, 44, 3, N), rect(a, 3, 4, 3, 11, N)
    rect(a, 2, 14, 46, 14, N)
    wave = (0, 0, 1, 2, 2, 1)
    for x in range(5, 43):
        if not 18 <= x <= 29:
            y = 5 + wave[x % 6]
            a.put(x, y, W1), a.put(x, y + 1, B3), a.put(x, y + 3, B2)
    for y, (l, r) in enumerate(((23, 24), (23, 24), (22, 25), (21, 26), (21, 26), (21, 26), (22, 25))):
        rect(a, l, 4 + y, r, 4 + y, B3), rect(a, l, 4 + y, l + (r - l) // 2 - (y > 3), 4 + y, W1)
        a.put(r, 4 + y, B2)
    return a.image()


def furnace():
    """second pass: an arched opening set back in the brick, a pale sill, the fire brightest low down"""
    K1, F = art.BK, art.FIRE
    a = Art(16, 16)
    for y in range(1, 14):
        e = {1: 4, 2: 3}.get(y, 2)
        rect(a, e, y, 15 - e, y, K1[1] if y < 3 else K1[2])
    for y in range(3, 13):
        e = {3: 5, 4: 4}.get(y, 4)
        rect(a, e, y, 15 - e, y, K1[5] if y < 5 else F[2] if y < 7 else F[1] if y < 10 else F[0])
    rect(a, 4, 4, 4, 12, K1[5])
    for x in (7, 10):
        rect(a, x, 4, x, 12, K1[5])
    rect(a, 4, 8, 11, 8, K1[4])
    rect(a, 1, 13, 14, 13, K1[0]), rect(a, 1, 14, 14, 14, K1[3])
    return a.image()


def big_boiler(fire="cold"):
    """second pass. Both ends are the same circle: the far one shows as the arc at the top, the near one is the whole face. Lit from straight above, like the
    hideout's own boiler, and its hatch and its two safety valves are lifted from that"""
    a, f, R, cx = Art(96, 144), art.EMBER[fire], 37, 47.5
    back, front = 48, 92                                             # where the two circles' centres sit
    arc = lambda x, r=R: r * r - (x - cx) ** 2
    # plinth: its top, then its front
    rect(a, 1, 38, 94, 139, D), rect(a, 2, 39, 93, 127, G1), rect(a, 2, 39, 93, 39, W), rect(a, 2, 39, 3, 127, W), rect(a, 4, 40, 7, 126, P)
    rect(a, 2, 128, 93, 138, G2), rect(a, 2, 128, 93, 129, W), rect(a, 2, 137, 93, 138, S)
    for x in (10, 85):
        a.put(x, 133, D), a.put(x, 132, P)
    # the drum
    for x in range(96):
        if arc(x) <= 0:
            continue
        h, d = math.sqrt(arc(x)), abs(x - cx)
        top, bot = round(back - h), round(front)
        c = W if d < 8 else P if d < 20 else M if d < 24 else G1 if d < 30 else G2 if d < 35 else D
        for y in range(top, bot + 1):
            a.put(x, y, D if y == top else c)
        for k in (14, 30):                                           # hoops, bending with the drum
            y = top + k
            a.put(x, y, W if d < 24 else G1), a.put(x, y + 1, M if d < 24 else G2), a.put(x, y + 2, S)
            if round(d) % 9 == 4 and d < 34:
                a.put(x, y, S)
    # the near face: a dark rim, a bolted ring, then the plate
    for y in range(144):
        for x in range(96):
            r = math.hypot(x - cx, y - front)
            if r <= R and y < 128:
                up = y - front < 0
                c = D if r > R - 1 else (W if up and abs(x - cx) < 22 else P if up else M) if r > R - 3 else G2 if r > R - 8 else S if r > R - 9 else G1 if y < front - 8 else G2
                a.put(x, y, c)
    for k in range(14):
        t = math.pi * (k + .5) / 7
        x, y = round(cx + (R - 5.5) * math.cos(t)), round(front + (R - 5.5) * math.sin(t))
        if y < 124:
            a.put(x, y, P), a.put(x, y + 1, D)
    rect(a, 18, 126, 77, 127, S)                                     # its shadow on the plinth
    # the fire door: an arched frame, the fire well back behind its bars
    for y in range(80, 121):
        for x in range(26, 70):
            d = abs(x - cx)
            o = d <= 21 and y >= 80 + max(0, d - 13) ** 2 / 8
            i = d <= 17 and y >= 84 + max(0, d - 10) ** 2 / 7 and y <= 114
            if i:
                a.put(x, y, DARK if y < 88 + max(0, d - 10) ** 2 / 7 else f[0] if y < 94 + (x * 7 % 5) else f[1] if y < 108 + (x * 5 % 4) else f[2])
            elif o:
                a.put(x, y, D if d > 20 or y < 81 + max(0, d - 13) ** 2 / 8 else W if y < 83 + max(0, d - 13) ** 2 / 8 else S if y > 118 else G2 if x > cx else G1)
    for x in (34, 41, 47, 48, 54, 61):
        for y in range(84, 115):
            if a.px[y][x] in (*f, DARK):
                a.put(x, y, D)
    rect(a, 30, 99, 65, 100, D), rect(a, 30, 98, 65, 98, S)
    rect(a, 27, 115, 68, 116, P), rect(a, 27, 117, 68, 118, S)        # the sill
    old = kit.Room(6, 7, "facility", 0x228)
    old.rows(1, 0, "22B 22C 22D 22E\n233 234 235 236\n23B 23C 23D 23E\n243 244 245 246", True)
    def lifted(x0, y0, x1, y1, tx, ty, skip=()):
        for y in range(y0, y1):
            for x in range(x0, x1):
                c = old.im.getpixel((x, y))[:3]
                if c not in skip:
                    a.put(tx + x - x0, ty + y - y0, c)
    lifted(43, 22, 53, 37, 43, 22)                                   # the hatch
    rect(a, 34, 75, 61, 75, D), rect(a, 35, 76, 60, 76, W)
    lifted(35, 47, 61, 60, 35, 62)                                   # the two safety valves
    return a.image()
