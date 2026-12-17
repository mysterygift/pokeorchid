"""Nine Island: the village round Navel Rock, in two layouts. usage: .venv/bin/python -B dev_scripts/sevii/nine_island.py"""
from sv import *
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'kantu_falls'))
import cliffs as C                                                    # noqa: E402
W, H = 52, 52
C.W = W
from cliffs import M, prof as P                                       # noqa: E402
N = -9
T = Tiles('sevii_islands')
PLANK, BOARD, FLOWER, SIGN, PLAIN = 0x26E, 0x26D, 4, 3, 1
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
    """the harbour hall, with the pier running up from its door; x is the pier's left plank"""
    stamp(g, x - 4, y, piece('harbour'))


def rocks(g, *pts):
    for x, y in pts:
        if all(g[y + j][x + i] == 0x170 for i in (0, 1) for j in (0, 1)): stamp(g, x, y, [[0x150, 0x151], [0x158, 0x159]])


def tree(g, *pts):
    for x, y in pts: stamp(g, x, y, [[0x1D4, 0x1D5], [0x1DC, 0x1DD]])


def terraces():
    """B: the Rock fills the north, and the village steps down its front to the sea"""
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
    put('centre', 15, 15); put('stall', 30, 15); put('dark', 35, 15)
    put('hut', 12, 23); put('dark', 18, 23); put('dark', 34, 23); put('hut', 25, 23)
    put('mart', 13, 34); put('hut', 29, 34); put('dark', 35, 34); put('dark', 21, 34)
    road(g, lane((24, 15, 26, 20), (18, 20, 34, 21), (30, 20, 32, 21), (30, 23, 32, 28), (14, 28, 36, 29), (18, 28, 20, 31), (18, 33, 20, 40), (14, 39, 38, 40), (24, 39, 26, 42)))
    for y in (44, 45): stamp(g, 24, y, [[PLANK if y == 44 else BOARD] * 3])
    stamp(g, 24, 46, [[0x118, 0x3D5, 0x11A]]); harbour(g, 25 - 0, 47)
    tree(g, (10, 10), (10, 12), (10, 14), (12, 16), (39, 6), (39, 8), (41, 10), (39, 12), (7, 8), (7, 10), (7, 12), (7, 14), (7, 16), (9, 18), (44, 6), (44, 8), (44, 10), (44, 12), (42, 18), (42, 20), (42, 22), (10, 23), (10, 25), (40, 25), (40, 27),
         (4, 8), (4, 10), (4, 6), (7, 32), (7, 34), (9, 36), (9, 38), (42, 32), (42, 34), (42, 36), (41, 38), (45, 30), (45, 14), (45, 16))
    for x, y in ((22, 16), (22, 18), (28, 16), (28, 18), (23, 26), (24, 27), (33, 27), (27, 36), (28, 37), (34, 41), (16, 41)): g[y][x] = FLOWER
    g[18][23] = SIGN; g[38][27] = SIGN; g[41][23] = SIGN
    rocks(g, (4, 46), (9, 48), (38, 47), (45, 44), (49, 34), (1, 38), (34, 49), (13, 45), (0, 22), (50, 20))
    return g


def ring():
    """A: the old crater wall stays whole, and the village fills the ring inside it"""
    v = old('data/layouts/NavelRock_Exterior/map.bin', 21)[:15]
    for y in range(5, 11):
        for x in range(7, 14): v[y][x] = 0x121
    v[5][14] = v[8][6] = v[9][6] = v[5][6] = v[6][6] = v[10][13] = 0x121
    a, b = 11, 11                                                     # columns and rows added
    rows = [r[:9] + [r[8]] * a + r[9:12] + [r[12]] * a + r[12:] for r in v]
    rows = rows[:7] + [list(rows[7]) for _ in range(b)] + rows[7:]
    g = [[0x170] * W for _ in range(H - 6)]
    for y, r in enumerate(rows): g[y + 2][4:4 + len(r)] = list(r)
    for y in range(1, 4):
        for x in range(W):
            if g[y][x] in (0x150, 0x151, 0x158, 0x159): g[y][x] = 0x170
    # the Rock in the middle, as it was, only bigger
    n = 11; mid = n // 2
    R = [[0x80] + [0x81] * n + [0x82]] + [[0x88, 0x73] + [0x71] * (n - 2) + [0x75, 0x8A] for _ in range(5)]
    R += [[0x88, 0x7B, 0x89] + [0x71] * (n - 4) + [0x74, 0x7D, 0x8A]]
    R += [[0x90, 0x89, 0x7B] + [0x7C] * (mid - 2) + [0x9F] + [0x7C] * (mid - 2) + [0x7D, 0x74, 0x92]]
    R += [[0x121, 0x90] + [0x91] * (mid - 1) + [0xA7] + [0x91] * (mid - 1) + [0x92, 0x121]]
    stamp(g, 19, 7, R)
    lawns = lane((11, 8, 17, 22), (34, 8, 40, 22), (19, 18, 23, 22), (27, 18, 31, 22))
    lawns = {c for c in lawns if g[c[1]][c[0]] == 0x121}
    for x, y in lawns: g[y][x] = PLAIN
    put = lambda n, x, y: stamp(g, x, y, piece(n))
    for y in range(6, 25):                                            # sand keeps an edge against the lawns
        for x in range(5, 46):
            if g[y][x] != 0x121: continue
            f = lambda a, b: (a, b) not in lawns
            k = ('' if f(x, y - 1) else 'n') + ('' if f(x, y + 1) else 's') + ('' if f(x - 1, y) else 'w') + ('' if f(x + 1, y) else 'e')
            if k: g[y][x] = PATH.get(k[:2]) or PATH[k[:1]]
    put('centre', 12, 8); put('hut', 12, 13); put('dark', 12, 18); put('dark', 35, 8); put('mart', 35, 13); put('hut', 35, 18); put('hut', 19, 18); put('dark', 27, 18)
    for x, y in ((11, 8), (17, 13), (17, 19), (34, 13), (34, 19), (40, 13), (11, 22), (40, 22)): g[y][x] = FLOWER
    g[22][24] = SIGN if g[22][24] == PLAIN else g[22][24]
    return g


def wharf(g, x, y):
    for j in range(2): stamp(g, x, y + j, [[PLANK if j == 0 else BOARD] * 3])
    stamp(g, x, y + 2, [[0x118, 0x3D5, 0x11A]]); harbour(g, x + 1, y + 3)


if __name__ == '__main__':
    m, g = terraces(); dress_terraces(g)
    B = draw(g, T)
    for p in (('lance', 25, 16), ('hiker', 20, 18), ('old_sailor', 22, 40), ('little_girl', 24, 30), ('little_boy', 27, 30), ('woman_2', 33, 20), ('sage', 29, 15), ('sailor', 25, 46), ('brendan/walking', 25, 41), ('pokefan_f', 34, 40), ('camper', 16, 30)): person(B, *p)
    a = ring(); wharf(a, 24, 27)
    rocks(a, (3, 33), (12, 36), (40, 34), (47, 20), (1, 12), (34, 40), (47, 40), (16, 40))
    A = draw(a, T)
    for p in (('lance', 25, 16), ('hiker', 33, 11), ('old_sailor', 21, 24), ('little_girl', 29, 24), ('little_boy', 31, 24), ('woman_2', 33, 18), ('sailor', 25, 29), ('brendan/walking', 25, 26)): person(A, *p)
    k, top = 2, 150
    A, B = (i.convert('RGB').resize((i.width * k, i.height * k), 0) for i in (A.crop((32, 40, 800, 736)), B))
    Wd = A.width + B.width + 90; o = Image.new('RGB', (Wd, top + B.height + 250), BG); d = ImageDraw.Draw(o)
    d.text((30, 24), 'Nine Island: the village round Navel Rock', font=font(52, True), fill=INK)
    d.text((30, 90), "Traditional houses throughout. Both use only tiles the Sevii maps already have. Lance stands at the door of his Gym, which is inside the Rock.", font=font(28), fill=SOFT)
    o.paste(A, (30, top + 56)); o.paste(B, (60 + A.width, top + 56))
    d.text((30, top + 8), 'A. The ring', font=font(36, True), fill=GOLD); d.text((60 + A.width, top + 8), 'B. The terraces (recommended)', font=font(36, True), fill=GOLD)
    y = top + A.height + 80
    y = paragraph(d, 30, y, "The old island, kept as it was and made bigger. The village shelters inside the crater wall and the Rock sits in the middle. Small and close, "
                  "and anyone who played FireRed or Emerald will know it at once. It has no room to grow, and the Rock looks low.", font(27), A.width, SOFT)
    y = top + B.height + 80
    paragraph(d, 60 + A.width, y, "The Rock fills the north and the village steps down from it to the harbour: the port, then the houses, then the square at the Rock's foot. "
              "You see where you're going from the moment you land, and you climb towards Lance. There's room for more houses as the story goes on.", font(27), B.width, SOFT)
    o.save(os.path.join(OUT, 'nine_island.png')); print(o.size)
