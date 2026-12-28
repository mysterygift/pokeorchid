"""Route 306 (40 x 46, was 30 x 40): the commuters' park between Changu City and Changu Airport. Read only.

  1 city lawn  paving and lamps out of Changu City
  2 the bank   steps up to a grassy rise you walk along, with ledges for people who are late
  3 the pond   down again, round the water
  4 the wood   the last bend, and the airport's own avenue of trees
"""
from land import *
W, H = 40, 46; TS = 'gTileset_TosaRoutes'
JOIN = [{'map': 'MAP_CHANGU_CITY', 'direction': 'up', 'offset': -2}, {'map': 'MAP_CHANGU_AIRPORT', 'direction': 'down', 'offset': 5}]


def edges():
    _, lc, gc, _ = load('ChanguCity'); _, la, ga, _ = load('ChanguAirport'); b = gc[-1]
    return [x - 2 for x in range(lc['width'] - 1) if b[x] in (0x1CE, 0x1C6, 0x1E4, 0x1F2) and 0 <= x - 2 < W - 1], [x + 5 for x in range(la['width'] - 1) if ga[0][x] in (0x1D4, 0x1D6) and 0 <= x + 5 < W - 1]


def build():
    m = Land(W, H, TS, 306); m.exits = [(12, 0, 6), (22, 45, 4)]; top, low = edges()
    m.ground([('bank', 1, [(17, 12), (22, 8), (31, 8), (36, 12), (35, 18), (28, 19), (21, 18), (16, 16)])])
    a, b = m.steps(20, 18); c, d = m.steps(31, 19)
    m.water((12, 28, 6, 4))
    m.open([(12, 0, 4), (12, 5, 4), (9, 11, 4), (11, 17, 3), (b[0], b[1] + 1, 3)], [(12, 5, 2), (20, 4, 2.4), (28, 5, 2), (34, 6, 1.6)], [(a[0], a[1], 4), (26, 13, 5), (c[0], c[1], 4)], [(d[0], d[1] + 1, 3), (32, 26, 3.4), (27, 31, 3), (20, 34, 4), (22, 40, 3), (22, 45, 3)],
           [(10, 17, 2), (5, 23, 2), (5, 31, 3), (10, 36, 3), (18, 35, 3)], [(32, 26, 2.5), (34, 33, 3), (30, 38, 2.6), (24, 38, 2)], [(b[0], b[1], 2), (22, 26, 3), (21, 33, 2.5)])
    m.trail([(11, 0), (11, 4), (8, 9), (9, 15), (14, 19), b], [d, (32, 25), (28, 30), (21, 33), (21, 39), (22, 42), (22, 46)], kind='pave')
    m.trail([(8, 17), (5, 23), (5, 31), (10, 36), (20, 36)], [(a[0], a[1]), (24, 13), (29, 14), c], [(33, 28), (34, 33), (30, 38), (24, 39)], kind='pale')
    m.lamps((13, 8, 1), (6, 13, 0), (30, 27, 1), (24, 35, 1)); m.seat(19, 24); m.seat(26, 26); m.seat(6, 37)
    m.ledge(22, 26, 24); m.solids((30, 12), (19, 14), (34, 30), (7, 20), (24, 6)); m.shrubs((14, 8), (12, 12), (23, 30), (36, 27), (8, 38), (18, 4), (16, 21))
    m.one(14, 6, 0x003)
    m.tall((26, 12, 4, 2.5), (5, 27, 2, 3), (33, 34, 3, 3), (28, 5, 5, 1.5), (22, 27, 2, 2), (12, 36, 3, 2)); m.bloom((7, 14, 2, 2), (30, 24, 2, 2), (18, 38, 2, 2), (15, 11, 1.5, 2))
    for x, y in [(x, 0) for x in top] + [(x, 44) for x in low]:
        if m.can(x, y): m.tree((x, y)); m.wood |= {(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)}
    m.forest(); m.finish()
    for x in low:                                              # tips of the airport's first trees
        for i in (0, 1): v = m.g[45][x + i]; m.put(x + i, 45, {0x1DC: 0x1E4, 0x1DD: 0x1E5, G: 0x1CE + i, TALL: 0x1C6 + i}.get(v, v))
    return m


NAME = 'Route306'; START = (12, 1); WANT = [(11, 0), (12, 0), (22, 45), (23, 45), (32, 5), (34, 34), (26, 13), (5, 28)]


KEEP = {'Route306_EventScript_Route1': {'x': 23, 'y': 39}, 'Route306_EventScript_Route2': {'x': 13, 'y': 8}}
IV = 16
TR = [
    ('Joanne', 'office_lady', 10, 12, 'E', 2, [('Porygon2', 40), ('Cinccino', 40)], "I've got eleven minutes before my flight's called. That's plenty.", "Nine minutes. I'll run.",
     "I always leave early so I can walk. Then I always meet somebody."),
    ('Adrian', 'gentleman', 26, 12, 'S', 2, [('Pidgeot', 41), ('Talonflame', 40), ('Unfezant', 40)], "You can watch the aeroplanes from up here. Or you can battle. I do both.", "Cleared for take-off, you are.",
     "The big one at ten past goes to Paldea. I've never been. I just like knowing."),
    ('Zara', 'running_triathlete_f', 9, 34, 'N', 2, [('Rapidash', 41), ('Floatzel', 40)], "Round the pond, up the bank, back again. You're in my lane!", "Take the lane. You've earned it.",
     "People with suitcases take the paving. I take the grass."),
]
TALK = [('little_girl', 16, 24, 'S', 'Pond', "Daddy's plane is late, so we've come to see the pond. I hope it's really, really late.")]
BALLS = [(34, 31, 'BIG_PEARL'), (32, 6, 'MAX_REPEL')]
SIGNS = [(14, 6, 'RouteSign', "Route 306\\nNorth: Changu City\\lSouth: Changu Airport")]
def edit(J, m): J['connections'] = [{'map': c['map'], 'offset': c['offset'], 'direction': c['direction']} for c in JOIN]
SUBS = [('data/maps/ChanguCity/map.json', '"map": "MAP_CHANGU_AIRPORT",\n      "offset": -4,', '"map": "MAP_ROUTE306",\n      "offset": 2,'), ('data/maps/ChanguAirport/map.json', '"map": "MAP_CHANGU_CITY",\n      "offset": 4,', '"map": "MAP_ROUTE306",\n      "offset": -5,')]
WATER_ = [('water_mons', 4, [('GOLDUCK', 40, 44), ('DUCKLETT', 40, 44), ('AZUMARILL', 40, 44), ('SWANNA', 40, 44), ('SEAKING', 40, 44)]), ('fishing_mons', 30, [('MAGIKARP', 5, 10), ('GOLDEEN', 5, 10), ('MAGIKARP', 10, 25), ('GOLDEEN', 10, 25), ('BARBOACH', 10, 25), ('SEAKING', 40, 44), ('WHISCASH', 40, 44), ('GYARADOS', 40, 44), ('DRATINI', 40, 44), ('GYARADOS', 40, 44)])]
WILD = {'day': WATER_, 'night': WATER_}


if __name__ == '__main__':
    m = build(); print(m.prove(START, [('w', q) for q in WANT])); context(m, 'Route306', 8, JOIN).convert('RGB').save(sys.argv[1])
