"""The plant's other two rooms: the filter hall you come in by, and the boiler hall where it ends. usage: interior.py [--check]"""
import sys

from PIL import Image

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


def pipes(a, k):
    """an outdoor piece for indoors, its shadow left for put() to work out"""
    im = a.pipe(k) if isinstance(k, str) else a.rubble(k)
    s = art_depth.SHADOW
    out = indoors(im)
    p, q = im.load(), out.load()
    for y in range(im.height):
        for x in range(im.width):
            if p[x, y][3] and p[x, y][:3] == s:
                q[x, y] = s + (255,)
    return out


def filters(m, x, y, n):
    """a bank of n pressure filters: the hideout's domed vessel, standing free. (Not the hidden base's glass holding tank: the owner doesn't want it.)"""
    for k in range(n):
        m.rows(x + k * 3, y, "282 283\n288 289\n290 291", True)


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
    for y in (5, 10):                                                # two banks of filters, joined by the overhead pipe
        filters(m, 14, y, 3)
        for x in (16, 19):
            ex.put(m, indoors(a.pipe("h")), x * 16, (y + 1) * 16, ("pipe", "h"), solid=["#"])
    m.rows(26, 12, "21F 227\n22F 237", True)
    m.rows(26, 14, "23F", True)
    if people:
        for n, x, y, f in (("team_aqua/aqua_member_m", 12, 8, "down"), ("team_aqua/aqua_member_f", 20, 14, "left"), ("team_aqua/aqua_member_m", 23, 4, "down"),
                           ("worker_m", 4, 10, "down"), ("worker_f", 6, 10, "down"), ("scientist_1", 24, 15, "left")):
            m.who(kit.person(n, f), x, y)
        m.who(kit.person("brendan/walking", "up"), 13, 15, False), m.who(kit.person("wally", "up"), 14, 15, False)
    return m


BW, BH = 22, 27
EDGE = 11                                                           # the last row of the platform


def glow(im, mood):
    """the whole room's palettes, pulled towards one light. low: half the lamps off. red: Boiler 2 is the lamp"""
    k = {"low": (.66, .72, .88), "red": (.92, .50, .44)}.get(mood)
    if not k:
        return im
    to = {c[:3]: tuple(min(31, round(v * q / 8)) * 255 // 31 for v, q in zip(c, k)) for c in set(im.get_flattened_data()) if c[3]}
    return kit.recolour(im, to)


class Hall(kit.Room):
    """a room whose light can change. Boiler 2 has a palette to itself, so it's left out of the light"""
    mood, steam = None, ()

    def render(self, people=True):
        keep, who = self.im, self.people
        self.im = glow(self.im, self.mood)
        self.people = [(a, glow(b.convert("RGBA"), self.mood), c, d) for a, b, c, d in who]
        self.im.alpha_composite(self.two, (15 * 16, 0))
        out = super().render(people)
        self.im, self.people = keep, who
        for x, y, k in self.steam:
            out.alpha_composite(puff(k), (x, y))
        return out


def dark():
    """each floor's own shaded version, colour for colour"""
    out = {(255, 255, 255): (139, 148, 164), (222, 222, 222): (139, 148, 164), (172, 180, 189): (139, 148, 164), (139, 148, 164): (106, 123, 123), (213, 213, 57): (106, 123, 123)}
    a, b = kit.meta("facility", F), kit.meta("facility", SH)
    out.update({p[:3]: q[:3] for p, q in zip(a.get_flattened_data(), b.get_flattened_data()) if p != q})
    return out


def puff(k):
    """the cloud Rock Climb kicks up, in whites: steam. k: which of its frames"""
    im = Image.open(kit.ROOT + "/graphics/field_effects/pics/rock_climb_dust.png")
    pal, f = im.getpalette(), im.crop((k * 32, 0, k * 32 + 32, 32))
    out = Image.new("RGBA", (32, 32))
    for y in range(32):
        for x in range(32):
            v = f.getpixel((x, y))
            if v:
                g = pal[v * 3]
                out.putpixel((x, y), ((255, 255, 255) if g > 185 else (238, 238, 246) if g > 160 else (213, 222, 246) if g > 130 else (164, 172, 222)) + (255,))
    return out


def boiler_hall(a=art_depth, people=True, state="arrive", cast=None):
    """state: arrive (low light, both boilers look dead), lit (Boiler 2 lights the room red), last (the same, coming apart)"""
    m = shell(BW, BH, 10)
    m.__class__ = Hall
    # the platform: grey flags, a striped edge, a rail, and a drop two squares high with steps in the middle
    for y in range(2, EDGE + 1):
        for x in range(1, BW - 1):
            m.block(x, y, 0x2F1 if y == 2 else 0x2F0, False)
    for x in range(1, BW - 1):
        if not 8 <= x <= 13:
            m.block(x, EDGE, 0x309 if x == 7 else 0x30A if x == 14 else 0x308, True)
            m.block(x, EDGE + 1, 0x221, True), m.block(x, EDGE + 2, 0x221, True)
        else:
            m.block(x, EDGE, 0x2F3, False)
            for y in (EDGE + 1, EDGE + 2):
                m.block(x, y, 0x2BB if x == 8 else 0x2BD if x == 13 else 0x2BC, x in (8, 13))
        m.block(x, EDGE + 3, SH, False)
    for x in (*range(1, 7), *range(15, 21)):
        m.block(x, 9, 0x2F6, False)
    for y in range(EDGE + 3, BH - 2):                                 # a paved way up the middle, between two pumps
        for x in range(9, 13):
            m.block(x, y, 0x2F1 if y == EDGE + 3 else 0x2F0, False)
    for x in (7, 13):
        m.rows(x, 18, "282 283\n288 289\n290 291", True)
    m.rows(10, BH - 3, "206 207", False)
    # the way out to the outfall, four wide, and a board for each boiler
    m.rows(9, 0, "2C3 2C4 2C4 2C5\n2CB 2CC 2CC 2CD", True)
    for x in (10, 11):
        m.solid[1][x] = False
    m.block(8, 1, 0x224, True), m.block(13, 1, 0x224, True), m.block(7, 1, 0x223, True), m.block(14, 1, 0x223, True)
    # the two basins: one full, one dry
    pool(m, 1, 15, 6, 8, "fresh"), pool(m, 15, 15, 6, 8, "dry")
    for x in (2, 5, 16, 19):                                          # mains from each basin up to its boiler
        for y in range(8, 17):
            ex.put(m, pipes(a, "vf" if y in (9, 14) else "v"), x * 16, y * 16, ("pipe", "v", y in (9, 14)), solid=["#"], dark=dark())
    m.art(a.big_boiler("cold"), 16, 0, ("boiler",), solid=["######"] * 9)
    two = a.big_boiler({"arrive": "banked"}.get(state, "lit"))
    m.two = two if state == "arrive" else art.hot(two)
    if state == "arrive":
        m.two = glow(two, "low")
    for y in range(9):
        for x in range(15, 21):
            m.solid[y][x] = True
    m.mood = "low" if state == "arrive" else "red"
    if state == "last":
        for k, x, y in ((1, 8, 8), (3, 13, 10), (0, 9, 15), (2, 12, 4), (3, 12, 18)):
            ex.put(m, pipes(a, k), x * 16, y * 16, ("rubble", k), dark=dark())
        m.steam = ((224, 2, 0), (306, 0, 0), (222, 112, 0), (300, 128, 0), (84, 120, 0), (212, 124, 0), (262, 222, 0), (292, 214, 0))
    if people:
        for im, x, y in cast or ((kit.person("team_aqua/aqua_member_m", "down"), 10, 5), (courtney(), 11, 5), (kit.person("brendan/walking", "up"), 10, 8), (kit.person("wally", "up"), 11, 8)):
            m.who(im, x, y, False)
    return m


def LAST():
    return (kit.person("brendan/walking", "right"), 10, 8), (kit.person("wally", "left"), 11, 8), (kit.pokemon("xatu", 0), 11, 10)


def courtney(facing="down"):
    import courtney as c
    return c.overworld(facing)


def check():
    ok = True
    for f, start, doors in ((filter_hall, (13, 17), [(25, 1)]), (boiler_hall, (10, 23), [(10, 1), (11, 1)])):
        m = f()
        got = m.reach(start)
        land = {(x, y) for y in range(m.h) for x in range(m.w) if not m.solid[y][x]}
        miss = land - got
        good = all(d in got for d in doors)
        print("%s: door reached %s, floor nobody can reach: %s" % (f.__name__, good, sorted(miss)))
        ok &= good
    ok &= palettes()
    print("PASS" if ok else "FAIL")


def palettes():
    """seven palettes for the three rooms, and no 8 x 8 that needs more than two of them"""
    import valves
    pal = lambda n: frozenset(tuple(c) for c in kit.pair("facility").pal(n)[1:])
    drum = lambda im: frozenset(c[:3] for c in im.get_flattened_data() if c[3])
    one, two = drum(art_depth.big_boiler("cold")), drum(art.hot(art_depth.big_boiler("lit")))
    fresh = frozenset(art_depth.PLANT) | frozenset(art.FRESH)
    have = {"steel (Facility 6)": pal(6), "green floor (Facility 7)": pal(7), "Facility 8": pal(8), "plant": frozenset(art_depth.PLANT), "Boiler 1": one, "Boiler 2": two,
            "water": frozenset(art.TO_FRESH.values()) | frozenset(art.FRESH) | frozenset(art.SEA)}
    m = boiler_hall(people=False, state="last")
    im = m.im.copy()
    im.alpha_composite(m.two, (240, 0))
    p, bad = im.convert("RGB").load(), {}
    general = [frozenset(tuple(c) for c in kit.pair("facility").pal(n)[1:]) for n in range(6)]
    for y in range(0, im.height, 8):
        for x in range(0, im.width, 8):
            c = {p[x + i, y + j] for i in range(8) for j in range(8)}
            near = [a for a in (*have.values(), *general) if a & c]
            if not any(c <= a | b for a in near for b in near):
                bad.setdefault((x // 16, y // 16), c)
    new, old = {}, set()
    for r in (filter_hall(), boiler_hall(state="last"), valves.room(0), valves.room(63)):
        new.update(r.new), old.update(r.tiles)
    u = kit.Room(1, 1, "facility", F)
    u.new, u.tiles = new, old
    print("boilers' palettes hold %d and %d colours (room for 15 and the clear one); water %d" % (len(one) + 2, len(two), len(have["water"])))
    print("three rooms together (reused, new, ..):", u.budget()[:2], " squares that don't fit two palettes:", bad)
    return not bad and len(one) + 2 <= 15 and len(two) <= 15


if __name__ == "__main__":
    if "--check" in sys.argv:
        sys.exit(check())
    m, b = filter_hall(), boiler_hall()
    p, q = m.budget(), b.budget()
    print(p, q)
    kit.sheet("07_filter_hall.png", "Filter hall: the way in (30 x 20)", [("", m.render())], 2, notes=(
        "Through the plant's front door. The doorway at the top right leads to the valve hall.", "%d tiles reused. Nothing new but the pipe between the filters, which are the old hideout's domed vessels." % p[0]))
    kit.sheet("14_boiler_hall.png", "Boiler hall (22 x 27): the battle, and what comes after it", [
        ("1. You walk in. Low light, both boilers look dead", b.render()), ("2. After the battle: Boiler 2 is lit", boiler_hall(state="lit").render()),
        ("3. The last few seconds", boiler_hall(state="last", cast=LAST()).render())], 2, 3, notes=(
        "One map, three times. The light is only a change of palettes; the steam is Rock Climb's dust cloud in white; the rubble is the ruin's.",
        "The left basin feeds Boiler 1. The right one is dry, and there's a line of embers behind Boiler 2's bars if you look."))
    cell = lambda im: (lambda o: (o.paste(kit.meta("facility", 0x2F0), (0, 0)), [o.paste(kit.meta("facility", 0x2F0), (x, y)) for x in range(0, 112, 16) for y in range(0, 160, 16)], o.alpha_composite(im, (8, 8)), o)[-1])(Image.new("RGBA", (112, 160)))
    kit.sheet("22_big_boiler.png", "The new boiler: V1, then V2", [("V1", cell(art.big_boiler("cold"))), ("V2, cold", cell(art_depth.big_boiler("cold"))), ("V2, embers", cell(art_depth.big_boiler("banked"))),
                                                                  ("V2, lit", cell(art.hot(art_depth.big_boiler("lit"))))], 3, 4)
