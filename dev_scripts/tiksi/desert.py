"""Route 403, the desert (phase 6), and its tileset.

gTileset_TiksiDesert is gTileset_Tiksi's own pieces under the same numbers (0x200-0x2BF, so touching maps agree), then
  0x2C0-   deep sand: gTileset_Desert's nine pieces in Tiksi's sand, and four inner corners made from them
  0x2D0-   ruins up to their necks in sand. Nobody knows who built them. Each is a plan of walls that `ruin` raises, breaks, buries and cuts into squares
Palettes 06 and 08 are the new ones. Near the edges of the map use only 0x200-0x2BF and the main tileset.

Cacti (25 December 2026): dev_scripts/tiksi_cacti/install.py patches the cacti into gTileset_Tiksi and gTileset_TiksiDesert (metatiles 0x207,
0x20B-0x20F, tiles after the last used one, palettes 08 / 06 indices 5-8 and 10-15) and onto Route 403 and the West Face. Running this with --install
rewrites them from scratch, so run `.venv/bin/python -B dev_scripts/tiksi_cacti/install.py --write` again afterwards.

usage: .venv/bin/python -B dev_scripts/tiksi/desert.py <picture.png> [--walk]     draws the route
       .venv/bin/python -B dev_scripts/tiksi/desert.py --install                   writes the tileset and the map
"""
import hashlib, io, json, math, os, random, struct, sys
import tileset as T
from tk import ROOT, OUT, snap, tsio
from north import Harsh, scatter
from south import N
from PIL import Image, ImageDraw

DEEP, RUINS = 0x2C0, 0x2D0
SANDPAL, STONEPAL = 6, 8
MB_DEEP_SAND = 0x22
NAMES9 = ('nw', 'n', 'ne', 'w', '', 'e', 'sw', 's', 'se')
STONE = {1: (248, 232, 184), 2: (224, 200, 144), 3: (200, 168, 112), 4: (160, 128, 88), 5: (120, 88, 64), 6: (80, 56, 48), 9: T.SAND[12], 10: T.SAND[13], 11: T.SAND[14], 12: T.SAND[15]}

# plans: one letter a square. '#' a wall, 'O' a column, '=' a column lying down, '(' the round tower (3 x 3, its middle marked)
PLANS = {
    'hall': ('####.##', '#.....#', '......#', '#..O...', '#.....#', '##.####'),
    'corner': ('###.', '#...', '#.O.', '....'),
    'wall': ('##.###',),
    'colonnade': ('O.O..O',),
    'tower': ('...', '.(.', '...'),
    'stub': ('#.', '##'),
}


def noise(seed):
    r = random.Random(seed); v = {}
    def f(x, y):
        a, b = math.floor(x), math.floor(y); u, w = x - a, y - b; g = lambda i, j: v.setdefault((i, j), r.random()); u, w = u * u * (3 - 2 * u), w * w * (3 - 2 * w)
        return (g(a, b) * (1 - u) + g(a + 1, b) * u) * (1 - w) + (g(a, b + 1) * (1 - u) + g(a + 1, b + 1) * u) * w
    return f


def ruin(plan, seed):
    """-> slots {(x, y): colour} with a margin of one square all round, squares it stands on. A height field: each square of the plan rises, and what's south of it is drawn over it"""
    H, W = len(plan), len(plan[0]); n1, n2 = noise(seed), noise(seed + 1); wall, kind = {}, {}
    at = lambda i, j: plan[j][i] if 0 <= i < W and 0 <= j < H else '.'
    def put(x, y, h, k):
        if h > wall.get((x, y), 0): wall[x, y] = h; kind[x, y] = k
    for j in range(H):
        for i in range(W):
            c = plan[j][i]; X, Y = i * 16, j * 16
            if c == '#':                                                                     # walls are 9 thick, along the middle of their squares, and join their neighbours
                for y in range(16):
                    for x in range(16):
                        mx, my = 3 <= x <= 12, 5 <= y <= 14
                        if mx and my or my and (x < 3 and at(i - 1, j) == '#' or x > 12 and at(i + 1, j) == '#') or mx and (y < 5 and at(i, j - 1) == '#' or y > 14 and at(i, j + 1) == '#'):
                            e = min([9] + [x - 2 for _ in [0] if at(i - 1, j) != '#' and my] + [13 - x for _ in [0] if at(i + 1, j) != '#' and my])
                            h = 17 * n1((X + x) / 22, (Y + y) / 30) + 2; h = min(h, 4 + e * 2.2); put(X + x, Y + y, int(h / 4) * 4 + 1 if h > 3 else 0, 'wall')
            elif c == 'O':
                t = 8 + int(14 * n2(i * 3.7, j * 2.9))
                for y in range(16):
                    for x in range(16):
                        if ((x - 7.5) / 6) ** 2 + ((y - 9) / 4) ** 2 < 1: put(X + x, Y + y, t, 'column')
            elif c == '=':
                for y in range(16):
                    for x in range(16):
                        u = y - 9
                        if abs(u) < 5.5 and not (at(i - 1, j) != '=' and x < 2) and not (at(i + 1, j) != '=' and x > 12 + (y % 3)): put(X + x, Y + y, int(4 + 5 * math.sqrt(1 - (u / 5.6) ** 2)), 'drum')
            elif c == '(':
                for y in range(-16, 32):
                    for x in range(-16, 32):
                        d = math.hypot(x - 7.5, (y - 8) * 1.05); a = math.atan2(y - 8, x - 7.5)
                        if d < 22.5: put(X + x, Y + y, int((8 + 24 * n1(a * 1.7 + 9, 1.5) + 4 * (y < 8)) / 4) * 4 + 1 if d > 15.5 else 1, 'tower' if d > 15.5 else 'inside')
    sand = {}
    for y in range(-16, H * 16 + 16):                                                        # sand piles up against them, more on the windward (left) side
        for x in range(-16, W * 16 + 16):
            near = max((wall.get((x + a, y + b), 0) and (1 - math.hypot(a * (.8 if a > 0 else 1.3), b) / 8) for a in range(-7, 9, 2) for b in range(-7, 8, 2)), default=0)
            if near > 0: sand[x, y] = near * (3 + 7 * n2(x / 13, y / 13))
    o = {}; joint = lambda q, m: q % m == 0
    ht = lambda x, y: max(wall.get((x, y), 0), int(sand.get((x, y), 0)))
    for y in range(-16, H * 16 + 16):
        for x in range(-16, W * 16 + 16):
            w, s = wall.get((x, y), 0), int(sand.get((x, y), 0)); h = max(w, s); k = kind.get((x, y))
            if not h: continue
            if w > s:
                up, lf, rt, dn = (wall.get(p, 0) for p in ((x, y - 1), (x - 1, y), (x + 1, y), (x, y + 1)))
                if k == 'inside': c = 11 if (x + y) % 5 else 10
                else:
                    c = 2 if (x * 7 + y * 3) % 23 else 3
                    if lf < w or up < w: c = 1
                    if rt < w: c = 3
                    if k == 'column': c = 1 if lf < w or up < w and x % 16 < 10 else 3 if rt < w or dn < w else 2
                    if k in ('wall', 'tower') and (joint(x + (y // 6) * 5, 11) or joint(y, 6)) and c == 2: c = 3
                    if k == 'drum': c = 1 if y % 16 < 7 else 2 if y % 16 < 11 else 3 if y % 16 < 13 else 4
                    if k == 'drum' and x % 9 == 0: c = min(5, c + 1)
                o[x, y - h] = c
                for z in range(ht(x, y + 1), h):                                             # the face you see, course by course
                    q = h - z; yy = y - z
                    c = 4 if rt < z and k != 'column' else 3
                    if k in ('wall', 'tower'):
                        row = z // 4; c = 5 if z % 4 == 0 or joint(x + row * 5, 10) else c
                        if z % 4 == 3 and c == 3: c = 2
                    if k == 'column': u = (x % 16) - 7.5; c = 2 if u < -2.5 else 3 if u < 1.5 else 4 if u < 4 else 5; c = min(5, c + 1) if z % 7 == 0 else c
                    if z <= ht(x, y + 1) + 1 and c < 5: c += 1
                    if lf < z and k != 'column' and c in (2, 3, 4): c = 2
                    o[x, yy] = c
            else:
                g = sand.get((x - 2, y), 0) - sand.get((x + 2, y), 0); c = 9 if g < -.7 else 11 if g > .9 else 10
                if sand.get((x, y), 0) < 1.6: c = 11 if (x * 5 + y * 3) % 7 < 2 else None
                for z in range(int(sand.get((x, y + 1), 0)), h + 1):
                    if c: o[x, y - z] = c
    shade = {}                                                                               # a shadow on the ground, to the right
    for (x, y), w in wall.items():
        if w > 6 and kind[x, y] != 'inside':
            for d in range(1, min(6, w // 3)):
                p = (x + d, y + d // 2)
                if p not in wall and p not in o: shade[p] = 12 if (p[0] + p[1]) % 2 or d < 3 else 11
    o = {**shade, **o}; stand = {(x // 16, y // 16) for (x, y), w in wall.items() if w > sand.get((x, y), 0) - 1 and w > 2}
    return o, stand


class Desert:
    folder = 'tiksi_desert'
    def __init__(s):
        keep = T.META[:DEEP - 512]; used = {e & 1023 for m in keep for e in m if e & 1023 >= 512}
        s.metas, s.at = [tuple(m) for m in keep], list(T.ATTR[:DEEP - 512]); s.metas += [(0,) * 8] * (DEEP - 512 - len(s.metas)); s.at += [0] * (DEEP - 512 - len(s.at))
        blank = [[0] * 8 for _ in range(8)]; s.tiles = [T.TILES[i] if 512 + i in used else blank for i in range(max(used) - 511)]; s.free = [i for i in range(1, len(s.tiles)) if 512 + i not in used]
        s.index = {}
        for i, t in enumerate(s.tiles): s.index.setdefault(bytes(v for r in t for v in r), i)
        s.pals = [list(p) for p in T.PALS]
        for n in (6, 8, 10): s.pals[n] = [(0, 0, 0)] * 16
        D = tsio.Tileset('secondary/desert'); G = tsio.Tileset('primary/general')
        for i, v in {1: T.SAND[12], 2: T.SAND[13], 3: T.SAND[14], 4: T.SAND[15]}.items(): s.pals[SANDPAL][i] = snap(v)
        for i, v in STONE.items(): s.pals[STONEPAL][i] = snap(v)
        slot = {11: 1, 12: 2, 13: 3, 14: 4}; art = {}
        for k, q in enumerate(NAMES9):
            m = D.metatiles[DEEP_FROM[k] - 512]; o = [[0] * 16 for _ in range(16)]
            for i, e in enumerate(m):
                t = (G.tiles[e & 1023] if e & 1023 < 512 else D.tiles[(e & 1023) - 512]) if e else None
                for y in range(8) if t else ():
                    for x in range(8):
                        v = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                        if v: o[(i >> 1 & 1) * 8 + y][(i & 1) * 8 + x] = slot.get(v, 2)
            art[q] = o
        for q in ('nw', 'ne', 'sw', 'se'):                                                   # an inner corner: ordinary sand only where both its edges are
            a, b, c = art[q[0]], art[q[1]], art['']
            art['i' + q] = [[a[y][x] if a[y][x] != c[y][x] and b[y][x] != c[y][x] else c[y][x] for x in range(16)] for y in range(16)]
        s.deep = {k: s.add(o, SANDPAL, 0x1000 | MB_DEEP_SAND, None) for k, o in art.items()}
        s.metas += [(0,) * 8] * (RUINS - 512 - len(s.metas)); s.at += [0] * (RUINS - 512 - len(s.at)); s.ruins = {}
        ground = T.NORTH[0x001]
        for k, (name, plan) in enumerate(PLANS.items()):
            o, stand = ruin(plan, 40 + k * 7); cells = {}
            for j in range(-1, len(plan) + 1):
                for i in range(-1, len(plan[0]) + 1):
                    a = [[o.get((i * 16 + x, j * 16 + y)) or 0 for x in range(16)] for y in range(16)]
                    if any(map(any, a)): cells[i, j] = (s.add(a, STONEPAL, 0x1000 if (i, j) in stand else s.at[ground - 512] & 255, ground), (i, j) in stand)
            s.ruins[name] = cells

    def tile(s, px):
        for f in range(4):
            q = [r[::-1] if f & 1 else r for r in (px[::-1] if f & 2 else px)]; b = bytes(v for r in q for v in r)
            if b in s.index: return 512 + s.index[b] | f << 10
        i = s.free.pop(0) if s.free else len(s.tiles)
        if i == len(s.tiles): s.tiles.append(None)
        s.tiles[i] = [list(r) for r in px]; s.index[bytes(v for r in px for v in r)] = i; return 512 + i

    def add(s, art, pal, at, under):
        q = [s.tile([r[(i & 1) * 8:(i & 1) * 8 + 8] for r in art[(i >> 1) * 8:(i >> 1) * 8 + 8]]) for i in range(4)]; e = [v | pal << 12 if v & 1023 != 512 else 0 for v in q]
        m = tuple(e) + (0,) * 4 if under is None else tuple(T.META[under - 512][:4]) + tuple(e)
        for i in range(DEEP - 512, len(s.metas)):
            if s.metas[i] == m and s.at[i] == at: return 512 + i
        s.metas.append(m); s.at.append(at); return 511 + len(s.metas)

    def view(s):
        v = T.Set(); v.tiles.update({512 + i: t for i, t in enumerate(s.tiles)}); v.mt = v.mt[:512] + s.metas; v.at = v.at[:512] + s.at; v.pal = v.pal[:6] + s.pals[6:]; return v

    def save(s):
        d = os.path.join(T.D, 'secondary', s.folder); log = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'installed.json'); had = json.load(open(log)); h = lambda b: hashlib.sha1(b).hexdigest()
        rows = -(-len(s.tiles) // 16); im = Image.new('P', (128, rows * 8)); px = im.load()
        for i, q in enumerate(s.tiles):
            for y in range(8):
                for x in range(8): px[i % 16 * 8 + x, i // 16 * 8 + y] = q[y][x]
        im.putpalette([v for c in s.pals[STONEPAL] for v in c]); b = io.BytesIO(); im.save(b, 'PNG', bits=4)
        out = {'tiles.png': b.getvalue(), 'metatiles.bin': b''.join(struct.pack('<8H', *m) for m in s.metas), 'metatile_attributes.bin': struct.pack('<%dH' % len(s.at), *s.at)}
        for i, p in enumerate(s.pals): out[f'palettes/{i:02d}.pal'] = T.jasc(p).encode()
        for f, b in out.items():
            k = f'secondary/{s.folder}/{f}'
            if os.path.exists(f'{d}/{f}') and h(open(f'{d}/{f}', 'rb').read()) not in (had.get(k), h(b)): sys.exit(k + ' was edited since it was last written, so nothing was changed')
        os.makedirs(d + '/palettes', exist_ok=True)
        for f, b in out.items(): open(f'{d}/{f}', 'wb').write(b); had[f'secondary/{s.folder}/{f}'] = h(b)
        json.dump(had, open(log, 'w'), indent=1)


DEEP_FROM = (0x248, 0x249, 0x24A, 0x250, 0x251, 0x252, 0x258, 0x259, 0x25A)


# ---- the route ---------------------------------------------------------------------------------------------------------------------------------
def route403():
    """30 x 90. From the West Face's canyon in the south to the shrine in the north, over four shelves and down off one of them; Route 404 is east of the top one"""
    a = ((0, 95), (11, 84), (12, 79), (17, 84), (18, 95))
    b = ((0, 66), (3, 63), (9, 59), (14, 62), (18, 66), (20, 73), (21, 81), (23, 95))
    c = ((0, 45), (3, 42), (8, 44), (10, 47), (17, 43), (19, 40), (25, 43), (28, 46))
    d = ((0, 25), (4, 28), (9, 24), (13, 22), (17, 27), (21, 24), (28, 20))
    e = ((0, 13), (3, 9), (7, 6), (12, 3), (19, 3), (21, 5), (24, 7), (27, 6))
    L = Harsh(30, 90, (a, b, c, d, e), 403, (((0, 29),), ((3, 8), (17, 29)), ((4, 8), (10, 16), (19, 24)), ((21, 27),), ((11, 19), (26, 29))), (3, 3, 2, 3, 2)); L.deep = set(); L.placed = []
    return L


def deep(L, *boxes):
    for x0, y0, x1, y1 in boxes:
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if L.kind(x, y) == 'g' and (x, y) not in L.over: L.deep.add((x, y))


def place(L, D, name, x, y):
    """(x, y): where the plan's first letter goes"""
    cells = D.ruins[name]
    if not all(L.free(x + i, y + j) and (x + i, y + j) not in L.deep for (i, j), (m, s) in cells.items() if s or L.inside(x + i, y + j)): L.warn.append(('no room for', name, x, y)); return
    for (i, j), (m, s) in cells.items():
        L.over[x + i, y + j] = m
        if s: L.solid.add((x + i, y + j))


def result(D):
    L = route403(); furnish(L, D)
    F = {p for p in L.deep if L.inside(*p)}
    while True:                                                                              # nowhere thinner than two squares, or there is no piece for it
        I = lambda x, y: (x, y) in F or not L.inside(x, y)
        bad = {(x, y) for x, y in F if not (I(x - 1, y) or I(x + 1, y)) or not (I(x, y - 1) or I(x, y + 1)) or not any(all(I(x + i + a, y + j + b) for a in (0, 1) for b in (0, 1)) for i in (-1, 0) for j in (-1, 0))}
        if not bad: break
        F -= bad
    for x, y in F:
        k = ''.join(q for q, p in (('n', (x, y - 1)), ('s', (x, y + 1)), ('w', (x - 1, y)), ('e', (x + 1, y))) if not I(*p))
        if not k: k = next(('i' + q for q, (i, j) in {'nw': (-1, -1), 'ne': (1, -1), 'sw': (-1, 1), 'se': (1, 1)}.items() if not I(x + i, y + j)), '')
        if k not in D.deep: L.warn.append(('deep sand', x, y, k)); continue
        L.over[x, y] = D.deep[k]
    L.sandy = F; g = L.build(); cells = L.cells(g, START); return L, g, cells


START = ((14, 89), (29, 11))


def furnish(L, D):
    L.clear((14, 89), (14, 73), (4, 73), (4, 54), (3, 54), (3, 49), (5, 49), (5, 36), (9, 36), (9, 33), (13, 33), (13, 51), (19, 51), (19, 54), (26, 54), (26, 46), (21, 46), (21, 33), (26, 33), (26, 28), (22, 28), (22, 16), (19, 16), (19, 13), (15, 13), (15, 4))
    L.clear((19, 13), (25, 13), (25, 11), (28, 11)); L.way((28, 10), (28, 12))
    L.mouth(15, 3); L.keep |= {(x, y) for x in range(12, 20) for y in range(4, 8)}
    for n, x, y in (('hall', 4, 13), ('tower', 2, 31), ('wall', 9, 29), ('wall', 22, 59), ('corner', 25, 68), ('corner', 11, 66), ('colonnade', 2, 77), ('stub', 27, 81)): place(L, D, n, x, y)
    for x, y in ((17, 75),):
        if L.free(x, y): L.over[x, y] = 3; L.solid.add((x, y))
        else: L.warn.append(('no room for a sign', x, y))
    L.scree(9, 53, 3, 5); L.scree(16, 34, 3, 9)
    deep(L, (13, 14, 18, 18), (8, 9, 13, 11), (10, 34, 15, 41), (7, 38, 12, 41), (18, 29, 20, 37), (1, 37, 4, 39), (15, 53, 20, 56), (19, 55, 24, 57), (25, 61, 28, 66), (26, 73, 28, 78), (6, 68, 13, 72), (9, 70, 17, 74), (1, 49, 4, 52), (1, 79, 7, 83), (12, 80, 16, 83))
    was = L.free; L.free = lambda x, y: was(x, y) and (x, y) not in L.deep
    L.rim(bottom=False)
    for y in (*range(10, 14), *range(30, 34)): L.over.pop((29, y), 0); L.solid.discard((29, y))          # the second is Route 404's far side, under its climbing wall (phase 7)
    scatter(L, (1, 4, 28, 88), 46, 6)


if __name__ == '__main__':
    D = Desert(); v = D.view()
    if '--install' in sys.argv:
        from cavern import write_map, REPLACE
        L, g, c = result(D)
        if L.warn: sys.exit(str(L.warn))
        D.save(); REPLACE.add('Route403'); write_map('Route403', g, c, [T.NORTH.get(0x071, 0x071) | 1 << 10] * 4); sys.exit()
    import north, south
    real = T.Set; north.Set = south.Set = lambda: v
    L, g, c = result(D); print(len(D.tiles), 'tiles', hex(512 + len(D.metas)), L.warn)
    import north as NN
    W, wg, wc = NN.result('faces'); W.w = 30; rows = g + [r[:30] for r in wg[:8]]; im = south.draw(rows)
    q = ImageDraw.Draw(im, 'RGBA')
    import collections
    seen = L.flood(c, [START[0]]); print('reached', len(seen), 'door', (15, 4) in seen, 'Route 404', START[1] in seen)
    for x, y, why in ((14, 78, 'first stair'), (4, 62, 'second'), (5, 42, 'third'), (13, 46, 'down again'), (21, 39, 'fourth'), (22, 23, 'fifth')):
        k = [r[:] for r in c]; k[y][x] = k[y][x + 1] = (1, 0); print(why, 'is the only way' if (15, 4) not in L.flood(k, [START[0]]) else 'CAN BE AVOIDED')
    far = [(x, y) for y in range(90) for x in range(30) if g[y][x] >= DEEP and (y >= 84 or x >= 21 and y < 54)]; print('seen from next door:', far)
    if '--walk' in sys.argv:
        for y in range(L.h):
            for x in range(L.w):
                if c[y][x][0]: q.rectangle((x * 16, y * 16, x * 16 + 15, y * 16 + 15), fill=(255, 0, 0, 60))
    if '--grid' in sys.argv:
        for y in range(0, 98, 2): q.text((1, y * 16), str(y), fill=(0, 0, 160, 255))
        for k in (0, 30, 60, 88):
            for x in range(0, 30, 2): q.text((x * 16 + 2, k * 16), str(x), fill=(160, 0, 0, 255))
    im.save(sys.argv[1])
