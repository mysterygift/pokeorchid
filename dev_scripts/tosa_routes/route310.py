"""Route 310 (40 x 120): from the East Tosa Reserve down to Juran City, off the hills and along the water. Read only.

  1 Reserve edge  thick woods, a path that can't walk straight
  2 the shoulder  steps up on to a long hill, tall grass, a view over the water
  3 the tarn      down to the lake's head; over the footbridge, or round by the ledges
  4 the narrows   between the water and the rock
  5 the low bank  one more rise, or the thicket under it
  6 the avenue    paving, lamps and benches: joggers from Juran City
"""
from land import *
W, H = 40, 120; TS = 'gTileset_TosaRoutes'


def build():
    m = Land(W, H, TS, 310); m.exits = [(20, 0, 3), (20, 119, 3)]
    m.ground([('hill', 1, [(4, 16), (14, 13), (22, 17), (24, 26), (21, 36), (13, 39), (5, 36), (2, 26)]), ('hilltop', 2, [(5, 20), (13, 19), (16, 25), (13, 30), (6, 29)]),
              ('wall', 1, [(28, 56), (36, 53), (44, 58), (44, 74), (36, 76), (30, 70)]), pad('hill', 1, 4, 30, 11, 36), pad('hill', 1, 14, 30, 21, 36), ('low', 1, [(-6, 74), (10, 72), (20, 75), (25, 81), (20, 88), (10, 90), (-6, 87)])])
    h, h2 = m.steps(11, 31); a, b = m.steps(18, 37); e, f = m.steps(20, 88); k, k2 = m.steps(6, 90)
    m.water([(30, 30, 3), (31, 36, 5), (28, 43, 4), (22, 49, 3.4), (18, 56, 4), (12, 62, 4.6), (9, 67, 3)]); m.water((31, 96, 4.4, 4.4))
    m.open([(20, 0, 3), (19, 6, 3), (27, 10, 3.6), (33, 15, 3), (30, 22, 2.6), (27, 30, 1.6), (25, 37, 2.6), (19, 41, 3.4), (b[0], b[1] + 1, 2.6)], [(19, 6, 2.4), (10, 7, 3.4), (5, 11, 1.6)], [(a[0], a[1], 4), (19, 24, 4), (14, 16, 3), (6, 17, 2)], [(12, 33, 4)], [(h[0], h[1], 4), (10, 24, 5)],
           [(7, 43, 3), (7, 47, 4), (8, 55, 3.4), (5, 61, 1.6)], [(18, 42, 2.5), (9, 44, 2.5)], [(30, 48, 3), (35, 44, 2.4), (36, 36, 1.4)], [(30, 48, 3), (25, 55, 2.6), (24, 62, 3), (19, 69, 3.4), (26, 74, 2.4), (30, 81, 3.6), (28, 88, 3), (e[0] + 3, f[1] + 2, 3)], [(8, 56, 2), (5, 64, 1.5), (5, 70, 1.7), (14, 70, 1.8), (19, 70, 2)],
           [(e[0], e[1], 3), (12, 82, 5), (k[0], k[1], 3)], [(k2[0], k2[1] + 1, 2.4), (8, 97, 4), (15, 95, 2.6), (f[0], f[1] + 1, 3)], [(24, 92, 3), (22, 99, 3), (14, 104, 4), (15, 111, 3), (20, 115, 3), (20, 119, 3)], [(23, 99, 2), (31, 102, 3), (33, 109, 4), (26, 113, 2), (20, 114, 2)])
    m.plank(12, 27, 49)
    m.trail([(20, 0), (19, 5), (25, 9), (32, 14), (30, 21), (26, 28), (25, 36), (20, 41), b], [(7, 44), (9, 49), (11, 49)], [(18, 41), (11, 43), (7, 45)], [(28, 49), (25, 54), (24, 62), (19, 68), (25, 73), (30, 80), (28, 87), (23, 91)])
    m.trail([(23, 92), (22, 98), (14, 103), (14, 110), (20, 115), (20, 120)], kind='pave')
    m.trail([a, (19, 30), (20, 23), (14, 16), (8, 16)], [f, (24, 91)], [e, (15, 82), (8, 82), k], [k2, (7, 97), (14, 97), (21, 94)], [(23, 99), (31, 102), (33, 108), (27, 113), (21, 114)], kind='pale')
    m.lamps((24, 97, 1), (11, 104, 0), (17, 107, 1)); m.seat(31, 46); m.seat(26, 104); m.seat(9, 107); m.seat(24, 25)
    m.ledge(20, 23, 45); m.ledge(6, 10, 52); m.ledge(26, 31, 84)
    m.solids((28, 13), (32, 18), (18, 27), (22, 31), (6, 34), (12, 23), (7, 25), (9, 58), (26, 58), (22, 66), (15, 80), (9, 85), (31, 77), (10, 95), (34, 105), (12, 6))
    m.shrubs((17, 9), (24, 12), (29, 26), (22, 39), (10, 41), (33, 47), (23, 58), (28, 78), (25, 88), (18, 98), (17, 113), (30, 106), (12, 100), (6, 49))
    m.one(27, 91, 0x003)
    m.tall((10, 7, 3.4, 2), (29, 10, 3, 2), (32, 18, 2, 3), (19, 25, 3, 5), (12, 34, 4, 2), (10, 24, 4, 3), (7, 47, 3, 2), (7, 56, 3, 3), (34, 44, 2, 3), (24, 60, 2.5, 4), (18, 70, 3, 2), (30, 80, 3, 4), (12, 82, 5, 2), (8, 97, 3, 2), (33, 108, 3, 3))
    m.bloom((22, 7, 2, 1.5), (16, 43, 2, 1.5), (30, 47, 1.5, 2), (16, 101, 2, 2), (12, 111, 2, 2), (28, 103, 2, 2))
    m.forest(); return m.finish()


NAME = 'Route310'; START = (20, 1); IV = 12; WANT = [(20, 119), (21, 119), (10, 24), (12, 82), (33, 108), (10, 7), (8, 55), (34, 44)]


KEEP = {'Route310_EventScript_Route1': {'x': 17, 'y': 92}}
TR = [
    ('Siew Lan', 'picnicker', 28, 12, 'W', 2, [('Lilligant', 35), ('Pawmo', 35)], "You've come out of the Reserve? You've got leaves in your hair.", "I'll tell you about the leaves, then.",
     "The Rangers let you wander in there all day. Take a drink with you."),
    ('Hassan', 'hiker', 18, 24, 'W', 2, [('Gigalith', 36), ('Drednaw', 36)], "Best view on the whole road, and I'm standing in it!", "All right. We can share it.",
     "On a clear day you can see the hotel roofs in Juran City."),
    ('Wei Ming', 'bug_catcher', 11, 24, 'S', 3, [('Yanmega', 37), ('Heracross', 36)], "Top of the hill, top of the hill! I was here first!", "Second place is still a place.",
     "The good Bug types all like high ground. I don't blame them."),
    ('Uncle Bala', 'fisherman', 27, 44, 'W', 2, [('Quagsire', 36), ('Floatzel', 36), ('Gyarados', 37)], "Mind my line. And mind my lunch. And mind my Pokémon!", "You minded all of it but the last bit.",
     "There's a deep patch under the footbridge. That's where the old ones sit."),
    ('Junaid', 'cycling_triathlete_m', 25, 58, 'S', 3, [('Manectric', 37), ('Dodrio', 37)], "I'm not lost. I'm training!", "I might be a bit lost.",
     "Everybody goes flat out along the water and then remembers the hills."),
    ('Mei Fong', 'running_triathlete_f', 14, 106, 'E', 2, [('Lopunny', 37), ('Hitmonlee', 37)], "One lap of the lamps, then breakfast. Can you keep up?", "I'll need a bigger breakfast.",
     "There's an old man who runs all the way up to the Reserve. He passes me twice."),
    ('Vincent', 'rich_boy', 31, 104, 'W', 2, [('Persian', 37), ('Furfrou', 37)], "My father's staying at the Grand Juran. I'm staying outdoors.", "I'm going back to the pool.",
     "He said he'd be five minutes at the casino. That was yesterday."),
    ('Grace', 'office_lady', 21, 112, 'N', 2, [('Bibarel', 36), ('Cinccino', 38)], "It's my lunch hour, and I plan to win something in it.", "I'll put it down as a meeting.",
     "I walk to the first bench, and then I turn round. Today I'd like to keep going."),
]
TALK = [('old_woman', 25, 98, 'W', 'Bench', "They put these lamps in so people could walk home from Juran City at night. Mostly people walk to it.")]
BALLS = [(8, 22, 'QUICK_CLAW'), (5, 60, 'HYPER_POTION'), (35, 38, 'RARE_CANDY'), (34, 111, 'ULTRA_BALL')]
SIGNS = [(27, 91, 'RouteSign', "Route 310\\nNorth: East Tosa Reserve\\lSouth: Juran City")]
WATER_ = [('water_mons', 4, [('FLOATZEL', 34, 38), ('QUAGSIRE', 34, 38), ('LOMBRE', 34, 38), ('SEAKING', 34, 38), ('SWANNA', 34, 38)]), ('fishing_mons', 30, [('MAGIKARP', 5, 10), ('GOLDEEN', 5, 10), ('MAGIKARP', 10, 25), ('GOLDEEN', 10, 25), ('BARBOACH', 10, 25), ('SEAKING', 34, 38), ('WHISCASH', 34, 38), ('GYARADOS', 34, 38), ('DRATINI', 34, 38), ('GYARADOS', 34, 38)])]
WILD = {'day': WATER_, 'night': WATER_}


if __name__ == '__main__':
    m = build(); print(m.prove(START, [('w', q) for q in WANT])); print('odd', m.odd_rock()[:12]); m.picture(ruler=True).convert('RGB').save(sys.argv[1])
