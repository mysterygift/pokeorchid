"""Mt. Drake's Peak (phase 9): a 30 x 30 map of bare shelves, drawn with north.py. You come out of 4F at the foot of it, and the guardian stands in front of the summit cave at the top.

usage: .venv/bin/python -B dev_scripts/tiksi/peak.py <picture.png> | --install
"""
from north import *


def peak():
    a = ((0, 25), (12, 23), (17, 24), (23, 22), (27, 20))
    b = ((0, 18), (4, 16), (9, 17), (14, 15), (20, 16), (25, 13))
    c = ((0, 8), (3, 10), (8, 9), (12, 7), (15, 5), (21, 7), (25, 5))
    L = Harsh(30, 30, (a, b, c), 12, (((6, 10), (19, 22)), ((3, 8), (14, 18)), ((15, 20), (3, 6))), (2, 3, 3))
    L.clear((8, 26), (8, 27), (20, 27), (20, 20), (4, 20), (4, 18)); L.clear((5, 12), (8, 12), (8, 11), (16, 11), (16, 8), (18, 8), (18, 6)); L.clear((20, 18), (24, 18))
    L.mouth(8, 25); L.mouth(18, 5); L.climb(5, L.edge[1][5]); L.climb(24, L.edge[1][24])
    L.keep |= {(x, y) for x in range(15, 22) for y in (6, 7, 8)} | {(x, y) for x in range(6, 11) for y in (26, 27)}
    L.over[21, 9] = 3; L.solid.add((21, 9))
    L.rim(); scatter(L, (1, 3, 28, 27), 30, 9)
    return L


def result(): L = peak(); g = L.build(); return L, g, L.cells(g, [(8, 26)])


if __name__ == '__main__':
    L, g, c = result(); up = L.flood(c, [(8, 26)], climb=True); print(L.warn, L.cave, sorted(L.holds), 'guardian on foot', (18, 7) in L.flood(c, [(8, 26)]), 'climbing', (18, 7) in up, len(up))
    if '--install' in sys.argv:
        from cavern import write_map
        if L.warn: sys.exit('not drawn cleanly')
        write_map('MtDrake_Peak', g, c)
    else: draw(g).convert('RGB').save(sys.argv[1])
