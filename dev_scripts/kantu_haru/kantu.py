"""Kantu Falls, the lake's east side: the blocked-out islets and bridges given banks, a ledge, grass and trees, and a wood that
thickens to the east edge, with a second way through it into Route 304.
Nothing is touched in x 41-57, y 40-60, where the water plant's seven stages have their own layouts (only the river's banks).
usage: ../../.venv/bin/python -B kantu.py
"""
from lib import *
SITE = (41, 40, 57, 60)


def build():
    d, l, g, sol = load('KantuFalls'); m = Map(g, sol)
    m.bridge = {0x318, 0x319, 0x31A, 0x321, 0x324, 0x325, 0x32D, 0x3A8, 0x3B0}
    T = lambda *c: [m.put(x, y, TALL, 0) for x, y in c if m.g[y][x] == G]
    R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
    # the sand path runs on, between the two grass patches, to the first bridge
    sand = {(x, y) for y in range(60, 84) for x in range(65) if g[y][x] in range(0x118, 0x12B) and g[y][x] & 15 in (0, 1, 2, 8, 9, 10)}
    new = set(R(28, 78, 32, 79)) | set(R(31, 75, 32, 79)) | set(R(31, 75, 38, 76))
    for c in new: m.put(*c, G, 0)
    m.patch([c for c in sand | new], 'sand')
    # the south edge is closed with trees; the four squares of water on row 82 become bank for them
    for x in range(42, 46): m.put(x, 82, G, 0)
    m.put(54, 64, WATER, 0)                       # keeps the channel two wide
    m.tree(*[(x, 82) for x in range(33, 65, 2)])
    # the south-east shore: surf only
    m.tree((53, 80), (55, 80), (59, 80), (61, 80))
    T(*R(56, 78, 60, 79), *R(57, 77, 59, 77))
    # islet A
    T((46, 76), (47, 76), (46, 77), (47, 77), (48, 77))
    # islet B: straight on by the left bridge, or through the grass to the right one
    m.tree((43, 69))
    T(*R(48, 67, 50, 69), (47, 68), (47, 69))
    # islet C: the right bridge comes up behind a ledge; hop west off it to the path
    m.side(47, 61, 64, 'W'); T(*R(48, 62, 49, 62), *R(49, 63, 51, 63), *R(50, 64, 52, 64))
    m.tree((43, 62))
    # the wood, thickening east; a gap on rows 47-49 leads into Route 304's hollow
    m.tree((63, 43), (63, 45), (61, 43), (61, 45), (59, 44))
    m.tree(*[(63, y) for y in range(50, 66, 2)], *[(61, y) for y in range(50, 64, 2)], (59, 51), (59, 53), (59, 59), (57, 61), (59, 61), (59, 55), (55, 62))
    T(*R(60, 47, 64, 49), (59, 48), (59, 49), *R(58, 57, 60, 58), (58, 59), (59, 57))
    m.grow()
    m.banks(4, 50, 64, 83, skip={(21, 69)})
    m.small(57, 52); m.small(40, 53); m.small(37, 55)
    m.bush((58, 43), (60, 42), (58, 50), (56, 60), (39, 51), (50, 77), (47, 70), (36, 74), (57, 80), (41, 61))
    m.flowers((59, 42), (57, 50), (38, 54), (38, 53), (48, 75), (45, 70), (38, 61), (39, 60), (34, 74), (30, 76), (57, 64))
    for x, y, v in ((49, 76, 0x317), (46, 71, 0x31E), (58, 55, 0x31F), (56, 64, 0x317), (58, 63, 0x31E)): m.one(x, y, v)
    return m


HARU = (39, 62); TRIGGERS = [(41, y) for y in range(60, 65)] + [(37, 60)]
PEOPLE = [('fisherman', 48, 78, 'S', 'opt'), ('camper', 50, 67, 'W', 'opt'), ('picnicker', 52, 64, 'W', 'opt'), ('bug_catcher', 60, 57, 'N', 'opt')]
BALLS = [(47, 79), (48, 63), (58, 59), (58, 80)]

if __name__ == '__main__':
    m = build(); print(m.check())
    im = draw(m.g, 'gTileset_TosaReserveShrines')
    kit.ruler(im, m.W, m.H).crop((22 + 22 * 16, 40 * 16, 22 + 65 * 16, 14 + 84 * 16)).save('/private/tmp/claude-501/s/487875683413/scratchpad/k.png')
