"""Galangal Forest, a walk-in wood like Petalburg Woods: in from Route 305 at the east edge, out to Route 304 at the west edge.

Designed on a coarse grid of 2 x 2 squares (one woods tree each), so trees, ways and cliff faces line up with no slivers.
Three heights: the stream's lowland in the south, the herb floor in the middle, the high bank in the north. Each step up is a
two-row face of General's rock (dev_scripts/kantu_falls/cliffs.py). The stream drops off both steps as falls, and is crossed by
two plank bridges, so the lowland is a loop.
usage: .venv/bin/python -B dev_scripts/galangal/forest.py
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kit import *  # noqa
import cliffs as C

CW, CH = 28, 24                  # coarse squares
W, H = CW * 2, CH * 2
C.W = W
GRASS, TALL = 0x01, 0x0D
# Petalburg Woods' canopy (General): a tree is 2 x 2 squares
T_TL, T_TR, T_BL, T_BR = 0x1D4, 0x1D5, 0x1DC, 0x1DD
T_TL_TOP, T_TR_TOP = 0x1CE, 0x1CF          # crown top, grass behind
T_TL_TALL, T_TR_TALL = 0x1C6, 0x1C7        # crown top, tall grass behind
T_TL_SIDE, T_TR_SIDE = 0x1D6, 0x1D7        # crown with grass to the left / right
T_BL_FOOT, T_BR_FOOT = 0x1E4, 0x1E5        # trunk, grass below
T_BL_CORNER, T_BR_CORNER = 0x1E6, 0x1E7    # trunk, grass below and to the side
LEDGE, LEDGE_L, LEDGE_R = 0x87, 0xD5, 0xD6
FENCE = 0x149
RB = 'gTileset_Rustboro'                   # Petalburg Woods' gateway: dark paving between two fences
GATE_N, GATE_S, DARK = (RB, 0x203), (RB, 0x204), (RB, 0x205)
TR = 'gTileset_TosaReserve'                # the Reserve's log footbridge, north-south logs as at Kantu Falls: one square wide
LOG_N, LOG_MID, LOG_MOSS, LOG_S = (TR, 0x325), (TR, 0x3B0), (TR, 0x3A8), (TR, 0x32D)


class Forest:
    # where each step's face runs, per coarse column: the high bank's, then the herb floor's
    C2 = [5] * 4 + [4] * 6 + [3] * 6 + [4] * 4 + [5] * 4 + [6] * 4
    C1 = [13] * 6 + [14] * 3 + [15] * 4 + [14] * 4 + [13] * 4 + [12] * 7

    def __init__(s):
        s.t = [['#'] * CW for _ in range(CH)]
        s.m = C.M(H, [C.prof((0, 0))], [[GRASS] * W for _ in range(H)])
        h = [[0] * W for _ in range(H)]
        for j in range(CH):
            for i in range(CW):
                a, b = s.C2[i], s.C1[i]
                top, bot = (4, 4) if j < a else (4, 3) if j == a else (2, 2) if j < b else (2, 1) if j == b else (0, 0)
                for dx in (0, 1):
                    h[2 * j][2 * i + dx] = top; h[2 * j + 1][2 * i + dx] = bot
        s.m.h = h; s.m.surf = {}
        for y in range(H):
            for x in range(W):
                if s.m.kind(x, y) != 'c': s.m.surf[x, y] = 'g'
        s.pins = []; s.people = []; s.props = {}; s.stairs = []; s.ledges = []; s.bridges = []

    def height(s, i, j):
        a, b = s.C2[i], s.C1[i]
        return 2 if j < a else 'f2' if j == a else 1 if j < b else 'f1' if j == b else 0

    # --- painting on the coarse grid ---
    def put(s, ch, i0, j0, i1=None, j1=None):
        for j in range(j0, (j1 if j1 is not None else j0) + 1):
            for i in range(i0, (i1 if i1 is not None else i0) + 1): s.t[j][i] = ch

    def walk(s, *pts, ch='.'):
        for (a, b), (c, d) in zip(pts, pts[1:]): s.put(ch, min(a, c), min(b, d), max(a, c), max(b, d))

    def build(s):
        P = s.put; Wk = s.walk
        # the stream, west across the lowland from the lower fall
        for i0, i1, j0 in ((0, 8, 17), (9, 15, 18), (16, 20, 17), (21, 23, 16)): P('~', i0, j0, i1, j0 + 1)
        P('~', 24, 13, 25, 17); P('~', 22, 16, 23, 17)
        P('F', 24, 12, 25, 12)                                   # floor -> lowland
        P('~', 22, 7, 26, 10); P('~', 24, 11, 25, 11)            # the pool on the herb floor
        P('F', 24, 6, 25, 6)                                     # bank -> pool
        # --- lowland ---
        Wk((4, 20), (4, 19)); P('b', 4, 17, 4, 18); Wk((4, 16), (4, 14))
        Wk((22, 21), (27, 21))                                                 # in from Route 305, at the east edge
        Wk((0, 14), (4, 14)); P('.', 0, 15, 3, 16); P(',', 0, 14, 1, 16)       # mossy hollow, west under the step
        Wk((4, 15), (8, 15), (8, 16), (12, 16), (12, 17), (15, 17))
        Wk((15, 16), (17, 16), (17, 15), (21, 15), (21, 13))                  # north bank east to the second stair
        Wk((4, 20), (6, 20), (6, 21)); P('.', 6, 21, 10, 22); P(',', 7, 21, 9, 22)   # root diggers' clearing
        Wk((10, 21), (12, 21), (12, 20), (19, 20)); P('b', 19, 17, 19, 18); Wk((19, 19), (19, 20))  # south bank, second log
        P('.', 15, 21, 22, 22); P(',', 17, 21, 21, 22)                        # sunny glade
        Wk((22, 21), (23, 21), (23, 18)); P('.', 22, 18, 23, 19)              # down to the pool's run
        # --- herb floor ---
        P('S', 11, 15); Wk((11, 14), (11, 12), (8, 12), (8, 10), (6, 10))
        P('.', 1, 7, 6, 11); P('c', 2, 8, 4, 9); P(',', 1, 10, 3, 11)        # the herbalist's camp
        Wk((5, 7), (5, 5), (8, 5)); P(',', 7, 5, 8, 5)                        # galangal patch above the camp (dead end)
        Wk((11, 12), (12, 12)); P('.', 13, 10, 16, 12); P('h', 13, 10, 15, 10)   # herb beds
        P('L', 13, 12, 16, 12); Wk((12, 13), (16, 13))                        # ledge: hop back down to the first stair
        Wk((14, 10), (14, 7), (19, 7), (19, 6), (20, 6))
        P('S', 21, 12); Wk((21, 11), (21, 9), (19, 9), (19, 7))
        P('.', 21, 7, 21, 11); P(',', 17, 9, 18, 11); Wk((17, 9), (18, 9))
        # --- high bank ---
        P('S', 20, 5); Wk((20, 4), (20, 3), (17, 3), (17, 1), (12, 1), (12, 2), (8, 2), (8, 3), (5, 3))
        P('.', 1, 1, 5, 3); P(',', 13, 2, 16, 2)                               # lookout over the camp
        Wk((20, 3), (22, 3), (22, 2), (26, 2)); P('.', 26, 3, 26, 4)          # a spur above the upper fall
        Wk((1, 2), (0, 2))                                                     # out to Route 304, at the west edge
        s.gate_e = (27, 21); s.gate_w = (0, 2)
        return s

    # --- cells ---
    def grid(s):
        m = s.m
        for j in range(CH):
            for i in range(CW):
                if s.t[j][i] in '~Fb':
                    for dx in (0, 1):
                        for dy in (0, 1):
                            if m.kind(2 * i + dx, 2 * j + dy) != 'c': m.surf[2 * i + dx, 2 * j + dy] = 'w'
                if s.t[j][i] == 'F': m.fall(2 * i, 2 * i + 1, 2 * j, 2 * j + 1)
        m.falls = [f for k, f in enumerate(m.falls) if f not in m.falls[:k]]
        fl = {}
        for a, b, c, d, fo in m.falls: fl.setdefault((c, d), []).append((a, b))
        m.falls = [(min(a for a, _ in v), max(b for _, b in v), c, d, True) for (c, d), v in fl.items()]
        g = m.build()
        tree = lambda i, j: (not 0 <= i < CW) or (not 0 <= j < CH) or s.t[j][i] == '#' and s.height(i, j) in (0, 1, 2)
        s.tree = tree
        for j in range(CH):
            for i in range(CW):
                ch = s.t[j][i]
                cells = [(2 * i + dx, 2 * j + dy) for dy in (0, 1) for dx in (0, 1)]
                if tree(i, j):
                    up, dn, lf, rt = tree(i, j - 1), tree(i, j + 1), tree(i - 1, j), tree(i + 1, j)
                    tall = lambda ii, jj: 0 <= jj < CH and 0 <= ii < CW and s.t[jj][ii] == ','
                    (a, b), (c, d) = cells[0], cells[3]
                    g[b][a] = (T_TL if lf else T_TL_SIDE) if up else T_TL_TALL if tall(i, j - 1) else T_TL_TOP
                    g[b][c] = (T_TR if rt else T_TR_SIDE) if up else T_TR_TALL if tall(i, j - 1) else T_TR_TOP
                    g[d][a] = T_BL if dn else (T_BL_FOOT if lf else T_BL_CORNER)
                    g[d][c] = T_BR if dn else (T_BR_FOOT if rt else T_BR_CORNER)
                elif ch in ',h':
                    for x, y in cells:
                        if m.kind(x, y) == 'g': g[y][x] = TALL
                elif ch == 'S':
                    C.stairs(m, 2 * i, 2 * i + 1, 2 * j, 2 * j + 1); s.stairs.append((i, j))
                    for x, y in cells: g[y][x] = m.over[x, y]
                elif ch == 'b':
                    col = [jj for jj in range(CH) if s.t[jj][i] == 'b' and abs(jj - j) < 3]
                    for y in (2 * j, 2 * j + 1):
                        first, last = y == 2 * col[0], y == 2 * col[-1] + 1
                        g[y][2 * i] = LOG_N if first else LOG_S if last else (LOG_MOSS if y % 3 == 0 else LOG_MID)
                elif ch == 'L':
                    y = 2 * j + 1; row = [ii for ii in range(CW) if s.t[j][ii] == 'L']
                    for x in (2 * i, 2 * i + 1):
                        g[y][x] = LEDGE_L if x == 2 * row[0] else LEDGE_R if x == 2 * row[-1] + 1 else LEDGE
        # side gateways: dark paving out to the edge, under the trees' shade; the warp is the edge column
        for (i, j) in (s.gate_e, s.gate_w):
            edge = 2 * i + 1 if i else 0; step = -1 if i else 1
            for k in range(4):
                for y in (2 * j, 2 * j + 1): g[y][edge + step * k] = ('new', 'mouth%d' % (3 - k))
        s.g = g
        return g


if __name__ == '__main__':
    f = Forest().build(); g = f.grid()
    print('warnings', f.m.warn[:12], len(f.m.warn))
    im = ruler(render(g), W, H)
    label(im, 'Galangal Forest (layout test)').save(os.path.join(OUT, 'forest_test.png'))
