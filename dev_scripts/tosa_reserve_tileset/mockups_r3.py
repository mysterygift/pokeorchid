"""Round 3, V1 sheets: waterfalls, water rocks, hop stones (water.py) and shrines (shrines.py). Nothing is installed.
usage: .venv/bin/python dev_scripts/tosa_reserve_tileset/mockups_r3.py"""
import os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mockups_props as S  # noqa: E402
import shrines as H  # noqa: E402
import water as A  # noqa: E402

S.PALS[10] = set(S.PAIR.pal(10)[1:])                         # as installed: leaf greens and a cream
g = S.g
Image = S.Image


def bike(s, x, y, frame=0, flip=False):
    """Brendan on the Acro Bike, 32x32, feet in the cell at x, y"""
    im = Image.open(os.path.join(S.P.ROOT, "graphics/object_events/pics/people/brendan/acro_bike.png"))
    f = im.crop((frame * 32, 0, frame * 32 + 32, 32)); f = f.transpose(Image.FLIP_LEFT_RIGHT) if flip else f
    rgb = f.convert("RGB")
    for j in range(32):
        for i in range(32):
            if f.getpixel((i, j)) and y - 16 + j >= 0:
                s.im.putpixel((x - 8 + i, y - 16 + j), rgb.getpixel((i, j)))
    return s


def over(s, name, a, x, y, pal):
    return s.put(name, s.bank(a, x, y, pal), x, y)



C, B9 = 0xA9, 0xB9


def gorge(n=1, rows=2, base=2, wide=3):
    """a river going over a cliff: grass, lip, `rows` of fall, then `base` rows of river"""
    side, mid = [0x1] * n, [0x170] * (wide - 2)
    out = [side + [0x190] + mid + [0x192] + side]
    out.append([0x7C] * n + [0xBB] + [0xB3] * (wide - 2) + [0xBC] + [0x7C] * n)
    out += [[C] * n + [B9] * wide + [C] * n for _ in range(rows)]
    out.append([0x189] * n + [0x34] * wide + [0x189] * n)
    return out + [[0x170] * (wide + 2 * n) for _ in range(base)]


def foot(s, y, x0, n, v):
    for i in range(n):
        over(s, "foam %d" % v, A.foam(v), (x0 + i) * 16, y * 16, 4)


def fall_cells():
    out = [("A  General's own fall, as it is", S.Scene(gorge()).im)]
    for v, t in ((0, "B  + foam where it lands"), (1, "C  + heavier foam")):
        s = S.Scene(gorge()); foot(s, 4, 1, 3, v); out.append((t, s.im))
    s = S.Scene(gorge()); foot(s, 4, 1, 3, 1)
    s.put("rock in fall", A.fall_rock(), 32, 40); out.append(("D  + boulder in the fall", s.im))
    for v, t in ((0, "E  + rock shelf"), (1, "F  + single step stones")):
        s = S.Scene(gorge(rows=3)); foot(s, 5, 1, 3, 0)
        for i in range(3):
            s.put("ledge %d" % v, A.ledge(v), 16 + i * 16, 40)
        out.append((t, s.im))
    rows = gorge(1, 2, 2, 3)
    rows[0] = [0x1] * 5; rows[1] = [0x7C, 0x7C, B9, 0x7C, 0x7C]; rows[2] = rows[3] = [C, C, B9, C, C]; rows[4] = [0x189] * 2 + [0x34] + [0x189] * 2
    s = S.Scene(rows)
    for j in range(3):
        for d in "lr":
            s.put("narrow fall", A.edge(d, j % 2), 32, 16 + j * 16)
    s.put("narrow fall", A.spring(), 32, 16)
    foot(s, 4, 2, 1, 1); out.append(("G  One tile wide, out of a cliff", s.im))
    s = S.Scene(gorge()); foot(s, 4, 1, 3, 0)
    over(s, "rock mossy", A.mossy2(), 16, 16, 3), over(s, "rock fang", A.rock("fang", "brown"), 48, 16, 3)
    out.append(("H  + rocks on the lip", s.im))
    return out


WATER = {"river": 0x170, "pond": 0xA1}


def lake(w, h, m=0x170):
    return S.Scene([[m] * w for _ in range(h)])


def rock_cells():
    out = []
    rk = [0x150, 0x151, 0x158, 0x159]
    for k, t in ((None, "General's rock, as it is"), ("lapping", "A  Lapping collar"), ("surge", "B  Surge"), ("wake", "C  Wake, for fast water")):
        s = S.Scene([[0x170] * 4, [0x170] + rk[:2] + [0x170], [0x170] + rk[2:] + [0x170], [0x170] * 4])
        if k:
            a = A.splash(k); cols = None
            for j in range(32):
                for i in range(32):
                    if a.px[j][i]:
                        s.im.putpixel((16 + i, 16 + j), a.px[j][i])
        out.append((t, s.im))
    for k, t, kinds in (("fang", "D  Fang rock", ("grey", "brown")), ("twins", "E  Twin rocks", ("grey", "brown")), ("pebbles", "F  Pebbles", ("grey", "brown")), ("mossy", "G  Mossy rock", ("mossy", "mossy"))):
        s = S.Scene([[0x170, 0x170, 0x170, 0xA1, 0xA1, 0xA1]] * 3)
        s.put("rock " + k, A.rock(k, kinds[0]), 16, 16).put("rock " + k, A.rock(k, kinds[1]), 64, 16)
        out.append((t + ": river, pond", s.im))
    return out


HOPS = [("round", "grey", "A  Round river stones"), ("slab", "sand", "B  Sandstone slabs"), ("mossy", "mossy", "C  Mossy stones"),
        ("round", "shelf", "D  Cliff-brown stones"), ("slab", "grey", "E  Cut grey slabs"), ("round", "basalt", "F  Basalt stones")]


def hop_cells():
    out = []
    for shape, kind, t in HOPS:
        s = S.Scene([[0x1, 0x190] + [0x170] * 4 + [0x192, 0x1]] * 5)
        path = [(1, 3), (2, 3), (3, 3), (3, 2), (4, 2), (5, 2), (6, 2)]
        for i, (x, y) in enumerate(path[1:-1]):
            s.put("hop %s %s" % (shape, kind), A.hop(shape, kind, i), x * 16, y * 16)
        bike(s, 4 * 16 + 8, 32 - 10, 18, True)
        out.append((t, s.im))
    return out


CHAIN = """
1 1 1 1 190 170 170 170 192 1 1 1 1 1 1 1 1
1 1 1 1 190 170 170 170 192 1 1 1 1 1 1 1 1
7C 7C 7C 7C BB B3 B3 B3 BC 7C 7C 7C 7C 7C 7C 7C 7C
A9 A9 A9 A9 B9 B9 B9 B9 B9 A9 A9 A9 A9 A9 A9 A9 A9
1 180 189 189 34 34 34 34 34 189 189 181 1 1 1 1 1
1 190 170 170 170 170 170 170 170 170 170 192 1 1 1 1 1
1 190 170 170 170 170 170 170 170 170 170 192 1 1 1 1 1
1 1 1 190 170 170 170 192 1 1 1 1 1 1 1 1 1
7C 7C 7C BB B3 B3 B3 BC 7C 7C 7C 7C 7C 7C 7C 7C 7C
A9 A9 A9 B9 B9 B9 B9 B9 A9 A9 A9 A9 A9 A9 A9 A9 A9
A9 A9 A9 B9 B9 B9 B9 B9 A9 A9 A9 A9 A9 A9 A9 A9 A9
180 189 189 34 34 34 34 34 189 189 181 1 1 1 1 1 1
190 170 170 170 170 170 170 170 170 170 192 1 1 1 1 1 1
190 170 170 170 170 170 170 170 170 170 192 1 1 1 1 1 1
190 170 170 170 170 170 170 170 170 170 192 1 1 1 1 1 1
190 170 170 170 170 170 170 170 170 170 192 1 1 1 1 1 1
190 170 170 170 170 170 170 170 170 170 192 1 1 1 1 1 1"""


def rock_with(s, x, y):
    """General's 2x2 rock with the lapping collar, at cell x, y"""
    for i, m in enumerate((0x150, 0x151, 0x158, 0x159)):
        S.PAIR.render_meta(s.im, m, (x + i % 2) * 16, (y + i // 2) * 16)
    a = A.splash("lapping")
    for j in range(32):
        for i in range(32):
            if a.px[j][i]:
                s.im.putpixel((x * 16 + i, y * 16 + j), a.px[j][i])


def chain():
    """Kathu: one fall feeding the next"""
    s = S.Scene([[int(v, 16) for v in r.split()] for r in CHAIN.split("\n") if r])
    foot(s, 4, 4, 5, 0), foot(s, 11, 3, 5, 1)
    for i in range(5):
        s.put("ledge 0", A.ledge(0), (3 + i) * 16, 9 * 16 + 8)
    s.put("fall rock", A.fall_rock(), 6 * 16, 2 * 16 + 8)
    for i, x in enumerate(range(2, 11)):
        s.put("bump", A.hop2("bump", i), x * 16, 6 * 16)
    s.put("mossy V2", A.mossy2(), 32, 5 * 16).put("mossy V2", A.mossy2(), 9 * 16, 5 * 16).put("mossy V2", A.mossy2(), 16, 13 * 16)
    rock_with(s, 6, 14), rock_with(s, 2, 14)
    s.put("falls large hall", H.hall("falls"), 11 * 16 + 8 + 8, 11 * 16).put("falls small roped stone", H.standing_stone(), 13 * 16, 5 * 16)
    s.put("falls small lantern", H.lantern("falls"), 12 * 16, 0).put("falls small lantern", H.lantern("falls"), 32, 0)
    bike(s, 5 * 16 + 8, 6 * 16 - 10, 18, True).npc("hiker.png", 15 * 16, 6 * 16, 1)
    return s.im


def picks():
    def w(m=0x170):
        return S.Scene([[m] * 5] * 3)
    cells = []
    s = S.Scene([[0x170] * 6 for _ in range(4)]); rock_with(s, 2, 1)
    cells.append(("Lapping collar (picked)", s.im))
    for t, f in (("Mossy rock V1", lambda: A.rock("mossy", "mossy")), ("Mossy rock V2", A.mossy2)):
        s = S.Scene([[0x170] * 3 + [0xA1] * 3 for _ in range(4)])
        s.put(t, f(), 16, 16).put(t, f(), 64, 32); cells.append((t, s.im))
    for t, f in (("Hop stones V1 (too big)", lambda i: A.hop("round", "shelf", i)), ("V2 a  Jagged Pass stone", lambda i: A.hop2("bump", i)),
                 ("V2 b  same size, flat top", lambda i: A.hop2("flat", i)), ("V2 c  smaller still", lambda i: A.hop2("tiny", i))):
        s = S.Scene([[0x1, 0x190] + [0x170] * 4 + [0x192, 0x1]] * 4)
        for i in range(5):
            s.put(t, f(i), (2 + i) * 16 if i < 4 else 32, 32 if i < 4 else 16)
        bike(s, 4 * 16 + 8, 32 - 9, 18, True); cells.append((t, s.im))
    return cells


GROUND = {"falls": 0x1, "forest": 0x1, "desert": 0x121, "volcano": 0x71}
NAMES = {"falls": "Waterfall", "forest": "Forest", "desert": "Desert", "volcano": "Volcano"}


def shrine_page(n, kind):
    m = GROUND[kind]
    s = S.Scene([[m] * 11 for _ in range(4)])
    for i, (k, f) in enumerate(H.SMALL[kind]):
        s.put("%s small %s" % (kind, k), f(), 16 + i * 32, 16)
    s.npc("hiker.png", 9 * 16, 32)
    cells = [("Small: " + ", ".join("%s %s" % z for z in zip("ABCD", [k for k, _ in H.SMALL[kind]])), s.im)]
    for (k, f), t in zip(H.LARGE[kind], "EF"):
        s = S.Scene([[m] * 7 for _ in range(7)])
        s.put("%s large %s" % (kind, k), f(), 16, 8).npc("hiker.png", 88, 92)
        cells.append(("%s  Large: %s" % (t, k), s.im))
    S.page("r3_%d_shrine_%s" % (n, kind), NAMES[kind] + " shrines, V1", "Small ones are 1 tile wide and 2 high (D is 2 by 2). Large ones are 5 by 5 with a one-tile door.", cells, 3, 3)


if __name__ == "__main__":
    S.page("r3_8_picks_v2", "Your picks so far, second pass", "Mossy rock: the top is now seen in full with moss over it. Hop stones: Jagged Pass's 12 by 11 bump, in the cliff browns.", picks(), 4, 4)
    S.page("r3_9_kathu", "Kathu Waterfalls: a chain of falls", "Only a sketch of how the pieces join up, not a map.", [("", chain())], 1, 4)
    for i, k in enumerate(GROUND):
        shrine_page(4 + i, k)
    S.page("r3_1_waterfalls", "Waterfalls, V1", "The falling water is General's animated tile in every one. Only the foam and rock are new, laid on top.", fall_cells(), 4, 3)
    S.page("r3_2_rocks", "Rocks in the water, V1", "Top: splashes round General's rock. Bottom: new one-tile rocks, on river and pond.", rock_cells(), 4, 3)
    S.page("r3_3_hop_stones", "Stones to hop across, V1", "One stone a tile, two shapes of each so a row doesn't repeat. Acro Bike only: hold B and ride.", hop_cells(), 3, 3)
    for b in S.BAD:
        print("CLASH", b)
    for k, t in sorted(S.TILES.items()):
        print("%-22s %d tiles" % (k, len(t)))
