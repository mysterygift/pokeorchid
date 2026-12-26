"""G15 mockups: the caves under Holon's two domes, and the Strange Cave behind the Cursed Shrine. Each is a copy of gTileset_Cave
(General + its own secondary, as every cave is), drawn with dev_scripts/tiksi/cavern.py; new pieces are added after the cave's own and
counted (cavern.Derived merges equal tiles, flips included).

  crystal cave     the dark rock. Turnable crystals on plinths carry the sphere's light from the doorway to the cave's own crystal.
                   Each touch turns one a quarter, between its two poses. The beam is shown where it goes; nothing else changes.
  dragons' hollow  the brown rock recoloured to iron. Bands of magnetite pull you along; touching a lodestone flips the field, so every band pulls
                   the other way. Every island has a lodestone, so you can always turn back.
  Strange Cave     the pale rock in soft yellows (a palettes-only change). From the Cursed Shrine to the Power Spot.

usage: .venv/bin/python -B dev_scripts/g15_holon/mockups/caves.py [check]
"""
import math, os, sys, random
from PIL import Image, ImageDraw
import kit as K
sys.path.insert(0, os.path.join(K.ROOT, 'dev_scripts', 'tiksi'))
import cavern as C                                                         # noqa: E402
from art import Pix, ell                                                   # noqa: E402

# palette 12 of each copy is empty in gTileset_Cave: the new pieces' colours go there
CRYSTAL = [(0, 0, 0), (248, 248, 248), (224, 240, 248), (184, 224, 240), (136, 200, 232), (96, 160, 216), (72, 112, 184), (56, 72, 136),
           (216, 200, 240), (176, 152, 224), (128, 104, 192), (88, 72, 144), (152, 144, 136), (112, 104, 104), (80, 72, 80), (48, 40, 56)]
CRYSTAL_V1 = None                                                          # V1 uses gTileset_Cave's own palette 07 blues (9-11, white 8)
IRON = [(0, 0, 0), (232, 232, 224), (176, 176, 176), (128, 128, 136), (96, 96, 104), (64, 64, 80), (40, 40, 56), (232, 96, 80),
        (184, 48, 56), (112, 160, 232), (64, 96, 192), (200, 176, 112), (152, 120, 72), (112, 80, 48), (176, 192, 200), (24, 24, 32)]
DARK7 = {7: {1: (200, 196, 224), 2: (168, 164, 200), 3: (136, 132, 176), 4: (108, 104, 152), 5: (84, 80, 128), 6: (64, 60, 104), 7: (44, 40, 76)}}
IRON6 = {6: {1: (232, 200, 176), 2: (208, 160, 136), 3: (176, 120, 104), 4: (144, 96, 88), 5: (112, 72, 72), 6: (80, 52, 56), 7: (56, 36, 44)}}
YELLOW = {7: {1: (255, 248, 216), 2: (248, 232, 176), 3: (232, 208, 144), 4: (208, 176, 112), 5: (176, 144, 88), 6: (136, 104, 64), 7: (96, 72, 48)}}


# ---------------------------------------------------------------- pieces
def beam(v, vertical=True):
    p = Pix(16, 16)
    for t in range(16):
        for k, c in ((-2, 4), (-1, 2), (0, 1), (1, 1), (2, 3), (3, 5)) if v == 2 else ((-1, 3), (0, 1), (1, 1), (2, 3)):
            x, y = (7 + k, t) if vertical else (t, 6 + k)
            p.px(x, y, c)
        if v == 2:                                                        # where it lights the floor below it
            x, y = (7 + 4, t) if vertical else (t, 6 + 5)
            p.px(x, y, 6) if t % 2 == 0 else None
    return p


def prism(v, pose, lit=False):
    """a crystal on a stone plinth; pose '/' or '\\' is the face the light bounces off"""
    p = Pix(16, 16)
    if v == 1:
        p.d.rectangle((3, 11, 12, 14), fill=13)
        pts = [(8, 1), (13, 7), (8, 12), (3, 7)]; p.d.polygon(pts, fill=4)
        if pose == '/': p.d.line((4, 10, 12, 3), fill=1)
        else: p.d.line((4, 3, 12, 10), fill=1)
        return p
    for y in range(16):                                                   # the plinth: an oval top with a short side, lit left
        for x in range(16):
            if ell(8, 12, 6, 2.5, x + .5, y + .5) <= 1: p.px(x, y, 12 if x < 9 else 13)
            elif ell(8, 13.5, 6, 2.5, x + .5, y + .5) <= 1 and y >= 12: p.px(x, y, 13 if x < 6 else 14)
    # the crystal, a squat prism leaning on its face
    body = [(8, 0), (12, 4), (12, 10), (8, 12), (4, 10), (4, 4)]
    p.d.polygon(body, fill=5)
    p.d.polygon([(8, 0), (4, 4), (4, 10), (8, 12)], fill=3)               # lit left face
    p.d.polygon([(8, 0), (12, 4), (8, 6), (4, 4)], fill=2)                # top
    if pose == '/': p.d.line((5, 10, 11, 3), fill=1 if lit else 2); p.d.line((6, 10, 12, 4), fill=8 if lit else 9)
    else: p.d.line((5, 3, 11, 10), fill=1 if lit else 2); p.d.line((4, 4, 10, 11), fill=8 if lit else 9)
    p.edge(7, only={2, 3, 5})
    if lit: p.px(7, 1, 1); p.px(6, 3, 1)
    return p


def target(v, lit=False):
    """the cave's own crystal, 2 x 2: dim until the light reaches it"""
    p = Pix(32, 32); R = random.Random(5)
    shards = [(10, 30, 18, 7, -.12), (22, 30, 20, 7, .12), (16, 31, 27, 9, 0), (6, 31, 10, 5, -.2), (26, 31, 11, 5, .2)]
    for cx, base, h, w, lean in shards:
        for j in range(h):
            t = j / (h - 1); half = w / 2 * (1 if t < .7 else 1 - (t - .7) / .32)
            mx = cx + lean * j
            for x in range(int(mx - half), int(mx + half) + 1):
                u = (x - (mx - half)) / max(1, 2 * half)
                c = (2 if u < .35 else 4 if u < .7 else 6) if lit else (9 if u < .35 else 10 if u < .7 else 11)
                if v == 1: c = 4 if lit else 10
                p.px(x, base - j, c)
    if v == 2:
        p.edge(7 if lit else 15)
        if lit:
            for _ in range(8): x, y = R.randrange(8, 24), R.randrange(6, 24); p.get(x, y) and p.px(x, y, 1)
    return p


def magnetite(v, d):
    """iron floor that pulls you towards d ('n', 's', 'e', 'w')"""
    p = Pix(16, 16)
    for y in range(16):
        for x in range(16): p.px(x, y, 5 if v == 1 else (5 if (x + y) % 5 else 4))
    if v == 1:
        p.d.polygon([(8, 3), (13, 9), (10, 9), (10, 13), (6, 13), (6, 9), (3, 9)], fill=2)
    else:
        for k in (0, 6, 12):                                              # filings drawn into chevrons, bright where they bunch
            for i in range(-5, 6):
                y = (2 + k + abs(i) // 1 * .6) % 16
                p.px(8 + i, int(y), 2 if abs(i) < 2 else 3)
                p.px(8 + i, int(y) + 1, 6)
        for x in range(16): p.px(x, 0, 4); p.px(x, 15, 6)
    rot = {'n': None, 's': Image.ROTATE_180, 'e': Image.ROTATE_270, 'w': Image.ROTATE_90}[d]
    if rot is not None: p.im = p.im.transpose(rot); p.d = ImageDraw.Draw(p.im)
    return p


def lodestone(v, red_up=True):
    p = Pix(16, 16); top, bot = (7, 8) if red_up else (9, 10)
    lo, lo2 = (9, 10) if red_up else (7, 8)
    if v == 1:
        p.d.rectangle((3, 2, 12, 7), fill=top); p.d.rectangle((3, 8, 12, 14), fill=lo); return p
    for y in range(16):
        for x in range(16):
            if ell(8, 5, 5.5, 3, x + .5, y + .5) <= 1: p.px(x, y, top if not (x < 7 and y < 5) else 1)
            elif 3 <= x <= 13 and 5 <= y <= 14 and ell(8, 12, 5.5, 3, x + .5, y + .5) <= 1 or 3 <= x <= 13 and 5 <= y <= 12:
                u = (x - 3) / 10
                c = (bot if u > .6 else top) if y < 9 else (lo2 if u > .6 else lo)
                p.px(x, y, c)
    p.edge(15)
    return p


def cable(v, part='v'):
    p = Pix(16, 16)
    if part == 'v':
        for y in range(16):
            for x, c in ((6, 3), (7, 2) if v == 2 else (7, 4), (8, 4), (9, 6 if v == 2 else 4)): p.px(x, y, c)
            if v == 2 and y % 6 == 0: p.px(7, y, 1)
    else:                                                                # where it comes out of the rock: a bolted collar
        for y in range(6, 16):
            for x, c in ((6, 3), (7, 2), (8, 4), (9, 6)): p.px(x, y, c)
        p.d.rectangle((4, 4, 11, 7), fill=3); p.d.line((4, 4, 11, 4), fill=2); p.d.line((4, 7, 11, 7), fill=6)
        if v == 2: p.px(5, 5, 1); p.px(10, 5, 1)
    return p


def carving(v):
    """a carved tablet on the cave wall: the legend, in the invented script's strokes"""
    p = Pix(16, 16)
    p.d.rectangle((2, 2, 13, 13), fill=12); p.d.rectangle((3, 3, 12, 12), fill=13)
    for y in (5, 8, 11):
        for x in range(4, 12, 2): p.px(x, y, 15 if v == 2 else 14); p.px(x + (y % 2), y - 1, 14) if v == 2 else None
    if v == 2: p.d.line((2, 2, 13, 2), fill=1); p.d.line((13, 3, 13, 13), fill=15)
    return p


# ---------------------------------------------------------------- the rooms
def crystal_rows():
    R = ['#' * 32] * 3 + ['#' * 19 + '.' * 8 + '#' * 5] * 4
    R += ['##' + '.' * 28 + '##', '##' + ',,' + '.' * 10 + ',,,' + '.' * 13 + '##', '##' + '.' * 28 + '##', '##' + '.' * 9 + ',,' + '.' * 17 + '##', '##' + '.' * 28 + '##']
    R += ['####...' + '#' * 19 + '..####'] * 2
    R += ['##' + '.' * 28 + '##', '##' + '.' * 5 + ',,,' + '.' * 20 + '##', '##' + '.' * 5 + ',,,' + '.' * 20 + '##', '##' + '.' * 28 + '##',
          '##' + '.' * 28 + '##', '##' + '.' * 21 + ',,' + '.' * 5 + '##', '##' + '.' * 21 + ',,' + '.' * 5 + '##', '######' + '.' * 22 + '####']
    R += ['#' * 13 + '.' * 5 + '#' * 14] * 3 + ['#' * 32]
    assert all(len(r) == 32 for r in R) and len(R) == 26, [len(r) for r in R]
    return R


def crystal_cave(v=2):
    """the sphere's light comes in at the doorway (15, 24), goes north to P1, west to P2, north to P3, east to P4, north to the crystal"""
    rows = crystal_rows()
    room = C.Room('\n'.join(rows), C.SKIN['pale'], seed=11); room.scatter = 1
    room.mat(15, 24)
    d = C.Derived(pals=DARK7 if v == 2 else None)
    d.pals[12] = [tuple(c) for c in CRYSTAL]
    if v == 1: d.pals[12][2:7] = [(255, 255, 255), (123, 205, 255), (123, 205, 255), (57, 123, 255), (0, 41, 255)]   # V1: the cave's own blues
    floor = C.SKIN['pale']['floor']
    add = lambda name, p: d.add(name, floor, p.rows(), 12)                                  # noqa: E731
    pz = {(15, 18): ('\\', 'P1'), (5, 18): ('\\', 'P2'), (5, 9): ('/', 'P3'), (22, 9): ('/', 'P4')}
    goal = (22, 3)
    ids, col = room.cells()
    room.put(25, 18, C.SKIN['pale']['rock'][0], solid=True)
    def trace(poses):
        x, y, dx, dy = 15, 24, 0, -1; path = []
        for _ in range(200):
            x, y = x + dx, y + dy
            if not (0 <= x < 32 and 0 <= y < 26) or rows[y][x] == '#' or (x, y) == (25, 18): break
            if (x, y) in pz:
                ps = poses[pz[(x, y)][1]]
                dx, dy = (-dy, -dx) if ps == '/' else (dy, dx)
                path.append((x, y, 'p')); continue
            if goal[0] <= x <= goal[0] + 1 and goal[1] <= y <= goal[1] + 1: path.append((x, y, 'g')); return path, True
            path.append((x, y, 'v' if dx == 0 else 'h'))
        return path, False
    solved = {n: ps for (ps, n) in pz.values()}
    start = {'P1': '/', 'P2': '/', 'P3': '\\', 'P4': '\\'}
    ids, col = room.cells()
    out = {}
    for state, poses in (('start', start), ('solved', solved)):
        path, ok = trace(poses); im_ids = [r[:] for r in ids]; memo = {}
        for x, y, k in path:
            if k in 'vh':
                if k not in memo: memo[k] = add('beam_' + k, beam(v, k == 'v'))
                im_ids[y][x] = memo[k]
        for (x, y), (ps, n) in pz.items():
            lit = any((x, y) == (a, b) for a, b, _ in path)
            key = 'prism%s%d' % ('s' if poses[n] == '/' else 'b', lit)
            if key not in d.names: add(key, prism(v, poses[n], lit))
            im_ids[y][x] = d.names[key]
        tg = target(v, ok).rows()
        for j in range(2):
            for i in range(2):
                key = 'target%d_%d_%d' % (ok, i, j)
                if key not in d.names: d.add(key, floor, [r[i * 16:(i + 1) * 16] for r in tg[j * 16:(j + 1) * 16]], 12)
                im_ids[goal[1] + j][goal[0] + i] = d.names[key]
        if 'carving' not in d.names: add('carving', carving(v))
        im_ids[3][25] = d.names['carving']
        out[state] = (im_ids, ok, path)
    for (x, y) in list(pz) + [goal, (goal[0] + 1, goal[1]), (goal[0], goal[1] + 1), (goal[0] + 1, goal[1] + 1), (25, 3), (25, 18)]: col[y][x] = (1, 0)
    return out, col, d, room, pz, goal


def hollow_rows():
    R = ['#' * 32] * 3 + ['#' * 13 + '.' * 8 + '#' * 11] * 3 + ['#' * 15 + 'mmm' + '#' * 14] * 3
    i = '###' + '.' * 9; j = '....' + '#' + '.' * 7 + '#####'
    R += [i + '###' + j] * 2 + [i + 'mmm' + j] * 2 + [i + '###' + j]
    R += ['#####mmm' + '#' * 14 + 'mmm' + '#' * 7] * 6
    R += ['##' + '.' * 25 + '#####'] * 3 + ['##,,' + '.' * 23 + '#####'] * 2
    R += ['#' * 12 + '.' * 11 + '#' * 9, '#' * 15 + '...' + '#' * 14, '#' * 32]
    assert all(len(r) == 32 for r in R) and len(R) == 28, [len(r) for r in R]
    return R


def band_of(x, y):
    if 5 <= x <= 7 and 14 <= y <= 19: return 'L'
    if 22 <= x <= 24 and 14 <= y <= 19: return 'R'
    if 12 <= x <= 14 and 11 <= y <= 12: return 'C'
    if 15 <= x <= 17 and 6 <= y <= 8: return 'T'


HOLLOW_A = {'L': 'n', 'C': 'w', 'T': 'n', 'R': 's'}
FLIP = {'n': 's', 's': 'n', 'e': 'w', 'w': 'e'}
STONES = [(16, 21), (4, 10), (18, 13), (19, 4), (26, 10)]          # one on every island
HOLLOW_START, HOLLOW_END = (16, 24), (16, 4)


def hollow(v=2):
    """State A: the left band pulls north, the crossing west, the top band north, the right band south. State B: every band the other way.
    Solution: ride the left band up (A), touch the left island's lodestone (B), ride the crossing east, touch the middle island's (A), ride
    the top band up. The right band is a side way to the east island and back"""
    rows = hollow_rows()
    bands = {(x, y): band_of(x, y) for y, r in enumerate(rows) for x, c in enumerate(r) if c == 'm'}
    text = '\n'.join(r.replace('m', '.') for r in rows)
    room = C.Room(text, C.SKIN['brown'], seed=4); room.scatter = 1
    room.mat(16, 26)
    d = C.Derived(pals=IRON6 if v == 2 else None); d.pals[12] = [tuple(c) for c in IRON]
    floor = C.SKIN['brown']['floor']
    ids, col = room.cells()
    out = {}
    for st in ('A', 'B'):
        im = [r[:] for r in ids]; dirs = HOLLOW_A if st == 'A' else {k: FLIP[v2] for k, v2 in HOLLOW_A.items()}
        for (x, y), b in bands.items():
            k = 'mag_' + dirs[b]
            if k not in d.names: d.add(k, floor, magnetite(v, dirs[b]).rows(), 12)
            im[y][x] = d.names[k]
        k = 'lode' + st
        if k not in d.names: d.add(k, floor, lodestone(v, st == 'A').rows(), 12)
        for x, y in STONES: im[y][x] = d.names[k]
        if 'cable_end' not in d.names: d.add('cable_end', floor, cable(v, 'end').rows(), 12)
        im[3][18] = d.names['cable_end']
        if 'carving' not in d.names: d.add('carving', floor, carving(v).rows(), 12)
        im[3][14] = d.names['carving']
        out[st] = (im, dirs)
    for x, y in STONES + [(18, 3), (14, 3)]: col[y][x] = (1, 0)
    return out, col, d, room, bands, STONES


def hollow_walk():
    """every (square, field) the player can reach from the doorway; the bands carry you until you are off them; a lodestone you
    stand next to flips the field. -> reached, shut-in states, whether the top island is reached, bands that would stop you on them"""
    out, col, d, room, bands, stones = hollow()
    rows = hollow_rows(); W_, H_ = 32, 28
    def free(x, y): return 0 <= x < W_ and 0 <= y < H_ and col[y][x][0] == 0
    D = {'n': (0, -1), 's': (0, 1), 'e': (1, 0), 'w': (-1, 0)}
    stuck = set()
    def moves(x, y, st):
        dirs = HOLLOW_A if st == 'A' else {k: FLIP[v] for k, v in HOLLOW_A.items()}
        for dx, dy in D.values():
            a, b = x + dx, y + dy
            if not free(a, b): continue
            while (a, b) in bands:
                ddx, ddy = D[dirs[bands[a, b]]]
                if not free(a + ddx, b + ddy): stuck.add((a, b, st)); break
                a, b = a + ddx, b + ddy
            yield a, b, st
        if any(abs(x - sx) + abs(y - sy) == 1 for sx, sy in stones): yield x, y, 'B' if st == 'A' else 'A'
    def reach(s0):
        seen, q = {s0}, [s0]
        while q:
            c = q.pop()
            for n in moves(*c):
                if n not in seen: seen.add(n); q.append(n)
        return seen
    s0 = HOLLOW_START + ('A',)
    r = reach(s0)
    shut = [c for c in r if not any(e in reach(c) for e in (s0, HOLLOW_START + ('B',)))]
    end = any((HOLLOW_END + (st,)) in r for st in 'AB')
    # the shortest way, to check the solution in the docstring
    from collections import deque
    prev, q = {s0: None}, deque([s0])
    while q:
        c = q.popleft()
        if c[:2] == HOLLOW_END: break
        for n in moves(*c):
            if n not in prev: prev[n] = c; q.append(n)
    flips = 0; c = next((k for k in prev if k[:2] == HOLLOW_END), None)
    while c and prev[c]:
        if prev[c][:2] == c[:2]: flips += 1
        c = prev[c]
    return len(r), len(shut), end, stuck, flips


def _over(d, m, p): return p.rows()


STRANGE = """
##############################
##############################
##############################
##......####......#####......#
##..r....##...r....###...r...#
##....,,.......,,........,,..#
##..,,,,..r.....,,...r.......#
##..,,,,...........r.....,,..#
#####.....r...####.......,,..#
#####..........##....r.....###
##.........r.......,,......###
##..r...,,.....r...,,..r....##
##......,,.......####.......##
##############################
"""


def strange_cave(v=2):
    rows = [r.ljust(30, '#')[:30] for r in STRANGE.strip('\n').split('\n')]
    marks = {(x, y): c for y, r in enumerate(rows) for x, c in enumerate(r) if c in 'rX'}
    room = C.Room('\n'.join(r.replace('r', '.').replace('X', '#') for r in rows), C.SKIN['pale'], seed=8); room.scatter = 1
    d = C.Derived(pals=YELLOW if v == 2 else None)
    for (x, y), c in marks.items():
        if c == 'r': room.put(x, y, C.SKIN['pale']['rock'][(x + y) % 2], solid=True)
    room.mat(7, 12); room.mat(26, 12)
    ids, col = room.cells()
    return ids, col, d, room


def crystal_walk():
    """the crystal cave: every prism has a square beside it you can stand on, and the crystal's chamber and the way out are reached"""
    out, col, d, room, pz, goal = crystal_cave()
    def free(x, y): return 0 <= x < 32 and 0 <= y < 26 and col[y][x][0] == 0
    seen, q = {(15, 23)}, [(15, 23)]
    while q:
        x, y = q.pop()
        for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if free(a, b) and (a, b) not in seen: seen.add((a, b)); q.append((a, b))
    touch = {n: any((x + dx, y + dy) in seen for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))) for (x, y), (_, n) in pz.items()}
    return touch, (22, 6) in seen, (15, 24) in seen, out['start'][1], out['solved'][1]


def pic(ids, d, people=()):
    v = d.view(); h, w = len(ids), len(ids[0]); im = Image.new('RGBA', (w * 16, h * 16), (0, 0, 0, 255))
    for y in range(h):
        for x in range(w): a = v.img(ids[y][x] & 1023); im.paste(a, (x * 16, y * 16), a)
    for x, y, k in people: K.hr.put(im, K.sprite(k), x, y)
    return im


def budget(d):
    return dict(tiles=len(d.tiles), tiles_free=512 - len(d.tiles), metas=len(d.metas), metas_free=512 - len(d.metas), new_metas=len(d.names))


if __name__ == '__main__':
    print('crystal walk (prisms touchable, chamber, way out, lit at start, lit solved):', crystal_walk())
    out, col, d, room, pz, goal = crystal_cave()
    for k, (ids, ok, path) in out.items(): K.scale(pic(ids, d, [(15, 22, 'player')]), 2).save('/private/tmp/claude-501/s/020118220815/scratchpad/crystal_%s.png' % k); print(k, ok)
    print(budget(d))
    print('hollow walk (states, shut in, end reached, stuck on a band, flips on the shortest way):', hollow_walk())
    out, col, d, room, bands, stones = hollow()
    for k, (ids, dirs) in out.items(): K.scale(pic(ids, d, [(16, 24, 'player')]), 2).save('/private/tmp/claude-501/s/020118220815/scratchpad/hollow_%s.png' % k)
    print(budget(d))
    ids, col, d, room = strange_cave()
    K.scale(pic(ids, d, [(7, 11, 'player')]), 2).save('/private/tmp/claude-501/s/020118220815/scratchpad/strange.png'); print(budget(d))
