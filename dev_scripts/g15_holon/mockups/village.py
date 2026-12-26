"""G15 mockup: Holon Village as a stone-brick town, on today's map (72 x 72, gTileset_General_Holon + gTileset_Holon), drawn
from the Z2-repaired layout (the Mart at (9..13, 31..35), on dev since aca27fd8d7). The village now has its own tileset,
gTileset_HolonVillage (the owner's pick, 25 Dec): a gatehouse on its west edge leads to the forest, and the path off its south edge
to the lake's gatehouse, through the two gateway maps that exist and that nothing used before.

What changes (nothing moves; every door, warp, sign and person keeps its square):
  houses    the nine red-roofed 4 x 4 houses become Rustboro's 5 x 5 grey stone-brick house, door on the same square;
            each grows one column west and one row north (listed by houses())
  paths     General's dirt paths (0x118-0x12A) become Rustboro's paving, its edges as its walkways
  lamps     Rustboro's street lamps along the east-west road
  fountain  Rustboro's fountain on the lawn south of the tower, where the road meets the lake path
  fields    the strip of each field nearest the tower turns grey (the Power Spot drained); the rest stays brown
  people    the Farmers wear the Farmer sprites, the girl is the Lass (trades Delta Pokémon), the Mentor stays by the
            Ruins keeper's house

Run: python -B village.py  -> scratchpad village_today.png, village_new.png"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image
import hr, kit as K, pieces as PC, art as A

SCR = '/private/tmp/claude-501/s/020118220815/scratchpad'
TOWER = (36, 33)
PATH = {0x118: 'nw', 0x119: 'n', 0x11A: 'ne', 0x120: 'w', 0x122: 'e', 0x128: 'sw', 0x129: 's', 0x12A: 'se'}
SOIL = (0x103, 0x104, 0x105, 0x29B, 0x293, 0x294, 0x29C)
GFX = {'OBJ_EVENT_GFX_SCIENTIST_1': 'scientist', 'OBJ_EVENT_GFX_EXPERT_M': 'expert_m', 'OBJ_EVENT_GFX_MAN_4': 'man', 'OBJ_EVENT_GFX_WOMAN_5': 'woman',
       'OBJ_EVENT_GFX_GIRL_2': 'girl'}
NEW_GFX = {'HolonVillage_EventScript_FarmerNw': 'farmer_m', 'HolonVillage_EventScript_FarmerN': 'farmer_m', 'HolonVillage_EventScript_FarmerSe': 'farmer_f',
           'HolonVillage_EventScript_Lass': 'lass'}
LAMPS = [(12, 37), (21, 37), (51, 37), (60, 37), (68, 37)]          # the foot; the lamp head is the square above
GATE_AT = (0, 34)                                                        # its door: (3, 38)
SOUTH_WARP = (30, 71)
FOUNTAIN_AT = (34, 41)                                                   # top-left of the 3 x 3


def grey_soil(S):
    """the field's soil drained: its browns to greys, in palette 09 (Rustboro 08, whose greens are Holon's own grass, so the
    grass round the strip matches)"""
    out = {}
    for m in SOIL:
        im = S.img(m).convert('RGBA'); px = im.load()
        for y in range(16):
            for x in range(16):
                r, g, b, a = px[x, y]
                if g > r: continue                                          # the grass round the strip stays
                l = int((r * 3 + g * 6 + b) / 10 * .92); px[x, y] = (l, l, l + 6, 255)
        out[m] = S.add_rgba('grey_%03X' % m, im, 9, group='grey fields')
    return out


def lamp(S, P):
    """Rustboro's lamp stood on Holon's grass (its own squares are paved round the foot)"""
    return [S.add_rgba('lamp_%d' % k, S.top_rgba(P['lamp'][k][0]) if k == 0 else S.img(P['lamp'][k][0]).crop((0, 0, 16, 16)), 9,
                       under=K.GRASS, group='street lamp') for k in (0, 1)]


def houses(c, w):
    d = hr.load('HolonVillage')[0]
    out = []
    for wp in d['warp_events']:
        if 'HOUSE' in wp['dest_map']:
            x, y = wp['x'], wp['y']
            extra = [(x - 2, y - 4 + k) for k in range(5)] + [(x - 1 + k, y - 4) for k in range(4)]
            out.append((wp['dest_map'], x, y, ['%d,%d=%03X' % (a, b, c[b * w + a] & 1023) for a, b in extra if c[b * w + a] & 1023 not in (0x001, 0x002)]))
    return out


def fields(ids):
    """each field's strips (rows of 0x104) -> the one nearest the tower"""
    strips = []
    for y, r in enumerate(ids):
        for x, v in enumerate(r):
            if v == 0x103: strips.append((x, y, next(k for k in range(x, len(r)) if r[k] == 0x105)))
    groups = []
    for s in strips:
        for g in groups:
            if any(abs(s[0] - t[0]) < 3 and abs(s[1] - t[1]) <= 4 for t in g): g.append(s); break
        else: groups.append([s])
    near = [min(g, key=lambda s: abs((s[0] + s[2]) / 2 - TOWER[0]) + abs(s[1] - TOWER[1])) for g in groups]
    return near, len(groups)


def layout(v=2):
    S, P = PC.build_village(v)
    d, w, h, c = hr.load('HolonVillage')
    ids = [[c[y * w + x] & 1023 for x in range(w)] for y in range(h)]
    for y in range(h):
        for x in range(w):
            m = ids[y][x]
            if m == 0x121 or m in PATH: ids[y][x] = P['pave']               # plain paving: the walkway edges patch the stepped ring
    for _, x, y, _ in houses(c, w):
        for j, r in enumerate(P['house']):
            for i, m in enumerate(r): ids[y - 4 + j][x - 2 + i] = m
    lp = lamp(S, P)
    for x, y in LAMPS:
        ids[y - 1][x], ids[y][x] = lp
    fx, fy = FOUNTAIN_AT
    for yy in range(39, fy + 4):                                         # a paved square round the fountain, off the road
        for xx in range(fx - 1, fx + 4): ids[yy][xx] = P['pave']
    for j, r in enumerate(P['fountain']):
        for i, m in enumerate(r): ids[fy + j][fx + i] = m
    g = grey_soil(S); near, nf = fields(ids)
    for x0, y, x1 in near:
        for yy in (y, y + 1):
            for x in range(x0, x1 + 1):
                if ids[yy][x] in g: ids[yy][x] = g[ids[yy][x]]
    people = []
    for o in d['object_events']:
        if o['graphics_id'] == 'OBJ_EVENT_GFX_BERRY_TREE': people.append((o['x'], o['y'], K.pic('berry_trees/dirt_pile', 0, 16, 16)))
        else: people.append((o['x'], o['y'], NEW_GFX.get(o['script'], GFX.get(o['graphics_id'], 'man'))))
    # the gatehouse to the forest (Route 302's, its door in its east end) on the west edge, on the road; the way to the lake is the
    # path off the south edge, onto the warp into the lake's gatehouse, as at Telok Town
    gx, gy = GATE_AT
    for j, r in enumerate(P['gate']):
        for i, m in enumerate(r):
            if m is not None: ids[gy + j][gx + i] = m
    people.append((30, 38, 'player'))
    return ids, people, S, P, c, w, nf


def today():
    d, w, h, c = hr.load('HolonVillage')
    ids = [[c[y * w + x] & 1023 for x in range(w)] for y in range(h)]
    people = [(o['x'], o['y'], K.pic('berry_trees/dirt_pile', 0, 16, 16) if o['graphics_id'] == 'OBJ_EVENT_GFX_BERRY_TREE' else GFX.get(o['graphics_id'], 'man'))
              for o in d['object_events']]
    return K.draw(ids, hr.holon_pair(), people)


TAGS = [(56, 14, 'M', 'the Mentor, the elder: the Power Spots legend'), (55, 13, 'K', "the Ruins keeper's house"),
        (9, 36, 'L', 'the Lass: Delta trades'), (25, 13, 'F', 'a Farmer: his strip nearest the tower is grey'),
        (35, 40, 'Q', 'the fountain'), (35, 34, 'T', 'the Research Tower'), (4, 37, 'G', 'the gatehouse to Mirage Forest'),
        (31, 70, 'G', 'the way to the lake gatehouse')]


def picture(v=2, s=2):
    ids, people, S, P, c, w, nf = layout(v)
    im = K.scale(K.draw(ids, S.pair, people), s)
    K.marks(im, [(x, y, l, (255, 214, 64)) for x, y, l, _ in TAGS], s, r=10)
    return im, S


if __name__ == '__main__':
    K.scale(today(), 1).save(os.path.join(SCR, 'village_today.png'))
    im, S = picture(); im.save(os.path.join(SCR, 'village_new.png'))
    d, w, h, c = hr.load('HolonVillage')
    for hh in houses(c, w): print(hh)
    print(S.report())
