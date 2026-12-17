"""Crag's Gym, Seven Island: the Boulder Floors (S6). The cave tileset, with a switch, a stone door, monoliths, cut blocks and paving of its own.

The rocks, holes and switches are the mockup's (gyms.py: UPPER, LOWER). Both floors share their squares, so whatever goes down a hole lands on
the square underneath. check() proves the route and that nobody can be shut in, whatever they push and wherever the Trainers have stepped;
src/sevii_gyms.c keeps the same rules. usage: .venv/bin/python -B dev_scripts/sevii/boulder_floors.py [shot.png]
"""
import random, re, sys
from itertools import combinations
import kit as K
import puzzles as Z
import crag_depth as D2
from gyms import UPPER, LOWER, START

W, TOP, HALL = 13, 9, 17                                              # the puzzle's first row on the map, and the first row of the paved hall
AT, DOOR = (5, 8), (5, -1)                                             # from the hall's middle, up to the stone door
GUARDS = {'up': ((10, 6), (10, 7)), 'low': ((9, 5),)}                  # where each floor's Trainer can be standing: the Black Belt steps out to whoever passes


def rock(rows, x, y): return [r[:x] + '#' + r[x + 1:] if j == y else r for j, r in enumerate(rows)]


def check():
    """the numbers for the plan, or an error"""
    sw = frozenset((x, y) for y, r in enumerate(LOWER) for x, v in enumerate(r) if v == 'S'); hs = [(x, y) for y, r in enumerate(UPPER) for x, v in enumerate(r) if v == 'O']; hall = ['_' * 11]; out = []
    for g in GUARDS['low']:
        low = rock(LOWER, *g) + hall; ways = {p: Z.boulders(low, p, AT, lambda q, f: q == sw, 10 ** 6) for p in combinations(hs, 2)}; good = [p for p in ways if ways[p]]; assert len(good) == 1, good
        for p in [c for n in (1, 2) for c in combinations(hs, n)]: n, bad = Z.trapped(low, p, AT, AT); assert not bad, ('downstairs', p, bad[:3])
        free = {(x, y) for y, r in enumerate(low) for x, v in enumerate(r) if v != '#'}
        for k in range(3):                                             # jumping down a hole that has no boulder under it
            for p in combinations(hs, k):
                for h in hs: assert h in p or AT in Z.reach(free, h, set(p)), ('jump', h, p)
        assert (5, 0) in Z.reach(free, AT, sw), 'the door'             # and the way to the door, past both switches
        out.append(('downstairs', len(ways[good[0]]), ''.join(k for _, k in ways[good[0]])))
    for g in GUARDS['up']:
        up = rock(UPPER, *g) + hall; w = Z.boulders(up, START, AT, lambda q, f: f == frozenset(good[0]), 10 ** 6); assert w, 'upstairs'
        n, bad = Z.trapped(up, START, AT, AT); assert not bad, ('upstairs', bad[:3]); out.append(('upstairs', len(w), ''.join(k for _, k in w), n, 'positions'))
    return good[0], out


def main():
    mb = re.search(r'enum \{(.*?)\}', K.rd('include/constants/metatile_behaviors.h'), re.S)[1]; mb = re.findall(r'^\s*(MB_\w+)', mb, re.M); HOLE, BUTTON, WARP = mb.index('MB_MT_PYRE_HOLE'), mb.index('MB_STRENGTH_BUTTON'), mb.index('MB_SOUTH_ARROW_WARP')
    s = K.Set('cave', 'boulder_floors', 'general'); s.palette(10, D2.STONE); P = 10; F = 0x211; N = {}
    two = lambda im: (im.crop((0, 16, 16, 32)), im.crop((0, 0, 16, 16)))                                   # noqa: E731
    N['FIRST'] = 512 + len(s.metas)
    (slab, slabtop), (sunk, _) = two(D2.door()), two(D2.door(False))
    pave = [s.cut(D2.paving(k), P) for k in (0, 1)]
    N['SWITCH'] = s.add(F, D2.switch(), P, behaviour=BUTTON); m = s.pair.meta(0x206); N['HOLE'] = s.add(m[:4], behaviour=HOLE)
    ball = K.Set('ferrum_shrine', 'ferrum_shrine', 'general').img(0x3A1, (1,))
    N['PLUG'] = s.add(plug(s, ball), pal=None)
    N['DOOR'] = s.add(pave[0], slab, P); N['DOORTOP'] = s.add(pave[1], slabtop, P); N['SILL'] = s.add(pave[0], sunk, P)
    N['PAVE'] = s.add(pave[0]); N['PAVE2'] = s.add(pave[1])
    for k, im, low in (('OB', D2.obelisk(), F), ('OBP', D2.obelisk(), pave[0]), ('BL', D2.block(0), F), ('BL2', D2.block(1), F)):
        a, b = two(im); low2 = pave[1] if k == 'OBP' else low
        N[k] = s.add(low, a, P); N[k + 'T'] = s.add(low2, b, P, K.NORMAL)
    N['EXIT'] = s.add(s.pair.meta(F)[:4], behaviour=WARP)
    walk, solid, VOID = 0x3000, 0x400, 0x245 | 0x400; r = random.Random(5)
    ground = lambda: (0x201 if r.random() < .22 else F) | walk                                              # noqa: E731

    def shell(y0, y1):
        """rock round the rows y0..y1, and black everywhere else"""
        g = [[VOID] * W for _ in range(22)]
        g[y0 - 2] = [0x219 | solid] * W; g[y0 - 1] = [0x21B | solid] + [0x219 | solid] * (W - 2) + [0x21C | solid]
        for y in range(y0, y1 + 1): g[y] = [0x212 | solid] + [ground() for _ in range(W - 2)] + [0x210 | solid]
        g[y1 + 1] = [0x223 | solid] + [0x209 | solid] * (W - 1); return g

    def lay(g, rows):
        for j, row in enumerate(rows):
            for i, v in enumerate(row):
                if v == '#': g[TOP + j][i + 1] = (0x202 if (i + j) % 2 else 0x203) | solid
                if v in 'OS': g[TOP + j][i + 1] = N['HOLE' if v == 'O' else 'SWITCH'] | walk
        for y in (HALL, HALL + 1):
            for x in range(1, W - 1): g[y][x] = N['PAVE2' if (x + y) % 3 == 0 else 'PAVE'] | walk

    def stand(g, k, x, y, top=True):
        g[y][x] = N[k] | solid
        if top: g[y - 1][x] = N[k + 'T'] | g[y - 1][x] & 0xFC00
    up, low = shell(TOP, HALL + 2), shell(2, HALL + 2); lay(up, UPPER); lay(low, LOWER)
    for x in (4, 8): up[HALL + 2][x] = N['OB'] | solid; up[HALL + 1][x] = N['OBPT'] | walk
    up[HALL + 2][6] = N['EXIT'] | walk; up[HALL + 3][5:8] = [0x209 | solid, 0x259 | solid, 0x209 | solid]
    up[HALL + 2][11], low[HALL + 2][11] = 0x23F | walk, 0x23E | walk
    for y in (7, 8): low[y] = [0x212 | solid] + [0x219 | solid] * (W - 2) + [0x210 | solid]
    for y in range(2, 8):
        for x in (5, 6, 7) if y < 7 else (6,): low[y][x] = N['PAVE2' if (x + y) % 3 == 0 else 'PAVE'] | walk
    low[7][6], low[8][6] = N['DOORTOP'] | walk, N['DOOR'] | solid
    for x in (4, 8): stand(low, 'OB', x, 3)
    for k, x, y in (('BL2', 1, 3), ('BL', 2, 4), ('BL2', 11, 3), ('BL', 1, 6), ('BL', 11, 6)): stand(low, k, x, y)
    for k, x, y in (('BL', 2, 19), ('BL2', 1, 19)): low[y][x] = N[k] | solid; low[y - 1][x] = s_on(s, N, k, pave) | walk
    s.save(); pre = {'1F': up, 'B1F': low}
    for n, g in pre.items(): K.layout('SevenIsland_Gym_' + n, [v for q in g for v in q], W, 'gTileset_General', 'gTileset_BoulderFloors', [VOID] * 4)
    K.tileset('BoulderFloors', 'boulder_floors', note="Crag's Gym (dev_scripts/sevii/boulder_floors.py)")
    pair, out = check(); print({k: hex(v) for k, v in N.items()}); print('the right holes:', [(x + 1, y + TOP) for x, y in pair]); print(*out, sep='\n')
    if len(sys.argv) > 1:
        from PIL import Image
        a, b = (s.draw([v for q in g for v in q], W, 3).convert('RGB') for g in (up, low)); o = Image.new('RGB', (a.width * 2 + 12, a.height)); o.paste(a, (0, 0)); o.paste(b, (a.width + 12, 0)); o.save(sys.argv[1])


def s_on(s, N, k, pave):
    """a block's top over paving instead of rock, made once"""
    key = k + 'P'
    if key not in N: N[key] = s.add(pave[1], D2.block(k == 'BL2').crop((0, 0, 16, 16)), 10, K.NORMAL)
    return N[key]


def plug(s, ball):
    """the hole with a boulder at the bottom, in the cave's first palette and the boulder's own colours (palette 11)"""
    s.palette(11, PLUG); return s.cut(D2.plug(s.img(0x206), ball), 11)


PLUG = [(115, 197, 164), (255, 230, 156), (230, 197, 139), (205, 172, 123), (172, 139, 106), (148, 106, 90), (115, 74, 57), (82, 41, 49), (126, 115, 69), (86, 80, 46), (88, 80, 48), (60, 56, 32), (40, 40, 17), (28, 28, 12), (139, 106, 82), (0, 0, 0)]

if __name__ == '__main__': main()
