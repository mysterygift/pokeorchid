"""The four Sevii sea routes, lengthened to match the region map. Read only: draws the mockups, writes no map.

usage: .venv/bin/python -B dev_scripts/sevii_sea_routes/routes.py [A B C D]

Each route keeps S7's map whole (its sandbars, reefs, dive spots, the lagoon you dive into, Trainers and items), pasted
in at the end that joins the first island, so that join and the sea floor under it don't move. The new water is drawn
beyond it. Every square is one the game already has (see land.py).
"""
import sys
from land import *                                                   # noqa: F403

T = Tiles('sevii_islands')


def old(name): return grid(name)


# ---------------------------------------------------------------- A: One Island (Kindle Road) to Two Island
def route_a():
    """144 by 30. Kindle Road joins the west edge at rows 0 to 16, Two Island the east edge at rows 0 to 16, as today"""
    r = Route(144, 30)
    a = old('SeviiSeaRouteA'); r.paste(a, 0, 0)
    r.clear(rect(22, 14, 12, 3))                                     # a gap in S7's southern reefs: the way down to the key
    r.wall([(40, 0), (140, 0)]); r.wall([(36, 28), (128, 28)])        # the sides that lead nowhere stay closed
    # 1 Driftwood Key, under the old route: grass on cliffs, a beach facing north, a small wood and tall grass
    key = oval(14, 23, 11, 4.6) | oval(24, 25, 6, 3.4) | oval(6, 21, 4, 3)
    r.land(key - oval(19, 19.5, 5, 2.2)); r.beach(oval(19, 19.8, 5.5, 2.3) - rect(0, 0, 144, 18))
    r.wood(4, 20, 3, 2, [1, 0, (1, -1)]); r.tall(oval(15, 24, 4, 1.6) | oval(24, 25.5, 3, 1.3) | oval(11, 22, 2, 1)); r.tree(28, 22)
    r.islet(rect(0, 17, 2, 13) | rect(0, 28, 37, 2) | oval(3, 26, 2.5, 2.5))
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
    r.islet(rect(128, 26, 16, 4) | rect(140, 17, 4, 13) | oval(135, 26, 3, 2))
    r.paste([row[36:] for row in a], 140, 0)                         # S7's last columns, where Two Island joins
    r.who('swimmer_m', 14, 13); r.who('swimmer_f', 25, 11); r.who('tuber_f', 15, 8); r.who('tuber_m', 19, 9)
    r.who('picnicker', 20, 20, 0, 'new'); r.who('bug_catcher', 82, 16, 0, 'new'); r.who('swimmer_f', 54, 17, 0, 'new'); r.who('tuber_f', 128, 22, 0, 'new')
    r.who('ITEM', 22, 8); r.who('ITEM', 8, 7); r.who('ITEM', 88, 9, 0, 'new'); r.who('ITEM', 26, 24, 0, 'new')
    r.art('parasol_blue', 15, 16); r.art('parasol_red', 20, 15); r.art('palm', 9, 16); r.art('palm_sand', 66, 11); r.art('palm_sand', 91, 12); r.art('sailboat', 133, 12)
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
    r.islet(rect(64, 0, 20, 5) | rect(70, 5, 14, 4) | oval(77, 10, 5, 3))
    # 1 the long channel east under the cliffs: shallows along the foot, rock shoals in them
    r.shallows(poly([(38, 14), (48, 15), (58, 14), (66, 17)], 2.4)); r.shoal(oval(46, 15, 1.6, 1.1) | oval(60, 15, 1.5, 1.1))
    r.spire((52, 19), (40, 20)); r.reef((44, 21), (56, 22), (63, 20))
    # 2 Kin Isle, the big island to the south-west: cliffs, a wood with a pass through it, a beach that faces the channel
    kin = oval(22, 42, 18, 14) | oval(10, 30, 8, 5) | oval(36, 52, 9, 7) | rect(0, 26, 14, 38) | rect(0, 54, 46, 10) | oval(12, 50, 10, 8)
    r.land(kin); r.beach(oval(38, 32, 4, 5) - kin | oval(44, 45, 3, 6) - kin)
    r.wood(4, 33, 6, 3, [0, 1, 0, 2, 1, 0]); r.wood(22, 44, 6, 2, [1, 0, 0, 1, 0, 1]); r.wood(8, 52, 5, 1)
    r.tall(oval(26, 37, 8, 2.2) | oval(16, 49, 4, 2) | oval(34, 50, 4, 2)); r.steps(40, 57); r.tree(30, 31); r.tree(18, 28)
    r.wall([(0, 22), (30, 22)], 3)                                    # S7's southern reefs stay, the isle's shore under them
    # 3 the turn south: a maze of rock islets and spires, the deep channel through the middle
    for c in ((60, 26), (70, 30), (56, 36), (75, 40), (62, 46)): r.islet(oval(c[0], c[1], 3, 2))
    r.spire((66, 24), (52, 30), (78, 26), (68, 38), (58, 42), (72, 48)); r.reef((50, 26), (64, 33), (80, 34), (54, 48))
    # 4 the flats before the port: shallows wide enough to wade the last stretch, a sandbar and a rock in them
    r.shallows(oval(64, 56, 10, 4.5) | oval(56, 60, 5, 2.6)); r.sandbar(oval(64, 56, 5, 1.6)); r.shoal(oval(71, 58, 1.8, 1.2))
    r.islet(rect(46, 62, 34, 2) | rect(80, 22, 4, 20))
    r.paste([row[32:] for row in b], 80, 42)                          # S7's last columns, where the port joins
    r.who('swimmer_f', 11, 15); r.who('swimmer_m', 7, 8); r.who('swimmer_f', 17, 13); r.who('swimmer_m', 31, 16)
    r.who('hiker', 26, 38, 0, 'new'); r.who('swimmer_m', 54, 15, 0, 'new'); r.who('swimmer_f', 64, 40, 0, 'new'); r.who('fisherman', 63, 56, 0, 'new')
    r.who('ITEM', 6, 17); r.who('ITEM', 12, 50, 0, 'new'); r.who('ITEM', 76, 44, 0, 'new')
    r.art('tree_pair', 61, 0); r.art('tree_small', 47, 3); r.art('boulders', 28, 51); r.art('tree_small', 36, 30)
    r.player = [(42, 15, 'walk'), (66, 30, 'surf'), (30, 40, 'walk')]
    r.pins = [(1, 50, 13), (2, 22, 40), (3, 64, 34), (4, 62, 54)]
    return r, [(x, 0) for x in range(13)], [(83, y) for y in range(42, 64)]


# ---------------------------------------------------------------- C: Four Island to Five Island
def route_c():
    """100 by 72. Four Island joins the top edge at x 0 to 37 as today (offset -10); Five Island moves to the east edge, rows 52 to 71"""
    r = Route(100, 72)
    c = old('SeviiSeaRouteC'); r.paste(c, 0, 0)
    r.clear(rect(36, 6, 4, 18) | rect(26, 20, 10, 4))                # S7's east edge was Five Island, and a gap in its south reefs
    # beyond Four Island the top is a coast of its own: a grass shelf with woods, a beach you can land on
    r.land(rect(38, 0, 40, 4) | oval(56, 5, 14, 4) | rect(78, 0, 22, 10) | oval(86, 12, 10, 6)); r.beach(oval(60, 10, 7, 2.4) - rect(0, 0, 100, 8))
    r.wood(40, 1, 8, 1, [0, 1, 0, 0, 1, 0, 1, 0]); r.wood(82, 2, 7, 2, [0, 1, 1, 0, 2, 1, 0]); r.tall(oval(66, 6, 5, 1.6)); r.tree(74, 4)
    # 1 the long sand spit: a curve of sand with wide shallows round it, to walk most of the way east
    r.shallows(poly([(42, 16), (52, 19), (62, 18), (72, 22), (76, 30)], 4)); r.sandbar(poly([(44, 17), (52, 19.5), (61, 18.5), (70, 22), (74, 28)], 1.6))
    r.shoal(oval(66, 16, 1.6, 1.1)); r.spire((48, 24), (58, 25), (80, 20))
    # 2 Hoppip Isle, south-west: a meadow on cliffs, tall grass all round a small wood, a pass from the north beach to the east
    hop = oval(20, 44, 17, 11) | oval(12, 58, 10, 7) | rect(0, 26, 10, 46) | rect(0, 64, 40, 8)
    r.land(hop); r.beach(oval(24, 33, 7, 2.6) - hop | oval(38, 48, 2.6, 5) - hop)
    r.wood(14, 40, 4, 2, [1, 0, 0, 1]); r.wood(4, 54, 4, 2, [0, 1, 0, 1]); r.tall(oval(26, 44, 7, 3) | oval(12, 50, 6, 2) | oval(20, 60, 5, 2.4)); r.steps(30, 54)
    # 3 the long reach south: open water, a line of small islets, a ring of reefs round a calm spot
    for p in ((54, 34), (62, 42), (52, 50), (70, 50)): r.islet(oval(p[0], p[1], 2.6, 1.8))
    r.wall([(78, 34), (90, 38), (92, 44)], 2); r.reef((58, 30), (66, 36), (46, 40), (44, 56), (60, 58)); r.spire((74, 42), (48, 46), (66, 60))
    # 4 the flats off Five Island: walk through braided shallows, swim the channels between
    r.shallows((oval(80, 58, 10, 5) | oval(70, 66, 7, 3)) - poly([(74, 52), (80, 70)], 1.2)); r.sandbar(oval(84, 58, 4, 1.6) | oval(68, 66, 3, 1.2))
    r.islet(rect(36, 70, 60, 2) | rect(96, 8, 4, 44) | oval(92, 30, 4, 4))
    r.paste([row[36:] for row in c[6:]], 96, 52)                     # S7's last columns, where Five Island joins (its rows 0 to 17)
    r.who('swimmer_m', 11, 10); r.who('swimmer_f', 29, 9); r.who('swimmer_m', 34, 14); r.who('fisherman', 16, 16); r.who('fisherman', 22, 4)
    r.who('picnicker', 24, 46, 0, 'new'); r.who('fisherman', 60, 19, 0, 'new'); r.who('swimmer_f', 62, 46, 0, 'new'); r.who('tuber_m', 84, 59, 0, 'new')
    r.who('ITEM', 25, 18); r.who('ITEM', 24, 5); r.who('ITEM', 8, 60, 0, 'new'); r.who('ITEM', 90, 12, 0, 'new')
    r.art('palm_sand', 36, 44); r.art('palm', 21, 30); r.art('parasol_green', 57, 15); r.art('sailboat', 86, 47); r.art('tree_pair', 30, 40)
    r.player = [(50, 19, 'walk'), (60, 40, 'surf'), (26, 46, 'walk')]
    r.pins = [(1, 56, 18), (2, 20, 44), (3, 60, 40), (4, 80, 60)]
    return r, [(x, 0) for x in range(0, 38)], [(99, y) for y in range(52, 72)]


# ---------------------------------------------------------------- D: Seven Island to Six Island
def route_d():
    """120 by 54. S7's route moves 80 squares east, so Six Island and Whirl Sea keep their joins (Whirl Sea's offset goes to 80)"""
    r = Route(120, 54)
    d = old('SeviiSeaRouteD'); r.paste(d, 80, 0); r.paste([row[:3] for row in d], 0, 0)
    r.clear(rect(80, 0, 2, 14))                                       # S7's west edge was Seven Island
    r.wall([(4, 0), (80, 0)], 3); r.wall([(4, 52), (80, 52)], 3)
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
    r.who('black_belt', 46, 22, 0, 'new'); r.who('swimmer_m', 20, 12, 0, 'new'); r.who('swimmer_f', 54, 44, 0, 'new'); r.who('fisherman', 33, 22, 0, 'new')
    r.who('ITEM', 114, 46); r.who('ITEM', 56, 14, 0, 'new'); r.who('ITEM', 8, 30, 0, 'new')
    r.art('pine_dark', 50, 9); r.art('pine_dark', 54, 10); r.art('pine', 34, 27); r.art('boulders', 56, 29)
    r.player = [(8, 12, 'surf'), (46, 25, 'walk'), (66, 18, 'surf')]
    r.pins = [(1, 16, 24), (2, 46, 20), (3, 50, 44), (4, 66, 18)]
    return r, [(0, y) for y in range(4, 14)], [(119, y) for y in range(8)]


ROUTES = {'A': ('One Island to Two Island', 'SeviiSeaRouteA', route_a), 'B': ('Two Island to Three Isle Port', 'SeviiSeaRouteB', route_b),
          'C': ('Four Island to Five Island', 'SeviiSeaRouteC', route_c), 'D': ('Seven Island to Six Island', 'SeviiSeaRouteD', route_d)}


def check(k):
    name, m, f = ROUTES[k]; r, west, east = f(); r.finish()
    a = [c for c in west if r.open(*c)]; b = [c for c in east if r.open(*c)]
    seen = r.reach(a); ok = any(c in seen for c in b)
    lost = {(x, y) for y in range(r.h) for x in range(r.w) if r.open(x, y) and (x, y) not in seen}
    print(k, r.w, r.h, 'size ok' if (r.w + 15) * (r.h + 14) <= 10240 else 'TOO BIG', 'through' if ok else 'NO WAY THROUGH', 'cut off', len(lost))
    return r, lost


if __name__ == '__main__':
    for k in sys.argv[1:] or ROUTES:
        r, lost = check(k)
        im = draw(r.g, T).convert('RGB'); d = ImageDraw.Draw(im)
        for x, y in lost: d.rectangle((x * 16, y * 16, x * 16 + 15, y * 16 + 15), outline=(255, 0, 0))
        im.save('/private/tmp/claude-501/s/382384114712/scratchpad/sv/new_' + k + '.png')
