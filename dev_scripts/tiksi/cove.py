"""Tycoon Choi, part two (C2): the cove south of Furong Village, and the sea cave in its cliff. No new tiles.

usage: .venv/bin/python -B dev_scripts/tiksi/cove.py <folder>       draws both maps
       .venv/bin/python -B dev_scripts/tiksi/cove.py --install
"""
import random, sys
from south import Land, SEA, N, draw, steps, walk
from cavern import Room, SKIN, picture, write_map
from tk import Tiles

W, H = 36, 30
TOP, MOUTH = (30, 0), (14, 0)     # its right edge is 16 squares west of Furong's, so the shore runs straight on
CAVE = """
########################################
########################################
########################################
#####........######......##########..###
####.,,.......####........########....##
####.,,,.......##...C......######.....##
####..,,..................######..o...##
#####......####...........####........##
######....######.........####.....######
#######..########........###.....#######
######....#######.......###....#########
#####......#######.....###....##########
####...~~...######......#.....##########
####..~~~~..######............##########
####.~~~~~~..#####....................##
#####~~~~~~...####..,,.......####.....##
#####~~~~~~~...##..,,,,......#####...###
#####.~~~~~~..........,....#######...###
######.~~~~.............#########....###
######...........####...########....####
#######.....########....#######.....####
########..#########....########....#####
#######....#######....~~~####.....######
######......#####....~~~~~~......#######
######..o....###....~~~~~~~~....########
######.......###...~~~~~~~~~...#########
#######.....####....~~~~~~~...##########
################......~~~....###########
#################...........############
##################....e....#############
########################################
########################################
########################################
"""


def cove():
    e1 = ((0, 20), (5, 18), (9, 16), (12, 14), (17, 14), (20, 12), (24, 9), (27, N)); e2 = ((0, 12), (6, 10), (10, 8), (15, 5), (20, N))
    L = Land(W, H, (e1, e2), 4, (((12, 20),), ()), (3, 3))
    L.water(steps(W, ((0, 25), (6, 24), (14, 25), (19, 23), (24, 22), (28, 20), (31, 17), (33, 13), (34, 12), (35, 0))), [H] * W)
    L.beach((0, 0, W, H)); L.sand = {c for c in L.sand if not L.m.h[c[1]][c[0]]}
    x = MOUTH[0]; y = max(b for b in range(H) if L.kind(x, b) == 'c' and L.kind(x, b + 1) != 'c'); L.mouth = (x, y); L.over[x, y - 1], L.over[x, y] = 0x9F, 0xA7
    r = random.Random(5)
    for y in range(0, 20, 2):
        for a in range(0, 26, 2):
            if r.random() < .8: L.tree(a, y)
    L.mesa(4, 20, 4, 4); L.mesa(0, 22, 4, 3)      # the beach stops here: any further west and the map's edge shows
    L.stack((7, 27), (18, 27), (31, 22)); L.rock((10, 18), (9, 21), (21, 16), (26, 13), (27, 16), (18, 20), (28, 10))
    return L


def ground(L):
    """stones on sand are only in gTileset_Tiksi. This map uses Furong's tileset, so that the two join up, and gets thorn bushes instead"""
    return [[0x239 if v == 0x280 else v for v in r] for r in L.build()]


def cells(L, g):
    from tileset import Set
    at = Set().at; s = walk(L, g, (TOP[0], TOP[1] + 1))
    def cell(x, y):
        if (x, y) == L.mouth: return 0, 0
        if (x, y) in s and (x, y) not in L.sea: return 0, 3
        if (x, y) in L.sea and (x, y) not in L.solid: return 0, 1
        return 1, 0
    return [[cell(x, y) for x in range(W)] for y in range(H)], s


if __name__ == '__main__':
    L = cove(); g = ground(L); c, s = cells(L, g); print('warn', L.warn[:6], 'mouth', L.mouth, (L.mouth[0], L.mouth[1] + 1) in s, len(s)); r = Room(CAVE, SKIN['brown'], 9); r.scatter = 1; e = r.mat(*r.one('e')); ids, col = r.cells(); q = r.reach(col, e)
    print('cave', r.w, r.h, 'exit', e, 'choi', r.one('C'), r.one('C') in q, [p in q for p in r.find('o')], len(q), 'of', sum(not v[0] and v[1] != 1 for k in col for v in k))
    if '--install' in sys.argv:
        write_map('QuietCove', g, c, [0x170 | 1 << 10] * 4); write_map('QuietCove_SeaCave', ids, col, [SKIN['brown']['floor'] | 1 << 10] * 4)
    else: draw(g).save(sys.argv[1] + '/cove.png'); picture(Tiles('cave'), ids).save(sys.argv[1] + '/seacave.png')
