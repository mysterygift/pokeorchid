"""Route 314 (200 x 30): the long way east to the Inka Seawall, from one warm little beach to the next. Uses the Sevii sea routes' palms and parasols. Read only.

  1 the west swell   open water between rocks
  2 Palm key         grass, palms, long grass, a beach on each side
  3 the rock garden  islets and spires; the way winds between them
  4 the long wade    shallows from one side to the other, with sandbars to walk
  5 the high isle    cliffs, a wood with one way through it, stone steps down to the sea
  6 parasol bank     a big sandbank where people from Inka City come to lie down
"""
from tosasea import *
W, H = 200, 30


def build():
    r = Sea(W, H, 'gTileset_SeviiSea')
    # 2 Palm key
    key = oval(33, 13, 10, 5.4) | oval(43, 17, 7, 4)
    r.beach(ring(key) | oval(27, 18, 6, 3.6) | oval(47, 12, 5, 3.4)); r.land(r.whole(oval(33, 12, 8, 3.6) | oval(42, 16.6, 5, 2.6) | rect(38, 14, 3, 3)))
    r.tree(30, 8); r.tree(36, 8); r.tall(oval(32, 13, 4, 1.6) | oval(42, 17, 3, 1.4))
    for q in ((26, 18), (48, 13)): r.stamp('palm', *q)
    r.stamp('blue', 29, 19); r.stamp('round', 37, 14)
    r.shallows(poly([(48, 21), (55, 22), (61, 19)], 2))
    # 3 the rock garden
    for x, y, a, b in ((64, 9, 3, 2), (70, 20, 3.4, 2.2), (77, 12, 2.8, 2), (84, 22, 3, 2), (88, 8, 3.2, 2), (58, 7, 2.4, 1.7), (94, 16, 2.4, 1.8)): r.islet(oval(x, y, a, b) | oval(x + 1.4, y + 1, a - .7, b - .4))
    r.spire((67, 14), (81, 17), (77, 20), (91, 21)); r.reef((61, 13), (80, 7), (87, 15), (71, 7))
    # 4 the long wade
    r.shallows(poly([(98, 22), (104, 18), (111, 15), (118, 17), (125, 13), (131, 10)], 3.2) | oval(107, 9, 5, 2.4)); r.sandbar(oval(104, 19, 3.4, 1.4) | oval(118, 17, 4, 1.6) | oval(107, 9, 2.6, 1.2)); r.shoal(oval(111, 13.6, 1.5, 1.1))
    r.wall([(112, 22), (114, 27)], 2); r.wall([(116, 4), (118, 10)], 2)
    # 5 the high isle
    isle = oval(146, 15, 10, 8) | oval(154, 12, 6, 5); r.land(isle); r.beach(oval(137, 19, 4, 4.6) | oval(158, 17, 4.4, 3.6), True)
    r.wood(140, 9, 6, 2, [2, 1, 0, 0, (1, -1), 0]); r.wood(142, 17, 3, 1, [0, 1, 0]); r.tall(oval(148, 15.6, 5, 1.6) | oval(155, 11, 2.4, 1.6) | oval(150, 20, 3, 1.2)); r.stamp('palm', 136, 19)
    # 6 parasol bank
    r.beach(oval(174, 12, 10, 6) | oval(181, 17, 7, 4)); r.land(oval(172, 9.4, 5, 2)); r.tree(170, 7)
    r.stamp('red', 172, 15); r.stamp('green', 179, 12); r.stamp('blue', 181, 18); r.stamp('palm', 167, 13); r.stamp('palm', 184, 16); r.stamp('rocks', 175, 17)
    r.shallows(poly([(166, 20), (160, 23), (154, 25)], 2))
    r.border('n', 0, 192); r.border('s', 0, 192)
    r.wall([(20, 3), (20, 9)], 3); r.wall([(54, 24), (54, 27)], 2); r.wall([(96, 4), (97, 10)], 2); r.wall([(133, 24), (134, 27)], 2); r.wall([(163, 3), (164, 6)], 2)
    return r.finish()


NAME = 'Route314'; START = (1, 15); IV = 12; STORY = True; WANT = [(199, 15), (33, 12), (118, 17), (148, 15), (175, 12), (107, 9)]
KEEP = {'Route314_EventScript_Route1': {'x': 104, 'y': 19, 'elevation': 3}}
TR = [
    ('Hock Lam', 'sailor', 118, 17, 'W', 3, [('Machamp', 42), ('Pelipper', 42), ('Gyarados', 43)], "I've lost my ship! It was here this morning, I swear!", "And now I've lost this as well.",
     "They'll be back for me by tea time. They need me. I do the tea."),
    ('Xin Yi', 'beauty', 170, 14, 'S', 3, [('Milotic', 43), ('Tropius', 42), ('Primarina', 44)], "You're standing in my sun.", "Fine. I was about to turn over anyway.",
     "The Seawall's just along there. You'll hear the city before you see it."),
]
TALK = [('tuber_f', 45, 13, 'S', 'Shells', "I've got ninety-nine shells. If I find one more I'm allowed to stop and have lunch."), ('woman_2', 30, 20, 'S', 'Shade', "It took us all morning to get here, and now nobody wants to carry the umbrella back."),
        ('hiker', 148, 14, 'S', 'HighIsle', "I climbed all the way up here for the view.\\pIt's trees. The view's trees."), ('tuber_m', 178, 16, 'W', 'Dig', "I'm digging to the other side of the world. It's mostly wet."), ('swimmer_f', 190, 15, 'E', 'Seawall', "I swim out from the Seawall after work. By the time I get back, I've stopped being cross.")]
BALLS = [(107, 9, 'SPLASH_PLATE'), (150, 21, 'MAX_REVIVE'), (42, 18, 'DIVE_BALL'), (182, 19, 'PEARL')]
CLS = {'sailor': ('Sailor', 'Male', 'Male')}
WILD = {'day': [('land_mons', 20, [(a, 39, 43) for a in ('PELIPPER', 'KINGLER', 'TROPIUS', 'EXEGGCUTE', 'KILOWATTREL', 'KINGLER', 'PELIPPER', 'TROPIUS')] + [(a, 41, 45) for a in ('EXEGGUTOR', 'KILOWATTREL', 'TOUCANNON', 'TOUCANNON')])],
        'night': [('land_mons', 20, [(a, 39, 43) for a in ('NOCTOWL', 'KINGLER', 'PALOSSAND', 'EXEGGCUTE', 'HAUNTER', 'KINGLER', 'NOCTOWL', 'SANDYGAST')] + [(a, 41, 45) for a in ('PALOSSAND', 'HAUNTER', 'EXEGGUTOR', 'TROPIUS')])]}


if __name__ == '__main__':
    m = build(); print(m.prove(START, [('w', q) for q in WANT])); m.picture(ruler=True).convert('RGB').save(sys.argv[1])
