"""The old tunnels under Tiksi (phase 10): one long map in gTileset_Cave's brown rock. No new tiles.

Passages are drawn as wandering lines between named places, then the rock is tidied until every wall has room to be drawn. The same seed always gives the same map.

usage: .venv/bin/python -B dev_scripts/tiksi/tunnels.py <folder>       draws the map
       .venv/bin/python -B dev_scripts/tiksi/tunnels.py --install
"""
import math, random, sys
from cavern import Room, SKIN, picture, write_map
from tk import Tiles

W, H = 104, 70
# the four ways out are where the towns are on the region map. The last row of floor there is y
EXIT = {'camp': (11, 17), 'ube': (34, 46), 'furong': (78, 63), 'tanglyn': (93, 17)}
ROOMS = [(11, 13, 5, 3), (34, 42, 5, 3), (78, 59, 6, 3), (93, 13, 5, 3), (54, 33, 10, 6), (30, 9, 5, 3), (64, 11, 6, 3), (12, 33, 5, 4), (12, 58, 6, 4), (52, 58, 6, 4), (80, 34, 6, 4), (95, 46, 4, 5), (30, 25, 4, 3)]
WAYS = [[(11, 13), (20, 8), (30, 9), (42, 15), (50, 7), (64, 11), (76, 18), (84, 9), (93, 13)],        # the north gallery
        [(11, 13), (8, 24), (12, 33), (22, 37), (34, 42)],
        [(34, 42), (42, 49), (40, 37), (54, 33)],
        [(54, 33), (66, 41), (66, 50), (78, 59)],
        [(54, 33), (68, 27), (80, 34), (92, 27), (93, 13)],
        [(34, 42), (24, 49), (12, 58)], [(34, 42), (44, 61), (52, 58), (64, 63), (78, 59)],             # the south gallery
        [(80, 34), (88, 42), (95, 46)], [(30, 9), (26, 17), (30, 25)], [(30, 25), (42, 24), (54, 33)]]
POOLS = [(57, 34, 5, 2.4), (13, 59, 3, 1.6), (81, 35, 3, 1.6)]


def ground():
    r = random.Random(410); f = set()
    def blob(cx, cy, rx, ry):
        for y in range(int(cy - ry) - 1, int(cy + ry) + 2):
            for x in range(int(cx - rx) - 1, int(cx + rx) + 2):
                if ((x - cx) / (rx + .3)) ** 2 + ((y - cy) / (ry + .3)) ** 2 <= 1 and 4 <= x < W - 4 and 5 <= y < H - 5: f.add((x, y))
    for a in ROOMS: blob(*a)
    for way in WAYS:
        for (x0, y0), (x1, y1) in zip(way, way[1:]):
            n = int(math.hypot(x1 - x0, y1 - y0) * 2); ph = r.uniform(0, 6); am = r.uniform(1.2, 2.4); wd = r.uniform(1.5, 2.1)
            for i in range(n + 1):
                t = i / n; s = math.sin(t * math.pi) * am * math.sin(t * 7 + ph); l = math.hypot(x1 - x0, y1 - y0)
                blob(x0 + (x1 - x0) * t - (y1 - y0) / l * s, y0 + (y1 - y0) * t + (x1 - x0) / l * s, wd + .4 * math.sin(i * .5 + ph), wd)
    for x, y in EXIT.values():                                                                          # a straight bit of wall under each way out
        for i in range(-2, 3):
            for j in range(-2, 1): f.add((x + i, y + j))
        for i in range(-3, 4):
            for j in range(1, 5): f.discard((x + i, y + j))
    while True:                                                                                         # rock needs 3 rows and 2 columns, floor 2 and 2
        new = set()
        for y in range(2, H - 2):
            for x in range(2, W - 2):
                if (x, y) in f: continue
                up = next((k for k in range(1, 5) if (x, y - k) in f), 9); dn = next((k for k in range(1, 5) if (x, y + k) in f), 9); lf = next((k for k in range(1, 4) if (x - k, y) in f), 9); rt = next((k for k in range(1, 4) if (x + k, y) in f), 9)
                if up + dn - 1 < 3 or lf + rt - 1 < 2: new.add((x, y))
                elif (x - 1, y - 1) in f and (x + 1, y + 1) in f and (x - 1, y) not in f and (x + 1, y) not in f and (x, y - 1) not in f and (x, y + 1) not in f: new.add((x, y))
                elif (x + 1, y - 1) in f and (x - 1, y + 1) in f and (x - 1, y) not in f and (x + 1, y) not in f and (x, y - 1) not in f and (x, y + 1) not in f: new.add((x, y))
        if not new: break
        f |= new
    return f


def room():
    f = ground(); water = set()
    for cx, cy, rx, ry in POOLS:
        water |= {(x, y) for x in range(W) for y in range(H) if ((x - cx) / (rx + .3)) ** 2 + ((y - cy) / (ry + .3)) ** 2 <= 1 and all((x + a, y + b) in f for a in (-1, 0, 1) for b in (-1, 0, 1))}
    r = Room('\n'.join(''.join('~' if (x, y) in water else '.' if (x, y) in f else '#' for x in range(W)) for y in range(H)), SKIN['brown'], 12); r.scatter = 1
    for e in EXIT.values(): r.mat(*e)
    return r


if __name__ == '__main__':
    r = room(); ids, col = r.cells(); s = r.reach(col, EXIT['camp']); fl = {(x, y) for y in range(H) for x in range(W) if not col[y][x][0] and r.ch(x, y) != '~'}
    print((W + 15) * (H + 14), 'of 10240', 'reached', len(s), 'of', len(fl), {k: v in s for k, v in EXIT.items()})
    ends = sorted(c for c in s if sum((c[0] + a, c[1] + b) not in fl for a in (-1, 0, 1) for b in (-1, 0, 1)) >= 4)
    if '--install' in sys.argv: write_map('TiksiTunnels', ids, col, [SKIN['brown']['floor'] | 1 << 10] * 4)
    else: picture(Tiles('cave'), ids).save(sys.argv[1] + '/tunnels.png')
