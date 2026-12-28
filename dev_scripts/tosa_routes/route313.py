"""Route 313 (120 x 60): out to sea, round a volcano that went down a long time ago. The tileset, the rocks in the west and
south, and the two sandbanks in the south-east are the owner's. Read only.

  1 the calm         in from Route 312, past a grassy islet
  2 the drowned rim  a broken ring of rock standing out of the sea, gaps between the pieces, flat tops you can climb on to
  3 the crater       still water inside it, and a sandbank in the middle
  4 the stacks       pieces of the mountain's skirt, close together
  5 the grey bank    the owner's two sandbanks in the shallows, and the way round them
  6 the last green   a wooded isle before Route 314
"""
from tosasea import *
W, H = 120, 60


def arc(cx, cy, rx, ry, a, b, r):
    import math
    n = 40; return poly([(cx + rx * math.cos(math.radians(a + (b - a) * i / n)), cy + ry * math.sin(math.radians(a + (b - a) * i / n))) for i in range(n + 1)], r)


def build():
    r = Sea(W, H, 'gTileset_Ashfall', 'owner313.bin'); r.same(85, 42, 103, 55)
    # 1 the calm
    r.beach(oval(13, 14.5, 7, 4.6)); r.land(oval(12, 14, 4, 2.6)); r.tree(10, 12); r.tree(13, 11)
    r.shallows(poly([(20, 17), (25, 21), (24, 26), (18, 29)], 2.1)); r.sandbar(oval(18, 29, 2.6, 1.3))
    r.sandbar(oval(29, 45, 4, 2)); r.shallows(poly([(29, 45), (35, 47), (40, 47.5)], 2)); r.sandbar(oval(40, 47.5, 2.4, 1.3))
    # 2 the drowned rim: five pieces of a ring round (60, 28)
    A = lambda a, b, k: arc(60, 28, 17, 13, a, b, k)
    r.rock(A(200, 243, 2.7) | oval(48, 18, 4, 3) | rect(42, 20, 6, 7), True, [(44, 26)]); r.rock(A(274, 316, 2.5) | oval(70, 17, 3.4, 2.6)); r.rock(A(340, 376, 2.3) | oval(78, 27, 2.6, 3)); r.rock(A(48, 82, 2.6) | oval(66, 41, 5, 2.8), True, [(65, 43)]); r.rock(A(110, 156, 2.8) | oval(50, 39, 4, 2.8), True, [(52, 42)])
    r.loose((50, 17), (64, 40), (70, 39), (55, 40), (63, 15), (76, 28))
    # 3 the crater
    r.sandbar(oval(60, 29, 4.4, 2.4)); r.shallows(oval(61, 30, 8, 4.6))
    # 4 the stacks
    for x, y, a, b in ((84, 14, 3, 2.2), (90, 22, 2.6, 2), (86, 29, 2.2, 1.6), (93, 32, 3, 2), (86, 36, 2.4, 1.7), (100, 26, 2.6, 2), (76, 47, 3, 2), (68, 53, 2.6, 1.8)): r.rock(oval(x, y, a, b) | oval(x + 1.2, y + 1, a - .7, b - .5))
    # 6 the last green
    r.land(oval(102, 8, 8, 4.4)); r.beach(oval(96, 12, 5, 3.2) | oval(107, 12.4, 4, 2.4), True)
    r.wood(99, 4, 4, 1, [0, 1, 0, 1]); r.tall(oval(103, 9.4, 4, 1.5))
    # the edges that lead nowhere
    r.border('n', 40, 118); r.border('s', 68, 120); r.border('e', 31, 58)
    r.wall([(32, 8), (32, 18)], 3); r.wall([(108, 20), (112, 30)], 3); r.wall([(36, 30), (30, 38)], 3)
    return r.finish()


NAME = 'Route313'; START = (20, 1); IV = 12; STORY = True; WANT = [(119, 10), (13, 16), (60, 29), (92, 50), (103, 9), (47, 18), (66, 41), (51, 39)]
TR = [
    ('Dr. Wee', 'hiker', 67, 41, 'W', 3, [('Camerupt', 38), ('Magcargo', 39)], "Careful! You're standing on a volcano. Isn't it marvellous?", "Oh, it's quite dead. I think.",
     "This was the rim. The rest of the mountain fell in on itself, and then the sea came in after it."),
    ('Nadia', 'swimmer_f', 86, 18, 'S', 3, [('Starmie', 38), ('Lumineon', 38), ('Lapras', 40)], "These rocks are my favourite place in the whole sea!", "You swim like you've done this before.",
     "The water's warm between the rocks. I try not to think about why."),
]
TALK = [('swimmer_m', 106, 24, 'W', 'Lost', "I'm heading for Inka City. The sea wall's off to the east, isn't it?\\pI've been past this rock twice.")]
BALLS = [(47, 19, 'FIRE_STONE'), (50, 38, 'HEAT_ROCK'), (18, 29, 'NET_BALL'), (97, 49, 'STAR_PIECE'), (105, 10, 'HYPER_POTION')]
CLS = {'hiker': ('Ruin Maniac', 'Male', 'Hiker')}
WILD = {'day': [('land_mons', 20, [(a, 34, 38) for a in ('WINGULL', 'PELIPPER', 'WATTREL', 'KRABBY', 'EXEGGCUTE', 'KINGLER', 'WINGULL', 'TROPIUS')] + [(a, 36, 40) for a in ('KILOWATTREL', 'PELIPPER', 'TROPIUS', 'TORKOAL')])],
        'night': [('land_mons', 20, [(a, 34, 38) for a in ('NOCTOWL', 'KRABBY', 'HAUNTER', 'SANDYGAST', 'EXEGGCUTE', 'KINGLER', 'NOCTOWL', 'HAUNTER')] + [(a, 36, 40) for a in ('PALOSSAND', 'SANDYGAST', 'TROPIUS', 'TORKOAL')])]}


if __name__ == '__main__':
    m = build(); print(m.prove(START, [('w', q) for q in WANT])); m.picture(ruler=True).convert('RGB').save(sys.argv[1])
