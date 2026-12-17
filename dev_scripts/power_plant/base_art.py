"""New pieces for B1F, each in a first pass (_v1, the flat shape) and a second (_v2: footprint, full top, light from the top left, shade on the floor)."""
import math
import art
from art import Art, outline, ovalmask, depth, WHITE, PALE, MIST, HAZE, GREY, SLATE, STEEL, NAVY, SKY, SKY_D, YEL, YEL_D, PEACH, CORAL, BRICK, RED, INK, lay

CABLES = {"hot": (PEACH, CORAL, BRICK, RED), "live": (WHITE, SKY, SKY_D, (57, 82, 156)), "dead": (HAZE, GREY, SLATE, STEEL)}


# ------------------------------------------------------------------ a cable trunk, one cell wide: one fat cable on a low steel tray
def trunk_v1(kind, state="hot"):
    a = Art(16, 16); c = CABLES[state][1]
    if "n" in kind or "s" in kind: a.rect(5, 0 if "n" in kind else 5, 10, 15 if "s" in kind else 10, c)
    if "e" in kind or "w" in kind: a.rect(0 if "w" in kind else 5, 5, 15 if "e" in kind else 10, 10, c)
    return a


def trunk_v2(kind, state="hot", cut=None, clamp=False, third=False):
    """kind: the two sides it joins, "ns", "ew", "se" ... The cable is round: a lit line a third of the way across, dark on the side away from the light"""
    a = Art(16, 16); hi, md, lo, dk = CABLES[state]
    prof = [dk, md, hi, md, md, lo, lo, dk]                          # across the cable, light side first
    rail = lambda x, y, lit: a.put(x, y, GREY if lit else STEEL)
    if kind == "ns":
        for y in range(16):
            if cut and not cut[0] <= y <= cut[1]: continue
            rail(2, y, True); rail(13, y, False)
            for k, c in enumerate(prof): a.put(4 + k, y, c)
            a.shadow |= {(14, y), (15, y)}
        if clamp:
            for x in range(2, 14): a.put(x, 6, PALE if x < 9 else MIST); a.put(x, 7, HAZE); a.put(x, 8, SLATE)
    elif kind == "ew":
        for x in range(16):
            rail(x, 2, True); rail(x, 13, False)
            for k, c in enumerate(prof): a.put(x, 4 + k, c)
            a.shadow |= {(x, 14), (x, 15)}
        if clamp:
            for y in range(2, 14): a.put(6, y, PALE if y < 9 else MIST); a.put(7, y, HAZE); a.put(8, y, SLATE)
    else:
        ox = 16 if "e" in kind else -1; oy = 16 if "s" in kind else -1      # quarter bend about the corner its two sides share
        for y in range(16):
            for x in range(16):
                d = math.hypot(x - ox, y - oy); k = int(d - 4)
                if 0 <= k < 8:
                    # which rim faces the light: the outer one for a bend that opens down or right
                    a.put(x, y, prof[7 - k] if oy == 16 else prof[k])
                elif int(d) == 2 or int(d) == 13: rail(x, y, (int(d) == 13) == (oy == 16))
    if third: art.ink_out(a, kind, True)
    return a


# ------------------------------------------------------------------ the arc gate: two posts with the surplus jumping between them
def post(a, x, y0, h, live):
    """a square post, 8 wide: cap seen from above, front, and a darker side"""
    for i in range(8):
        for j in range(5): a.put(x + i, y0 + j, (WHITE if j < 2 and i < 6 else PALE) if live else (PALE if j < 2 and i < 6 else MIST))
        for j in range(5, h): a.put(x + i, y0 + j, HAZE if i < 5 else GREY)
        for j in (h - 6, h - 5): a.put(x + i, y0 + j, YEL if (i + j) % 4 < 2 else INK)
    a.put(x + 3, y0 + 2, YEL if live else STEEL); a.put(x + 4, y0 + 2, YEL if live else STEEL)
    for j in range(h): a.put(x - 1, y0 + j, STEEL); a.put(x + 8, y0 + j, NAVY)
    for i in range(8): a.put(x + i, y0 - 1, STEEL); a.put(x + i, y0 + h, NAVY)
    a.shadow |= {(x + 9 + i, y0 + h - 4 + i + j) for i in range(4) for j in range(3)}


def bolt(a, pts, hi=WHITE, md=YEL):
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        n = max(abs(x1 - x0), abs(y1 - y0), 1)
        for k in range(n + 1):
            x, y = round(x0 + (x1 - x0) * k / n), round(y0 + (y1 - y0) * k / n)
            a.put(x, y, hi)
            for i, j in ((0, 1), (0, -1)) if abs(x1 - x0) >= abs(y1 - y0) else ((1, 0), (-1, 0)):
                if not a.px[min(a.h - 1, max(0, y + j))][min(a.w - 1, max(0, x + i))] in (hi,): a.put(x + i, y + j, md)


def arc_v1(across=True, live=True):
    a = Art(48, 30) if across else Art(16, 46)
    if across:
        for x in (2, 38): a.rect(x, 4, x + 7, 27, HAZE)
        if live:
            for y in (10, 18): a.rect(10, y, 37, y + 1, YEL)
    else:
        for y in (0, 30): a.rect(4, y, 11, y + 14, HAZE)
        if live: a.rect(7, 15, 8, 29, YEL)
    return a


def arc_v2(across=True, live=True, f=0, third=False):
    if across:
        a = Art(48, 32); s = (f * 3) % 4
        if live:
            bolt(a, [(9, 9), (15, 12 - s), (20, 8 + s), (27, 12), (32, 8), (38, 10)]); bolt(a, [(9, 18), (14, 15 + s), (22, 20), (28, 16 + s), (33, 20), (38, 17)])
            a.shadow |= {(x, y) for x in range(12, 38) for y in (27, 28)}
        post(a, 2, 4, 23, live); post(a, 38, 4, 23, live)
    else:
        a = Art(18, 54); s = (f * 3) % 4
        post(a, 4, 2, 19, live); 
        if live: bolt(a, [(7, 17), (5 + s, 22), (11, 27), (6, 32), (9, 37)]); 
        post(a, 4, 33, 19, live)
    if third: posts = arc_v2(across, False); art.ink_out(a, low=True, skip=lambda x, y: not posts.px[y][x])     # not the arc itself
    return a


# ------------------------------------------------------------------ the generator's housing: 8 x 7 cells, the old generator sits in the middle of it
W, H = 144, 124
DIM = {WHITE: (172, 180, 197), PALE: (139, 148, 172), MIST: (115, 123, 148), HAZE: (98, 106, 131), GREY: (74, 82, 106), SLATE: (57, 57, 82), STEEL: (41, 41, 65)}


def housing_v1():
    a = Art(W, H); a.rect(8, 40, 135, 115, HAZE); a.rect(8, 40, 135, 44, MIST)
    a.rect(40, 12, 103, 70, CORAL)
    for i in range(7): a.rect(19 + i * 16, 92, 28 + i * 16, 103, STEEL)
    return a


def housing_v2(hot=True, sockets=("hot",) * 7, third=False):
    """an eight-sided steel drum in two steps. Its top is seen whole; seven cable sockets sit in the lower step's front"""
    a = Art(W, H); st = depth.Stage(a, 0); cx = 72
    def oct_(x0, y0, x1, y1, c): return {(x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1) if min(x - x0, x1 - x) + min(y - y0, y1 - y) >= c}
    low, up = oct_(6, 34, 137, 106, 9), oct_(22, 44, 121, 92, 16)
    def side(top, h0):
        def go(x, z, f):
            c = {"l": PALE, "f": MIST, "r": GREY}[f]
            if z - h0 >= top - 2: c = {"l": WHITE, "f": PALE, "r": HAZE}[f]
            elif z - h0 < 2: c = {"l": HAZE, "f": GREY, "r": SLATE}[f]
            return c
        return go
    def deck(m):
        def go(x, y):
            if (x - 1, y) not in m or (x, y - 1) not in m or (x - 2, y) not in m or (x, y - 2) not in m: return WHITE
            if (x + 1, y) not in m or (x + 2, y) not in m: return HAZE
            return HAZE if (x % 8, y % 8) in ((1, 2), (2, 1), (5, 6), (6, 5)) else MIST if (x + y) > 190 else PALE
        return go
    st.block(low, 0, 20, deck(low), side(20, 0))
    glow = (PEACH, CORAL, RED) if hot else (SKY, SKY_D, STEEL)
    def upper(x, z, f):
        c = side(34, 0)(x, z, f)
        if 24 <= z <= 29 and x % 12 not in (0, 1): c = glow[0] if z == 28 and f != "r" else glow[1] if f != "r" else glow[2]      # hot slits
        return c
    st.block(up, 20, 34, deck(up), upper)
    # shade the upper step throws on the lower deck
    for x, y in low:
        if (x - 5, y - 4) in up and (x, y) not in up and a.px[y - 20][x] in (PALE, MIST, HAZE) and st.near.get((x, y - 20)) == y: a.put(x, y - 20, HAZE if a.px[y - 20][x] == PALE else GREY)
    for i, s in enumerate(sockets):                                  # a collar, and the cable going in
        x = 16 + 8 + i * 16; hi, md, lo, dk = CABLES[s]
        for j in range(12):
            for k in range(12): a.put(x - 6 + k, 91 + j, STEEL if k in (0, 11) or j in (0,) else NAVY if j == 1 else SLATE if j > 9 else [dk, md, hi, md, md, lo, lo, lo, dk, dk][k - 1])
        for k in range(12): a.put(x - 6 + k, 90, WHITE if k < 8 else PALE)
    outline(a)
    # matte, and two steps down: the room is dark, so bright steel would look pasted on
    for y in range(H):
        for x in range(W):
            if y < 90 or not any(18 + i * 16 <= x <= 29 + i * 16 for i in range(7)): a.px[y][x] = DIM.get(a.px[y][x], a.px[y][x])
    a.shadow = {(x + 8, y + 6) for x, y in low}
    if third: art.ink_out(a, low=True)
    return a
