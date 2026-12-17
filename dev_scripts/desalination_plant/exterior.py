"""The plant from outside: as it stands, and after. One footprint, two layouts. usage: exterior.py [--check]"""
import random
import sys

import art
import art_depth
import crater
import front
import kit
from PIL import Image

W, H = 46, 42
AP = "changu_airport"
G = 0x001
GRASS = {(115, 197, 164): (65, 180, 131), (164, 213, 197): (115, 197, 164), (65, 180, 131): (24, 164, 106)}
TAR = {(123, 131, 156): (98, 98, 123), (164, 156, 164): (123, 131, 156), (98, 98, 123): (65, 74, 106), (205, 205, 222): (123, 131, 156)}
SAND = {(238, 230, 164): (222, 205, 131), (222, 205, 131): (213, 180, 106), (213, 180, 106): (205, 156, 82)}
SOIL = {(189, 148, 139): (156, 115, 115), (156, 115, 115): (131, 90, 90), (131, 90, 90): (98, 65, 82)}
EARTH = {(156, 115, 115): (131, 90, 90), (189, 148, 139): (156, 115, 115), (131, 90, 90): (98, 65, 82)}
SHADE = {**TAR, **GRASS, **SAND, **SOIL, **EARTH}
CHAR = {(180, 255, 131): (148, 139, 115), (131, 197, 98): (115, 115, 74), (57, 139, 49): (98, 65, 82), (57, 82, 0): (65, 49, 65), (106, 90, 90): (65, 49, 65),
        (164, 98, 90): (98, 65, 82)}


def put(m, im, px, py, name, solid=None, top=False, dark=None):
    """new art, with its shadow worked out from the ground it falls on"""
    im = im.copy()
    p = im.load()
    for y in range(im.height):
        for x in range(im.width):
            if p[x, y][3] and p[x, y][:3] == art_depth.SHADOW:
                g = m.im.getpixel((px + x, py + y))[:3] if 0 <= px + x < m.im.width and 0 <= py + y < m.im.height else (0, 0, 0)
                p[x, y] = tuple((dark or SHADE).get(g, g)) + (255,)
    m.art(im, px, py, name, solid=solid, top=top)


def tree(m, x, y, n=1, char=False):
    """n trees one above the other, the crown's top at y. 2 wide"""
    ids = [(0x1CE, 0x1CF)] + [(0x1D4, 0x1D5), (0x1E4, 0x1E5)] * n
    ids[-1] = (0x1DC, 0x1DD)
    for j, (a, b) in enumerate(ids):
        for i, k in enumerate((a, b)):
            if 0 <= x + i < m.w and 0 <= y + j < m.h:
                m.block(x + i, y + j, k, j > 0)
                if char:   # the same tiles in a burnt palette
                    c = (x + i) * 16, (y + j) * 16
                    m.im.paste(kit.recolour(m.im.crop((*c, c[0] + 16, c[1] + 16)), CHAR), c)


def wood(m, x0, y0, x1, y1, open_=lambda x, y: False):
    """a belt of trees filling whole pairs of squares, y0 even"""
    for x in range(x0, x1 + 1, 2):
        for y in range(y0, y1 + 1):
            if open_(x, y):
                continue
            up, dn = y > 0 and (y == y0 and y0 > 0 or y > 0 and open_(x, y - 1)), y < m.h - 1 and (y == y1 or open_(x, y + 1))
            pair = (0x1CE, 0x1CF) if up else (0x1DC, 0x1DD) if dn else (0x1D4, 0x1D5) if y % 2 == 0 else (0x1E4, 0x1E5)
            for i in (0, 1):
                m.block(x + i, y, pair[i], not up)


def apron(m, cells):
    """concrete over the squares in cells, with its own kerbs and corners (the airport's)"""
    at = lambda x, y: (x, y) in cells or not (0 <= x < m.w and 0 <= y < m.h)
    for x, y in cells:
        u, d, l, r = at(x, y - 1), at(x, y + 1), at(x - 1, y), at(x + 1, y)
        n = {(0, 1, 0, 1): 0x215, (0, 1, 1, 1): 0x216, (0, 1, 1, 0): 0x217, (1, 1, 0, 1): 0x240, (1, 1, 1, 0): 0x242, (1, 0, 0, 1): 0x248, (1, 0, 1, 1): 0x249,
             (1, 0, 1, 0): 0x24A}.get((u, d, l, r), 0x241)
        if n == 0x241:
            n = 0x2F6 if not at(x - 1, y - 1) else 0x2F7 if not at(x + 1, y - 1) else 0x2FE if not at(x - 1, y + 1) else 0x2FF if not at(x + 1, y + 1) else n
        m.block(x, y, n, False)


def regrass(m, xs, y):
    """a building's foot is cut for grass: where it stands on the concrete, the concrete goes there instead (in the game: the building in the upper layer)"""
    p, g, c = m.im.load(), kit.meta(AP, G).load(), kit.meta(AP, 0x241).load()
    for i in xs:
        for q in range(i * 16, i * 16 + 16):
            for r in range(y * 16, y * 16 + 16):
                if p[q, r] == g[q % 16, r % 16]:
                    p[q, r] = c[q % 16, r % 16]


def basin(m, x, y, w, h, state):
    for j in range(h):
        for i in range(w):
            m.im.paste(kit.meta(AP, 0x241), ((x + i) * 16, (y + j) * 16))
    _basin(m, x, y, w, h, state)


def _basin(m, x, y, w, h, state):
    """a settling basin: the hideout's railed tank, standing on the concrete"""
    for j in range(h):
        for i in range(w):
            e = (0 if j == 0 else 2 if j == h - 1 else 1), (0 if i == 0 else 2 if i == w - 1 else 1)
            n = {(0, 0): 0x286, (0, 1): 0x269, (0, 2): 0x25E, (1, 0): 0x260, (1, 2): 0x2A4, (2, 0): 0x268, (2, 1): 0x269, (2, 2): 0x2AC}.get(e)
            px = (x + i) * 16, (y + j) * 16
            if e == (1, 1):
                im = kit.meta("facility", 0x2A7 if j == 1 else 0x14F)
                if state == "fresh":
                    im = kit.recolour(im, art.TO_FRESH)
                elif state == "dry":
                    im = art_depth.water(None)
                    m.im.paste(kit.meta("facility", 0x2A7), px)
                    if j == 1:
                        im.paste((98, 98, 123, 255), (0, 0, 16, 9)), im.paste((65, 74, 106, 255), (0, 9, 16, 10))
                    m.new.setdefault(("bed",), (im, 0, 0))
                m.im.paste(im, px)
                m.count("facility", 0x2A7)
            else:
                m.im.alpha_composite(kit.meta("facility", n, True), px)
                m.count("facility", n)
            m.solid[y + j][x + i] = True


def fence(m, x0, x1, y, gap=()):
    for x in range(x0, x1 + 1):
        if x not in gap:
            n = 0x289 if x - 1 in gap and x + 1 in gap else 0x2B8 if x == x0 or x - 1 in gap else 0x2BA if x == x1 or x + 1 in gap else 0x28B if (x - x0) % 3 == 0 else 0x289
            m.block(x, y, n, True)


def fences(m, broken=()):
    fence(m, 2, 43, 36, gap=(*ROAD, 37, 39))
    for x in range(3, 43):
        if x not in broken:
            m.block(x, 5, 0x28B if x % 3 == 2 else 0x289, True)
    m.block(2, 5, 0x2B8, True), m.block(43, 5, 0x2BA, True)
    for y in range(6, 36):
        m.block(2, y, 0x2B9, True), m.block(43, y, 0x2B9, True)


ROAD = range(20, 25)
PIPES = (37, 39)                                                    # sea water in, brine back out
DOORS = {}


def ground(a=art_depth, ruin=False):
    m = kit.Room(W, H, AP, G)
    wood(m, 0, 0, W - 1, 3)
    for x0 in (0, W - 2):
        wood(m, x0, 4 if 0 else 0, x0 + 1, H - 1)
    wood(m, 2, 38, W - 3, H - 1, lambda x, y: ROAD[0] <= x <= ROAD[-1] or 36 <= x <= 38)
    cells = {(x, y) for x in range(4, 42) for y in range(13, 31)} | front.forecourt() | {(x, y) for x in ROAD for y in range(35, H)}
    apron(m, cells)
    return m


def pipeline(m, a, pts, foot=3, only=None):
    """a run of pipe along corner points (squares)"""
    path = [pts[0]]
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        while path[-1] != (x1, y1):
            x, y = path[-1]
            path.append((x + (x1 > x) - (x1 < x), y + (y1 > y) - (y1 < y)))
    side = lambda p, q: "e" if q[0] > p[0] else "w" if q[0] < p[0] else "s" if q[1] > p[1] else "n"
    for i, p in enumerate(path):
        if only and not only(*p) or not (0 <= p[0] < m.w and 0 <= p[1] < m.h):
            continue
        s = {side(p, q) for q in path[max(0, i - 1):i] + path[i + 1:i + 2]}
        here = m.im.crop((p[0] * 16, p[1] * 16, p[0] * 16 + 16, p[1] * 16 + 16)).tobytes()
        for edge, plain in ((0x249, 0x241), (0x119, 0x121), (0x1A6, 0x19E)):
            if here == kit.meta(AP, edge).tobytes():
                m.block(*p, plain)                                    # over a kerb or a shoreline there's no layer left for it, so that stops either side
        k = "h" if s <= {"e", "w"} else "v" if s <= {"n", "s"} else "".join(sorted(s))
        if k in "hv" and i % foot == 1 and a is not art:
            k += "f"
        put(m, a.pipe(k), p[0] * 16, p[1] * 16, ("pipe", k), solid=["#"])


def stand(m, x, y, n, sec="changu_cargo", solid=True):
    """a loose piece from the cargo terminal: it stands on the same concrete, so only the piece itself comes over. What was painted on that floor
    (arrows, drains) goes into the airport's steel palette, which has the same yellow"""
    im = kit.lift(kit.meta(sec, n), [kit.meta(sec, 0x2A7), kit.meta(AP, 0x241)])
    if not solid:
        steel = [tuple(c) for c in kit.pair(AP).pal(12)][1:]
        im = kit.recolour(im, {c[:3]: min(steel, key=lambda q: sum((i - j) ** 2 for i, j in zip(c, q))) for c in im.get_flattened_data() if c[3]})
    m.im.alpha_composite(im, (x * 16, y * 16))
    m.count(sec, n)
    m.solid[y][x] = solid


def intact(a=art_depth, people=True):
    """what you find: a gate, a small forecourt, and one building right across"""
    m = ground(a)
    fences(m)
    for x in (3, 42):                                                # shut off down the sides, so nobody walks round to the back
        m.block(x, 30, 0x289, True)
    front.building(m, a)
    front.garden(m)
    for x, y1 in zip(PIPES, (30, 30)):
        pipeline(m, a, [(x, H - 1), (x, y1)])
    for x, y in ((38, 31), (40, 31), (41, 30), (41, 31)):            # shut in between the pipes
        m.solid[y][x] = True
    DOORS["front"] = front.DOOR
    for x in range(7, 12):
        m.block(x, 30, 0x29F, False)
    for x, y, n in ((15, 31, 0x285), (15, 32, 0x285), (15, 33, 0x286), (40, 30, 0x286), (36, 30, 0x285), (38, 30, 0x286),  (29, 32, 0x25A), (29, 33, 0x25A)):
        stand(m, x, y, n)
    for x, y in ((17, 32), (27, 32), (31, 30)):
        stand(m, x, y, 0x248, solid=False)
    for x, y, n in ((22, 35, 0x239), (22, 37, 0x239), (22, 40, 0x239)):
        stand(m, x, y, n, solid=False)
    m.rows(33, 31, "2DD 2DE 2DF", True), m.rows(33, 30, "2D5 2D6 2D7", True)
    m.rows(30, 33, "21B", True), m.rows(30, 32, "223", True)
    for x, y in ((19, 32), (25, 32), (19, 34), (25, 34)):             # lights let into the ground, up to the door
        m.block(x, y, 0x2D3, True)
    m.block(19, 37, 0x003, True)
    if people:
        for n, x, y, f in (("team_aqua/aqua_member_m", 21, 31, "down"), ("team_aqua/aqua_member_f", 23, 31, "down"), ("team_aqua/aqua_member_m", 36, 31, "down"),
                           ("scientist_1", 17, 33, "right"), ("worker_f", 18, 33, "left")):
            m.who(kit.person(n, f), x, y)
        m.who(kit.person("wally", "up"), 23, 35), m.who(kit.person("brendan/walking", "up"), 22, 36, False)
    return m


def soot(m, cx, cy):
    """the blast, on whatever ground is already there: rays of soot going out from the crater, the ground's own tiles in a darker palette. Only the corners
    of the rays need tiles of their own, cut at 45 degrees"""
    import math
    X0, X1, Y0, Y1 = 8, 84, 26, 70                                   # in 8-pixel tiles

    def far(bx, by):
        X, Y = (bx * 8 + 4 - cx) / 16, (by * 8 + 4 - cy) / 16
        t = math.atan2(Y, X)
        return math.hypot(X / HOLE[2], Y / HOLE[3]) < 1.5 + .14 * math.sin(t * 9 + 1) + .08 * math.sin(t * 17)
    on = {(x, y) for x in range(X0, X1) for y in range(Y0, Y1) if far(x, y)}
    for _ in range(2):                                               # no one-tile teeth or holes
        near = lambda x, y: sum((x + i, y + j) in on for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))
        on = {(x, y) for x in range(X0, X1) for y in range(Y0, Y1) if (near(x, y) >= 2 if (x, y) in on else near(x, y) >= 3)}
    p, m.sooty = m.im.load(), set()
    for x in range(X0, X1):
        for y in range(Y0, Y1):
            u, d, l, r = [(x + i, y + j) in on for i, j in ((0, -1), (0, 1), (-1, 0), (1, 0))]
            full = (x, y) in on
            for j in range(8):
                for i in range(8):
                    if full:
                        dark = not (not u and not l and i + j < 5 or not u and not r and 7 - i + j < 5 or not d and not l and i + 7 - j < 5 or not d and not r and 14 - i - j < 5)
                    else:
                        dark = u and l and i + j < 5 or u and r and 7 - i + j < 5 or d and l and i + 7 - j < 5 or d and r and 14 - i - j < 5
                    if dark:
                        q = x * 8 + i, y * 8 + j
                        m.sooty.add((x, y, full)) if not full or not dark else None
                        p[q] = tuple(TAR.get(p[q][:3], p[q][:3])) + (255,)


HOLE = 21.5, 14, 15, 9.5                                            # the crater: centre and half-axes, in squares


def ruin(a=art_depth, people=True):
    """the same ground, afterwards. The building is gone: its floor is the yard now, with the two basins that were inside it open to the sky"""
    m = ground(a)
    soot(m, HOLE[0] * 16, HOLE[1] * 16)
    fences(m, broken=range(9, 35))
    for x in range(10, 34, 2):                                       # the trees behind it, burnt
        for y in range(0, 4):
            c = (x * 16, y * 16, x * 16 + 32, y * 16 + 16)
            m.im.paste(kit.recolour(m.im.crop(c), CHAR), c[:2])
    crater.dig(m, *HOLE, ring=1.7, yard=lambda x, y: 4 <= x < 42 and 13 <= y < 35, keep=lambda x, y: y < 4)
    for x, y, w in ((4, 8, 3), (38, 7, 4), (39, 10, 3)):               # scorched patches: General's own
        m.rows(x, y, "\n".join(" ".join([l, *[c] * (w - 2), r]) for l, c, r in (("14B", "14C", "14D"), ("113", "114", "115"))), False)
    basin(m, 27, 25, 8, 6, "sea"), basin(m, 6, 25, 10, 6, "dry")
    pipeline(m, a, [(37, H - 1), (37, 28), (34, 28)])
    pipeline(m, a, [(39, H - 1), (39, 19)], only=lambda x, y: y > 20)
    put(m, a.fallen(), 11 * 16, 27 * 16, ("fallen",), solid=["########", "########"])
    for k, x, y in ((0, 4, 14), (2, 4, 18), (3, 5, 21), (1, 7, 23), (2, 10, 24), (3, 14, 24), (0, 17, 25), (2, 20, 26), (3, 25, 24), (2, 24, 27), (1, 33, 23), (3, 36, 23), (0, 38, 15), (2, 40, 17), (1, 40, 13),
                    (3, 37, 20), (2, 41, 22), (3, 18, 30), (2, 4, 28), (3, 36, 31)):
        n = 2 if k < 2 else 1
        put(m, a.rubble(k), x * 16, y * 16, ("rubble", k), solid=["#" * n] * n)
    front.garden(m, after=True)
    for s_ in "lr":
        front.stump(m, s_, a is not art, getattr(a, "wall", None))
    old = intact(a, people=False)                                       # from the gate down nothing has changed: the coast road shows these rows from the first map
    m.im.paste(old.im.crop((0, 35 * 16, W * 16, H * 16)), (0, 35 * 16))
    m.solid[35:] = [list(r) for r in old.solid[35:]]
    m.__dict__.setdefault("base", {}).update({k: v for k, v in getattr(old, "base", {}).items() if k[1] >= 35})
    # the right-hand corner's last post stands on the kerb: four pixels taller, it covers the kerb and the grass behind it, which are one layer too many
    x, y = 41 * 16, 27 * 16
    post = m.im.crop((x + 11, y + 4, x + 16, y + 12))
    top = m.im.crop((x, y, x + 11, y + 16))
    m.im.paste(post, (x + 11, y))
    m.im.paste(kit.meta(AP, 0x241).crop((0, 0, 11, 4)), (x, y))
    m.__dict__.setdefault("base", {})[x // 16, y // 16] = AP, 0x241
    m.block(19, 37, 0x003, True)
    if people:
        m.who(kit.person("wally", "up"), 23, 30), m.who(kit.person("brendan/walking", "up"), 22, 30, False)
        m.who(kit.pokemon("xatu", 0), 25, 30)
        for n, x, y, f in (("worker_m", 18, 32, "right"), ("worker_f", 17, 32, "right"), ("scientist_1", 26, 32, "left")):
            m.who(kit.person(n, f), x, y)
    return m


# the palettes each layout needs on top of General's six. A secondary has room for seven
PALETTES = {"intact": ["concrete (airport 6)", "truck and crates (airport 7)", "steel, glass, fence, warehouse, markings (airport 12)", "brick and fire (new: the shed's slots)", "sacks (cargo 7)",
                       "drums (cargo 8)"],
            "ruin": ["concrete and shed (airport 6)", "steel, fence (airport 12)", "rails (Facility 6)", "soot (new: the concrete's slots)",
                     "burnt trees (new: General 2's slots)", "burnt rim (new: General 3's slots)", "burnt edge on the yard (new: General 3's slots)"]}


def count(m):
    """-> {tiles that exist, tiles that are new}: the shadows and the soot's corners are in, whatever is only a change of palette is out"""
    old = set()
    for sec, n in m.blocks:
        for q, e in enumerate(kit.pair(sec).meta(n)):
            p, t = kit.pair(sec).pal(e >> 12), kit.pair(sec).tile(e & 1023)
            old.add(kit.flips(tuple(tuple(tuple(p[v]) + (255,) if v or q < 4 else (0, 0, 0, 0) for v in r) for r in t)))
    new = set()
    for im, ox, oy in m.new.values():
        b = Image.new("RGBA", ((im.width + ox + 7) // 8 * 8, (im.height + oy + 7) // 8 * 8))
        b.paste(im, (ox, oy))
        p = b.load()
        for y in range(0, b.height, 8):
            for x in range(0, b.width, 8):
                t = kit.flips(tuple(tuple(p[x + i, y + j] if p[x + i, y + j][3] else (0, 0, 0, 0) for i in range(8)) for j in range(8)))
                if any(c[3] for r in t for c in r):
                    new.add(t)
    new -= old
    cut = len({(kit.flips(tuple(tuple(m.im.getpixel((x * 8 + i, y * 8 + j))[:3] for i in range(8)) for j in range(8)))) for x, y, full in getattr(m, "sooty", ()) if not full})
    return {"reused": m.budget()[0], "new": len(new) + cut, "of them soot corners": cut}


def palettes():
    """every 8 x 8 of the front has to come out of two layers, so out of two palettes: General's six and the six the set has room for"""
    pal = lambda sec, n: frozenset(tuple(c) for c in kit.pair(sec).pal(n)[1:])
    brick = frozenset([*art.BRICK.values(), *art.BK, *art.FIRE, (41, 49, 90), (255, 255, 255)])
    have = [pal(AP, n) for n in (0, 1, 2, 3, 4, 5, 6, 7, 12)] + [pal("changu_cargo", 7), pal("changu_cargo", 8), brick]
    bad = misfits(intact(people=False), have)
    print("front: brick palette has", len(brick), "colours (room for 15); squares that don't fit two palettes:", bad)
    to = lambda n, sec, t: frozenset(t.get(c, c) for c in pal(sec, n))
    have = [pal(AP, n) for n in (0, 1, 2, 3, 4, 5, 6, 12)] + [pal("facility", 6), to(6, AP, TAR), to(2, AP, CHAR), to(2, AP, crater.TURF) | to(3, AP, {}), to(2, AP, crater.TAR) | to(3, AP, {})]
    worse = misfits(ruin(people=False), have)
    print("ruin: squares that don't fit two palettes:", worse)
    return not bad and not worse and len(brick) <= 15


def misfits(m, have):
    bad = {}
    p = m.render(False).convert("RGB").load()
    for y in range(0, H * 16, 8):
        for x in range(0, W * 16, 8):
            c = {p[x + i, y + j] for i in range(8) for j in range(8)}
            near = [a for a in have if a & c]
            if not any(c <= a | b for a in near for b in near):
                bad.setdefault((x // 16, y // 16), c)
    return bad


def check():
    """everything open can be walked to from the road, and the doors too"""
    ok = True
    for f in (intact, ruin):
        m = f()
        got = m.reach((22, H - 1))
        yard = {(x, y) for x in range(4, 42) for y in range(30 if f is intact else 14, 35) if not m.solid[y][x]}
        doors = {"intact": list(DOORS.values()), "ruin": []}[f.__name__]
        lost = yard - got
        bad = [d for d in doors if d not in got]
        out = [(x, y) for x, y in got if x < 2 or x > 43 or y < 4]
        print("%-7s reachable %d, yard squares cut off %s, doors cut off %s, ways out of the map other than the road %s" % (f.__name__, len(got), sorted(lost), bad, out))
        if f is intact:
            print("        squares behind the front wall's line that can be walked to:", [q for q in got if q[1] < 30])
            ok &= not [q for q in got if q[1] < 30]
        ok &= not lost and not bad and not out
    ok &= palettes()
    print("PASS" if ok else "FAIL")


if __name__ == "__main__":
    if "--check" in sys.argv:
        sys.exit(check())
    i, r = intact(), ruin()
    ni, nr = count(i), count(r)
    print(ni, nr)
    kit.sheet("04_plant_intact.png", "Desalination Plant: before", [("", i.render())], 2, notes=(
        "One building right across the map, its roofs running off the top: boilers in brick, the way in, then the sea-water intake. The player can't get round the back.",
        "%d tiles reused, %d new. New: stacks, pipes, furnace windows and the sign. The walls are the airport's and Tosa Port's." % (ni["reused"], ni["new"])))
    kit.sheet("05_plant_ruined.png", "Desalination Plant: after", [("", r.render())], 2, notes=(
        "Where the building stood. The two basins were inside it; the ends of its front wall are still up. The crater is %d x %d squares of General's own cliff blocks." % (HOLE[2] * 2, HOLE[3] * 2),
        "%d tiles reused, %d new, in a secondary tileset of its own (room for 512)." % (nr["reused"], nr["new"])))
    c, d = (3 * 16, 23 * 16, 43 * 16, 36 * 16), (3 * 16, 21 * 16, 43 * 16, 34 * 16)
    kit.sheet("06_plant_first_pass.png", "Outdoor tiles: V1, then V2", [("V1, before", intact(art).render().crop(c)), ("V2, before", i.render().crop(c)), ("V1, after", ruin(art).render().crop(d)), ("V2, after", r.render().crop(d))], 2, 1)
    import storyboard as sb
    shots = []
    for t, y in (("From the road: the gate", 37), ("Through the gate", 34), ("At the door", 32)):
        m = intact()
        m.people = [q for q in m.people if not (q[2] == 22 * 16 and q[0] == 36 or q[0] == 35)]
        m.who(kit.person("brendan/walking", "up"), 22, y, False)
        shots.append((t, sb.screen(m, 22, y)))
    kit.sheet("21_plant_arrival.png", "Walking up to it, screen by screen", shots, 2, 3)
