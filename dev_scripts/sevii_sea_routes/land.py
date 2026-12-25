"""Pieces for the longer Sevii sea routes, laid only in squares the game already uses. Read only: nothing here writes to a map.

Sea pieces come from S7 (`dev_scripts/sevii/sea.py`): sandbars in their shallows, reefs, rock spires, rock islets and dive
spots. Added here, all from General and Sevii Islands as the vanilla maps use them:
  - walkable shallows of any shape, as on Emerald's Routes 128 to 134 (General 0x19E and its edges);
  - rock standing in shallows, as on Route 128 (0x157, 0x15E, 0x166, ...);
  - grass islets on cliffs, beaches, tall grass, the big round trees and woods, and the white steps, as on Sevii's own land
    maps. Their edges (cliff faces, the shadow they throw on the water, the sand running into the sea) are learnt: every
    square of Sevii's land maps is sorted into water (W), sand (S) or grass on a cliff top (G), and for each the game's own
    choice is recorded against what lies round it. A new shape takes, square by square, the game's commonest answer for the
    closest surroundings it has seen.
"""
import collections, functools, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'sevii'))
from sea import *                                                    # noqa: E402,F403

SOURCES = ('OneIsland_TreasureBeach', 'OneIsland_KindleRoad', 'SixIsland_OutcastIsland', 'SixIsland_WaterPath', 'SixIsland_GreenPath',
           'TwoIsland_CapeBrink', 'FiveIsland_MemorialPillar', 'FiveIsland_Meadow', 'SixIsland_RuinValley', 'FiveIsland_WaterLabyrinth')
WATER_IDS = {0x170, 0x189, 0x190, 0x192, 0x198, 0x180, 0x181, 0x172, 0x123, 0x125, 0x12B, 0x12C, 0x12D, 0x145, 0x146, 0x11B, 0x11D, 0x2C, 0x34, 0x3C}
SAND_IDS = {0x124, 0x13D, 0x11C, 0x118, 0x119, 0x11A, 0x120, 0x121, 0x122, 0x128, 0x129, 0x12A}
REEF_IDS = {0x150, 0x151, 0x158, 0x159}
DECOR = {0xAF, 0xCF, 0x3, 0x4, 0xE, 0x16, 0x17, 0xC6, 0xC7, 0x1C6, 0x1C7, 0xD} | set(range(0x1CE, 0x1E6))
GRASS, TALL = 0x1, 0xD
TREE = [[0x1CE, 0x1CF], [0x1D4, 0x1D5], [0x1DC, 0x1DD]]               # the big round tree, 2 by 3, as on Water Path
STEPS = (0xAF, 0xCF)                                                # white steps cut into a cliff's face, as on Memorial Pillar
ROCK_IN_SHALLOW = (0x15E, 0x157, 0x15F, 0x166, ROCK, 0x167, 0x16E, 0x79, 0x16F, 0x74, 0x89, 0xBF, 0xBE)   # Route 128
N8 = ((-1, -1), (0, -1), (1, -1), (-1, 0), (1, 0), (-1, 1), (0, 1), (1, 1))
WEIGHT = (1, 3, 1, 3, 3, 1, 3, 1)
UNDER_ROCK = 0x213                                                  # the plain sea-floor rock S7 fills hollows with


def cls(v):
    if v in WATER_IDS or v in REEF_IDS: return 'W'
    if v in SAND_IDS: return 'S'
    if v == ROCK: return 'R'
    if v < 0x100 or v in DECOR: return 'G'
    return None


@functools.lru_cache(None)
def rules():
    seen = collections.defaultdict(collections.Counter)
    for m in SOURCES:
        g = grid(m); h, w = len(g), len(g[0]); c = [[cls(v) for v in r] for r in g]
        for y in range(1, h - 1):
            for x in range(1, w - 1):
                if g[y][x] in DECOR or g[y][x] in REEF_IDS or c[y][x] is None: continue
                k = (c[y][x],) + tuple(c[y + j][x + i] for i, j in N8)
                if None not in k and 'R' not in k: seen[k][g[y][x]] += 1
    return {k: n.most_common(1)[0][0] for k, n in seen.items()}


def pick(k):
    r = rules()
    if k in r: return r[k]
    return min(((sum(wt for a, b, wt in zip(kk[1:], k[1:], WEIGHT) if a != b), v) for kk, v in r.items() if kk[0] == k[0]))[1]


S7 = 'ccb30bb241'                                                     # the commit before these routes were installed: S7's sea maps as they were
S7_MAPS = ('SeviiSeaRouteA', 'SeviiSeaRouteB', 'SeviiSeaRouteC', 'SeviiSeaRouteD', 'Underwater_SeviiSeaRouteA', 'Underwater_SeviiSeaRouteB', 'Underwater_SeviiSeaRouteC', 'Underwater_SeviiSeaRouteD')


@functools.lru_cache(None)
def s7(name):
    """S7's map as it was (layout info, cells, objects), read from git, so nothing here reads what install.py wrote"""
    import json, subprocess
    show = lambda p: subprocess.run(['git', '-C', ROOT, 'show', f'{S7}:{p}'], capture_output=True, check=True).stdout      # noqa: E731
    m = json.loads(show(f'data/maps/{name}/map.json')); l = next(x for x in json.loads(show('data/layouts/layouts.json'))['layouts'] if x and x['id'] == m['layout'])
    raw = show(l['blockdata_filepath']); return l, struct.unpack('<%dH' % (len(raw) // 2), raw), m['object_events']


def s7_grid(name):
    l, c, _ = s7(name); w = l['width']
    return [[c[y * w + x] & 1023 for x in range(w)] for y in range(l['height'])]


@functools.lru_cache(None)
def passable():
    """the collision bit each metatile has on Sevii's maps (the commonest), so a mockup can be walked"""
    seen = collections.defaultdict(collections.Counter)
    for m in SOURCES + ('SeviiSeaRouteA', 'SeviiSeaRouteB', 'SeviiSeaRouteC', 'SeviiSeaRouteD', 'OneIsland', 'TwoIsland', 'FourIsland', 'FiveIsland', 'SixIsland', 'SevenIsland'):
        _, c = s7(m)[:2] if m in S7_MAPS else layout(m)
        for v in c: seen[v & 1023][v >> 10 & 3] += 1
    return {k: n.most_common(1)[0][0] == 0 for k, n in seen.items()}


@functools.lru_cache(None)
def behaviour():
    a = open(os.path.join(ROOT, 'data/tilesets/primary/general/metatile_attributes.bin'), 'rb').read()
    return struct.unpack('<%dH' % (len(a) // 2), a)


def surf(v): return v < 512 and behaviour()[v] & 0xFF in (0x12, 0x15)          # deep or ocean water: Surf
def shallow(v): return v < 512 and behaviour()[v] & 0xFF == 0x17                # shallow water: walk


def opened(cells):
    """no strips one square wide: keep only squares that sit in a 2 by 2 block of the shape"""
    keep = set()
    for x, y in cells:
        for a, b in ((0, 0), (-1, 0), (0, -1), (-1, -1)):
            if all((x + a + i, y + b + j) in cells for i in (0, 1) for j in (0, 1)): keep.add((x, y)); break
    return keep


def poly(pts, r):
    """a thick line through the points: for winding sandbars, channels and coasts"""
    out = set()
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        n = max(1, int(max(abs(x1 - x0), abs(y1 - y0))))
        for i in range(n + 1):
            t = i / n; out |= oval(x0 + (x1 - x0) * t, y0 + (y1 - y0) * t, r, r)
    return out


def way(r, *pts):
    """a tunnel on the sea floor r squares to each side, along a line of points (as S7's sea_maps.way)"""
    c = set()
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        n = max(abs(x1 - x0), abs(y1 - y0)) * 2 or 1
        for i in range(n + 1): c |= oval(x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n, r, r * .8)
    return c


def rect(x, y, w, h): return {(x + i, y + j) for i in range(w) for j in range(h)}


class Route:
    """a sea route, built in layers and laid in one go by finish()"""
    def __init__(self, w, h):
        self.w, self.h = w, h; self.g = [[WATER] * w for _ in range(h)]
        self.fixed = {}; self.L = collections.defaultdict(set); self.marks = []; self.deep = set(); self.people = []; self.pins = []
        self.borders = []

    def paste(self, g, x0, y0, skip=None):
        for y, r in enumerate(g):
            for x, v in enumerate(r):
                if 0 <= x0 + x < self.w and 0 <= y0 + y < self.h and (skip is None or not skip(x, y)): self.fixed[(x0 + x, y0 + y)] = v

    def clear(self, cells):
        for c in cells: self.fixed.pop(c, None)

    def add(self, k, cells): self.L[k] |= {(x, y) for x, y in cells if 0 <= x < self.w and 0 <= y < self.h}

    def shallows(self, cells): self.add('H', cells)
    def sandbar(self, cells): cells = opened(set(cells)); self.add('B', cells); self.add('H', ring(cells))
    def shoal(self, cells): cells = opened(set(cells)); self.add('K', cells); self.add('H', ring(cells))
    def islet(self, cells): self.add('C', opened(set(cells)))
    def land(self, cells): self.add('G', opened(set(cells)))
    def beach(self, cells): self.add('S', set(cells))
    def tall(self, cells): self.marks.append(('tall', set(cells)))
    def tree(self, x, y): self.marks.append(('tree', x, y))
    def wood(self, x, y, cols, rows, stagger=None):
        """a wood of big trees: cols trees across, rows deep, each row standing one square in front of the last.
        stagger moves a column down (or up) by that many squares, and gives it that many more or fewer rows"""
        for c in range(cols):
            s = stagger[c] if stagger and c < len(stagger) else 0
            dy, dr = s if isinstance(s, tuple) else (s, 0)
            self.marks.append(('wood', x + 2 * c, y + dy, 1, rows + dr))

    def wall(self, pts, spires=3):
        """a line of reefs and rock spires along the points, every second square, as S7 closes a side"""
        line = []
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            n = max(abs(x1 - x0), abs(y1 - y0)) // 2
            for i in range(n + (1 if (x1, y1) == pts[-1] else 0)): line.append((x0 + (x1 - x0) * i // max(n, 1), y0 + (y1 - y0) * i // max(n, 1)))
        for i, (x, y) in enumerate(line): self.marks.append(('spire' if spires and i % spires == spires - 1 else 'reef', x, y, 'quiet'))
    def border(self, side, a, b, lo=0, hi=3, seed=0, run=None):
        """small sea rocks along one map edge from a to b (x for n and s, y for w and e), one every two squares, each at most
        one square further in or out than the last, so they step in and out with no way between them (as S7's sea_maps.reefs,
        and Emerald's open sea). lo and hi: how far in from the edge they may stand"""
        import random
        rnd = random.Random(f'{side} {a} {b} {seed}'); o = rnd.randint(lo, hi)
        for t in range(a, b, 2):
            o = max(lo, min(hi, o + rnd.choice((-1, 0, 1))))
            x, y = {'n': (t, o), 's': (t, self.h - 2 - o), 'w': (o, t), 'e': (self.w - 2 - o, t)}[side]
            self.borders.append((min(max(x, 0), self.w - 2), min(max(y, 0), self.h - 2), rnd.random() < .2))

    def steps(self, x, y): self.marks.append(('steps', x, y))
    def reef(self, *pts): self.marks += [('reef', x, y) for x, y in pts]
    def spire(self, *pts): self.marks += [('spire', x, y) for x, y in pts]
    def dive(self, cells, room=None):
        """a dark patch to dive from, and the sea floor under it: room is the cave you swim (the patch itself if none)"""
        cells = set(cells); self.marks.append(('dive', cells)); self.__dict__.setdefault('rooms', set()).update(room or cells | ring(cells))
    def who(self, name, x, y, frame=0, note=None): self.people.append((name, x, y, frame, note))
    def floor_item(self, x, y): self.__dict__.setdefault('floor_items', []).append((x, y))       # an item on the sea floor
    def pin(self, n, x, y): self.pins.append((n, x, y))
    def art(self, name, x, y): self.__dict__.setdefault('arts', []).append((name, x, y))   # a supplied piece, its foot's left square on x, y

    def finish(self):
        L, w, h = self.L, self.w, self.h
        land = L['G'] | L['S']
        L['H'] -= land | L['B'] | L['K'] | L['C']; L['B'] -= L['G'] | L['K']; L['S'] -= L['G']
        g = self.g
        for (x, y) in L['H']: g[y][x] = edge(L['H'] | L['B'] | L['K'] | land, x, y, SHALLOW_IN_SEA)
        for (x, y) in L['B']: g[y][x] = edge(L['B'] | land | L['K'], x, y, SAND_IN_SHALLOW)
        for (x, y) in L['K']: g[y][x] = edge(L['K'], x, y, ROCK_IN_SHALLOW)
        for (x, y) in L['C']: g[y][x] = edge(L['C'], x, y, CLIFF)
        cl = [['W'] * w for _ in range(h)]
        for x, y in L['G']: cl[y][x] = 'G'
        for x, y in L['S'] | L['B']: cl[y][x] = 'S'
        at = lambda x, y: cl[min(max(y, 0), h - 1)][min(max(x, 0), w - 1)]
        soft = L['H'] | L['B'] | L['K'] | L['C']
        for y in range(h):
            for x in range(w):
                c = cl[y][x]
                if (x, y) in soft and c != 'G': continue
                k = (c,) + tuple(at(x + i, y + j) for i, j in N8)
                if c == 'W' and set(k) == {'W'}: continue
                v = pick(k) if set(k) != {c} else {'G': GRASS, 'S': SAND}[c]
                if c != 'W' or (v != WATER and (x, y) not in soft): g[y][x] = v
        for (x, y), v in self.fixed.items(): g[y][x] = v
        free = lambda x, y: all(0 <= x + i < w and 0 <= y + j < h and g[y + j][x + i] == WATER for i in (0, 1) for j in (0, 1))
        for x, y, reef in self.borders:
            if free(x, y): stamp(g, x, y, [[0x150, 0x151], [0x158, 0x159]] if reef else [[0x175, 0x176], [0x17D, 0x17E]])
        for m in self.marks:
            if m[0] == 'tree': stamp(g, m[1], m[2], TREE)
            elif m[0] == 'wood':
                _, x0, y0, cols, rows = m
                for c in range(cols):
                    x = x0 + 2 * c; col = [(0x1CE, 0x1CF), (0x1D4, 0x1D5)] + [(0x1E4, 0x1E5), (0x1D4, 0x1D5)] * (rows - 1) + [(0x1DC, 0x1DD)]
                    for j, (a, b) in enumerate(col): g[y0 + j][x], g[y0 + j][x + 1] = a, b
            elif m[0] == 'tall':
                for x, y in m[1]:
                    if g[y][x] == GRASS: g[y][x] = TALL
            elif m[0] == 'steps': g[m[2]][m[1]], g[m[2]][m[1] + 1] = STEPS
            elif m[0] in ('reef', 'spire'):
                if free(m[1], m[2]): stamp(g, m[1], m[2], [[0x150, 0x151], [0x158, 0x159]] if m[0] == 'reef' else [[0x175, 0x176], [0x17D, 0x17E]])
                elif len(m) < 4: print(m[0], 'in the way at', m[1], m[2])
            elif m[0] == 'dive':
                bad = [c for c in m[1] if g[c[1]][c[0]] != WATER]
                if bad: print('dive spot not on open sea at', sorted(bad)[:4])
                self.deep |= m[1]
                for x, y in m[1]: g[y][x] = 0x14F if all((x + i, y + j) in m[1] for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))) else 0x14E
        return self

    def open(self, x, y):
        v = self.g[y][x]; p = passable()
        return p.get(v, v in WATER_IDS or v in SHALLOW_IN_SEA or v in SAND_IN_SHALLOW or v in (0x14E, 0x14F, WATER))

    def reach(self, starts):
        seen, q = set(starts), list(starts)
        while q:
            x, y = q.pop()
            for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if 0 <= a < self.w and 0 <= b < self.h and (a, b) not in seen and self.open(a, b): seen.add((a, b)); q.append((a, b))
        return seen

    def walkable(self): return {(x, y) for y in range(self.h) for x in range(self.w) if self.open(x, y) and not surf(self.g[y][x])}
