"""The four Sevii sea routes, lengthened to match the region map. Read only: draws the mockups, writes no map.

usage: .venv/bin/python -B dev_scripts/sevii_sea_routes/routes.py [A B C D]

Each route keeps S7's map whole (its sandbars, reefs, dive spots, the lagoon you dive into, Trainers and items), pasted
in at the end that joins the first island, so that join and the sea floor under it don't move. The new water is drawn
beyond it. Every square is one the game already has (see land.py).
"""
import sys
from land import *                                                   # noqa: F403

T = Tiles('sevii_islands')


def old(name): return s7_grid(name)                               # S7's map, from git (land.s7)


# ---------------------------------------------------------------- A: One Island (Kindle Road) to Two Island
def route_a():
    """144 by 30. Kindle Road joins the west edge at rows 0 to 16, Two Island the east edge at rows 0 to 16, as today"""
    r = Route(144, 30)
    a = old('SeviiSeaRouteA'); r.paste(a, 0, 0)
    r.clear(rect(22, 14, 12, 3))                                     # a gap in S7's southern reefs: the way down to the key
    r.border('n', 40, 140); r.border('s', 37, 128)    # the sides that lead nowhere stay closed, in rock that steps in and out
    # 1 Driftwood Key, under the old route: grass on cliffs, a beach facing north, a small wood and tall grass
    key = oval(14, 23, 11, 4.6) | oval(24, 25, 6, 3.4) | oval(6, 21, 4, 3)
    r.land(key - oval(19, 19.5, 5, 2.2)); r.beach(oval(19, 19.8, 5.5, 2.3) - rect(0, 0, 144, 18))
    r.wood(4, 20, 3, 2, [1, 0, (1, -1)]); r.tall(oval(15, 24, 4, 1.6) | oval(24, 25.5, 3, 1.3) | oval(11, 22, 2, 1)); r.tree(28, 22)
    r.border('w', 17, 30); r.border('s', 0, 37); r.islet(oval(3, 26, 2.5, 2.5))
    # 2 the tide flats: wide shallows to wade through, sand and rock standing in them, channels to swim
    flats = poly([(40, 5), (46, 9), (50, 16), (56, 20), (62, 18), (66, 23)], 3.4) | oval(50, 10, 5, 3.6) | oval(58, 24, 5, 2.6) | oval(42, 22, 4, 3)
    r.shallows(flats - poly([(44, 17), (49, 24)], 1.2) - poly([(52, 6), (58, 13)], 1.1))
    r.sandbar(oval(50, 10, 3, 1.6) | oval(57, 20, 2.6, 1.3) | oval(42, 22, 2, 1.2)); r.shoal(oval(46, 14, 1.6, 1.2) | oval(62, 24, 2, 1.2))
    r.wall([(64, 2), (64, 12)], 2)                                    # reefs push the swim south, round the flats
    # 3 Gull Isle: a big grass islet with a wood across the middle and one pass through it, steps down to the east beach
    isle = oval(80, 15, 11, 7.5) | oval(73, 19, 5, 4) | oval(87, 9, 5, 3.5) | oval(88, 21, 4, 3)
    r.land(isle); r.beach((oval(69, 15, 2.8, 4.5) | oval(92, 16, 2.6, 4)) - isle)
    r.wood(73, 8, 4, 2, [1, 0, 0, 1]); r.wood(77, 18, 5, 1, [0, (-1, 1), 0, 1, 0]); r.wood(86, 5, 2, 1)
    r.tall(oval(78, 14, 7, 1.4) | oval(86, 15, 3, 1.6) | oval(72, 17, 2, 1.5)); r.steps(90, 22)
    r.wall([(72, 27), (96, 27)], 2); r.wall([(96, 2), (96, 8)], 2)    # round the isle by the north or walk through it
    # 4 the reef garden: small rock islets in a loose ring, spires, a calm patch in the middle
    for c in ((100, 5), (106, 9), (112, 4), (102, 21), (109, 24), (115, 18), (120, 12)): r.islet(oval(c[0], c[1], 2.4, 1.6))
    r.reef((99, 13), (104, 15), (110, 14), (116, 9), (97, 24), (118, 25))
    r.spire((107, 12), (100, 17), (113, 21), (124, 6))
    # 5 the lagoon shallows by Two Island: a long sandbar to land on and an islet with one tree
    r.shallows(poly([(121, 21), (127, 23), (133, 20), (137, 23)], 3) | oval(129, 10, 4.5, 3))
    r.sandbar(poly([(123, 22), (127, 23), (133, 21)], 1.4)); r.land(oval(129, 10, 2.6, 1.8)); r.tree(128, 8)
    r.border('s', 128, 144); r.border('e', 17, 30); r.islet(oval(135, 26, 3, 2))
    r.paste([row[36:] for row in a], 140, 0)                         # S7's last columns, where Two Island joins
    r.who('swimmer_m', 14, 13); r.who('swimmer_f', 25, 11); r.who('tuber_f', 15, 8); r.who('tuber_m', 19, 9)
    r.who('picnicker', 20, 20, 0, 'new'); r.who('bug_catcher', 82, 16, 0, 'new'); r.who('swimmer_f', 55, 15, 0, 'new'); r.who('tuber_f', 128, 22, 0, 'new')
    r.who('swimmer_m', 102, 13, 0, 'new'); r.who('fisherman', 68, 16, 0, 'new')
    r.dive(oval(108, 16, 2.2, 1.5), oval(108, 16, 3.4, 2.4) | way(1.5, (108, 16), (115, 14), (118, 18)))
    r.dive(oval(72, 7, 2, 1.3), oval(72, 7, 3, 2.2) | way(1.4, (72, 7), (79, 9)))
    r.who('ITEM', 22, 8); r.who('ITEM', 8, 7); r.who('ITEM', 88, 9, 0, 'new'); r.who('ITEM', 26, 24, 0, 'new'); r.floor_item(117, 18)
    r.art('parasol_blue', 17, 20); r.art('parasol_red', 21, 19); r.art('palm', 10, 19); r.art('palm_sand', 67, 14); r.art('palm_sand', 92, 15)
    r.player = [(40, 10, 'surf'), (48, 18, 'walk'), (84, 15, 'walk')]
    r.pins = [(1, 14, 22), (2, 50, 13), (3, 80, 11), (4, 108, 17), (5, 130, 22)]
    return r, [(0, y) for y in range(17)], [(143, y) for y in range(17)]


# ---------------------------------------------------------------- B: Two Island to Three Isle Port
def route_b():
    """84 by 64. Two Island joins the top edge at x 0 to 45 as today; Three Isle Port moves to the east edge at rows 42 to 63"""
    r = Route(84, 64)
    b = old('SeviiSeaRouteB'); r.paste(b, 0, 0)
    r.clear(rect(32, 12, 4, 10))                                     # S7's east edge was the port: now the sea goes on
    # Two Island's cliffs run on along the top, then step down to the water
    r.islet(rect(34, 0, 14, 8) | oval(42, 8, 6, 3)); r.land(rect(48, 0, 16, 6) | oval(56, 7, 8, 3.2)); r.beach(oval(57, 11.4, 5, 1.6) - rect(0, 0, 84, 10))
    r.wood(50, 1, 5, 1, [0, 1, 0, 1, 0]); r.tall(oval(58, 6, 3, 1.4)); r.steps(54, 9)
    r.border('n', 64, 84); r.islet(oval(77, 10, 5, 3))
    # 1 the long channel east under the cliffs: shallows along the foot, rock shoals in them
    r.shallows(poly([(38, 14), (48, 15), (58, 14), (66, 17)], 2.4)); r.shoal(oval(46, 15, 1.6, 1.1) | oval(60, 15, 1.5, 1.1))
    r.spire((52, 19), (40, 20)); r.reef((44, 21), (56, 22), (63, 20))
    # 2 Kin Isle, the big island to the south-west: cliffs, a wood with a pass through it, a beach that faces the channel
    kin = oval(22, 42, 18, 14) | oval(10, 30, 8, 5) | oval(36, 52, 9, 7) | oval(12, 50, 9, 7)
    r.land(kin); r.beach(oval(38, 32, 4, 5) - kin | oval(44, 45, 3, 6) - kin)
    r.wood(4, 33, 6, 3, [0, 1, 0, 2, 1, 0]); r.wood(22, 44, 6, 2, [1, 0, 0, 1, 0, 1]); r.wood(8, 52, 5, 1)
    r.tall(oval(26, 37, 8, 2.2) | oval(16, 49, 4, 2) | oval(34, 50, 4, 2)); r.steps(40, 57); r.tree(30, 31); r.tree(18, 28)
    r.wall([(0, 22), (30, 22)], 3)                                    # S7's southern reefs stay, the isle's shore under them
    # 3 the turn south: a maze of rock islets and spires, the deep channel through the middle
    for c in ((60, 26), (70, 30), (56, 36), (75, 40), (62, 46)): r.islet(oval(c[0], c[1], 3, 2))
    r.spire((66, 24), (52, 30), (78, 26), (68, 38), (58, 42), (72, 48)); r.reef((50, 26), (64, 33), (80, 34), (54, 48))
    # 4 the flats before the port: shallows wide enough to wade the last stretch, a sandbar and a rock in them
    r.shallows(oval(64, 56, 10, 4.5) | oval(56, 60, 5, 2.6)); r.sandbar(oval(64, 56, 5, 1.6)); r.shoal(oval(71, 58, 1.8, 1.2))
    r.border('s', 0, 80); r.border('e', 12, 42); r.border('w', 22, 64)
    r.paste([row[32:] for row in b], 80, 42)                          # S7's last columns, where the port joins
    r.who('swimmer_f', 11, 15); r.who('swimmer_m', 7, 8); r.who('swimmer_f', 17, 13); r.who('swimmer_m', 31, 16)
    r.who('hiker', 26, 38, 0, 'new'); r.who('swimmer_m', 52, 17, 0, 'new'); r.who('swimmer_f', 64, 40, 0, 'new'); r.who('fisherman', 63, 56, 0, 'new')
    r.who('swimmer_f', 70, 35, 0, 'new'); r.who('picnicker', 14, 42, 0, 'new')
    r.dive(oval(66, 42, 2, 1.4), oval(66, 42, 3, 2.2) | way(1.5, (66, 42), (72, 44), (76, 50)))
    r.dive(oval(51, 57, 2, 1.3), oval(51, 57, 3, 2.2) | way(1.4, (51, 57), (46, 53)))
    r.sandbar(oval(76, 44, 2.2, 1.3))                                # a sandbar with an item on it, among the islets
    r.who('ITEM', 6, 17); r.who('ITEM', 12, 50, 0, 'new'); r.who('ITEM', 76, 44, 0, 'new'); r.floor_item(76, 50)
    r.art('tree_pair', 61, 5); r.art('tree_small', 49, 4); r.art('boulders', 29, 54); r.art('tree_small', 36, 31)
    r.player = [(42, 15, 'walk'), (66, 30, 'surf'), (30, 40, 'walk')]
    r.pins = [(1, 50, 13), (2, 22, 40), (3, 64, 34), (4, 62, 54)]
    return r, [(x, 0) for x in range(13)], [(83, y) for y in range(42, 64)]


# ---------------------------------------------------------------- C: Four Island to Five Island
def route_c():
    """100 by 72. Four Island joins the top edge at x 0 to 37 as today (offset -10); C's second map joins the east edge, rows 44 to 65"""
    r = Route(100, 72)
    c = old('SeviiSeaRouteC'); r.paste(c, 0, 0)
    r.clear({(x, y) for x, y in rect(36, 6, 4, 18) | rect(26, 20, 10, 4) if c[y][x] not in (0x14E, 0x14F)})   # S7's east edge was Five Island, and a gap in its south reefs; its dark patch there stays
    # beyond Four Island the top is a coast of its own: a grass shelf with woods, a beach you can land on
    r.land(rect(38, 0, 40, 4) | oval(56, 5, 14, 4) | rect(78, 0, 16, 10) | oval(84, 12, 8, 5)); r.beach(oval(60, 10, 7, 2.4) - rect(0, 0, 100, 8))
    r.wood(40, 1, 8, 1, [0, 1, 0, 0, 1, 0, 1, 0]); r.wood(80, 2, 6, 2, [0, 1, 1, 0, 2, 1]); r.tall(oval(66, 6, 5, 1.6)); r.tree(74, 4)
    # 1 the long sand spit: a curve of sand with wide shallows round it, to walk most of the way east
    r.shallows(poly([(42, 16), (52, 19), (62, 18), (72, 22), (76, 30)], 4)); r.sandbar(poly([(44, 17), (52, 19.5), (61, 18.5), (70, 22), (74, 28)], 1.6))
    r.shoal(oval(66, 16, 1.6, 1.1)); r.spire((48, 24), (58, 25), (80, 20))
    # 2 Hoppip Isle, south-west: a meadow on cliffs, tall grass all round a small wood, a pass from the north beach to the east
    hop = oval(20, 44, 17, 11) | oval(12, 58, 10, 6)
    r.land(hop); r.beach(oval(24, 33, 7, 2.6) - hop | oval(38, 48, 2.6, 5) - hop)
    r.wood(14, 40, 4, 2, [1, 0, 0, 1]); r.wood(4, 54, 4, 2, [0, 1, 0, 1]); r.tall(oval(26, 44, 7, 3) | oval(12, 50, 6, 2) | oval(20, 60, 5, 2.4)); r.steps(30, 54)
    # 3 the long reach south: open water, a line of small islets, a ring of reefs round a calm spot
    for p in ((54, 34), (62, 42), (52, 50), (70, 50)): r.islet(oval(p[0], p[1], 2.6, 1.8))
    r.wall([(78, 34), (90, 38), (92, 44)], 2); r.reef((58, 30), (66, 36), (46, 40), (44, 56), (60, 58)); r.spire((74, 42), (48, 46), (66, 60))
    # 4 the flats off Five Island: walk through braided shallows, swim the channels between
    r.shallows((oval(80, 58, 10, 5) | oval(70, 66, 7, 3)) - poly([(74, 52), (80, 70)], 1.2)); r.sandbar(oval(84, 58, 4, 1.6) | oval(68, 66, 3, 1.2))
    r.border('s', 0, 100); r.border('w', 24, 72); r.border('e', 0, 44); r.border('e', 66, 72); r.islet(oval(90, 30, 4, 4))
    r.who('swimmer_m', 11, 10); r.who('swimmer_f', 29, 9); r.who('swimmer_m', 34, 14); r.who('fisherman', 16, 16); r.who('fisherman', 22, 4)
    r.who('picnicker', 24, 46, 0, 'new'); r.who('fisherman', 60, 19, 0, 'new'); r.who('swimmer_f', 62, 46, 0, 'new'); r.who('tuber_m', 84, 59, 0, 'new')
    r.who('hiker', 10, 47, 0, 'new'); r.who('swimmer_m', 88, 50, 0, 'new')
    r.dive(oval(68, 45, 2, 1.4), oval(68, 45, 3, 2.2) | way(1.5, (68, 45), (74, 47), (78, 43)))
    r.dive(oval(84, 40, 2, 1.3), oval(84, 40, 3, 2.2) | way(1.4, (84, 40), (78, 43)))
    r.who('ITEM', 25, 18); r.who('ITEM', 24, 5); r.who('ITEM', 8, 60, 0, 'new'); r.who('ITEM', 90, 12, 0, 'new'); r.floor_item(78, 43)
    r.art('palm_sand', 37, 47); r.art('palm', 22, 33); r.art('parasol_green', 58, 12); r.art('tree_pair', 30, 45)
    r.player = [(50, 19, 'walk'), (60, 40, 'surf'), (26, 46, 'walk')]
    r.pins = [(1, 56, 18), (2, 20, 44), (3, 60, 40), (4, 80, 60)]
    return r, [(x, 0) for x in range(0, 38)], [(99, y) for y in range(44, 66)]


# ---------------------------------------------------------------- D: Seven Island to Six Island
def route_d():
    """120 by 54. S7's route moves 80 squares east, so Six Island and Whirl Sea keep their joins (Whirl Sea's offset goes to 80). D's second map joins the west edge, rows 10 to 43"""
    r = Route(120, 54)
    d = old('SeviiSeaRouteD'); r.paste(d, 80, 0)
    r.clear(rect(80, 0, 2, 14))                                       # S7's west edge was Seven Island
    r.border('n', 0, 80); r.border('s', 0, 80)                      # (no rocks on the west: D's first map has its line at the seam)
    # 1 Rookery Rocks: a scatter of dark rock islets and spires off Seven Island
    for p in ((10, 20), (16, 8), (22, 27), (8, 35), (28, 14)): r.islet(oval(p[0], p[1], 3.2, 2.4) | oval(p[0] + 1.5, p[1] + 1, 2.6, 2))
    r.spire((14, 30), (20, 4), (6, 42), (26, 22), (32, 6)); r.reef((12, 14), (18, 18), (24, 34), (10, 46), (30, 40))
    # 2 Raven Isle: a dark wood on a high islet, one way through it, tall grass in the clearing
    rav = oval(46, 24, 12, 9) | oval(38, 32, 6, 4) | oval(54, 14, 6, 4)
    r.land(rav); r.beach(oval(34, 22, 2.6, 4) - rav | oval(58, 30, 3, 3) - rav)
    r.wood(36, 16, 9, 2, [2, 1, 0, 0, 1, 0, 0, 1, 2]); r.wood(42, 27, 6, 1, [0, 1, 0, 0, 1, 0]); r.tall(oval(48, 24, 6, 1.6) | oval(40, 32, 3, 1.5) | oval(55, 15, 3, 1.4)); r.tree(51, 12); r.steps(48, 31)
    # 3 the slack water: shallows strung between rocks, a sandbar, rock standing in the shallows
    r.shallows(poly([(30, 46), (42, 44), (54, 46), (66, 42), (74, 46)], 3)); r.sandbar(oval(54, 46, 4, 1.4)); r.shoal(oval(42, 44, 1.6, 1.1) | oval(68, 42, 1.6, 1.1))
    # 4 the narrows before S7's water: two reef lines leave one gap to swim
    r.wall([(66, 2), (66, 14)], 2); r.wall([(66, 22), (66, 34)], 2); r.islet(oval(72, 10, 4, 3) | oval(73, 11, 3, 2.5) | oval(74, 28, 3, 3))
    r.spire((62, 6), (70, 18), (76, 38))
    r.who('swimmer_m', 100, 11); r.who('swimmer_f', 102, 18); r.who('swimmer_m', 104, 8); r.who('swimmer_f', 102, 44); r.who('swimmer_f', 112, 23)
    r.who('black_belt', 46, 22, 0, 'new'); r.who('swimmer_m', 20, 12, 0, 'new'); r.who('swimmer_f', 52, 42, 0, 'new'); r.who('fisherman', 33, 22, 0, 'new')
    r.who('swimmer_f', 28, 31, 0, 'new'); r.who('hiker', 40, 30, 0, 'new')
    r.dive(oval(20, 40, 2, 1.4), oval(20, 40, 3, 2.2) | way(1.5, (20, 40), (14, 44)))
    r.dive(oval(63, 24, 1.6, 1.4), oval(63, 24, 2.6, 2.2) | way(1.4, (63, 24), (63, 30)))
    r.sandbar(oval(8, 30, 2.2, 1.3))                                 # a sandbar with an item on it, by Rookery Rocks
    r.who('ITEM', 114, 46); r.who('ITEM', 56, 14, 0, 'new'); r.who('ITEM', 8, 30, 0, 'new'); r.floor_item(14, 44)
    r.art('boulders', 57, 32)
    r.player = [(8, 12, 'surf'), (46, 25, 'walk'), (66, 18, 'surf')]
    r.pins = [(1, 16, 24), (2, 46, 20), (3, 50, 44), (4, 66, 18)]
    return r, [(0, y) for y in range(10, 44)], [(119, y) for y in range(8)]


# ---------------------------------------------------------------- C2: C's second map, on to Five Island
def route_c2():
    """100 by 72. C joins the west edge at rows 44 to 65 (offset 0); Five Island the east edge at rows 20 to 37 (offset 20)"""
    r = Route(100, 72)
    c = old('SeviiSeaRouteC'); r.paste([[WATER if v in (0x14E, 0x14F) else v for v in row[36:]] for row in c[6:]], 96, 20)   # S7's last columns, where Five Island joins (its rows 0 to 17); the end of a dark patch stays on C
    r.border('n', 0, 96)                                            # (no rocks on the west: C's own line stands across the seam); r.border('s', 0, 100)
    r.border('e', 0, 20); r.border('e', 38, 72)
    # 1 the wades: braided shallows to walk, sandbars, rock standing in them, channels to swim
    r.shallows((poly([(2, 54), (10, 50), (18, 56), (26, 50), (32, 46)], 4) | oval(14, 62, 8, 3.5)) - poly([(20, 44), (22, 66)], 1.2))
    r.sandbar(oval(10, 51, 3, 1.4) | oval(26, 50, 3, 1.3) | oval(12, 62, 3, 1.2)); r.shoal(oval(16, 58, 1.6, 1.1) | oval(30, 47, 1.6, 1.1))
    # 2 the Twin Isles: two islets on cliffs a channel apart. Land on a beach, cross the grass, swim the channel
    w = oval(42, 48, 9, 7) | oval(37, 56, 5, 4); e = oval(61, 38, 8, 6) | oval(64, 46, 5, 4)
    r.land(w); r.beach(oval(33, 44, 3, 3) - w | oval(50, 54, 3, 2.4) - w); r.land(e); r.beach(oval(55, 47, 3, 2.4) - e | oval(70, 36, 2.6, 3) - e)
    r.wood(37, 42, 4, 2, [1, 0, 0, 1]); r.tall(oval(44, 50, 4, 1.6) | oval(38, 56, 2.6, 1.4)); r.wood(56, 32, 5, 1, [1, 0, 0, 0, 1]); r.tall(oval(62, 40, 4, 1.5)); r.tree(66, 45)
    # 5 Gannet Rocks, north-west: a ring of rock islets round shallows with a sandbar, and a reef line to swim round
    for p in ((14, 14), (24, 10), (34, 16), (22, 26), (10, 30)): r.islet(oval(p[0], p[1], 3, 2) | oval(p[0] + 1.4, p[1] + 1, 2.4, 1.8))
    r.shallows(oval(22, 18, 6, 3.6)); r.sandbar(oval(22, 18, 2.6, 1.2)); r.shoal(oval(18, 20, 1.4, 1))
    r.wall([(40, 24), (52, 30), (60, 22)], 2); r.spire((46, 12), (56, 8), (62, 16), (30, 34))
    # 3 the kelp reach: open water, reefs round two dark patches
    r.reef((70, 52), (80, 52), (90, 56), (72, 64)); r.spire((84, 50), (78, 66), (92, 62))
    r.dive(oval(76, 58, 2.4, 1.6), oval(76, 58, 3.6, 2.6) | way(1.6, (76, 58), (82, 62), (86, 64)) | oval(86, 64, 2.8, 2))
    r.dive(oval(86, 64, 1.8, 1.2), set())
    # 4 Five's rocks: rock islets and spires before Five Island, a sandbar in shallows under its cliffs
    for p in ((72, 26), (80, 18), (86, 30), (76, 34)): r.islet(oval(p[0], p[1], 3, 2) | oval(p[0] + 1.4, p[1] + 1, 2.4, 1.8))
    r.spire((70, 18), (90, 14), (66, 28)); r.shallows(oval(90, 38, 5, 2.4)); r.sandbar(oval(90, 38, 2.4, 1.1))
    r.wall([(52, 72), (52, 8)], 3); r.wall([(84, 0), (84, 54)], 3)   # two long reef lines: north round the first, south round the second, then up under Five's cliffs
    r.who('tuber_f', 10, 51, 0, 'new'); r.who('picnicker', 42, 49, 0, 'new'); r.who('bug_catcher', 62, 41, 0, 'new'); r.who('fisherman', 55, 47, 0, 'new')
    r.who('swimmer_m', 80, 55, 0, 'new'); r.who('swimmer_f', 80, 26, 0, 'new')
    r.who('ITEM', 39, 47, 0, 'new'); r.who('ITEM', 67, 39, 0, 'new'); r.floor_item(84, 63)
    r.art('palm_sand', 33, 44); r.art('tree_pair', 47, 51); r.art('boulders', 49, 56); r.art('parasol_red', 70, 38)
    r.player = [(10, 52, 'walk'), (52, 44, 'surf'), (82, 36, 'surf')]
    r.pins = [(1, 14, 54), (2, 50, 42), (3, 78, 60), (4, 80, 24)]
    return r, [(0, y) for y in range(44, 66)], [(99, y) for y in range(20, 38)]


# ---------------------------------------------------------------- D2: D's second map, from Seven Island
def route_d2():
    """120 by 54. Seven Island joins the west edge as today (S7's first columns come too); D joins the east edge at rows 10 to 43"""
    r = Route(120, 54)
    d = old('SeviiSeaRouteD'); r.paste([row[:3] for row in d], 0, 0)
    r.border('n', 3, 120); r.border('s', 3, 120); r.border('e', 0, 10); r.border('e', 44, 54)
    # 1 Seven's lee: shallows with a sandbar off Seven Island, a rock in them
    r.shallows(oval(15, 17, 9, 4.4)); r.sandbar(oval(14, 17, 3.6, 1.4)); r.shoal(oval(22, 15, 1.6, 1.1))
    # 2 Tern Isle: grass on cliffs, a wood along the north, tall grass, beaches west and south
    t = oval(42, 21, 11, 8) | oval(52, 28, 5, 4) | oval(34, 27, 4, 3)
    r.land(t); r.beach(oval(29, 17, 2.6, 3.6) - t | oval(46, 31, 4, 2) - t)
    r.wood(33, 13, 6, 2, [1, 0, 0, 1, 0, 1]); r.tall(oval(42, 23, 5, 1.6) | oval(52, 28, 2.4, 1.4) | oval(34, 27, 2, 1.2))
    # 3 the sound: three reef lines to swim round, two dark patches
    r.wall([(64, 0), (64, 26)], 2); r.wall([(76, 26), (76, 54)], 2); r.wall([(88, 0), (88, 28)], 2)
    r.islet(oval(70, 12, 3, 2) | oval(82, 40, 2.6, 1.8))
    r.dive(oval(70, 40, 2.4, 1.6), oval(70, 40, 3.6, 2.6) | way(1.5, (70, 40), (73, 46)))
    r.dive(oval(82, 14, 2.2, 1.5), oval(82, 14, 3.2, 2.4) | way(1.4, (82, 14), (84, 20)))
    # 5 the skerries: rock in shallows south of Tern Isle, small islets and spires
    r.shallows(poly([(10, 42), (22, 40), (34, 44), (48, 41), (58, 44)], 3)); r.shoal(oval(22, 41, 2, 1.2) | oval(48, 42, 2, 1.2)); r.sandbar(oval(34, 44, 3, 1.2))
    for p in ((14, 30), (40, 36), (58, 34)): r.islet(oval(p[0], p[1], 2.6, 1.8))
    r.spire((28, 34), (8, 24), (52, 48)); r.reef((20, 28), (64, 38))
    # 4 the driftwood flats: wide shallows before D, a sandbar, an islet with one tree
    r.shallows(oval(104, 38, 10, 5) - poly([(98, 30), (102, 48)], 1.1)); r.sandbar(oval(107, 38, 4, 1.4)); r.shoal(oval(112, 42, 1.6, 1.1))
    r.land(oval(108, 21, 4, 3)); r.beach(oval(108, 25, 3, 1.4) - oval(108, 21, 4, 3)); r.tree(107, 18)
    r.who('swimmer_f', 14, 10, 0, 'new'); r.who('tuber_m', 14, 17, 0, 'new'); r.who('picnicker', 42, 24, 0, 'new'); r.who('hiker', 52, 27, 0, 'new')
    r.who('swimmer_m', 70, 30, 0, 'new'); r.who('fisherman', 106, 38, 0, 'new')
    r.who('ITEM', 37, 26, 0, 'new'); r.who('ITEM', 110, 22, 0, 'new'); r.floor_item(84, 20)
    r.art('tree_small', 47, 18); r.art('boulders', 45, 32); r.art('palm_sand', 29, 17)
    r.player = [(8, 8, 'surf'), (40, 24, 'walk'), (82, 32, 'surf')]
    r.pins = [(1, 15, 20), (2, 42, 18), (3, 76, 20), (4, 104, 36)]
    return r, [(0, y) for y in range(4, 14)], [(119, y) for y in range(10, 44)]


ROUTES = {'A': ('One Island to Two Island', 'SeviiSeaRouteA', route_a), 'B': ('Two Island to Three Isle Port', 'SeviiSeaRouteB', route_b),
          'C': ('Four Island to Five Island, first map', 'SeviiSeaRouteC', route_c), 'C2': ('Four Island to Five Island, second map', 'SeviiSeaRouteC2', route_c2),
          'D2': ('Seven Island to Six Island, first map', 'SeviiSeaRouteD2', route_d2), 'D': ('Seven Island to Six Island, second map', 'SeviiSeaRouteD', route_d)}


SEAM = {'C2': {(0, y) for y in range(72)}, 'D': {(0, y) for y in range(54)}}   # the edge the neighbour's rocks close
EXTRA_JOINS = {'D': {(x, 0) for x in range(80, 120)}, 'B': {(x, 0) for x in range(0, 46)}}   # Whirl Sea north of S7's water; Two Island along B's top


def build(k):
    """the route, finished, with any open stretch of map edge outside the joins closed by small rocks on the edge itself"""
    name, m, f = ROUTES[k]; r, west, east = f(); r.finish()
    joins = set(west) | set(east) | EXTRA_JOINS.get(k, set()) | SEAM.get(k, set()); g = r.g
    free = lambda x, y: all(0 <= x + i < r.w and 0 <= y + j < r.h and g[y + j][x + i] in WATER_IDS | {WATER} for i in (0, 1) for j in (0, 1))   # open sea, or a cliff's shadow on it
    for x in range(0, r.w - 1, 2):                                   # land running off the top edge: the bottoms of trees standing beyond it, as FRLG closes a coast
        if x + 1 < r.w and all(g[0][x + i] in (GRASS, TALL) and g[1][x + i] in (GRASS, TALL) for i in (0, 1)) and not {(x, 0), (x + 1, 0)} & joins:
            g[0][x], g[0][x + 1], g[1][x], g[1][x + 1] = 0x1D4, 0x1D5, 0x1DC, 0x1DD
    for _ in range(12):
        seen = r.reach([c for c in west if r.open(*c)])
        leak = [c for c in seen if (c[0] in (0, r.w - 1) or c[1] in (0, r.h - 1)) and c not in joins and (surf(g[c[1]][c[0]]) or g[c[1]][c[0]] in WATER_IDS)]
        if not leak: break
        for x, y in leak:
            x, y = min(x, r.w - 2), min(y, r.h - 2)
            for a, b in sorted(((x + i, y + j) for i in (0, -1, 1, -2) for j in (0, -1, 1, -2)), key=lambda c: abs(c[0] - x) + abs(c[1] - y)):
                if a >= 0 and b >= 0 and free(a, b) and not ({(a, b), (a + 1, b), (a, b + 1), (a + 1, b + 1)} & joins): stamp(g, a, b, [[0x175, 0x176], [0x17D, 0x17E]]); break
    return r, west, east


def check(k):
    name, m, f = ROUTES[k]; r, west, east = build(k)
    a = [c for c in west if r.open(*c)]; b = [c for c in east if r.open(*c)]
    seen = r.reach(a); ok = any(c in seen for c in b)
    lost = {(x, y) for y in range(r.h) for x in range(r.w) if r.open(x, y) and (x, y) not in seen}
    joins = set(west) | set(east) | EXTRA_JOINS.get(k, set()) | SEAM.get(k, set())
    leak = sorted(c for c in seen if (c[0] in (0, r.w - 1) or c[1] in (0, r.h - 1)) and c not in joins)
    if leak: print('  ', k, len(leak), 'edge squares you can reach outside the joins, e.g.', leak[:8])
    r.leak = leak; r.joins = (west, east)
    B = behaviour(); arts = getattr(r, 'arts', [])
    for n, x, y, *_ in r.people:
        v = r.g[y][x]; b = B[v] & 0xFF if v < 512 else -1
        if n == 'ITEM': ok_ = r.open(x, y)
        elif n.startswith('swimmer'): ok_ = surf(v)
        else: ok_ = r.open(x, y) and not surf(v)
        if not ok_ or (x, y) not in seen and (x, y) not in lost: print('  ', k, n, 'at', x, y, 'stands on', hex(v), hex(b))
    import supplied
    for n, x, y in arts:
        im = supplied.cut(n); w = im.width // 16
        if any(surf(r.g[y][x + i]) or r.g[y][x + i] in WATER_IDS for i in range(w)): print('  ', k, n, 'at', x, y, 'stands in the sea')
    print(k, r.w, r.h, 'size ok' if (r.w + 15) * (r.h + 14) <= 10240 else 'TOO BIG', 'through' if ok else 'NO WAY THROUGH', 'cut off', len(lost))
    return r, lost


if __name__ == '__main__':
    for k in sys.argv[1:] or ROUTES:
        r, lost = check(k)
        im = draw(r.g, T).convert('RGB'); d = ImageDraw.Draw(im)
        for x, y in lost: d.rectangle((x * 16, y * 16, x * 16 + 15, y * 16 + 15), outline=(255, 0, 0))
        im.save('/private/tmp/claude-501/s/382384114712/scratchpad/sv/new_' + k + '.png')


# ---------------------------------------------------------------- the sea floors
OLD_FLOOR = {'A': (0, 0), 'B': (0, 0), 'C': (0, 0), 'D': (80, 0), 'C2': None, 'D2': (0, 0, 3)}   # where S7's floor goes: x, y (and how many columns)


def floor(k, r):
    """the sea floor under r: S7's floor where it was moved to, and a cave under every new dark patch (S7's own pieces,
    sea_maps.under). Returns the metatiles and the squares you can swim"""
    import sea_maps as SM
    old = r.deep & set()
    g = [[UNDER_ROCK] * r.w for _ in range(r.h)]; f = set()
    at = OLD_FLOOR[k]
    if at:
        l, c, _ = s7('Underwater_SeviiSeaRoute' + k[0]); w0 = l['width']; cols = at[2] if len(at) > 2 else w0
        for y in range(l['height']):
            for x in range(cols):
                v = c[y * w0 + x]; X, Y = at[0] + x, at[1] + y
                if 0 <= X < r.w and 0 <= Y < r.h:
                    g[Y][X] = v & 1023
                    if not v >> 10 & 3: f.add((X, Y))
    new = set().union(*[m[1] for m in r.marks if m[0] == 'dive']) if any(m[0] == 'dive' for m in r.marks) else set()
    if new:
        class S: pass
        s = S(); s.w, s.h, s.deep = r.w, r.h, new
        g2, f2 = SM.under(s, getattr(r, 'rooms', set()))
        for y in range(r.h):
            for x in range(r.w):
                if g2[y][x] != UNDER_ROCK and (x, y) not in f: g[y][x] = g2[y][x]
        f |= f2
    return g, f


def check_floor(k, r, g, f):
    """every dark patch has floor under it, every square you can come up from has dark water over it, and no floor is cut off"""
    import sea_maps as SM
    deep = {(x, y) for y in range(r.h) for x in range(r.w) if r.g[y][x] < 512 and behaviour()[r.g[y][x]] & 0xFF == 0x12}
    up = {(x, y) for x, y in f if g[y][x] >= 512 and SM.UND[g[y][x] - 512] not in SM.NOUP and g[y][x] != SM.MOUTH}   # Soval Trench's cave mouth is a door, not a way up
    bad_up = [c for c in up if c not in deep]; no_floor = [c for c in deep if c not in f]
    got = set(c for c in deep if c in f); q = list(got)
    while q:
        x, y = q.pop()
        for c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if c in f and c not in got: got.add(c); q.append(c)
    lost = f - got
    print(f'   {k} floor: {len(f)} squares, {len(deep)} dark squares above, {len(up)} to come up from;',
          'ok' if not (bad_up or no_floor or lost) else f'COME UP UNDER NO WATER {sorted(bad_up)[:4]} NO FLOOR {sorted(no_floor)[:4]} CUT OFF {sorted(lost)[:4]}')
    return not (bad_up or no_floor or lost)
