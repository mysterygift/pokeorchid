"""A cave floor from its terraces (Mt. Batok inside): what climb.py does for the outside. Read only.

Floors are outlines at a height, cut into solid rock. Every drop is one piece per step of height on every side, as in Emerald's
Victory Road, so walls stack and curve with the plan. Every corner piece comes from the heights, inner ones included, and odd()
lists any two neighbouring pieces that no cave in Emerald puts side by side (learned from the vanilla layouts, cave_pairs.json).

  ground  the metatile; land in .name (cell -> terrace); .wet water; heights in .L
"""
import json, os, random, sys
from collections import deque
from PIL import Image, ImageDraw
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
FL, RO = 0x211, 0x201
EDGE = {'N': 0x209, 'W': 0x210, 'E': 0x212, 'SW': 0x218, 'S': 0x219, 'SE': 0x21A}
DECK, RUNG, SHORE_E = 0x39F, 0x3A5, 0x3A6              # new in gTileset_Cave: the six deck pieces, wooden rungs on a rock face, and 0x179 the other way round
JUMP = {0x24E: 'S', 0x252: 'S', 0x24F: 'S', 0x24C: 'S', 0x251: 'S', 0x24D: 'S'}


class Hollow:
    def __init__(s, W, H, floors, wall=2, reach=3, seed=1, deep=1):
        s.W, s.H, s.err = W, H, []; s.name, s.wet, s.g, s.solid = {}, set(), [[FL] * W for _ in range(H)], [[1] * W for _ in range(H)]
        s.elev, s.marks, s.rough, s.over = {}, {}, set(), set(); base = [[None] * W for _ in range(H)]; s.stairs_ = []
        for n, h, poly in floors:
            im = Image.new('1', (W, H)); d = ImageDraw.Draw(im)
            for p in poly if isinstance(poly[0], list) else [poly]: d.polygon(p, fill=1)
            px = im.load(); c = {(x, y) for x in range(W) for y in range(H) if px[x, y]}
            for x, y in s.open(c): base[y][x] = h; s.name[x, y] = n
        # rock: `wall` steps above the nearest floor, a shelf of uneven width, then up to the mountain's own height
        near = [[None] * W for _ in range(H)]; q = deque()
        for x, y in s.name: near[y][x] = (0, base[y][x]); q.append((x, y))
        while q:
            x, y = q.popleft(); d, h = near[y][x]
            for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if 0 <= a < W and 0 <= b < H and (near[b][a] is None or near[b][a][0] == d + 1 and near[b][a][1] < h): near[b][a] = (d + 1, h); q.append((a, b))
        top = s.top = max(h for _, h, _ in floors) + wall - deep; r = random.Random(seed); lump = [(r.randrange(W), r.randrange(H), r.uniform(3, 7), r.uniform(0, 4)) for _ in range(W * H // 40)]
        def shelf(x, y): return reach + max((v for a, b, k, v in lump if (x - a) ** 2 + (y - b) ** 2 <= k * k), default=0)
        s.L = [[base[y][x] if base[y][x] is not None else near[y][x][1] + wall if near[y][x][0] <= shelf(x, y) and 3 <= x < W - 3 and 3 <= y < H - 3 else top for x in range(W)] for y in range(H)]
        s.settle()
    def open(s, c):
        k = {(x, y) for x, y in c if all((x + i, y + j) in c for i in range(3) for j in range(3))}
        return {(x + i, y + j) for x, y in k for i in range(3) for j in range(3)}
    def at(s, x, y): return s.L[min(max(y, 0), s.H - 1)][min(max(x, 0), s.W - 1)]
    def settle(s):
        """one step of height at a time in every direction, and no ridge or slot under three squares: then every corner has a piece"""
        W, H = s.W, s.H; R3 = [(i, j) for i in range(3) for j in range(3)]; G9 = [(i, j) for i in (-1, 0, 1) for j in (-1, 0, 1)]
        raw = [r[:] for r in s.L]
        for _ in range(48):                                         # the cone: faces fall one row to a step
            n = [[max(s.L[y][x], max(s.at(x + i, y + j) for i, j in G9) - 1) for x in range(W)] for y in range(H)]
            if n == s.L: break
            s.L = n
        def sift(f, g, k=3):                                             # opening (min then max) or closing over 3 x 3
            K = [(i, j) for i in range(k) for j in range(k)]; q = k - 1; e = [[f(s.at(x + i, y + j) for i, j in K) for x in range(-q, W)] for y in range(-q, H)]
            return [[g(e[y + q - j][x + q - i] for i, j in K) for x in range(W)] for y in range(H)]
        for _ in range(20):
            old = s.L; s.L = sift(min, max, 4); s.L = sift(max, min)
            if s.L == old: break
        else: s.err.append(('did not settle',))
        s.name = {(x, y): n for (x, y), n in s.name.items() if s.L[y][x] == raw[y][x]}
        for _ in range(3):                                          # rock shaved off level with a floor joins it
            for (x, y), n in list(s.name.items()):
                for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if 0 <= a < W and 0 <= b < H and (a, b) not in s.name and s.L[b][a] == s.L[y][x] and raw[b][a] != s.L[b][a]: s.name[a, b] = n
        for y in range(H):
            for x in range(W):
                n = s.L[y][x]
                if s.at(x - 1, y) < n and s.at(x + 1, y) < n or s.at(x, y - 1) < n and s.at(x, y + 1) < n: s.err.append(('rock one wide', x, y))
    # ---- water: level with the floor round it
    def water(s, *polys, only=None):
        for p in polys:
            im = Image.new('1', (s.W, s.H)); ImageDraw.Draw(im).polygon(p, fill=1); px = im.load()
            c = {(x, y) for x in range(s.W) for y in range(s.H) if px[x, y] and (x, y) in s.name}
            for q in s.open(c) if len(c) > 9 else c: s.wet.add(q)
    def piece(s, x, y):
        n = s.L[y][x]; l = {k: s.at(x + i, y + j) < n for k, i, j in (('N', 0, -1), ('S', 0, 1), ('W', -1, 0), ('E', 1, 0), ('NW', -1, -1), ('NE', 1, -1), ('SW', -1, 1), ('SE', 1, 1))}
        W = lambda *c: any(((x + i, y + j) in s.wet) for i, j in c); R = lambda *c: any((x + i, y + j) in s.rough for i, j in c)
        if l['S']: return EDGE['S' + ('W' if l['W'] else 'E' if l['E'] else '')]
        if l['N']:
            if W((0, -1)): return 0x354 if l['W'] else 0x356 if l['E'] else 0x355
            if l['W']: return 0x208 if R((-1, 0)) and R((0, -1)) else 0x220
            if l['E']: return 0x20A if R((1, 0)) and R((0, -1)) else 0x222
            return 0x209
        if l['W']: return 0x210
        if l['E']: return 0x212
        if l['SW']: return 0x21C
        if l['SE']: return 0x21B
        if l['NW'] or l['NE']: return 0x2A4 if W((-1, -1)) and l['NW'] or W((1, -1)) and l['NE'] else 0x223
        return None
    def lay(s):
        """the ground, from the heights and the water; call before stairs, bridges and the rest"""
        # flat rock level with a floor beside it would look walkable: a small pocket joins the floor, a long shelf is shut off by loose rock
        near = lambda x, y: [(a, b) for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)) if 0 <= a < s.W and 0 <= b < s.H]; plug = []; done = set()
        for c in sorted(s.name):
            for q in near(*c):
                if q in s.name or q in done or s.piece(*q) is not None or s.at(*q) != s.at(*c): continue
                pool, st = {q}, [q]
                while st:
                    for k in near(*st.pop()):
                        if k not in s.name and k not in pool and s.piece(*k) is None: pool.add(k); st.append(k)
                if len(pool) <= 60:
                    for k in pool: s.name[k] = s.name[c]
                else: done |= pool; plug += [k for k in pool if any(t in s.name for t in near(*k))]
        s.wet = s.open({c for c in s.wet if c in s.name and s.piece(*c) is None}); w = s.wet
        for x in range(s.W):
            for y in range(s.H):
                p = s.piece(x, y); c = (x, y)
                if c in w:
                    land = lambda i, j: (x + i, y + j) not in w and 0 <= x + i < s.W and 0 <= y + j < s.H
                    N, W, E = land(0, -1), land(-1, 0), land(1, 0)
                    if W and E: s.err.append(('water one wide', x, y))
                    v = 0x180 if N and W else 0x181 if N and E else 0x189 if N else 0x190 if W else 0x192 if E else 0x198 if land(-1, -1) else 0x19A if land(1, -1) else 0x27B
                    if W and not N and not land(-1, -1): v = 0x179
                    if E and not N and not land(1, -1): v = SHORE_E
                    s.g[y][x] = v; s.solid[y][x] = 0; s.elev[c] = 1
                    if p is not None: s.err.append(('water on an edge', x, y))
                elif p is not None: s.g[y][x] = p; s.name.pop(c, None)
                elif c in s.name:
                    s.g[y][x] = RO if c in s.rough else FL; s.solid[y][x] = 0
                    if (x, y - 1) in w: s.g[y][x] = 0x244 if c in s.rough else 0x357
        s.plugs = plug
        for x, y in plug: s.put(x, y, 0x202 + (x + y) % 2, 1)
    def grit(s, seed, share=.4, *names):
        """rough ground in rounded patches"""
        r = random.Random(seed)
        for n in names or sorted(set(s.name.values())):
            own = sorted(c for c in s.name if s.name[c] == n); want = share * len(own); got = set()
            for _ in range(80):
                if len(got) >= want or not own: break
                px, py = r.choice(own); a, b = r.uniform(2, 4.5), r.uniform(1.3, 2.6); t = r.uniform(-.5, .5)
                got |= {(x, y) for x, y in own if ((x - px + t * (y - py)) / a) ** 2 + ((y - py) / b) ** 2 <= 1}
            s.rough |= got
    # ---- ways up and down
    def put(s, x, y, v, solid=None):
        s.g[y][x] = v
        if solid is not None: s.solid[y][x] = solid
    def land(s, x, y): return (x, y) in s.name and (x, y) not in s.wet
    def stair(s, x, y, w=2):
        """steps up the face whose foot is just above (x, y)"""
        while s.land(x, y): y -= 1
        a = y
        while not s.land(x, y):
            for i in range(w):
                if s.g[y][x + i] != 0x219: s.err.append(('stairs off a straight face', x + i, y, hex(s.g[y][x + i])))
                s.put(x + i, y, 0x204, 0); s.elev[x + i, y] = 3
            y -= 1
            if y < 1: s.err.append(('stairs run off', x, a)); return
        for i in range(w):
            if not s.land(x + i, y) or not s.land(x + i, a + 1): s.err.append(('stairs end on rock', x + i, y, a))
        s.stairs_.append((x, y, a))
    def rungs(s, x, y):
        while s.land(x, y): y -= 1
        while not s.land(x, y):
            if s.g[y][x] != 0x219: s.err.append(('rungs off a straight face', x, y, hex(s.g[y][x])))
            s.put(x, y, RUNG, 0); y -= 1
            if y < 1: s.err.append(('rungs run off', x)); return
    def ledge(s, x0, x1, y):
        """hop south, right across a gap between two walls"""
        for x in range(x0, x1 + 1):
            if not s.land(x, y) or not s.land(x, y + 1) or not s.land(x, y - 1): s.err.append(('ledge off the floor', x, y))
            s.put(x, y, 0x24E if x == x0 else 0x24F if x == x1 else 0x252, 1)
        for x in (x0 - 1, x1 + 1):
            if s.land(x, y): s.err.append(('ledge can be walked round', x, y))
    def falls(s, x0, x1, y):
        """water over the face just below the pool's brink at row y - 1, down to the pool below"""
        a = y
        while (x0, y) not in s.wet:
            for x in range(x0, x1 + 1):
                if s.g[y][x] != 0x219: s.err.append(('falls off a straight face', x, y, hex(s.g[y][x])))
                s.put(x, y, (0x0BB if x == x0 else 0x0BC if x == x1 else 0x0B3) if y == a else 0x0B9, 0); s.elev[x, y] = 1
            y += 1
            if y >= s.H: s.err.append(('falls run off', x0)); return
        for x in range(x0, x1 + 1): s.put(x, y, 0x374 if x == x0 else 0x376 if x == x1 else 0x375, 0)
        for x in range(x0, x1 + 1):
            if (x, a - 1) not in s.wet: s.err.append(('no water above the falls', x, a - 1))
    def bridge(s, x, y):
        """a deck two deep over the gap at (x, y), brink to brink; people walk under it where there is floor"""
        both = lambda a: s.land(a, y) and s.land(a, y + 1)
        lv = s.at
        a = b = x
        H_ = max(s.at(x - k, y) for k in range(0, 14))
        while not (both(a) and s.at(a, y) > s.at(x, y)): a -= 1; assert a >= 0, ('no brink west', x, y)
        while not (both(b) and s.at(b, y) > s.at(x, y)): b += 1; assert b < s.W, ('no brink east', x, y)
        if s.at(a, y) != s.at(b, y): s.err.append(('bridge between two heights', x, y, s.at(a, y), s.at(b, y)))
        for q in range(a + 1, b):
            i = 0 if q == a + 1 else 2 if q == b - 1 else 1
            for j in (0, 1):
                under = s.solid[y + j][q] == 0; s.put(q, y + j, DECK + i + 3 * j, 0); s.elev[q, y + j] = 15 if under else 4; s.over.add((q, y + j))
        for q in (a, b):
            for j in (0, 1): s.elev[q, y + j] = 0
        s.err += [('bridge row differs', x, y)] if any(s.solid[y + j][q] for q in (a, b) for j in (0, 1)) else []
    def up(s, x, y):
        """a ladder up on the wall: y is the floor square"""
        if not s.land(x, y) or s.g[y - 1][x] != 0x219: s.err.append(('ladder not under a wall', x, y, hex(s.g[y - 1][x])))
        s.put(x, y, 0x23E, 0); s.put(x, y - 1, 0x20F, 1); s.marks.setdefault('warp', []).append((x, y))
    def down(s, x, y):
        if not all(s.land(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1)): s.err.append(('hole too near a wall', x, y))
        s.put(x, y, 0x205, 0); s.marks.setdefault('warp', []).append((x, y))
    def out(s, x, y=None):
        """a way out to the south. Without y, the lowest floor in the column"""
        rim = [b for b in range(1, s.H - 1) if all(s.land(x + i, b) and s.g[b + 1][x + i] == 0x209 for i in (-1, 0, 1))]
        if not rim: s.err.append(('no edge for a way out', x, [(a, b) for a in range(s.W) for b in range(1, s.H - 1) if all(0 < a + i < s.W and s.land(a + i, b) and s.g[b + 1][a + i] == 0x209 for i in (-1, 0, 1))])); return
        y = max(rim) if y is None else min(rim, key=lambda b: abs(b - y))
        for i in (-1, 0, 1):
            if not s.land(x + i, y) or s.g[y + 1][x + i] != 0x209: s.err.append(('no straight edge for a way out', x + i, y, hex(s.g[y + 1][x + i])))
            s.put(x + i, y + 1, 0x258 + i + 1, 1)
        s.put(x, y, 0x23C, 0); s.marks.setdefault('warp', []).append((x, y)); return y
    def rocks(s, *pts):
        for x, y in pts:
            if s.g[y][x] not in (FL, RO) or s.solid[y][x]: s.err.append(('rock on', x, y, hex(s.g[y][x])))
            else: s.put(x, y, 0x202 + (x + y) % 2, 1)
    def scatter(s, seed, n):
        r = random.Random(seed); c = sorted(k for k in s.name if s.g[k[1]][k[0]] in (FL, RO)); r.shuffle(c)
        keep = {p for v in s.marks.values() for p in v}
        for x, y in c:
            if not n: break
            ring = [(x + i, y + j) for i, j in ((0, -1), (1, -1), (1, 0), (1, 1), (0, 1), (-1, 1), (-1, 0), (-1, -1))]; o = [not s.solid[b][a] and (a, b) not in s.wet for a, b in ring]
            if not 1 <= 8 - sum(o) <= 3 or sum(o[i] != o[i - 1] for i in range(8)) > 2 or any(s.g[b][a] not in (FL, RO, 0x219, 0x210, 0x212, 0x209, 0x220, 0x222, 0x208, 0x20A, 0x218, 0x21A) or max(abs(a - k), abs(b - l)) < 2 for a, b in ring for k, l in keep) \
                    or any(s.g[b][a] not in (FL, RO, 0x219, 0x210, 0x212, 0x209, 0x220, 0x222, 0x208, 0x20A, 0x218, 0x21A) for a, b in ring): continue
            s.rocks((x, y)); n -= 1
    # ---- things on the floor
    def mark(s, k, *pts):
        for x, y in pts:
            if s.solid[y][x] or (x, y) in s.wet or s.g[y][x] not in (FL, RO, 0x357, 0x244) and k != 'P': s.err.append(('nothing can stand here', k, x, y, hex(s.g[y][x])))
            s.marks.setdefault(k, []).append((x, y))
    def place(s, people={}, items={}, hidden={}):
        """people and things by the name of their script or flag, for the installer"""
        s.people, s.items, s.hidden = people, items, hidden
        for n, (x, y, d) in people.items(): s.mark('t' if d[0] != 'n' else 'n', (x, y))
        s.mark('o', *items.values()); s.mark('i', *hidden.values())
    def boulders(s, x, y, down=False):
        """a line of Strength boulders right across a passage through (x, y): three to push, loose rock at the sides if it is wider"""
        i, j = (0, 1) if down else (1, 0); a = b = 0
        while s.land(x - (a + 1) * i, y - (a + 1) * j): a += 1
        while s.land(x + (b + 1) * i, y + (b + 1) * j): b += 1
        l = [(x + k * i, y + k * j) for k in range(-a, b + 1)]
        if len(l) > 9: s.err.append(('passage too wide for boulders', x, y, len(l)))
        n = max(0, len(l) - 3); lo = n // 2; mid = l[lo:lo + 3]; s.rocks(*l[:lo], *l[lo + 3:]); s.mark('boulder', *mid)
        for q in mid:
            for k in (-2, -1, 1, 2):
                if not s.land(q[0] + k * j, q[1] + k * i) or s.solid[q[1] + k * i][q[0] + k * j]: s.err.append(('no room to push', q, k))
    # ---- proofs
    def el(s, x, y): return s.elev.get((x, y), 3 if not s.solid[y][x] else 0)
    def walk(s, start, block=(), surf=False, climb=False, strength=True, z0=3):
        """squares reached as the game walks: heights (3 floor, 4 deck, 15 both, 0 anything), ledges one way, water with Surf"""
        z0 = z0 if s.el(*start) in (0, 15) else s.el(*start); st = (start[0], start[1], z0); seen = {st}; q = deque([st]); par = {st: None}; bl = set(block)
        if not strength: bl |= set(s.marks.get('boulder', []))
        while q:
            u = q.popleft(); x, y, z = u
            for d, i, j in (('N', 0, -1), ('S', 0, 1), ('W', -1, 0), ('E', 1, 0)):
                a, b = x + i, y + j
                if not (0 <= a < s.W and 0 <= b < s.H): continue
                g = s.g[b][a]
                if g in JUMP:
                    if JUMP[g] != d: continue
                    a, b = a + i, b + j
                if s.solid[b][a] or (a, b) in bl: continue
                e = s.el(a, b)
                if e == 1:
                    if not surf or z not in (1, 3, 0) or s.g[b][a] in (0x0BB, 0x0BC, 0x0B3, 0x0B9) and d == 'N' and not climb: continue
                    n = (a, b, 1)
                else:
                    if z == 1:
                        if e not in (3, 0): continue
                        n = (a, b, 3)
                    elif e not in (0, 15) and z != 0 and e != z: continue
                    else: n = (a, b, z if e == 15 else e)
                if n in seen: continue
                seen.add(n); par[n] = u; q.append(n)
        return seen, par
    def odd(s):
        """neighbours that vanilla's caves never have"""
        P = json.load(open(os.path.join(HERE, 'cave_pairs.json'))); h, v = {tuple(p) for p in P['across']}, {tuple(p) for p in P['down']}; o = []
        ROCK = {0x208, 0x209, 0x20A, 0x210, 0x212, 0x218, 0x219, 0x21A, 0x21B, 0x21C, 0x220, 0x222, 0x223, FL}
        for y in range(s.H):
            for x in range(s.W):
                a = s.g[y][x]
                for b, k, t in ((s.g[y][x + 1] if x + 1 < s.W else None, h, 'across'), (s.g[y + 1][x] if y + 1 < s.H else None, v, 'down')):
                    if b is not None and a in ROCK and b in ROCK and (a, b) not in k: o.append((t, x, y, '%X' % a, '%X' % b))
        return o
    def check(s): return s.err
