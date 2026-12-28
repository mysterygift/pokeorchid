"""Route 308 (70 x 100): the crossroads between Pinestamp Town, Changu City, Route 309 and the Industrial Park. Read only.

  1 the farms    high ground, as Pinestamp Town leaves off: fields behind fences, whose gates lead you round
  2 the scarp    a broken cliff right across the map, with steps for the road and more at the farm's back door, and a waterfall
  3 crossroads   Changu City's paving gives way to grass; Route 309's flowers begin
  4 the lake     the road squeezes between the water and a hill two steps high
  5 the wood     where a camper has pitched his tent
  6 the verge    paving again, for the Industrial Park's lorries
"""
from land import *
W, H = 70, 100; TS = 'gTileset_TosaRoutes'


def build():
    m = Land(W, H, TS, 308); m.exits = [(52, 0, 4), (0, 50, 3), (69, 50, 3), (52, 99, 3)]
    m.ground([('farms', 1, [(-9, -9), (79, -9), (79, 22), (68, 28), (60, 25), (52, 33), (42, 30), (34, 37), (24, 33), (15, 38), (6, 33), (-9, 34)]), pad('farms', 1, 13, 26, 23, 37), pad('brow', 2, 63, 14, 69, 20), ('brow', 2, [(60, 12), (66, 9), (79, 10), (79, 19), (68, 20), (61, 18)]),
              ('hill', 1, [(44, 62), (52, 57), (61, 60), (66, 67), (64, 78), (56, 84), (47, 81), (42, 72)]), ('tor', 2, [(50, 63), (58, 64), (61, 71), (56, 75), (49, 72)]), ('bluff', 1, [(3, 82), (10, 80), (13, 85), (9, 89), (3, 88)])])
    a, b = m.steps(50, 32); c, d = m.steps(29, 35); t1, t0 = m.steps(55, 75); e, f = m.steps(55, 84); k, k0 = m.steps(66, 20)
    fx, fy = m.fall(16)
    m.water([(fx + 1.5, fy, 2.4), (18, 45, 2.4), (17, 51, 2), (20, 57, 3), (24, 63, 5), (20, 71, 7), (24, 77, 4)]); m.plank(12, 22, 50)
    # the farms: gates at opposite ends, so the way through them winds
    m.fence([[(9, 9), (9, 28)], [(9, 9), (22, 9)], [(22, 7), (39, 7)], [(22, 7), (22, 20)], [(39, 7), (39, 13)], [(9, 20), (16, 20)], [(9, 28), (19, 28)], [(27, 24), (39, 24)], [(39, 18), (39, 24)]], gaps=[(22, 13), (22, 14)])
    m.field(12, 11, 19, (CABBAGE, CARROT)); m.field(25, 9, 36, (WHEAT, WHEAT, WHEAT)); m.field(12, 22, 17, (CORN, PUMPKIN)); m.field(30, 20, 35, (BERRY,)); m.bale((20, 24), (24, 18), (18, 17)); m.items('barrel', [(10, 27, 0x269), (23, 8, 0x269)])
    m.room |= set(R(8, 6, 41, 30))
    m.open([(52, 0, 2.6), (50, 6, 3), (44, 12, 3), (47, 19, 2.4), (54, 22, 3), (a[0], a[1], 3)], [(44, 12, 3), (40, 13, 2)], [(24, 23, 4), (33, 25, 4), (c[0], c[1], 3)], [(45, 18, 2), (39, 24, 3), (33, 26, 3)], [(52, 5, 2), (61, 5, 3), (64, 8, 1.4)], [(54, 22, 2.4), (62, 22, 2), (k0[0], k0[1] + 1, 2)], [(k[0], k[1], 3), (66, 14, 4)],
           [(b[0], b[1] + 1, 3), (56, 39, 3), (48, 43, 3), (44, 49, 4)], [(d[0], d[1] + 1, 3), (33, 43, 4), (26, 47, 3.4), (30, 52, 3)], [(56, 39, 2), (63, 36, 3), (66, 43, 2.6), (60, 49, 3)], [(0, 50, 3), (8, 50, 3), (24, 50, 3), (34, 48, 3), (44, 49, 4), (54, 52, 3), (62, 49, 3), (69, 50, 3)],
           [(44, 50, 3), (37, 56, 3.4), (33, 63, 2.4), (36, 71, 2.6), (34, 79, 3), (40, 86, 3.4), (48, 89, 3), (52, 94, 2.4), (52, 99, 2.4)], [(8, 51, 2.4), (6, 58, 3.4), (8, 66, 2.4), (6, 73, 3), (12, 79, 2.4), (18, 84, 3.6), (18, 91, 4.4), (28, 88, 3.6), (36, 84, 2)], [(f[0], f[1] + 1, 3), (50, 88, 3)], [(e[0], e[1], 3), (47, 76, 2.4), (46, 68, 3), (55, 60, 2), (62, 68, 2.6), (60, 77, 3)], [(t0[0], t0[1], 1.6), (t1[0], t1[1], 2.4), (55, 68, 5)], [(60, 88, 3), (54, 90, 2)])
    m.trail([(52, 0), (50, 6), (44, 12), (46, 19), (53, 22), a], [b, (56, 38), (48, 43), (44, 48)], [(8, 50), (13, 50)], [(21, 50), (26, 51), (34, 48), (44, 49), (54, 52), (62, 49), (70, 50)], [(44, 50), (37, 56), (33, 62), (36, 70), (34, 78), (40, 86), (48, 89), (52, 92)])
    m.trail([(0, 50), (7, 50)], kind='pave'); m.trail([(52, 94), (52, 100)], kind='pave')
    m.trail([(44, 14), (41, 16), (37, 17), (28, 17)], [(24, 21), (24, 26), (32, 27), c], [d, (33, 42), (31, 48)], [(57, 38), (63, 36), (66, 43), (61, 48)], [(8, 52), (6, 58), (8, 66), (6, 73), (12, 79), (18, 84), (26, 89), (34, 84)], [f, (49, 88)], [e, (47, 76), (46, 68), (54, 60)], [t0, (56, 79)], kind='pale')
    m.tent(16, 88); m.trunk(22, 91); m.trunk(38, 59, 3, True); m.items('log', [(14, 92, 0x317), (23, 86, 0x317), (28, 86, 0x31F), (60, 37, 0x317)]); m.seat(9, 46); m.seat(48, 47); m.seat(28, 55)
    m.solids((55, 24), (42, 21), (30, 44), (24, 46), (59, 40), (47, 74), (62, 71), (57, 66), (51, 80), (9, 60), (31, 60), (38, 74), (63, 15), (54, 30), (40, 27), (58, 87), (6, 71), (27, 81), (52, 69))
    m.shrubs((47, 9), (50, 14), (40, 17), (55, 36), (36, 52), (40, 47), (56, 54), (64, 52), (10, 53), (5, 62), (36, 82), (45, 91), (22, 84), (42, 60), (61, 63), (28, 26), (66, 34), (34, 72))
    m.one(42, 46, 0x003); m.items('barrier', [(56, 90, 0x2EC), (57, 90, 0x2EC), (55, 88, 0x2EE), (59, 89, 0x2EE), (50, 95, 0x2EE)])
    m.ledge(34, 39, 53); m.ledge(4, 8, 69); m.ledge(29, 35, 45)
    m.tall((49, 8, 2, 3), (62, 5, 3, 2), (55, 20, 2, 3), (34, 27, 4, 2), (66, 14, 3, 3), (64, 40, 2.4, 4), (28, 47, 3, 2), (34, 41, 3, 2.4), (6, 59, 3, 3), (7, 73, 2, 2), (18, 84, 3, 2), (38, 57, 3, 3), (36, 72, 2, 3), (40, 87, 3, 2), (46, 70, 2, 3), (61, 72, 2, 4), (56, 68, 3, 3), (60, 88, 2, 2), (26, 90, 3, 2))
    m.bloom((56, 50, 3, 1.4), (63, 47, 3, 1.4), (66, 52, 2, 1), (47, 45, 2, 1.4), (54, 60, 2, 1.2), (43, 9, 1.6, 2), (12, 82, 1.5, 1.5), (52, 24, 1.4, 1.4))
    m.forest(); return m.finish()


NAME = 'Route308'; START = (52, 1); IV = 8; WANT = [(0, 50), (69, 50), (52, 99), (53, 99), (55, 68), (24, 89), (15, 14), (6, 74), (64, 16), (46, 70)]
KEEP = {'Route308_EventScript_Route1': {'x': 18, 'y': 91}}
TR = [
    ('Mdm. Goh', 'farmer_f', 22, 13, 'N', 3, [('Skiddo', 22), ('Mudbray', 23)], "You came in by the gate and shut it behind you? Then you can stay for a battle.", "Manners and muscle. Good.",
     "Changu City eats what we grow, and Pinestamp Town argues about the price."),
    ('Ravi', 'farmer_m', 31, 13, 'E', 3, [('Lechonk', 22), ('Bunnelby', 22), ('Tauros', 23)], "If your Pokémon's been at my wheat, we'll settle it here!", "All right, it wasn't you.",
     "It's always the Lechonk. I don't know why I ask anybody else."),
    ('Wayne', 'cycling_triathlete_m', 48, 22, 'W', 2, [('Doduo', 23), ('Electrike', 23)], "Pinestamp Town to Bura City before lunch! You're my rest stop!", "That wasn't restful at all.",
     "Turn left at the crossroads and it's flowers all the way to Bura City."),
    ('Amirah', 'picnicker', 60, 16, 'W', 2, [('Pawmi', 22), ('Petilil', 22), ('Deerling', 23)], "This path doesn't go anywhere quickly. Isn't it nice?", "Oh, well. Still nice.",
     "I've got the whole meadow to myself, and there's only a road over there to spoil it."),
    ('Boon Kiat', 'fisherman', 27, 74, 'N', 2, [('Goldeen', 22), ('Barboach', 23), ('Corphish', 23)], "Don't throw stones in. They remember who does it.", "They'll have seen that, too.",
     "The stream comes down from the farms. That's why the fish here are so well fed."),
    ('Dinesh', 'hiker', 62, 81, 'W', 3, [('Graveler', 23), ('Roggenrola', 22), ('Machop', 23)], "It's a small hill, but it's my hill!", "It's a bit your hill now.",
     "You can see four places from up here. Five, if you count the camper."),
    ('Kenji', 'black_belt', 54, 90, 'W', 2, [('Machoke', 25), ('Mankey', 24)], "I load lorries all day at the Industrial Park. Then I do this!", "I should've stayed on the lorries.",
     "Mind out for the lorries on the way in. They won't mind out for you."),
    ('Ah Beng', 'bug_catcher', 8, 57, 'E', 3, [('Scyther', 24), ('Kricketune', 23)], "I've been after a Scyther here for a year. Then I got one!", "I might need another year.",
     "Look in the tall grass, both sides of the road. You won't see it. It'll see you."),
    ('Sarah', 'lass', 36, 52, 'N', 2, [('Growlithe', 23), ('Minccino', 23)], "I'm waiting for my friend, but she's gone the wrong way. Battle?", "She'd have won that.",
     "I told her to turn at the crossroads. I didn't tell her which way."),
]
TALK = [('man_1', 44, 46, 'S', 'Lost', "North, south, east, west… I've been down three of them, and I only wanted a sandwich."),
        ('worker_m', 56, 94, 'W', 'Worker', "The verge is closed. Nobody knows why. They gave me two cones and a barrier, and off they went.")]
BALLS = [(58, 66, 'SOFT_SAND'), (6, 88, 'BIG_MUSHROOM'), (66, 12, 'SUPER_POTION'), (11, 26, 'MIRACLE_SEED'), (36, 92, 'ETHER')]
SIGNS = [(42, 46, 'RouteSign', "Route 308\\nNorth: Pinestamp Town\\lSouth: Industrial Park\\lWest: Changu City\\lEast: Route 309, for Bura City"),
         (17, 90, 'Tent', "It's a tent. There's snoring coming from inside, but there's nobody in it.")]
WATER_ = [('water_mons', 4, [('MARILL', 20, 24), ('BARBOACH', 20, 24), ('LOTAD', 20, 24), ('SHELLOS', 20, 24), ('DUCKLETT', 20, 24)]), ('fishing_mons', 30, [('MAGIKARP', 5, 10), ('GOLDEEN', 5, 10), ('MAGIKARP', 10, 25), ('GOLDEEN', 10, 25), ('BARBOACH', 10, 25), ('GOLDEEN', 20, 25), ('BARBOACH', 20, 25), ('CORPHISH', 20, 25), ('MAGIKARP', 20, 25), ('GOLDEEN', 20, 25)])]
WILD = {'day': WATER_, 'night': WATER_}


if __name__ == '__main__':
    m = build(); print(m.prove(START, [('w', q) for q in WANT])); print('odd', m.odd_rock()[:12]); m.picture(ruler=True).convert('RGB').save(sys.argv[1])
