"""A mountainside from its terraces (Mt. Batok's outside maps). Read only.

Each terrace is an outline at a height. Its south side falls one row of cliff for every step of height until it meets lower ground, so
the shape of the land makes the cliffs: close outlines are a tall face, distant ones a broad shelf.
"""
from lib import *
import hollow, random
FALL = {'lip': (0x0BB, 0x0B3, 0x0BC), 'face': 0x0B9, 'foot': 0x0C1}


def cliffs(m, L):
    """every cliff piece from the heights, inner corners too: rock on grass, or rock on rock"""
    on0 = {'NW': 0x068, 'N': 0x069, 'NE': 0x06A, 'W': 0x070, 'E': 0x072, 'SW': 0x078, 'S': 0x079, 'SE': 0x07A}
    on1 = {'NW': 0x06B, 'N': 0x06C, 'NE': 0x06D, 'W': 0x073, 'E': 0x075, 'SW': 0x07B, 'S': 0x07C, 'SE': 0x07D}
    e = lambda x, y: L[min(max(y, 0), m.H - 1)][min(max(x, 0), m.W - 1)]
    def l(x, y):                                                              # a face that runs off the bottom of the map goes on falling
        if y < m.H or (min(max(x, 0), m.W - 1), m.H - 1) in m.name: return e(x, y)
        return max(0, max(e(x + i, y) for i in (-1, 0, 1)) - 1)
    for y in range(m.H):
        for x in range(m.W):
            n = L[y][x]
            if not n: continue
            lo = {k: l(x + dx, y + dy) for k, dx, dy in (('N', 0, -1), ('S', 0, 1), ('W', -1, 0), ('E', 1, 0)) if l(x + dx, y + dy) < n}
            if 'N' in lo and 'S' in lo or 'W' in lo and 'E' in lo: m.err.append(('rock one wide', x, y))
            k = ('N' if 'N' in lo else 'S' if 'S' in lo else '') + ('W' if 'W' in lo else 'E' if 'E' in lo else '')
            if k: m.put(x, y, (on1 if min(lo.values()) else on0)[k], 1)
            elif l(x - 1, y + 1) < n: m.put(x, y, 0x089, 1)                 # inner corners, one for each way the rock can turn
            elif l(x + 1, y + 1) < n: m.put(x, y, 0x074, 1)
            elif l(x - 1, y - 1) < n: m.put(x, y, 0x0BE, 1)
            elif l(x + 1, y - 1) < n: m.put(x, y, 0x0BF, 1)
            else: m.put(x, y, 0x071, 0)


class Climb(Map):
    def __init__(s, W, H, terraces, floor=0):
        super().__init__([[G] * W for _ in range(H)], [[0] * W for _ in range(H)]); s.bridge = set(); s.top = {}; s.L = [[floor] * W for _ in range(H)]; s.name = {}
        for n, h, poly in terraces:
            im = Image.new('1', (W, H)); ImageDraw.Draw(im).polygon(poly, fill=1); px = im.load(); c = {(x, y) for x in range(W) for y in range(H) if px[x, y]}
            c = {(x + i, y + j) for x, y in c for i in (0, 1) for j in (0, 1) if False} | s.open(c)
            for q in c:
                if h >= s.L[q[1]][q[0]]: s.L[q[1]][q[0]] = h; s.name[q] = n
        s.settle(); cliffs(s, s.L)
        s.floor = {(x, y) for y in range(H) for x in range(W) if s.g[y][x] in (0x071, G) and (x, y) in s.name}
        q = sorted(s.floor)                                                   # flat rock level with a floor and open to it is part of it
        while q:
            x, y = q.pop()
            for c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if 0 <= c[0] < W and 0 <= c[1] < H and c not in s.floor and s.g[c[1]][c[0]] == 0x071 and s.L[c[1]][c[0]] == s.L[y][x]: s.floor.add(c); s.name[c] = s.name[x, y]; q.append(c)
        for y in range(H):
            for x in range(W):
                if (x, y) not in s.floor: s.solid[y][x] = 1
    def at(s, x, y): return s.L[min(max(y, 0), s.H - 1)][min(max(x, 0), s.W - 1)]
    settle = hollow.Hollow.settle                                             # as in the caves: a step at a time on every side, so corners stack as Emerald's do
    def odd(s):
        """neighbouring cliff pieces that Emerald's own maps never have"""
        P = hollow.json.load(open(os.path.join(HERE, 'cliff_pairs.json'))); h, v = {tuple(p) for p in P['across']}, {tuple(p) for p in P['down']}; o = []
        K = {0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x89, 0xBE, 0xBF}
        for y in range(s.H):
            for x in range(s.W):
                a = s.g[y][x]
                for b, k, t in ((s.g[y][x + 1] if x + 1 < s.W else None, h, 'across'), (s.g[y + 1][x] if y + 1 < s.H else None, v, 'down')):
                    if a in K and b in K and (a, b) not in k: o.append((t, x, y, '%X' % a, '%X' % b))
        return o
    def open(s, c):
        """nothing narrower than three squares either way"""
        k = {(x, y) for x, y in c if all(((x + i, y + j) in c or not (0 <= x + i < s.W and 0 <= y + j < s.H)) for i in range(3) for j in range(3))}
        return {(x + i, y + j) for x, y in k for i in range(3) for j in range(3) if 0 <= x + i < s.W and 0 <= y + j < s.H}
    def tidy(s):
        """take off one-wide fins and fill one-wide notches in the rock"""
        g = lambda x, y: s.L[min(max(y, 0), s.H - 1)][min(max(x, 0), s.W - 1)]
        for y in range(s.H):
            for x in range(s.W):
                n = g(x, y); a, b, c, d = g(x - 1, y), g(x + 1, y), g(x, y - 1), g(x, y + 1)
                if a < n and b < n: s.L[y][x] = max(a, b); s.name.pop((x, y), None)
                elif c < n and d < n: s.L[y][x] = max(c, d); s.name.pop((x, y), None)
    def turf(s, name, bare=0.0, seed=1, edge=1):
        """grass on a terrace, a step or two in from the brink, broken by bare rock: `bare` is how much of it"""
        r = random.Random(seed); own = {c for c in s.floor if s.name[c] == name}
        inn = {(x, y) for x, y in own if all((x + i, y + j) in own or not (0 <= x + i < s.W and 0 <= y + j < s.H) or s.L[y + j][x + i] > s.L[y][x] for i in range(-edge, edge + 1) for j in range(-edge, edge + 1))}
        if bare:                                                              # rounded patches, not a carpet with holes in it
            grass = set(); c0 = sorted(inn); want = len(inn) * (1 - bare)
            for _ in range(200):
                if len(grass) >= want or not c0: break
                px, py = r.choice(c0); a, b = r.uniform(2.2, 4.2), r.uniform(1.4, 2.6); t = r.uniform(-.5, .5)
                grass |= {(x, y) for x, y in inn if ((x - px + t * (y - py)) / a) ** 2 + ((y - py) / b) ** 2 <= 1}
            inn = grass
        inn = {(x, y) for x, y in inn if ((x - 1, y) in inn or (x + 1, y) in inn) and ((x, y - 1) in inn or (x, y + 1) in inn)}
        left = set(inn)                                              # no scraps
        while left:
            k = {left.pop()}; q = list(k)
            while q:
                x, y = q.pop()
                for c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if c in left: left.discard(c); k.add(c); q.append(c)
            if len(k) < 5: inn -= k
        for c in inn: s.put(*c, G, 0)
        return inn
    def stair(s, x, y):
        """stone stairs up the face whose foot is just above row y; returns the rows"""
        y0 = y - 1; rows = []
        while (x, y0) in s.floor: y0 -= 1
        while (x, y0) not in s.floor: rows.append(y0); y0 -= 1; assert y0 >= 0, ('stairs run off', x, y)
        for q in rows:
            if s.g[q][x] not in (0x079, 0x07C) or s.g[q][x + 1] not in (0x079, 0x07C): s.err.append(('stairs not on a straight face', x, q, hex(s.g[q][x]), hex(s.g[q][x + 1])))
            s.put(x, q, 0x0AF, 0); s.put(x + 1, q, 0x0CF, 0)
        return rows
    def ladder(s, x, y):
        """wooden rungs, one wide, up the face whose foot is just above row y"""
        y0 = y - 1
        while (x, y0) in s.floor: y0 -= 1
        while (x, y0) not in s.floor:
            if s.g[y0][x] not in (0x079, 0x07C): s.err.append(('ladder not on a straight face', x, y0))
            s.put(x, y0, 0x3EB, 0); y0 -= 1
    def cave(s, x, y):
        """a way into the rock at the foot of a face; row y is the doorway"""
        while (x, y) in s.floor: y -= 1
        if s.g[y][x] != 0x079 and s.g[y][x] != 0x07C: s.err.append(('cave not in a face', x, y, hex(s.g[y][x])))
        s.put(x, y - 1, 0x064, 1); s.put(x, y, 0x0A7, 0)
    def falls(s, x0, x1, y0, y1):
        """water over a face, its lip on row y0 and its foot on row y1"""
        for x in range(x0, x1 + 1):
            for y in range(y0, y1): s.put(x, y, 0x0B9, 1)
            s.put(x, y0, 0x0B3, 1); s.put(x, y1, 0x0C1, 1)
        s.put(x0, y0, 0x0BB, 1); s.put(x1, y0, 0x0BC, 1)
    def tall(s, *rects):
        for x0, y0, x1, y1 in rects:
            for y in range(y0, y1 + 1):
                for x in range(x0, x1 + 1):
                    if s.g[y][x] == G and not ((x, y) in ((x0, y0), (x1, y1)) or (x * 7 + y * 5) % 11 == 0 and (x in (x0, x1) or y in (y0, y1))): s.put(x, y, TALL, 0)
    def bridge_we(s, x0, x1, y):
        """a deck from the brink at x0 - 1 to the brink at x1 + 1, on rows y and y + 1"""
        for x in range(x0 - 1, x1 + 2):
            e = 0 if x == x0 - 1 else 2 if x == x1 + 1 else 1; s.put(x, y, 0x3D8 + e, 0); s.put(x, y + 1, 0x3DE + e, 0)
        run = [x for x in range(x0, x1 + 1) if s.g[y + 2][x] == G]
        for x in run: s.put(x, y + 2, 0x3E2 if x == run[0] else 0x3E3 if x == run[-1] else 0x3E4 if (x - run[0]) % 3 == 0 else 0x3E5, 1)
    def span(s, x, y):
        """a deck over the gap at (x, y), from brink to brink"""
        a = b = x
        while not ((a, y) in s.floor and (a, y + 1) in s.floor): a -= 1
        while not ((b, y) in s.floor and (b, y + 1) in s.floor): b += 1
        s.bridge_we(a + 2, b - 2, y); return a, b
    def rocks(s, *pts):
        for x, y in pts:
            if s.g[y][x] in (0x071, G): s.put(x, y, 0x0E1 if s.g[y][x] == 0x071 else 0x0E0, 1)
            else: s.err.append(('rock on', x, y, hex(s.g[y][x])))
    def levels(s, scale=8):
        im = Image.new('RGB', (s.W * scale, s.H * scale)); q = ImageDraw.Draw(im); M = max(map(max, s.L)) or 1
        for y in range(s.H):
            for x in range(s.W): v = 40 + s.L[y][x] * 200 // M; q.rectangle((x * scale, y * scale, x * scale + scale, y * scale + scale), fill=(v, v, v) if (x, y) in s.floor else (v, v // 2, v // 2))
        return im
    def deep(s):
        """the woods a long way down: wherever there is no mountain, treetops"""
        ok = lambda x, y: 0 <= x < s.W and 0 <= y < s.H and s.g[y][x] == G and s.L[y][x] == 0
        for y in range(s.H % 2, s.H - 1, 2):
            for x in range(0, s.W - 1, 2):
                if all(ok(x + a, y + b) for a in (0, 1) for b in (0, 1)) and (y == 0 or ok(x, y - 1) and ok(x + 1, y - 1)): s.tree((x, y))
    def scatter(s, seed, n, name=None):
        """loose rock near the walls and brinks, never where it would shut a way"""
        r = random.Random(seed); c = sorted(k for k in s.floor if (name is None or s.name.get(k) == name) and s.g[k[1]][k[0]] in (0x071, G)); r.shuffle(c)
        for x, y in c:
            if not n: break
            near = [(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1) if (i or j) and 0 <= x + i < s.W and 0 <= y + j < s.H]
            wall = [k for k in near if s.solid[k[1]][k[0]]]
            if not 1 <= len(wall) <= 3 or any(s.g[b][a] in (0x0AF, 0x0CF, 0x3EB, 0x0A7, 0x0E0, 0x0E1) or 0x3D8 <= s.g[b][a] <= 0x3EB or 0x318 <= s.g[b][a] <= 0x321 for a, b in near): continue
            ring = [(x + i, y + j) for i, j in ((0, -1), (1, -1), (1, 0), (1, 1), (0, 1), (-1, 1), (-1, 0), (-1, -1))]; o = [0 <= a < s.W and 0 <= b < s.H and not s.solid[b][a] for a, b in ring]
            if sum(o[i] != o[i - 1] for i in range(8)) > 2: continue
            s.rocks((x, y)); n -= 1
