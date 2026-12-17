"""The Bronze and Tin Shrines, where Lugia and Ho-Oh wait. Both are small shrines the game has, in new colours.

usage: .venv/bin/python -B dev_scripts/sevii/shrines.py
"""
from sea import *
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'kantu_falls'))
import cliffs as C                                                    # noqa: E402
W, H = 26, 22
BRONZE = {3: (104, 64, 40), 4: (168, 104, 56), 9: (208, 152, 88), 12: (240, 208, 152), 5: (168, 104, 56), 13: (240, 208, 152), 10: (136, 136, 128), 11: (168, 168, 152)}
TIN = {14: (120, 128, 152), 13: (160, 168, 192), 12: (208, 216, 232), 4: (224, 184, 104), 5: (176, 128, 80), 6: (120, 88, 72), 11: (248, 224, 144)}


def house(im, T, rows, x, y, over=True):
    for j, r in enumerate(rows):
        for i, v in enumerate(r): a = T.img(v, (1,)); im.paste(a, ((x + i) * 16, (y + j) * 16), a)


def bronze():
    """a rock in the sea: land on the sand, climb the steps, and the shrine is behind the trees"""
    C.W = W; P = C.prof; N = -9
    lv = [P((0, N), (5, 11), (6, 13), (8, 15), (18, 15), (20, 13), (21, 10), (22, N)), P((0, N), (6, 4), (8, 6), (11, 6), (12, 5), (15, 5), (16, 6), (18, 6), (20, 4), (21, N)), P((0, N), (8, 3), (10, 4), (12, 3), (15, 3), (16, 4), (18, 2), (19, N))]
    m = C.M(H, lv, [[WATER] * W for _ in range(H)])
    for y in range(H):
        for x in range(W):
            if m.h[y][x] == 1 and m.kind(x, y) != 'c': m.surf[x, y] = 'g'
    C.stairs(m, 12, 14, 15, 15); g = m.build(); print('bronze', m.warn[:6])
    s = Sea(W, H); s.g = g; sand = blob((10, 15, 7), (10, 16, 7), (10, 17, 7), (11, 18, 5)); s.shallows({(x, y) for x, y in ring(sand) if y >= 16}); s.lay({c for c in sand if c[1] > 15}, SAND_IN_SHALLOW); s.lay({(x, 16) for x in range(13, 14)}, (SAND,) * 9)
    for x in range(10, 17): g[16][x] = 0x19D if x == 10 else 0x19F if x == 16 else SAND
    for x, y in ((6, 8), (6, 10), (8, 12), (18, 8), (18, 11), (8, 7), (16, 12)): stamp(g, x, y, [[0x1D4, 0x1D5], [0x1DC, 0x1DD]])
    for x, y in ((11, 11), (16, 10), (9, 9)): g[y][x] = 4
    s.reef((1, 3), (2, 7), (1, 14), (4, 17), (22, 15), (23, 12), (23, 4), (20, 18), (6, 20)); s.spire((2, 11), (23, 8), (3, 1))
    im = draw(g, Tiles('sevii_islands')).convert('RGB'); T = Tiles('tosa_reserve_shrines').recolour(8, BRONZE)
    house(im, T, ((0x215, 0x216), (0x21D, 0x21E)), 12, 7); house(im, T, ((0x206,), (0x20E,)), 10, 7); house(im, T, ((0x206,), (0x20E,)), 15, 7)
    person(im, 'sage', 10, 11, 0); mon(im, 'lugia', 13, 11); person(im, 'brendan/walking', 13, 13, 1)
    return im


def tin():
    """a shelf behind Mt. Ember's summit"""
    C.W = 22; h = 18; R = 0x71
    g = [[0x71] * 22 for _ in range(h)]; room = blob((8, 4, 7), (6, 5, 11), (5, 6, 13), (5, 7, 13), (5, 8, 13), (5, 9, 13), (6, 10, 11), (7, 11, 9), (9, 12, 4), (9, 13, 4), (9, 14, 4), (9, 15, 4), (9, 16, 4), (9, 17, 4))
    # the summit's own squares: a floor sunk in the rock
    f = lambda x, y: (x, y) in room
    for y in range(h):
        for x in range(22):
            if f(x, y): g[y][x] = 0x271; continue
            S, N, E, WW = f(x, y + 1), f(x, y - 1), f(x + 1, y), f(x - 1, y)
            SE, SW = f(x + 1, y + 1), f(x - 1, y + 1); NE, NW = f(x + 1, y - 1), f(x - 1, y - 1)
            if S and E: g[y][x] = 0x7D
            elif S and WW: g[y][x] = 0x7B
            elif S: g[y][x] = 0xA9
            elif N and E: g[y][x] = 0x75
            elif N and WW: g[y][x] = 0x75
            elif N: g[y][x] = 0x7C
            elif E: g[y][x] = 0x75
            elif WW: g[y][x] = 0x75
            elif SE: g[y][x] = 0x74
            elif SW: g[y][x] = 0x75
            elif NE: g[y][x] = 0x7B
            elif NW: g[y][x] = 0x7D
    for y in range(12, 18):                                           # the way up from the summit
        for x, v in ((9, 0x3E1), (10, 0x2AF), (11, 0x2AF), (12, 0x271)): g[y][x] = v
    for x, y in ((6, 6), (15, 7), (6, 9), (14, 10), (8, 11)): g[y][x] = 0x0E1
    im = draw(g, Tiles('lavaridge')).convert('RGB'); T = Tiles('lavaridge').recolour(1, TIN); V = Tiles('lavaridge')
    house(im, T, ((0x3F6, 0x3F7), (0x3FE, 0x3FF)), 10, 5); house(im, V, ((0x3B7,), (0x3BF,)), 8, 5); house(im, V, ((0x3B7,), (0x3BF,)), 13, 5)
    person(im, 'sage', 8, 9, 0); mon(im, 'ho_oh', 11, 9); person(im, 'brendan/walking', 11, 11, 1)
    return im


if __name__ == '__main__':
    K = 3; a, b = bronze(), tin(); o = Image.new('RGB', (a.width * K + b.width * K + 90, 1500), BG); d = ImageDraw.Draw(o)
    d.text((30, 22), 'The Bronze Shrine and the Tin Shrine', font=font(46, True), fill=INK)
    d.text((30, 84), "Small, and hard to find. They're the waterfall spirit house and the volcano shrine in bronze and tin. Nothing else is new.", font=font(24), fill=SOFT)
    o.paste(a.resize((a.width * K, a.height * K), 0), (30, 140)); X = a.width * K + 60; o.paste(b.resize((b.width * K, b.height * K), 0), (X, 140)); y = 140 + a.height * K + 20
    d.text((30, y), 'Bronze Shrine: Lugia', font=font(32, True), fill=GOLD); y1 = paragraph(d, 30, y + 42, "Outcast Island, north of Six Island. It's a rock in open sea, a long way past the last swimmer. You land on the sand, climb the steps, and the shrine is behind the trees.", font(23), a.width * K - 20, SOFT, 1.25)
    y = 140 + b.height * K + 20
    d.text((X, y), 'Tin Shrine: Ho-Oh', font=font(32, True), fill=GOLD); y2 = paragraph(d, X, y + 42, "One Island, on a shelf behind Mt. Ember's summit. The rock there has split by the time Faba is beaten.", font(23), b.width * K - 20, SOFT, 1.25)
    y2 = paragraph(d, X, y2 + 24, "The sage says the same thing at both, and only then can you walk up to the Pokémon.", font(23), b.width * K - 20, INK, 1.25)
    o = o.crop((0, 0, o.width, max(y1, y2) + 24)); o.save(os.path.join(OUT, 'shrines.png')); print(o.size)
