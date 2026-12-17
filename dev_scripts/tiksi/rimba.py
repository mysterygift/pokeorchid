"""Rimba Wood (phase 7), east of Route 405: thorn trees too thick to see through, cut into a maze of two-by-two squares. The spring and the moss rock are at the far end.

usage: .venv/bin/python -B dev_scripts/tiksi/rimba.py <picture.png>
       .venv/bin/python -B dev_scripts/tiksi/rimba.py --install
"""
import collections, random, sys
import tileset as T
from south import Land, draw, SEA
from high import put

# '#' trees, '.' open, 'g' tall grass, 'w' the spring. A and B are where the two pairs stand, each in a gap nobody can walk round
PLAN = """
######################
#####....######....###
#####.##.##.g##....###
##....##.##.gg#.ww..##
##.#####....###.ww..##
##.##gg####.###....###
##...gg.###.####.#####
##.#.gg.###.####B#####
##.#.##.....####....##
##.#.#######.######.##
##...###gg##.##gg...##
####.###gg...##gg.####
####.......####.#.####
#####.####.####.#....#
#####.####.##...####.#
#g###.####.A..#####..#
..........###.#..gg.##
#gg##.###.###....gg###
#gg##.###.#######.####
####..###....####.####
####.########......###
######################
""".split()
START, GATE = (0, 32), {'A': (22, 30), 'B': (32, 14)}
MOSS, SPRING = (36, 8), (32, 6)


def wood():
    L = Land(44, 44, (((0, 60),),), 1, (((0, 43),),)); L.warn = []
    for j, r in enumerate(PLAN):
        for i, k in enumerate(r):
            if k == 'w':
                for y in (0, 1):
                    for x in (0, 1): L.pool.add((i * 2 + x, j * 2 + y)) if hasattr(L, 'pool') else setattr(L, 'pool', {(i * 2 + x, j * 2 + y)})
    for j, r in enumerate(PLAN):
        for i, k in enumerate(r):
            if k == '#': L.tree(i * 2, j * 2, False)
            elif k == 'g': L.tall(i * 2, j * 2, 2, 2)
    x0, y0 = min(L.pool); x1, y1 = max(L.pool)
    for x, y in L.pool: L.over[x, y] = 0x0C8 + (0 if y == y0 else 16 if y == y1 else 8) + (0 if x == x0 else 2 if x == x1 else 1); L.solid.add((x, y))
    for (i, j), v in zip(((0, 0), (1, 0), (0, 1), (1, 1)), T.PIECES['moss']): L.over[MOSS[0] + i, MOSS[1] + j] = v; L.solid.add((MOSS[0] + i, MOSS[1] + j))
    r = random.Random(4)
    for _ in range(26):                                       # a little litter along the way
        x, y = r.randrange(44), r.randrange(44)
        if L.free(x, y) and all(L.inside(x + a, y + b) and (x + a, y + b) not in L.solid for a in (-1, 0, 1) for b in (-1, 0, 1)): L.over[x, y] = 0x0D
    return L


def result():
    L = wood(); g = L.build(); at = T.Set().at
    c = [[(1, 0) if (x, y) in L.solid and (x, y) not in L.pool else (0, 1) if (x, y) in L.pool else (0, 3) for x in range(44)] for y in range(44)]
    return L, g, c


def reach(c, shut=()):
    seen, q = {START}, collections.deque([START])
    while q:
        x, y = q.popleft()
        for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= a < 44 and 0 <= b < 44 and (a, b) not in seen and (a, b) not in shut and c[b][a] == (0, 3): seen.add((a, b)); q.append((a, b))
    return seen


if __name__ == '__main__':
    L, g, c = result(); spring = (SPRING[0] - 2, SPRING[1]); every = reach(c); print(L.warn, len(every), 'of', sum(k == (0, 3) for r in c for k in r), 'spring', spring in every)
    for k, (x, y) in GATE.items(): s = {(x, y), (x, y + 1)} if k == 'A' else {(x, y), (x + 1, y)}; print(k, 'shuts the way' if spring not in reach(c, s) else 'CAN BE AVOIDED')
    if '--install' in sys.argv:
        from cavern import write_map
        write_map('RimbaWood', g, c, [0x1D4 | 1 << 10, 0x1D5 | 1 << 10, 0x1DC | 1 << 10, 0x1DD | 1 << 10])
    else: draw(g).save(sys.argv[1])
