"""Pinestamp Town map mockups, drawn cell by cell from the installed tilesets, so an approved one can be written as a map.bin as it is.
usage: .venv/bin/python -B dev_scripts/pinestamp_tileset/town_layouts.py   -> mockups/v3_*.png and the checks, touches no map
       ... town_layouts.py --install   -> writes the normal day of layout B, the one picked, over PinestampTown's map.bin
       ... town_layouts.py --market    -> prints the script lines that set up the stalls on market day

Rules checked here:
  - a piece stands on the ground it was made for (grass or plain sand), and on nothing else
  - EDGE rows along the north and south borders hold only General's blocks: from Routes 307 and 308 they are drawn with Tosa Port's set
  - the first SEAM columns hold only General's blocks, the Centre, the Mart and log houses, the pieces the allotments share
  - every door, counter and exit can be walked to"""
import json, sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from core import *  # noqa: F401,F403
import sheet as Z

KIT = json.load(open(os.path.join(HERE, "kit.json")))
OUT = os.path.join(HERE, "mockups")
G, S = 0x001, 0x121
EDGE, SEAM, STRIDE = 6, 8, 2
FREE, BLOCK = (0, 3), (1, 0)
# the Centre and the Mart as they stood in the first map, as map.bin cells
BIG = {"Pokemon Centre": ['324c 3250 3252 3253 3254', '3655 3658 3659 365a 365b', '365c 365d 366a 3686 3687', '343a 343b 343f 3440 3441', '3442 3526 068f 3527 3449'],
       "Mart": ['304a 304b 3050 3051 3052', '3453 3458 3459 345a 345b', '345c 3460 3461 3462 3463', '347e 347f 349d 349e 34c5', '34cd 34d7 06cc 34dd 34de']}
BIG = {k: [[(c & 1023, c >> 10 & 3, c >> 12) for c in (int(v, 16) for v in r.split())] for r in rows] for k, rows in BIG.items()}


class Town:
    def __init__(self, rel, trees, sand):
        self.rel, self.h, self.w = rel, len(trees) * 2, len(trees[0]) * 2
        self.notes, self.people, self.goals, self.used = [], [], [], {}
        self.g = {(x, y): (G,) + FREE for x in range(self.w) for y in range(self.h)}
        on = {(x, y) for x0, y0, x1, y1 in sand for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}
        inside = lambda x, y: (x, y) in on or not (0 <= x < self.w and 0 <= y < self.h)          # noqa: E731
        for x, y in on:
            n, s, e, w = inside(x, y - 1), inside(x, y + 1), inside(x + 1, y), inside(x - 1, y)
            self.g[x, y] = (S + (0 if n and s else -8 if not n else 8) + (0 if e and w else -1 if not w else 1),) + FREE
        assert all(len(r) * 2 == self.w for r in trees), [len(r) for r in trees]
        T = {(2 * i, 2 * j) for j, r in enumerate(trees) for i, c in enumerate(r) if c == "T"}
        for x, y in sorted(T):
            for i in (0, 1):
                self.lay(x + i, y, (0x1d4 + i,) + BLOCK, "tree")
                self.lay(x + i, y + 1, ((0x1e4 if (x, y + 2) in T or y + 2 == self.h else 0x1dc) + i,) + BLOCK, "tree")
                if y and (x, y - 2) not in T:
                    self.lay(x + i, y - 1, (0x1ce + i,) + FREE, "tree top")

    def lay(self, x, y, c, who, want=(G,)):
        if (x, y) not in self.g:
            return self.notes.append("%s is off the map at %d,%d" % (who, x, y))
        if (x, y) in self.used or self.g[x, y][0] not in want:
            self.notes.append("%s at %d,%d lands on %s" % (who, x, y, self.used.get((x, y), hex(self.g[x, y][0]))))
        self.g[x, y] = c; self.used[x, y] = who

    def piece(self, name, x, y, vendor=None):
        rows = KIT[self.rel]["prefabs"][name]; want = (S,) if name.endswith("sand") else (0x120,) if name.endswith("left") else (0x122,) if name.endswith("right") else (G,)
        for j, r in enumerate(rows):
            for i, c in enumerate(r):
                m, a, b = c.split("/"); m = int(m, 16)
                if m < 512:
                    continue
                self.lay(x + i, y + j, (m, int(a), int(b)), name, (0x120, 0x122, G) if "over a path" in name else want)
        w, h = len(rows[0]), len(rows)
        if name.startswith("Log house"):
            self.goals.append((x + (2 if w == 5 else 1), y + h, name + " door"))
        elif name.startswith("Stall: ") or "cart" in name or "mat" in name:
            self.goals.append((x + w // 2, y + h, name + " counter"))
        if vendor:
            self.people.append((vendor, x + 1, y + 2))

    def big(self, name, x, y):
        for j, r in enumerate(BIG[name]):
            for i, c in enumerate(r):
                self.lay(x + i, y + j, c, name)
        self.goals.append((x + 2, y + 5, name + " door"))

    def line(self, poles, y):
        """a power line on grass, any span of 7 or more, across the road at x 16 and 17"""
        run = [[tuple(int(v, 0) for v in c.split("/")) for c in r] for r in KIT[self.rel]["prefabs"]["Power line, 8 cells"]]
        for n, (x, kind) in enumerate(poles):
            self.piece("Power pole, " + kind, x, y)
            if n + 1 == len(poles):
                break
            for c in range(x + 1, poles[n + 1][0]):
                k = min(c - x, 4) if c - x < 4 else max(8 - (poles[n + 1][0] - c), 4)
                if c in (16, 17):
                    assert k == 4, "the line sags over the road"
                    self.piece("Wires, path edge " + ("left" if c == 16 else "right"), c, y)
                else:
                    for j in (0, 1):
                        self.lay(c, y + j, run[j][k], "power line")

    def dots(self, m, cells, solid=False):
        for x, y in cells:
            self.lay(x, y, (m,) + (BLOCK if solid else FREE), "flowers" if not solid else "hedge")

    def check(self, seam=True):
        bad = list(self.notes)
        shared = {int(c.split("/")[0], 16) for n, r in KIT["pinestamp_allotments"]["prefabs"].items() if n in KIT["pinestamp"]["prefabs"] for row in r for c in row}
        shared |= {c[0] for b in BIG.values() for r in b for c in r}
        for (x, y), (m, _, _) in self.g.items():
            if m >= 512 and (y < EDGE or y >= self.h - EDGE):
                bad.append("%s at %d,%d shows from a route" % (self.used.get((x, y)), x, y))
            if m >= 512 and x < SEAM and m not in shared:
                bad.append("%s at %d,%d is in the allotments seam" % (self.used.get((x, y)), x, y))
        folk = {(x, y) for _, x, y in self.people}
        for x, y in folk:
            if self.g[x, y][1] and not any(self.used.get((x, y), "").startswith(k) for k in ("Stall",)):
                bad.append("someone stands in a wall at %d,%d" % (x, y))
        seen, todo = {(16, 0)}, [(16, 0)]
        while todo:
            x, y = todo.pop()
            for c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if c in self.g and c not in seen and not self.g[c][1] and c not in folk:
                    seen.add(c); todo.append(c)
        for x, y, n in self.goals + [(16, self.h - 1, "south road")] + [(0, self.road, "west road")] * (self.road is not None):
            if (x, y) not in seen and (x, y) not in folk:
                bad.append("cannot reach the %s at %d,%d" % (n, x, y))
        return bad

    def draw(self):
        pair = tsio.Pair("primary/general", "secondary/" + self.rel)
        im = Z.Image.new("RGB", (self.w * 16, self.h * 16)); top = Z.Image.new("RGBA", im.size)
        for (x, y), (m, _, _) in self.g.items():
            pair.render_meta(im, m, x * 16, y * 16)
            if pair.attr(m) >> 12 == 0:                                       # NORMAL: the top layer covers people
                for i, e in enumerate(pair.meta(m)[4:]):
                    t, cols = pair.tile(e & 1023), pair.pal(e >> 12)
                    for b in range(8):
                        for a in range(8):
                            c = t[7 - b if e >> 11 & 1 else b][7 - a if e >> 10 & 1 else a]
                            if c:
                                top.putpixel((x * 16 + i % 2 * 8 + a, y * 16 + i // 2 * 8 + b), cols[c] + (255,))
        for w, x, y in sorted(self.people, key=lambda p: p[2]):
            Z.npc(im, w, x, y)
        im.paste(top, (0, 0), top)
        return im


VEND = {"Harvest vegetables": "woman_1.png", "Bakery": "cook.png", "Honey and jam": "expert_f.png", "Satay grill": "chef.png", "Flowers": "lass.png",
        "Coconut and sugarcane": "fat_man.png", "Festival masks": "maniac.png", "Candyfloss": "girl_1.png", "Goldeen scooping": "man_3.png", "Ring toss and prizes": "gentleman.png"}


def stalls(t, names, spots, kind=""):
    for n, (x, y) in zip(names, spots):
        t.piece("Stall: " + n + kind if n != "packed" else "Stall, packed up" + kind, x, y, VEND.get(n))


# =================================================================== A: the approved festival scene, made to fit the rules
def town_a(day):
    trees = ["TTTTTTT...TTTTTT", "TTTTTTT...TTTTTT", "TTTTT.......TTTT", "TT...........T.T", "TT...........T.T", "TT............TT",
             "T..............T", "TT............TT", "T..............T", "TT............TT", "T..............T", "T..............T",
             "..............TT", "..............TT", "TTTT..........TT", "TTTT.T.....T..TT", "TTTTTTT...TTTTTT", "TTTTTTT...TTTTTT"]
    t = Town("pinestamp_festival" if day == "festival" else "pinestamp", trees,
             [(16, 0, 17, 35), (4, 11, 27, 18), (0, 24, 26, 25)])
    t.road = 24
    t.piece("Log house, 5 wide", 5, 7), t.piece("Log house, 5 wide", 20, 6), t.piece("Log house, 4 wide", 12, 20)
    t.big("Pokemon Centre", 6, 19), t.big("Mart", 20, 19)
    t.lay(14, 5, (3,) + BLOCK, "town sign")
    t.dots(4, [(4, 22), (5, 22), (4, 23), (11, 22), (11, 23), (25, 22), (10, 9), (11, 9), (18, 29), (19, 29)])
    t.line([(9, "plain"), (21, "transformer"), (27, "lamp")], 26)
    spots = [(10, 12), (13, 12), (18, 12), (21, 12), (24, 12)]
    t.piece("Lanterns, 11 cells, sand", 13, 16)
    if day == "normal":
        stalls(t, ["packed"] * 4, spots[:4], ", sand")
        t.people += [("woman_1.png", 19, 17), ("camper.png", 6, 14), ("hiker.png", 18, 28)]
    elif day == "market":
        stalls(t, ["Harvest vegetables", "Bakery", "Honey and jam", "Satay grill"], spots, ", sand")
        t.piece("Kueh cart, sand", 8, 13), t.piece("Allotment surplus mat, sand", 24, 14)
        t.people += [("boy_1.png", 11, 17), ("beauty.png", 15, 16), ("gentleman.png", 22, 17), ("expert_m.png", 25, 13)]
    else:
        stalls(t, ["Harvest vegetables", "Satay grill", "Festival masks", "Candyfloss", "Coconut and sugarcane"], spots, ", sand")
        t.piece("Shaved ice cart", 12, 8), t.piece("Kueh cart, sand", 8, 13)
        t.people += [("lass.png", 12, 17), ("hiker.png", 15, 16), ("gentleman.png", 19, 17), ("little_boy.png", 22, 16), ("boy_1.png", 13, 11), ("expert_m.png", 9, 17), ("beauty.png", 25, 17)]
    if day == "festival":
        gate(t, 15, 6)
    t.piece("Bench, front", 12, 28)
    return t


def gate(t, x, y):
    t.piece("Harvest gate, over a path 2 wide", x, y)


# =================================================================== B: a village green
def town_b(day, farm=False):
    """farm: open the lower road at the west edge, for when the allotments map exists"""
    trees = ["TTTTTTT...TTTTTTTTTTT", "TTTTTTT...TTTTTTTTTTT", "TTTTTT....T..T.TTTTTT", "TTTT............TTTTT", "TTTT............TTTTT", "TTT..............TTTT",
             "TT...............T.TT", "T................T..T", "T....T.............TT", "T....TT...........T.T", "TT..................T", "T...........T.......T",
             "T...................T", ".....................", ".....................", "TTTT..............TTT", "TTTT.TT....T.T...TTTT", "TTTTTTT...TTTTTTTTTTT", "TTTTTTT...TTTTTTTTTTT"]
    if not farm:
        trees[13:15] = ["T" + r[1:] for r in trees[13:15]]
    t = Town("pinestamp_festival" if day == "festival" else "pinestamp", trees,
             [(16, 0, 17, 37), (16, 11, 33, 12), (32, 11, 33, 27), (0 if farm else 2, 26, 39, 27)])
    t.road = 26 if farm else None
    t.piece("Log house, 4 wide", 20, 7), t.piece("Log house, 5 wide", 27, 7), t.piece("Log house, 4 wide", 10, 9), t.piece("Log house, 5 wide", 4, 13)
    t.big("Pokemon Centre", 9, 21), t.big("Mart", 35, 21)
    t.lay(14, 5, (3,) + BLOCK, "town sign")
    t.dots(4, [(8, 24), (8, 25), (14, 24), (14, 25), (7, 25), (9, 12), (14, 12), (4, 18), (8, 18), (18, 31), (19, 31), (19, 13), (30, 13)])
    t.line([(9, "plain"), (21, "transformer"), (33, "lamp")], 28)
    back, front = [(19, 14), (22, 14), (25, 14), (28, 14)], [(19, 21), (28, 21)]
    if day == "normal":
        stalls(t, ["packed"] * 4, back)
        t.piece("Lanterns, 11 cells", 19, 18), t.piece("Bench, front", 20, 22), t.piece("Bench, front", 27, 22)
        t.people += [("woman_1.png", 23, 20), ("camper.png", 9, 17), ("hiker.png", 15, 30), ("expert_m.png", 24, 10), ("little_boy.png", 34, 18)]
    elif day == "market":
        stalls(t, ["Harvest vegetables", "Bakery", "Honey and jam", "Flowers"], back), stalls(t, ["Satay grill", "Coconut and sugarcane"], front)
        t.piece("Lanterns, 11 cells", 19, 18)
        t.piece("Kueh cart", 22, 22), t.piece("Shaved ice cart", 26, 22)
        if farm:
            t.piece("Allotment surplus mat", 24, 9)
        t.people += [("hawker_f.png", 22, 23), ("girl_1.png", 26, 23), ("boy_1.png", 21, 19), ("beauty.png", 27, 18), ("gentleman.png", 28, 19)]
    else:
        stalls(t, ["Goldeen scooping", "Candyfloss", "Festival masks", "Ring toss and prizes"], back), stalls(t, ["Satay grill", "Coconut and sugarcane"], front)
        t.piece("Bunting, 11 cells", 19, 18)
        t.piece("Kueh cart", 22, 22), t.piece("Shaved ice cart", 26, 22)
        gate(t, 15, 6)
        t.people += [("little_boy.png", 20, 19), ("lass.png", 23, 18), ("beauty.png", 28, 19), ("boy_1.png", 23, 25), ("hiker.png", 17, 20), ("expert_m.png", 23, 11), ("gentleman.png", 30, 20)]
    return t


def install():
    """the normal day of layout B, written as the real map. Doors, signs and people are in the map's own files"""
    import struct
    t = town_b("normal", farm=True); bad = t.check()                        # the west road leads to the allotments
    assert not bad, bad
    open(os.path.join(ROOT, "data/layouts/PinestampTown/map.bin"), "wb").write(
        b"".join(struct.pack("<H", m | c << 10 | e << 12) for m, c, e in (t.g[x, y] for y in range(t.h) for x in range(t.w))))
    print("PinestampTown", t.w, "x", t.h)


def market():
    """the cells market day changes, as the setmetatile lines of PinestampTown_EventScript_SetUpMarket"""
    a, b = town_b("normal", farm=True), town_b("market", farm=True)
    for y in range(a.h):
        for x in range(a.w):
            if a.g[x, y][:2] != b.g[x, y][:2]:
                print("    setmetatile(%d, %d, 0x%03X, %s)" % (x, y, b.g[x, y][0], "TRUE" if b.g[x, y][1] else "FALSE"))


if __name__ == "__main__":
    if "--install" in sys.argv:
        sys.exit(install())
    if "--market" in sys.argv:
        sys.exit(market())
    for k, f, title, sub in (("a", town_a, "Layout A: market square on the road", "The approved festival scene, kept together. 32 x 36, eight rows taller than today"),
                             ("b", town_b, "Layout B: village green", "Stalls on a green with lanes round it, and a fourth log house for the bakery. 42 x 38")):
        ims = []
        for day, cap in (("normal", "Normal day"), ("market", "Market day"), ("festival", "Harvest festival")):
            t = f(day); bad = t.check()
            print(k, day, "people", len(t.people), "problems", len(bad)); [print("   ", b) for b in bad[:14]]
            ims.append((cap, t.draw()))
        Z.board(os.path.join(OUT, "v3_%s_1_normal_day.png" % k), title, sub, ims[:1], 2, 1500)
        Z.board(os.path.join(OUT, "v3_%s_2_market_day.png" % k), title, sub, ims[1:2], 2, 1500)
        Z.board(os.path.join(OUT, "v3_%s_3_festival.png" % k), title, sub, ims[2:], 2, 1500)
