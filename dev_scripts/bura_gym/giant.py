"""Bura City Gym, round 2: you are the size of a cat.  -> mockups/07_*.png ...

The owner's note on round 1: "I want it to feel more like you're walking through GIANT pieces of cat furniture". So the whole
Gym is one enormous cat tower, climbed from the floor: carpeted levels standing on scratching posts wider than a person, a
crinkle tunnel you walk inside (you show through its portholes), cat houses you could live in, a food bowl like a pond, a ball of
wool taller than you. Maria's cat bed is on the top level. Same colours, shell and helpers as round 1 (cats.py, mockups.py).
"""
import math
import os

from PIL import Image

import cats as K
import mockups as M

depth = K.depth
INK, SISAL, PINK, GREEN, WHITE, GOLD, BLUE, CORAL, GLASS = K.INK, K.SISAL, K.PINK, K.GREEN, K.WHITE, K.GOLD, K.BLUE, K.CORAL, K.GLASS
W, H = 19, 41
WOOD = [(255, 213, 156), (222, 172, 123), (205, 139, 98), (172, 106, 65), (139, 74, 41), (106, 57, 41)]   # Norman's planks, and the edge one step darker
PAL_WOOD = {*WOOD, *SISAL, *GREEN, *PINK[:2]}
PAL_WOOD2 = {*WOOD, *SISAL, *PINK, INK}                                     # where a pink perch overlaps the boards


# ------------------------------------------------------------------ giant pieces
def big_post(layer, x, y, h, r=14, z0=0):
    """a scratching post wider than a person: each turn of the rope is 4 px thick and sags in front"""
    def rope(px, py, z, i):
        i = min(i, 2)
        k = (z + (px - x) // 8) % 4                                          # the turns climb slightly, as wound rope does
        return SISAL[min(3, i + 1)] if k == 0 else SISAL[max(0, i - 1)] if k == 2 and i else SISAL[i]
    K.part(layer, lambda st: depth.turned(st, x, y, [r] * h, z0, SISAL[:3], paint=rope), SISAL[2], SISAL[3])


def big_pad(layer, x, y, z, rx, ry, t=9, plush=PINK):
    plan = K.oval_plan(x, y, rx, ry)

    def top(px, py):
        v = ((px + .5 - x) / rx) ** 2 + ((py + .5 - y) / ry) ** 2
        if v < .62:
            e = ((px + .5 - x) / rx) ** 2 + ((py - 4 + .5 - y) / ry) ** 2
            return plush[2] if e > .62 and py < y else plush[1]
        return plush[0]
    K.part(layer, lambda st: st.block(plan, z - t, z, top, lambda px, pz, f: plush[1] if pz >= z - 3 and px < x + rx * .5 else plush[2]), plush[2], INK)


def perch(back, front, x, y, h, rx=36, ry=22, plush=PINK):
    """a free-standing post with a round perch on top: you walk behind it, and under its edge"""
    for i, j in K.oval_plan(x + 5, y + 4, 20, 10):
        back.shadow.add((i, j))
    disc = K.oval_plan(x, y, 21, 13)
    K.part(back, lambda st: st.block(disc, 0, 5, plush[0], lambda px, z, f: plush[1] if px < x + 8 else plush[2]), plush[2], INK)
    big_post(back, x, y, h - 14, 13, 5)
    big_pad(front, x, y, h, rx, ry, 9, plush)
    lower = K.Layer(front.w, front.h)                                         # the post's upper part also covers whoever is behind it
    big_post(lower, x, y, h - 14, 13, 5)
    keep = lower.im.crop((0, 0, front.w, max(0, y - 24)))
    under = Image.new("RGBA", front.im.size, (0, 0, 0, 0))
    under.paste(keep, (0, 0))
    under.alpha_composite(front.im)
    front.im.paste(under)


def platform(layer, x, y, z, w, d, t=9, cut=9, post=None, over=None):
    """a wooden platform with its corners cut like the furniture's bases. Boards run north-south, 8 px each; the rim is one board
    turned over, lit at the back and left. Front face two steps down, left bevel lighter, right bevel darker. No ink anywhere: each
    edge is a darker shade of the wood beside it. post: (x, y, r) of a post coming up through it; over: a round perch above, which
    shades it"""
    x0, x1, y0, y1 = x - w // 2, x - w // 2 + w - 1, y - d // 2, y - d // 2 + d - 1
    plan = depth.chamfer(x0, x1, y0, y1, cut)
    shaded = K.oval_plan(*over) if over else set()
    hole = K.oval_plan(post[0] + 3, post[1] + 2, post[2] + 2, post[2] * .62 + 2) if post else set()     # the post's own small shadow

    def inset(px, py):
        a, b = min(px - x0, x1 - px), min(py - y0, y1 - py)
        return min(a, b, (a + b - cut) * .75)

    def top(px, py):
        e = inset(px, py)
        if e < 3:
            k = 0 if (px - x0) + (py - y0) < (w + d) * .55 or py > y1 - 3 else 1                        # the rim
        elif e < 4:
            k = 2 if px < x or py < y else 1                                                            # its inner edge
        else:
            m, n = px % 8, px // 8
            k = 2 if m == 7 else 0 if m == 0 else 1
            if m not in (0, 7) and (py * 3 + n * 11) % 26 < 2 and (px + n) % 4:
                k = 2                                                                                   # a little grain
        if (px, py) in shaded or (px, py) in hole:
            k += 1
        return WOOD[k]

    def side(px, zz, f):
        if zz >= z - 2:
            return WOOD[1] if f != "r" else WOOD[2]                                                     # where the rim turns over
        base = {"l": 2, "f": 3, "r": 4}[f]
        return WOOD[base + 1] if (px % 8 == 7 and f == "f") else WOOD[base]
    cells = K.part(layer, lambda st: st.block(plan, z - t, z, top, side), WOOD[3], WOOD[5])
    for px, py in plan:                                                                                 # bottom right: darkest; left bevel's foot: one up
        q = (px, py - z + t)
        if q in cells and (px, py + 1) not in plan and px < x0 + cut:
            layer.put(*q, WOOD[4])
    return cells


def under_shadow(layer, x, y, z, r, n=4):
    """the platform's shade on the post that holds it: the top n px of rope, one step darker, sagging with the post"""
    step = {SISAL[0]: SISAL[1], SISAL[1]: SISAL[2], SISAL[2]: SISAL[3]}
    for px in range(int(x - r), int(x + r) + 1):
        sag = int(round(r * .62 * math.sqrt(max(0, 1 - ((px + .5 - x) / r) ** 2))))
        for k in range(n):
            q = (px, y + sag - z + k)
            if 0 <= q[0] < layer.w and layer.px[q][3]:
                c = layer.px[q][:3]
                layer.put(*q, step.get(c, c))


def newel(layer, x, y, z, h=17):
    """a short wooden post the bridge's ropes are tied to"""
    K.part(layer, lambda st: depth.turned(st, x, y, [2.6] * h, z, WOOD[1:4]), WOOD[3], WOOD[5])
    for i in (-2, -1, 0, 1, 2):                                                                         # the knot
        layer.put(x + i, y - z - h + 6, SISAL[1] if i < 1 else SISAL[2]), layer.put(x + i, y - z - h + 7, SISAL[3])


def stand(back, front, x, y, z, w=52, d=30):
    """a platform on its own scratching post with a wooden foot: the far end of the bridge"""
    foot = depth.chamfer(x - 16, x + 15, y - 9, y + 10, 5)
    K.shadow_plan(back, foot, 4, 3)
    tmp = K.Layer(back.w, back.h)
    platform(tmp, x, y + 1, 6, 32, 20, 6, 5, post=(x, y, 10.5))
    big_post(tmp, x, y, z - 14, 10.5, 6)
    under_shadow(tmp, x, y, z - 9, 10.5)
    platform(tmp, x, y, z, w, d)
    back.im.alpha_composite(tmp.im)
    front.im.alpha_composite(tmp.im.crop((0, 0, front.w, 36 * 16)), (0, 0))


def cat_tree(back, front, x, y, s=2.35, flip=False, a=PINK, b=GREEN, deck=None):
    """round 1's tall cat tree at s times the size, part for part: board, house, short post and step, tall post and high perch,
    toy on a string. (x, y): the middle of the board. The high parts go in front of anyone walking behind"""
    k = -1 if flip else 1
    n = lambda v: int(round(v * s))
    K.board(back, x - n(23), x + n(22), y - n(9), y + n(9), 7, cut=8)
    short, tall = (x + n(1) * k, y - n(3)), (x + n(16) * k, y - n(2))
    hx, hy, hw, hd, hh = x - n(13) * k, y + n(1), n(22), n(15), n(17)
    high = n(42)

    def high_parts(lay):
        big_post(lay, tall[0], tall[1], high - 12, 10.5, 7)
        if deck:                                                               # a wooden platform round the tall post, under the perch
            under_shadow(lay, tall[0], tall[1], deck - 9, 10.5)
            platform(lay, tall[0] + 14, tall[1], deck, 60, 32, post=(tall[0], tall[1], 10.5), over=(tall[0] + 8, tall[1] + 2, n(11), n(7) - 2))
            big_post(lay, tall[0], tall[1], high - 8 - deck, 10.5, deck)
        big_post(lay, short[0], short[1], n(26) - 4, 9.5, 7)
        big_pad(lay, short[0] + n(1) * k, short[1], n(30), n(9), n(6), 8, a)
        box(lay, hx, hy, 7, hw, hd, hh, b)
        big_pad(lay, tall[0], tall[1], high, n(11), n(7), 10, a)
        toy(lay, x + n(9) * k, y + n(4) - high + 8, 22)
    high_parts(back)
    tmp = K.Layer(front.w, front.h)
    high_parts(tmp)
    cut = y - n(9) - 8                                                         # anything above the board hides people behind it
    front.im.alpha_composite(tmp.im.crop((0, 0, front.w, cut)), (0, 0))
    return tall[0], tall[1], high


def toy(layer, x, y, drop, r=7):
    """round 1's ball on a string, as big as your head"""
    for k in range(drop):
        layer.put(x, y + k, SISAL[3])
    for i in range(-r, r + 1):
        for j in range(-r, r + 1):
            d = math.hypot(i + .5, j + .5)
            if d <= r:
                v = (i * .5 + j * .7) / r
                layer.put(x + i, y + drop + r + j, PINK[2] if v > .3 or d > r - 1 else PINK[0] if v < -.3 else PINK[1])


def box(layer, x, y, z0, w, d, h, plush):
    """round 1's cat house, scaled: padded cube, both bevels showing, round door with a soft rim"""
    x0, x1, y0, y1 = x - w // 2, x - w // 2 + w - 1, y - d // 2, y - d // 2 + d - 1
    plan = depth.chamfer(x0, x1, y0, y1, 9)
    zc, hr = z0 + (h - 5) / 2, 13.5

    def side(px, z, f):
        if f == "f":
            v = math.hypot(px + .5 - x, z + .5 - zc)
            if v < hr - 2:
                return INK
            if v < hr + 1.4:
                return plush[0]
        if z >= z0 + h - 6:
            return plush[1] if f != "r" else plush[2]
        return plush[0] if f == "l" else plush[2] if f == "r" else plush[1]

    def top(px, py):
        e = min(px - x0, x1 - px, py - y0, y1 - py, (min(px - x0, x1 - px) + min(py - y0, y1 - py) - 9) * .8)
        return plush[0] if e < 6 else plush[1]
    K.part(layer, lambda st: st.block(plan, z0, z0 + h, top, side), plush[2], INK)


def big_scratch(back, front, x, y, plush=PINK, h=46):
    """round 1's one-cell scratching post, scaled: square board, rope, plush cap"""
    K.board(back, x - 19, x + 18, y - 9, y + 13, 6, cut=5)
    for lay in (back,):
        big_post(lay, x, y, h - 14, 10, 6)
        big_pad(lay, x, y, h + 4, 18, 11, 9, plush)
    front.im.alpha_composite(back.im.crop((max(0, x - 20), y - h - 12, x + 20, y - 18)), (max(0, x - 20), y - h - 12))


def big_bridge(front, back, x0, x1, y, z, sag=9):
    """round 1's cat bridge, scaled: slats as wide as a person on two sagging ropes, with hand ropes"""
    def low(x):
        t = (x - x0) / (x1 - x0)
        return int(round(sag * 4 * t * (1 - t)))
    d = 10
    st = depth.Stage(front, 0)                                               # no floor shadow: from this height it lands far away and reads as a stain

    def rail(yy):
        for x in range(x0, x1 + 1):
            for j, c in enumerate((SISAL[1], SISAL[2], SISAL[3])):
                st.dot(x, yy, z + 15 - j - low(x), c if (x + j) % 4 else SISAL[3])
        for x in range(x0 + 8, x1 - 2, 32):
            for h in range(0, 13):
                st.dot(x, yy, z + h - low(x), SISAL[2]), st.dot(x + 1, yy, z + h - low(x), SISAL[3])
    rail(y - d)
    for x in range(x0, x1 + 1):
        m = (x - x0) % 16
        for yy in range(y - d, y + d + 1):
            c = None if m == 15 and abs(yy - y) < d - 3 else SISAL[3] if m in (14, 15) else SISAL[0] if m < 2 or yy < y - d + 2 else SISAL[1]
            st.dot(x, yy, z - low(x), c or SISAL[3])
        for j in range(1, 5):
            st.dot(x, y + d, z - j - low(x), SISAL[3] if m >= 14 or j == 4 else SISAL[2])
    rail(y + d)


TUFTS = [(2, 3), (3, 2), (10, 5), (11, 6), (5, 11), (6, 10), (13, 13), (14, 12)]


def level(back, x0, x1, y0, y1, drop, plush, under, posts=(), free=(False, False), cut=5, gap=()):
    """a carpeted deck: cells x0..x1, y0..y1 of floor you walk on, then its edge, then `drop` px down to what it stands on.
    under: colour (or None: the lino, shaded) seen in the dark below; posts: x px of the giant posts holding it up;
    free: whether its left and right ends are open (cut corners, no wall)"""
    px0, px1, py0, py1 = x0 * 16, x1 * 16 + 15, y0 * 16, (y1 + 1) * 16 - 1
    lo = py1 + drop
    for y in range(py1 + 1, lo + 1):
        for x in range(px0 + (3 if free[0] else 0), px1 + 1 - (3 if free[1] else 0)):
            if under is None or x // 16 in gap:
                back.shadow.add((x, y))
            else:
                back.put(x, y, under[2])
    for x in posts:
        big_post(back, x, lo - 9, drop + 6)
    T = 11

    def inside(x, y):
        a = x - px0 if free[0] else 99
        b = px1 - x if free[1] else 99
        return min(a, b) + (py1 + T - y if y > py1 else 99) >= cut
    for y in range(py0, py1 + T + 1):
        for x in range(px0, px1 + 1):
            if not inside(x, y):
                continue
            edge = min(x - px0 if free[0] else 99, px1 - x if free[1] else 99, py1 - y if y <= py1 else 99)
            if y > py1:
                k = y - py1
                c = plush[0] if k <= 2 else plush[1] if k <= 4 else plush[2] if k < T else INK
            elif (x % 16, y % 16) in TUFTS:
                c = plush[0] if (x % 16) < 8 else plush[2]
            else:
                c = plush[0] if 3 <= edge < 5 else plush[1]
            if free[0] and not inside(x - 1, y):
                c = plush[2]
            if free[1] and not inside(x + 1, y):
                c = INK
            back.put(x, y, c)


def paw(layer, x, y, col, s=3):
    """a paw print worked into the carpet, s px to the dot"""
    for j, row in enumerate(K.PAW):
        for i, ch in enumerate(row):
            if ch == "#":
                for a in range(s):
                    for b in range(max(1, s - 1)):
                        layer.put(x + i * s + a, y + j * (s - 1) + b, col)


def steps(back, x0, x1, y0, y1, plush):
    """a wide ramp: sisal treads 6 px deep between two padded rails"""
    px0, px1, py0, py1 = x0 * 16, x1 * 16 + 15, y0 * 16, (y1 + 1) * 16 - 4
    for y in range(py0, py1 + 1):
        for x in range(px0, px1 + 1):
            k = (y - py0) % 8
            a, b = x - px0, px1 - x
            if min(a, b) < 5:
                e = min(a, b)
                c = plush[2] if a == 0 else INK if b == 0 else plush[0] if a < 3 or b == 4 else plush[1]
            else:
                c = SISAL[0] if k < 4 else SISAL[1] if k < 6 else SISAL[2] if k == 6 else SISAL[3]
            if y == py1:
                c = INK
            back.put(x, y, c)
    for y in range(py0 + 10, py1 + 4):
        for x in range(px1 + 1, px1 + 4):
            back.shadow.add((x, y))


def tunnel(back, front, x0, x1, row, holes, r=21, cols=BLUE):
    """a crinkle tunnel you walk inside, along `row`: hoops every 32 px, portholes in the top. The roof goes over the player,
    the portholes don't, and the ends are open slivers (seen nearly edge on)"""
    cy = row * 16 + 4
    top, bot = cy - r, cy + r - 2
    for x in range(x0, x1 + 1):                                              # the inside, seen through the holes and at the mouths
        for y in range(top + 2, bot):
            back.put(x, y, cols[2] if y < cy + 8 else cols[1])
    for x in range(x0, x1 + 1):
        m = (x - x0) % 32
        bulge = 0 if m < 3 else 1 if m in (3, 31) else 2                        # the cloth puffs out between its hoops
        bulge = min(bulge, 2)
        for y in range(top - bulge, bot + bulge + 1):
            v = (y - top) / (bot - top)
            hole = None
            for hx in holes:
                d = math.hypot((x + .5 - hx) / 12.5, (y + .5 - (cy - 3)) / 12.5)
                hole = d if hole is None else min(hole, d)
            if hole is not None and hole < .84:
                continue
            if hole is not None and hole < 1.02:
                c = WHITE[0] if y < cy else WHITE[1]
            elif y in (top - bulge, bot + bulge):
                c = cols[1] if y < cy else INK
            elif m < 3:
                c = GOLD[0] if v < .3 else GOLD[1] if v < .72 else GOLD[2]
            else:
                c = cols[0] if v < .3 else cols[1] if v < .78 else cols[2]
                if v < .16 and m in (8, 9, 10, 11, 12):
                    c = GLASS[0]                                             # one crease of light per section
            front.put(x, y, c)
    for s, ex in ((-1, x0), (1, x1)):                                          # the mouths: a rim 5 px wide, the far lip showing inside it
        for y in range(top - 2, bot + 3):
            t = (y + .5 - cy) / (r + 2)
            w = int(round(6 * math.sqrt(max(0, 1 - t * t))))
            for k in range(w + 1):
                x = ex + s * k
                front.put(x, y, cols[2])
                c = GOLD[0] if y < cy - 6 else GOLD[1] if y < cy + 8 else GOLD[2]
                if k >= w - 1:
                    front.put(x, y, INK if y > cy + 8 and k == w else c)


def big_house(back, x, base, w, h, plush, hole=15):
    """the front of a cat house big enough to live in: a padded cube with a round door"""
    x0, x1, y0 = x - w // 2, x + w // 2 - 1, base - h
    for yy in range(y0, base + 1):
        for xx in range(x0, x1 + 1):
            d = math.hypot(xx + .5 - x, yy + .5 - (base - hole - 3))
            e = min(xx - x0, x1 - xx)
            if e + (base - yy) < 3:
                continue
            c = plush[0] if e < 6 and xx < x else plush[2] if e < 6 else plush[1]
            if d < hole - 2:
                c = INK if yy < base - 8 else plush[2]
            elif d < hole + 2:
                c = plush[0] if yy < base - hole + 4 else plush[2]
            if xx == x0:
                c = plush[2]
            if xx == x1 or yy == base:
                c = INK
            back.put(xx, yy, c)


RED = [(255, 131, 115), (238, 82, 82), (197, 49, 65), (148, 32, 49), (98, 24, 41)]
PURPLE = [(197, 139, 205), (148, 98, 164), (106, 57, 115)]
BERRY = [(98, 156, 238), (65, 90, 189), (41, 57, 123)]
PAL_BOWL = {INK, WHITE[0], GLASS[0], *BLUE, *RED[1:4], *PURPLE, *BERRY}
PAL_YARN = {*RED, *SISAL, *WHITE, INK}
CHERI = ("...wwww.......", "..w....w......", "..w....w....w.", "..w...ww...w..", "...w..wwwwww..", ".....ww...w...",
         "..wwww....ww..", ".wwwwww....w..", "ww.wwwww......", "w.wwwwww......", "wwwwwwww......", ".wwwwww.......", "..wwww........")


def berry(put, x, y, col):
    """a berry 7 px across: glint, two tones and its own dark edge on the right and underneath"""
    for j, row in enumerate(("..mmm..", ".mhmmm.", "mhmmmmd", "mmmmmmd", "mmmmmdd", ".mmddd.", "..ddd..")):
        for i, ch in enumerate(row):
            if ch != ".":
                put(x - 3 + i, y - 3 + j, col["hmd".index(ch)])


def big_bowl(back, x, y, rx=38, ry=21, h=16):
    """a food bowl like a pond, heaped with berries, with a white Cheri Berry on the front"""
    plan = K.oval_plan(x, y, rx, ry)
    K.shadow_plan(back, plan, 5, 4)
    rim = K.oval_plan(x, y, rx - 4, ry - 3.5)
    food = K.oval_plan(x, y + 2, rx - 7, ry - 6)

    def top(px, py):
        if (px, py) in food:
            return BERRY[2]                                                     # the gaps between berries
        if (px, py) in rim:
            return BLUE[1]
        return GLASS[0] if px < x + rx * .4 else BLUE[0]
    K.part(back, lambda st: st.block(plan, 0, h, top, lambda px, z, f: BLUE[0] if px < x - 14 else BLUE[1] if px < x + 22 else BLUE[2]), BLUE[1], INK)

    def put(i, j, c):
        if (i, j + h) in food:
            back.put(i, j, c)
    kinds = (RED[1:4], BERRY, PURPLE)
    for row in range(7):                                                        # back to front, each row half hiding the one behind
        for k in range(-6, 7):
            berry(put, x + k * 7 + (row % 2) * 3, y + 2 - h - 15 + row * 6, kinds[(k - row // 2 - row) % 3])
    for j, s in enumerate(CHERI):
        for i, ch in enumerate(s):
            if ch == "w":
                back.put(x - 7 + i, y + ry - 15 + j, WHITE[0])


def big_yarn(back, front, x, y, r=23, col=RED):
    """a ball of wool taller than you. The wool lies on the ball as it would be wound: belts of strands 4 px thick, each belt going
    round its own axis, so every strand curves with the ball. The strands are lit one by one, then the ball as a whole from the top
    left; the edge is the next darker red. The loose end runs off over the floor"""
    def strand(xx, yy):
        for t, c in ((-1, col[1]), (0, col[0]), (1, col[2]), (2, col[3])):
            back.put(xx, yy + t, c)
        back.shadow.update({(xx + 1, yy + 3), (xx + 1, yy + 4)})
    for k in range(22):
        strand(x + 12 + k, int(round(y + 2 + 4 * math.sin(k / 5))))
    back.put(x + 34, int(round(y + 2 + 4 * math.sin(22 / 5))), col[2])
    K.shadow_oval(back, x + 2, y, r, 9, 4, 3)
    cy = y - r + 8

    def unit(a, b, c):
        n = math.sqrt(a * a + b * b + c * c)
        return a / n, b / n, c / n
    # (axis the belt goes round, half its width, how far off centre it lies), the last one wound first in the list
    belts = [(unit(.62, .70, .36), .34, .12), (unit(-.80, .52, .30), .36, .02), (unit(.10, .95, -.30), .62, -.1), (unit(.9, -.2, .4), 2, 0)]
    light = unit(-.55, -.68, .62)
    cells = {(i, j) for i in range(x - r - 1, x + r + 2) for j in range(cy - r - 1, cy + r + 2) if (i + .5 - x) ** 2 + (j + .5 - cy) ** 2 <= r * r}
    for i, j in cells:
        u, v = (i + .5 - x) / r, (j + .5 - cy) / r
        w = math.sqrt(max(0, 1 - u * u - v * v))
        for (ax, ay, az), half, off in belts:
            t = u * ax + v * ay + w * az - off
            if abs(t) <= half:
                break
        s = (math.asin(max(-1, min(1, t + off))) * r / 4.2) % 1                 # where on its strand this pixel lies
        if ax + ay < 0:
            s = 1 - s
        lit = u * light[0] + v * light[1] + w * light[2]
        k = 1 if lit > .55 else 2 if lit > .02 else 3
        if half < 2 and half - abs(t) < .045:
            k = min(3, k + 1)                                                   # the belt's own edge, where it goes over the one below
        elif s < .25:
            k = min(3, k + 1)                                                   # the groove between two strands
        elif s > .25 and s < .55 and lit > .72:
            k = 0                                                               # wool catching the light
        c = col[k]
        out = [n for n in ((-1, 0), (0, -1), (1, 0), (0, 1)) if (i + n[0], j + n[1]) not in cells]
        if out:
            c = col[4] if (1, 0) in out or (0, 1) in out else col[3]
        (front if j < y - 18 else back).put(i, j, c)
        back.put(i, j, c)


def lino(im):
    """a plain floor: one cream, with a small diamond where four floor tiles meet"""
    a, b = (246, 238, 180), (222, 213, 139)
    px = im.load()
    for y in range(48, im.height):
        for x in range(im.width):
            i, j = min(x % 32, 31 - x % 32), min(y % 32, 31 - y % 32)
            px[x, y] = b if i + j < 4 else a


def hanging_toy(front, x, y0, y1, r=11, col=CORAL):
    """a pompom as big as your head, on a cord from the level above"""
    for y in range(y0, y1 - r):
        front.put(x, y, WHITE[2]), front.put(x + 1, y, INK)
    for i in range(-r, r + 1):
        for j in range(-r, r + 1):
            fuzz = r - (1.2 if (i * 3 + j * 5) % 4 == 0 else 0)
            d = math.hypot(i + .5, j + .5)
            if d <= fuzz:
                s = (i * .5 + j * .7) / r
                front.put(x + i, y1 + j, INK if d > fuzz - 1.1 and s > .35 else col[2] if s > .3 or d > fuzz - 1 else col[0] if s < -.3 else col[1])
    for i in (-3, -2, -1, 0, 1, 2, 3):
        front.put(x + i, y1 - r, GOLD[1])


# ------------------------------------------------------------------ the tower
PARTS, WHERE = {}, {}
DARKER = {GREEN[0]: GREEN[1], GREEN[1]: GREEN[2], PINK[0]: PINK[1], PINK[1]: PINK[2]}


def shade_decks(d, cells):
    """what stands on a deck shades the carpet, one step, to the pixel (the carpet is plain, so it costs little)"""
    px = d.px
    for x, y in cells:
        if 0 <= x < d.w and 0 <= y < d.h and px[x, y][3]:
            c = px[x, y][:3]
            px[x, y] = DARKER.get(c, c) + (255,)


def report():
    """the tiles this room needs, as the game stores them: each 8x8 quadrant has a bottom and a top layer, one palette each"""
    tower()
    lino = M.LAST["floor"]
    deck, things, over = (PARTS[k] for k in ("deck", "things", "over"))
    tiles, clash, three = {}, [], []
    fits = lambda c: c <= M.PAL_CATS or c <= M.PAL_MACHINE or c <= PAL_WOOD or c <= PAL_WOOD2 or c <= PAL_BOWL or c <= PAL_YARN
    for y in range(0, lino.height, 8):
        for x in range(0, lino.width, 8):
            bx = (x, y, x + 8, y + 8)
            lay = [lino.convert("RGBA").crop(bx) if 0 else lino.crop(bx).convert("RGBA"), deck.crop(bx), things.crop(bx), over.crop(bx)]
            raw = [l.tobytes() for l in lay]
            al = [[r[i + 3] for i in range(0, 256, 4)] for r in raw]
            full = [all(a) for a in al]
            al[2] = [0 if al[3][i] else al[2][i] for i in range(64)]                # hidden under the overhang anyway
            lay[2] = Image.frombytes("RGBA", (8, 8), b"".join(raw[2][i * 4:i * 4 + 4] if al[2][i] else bytes(4) for i in range(64)))
            cols = [{tuple(r[i * 4:i * 4 + 3]) for i in range(64) if a[i]} for r, a in zip(raw, al)]
            use = [k for k in range(4) if any(al[k])]
            for k in (3, 2, 1):                                                    # a full tile hides everything below it
                if all(any(al[j][i] for j in range(k, 4)) for i in range(64)) or full[k]:
                    use = [j for j in use if j >= k]
                    break
            if 1 in use and 0 in use and len(use) > 2:                              # three or more: something has to share a tile
                three.append((x / 16, y / 16, fits(cols[1] | cols[2]) if 2 in use else False))
            elif len(use) > 2:
                three.append((x / 16, y / 16, fits(cols[use[0]] | cols[use[1]])))
            for k in use:
                if k and not fits(cols[k]):
                    clash.append((x / 16, y / 16, k))
                tiles.setdefault(M.key(lay[k]), (x / 16, y / 16, k))
    things_ = M.LAST["things"]
    WHERE.clear()
    WHERE.update(tiles)
    most = max(sum(1 for x, y in things_ if t <= y <= t + 16) for t in range(-7, H)) + 1
    bad = [t for t in three if not t[2]]
    print("tiles", len(tiles), "| clashes", clash[:8], len(clash), "| 3-layer quadrants", len(three), "cannot merge", len(bad), bad[:30], "| objects", most)
    return len(tiles), len(clash), len(bad), most


def tower(player=(9, 40, "up"), extra=()):
    g = M.shell(W, H, pillars=(4, 14), posters=(8,))
    im = M.render(g)
    lino(im)
    M.door_mat(im, 9)
    d, b, f = K.Layer(*im.size), K.Layer(*im.size), K.Layer(*im.size)       # decks, things standing on them, what hangs over you
    # ---- top level: Maria
    level(d, 0, 18, 2, 9, 48, GREEN, PINK, posts=(24, 280))
    for x in range(W * 16):                                                  # the room's wall still shades the back of it
        for y in range(32, 38):
            d.put(x, y, GREEN[2])
    K.cat_bed(b, f, 4, 3, 14, 8)
    big_scratch(b, f, 24, 6 * 16 + 8, PINK)
    big_scratch(b, f, 280, 6 * 16 + 8, PINK)
    big_house(b, 88, 208, 66, 37, GREEN)
    # ---- middle level: the gachapon
    level(d, 0, 18, 13, 19, 48, PINK, GREEN, posts=(120, 184, 248), gap=range(6, 13))
    steps(d, 8, 10, 10, 12, GREEN)
    paw(d, 30, 222, PINK[0])
    tmp = K.Layer(b.w, b.h)
    K.gachapon(tmp, 9, 17)
    b.shadow |= tmp.shadow
    b.im.alpha_composite(tmp.im)
    f.im.alpha_composite(tmp.im.crop((0, 0, f.w, 15 * 16)), (0, 0))           # its globe hides anyone walking behind it
    cat_tree(b, f, 240, 18 * 16, a=GREEN, b=PINK)
    # ---- lower level: two decks with a gap, joined by the tunnel
    level(d, 0, 5, 23, 28, 48, GREEN, None, posts=(16, 72), free=(False, True))
    level(d, 13, 18, 23, 28, 48, GREEN, None, posts=(232,), free=(True, False))
    for y in range(23 * 16, 29 * 16 + 48):                                    # the lino between them lies in the tower's shade
        for x in range(6 * 16 - 4, 13 * 16 + 4):
            b.shadow.add((x, y))
    steps(d, 1, 3, 20, 22, PINK)
    platform(b, 72, 26 * 16 + 8, 4, 44, 54, 4, 8)                            # landings the tunnel's ends rest on
    platform(b, 232, 26 * 16 + 8, 4, 44, 54, 4, 8)
    tunnel(b, f, 4 * 16 + 8, 14 * 16 + 10, 26, (7 * 16 + 8, 9 * 16 + 8, 11 * 16 + 8))
    for x0, x1 in ((0, 96), (208, f.w)):                                      # beside the decks the tunnel's lower lip is behind you, not over you
        lip = (x0, 27 * 16, x1, 28 * 16)
        b.im.alpha_composite(f.im.crop(lip), lip[:2])
        f.im.paste((0, 0, 0, 0), lip)
    steps(d, 15, 17, 29, 31, GREEN)
    big_scratch(b, f, 280, 25 * 16 + 8, PINK)
    # ---- the floor: the cat tree, and its bridge across to a stand by the steps, over your head
    Z, BX = 72, 208
    tx, ty, tz = cat_tree(b, f, 56, 37 * 16, deck=Z)
    stand(b, f, BX, ty, Z)
    ends = (tx + 14 + 30 - 7, BX - 26 + 6)
    for ex in ends:
        newel(f, ex, ty - 10, Z)
    big_bridge(f, b, ends[0], ends[1], ty, Z, 7)
    for ex in ends:
        newel(f, ex, ty + 10, Z)
    big_yarn(b, f, 152, 36 * 16 + 4, 20)
    big_bowl(b, 266, 37 * 16 + 4)
    folk = [(M.MARIA, 9, 4, "down"), (M.GUIDE, 11, 39, "down"), (M.PLAYER, *player),
            (M.FAN, 7, 38, "right"), (M.FAN, 15, 34, "left"),                  # floor
            (M.FAN, 15, 24, "down"), (M.FAN, 3, 28, "up"),                    # either end of the tunnel
            (M.FAN, 4, 16, "right"), (M.FAN, 11, 13, "left")]                    # by the gachapon
    ground = [("purugly", 5, 12, "down"), ("liepard", 1, 25, "right")]
    up = [("glameow", 5, 30, "down"), ("skitty", 10, 32, "right"), ("meowth", 1, 3, "down"), ("persian", 17, 3, "down"), ("espurr", 17, 11, "down"), ("shinx", 17, 22, "down")]
    d.shadow |= b.shadow
    PARTS.update(deck=d.im.copy(), things=b.im.copy(), over=f.im.copy())
    shade_decks(d, b.shadow)
    d.im.alpha_composite(b.im)
    return M.compose(im, d, f, folk, ground, up + list(extra), plain=True)


def screen(im, x, y):
    """one GBA screen centred on the player at cell x, y"""
    cx = min(max(0, x * 16 + 8 - 120), im.width - 240)
    cy = min(max(0, y * 16 + 8 - 80), im.height - 160)
    return im.crop((cx, cy, cx + 240, cy + 160))


def sheet(n):
    z, pad, top = 2, 16, 74
    whole = tower()
    shots = [("Walking in: the cat tree, the wool and the food bowl", (9, 38, "up")), ("Walking behind the cat tree, under its perches", (4, 34, "up")),
             ("Inside the tunnel: you show through the portholes", (9, 26, "left")), ("Lower level, past a scratching post", (15, 27, "up")),
             ("At the gachapon", (9, 18, "up")), ("Maria's level", (9, 7, "up"))]
    w = pad * 4 + whole.width * z + 480 * 2
    im = Image.new("RGB", (w, top + 30 + whole.height * z + pad + 24), M.BG)
    d = M.ImageDraw.Draw(im)
    d.text((pad, 10), "Bura Gym, round 2c: red wool, berries, tumbled capsules, plain floor", font=M.font(26), fill=M.FG)
    d.text((pad, 44), "The furniture's edges are as they were. Floor: one cream with a small diamond where four floor tiles meet, shaded to the shape of what stands on it.",
           font=M.font(16), fill=M.DIM)
    d.text((pad, top + 4), "The whole Gym (19 x 41)", font=M.font(17), fill=M.FG)
    im.paste(whole.resize((whole.width * z, whole.height * z), Image.NEAREST), (pad, top + 30))
    for i, (cap, pl) in enumerate(shots):
        x, y = pad * 2 + whole.width * z + i % 2 * (480 + pad), top + i // 2 * 400
        d.text((x, y + 4), cap, font=M.font(17), fill=M.FG)
        im.paste(screen(tower(pl), pl[0], pl[1]).resize((480, 320), Image.NEAREST), (x, y + 30))
    d.text((pad, im.height - 30), "Cost: %d of 1024 tiles (its own primary and secondary tileset), no colour clashes. People and cats loaded at once: %d at most, limit 16."
           % (n[0], n[3]), font=M.font(16), fill=M.DIM)
    assert n[1] == 0
    im.save(os.path.join(M.OUT, "13_giant_tower_v3.png"))


def detail_sheet():
    """this round's four changes, close up, against the last sheet sent"""
    old = Image.open(os.path.join(M.OUT, "11_giant_tower_v2.png")).convert("RGB").crop((16, 104, 16 + W * 32, 104 + H * 32)).resize((W * 16, H * 16), Image.NEAREST)
    new = tower((9, 40, "up"))
    floor, machine = (120, 540, 304, 640), (112, 208, 296, 308)
    M.sheet("12_wool_berries_capsules.png", "Wool, berries, capsules and floor: before and after",
            "Wool: strands wound round the ball in belts, each curving with it, edged in the next darker red. Berries: red, blue and purple, 7 px each.",
            [("Before", old.crop(floor)), ("After", new.crop(floor)), ("Before", old.crop(machine)), ("After", new.crop(machine))], 4)


if __name__ == "__main__":
    n = report()
    sheet(n)
    detail_sheet()
