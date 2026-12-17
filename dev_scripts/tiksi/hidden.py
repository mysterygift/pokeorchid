"""Route 410 (phase 10): the locals' path to Tanoby Delta, a wood with a way through it that bends twice and two places where nothing seems to be.

usage: .venv/bin/python -B dev_scripts/tiksi/hidden.py <picture.png>
       .venv/bin/python -B dev_scripts/tiksi/hidden.py --install
"""
import collections, random, sys
import tileset as T
from south import Land, draw

PLAN = """
#######.#######
#######.###..##
###.....###g.##
###.###.....g##
##..#######.###
##g######...###
##gg..####.####
####.g####..###
####.......g###
##########g.###
##..#####..####
##.g..###.#####
####.......####
#######.#######
#######.#######
""".split()


def result():
    L = Land(30, 30, (((0, 60),),), 1, (((0, 29),),)); L.warn = []
    for j, r in enumerate(PLAN):
        for i, k in enumerate(r):
            if k == '#': L.tree(i * 2, j * 2, False)
            elif k == 'g': L.tall(i * 2, j * 2, 2, 2)
    L.way((14, 24), (14, 28)); r = random.Random(7)
    for _ in range(26):                                       # tall grass in loose patches, thick enough that the way through isn't free
        x, y, w, h = r.randrange(2, 27), r.randrange(4, 24), r.choice((2, 3, 4)), r.choice((1, 2, 2))
        for a in range(x, x + w):
            for b in range(y, y + h):
                if L.inside(a, b) and L.free(a, b) and not (14 <= a <= 15 and b > 22): L.tall(a, b, 1, 1)
    for _ in range(30):
        x, y = r.randrange(30), r.randrange(28)
        if L.free(x, y) and all(L.inside(x + a, y + b) and (x + a, y + b) not in L.solid for a in (-1, 0, 1) for b in (-1, 0, 1)): L.over[x, y] = 0x0D
    g = L.build(); return L, g, [[(1, 0) if (x, y) in L.solid else (0, 3) for x in range(30)] for y in range(30)]


if __name__ == '__main__':
    L, g, c = result(); seen, q = {(14, 0)}, [(14, 0)]
    while q:
        x, y = q.pop()
        for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= a < 30 and 0 <= b < 30 and (a, b) not in seen and not c[b][a][0]: seen.add((a, b)); q.append((a, b))
    print(L.warn, 'reached', len(seen), 'of', sum(not k[0] for r in c for k in r), (14, 29) in seen)
    if '--install' in sys.argv:
        from cavern import write_map
        write_map('Route410', g, c)
    else: draw(g).save(sys.argv[1])
