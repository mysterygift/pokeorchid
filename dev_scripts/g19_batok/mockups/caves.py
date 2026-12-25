"""G19 mockups: Mt. Batok's cave floors, the five that exist (re-laid at their own sizes, every warp on its old square) and the three
new ones. All in gTileset_General + gTileset_Cave's brown rock, so no new tiles.

usage: .venv/bin/python -B dev_scripts/g19_batok/mockups/caves.py [name ...]      writes <name>.png beside this file
"""
import sys
from common import *
from grid import Grid

H_ = 'people/hiker'; C_ = 'people/camper'; P_ = 'people/picnicker'; B_ = 'people/black_belt'; E_ = 'people/expert_m'
F_ = 'people/expert_f'; Y_ = 'people/psychic_m'; G_ = 'people/cooltrainer_f'


# ------------------------------------------------------------------------------------------------ the west side (before any Badge)
def west_1f():
    """Route 302 (6,30) to 2F (32,11). The long way round on foot; Surf crosses the lake straight to the ladder."""
    g = Grid(44, 32)
    g.room(2, 21, 13, 30, cut=2)                 # entrance hall
    g.fill(5, 30, 7, 30)
    g.fill(6, 12, 9, 21)                         # up the west side
    g.room(2, 3, 16, 12, cut=2)                  # the north-west room
    g.fill(15, 4, 38, 7, ',')                    # the north gallery
    g.fill(35, 7, 38, 11)
    g.room(26, 11, 41, 14, cut=1)                # the ladder room
    g.blob(23, 20, 8, 4.4, '~')                  # the lake
    g.fill(27, 14, 29, 16, '~')                  # its channel up to the ladder room
    g.room(13, 23, 17, 27, cut=0)                # the lake's west shore, off the entrance hall
    g.blob(23, 20, 8, 4.4, '~', only='.')
    g.blob(22, 20, 2, 1, '.')                    # the islet
    g.room(33, 17, 41, 25, cut=2)                # the grotto, by Surf
    g.fill(31, 19, 33, 22, '~')
    g.fill(35, 26, 38, 26, 'v')                  # ...and the ledge out of it, on foot
    g.room(15, 27, 40, 29, cut=0)                # the bottom corridor back to the entrance hall
    g.fill(13, 28, 15, 29)
    g.fill(6, 7, 10, 9, '+'); g.fill(6, 10, 10, 10, '+'); g.fill(7, 10, 8, 10, 's')   # a shelf in the north-west room
    for c, (x, y) in (('U', (32, 11)), ('X', (6, 30)), ('o', (22, 20)), ('o', (39, 19)), ('o', (8, 8)), ('i', (3, 6)), ('o', (39, 28)),
                      ('t', (12, 6)), ('t', (28, 5)), ('t', (24, 28)), ('n', (9, 25)), ('P', (6, 28))):
        g.put(x, y, c)
    people = {(12, 6): H_, (28, 5): C_, (24, 28): P_, (9, 25): H_}
    return Cave('MtBatok_1F', g.text(), (44, 32), 3, people)


def west_2f():
    """1F (29,11) to 3F (10,20). A stream falls into a pool: Surf to the islet, Waterfall to the alcove, which drops back on foot."""
    g = Grid(40, 32)
    g.room(22, 8, 37, 15, cut=2)                 # arrival room
    g.fill(33, 15, 36, 21)                       # down the east side
    g.room(17, 21, 38, 29, cut=2)                # the south hall
    g.fill(22, 23, 30, 26, '+'); g.fill(25, 26, 26, 26, 's')      # a shelf in it
    g.fill(13, 24, 18, 26)                       # west
    g.room(3, 20, 15, 29, cut=2)                 # the west room (ladder up at its north wall)
    g.fill(10, 19, 10, 19, '#')
    g.fill(13, 15, 15, 20)                       # up to the pool's shore
    g.room(3, 11, 16, 17, cut=1)                 # the pool room
    g.blob(9, 13.5, 4.6, 2.6, '~')
    g.room(4, 3, 15, 7, cut=1)                   # the alcove up the falls
    g.blob(9, 5, 2.5, 1.2, '~')
    for x in (8, 9, 10):
        g.put(x, 9, 'F'); g.put(x, 10, 'F')
    g.fill(8, 7, 10, 8, '~'); g.fill(8, 11, 10, 11, '~')
    g.fill(15, 4, 25, 5)                         # the alcove's way out, a ledge into the arrival room
    g.fill(24, 6, 25, 6); g.fill(24, 7, 25, 7, 'v')
    g.fill(9, 13, 10, 14, '.')                  # an islet in the pool
    for c, (x, y) in (('H', (29, 11)), ('U', (10, 20)), ('o', (9, 13)), ('o', (5, 4)), ('o', (36, 28)), ('i', (19, 22)),
                      ('o', (27, 24)), ('t', (26, 12)), ('t', (24, 24)), ('t', (34, 18)), ('t', (6, 25)), ('P', (29, 13))):
        g.put(x, y, c)
    people = {(26, 12): C_, (24, 24): B_, (34, 18): H_, (6, 25): P_}
    return Cave('MtBatok_2F', g.text(), (40, 32), 4, people)


def west_3f():
    """2F (9,10) to Faber Town (29,26). Round the lake on foot, a ledge down to the way out; Surf cuts straight across."""
    g = Grid(36, 28)
    g.room(3, 6, 16, 13, cut=2)                  # arrival room
    g.fill(16, 7, 27, 9, ',')                    # east
    g.room(25, 3, 34, 11, cut=2)                 # the north-east room
    g.fill(29, 11, 32, 17)
    g.fill(28, 17, 34, 19, '+'); g.fill(30, 19, 32, 19, 'v'); g.fill(28, 19, 29, 19, 's')    # a shelf: hop down, or take the steps
    g.room(18, 20, 34, 26, cut=2)                # the way-out hall
    g.fill(28, 26, 30, 26)
    g.room(2, 16, 11, 25, cut=2)                 # the south-west room, a dead end with an item
    g.fill(6, 13, 8, 16)
    g.blob(16, 19, 6, 3.4, '~')                  # the lake, between the arrival room and the way out
    g.fill(10, 18, 12, 21, '~'); g.fill(20, 20, 23, 22, '~')
    g.blob(15, 18, 1, .6, '.')
    for c, (x, y) in (('H', (9, 10)), ('X', (29, 26)), ('o', (3, 23)), ('o', (15, 18)), ('i', (33, 4)), ('o', (21, 8)),
                      ('t', (30, 6)), ('t', (24, 23)), ('t', (6, 20)), ('P', (9, 12))):
        g.put(x, y, c)
    people = {(30, 6): H_, (24, 23): B_, (6, 20): C_}
    return Cave('MtBatok_3F', g.text(), (36, 28), 5, people)


# ------------------------------------------------------------------------------------------------ the east side (fifth Badge)
def east_1f():
    """Route 307 (33,30) to East 2F (12,11). The rock Pokemon (G2) at the door and the Strength hiker (21,13) stay where they are.
    No boulder stands between the door, the hiker and the ladder. Boulders close the south-west, which the river also reaches by Surf."""
    g = Grid(40, 32)
    g.room(25, 21, 38, 30, cut=2)                # entrance hall from Route 307
    g.fill(32, 30, 34, 30)
    g.fill(28, 15, 31, 21)
    g.room(16, 10, 31, 16, cut=2)                # the hiker's room
    g.fill(19, 12, 24, 14, '+'); g.fill(19, 14, 20, 14, 's')
    g.fill(13, 12, 16, 15)
    g.room(3, 11, 14, 18, cut=2)                 # the ladder room
    g.fill(12, 10, 12, 10, '#')
    g.fill(7, 18, 8, 21)                         # boulders close the way south
    g.room(3, 21, 14, 29, cut=2)                 # the south-west room
    g.fill(10, 24, 26, 26, '~')                  # an underground river from the south-west room to the entrance hall
    g.blob(7, 26, 3, 2, '~')
    g.room(16, 2, 26, 7, cut=1)                  # a boulder room north of the hiker
    g.fill(23, 7, 24, 10)
    g.fill(29, 4, 35, 8, '+'); g.fill(26, 5, 29, 6); g.fill(32, 8, 33, 8, 's'); g.fill(32, 9, 33, 10)
    for c, (x, y) in (('U', (12, 11)), ('X', (33, 30)), ('k', (21, 13)), ('g', (32, 29)), ('g', (33, 29)), ('g', (34, 29)),
                      ('b', (7, 19)), ('b', (8, 20)), ('b', (23, 8)), ('b', (24, 9)), ('o', (4, 28)), ('o', (18, 3)), ('i', (34, 5)),
                      ('o', (6, 23)), ('t', (36, 24)), ('t', (6, 15)), ('t', (12, 22)), ('t', (21, 4)), ('P', (30, 28))):
        g.put(x, y, c)
    people = {(36, 24): H_, (6, 15): E_, (12, 22): F_, (21, 4): B_}
    return Cave('MtBatok_East_1F', g.text(), (40, 32), 6, people)


def east_2f():
    """Faber Town (6,28) to East 1F (28,11), and (new) up to East 3F (35,3) past two Strength boulders. A pool with a fall."""
    g = Grid(40, 30)
    g.room(2, 20, 14, 28, cut=2)                 # entrance hall from Faber Town
    g.fill(5, 28, 7, 28)
    g.fill(14, 22, 25, 24, ',')
    g.room(22, 17, 37, 25, cut=2)                # the middle hall
    g.fill(28, 15, 31, 17)
    g.room(21, 8, 37, 15, cut=2)                 # the room with the hole down to East 1F
    g.fill(33, 4, 34, 8)                         # boulders close the way up
    g.room(29, 2, 38, 5, cut=1)
    g.room(3, 9, 18, 17, cut=2)                  # the pool room, off the entrance hall
    g.fill(8, 17, 10, 20)
    g.blob(11, 12, 5, 2.4, '~')
    g.room(5, 2, 17, 6, cut=1)                   # the alcove up the falls
    for x in (10, 11, 12):
        g.put(x, 7, 'F'); g.put(x, 8, 'F')
    g.fill(10, 5, 12, 6, '~'); g.fill(10, 9, 12, 10, '~')
    g.fill(17, 3, 24, 4); g.fill(23, 5, 24, 6); g.fill(23, 7, 24, 7, 'v')     # out of the alcove on foot, into the hole room
    for c, (x, y) in (('X', (6, 28)), ('g', (5, 27)), ('g', (6, 27)), ('g', (7, 27)), ('H', (28, 11)), ('U', (35, 3)),
                      ('b', (33, 6)), ('b', (34, 7)), ('o', (6, 3)), ('o', (15, 13)), ('o', (36, 23)), ('i', (24, 9)),
                      ('t', (12, 22)), ('t', (30, 20)), ('t', (33, 12)), ('P', (30, 13))):
        g.put(x, y, c)
    people = {(12, 22): C_, (30, 20): B_, (33, 12): H_}
    return Cave('MtBatok_East_2F', g.text(), (40, 30), 7, people)


# ------------------------------------------------------------------------------------------------ new floors
def east_3f():
    """New. East 2F's ladder (34,26) to the Lower Face (8,9, a way out to the south). The long cave: on foot round the south of a lake that
    a spring feeds from the north. Surf cuts across; a boulder corridor and Waterfall reach the spring's far side and an alcove."""
    g = Grid(40, 30)
    g.room(28, 20, 38, 28, cut=2)                # arrival
    g.fill(13, 25, 28, 27, ',')                  # the south gallery, west
    g.fill(18, 24, 24, 24, '+'); g.fill(18, 23, 24, 23, '+')
    g.room(2, 13, 12, 28, cut=2)                 # the west hall
    g.fill(4, 17, 6, 20, '+'); g.fill(4, 21, 5, 21, 's')
    g.fill(10, 7, 12, 14)                        # up to the north-west room
    g.room(3, 2, 14, 9, cut=2)                   # the north-west room; the way out is a mat on its south wall
    g.fill(14, 6, 17, 8)
    g.room(16, 6, 29, 11, cut=1)                 # the spring room
    for x in (21, 22, 23):
        g.put(x, 4, 'F'); g.put(x, 5, 'F')
    g.fill(21, 2, 23, 3, '~'); g.fill(23, 2, 30, 3, '~')
    g.blob(22, 8, 3.2, 1.5, '~'); g.fill(21, 6, 23, 6, '~')
    g.fill(21, 9, 23, 16, '~')                   # the stream down to the lake
    g.blob(19, 18.5, 5, 2.4, '~')
    g.blob(17, 18.5, 1.2, .6, '.')
    g.room(30, 0, 36, 4, cut=1); g.fill(30, 0, 36, 0, '#')       # the alcove up the falls
    g.fill(28, 6, 33, 7); g.fill(31, 5, 32, 5, 'v')            # the spring's far side, out east and down to arrival
    g.fill(32, 7, 33, 19)
    for c, (x, y) in (('H', (34, 26)), ('X', (8, 9)), ('b', (32, 14)), ('b', (33, 12)), ('o', (17, 18)), ('o', (4, 3)), ('o', (35, 2)),
                      ('i', (27, 7)), ('o', (5, 18)), ('o', (37, 27)), ('t', (19, 23)), ('t', (12, 4)), ('t', (31, 24)), ('t', (7, 24)),
                      ('t', (17, 9)), ('P', (34, 24))):
        g.put(x, y, c)
    people = {(19, 23): E_, (12, 4): H_, (31, 24): F_, (7, 24): G_, (17, 9): C_}
    return Cave('MtBatok_East_3F', g.text(), (40, 30), 8, people)


def east_4f():
    """New. The Lower Face's high mouth (14,22) to the Upper Face (5,2). Shorter: up a stream on shelves and steps."""
    g = Grid(30, 24)
    g.room(9, 17, 21, 22, cut=2)
    g.fill(13, 22, 15, 22)
    g.fill(3, 13, 10, 18); g.room(2, 11, 11, 19, cut=2)
    g.fill(4, 8, 7, 11)
    g.room(3, 4, 14, 8, cut=1)
    g.fill(8, 5, 13, 7, '+'); g.fill(8, 8, 9, 8, 's')
    g.fill(14, 6, 19, 7)
    g.room(17, 2, 27, 11, cut=2)
    g.fill(3, 1, 8, 2); g.fill(7, 3, 8, 3)                         # the way out, a mat in a nook at the top
    g.fill(21, 11, 24, 15)
    g.room(18, 13, 27, 18, cut=1)
    g.fill(12, 9, 13, 16, '~'); g.blob(13, 12, 2.2, 1.6, '~')      # a stream down the middle into a pool
    for c, (x, y) in (('X', (14, 22)), ('X', (5, 2)), ('o', (26, 16)), ('o', (13, 12)), ('i', (3, 17)), ('t', (6, 6)), ('t', (24, 5)),
                      ('P', (14, 20))):
        g.put(x, y, c)
    people = {(6, 6): H_, (24, 5): C_}
    return Cave('MtBatok_East_4F', g.text(), (30, 24), 9, people)


def crevice():
    """New. Two short tunnels through the Upper Face's spurs, each in from the south and out to the south again, higher up."""
    g = Grid(28, 14)
    g.room(2, 7, 10, 12, cut=1); g.fill(4, 12, 6, 12)
    g.fill(8, 3, 10, 7); g.room(4, 2, 11, 5, cut=1)
    g.room(16, 7, 25, 12, cut=1); g.fill(19, 12, 21, 12)
    g.fill(16, 3, 18, 7); g.room(15, 2, 23, 5, cut=1)
    g.fill(23, 5, 24, 7, '+')
    for c, (x, y) in (('X', (5, 12)), ('X', (6, 5)), ('X', (20, 12)), ('X', (21, 5)), ('o', (24, 8)), ('i', (3, 8)), ('P', (5, 10))):
        g.put(x, y, c)
    return Cave('MtBatok_Crevice', g.text(), (28, 14), 10)


MAPS = dict(west_1f=west_1f, west_2f=west_2f, west_3f=west_3f, east_1f=east_1f, east_2f=east_2f, east_3f=east_3f, east_4f=east_4f,
            crevice=crevice)

if __name__ == '__main__':
    for n in sys.argv[1:] or MAPS:
        c = MAPS[n]()
        scaled(c.picture()).save(os.path.join(HERE, '_' + n + '.png'))
        print(n, len(c.unique_ids()), 'metatiles')


# ------------------------------------------------------------------------------------------------ checks
# the main way through each floor, warp to warp, and whether Strength is in hand there (the east side: yes, once you have met the hiker)
MAIN = dict(west_1f=[('X', 'U', False)], west_2f=[('H', 'U', False)], west_3f=[('H', 'X', False), ('X', 'H', False)],
            east_1f=[('X', 'k', False), ('X', 'U', False), ('U', 'X', False)], east_2f=[('X', 'H', False), ('H', 'U', True), ('U', 'H', True)],
            east_3f=[('H', 'X', True), ('X', 'H', True)], east_4f=[((14, 22), (5, 2), True), ((5, 2), (14, 22), True)], crevice=[((5, 12), (6, 5), False), ((20, 12), (21, 5), False)])


def ends(c, k):
    return k if isinstance(k, tuple) else c.marks[k][0]


def near(c, cell):
    """a talk-to target (the hiker) counts as reached from any square beside it"""
    x, y = cell
    return {(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1), cell}


def check(name):
    c = MAPS[name]()
    out = []
    for a, b, strength in MAIN[name]:
        A, B = ends(c, a), ends(c, b)
        got = c.reach(A, strength=strength)
        ok = bool(near(c, B) & got)
        out.append('%s->%s on foot%s: %s' % (a, b, ' with Strength' if strength else '', 'yes' if ok else 'NO'))
    start = ends(c, MAIN[name][0][0])
    foot = c.reach(start, strength=True)
    surf = c.reach(start, surf=True, strength=True)
    fall = c.reach(start, surf=True, waterfall=True, strength=True)
    land = lambda s: {p for p in s if c.at(*p) != '~' and p not in set(c.marks.get('F', []))}
    sx, fx = land(surf) - land(foot), land(fall) - land(surf)
    # never shut in: from every square you can stand on, walk (Surf allowed, as you got there with it) back to the start
    stuck = []
    for p in land(fall):
        back = c.reach(p, surf=True, strength=True)
        if start not in back:
            stuck.append(p)
    # an item counts as Surf-only (or Waterfall-only) when no square you can walk to touches it: picked up from the water, or from such land
    zone = lambda p: 'foot' if near(c, p) & land(foot) else 'surf' if near(c, p) & surf else 'fall' if near(c, p) & fall else 'none'
    its = [p for k in 'oi' for p in c.marks.get(k, [])]
    si, fi = [p for p in its if zone(p) == 'surf'], [p for p in its if zone(p) == 'fall']
    out.append('land by Surf only: %d squares (%d items); by Waterfall only: %d squares (%d items); shut in: %d' %
               (len(sx), len(si), len(fx), len(fi), len(stuck)))
    sx, fx = sx | set(si), fx | set(fi)
    return c, out, sx, fx, stuck


if __name__ == '__main__' and '--check' in sys.argv:
    pass
