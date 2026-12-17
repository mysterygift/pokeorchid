"""The plant rebuilt after Courtney is beaten on Kantu Peak: a reverse osmosis plant, so nothing in it burns. Three looks, the building work in between,
and a membrane hall to walk into. Mockups only. usage: rebuild.py [--check]"""
import sys

import art
import art_depth
import art_game
import art_gen3
import exterior as ex
import front
import interior as inside
import kit
import rebuild_art as ra
from front import AP, TP, L0, C0, R0, END, FOOT, halves, quad
from PIL import Image

W, H = ex.W, ex.H
GRASS, FLOWER, BUSH, FLOWER_BOX = 0x001, 0x004, 0x025, (0x213, 0x214)


def passes(deep):
    return art_game if deep is True else art_depth if deep else art


def warehouse(m, x0, w, shutters=(), gauges=()):
    """front.intake(), at any place and width"""
    y = FOOT - 1
    for j in range(0, y - 4):
        for i in range(w):
            m.block(x0 + i, j, 0x399 if i == 0 else 0x39B if i == w - 1 else 0x39A, True, TP)
    for i in range(w):
        e = 0 if i == 0 else 2 if i == w - 1 else 1
        m.block(x0 + i, y - 4, (0x39C, 0x39D, 0x39E)[e], True, TP), m.block(x0 + i, y - 3, (0x39F, 0x3A0, 0x3A1)[e], True, TP), m.block(x0 + i, y, (0x3A2, 0x3A3, 0x3A4)[e], True, TP)
        for j in (y - 2, y - 1):
            m.block(x0 + i, j, (0x39F, 0x3A0, 0x3A1)[e], True, TP)
            for q in (0, 1):
                quad(m, (x0 + i) * 2 + q, j * 2, TP, (0x39F, 0x3A0, 0x3A1)[e], 2 + q)
    for x in shutters:
        for i in (0, 1):
            m.block(x + i, y - 1, (0x3AB, 0x3AC)[i], True, TP), m.block(x + i, y, (0x3AD, 0x3AE)[i], True, TP)
    for x, n in gauges:
        m.block(x, y - 6, n, True, TP)


def glaze(m, x, y, widths, deep, h=48):
    """bays of the membrane hall's glass, each so many squares wide"""
    for w in widths:
        ex.put(m, ra.pick(deep).hall_glass(h, w * 16), x * 16, y * 16, ("glass", h, w), solid=["#" * w] * (h // 16))
        x += w


def lawn(m, x0, y0, x1, y1, deep=True):
    """a bed of grass let into the roof, with a kerb round it: lit along the top and left"""
    for x in range(x0, x1 + 1):
        for y in range(y0, y1 + 1):
            m.block(x, y, GRASS, True)
            k = art.Art(16, 16)
            u, d, l, r = y == y0 and y0 > 0, y == y1, x == x0, x == x1
            if u:
                art.rect(k, 0, 0, 15, 1, ra.PALE), art.rect(k, 0, 2, 15, 2, ra.SLATE if deep else ra.PALE)
            if d:
                art.rect(k, 0, 13, 15, 13, ra.PALE), art.rect(k, 0, 14, 15, 14, ra.HAZE if deep else ra.PALE), art.rect(k, 0, 15, 15, 15, ra.SLATE if deep else ra.PALE)
            if l:
                art.rect(k, 0, 0, 1, 15, ra.PALE), art.rect(k, 2, 2 if u else 0, 2, 12 if d else 15, ra.SLATE if deep else ra.PALE)
            if r:
                art.rect(k, 13, 2 if u else 0, 14, 13 if d else 15, ra.PALE), art.rect(k, 15, 0, 15, 15, ra.SLATE if deep else ra.PALE)
            if u or d or l or r:
                ex.put(m, k.image(), x * 16, y * 16, ("kerb", u, d, l, r))


def deck(m, x0, w, y1, sec=AP):
    """flat grey roof, with the airport tower's pale edge, down to its lip on row y1"""
    for j in range(0, y1):
        for i in range(w):
            m.block(x0 + i, j, 0x308 if i == 0 else 0x30E if i == w - 1 else 0x309, True, sec)
    for i in range(w):
        m.block(x0 + i, y1, 0x310 if i == 0 else 0x316 if i == w - 1 else 0x315, True, sec)


def base(people=False):
    m = ex.ground()
    ex.fences(m)
    for x in (3, 42):
        m.block(x, 30, 0x289, True)
    return m


def finish(m, deep=True, people=True):
    """the forecourt: the sea pipes, the lawns, the sign, and who is about now"""
    front.garden(m)
    a = passes(deep)
    for x in ex.PIPES:
        ex.pipeline(m, a, [(x, H - 1), (x, 30)])
    for x, y in ((38, 30), (38, 31), (40, 30), (40, 31), (41, 30), (41, 31)):
        m.solid[y][x] = True
    for x, y in ((17, 32), (27, 32)):
        ex.stand(m, x, y, 0x248, solid=False)
    for y in (35, 37, 40):
        ex.stand(m, 22, y, 0x239, solid=False)
    for x, y in ((19, 32), (25, 32), (19, 34), (25, 34)):
        m.block(x, y, 0x2D3, True)
    m.block(19, 37, 0x003, True)
    m.solid[front.DOOR[1]][front.DOOR[0]] = False
    if people:
        for n, x, y, f in (("scientist_1", 24, 32, "left"), ("worker_m", 16, 33, "right"), ("worker_f", 29, 33, "left")):
            m.who(kit.person(n, f), x, y)
        m.who(kit.person("brendan/walking", "up"), 22, 35, False)


def power(m, deep):
    """where Senoko's current comes in: the Power Plant's own transformer, on the left-hand lawn"""
    for x in range(4, 7):
        for y in range(32, 36):
            m.block(x, y, GRASS, False)
    ex.put(m, ra.pick(deep).transformer(), 4 * 16, 31 * 16, ("transformer",), solid=["   ", "   ", "###", "###"])


ROOF = {**ex.SHADE, (115, 189, 246): (82, 139, 197), (139, 148, 172): (98, 98, 123)}


def look_a(deep=True, people=True):
    """the same building put back, without its chimneys: the boiler house is a second blue warehouse with the membranes behind glass"""
    a = passes(deep)
    m = base()
    warehouse(m, L0, C0 - L0 + 1, gauges=((6, 0x3A6), (12, 0x3A6)))
    glaze(m, L0 + 1, FOOT - 4, (3, 3, 3), deep)
    front.intake(m, None), front.middle(m, a)
    ex.pipeline(m, a, [(14, 20), (31, 20)], foot=6)
    for x in (5, 10):
        ex.put(m, ra.pick(deep).tank(), x * 16, 17 * 16, ("tank",), dark=ROOF)
    finish(m, deep, people)
    power(m, deep)
    return m


def look_b(deep=True, people=True):
    """glass from end to end: the racks are the front of the building"""
    a = passes(deep)
    m = base()
    deck(m, L0, C0 - L0 + 1, FOOT - 5), deck(m, R0 - 1, END - R0 + 1, FOOT - 5)
    glaze(m, L0, FOOT - 4, (4, 4, 3), deep, 64), glaze(m, R0, FOOT - 4, (4, 4, 4), deep, 64)
    front.middle(m, a)
    for y in (3, 8, 22):
        for x in (6, 10, 32, 35):
            ex.put(m, ra.pick(deep).skylight(), x * 16, y * 16, ("skylight",), dark=ROOF)
    for x in (17, 25):
        ex.put(m, ra.turbine(), x * 16 - 16, 9 * 16, ("turbine",), dark=ROOF)
    for x in (5, 10):
        ex.put(m, ra.pick(deep).tank(), x * 16, 15 * 16, ("tank",), dark=ROOF)
    ex.pipeline(m, a, [(14, 18), (39, 18), (39, 0)], foot=6)
    finish(m, deep, people)
    power(m, deep)
    return m


def look_c(deep=True, people=True):
    """a garden on the roof: the same glass, lower, and everything above it planted"""
    a = passes(deep)
    m = base()
    deck(m, L0, C0 - L0 + 1, FOOT - 4), deck(m, R0 - 1, END - R0 + 1, FOOT - 4)
    glaze(m, L0, FOOT - 3, (4, 4, 3), deep), glaze(m, R0, FOOT - 3, (4, 4, 4), deep)
    front.middle(m, a)
    for x in (17, 25):                                                # no plant on this roof
        for i in range(3):
            m.block(x + i, 22, 0x309, True), m.block(x + i, 23, 0x309, True)
    beds = ((5, 0, 13, 7), (5, 9, 13, 16), (5, 18, 13, 25), (16, 0, 28, 6), (16, 8, 20, 14), (24, 8, 28, 14), (16, 16, 20, 24), (24, 16, 28, 24), (31, 0, 40, 7), (31, 9, 40, 16), (31, 18, 40, 25))
    for b in beds:
        lawn(m, *b, deep)
    shade = set()
    for x, y in ((6, 1), (11, 2), (8, 4), (6, 10), (11, 13), (8, 19), (6, 22), (11, 21), (17, 1), (26, 3), (21, 2), (17, 9), (18, 11), (25, 10), (17, 17), (18, 21), (26, 17), (25, 21), (32, 2), (38, 1), (35, 4), (38, 10), (32, 13),
                 (32, 19), (38, 20), (35, 22)):
        ex.tree(m, x, y, 1)
        shade |= {(x + i, y + j) for i in (0, 1) for j in (0, 1, 2)}
    for x, y in ((8, 2), (9, 2), (7, 5), (8, 11), (9, 11), (9, 14), (6, 20), (6, 21), (9, 23), (10, 23), (12, 24), (19, 4), (20, 4), (24, 2), (25, 2), (17, 13), (26, 13), (27, 13), (18, 20), (17, 20), (25, 20), (26, 20), (27, 23),
                 (34, 2), (35, 2), (39, 6), (34, 10), (35, 10), (34, 11), (37, 15), (35, 20), (36, 20), (33, 23), (39, 23), (39, 24)):
        if (x, y) not in shade:
            m.block(x, y, FLOWER, True)
    for x in range(L0, END):                                          # the trough along the edge: the one bit of the garden you can see from the door
        ex.put(m, ra.pick(deep).planter(), x * 16, (FOOT - 5 if C0 <= x < R0 else FOOT - 4) * 16, ("planter",))
    for x in (8, 34):
        ex.put(m, ra.turbine(), x * 16, 9 * 16, ("turbine",))
    finish(m, deep, people)
    power(m, deep)
    return m


SANDY = {**ex.SHADE, (222, 205, 131): (205, 156, 82), (213, 180, 106): (205, 156, 82)}


def site(deep=True, people=True, build=None, flat=False):
    """the building work: the crater filled in with sand, the steel going up, and a crane over it. build: puts the finished building in another room, to take its
    right-hand side and its ground floor from"""
    a = passes(deep)
    m = kit.Room(W, H, AP, GRASS)
    old = ex.ground()
    m.im.paste(old.im), setattr(m, "solid", [list(r) for r in old.solid]), m.blocks.update(old.blocks), m.tiles.update(old.tiles)
    for y in range(13, 26):
        for x in range(4, 42):
            m.block(x, y, GRASS, False)
    ex.apron(m, {(x, y) for x in range(4, 42) for y in range(26, 31)} | front.forecourt() | {(x, y) for x in ex.ROAD for y in range(35, H)})
    ex.fences(m)
    for x in (3, 42):
        m.block(x, 30, 0x289, True)
    X0, X1, Y0, Y1 = 4, 41, 6, 25                                     # sand where the crater was: General's own
    for y in range(Y0, Y1 + 1):
        for x in range(X0, X1 + 1):
            m.block(x, y, (0x118 if y == Y0 else 0x120) + (0 if x == X0 else 2 if x == X1 else 1), True)
    for y in range(26, 30):                                           # concrete under the steel, with no edge to it
        for x in range(4, 42):
            m.block(x, y, 0x241, False)
    # the intake is nearly done, with a roof as far as it goes; the middle has its ground floor; the rest is steel
    keep = m.im.crop((0, 0, W * 16, 17 * 16))
    done = kit.Room(W, H, AP, GRASS)
    build(done) if build else (front.intake(done, None), front.middle(done, a))
    m.blocks.update(done.blocks), m.tiles.update(done.tiles), m.new.update({k: v for k, v in done.new.items() if k[0] != "pipe"})
    m.im.paste(done.im.crop((R0 * 16, 17 * 16, END * 16, FOOT * 16)), (R0 * 16, 17 * 16))
    m.im.paste(keep, (0, 0))
    art_ = art.Art(192, 4)
    art.rect(art_, 0, 0, 191, 0, ra.WHITE), art.rect(art_, 0, 1, 191, 1, ra.HAZE), art.rect(art_, 0, 2, 191, 3, ra.SLATE)
    ex.put(m, art_.image(), R0 * 16, 17 * 16, ("roof edge",))
    side = art.Art(4, 16)
    art.rect(side, 0, 0, 0, 15, ra.SLATE), art.rect(side, 1, 0, 2, 15, ra.PALE), art.rect(side, 3, 0, 3, 15, ra.HAZE)
    ex.put(m, side.image().crop((0, 0, 4, 12)), R0 * 16, 17 * 16 + 4, ("roof side", 0))
    for y in range(18, FOOT - 6 if build else FOOT - 5):
        ex.put(m, side.image(), R0 * 16, y * 16, ("roof side",))
    if build:
        ex.put(m, side.image().crop((0, 0, 4, 10)), R0 * 16, (FOOT - 6) * 16, ("roof side", 1))
    foot = done.im.crop((C0 * 16, (FOOT - 1) * 16, R0 * 16, (FOOT + 1) * 16))
    m.im.paste(foot, (C0 * 16, (FOOT - 1) * 16))
    for y in range(17, FOOT + 1):
        for x in range(L0, END):
            m.solid[y][x] = m.solid[y][x] or y < FOOT or C0 <= x < R0
    for y0 in (19, 22):                                               # foundations for the two halls, waiting
        for x0 in (6, 10):
            for x in range(x0, x0 + 3):
                for y in (y0, y0 + 1):
                    m.block(x, y, 0x241, True)
    st = ra.pick(deep).frame()
    for x in range(L0, C0 - 1, 2):
        for y in (FOOT - 4, FOOT - 2):
            ex.put(m, st, x * 16, y * 16, ("frame",), solid=["##", "##"])
    for x in range(C0, R0 - 1, 2):
        for y in (FOOT - 5, FOOT - 3):
            ex.put(m, st, x * 16, y * 16, ("frame",), solid=["##", "##"])
    ex.put(m, st.crop((0, 0, 16, 32)), (R0 - 1) * 16, (FOOT - 5) * 16, ("frame", 0)), ex.put(m, st.crop((0, 0, 16, 32)), (R0 - 1) * 16, (FOOT - 3) * 16, ("frame", 0))
    for y in (FOOT - 4, FOOT - 2):
        ex.put(m, st.crop((0, 0, 16, 32)), (C0 - 1) * 16, y * 16, ("frame", 0), solid=["#", "#"])
    ex.put(m, ra.pick(deep).tank(), 6 * 16, 9 * 16, ("tank",), dark=SANDY), ex.put(m, ra.pick(deep).tank(), 33 * 16, 10 * 16, ("tank",), dark=SANDY)
    for x, y, n in ((24, 21, 0x223), (25, 21, 0x21B), (26, 21, 0x21B), (25, 20, 0x223)):      # crates, off their concrete
        ex.stand(m, x, y, n, AP)
    for x in (36, 38, 40):
        for y in (FOOT - 4, FOOT - 2):
            ex.put(m, ra.pick(deep).scaffold(), x * 16, y * 16, ("scaffold",), solid=["##", "##"])
    for x in (4, 6):
        ex.put(m, ra.pick(deep).scaffold(), x * 16, (FOOT - 2) * 16, ("scaffold",), solid=["##", "##"])
    end = ra.pick(deep).scaffold().crop((0, 0, 5, 32))                # a last upright, so the boards don't end in the air
    for x, y in ((8 * 16 - 5, FOOT - 2), (42 * 16 - 5, FOOT - 4), (42 * 16 - 5, FOOT - 2)):
        ex.put(m, end, x, y * 16, ("scaffold end",), solid=None)
    ex.put(m, art_gen3.crane_flat() if flat else ra.pick(deep).crane(), 14 * 16, 13 * 16, ("crane",), dark=SANDY)
    front.garden(m)
    for x in ex.PIPES:
        ex.pipeline(m, a, [(x, H - 1), (x, 30)])
    for x, y, n in ((15, 31, 0x21B), (16, 31, 0x21B), (15, 32, 0x223)):
        m.block(x, y, 0x241), m.rows(x, y, "%X" % n, True)
    m.rows(6, 31, "2DD 2DE 2DF", True), m.rows(6, 30, "2D5 2D6 2D7", True)
    for x, n in ((19, 0x30F), (20, 0x317), (21, 0x317), (22, 0x317), (23, 0x317), (24, 0x317), (25, 0x30F)):
        m.block(x, 32, n, True)                                       # you can look, but not go in
    for y in (35, 37, 40):
        ex.stand(m, 22, y, 0x239, solid=False)
    m.block(19, 37, 0x003, True)
    for x, y in ((38, 30), (38, 31), (40, 30), (40, 31), (41, 30), (41, 31)):
        m.solid[y][x] = True
    if people:
        for n, x, y, f in (("construction_worker", 18, 31, "right"), ("construction_worker", 28, 32, "left"), ("construction_worker", 31, 30, "up"), ("scientist_1", 26, 33, "left")):
            m.who(kit.person(n, f), x, y)
        m.who(kit.pokemon("machoke", 0), 12, 31)
        m.who(kit.person("brendan/walking", "up"), 22, 34, False)
    return m


TUBE = 20, 13                                                        # the cut-open tube on its stand, 3 x 2 squares


def membrane_hall(deep=True, people=True, tube=3):
    """where the filter hall was. Sea water on the left, racks in the middle, drinking water on the right: one look and you know what the place does"""
    a = passes(deep)
    m = inside.shell(30, 20, 14)
    for y in range(13, 18):
        for x in range(2, 29):
            m.block(x, y, 0x2F1 if y == 13 else 0x2F0, False)
    m.rows(14, 17, "206 207", False)
    inside.pool(m, 2, 4, 6, 8, "sea"), inside.pool(m, 23, 4, 6, 8, "fresh")
    dark = inside.dark()
    for y in (5, 9):
        ex.put(m, ra.pick(deep).pump(), 9 * 16, y * 16, ("pump",), solid=["##", "##"], dark=dark)
        ex.put(m, inside.pipes(a, "h"), 8 * 16, y * 16 + 8, ("pipe", "h"), dark=dark), m.solid[y].__setitem__(8, True), m.solid[y + 1].__setitem__(8, True)
    for y in (4, 8):
        for x in (12, 17):
            ex.put(m, ra.pick(deep).rack(), x * 16, y * 16, ("rack",), solid=["#####"] * 4, dark=dark)
        ex.put(m, inside.pipes(a, "h"), 11 * 16, (y + 1) * 16 + 8, ("pipe", "h"), dark=dark), ex.put(m, inside.pipes(a, "h"), 22 * 16, (y + 1) * 16 + 8, ("pipe", "h"), dark=dark)
        for x in (11, 22):
            m.solid[y + 1][x] = m.solid[y + 2][x] = True
    if deep is True and tube == 2:
        ex.put(m, art_gen3.cutaway_turned(), 20 * 16, 12 * 16, ("cutaway",), solid=["####"] * 3, dark=dark)
        m.solid[11][22] = True                                        # the corner behind it
    elif deep is True:
        ex.put(m, (art_gen3.cutaway_flat if tube == 1 else art_gen3.cutaway)(), *(16 * i for i in TUBE), ("cutaway",), solid=["###", "###"], dark=dark)
    for y in (7, 8):
        for x in (8, 9, 10, 11, 22):
            m.solid[y][x] = True
    m.rows(3, 1, "230 231 230 232", True), m.rows(3, 2, "238 239 238 23A", True)
    m.rows(24, 1, "224 223", True), m.block(13, 1, 0x222, True)
    if people:
        for n, x, y, f in (("scientist_1", 15, 13, "down"), ("worker_f", 9, 13, "up"), ("school_kid_m", 13, 15, "up"), ("old_man", 21, 15, "up"), ("worker_m", 25, 13, "up")):
            m.who(kit.person(n, f), x, y)
        m.who(kit.person("brendan/walking", "up"), 15, 15, False)
    return m


DOORS = {"look_a": [front.DOOR], "look_b": [front.DOOR], "look_c": [front.DOOR], "site": []}


def general(m):
    """the palettes a secondary for this layout would hold, with General's six. The Power Plant's pieces use General's colours and need none"""
    pal = lambda sec, n: frozenset(tuple(c) for c in kit.pair(sec).pal(n)[1:])
    white = frozenset((ra.WHITE, ra.PALE, ra.MIST, ra.HAZE, ra.GREY, ra.SLATE, ra.STEEL, ra.NAVY, ra.SKY, ra.SKY_D, ra.SEA))
    roof = frozenset(ROOF.get(c, c) for c in pal(AP, 6) | pal(AP, 12))
    return [pal(AP, n) for n in (0, 1, 2, 3, 4, 5, 6, 7, 12)] + [pal(TP, 10), pal(TP, 12), white]


def check():
    """the door and the whole forecourt can be walked to, and nothing behind the front wall can"""
    ok = True
    for f in (look_a, look_b, look_c, site):
        m = f()
        got = m.reach((22, H - 1))
        doors = [d for d in DOORS[f.__name__] if d not in got]
        behind = [q for q in got if q[1] < FOOT and 2 < q[0] < 43]
        out = [(x, y) for x, y in got if x < 2 or x > 43 or y < 4]
        n = ex.count(m)
        bad = ex.misfits(f(people=False), general(m))
        print("%-7s reachable %d, doors cut off %s, behind the wall %s, other ways out %s, tiles %s, squares over two palettes %d %s" % (
            f.__name__, len(got), doors, behind, out, n, len(bad), sorted(bad)[:12]))
        ok &= not doors and not behind and not out
    m = membrane_hall()
    got = m.reach((14, 17))
    print("hall    reachable %d of %d, tiles %s" % (len(got), sum(not c for r in m.solid for c in r), m.budget()[:2]))
    print("PASS" if ok else "FAIL")


def screens(f, stops):
    import storyboard as sb
    out = []
    for t, x, y, who in stops:
        m = f()
        m.people = [q for q in m.people if not (q[2] == 22 * 16 and q[0] in (34, 35))]
        if who:
            m.who(kit.person("brendan/walking", "up"), x, y, False)
        out.append((t, sb.screen(m, x, y)))
    return out


STOPS = (("left of the door", 17, 31, True), ("at the door", 22, 31, True), ("the camera's look at the roof", 14, 22, False))


def main():
    if "--check" in sys.argv:
        return check()
    front_ = (2 * 16, 23 * 16, 44 * 16, 37 * 16)
    names = (("25_rebuilt_a.png", look_a, "A. The same building, without the chimneys", "The boiler house comes back as a second blue hall, with the membranes behind glass. Two fresh-water tanks stand on its roof."),
             ("26_rebuilt_b.png", look_b, "B. All glass", "Glass from end to end, so the racks of membranes are the front of the building. Tanks, roof lights and two turbines on top."),
             ("27_rebuilt_c.png", look_c, "C. A garden on the roof", "The glass is lower, and everything above it is planted: trees, flowers, two turbines, and a trough of shrubs along the edge."))
    for path, f, t, note in names:
        m = f()
        n = ex.count(m)
        kit.sheet(path, "Desalination Plant rebuilt: " + t, [("", m.render())], 2, notes=(note, "%d tiles reused, %d new or from the Power Plant. The transformer on the left is where Senoko's power comes in." % (n["reused"], n["new"])))
    kit.sheet("28_rebuilt_screens.png", "The three looks, at the game's own screen size", [(t + ", " + w, im) for f, t in ((look_a, "A"), (look_b, "B"), (look_c, "C")) for w, im in screens(f, STOPS)], 2, 3)
    m = site()
    kit.sheet("29_rebuilding.png", "The building work, between the crater and the new plant", [("", m.render())], 2, notes=(
        "The crater is filled with General's sand. The intake is nearly done, the middle has its ground floor, and the left wing is steel. The barriers stop the player at the front.",
        "%d tiles reused, %d new or from the Power Plant." % (ex.count(m)["reused"], ex.count(m)["new"])))
    m = membrane_hall()
    kit.sheet("30_membrane_hall.png", "Inside: the membrane hall (30 x 20)", [("", m.render())], 2, notes=(
        "Where the filter hall was. Sea water on the left, pumps, racks of membranes, drinking water on the right. One room, with visitors.", "%d tiles reused, %d new." % m.budget()[:2]))
    hall = (8 * 16, 3 * 16, 23 * 16, 13 * 16)
    site_ = (2 * 16, 13 * 16, 44 * 16, 33 * 16)
    kit.sheet("31_rebuilt_passes.png", "The new outdoor tiles: three passes", [("V%d%s" % (n, t), f(d).render().crop(b)) for f, b, t in ((look_c, front_, ""), (site, site_, ", building work")) for n, d in ((1, False), (2, 2), (3, True))], 1, 3,
              ("V1 is the shapes, V2 adds perspective and shading, and V3 brings the outlines, shades and detail into line with vanilla Emerald.",))
    kit.sheet("32_membrane_passes.png", "The new indoor tiles: three passes", [("V%d" % n, membrane_hall(d, False).render().crop(hall)) for n, d in ((1, False), (2, 2), (3, True))], 2, 3)


if __name__ == "__main__":
    main()
