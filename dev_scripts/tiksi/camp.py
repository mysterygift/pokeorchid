"""gTileset_DrakeCamp (phase 7): Drake Base Camp's second tileset, also used by Mt. Drake's North Face, so that the two agree where they meet.

  0x200-0x2BF  gTileset_Tiksi's
  0x2C0-       the Centre, Mart and houses, as they were in gTileset_Lavaridge_Tiksi (they are the main tileset's tiles, in a palette whose windows light up at night: 06 here, 12 there).
               The Centre's and Mart's doors keep their numbers, 0x3A7 and 0x3AA
  after them   tents, a supply table and a ring of stones for a fire, in palette 08

usage: .venv/bin/python -B dev_scripts/tiksi/camp.py <picture.png>
       .venv/bin/python -B dev_scripts/tiksi/camp.py --install      writes the tileset, and the camp's map with the new numbers and the tents on it
"""
import json, math, os, random, shutil, struct, sys
import tileset as T
from tk import ROOT, OUT, snap, tsio
from desert import Desert
from PIL import Image

WINDOWS, GEAR = 6, 8
TOWN = (0x200, 0x249, 0x24B, 0x248, 0x24A, 0x24C, 0x24D, 0x24E, 0x24F, 0x354, 0x367, 0x36F, 0x377, 0x37F, 0x39E, 0x39F, 0x3A5, 0x3A6, 0x3B9)
DOORS = (0x3A7, 0x3AA)
COLOURS = {1: (248, 208, 144), 2: (232, 160, 88), 3: (200, 112, 64), 4: (144, 72, 56), 5: (184, 208, 184), 6: (128, 168, 152), 7: (88, 128, 120), 8: (56, 80, 88), 9: (48, 40, 56), 10: (248, 240, 216), 11: (208, 184, 136), 12: (160, 120, 80), 13: (104, 72, 56),
           14: (248, 232, 120), 15: T.SAND[15]}
W, H = 48, 48


def tent(cloth, second=True):
    """3 x 3 squares. The ridge runs away from you and the flaps are tied back"""
    a, b, c, d = cloth; o = [[0] * W for _ in range(H)]; cx, hw, up, y0, y1 = 23.5, 19, 23, 18, 43
    if not second:
        for y in range(8, 44):
            for x in range(W):
                if abs(x - cx) < (y - 8) * .55: o[y][x] = b
                if y > 24 and abs(x - cx) < (y - 24) * .28: o[y][x] = 9
        return o
    def put(x, y, v):
        if 0 <= x < W and 0 <= y < H: o[y][x] = v
    for y in range(y0 + 4, y1 + 2):                                             # shadow
        for x in range(int(cx + hw) - 1, int(cx + hw) + 4 - max(0, (y0 + 9 - y) // 2)): put(x, y, 15)
    sag = lambda u, t: 1.6 * math.sin(math.pi * t) * u                          # the ridge dips a little between its poles
    for k in range((y1 - y0) * 4):                                              # the two slopes, from the back to the front
        y = y0 + k / 4; t = k / ((y1 - y0) * 4)
        for x in range(W):
            u = abs(x - cx) / hw
            if u > 1: continue
            z = up * (1 - u) ** .92 - sag(1 - u, t); left = x < cx; seam = int(t * 30) % 10 == 0
            v = (a if u < .16 else b if t > .06 else a) if left else (b if u < .1 else c)
            if left and .5 < u < .56: v = a
            if seam: v = c if left else d
            if u > .93: v = c if left else d
            put(x, int(y - z), v)
    for x in range(W):                                                          # the front
        u = abs(x - cx) / hw
        if u > 1: continue
        top = y1 - up * (1 - u) ** .92
        for y in range(int(top), y1 + 1):
            h = (y - top) / max(1, y1 - top); gap = (y - (y1 - up + 5)) * .36
            v = b if x < cx else c
            if abs(x - cx) < gap: v = 9 if abs(x - cx) < gap - 1 or y < y1 - 8 else 13
            elif abs(x - cx) < gap + 1.6: v = a if x < cx else b
            if y <= top + 1: v = a if x < cx else b
            if y == y1: v = d
            put(x, y, v)
    for x in (int(cx), int(cx) + 1): put(x, y1 - up - 1, 12); put(x, y1 - up - 2, 11)                             # the pole
    for s in (-1, 1):                                                           # pegs
        x = int(cx + s * (hw + 2)); put(x, y1 + 1, 13); put(x, y1, 12); put(int(cx + s * hw), y1 - 1, 10)
    for x, y in ((17, y1 - 1), (18, y1 - 1), (19, y1), (27, y1), (28, y1 - 1), (21, y1 - 2), (25, y1 - 2)): put(x, y, 12)   # a bedroll by the door
    return o


def table(second=True):
    """2 x 1 squares, and the goods standing up into the row above: 32 x 32"""
    o = [[0] * 32 for _ in range(32)]
    def box(x0, y0, x1, y1, v):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1): o[y][x] = v
    box(1, 16, 30, 25, 11 if second else 12)
    if second:
        for y in (19, 22): box(2, y, 29, y, 12)
        box(1, 16, 30, 16, 10); box(1, 26, 30, 27, 12); box(1, 28, 30, 28, 13); box(2, 28, 4, 31, 13); box(27, 28, 29, 31, 13); box(2, 28, 2, 31, 12); box(27, 28, 27, 31, 12); box(5, 29, 26, 30, 15)
    for x, y, w, h, c in ((3, 12, 6, 8, (5, 6, 7, 8)), (11, 14, 5, 6, (1, 2, 3, 4)), (17, 11, 6, 9, (10, 11, 12, 13)), (24, 14, 5, 7, (5, 6, 7, 8))):
        for j in range(h):
            for i in range(w):
                if (i in (0, w - 1)) and j in (0, h - 1): continue
                o[y + j][x + i] = c[1] if not second else c[0] if j < 2 else c[3] if j == h - 1 or i == w - 1 else c[0] if i == 0 else c[2] if i > w // 2 else c[1]
    return o


def fire(second=True):
    o = [[0] * 16 for _ in range(16)]
    for k in range(9):
        a = k / 9 * 2 * math.pi; x, y = 7.5 + 5.6 * math.cos(a), 9.5 + 3.8 * math.sin(a)
        for j in range(-1, 2):
            for i in range(-1, 2):
                if 0 <= int(y) + j < 16 and 0 <= int(x) + i < 16 and abs(i) + abs(j) < 2: o[int(y) + j][int(x) + i] = 12 if not second else 11 if j < 0 else 13 if j > 0 or i > 0 else 12
    for x, y, v in ((6, 9, 4), (7, 9, 3), (8, 9, 3), (9, 9, 4), (7, 8, 2), (8, 8, 2), (7, 7, 14), (8, 7, 1), (8, 6, 2), (7, 10, 13), (8, 10, 13), (6, 10, 9), (9, 10, 9)): o[y][x] = v
    return o


class Camp(Desert):
    folder = 'drake_camp'
    def __init__(s, second=True):
        keep = T.META[:0xC0]; s.metas, s.at = [tuple((0,) * 8) for _ in range(0x3AA - 511)], [0] * (0x3AA - 511); s.tiles, s.index = [[list(r) for r in t] for t in T.TILES], {}; s.free = []          # gTileset_Tiksi's tiles keep their places: walking across a join, the old picture stays up
        for k, t in enumerate(s.tiles): s.index.setdefault(bytes(v for r in t for v in r), k)
        for k, m in enumerate(keep): s.metas[k] = tuple(e if e & 1023 < 512 else s.tile(T.TILES[(e & 1023) - 512]) ^ e & 0xc00 | e & 0xf000 for e in m); s.at[k] = T.ATTR[k]
        s.pals = [list(p) for p in T.PALS]; s.pals[10] = [(0, 0, 0)] * 16; s.pals[WINDOWS] = T.town('lavaridge')[12]; s.pals[GEAR] = [(0, 0, 0)] + [snap(COLOURS[i]) for i in range(1, 16)]
        L = tsio.Tileset('secondary/lavaridge'); turn = lambda m: tuple(e & 0xfff | (WINDOWS if e >> 12 == 12 else e >> 12) << 12 for e in L.metatiles[m - 512]); s.town = {}
        for k, i in enumerate(TOWN): s.town[i] = 0x2C0 + k; s.metas[0xC0 + k] = turn(i); s.at[0xC0 + k] = L.attrs[i - 512]
        for i in DOORS: s.metas[i - 512] = turn(i); s.at[i - 512] = L.attrs[i - 512]
        s.next = 0x2E0; s.gear = {}
        for n, a in (('tent', tent((1, 2, 3, 4), second)), ('tent2', tent((5, 6, 7, 8), second)), ('table', table(second)), ('fire', fire(second))):
            for j in range(0, len(a), 16):
                for i in range(0, len(a[0]), 16):
                    q = [r[i:i + 16] for r in a[j:j + 16]]
                    if any(map(any, q)): s.gear[n, i // 16, j // 16] = s.add(q, GEAR, 0x80 if n == 'table' and j else None, 1)          # 0x80: MB_COUNTER, so the seller can be spoken to across it
        if len(s.tiles) > 496: sys.exit('gTileset_DrakeCamp is full')

    def add(s, art, pal, at, under):
        q = [s.tile([r[(i & 1) * 8:(i & 1) * 8 + 8] for r in art[(i >> 1) * 8:(i >> 1) * 8 + 8]]) for i in range(4)]; e = [v | pal << 12 if v & 1023 != 512 else 0 for v in q]
        s.metas[s.next - 512] = tuple(T.GEN.metatiles[under][:4]) + tuple(e); s.at[s.next - 512] = 0 if at is None else at; s.next += 1; return s.next - 1


# what stands where: upper left square. The tops of the tents and the goods on the table are drawn over people, the rest is solid
CAMP = (('tent', 6, 7), ('tent2', 19, 7), ('tent', 23, 8), ('fire', 10, 10), ('fire', 18, 10), ('table', 12, 6))

BOARD = (17, 13)


def layout(D):
    import seams
    l, v = seams.layout('DrakeBaseCamp'); w, h = l['width'], l['height']; g = [list(v[y * w:y * w + w]) for y in range(h)]
    return w, h, g


def result(second=True):
    D = Camp(second); w, h, g = layout(D); D.said = []
    for r in g:
        for x, v in enumerate(r):
            if v & 1023 in D.town: r[x] = v & ~1023 | D.town[v & 1023]
    for n, x0, y0 in CAMP:
        for (k, i, j), m in D.gear.items():
            if k != n: continue
            x, y = x0 + i, y0 + j; was = g[y][x] & 1023; top = j == 0 and n != 'fire'
            if was not in (1, 0x0D, 0x1CE, 0x1CF) and was < 0x2E0: D.said.append((n, x, y, hex(was)))
            g[y][x] = m | (0 if top else 1 << 10) | (3 << 12 if top else 0)
    g[BOARD[1]][BOARD[0]] = 3 | 1 << 10                              # a signboard, on which the beaten Guardians are chalked up
    return D, w, h, g


def draw(D, w, h, g):
    v = D.view(); im = Image.new('RGB', (w * 16, h * 16)); [im.paste(v.img(g[y][x] & 1023), (x * 16, y * 16)) for y in range(h) for x in range(w)]; return im


if __name__ == '__main__':
    D, w, h, g = result(); print(len(D.tiles), 'tiles', D.said)
    if '--install' in sys.argv:
        from cavern import write_map, REPLACE
        if D.said: sys.exit(str(D.said))
        if len(sys.argv) > 2 and sys.argv[2] == 'map':
            REPLACE.add('DrakeBaseCamp'); write_map('DrakeBaseCamp', [[c & 1023 for c in r] for r in g], [[(c >> 10 & 3, c >> 12) for c in r] for r in g], [v | 1 << 10 for v in (0x1D4, 0x1D5, 0x1DC, 0x1DD)])
        D.save(); f = os.path.join(T.D, 'secondary', 'lavaridge_tiksi', 'palettes', '12.pla')
        if os.path.exists(f): shutil.copy(f, os.path.join(T.D, 'secondary', 'drake_camp', 'palettes', f'{WINDOWS:02d}.pla'))
    else: im = draw(D, w, h, g); im.resize((w * 32, h * 32), 0).save(sys.argv[1])
