"""The three lakes (phase 10): Rasa, Ingat and Tekad, the greenest places in Tiksi, and the cave on each one's island.

Nothing dry ever touches them (they're reached by warps), so they use General's own green palettes and not Tiksi's. Every piece is General's, and the second tileset is only there for the owner to paint with.

usage: .venv/bin/python -B dev_scripts/tiksi/lakes.py <folder>       draws the maps
       .venv/bin/python -B dev_scripts/tiksi/lakes.py --install
"""
import math, random, sys
from tk import Tiles
from south import Land, GRASS, SEA, N
from cavern import Room, SKIN, picture, write_map, Derived

W, H = 40, 36
CAVE = """
#################
#################
#################
#################
#####.......#####
####.........####
###....+++....###
###...++g++...###
###...++s++...###
###...........###
###...........###
####.........####
#####.......#####
######..e..######
#################
#################
"""


def lake(name):
    r = random.Random({'Rasa': 3, 'Ingat': 8, 'Tekad': 21}[name]); cx, cy, rx, ry, ix, iy = {'Rasa': (18, 19, 12, 10, 18, 19), 'Ingat': (20, 21, 15, 8, 25, 20), 'Tekad': (20, 21, 12, 9, 19, 20)}[name]
    if name == 'Rasa': shelves, flat = (((0, 5), (9, 3), (28, 4), (34, N)),), (((15, 21),),)
    if name == 'Ingat': shelves, flat = (((0, 9), (7, 7), (18, 8), (30, 7), (35, 10)), ((0, 4), (12, 3), (26, 5))), (((8, 14),), ())
    if name == 'Tekad': shelves, flat = (((0, 12), (6, 9), (14, 8), (27, 9), (33, 13)), ((0, 7), (10, 4), (29, 5), (34, 8)), ((0, 3), (14, N), (30, 2))), (((28, 32),), (), ())
    L = Land(W, H, shelves, 5, flat, [3] + [2] * (len(shelves) - 1)); L.warn = []
    wob = [r.uniform(-1, 1) for _ in range(6)]
    def inside(x, y, rx, ry, ox, oy, k=.09):
        a = math.atan2(y - oy, x - ox); q = 1 + k * sum(w * math.sin((i + 2) * a + i) for i, w in enumerate(wob)) / 2
        return ((x - ox) / (rx * q)) ** 2 + ((y - oy) / (ry * q)) ** 2 <= 1
    water = {(x, y) for x in range(W) for y in range(H) if inside(x, y, rx, ry, cx, cy)}
    land = {(x, y) for x, y in water if inside(x, y, 6.2, 5.2, ix, iy, .05)}
    def smooth(s):                                            # no squares of water or land one square thin
        while True:
            bad = {c for c in s if ((c[0] - 1, c[1]) not in s and (c[0] + 1, c[1]) not in s) or ((c[0], c[1] - 1) not in s and (c[0], c[1] + 1) not in s)}
            if not bad: return s
            s = s - bad
    water, land = smooth(water), smooth(land); sea = water - land
    for x, y in sea:
        if L.kind(x, y) == 'g' and L.m.h[y][x] == 0: L.sea.add((x, y)); L.m.base[y][x] = SEA
        else: L.warn.append(('lake into a cliff', x, y))
    for x, y in list(L.sea):                                                   # a rim of sand
        for a in (-1, 0, 1):
            for b in (-1, 0, 1):
                if L.inside(x + a, y + b) and (x + a, y + b) not in L.sea and L.kind(x + a, y + b) == 'g': L.sand.add((x + a, y + b))
    rock = [(ix - 2 + i, iy - 3 + j) for j in range(4) for i in range(5)]
    ids = ((0x68, 0x69, 0x69, 0x69, 0x6A), (0x70, 0x71, 0x71, 0x71, 0x72), (0x78, 0x79, 0x9F, 0x79, 0x7A), (0x90, 0x91, 0xA7, 0x91, 0x92))
    for k, c in enumerate(rock): L.over[c] = ids[k // 5][k % 5]; L.solid.add(c); L.sand.discard(c)
    L.mouth = (ix, iy); L.solid.discard(L.mouth); L.door = None
    if name != 'Rasa':                                        # in from the cliff to the north
        dx = {'Ingat': 11, 'Tekad': 30}[name]; y = max(y for y in range(H) if L.kind(dx, y) == 'c' and (y + 1 < H and L.kind(dx, y + 1) == 'g') and L.m.h[y + 1][dx] == 0)
        L.over[dx, y - 1], L.over[dx, y] = 0x9F, 0xA7; L.door = (dx, y); L.keep |= {(dx + a, y + b) for a in (-1, 0, 1) for b in (1, 2, 3)}
    else: L.keep |= {(x, y) for x in range(28, 40) for y in (19, 20)}; L.way((31, 19), (38, 19)) if 0 else None
    near = {(x + a, y + b) for x, y in L.sea for a in range(-2, 3) for b in range(-2, 3)} if name != 'Ingat' else {(x + a, y + b) for x, y in L.sea for a in (-1, 0, 1) for b in (-1, 0, 1)}
    L.keep |= near | {c for c in land}
    for y in range(0, H, 2):                                  # trees: thick at the edges, loose by the water
        for x in range(0, W, 2):
            edge = min(x, y, W - 2 - x, H - 2 - y)
            if edge < 2 or r.random() < (.62 if edge < 5 else .2): L.tree(x, y)
    for _ in range(26):
        x, y = r.randrange(2, W - 4), r.randrange(2, H - 3)
        L.tall(x, y, r.choice((3, 4, 5)), r.choice((2, 2, 3)))
    for _ in range({'Rasa': 150, 'Ingat': 40, 'Tekad': 14}[name]):
        x, y = r.randrange(1, W - 1), r.randrange(1, H - 1)
        if L.free(x, y): L.over[x, y] = 4
    if name == 'Tekad':
        for _ in range(16):
            x, y = r.randrange(2, W - 2), r.randrange(8, H - 2)
            if L.free(x, y) and (x, y) not in L.keep: L.over[x, y] = 0xE0; L.solid.add((x, y))
    return L


def result(name):
    L = lake(name); g = L.build(); at = Tiles('petalburg').p.p.attrs
    def cell(x, y):
        if (x, y) in L.solid: return 1, 0
        if (x, y) in L.sea: return 0, 1
        if (x, y) in (L.mouth, L.door): return 0, 3
        return (0, 3) if L.kind(x, y) == 'g' else (1, 0)
    return L, g, [[cell(x, y) for x in range(W)] for y in range(H)]


def reach(L, c, start, swim=True):
    seen, q = {start}, [start]
    while q:
        x, y = q.pop()
        for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if L.inside(a, b) and (a, b) not in seen and not c[b][a][0] and (swim or c[b][a][1] != 1): seen.add((a, b)); q.append((a, b))
    return seen


if __name__ == '__main__':
    t = Tiles('petalburg')
    for n in ('Rasa', 'Ingat', 'Tekad'):
        L, g, c = result(n); start = (L.door[0], L.door[1] + 1) if L.door else (38, 19); s = reach(L, c, start); f = {(x, y) for y in range(H) for x in range(W) if not c[y][x][0]}
        print(n, 'door', L.door, 'mouth', L.mouth, 'reached', len(s), 'of', len(f), L.mouth in s, 'on foot', L.mouth in reach(L, c, start, False), set(w[0] for w in L.warn), max(v for r in g for v in r) < 512)
        if '--install' in sys.argv: write_map('Lake' + n, g, c, [0x1D4 | 1 << 10, 0x1D5 | 1 << 10, 0x1DC | 1 << 10, 0x1DD | 1 << 10])
        else: picture(t, g).save(f'{sys.argv[1]}/lake_{n}.png')
    r = Room(CAVE, SKIN['brown'], 4); e = r.mat(*r.one('e')); print('cave', r.w, r.h, e, r.find('g')); ids, col = r.cells()
    if '--install' in sys.argv: write_map('LakeCave', ids, col, [SKIN['brown']['floor'] | 1 << 10] * 4)
    else: picture(Tiles('cave'), ids).save(f'{sys.argv[1]}/lake_cave.png')
