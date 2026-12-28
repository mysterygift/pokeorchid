"""Route 311, west of the Damp Path (64 x 34): from Wavebreak Town to the cave. Read only.

  1 town edge    out of Wavebreak through flowers and tall grass
  2 the lagoon   a dip in the woods where the sea has got in: sand all the way round, somebody's boat, a net shed's crates
  3 the headland a grassy hill over the lagoon; the road goes round its back, the short way goes over the top
  4 the hollow   deep grass under the cliff, and the way into the Damp Path
"""
from land import *
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'sevii_sea_routes'))
W, H = 64, 34; TS = 'gTileset_TosaPort'


def beach(m, sand, water):
    """sand with sea in it: the sand's edge on the grass, and the game's own shore between sand and water"""
    import importlib.util
    sp = importlib.util.spec_from_file_location('sea_land', os.path.join(ROOT, 'dev_scripts', 'sevii_sea_routes', 'land.py')); sea = importlib.util.module_from_spec(sp); sp.loader.exec_module(sea)
    sand = m.smooth({q for q in sand if m.g[q[1]][q[0]] == G}, 0, 3); sand = {(x, y) for x, y in sand if any(all((x + i - a, y + j - b) in sand for i in range(3) for j in range(3)) for a in range(3) for b in range(3))}
    water = {q for q in water if all((q[0] + i, q[1] + j) in sand for i in (-2, -1, 0, 1, 2) for j in (-2, -1, 0, 1, 2))}
    water = m.smooth(water, 0, 3); m.patch(sand, 'sand'); m.way |= sand; m.room |= {(x + i, y + j) for x, y in sand for i in (-1, 0, 1) for j in (-1, 0, 1)}
    for x, y in water:
        k = tuple('W' if (x + i, y + j) in water else 'S' for i, j in ((0, 0), *sea.N8)); v = sea.pick(k) if 'S' in k else WATER; m.put(x, y, v, 0); m.shore[(x, y)] = v
    m.held |= set(m.shore); m.wet |= water; return water


def build():
    m = Land(W, H, TS, 3111); m.exits = [(0, 18, 2)]; m.shore = {}
    m.ground([('cliff', 1, [(42, -9), (70, -9), (70, 7), (64, 9), (59, 10), (51, 10), (45, 7), (40, 2)]), pad('cliff', 1, 53, 0, 60, 10),
              ('head', 1, [(23, 8), (30, 5), (37, 8), (39, 14), (36, 18), (30, 17), (25, 18), (21, 14)]), pad('head', 1, 25, 11, 36, 17)])
    a, b = m.steps(34, 18); c, d = m.steps(26, 18)
    m.crag.cave(56, 10)
    door = next((x, y) for y in range(H) for x in range(W) if m.g[y][x] == 0x0A7); m.door = door
    sand = {q for q in m.blob(23, 27, 13, 5.6, .12) | m.blob(34, 27, 6, 4, .12) if q[1] < 31}; water = m.blob(22, 27, 12, 4.6, .14) | m.blob(33, 27.5, 5, 3, .1)
    beach(m, sand, water)
    m.open([(0, 18, 2.4), (5, 18, 3), (10, 15, 3), (16, 12, 3), (18, 18, 2.6), (25, 20, 1.8), (33, 21, 2.4), (39, 21, 3), (42, 17, 2.4), (43, 12, 2.6), (49, 14, 3), (56, 13, 3)],
           [(16, 12, 2.4), (18, 6, 3), (25, 3, 2), (33, 3, 2.4), (40, 7, 2.2), (43, 12, 2.4)], [(5, 18, 3), (7, 25, 3), (12, 28, 2.2)], [(30, 11, 5)], [(a[0], a[1], 2), (c[0], c[1], 2)],
           [(39, 21, 3), (46, 25, 3), (54, 27, 4), (58, 21, 2.6), (56, 14, 3)])
    m.trail([(0, 18), (5, 18), (10, 15), (15, 12), (18, 17), (24, 20), (33, 20), (39, 21), (42, 17), (43, 12), (49, 14), (door[0], door[1] + 2)], [(door[0], door[1] + 1), (door[0], door[1] + 3)])
    m.trail([(16, 11), (18, 6), (25, 3), (33, 3), (40, 7), (43, 11)], [(39, 21), (46, 25), (54, 26), (57, 20), (56, 15)], kind='pale')
    q = lambda x, y, v, k=1: m.put(x, y, v, k)
    m.solids((9, 21), (22, 10), (40, 11), (47, 11), (62, 14), (52, 22), (36, 30), (13, 9), (60, 26), (27, 8)); m.shrubs((12, 18), (20, 15), (37, 24), (45, 15), (50, 24), (8, 12), (30, 2), (44, 21), (58, 16), (4, 22))
    m.one(4, 16, 0x003); m.one(52, 12, 0x003) if m.g[12][52] == G else None
    m.tall((7, 25, 3, 3), (12, 28, 2, 1.6), (12, 12, 2, 3), (18, 6, 2.4, 2.4), (33, 3, 4, 1.4), (31, 10, 4, 2), (47, 25, 3, 2), (55, 28, 4, 2), (59, 21, 2, 3), (47, 17, 3, 2), (40, 19, 1.5, 3))
    m.bloom((3, 20, 3, 1.4), (6, 15, 2, 1.4), (26, 12, 1.6, 2), (40, 5, 2, 1.4), (52, 17, 3, 1.4), (15, 16, 1.6, 2))
    m.forest(); m.finish()
    for (x, y), v in m.shore.items(): m.g[y][x] = v; m.z[(x, y)] = 1
    # Wavebreak's own jetty, its crates, oars and jar
    jx = max(x for x, y in m.wet if y == 27); m.jetty = (jx - 4, 27); own = lambda x, y, w: (m.raw.__setitem__((x, y), w), m.put(x, y, w & 1023, w >> 10 & 3), m.wet.discard((x, y)))
    for j, (e, r) in enumerate(((0x6E0, 0x32E1), (0x6E2, 0x32E3), (0x12E4, 0x12E5))):
        for i in range(5): own(jx - 4 + i, 26 + j, r if i else e)
    for x, y, w in ((14, 26, 0x32E9), (14, 27, 0x6EA), (15, 27, 0x6EB), (37, 25, 0x6E8), (37, 26, 0x6E7)): own(x, y, w)
    return m


NAME = 'Route311_West'; START = (1, 18); IV = 4; STORY = True; WANT = [(0, 18), (56, 11), (30, 11), (7, 25), (54, 27), (30, 27)]
KEEP = {'Route311_West_EventScript_Route1': {'x': 50, 'y': 13}}
TR = [('Rafael', 'camper', 46, 26, 'N', 2, [('Fletchling', 9), ('Skwovet', 9), ('Electrike', 10)], "I'd have camped nearer the cave, but have you heard what goes on in there?", "I'm better at tents.",
       "They want money to let you through, those thugs. Money! It's a cave!")]
TALK = [('fisherman', 30, 27, 'W', 'Lagoon', "The sea gets in under the rocks somewhere. The fish get in as well, and then they can't find the way out.\\pI know how they feel."),
        ('woman_5', 34, 8, 'S', 'Lookout', "On a clear day you can see all of Wavebreak Town from up here. It doesn't take long.")]
BALLS = [(28, 9, 'GREAT_BALL'), (55, 28, 'SUPER_POTION'), (30, 3, 'REPEL')]
SIGNS = [(4, 16, 'RouteSign', "Route 311\\nWest: Wavebreak Town\\lEast: Damp Path"), (52, 12, 'CaveSign', "The Damp Path\\nThrough here to Telok Town.")]


def edit(J, m): J['warp_events'][0].update(x=m.door[0], y=m.door[1])


if __name__ == '__main__':
    m = build(); print(m.door, m.prove((1, 18), [('cave', (m.door[0], m.door[1] + 1)), ('hill', (30, 11)), ('back', (7, 25)), ('field', (54, 27))])); print('odd', m.odd_rock()[:12])
    m.picture(ruler=True).convert('RGB').save(sys.argv[1])
