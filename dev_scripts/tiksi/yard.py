"""Pieces for the high road (phase 7): cracked earth, a dry ranch's broken fence, trough and well, and honey trees. tileset.py packs them into gTileset_Tiksi.

The fence and the trough are Pinestamp's (dev_scripts/pinestamp_tileset/farm2.py, pinestamp_allotments/ranch_art.py), bleached. The cracked earth, the well and the honey are new:
`second=False` draws the first pass of those, for dev_scripts/tiksi/mockups/high_road_tiles.png.

Every piece is rows of palette slots, 0 where the ground shows. usage: .venv/bin/python -B dev_scripts/tiksi/yard.py   draws that sheet
"""
import math, os, random, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
SCRUB, CLIFF = 9, 11                                      # gTileset_Tiksi's palettes. 9: 12 lit sand, 13 sand, 14 and 15 its shade, 1-4 dry wood. 11: 7 lit, 9-14 rock, 8 darkest
WOODEN = {'L': 14, 'M': 1, 'D': 2, 'K': 3}
SPAN = 32                                                  # the cracks repeat every two squares


def seeds(n, seed):
    r = random.Random(seed); o = []
    while len(o) < n:
        p = r.uniform(0, SPAN), r.uniform(0, SPAN)
        if all(math.hypot(min(abs(p[0] - q[0]), SPAN - abs(p[0] - q[0])), min(abs(p[1] - q[1]), SPAN - abs(p[1] - q[1])) * 1.35) > 7.2 for q in o): o.append(p)
    return o


PTS = seeds(13, 11)


def cracked(x, y, k='', second=True):
    """one square of cracked earth at (x, y) in its patch. k: the sides where ordinary sand starts, or i + a corner. The cracks thin out towards those"""
    o = [[0] * 16 for _ in range(16)]; r = random.Random(5)
    wob = [r.uniform(-1.5, 1.5) for _ in range(64)]
    def depth(px, py):                                     # how far inside the patch
        d = 99
        w = wob[(px + py * 3) % 64] + 2 * math.sin(px * .7 + py * .45)
        if k.startswith('i'):
            a = px if 'w' in k else 15 - px; b = py if 'n' in k else 15 - py; d = max(a, b) + w
        else:
            for q, v in (('n', py), ('s', 15 - py), ('w', px), ('e', 15 - px)):
                if q in k: d = min(d, v + w)
        return d
    gap = {}
    for py in range(-1, 18):
        for px in range(-1, 18):
            X, Y = (x * 16 + px) % SPAN, (y * 16 + py) % SPAN; ds = []
            for i, (a, b) in enumerate(PTS):
                dx, dy = abs(X - a), abs(Y - b); ds.append((math.hypot(min(dx, SPAN - dx), min(dy, SPAN - dy) * 1.35), i))
            ds.sort(); gap[px, py] = ds[1][0] - ds[0][0]; gap[px, py, 'i'] = ds[0][1]
    for py in range(16):
        for px in range(16):
            d = depth(px, py); crack = gap[px, py] < (1.25 if d > 5 else .8) and d > 1.5
            if not second: o[py][px] = 3 if crack and d > 1 else 14 if d > 3 else 0; continue
            if crack: o[py][px] = (3 if gap[px, py] < .8 else 2) if d > 6 else 2 if d > 3 else 15; continue
            if d < 4: continue
            up = gap[px, py - 1] < 1.25 or gap[px - 1, py] < 1.25; dn = gap[px, py + 1] < 1.25 or gap[px + 1, py] < 1.25
            o[py][px] = 12 if dn and not up else 15 if up and not dn and d > 6 else 14 if gap[px, py] < 5.5 or (px + py * 2) % 7 else 13          # each plate curls: its near edge catches the light, its far edge sits in shade
    return o


def well(second=True):
    """2 x 2 squares: a ring of dry stone with a beam across it"""
    o = [[0] * 32 for _ in range(32)]; cx, cy = 15.5, 14.5
    if not second:
        for y in range(32):
            for x in range(32):
                d = math.hypot((x - cx) / 13, (y - 17) / 11)
                if d < 1: o[y][x] = 8 if d < .55 else 11 if d < .9 else 13
        return o
    H = 8; R, r = (13.4, 9.2), (9.2, 5.6)
    def put(x, y, c):
        if 0 <= x < 32 and 0 <= y < 32: o[y][x] = c
    for z in range(H):                                     # the wall, course by course
        for x in range(32):
            u = (x - cx) / R[0]
            if abs(u) >= 1: continue
            y = cy + H - z + R[1] * math.sqrt(1 - u * u); a = math.degrees(math.asin(u)); row = z // 4; joint = (a + 90 + row * 13) % 26 < 2.6
            c = 10 if a < -35 else 11 if a < 12 else 12 if a < 48 else 13
            if z % 4 == 0 or joint: c = 14 if z == 0 or a > 12 else 13
            elif z % 4 == 3 and a < 12: c -= 1
            put(x, int(y), c)
    for y in range(32):                                    # the rim from above, then down into the dark
        for x in range(32):
            e = math.hypot((x - cx) / R[0], (y - cy) / R[1]); i = math.hypot((x - cx) / r[0], (y - cy) / r[1])
            if e < 1 and i >= 1:
                a = math.degrees(math.atan2((y - cy) / R[1], (x - cx) / R[0])) % 360; c = 9 if 170 < a < 290 or e > .95 and 120 < a < 300 else 10
                if a % 36 < 4: c = 12
                elif e > .93 and not 130 < a < 300: c = 11
                put(x, y, c)
            elif i < 1: put(x, y, 13 if y < cy - 1.4 and i > .5 else 14 if y < cy + .6 and i > .25 else 8)
    for x in range(4, 28):                                 # the beam, worn pale, and what is left of the rope
        put(x, 12, 10); put(x, 13, 12 if x % 9 else 13); put(x, 14, 13 if 5 < x < 26 else 14)
    for y in range(12, 17): put(19, y, 9 if y < 15 else 10); put(20, y, 12)
    return o


def borrowed():
    """Pinestamp's fence and trough, in dry wood"""
    sys.path[:0] = [os.path.join(ROOT, 'dev_scripts', d) for d in ('pinestamp_tileset', 'pinestamp_allotments', 'tile_depth', 'rail_tileset')]
    import farm2 as F, ranch_art as R
    p = F.P[8]; back = {v: k for k, v in p.items()}
    def flat(a): return [[0 if c is None else WOODEN.get(back.get(c, '?'), {'d': 2, 'e': 3, 'f': 1}.get(back.get(c, '?'), 3)) for c in r] for r in a.px]
    o = {k: flat(F.fence(k)) for k in ('ew', 'left', 'right', 'ns')}; o['post'] = flat(F.fence('')); t = flat(R.trough(False)); o['trough_w'], o['trough_e'] = [r[:16] for r in t], [r[16:] for r in t]
    b = [r[:] for r in o['post']]                          # a rail hanging from its post, the other end in the grass
    for x in range(10, 16):
        y = 5 + (x - 10)
        for j, c in enumerate((14, 1, 3)): b[min(15, y + j)][x] = c
    o['hang'] = b; f = [[0] * 16 for _ in range(16)]       # and one lying down
    for x in range(1, 15):
        y = 8 + (x > 8) - (x < 4)
        for j, c in enumerate((14, 1 if x % 6 else 2, 3)): f[y + j][x] = c
    o['fallen'] = f
    return o


def honey(second=True):
    """sap running down a thorn tree's foot, in palette 12, over the tree's two lower squares. -> [left square, right square]"""
    o = [[[0] * 16 for _ in range(16)] for _ in (0, 1)]
    for s, x, y0, y1 in ((0, 11, 1, 6), (0, 14, 3, 10), (1, 1, 1, 8), (1, 4, 0, 5)):
        for y in range(y0, y1 + 1):
            o[s][y][x] = 7 if not second else 6 if y > y0 + 1 and y < y1 else 7
            if second:
                if x + 1 < 16: o[s][y][x + 1] = 7 if y < y1 else 3
                if y == y1 - 1: o[s][y][x] = 5
                if y == y1: o[s][y][x] = 7
    return o


def moss(second=True):
    """the moss on the rock by Rimba Wood's spring: the middle 16 x 16 pixels of General's tall rock, in palette 12. It lies thick on the shoulder and hangs down the face in tongues"""
    top = (4, 2, 1, 1, 0, 0, 1, 1, 2, 2, 3, 4, 5, 6, 8, 10); foot = (8, 11, 12, 10, 9, 12, 14, 15, 13, 10, 9, 11, 13, 12, 10, 11); o = [[0] * 16 for _ in range(16)]
    for x in range(16):
        for y in range(top[x], foot[x]):
            if not second: o[y][x] = 9; continue
            u = x + (y - top[x]) * .9; c = 8 if u < 5 or y == top[x] and x < 9 else 9 if u < 13 or (x + y) % 3 == 0 and u < 17 else 14
            if y == foot[x] - 1 or x and y >= foot[x - 1] + 1: c = 14
            if y == foot[x] - 1 and foot[x] > 12: c = 15
            if c == 9 and (x * 5 + y * 3) % 13 == 0: c = 8
            o[y][x] = c
    return o


def sheet():
    """mockups/high_road_tiles.png: first pass on the left, second on the right"""
    from PIL import Image
    import camp
    pal = lambda n: [tuple(map(int, l.split())) for l in open(os.path.join(ROOT, 'data/tilesets/secondary/tiksi/palettes/%02d.pal' % n)).read().split('\n')[3:19]]
    S, W, B = pal(SCRUB), pal(CLIFF), pal(12); Z = 3; GAP = 10; out = []
    def paint(im, rows, p, x0, y0):
        for y, r in enumerate(rows):
            for x, c in enumerate(r):
                if c: im.putpixel((x0 + x, y0 + y), p[c])
    for second in (False, True):
        im = Image.new('RGB', (200, 64), S[13])
        for y in range(3):
            for x in range(4): paint(im, cracked(x, y, ('n' if y == 0 else 's' if y == 2 else '') + ('w' if x == 0 else 'e' if x == 3 else ''), second), S, 4 + x * 16, 8 + y * 16)
        paint(im, well(second), W, 78, 16)
        l, r = honey(second); paint(im, l, B, 120, 20); paint(im, r, B, 136, 20); paint(im, moss(second), B, 170, 20)
        out.append(im)
        D, w, h, g = camp.result(second); out.append(camp.draw(D, w, h, g))
    A = [o.resize((o.width * Z, o.height * Z), 0) for o in (out[0], out[2])]; C = [out[1], out[3]]
    im = Image.new('RGB', (A[0].width * 2 + GAP, A[0].height + GAP + C[0].height * A[0].width // C[0].width), 'white')
    for k in (0, 1):
        im.paste(A[k], (k * (A[0].width + GAP), 0)); im.paste(C[k].resize((A[0].width, C[0].height * A[0].width // C[0].width), 0), (k * (A[0].width + GAP), A[0].height + GAP))
    im.save(os.path.join(ROOT, 'dev_scripts/tiksi/mockups/high_road_tiles.png'))


if __name__ == '__main__': sheet()
