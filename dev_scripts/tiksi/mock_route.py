"""Route 402, the road up to Mt. Drake, in three Sinnoh looks. The layout is the same in all three. The owner picked A (16 December 2026).

The cliffs come from dev_scripts/kantu_falls/cliffs.py (height map -> General's rock) and the snow from peak_tileset.py.
usage: .venv/bin/python -B dev_scripts/tiksi/mock_route.py
"""
import os, sys, random
from tk import *
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'kantu_falls'))
import cliffs as C                  # noqa: E402
C.W = 40
from cliffs import M, prof as P, GRASS, SP, SW, BIG  # noqa: E402
from peak_tileset import Peak        # noqa: E402

W, H = 40, 56
N = -9
PK = Peak()
SNOWY = PK.snow                      # General id -> its snowy twin in gTileset_KantuPeak


def build():
    lv = [
        P((0, 45), (5, 43), (12, 42), (24, 43), (31, 44)),
        P((0, 44), (4, 42), (11, 41), (24, 42), (32, 43)),
        P((0, 41), (3, 35), (7, 31), (14, 30), (25, 31), (33, 33), (37, 41)),
        P((0, 40), (2, 34), (6, 30), (14, 29), (25, 30), (34, 32), (38, 40)),
        P((0, 39), (2, 31), (6, 29), (14, 28), (26, 29), (35, 31), (38, 39)),
        P((0, 33), (2, 25), (6, 20), (13, 17), (24, 18), (33, 21), (37, 32)),
        P((0, 32), (2, 23), (5, 19), (13, 16), (24, 17), (34, 20), (38, 31)),
        P((0, 30), (1, 22), (5, 18), (13, 15), (25, 16), (35, 19), (38, 30)),
        P((0, 21), (2, 13), (6, 9), (11, 6), (17, N), (22, 5), (29, 8), (34, 12), (38, 20)),
        P((0, 20), (2, 12), (6, 8), (11, 5), (17, N), (22, 4), (29, 7), (34, 11), (38, 19)),
        P((0, 18), (1, 11), (5, 7), (10, 4), (17, N), (23, 3), (30, 6), (35, 10), (39, 18)),
        P((0, 10), (2, 6), (6, 4), (10, 2), (16, N), (24, 1), (30, 3), (35, 5), (38, 9)),
        P((0, 9), (2, 5), (6, 3), (10, 1), (16, N), (24, 0), (30, 2), (35, 4), (38, 8)),
        P((0, 4), (3, 2), (6, 1), (10, 0), (15, N), (30, 0), (35, 1), (38, 3)),
    ]
    m = M(H, lv, [[GRASS] * W for _ in range(H)])
    for y in range(H):
        for x in range(W):
            if m.h[y][x] in (0, 2, 5) and m.kind(x, y) != 'c': m.surf[x, y] = 'g'
    # grass on the two lower terraces, bare rock above; a tarn on the middle shelf that falls to a pool, then a stream
    m.paint(26, 20, 32, 24, 'w', 5); m.paint(25, 21, 33, 23, 'w', 5); m.paint(27, 25, 30, 28, 'w', 5)
    m.fall(27, 30, 29, 31)
    m.paint(25, 32, 32, 36, 'w', 2); m.paint(24, 33, 33, 35, 'w', 2); m.paint(27, 37, 30, 41, 'w', 2)
    m.fall(27, 30, 42, 43)
    m.paint(24, 44, 33, 49, 'w', 0); m.paint(23, 45, 34, 48, 'w', 0); m.paint(27, 50, 31, 55, 'w', 0)
    C.stairs(m, 18, 19, 41, 42); C.stairs(m, 9, 10, 29, 31); C.stairs(m, 20, 21, 15, 17)
    return m


PATH = {'nw': 0x118, 'n': 0x119, 'ne': 0x11A, 'w': 0x120, 'c': 0x121, 'e': 0x122, 'sw': 0x128, 's': 0x129, 'se': 0x12A}
TREE = [[0x1D4, 0x1D5], [0x1DC, 0x1DD]]


def dress(m):
    """paths, grass, trees and stones, as General ids; returns (grid, what must not be snowed over)"""
    road = set()
    def lane(x0, y0, x1, y1):
        road.update((x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1))
    lane(18, 43, 19, 55); lane(18, 38, 19, 40); lane(9, 38, 19, 39); lane(9, 32, 10, 39)
    lane(9, 25, 10, 28); lane(9, 25, 21, 26); lane(20, 18, 21, 26)
    road = {c for c in road if m.kind(*c) == 'g'}
    for x, y in road:
        I = lambda a, b: (a, b) in road or (a, b) in m.over
        n, s, w, e = I(x, y - 1), I(x, y + 1), I(x - 1, y), I(x + 1, y)
        k = ('' if n else 'n') + ('' if s else 's') + ('' if w else 'w') + ('' if e else 'e')
        m.over[x, y] = PATH.get(k[:2] if k[:2] in PATH else k[:1], 0x121) if k else 0x121
    def tall(x0, y0, x1, y1, cut=()):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if m.kind(x, y) == 'g' and (x, y) not in m.over and (x, y) not in cut: m.over[x, y] = 0x0D
    trees = [(1, 50), (3, 50), (5, 50), (1, 52), (3, 52), (1, 54), (3, 54), (5, 54), (7, 54), (36, 48), (38, 48), (36, 50), (38, 50), (36, 52), (38, 52), (34, 52), (36, 54),
             (38, 54), (34, 54), (22, 52), (13, 47), (1, 48), (38, 46), (14, 33), (16, 33), (14, 35), (21, 36), (35, 37), (35, 39), (33, 39), (5, 38), (12, 21), (14, 21), (34, 26), (23, 26), (16, 29)]
    for x, y in trees:
        cells = [(x + i, y + j) for i in (0, 1) for j in (0, 1)]
        if all(m.kind(*c) == 'g' and c not in m.over for c in cells if c[1] < H and c[0] < W):
            for j in (0, 1):
                for i in (0, 1):
                    if x + i < W and y + j < H: m.over[x + i, y + j] = TREE[j][i]
            for i in (0, 1):
                if m.kind(x + i, y - 1) == 'g' and (x + i, y - 1) not in m.over: m.over[x + i, y - 1] = 0x1CE + i
                elif m.over.get((x + i, y - 1)) == 0x1DC + i: m.over[x + i, y - 1] = 0x1E4 + i
    tall(9, 45, 15, 46); tall(7, 49, 13, 52); tall(22, 54, 25, 55); tall(4, 34, 7, 37); tall(16, 35, 20, 36); tall(12, 23, 18, 24); tall(24, 25, 25, 27); tall(31, 26, 33, 28)
    for x, y in ((16, 45), (17, 46), (11, 34), (12, 35), (6, 27), (7, 26)): 
        if m.kind(x, y) == 'g' and (x, y) not in m.over: m.over[x, y] = 4
    m.stamp(26, 46, SP); m.stamp(31, 34, SW); m.stamp(27, 22, SP)
    for x, y in ((16, 12), (22, 9), (14, 9), (25, 12), (28, 13), (8, 23), (30, 16), (24, 20)):
        if m.kind(x, y) in 'rg': m.over[x, y] = 0xE1 if m.kind(x, y) == 'r' else 0xE0
    return m


# ---- looks ------------------------------------------------------------------------------------------------------------------------------------
GEN2 = tsio.load_pal(ROOT + '/data/tilesets/primary/general/palettes/02.pal')
GEN3 = tsio.load_pal(ROOT + '/data/tilesets/primary/general/palettes/03.pal')
HOL2 = tsio.load_pal(ROOT + '/data/tilesets/primary/general_holon/palettes/02.pal')
HOL3 = tsio.load_pal(ROOT + '/data/tilesets/secondary/holon/palettes/06.pal')


def swap(im, table):
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            c = px[x, y]
            if c in table: px[x, y] = table[c]
    return im


DRY = {1: (232, 216, 96), 2: (200, 176, 72), 3: (136, 120, 48), 4: (80, 72, 24), 12: (232, 224, 168), 13: (208, 200, 136), 14: (168, 160, 88), 15: (120, 120, 56)}
DRYR = {6: DRY[14], 7: DRY[12], 15: DRY[13]}
COOL = {1: (176, 224, 144), 2: (120, 176, 120), 3: (72, 128, 96), 4: (40, 72, 64), 12: (176, 208, 184), 13: (136, 184, 152), 14: (96, 152, 120), 15: (64, 120, 96)}
COOLR = {6: COOL[14], 7: COOL[12], 15: COOL[13]}


def table(two, three, rock=None):
    t = {}
    for i, c in two.items(): t[tuple(GEN2[i])] = snap(c)
    for i, c in three.items(): t[tuple(GEN3[i])] = snap(c)
    if rock:
        for i in range(8, 15): t[tuple(GEN3[i])] = snap(rock[i])
    return t


def picture(name):
    random.seed(4)
    m = dress(build())
    if name == 'now':
        l, c = layout('Route402')
        t = Tiles('tosa_port'); im = Image.new('RGBA', (l['width'] * 16, l['height'] * 16))
        for i, v in enumerate(c): im.paste(t.img(v & 1023), (i % l['width'] * 16, i // l['width'] * 16))
        return im.convert('RGB')
    line = {'warm': 99, 'line': 9, 'snow': 0}[name]          # snow lies on ground this many steps up, and higher
    half = {'warm': 99, 'line': 5, 'snow': 0}[name]          # drifts and white-capped rock start here
    g = m.build()
    white = lambda x, y: m.h[y][x] >= line or (m.kind(x, y) == 'c' and m.h[y][x] >= half + 3)
    out = Image.new('RGB', (W * 16, H * 16))
    tab = {'warm': table(DRY, DRYR), 'line': table(COOL, COOLR, HOL3), 'snow': table({}, {}, HOL3)}[name]
    for y in range(H):
        for x in range(W):
            v = g[y][x]
            if name == 'snow' and v in (*PATH.values(),):     # trodden snow
                v = PK.deep['shallow', None, 'centre']; a = PK.img(v)
            else: a = PK.img(SNOWY.get(v, v) if white(x, y) else v)
            out.paste(a.copy().convert('RGB'), (x * 16, y * 16))
    out = swap(out, tab)
    if name == 'line':                                        # patchy snow from the top terrace up
        def drift(kind, boxes):
            I = {(x, y) for x0, y0, x1, y1 in boxes for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)
                 if m.kind(x, y) == kind[0] and (x, y) not in m.over}
            I = {c for c in I if any(all((c[0] + a + i, c[1] + b + j) in I for i in (0, 1) for j in (0, 1)) for a in (-1, 0) for b in (-1, 0))}
            f = lambda a, b: (a, b) in I
            for x, y in I:
                n, s, w, e = f(x, y - 1), f(x, y + 1), f(x - 1, y), f(x + 1, y)
                k = ('' if n else 'n') + ('' if s else 's') + ('' if w else 'w') + ('' if e else 'e')
                q = k[:2] if k[:2] in ('nw', 'ne', 'sw', 'se') else k[:1] if k else next(
                    (t for dx, dy, t in ((-1, -1, 'inner_nw'), (1, -1, 'inner_ne'), (-1, 1, 'inner_sw'), (1, 1, 'inner_se')) if not f(x + dx, y + dy)), 'centre')
                a = PK.img(PK.drift[kind, q]).copy().convert('RGB'); out.paste(swap(a, tab), (x * 16, y * 16))
        drift('grass', ((13, 18, 18, 19), (12, 19, 17, 20), (22, 18, 23, 19), (7, 21, 10, 22), (6, 22, 9, 24), (32, 24, 35, 25)))
        drift('rock', ((7, 11, 13, 13), (9, 10, 13, 15), (18, 0, 20, 3), (18, 2, 19, 6), (23, 13, 29, 14), (26, 10, 32, 12), (29, 12, 33, 16), (3, 15, 5, 17)))
    h = Tiles('holon')
    def stone(x, y, top, foot):
        for mm, yy in ((top, y - 1), (foot, y)):
            a = h.img(mm, (1,)).copy(); px = a.load()
            for j in range(16):
                for i in range(16):
                    if px[i, j][3] and px[i, j][:3] in {tuple(h.pal(2)[k]) for k in (12, 13, 14, 15)}: px[i, j] = (0, 0, 0, 0)
            out.paste(a, (x * 16, yy * 16), a)
    for x, y in ((17, 11), (22, 11), (17, 7), (22, 7)): stone(x, y, 0x35A, 0x35C)
    for p in ((('hiker', 18, 27, 0), ('camper', 13, 37, 0), ('brendan/walking', 18, 47, 1), ('black_belt', 19, 10, 0), ('picnicker', 22, 47, 0))): person(out, *p)
    if name != 'warm':                                        # WEATHER_SNOW on the high shelf, or everywhere
        r = random.Random(9); d = ImageDraw.Draw(out)
        for _ in range(420 if name == 'snow' else 200):
            x, y = r.randrange(W * 16), r.randrange(H * 16 if name == 'snow' else 26 * 16); s = r.choice((1, 1, 2))
            d.rectangle((x, y, x + s, y + s), fill=(255, 255, 255))
    return out


LOOKS = (
    ('warm', 'A. Sinnoh in the stones', "Tiksi stays dry and golden. Sinnoh is in the carved stones, the people, the Pokémon and the music. Snow only on Route 409 and at Frigo Cave, as your notes say now."),
    ('line', 'B. The climate climbs', "Dry on the south coast, cool green highland round Mt. Drake, and a snow line on the mountain. North and east of it is snow; the desert in the west stays. Route 402 is where the player sees it change."),
    ('snow', 'C. Full Sinnoh', "The whole middle and north is snow, as on Routes 216 and 217. Only the south coast stays green. The strongest change, and it drops \"arid\" from your notes."),
)


def sheet():
    now = picture('now').crop((0, 0, 480, H * 16))
    pad, top = 30, 250
    wide = pad * 5 + 480 + 640 * 3
    o = Image.new('RGB', (wide, top + H * 16 + pad), (24, 26, 34)); d = ImageDraw.Draw(o)
    d.text((pad, 22), 'How far should the Sinnoh look go?  Route 402, the road up to Mt. Drake', font=font(44, True), fill='white')
    x = pad
    for im, t, b in [(now, 'Today', "Grass and one straight path, in Tosa's colours. No trainers, no items.")] + [(picture(k), t, b) for k, t, b in LOOKS]:
        d.text((x, 92), t, font=font(34, True), fill=(255, 210, 90)); paragraph(d, x, 136, b, font(22), im.width - 6, (206, 212, 226), 1.2)
        o.paste(im, (x, top)); x += im.width + pad
    o.save(os.path.join(OUT, 'route_402_looks.png')); print(o.size)


if __name__ == '__main__':
    m = dress(build()); print('warnings', [w for w in sorted(set(m.warn), key=str) if w[0] != 'clamp'])
    sheet()
