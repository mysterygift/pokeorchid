"""The handholds the player climbs by, and the numbers of the metatile behaviours. Shared by the outdoor tileset and the caves."""
import os, re
from tk import ROOT

# handholds for climbing: ledges worn into the rock, left and right by turns, each with a hollow over it, a lit lip and its own shade. Slots of a cave ramp, 1 light to 7 dark.
# The first pass (bright specks) read as litter and the second (ledges right across) as stairs
HOLDS = """
.77777..........
7222225.........
5333346..77777..
.56666..7222225.
........5333346.
..77777..56666..
.7222225........
.5333346........
..56666.77777...
.......7222225..
.......5333346..
.77777..56666...
7222225.........
5333346..77777..
.56666..7222225.
........5333346.
""".strip('\n').split('\n')


def behaviours():
    """the numbers of the behaviours, from the compiler's own list"""
    t = open(os.path.join(ROOT, 'include', 'constants', 'metatile_behaviors.h')).read(); b = t[t.index('enum'):]; b = b[b.index('{') + 1:b.index('}')]; n = 0; o = {}
    for q in re.sub(r'//[^\n]*|/\*.*?\*/', '', b, flags=re.S).split(','):
        q = q.strip()
        if not q: continue
        if '=' in q: q, v = q.split('='); n = int(v.strip(), 0); q = q.strip()
        o[q] = n; n += 1
    return o
MB = behaviours(); MB_ROCK_CLIMB = MB['MB_ROCK_CLIMB']
assert (MB['MB_CAVE'], MB['MB_NON_ANIMATED_DOOR'], MB['MB_SOUTH_ARROW_WARP']) == (8, 0x60, 0x65)
