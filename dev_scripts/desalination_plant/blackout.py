"""Inka City without power, and Frea in the cold store: from the Power Plant's bang until the Desalination Plant is settled.
Nothing here needs a new tile. The town keeps its map, only its window colours change. usage: blackout.py [--check]"""
import glob
import sys

import coast
import kit
from PIL import Image

CS = "cold_storage"
kit._pairs[CS] = kit.tsio.Pair("primary/building", "secondary/cold_storage")
TINT = {"day": (256, 256, 256), "night": (117, 117, 157), "indoors": (176, 184, 224)}   # night is the game's own TINT_NIGHT; indoors is the plan's


def lamps(sec):
    """the colours the game lights up after dark: {(palette, slot)}, from the tileset's .pla files. Slot 0 means the lamp colour is colour 0"""
    out = {}
    for f in glob.glob("data/tilesets/secondary/%s/palettes/*.pla" % sec):
        v = [int(x) for x in open(f).read().split("\n") if x.strip() and x[0] != "#"]
        out[int(f[-6:-4])] = [x for x in v if x], 0 in v
    return out


def tinted(c, t):
    return tuple(min(31, (v >> 3) * k >> 8) << 3 for v, k in zip(c, t))


class Light:
    """draws with the town's palettes as they are at some hour, with or without power"""

    def __init__(self, sec, hour, power):
        self.sec, self.hour, self.power = sec, hour, power

    def __enter__(self):
        self.p, self.old = kit.pair(self.sec), kit.pair(self.sec).pal
        lit, t = lamps(self.sec), TINT[self.hour]

        def pal(n):
            cols = [tuple(c) for c in self.old(n)]
            slots, alt = lit.get(n, ([], False))
            glow = cols[0] if alt else (248, 224, 120)
            out = []
            for i, c in enumerate(cols):
                if i in slots and self.power and self.hour == "night":
                    c = tuple(a + (b - a) // 2 for a, b in zip(c, glow))        # as TimeMixPalettes does it
                else:
                    c = tinted(c, (140, 140, 150)) if i in slots and not self.power else c
                    c = tinted(c, t)
                out.append(c)
            return out
        self.p.pal = pal
        kit._meta.clear()
        return self

    def __exit__(self, *a):
        del self.p.pal
        kit._meta.clear()


def tint(im, hour):
    """people go dark with the town"""
    if hour == "day":
        return im
    out = im.copy()
    p = out.load()
    for y in range(im.height):
        for x in range(im.width):
            if p[x, y][3]:
                p[x, y] = tinted(p[x, y][:3], TINT[hour]) + (255,)
    return out


# who is out: name, x, y, facing
USUAL = [("port_worker", 8, 15, "down"), ("port_worker", 38, 15, "down"), ("man_1", 19, 15, "down"), ("woman_4", 12, 14, "down"), ("school_kid_m", 22, 14, "down")]
DARK = [("port_worker", 8, 15, "up"), ("port_worker", 9, 15, "right"), ("man_1", 19, 15, "down"), ("woman_4", 12, 14, "left"), ("school_kid_m", 22, 14, "down"), ("gym_guy", 31, 14, "down")]


def town(hour, power, you=(24, 14)):
    with Light("tosa_port", hour, power), Light(coast.AP, hour, power):
        m = coast.inka(True)
        coast.blocked(m, False)
        for n, x, y, f in USUAL if power else DARK:
            m.who(tint(kit.person(n, f), hour), x, y)
        if you:
            m.who(tint(kit.person("brendan/walking", "down"), hour), *you, solid=False)
        m.im = m.im.copy()
    return m


# ------------------------------------------------------------------ the cold store
SW, SH = 22, 17
TOP = """218 214 214 214 214 214 214 214 214 214 214 214 214 214 214 214 214 214 214 214 214 219
216 21D 21F 21F 221 225 227 21D 21F 223 21D 21D 223 21F 225 227 221 21F 21F 21D 221 217
216 21E 220 220 222 226 228 21E 220 224 21E 21E 224 220 226 228 222 220 220 21E 222 217"""
BOX = """268 269 272 269 26A
26B 26C 26C 26C 26D
26E 273 271 26F 270"""                                              # a container side on: navy, then the same in green
GREEN = """23E 23F 248 23F 240
241 242 242 242 243
244 247 249 245 246"""
TEAM = [("avalugg", 7, 4, "right"), ("walrein", 14, 4, "left"), ("vanilluxe", 5, 9, "left"), ("pinguin", 16, 9, "right"), ("weavile", 5, 12, "left"), ("sneasel", 16, 12, "right")]


def mon(name, facing):
    """a Pokémon's walking picture: down, up, left; right is left turned round"""
    im = Image.open("graphics/pokemon/%s/overworld.png" % name)
    k = im.width // im.height
    n = {"down": 0, "up": k // 3 if k == 6 else 2, "left": 4 if k >= 6 else 2, "right": 4}[facing]
    out = kit.pokemon(name, n)
    return out.transpose(Image.FLIP_LEFT_RIGHT) if facing == "right" else out


def store(people=True, you=(10, 11), dark=True):
    m = kit.Room(SW, SH, CS, 0x200)
    m.rows(0, 0, TOP, True)
    for x in range(1, SW - 1):
        m.block(x, 3, 0x201, False)
    for y in range(3, SH - 1):
        m.block(0, y, 0x216, True), m.block(SW - 1, y, 0x217, True)
    m.rows(0, SH - 1, "21A " + "215 " * 9 + "212 212 " + "215 " * 9 + "21B", True)
    m.solid[SH - 1][10] = m.solid[SH - 1][11] = False
    m.rows(1, 4, BOX, True), m.rows(16, 4, GREEN, True)
    crate, fish, ice, drum = 0x27D, 0x285, 0x27F, 0x281
    for y, x0, r in ((4, 9, (fish,)), (5, 9, (crate,)), (4, 12, (fish,)), (5, 12, (crate,)),
                     (8, 1, (crate, fish, fish)), (9, 1, (fish, fish, ice)), (11, 1, (fish, crate, crate)), (12, 1, (fish, fish, fish)),
                     (8, 18, (fish, fish, crate)), (9, 18, (ice, fish, fish)), (11, 18, (crate, crate, fish)), (12, 18, (fish, fish, fish)),
                     (14, 1, (crate, crate)), (15, 1, (crate, drum)), (14, 19, (drum, crate)), (15, 19, (crate, crate))):
        for i, n in enumerate(r):
            m.block(x0 + i, y, n, True)
    for x, y in ((4, 8), (4, 9), (5, 8), (4, 11), (4, 12), (5, 11), (17, 8), (17, 9), (16, 8), (17, 11), (17, 12), (16, 11), (6, 5), (7, 5), (8, 5), (13, 5), (14, 5), (15, 5), (6, 4), (15, 4), (6, 10), (15, 10), (8, 13)):
        m.block(x, y, 0x20D, False)
    m.block(20, 3, 0x289, True)                                       # the console, off
    if people:
        for n, x, y, f in TEAM:
            m.who(mon(n, f), x, y)
        m.who(kit.person("frea", "down"), 10, 7)
        m.who(kit.person("port_worker", "up"), 7, 13), m.who(kit.person("port_worker", "left"), 14, 13)
        if you:
            m.who(kit.person("brendan/walking", "up"), *you, solid=False)
    if dark:
        m.im, m.people = tint(m.im, "indoors"), [(y, tint(a, "indoors"), x, z) for y, a, x, z in m.people]
    return m


def check():
    ok = True
    m = store(you=None)
    got = m.reach((10, SH - 1))
    land = {(x, y) for y in range(SH) for x in range(SW) if not m.solid[y][x]}
    near = lambda x, y: any(q in got for q in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
    folk = [(n, near(x, y)) for n, x, y, _ in TEAM] + [("frea", near(10, 7)), ("workers", near(7, 13) and near(14, 13))]
    print("cold store: floor nobody can reach", sorted(land - got), "; can be talked to:", folk)
    ok &= all(b for _, b in folk) and not land - got
    t = town("day", False, None)
    r = t.reach((23, 8))
    doors = {"cold store": (10, 14), "Centre": (14, 14), "Mart": (31, 22), "east road": (45, 14)}
    print("dark Inka, from the station: ", {k: v in r for k, v in doors.items()}, "; Gym door's square shut off:", (31, 14) not in r)
    ok &= all(v in r for v in doors.values()) and (31, 14) not in r
    a, b = coast.inka(True), town("day", False, None)
    same = all(a.solid[y][x] == b.solid[y][x] or (x, y) in {(p[1], p[2]) for p in DARK} or 40 <= x <= 43 and 12 <= y <= 17 for y in range(a.h) for x in range(a.w))
    print("nothing about the town's map changes but the people and the barriers:", same)
    print("cold store tiles (reused, new, palettes, blocks):", m.budget(), "; with border", (SW + 15) * (SH + 14))
    print("PASS" if ok and same else "FAIL")


def screens():
    import storyboard as sb
    day, dark, lit = town("day", False, None), town("night", False, (31, 15)), town("night", True, (17, 14))
    for m, f in ((dark, "up"),):
        m.people = [p for p in m.people if p[2] != 31 * 16 or p[0] != 15]
        m.who(tint(kit.person("brendan/walking", "up"), "night"), 31, 15, False)
    s = store(you=(10, 9))
    return [
        ("1. The Gym Guide, outside a shut Gym", sb.screen(dark, 31, 15, "Frea's not in! She's at the cold\nstore, with every Ice type she has.")),
        ("2. Frea, in the cold store", sb.screen(s, 10, 9, "Frea: No power, no fridges. So\nwe are the fridges.")),
        ("3. She noticed the road works", sb.screen(s, 10, 9, "Frea: That road east had no permit.\nI checked. Go and see why.")),
        ("4. Afterwards: the lights come back", sb.screen(lit, 17, 14, "Mo: Something was eating Inka's\npower. It's stopped. Look up!")),
    ]


if __name__ == "__main__":
    if "--check" in sys.argv:
        sys.exit(check())
    crop = lambda m: m.render().crop((3 * 16, 5 * 16, 43 * 16, 24 * 16))
    kit.sheet("18_inka_blackout.png", "Inka City, dark until the plant is settled", [
        ("An ordinary night, as the game draws it now", crop(town("night", True))), ("The same night in the blackout", crop(town("night", False))), ("The blackout by day: dead windows", crop(town("day", False)))], 2, notes=(
        "Same map, no new tiles. The windows stop lighting up at night, and by day their glass is dull. Frea's cold store is the blue roof on the left.",
        "The Gym Guide stands outside, in front of the Gym's door."))
    kit.sheet("19_cold_store.png", "The Inka Cold Distribution Centre (%d x %d)" % (SW, SH), [("In the blackout", store().render())], 3, notes=(
        "Frea and her team of six, one to a bay, keeping Tosa's food cold. All of it is the game's cold storage tileset.",))
    kit.sheet("20_inka_screens.png", "Inka City, screen by screen", screens(), 2, 2)
