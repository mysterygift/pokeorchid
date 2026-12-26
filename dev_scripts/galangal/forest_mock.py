"""Galangal Forest mockups: the whole wood at 1x with its people and finds, 3x close-ups with the player, and the canopy A / B.
usage: .venv/bin/python -B dev_scripts/galangal/forest_mock.py
"""
import collections, os, sys
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kit import *  # noqa
import forest as F
import art, canopy

MISC = os.path.join(ROOT, 'graphics', 'object_events', 'pics', 'misc')

# ---- what stands where (cells). Props: name, x, y (upper left). ----
PROPS = [('tent', 3, 15), ('rack', 8, 16)]
TENT = [[('gTileset_DrakeCamp', 0x2E0 + 3 * j + i) for i in range(3)] for j in range(3)]   # Drake Base Camp's tent, as it is
GALANGAL = [(2, 14), (12, 14), (1, 22), (10, 10), (13, 10), (16, 10), (25, 22), (33, 22), (35, 12), (43, 16), (0, 30),
            (6, 28), (12, 38), (23, 40), (45, 40), (44, 36), (30, 2), (38, 6), (25, 30), (36, 30), (6, 2), (2, 6), (13, 20),
            (2, 20), (20, 44), (27, 44), (33, 42), (44, 44), (40, 12), (36, 14), (17, 34), (30, 32), (44, 28), (3, 40)]
# people: sprite, x, y, facing, role
PEOPLE = [
    ('old_woman', 7, 19, 'S', 'n', 'Apothecary Ama: turns roots into medicines (Energy Powder > Super Potion, Energy Root > Hyper Potion, Heal Powder > Full Heal, Revival Herb > 2 Revives)'),
    ('nurse', 28, 23, 'N', 'n', "Nurse from Challenger Gate's Centre, gathering herbs for the Centre"),
    ('farmer_m', 14, 43, 'E', 'n', 'Root gatherer: gives a Heal Powder once a day'),
    ('farmer_f', 19, 43, 'W', 'n', 'Root gatherer: which roots are bitter, and why Pokemon still want them'),
    ('bug_catcher', 30, 33, 'W', 'n', '(already here) stalking a Bug in the galangal'),
    ('woman_3', 36, 43, 'W', 't', 'Aroma Lady: Grass team, Lv 35'),
    ('picnicker', 42, 44, 'N', 't', 'Picnicker: Lv 34'),
    ('woman_3', 31, 23, 'W', 't', 'Aroma Lady: Grass/Fairy team, Lv 36'),
    ('pokemon_ranger_f', 40, 16, 'S', 't', 'Pokemon Ranger: guards the wood, Lv 37'),
    ('maniac', 26, 3, 'E', 't', 'Bug Maniac: Lv 36'),
    ('expert_f', 10, 5, 'W', 't', 'Expert: knows old remedies, Lv 37'),
]
# finds: x, y, kind (o item ball, i hidden, d daily dig spot, b berry tree), what
FINDS = [
    (2, 31, 'o', 'Big Root'), (3, 3, 'o', 'Revival Herb'), (52, 6, 'o', 'Energy Root'), (27, 21, 'o', 'Energy Root'),
    (16, 44, 'o', 'Heal Powder'), (11, 10, 'o', 'Revival Herb'), (46, 38, 'o', 'Energy Powder'),
    (14, 11, 'i', 'Heal Powder (hidden in the galangal)'), (6, 33, 'i', 'Big Root (hidden)'), (31, 25, 'i', 'Energy Root (hidden)'),
    (42, 9, 'b', 'Berry tree: Rawst'), (42, 21, 'b', 'Berry tree: Pecha'), (20, 6, 'b', 'Berry tree: Chesto'),
]
COL = {'n': (60, 120, 220), 't': (210, 60, 60), 'o': (230, 160, 20), 'i': (150, 90, 210), 'd': (140, 90, 40), 'b': (30, 150, 60)}


def ball():
    s = Image.open(os.path.join(MISC, 'ball_poke.png')).convert('RGBA').crop((0, 0, 16, 16))
    a = s.load(); bg = a[0, 0]
    for y in range(16):
        for x in range(16):
            if a[x, y] == bg: a[x, y] = (0, 0, 0, 0)
    return s


def dress(f, v):
    art.make(v); g = f.g; warn = []
    occupied = set()
    for name, x, y in PROPS:
        im = {'tent': (3, 3), 'rack': (2, 2)}[name]
        for dy in range(im[1]):
            for dx in range(im[0]):
                if f.m.kind(x + dx, y + dy) != 'g' or g[y + dy][x + dx] in (F.T_TL, F.T_TR, F.T_BL, F.T_BR): warn.append((name, x + dx, y + dy))
                g[y + dy][x + dx] = TENT[dy][dx] if name == 'tent' else ('new', '%s%d_%d_%d' % (name, v, dx, dy)); occupied.add((x + dx, y + dy))
    f.occupied = occupied
    f.galangal = []
    def needs(seen):
        pts = [(0, 2 * f.gate_w[1])] + [(x, y) for _, x, y, *_ in PEOPLE] + [(x, y) for x, y, k, _ in FINDS]
        return all(p in seen or any(q in seen for q in ((p[0] + 1, p[1]), (p[0] - 1, p[1]), (p[0], p[1] + 1), (p[0], p[1] - 1))) for p in pts)
    for x, y in GALANGAL:          # a clump stays only where it blocks nobody's way
        if any(f.m.kind(x, y + dy) != 'g' or g[y + dy][x] not in (F.GRASS, F.TALL) for dy in (0, 1)): warn.append(('galangal', x, y)); continue
        occupied |= {(x, y), (x, y + 1)}
        if not needs(reach(f)): occupied -= {(x, y), (x, y + 1)}; warn.append(('galangal blocks', x, y)); continue
        for dy in (0, 1): g[y + dy][x] = ('new', 'galangal%d_0_%d' % (v, dy))
        f.galangal.append((x, y))
    f.occupied = occupied
    return warn


def walkable(f, x, y):
    """a cell people and items may stand on (reach()'s test, without the people and items themselves)"""
    g = f.g; m = f.m
    stairs = {(a, b) for (i, j) in f.stairs for a in (2 * i, 2 * i + 1) for b in (2 * j, 2 * j + 1)}
    if not (0 <= x < F.W and 0 <= y < F.H) or (x, y) in getattr(f, 'occupied', ()): return False
    if (x, y) in stairs: return True
    v = g[y][x]
    if isinstance(v, tuple) and v[0] == F.TR: return True
    if v in (F.LEDGE, F.LEDGE_L, F.LEDGE_R): return False
    if v in (F.T_TL, F.T_TR, F.T_BL, F.T_BR, F.T_TL_TOP, F.T_TR_TOP, F.T_TL_TALL, F.T_TR_TALL, F.T_TL_SIDE, F.T_TR_SIDE,
             F.T_BL_FOOT, F.T_BR_FOOT, F.T_BL_CORNER, F.T_BR_CORNER, F.FENCE): return False
    if isinstance(v, tuple) and v[0] == 'new' and str(v[1]).startswith('mouth'): return True
    return m.kind(x, y) == 'g'


def reach(f):
    """cells a walker reaches from the south gate: stairs join the heights, logs cross water, ledges drop south only"""
    g = f.g; m = f.m
    stairs = {(x, y) for (i, j) in f.stairs for x in (2 * i, 2 * i + 1) for y in (2 * j, 2 * j + 1)}
    logs = {(x, y) for y in range(F.H) for x in range(F.W) if isinstance(g[y][x], tuple) and g[y][x][0] == F.TR}
    ledge = {(x, y) for y in range(F.H) for x in range(F.W) if g[y][x] in (F.LEDGE, F.LEDGE_L, F.LEDGE_R)}
    trees = {F.T_TL, F.T_TR, F.T_BL, F.T_BR, F.T_TL_TOP, F.T_TR_TOP, F.T_TL_TALL, F.T_TR_TALL, F.T_TL_SIDE, F.T_TR_SIDE,
             F.T_BL_FOOT, F.T_BR_FOOT, F.T_BL_CORNER, F.T_BR_CORNER, F.FENCE}
    block = {(p[1], p[2]) for p in PEOPLE} | {(x, y) for x, y, k, _ in FINDS if k in 'ob'}
    def ok(x, y):
        if not (0 <= x < F.W and 0 <= y < F.H) or (x, y) in f.occupied or (x, y) in block: return False
        if (x, y) in stairs or (x, y) in logs: return True
        if g[y][x] in trees or (x, y) in ledge: return False
        if isinstance(g[y][x], tuple) and g[y][x][0] == F.RB: return True
        return m.kind(x, y) == 'g'
    start = (F.W - 1, 2 * f.gate_e[1]); seen = {start}; q = collections.deque([start])
    while q:
        x, y = q.popleft()
        nxt = [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
        if (x, y + 1) in ledge: nxt.append((x, y + 2))
        for a, b in nxt:
            if (a, b) in seen or not ok(a, b): continue
            if (x, y) in stairs and a != x and (a, b) not in stairs: pass
            if (a, b) in logs and a != x: continue          # logs run north-south
            seen.add((a, b)); q.append((a, b))
    return seen


def people_layer(f, w, h, ox=0, oy=0):
    lay = Image.new('RGBA', (w, h)); b = ball()
    for x, y, k, _ in FINDS:
        if k == 'o': lay.alpha_composite(b, (x * 16 - ox, y * 16 - oy))
    tmp = Image.new('RGBA', (w + 64, h + 64))
    for spr, x, y, face, role, _ in PEOPLE:
        person(tmp, spr, x + 2 - ox // 16, y + 2 - oy // 16, face=face)
    lay.alpha_composite(tmp.crop((32, 32, 32 + w, 32 + h)))
    return lay


def whole(v, f, canopy_mode=None):
    base = render(f.g); lay = people_layer(f, base.width, base.height)
    if canopy_mode == 'A':
        base.alpha_composite(lay); im = canopy.apply_a(base).convert('RGBA')
    elif canopy_mode == 'B': im = canopy.apply_b(base, lay)
    else: base.alpha_composite(lay); im = base
    return im


def pins(im, scale=1):
    pts = [(x, y, str(n + 1), COL[k]) for n, (x, y, k, _) in enumerate(FINDS)]
    pts += [(x, y - 1, chr(65 + n), COL[r]) for n, (_, x, y, _, r, _) in enumerate(PEOPLE)]
    return marks(im, pts, 16 * scale)


def legend():
    lines = ['Finds (7 Poke Balls, 3 hidden, 3 berry trees)']
    lines += ['  %d  %s' % (n + 1, t) for n, (_, _, k, t) in enumerate(FINDS)]
    lines += ['People (6 Trainers in red, 5 others in blue)']
    lines += ['  %s  %s' % (chr(65 + n), t) for n, (*_, t) in enumerate(PEOPLE)]
    f = font(13); im = Image.new('RGBA', (620, 18 * len(lines) + 10), (24, 24, 28, 255)); d = ImageDraw.Draw(im)
    for i, l in enumerate(lines): d.text((8, 4 + 18 * i), l, font=font(13, not l.startswith('  ')), fill=(235, 235, 235))
    return im


def side(a, b, gap=10):
    o = Image.new('RGBA', (a.width + b.width + gap, max(a.height, b.height)), (24, 24, 28, 255)); o.alpha_composite(a); o.alpha_composite(b, (a.width + gap, 0)); return o


def close(f, x0, y0, w, h, player, v, canopy_mode=None, scale=3):
    full = render(f.g); lay = people_layer(f, full.width, full.height)
    person(lay, 'brendan/walking', *player[:2], face=player[2])
    if canopy_mode == 'A':
        full.alpha_composite(lay); full = canopy.apply_a(full).convert('RGBA')
    elif canopy_mode == 'B': full = canopy.apply_b(full, lay)
    else: full.alpha_composite(lay)
    im = full.crop((x0 * 16, y0 * 16, (x0 + w) * 16, (y0 + h) * 16))
    return im.resize((im.width * scale, im.height * scale), Image.NEAREST)


if __name__ == '__main__':
    for v in (1, 2):
        f = F.Forest().build(); f.grid(); warn = dress(f, v)
        seen = reach(f)
        need = [(0, 2 * f.gate_w[1])] + [(x, y) for _, x, y, *_ in PEOPLE] + [(x, y) for x, y, k, _ in FINDS]
        lost = [p for p in need if p not in seen and not any(q in seen for q in ((p[0]+1,p[1]),(p[0]-1,p[1]),(p[0],p[1]+1),(p[0],p[1]-1)))]
        print('V%d' % v, 'prop warnings', warn, 'unreached', lost, 'reached', len(seen))
        if v == 1:
            im = pins(ruler(whole(v, f), F.W, F.H).crop((22, 14, 22 + F.W * 16, 14 + F.H * 16)))
            im = side(label(ruler(im, F.W, F.H), 'Galangal Forest, whole wood (1x), new art V1',
                            'In from Route 305 at the east edge (stream lowland), out to Route 304 at the west edge (high bank): the walk is a climb. Three heights: stream lowland, herb floor,\n'
                            'high bank, each a two-row face of General rock with stairs; the stream falls off both. Two logs make the lowland a loop;\n'
                            'the ledge under the herb beds is a quick way back to the first stair. 56 x 48.'), legend())
            im.save(os.path.join(OUT, 'galangal_1_whole.png'))
        for mode in ('A', 'B'):
            if v == 2:
                im = whole(v, f, mode)
                label(im, 'Galangal Forest with canopy %s (1x, art V2)' % mode, {'A': 'A: your blobs as an OBJ window. Outside: green shade (palette tint), people too. Inside: lightened (BLDY). One edge, no ring.',
                       'B': 'B: your picture as see-through sprites, ring and all. People stay untinted, drawn over it.'}[mode]).save(os.path.join(OUT, 'galangal_4_canopy_%s.png' % mode))
        # close-ups at 3x
        shots = [('camp', 0, 12, 16, 12, (9, 21, 'N')), ('entrance', 2, 34, 16, 14, (8, 40, 'N')), ('falls', 36, 8, 18, 22, (43, 22, 'E')),
                 ('herb_beds', 20, 16, 16, 12, (24, 24, 'N'))]
        for n, (name, x0, y0, w, h, pl) in enumerate(shots):
            label(close(f, x0, y0, w, h, pl, v), 'Galangal Forest: %s (3x, art V%d)' % (name.replace('_', ' '), v)).save(os.path.join(OUT, 'galangal_2_%s_v%d.png' % (name, v)))
        label(side(close(f, 0, 12, 16, 12, (9, 21, 'N'), v, 'A'), close(f, 0, 12, 16, 12, (9, 21, 'N'), v, 'B'), 16),
              'The camp with canopy A (left) and B (right), 3x, art V%d' % v).save(os.path.join(OUT, 'galangal_5_canopy_camp_v%d.png' % v))
