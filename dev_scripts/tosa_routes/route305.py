"""Route 305 (110 x 64): the long way from the Galangal Forest to Challenger Gate, under and over the mountains. Read only.

  1 hollow     out of the forest's mouth into long grass, shut in by trees and rock
  2 cliff top  up the stairs, along the range, over the head of the waterfall
  3 pines      down into a deep wood with a clearing
  4 lakeside   the river's lake, crossed by a footbridge; also reached the low way, past the crags
  5 the rise   up over a broken hill, two shelves high
  6 last grass down to the road for Challenger Gate
"""
from land import *
W, H = 110, 64; TS = 'gTileset_TosaRoutes'


def build():
    m = Land(W, H, TS, 305); m.exits = [(96, 63, 3), (0, 16, 1)]
    m.ground([('range', 1, [(15, -6), (118, -6), (118, 9), (104, 13), (92, 9), (80, 12), (72, 9), (64, 14), (54, 12), (46, 15), (36, 13), (28, 10), (19, 6)]),
              pad('range', 1, 42, 6, 52, 14), ('high', 2, [(24, -6), (118, -6), (118, 5), (102, 7), (92, 3), (80, 6), (68, 3), (58, 7), (48, 5), (38, 7), (28, 3)]), ('peak', 3, [(38, -6), (66, -6), (62, 1), (52, 2), (42, 1)]), ('peak', 3, [(92, -6), (118, -6), (118, 1), (104, 2), (96, 0)]),
              ('rise', 1, [(68, 31), (76, 25), (88, 26), (98, 30), (100, 38), (93, 43), (84, 41), (76, 45), (68, 43), (64, 37)]), ('riser', 2, [(76, 28), (86, 28), (93, 32), (90, 36), (82, 36), (75, 34)]),
              ('crag', 1, [(10, 38), (18, 34), (27, 37), (30, 44), (24, 50), (15, 49), (9, 45)]), ('stub', 1, [(52, 52), (60, 50), (68, 53), (64, 58), (55, 58)])], bare=())
    up, a0 = m.steps(27, 11); dn, b0 = m.steps(68, 12); r1, c0 = m.steps(72, 45); r2, d0 = m.steps(90, 43); t1, e0 = m.steps(87, 35); g1, f0 = m.steps(20, 50)
    for x in range(8):
        for y in range(H):
            if y in (16, 17): m.way.add((x, y)); m.room.add((x, y))
    fx, fy = m.fall(46)
    lake = m.water([(fx + 1.5, fy, 2.4), (47, 22, 2.6), (49, 28, 2.6), (47, 34, 3), (46, 41, 5.5), (42, 47, 5), (36, 51, 2.6)])
    # the ways: each number is how wide the land opens there
    m.open([(8, 16, 2), (13, 19, 4), (20, 25, 5), (28, 22, 4), (a0[0], a0[1] + 1, 3)], [(13, 20, 3), (10, 29, 2.4), (6 + 5, 33, 1.8), (30, 32, 2.2), (34, 40, 3), (32, 52, 3), (20, 55, 4.5), (28, 59, 2), (44, 58, 3.6), (50, 60, 1.6), (62, 61, 1.8), (72, 56, 4), (76, 50, 2.5), (c0[0], c0[1] + 1, 2.2)],
           [(20, 25, 3), (28, 30, 2), (33, 37, 3), (39, 31, 3), (40, 28, 2)], [(up[0], up[1], 3), (40, 10, 3), (56, 10, 3), (dn[0], dn[1], 3)], [(b0[0], b0[1] + 1, 2.2), (73, 18, 4), (64, 20, 3), (58, 26, 4.5), (57, 34, 3), (60, 41, 3.4), (62, 47, 2.4), (72, 50, 2.6)],
           [(73, 18, 3), (84, 19, 2), (95, 18, 5), (103, 25, 2.4), (104, 36, 2.2), (103, 46, 4), (d0[0] + 4, d0[1] + 3, 2.6)], [(d0[0], d0[1] + 1, 2), (92, 50, 4), (86, 55, 3.4), (95, 58, 2.4), (97, 63, 3)], [(r1[0], r1[1], 4), (70, 36, 5), (84, 39, 4), (92, 37, 5), (r2[0], r2[1], 4)], [(e0[0], e0[1], 2), (t1[0], t1[1], 4), (86, 32, 6)], [(g1[0], g1[1], 4), (20, 42, 8)], [(f0[0], f0[1], 2), (20, 55, 2.5)])
    m.plank(41, 54, 31)
    m.trail([(8, 16), (13, 18), (18, 24), (25, 23), a0], [(39, 31), (33, 34), (28, 29), (20, 25)], [(55, 31), (58, 25), (66, 21), (72, 17), b0], [(56, 32), (58, 40), (63, 47), (70, 49), c0], [d0, (92, 48), (86, 54), (94, 57), (96, 60), (96, 63)])
    m.trail([(12, 21), (10, 28), (12, 33), (22, 32), (31, 34), (34, 41), (31, 50), (21, 54), (28, 58), (44, 58)], [r1, (70, 37), (78, 40), (86, 39), (91, 38), r2], [(74, 17), (84, 19), (95, 18), (103, 26), (103, 36), (102, 46), (94, 49)], kind='pale')
    m.solids((16, 21), (24, 27), (38, 9), (52, 10), (61, 11), (72, 33), (96, 35), (80, 40), (88, 31), (80, 31), (14, 42), (25, 41), (56, 37), (90, 53), (99, 16), (104, 43), (70, 57), (36, 36), (34, 54), (62, 42), (93, 21), (21, 58), (78, 20))
    m.ledge(17, 23, 29); m.ledge(92, 97, 22) ; m.ledge(68, 73, 54)
    m.shrubs((22, 21), (60, 23), (55, 28), (74, 20), (60, 37), (88, 57), (90, 47), (106, 47), (17, 57), (43, 60), (31, 24), (98, 20))
    m.one(59, 29, 0x003)
    m.tall((18, 26, 5, 3), (27, 20, 3, 2), (12, 23, 2.5, 2), (20, 55, 4, 2.5), (44, 57, 3.5, 2), (60, 24, 3, 4), (72, 20, 3, 2), (95, 17, 4, 3), (103, 45, 3, 3), (87, 54, 3, 2), (92, 52, 3, 2), (72, 56, 3.5, 2), (69, 38, 3, 4), (92, 36, 3, 3), (85, 32, 5, 1.6), (20, 42, 5, 3), (33, 38, 2, 3), (60, 42, 2, 3), (45, 10, 3, 1.2))
    m.bloom((38, 31, 2, 2), (76, 17, 2, 1.5), (100, 48, 2, 2), (98, 61, 1, 2), (79, 41, 2, 1.2), (63, 19, 2, 1.2))
    m.room -= {(x, y) for x in range(8) for y in range(H) if y not in (16, 17)}
    for x in range(0, 8, 2):
        for y in range(0, H, 2):
            if y != 16: m.tree((x, y)); m.wood |= {(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)}
    m.forest(); m.finish()
    q = lambda x, y, v, k=1: m.put(x, y, m.p('mouth', v), k)
    for i in range(4):
        x = 6 - 2 * i; q(x, 16, (0x230, 0x231, 0x232, 0x233)[i], 0); q(x + 1, 16, (0x230, 0x231, 0x232, 0x233)[i], 0); q(x, 17, 0x235 + 2 * i, 0); q(x + 1, 17, 0x236 + 2 * i, 0) if i < 3 else m.put(x + 1, 17, m.p('mouthw', 'tipR'), 0)
        if i:
            for y, v in ((14, 0x224), (15, 0x22A), (18, 0x23D)): q(x, y, v + 2 * i - 2); q(x + 1, y, v + 2 * i - 1)
    m.put(0, 16, m.p('mouthw', 'plain'), 0); m.put(0, 17, m.p('mouthw', 'tipL'), 0); m.z.update({(0, 16): 0, (0, 17): 0})
    return m


NAME = 'Route305'; START = (9, 16); WANT = [(4, 16), (4, 17), (96, 63), (97, 63), (86, 32), (20, 42), (50, 10), (95, 18), (70, 37), (44, 58)]


KEEP = {'Route305_EventScript_Route1': {'x': 37, 'y': 30}, 'Route305_EventScript_Route2': {'x': 60, 'y': 26}}
IV = 20
TR = [
    ('Iskandar', 'bug_catcher', 16, 24, 'N', 2, [('Vikavolt', 40), ('Scolipede', 40)], "Did you see it? The rare one, in the forest? No? Then battle me!", "I'll go back in and look again.",
     "Somebody in a big coat was looking for it as well. We didn't talk about it."),
    ('Rohan', 'hiker', 32, 10, 'E', 3, [('Steelix', 41), ('Gigalith', 40), ('Machamp', 41)], "You came over the top? Good. The bottom's for people in a hurry.", "You'd do well further up.",
     "The river goes off the edge just along there. Look, but don't lean."),
    ('Mariam', 'pokemon_breeder_f', 58, 10, 'W', 3, [('Togekiss', 41), ('Clefable', 41)], "There's a lovely breeze up here. My Pokémon won't come down.", "That blew us over.",
     "People keep telling me how hard this road is. I just take it slowly."),
    ('Bryan', 'camper', 20, 55, 'E', 3, [('Arcanine', 41), ('Bewear', 41)], "This is the best pitch on the route. Nobody comes down here!", "Well, you did.",
     "I can hear the waterfall from my sleeping bag. It makes me need the loo."),
    ('Deepa', 'woman_5', 73, 18, 'S', 2, [('Milotic', 42), ('Roserade', 42), ('Electivire', 42)], "One more hill, and one more river, and one more Trainer. That's me.", "And you're through.",
     "They count your Badges at the Challenger Gate. They count them twice."),
    ('Jeremy', 'man_3', 71, 38, 'E', 3, [('Metagross', 42), ('Haxorus', 42), ('Lucario', 42)], "Everyone on this road thinks they'll be Champion. Show me why you do!", "Now I can see it.",
     "I've got seven Badges. I came to look at the Gate, just to annoy myself."),
    ('Old Teo', 'expert_m', 86, 31, 'S', 2, [('Hariyama', 43), ('Medicham', 43), ('Snorlax', 43)], "I've been up on this rock since before you were born. Come and learn something.", "Then I've learnt something, too.",
     "Everybody's looking at the League. Nobody looks behind them. It's a very good view."),
    ('Farah', 'running_triathlete_f', 101, 24, 'S', 3, [('Blaziken', 42), ('Ninjask', 41)], "Running round is quicker than climbing over! I've timed it!", "You slowed me down a lot.",
     "Round the back of the hill, and mind the long grass."),
    ('Kelvin', 'psychic_m', 59, 40, 'W', 2, [('Gardevoir', 42), ('Claydol', 41)], "I can feel you're about to have a battle.", "I ought to have felt the rest of it.",
     "The lake's very calm. It's the only thing on this road that is."),
    ('Shu Min', 'woman_5', 92, 51, 'N', 2, [('Altaria', 42), ('Dragalge', 42), ('Flygon', 43)], "You can see the Gate's flags from here. Shall we give them something to look at?", "You'll look good under those flags.",
     "Heal up first. Everybody forgets."),
]
TALK = [('woman_3', 95, 58, 'W', 'Nearly', "My brother went through the Gate this morning. I said I'd wait here so I wouldn't have to watch.")]
BALLS = [(12, 40, 'RAZOR_CLAW'), (45, 9, 'PP_UP'), (89, 30, 'MAX_REVIVE'), (48, 58, 'FULL_HEAL'), (100, 17, 'RARE_CANDY')]
SIGNS = [(59, 29, 'RouteSign', "Route 305\\nWest: Galangal Forest\\lSouth: Challenger Gate, for the Pokémon League")]
SUBS = [('dev_scripts/townmap_previews/descriptions.md', "A long, rainy route from Galangal Forest down to Challenger Gate.", "A long route from Galangal Forest over the hills to Challenger Gate.")]
def edit(J, m): J['weather'] = 'WEATHER_SUNNY'
WATER_ = [('water_mons', 4, [('FLOATZEL', 38, 43), ('POLIWHIRL', 38, 43), ('SWANNA', 38, 43), ('SEAKING', 38, 43), ('LOMBRE', 38, 43)]), ('fishing_mons', 30, [('MAGIKARP', 5, 10), ('GOLDEEN', 5, 10), ('MAGIKARP', 10, 25), ('GOLDEEN', 10, 25), ('BARBOACH', 10, 25), ('SEAKING', 38, 43), ('WHISCASH', 38, 43), ('GYARADOS', 38, 43), ('DRATINI', 38, 43), ('GYARADOS', 38, 43)])]
WILD = {'day': WATER_, 'night': WATER_}


if __name__ == '__main__':
    m = build(); print(m.prove(START, [('w', q) for q in WANT])); print('odd', m.odd_rock()[:12]); m.picture(ruler=True).convert('RGB').save(sys.argv[1])
