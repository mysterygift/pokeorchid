"""Nine Island: the village that climbs to Navel Rock. usage: .venv/bin/python -B dev_scripts/sevii/nine_island.py"""
from sv import *
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'kantu_falls'))
import cliffs as C                                                    # noqa: E402
W, H = 52, 52
C.W = W
from cliffs import M, prof as P                                       # noqa: E402
N = -9
T = Tiles('sevii_islands')
FLOWER, SIGN, PLAIN = 4, 3, 1
PATH = {'nw': 0x118, 'n': 0x119, 'ne': 0x11A, 'w': 0x120, 'c': 0x121, 'e': 0x122, 'sw': 0x128, 's': 0x129, 'se': 0x12A}


def road(g, cells, ok=(PLAIN,)):
    cells = {c for c in cells if g[c[1]][c[0]] in ok}
    for x, y in cells:
        f = lambda a, b: (a, b) in cells or g[b][a] in (0xAF, 0xCF)
        k = ('' if f(x, y - 1) else 'n') + ('' if f(x, y + 1) else 's') + ('' if f(x - 1, y) else 'w') + ('' if f(x + 1, y) else 'e')
        cells and g.__getitem__(y).__setitem__(x, PATH.get(k[:2]) or PATH.get(k[:1]) or 0x121)
    return cells


def lane(*boxes):
    return {(x, y) for x0, y0, x1, y1 in boxes for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}


def harbour(g, x, y):
    """the ferry terminal, with its sill on the last planks; x is the pier's left plank"""
    stamp(g, x - 1, y - 1, piece('sill')); stamp(g, x - 2, y, piece('harbour'))


def rocks(g, *pts):
    for x, y in pts:
        if all(g[y + j][x + i] == 0x170 for i in (0, 1) for j in (0, 1)): stamp(g, x, y, [[0x150, 0x151], [0x158, 0x159]])


def tree(g, *pts):
    for x, y in pts:
        if all(g[y + j][x + i] in (PLAIN, FLOWER) for i in (0, 1) for j in (0, 1)): stamp(g, x, y, [[0x1D4, 0x1D5], [0x1DC, 0x1DD]])


def wood(g, *boxes):
    """trees wherever two by two of them fit on the grass at the island's sides, never through a cliff"""
    for x0, y0, x1, y1 in boxes:
        for y in range(y0, y1, 2):
            for x in range(x0, x1) if y // 2 % 2 else range(x1 - 1, x0 - 1, -1): tree(g, (x, y))


def terraces():
    """the Rock fills the north, and the village steps down its front to the sea"""
    lv = [
        P((0, N), (3, 12), (4, 30), (6, 36), (9, 41), (14, 43), (36, 43), (41, 41), (45, 36), (47, 28), (48, 10), (49, N)),
        P((0, N), (5, 20), (7, 28), (11, 31), (16, 32), (34, 32), (39, 31), (43, 27), (45, 18), (46, N)),
        P((0, N), (7, 12), (9, 18), (12, 21), (17, 22), (33, 22), (38, 21), (41, 17), (43, 10), (44, N)),
        P((0, N), (11, 8), (13, 12), (16, 14), (34, 14), (37, 12), (39, 7), (40, N)),
        P((0, N), (12, 6), (14, 10), (17, 12), (33, 12), (36, 10), (38, 5), (39, N)),
        P((0, N), (14, 5), (16, 8), (18, 10), (32, 10), (34, 8), (36, 4), (37, N)),
        P((0, N), (16, 4), (18, 7), (20, 8), (30, 8), (32, 6), (34, 3), (35, N)),
        P((0, N), (18, 3), (20, 5), (22, 6), (28, 6), (30, 5), (32, 2), (33, N)),
    ]
    m = M(H, lv, [[0x170] * W for _ in range(H)])
    for y in range(H):
        for x in range(W):
            if m.h[y][x] in (1, 2, 3) and m.kind(x, y) != 'c': m.surf[x, y] = 'g'
    C.stairs(m, 24, 26, 43, 43); C.stairs(m, 18, 20, 32, 32); C.stairs(m, 30, 32, 22, 22)
    g = m.build()
    for y in range(H):
        for x in range(W):
            if g[y][x] in (0x1CE, 0x1CF): g[y][x] = 1
    print('B warnings', [w for w in m.warn][:8])
    # the mouth of the Rock, which is the Gym
    stamp(g, 25, 13, [[0x09F], [0x0A7]])
    return m, g



def dress_terraces(g):
    put = lambda n, x, y: stamp(g, x, y, piece(n))
    put('centre', 16, 15); put('stall', 28, 15); put('gym', 33, 15)
    put('hut', 12, 23); put('dark', 18, 23); put('dark', 34, 23); put('hut', 25, 23)
    put('mart', 13, 34); put('hut', 29, 34); put('dark', 35, 34); put('dark', 21, 34)
    road(g, lane((24, 15, 26, 20), (18, 20, 36, 21), (30, 20, 32, 21), (30, 23, 32, 28), (14, 28, 36, 29), (18, 28, 20, 31), (18, 33, 20, 40), (14, 39, 38, 40), (24, 39, 26, 42)))
    stamp(g, 24, 44, piece('planks'))
    harbour(g, 24, 47)
    wood(g, (4, 0, 11, 18), (39, 0, 48, 16), (4, 20, 8, 28), (42, 18, 48, 28)); tree(g, (10, 23), (10, 25), (40, 25), (40, 27), (12, 16), (7, 32), (7, 34), (10, 36), (42, 32), (42, 34), (42, 36), (41, 38), (9, 29), (43, 29))
    for x, y in ((22, 16), (22, 18), (32, 16), (32, 18), (23, 26), (24, 27), (33, 27), (27, 36), (28, 37), (34, 41), (16, 41)): g[y][x] = FLOWER
    g[18][23] = SIGN; g[38][27] = SIGN; g[41][23] = SIGN
    rocks(g, (4, 46), (9, 48), (38, 47), (45, 44), (49, 34), (1, 38), (34, 49), (13, 45), (0, 22), (50, 20))
    return g


if __name__ == '__main__':
    m, g = terraces(); dress_terraces(g); im = draw(g, T)
    for p in (('lance', 25, 16), ('hiker', 20, 18), ('old_sailor', 22, 40), ('little_girl', 24, 30), ('little_boy', 27, 30), ('woman_2', 33, 22), ('sailor', 25, 44), ('brendan/walking', 25, 41), ('pokefan_f', 34, 40), ('camper', 16, 30)): person(im, *p)
    K = 2; im = im.convert('RGB').resize((im.width * K, im.height * K), 0); o = Image.new('RGB', (im.width + 640, im.height + 150), BG); d = ImageDraw.Draw(o)
    d.text((30, 22), 'Nine Island: the terraces', font=font(46, True), fill=INK); d.text((30, 82), 'The village climbs from the harbour to the foot of Navel Rock. Traditional houses throughout, and only tiles that the Sevii maps already have.', font=font(24), fill=SOFT)
    o.paste(im, (30, 130)); y = 140
    for n, (x, yy) in enumerate(((37.5, 14.6), (25.5, 12.6), (12, 24), (14.5, 33.6), (25.5, 46.2)), 1): pin(d, int(30 + x * 16 * K), int(130 + yy * 16 * K), n)
    notes(d, im.width + 60, y, 560, ((1, "Lance's Gym", "A full Gym building on the top square. It opens once you've found Lance, at the top of the Rock."),
                                     (2, 'Navel Rock', 'The way in. Lance is at the top, guarding two empty nests.'),
                                     (3, 'The houses', 'Two are guest houses. Nine Island is the newest place to go, and people there are delighted that you came.'),
                                     (4, 'The Center, the Mart and the stall', 'The Center is on the top square and the Mart is down by the port.'),
                                     (5, 'The ferry terminal', 'The same one as on the other islands.')), 22)
    o.save(os.path.join(OUT, 'nine_island.png')); print(o.size)
