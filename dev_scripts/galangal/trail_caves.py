"""Challenger's Trail, the three caves, in gTileset_Cave's shapes (dev_scripts/tiksi/mock_dungeon.py draws them).

1F  from Challenger Gate to the foot of the cliff: a bridge, a corridor by a pool, the long way round; a Strength boulder hides a side room.
2F  inside the mountain, from the cliff's L3 to its L4: two galleries, each a step higher; Rock Smash rocks hide two side rooms.
3F  from the top of the cliff (L7) to Victory Village: the longest, two levels winding round a chasm-like pit of water.
'#' rock, '.' floor, '+' raised floor, 's' steps up, '~' water, 'R' boulder, 'r' smashable rock, 'e' way out.
usage: .venv/bin/python -B dev_scripts/galangal/trail_caves.py
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kit import *  # noqa
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'tiksi'))


class Room:
    def __init__(s, w, h): s.w, s.h = w, h; s.g = [['#'] * w for _ in range(h)]; s.pins = []
    def put(s, c, x0, y0, x1=None, y1=None):
        for y in range(y0, (y1 if y1 is not None else y0) + 1):
            for x in range(x0, (x1 if x1 is not None else x0) + 1): s.g[y][x] = c
        return s
    def rows(s): return [''.join(r) for r in s.g]


# In gTileset_Cave a raised floor's north edge blocks the way north (MB_IMPASSABLE_NORTH) and its other edges are drops: raised
# ground is entered and left only by steps from the floor south of it, set in the rock row under its face. So the way north is always low corridors, and raised
# floors are bridges (up one flight, over a rock wall, down another) or galleries with a find and nothing behind them.

def floor1():
    """from Challenger Gate (south-west) to the cliff foot (north-east): over a bridge, up a corridor by a pool, west along a
    hall under a gallery, up the west side and back east along the top. A Strength boulder hides a side room"""
    r = Room(48, 44); P = r.put
    P('.', 3, 31, 11, 41); P('e', 6, 42)                        # in from Challenger Gate
    P('+', 3, 24, 24, 29); P('s', 7, 30); P('s', 20, 30)        # the bridge, over the rock between the first two rooms
    P('.', 15, 31, 27, 41); P('.', 15, 37, 33, 41)              # the second room, and the corridor east out of it
    P('.', 30, 16, 33, 41)                                      # up the corridor by the pool
    P('.', 34, 18, 45, 36); P('~', 36, 20, 44, 34)              # the pool and its shore
    P('.', 8, 11, 33, 15)                                       # west along the hall
    P('+', 12, 7, 33, 9); P('s', 20, 10)                        # the gallery over the hall: a find and nothing behind it
    P('.', 3, 12, 6, 20); P('.', 7, 14); P('R', 7, 14)          # side room west, behind a boulder
    P('.', 8, 3, 11, 10)                                        # up the west side
    P('.', 8, 3, 45, 6); P('e', 41, 2)                          # back east along the top, out to the cliff foot
    r.pins = [(17, 39, 't', 'Hiker, Lv 49'), (16, 26, 't', 'Ace Trainer, Lv 50 (on the bridge)'), (26, 13, 't', 'Black Belt, Lv 50'),
              (4, 19, 'o', 'Full Heal (behind the boulder)'), (30, 8, 'o', 'Max Repel (the gallery)'), (45, 35, 'i', 'Ultra Ball (hidden, the pool)')]
    return r


def floor2():
    """from the cliff's L3 (south-west) to its L4 (north). A bridge, a corridor, a gallery, the hall west and the top corridor east;
    Rock Smash rocks hide two side rooms"""
    r = Room(46, 40); P = r.put
    P('.', 3, 30, 10, 37); P('e', 6, 38)                        # in from the cliff
    P('+', 3, 23, 20, 28); P('s', 6, 29); P('s', 17, 29)        # the bridge
    P('.', 14, 30, 34, 37); P('.', 22, 29, 30, 29)              # the corridor east
    P('.', 35, 34, 41, 35); P('r', 35, 34); P('r', 35, 35); P('.', 39, 26, 42, 33)   # a nook past two rocks
    P('+', 21, 18, 30, 27); P('s', 26, 28)                      # a gallery off the corridor
    P('.', 31, 14, 34, 29)                                      # up the corridor beside it
    P('.', 35, 19, 37, 19); P('r', 36, 19); P('.', 38, 15, 43, 23)   # a side room past a rock
    P('.', 8, 11, 34, 13)                                       # the hall west
    P('+', 8, 5, 30, 9); P('s', 12, 10)                         # a gallery over the hall
    P('.', 4, 2, 7, 13)                                         # up the west side
    P('.', 4, 2, 37, 4); P('e', 34, 1)                          # the top corridor east, out to L4
    r.pins = [(16, 35, 't', 'Ace Trainer, Lv 51'), (28, 24, 't', 'Expert, Lv 52 (the gallery)'), (20, 12, 't', 'Psychic, Lv 52'),
              (41, 19, 'o', 'PP Up (the side room)'), (10, 7, 'o', 'Full Restore (the gallery)'), (40, 27, 'i', 'Max Elixir (hidden, past the rocks)')]
    return r


def floor3():
    """from the top of the cliff (L7, south) to Victory Village (north-east): round the pit, up the west side, along the top to the
    last hall. A gallery above the pit's east shore holds a find"""
    r = Room(46, 40); P = r.put
    P('.', 8, 30, 14, 37); P('e', 11, 38)                       # in from the top of the cliff
    P('.', 4, 22, 33, 31); P('~', 14, 24, 31, 29)                # the pit and its shores
    P('.', 4, 6, 7, 21)                                         # up the west side
    P('.', 4, 3, 26, 5)                                         # along the top
    P('.', 27, 2, 41, 9); P('e', 39, 1)                         # the last hall and the way out
    P('.', 32, 23, 40, 24); P('+', 34, 11, 40, 21); P('s', 37, 22)   # the east gallery, up from the pit's east shore
    r.pins = [(10, 30, 't', 'Dragon Tamer, Lv 53'), (6, 14, 't', 'Ace Trainer, Lv 54'), (32, 5, 't', 'Expert, Lv 55'),
              (25, 4, 'o', 'Max Revive'), (37, 13, 'o', 'Rare Candy (the east gallery)'), (20, 31, 'i', 'Full Restore (hidden)')]
    return r


def draw(room):
    import mock_dungeon as md
    from tk import Tiles
    md.ROOM = room.rows(); md.W, md.H = room.w, room.h; md.HT = md.heights()
    for y in range(room.h):                # a boulder or rock stands at the height of the floor it is on
        for x in range(room.w):
            if room.g[y][x] in 'Rr' and any(room.g[b][a] in '+s' for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)) if 0 <= a < room.w and 0 <= b < room.h):
                md.HT[y][x] = 1
    if not hasattr(md, '_cell'): md._cell = md.cell
    def cell(x, y):                      # raised floor wears the floor's texture, so it reads apart from solid rock
        m = md._cell(x, y)
        if m == 0x211 and md.ch(x, y) in '+sRr': return 0x201 if (x * 7 + y * 13) % 5 < 2 else 0x207
        return m
    md.cell = cell
    cave = Tiles('cave'); im = md.draw(cave, cave)
    # the pool: 0x27B's colours come from a palette the mockup can't see, so show General's water in its place
    wat = Tiles('tosa_port').img(0x170)
    for y in range(room.h):
        for x in range(room.w):
            if md.cell(x, y) == 0x27B: im.paste(wat, (x * 16, y * 16))
    return im


COLS = {'t': (210, 60, 60), 'o': (230, 160, 20), 'i': (150, 90, 210)}

if __name__ == '__main__':
    for n, f in (('1F', floor1), ('2F', floor2), ('3F', floor3)):
        r = f(); im = draw(r)
        marks(im, [(x, y, str(i + 1), COLS[k]) for i, (x, y, k, _) in enumerate(r.pins)])
        im.save(os.path.join(OUT, 'trail_%s_test.png' % n))
