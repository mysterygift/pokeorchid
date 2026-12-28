"""Route 311, east of the Damp Path (60 x 30): from the cave to Telok Town. Read only.

  1 the cave     the way out of the rock, on a shelf over the woods; steps down
  2 the brook    out of the cliff by a waterfall, and right across the map. A footbridge for the road, stepping stones of dry ground higher up
  3 the glade    a hidden loop through the south woods, long grass and flowers
  4 Telok's edge lawn, low hedges and the gatehouse
"""
from land import *
import tslib
W, H = 60, 30; TS = 'gTileset_TosaPort'


def build():
    m = Land(W, H, TS, 3112); m.exits = [(59, 14, 2)]
    m.ground([('cliff', 1, [(-9, -9), (34, -9), (33, 3), (27, 7), (20, 8), (13, 6), (12, 14), (8, 17), (-9, 17)]), ('upper', 2, [(-9, -9), (13, -9), (12, 4), (7, 8), (-9, 8)]), pad('upper', 2, 1, 2, 8, 8),
              pad('cliff', 1, 2, 9, 10, 17), pad('cliff', 1, 17, 0, 29, 7), ('knoll', 1, [(35, 18), (41, 17), (46, 20), (44, 25), (37, 26), (33, 22)]), pad('knoll', 1, 37, 20, 43, 25)])
    m.crag.cave(4, 8); door = next((x, y) for y in range(H) for x in range(W) if m.g[y][x] == 0x0A7); m.door = door
    a, b = m.steps(7, 18); c, d = m.steps(39, 26)
    f, foot = m.fall(22); m.water([(f + 1.5, foot, 2.4), (f + 2, 12, 2.6), (20, 17, 2.4), (21, 22, 3.6), (25, 25, 3)], (23, 23, 5, 3.4))
    m.open([(b[0], b[1] + 1, 3), (12, 20, 2.6), (16, 16, 2.4), (24, 16, 2), (30, 13, 3), (35, 10, 3), (41, 12, 3), (47, 14, 3), (53, 14, 3), (59, 14, 2)], [(16, 16, 2.4), (16, 11, 2.4), (20, 9, 1.6)], [(4, 11, 4), (7, 13, 3)], [(35, 10, 3), (37, 5, 3), (44, 4, 3), (50, 7, 2.4), (52, 12, 2.4)],
           [(12, 20, 2.6), (10, 25, 3), (17, 26, 2)], [(30, 13, 3), (30, 19, 2.6), (30, 25, 2.4), (36, 27, 1.6), (d[0], d[1] + 1, 2), (47, 26, 3), (51, 21, 2.6), (50, 15, 2.6)], [(39, 21, 4)], [(c[0], c[1], 2)])
    m.own = True; m.plank(19, 24, 15)                               # Tosa Port's deck
    m.trail([(door[0], door[1] + 1), (4, 12), a], [b, (12, 20), (16, 16), (19, 16)], [(24, 16), (29, 14), (34, 10), (41, 12), (47, 14), (57, 14)])
    m.trail([(16, 15), (16, 10), (19, 10)], [(35, 9), (37, 5), (44, 4), (50, 7), (52, 13)], [(30, 14), (30, 19), (30, 25), (36, 27), (46, 26), (51, 21), (50, 16)], kind='pale')
    m.solids((2, 13), (10, 14), (18, 13), (34, 15), (46, 8), (28, 22), (54, 19), (13, 24), (40, 8)); m.shrubs((9, 11), (14, 18), (32, 8), (38, 14), (44, 10), (55, 11), (55, 17), (47, 18), (33, 20), (27, 11))
    m.one(54, 16, 0x003); m.one(12, 17, 0x003) if m.g[17][12] == G else None
    m.tall((10, 25, 3, 2), (16, 11, 1.6, 2), (32, 11, 2, 2), (31, 20, 2, 4), (39, 21, 4, 2), (47, 26, 3, 2), (43, 4, 4, 2), (50, 8, 2, 2), (39, 13, 3, 1.4), (15, 21, 2, 2))
    m.bloom((55, 9, 2, 1.4), (47, 11, 3, 1.4), (52, 19, 2, 2), (36, 3, 2, 1.4), (8, 21, 3, 1.4), (27, 13, 2, 1.4))
    old = tslib.read_bin(os.path.join(ROOT, 'dev_scripts/tosa_routes/gate311.bin'), 2)                    # the gatehouse stays exactly as it was
    for y in range(7):
        for x in (0, 1): q = old[y][x]; m.raw[(58 + x, 10 + y)] = q; m.put(58 + x, 10 + y, q & 1023, q >> 10 & 3); m.room.add((58 + x, 10 + y))
    m.forest(); return m.finish()


NAME = 'Route311_East'; START = (57, 14); IV = 2; STORY = True; WANT = [(4, 9), (58, 15), (39, 21), (17, 10), (10, 25), (47, 26), (43, 4)]
KEEP = {'Route311_East_EventScript_Route1': {'x': 11, 'y': 21}}
TR = [('Pei Shan', 'lass', 41, 10, 'S', 2, [('Flabebe', 7), ('Zigzagoon', 7)], "Are you going to the cave? Battle me first, just in case!", "You'll be all right, I think.",
       "My brother went through on his bike once. They took the bike.")]
TALK = [('little_boy', 27, 18, 'W', 'Brook', "I drop a leaf in on that side, then I run across and wait for it.\\pIt always wins."),
        ('expert_m', 53, 11, 'S', 'OldRoad', "That cave used to be the short way to Wavebreak Town. We took our lunch through it.")]
BALLS = [(37, 21, 'QUICK_CLAW'), (8, 26, 'GREAT_BALL'), (45, 5, 'POTION')]
SIGNS = [(12, 17, 'CaveSign', "The Damp Path\\nThrough here to Wavebreak Town."), (54, 16, 'RouteSign', "Route 311\\nWest: Damp Path\\lEast: Telok Town")]


def edit(J, m): J['warp_events'][0].update(x=m.door[0], y=m.door[1]); J['warp_events'][1].update(x=58)


if __name__ == '__main__':
    m = build(); print(m.door, m.err[:8], m.prove((m.door[0], m.door[1] + 1), [('gate', (57, 14)), ('knoll', (39, 21)), ('fall', (17, 10)), ('low', (10, 25)), ('east', (47, 26)), ('north', (43, 4))])); print('odd', m.odd_rock()[:12])
    m.picture(ruler=True).convert('RGB').save(sys.argv[1])
