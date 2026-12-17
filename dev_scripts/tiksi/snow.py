"""gTileset_TiksiSnow (phase 8): the frozen ground of Route 409 and outside Frigo Cave, the one part of Tiksi that isn't dry.

  0x200-0x2BF  gTileset_Tiksi's, so Route 408 agrees where the two meet (the shrines' standing stones, 0x200-0x205, and the town's pieces aren't here)
  0x2C0-0x389  gTileset_KantuPeak's snow, in its own order: snowy ground, cliffs, trees and water's edge, then the deep snow and snow blowing over dry ground. The trees are Tiksi's thorn trees, so they are brown under it
  after them   a frozen pond, ice on the sea, the ice rock, a sign, and the lodge (Pinestamp's log cabin under snow)
Palettes 06, 07, 08 (with the ice) and 10 (the lodge) are its own.

usage: .venv/bin/python -B dev_scripts/tiksi/snow.py <picture.png>       both passes of everything new
       .venv/bin/python -B dev_scripts/tiksi/snow.py --install
"""
import math, os, random, struct, sys
import tileset as T
from tk import ROOT, OUT, Tiles, layout, snap, tsio, font
from desert import Desert
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'kantu_falls'))
from peak_tileset import Peak, PIECES, TS  # noqa: E402

KANTU, OWN = 0x2C0, 0x390
TREES, ROCK, ICE, LODGE = 6, 7, 8, 10
WHITE = {1: (255, 255, 255), 2: (232, 240, 248), 3: (216, 224, 240), 4: (192, 200, 232), 5: (160, 168, 216)}
FROZEN = {7: (213, 238, 255), 8: (180, 222, 255), 9: (139, 197, 255), 10: (104, 168, 240), 11: (72, 128, 208), 12: (56, 88, 160), 13: (48, 64, 112)}
THORN = {1: (192, 176, 144), 2: (152, 128, 96), 3: (112, 88, 64), 4: (64, 48, 40)}                 # the thorn trees' own browns, a little colder
CABIN = {**WHITE, 6: (205, 156, 115), 7: (172, 115, 82), 8: (131, 82, 65), 9: (90, 57, 57), 10: (131, 131, 139), 11: (98, 98, 123), 12: (65, 74, 106), 13: (248, 224, 136), 14: (232, 176, 88), 15: (88, 136, 112)}
FIELD = {'centre': '', 'n': 'n', 's': 's', 'e': 'e', 'w': 'w', 'nw': 'nw', 'ne': 'ne', 'sw': 'sw', 'se': 'se', 'inner_nw': 'inw', 'inner_ne': 'ine', 'inner_sw': 'isw', 'inner_se': 'ise'}


# ---- the pictures -----------------------------------------------------------------------------------------------------------------------------
def cabin():
    """Pinestamp's cottage as it stands on the Allotments' map, without the grass round it: 80 x 80, colours"""
    l, v = layout('PinestampAllotments'); w = l['width']; t = Tiles('pinestamp_allotments'); ground = {e for m in (1, 4, 0x118, 0x119, 0x11A, 0x1CE, 0x1CF, 0x1D4, 0x1D5, 0x1DC, 0x1DD) for e in T.GEN.metatiles[m]}; o = {}
    for j in range(5):
        for i in range(5):
            m = v[(8 + j) * w + 35 + i] & 1023
            for k, e in enumerate(t.p.meta(m)):
                if m < 512 or not e or e in ground: continue
                q, pal = t.p.tile(e & 1023), t.pal(e >> 12)
                for y in range(8):
                    for x in range(8):
                        c = q[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                        if c and tuple(pal[c]) != (115, 197, 164): o[i * 16 + (k & 1) * 8 + x, j * 16 + (k >> 1 & 1) * 8 + y] = tuple(pal[c])
    return o


GREEN = {(156, 255, 189): 1, (123, 222, 156): 2, (90, 189, 123): 3, (57, 156, 90): 4}
MELT = {(189, 205, 230): 3, (156, 180, 222): 4, (222, 230, 238): 2, (115, 189, 246): 13, (98, 172, 238): 14}


def lodge(second=True):
    """first pass: the green roof turned white. Second: snow lying on the roof as one blanket, lit from the left, with the tiles showing at its edge, icicles, lamps lit inside and a drift against the walls"""
    src = cabin(); back = {v: k for k, v in CABIN.items() if k > 5}; o = [[0] * 80 for _ in range(80)]
    for (x, y), c in src.items(): o[y][x] = GREEN.get(c) or MELT.get(c) or back[c]
    if not second: return o
    wood = {6, 7, 8, 9}; wave = lambda x, k=0: round(1.3 * math.sin(x / 3.1 + k) + .8 * math.sin(x / 1.7 + k * 2))
    for x in range(2, 78):
        gable = x < 46; d = 20 - x if x <= 20 else x - 27 if x >= 27 else 0; valley = 20 + d * .95
        for y in range(1, 7): o[y][x] = 2 if y > 1 else 1
        if x % 8 in (2, 3): o[5][x] = 3
        for y in range(7, 9 + (wave(x) > 0)): o[y][x] = 1 if y == 7 else 3 if y > 8 else 2                          # lying along the ridge beam
        end = next((y for y in range(16, 60) if o[y][x] in wood), 37) if not 21 <= x <= 26 else 39
        for y in range(14, min(end, 60) if gable else 38):
            if 21 <= x <= 26: o[y][x] = (1, 1, 1, 2, 3, 4)[x - 21] if y > 15 else 4; continue
            if gable and y >= valley: o[y][x] = (2 if y - valley > 3 else 1) if x < 21 else (3 if y - valley > 2 else 2)
            elif gable and y >= valley - 2: o[y][x] = 5 if x > 26 else 4                                          # the valley between the two roofs
            else: o[y][x] = 5 if y == 14 else 4 if y == 15 else 4 if gable and x > 26 and y >= valley - 5 else 2
            if gable and end - y <= 2 and y >= valley: o[y][x] = 4 if x < 21 else 5
            if not gable:
                e = 32 + wave(x, 2)
                if y > e: o[y][x] = 12 if x % 5 == 0 or y == 37 else 15 if y - e > 1 or x % 5 > 2 else 11
                elif y > e - 2: o[y][x] = 3
                elif x >= 76: o[y][x] = 3
    for x in (3, 9, 34, 52, 61, 70): o[19 if x > 45 else 17][x] = o[19 if x > 45 else 17][x + 1] = 3 if x > 45 else o[17][x]
    for x, n in ((49, 3), (53, 2), (66, 4), (74, 3), (77, 2)):                                                      # icicles
        for y in range(38, 38 + n): o[y][x] = 1 if y < 38 + n - 1 else 3
    for y in range(80):                                                                                             # the shadow on the ground is blue on snow
        for x in range(80):
            if o[y][x] == 10 and (y > 60 or x > 77): o[y][x] = 4
    for x in range(3, 46):
        t = 70 + wave(x, 1) // 2
        for y in range(t, 74):
            if o[y][x]: o[y][x] = 1 if y == t else 2
    for x in (*range(46, 50), *range(64, 78)):
        t = 60 + wave(x, 4) // 2
        for y in range(t, 64):
            if o[y][x] or y < 62: o[y][x] = 1 if y == t else 2
    return o


def glaze(x, y):
    """the cave's sliding ice, 16 x 16, so a frozen pond looks like it behaves"""
    return ICEART[y % 16][x % 16]


def _ice():
    c = tsio.Tileset('secondary/cave'); o = [[0] * 16 for _ in range(16)]; to = {1: 1, 2: 7, 3: 8, 4: 9, 5: 10, 6: 11, 7: 12}
    for i, e in enumerate(c.metatiles[0x38D - 512][:4]):
        for y in range(8):
            for x in range(8): o[(i >> 1) * 8 + y][(i & 1) * 8 + x] = to.get(c.tiles[(e & 1023) - 512][7 - y if e & 2048 else y][7 - x if e & 1024 else x], 8)
    return o


ICEART = _ice()


def pond(k, second=True):
    """a square of frozen pond. k: which sides are snow (as Desert's shapes). Snow drawn on the same palette"""
    R = random.Random(5); j = [3, 3, 3, 2, 2, 2, 3, 3, 4, 4, 4, 4, 3, 3, 3, 3]; o = [[glaze(x, y) for x in range(16)] for y in range(16)]
    inner = k.startswith('i'); q = k[1:] if inner else k
    for y in range(16):
        for x in range(16):
            n, s, w, e = y - j[x], 15 - y - j[x] + 1, x - j[y] + 1, 15 - x - j[y] + 1                              # how far inside each bank
            d = {'n': n, 's': s, 'w': w, 'e': e}; t = [d[c] for c in q]
            if not t: continue
            m = max(t) if inner else min(t)
            if m < 0: o[y][x] = 2 if not second or m < -1 else 1 if 's' in q and m == s else 3
            elif second and 'n' in q and (n if not inner else m) in (0, 1): o[y][x] = 11 if n == 0 else 10         # the bank is higher than the ice, so it shades it
            elif second and m == 0: o[y][x] = 9
    return o


def floe(k, second=True):
    """pack ice on the sea: 'big' 32 x 16 or 'small' 16 x 16"""
    w, h = (32, 16) if k == 'big' else (16, 16); o = [[0] * w for _ in range(h)]; R = random.Random(3 if k == 'big' else 8)
    cx, cy, rx, ry = (15.5, 7, 13.5, 5) if k == 'big' else (7, 7.5, 5.5, 3.5); P = 9; rad = [R.uniform(.82, 1.08) for _ in range(P)]
    def ins(x, y):
        a = math.atan2((y - cy) / ry, (x - cx) / rx) % (2 * math.pi) / (2 * math.pi) * P; i = int(a); r = rad[i % P] * (1 - a + i) + rad[(i + 1) % P] * (a - i); return math.hypot((x - cx) / rx, (y - cy) / ry) <= r
    top = {(x, y) for y in range(h) for x in range(w) if ins(x, y)}
    if second:
        for x, y in top:
            for d in (1, 2, 3):
                if y + d < h and (x, y + d) not in top: o[y + d][x] = (9, 10, 12)[d - 1]                             # the side of the ice, then the dark line at the water
    for x, y in top:
        edge = (x, y - 1) not in top or (x - 1, y) not in top
        o[y][x] = (1 if edge else 3 if (x + 1, y) not in top else 2) if second else 2
    if second:
        for a, b, n in ((.35, .4, 5), (.6, .62, 6)) if k == 'big' else ((.4, .5, 3),):                               # cracks
            x, y = int(w * a), int(h * b * .7) + 1
            for i in range(n):
                if (x + i, y + i // 3) in top: o[y + i // 3][x + i] = 4
    return o


def pack(second=True):
    """the sea frozen over, in plates pushed up against each other: 32 x 32. The top half is its edge, open water above it"""
    R = random.Random(12); o = [[0] * 32 for _ in range(32)]; seeds = [(R.uniform(0, 32), R.uniform(4, 32)) for _ in range(9)]
    edge = [6 + round(1.6 * math.sin(x / 32 * 2 * math.pi * 2) + 1.2 * math.sin(x / 32 * 2 * math.pi * 5 + 1)) for x in range(32)]
    def near(x, y):
        d = sorted((min(abs(x - a), 32 - abs(x - a)) ** 2 + (1.5 * (y - b - k)) ** 2, i) for i, (a, b) in enumerate(seeds) for k in (-16, 0, 16)); i = d[0][1]; return i, next(q for q in d if q[1] != i)[0] ** .5 - d[0][0] ** .5
    for y in range(32):
        for x in range(32):
            if y < edge[x]: continue
            i, gap = near(x, y if y < 16 else y)
            o[y][x] = (4 if gap < 1.1 else (2, 3, 2)[i % 3]) if second else 2 if gap >= 1.1 else 4
            if second and gap < 1.1 and i % 2: o[y][x] = 9
            if second and 1.1 <= gap < 2.2 and near(x, y - 1)[0] != i: o[y][x] = 1                                # the lit lip of a plate that has ridden up
            if y == edge[x]: o[y][x] = 1
    return o


def prints(back, second=True):
    """boot prints going east, two to a square: a sole and a heel sunk into the snow. `back`: somebody's also come the other way, in longer strides"""
    o = [[0] * 16 for _ in range(16)]; boot = ('.5555.55', '65555.65', '.6666.66') if second else ('.5555.55', '55555.55', '.5555.55')
    for x, y, f in ((1, 3, 1), (8, 8, 1)) + (((5, 13, 0),) if back else ()):
        for j, r in enumerate(boot):
            for i, c in enumerate(r if not f else r[::-1]):
                if c != '.' and x + i < 16: o[y + j][x + i] = int(c) - (j == 1 and second)
        if second:
            for i in range(1, 7): o[min(15, y + 3)][x + i] = 1                                # the lit lip the boot pushed up
    return o


def crag(second=True):
    """the ice rock, 32 x 32: General's tall rock in ice. Second pass: a lit left face, a dark right one, and snow on its top and at its foot"""
    flat = [[0] * 32 for _ in range(32)]
    for q, m in enumerate((0x083, 0x084, 0x08B, 0x08C)):
        g = set(T.GEN.metatiles[1]); green = {tuple(T.general()[2][i]) for i in (12, 13, 14, 15)} | {tuple(T.general()[3][15])}
        for k, e in enumerate(T.GEN.metatiles[m]):
            if not e or e in g: continue
            t = T.GEN.tiles[e & 1023]
            for y in range(8):
                for x in range(8):
                    v = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                    if v and tuple(T.general()[e >> 12][v]) not in green: flat[(q >> 1) * 16 + (k >> 1 & 1) * 8 + y][(q & 1) * 16 + (k & 1) * 8 + x] = (e >> 12, v)
    g = T.general(); lum = lambda c: sum(c) / 3; o = [[0] * 32 for _ in range(32)]; ramp = (12, 11, 10, 9, 9, 8, 7, 1) if second else (13, 12, 11, 10, 9, 8, 7, 1)
    ls = sorted({lum(g[c[0]][c[1]]) for r in flat for c in r if c}); lo, hi = ls[0], ls[-1]
    for y in range(32):
        for x in range(32):
            if flat[y][x]: o[y][x] = ramp[min(7, int((lum(g[flat[y][x][0]][flat[y][x][1]]) - lo) / (hi - lo) * 7.99))]
    if not second: return o
    solid = lambda x, y: 0 <= x < 32 and 0 <= y < 32 and o[y][x]
    rows = [y for y in range(32) if any(o[y])]; top, foot = rows[0], rows[-1]; n = [r[:] for r in o]
    for x in range(32):
        col = [y for y in range(32) if o[y][x]]
        if not col: continue
        a, b = col[0], col[-1]; cap = 2 + (x * 7 % 5 > 2) + (x * 3 % 7 > 4)
        for y in col:
            if y - a < cap and a < top + 12: n[y][x] = 1 if y == a else 2 if y - a < cap - 1 else 4
            elif x > 20 and n[y][x] in (1, 7, 8, 9): n[y][x] = {1: 8, 7: 9, 8: 9, 9: 10}[n[y][x]]
            elif x < 12 and n[y][x] in (8, 9, 10): n[y][x] -= 1
            if b - y < 2 and b > foot - 6: n[y][x] = 2 if y < b else 4
            if x < 3 or x > 28: n[y][x] = 5 if x > 28 else 4                                                     # its shadow on the snow
    return n


# ---- the tileset ------------------------------------------------------------------------------------------------------------------------------
class Snow(Desert):
    folder = 'tiksi_snow'
    def __init__(s, second=True):
        keep = [(0,) * 8 if k < 0xB and k != 6 else m for k, m in enumerate(T.META[:0xC0])]; used = {e & 1023 for m in keep for e in m if e & 1023 >= 512}; blank = [[0] * 8 for _ in range(8)]
        s.metas = [tuple(m) for m in keep]; s.at = [T.ATTR[k] if any(keep[k]) else 0 for k in range(0xC0)]
        s.tiles = [T.TILES[i] if 512 + i in used else blank for i in range(max(used) - 511)]; s.free = [i for i in range(1, len(s.tiles)) if 512 + i not in used]; s.index = {}
        for i, t in enumerate(s.tiles): s.index.setdefault(bytes(v for r in t for v in r), i)
        K = tsio.Tileset('secondary/kantu_peak'); pal = lambda n: [tuple(c) for c in tsio.load_pal(f'{ROOT}/data/tilesets/secondary/kantu_peak/palettes/{n:02d}.pal')]
        s.pals = [list(p) for p in T.PALS]; s.pals[TREES], s.pals[ROCK], s.pals[ICE] = pal(6), pal(7), [(0, 0, 0)] * 16; s.pals[LODGE] = [(0, 0, 0)] * 16
        for n, d in ((TREES, THORN), (ICE, {**{i: pal(8)[i] for i in range(1, 7)}, **FROZEN}), (LODGE, CABIN)):
            for i, c in d.items(): s.pals[n][i] = snap(c)
        p = Peak(); twin = lambda i: i - 512 + KANTU
        s.snow = {a: twin(b) for a, b in p.snow.items()}; s.deep = {(d, o, FIELD[n]): twin(b) for (d, o, n), b in p.deep.items()}
        for m, a in zip(K.metatiles, K.attrs): s.metas.append(tuple(e if e & 1023 < 512 else s.tile(K.tiles[(e & 1023) - 512]) ^ e & 0xc00 | e & 0xf000 for e in m)); s.at.append(a)
        s.metas += [(0,) * 8] * (OWN - 512 - len(s.metas)); s.at += [0] * (OWN - 512 - len(s.at))
        G = T.GEN; ground = s.metas[s.snow[1] - 512]
        s.drifts = {FIELD[n]: twin(p.drift['grass', n]) for n in PIECES}                      # snow blowing over dry ground
        s.sign = s.put(tuple(ground[:4]) + tuple(G.metatiles[3][4:]), G.attrs[3])
        s.ice = {k: s.lay(pond(k, second), ICE, 0x1000 | T_ICE if k == '' else 0x1000, None) for k in T.SHAPES}
        s.floes = {}
        for k in ('big', 'small'):
            a = floe(k, second)
            for i in range(0, len(a[0]), 16): s.floes[k, i // 16] = s.lay([r[i:i + 16] for r in a], ICE, 0x1000, G.metatiles[0x170])
        a = pack(second); s.pack = [[s.lay([r[i:i + 16] for r in a[j:j + 16]], ICE, 0x1000, G.metatiles[0x170]) for i in (0, 16)] for j in (0, 16)]
        a = crag(second); s.crag = [s.lay([r[(q & 1) * 16:(q & 1) * 16 + 16] for r in a[(q >> 1) * 16:(q >> 1) * 16 + 16]], ICE, 0x1000, ground) for q in range(4)]
        s.prints = [s.lay(prints(b, second), ICE, K.attrs[s.snow[1] - KANTU], ground) for b in (0, 1)]
        a = lodge(second); s.lodge = {}
        for j in range(5):
            for i in range(5):
                q = [r[i * 16:i * 16 + 16] for r in a[j * 16:j * 16 + 16]]
                if any(map(any, q)): s.lodge[i, j] = s.lay(q, LODGE, 0x1060 if (i, j) == (3, 3) else 0x1000, ground)
        if len(s.tiles) > 496: sys.exit('gTileset_TiksiSnow is full')

    def put(s, m, at): s.metas.append(tuple(m)); s.at.append(at); return 511 + len(s.metas)

    def lay(s, art, pal, at, under):
        """a piece on `under`; tiles with no gap in them go in the lower layer"""
        e = []
        for i in range(4):
            v = s.tile([r[(i & 1) * 8:(i & 1) * 8 + 8] for r in art[(i >> 1) * 8:(i >> 1) * 8 + 8]]); e.append(v | pal << 12 if v & 1023 != 512 else 0)
        if under is None: return s.put(tuple(e) + (0,) * 4, at)
        return s.put(tuple(under[:4]) + tuple(e), at)


def _mb(name):
    n = 0
    for l in open(ROOT + '/include/constants/metatile_behaviors.h'):
        l = l.split('//')[0].strip().rstrip(',')
        if not l.startswith('MB_'): continue
        if '=' in l: l, v = (q.strip() for q in l.split('=')); n = int(v, 0)
        if l == name: return n
        n += 1
    raise KeyError(name)


T_ICE = _mb('MB_ICE')


def sheet(path):
    """both passes side by side"""
    o = Image.new('RGB', (1300, 900), (24, 26, 34)); d = ImageDraw.Draw(o)
    for c, second in enumerate((False, True)):
        S = Snow(second); v = S.view(); w = 1; g = S.snow[1]; m = [[g] * 13 for _ in range(16)]
        for (i, j), k in S.lodge.items(): m[1 + j][1 + i] = k
        for q, k in enumerate(S.crag): m[2 + (q >> 1)][8 + (q & 1)] = k
        m[5][8] = S.sign; m[6][9], m[6][10], m[6][11] = S.prints[0], S.prints[1], S.prints[1]
        for y in range(5):
            for x in range(6): k = ('n' if y == 0 else 's' if y == 4 else '') + ('w' if x == 0 else 'e' if x == 5 else ''); m[7 + y][1 + x] = S.ice[k]
        for y in range(7, 12):
            for x in range(8, 13): m[y][x] = 0x170
        for x in range(8, 13): m[11][x] = S.pack[0][x % 2]; m[12][x] = S.pack[1][x % 2]
        m[8][9], m[8][10], m[9][12] = S.floes['big', 0], S.floes['big', 1], S.floes['small', 0]
        for y in range(13, 16):
            for x in range(13): m[y][x] = w if x < 4 else S.drifts['nw' if y == 13 else 'w'] if x == 4 else S.drifts['n' if y == 13 else ''] if x < 7 else S.snow[0x0D] if x > 9 else S.deep['deep', None, '']
        im = Image.new('RGB', (13 * 16, 16 * 16))
        for y, r in enumerate(m):
            for x, k in enumerate(r): im.paste(v.img(k), (x * 16, y * 16))
        o.paste(im.resize((624, 768), 0), (16 + c * 640, 60)); d.text((16 + c * 640, 20), ('First pass', 'Second pass: perspective, shading, colour')[c], font=font(22), fill='white')
    o.save(path)


if __name__ == '__main__':
    S = Snow(); print(len(S.tiles), 'tiles', hex(511 + len(S.metas)))
    if '--install' in sys.argv: S.save()
    else: sheet(sys.argv[1])
