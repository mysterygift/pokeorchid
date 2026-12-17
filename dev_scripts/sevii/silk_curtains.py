"""Lucy's Gym, the Silk Curtains (S5): the Battle Pike's own curtains, floor and pillars, in undyed silk and green, and the Gym's four rooms.

Every piece is Emerald's, recoloured, so there's nothing here to redraw in perspective. The curtains come in three states, 0x20 metatiles apart: drawn back,
half way and shut (src/sevii_gyms.c: SeviiSilkCurtains_Draw).
usage: .venv/bin/python -B dev_scripts/sevii/silk_curtains.py [shot.png]
"""
import sys
import kit as K

WALL = 0x400
FLOOR, EDGE, SHADE, CORNER = 0x32C1, 0x32C3, 0x32DA, 0x32D9           # plain, under the left wall, under something, both
LAMP, FOOT = 0x331B, 0x62D                                            # a silver pillar: its lamp (you can walk behind it) and its foot
GOLD, GOLD_FOOT = (0x3235, 0x3234), (0x63D, 0x63C)                    # the same in gold: by the curtains, and out on the floor
SWAG = (0x6A0, 0x6A8, 0x6B0)                                          # three rows of hanging silk, the same every eight squares
ROPE = {0: 0x6B8, 1: 0x6B9, 2: 0x6BE, 3: 0x6BE, 4: 0x6BE, 5: 0x6BD, 6: 0x6BE, 7: 0x6BF}                                          # and the rope along the bottom
OPEN, SHUT = 0x201, 0x241                                             # a doorway, three squares by four
RUG = ((0x32E3, 0x32E4, 0x32E5), (0x32DE, 0x32FC, 0x32DF), (0x32E6, 0x32E8, 0x32E7))                                             # top, middle and bottom
MAT = (0x32D6, 0x32D7)                                                # the way out
TINTS = {6: {1: 0x6A5A41, 6: 0xFFFFF6, 7: 0xF6EECD, 8: 0xD5C59C, 9: 0xD5EEDE, 10: 0xACD5B4, 11: 0x7BB48B, 12: 0x528B6A, 15: 0x394A41}, 7: {1: 0x8B7B52, 7: 0xF6EECD, 8: 0xE6D5A4}}


def tileset():
    t = K.Set('battle_pike', 'silk_curtains')
    for p, new in TINTS.items(): t.palette(p, [(new[i] >> 16, new[i] >> 8 & 255, new[i] & 255) if i in new else c for i, c in enumerate(t.pals[p])])
    t.save(); K.tileset('SilkCurtains', 'silk_curtains', note="Lucy's Gym on Six Island: the Battle Pike's tiles in other colours (dev_scripts/sevii/silk_curtains.py)"); return t


def room(w, h, doors, first=1, gold=(), pillars=(), rugs=2):
    """doors: the middle squares of its doorways, all shut. first: where the swags start, so that one's gathered over each doorway"""
    g = [[FLOOR] * w for _ in range(h)]
    for x in range(w):
        k = (x + first) % 8
        for y in range(3): g[y][x] = SWAG[y] + k
        g[3][x] = ROPE[k]; g[4][x] = SHADE
        if 2 <= k <= 4:
            for y in range(4): g[y][x] = SHUT + 8 * y + k - 2 | WALL
    for y in range(5, h): g[y][0] = EDGE
    g[4][0] = CORNER
    for d in doors:
        for y in range(4):
            for x in range(3): g[y][d - 1 + x] = SHUT + 8 * y + x | WALL
        for y in range(rugs):
            for x in range(3): g[4 + y][d - 1 + x] = RUG[0 if not y else 2 if y == rugs - 1 else 1][x]
    for x, y in pillars:
        top = 0x36DB if y == 4 else LAMP
        if x in gold: g[y - 1][x], g[y][x] = GOLD[y > 4], GOLD_FOOT[y > 4]
        else: g[y - 1][x], g[y][x] = top, 0x6DC if y == 4 and doors else FOOT
        if y + 1 < h and g[y + 1][x] in (FLOOR, EDGE): g[y + 1][x] = SHADE if x else CORNER
    return g


def mat(g, x): g[-1][x:x + 2] = MAT


DOORS = (2, 6, 10)


def front():
    g = room(13, 15, DOORS, pillars=[(x, 4) for x in (0, 4, 8, 12)] + [(3, 12), (9, 12)]); mat(g, 6); return g


def hall():
    g = room(13, 11, DOORS, pillars=[(x, 4) for x in (0, 4, 8, 12)] + [(3, 10), (8, 10)]); mat(g, 5); return g


def behind():
    g = room(9, 11, (4,), first=7, pillars=[(2, 4), (6, 4), (2, 7), (6, 7)], rugs=5); mat(g, 4); return g


def stage():
    g = room(11, 13, (), first=6, pillars=[(3, 4), (7, 4), (2, 9), (8, 9)], gold=(2, 3, 7, 8)); mat(g, 5)
    for y in range(5): g[4 + y][4:7] = RUG[0 if not y else 2 if y == 4 else 1]                                                  # Lucy's own rug, the length of a battle
    return g


ROOMS = {'SixIsland_Gym': front, 'SixIsland_Gym_Hall': hall, 'SixIsland_Gym_BehindCurtain': behind, 'SixIsland_Gym_Stage': stage}

if __name__ == '__main__':
    t = tileset(); shots = []
    for n, f in ROOMS.items():
        g = f(); c = [v for r in g for v in r]; K.layout(n, c, len(g[0]), 'gTileset_Building', 'gTileset_SilkCurtains'); shots.append(t.draw(c, len(g[0]), 3))
    if len(sys.argv) > 1:
        im = K.Image.new('RGB', (sum(s.width + 12 for s in shots), max(s.height for s in shots))); x = 0
        for s in shots: im.paste(s, (x, 0)); x += s.width + 12
        im.save(sys.argv[1])
