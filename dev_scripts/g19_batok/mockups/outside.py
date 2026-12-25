"""G19 mockups: Mt. Batok's outside maps, drawn as dev_scripts/kantu_falls/cliffs.py draws Kantu Falls (General's mountain rock, grass, water
and waterfalls) and as Faber Town and Route 302 already look. Every id here is General's, so the maps can share gTileset_Cave with the caves.

Shelves rise to the north. Each shelf's cliff is two rows (two layers, one row apart), as on Kantu Falls. Stairs are cut into the cliffs;
the cave mouths are Faber Town's own (0x64 / 0xA7). A stream comes down the west side in falls and pools: Surf and Waterfall
(Larry's stamp) climb it as a shortcut, and reach a nook or two. The way up on foot never needs either.

usage: .venv/bin/python -B dev_scripts/g19_batok/mockups/outside.py [name ...]
"""
import sys
from common import *
import cliffs as C

PATH = {'nw': 0x118, 'n': 0x119, 'ne': 0x11A, 'w': 0x120, 'c': 0x121, 'e': 0x122, 'sw': 0x128, 's': 0x129, 'se': 0x12A}
TREE = [[0x1D4, 0x1D5], [0x1DC, 0x1DD]]
TALL = 0x0D
MOUTH = [[0x74, 0x64, 0x7D], [0x7C, 0xA7, 0x91]]          # Faber Town's cave mouth; the warp is the 0xA7 square
STONE_R, STONE_G = 0xE1, 0xE0


class Face:
    """an outside map: a height map of shelves, then grass, paths, trees, falls and things on top"""

    def __init__(self, name, w, h, shelves, size=None):
        C.W = w
        self.name, self.w, self.h = name, w, h
        levels = []
        for steps in shelves:                       # each shelf: its south edge as (x, row) steps; a two-row cliff
            p = C.prof(*steps)
            levels.append(p)
            levels.append([v - 1 for v in p])
        self.m = C.M(h, levels, [[C.GRASS] * w for _ in range(h)])
        self.walk = set()                           # squares you can walk on (for the checks)
        self.marks = {}
        self.people = {}
        self.water = set()

    def level(self, x, y):
        return self.m.at(x, y)

    def kind(self, x, y):
        return self.m.kind(x, y)

    def ground(self, k, x0, y0, x1, y1, t='g'):
        """surface of level k inside the box: g grass, r bare rock"""
        self.m.paint(x0, y0, x1, y1, t, k)

    def pool(self, k, x0, y0, x1, y1):
        self.m.paint(x0, y0, x1, y1, 'w', k)

    def fall(self, x0, x1, r0, r1, foam=True):
        self.m.fall(x0, x1, r0, r1, foam)

    def stairs(self, x0, x1, y0, y1):
        C.stairs(self.m, x0, x1, y0, y1)

    def mouth(self, x, y):
        """a cave mouth whose opening (the warp) is (x, y): the two rows of cliff ending at y"""
        for j, row in enumerate(MOUTH):
            for i, v in enumerate(row):
                self.m.over[x - 1 + i, y - 1 + j] = v
        self.marks.setdefault('M', []).append((x, y))

    def trees(self, *pts):
        m = self.m
        for x, y in pts:
            for j in (0, 1):
                for i in (0, 1):
                    if 0 <= x + i < self.w and 0 <= y + j < self.h: m.over[x + i, y + j] = TREE[j][i]
            for i in (0, 1):
                if 0 <= x + i < self.w and y - 1 >= 0:
                    a = m.over.get((x + i, y - 1))
                    if a is None and m.kind(x + i, y - 1) == 'g': m.over[x + i, y - 1] = 0x1CE + i
                    elif a == 0x1DC + i: m.over[x + i, y - 1] = 0x1E4 + i

    def tall(self, x0, y0, x1, y1):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if self.m.kind(x, y) == 'g' and (x, y) not in self.m.over: self.m.over[x, y] = TALL

    def path(self, cells):
        road = {c for c in cells if self.m.kind(*c) in 'gr' and c not in self.m.over}
        for x, y in road:
            I = lambda a, b: (a, b) in road or self.m.kind(a, b) == 'c' and self.m.over.get((a, b)) in (0xAF, 0xCF)
            n, s, w, e = I(x, y - 1), I(x, y + 1), I(x - 1, y), I(x + 1, y)
            k = ('' if n else 'n') + ('' if s else 's') + ('' if w else 'w') + ('' if e else 'e')
            self.m.over[x, y] = PATH.get(k[:2] if k[:2] in PATH else k[:1], 0x121) if k else 0x121

    def stones(self, *pts):
        for x, y in pts:
            self.m.over[x, y] = STONE_R if self.m.kind(x, y) == 'r' else STONE_G

    def mark(self, c, x, y, rel=None):
        self.marks.setdefault(c, []).append((x, y))
        if rel: self.people[(x, y)] = rel

    def build(self):
        self.ids = self.m.build()
        return self.ids

    # ---------------------------------------------------------------- checks: walk by the height map's own rules
    def can_stand(self, x, y):
        if not (0 <= x < self.w and 0 <= y < self.h): return False
        v = self.ids[y][x]
        if v in (0xAF, 0xCF, 0xA7) or v in PATH.values() or v == TALL: return True
        k = self.m.kind(x, y)
        if k == 'c' or k == 'w': return False
        if (x, y) in self.m.over and self.m.over[x, y] not in PATH.values() and self.m.over[x, y] != TALL: return False
        return k == 'g'                          # bare rock tops (0x71) are the mountain itself, not ground

    def solid_things(self):
        return {p for k in 'otnPkW' for p in self.marks.get(k, []) if k != 'P'}

    def reach(self, start, surf=False, waterfall=False):
        from collections import deque
        falls = {(x, y) for a, b, c, d, _ in self.m.falls for x in range(a, b + 1) for y in range(c, d + 1)}
        wet = lambda x, y: self.m.kind(x, y) == 'w' or (x, y) in falls or self.ids[y][x] == 0xC1
        solid = self.solid_things()
        seen, q = {start}, deque([start])
        while q:
            x, y = q.popleft()
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                a, b = x + dx, y + dy
                if not (0 <= a < self.w and 0 <= b < self.h) or (a, b) in seen or (a, b) in solid: continue
                ok = False
                if (a, b) in falls:
                    ok = surf and (dy == 1 or waterfall and dy == -1)
                elif wet(a, b):
                    ok = surf and self.level(a, b) <= self.level(x, y) + 1 or surf and wet(x, y)
                elif self.can_stand(a, b):
                    # no walking off a cliff edge or up onto another level except by stairs
                    la, lx = self.level(a, b), self.level(x, y)
                    stair = lambda p: self.ids[p[1]][p[0]] in (0xAF, 0xCF)
                    ok = la == lx or stair((a, b)) or stair((x, y)) or wet(x, y)
                if ok:
                    seen.add((a, b)); q.append((a, b))
        return seen

    def picture(self):
        t = Tiles('cave')
        im = cavern.picture(t, self.ids).convert('RGBA')
        for over, x, y in getattr(self, 'overlays', []):
            im.paste(over, (x * 16, y * 16), over)
        for k in 'oP':
            for x, y in self.marks.get(k, []):
                paste_sprite(im, SPR[k](), x, y)
        for k in 'tn':
            for x, y in self.marks.get(k, []):
                paste_sprite(im, sprite(self.people.get((x, y), 'people/hiker'), 0), x, y)
        return im


H_ = 'people/hiker'; C_ = 'people/camper'; P_ = 'people/picnicker'; B_ = 'people/black_belt'; E_ = 'people/expert_m'
F_ = 'people/expert_f'; R_ = 'people/pokemon_ranger_m'; Rf = 'people/pokemon_ranger_f'; K_ = 'people/cooltrainer_m'; Kf = 'people/cooltrainer_f'


def lower_face():
    """The first time out on the mountain: East 3F's mouth at the foot (12,32) to East 4F's high mouth (20,4). Four shelves,
    switchbacks on foot; a stream down the west edge, falls and pools, climbed with Surf and Waterfall."""
    W, H = 36, 44
    f = Face('MtBatok_LowerFace', W, H, [
        ((0, 39),),                                              # the first shelf's foot, with forest far below
        ((0, 32), (14, 33), (24, 31)),                           # shelf 2
        ((0, 22), (10, 23), (22, 22), (30, 21)),                 # shelf 3
        ((0, 13), (9, 12), (20, 13), (29, 12)),                  # shelf 4
        ((0, 4), (13, 4), (24, 3)),                              # the top cliff (East 4F's mouth)
    ])
    m = f.m
    for k in range(0, 11):
        m.paint(0, 0, W - 1, H - 1, 'g', k)
    m.paint(0, 0, W - 1, 3, 'r', 10)                             # rock above the top cliff
    # the stream: a pool on every shelf at the west edge, falls between
    f.pool(10, 1, 0, 4, 2)
    f.fall(1, 4, 3, 4)
    f.pool(8, 1, 5, 5, 11); f.fall(1, 4, 12, 13)
    f.pool(6, 1, 14, 5, 20); f.fall(1, 4, 21, 22)
    f.pool(4, 1, 23, 6, 30); f.fall(1, 4, 31, 32)
    f.pool(2, 1, 33, 6, 37); f.fall(1, 4, 38, 39, foam=False)
    # stairs: up the east end, then the west, then the east
    f.stairs(30, 31, 30, 31)          # shelf 1 -> 2
    f.stairs(7, 8, 21, 22)            # shelf 2 -> 3
    f.stairs(26, 27, 12, 13)          # shelf 3 -> 4
    f.mouth(12, 32)                   # from East 3F
    f.mouth(20, 4)                    # to East 4F
    f.build()
    f.trees((0, 41), (2, 41), (4, 41), (6, 41), (8, 41), (10, 41), (12, 41), (14, 41), (16, 41), (18, 41), (20, 41), (22, 41), (24, 41),
            (26, 41), (28, 41), (30, 41), (32, 41), (34, 41), (33, 35), (33, 25), (33, 15))
    road = set()
    def lane(x0, y0, x1, y1): road.update((x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1))
    lane(12, 33, 13, 35); lane(12, 35, 31, 36); lane(30, 32, 31, 36)
    lane(30, 28, 31, 29); lane(7, 28, 31, 29); lane(7, 23, 8, 29)
    lane(7, 19, 8, 20); lane(7, 19, 27, 20); lane(26, 14, 27, 20)
    lane(26, 7, 27, 11); lane(20, 7, 27, 8); lane(20, 5, 21, 8)
    f.path(road)
    f.tall(14, 34, 24, 37); f.tall(16, 24, 26, 28); f.tall(12, 15, 20, 18); f.tall(24, 6, 31, 10)
    f.stones((13, 30), (22, 25), (25, 17), (15, 9), (33, 9))
    f.build()
    for c, (x, y), rel in (('o', (34, 30), None), ('o', (7, 15), None), ('o', (32, 7), None), ('t', (20, 35), H_), ('t', (18, 29), C_),
                           ('t', (16, 19), Rf), ('t', (24, 9), K_), ('n', (15, 34), H_), ('P', (12, 34), None)):
        f.mark(c, x, y, rel)
    return f


def lanes(f, *boxes):
    road = set()
    for x0, y0, x1, y1 in boxes:
        road.update((x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1))
    f.path(road)


def upper_face():
    """Higher and barer: in and out of the rock more and more often. East 4F's top mouth (10,29) -> shelf A -> stairs -> shelf B ->
    Crevice tunnel A (8,22) -> out on shelf C (12,15) -> tunnel B (24,16) -> out on shelf D (20,7) -> stairs -> the top, and the
    Summit to the north (14-15, 0). The fork: shelf D runs on east to a nook under the top cliff, where the White Rock stands
    (30, 10): Mossdeep's small white rock, recoloured (V2). Both picked by the owner, 25 Dec."""
    W, H = 32, 40
    f = Face('MtBatok_UpperFace', W, H, [
        ((0, 36),),
        ((0, 29), (16, 30), (24, 29)),
        ((0, 22), (14, 21), (22, 22)),
        ((0, 15), (18, 16), (28, 15)),
        ((0, 8), (12, 7), (24, 8)),
    ])
    m = f.m
    for k in range(0, 11):
        m.paint(0, 0, W - 1, H - 1, 'g', k)
    f.pool(10, 1, 1, 5, 6); f.fall(1, 4, 7, 8)
    f.pool(8, 1, 9, 5, 13); f.fall(1, 4, 14, 15)
    f.pool(6, 1, 16, 5, 20); f.fall(1, 4, 21, 22)
    f.pool(4, 1, 23, 6, 27); f.fall(1, 4, 28, 29)
    f.pool(2, 1, 30, 6, 34); f.fall(1, 4, 35, 36, foam=False)
    f.stairs(26, 27, 28, 29)          # shelf A -> B
    f.stairs(26, 27, 7, 8)            # shelf D -> the top
    f.mouth(10, 29)                   # from East 4F
    f.mouth(8, 22)                    # into Crevice tunnel A
    f.mouth(12, 15)                   # out of tunnel A
    f.mouth(24, 16)                   # into tunnel B
    f.mouth(20, 7)                    # out of tunnel B
    f.build()
    f.trees(*[(x, 38) for x in range(0, 32, 2)], (29, 31), (30, 24), (6, 11), (28, 0), (30, 0))   # (28-31, 0-1): past the Summit's edge
    lanes(f, (10, 30, 11, 32), (10, 31, 27, 32), (26, 30, 27, 32),
          (26, 23, 27, 27), (8, 25, 27, 26), (8, 23, 9, 26),
          (12, 16, 13, 18), (12, 17, 25, 18), (24, 17, 25, 18),
          (20, 8, 21, 10), (20, 9, 27, 10), (26, 9, 27, 12), (26, 11, 30, 12),
          (26, 3, 27, 6), (14, 3, 27, 4), (14, 0, 15, 4))
    f.tall(14, 33, 22, 34); f.tall(14, 23, 22, 24); f.tall(16, 19, 22, 20); f.tall(8, 10, 16, 12); f.tall(18, 1, 24, 2)
    f.stones((20, 30), (12, 27), (23, 20), (29, 18), (9, 13), (22, 13), (11, 5), (24, 6), (30, 5), (28, 9), (31, 12))
    f.build()
    import whiterock
    f.overlays = [(whiterock.v2(), 30, 10)]
    f.mark('W', 30, 10)
    for c, (x, y), rel in (('o', (7, 33), None), ('o', (6, 19), None), ('o', (30, 27), None), ('t', (18, 31), H_), ('t', (16, 25), R_),
                           ('t', (19, 17), E_), ('t', (15, 9), Kf), ('t', (20, 3), F_), ('P', (10, 30), None)):
        f.mark(c, x, y, rel)
    return f


def summit():
    """The top. In from the Upper Face at the south edge (14-15, 21); a last short cliff and stairs; the crown, a ring of stones
    and the view. A Trainer worth the climb waits at the top (to settle)."""
    W, H = 28, 22
    f = Face('MtBatok_Summit', W, H, [((0, 13), (9, 12), (19, 13)), ((0, 5), (6, 4), (21, 5))])
    m = f.m
    for k in range(0, 5):
        m.paint(0, 0, W - 1, H - 1, 'g', k)
    m.paint(0, 0, W - 1, 3, 'r', 4)
    f.stairs(14, 15, 11, 12)
    f.build()
    f.trees((0, 19), (2, 19), (24, 19), (26, 19), (0, 16), (26, 16), (2, 7), (24, 7))
    lanes(f, (14, 13, 15, 21), (14, 6, 15, 10), (9, 7, 20, 8), (9, 7, 10, 10), (19, 7, 20, 10))
    f.tall(4, 15, 10, 17); f.tall(18, 15, 23, 17)
    f.stones((12, 9), (17, 9), (12, 6), (17, 6), (7, 14), (21, 14))
    f.build()
    for c, (x, y), rel in (('t', (14, 6), 'people/expert_m'), ('o', (5, 9), None), ('n', (20, 17), 'people/hiker'), ('P', (14, 17), None)):
        f.mark(c, x, y, rel)
    return f


def white_rock():
    """The fork's end: a quiet hollow off the Upper Face (in from the west edge, rows 10-11). The White Rock (Mossdeep's small white rock, recoloured: V2) at the path's end.
    Jirachi itself is G17: here it is only drawn and walkable."""
    W, H = 20, 16
    f = Face('MtBatok_WhiteRock', W, H, [((0, 13),), ((0, 4), (8, 5), (14, 4))])
    m = f.m
    for k in range(0, 5):
        m.paint(0, 0, W - 1, H - 1, 'g', k)
    m.paint(0, 0, W - 1, 3, 'r', 4)
    f.build()
    f.trees((0, 14), (2, 14), (4, 14), (6, 14), (8, 14), (10, 14), (12, 14), (14, 14), (16, 14), (18, 14), (17, 6), (17, 9), (1, 6))
    lanes(f, (0, 10, 9, 11), (8, 9, 11, 11))
    f.stones((4, 8), (14, 11), (13, 7))
    f.build()
    import whiterock
    f.overlays = [(whiterock.v2(), 10, 8)]          # one metatile, at the end of the path
    f.marks.setdefault('W', []).append((10, 8))
    f.mark('P', 9, 10)
    return f


MAPS = dict(lower_face=lower_face, upper_face=upper_face, summit=summit)      # white_rock(): the own-map option, not picked

if __name__ == '__main__':
    for n in sys.argv[1:] or MAPS:
        f = MAPS[n]()
        scaled(f.picture()).save(os.path.join(HERE, '_' + n + '.png'))
        print(n, f.m.warn[:12])


# the main way on each outside map, square to square (both ways)
MAIN = dict(lower_face=[((12, 33), (20, 5))], upper_face=[((10, 30), (8, 23)), ((12, 16), (24, 17)), ((20, 8), (14, 0)), ((20, 8), (30, 11))],
            summit=[((14, 21), (14, 7))], white_rock=[((0, 10), (9, 9))])


def zones(f, name):
    """foot / Surf / Waterfall reach from every warp on the map (the tunnels join shelves the map itself does not)"""
    starts = {p for pair in MAIN[name] for p in pair}
    foot, surf, fall = set(), set(), set()
    for st in starts:
        foot |= f.reach(st); surf |= f.reach(st, surf=True); fall |= f.reach(st, surf=True, waterfall=True)
    return foot, surf, fall


def check(name):
    f = MAPS[name]()
    out = []
    for a, b in MAIN[name]:
        ok1, ok2 = b in f.reach(a), a in f.reach(b)
        out.append('%s<->%s on foot: %s' % (a, b, 'yes' if ok1 and ok2 else 'NO (%s, %s)' % (ok1, ok2)))
    foot, surf, fall = zones(f, name)
    land = lambda S: {p for p in S if f.can_stand(*p)}
    out.append('land by Surf only: %d, by Waterfall only: %d' % (len(land(surf) - land(foot)), len(land(fall) - land(surf))))
    return f, out
