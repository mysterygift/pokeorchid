"""Tanglyn's Mural Hall (phase 7): the museum's own room from gTileset_LilycoveMuseum, with six slabs of painted rock on its walls.

The figures are the game's own party icons of the five Regis, taken down to the pigments somebody could have dug up: soot, ochre, red earth, chalk and a little blue. The sixth slab has
been painted over, and only three rings show through.

usage: .venv/bin/python -B dev_scripts/tiksi/murals.py <picture.png>       the hall, and dev_scripts/tiksi/mockups/murals.png with both passes of the art
       .venv/bin/python -B dev_scripts/tiksi/murals.py --install
"""
import colorsys, hashlib, io, json, math, os, random, struct, sys
from tk import ROOT, OUT, snap, tsio
from PIL import Image

PAL = 11
ROCK = {1: (240, 224, 200), 2: (216, 192, 160), 3: (184, 152, 120), 4: (144, 112, 88), 5: (96, 72, 64)}                       # the slab, lit to dark
INK = {6: (56, 40, 40), 7: (104, 80, 72), 8: (152, 56, 40), 9: (200, 96, 56), 10: (216, 152, 56), 11: (240, 200, 96), 12: (248, 240, 224), 13: (88, 120, 152), 14: (136, 168, 184), 15: (200, 184, 168)}
NAMES = ('regieleki', 'registeel', 'regirock', 'regice', 'regidrago', 'hidden')
# each giant's own eyes, as a row of marks beside it
EYES = {'regieleki': ((0, 0), (2, 2), (4, 0), (1, 4), (3, 4)), 'registeel': ((0, 2), (2, 0), (2, 2), (2, 4), (4, 2), (0, 0), (4, 4)), 'regirock': ((0, 0), (0, 2), (0, 4), (2, 2), (4, 0), (4, 2), (4, 4)),
        'regice': ((2, 0), (0, 2), (2, 2), (4, 2), (2, 4)), 'regidrago': ((0, 0), (4, 0), (1, 2), (3, 2), (2, 4), (2, 0))}
TINT = {'regieleki': (11, 10, 13), 'registeel': (15, 7, 8), 'regirock': (9, 8, 10), 'regice': (14, 13, 12), 'regidrago': (9, 8, 12)}                # the pigments each is mostly painted in
W, H = 48, 32


def slab(k, second=True):
    r = random.Random(k * 7 + 3); o = [[0] * W for _ in range(H)]
    def rough(n, a): return [int(a * (math.sin(i * .6 + k) + math.sin(i * 1.7 + k * 2)) / 2 + r.choice((0, 0, 1))) for i in range(n)]
    t, b, l, e = rough(W, 1.2), rough(W, 1.3), rough(H, 1.2), rough(H, 1.2)
    In = lambda x, y: 0 <= x < W and 0 <= y < H and 1 + max(0, t[x]) <= y <= H - 4 - max(0, b[x]) and 1 + max(0, l[y]) <= x <= W - 3 - max(0, e[y])
    blot = [[r.random() for _ in range(W // 4 + 2)] for _ in range(H // 4 + 2)]
    for y in range(H):
        for x in range(W):
            if not In(x, y): continue
            if not second: o[y][x] = 2; continue
            n = blot[y // 4][x // 4] * .6 + blot[(y + 2) // 4][(x + 2) // 4] * .4; c = 2 if n > .34 else 3
            if not In(x, y - 1) or not In(x - 1, y): c = 1
            elif not In(x + 1, y) or not In(x, y + 1): c = 4
            elif not In(x, y + 2): c = 3
            o[y][x] = c
    if second:                                                                                         # thickness below and to the right
        for y in range(H - 1, 0, -1):
            for x in range(W - 1, 0, -1):
                if not o[y][x] and (o[y - 1][x] and In(x, y - 1) or y > 1 and o[y - 2][x] and In(x, y - 2)): o[y][x] = 5
                elif not o[y][x] and o[y][x - 1] and In(x - 1, y): o[y][x] = 5
    return o, In, r


def figure(name):
    im = Image.open(os.path.join(ROOT, 'graphics', 'pokemon', name, 'icon.png')); im = im.crop((0, 0, 32, 32)); bg = im.getpixel((0, 0)); n = int(name[4:] != '')
    pal = im.getpalette(); o = {}
    for y in range(32):
        for x in range(32):
            v = im.getpixel((x, y))
            if v == bg: continue
            c = [a / 255 for a in pal[v * 3:v * 3 + 3]]; o[x, y] = .3 * c[0] + .59 * c[1] + .11 * c[2], colorsys.rgb_to_hsv(*c)
    return o


def mural(k, second=True):
    name = NAMES[k]; o, In, r = slab(k, second); crack = set()
    x, y = r.randint(6, 40), 0
    while y < H:                                                                                       # one long crack
        crack.add((x, y)); x += r.choice((-1, 0, 0, 1)); y += 1
        if r.random() < .25: crack.add((x, y)); x += r.choice((-1, 1))
    if name == 'hidden':
        for cx, cy, c in ((13, 13, 8), (24, 17, 13), (35, 13, 10)):
            for y in range(H):
                for x in range(W):
                    d = math.hypot(x - cx, y - cy)
                    if In(x, y) and (4 <= d < 5.6 or d < 1.5): o[y][x] = c
        for y in range(3, H - 5):                                                                     # limewash, brushed on in a hurry
            for x in range(4, W - 5):
                w = math.sin(y * 1.9) * 2 + math.sin(x * .33 + y) * 1.5
                if In(x - 1, y) and In(x + 1, y) and x > 4 + w and x < W - 6 + w and (not second or r.random() > (.5 if o[y][x] > 5 else .05)): o[y][x] = 12 if (x + y * 7) % 11 > 2 or not second else 15
    else:
        light, mid, odd = TINT[name]; px = figure(name); vs = sorted(v for v, _ in px.values()); lo, hi = vs[len(vs) // 4], vs[len(vs) * 2 // 3]
        for (x, y), (v, hsv) in px.items():
            X, Y = x + 11, y - 1
            if not In(X, Y) or not In(X + 1, Y) or not In(X, Y + 1): continue
            edge = any((x + i, y + j) not in px for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))
            c = 6 if edge or v < lo * .75 else mid if v < lo * 1.15 else light if v < hi * 1.25 else odd if hsv[1] > .25 or name in ('regice', 'regidrago') else light
            if second:                                                                                # dabbed on, and flaking
                if not edge and r.random() < .07: continue
                if edge and r.random() < .12: c = 7
            o[Y][X] = c
        for i, (a, b) in enumerate(EYES[name]):
            for q in ((0, 0), (1, 0), (0, 1), (1, 1)):
                X, Y = 3 + a * 2 + q[0], 9 + b * 2 + q[1]
                if In(X, Y) and o[Y][X] < 6: o[Y][X] = 8 if not second or r.random() > .12 else 9
        for n in range(2):                                                                            # people, arms up, no taller than its foot
            X, Y = 5 + n * 5, 23 + (n == 1)
            for a, b in ((0, 0), (0, 1), (0, 2), (-1, 0), (1, 0), (-1, 3), (1, 3)):
                if In(X + a, Y + b): o[Y + b][X + a] = 6
            if In(X, Y - 1): o[Y - 1][X] = 8
    if second:
        for x, y in crack:
            if In(x, y): o[y][x] = 5 if o[y][x] < 6 else 7
            if In(x + 1, y) and (x + 1, y) not in crack and o[y][x + 1] < 6: o[y][x + 1] = 1
    return o


# ---- the hall ----------------------------------------------------------------------------------------------------------------------------------
KEEP = (0x202, 0x203, 0x204, 0x208, 0x209, 0x20A, 0x20B, 0x20C, 0x212, 0x213, 0x214, 0x228, 0x229, 0x22A, 0x22B, 0x22C, 0x230, 0x231, 0x232, 0x233, 0x23A, 0x23B, 0x23C, 0x23E, 0x23F, 0x240, 0x241, 0x242, 0x243, 0x244, 0x246,
        0x248, 0x249, 0x24A, 0x24C, 0x24D, 0x24F, 0x210, 0x252, 0x253, 0x254, 0x234, 0x238, 0x239, 0x216, 0x217)
FIRST = 0x290


class Hall:
    def __init__(s, second=True):
        M = tsio.Tileset('secondary/lilycove_museum'); s.P = tsio.Tileset('primary/building'); s.pals = [tsio.load_pal(f'{ROOT}/data/tilesets/secondary/lilycove_museum/palettes/{n:02d}.pal') for n in range(16)]
        used = {e >> 12 for i in KEEP for e in M.metatiles[i - 512]}; assert PAL not in used, used
        s.pals[PAL] = [(0, 0, 0)] + [snap({**ROCK, **INK}[i]) for i in range(1, 16)]; s.tiles, s.index = [[[0] * 8 for _ in range(8)]], {bytes(64): 0}
        s.metas, s.at = [(0,) * 8] * (FIRST - 512), [0] * (FIRST - 512)
        for i in KEEP: s.metas[i - 512] = tuple(e if e & 1023 < 512 else s.tile(M.tiles[(e & 1023) - 512]) ^ e & 0xc00 | e & 0xf000 for e in M.metatiles[i - 512]); s.at[i - 512] = M.attrs[i - 512]
        s.slabs = []
        for k in range(6):
            a = mural(k, second); ids = []
            for j in (0, 1):
                for i in (0, 1, 2):
                    e = []
                    for q in range(4):
                        x, y = i * 16 + (q & 1) * 8, j * 16 + (q >> 1) * 8; t = s.tile([r[x:x + 8] for r in a[y:y + 8]]); e.append(t | PAL << 12 if t & 1023 != 512 else 0)
                    s.metas.append(tuple(s.metas[(0x20B if j == 0 else 0x213) - 512][:4]) + tuple(e)); s.at.append(0x1000); ids.append(511 + len(s.metas))
            s.slabs.append(ids)
        if len(s.tiles) > 496: sys.exit('too many tiles')

    def tile(s, px):
        for f in range(4):
            q = [r[::-1] if f & 1 else r for r in (px[::-1] if f & 2 else px)]; b = bytes(v for r in q for v in r)
            if b in s.index: return 512 + s.index[b] | f << 10
        s.index[bytes(v for r in px for v in r)] = len(s.tiles); s.tiles.append([list(r) for r in px]); return 511 + len(s.tiles)

    def img(s, m):
        im = Image.new('RGB', (16, 16)); px = im.load(); M = s.P.metatiles[m] if m < 512 else s.metas[m - 512]
        for i, e in enumerate(M):
            t = s.P.tiles[e & 1023] if e & 1023 < 512 else s.tiles[(e & 1023) - 512]; p = s.pals[e >> 12] if e >> 12 > 5 else tsio.load_pal(f'{ROOT}/data/tilesets/primary/building/palettes/{e >> 12:02d}.pal')
            for y in range(8):
                for x in range(8):
                    v = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                    if v: px[(i & 1) * 8 + x, (i >> 1 & 1) * 8 + y] = tuple(p[v])
        return im

    def save(s):
        d = os.path.join(ROOT, 'data/tilesets/secondary/mural_hall'); os.makedirs(d + '/palettes', exist_ok=True); rows = -(-len(s.tiles) // 16); im = Image.new('P', (128, rows * 8)); px = im.load()
        for i, q in enumerate(s.tiles):
            for y in range(8):
                for x in range(8): px[i % 16 * 8 + x, i // 16 * 8 + y] = q[y][x]
        im.putpalette([v for c in s.pals[PAL] for v in c]); im.save(d + '/tiles.png', bits=4)
        open(d + '/metatiles.bin', 'wb').write(b''.join(struct.pack('<8H', *m) for m in s.metas)); open(d + '/metatile_attributes.bin', 'wb').write(struct.pack('<%dH' % len(s.at), *s.at))
        for n, p in enumerate(s.pals): open(f'{d}/palettes/{n:02d}.pal', 'w', newline='').write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(c) for c in p))


SIZE = (15, 14)
PLACES = ((1, 6, 0), (6, 6, 1), (11, 6, 2), (1, 0, 3), (11, 0, 4), (6, 0, 5))                                  # column, row and slab. The back wall holds the last three
DOOR = (7, 13)


def room(h):
    """two walls, one behind the other, and a way round both ends of the nearer one"""
    w, n = SIZE; g = [[0x202] * w for _ in range(n)]; c = [[(0, 3)] * w for _ in range(n)]
    def wall(y, x0, x1):
        for x in range(x0, x1):
            g[y][x], g[y + 1][x] = 0x20B, 0x213; c[y][x] = c[y + 1][x] = (1, 0)
            if y + 2 < n: g[y + 2][x] = 0x203
    wall(0, 0, w); wall(6, 1, w - 1)
    for x in range(1, w - 1): g[5][x] = 0x242 if x == 1 else 0x244 if x == w - 2 else 0x243; c[5][x] = (1, 0)
    for cx, cy, k in PLACES:
        for i, m in enumerate(h.slabs[k]): g[cy + i // 3][cx + i % 3] = m
    g[DOOR[1]][DOOR[0]] = 0x216; g[DOOR[1]][DOOR[0] + 1] = 0x217
    return g, c


def result(second=True):
    h = Hall(second); g, c = room(h); im = Image.new('RGB', (SIZE[0] * 16, SIZE[1] * 16))
    for y, r in enumerate(g):
        for x, m in enumerate(r): im.paste(h.img(m), (x * 16, y * 16))
    return h, g, c, im


if __name__ == '__main__':
    h, g, c, im = result(); print(len(h.tiles), 'tiles', hex(511 + len(h.metas)))
    if '--install' in sys.argv:
        from cavern import write_map
        h.save(); write_map('TanglynTown_MuralHall', g, c, [0, 0, 0, 0])
    else:
        im.resize((im.width * 3, im.height * 3), 0).save(sys.argv[1]); a = result(False)[3]; o = Image.new('RGB', (im.width * 2 + 16, im.height), (24, 26, 34)); o.paste(a, (0, 0)); o.paste(im, (im.width + 16, 0)); o.resize((o.width * 2, o.height * 2), 0).save(os.path.join(OUT, 'murals.png'))
