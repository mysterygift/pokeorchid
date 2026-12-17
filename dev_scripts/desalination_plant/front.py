"""The plant as the player finds it: one huge building right across the map, its roofs running off the top so nobody ever sees the back.
Three parts, all of them the game's own walls carried on sideways and upwards: the boiler house (the airport's shed, in brick), the middle
(the airport tower's foot and glass), and the intake (Tosa Port's cold warehouse)."""
import art
import kit
from PIL import Image

AP, TP = "changu_airport", "tosa_port"
L0, C0, R0, END = 4, 15, 30, 42                                      # where each part starts, and one past the last
FOOT = 30                                                           # the middle's bottom row; the wings stand one row back
DOOR = 22, FOOT


def quad(m, x8, y8, sec, n, q):
    """one 8 x 8 quarter of a block: the game's blocks are made of four, so any mix of quarters is a new block and no new tile"""
    c = q % 2 * 8, q // 2 * 8
    m.im.paste(kit.meta(sec, n).crop((c[0], c[1], c[0] + 8, c[1] + 8)), (x8 * 8, y8 * 8))
    m.count(sec, n)


def halves(m, x, y, sec, left, right):
    """a block whose left half comes from one block and its right half from another"""
    for q in (0, 2):
        quad(m, x * 2, y * 2 + q // 2, sec, left, q)
        quad(m, x * 2 + 1, y * 2 + q // 2, sec, right, q + 1)


def boiler_house(m, a):
    """the airport's shed in brick: wall four rows high, then roof all the way up"""
    w, x0, y = C0 - L0 + 1, L0, FOOT - 1                             # one more than shows: it goes in behind the middle
    row = lambda l, c, r: [l] + [c] * (w - 2) + [r]
    for j in range(0, y + 1):
        k = y - j
        r = row(0x2B0, 0x2B1, 0x2B2) if k == 0 else row(0x2A8, 0x2A9, 0x2AA) if k in (1, 2, 3) else row(0x2A0, 0x2A1, 0x2A2) if k == 4 else \
            row(0x298, 0x299, 0x29A) if k % 5 == 1 else row(0x300, 0x301, 0x302)
        for i, n in enumerate(r):
            m.block(x0 + i, j, n, True, AP)
    for x in (6, 8, 10, 12):                                          # louvres under the eaves
        m.block(x, y - 4, 0x2AB, True, AP)
    for x in (6, 12):
        m.block(x, y - 6, 0x29B, True, AP)
    m.block(9, y - 1, 0x2AC, True, AP), m.block(9, y, 0x2B4, True, AP)
    box = (x0 * 16, 0, (x0 + w) * 16, (y + 1) * 16)
    m.im.paste(kit.recolour(m.im.crop(box), art.BRICK), box[:2])


def intake(m, a):
    """Tosa Port's blue warehouse: louvres, gauges and two roller doors, with a ribbed row let in to make it taller"""
    x0, y, w = R0 - 1, FOOT - 1, END - R0 + 1
    for j in range(0, y - 4):
        for i in range(w):
            m.block(x0 + i, j, 0x399 if i == 0 else 0x39B if i == w - 1 else 0x39A, True, TP)
    for i in range(w):
        e = 0 if i == 0 else 2 if i == w - 1 else 1
        m.block(x0 + i, y - 4, (0x39C, 0x39D, 0x39E)[e], True, TP)
        m.block(x0 + i, y - 3, (0x39F, 0x3A0, 0x3A1)[e], True, TP)
        m.block(x0 + i, y, (0x3A2, 0x3A3, 0x3A4)[e], True, TP)
        for j in (y - 2, y - 1):                                      # ribbed wall: the plain quarters of the rows above and below
            m.block(x0 + i, j, (0x39F, 0x3A0, 0x3A1)[e], True, TP)
            for q in (0, 1):
                quad(m, (x0 + i) * 2 + q, j * 2, TP, (0x39F, 0x3A0, 0x3A1)[e], 2 + q)
    for x in (32, 34):                                                # two shutters
        for i in (0, 1):
            m.block(x + i - 0, y - 1, (0x3AB, 0x3AC)[i], True, TP), m.block(x + i, y, (0x3AD, 0x3AE)[i], True, TP)
    for x, n in ((33, 0x3A6), (36, 0x3A5), (39, 0x3A6)):
        m.block(x, y - 6, n, True, TP)


def middle(m, a):
    """the airport tower's foot, fifteen wide: entrance, windows, two storeys of glass, and a flat roof"""
    x0, w, y = C0, R0 - C0, FOOT
    floor = [kit.meta(AP, 0x001)]
    for j in range(0, y - 5):
        for i in range(w):
            m.block(x0 + i, j, 0x308 if i == 0 else 0x30E if i == w - 1 else 0x309, True, AP)
    for i in range(w):
        m.block(x0 + i, y - 5, 0x310 if i == 0 else 0x316 if i == w - 1 else 0x315, True, AP)
    up, dn = (0x3F0, 0x3F1, 0x3F2, 0x3F3, 0x3F4, 0x3F5, 0x3F6), (0x3F8, 0x3F9, 0x3FA, 0x3FB, 0x3FC, 0x3FD, 0x3FE)
    for j, s in ((y - 1, up), (y, dn)):
        for i in range(w):
            x, r = x0 + i, w - 1 - i
            if i == 0 or r == 0:
                m.block(x, j, s[0 if i == 0 else 6], True, AP)
            elif i < w // 2 - 1:
                m.block(x, j, s[1], True, AP) if i % 2 else halves(m, x, j, AP, s[2], s[0])
            elif r < w // 2 - 1:
                m.block(x, j, s[5], True, AP) if r % 2 else halves(m, x, j, AP, s[6], s[4])
            else:
                m.block(x, j, s[3 + i - w // 2], True, AP)
            m.solid[j][x] = True
    for j in range(y - 4, y - 1):                                     # the glass: the control tower's own windows, three bands, between pale piers
        for i in range(w):
            m.block(x0 + i, j, 0x253, True, AP)
        for i in (0, 5, w - 6, w - 1):
            right = i > w // 2
            for q in (0, 2):                                          # a pier is the roof's own pale edge, carried down
                quad(m, (x0 + i) * 2 + right, j * 2 + q // 2, AP, 0x30E if right else 0x308, q + right)
            m.solid[j][x0 + i] = True
    ex = __import__("exterior")
    ex.regrass(m, (x0, x0 + w - 1), y), ex.regrass(m, (9,), y - 1)
    c = x0 + w // 2
    ex.put(m, a.plaque(), (c - 1) * 16, (y - 2) * 16, ("plaque",))
    # on the roof: two raised decks and the main pipe across, from the intake to the boilers
    for x in (17, 25):
        m.rows(x, 22, "2EA 2EB 2EC\n2F2 2F3 2F4", True)
        for i in range(3):                                            # without the kerb the airport has below them
            for q in (2, 3):
                quad(m, (x + i) * 2 + q - 2, 47, AP, 0x309, q)


def outside(m, a):
    """what stands against the walls: the two stacks, the furnace windows, the sea pipes going in"""
    import exterior as ex
    for x in (8, 10):
        ex.put(m, a.furnace(), x * 16, (FOOT - 3) * 16, ("furnace",))
    ex.pipeline(m, a, [(14, 20), (31, 20)], foot=6)
    for x in (5, 12):
        ex.put(m, a.stack(), x * 16, (FOOT - 5) * 16, ("stack",), solid=["  "] * 5 + ["##"])


def forecourt():
    """the squares of concrete in front: a strip along the wings and a square before the door"""
    return {(x, y) for x in range(L0, END) for y in (FOOT, FOOT + 1)} | {(x, y) for x in range(14, 31) for y in range(FOOT, 35)}


BUSH = 0x025


def garden(m, after=False):
    """lawns either side of the way in. after: what the blast left of them"""
    import exterior as ex
    for x, y in ((4, 33), (7, 33), (11, 33), (33, 33), (41 - 1, 33)):
        ex.tree(m, x, y - 1, 1, char=after)
    m.solid[32][40] = m.solid[32][41] = True                          # walled in by the pipes
    for x, y in ((13, 32), (13, 33), (13, 34), (31, 33), (31, 34), (6, 35), (9, 35), (10, 35), (35, 35), (38, 32), (38, 33), (38, 34), (38, 35), (40, 35), (41, 35)):
        m.block(x, y, BUSH, True)
    for x, y in ((6, 32), (9, 33), (9, 34), (10, 34), (12, 35), (16, 37), (17, 37), (27, 37), (32, 35), (35, 33), (36, 34), (30, 37), (6, 37), (9, 37), (10, 37), (33, 37)):
        if not after:
            m.block(x, y, 0x004, False)


def building(m, a):
    boiler_house(m, a), intake(m, a), middle(m, a), outside(m, a)
    m.solid[DOOR[1]][DOOR[0]] = False


# the same slots as the crater's burnt rim, so the broken brick needs no palette of its own
CHARRED = [(222, 180, 164), (189, 148, 139), (156, 115, 115), (131, 90, 90), (98, 65, 82), (65, 49, 65)]


def stump(m, side, deep=True, wall_=None):
    """what is left of the front wall at one end of it, 2 x 3: the standing wall's own tiles, torn down to a slope.
    deep (second pass): the break shows the wall's thickness, and the foot is sooty"""
    x0, y0 = (L0, FOOT - 3) if side == "l" else (END - 2, FOOT - 3)
    wall = kit.Room(m.w, m.h, AP, 0x001)
    (boiler_house if side == "l" else intake)(wall, None)
    im = wall.im.crop((x0 * 16, y0 * 16, (x0 + 2) * 16, (y0 + 3) * 16))
    p = im.load()
    # column 0 is the outer end: standing highest there
    h = [max(5, min(44, 46 - round(i * 1.25) + (0, 2, 2, -1, -1, 1, 3, 3)[i // 3 % 8])) for i in range(32)]
    if side == "r":
        h = h[::-1]
    for x in range(32):
        top = 48 - h[x]
        for y in range(48):
            if y < top:
                p[x, y] = (0, 0, 0, 0)
                continue
            c = p[x, y][:3]
            if side == "l":
                c = min(CHARRED, key=lambda q: sum((i - j) ** 2 for i, j in zip(c, q)))
            if deep:
                lit, dark = (CHARRED[0], CHARRED[5]) if side == "l" else ((248, 248, 248), (64, 72, 104))
                c = lit if y < top + 2 else dark if y == top + 2 else c
            p[x, y] = tuple(c) + (255,)
    if wall_:                                                        # third pass: the same end of the wall, whole, for art_gen3.wall() to break off
        whole = wall.im.crop((x0 * 16, y0 * 16, (x0 + 2) * 16, (y0 + 3) * 16))
        if side == "l":
            near = lambda c: min(CHARRED, key=lambda q: sum((i - j) ** 2 for i, j in zip(c, q)))
            whole = kit.recolour(whole, {c[:3]: near(c) for c in whole.get_flattened_data()})
        im = wall_(whole, side)
    import exterior as ex
    ex.put(m, im, x0 * 16, y0 * 16, ("stump", side), solid=["  ", "  ", "##"])
