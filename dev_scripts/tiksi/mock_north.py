"""How harsh Tiksi gets in the north. The owner asked for "rugged, harsh terrain. lots of inclines and declines, lots of jagged edges and cliff paths,
and lots of sand", with Route 402 kept as it is in mock_route.py and the land harsher the further north it goes (16 December 2026).
This isn't a real map, only an example of the ground. Same tiles and cliff builder as look A; new heights, and sand for ground.

usage: .venv/bin/python -B dev_scripts/tiksi/mock_north.py
"""
import random
from mock_route import *             # noqa: F401,F403
from mock_route import C, M, P, GRASS, SP, PK, GEN2, GEN3, table, swap, W, H, N

# ground = pale sand, what still grows = thorn scrub
SAND = {1: (184, 160, 88), 2: (144, 120, 64), 3: (104, 80, 48), 4: (64, 48, 32), 12: (240, 224, 168), 13: (232, 208, 144), 14: (208, 176, 112), 15: (168, 128, 80)}
SANDR = {6: SAND[14], 7: SAND[12], 15: SAND[13]}


def jag(seed, flat=()):
    """a broken edge: a notch or a tooth every two to four columns, except where a stair needs it straight"""
    r = random.Random(seed); o = []
    while len(o) < W:
        o += [r.choice((-2, -1, 0, 0, 1))] * r.randint(2, 4)
    return [0 if any(a <= x <= b for a, b in flat) else v for x, v in enumerate(o[:W])]


def line(seed, flat, n, *steps):
    """n levels, one row of rock each, sharing one broken edge"""
    b, j = P(*steps), jag(seed, flat)
    return [[N if b[x] == N else b[x] + j[x] - k for x in range(W)] for k in range(n)]


STAIRS = ((20, 21, 42, 43), (4, 5, 30, 32), (9, 10, 26, 27), (16, 17, 10, 14))


def build():
    lv = []
    lv += line(3, ((19, 22), (30, 39)), 2, (0, 46), (3, 42), (7, 38), (18, 43), (26, 28), (33, 43), (37, 47))            # up from the sand flats; a blind canyon on the right
    lv += line(5, ((3, 6), (8, 12)), 1, (0, 45), (2, 32), (24, 34), (26, 26), (33, 33), (37, 45))
    lv += line(5, ((3, 6), (8, 11), (15, 18)), 2, (0, 44), (2, 31), (7, 27), (13, 14), (20, 30), (25, 25), (33, 32), (37, 44))   # two spurs, and the gully between them
    lv += line(8, ((15, 18),), 3, (0, 42), (2, 19), (6, 17), (13, 12), (20, 15), (27, 18), (35, 20), (37, 41))
    lv += line(9, ((16, 22),), 5, (0, 38), (2, 14), (5, 9), (9, 6), (13, 4), (16, N), (23, 4), (28, 7), (33, 10), (37, 34))
    lv += line(11, ((14, 24),), 3, (0, 30), (2, 8), (5, 4), (10, 1), (15, N), (24, 0), (30, 2), (36, 6), (38, 28))
    m = M(H, lv, [[GRASS] * W for _ in range(H)])
    for y in range(H):
        for x in range(W):
            if m.h[y][x] <= 8 and m.kind(x, y) != 'c': m.surf[x, y] = 'g'
    m.paint(28, 31, 31, 34, 'w', 0); m.paint(27, 32, 31, 33, 'w', 0)                          # the only water: a pool at the end of the canyon
    for s in STAIRS: C.stairs(m, *s)
    return m


def dress(m):
    free = lambda x, y: m.kind(x, y) == 'g' and (x, y) not in m.over
    def scrub(*pts):
        for x, y in pts:
            if free(x, y): m.over[x, y] = 0x0D
    scrub((4, 49), (5, 49), (5, 50), (6, 50), (12, 53), (13, 53), (13, 54), (33, 50), (34, 50), (34, 51), (25, 41), (26, 41), (26, 40), (30, 37), (31, 37), (8, 43), (9, 43), (9, 44), (15, 22), (15, 23), (18, 25),
          (4, 24), (5, 24), (27, 21), (28, 21), (24, 24), (12, 47), (28, 45), (29, 45))
    for x, y in ((8, 48), (24, 50), (31, 47), (16, 46), (13, 43), (24, 37), (27, 39), (32, 40), (14, 30), (19, 19), (14, 17), (8, 22), (3, 27), (25, 19), (33, 24), (13, 8), (24, 9), (29, 12), (36, 52), (2, 53), (20, 53), (32, 36)):
        if free(x, y): m.over[x, y] = 0xE0
        elif m.kind(x, y) == 'r' and (x, y) not in m.over: m.over[x, y] = 0xE1
    return m


def picture():
    m = dress(build()); g = m.build()
    out = Image.new('RGB', (W * 16, H * 16))
    for y in range(H):
        for x in range(W): out.paste(PK.img(g[y][x]).copy().convert('RGB'), (x * 16, y * 16))
    out = swap(out, table(SAND, SANDR))
    h = Tiles('holon')
    for x, y in ((17, 8), (22, 8), (17, 4), (22, 4)):
        if m.kind(x, y) == 'c': continue
        for mm, yy in ((0x35A, y - 1), (0x35C, y)):
            a = h.img(mm, (1,)).copy(); px = a.load(); bg = {tuple(h.pal(2)[k]) for k in (12, 13, 14, 15)}
            for j in range(16):
                for i in range(16):
                    if px[i, j][3] and px[i, j][:3] in bg: px[i, j] = (0, 0, 0, 0)
            out.paste(a, (x * 16, yy * 16), a)
    for p in (('brendan/walking', 18, 49, 1), ('hiker', 22, 39, 0), ('black_belt', 17, 21, 0), ('camper', 6, 25, 0)): person(out, *p)
    return m, out


NOTES = ((1, 20, 45, 'Up from the sand flats'), (2, 13, 35, 'A narrow path along the cliff'), (3, 6, 34, 'Up the western spur'), (4, 12, 29, 'Down again'), (5, 15, 24, 'Along a gully between two spurs'),
         (6, 19, 12, 'A long stair to the standing stones'), (7, 29, 38, 'A blind canyon, with the only water'), (8, 27, 22, 'The far spur: seen now, climbed later'))


def sheet():
    m, new = picture(); import mock_route as R
    old = R.picture('warm'); pad, top, side = 30, 190, 420
    o = Image.new('RGB', (pad * 4 + 640 * 2 + side, top + H * 16 + pad), (24, 26, 34)); d = ImageDraw.Draw(o)
    d.text((pad, 22), 'Harsher the further north', font=font(44, True), fill='white')
    for x, im, t, b in ((pad, old, 'Route 402, as picked', 'Gold grass and trees in the south, bare rock by the mountain.'), (pad * 2 + 640, new, 'The north, an example', 'Sand underfoot, broken cliffs, and a way that climbs, drops and climbs again.')):
        d.text((x, 88), t, font=font(34, True), fill=(255, 210, 90)); paragraph(d, x, 134, b, font(22), 636, (206, 212, 226), 1.2); o.paste(im, (x, top))
    x0 = pad * 3 + 1280; y = top
    d.text((x0, 88), 'The way through', font=font(34, True), fill=(255, 210, 90))
    for n, cx, cy, t in NOTES:
        px, py = pad * 2 + 640 + cx * 16 + 8, top + cy * 16 + 8
        for X, Y in ((px, py), (x0 + 18, y + 16)):
            d.ellipse((X - 17, Y - 17, X + 17, Y + 17), fill=(24, 26, 34), outline=(255, 210, 90), width=3); d.text((X, Y), str(n), font=font(22, True), fill='white', anchor='mm')
        y = paragraph(d, x0 + 50, y + 2, t, font(24), side - 60, (206, 212, 226), 1.2) + 26
    o.save(os.path.join(OUT, 'north_rugged.png')); print(o.size)
    return m


if __name__ == '__main__':
    m = sheet(); print('warnings', [w for w in sorted(set(m.warn), key=str) if w[0] != 'clamp'])
