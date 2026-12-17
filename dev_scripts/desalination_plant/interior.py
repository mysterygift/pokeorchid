"""The plant's other two rooms: the filter hall you come in by, and the boiler hall where it ends. usage: interior.py [--check]"""
import sys

import art
import art_depth
import exterior as ex
import kit

F, SH = 0x228, 0x229


def shell(w, h, mat):
    """the Aqua Hideout's walls and floor"""
    m = kit.Room(w, h, "facility", F)
    for x in range(w):
        m.block(x, 0, 0x2E0, True), m.block(x, 1, 0x221, True), m.block(x, 2, SH, False)
        m.block(x, h - 3, 0x259, False), m.block(x, h - 2, 0x2E0, True), m.block(x, h - 1, 0x221, True)
    for x in (0, w - 1):
        for y in range(h):
            m.block(x, y, 0x20A, True)
        m.block(x, 0, 0x211, True), m.block(x, h - 3, 0x209, True), m.block(x, h - 2, 0x210, True), m.block(x, h - 1, 0x220, True)
    for y in range(3, h - 3):
        m.block(1, y, SH, False)
    m.block(1, h - 3, 0x20B, False)
    m.rows(mat, h - 3, "206 207", False)
    return m


def indoors(im):
    """the outdoor pipe in the valve hall's palette, so the three rooms stay inside seven"""
    near = lambda c: min(art_depth.PLANT, key=lambda q: sum((i - j) ** 2 for i, j in zip(c, q)))
    return kit.recolour(im, {c: near(c) for c in art.ST + art.CON})


def door(m, x):
    m.rows(x, 0, "2C3 2C4 2C5\n2CB 2CC 2CD\n2C6 229 2C7")
    for i in range(3):
        m.solid[0][x + i] = True
        m.solid[1][x + i] = i != 1
        m.solid[2][x + i] = False


def tanks(m, x, y, n):
    """a bank of n filter tanks out of the hidden base"""
    floor = [kit.meta("changu_base", 0x200)]
    for k in range(n):
        for i in range(2):
            for j, b in enumerate((0x228, 0x238)):
                m.over(x + k * 3 + i, y + j, b + i, "changu_base", floor, True)


def pool(m, x, y, w, h, state):
    for j in range(h):
        for i in range(w):
            m.block(x + i, y + j, F, True)
    ex._basin(m, x, y, w, h, state)


def filter_hall(a=art_depth, people=True):
    w, h = 30, 20
    m = shell(w, h, 13)
    door(m, 24)
    m.rows(3, 1, "230 231 230 232", True), m.rows(3, 2, "238 239 238 23A", True)
    m.rows(17, 1, "224 223", True), m.rows(9, 1, "222", True)
    pool(m, 3, 5, 8, 5, "sea"), pool(m, 3, 12, 8, 4, "sea")
    for y in (5, 8, 11):                                             # three banks of filters, joined by the overhead pipe
        tanks(m, 14, y, 3)
        for x in (16, 19):
            ex.put(m, indoors(a.pipe("h")), x * 16, (y + 1) * 16, ("pipe", "h"), solid=["#"])
    m.rows(25, 7, "282 283\n288 289\n290 291", True)
    m.rows(26, 12, "21F 227\n22F 237", True)
    m.rows(26, 14, "23F", True)
    if people:
        for n, x, y, f in (("team_aqua/aqua_member_m", 12, 8, "down"), ("team_aqua/aqua_member_f", 20, 14, "left"), ("team_aqua/aqua_member_m", 23, 4, "down"),
                           ("worker_m", 4, 10, "down"), ("worker_f", 6, 10, "down"), ("scientist_1", 24, 15, "left")):
            m.who(kit.person(n, f), x, y)
        m.who(kit.person("brendan/walking", "up"), 13, 15, False), m.who(kit.person("wally", "up"), 14, 15, False)
    return m


def boiler(m, x, hot):
    t = """22B 22C 22D 22E
233 234 235 236
23B 23C 23D 23E
243 244 245 246
24B 24C 24D 24E
. 255 256 ."""
    m.rows(x, 0, t, True)
    if hot:
        c = (x * 16, 0, x * 16 + 64, 96)
        b = m.im.crop(c)
        g = {k.getpixel((i, j)) for k in (kit.meta("facility", F), kit.meta("facility", SH)) for i in range(16) for j in range(16)}
        h = art.hot(b)
        p, q = b.load(), h.load()
        for j in range(96):
            for i in range(64):
                w = kit.meta("facility", 0x2E0 if j < 16 else 0x221).getpixel((i % 16, j % 16))
                wall = j < 32 and p[i, j] == w or i < 8 and j < 40 or i > 55 and j < 40 or j < 10
                if p[i, j] in g or wall:
                    q[i, j] = p[i, j]
        m.im.paste(h, c[:2])


BW, BH = 24, 18


def boiler_hall(a=art_depth, people=True, hot=True, cast=None):
    m = shell(BW, BH, 11)
    boiler(m, 2, False), boiler(m, 18, hot)
    door(m, 11)
    m.rows(7, 1, "224 223 224", True)                                # the board: BOILER 2, OUT OF SERVICE
    m.rows(15, 1, "224 223", True)
    for x, st in ((3, "fresh"), (20, None)):                          # Boiler 1 drinks. Boiler 2's channel is bone dry
        for y in range(6, BH - 2):
            m.art(a.channel_v(st), x * 16, y * 16, ("ch_v", st), solid=["#"])
    m.rows(6, 7, "282 283\n288 289\n290 291", True)
    m.rows(16, 8, "282 283\n288 289\n290 291", True)
    if people:
        for im, x, y in cast or ((kit.person("team_aqua/aqua_member_m", "down"), 11, 6), (courtney(), 12, 6), (kit.person("brendan/walking", "up"), 11, 9), (kit.person("wally", "up"), 12, 9)):
            m.who(im, x, y, False)
    return m


def courtney(facing="down"):
    import courtney as c
    return c.overworld(facing)


def check():
    ok = True
    for f, start, doors in ((filter_hall, (13, 17), [(25, 1)]), (boiler_hall, (11, 15), [(12, 1)])):
        m = f()
        got = m.reach(start)
        land = {(x, y) for y in range(m.h) for x in range(m.w) if not m.solid[y][x]}
        miss = land - got
        good = all(d in got for d in doors)
        print("%s: door reached %s, floor nobody can reach: %s" % (f.__name__, good, sorted(miss)))
        ok &= good
    print("PASS" if ok else "FAIL")


if __name__ == "__main__":
    if "--check" in sys.argv:
        sys.exit(check())
    m, b = filter_hall(), boiler_hall()
    p, q = m.budget(), b.budget()
    print(p, q)
    kit.sheet("07_filter_hall.png", "Filter hall: the way in (30 x 20)", [("", m.render())], 2, notes=(
        "The sheet-metal building on the left of the yard. The doorway at the top right leads to the valve hall.", "%d tiles reused. Nothing new but the pipe between the tanks." % p[0]))
    kit.sheet("14_boiler_hall.png", "Boiler hall (24 x 18): the battle", [("", b.render())], 2, notes=(
        "Boiler 1 (left) has its water back. Boiler 2 (right) is marked out of service, its channel is dry, and it is red hot.",
        "%d tiles reused. Boiler 2 is the same boiler in a second palette. The doorway behind Matt and Courtney is the outfall." % q[0]))
