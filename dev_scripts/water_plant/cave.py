"""Kantu Cave's four rooms, and the Melt Hall's puzzle step by step (docs/orchid/water_plant.md, W5). install_cave.py puts the three new rooms in the game from these drawings.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/cave.py [rooms] [first] [steps] [spring] [heater]"""
import os
import random
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
for d in (HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tiksi")):
    sys.path.append(d) if d != HERE else sys.path.insert(0, d)
import kit  # noqa: E402
import ice_gen3 as A  # noqa: E402
import ice_art as two  # noqa: E402
import melt_hall as M  # noqa: E402
import cavern  # noqa: E402
import frigo  # noqa: E402
from PIL import Image  # noqa: E402

kit.OUT = os.path.join(HERE, "mockups")
kit.PALS["courtney"] = "courtney"
CAVE, GLIDE = "cave", 0x38D
SKIN = dict(cavern.SKIN["ice"], door=(0x378, 0x378, 0x378), mat=(0x381,) * 3)


def ball():
    im = Image.open("graphics/object_events/pics/misc/ball_poke.png").convert("RGBA")
    im = im.crop((0, 0, 16, im.height))
    back = im.getpixel((0, 0))
    im.putdata([(0, 0, 0, 0) if c == back else c for c in im.get_flattened_data()])
    return im


BALL = ball()


def slots(rows):
    im = Image.new("RGBA", (16, len(rows)))
    for y, r in enumerate(rows):
        for x, v in enumerate(r):
            if v:
                im.putpixel((x, y), A.ICE[v] + (255,))
    return im


CURTAIN = A.curtain()
SPANS = (((7, 9), (6, 10), (5, 11), (4, 12), (3, 12), (2, 12), (1, 12), (1, 13), (1, 14), (2, 14), (2, 15), (1, 15), (0, 15), (0, 14), (1, 13), (2, 12)),
         ((11, 12), (5, 13), (4, 14), (3, 14), (2, 14), (2, 15), (2, 14), (2, 15), (1, 15), (0, 15), (0, 15), (0, 15), (1, 13), (3, 13), (5, 12), (7, 10)))


def stone(n, spans):
    """one of the cave's rocks without the floor round it"""
    im, o = kit.meta(CAVE, n).convert("RGBA"), Image.new("RGBA", (16, 16))
    for y, (a, b) in enumerate(spans):
        o.paste(im.crop((a, y, b + 1, y + 1)), (a, y))
    return o


ROCKS = [stone(n, s) for n, s in zip((0x37D, 0x37E), SPANS)]


def ground(h, seed=5, rough=True):
    """rock, floor and way out, by the cave's own rules"""
    R = random.Random(seed)
    open_ = h.floor | set().union(*h.pools.values(), set()) | h.ice | h.stream | h.rocks | {(a + i, b) for a, b in h.heaters.values() for i in (0, 1)}
    rows = "\n".join("".join("." if (x, y) in open_ else "#" for x in range(h.w)) for y in range(h.h))
    r = cavern.Room(rows, SKIN, seed)
    ids, _ = r.cells()
    m = kit.Room(h.w, h.h, CAVE, 0x381)
    for y in range(h.h):
        for x in range(h.w):
            n = ids[y][x]
            if rough and (x, y) in h.floor and R.random() < .22:
                n = 0x385
            m.block(x, y, n, (x, y) not in open_)
    return m, open_


def pool(m, cells, rocks, on, seed=1):
    """a pool, warm or frozen"""
    R = random.Random(seed)
    for x, y in sorted(cells):
        if on:
            sides = tuple((x + i, y + j) not in cells for i, j in ((0, -1), (1, 0), (0, 1), (-1, 0)))
            m.art(A.water(*sides), x * 16, y * 16, ("water",) + sides)
        else:
            m.block(x, y, GLIDE)
        m.solid[y][x] = on
        if (x, y) in rocks:
            k = (x * 3 + y) % 2
            m.art(ROCKS[k], x * 16, y * 16, ("stone", k, on))
            m.solid[y][x] = True
        elif on and R.random() < .1:
            k = R.randrange(3)
            m.art(A.steam(k), x * 16, y * 16, ("steam", k), top=True)


def heater(m, x, y, on):
    if on:
        m.art(A.puddle(1), x * 16, (y + 1) * 16 - 3, ("puddle", 1))
    m.art(A.heater(on), x * 16, y * 16 - 24, ("heater", on))
    m.solid[y][x] = m.solid[y][x + 1] = True


def paint(h, off=0, you=None, facing="up", seed=5, puddles=()):
    m, _ = ground(h, seed)
    R = random.Random(seed)
    for k, c in h.pools.items():
        pool(m, c, h.rocks, not off >> k & 1, seed + k)
    if h.ice:
        pool(m, h.ice, h.rocks, False)
    if h.stream:
        pool(m, h.stream, set(), off != h.all, seed + 9)
    for p, k in puddles:
        m.art(A.puddle(k), p[0] * 16, p[1] * 16, ("puddle", k))
    for k, (x, y) in h.curtains.items():
        if off >> k & 1:
            m.art(CURTAIN, x * 16, y * 16 - 16, ("curtain",))
            m.solid[y][x] = True
    for k, (x, y) in h.heaters.items():
        heater(m, x, y, not off >> k & 1)
    for x, y in h.items:
        m.who(BALL, x, y)
    x, y = h.door
    m.art(A.gap(), x * 16 - 16, y * 16 - 16, ("gap",))
    for n, x, y, f in h.people:
        m.who(kit.person(n, f), x, y)
    if you:
        m.who(kit.person("brendan/walking", facing), *you, solid=False)
    return m


def first_room(changed):
    g, s, sec = kit.grid("KantuCave")
    m = kit.Room(len(g[0]), len(g), sec, 0x381)
    for y, r in enumerate(g):
        for x, n in enumerate(r):
            m.block(x, y, n, s[y][x])
    if changed:
        cx = len(g[0]) // 2
        top = next(y for y in range(len(g)) if not s[y][cx])            # the first floor below the back wall
        for y in range(top, len(g) - 2):
            m.art(A.cable("v"), (cx + 1) * 16, y * 16, ("cable",))
        m.art(A.gap(), cx * 16 - 16, (top - 2) * 16, ("gap",))
        m.art(A.puddle(1), (cx - 3) * 16, (top + 1) * 16, ("puddle", 1)), m.art(A.puddle(0), (cx + 3) * 16, (top + 9) * 16, ("puddle", 0))
        m.who(kit.person("brendan/walking", "up"), cx, top + 1, False)
    return m


BASE = "changu_base"                                                    # Torrent's hideout under Changu Airport: its machines, already redrawn like vanilla's
# the owner on sheet 4: "a normal cave opening not that weird arch. no need for the wire either, but some generic machinery and tech in here might be good"
# every piece whole, as it stands in the hideout (ChanguAirport_HiddenBase): the owner on V2, "cleanup the cut inhalf machines"
MACHINES = [((12, 2), ((0x228, 0x229), (0x238, 0x239))),                # a water tank with its pump, right of the opening
            ((5, 2), ((0x26C, 0x279, 0x26B), (0x274, 0x2C8, 0x2C4))),   # a bank of three cabinets, two squares tall, along the back wall
            ((2, 6), ((0x247, 0x248),)),                                # drums: one square each
            ((14, 5), ((0x241, 0x242), (0x249, 0x24A)))]                # crates stacked on two pallets


def ice_hole(n):
    """vanilla's own hole in the cave wall (0x2FE over the door, 0x306), in the ice's palette, colour for colour"""
    P = kit.pair(CAVE)
    a, b = [tuple(c)[:3] for c in P.pal(10)], [tuple(c)[:3] for c in P.pal(11)]
    return kit.recolour(kit.meta(CAVE, n), dict(zip(a[:8], b[:8])))


def off_the_floor(n):
    """a hideout machine without the hideout's floor: the floor is its bottom layer, so only the top one is drawn"""
    im = Image.new("RGBA", (16, 16))
    P, top = kit.pair(BASE), kit.pair(BASE).meta(n)[4:]
    for i, entry in enumerate(top):
        P.render_entry(im, entry, i % 2 * 8, i // 2 * 8, True)
    return im


def shadow(im, layer, reach=2):
    """the machines shade the ice to their right and below, two steps down the ice's own ramp: one is lost in the ice's speckle"""
    ice = [tuple(c)[:3] for c in kit.pair(CAVE).pal(11)][1:8]
    darker = dict(zip(ice, ice[2:] + [ice[-1]] * 2))
    a, p = layer.load(), im.load()
    for y in range(im.height):
        for x in range(im.width):
            if not a[x, y][3] and any(0 <= x - d < im.width and 0 <= y - d < im.height and a[x - d, y - d][3] for d in range(1, reach + 1)):
                p[x, y] = darker.get(p[x, y][:3], p[x, y][:3]) + (255,)


def first_room_v2():
    """from stage 5: an ordinary opening where the back wall has melted, and Torrent's machines in the room"""
    g, s, sec = kit.grid("KantuCave")
    m = kit.Room(len(g[0]), len(g), sec, 0x381)
    for y, r in enumerate(g):
        for x, n in enumerate(r):
            m.block(x, y, n, s[y][x])
    cx = len(g[0]) // 2
    m.art(ice_hole(0x2FE), cx * 16, 0, ("hole", 0)), m.art(ice_hole(0x306), cx * 16, 16, ("hole", 1))
    layer = Image.new("RGBA", m.im.size)
    for (x0, y0), rows in MACHINES:
        for j, row in enumerate(rows):
            for i, n in enumerate(row):
                layer.alpha_composite(off_the_floor(n), ((x0 + i) * 16, (y0 + j) * 16))
                m.count(BASE, n)
                m.solid[y0 + j][x0 + i] = True
    shadow(m.im, layer)
    m.im.alpha_composite(layer)
    m.art(A.puddle(1), (cx + 1) * 16, 3 * 16, ("puddle", 1)), m.art(A.puddle(0), (cx + 3) * 16, 11 * 16, ("puddle", 0))   # meltwater by the opening
    m.who(kit.person("brendan/walking", "up"), cx, 2, False)
    return m


class Spring(M.Hall):
    """where the river starts. One way in, along a shelf of ice over the water"""

    def __init__(s):
        s.w, s.h, s.all = 23, 26, 1
        s.floor, s.pools, s.rocks, s.curtains, s.heaters, s.stream, s.ice = set(), {}, set(), {}, {}, set(), set()
        whole = {(x, y) for x in range(8, 15) for y in range(9, 14)} | {(x, y) for x in range(10, 13) for y in range(14, 20)} | {(x, y) for x in range(7, 16) for y in range(20, 23)}
        # the flood: the lake has taken the shelf's corners, half the way across, and the edge of the way in
        shelf = whole - {(8, 9), (8, 12), (8, 13), (9, 13), (13, 13), (14, 13), (14, 12), (12, 14), (12, 15), (12, 16), (10, 18), (10, 19), (7, 20), (8, 20), (9, 20), (14, 20), (15, 20), (7, 21), (15, 21)}
        lake = {(x, y) for x in range(4, 19) for y in range(6, 20)} - {(4, 6), (18, 6), (4, 19), (18, 19), (5, 19), (17, 19), (4, 18), (18, 18)} | whole
        s.heaters = {0: (13, 9)}
        s.floor, s.pools = shelf - {(13, 9), (14, 9)}, {0: lake - shelf}
        s.rocks = {(5, 9), (17, 14), (6, 16)}
        s.mat = s.start = (11, 22)
        s.goal, s.door, s.items, s.people = (11, 10), None, [], []


RAMP = ((0, (20, 12, 32)), (90, (64, 24, 56)), (125, (96, 32, 56)), (185, (144, 56, 64)), (225, (224, 112, 72)), (255, (255, 208, 144)))


def red(c, k=1.0):
    """what the palette function would do to a colour: the dark goes to plum, the ice to crimson, the brightest ice to orange. k: how much"""
    v = (c[0] * 3 + c[1] * 4 + c[2]) / 8
    for (a, p), (b, q) in zip(RAMP, RAMP[1:]):
        if v <= b:
            f = (v - a) / (b - a)
            return tuple(int((p[i] + (q[i] - p[i]) * f) * k + c[i] * (1 - k)) for i in range(3))
    return RAMP[-1][1]


def tint(im, k=1.0):
    im = im.copy()
    im.putdata([red(c[:3], k) + (c[3],) if c[3] else c for c in im.get_flattened_data()])
    return im


def spring(on, scene=True, tinted=True):
    """tinted: red, as the room's light makes it. install_cave.py draws it untinted, and the game does the light"""
    h = Spring()
    m, _ = ground(h, 8, rough=False)
    pool(m, h.pools[0], h.rocks, on, 12)
    m.art(A.fall(on), 10 * 16, 4 * 16 - 8, ("fall", on))
    for x in (6, 15):
        m.art(A.fall(on, 2), x * 16, 4 * 16 - 8, ("fall", on, 2))
    for x, k in ((8, 0), (13, 1)):
        m.art(A.crack(k), x * 16 + 8, 4 * 16, ("crack", k)) if on else None
    if on:
        for x, y, k in ((9, 11, 1), (11, 17, 0), (9, 22, 1)):
            m.art(A.puddle(k), x * 16, y * 16, ("puddle", k))
        m.art(A.puddle(1), 13 * 16, 10 * 16 - 3, ("puddle", 1))
        if tinted:
            m.im, m.topim = tint(m.im), tint(m.topim)
    m.art(A.heater(on), 13 * 16, 9 * 16 - 24, ("heater", on))                                                # it has a palette of its own, so it stays as bright as it is
    if scene:
        for n, f, x, y in (("courtney", "up" if on else "down", 11, 10), ("brendan/walking", "up", 11, 13 if on else 12)):
            a = kit.person(n, f)
            m.who(tint(a, .45) if on else a, x, y)
    return m, m.render()


PUDDLES = {"G": (((7, 14), 0), ((11, 15), 1), ((10, 25), 0), ((12, 6), 0)), "H": (((5, 10), 0), ((3, 19), 1), ((17, 19), 0), ((17, 28), 1), ((29, 10), 1), ((28, 19), 0), ((4, 27), 0), ((17, 10), 1))}


def note(m):
    """tiles: reused + new, palettes"""
    b = m.budget()
    return "%d tiles from the game, %d new" % b[:2]


if __name__ == "__main__":
    which = sys.argv[1:] or ["rooms", "steps", "spring", "heater"]
    G, H = M.Galleries(M.GALLERY), M.Hall()
    for h in (G, H):                                                    # never draw a room that hasn't been proved
        r = h.prove()
        assert r["win"] and r["out"] and not r["early"] and r["item"]
    if "heater" in which:
        cells = []
        for t, f in (("V1, on", two.heater_one(True)), ("V2, on", two.heater(True)), ("V3, on", A.heater(True)), ("V3, off", A.heater(False))):
            m = kit.Room(5, 4, CAVE, 0x381)
            if "V3" in t and "on" in t:
                m.art(A.puddle(1), 32, 45, ("p",))
            m.art(f, 32, 48 - f.height, ("h",))
            m.who(kit.person("brendan/walking", "right"), 1, 3)
            cells.append((t, m.render()))
        m = kit.Room(9, 4, CAVE, 0x381)
        pool(m, {(x, y) for x in range(1, 4) for y in range(1, 3)}, {(2, 2)}, True, 3)
        pool(m, {(x, y) for x in range(5, 8) for y in range(1, 3)}, {(6, 2)}, False)
        cells.append(("A pool, warm and frozen", m.render()))
        m = kit.Room(6, 4, CAVE, 0x381)
        m.art(A.puddle(0), 16, 32, ("p",)), m.art(A.puddle(1), 48, 32, ("q",))
        cells.append(("Puddles", m.render()))
        kit.sheet("08_new_cave_pieces.png", "The cave's new pieces", cells, 4, 4)
    if "rooms" in which:
        m1, m2 = paint(G, 0, G.start, puddles=PUDDLES["G"]), paint(H, 0, H.start, puddles=PUDDLES["H"])
        print("Galleries:", note(m1)), print("Melt Hall:", note(m2))
        kit.sheet("04_cave_first_room.png", "Kantu Cave, the first room", [("As it is now", first_room(False).render()), ("From stage 5: a gap melted in the back wall, with a cable running through it", first_room(True).render())], 2, 2)
        kit.sheet("05_cave_galleries.png", "The Galleries", [("The heater is on: the second pool is too hot to swim in", m1.render()), ("The heater is off: the pool is ice, and icicles have closed the alcove", paint(G, 1, (13, 15), "up", puddles=()).render())], 2, 2, (
            "This room teaches the rule. One heater does two things, and you can always start it again.",))
        kit.sheet("06_cave_melt_hall.png", "The Melt Hall", [("All four heaters on, as you walk in", m2.render()), ("All four off: every pool is ice, every curtain is down, and the warm stream by the way out has frozen", paint(H, 15, H.goal, "up").render())], 2, 2, (
            "Each heater keeps one pool warm and one curtain open. Shut it and the pool freezes, but the curtain closes.",))
    if "first" in which:
        kit.sheet("04_cave_first_room_v2.png", "Kantu Cave, the first room: V2", [("As it is now", first_room(False).render()), ("From stage 5: an ordinary opening in the back wall, and Torrent's machines", first_room_v2().render())], 2, 2, (
            "The opening is vanilla's own hole in the cave wall, in the ice's colours. The machines are the Torrent hideout's, already redrawn like vanilla's.",))
    if "steps" in which:
        r, off, cells, n = H.prove(), 0, [("Start: all four on", paint(H, 0, H.start).render())], 0
        for (at, o), k in r["path"]:
            if k is not None:
                n += 1
                cells.append(("%d. %s heater %s" % (n, "Shut" if o >> k & 1 else "Start", "ABCD"[k]), paint(H, o, at).render()))
        from PIL import ImageDraw
        out = []
        for t, im in cells:
            d = ImageDraw.Draw(im)
            for k, (x, y) in H.heaters.items():
                d.rectangle((x * 16 + 34, y * 16 - 14, x * 16 + 47, y * 16 + 1), fill=(24, 26, 34)), d.text((x * 16 + 36, y * 16 - 16), "ABCD"[k], fill=(255, 222, 120), font=kit.font(15))
            out.append((t, im))
        kit.sheet("07_melt_hall_steps.png", "The Melt Hall, step by step: the shortest answer", out, 1, 3, (
            "Eight switches. Every position that can be reached (%s)" % format(r["states"], ",") + " can still be solved, and the way out can always be reached.",))
    if "spring" in which:
        a, b = spring(True), spring(False)
        print("Spring:", note(a[0]))
        kit.sheet("09_spring_red_and_blue.png", "The Spring: Courtney's room", [("Before: lit by the last heater", a[1]), ("After: the heater is off, and the river's head has frozen", b[1])], 2, 2)
