"""Shared pieces for the Kantu Falls east side / Route 304 mockups. Read only: nothing here writes a map or a tileset.

A grid cell is a metatile id in the map's own tileset, or (tileset, id) for a piece borrowed from another one.
Woods trees are always whole: tip row, crown row, trunk row. The tip goes on the cell above the crown, drawn for whatever is
there (grass, tall grass, another tree's trunk), so a tree can never come out cut in half; check() proves it.
"""
import os, sys, struct, json
from PIL import Image, ImageDraw
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'galangal'))
import kit  # noqa
KR = kit.KR
G, TALL, FLOW = 0x001, 0x00D, 0x004
WATER = 0x170
WET = {0x170, 0x171, 0x188, 0x189, 0x18A, 0x190, 0x192, 0x198, 0x19A, 0x150, 0x151, 0x158, 0x159, 0x0C1, 0x175, 0x176, 0x17D, 0x17E}
LEDGES = {0x085: 'W', 0x0FE: 'W', 0x106: 'W', 0x086: 'E', 0x0FF: 'E', 0x107: 'E', 0x087: 'S', 0x0D5: 'S', 0x0D6: 'S'}
CORNERS = {0x06E, 0x06F, 0x08D, 0x08E}
ROCK = set(range(0x070, 0x07E)) | {0x089, 0x091, 0x0A9, 0x17A, 0x17B, 0x17C, 0x182, 0x184, 0x0B9, 0x0BB, 0x0BC, 0x179, 0x1F6, 0x1F7}   # cliffs and falls bring their own water edge
TIPS = {0x1CE, 0x1CF, 0x1C6, 0x1C7, 0x0FD, 0x12E}
STILE = {'gTileset_TosaReserveShrines'}


class Map:
    def __init__(s, grid, solid):
        s.g = grid; s.H = len(grid); s.W = len(grid[0]); s.solid = solid; s.T = set(); s.props = {}; s.err = []
    def put(s, x, y, v, solid=None):
        s.g[y][x] = v
        if solid is not None: s.solid[y][x] = solid
    def rect(s, x0, y0, x1, y1, v, solid=0):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1): s.put(x, y, v, solid)
    # --- ground ---
    def patch(s, cells, kind):
        """sand or pale trodden grass, edged from its own shape"""
        N = {'sand': (0x118, 0x120, 0x128), 'pale': (0x1D0, 0x1D8, 0x1E0)}[kind]; c = set(cells)
        for x, y in c:
            on = lambda a, b: (a, b) in c or not (0 <= a < s.W and 0 <= b < s.H)
            row = 0 if not on(x, y - 1) else 2 if not on(x, y + 1) else 1
            col = 0 if not on(x - 1, y) else 2 if not on(x + 1, y) else 1
            if not on(x, y - 1) and not on(x, y + 1) or not on(x - 1, y) and not on(x + 1, y): s.err.append(('one-wide path', x, y))
            s.put(x, y, N[row] + col, 0)
    # --- ledges ---
    def ledge(s, x0, x1, y, l='cap', r='cap'):
        """hop south. l / r: 'cap', or 'join' where a corner piece is put by side()"""
        for x in range(x0, x1 + 1):
            s.put(x, y, 0x0D5 if x == x0 and l == 'cap' else 0x0D6 if x == x1 and r == 'cap' else 0x087, 1)
    def side(s, x, y0, y1, d, top='cap', bottom='cap'):
        """hop west or east. top / bottom: 'cap', or 'in' / 'out' for a corner joined to a run of ledge()"""
        mid, t, b = (0x085, 0x0FE, 0x106) if d == 'W' else (0x086, 0x0FF, 0x107)
        for y in range(y0, y1 + 1): s.put(x, y, mid, 1)
        s.put(x, y0, t if top == 'cap' else 0x06F if d == 'W' else 0x06E, 1)
        s.put(x, y1, b if bottom == 'cap' else 0x08D if d == 'W' else 0x08E, 1)
    # --- trees ---
    def tree(s, *pts):
        for x, y in pts: s.T.add((x, y))
    def grow(s):
        T = s.T; own = {}
        for x, y in T:
            for c in ((x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)):
                if c in own: s.err.append(('trees overlap', c))
                own[c] = (x, y)
        for x, y in sorted(T, key=lambda t: t[1]):
            lf, rt = (x - 1, y) in own or x == 0, (x + 2, y) in own or x + 2 >= s.W
            q = [(x, y, 0x1D4 if lf else 0x1D6), (x + 1, y, 0x1D5 if rt else 0x1D7), (x, y + 1, 0x1DC), (x + 1, y + 1, 0x1DD)]
            for a, b, v in q:
                if 0 <= a < s.W and 0 <= b < s.H:
                    if isinstance(s.g[b][a], int) and (s.g[b][a] in WET or s.g[b][a] in LEDGES or s.g[b][a] in CORNERS): s.err.append(('tree on water or ledge', a, b))
                    s.put(a, b, v, 1)
        for x, y in T:
            if y == 0: continue
            a, b = own.get((x, y - 1)), own.get((x + 1, y - 1))
            if a and b:
                if a == b: s.put(x, y - 1, 0x1E4, 1); s.put(x + 1, y - 1, 0x1E5, 1)
                else: s.put(x, y - 1, 0x1F2, 1); s.put(x + 1, y - 1, 0x1F3, 1)
            elif a or b: s.err.append(('tip half on a tree', x, y))
            else:
                for i in (0, 1):
                    v = s.g[y - 1][x + i]
                    if v in (G, FLOW): s.put(x + i, y - 1, 0x1CE + i)
                    elif v == TALL: s.put(x + i, y - 1, 0x1C6 + i)
                    elif 0x1D0 <= (v if isinstance(v, int) else 0) <= 0x1E2 and v not in (0x1D4, 0x1D5, 0x1DC, 0x1DD): s.put(x + i, y - 1, 0x1CE + i)
                    elif isinstance(v, tuple) and v[0] == 'mouth': s.put(x + i, y - 1, ('mouth', v[1], 'tipL' if i == 0 else 'tipR', v[3]))
                    else: s.err.append(('no tip piece for', x + i, y - 1, v))
    def small(s, x, y, n=1):
        """n narrow trees in a column, the first crown on row y"""
        for v, yy in [(None, y - 1)]:
            u = s.g[yy][x]
            if u == G: s.put(x, yy, 0x0FD)
            elif u == TALL: s.put(x, yy, 0x12E)
            else: s.err.append(('no small tip for', x, yy, u))
        for k in range(n + 1): s.free(x, y + k)
        s.put(x, y, 0x00E if n == 1 else 0x0F8, 1 if n > 1 else 0)
        for k in range(1, n): s.put(x, y + k, 0x0FC if k == n - 1 else 0x0F8, 1)     # each body carries the next tip
        s.put(x, y + n, 0x016, 1)
    def bush(s, *pts):
        for i, (x, y) in enumerate(pts):
            s.free(x, y); s.put(x, y, (0x0F2, 0x0F3, 0x0F5)[(x * 3 + y) % 3], 1)
    def flowers(s, *pts):
        for x, y in pts: s.free(x, y); s.put(x, y, FLOW, 0)
    def free(s, x, y):
        if s.g[y][x] != G: s.err.append(('not plain grass', x, y, s.g[y][x]))
    def one(s, x, y, v, solid=1): s.free(x, y); s.put(x, y, v, solid)
    def log(s, x, y, n=3, moss=False, ts=None):
        ids = [0x314, 0x315, 0x316] if moss else [0x310, 0x311, 0x313]
        for i, v in enumerate(ids[:1] + ids[1:2] * (n - 2) + ids[2:]): s.free(x + i, y); s.put(x + i, y, v if ts is None else (ts, v), 1)
    # --- water ---
    def banks(s, x0, y0, x1, y1, skip=()):
        """edge the raw blocked-out water with General's banks, as the temple island has. Its south shore stays plain, as in Emerald"""
        w = [[isinstance(v, int) and v in WET or (isinstance(v, int) and v in s.bridge) for v in r] for r in s.g]
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if s.g[y][x] != WATER or (x, y) in skip: continue
                n = lambda a, b: 0 <= a < s.W and 0 <= b < s.H and not w[b][a] and s.g[b][a] not in ROCK
                U, L, R = n(x, y - 1), n(x - 1, y), n(x + 1, y)
                if L and R: s.err.append(('water one wide', x, y))
                v = 0x188 if U and L else 0x18A if U and R else 0x189 if U else 0x190 if L else 0x192 if R else 0x198 if n(x - 1, y - 1) else 0x19A if n(x + 1, y - 1) else WATER
                s.g[y][x] = v
    # --- proofs ---
    def check(s):
        g = s.g; e = list(s.err); I = lambda x, y: g[y][x] if 0 <= x < s.W and 0 <= y < s.H else None
        for y in range(s.H):
            for x in range(s.W):
                v = g[y][x]
                if v in (0x1D4, 0x1D6) and y and I(x, y - 1) not in (0x1CE, 0x1C6, 0x1E4, 0x1F2) and not isinstance(I(x, y - 1), tuple): e.append(('crown with no tip', x, y))
                if v in (0x1D4, 0x1D6) and y + 1 < s.H and not (isinstance(I(x, y + 1), tuple) and I(x, y + 1)[2] == 'footL') and I(x, y + 1) not in (0x1DC, 0x1E4, 0x1F3, 0x1F2): e.append(('crown with no trunk', x, y))
                if v == 0x1CE and I(x, y + 1) not in (0x1D4, 0x1D6): e.append(('tip with no crown', x, y))
                # ledges: every open end is a cap or a corner
                if v == 0x087:
                    if I(x - 1, y) not in (0x087, 0x0D5, 0x08D, 0x06E): e.append(('ledge end L', x, y))
                    if I(x + 1, y) not in (0x087, 0x0D6, 0x08E, 0x06F): e.append(('ledge end R', x, y))
                if v == 0x085 and (I(x, y - 1) not in (0x085, 0x0FE, 0x06F) or I(x, y + 1) not in (0x085, 0x106, 0x08D)): e.append(('west ledge end', x, y))
                if v == 0x086 and (I(x, y - 1) not in (0x086, 0x0FF, 0x06E) or I(x, y + 1) not in (0x086, 0x107, 0x08E)): e.append(('east ledge end', x, y))
        return e
    def walk(s, start, blocked=(), stop=()):
        """every square reached on foot; ledges are hopped one way"""
        seen = {start}; q = [start]; par = {start: None}; bl = set(blocked)
        while q:
            x, y = q.pop(0)
            for d, dx, dy in (('N', 0, -1), ('S', 0, 1), ('W', -1, 0), ('E', 1, 0)):
                a, b = x + dx, y + dy
                if not (0 <= a < s.W and 0 <= b < s.H): continue
                if isinstance(g := s.g[b][a], int) and LEDGES.get(g) == d: a, b = a + dx, b + dy
                if not (0 <= a < s.W and 0 <= b < s.H) or s.solid[b][a] or (a, b) in seen or (a, b) in bl: continue
                seen.add((a, b)); par[a, b] = (x, y); q.append((a, b))
        return seen, par


def route(par, end):
    o = []
    while end: o.append(end); end = par[end]
    return o[::-1]


_mouth = {}
def mouth_img(k):
    """('mouth', shade 0-3, part, warp): the dark gap, plain or with a tree's tip in front ('tipL/R') a tree's trunk behind ('footL/R') or the crowns below it ('crownL/R'), or the skirts of the crowns above it ('underL/R')"""
    import art
    if not _mouth: art.make(2); _mouth.update({i: art.NEW['mouth%d' % i].convert('RGBA') for i in range(4)})
    im = _mouth[k[1]].copy()
    if k[2] == 'plain': return im
    t = KR.TS('gTileset_Galangal'); m = {'tipL': 0x1CE, 'tipR': 0x1CF, 'footL': 0x1DC, 'footR': 0x1DD, 'crownL': 0x1D4, 'crownR': 0x1D5, 'underL': 0x1D4, 'underR': 0x1D5}[k[2]]
    src = t.img(m).load(); px = im.load(); lit = {t.pal[2][i] for i in (12, 13, 14, 15)[:1 + max(1, k[1])]} if k[2][:4] == 'foot' else {t.pal[2][13]}
    if k[2][:3] == 'tip':                       # only the crown, which is that piece's upper layer
        for q, e in enumerate(t.mt[m][4:]):
            if not e & 1023: continue
            tl = t.tiles[e & 1023]
            for y in range(8):
                for x in range(8):
                    v = tl[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                    if v: px[(q & 1) * 8 + x, (q >> 1) * 8 + y] = t.pal[e >> 12][v] + (255,)
        return im
    for y in range(16):
        for x in range(16):
            if src[x, y] not in lit or k[2][:5] == 'crown' and y > 8 or k[2][:5] == 'under' and y < 8: px[x, y] = src[x, y] + (255,)
    return im


def draw(g, tsname, scale=1):
    t = KR.TS(tsname); H, W = len(g), len(g[0]); im = Image.new('RGBA', (W * 16, H * 16)); c = {}
    for y in range(H):
        for x in range(W):
            k = g[y][x]
            if k not in c: c[k] = (t.img(k) if isinstance(k, int) else mouth_img(k) if k[0] == 'mouth' else kit.cell_img(k)).convert('RGBA')
            im.paste(c[k], (x * 16, y * 16))
    return im if scale == 1 else im.resize((im.width * scale, im.height * scale), 0)


def load(m):
    d = json.load(open(f'{ROOT}/data/maps/{m}/map.json')); l = KR.L[d['layout']]; g = KR.load(d['layout'])
    return d, l, [[v & 1023 for v in r] for r in g], [[1 if v >> 10 & 3 else 0 for v in r] for r in g]
