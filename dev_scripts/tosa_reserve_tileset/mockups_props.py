"""Mockup sheets for the nature reserve props (props.py) on real reserve ground. Nothing is installed.

usage: .venv/bin/python dev_scripts/tosa_reserve_tileset/mockups_props.py   -> mockups/*.png, and a tile / palette report
"""
import os, sys
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import props as P  # noqa: E402
import tsio  # noqa: E402

OUT = os.path.join(P.HERE, "mockups")
PAIR = tsio.Pair("primary/general", "secondary/tosa_reserve")
OWN = PAIR.pal(10)[1:11] + P.FORTREE                         # palette 10 as round 1 filled its five spare slots
assert len(OWN) == 15
PALS = {n: set(PAIR.pal(n)[1:]) for n in range(13)}
PALS[10] = set(OWN)
BG, FG, DIM, GOLD = (32, 32, 44), (232, 232, 232), (160, 160, 176), (248, 216, 120)
TILES, BAD = {}, []
g, RL, RR, RW, RD = 0x001, 0x190, 0x192, 0x170, 0x171


def font(n):
    return ImageFont.load_default(size=n)


def sprite(name, frame=0, flip=False):
    im = Image.open(os.path.join(P.ROOT, "graphics/object_events/pics/people", name))
    f = im.crop((frame * 16, 0, frame * 16 + 16, 32)); f = f.transpose(Image.FLIP_LEFT_RIGHT) if flip else f
    bg = im.getpalette()[:3]
    out = Image.new("RGBA", (16, 32)); rgb = f.convert("RGB")
    for y in range(32):
        for x in range(16):
            if f.getpixel((x, y)) != 0:
                out.putpixel((x, y), rgb.getpixel((x, y)) + (255,))
    return out


class Scene:
    def __init__(self, rows):
        self.g, self.banked = rows, set()
        self.im = Image.new("RGB", (16 * len(rows[0]), 16 * len(rows)))
        for y, r in enumerate(rows):
            for x, m in enumerate(r):
                PAIR.render_meta(self.im, m, x * 16, y * 16)

    def put(self, name, a, x, y):
        """a's top left pixel at x, y (multiples of 8, so tiles line up). Records its 8x8 tiles and any palette clash"""
        assert x % 8 == 0 and y % 8 == 0
        for ty in range(0, a.h, 8):
            for tx in range(0, a.w, 8):
                t = a.crop(tx, ty, 8, 8).px
                cols = {c for r in t for c in r if c}
                if not cols:
                    continue
                if not any(cols <= p for p in PALS.values()):
                    BAD.append((name, tx, ty, "palette", [c for c in cols if c not in PALS[2]]))
                cx, cy = (x + tx) // 16, (y + ty) // 16
                q = (x + tx) // 8 % 2 + (y + ty) // 8 % 2 * 2
                if 0 <= cy < len(self.g) and 0 <= cx < len(self.g[0]) and PAIR.meta(self.g[cy][cx])[4 + q] & 0x3FF \
                        and any(None in r for r in t) and ((x + tx) >> 3, (y + ty) >> 3) not in self.banked:
                    BAD.append((name, tx, ty, "third layer"))
                v = [tuple(map(tuple, k)) for k in (t, [r[::-1] for r in t], t[::-1], [r[::-1] for r in t[::-1]])]
                TILES.setdefault(name.split(":")[0], set()).add(min(v, key=repr))
        for j in range(a.h):
            for i in range(a.w):
                if a.px[j][i] and 0 <= x + i < self.im.width and 0 <= y + j < self.im.height:
                    self.im.putpixel((x + i, y + j), a.px[j][i])
        return self

    def bank(self, a, x, y, pal):
        """over a metatile that already has a top layer (a river bank), fill a's gaps with that layer's own pixels in the
        nearest colour of a's palette. Gaps over open water stay clear, so the water below still shows and moves"""
        cols = sorted(PALS[pal])
        for j in range(a.h):
            for i in range(a.w):
                m = PAIR.meta(self.g[(y + j) // 16][(x + i) // 16])
                e = m[4 + (x + i) // 8 % 2 + (y + j) // 8 % 2 * 2]
                cell = [a.px[v][u] for v in range(j // 8 * 8, j // 8 * 8 + 8) for u in range(i // 8 * 8, i // 8 * 8 + 8)]
                if a.px[j][i] or not e & 0x3FF or not any(cell):
                    continue
                tx, ty = (x + i) % 8, (y + j) % 8
                v = PAIR.tile(e & 0x3FF)[7 - ty if e >> 11 & 1 else ty][7 - tx if e >> 10 & 1 else tx]
                if v:
                    c = PAIR.pal(e >> 12)[v]
                    a.px[j][i] = min(cols, key=lambda k: sum((p - q) ** 2 for p, q in zip(k, c)))
                    self.banked.add((x + i >> 3, y + j >> 3))
        return a

    def npc(self, name, x, y, frame=0, flip=False):
        s = sprite(name, frame, flip)
        self.im.paste(s, (x, y - 16), s)
        return self


def page(name, title, sub, cells, cols, scale=3):
    """cells: [(caption, 1x image)] in a grid"""
    gap, head, cap = 14, 66, 24
    rows = [cells[i:i + cols] for i in range(0, len(cells), cols)]
    w = max(sum(c[1].width * scale + gap for c in r) for r in rows) + gap
    h = head + sum(max(c[1].height for c in r) * scale + cap + gap for r in rows)
    im = Image.new("RGB", (w, h), BG); d = ImageDraw.Draw(im)
    d.text((gap, 8), title, fill=FG, font=font(26)); d.text((gap, 40), sub, fill=DIM, font=font(15))
    y = head
    for r in rows:
        x = gap
        for caption, one in r:
            d.text((x, y), caption, fill=GOLD, font=font(16))
            im.paste(one.resize((one.width * scale, one.height * scale), Image.NEAREST), (x, y + cap))
            x += one.width * scale + gap
        y += max(c[1].height for c in r) * scale + cap + gap
    im.save(os.path.join(OUT, name + ".png"))


def river(h=4):
    return [[g, g, RL, RW, RW, RR, g, g] for _ in range(h)]


def pond_ns():
    return [[g, g, g, g, g], [0xB0, 0xB1, 0xB1, 0xB1, 0xB2], [0xB8, 0xA1, 0xA1, 0xA1, 0xBA], [0xB8, 0xA1, 0xA1, 0xA1, 0xBA],
            [2, 2, 2, 2, 2], [g] * 5]


PAL = {"A": 10, "C": 9}


def cross(s, k, x, y, n, ns=False):
    """bridge k over scene s, its walking row starting at cell x, y"""
    a = {b[0]: b[2] for b in P.BRIDGES}[k](n, ns)
    y = y * 16 - (0 if ns else a.h - 16)
    return s.put(k, s.bank(a, x * 16, y, PAL.get(k, 2)), x * 16, y)


def bridges():
    cells = []
    for k, name, f in P.BRIDGES:
        cells.append(("%s  %s" % (k, name), cross(Scene(river()), k, 2, 2, 4).npc("hiker.png", 64, 32, 2).im))
        cells.append(("%s  north-south" % k, cross(Scene(pond_ns()), k, 2, 1, 4, True).npc("camper.png", 32, 48, 0).im))
    page("1_footbridges", "Log footbridges", "One tile wide, any length. Left: across the South Reserve river. Right: across a pond.",
         cells, 4)


def logs():
    cells = []
    for kind, t in (("plain", "Plain"), ("mossy", "Mossy, toadstools"), ("hollow", "Hollow")):
        s = Scene([[g] * 8 for _ in range(5)])
        s.put("log " + kind, P.lying(3, kind), 16, 16).put("log " + kind, P.lying(2, kind), 80, 16)
        s.put("log " + kind, P.lying(4, kind), 16, 48).npc("bug_catcher.png", 96, 48)
        cells.append((t + ": 3, 2 and 4 wide", s.im))
    page("2_fallen_logs", "Sideways logs", "Left end, middle, right end. Leave the middle out and the ends join as a 2-wide log; repeat it for longer.",
         cells, 2, 3)


def benches():
    G = lambda w, h: Scene([[g] * w for _ in range(h)])  # noqa: E731
    out = [("1  Split-log bench, 2 and 3 wide", G(7, 3).put("split-log bench", P.log_bench(2), 16, 16).put("split-log bench", P.log_bench(3), 56, 16)),
           ("2  Slatted bench, 2 and 3 wide", G(7, 3).put("slatted bench", P.park_bench(2), 16, 8).put("slatted bench", P.park_bench(3), 56, 8)),
           ("3  From behind, facing a view", G(7, 3).put("slatted bench, rear", P.park_bench(2, True), 16, 8).put("slatted bench, rear", P.park_bench(3, True), 56, 8)),
           ("4  Side on, both ways", G(5, 4).put("slatted bench, side", P.side_bench(), 16, 16).put("slatted bench, side", P.side_bench(True), 48, 16)),
           ("5  Picnic table", G(5, 4).put("picnic table", P.picnic(), 16, 16)),
           ("6  Stump seats", G(5, 4).put("stump", P.stump(), 16, 16).put("stump, mossy", P.stump("mossy"), 48, 16).put("stump", P.stump(), 32, 40).npc("picnicker.png", 56, 48))]
    page("3_seating", "Benches and seats", "All in the lookout's wood colours, so they match the viewing platforms.", [(c, s.im) for c, s in out], 3, 3)


def rest():
    out = []
    for r, t in (("plank", "Shelter A: plank roof"), ("thatch", "Shelter B: thatched roof")):
        s = Scene([[g] * 7 for _ in range(6)])
        s.put("shelter " + r, P.shelter(r), 16, 16).npc("hiker.png", 48, 64)
        out.append((t, s.im))
    G = lambda w, h: Scene([[g] * w for _ in range(h)])  # noqa: E731
    out += [("Trail map", G(4, 4).put("trail map", P.notice(), 16, 16).im), ("Signpost", G(3, 4).put("signpost", P.arrows(), 16, 24).im),
            ("Fire ring", G(3, 3).put("fire ring", P.firepit(), 16, 16).im), ("Litter bin", G(3, 4).put("bin", P.bin_(), 16, 24).im),
            ("Nest box", G(3, 4).put("nest box", P.birdbox(), 16, 16).im), ("Bird hide, any width", G(5, 4).put("bird hide", P.hide(), 16, 16).im)]
    page("4_rest_stops", "Rest stops and reserve furniture", "The shelter is walk-in: three open floor tiles under the roof, a bench along the back.", out, 4, 3)


def nature():
    F = Scene([[g] * 8 for _ in range(6)])
    def rail(x, y, l): F.put("log rail", P.fence(l), x * 16, y * 16)  # noqa: E306,E704
    for x, y, l in ((1, 1, "es"), (2, 1, "ew"), (3, 1, "ew"), (4, 1, "ew"), (5, 1, "ws"), (1, 2, "ns"), (5, 2, "n"), (1, 3, "ns"), (1, 4, "ne"),
                    (2, 4, "ew"), (3, 4, "w"), (5, 4, "e"), (6, 4, "w")):
        rail(x, y, l)
    W = Scene([[0xB0, 0xB1, 0xB1, 0xB1, 0xB2]] + [[0xB8, 0xA1, 0xA1, 0xA1, 0xBA]] * 3 + [[2] * 5])
    W.put("lily pads", P.lily(0), 16, 32).put("lily pads", P.lily(1), 48, 32).put("reeds", P.reeds(0), 32, 48).put("reeds", P.reeds(1), 48, 48)
    V = Scene([[g] * 5 for _ in range(3)]).put("fern", P.fern(), 16, 16).put("toadstools", P.toadstools(), 48, 16)
    page("5_nature", "Log rail, pond plants, undergrowth", "The rail joins in every direction. Pond plants sit over the water tile, so ponds stay surfable or not as you choose.",
         [("Log rail: corners, ends, gaps", F.im), ("Lily pads and reeds", W.im), ("Fern, toadstools", V.im)], 3, 3)


def in_place():
    """the recommended set on a piece of the real South Tosa Reserve"""
    import struct
    raw = open(os.path.join(P.ROOT, "data/layouts/SouthTosaReserve/map.bin"), "rb").read()
    X0, Y0, W, H = 16, 18, 27, 15
    s = Scene([[struct.unpack_from("<H", raw, ((y + Y0) * 80 + x + X0) * 2)[0] & 0x3FF for x in range(W)] for y in range(H)])
    c = lambda n, a, x, y, dy=0: s.put(n, a, x * 16, y * 16 + dy)  # noqa: E731
    cross(s, "B", 10, 5, 3), cross(s, "F", 9, 9, 4)
    c("shelter plank", P.shelter("plank"), 20, 10), c("trail map", P.notice(), 14, 7), c("signpost", P.arrows(), 8, 2, 8)
    c("slatted bench", P.park_bench(2), 17, 2, 8), c("split-log bench", P.log_bench(2), 3, 6)
    c("log mossy", P.lying(3, "mossy"), 4, 13), c("log plain", P.lying(2), 24, 7), c("log hollow", P.lying(3, "hollow"), 17, 7)
    c("picnic table", P.picnic(), 16, 11), c("fire ring", P.firepit(), 25, 14), c("stump", P.stump(), 24, 14)
    c("nest box", P.birdbox(), 4, 9), c("fern", P.fern(), 6, 11), c("toadstools", P.toadstools(), 1, 11), c("bin", P.bin_(), 19, 12, 8)
    for x, y, l in ((14, 10, "es"), (15, 10, "w"), (14, 11, "ns"), (14, 12, "ns"), (14, 13, "n")):
        c("log rail", P.fence(l), x, y)
    s.npc("hiker.png", 11 * 16, 5 * 16, 2).npc("picnicker.png", 17 * 16, 13 * 16, 1).npc("bug_catcher.png", 21 * 16, 13 * 16)
    page("0_in_place", "In place: South Tosa Reserve, by the river", "Reserve log bridge (B), planed trunk (F), shelter A and the rest, on the map "
         "as it is today. Positions are only for show.", [("", s.im)], 1, 3)


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    bridges(), logs(), benches(), rest(), nature(), in_place()
    for b in BAD:
        print("CLASH", b)
    free = 512 - 1 - sum(any(map(any, t)) for t in PAIR.s.tiles)
    for k, v in TILES.items():
        print("%-22s %3d tiles" % (k, len(v)))
    print("everything: %d tiles of %d free; clashes: %d" % (len(set().union(*TILES.values())), free, len(BAD)))
