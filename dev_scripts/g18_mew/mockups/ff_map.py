"""G18 mockup: the Faraway Forest, a new map deep in Mirage Forest, on gTileset_General_Holon + gTileset_Holon (Mirage Forest's own
tilesets), plus the two new pieces in art.py. Read only: nothing here writes a map.

The map is 44 x 40. You come in at the bottom, from the hidden gap in HolonMirageForest_East's north edge behind the Power Tree.
A short way up is the gathering clearing, where Mew sits among the forest's Pokemon round a big rock. Glades open off it on every
side, joined in loops, so a search never dead-ends for long. After the scatter the seven stand in seven of the nine glades (SPOTS).

usage: .venv/bin/python -B dev_scripts/g18_mew/mockups/ff_map.py [check]
"""
import os, random, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ff_art as A                                                               # noqa: E402  (puts G15's mockup folder on the path)
import kit as K                                                                 # noqa: E402

W, H = 44, 40
ENTRANCE = [(22, 39), (23, 39)]                 # the way back to Mirage Forest (south arrow warps); you arrive on (22, 38)
ARRIVE = (22, 38)
ROCK = (22, 27)                                 # the big rock in the gathering clearing (2 x 2, its top-left)
# the nine glades the seven can scatter to (the square each stands on)
SPOTS = {1: (5, 33), 2: (7, 16), 3: (13, 6), 4: (22, 11), 5: (27, 4), 6: (39, 23), 7: (37, 9), 8: (36, 35), 9: (12, 36)}
# where they sit before the scatter, round the rock (Mew in front of it, facing the way in)
GATHER = {'mew': (22, 30), 'tropius': (19, 27), 'exeggutor': (26, 27), 'treecko_d': (20, 30), 'totodile_d': (25, 30),
          'charmander_d': (18, 29), 'trapinch': (27, 29), 'swablu_d': (23, 25)}
GROUP = ['tropius', 'exeggutor', 'treecko_d', 'totodile_d', 'charmander_d', 'trapinch', 'swablu_d']
NAMES = {'tropius': 'Tropius', 'exeggutor': 'Exeggutor', 'treecko_d': 'Treecko δ', 'totodile_d': 'Totodile δ', 'charmander_d': 'Charmander δ',
         'trapinch': 'Trapinch', 'swablu_d': 'Swablu δ', 'mew': 'Mew'}

DEAD = ([[0x233, 0x234], [0x235, 0x236]], [[0x237, 0x238], [0x239, 0x23A]])     # Mirage Forest's dead trees (G15, V3)


def mon(k, frame=0):
    """a Pokemon's overworld picture, Delta ones in their own overworld palette"""
    from PIL import Image
    sp = k[:-2] if k.endswith('_d') else k
    b = Image.open(os.path.join(A.ROOT, 'graphics', 'pokemon', sp, 'overworld.png'))
    if k.endswith('_d'):
        l = open(os.path.join(A.ROOT, 'graphics', 'pokemon', sp, 'overworld_delta.pal')).read().split('\n')[3:19]
        b = b.copy(); b.putpalette([int(v) for x in l for v in x.split()] + [0] * (768 - 48))
    z = Image.new('L', b.size); z.putdata([255 if v else 0 for v in b.get_flattened_data()]); a = b.convert('RGBA'); a.putalpha(z)
    return a.crop((frame * 32, 0, frame * 32 + 32, 32))


def layout(v=2):
    """-> ids, col (collision, elevation) rows, the Pack holding the new pieces, notes"""
    pk = A.build(v); S1, S2, S3 = (pk.pieces['slab%d' % k][0][0] for k in (1, 2, 3))
    g = K.Grid(W, H, 'T')
    # ---- clearings (squared to 2 x 2 so the trees stay in pairs) and the ways between them, two wide
    g.blob(23, 28, 8, 6, '.')                              # the gathering clearing
    g.rect(22, 33, 23, 39, '.')                                # up from the way in
    g.blob(6, 31, 5, 4.5, '.'); g.rect(10, 28, 15, 29, '.')    # 1 west, low
    g.blob(7, 14, 5, 4, '.'); g.rect(4, 17, 5, 27, '.')        # 2 west, up from 1
    g.blob(11, 5, 6, 4, '.'); g.rect(6, 8, 7, 11, '.')         # 3 north-west, up from 2
    g.blob(23, 11, 6, 4, '.'); g.rect(22, 14, 23, 23, '.')   # 4 north, up from the gathering ...
    g.rect(14, 4, 17, 5, '.'); g.rect(16, 6, 17, 11, '.'); g.rect(18, 10, 19, 11, '.')   # ... and west to 3 by a crook
    g.blob(27, 3, 5, 3, '.'); g.rect(24, 6, 25, 8, '.')      # 5 north, a high pocket above 4
    g.blob(38, 24, 5, 4.5, '.'); g.rect(30, 26, 34, 27, '.')   # 6 east
    g.blob(37, 7, 6, 4, '.'); g.rect(38, 10, 39, 20, '.'); g.rect(30, 2, 33, 3, '.')   # 7 north-east, up from 6, west to 5
    g.blob(35, 35, 5, 3, '.'); g.rect(38, 28, 39, 33, '.')   # 8 south-east, down from 6
    g.blob(11, 36, 4.5, 3, '.'); g.rect(14, 34, 17, 35, '.'); g.rect(16, 32, 17, 33, '.')   # 9 south-west, off the gathering
    # a band of trees two deep all round, but for the way in
    g.rect(0, 0, W - 1, 1, 'T'); g.rect(0, H - 2, W - 1, H - 1, 'T'); g.rect(0, 0, 1, H - 1, 'T'); g.rect(W - 2, 0, W - 1, H - 1, 'T')
    g.rect(22, 36, 23, 39, '.')
    # single trees standing in the bigger glades, so no clearing is one open lawn
    for x, y in ((10, 6), (24, 10), (36, 6), (40, 24), (4, 30), (34, 36), (16, 28), (28, 28), (6, 13), (28, 2)):
        if (x, y) not in SPOTS.values(): g.rect(x, y, x + 1, y + 1, 'T')
    # ---- tall grass along the glades' edges (no wild Pokemon in this map: they are only scenery)
    for x0, y0, x1, y1 in ((2, 33, 5, 34), (3, 11, 4, 12), (26, 9, 27, 12), (41, 22, 41, 25), (32, 34, 33, 35), (14, 5, 15, 5)):
        g.rect(x0, y0, x1, y1, '"')
    ids, col = g.cells()
    walk = lambda x, y: g.at(x, y) == '.'                                       # noqa: E731

    def put(x, y, rows, solid):
        for j, r in enumerate(rows):
            for i, m in enumerate(r):
                if m is None: continue
                ids[y + j][x + i] = m
                c = solid[j][i] if isinstance(solid, list) else solid
                col[y + j][x + i] = K.SOLID if c else K.WALK
    # ---- the big rock in the gathering clearing, and the boulders round the glades
    put(*ROCK, K.ROCKS['big'], True)
    for x, y in ((2, 28), (13, 3), (33, 7), (41, 27), (8, 37)):
        if all(g.at(x + i, y + j) == '.' for i in (0, 1) for j in (0, 1)): put(x, y, K.ROCKS['big'], True)
    for x, y in ((17, 25), (29, 31), (9, 15), (20, 10), (37, 33), (41, 8), (2, 31), (29, 4), (13, 7), (3, 16)):
        if g.at(x, y) == '.': put(x, y, [[K.ROCKS['small']]], True)
    # ---- more single Holon trees (General's tree in Holon's colours, 2 x 2, no new tiles) standing in the glades. Only where all
    # four squares are open grass, clear of the spots and the ways through, and never cutting anybody off (the owner: no ferns)
    keep = set(SPOTS.values()) | set(GATHER.values()) | {ARRIVE} | set(ENTRANCE)
    near = {(x + i, y + j) for x, y in keep for i in (-1, 0, 1) for j in (-1, 0, 1)}
    rnd0 = random.Random(1818); cand = [(x, y) for y in range(0, H - 1) for x in range(0, W - 1, 2)]; rnd0.shuffle(cand); placed = []
    for x, y in cand:
        if len(placed) >= 12: break
        box = [(x + i, y + j) for i in (-1, 0, 1, 2) for j in (0, 1, 2)]
        if not all(g.at(a, b) == '.' and ids[b][a] == K.GRASS for a, b in box if (a, b) != (x - 1, y + 2) and (a, b) != (x + 2, y + 2)): continue
        if any(c in near for c in [(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)]): continue
        if any(abs(x - px) < 3 and abs(y - py) < 2 for px, py in placed): continue
        trial = [r[:] for r in col]
        for i in (0, 1):
            for j in (0, 1): trial[y + j][x + i] = K.SOLID
        r = reach(trial)
        if not all(any((sx + dx, sy + dy) in r for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))) for sx, sy in SPOTS.values()): continue
        put(x, y, [[K.TREE_TOP, K.TREE_TOP], list(K.TREE_FOOT)], True); placed.append((x, y))
    # ---- the dead trees from Mirage Forest, in the north-west glade and by the east one
    for (x, y), k in (((7, 3), 0), ((14, 7), 1), ((40, 18), 0), ((33, 4), 1), ((2, 20), 1)):
        if all(g.at(x + i, y + j) == '.' for i in (0, 1) for j in (0, 1)): put(x, y, DEAD[k], True)
    # ---- the ground studded with rock: slabs through the grass of every clearing (never on a glade's spot or a way through)
    rnd = random.Random(18)
    for y in range(H):
        for x in range(W):
            if ids[y][x] != K.GRASS or (x, y) in keep: continue
            n = sum(walk(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1))
            if n >= 8 and rnd.random() < .30: ids[y][x] = rnd.choice((S1, S1, S2, S3))
    # the way back out: Holon's grass with a south arrow warp on it (one new metatile id, no new tiles)
    return ids, col, pk


def reach(col, blockers=()):
    """squares reachable from where you arrive, with these squares blocked by Pokemon"""
    b = set(blockers); seen = {ARRIVE}; q = [ARRIVE]
    while q:
        x, y = q.pop()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            a, c = x + dx, y + dy
            if 0 <= a < W and 0 <= c < H and col[c][a][0] == 0 and (a, c) not in b and (a, c) not in seen: seen.add((a, c)); q.append((a, c))
    return seen


def shuffle(seed, mew=None):
    """one scatter: which species stands at which of the nine glades, and which of them is Mew"""
    r = random.Random(seed); spots = r.sample(sorted(SPOTS), 7); m = r.choice(GROUP); mew = mew or m
    return {k: SPOTS[s] for k, s in zip(GROUP, spots)}, mew


def check():
    ids, col, pk = layout()
    ok = True
    for k, (x, y) in SPOTS.items():
        if col[y][x][0]: print('spot', k, 'is solid'); ok = False
    # every way the seven can stand: each still reachable from a free side, and the way out never shut
    import itertools
    worst = 0
    for combo in itertools.combinations(sorted(SPOTS), 7):
        bl = [SPOTS[s] for s in combo]; r = reach(col, bl)
        if ENTRANCE[0] not in r and (22, 38) not in r: ok = False
        for s in combo:
            x, y = SPOTS[s]
            if not any((x + dx, y + dy) in r for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))): print('spot', s, 'cut off by', combo); ok = False
        worst = max(worst, len([1 for (x, y) in r]))
    g0 = reach(col, list(GATHER.values()) + [ROCK])
    print('size %d x %d: (w+15) x (h+14) = %d of 10240' % (W, H, (W + 15) * (H + 14)))
    print('all 36 ways of placing the seven: every one can be reached, the way out stays open:', ok)
    print('new pieces:', pk.report())
    return ok


if __name__ == '__main__' and 'check' in sys.argv:
    sys.exit(0 if check() else 1)
