"""Route 309 (120 x 40): from the crossroads on Route 308 to Bura City, the city of cats. Read only.

  1 meadow       tall grass and flowers, with a hidden loop through the wood above it
  2 under scarp  the road tucks in under a long cliff; steps up to a shelf with a view
  3 the rise     up and over a broken hill, the only way on
  4 the hollow   a pond, a bench, and long grass round the back
  5 flower beds  behind fences, whose gates send you round
  6 the knoll    where Palm's Absol comes at night, over the last bend before the city
"""
from land import *
W, H = 120, 40; TS = 'gTileset_BuraCity'


def build():
    m = Land(W, H, TS, 309); m.exits = [(0, 20, 3), (119, 20, 3)]
    m.ground([('scarp', 1, [(16, -8), (62, -8), (60, 4), (50, 7), (40, 5), (32, 11), (22, 9), (15, 4)]), ('rise', 1, [(42, 14), (52, 11), (62, 14), (67, 21), (63, 28), (54, 26), (46, 29), (39, 25), (38, 18)]), ('riser', 2, [(47, 15), (56, 15), (58, 20), (52, 21), (46, 20)]), pad('rise', 1, 57, 20, 64, 28), pad('rise', 1, 41, 20, 48, 28), pad('rise', 1, 46, 20, 60, 28), pad('riser', 2, 49, 16, 55, 22),
              ('knoll', 1, [(101, 6), (106, 3), (113, 4), (117, 8), (115, 13), (108, 15), (101, 12)]), ('crag', 1, [(76, 27), (84, 25), (90, 28), (87, 31), (78, 32)])])
    s1, s0 = m.steps(26, 10); a, b = m.steps(44, 28); c, d = m.steps(60, 29); n, n0 = m.steps(108, 15); h, h0 = m.steps(52, 23)
    m.water((76, 12, 5, 4), (80, 14, 4, 3.4))
    m.open([(0, 20, 3), (6, 20, 3), (12, 24, 3.4), (20, 21, 3), (25, 15, 3), (32, 19, 3), (33, 27, 3), (39, 32, 2.6), (b[0], b[1] + 1, 3)], [(7, 18, 2), (6, 10, 3.6), (12, 7, 2), (13, 14, 2.4), (19, 18, 2)], [(s0[0], s0[1] + 1, 2)], [(s1[0], s1[1], 3), (36, 3 + 1, 2), (47, 4, 2.4)], [(33, 29, 2), (26, 33, 3), (16, 32, 3.6), (12, 26, 2)],
           [(a[0], a[1], 3), (43, 19, 3), (51, 13 + 0, 2), (61, 19, 3.4), (c[0], c[1], 3)], [(h0[0], h0[1], 1.6), (h[0], h[1], 2.4), (52, 18, 4)], [(d[0], d[1] + 1, 3), (67, 32, 3), (72, 25, 3), (70, 18, 2.6), (74, 20, 2.6), (84, 21, 3), (92, 17, 3), (98, 22, 3), (108, 22, 3), (113, 19, 3), (119, 20, 3)], [(70, 18, 2), (69, 10, 3), (76, 7, 2.4), (84, 9, 3), (88, 15, 2)], [(68, 33, 2), (80, 35, 2), (92, 33, 3), (98, 28, 3), (99, 23, 2)], [(n0[0], n0[1] + 1, 3)], [(108, 9, 6)], [(104, 24, 2), (110, 29, 3), (103, 33, 2.4), (96, 31, 2)])
    m.trail([(0, 20), (6, 20), (12, 23), (20, 21), (25, 15), (32, 18), (33, 26), (39, 31), b], [a, (43, 19), (47, 13), (56, 13), (61, 19), c], [d, (66, 32), (71, 26), (70, 20), (75, 20), (84, 21), (92, 17), (98, 21), (108, 22), (113, 19), (120, 20)])
    m.trail([(7, 18), (6, 11), (12, 8), (13, 14), (18, 19)], [s0, (26, 14)], [(33, 29), (26, 33), (16, 32), (12, 26)], [(70, 18), (69, 11), (76, 7), (84, 9), (88, 15)], [(68, 33), (80, 35), (91, 33), (97, 28), (99, 24)], [n0, (107, 21)], [h0, (54, 26)], kind='pale')
    m.fence([[(86, 24), (93, 24)], [(95, 25), (95, 29)]]); m.fence([[(103, 26), (103, 31)]])
    m.seat(74, 18); m.seat(114, 22); m.seat(28, 21); m.trunk(18, 30); m.trunk(22, 28, 3, True); m.items('log', [(9, 7, 0x317), (80, 6, 0x31E), (105, 32, 0x31F), (30, 30, 0x317)])
    m.solids((103, 10), (112, 7), (99, 16), (30, 24), (68, 30), (22, 17), (89, 20), (71, 36), (62, 24), (42, 22), (40, 5), (28, 6), (50, 19), (76, 23), (104, 21), (36, 28)); m.shrubs((9, 17), (23, 21), (30, 16), (36, 32), (66, 28), (73, 22), (79, 20), (95, 19), (111, 24), (14, 11), (10, 30), (22, 34), (101, 33), (118, 18), (87, 12), (67, 14))
    m.one(94, 21, 0x003); m.one(100, 27, 0x003)
    m.tall((6, 11, 2.6, 3), (12, 26, 3, 2), (22, 32, 4, 2), (15, 32, 3, 3), (30, 26, 2, 3), (36, 6, 4, 2), (43, 21, 2, 4), (62, 19, 2.4, 4), (52, 18, 3, 2), (67, 32, 3, 2.4), (69, 10, 2.4, 3), (85, 9, 3, 2.4), (92, 34, 3, 2.4), (103, 33, 3, 2), (106, 9, 3, 3), (72, 26, 2, 3))
    m.bloom((6, 22, 3, 1.4), (22, 24, 3, 1.4), (86, 19, 4, 1.6), (97, 28, 3, 3), (110, 28, 4, 2.4), (115, 17, 3, 1.4), (100, 20, 2, 1.4), (56, 11, 2, 1), (78, 7, 2, 1.4))
    m.forest(); m.finish(); m.put(109, 10, G, 0); return m


NAME = 'Route309'; START = (1, 20); IV = 8; WANT = [(0, 20), (119, 20), (119, 21), (108, 10), (6, 11), (52, 18), (92, 34), (69, 10), (36, 5)]
KEEP = {'Route309_EventScript_Route1': {'x': 64, 'y': 16}}
TR = [
    ('Farid', 'youngster', 24, 22, 'S', 2, [('Litleo', 23), ('Luxio', 23)], "Bura City's full of cats, so I've brought two big ones!", "They only wanted a nap.",
     "The Gym Leader's got cats as well. Lots of cats. More than you're thinking of."),
    ('Hui Wen', 'picnicker', 30, 8, 'N', 2, [('Eevee', 23), ('Furret', 23), ('Skiddo', 24)], "You took the long way as well! It's much nicer up here.", "Still worth the walk.",
     "Hop down that ledge if you're in a hurry. I never am."),
    ('Yasmin', 'woman_2', 52, 13, 'W', 3, [('Roselia', 24), ('Budew', 22), ('Skiploom', 24)], "These beds are all in bloom at once. Smell that!", "I'll go back to my watering.",
     "The cats come here to roll in the flowers. I've stopped trying to grow anything tall."),
    ('Seng Huat', 'fisherman', 42, 29, 'N', 2, [('Goldeen', 23), ('Whiscash', 25)], "A Meowth's had every fish I've caught today. You'll have to do.", "It's looking at you now.",
     "It sits behind that log and waits. I've started catching one extra."),
    ('Mdm. Lim', 'pokemon_breeder_f', 70, 20, 'S', 2, [('Skitty', 23), ('Glameow', 24), ('Purrloin', 24)], "One of them wants to battle, and the other two want lunch.", "Lunch it is.",
     "You don't choose a cat. It walks into your house and that's that."),
    ('Imran', 'bug_catcher', 90, 15, 'S', 2, [('Butterfree', 24), ('Masquerain', 24)], "Don't scare them! They've only just landed on the flowers!", "And off they go.",
     "The flowers bring the Bug types, and the Bug types bring the birds. It's a busy place, a flower bed."),
    ('Bee Hoon', 'school_kid_f', 91, 29, 'E', 3, [('Espurr', 24), ('Fidough', 24)], "I'm meant to be counting flowers for homework. Quick, battle me!", "I've lost count.",
     "I'd got to four hundred and six. Or five hundred and six."),
    ('Azlan', 'camper', 98, 22, 'N', 2, [('Tranquill', 25), ('Lillipup', 24)], "I sleep out here to hear the Pokémon. Last night something walked past my head!", "It wasn't that strong.",
     "It was white, and it went up that hill over there. I didn't follow it."),
    ('Rosnah', 'beauty', 112, 21, 'W', 2, [('Delcatty', 26), ('Persian', 25)], "Nobody goes into Bura City looking like that. Let me see your Pokémon!", "Fine. You'll do very well.",
     "Brush your Pokémon before you see Maria. She notices."),
]
TALK = [('little_boy', 60, 18, 'S', 'CatBoy', "I followed a Skitty from Bura City and now I don't know which of us is lost.")]
BALLS = [(7, 5, 'SUPER_POTION'), (112, 7, 'SCOPE_LENS'), (32, 33, 'SILK_SCARF'), (88, 36, 'REVIVE')]
SIGNS = [(94, 21, 'RouteSign', "Route 309\\nWest: Route 308\\lEast: Bura City"), (100, 27, 'BedSign', "Please walk between the flowers.\\nPokémon may walk wherever they like.")]
WATER_ = [('water_mons', 4, [('GOLDEEN', 22, 26), ('MARILL', 22, 26), ('BUIZEL', 22, 26), ('LOMBRE', 22, 26), ('BARBOACH', 22, 26)]), ('fishing_mons', 30, [('MAGIKARP', 5, 10), ('GOLDEEN', 5, 10), ('MAGIKARP', 10, 25), ('GOLDEEN', 10, 25), ('BARBOACH', 10, 25), ('GOLDEEN', 22, 26), ('BARBOACH', 22, 26), ('CORPHISH', 22, 26), ('MAGIKARP', 22, 26), ('GOLDEEN', 22, 26)])]
WILD = {'day': WATER_, 'night': WATER_}


if __name__ == '__main__':
    m = build(); print(m.prove(START, [('w', q) for q in WANT])); print('odd', m.odd_rock()[:12])
    m.picture(ruler=True).convert('RGB').save(sys.argv[1])
