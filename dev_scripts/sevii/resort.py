"""Resort Gorgeous and the Water Labyrinth, north of Five Island (S4), square for square from FireRed in gTileset_SeviiIslands' squares.

The converter in dev_scripts/voyages/sevii does most of it. tidy() is by hand: rounded shores, hedges round the garden, and the two rocks as mounds.
usage: .venv/bin/python -B dev_scripts/sevii/resort.py
"""
import sys
import kit as K
import towns as TW
sys.path.insert(0, K.P('dev_scripts/voyages/sevii'))
import frlg_translate as FT                                           # noqa: E402
SEA, SAND, GRASS = 0x170, 0x124, 0x001
MOUND = [[0x386, 0x387, 0x388], [0x389, 0x38A, 0x38B], [0x38C, 0x38D, 0x38E]]
CAVE = [[SAND, 0x080, 0x081, 0x0A4, SAND], [0x080, 0x073, 0x071, 0x075, 0x0A4], [0x088, 0x073, 0x071, 0x075, 0x08A], [0x088, 0x07B, 0x064, 0x07D, 0x08A], [0x090, 0x079, 0x0A7, 0x079, 0x092]]


def grid(n): return [[(v if isinstance(v, int) else v[0]) for v in r] for r in FT.build(FT.translate(FT.load_map(n)))]


def tidy(g):
    """the resort: g holds metatile numbers"""
    def row(y, x, *v): g[y][x:x + len(v)] = v
    row(3, 27, 0x11B, *[0x11C] * 19, 0x11D); row(4, 26, 0x11B, *[SAND] * 21, 0x11D); row(6, 23, 0x11B, 0x11C, 0x11C); row(8, 21, 0x11B, 0x11C); row(9, 20, 0x11B, SAND)
    row(5, 31, 0x148, *[0x149] * 4, 0x14A); row(5, 43, 0x148, 0x149, 0x14A)
    for y in range(5, 9): g[y][42] = GRASS
    for y in (6, 7, 8): g[y][31] = GRASS; g[y][45] = 0x0C6
    g[8][32] = GRASS; row(8, 43, 0x0C6, 0x0C6, 0x0C6); row(9, 43, 0x016, 0x016, 0x016); g[8][36], g[9][36] = 0x0C6, 0x016; row(9, 37, 0x004, GRASS); g[9][41] = 0x004
    lawn = lambda x, y: g[y][x] in (GRASS, 0x004, 0x148, 0x149, 0x14A, 0x268, 0x269, 0x26A, 0x26B, 0x26C, 0x0C6, 0x016, 0x003)            # noqa: E731
    edge = {'N': 0x119, 'S': 0x129, 'W': 0x120, 'E': 0x122, 'NW': 0x118, 'NE': 0x11A, 'SW': 0x128, 'SE': 0x12A}; new = []
    for y in range(4, 13):
        for x in range(26, 48):
            if g[y][x] == SAND or 0x118 <= g[y][x] <= 0x12A and g[y][x] not in (0x11B, 0x11C, 0x11D, 0x123, 0x125):
                k = ('N' if lawn(x, y - 1) else 'S' if lawn(x, y + 1) else '') + ('W' if lawn(x - 1, y) else 'E' if lawn(x + 1, y) else ''); new.append((x, y, edge.get(k, SAND)))
    for x, y, v in new: g[y][x] = v
    row(6, 9, 0x11B, 0x11C, 0x11C, 0x11C, 0x11C, 0x11C, 0x11D); row(7, 8, 0x11B, SAND); row(7, 15, SAND)
    for i, r in enumerate(MOUND): row(7 + i, 11, *r)
    g[7][15] = 0x125; g[8][16] = 0x11D
    g[8][61] = g[8][62] = SEA; row(8, 62, 0x11B, 0x11C, 0x11C, 0x11C); g[8][66] = g[8][67] = SEA; row(9, 60, 0x11B, 0x11C, SAND); row(9, 66, SAND, 0x11C, 0x11D); g[10][69] = 0x125
    for i, r in enumerate(CAVE): row(9 + i, 62, *r)


if __name__ == '__main__':
    TW.blocks()
    for n in ('FiveIsland_ResortGorgeous', 'FiveIsland_WaterLabyrinth'):
        g = grid(n); m = [[v & 1023 for v in r] for r in g]; was = [list(r) for r in m]
        if n.endswith('Gorgeous'): tidy(m)
        TW.BLOCKS[0x0A7][0x0000] += 10 ** 6
        cells = [g[y][x] if v == was[y][x] else v | (0x3400 if 0x386 <= v <= 0x38E else TW.BLOCKS[v].most_common(1)[0][0]) for y, r in enumerate(m) for x, v in enumerate(r)]
        K.layout(n, cells, len(g[0]), 'gTileset_General', 'gTileset_SeviiIslands', [0x1170] * 4)
