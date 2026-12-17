"""Inka City's east side, opened, and the road along the beach to the plant. usage: coast.py [--check]"""
import sys

import art
import art_depth
import exterior as ex
import kit

W, H = 76, 40
AP = "changu_airport"
OFF = 24                                                            # the plant's left edge, in this map's squares
ROAD = range(OFF + 20, OFF + 25)
IN = (14, 15)                                                       # Inka's last street, rows 14 and 15: the maps join with no offset
PIPES = [(x + OFF, 37) for x in (37, 39)]

GROUPS = {"sand/grass": [0x118, 0x119, 0x11A, 0x120, 0x121, 0x122, 0x128, 0x129, 0x12A, None, None, None, None],
          "sand/water": [0x195, 0x196, 0x197, 0x19D, 0x121, 0x19F, 0x1A5, 0x1A6, 0x1A7],
          "water/deep": [0x1AD, 0x1AE, 0x1AF, 0x1B5, 0x19E, 0x1B7, 0x1BD, 0x1BE, 0x1BF]}


def corner(ids, foreign):
    """which inner corner a block is: the quarter that holds the other ground"""
    out = {}
    for n in ids:
        im = kit.meta(AP, n).convert("RGB")
        best = max(((sum(im.getpixel((x, y)) in foreign for x in range(cx, cx + 8) for y in range(cy, cy + 8)), k) for k, (cx, cy) in
                    {"nw": (0, 0), "ne": (8, 0), "sw": (0, 8), "se": (8, 8)}.items()))
        out[best[1]] = n
    return out


SHAL, DEEP = {(156, 164, 189), (172, 197, 230)}, {(82, 106, 213)}
IN_SAND = corner((0x185, 0x186, 0x18D, 0x18E), SHAL)
IN_SHAL = corner((0x19B, 0x19C, 0x1A3, 0x1A4), DEEP)


def lay(m, ground):
    """ground[y][x]: G grass, S sand, w shallows, D sea. Each kind wears its own edge towards the next one out"""
    def g(x, y):
        return ground[min(max(y, 0), m.h - 1)][min(max(x, 0), m.w - 1)]

    def pick(x, y, other, ids, inner):
        o = lambda i, j: g(x + i, y + j) in other
        col = 0 if o(-1, 0) else 2 if o(1, 0) else 1
        row = 0 if o(0, -1) else 2 if o(0, 1) else 1
        if (row, col) == (1, 1):
            for k, (i, j) in {"nw": (-1, -1), "ne": (1, -1), "sw": (-1, 1), "se": (1, 1)}.items():
                if o(i, j) and k in inner:
                    return inner[k]
        return ids[row * 3 + col]
    for y in range(m.h):
        for x in range(m.w):
            k = g(x, y)
            if k == "G":
                n = 0x001
            elif k == "S":
                n = pick(x, y, "wD", GROUPS["sand/water"], IN_SAND)
                if n == 0x121:
                    n = pick(x, y, "G", GROUPS["sand/grass"], {})
            elif k == "w":
                n = pick(x, y, "D", GROUPS["water/deep"], IN_SHAL)
            else:
                n = 0x170
            m.block(x, y, n, k in "wD")


def steps(pairs, x):
    return [v for k, v in pairs if x >= k][-1]


# the coast, as steps two squares wide or more: where the sand starts, where the water starts, where it gets deep
SAND = [(0, 99), (10, 14), (14, 17), (16, 20), (20, 22), (30, 23), (40, 22), (52, 23), (58, 24), (68, 99)]
SEA = [(0, 99), (10, 32), (15, 30), (20, 29), (28, 30), (36, 31), (46, 30), (54, 31), (62, 32), (66, 34), (68, 99)]


def world():
    g = []
    for y in range(H):
        row = ""
        for x in range(W):
            s, w = steps(SAND, x), steps(SEA, x)
            row += "G" if y < s else "S" if y < w else "w" if y < w + 3 else "D"
        g.append(row)
    return g


def coast(a=art_depth, people=True, ruined=False):
    m = kit.Room(W, H, AP, 0x001)
    lay(m, world())
    road = set(ROAD)
    # the wood: everything north of the beach but the street out of Inka, a clearing and the road
    ex.wood(m, 0, 0, W - 1, 11, lambda x, y: x in (ROAD[0], ROAD[0] + 2, ROAD[0] + 4) or x >= OFF + 36 and x <= OFF + 39)
    ex.wood(m, 18, 12, 43, 19, lambda x, y: x in (18, 19) and y < 14 or x in (28, 30, 32) and 14 <= y or x in (22,) and y >= 18)
    ex.wood(m, 52, 12, 59, 19)
    ex.wood(m, 68, 0, W - 1, H - 1)
    ex.wood(m, 0, 18, 9, H - 1)
    for x, y in ((64, 13), (64, 18)):
        ex.tree(m, x, y, 1 if y > 13 else 2)
    # Inka's cobble, as far as Marlin Co. got with the road
    for x in range(0, 10):
        m.block(x, 14, 0x209 if x < 9 else 0x20A, False), m.block(x, 15, 0x219 if x < 9 else 0x21A, False)
    # the plant's road, down to the sand
    cells = {(x, y) for x in ROAD for y in range(0, 22)}
    ex.apron(m, cells)
    for x in ROAD:
        m.block(x, 21, 0x248 if x == ROAD[0] else 0x24A if x == ROAD[-1] else 0x249, False)
    # tall grass
    for x0, y0, x1, y1 in ((28, 15, 33, 19), (12, 10, 16, 12), (54, 20, 59, 22), (40, 20, 43, 21)):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if not m.solid[y][x]:
                    m.block(x, y, 0x00D, False)
    for x, y in ((49, 19), (50, 19), (50, 20), (17, 13)):
        if not m.solid[y][x]:
            m.block(x, y, 0x004, False)
    # rocks: on the sand (they bend the path), and in the sea
    for x, y in ((21, 24), (22, 24), (22, 25), (27, 27), (36, 25), (37, 25), (37, 26), (44, 28), (55, 26), (56, 26), (56, 29), (13, 29), (14, 24)):
        m.block(x, y, 0x0E2, True)
    for x, y in ((18, 36), (33, 37), (43, 35), (57, 37)):
        m.rows(x, y, "150 151\n158 159", True)
        for i in range(2):
            for j in range(2):                                        # the rock's own water is the rough sort: give it the calm
                im = kit.recolour(kit.meta(AP, (0x150, 0x151, 0x158, 0x159)[j * 2 + i]), {(65, 90, 189): (82, 106, 213)})
                m.im.paste(im, ((x + i) * 16, (y + j) * 16))
    # the two sea pipes: across the beach and into the water
    for i, (x, y1) in enumerate(PIPES):
        ex.pipeline(m, a, [(x, 0), (x, y1 - 1 - i)])
    m.block(44, 20, 0x003, True)
    m.block(8, 13, 0x003, True)
    grass = [kit.meta(AP, 0x241), kit.meta(AP, 0x001)]              # Marlin Co.'s truck and pipes, left beside the street
    for j, r in enumerate(((0x2D5, 0x2D6, 0x2D7), (0x2DD, 0x2DE, 0x2DF))):
        for i, n in enumerate(r):
            m.over(9 + i, 12 + j, n, AP, grass, True)                 # not nearer Inka than this: the town draws these squares with its own tileset
    m.over(12, 13, 0x317, AP, grass, True), m.over(13, 13, 0x30F, AP, grass, True)
    if people:
        for n, x, y, f, p in (("fisherman", 15, 29, "down", None), ("tuber_f", 24, 26, "right", None), ("tuber_m", 26, 26, "left", None), ("swimmer_m", 31, 33, "left", None),
                              ("swimmer_f", 39, 34, "left", None), ("sailor", 34, 27, "down", None), ("hiker", 31, 17, "down", None), ("camper", 42, 24, "left", None),
                              ("team_aqua/aqua_member_m", 45, 16, "down", None), ("team_aqua/aqua_member_f", 48, 12, "down", None), ("worker_m", 47, 19, "down", None)):
            m.who(kit.person(n, f), x, y)
        m.who(kit.person("brendan/walking", "right"), 4, 15, False)
    return m


def inka(open_=True):
    """Inka City as it is, or with the street carried on to the east"""
    g, s, sec = kit.grid("InkaCity")
    w, h = len(g[0]), len(g)
    m = kit.Room(w, h, sec, 0x001)
    for y in range(h):
        for x in range(w):
            m.block(x, y, g[y][x], s[y][x])
    if not open_:
        return m
    for x in range(39, w):
        m.block(x, 14, 0x209, False), m.block(x, 15, 0x219, False)
    for y in (13, 16):
        for x in (44, 45):
            m.block(x, y, 0x001, False)
    for x, n in ((44, 0x1DC), (45, 0x1DD)):
        m.block(x, 12, n, True)
    for x, n in ((44, 0x1CE), (45, 0x1CF)):                           # the crown of the next tree, then its trunk rows as they were
        m.block(x, 17, n, True)                                       # its crown is solid, or the road works can be walked round
    for x in (42, 43):                                                # the tree that stood in the way goes one square down
        m.block(x, 16, 0x001, False)
    m.block(42, 17, 0x1CE, False), m.block(43, 17, 0x1CF, False)
    m.rows(42, 18, "1D4 1D5\n1DC 1DD", True)
    return m


def blocked(m, shut=True):
    """the road works: the same pieces standing (before) or knocked over (after)"""
    floor = [kit.meta(AP, 0x241)]
    if shut:
        for y in (13, 14, 15, 16):
            m.over(44, y, 0x317, AP, floor, True)
        for x, y in ((43, 13), (43, 16)):
            m.over(x, y, 0x30F, AP, floor, True)
        m.who(kit.person("construction_worker", "left"), 43, 14), m.who(kit.person("construction_worker", "left"), 43, 15)
    else:
        for x, y in ((43, 13), (41, 16)):
            m.over(x, y, 0x317, AP, floor, True)
        m.over(42, 12, 0x30F, AP, floor, True), m.over(40, 17, 0x30F, AP, floor, True)
    return m


def check():
    ok = True
    m = coast()
    got = m.reach((0, 14))
    top = [(x, 0) for x in ROAD]
    ok &= all(t in got for t in top)
    land = {(x, y) for y in range(H) for x in range(W) if not m.solid[y][x]}
    print("route: the road to the plant reached", all(t in got for t in top), "; edges you can walk off other than the two joins:",
          [(x, y) for x, y in got if x == 0 and not inka().solid[y][45] and y not in (13, 14, 15, 16) or y == H - 1 or x == W - 1])
    left = land - got
    print("open squares only Surf reaches (past the pipes):", len(left), "; others:", [q for q in left if q[0] < PIPES[0][0]])
    ok &= not [q for q in left if q[0] < PIPES[0][0]]
    ex_ = ex.intact()
    for x in range(ex.W):                                             # the two maps' shared edge: the same thing on both sides
        a, b = ex_.solid[ex.H - 1][x], m.solid[0][x + OFF]
        if a != b:
            print("join differs at plant column", x, a, b)
            ok = False
    for shut in (False, True):
        i = blocked(inka(), shut)
        r = i.reach((0, 20))
        r = r or i.reach((2, 18))
        s = i.reach((20, 14))
        e = (45, 14) in s or (45, 15) in s
        print("Inka with the works", "up" if shut else "down", ": east edge reached", e)
        ok &= e != shut
    old = inka(False)
    print("squares of Inka changed:", sum(old.im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).tobytes() != inka().im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).tobytes()
                                           for x in range(46) for y in range(38)))
    print("PASS" if ok else "FAIL")


if __name__ == "__main__":
    if "--check" in sys.argv:
        sys.exit(check())
    from PIL import Image
    m = coast()
    b = m.budget()
    c = (26 * 16, 6 * 16, 46 * 16, 24 * 16)
    cut = [k.render().crop(c) for k in (inka(False), blocked(inka(), True), blocked(inka(), False))]
    kit.sheet("01_inka_east_side.png", "Inka City, the east end of the top street", [("Today", cut[0]), ("Before Badge 5: road works", cut[1]), ("After the Power Plant: the men have gone", cut[2])], 2, 3, notes=(
        "The street runs on to the edge, 30 squares change and nothing else moves. The building is the Marlin Co. warehouse.",))
    kit.sheet("02_coast_road.png", "The coast road (76 x 40)", [("", m.render())], 2, notes=(
        "In from Inka City on the left, down to the beach, along it, then inland up the plant's own road. The two pipes carry the plant's sea water.",
        "All from General and the airport's tileset. Only the pipes are new (%d tiles)." % b[1]))
    # the two maps as one picture
    p = ex.intact()
    both = Image.new("RGBA", (W * 16, (H + ex.H) * 16), (115, 197, 164, 255))
    both.paste(p.render(), (OFF * 16, 0)), both.paste(m.render(), (0, ex.H * 16))
    kit.sheet("03_route_and_plant_joined.png", "How the two maps join", [("", both)], 1)
    print(b)
