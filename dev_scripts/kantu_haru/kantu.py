"""Kantu Falls, the lake's east side: the blocked-out islets and bridges given banks, a ledge, grass and trees, and a wood that
thickens to the east edge, with a second way through it into Route 304.
27 December, second pass: the two northern islets stand one row further south, so the river above Haru is three wide (its
narrowest was one and a half), and the southern trees stand on a full strip of bank, so all of them are whole.
In x 41-57, y 40-60 the water plant's seven stages have their own layouts: nothing is put there but the river's banks.
usage: python -B kantu.py
"""
from lib import *
LAND = {'C': {61: (37, 43), 62: (37, 47), 63: (37, 49), 64: (37, 51), 65: (41, 52)},
        'B': {68: (45, 50), 69: (43, 50), 70: (42, 50), 71: (42, 47), 72: (43, 47)},
        'A': {75: (44, 48), 76: (44, 49), 77: (45, 50), 78: (46, 50)}}
BRIDGES = {(37, 58): 0x325, (37, 59): 0x3B0, (37, 60): 0x32D, (45, 66): 0x3A8, (45, 67): 0x32D, (49, 66): 0x325, (49, 67): 0x32D, (45, 73): 0x325, (45, 74): 0x32D}
LOGS = {0x318, 0x319, 0x31A, 0x321, 0x324, 0x325, 0x32D, 0x3A8, 0x3B0}
S = 'props'
HARU = (39, 63); TRIGGERS = [(41, y) for y in range(61, 66)] + [(37, 61)]
PEOPLE = [('fisherman', 49, 77, 'S', 'opt'), ('camper', 50, 68, 'W', 'opt'), ('picnicker', 52, 65, 'W', 'opt'), ('bug_catcher', 60, 57, 'N', 'opt')]
BALLS = [(47, 78), (48, 64), (58, 59), (57, 78)]


def build(layout='KantuFalls'):
    _, l, g, sol = load(layout); m = Map(g, sol); m.bridge = LOGS
    T = lambda *c: [m.put(x, y, TALL, 0) for x, y in c if m.g[y][x] == G]
    R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
    # the islets and bridges, south of the river
    for y in range(60, 81):
        for x in range(37, 53):
            if y < 62 and x > 43 or y >= 79 and g[y][x] != G or g[y][x] in range(0x150, 0x15A) or (y, x) in ((75, 37), (75, 38), (76, 37), (76, 38)): continue
            if y == 75 and x <= 43: continue                 # the first bridge
            if y >= 77 and x <= 41: continue                 # the start's own shore
            m.put(x, y, WATER, 0)
    for rows in LAND.values():
        for y, (a, b) in rows.items():
            for x in range(a, b + 1): m.put(x, y, G, 0)
    for (x, y), v in BRIDGES.items(): m.put(x, y, v, 0)
    # the south edge: one strip of bank, then whole trees
    for x in range(42, 51): m.put(x, 81, G, 0)
    for x in range(42, 46): m.put(x, 82, G, 0)
    m.put(64, 81, G, 0)
    # the sand path runs on, between the two grass patches, to the first bridge
    sand = {(x, y) for y in range(60, 84) for x in range(65) if g[y][x] in range(0x118, 0x12B) and g[y][x] & 15 in (0, 1, 2, 8, 9, 10)}
    new = set(R(28, 78, 32, 79)) | set(R(31, 75, 32, 79)) | set(R(31, 75, 38, 76))
    for c in new: m.put(*c, G, 0)
    m.patch([c for c in sand | new], 'sand')
    m.tree(*[(x, 82) for x in range(33, 65, 2)])
    m.tree((53, 80), (55, 80), (57, 80), (59, 80))
    T(*R(56, 78, 60, 79), *R(57, 77, 59, 77))
    T((46, 76), (47, 76), (46, 77), (47, 77), (48, 77))      # islet A
    m.tree((43, 70)); T(*R(48, 68, 50, 70), (47, 69), (47, 70))      # islet B: by the left bridge, or through grass to the right one
    m.side(47, 62, 65, 'W'); T(*R(48, 63, 49, 63), *R(49, 64, 51, 64), *R(50, 65, 52, 65)); m.tree((43, 63))     # islet C
    # the wood, thickening east; a gap on rows 47-49 leads into Route 304's hollow
    m.tree((63, 43), (63, 45), (61, 43), (61, 45), (59, 44))
    m.tree(*[(63, y) for y in range(50, 66, 2)], *[(61, y) for y in range(50, 64, 2)], (59, 51), (59, 53), (59, 59), (57, 61), (59, 61), (59, 55), (55, 62))
    T(*R(60, 47, 64, 49), (59, 48), (59, 49), *R(58, 57, 60, 58), (58, 59), (59, 57))
    m.grow()
    m.banks(4, 50, 64, 82, skip={(21, 69)})
    m.small(57, 52); m.small(40, 53); m.small(37, 55)
    m.bush((58, 43), (60, 42), (58, 50), (56, 60), (39, 51), (50, 76 + 2), (47, 71), (36, 74), (41, 62), (58, 55))
    m.flowers((59, 42), (57, 50), (38, 54), (38, 53), (48, 75), (45, 71), (38, 62), (39, 61), (34, 74), (30, 76), (57, 64))
    m.bush((49, 76), (46, 72), (56, 64), (58, 63))         # General's pieces only: the stages' own tilesets have no stumps
    return m


if __name__ == '__main__':
    m = build(); print(m.check())
    im = draw(m.g, 'gTileset_TosaReserveShrines')
    kit.ruler(im, m.W, m.H).crop((22 + 22 * 16, 40 * 16, 22 + 65 * 16, 14 + 84 * 16)).save('/private/tmp/claude-501/s/487875683413/scratchpad/k.png')
