"""G16 (Holon's Research Tower): mockup sheets. Read only: writes PNGs in this folder and nothing else.

    .venv/bin/python -B dev_scripts/g16_holon_tower/mockups/make.py

g16_1_floor1.png   1F, the gallery: V1 and V2, 3x, with the player
g16_2_floor2.png   2F, Faba's floor: V1 and V2, then the three machines going off one by one
g16_3_pieces.png   every new piece, V1 beside V2, at 6x, beside the lab's own pieces; tile and metatile counts
g16_4_notes.png    the story, the puzzle and its solution, flags, bytes
"""
import os, sys
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import art as A                                                                 # noqa: E402
import kit as K                                                                 # noqa: E402  (G15's: sheets, sprites, pins)

PAIR = A.PAIR
ROOT = A.ROOT
PALS = {n: A.lab_pal(n) for n in range(6, 13)}


# ---------------------------------------------------------------- sprites
def pic(rel, frame=0, flip=False):
    a = K.pic(rel, frame, 16, 32)
    return a.transpose(Image.FLIP_LEFT_RIGHT) if flip else a


def face(rel, d):
    return pic(rel, {'down': 0, 'up': 1, 'left': 2, 'right': 2}[d], d == 'right')


def mon(species, frame=0):
    """a Delta figurine: the follower sprite in its overworld_delta.pal"""
    b = Image.open(os.path.join(ROOT, 'graphics', 'pokemon', species, 'overworld.png')).convert('P')
    vals = open(os.path.join(ROOT, 'graphics', 'pokemon', species, 'overworld_delta.pal')).read().split()[3:]
    pal = [int(v) for v in vals][:48]
    b.putpalette(pal + [0] * (768 - len(pal)))
    z = Image.new('L', b.size); z.putdata([255 if v else 0 for v in b.get_flattened_data()])
    a = b.convert('RGBA'); a.putalpha(z)
    return a.crop((frame * 32, 0, frame * 32 + 32, 32))


def sphere(glow=True):
    b = Image.open(os.path.join(ROOT, 'graphics', 'object_events', 'pics', 'misc', 'holon_sphere.png'))
    name = 'holon_sphere_glow.pal' if glow else 'holon_sphere.pal'
    vals = open(os.path.join(ROOT, 'graphics', 'object_events', 'palettes', name)).read().split()[3:]
    b = b.copy(); b.putpalette([int(v) for v in vals][:48] + [0] * 720)
    z = Image.new('L', b.size); z.putdata([255 if v else 0 for v in b.get_flattened_data()])
    a = b.convert('RGBA'); a.putalpha(z); return a


PLAYER = lambda d='up': face('people/brendan/walking', d)                     # noqa: E731


# ---------------------------------------------------------------- new pieces -> pictures
def grid_img(g, pal):
    im = Image.new('RGBA', (16, 16)); px = im.load()
    for y in range(16):
        for x in range(16): px[x, y] = tuple(pal[g[y][x]][:3]) + (255,)
    return im


def layered_img(big, ox, oy):
    """a 16x16 cut of a [bottom, top] layered picture of (palette, index) -> RGBA (top over bottom, both under sprites)"""
    im = Image.new('RGBA', (16, 16)); px = im.load()
    for y in range(16):
        for x in range(16):
            p, v = big[0][oy + y][ox + x]; px[x, y] = tuple(PALS[p][v][:3]) + (255,) if p >= 6 else tuple(PAIR.pal(p)[v][:3]) + (255,)
            p, v = big[1][oy + y][ox + x]
            if v: px[x, y] = tuple(PALS[p][v][:3]) + (255,) if p >= 6 else tuple(PAIR.pal(p)[v][:3]) + (255,)
    return im


class Floor:
    """a room: cells of lab metatile ids or new pieces, people, pins"""

    def __init__(self, w, h, v2):
        self.w, self.h, self.v2 = w, h, v2
        self.c = {}; self.people = []; self.pins = []
        self.lit = {1: True, 2: True, 3: True}                                # cable segments
        self.off = set()                                                      # machines switched off
        self.coll_glow = True

    def put(self, x, y, spec): self.c[x, y] = spec

    def fill(self, x0, y0, x1, y1, spec):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1): self.c[x, y] = spec

    def cable(self, pts, seg, start=None, end=None):
        """a run of cells: the pieces are picked from each cell's neighbours along the run (ends join to what's past them)"""
        for i, (x, y) in enumerate(pts):
            a = pts[i - 1] if i else None; b = pts[i + 1] if i + 1 < len(pts) else None
            sides = set()
            if i == 0 and start: sides.add(start)
            if i == len(pts) - 1 and end: sides.add(end)
            for q in (a, b):
                if q is None: continue
                dx, dy = q[0] - x, q[1] - y
                sides.add({(-1, 0): 'w', (1, 0): 'e', (0, -1): 'n', (0, 1): 's'}[dx, dy])
            if len(sides) == 1:                                               # an end: straight on, through the cell
                s = next(iter(sides)); sides |= {{'w': 'e', 'e': 'w', 'n': 's', 's': 'n'}[s]}
            if sides == {'w', 'e'}: k = 'h'
            elif sides == {'n', 's'}: k = 'v'
            else: k = ('w' if 'w' in sides else 'e') + ('s' if 's' in sides else 'n')
            self.c[x, y] = ('cab', k, seg)

    def machine(self, x, y, name):
        for i in range(4): self.c[x + i % 2, y + i // 2] = ('mach', name, i)

    def collector(self, x, y):
        for i in range(6): self.c[x + i % 3, y + i // 3] = ('coll', i)

    def plinth(self, x, y, word):
        for i in range(6): self.c[x + i % 3, y + i // 3] = ('plinth', i, word)

    def piece(self, spec):
        """-> (picture, covered)"""
        if isinstance(spec, int): return None
        k = spec[0]
        if k == 'cab':
            return grid_img(A.channel(spec[1], self.v2), A.cable_pal(self.lit[spec[2]])), True
        if k == 'riser':
            return grid_img(A.riser(spec[1], self.v2), A.cable_pal(self.lit[spec[2]])), True
        if k == 'mach':
            big = A.machine(spec[1] in self.off, self.v2); i = spec[2]
            return layered_img(big, i % 2 * 16, i // 2 * 16), True
        if k == 'coll':
            big = A.collector(self.v2); i = spec[1]
            return layered_img(big, i % 3 * 16, i // 3 * 16), True
        if k == 'plinth':
            return grid_img(A.plinth(spec[2], self.v2)[spec[1]], A.cable_pal(True)), True
        raise KeyError(spec)

    def render(self):
        W, H = self.w * 16, self.h * 16
        im = Image.new('RGBA', (W, H), (0, 0, 0, 255)); tops = []
        for y in range(self.h):
            for x in range(self.w):
                s = self.c.get((x, y), 0x269)
                if isinstance(s, int):
                    PAIR.draw(im, s, x * 16, y * 16, layers=(0,))
                    if PAIR.attr(s) >> 12 & 0xF == 1: PAIR.draw(im, s, x * 16, y * 16, layers=(1,))
                    else: tops.append((s, x, y))
                else:
                    p, _ = self.piece(s); im.paste(p, (x * 16, y * 16))
        for x, y, a in sorted(self.people, key=lambda t: t[1]):
            im.alpha_composite(a, (x * 16 + 8 - a.width // 2, y * 16 + 16 - a.height))
        for s, x, y in tops:
            tmp = Image.new('RGBA', (16, 16), (0, 0, 0, 0)); K.hr._top(PAIR, tmp, s, 0, 0); im.alpha_composite(tmp, (x * 16, y * 16))
        return im


# ---------------------------------------------------------------- the rooms
WALL_T, WALL_B, SHADOW, SHADOW_L, FLOOR1, FLOOR2, EDGE_L = 0x25F, 0x267, 0x27A, 0x26A, 0x252, 0x269, 0x272
SHELF = [(0x22C, 0x234), (0x22D, 0x235)]
TABLE = [0x253, 0x254, 0x28A, 0x28B]          # the yellow desk with books, 2x2
PLANT = 0x25D
CHAIR_R, CHAIR_L = 0x25E, 0x256
BOARD_MAP, BOARD_CHART, BOARD_NOTES = 0x2A9, 0x2B9, 0x2BA        # Silph's wall pieces (SilphCoTiksi), Lab tiles: 0 new tiles
SILPH = A.hr.pair_of('gTileset_Building', 'gTileset_SilphCoTiksi')


def walls(f, floor_id):
    for x in range(f.w):
        f.put(x, 0, WALL_T); f.put(x, 1, WALL_B); f.put(x, 2, SHADOW if x else SHADOW_L)
    for y in range(3, f.h):
        for x in range(f.w): f.put(x, y, floor_id if x else EDGE_L)
    for i, (t, m, b) in enumerate([(0x27C, 0x284, 0x28C), (0x27D, 0x285, 0x28D), (0x27E, 0x286, 0x28E)]):
        f.put(16 + i, 0, t); f.put(16 + i, 1, m); f.put(16 + i, 2, b)


def floor1(v2, scene='before'):
    """1F, 20 x 13 (as today: the village's door and the stairs stay where they are)"""
    f = Floor(20, 13, v2); walls(f, FLOOR1)
    # the boards on the back wall: Silph's map, chart and notice board pieces
    f.put(5, 1, ('silph', BOARD_CHART)); f.put(8, 1, ('silph', BOARD_MAP)); f.put(11, 1, ('silph', BOARD_NOTES))
    # four Delta displays
    f.plinth(2, 4, 'tkmh'); f.plinth(7, 4, 'svdl'); f.plinth(2, 8, 'fhnk'); f.plinth(7, 8, 'dmts')
    f.people += [(3, 4, mon('pikachu')), (8, 4, mon('flygon')), (3, 8, mon('metagross')), (8, 8, mon('kabuto'))]
    # the front desk, plants, the door mat
    f.put(13, 8, TABLE[0]); f.put(14, 8, TABLE[1]); f.put(13, 9, TABLE[2]); f.put(14, 9, TABLE[3])
    for x in (0, 19): f.put(x, 3, PLANT)
    f.put(8, 12, PLANT); f.put(11, 12, PLANT); f.put(9, 12, 0x206); f.put(10, 12, 0x207)
    f.put(19, 11, PLANT)
    for i in range(2): f.put(13 + i, 1, SHELF[i][0]); f.put(13 + i, 2, SHELF[i][1])      # the back wall's books
    f.put(16, 7, TABLE[0]); f.put(17, 7, TABLE[1]); f.put(16, 8, TABLE[2]); f.put(17, 8, TABLE[3])   # a reading table
    f.put(15, 7, CHAIR_R); f.put(18, 7, CHAIR_L)
    rs = 'people/holon_researcher'
    if scene == 'before':
        f.people.append((17, 2, face(rs, 'down')))
        f.people.append((17, 4, PLAYER('up')))
    else:
        f.people.append((18, 3, face(rs, 'left')))
        f.people.append((17, 2, PLAYER('up')))
    f.people += [(13, 7, face('people/scientist_1', 'down')), (5, 6, face('people/farmer_m', 'up')), (11, 9, face('people/lass', 'left'))]
    f.pins = [(17, 1, 'R') if scene == 'before' else (19, 3, 'R'), (3, 3, '1'), (8, 3, '2'), (3, 7, '3'), (8, 7, '4'), (5, 1, 'a'), (8, 1, 'b'), (11, 1, 'c')]
    return f


ORDER = ('B', 'A', 'C')                     # the chain: B feeds A, A feeds C, C feeds the collector


def floor2(v2, off=()):
    """2F, 20 x 14 (one row taller than today's 11): Faba's floor"""
    f = Floor(20, 14, v2); walls(f, FLOOR2)
    f.put(17, 1, 0x283)                                                       # the way down
    for i in range(8): f.put(5 + i, 1, SHELF[i % 2][0]); f.put(5 + i, 2, SHELF[i % 2][1])
    f.put(1, 1, 0x290); f.put(2, 1, 0x291); f.put(1, 0, 0x288); f.put(2, 0, 0x289)   # the big screen behind Faba
    f.collector(2, 3)
    f.machine(9, 5, 'C'); f.machine(15, 9, 'A'); f.machine(3, 9, 'B')
    f.put(11, 6, ('riser', 'w', 3)); f.put(17, 10, ('riser', 'w', 2)); f.put(2, 10, ('riser', 'e', 1))
    # B -> A along the south wall, A -> C up the middle, C -> the collector
    f.cable([(4, 11), (4, 12)] + [(x, 12) for x in range(5, 15)] + [(15, 12), (15, 11)], 1)
    f.cable([(x, 10) for x in range(14, 10, -1)] + [(10, 10), (10, 9), (10, 8), (10, 7)], 2)
    f.cable([(8, 6), (7, 6), (6, 6), (5, 6), (5, 5), (5, 4)], 3, end='w')
    # desks and plants
    for (x, y) in ((17, 4), (13, 4)):
        f.put(x, y, TABLE[0]); f.put(x + 1, y, TABLE[1]); f.put(x, y + 1, TABLE[2]); f.put(x + 1, y + 1, TABLE[3])
    f.put(12, 4, CHAIR_R); f.put(16, 4, CHAIR_R)
    f.put(19, 13, PLANT); f.put(0, 13, PLANT); f.put(7, 3, PLANT)
    for name in off: f.off.add(name)
    seg = {'B': 1, 'A': 2, 'C': 3}
    for name in off: f.lit[seg[name]] = False
    f.coll_glow = 'C' not in off
    f.people.append((3, 3, sphere(f.coll_glow)))
    rs = 'people/holon_researcher'
    f.people += [(3, 5, face('people/faba', 'up' if 'C' not in off else 'down')),
                 (12, 7, face(rs, 'left')), (13, 11, face(rs, 'right')), (6, 9, face('people/scientist_1', 'down')),
                 (15, 3, face('people/scientist_2', 'down')), (18, 7, face('people/expert_m', 'left'))]
    who = {(): (17, 3, 'down'), ('B',): (4, 11, 'up'), ('B', 'A'): (15, 11, 'up'), ('B', 'A', 'C'): (9, 7, 'up')}[tuple(off)]
    f.people.append((who[0], who[1], PLAYER(who[2])))
    f.pins = [(9, 4, 'C'), (15, 8, 'A'), (3, 8, 'B'), (3, 2, 'F'), (12, 7, '1'), (13, 11, '2'), (6, 9, '3'), (15, 3, 'n')]
    return f


def render(f):
    im = f.render()
    # Silph's boards: drawn from SilphCoTiksi (the same Lab tiles)
    for (x, y), s in f.c.items():
        if isinstance(s, tuple) and s[0] == 'silph':
            tmp = Image.new('RGBA', (16, 16)); SILPH.draw(tmp, s[1], 0, 0); im.paste(tmp, (x * 16, y * 16))
    return im


Floor.piece_orig = Floor.piece


def _piece(self, spec):
    if spec[0] == 'silph':
        tmp = Image.new('RGBA', (16, 16)); SILPH.draw(tmp, spec[1], 0, 0); return tmp, True
    return Floor.piece_orig(self, spec)


Floor.piece = _piece


def pinned(im, f, s, col=(255, 214, 64)):
    big = K.scale(im, s)
    return K.marks(big, [(x, y, t, col) for x, y, t in f.pins], s, r=8 + s)


# ---------------------------------------------------------------- counts
def _key(t): return tuple(tuple(r) for r in t)


def _flips(t):
    t = _key(t)
    return {t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1])}


def _quads(g):
    return [[r[qx * 8:qx * 8 + 8] for r in g[qy * 8:qy * 8 + 8]] for qy in range(2) for qx in range(2)]


EXIST = set()
for n in range(1024):
    try: t = PAIR.tile(n)
    except Exception: continue
    EXIST |= _flips(t)


def counts(v2=True):
    """-> {group: (new tiles, new metatiles)}, tiles merged with flips and with every tile the Lab and Building sets have"""
    seen = set(EXIST); out = {}

    def add(group, grids, metas):
        n = 0
        for g in grids:
            for q in _quads(g):
                if _key(q) in seen: continue
                seen.update(_flips(q)); n += 1
        out[group] = (n, metas)
    add('cables (6 shapes, used in 3 palettes)', [A.channel(k, v2) for k in ('h', 'v', 'ws', 'es', 'wn', 'en')], 16)
    add('risers (one each side)', [A.riser('e', v2), A.riser('w', v2)], 3)
    on, off = A.machine(False, v2), A.machine(True, v2)
    top_off = [[[v for _, v in r[x:x + 16]] for r in off[1][y:y + 16]] for y in (0, 16) for x in (0, 16)]
    add('machine on the grey floor, and switched off', top_off, 8)
    col = A.collector(v2)
    add('Faba\'s collector', [[[v for _, v in r[x:x + 16]] for r in col[li][y:y + 16]] for li in (0, 1) for y in (0, 16) for x in (0, 16, 32)], 6)
    add('display plinths (4 plates)', [g for w in ('tkmh', 'svdl', 'fhnk', 'dmts') for g in A.plinth(w, v2)], 5 + 4)
    out['Silph\'s three wall boards'] = (0, 3)
    return out


def scaled(im, s): return K.scale(im, s)


def floors2(v2):
    return [floor2(v2, o) for o in ((), ('B',), ('B', 'A'), ('B', 'A', 'C'))]


NOTES = [
    ('1F, the gallery', 'Four Delta displays, each a figurine on a plinth (the Pokémon\'s own follower sprite in its Delta colours, so 0 tiles): '
     '1 Pikachu (Steel), 2 Flygon (Grass/Steel), 3 Metagross (Electric/Steel), 4 Kabuto (Electric), brought back from a Holon Fossil. '
     'Three boards on the back wall reuse Silph\'s wall pieces: a the chart of the tower\'s field, b the map of Holon, c Holon Energy FF, GL and WP. '
     'Plates and boards read in English when you press A; what is drawn is the invented script.\n\n'
     'The lore, on the boards: "The tower\'s field wakes a power sleeping in the Pokémon nearby, and their types change. Fully grown ones sometimes '
     'take on Steel as well." The fossil squares this with the caves\' legend: the Power Spot\'s energy left that power in Holon\'s Pokémon long ago, '
     'and the tower\'s field wakes it. (Owner to check.)'),
    ('The Researcher on the stairs (R)', 'She stands on the foot of the stairs from your first visit: "Sorry. Upstairs is Faba\'s floor, and nobody goes up '
     'without his say. Not even me, these days."\n\nOnce the hollow\'s cable is seen (FLAG_HOLON_HOLLOW_CABLE_FOUND, G15): "You\'ve been down under the '
     'east dome? A cable, coming up here? So that\'s where his power comes from. He told us it came out of the air. Go on up." She steps aside, for good.'),
    ('2F, the machines (the puzzle)', 'Three round machines, each fed by one pillar\'s cable up through a hatch beside it. Cables under the glass floor '
     'join them in a chain: B feeds A, A feeds C, and C feeds Faba\'s collector, the sphere on its stand (F).\n\n'
     'A machine\'s switch won\'t move while power is still coming into it down a cable. So the one to start with is the one that only sends power on: B, '
     'the furthest from the stairs. C, in the middle, which you reach first, is the last. Solution: B, A, C. Each goes dark, and so does the cable it '
     'feeds, so the next is plain to see.\n\nNever traps you: nothing turns back on, nothing walls you in, and leaving the floor keeps what you did. '
     'The only hint, from the scientist by the stairs (n): "Faba had the cables laid under glass, so we could admire them. Each one carries power from '
     'one machine into the next." The switch itself says: "It won\'t move while power is still coming in down a cable."'),
    ('Faba\'s staff and Faba', 'Each machine\'s front is in one staff member\'s sight: 1 Tobias at C, 2 Kenji at A (both as today), 3 a new Holon Scientist '
     'at B (a // FREE trainer slot).\n\nWhen C goes dark the sphere dims, Faba turns round and walks over: the battle (his team as today). Lost: '
     'you wake at the Pokémon Centre, the machines stay off, and Faba waits by the sphere; talk to him to battle again. Won: '
     'FLAG_HOLON_FABA_DEFEATED and FLAG_HOLON_POWER_SPOTS_HEALED, as today. Then he gets away: his Hypno Teleports him out. '
     'The head of research: "Teleported... He could be anywhere by now." (Sevii, as the Sevii story has it.)'),
    ('Afterwards', 'The fields green again: FLAG_HOLON_POWER_SPOTS_HEALED already swaps the drained palette back in the village and at the lake '
     '(src/holon.c), and the farmers\' lines already change. Both caves stay open: their flags are never cleared. Cynthia: today she battles at the lake '
     'from the start. Proposed: before Faba she only talks ("Something is pulling at this lake. I\'ll wait until it quiets down."), after Faba her battle '
     'runs as now, still setting FLAG_CYNTHIA_BEATEN_AT_LAKE. The Eevee gift and Pak\'s papers stay as they are.'),
    ('State, flags, slots', 'One var, VAR_GIFT_UNUSED_4 (never read, as G15 took 1-3) -> VAR_HOLON_TOWER: 0 the stairs shut, 1 open, 2-4 the machines '
     'off in order. No new flags. One trainer slot from the // FREE marks. Both check_free.py scripts run at install.'),
    ('Space', 'New art: %d tiles in gTileset_Lab\'s free slots (shared by Lab, HolonLab and SilphCoTiksi; nothing else changes), %d metatiles in '
     'gTileset_HolonLab. 1F moves off Route 119\'s Weather Institute layout onto its own on gTileset_HolonLab (that layout has no other user, so it can go). '
     'Estimate: tiles about 2.6 KB at most before compression, metatiles 0.8 KB, layouts +0.6 KB, scripts and text about 5 KB, C under 0.5 KB: '
     'about 9 KB in all, under 1%% of the 1 MB left.'),
    ('For the owner to pick', '1. V1 or V2 for each piece (cables, risers, dark dome, collector, plinths).\n2. The four Delta figurines.\n'
     '3. Faba gets away by Teleport.\n4. Cynthia waits for Faba.\n5. 2F grows from 11 to 14 rows.\n6. The head of research is "her" in the game\'s text '
     'but uses the Expert M sprite: switch to Expert F?\n7. The fossil reading of the lore.'),
]


def notes(tot_t, tot_m):
    sh = K.Sheet('G16  Notes: the story, the puzzle, flags and space', 'Mockups only: nothing installed')
    rows = [NOTES[i:i + 2] for i in range(0, len(NOTES), 2)]
    for r in rows:
        sh.cols([(h, t % (tot_t, tot_m) if '%d' in t else t) for h, t in r], size=16)
    sh.save(os.path.join(HERE, 'g16_4_notes.png'))


if __name__ == '__main__':
    H1 = 'The Researcher (R) on the stairs, before and after the hollow\'s cable. 1-4: the Delta displays. a-c: Silph\'s wall pieces as boards'
    # 1F
    sh = K.Sheet('G16  Holon Research Tower, 1F: the gallery', 'V1 first pass, V2 perspective, shading and colour pass. 3x, the player for scale. 20 x 13, as today')
    for v2 in (False, True):
        f = floor1(v2); im = render(f)
        sh.head('V%d' % (2 if v2 else 1))
        sh.row([pinned(im, f, 3), K.frame(im, '1x')], [H1 if v2 else 'Flat plinths, letters on a light plate.', ''])
    f = floor1(True, 'after'); sh.head('V2, after the hollow: she steps aside'); sh.row([pinned(render(f), f, 2)], ['2x'])
    sh.save(os.path.join(HERE, 'g16_1_floor1.png'))
    # 2F
    sh = K.Sheet('G16  Holon Research Tower, 2F: Faba\'s floor', 'V1 then V2, 3x. 20 x 14 (today 20 x 11). C, A, B: the machines. F: Faba at his collector', width=2060)
    for v2 in (False, True):
        f = floor2(v2); im = render(f)
        sh.head('V%d, all three running' % (2 if v2 else 1))
        sh.row([pinned(im, f, 3), K.frame(im, '1x')])
    sh.head('V2, switching them off (2x)')
    fs = floors2(True)
    sh.row([K.scale(render(f), 2) for f in fs[1:]], ['1. B off: its dome goes dark, and so does the cable it feeds into A',
                                                     '2. Then A: its cable into C goes dark', '3. Then C: the collector\'s sphere dims. Faba turns round'])
    sh.save(os.path.join(HERE, 'g16_2_floor2.png'))
    # pieces
    sh = K.Sheet('G16  New pieces, V1 and V2 (6x)', 'Beside the lab\'s own floor and round machine. Counts are V2\'s, merged with flips and with every Lab and Building tile')
    def strip(v2):
        P = A.cable_pal(True); D = A.cable_pal(False)
        cells = [grid_img(A.channel(k, v2), P) for k in ('h', 'v', 'ws', 'es', 'wn', 'en')] + [grid_img(A.channel('h', v2), D), grid_img(A.channel('v', v2), D)]
        cells += [grid_img(A.riser('e', v2), P), grid_img(A.riser('w', v2), P), grid_img(A.riser('e', v2), D)]
        row = Image.new('RGBA', (len(cells) * 18, 16), (60, 66, 62, 255))
        for i, c in enumerate(cells): row.paste(c, (i * 18, 0))
        return K.scale(row, 6)
    def big(b):
        h, w = len(b[0]), len(b[0][0]); im = Image.new('RGBA', (w, h))
        for y in range(0, h, 16):
            for x in range(0, w, 16): im.paste(layered_img(b, x, y), (x, y))
        return im
    def things(v2):
        ims = [big(A.machine(False, False)), big(A.machine(False, v2)), big(A.machine(True, v2)), big(A.collector(v2))]
        f = Floor(3, 2, v2); f.plinth(0, 0, 'tkmh'); pl = f.render()
        ims.append(pl)
        x = 0; row = Image.new('RGBA', (sum(i.width + 4 for i in ims), 32), (60, 66, 62, 255))
        for i in ims: row.paste(i, (x, 0)); x += i.width + 4
        return K.scale(row, 6)
    for v2 in (False, True):
        sh.head('V%d' % (2 if v2 else 1))
        sh.pic(strip(v2), 'Cables in the floor: straight, the four bends, then switched off. The risers: a pillar\'s cable up through a hatch, into the machine beside it, and dark.')
        sh.pic(things(v2), 'The lab\'s round machine as it is; on the grey floor; switched off; Faba\'s collector (the machine made three wide, its dome out, for the sphere); a display plinth.')
    c = counts(True); tot_t = sum(v[0] for v in c.values()); tot_m = sum(v[1] for v in c.values())
    sh.cols([('New tiles (V2)', '\n'.join('%s: %d' % (k, v[0]) for k, v in c.items()) + '\nTotal: %d of gTileset_Lab\'s 214 free slots' % tot_t),
             ('New metatiles', '\n'.join('%s: %d' % (k, v[1]) for k, v in c.items()) + '\nTotal: %d, in gTileset_HolonLab (159 now, room for 512)' % tot_m),
             ('Palettes', 'No new palette for the art. The three cables are the same tiles in palettes 10, 11 and 12 (11 and 12 are unused today). Palette 10 gets 5 colours in entries nothing draws with. Switching a machine off rewrites its cable\'s 3 colours: no tiles or metatiles change at run time. The dark domes are palette 8\'s own greys.')])
    sh.save(os.path.join(HERE, 'g16_3_pieces.png'))
    print(c, tot_t, tot_m)
    notes(tot_t, tot_m)
