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
            if k in ('h', 'v') and i % 3 == 2: k += 'b'                       # a joint band every third cell, as in the basement
            self.c[x, y] = ('cab', k, seg)

    def machine(self, x, y, name, under=None):
        """under: {quadrant: (cable kind, segment)}: the cable carried on under the machine's own cell, so it meets it with no gap"""
        for i in range(4): self.c[x + i % 2, y + i // 2] = ('mach', name, i, (under or {}).get(i))

    def collector(self, x, y, under=None):
        for i in range(6): self.c[x + i % 3, y + i // 3] = ('coll', i, (under or {}).get(i))

    def _under(self, im, u):
        """redraw a machine cell's floor as the cable running in under it (the machine's top layer goes back on top)"""
        return grid_img(A.cable2(u[0]), A.cable2_pal(self.lit[u[1]]))

    def plinth(self, x, y, word):
        for i in range(6): self.c[x + i % 3, y + i // 3] = ('plinth', i, word)

    def piece(self, spec):
        """-> (picture, covered)"""
        if isinstance(spec, int): return None
        k = spec[0]
        if k == 'cab':
            return grid_img(A.cable2(spec[1], True), A.cable2_pal(self.lit[spec[2]])), True
        if k == 'riser':
            return grid_img(A.riser(spec[1], self.v2), A.cable_pal(self.lit[spec[2]])), True
        if k == 'mach':
            big = A.machine(spec[1] in self.off, self.v2); i = spec[2]
            return self._layer(big, i % 2 * 16, i // 2 * 16, spec[3]), True
        if k == 'coll':
            big = A.collector(self.v2); i = spec[1]
            return self._layer(big, i % 3 * 16, i // 3 * 16, spec[2]), True
        if k == 'plinth':
            return grid_img(A.plinth(spec[2], self.v2)[spec[1]], A.cable_pal(True)), True
        raise KeyError(spec)

    def _layer(self, big, ox, oy, under):
        im = layered_img(big, ox, oy)
        if not under: return im
        base = self._under(im, under); px = base.load()
        for y in range(16):
            for x in range(16):
                p, v = big[1][oy + y][ox + x]
                if v: px[x, y] = tuple(PALS[p][v][:3]) + (255,)
        return base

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
    # the chain B -> A -> C -> the collector. Where a cable meets a machine it carries on under the machine's own cell
    # (that cell's bottom layer), so the machine's top layer sits over it with no floor showing between them
    f.collector(2, 3, {5: ('h', 3)})
    f.machine(9, 5, 'C', {1: ('h', 3), 2: ('h', 3), 3: ('v', 2)})
    f.machine(15, 9, 'A', {1: ('h', 2), 2: ('h', 2), 3: ('v', 1)})
    f.machine(3, 9, 'B', {0: ('h', 1), 3: ('v', 1)})
    # each pillar's cable comes up through a grate and bends into its machine
    for (x, y, k, seg) in ((11, 5, 'ws', 3), (17, 9, 'ws', 2), (2, 9, 'es', 1)):
        f.put(x, y, ('cab', k, seg)); f.put(x, y + 1, ('cab', 'g', seg))
    f.cable([(4, 11), (4, 12)] + [(x, 12) for x in range(5, 16)] + [(16, 12), (16, 11)], 1)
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
                 (12, 7, face(rs, 'left')), (13, 11, face(rs, 'right')), (5, 11, face('people/scientist_1', 'left')),
                 (15, 3, face('people/scientist_2', 'down')), (18, 7, face('people/expert_f', 'left'))]
    who = {(): (17, 3, 'down'), ('B',): (4, 11, 'up'), ('B', 'A'): (16, 11, 'up'), ('B', 'A', 'C'): (9, 7, 'up')}[tuple(off)]
    f.people.append((who[0], who[1], PLAYER(who[2])))
    f.pins = [(9, 4, 'C'), (15, 8, 'A'), (3, 8, 'B'), (3, 2, 'F'), (12, 7, '1'), (13, 11, '2'), (5, 11, '3'), (15, 3, 'n')]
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
    add('cables (the basement\'s 9 shapes, in 3 palettes)', [A.cable2(k, True) for k in A.SRC], 21)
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
    ('The owner\'s picks (26 Dec)', 'Cables: adapted from the Power Plant basement\'s reactor cables (this round). Everything else: V2. '
     'The four Delta figurines stay; pressing A on one: "It\'s a model of a Delta Pokémon. It\'s eerily realistic!" Faba gets away by Teleport. '
     'Cynthia keeps her lake battle as it is (no wait for Faba). 2F grows to 14 rows. The head of research uses the Expert F sprite. '
     'The lore reading stands: the Power Spot left a sleeping power in Holon\'s Pokémon long ago, and the tower\'s field wakes it.'),
    ('The cables, round 2', 'Source: PowerPlant_Basement\'s reactor room (gTileset_PowerPlantBasement, metatiles 0x030, 0x031, 0x0D4, 0x0E9, 0x0C7, '
     '0x0D3, 0x0EA, 0x0EB and the grate 0x02F). Same shapes, pixel for pixel: a fat cable with joint bands, four bends, and the grate where it '
     'goes into the floor. Recoloured: the dark floor becomes the lab\'s floor, the red ramp the Holon glow (switched off: greys), the navy '
     'outline a sel-out (soft grey on the lit side, dark on the shaded side) with a 1 px floor shadow, the band and grate the lab\'s greys. '
     'Each pillar\'s cable now comes up out of a grate and bends into its machine, so the riser is two of the same pieces, not new art.'),
    ('Space, round 2', 'New art: %d tiles in gTileset_Lab\'s free slots, %d metatiles in gTileset_HolonLab. Still no new palette: the cables '
     'use entries 5, 6, 8 and 13 of palettes 10, 11 and 12 (nothing draws with them today). About 9 KB in all with scripts, under 1%% of what is left.'),
    ('Unchanged from round 1', 'The puzzle (B, then A, then C; the switch won\'t move while power is still coming in down a cable), the one nudge, '
     'the staff (Tobias, Kenji, a new Holon Scientist), Faba walking over when C goes dark, a rematch by talking to him after a loss, '
     'VAR_GIFT_UNUSED_4 as VAR_HOLON_TOWER, one // FREE trainer slot, no new flags. Round 1\'s sheets are kept in rounds/r1.'),
]


def notes(tot_t, tot_m):
    sh = K.Sheet('G16  Round 2 notes', 'Mockups only: nothing installed')
    for r in [NOTES[i:i + 2] for i in range(0, len(NOTES), 2)]:
        sh.cols([(h, t % (tot_t, tot_m) if '%d' in t else t) for h, t in r], size=16)
    sh.save(os.path.join(HERE, 'g16_4_notes.png'))


def floors2(v2):
    return [floor2(v2, o) for o in ((), ('B',), ('B', 'A'), ('B', 'A', 'C'))]


def big(b):
    h, w = len(b[0]), len(b[0][0]); im = Image.new('RGBA', (w, h))
    for y in range(0, h, 16):
        for x in range(0, w, 16): im.paste(layered_img(b, x, y), (x, y))
    return im


if __name__ == '__main__':
    H1 = 'R: the Researcher on the stairs (she steps aside once the hollow\'s cable is seen). 1-4: the Delta models. a-c: Silph\'s wall pieces as boards'
    sh = K.Sheet('G16  Holon Research Tower, 1F: the gallery (V2, as picked)', '3x and 1x, the player for scale. 20 x 13, as today')
    f = floor1(True); im = render(f); sh.row([pinned(im, f, 3), K.frame(im, '1x')], [H1, ''])
    f = floor1(True, 'after'); sh.head('After the hollow: she steps aside'); sh.row([pinned(render(f), f, 2)], ['2x'])
    sh.save(os.path.join(HERE, 'g16_1_floor1.png'))

    sh = K.Sheet('G16  Holon Research Tower, 2F: the basement\'s cables, adapted', '3x and 1x. 20 x 14. C, A, B: the machines; F: Faba at the sphere; 1-3 his staff; n the nudge', width=2060)
    f = floor2(True); im = render(f); sh.row([pinned(im, f, 3), K.frame(im, '1x')])
    sh.head('Switching them off (2x)')
    fs = floors2(True)
    sh.row([K.scale(render(f), 2) for f in fs[1:]], ['1. B off: its dome, its pillar\'s cable and the cable into A go dark',
                                                     '2. Then A: its cable into C goes dark', '3. Then C: the sphere dims and Faba turns round'])
    sh.save(os.path.join(HERE, 'g16_2_floor2.png'))

    sh = K.Sheet('G16  The cables: the Power Plant basement\'s, adapted (6x)', 'Top: the basement as it is. Then on the lab floor, running. Then switched off')
    def row(ims, gap=2):
        out = Image.new('RGBA', (sum(i.width + gap for i in ims), max(i.height for i in ims)), (60, 66, 62, 255)); x = 0
        for i in ims: out.paste(i, (x, 0)); x += i.width + gap
        return out
    src = []
    for k in A.SRC:
        t = Image.new('RGBA', (16, 16)); A.BASE.draw(t, A.SRC[k], 0, 0); src.append(t)
    sh.pic(K.scale(row(src), 6), 'PowerPlant_Basement: straight, straight with a band, upright, upright with a band, the four bends, the grate.')
    sh.pic(K.scale(row([grid_img(A.cable2(k), A.cable2_pal(True)) for k in A.SRC]), 6), 'Adapted, running: the Holon glow, the lab floor, a soft sel-out and a 1 px floor shadow.')
    sh.pic(K.scale(row([grid_img(A.cable2(k), A.cable2_pal(False)) for k in A.SRC]), 6), 'Switched off: the same tiles, four colours rewritten.')
    ims = [big(A.machine(False, True)), big(A.machine(True, True)), big(A.collector(True))]
    f = Floor(3, 2, True); f.plinth(0, 0, 'tkmh'); ims.append(f.render())
    sh.pic(K.scale(row(ims, 4), 4), 'The V2 pieces, as picked: the round machine on the grey floor, switched off; Faba\'s collector; a display plinth.')
    c = counts(True); tot_t = sum(v[0] for v in c.values()); tot_m = sum(v[1] for v in c.values())
    sh.cols([('New tiles', '\n'.join('%s: %d' % (k, v[0]) for k, v in c.items()) + '\nTotal: %d of gTileset_Lab\'s 214 free slots' % tot_t),
             ('New metatiles', '\n'.join('%s: %d' % (k, v[1]) for k, v in c.items()) + '\nTotal: %d, in gTileset_HolonLab (159 now)' % tot_m)])
    sh.save(os.path.join(HERE, 'g16_3_pieces.png'))
    notes(tot_t, tot_m)
    print(c, tot_t, tot_m)
