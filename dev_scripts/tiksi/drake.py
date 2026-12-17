"""Mt. Drake inside, in the violet look the owner picked: gTileset_MtDrake and its floors (phase 5 has 1F, phase 9 the rest).

gTileset_MtDrake is gTileset_Cave with the brown rock and the water in other colours (palettes 06 and 04's own copies), then Holon's carved pillar and standing stone.

usage: .venv/bin/python -B dev_scripts/tiksi/drake.py [--install]
"""
from cavern import *
from mock_dungeon import PAL as RAMPS

CLIMB = {}


def tiles():
    """gTileset_MtDrake"""
    d = Derived({6: {i + 1: c for i, c in enumerate(RAMPS['coronet'])}, 12: dict(enumerate(tsio.Tileset('primary/general').pals[4]))}, {4: 12})
    for i, c in {1: (232, 236, 248), 7: (72, 96, 168), 8: (64, 80, 152), 9: (48, 64, 128), 10: (40, 48, 104), 11: (168, 188, 224), 12: (128, 152, 208), 13: (96, 120, 184), 14: (72, 96, 168)}.items(): d.pals[12][i] = snap(c)
    H = tsio.Tileset('secondary/holon'); floor = 0x211; d.pals[8] = [tuple(c) for c in H.pals[6]]; d.pals[8][6] = d.pals[6][4]; d.pals[8][0] = (0, 0, 0)
    def art(m, rows=16):
        o = [[0] * 16 for _ in range(16)]
        for i, e in enumerate(H.metatiles[m - 512][4:]):
            if e >> 12 != 6: continue
            for y in range(8):
                for x in range(8):
                    v = H.tiles[(e & 1023) - 512][7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                    if (i >> 1) * 8 + y < rows: o[(i >> 1) * 8 + y][(i & 1) * 8 + x] = v
        return o
    d.add('stone top', floor, art(0x35A), 8, 8, over=True); d.add('stone', floor, art(0x35C), 8, 8)
    for n, m, r in (('pillar top', 0x35E, 16), ('pillar', 0x35F, 16), ('pillar foot', 0x360, 10)): d.add(n, floor, art(m, r), 8, 8, over=n != 'pillar foot')
    holds(d, 'handholds', 0x219, 6)
    falls(d); d.copy('quiet', 0x211, 0)
    return d


def falls(d):
    """water coming down through a notch in the rock: the main tileset's own waterfall in this lake's colours, so it moves by itself. l, m and r are its left, middle and right squares"""
    G = tsio.Tileset('primary/general').metatiles; wall = d.flat(0x219, 6)
    lf, rt = (3, 3, 4, 4, 3, 3, 2, 3, 3, 4, 4, 4, 3, 3, 3, 4), (4, 3, 3, 3, 4, 4, 4, 3, 3, 2, 3, 3, 4, 4, 3, 3)
    for k in ('top', 'fall', 'foot'):
        for side in 'lmr':
            f = [[0] * 16 for _ in range(16)]
            for y in range(16):
                if side == 'l':
                    for x in range(lf[y]): f[y][x] = wall[y][x]
                    f[y][lf[y] - 1] = 7
                if side == 'r':
                    for x in range(16 - rt[y], 16): f[y][x] = wall[y][x]
                    f[y][16 - rt[y]] = 6
                for x in range(16):
                    if f[y][x]: continue
                    if k == 'top' and y in (0, 1): f[y][x] = 1 if y == 0 or (x * 3 + y) % 5 else 0                     # the lip, where it turns over
                    if k == 'foot' and y > 11 and (x * 5 + y * 3) % 7 < y - 10: f[y][x] = 1                              # spray
            n = d.add(f'{k} {side}', None, f, 6); m = d.metas[n - 512]; d.metas[n - 512] = tuple([q & 0xfff | 12 << 12 for q in G[0xb3][:4]] + list(m[4:])); d.at[n - 512] = 0x1000 | MB['MB_WATERFALL']


D = tiles(); STONE, PILLAR = (D.names['stone top'], D.names['stone']), (D.names['pillar top'], D.names['pillar'], D.names['pillar foot'])


# 1F. a the way to the South Face, b to the West Face, L the ladder, p pillar, q standing stone, h handholds, o item, i hidden item, t trainer, g grunts, r loose rock
F1 = """
############################################
############################################
############################################
#######......#########.........#############
######........#######...p...p...##....######
#####...,,......####.............#.....#####
#####..,,,,........................+++..####
#####...,,....q......q...t...q....++++++####
######...........................+++o+++####
#######..........~~~~~~~~~.......+++++++####
######.........~~~~~~~~~~~~~......+++h++####
#####........~~~~~~~~~~~~~~~~~.........#####
####........~~~~~~~~~~~~~~~~~~~...,,,...####
####.......~~~~~~~......~~~~~~~...,,,,..####
####......~~~~~~..........~~~~~~..,,,...####
####.o....~~~~~.....L......~~~~~.........###
#####....~~~~~~..p......p..~~~~~~........###
######...~~~~~~~...g..g...~~~~~~~...r....###
#####....~~~~~~~~........~~~~~~~~........###
####......~~~~~~~~~...~~~~~~~~~~.........###
####......~~~~~~~~~~~~~~~~~~~~~~........####
###........~~~~~~~~~~~~~~~~~~~~........#####
###.........~~~~~~~~~~~~~~~~~~...,,....#####
###..+++++++...~~~~~~~~~~~~~....,,,,....####
###.++++++++.....~~~~~~~~~.......,,.....####
###.+++i+++++......~~~~..................###
###.+++++++++............................###
####.+++++s+++.....,,.........r..........###
####..............,,,,................######
###..............,,,,,.......##......#######
###......####.....,,,....######.o...########
###.....########.......#########....########
####.b.##########..a..######################
############################################
"""


def pillar(r, x, y):
    """three squares tall, standing on (x, y)"""
    for j in (0, 1, 2): r.put(x, y - 2 + j, PILLAR[j], j == 2)


def stone(r, x, y):
    for j in (0, 1): r.put(x, y - 1 + j, STONE[j], j == 1)


def f1():
    r = Room(F1, SKIN['brown'], 4); r.scatter = 0
    for c in 'ab': r.mat(*r.one(c))
    x, y = r.one('L'); r.put(x, y, r.k['up']); r.level[x, y] = 3
    for x, y in r.find('p'): pillar(r, x, y)
    for x, y in r.find('q'): stone(r, x, y)
    for x, y in r.find('h'): r.put(x, y, D.names['handholds'], True)
    for x, y in r.find('r'): r.put(x, y, r.k['rock'][0], True)
    return r


def install():
    from cavern import write_map
    D.save('mt_drake'); r = f1(); x, y = r.one('L'); ids, col = r.cells(); write_map('MtDrake_1F', ids, col, [r.k['floor'] | 1 << 10] * 4)


if __name__ == '__main__':
    if '--install' in sys.argv: install(); sys.exit()
    r = f1(); ids, col = r.cells(); picture(D.view(), ids, [('brendan/walking', 20, 29, 1), ('team_aqua/aqua_member_m', *r.find('g')[0]), ('team_aqua/aqua_member_f', *r.find('g')[1])]).save(sys.argv[1])
    print(len(D.tiles), len(D.metas)); foot = r.reach(col, r.one('a')); wet = r.reach(col, r.one('a'), True); print('on foot', len(foot), {c: r.one(c) in foot for c in 'bLto' if len(r.find(c)) == 1}, 'surfing', r.one('L') in wet)
