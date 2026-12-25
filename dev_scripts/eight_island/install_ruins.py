"""Eight Island E4-E7: the Abyssal Ruins and the sea floor over them (docs/orchid/eight_island.md, section 3).

E4, the tiles: gTileset_Underwater is repacked where it is. Every metatile Orchid's six underwater maps use keeps its number; the rest
(Emerald's Hoenn-only art) are blanked and their tiles freed, but not the four the seaweed animation writes. Into the room:
  * the ruins kit, as ruins.py mocks it up: FireRed's Tanoby chamber stonework and Orchid's Tanoby door, V2 colours, on palette 12;
  * the owner's sea-floor pieces in option 2 (the rock's own purples and the weed's blue-greys), on palette 7.
E5-E7, the maps: Underwater_EightIsland (Route C's floor under the bay, the pieces, the hatch), the nine chambers, their warps,
people and items, the dive spot in the bay, and include/constants/abyssal_ruins.h for the scripts' metatiles.

usage: .venv/bin/python -W ignore -B dev_scripts/eight_island/install_ruins.py   (writes; run it again and it rebuilds the same)
"""
import collections, json, os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'sevii'))
import kit as K                                                       # noqa: E402
import ruins as R                                                     # noqa: E402
import seafloor as F                                                  # noqa: E402
import supplied as S                                                  # noqa: E402
import eight as X                                                     # noqa: E402
from PIL import Image                                                 # noqa: E402

DIR = 'underwater'
ANIM = set(range(512 + 496, 512 + 500))                               # InitTilesetAnim_Underwater writes the seaweed here
RUIN_PAL, SEA_PAL = 7, 6                                             # the kit on the one free palette; the pieces on the weed's own palette (option 2)
SOLID = 0x400
MB = {n: i for i, n in enumerate(l.split(',')[0].strip() for l in open(K.P('include/constants/metatile_behaviors.h')) if l.strip().startswith('MB_'))}
UW_LAYOUTS = [l['name'][:-len('_Layout')] for l in json.load(open(K.P('data/layouts/layouts.json')))['layouts']   # every other map on the set,
              if l.get('secondary_tileset') == 'gTileset_Underwater' and not l['name'].startswith(('AbyssalRuins_', 'Underwater_EightIsland'))]  # the sea routes' C2 and D2 too
ROCK, FLOOR_UW, EMERGE, WEED_UW, PLAQUE = 0x213, 0x2A9, 0x216, 0x281, 0x270
BLACK, RING = ('f', 0x280), ('f', 0x2C2)              # the filler round the treasury; the Still Room's ring and the guardians' stones


def rgb5(c): return tuple(min(248, v // 8 * 8) for v in c[:3])


def route_c_floor():
    """Sea Route C's sea floor as the mockup cut it, before the sea routes rebuilt Route C (so read from git, not the file)"""
    return X.git_bin('data/layouts/Underwater_SeviiSeaRouteC/map.bin', commit=ROUTE_C_AT)


ROUTE_C_AT = 'cc5ec7a3e1'


def layout_cells(name):
    b = open(K.P(f'data/layouts/{name}/map.bin'), 'rb').read(); return list(struct.unpack('<%dH' % (len(b) // 2), b))


# ================================================================================================ the chambers' grids
def chambers():
    """the nine chambers from ruins.py: [(key, title, grid, things, plaques, notes, path)]"""
    out = []
    for f in R.CHAMBERS:
        spec = f(); name = spec[0][len('ruins_x_'):-len('.png')]
        out.append((name,) + spec[1:6] + ((spec[6],) if len(spec) > 6 else ((),)))
    return out


def kit_cells(specs):
    """every kit cell the chambers use, plus the doors' other state and the door/warp variants"""
    cells = set()
    for _, _, g, *_ in specs:
        for r in g: cells.update(c for c in r if c[0] != 'u')
    for rows in (R.DOOR_SHUT, R.DOOR_OPEN):
        for r in rows: cells.update(r)
    cells.update({('f', 0x2B6), ('f', 0x2C1), R.FLOOR, BLACK, RING})
    return sorted(cells)


# ================================================================================================ E4: the tileset
def quarters(im):
    px = im.load()
    return [[[rgb5(px[q % 2 * 8 + x, q // 2 * 8 + y]) if px[q % 2 * 8 + x, q // 2 * 8 + y][3] > 127 else None for x in range(8)] for y in range(8)] for q in range(4)]


def squeeze(pics, n=15):
    """the pictures' colours, merged closest pair first (in Lab space) until there are n: {old: new}"""
    count = collections.Counter(c for im in pics for c in (rgb5(p) for p in im.getdata() if p[3] > 127))
    to = {c: c for c in count}
    while len(set(to.values())) > n:
        live = collections.Counter()
        for c, k in count.items(): live[to[c]] += k
        cs = list(live)
        d, a, b = min((S.dist(a, b), a, b) for i, a in enumerate(cs) for b in cs[i + 1:])
        keep, gone = (a, b) if live[a] >= live[b] else (b, a)
        for c in to:
            if to[c] == gone: to[c] = keep
    return to


def recolour_px(im, table):
    im = im.copy(); px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            p = px[x, y]
            if p[3] > 127: px[x, y] = table[rgb5(p)] + (255,)
            else: px[x, y] = (0, 0, 0, 0)
    return im


def kit_pictures(cells):
    """each kit cell drawn as ruins.py draws it (both layers), then the V2 pass on a sheet of all of them at once, so every cell's
    colours go the same way"""
    sheet = Image.new('RGBA', (len(cells) * 16, 16), (0, 0, 0, 255))
    for i, c in enumerate(cells):
        a = R.SRC[c[0]].img(c[1]); sheet.paste(a, (i * 16, 0), a)
    sheet = R.recolour(sheet, 'V2')
    return {c: sheet.crop((i * 16, 0, i * 16 + 16, 16)) for i, c in enumerate(cells)}


def sea_pieces():
    """option 2: each rock piece onto the rock's own purples, the kelp onto the weed's blue-greys, as seafloor.py draws them"""
    out = {}
    for n in ('mound', 'floor', 'boulders', 'trench', 'hatch', 'kelp'):
        im = F.S.onto_ramp(n, (F.ROCK_FOR_PIECES if F.KIND[n] == 'rock' else F.WEED) + F.DARK)
        if n == 'hatch':                                              # the way down: the opening is the ruins' dark, as the mockup draws it
            hole = Image.new('RGBA', im.size, (0, 0, 0, 0)); hole.paste((16, 0, 123, 255), (8, 8, im.width - 8, im.height - 10))
            hole.alpha_composite(im); im = hole
        out[n] = im
    return out


def build_tileset(specs):
    s = K.Set(DIR, DIR, primary='general')
    used = set()
    for n in UW_LAYOUTS:
        used |= {v & 1023 for v in layout_cells(n)} | {v & 1023 for v in struct.unpack('<4H', open(K.P(f'data/layouts/{n}/border.bin'), 'rb').read())}
    used |= {v & 1023 for v in route_c_floor()}                       # the sea floor under the bay is cut from it
    used = {v for v in used if v >= 512} | {PLAQUE, WEED_UW, EMERGE, FLOOR_UW, ROCK}
    s.keep(used); s.free = [n for n in s.free if n not in ANIM]
    assert not any(e >> 12 == RUIN_PAL for v in used for e in s.metas[v - 512] if e & 1023), ('palette in use', RUIN_PAL)
    blank = [512 + i for i in range(len(s.metas)) if 512 + i not in used]
    def slot():
        if blank: return blank.pop(0)
        s.metas.append((0,) * 8); s.attrs.append(0); return 511 + len(s.metas)

    # the kit, on palette 12
    cells = kit_cells(specs); pics = kit_pictures(cells); table = squeeze(pics.values())
    cols = sorted(set(table.values()), key=lambda c: -sum(c)); s.pals[RUIN_PAL][:] = [(0, 0, 0)] + cols + [(0, 0, 0)] * (15 - len(cols))
    def ents(im, pal):
        out = []
        for t in quarters(im):
            if not any(c for r in t for c in r): out.append(0); continue
            look = {rgb5(c): i for i, c in list(enumerate(s.pals[pal]))[:0:-1]}
            idx = [[look[c] if c else 0 for c in r] for r in t]; e = s.tile(idx); out.append(e | pal << 12)
        return tuple(out)
    kit = {}
    for c in cells:
        e = ents(recolour_px(pics[c], table), RUIN_PAL); m = slot(); s.metas[m - 512] = e + (0, 0, 0, 0); s.attrs[m - 512] = K.COVERED; kit[c] = m
    # the warp variants: the same picture, with an arrow warp (stand on it and press that way). Arriving on one walks you nowhere
    var = {}
    for name, c, b in (('south', ('f', 0x2C1), 'MB_SOUTH_ARROW_WARP'), ('north', ('d', 0x3B4), 'MB_NORTH_ARROW_WARP'),
                       ('west', ('d', 0x3B4), 'MB_WEST_ARROW_WARP'), ('east', ('d', 0x3B4), 'MB_EAST_ARROW_WARP')):
        m = slot(); s.metas[m - 512] = s.metas[kit[c] - 512]; s.attrs[m - 512] = K.COVERED | MB[b]; var[name] = m
    # the sea-floor pieces, on palette 7, over the floor they lie on
    # each colour onto the nearest of palette 6's own (it holds the weed's blue-greys, the dark and nearly all the rock's purples)
    own = [c for c in s.pals[SEA_PAL][1:] if c != (255, 0, 255)]
    near = lambda c: rgb5(min(own, key=lambda o: S.dist(c, o)))
    sea = sea_pieces()
    for n, im in sea.items():
        px = im.load()
        for y in range(im.height):
            for x in range(im.width):
                q = px[x, y]
                px[x, y] = near(q[:3]) + (255,) if q[3] > 127 else (0, 0, 0, 0)
    allc = sorted({p[:3] for im in sea.values() for p in im.getdata() if p[3]})
    pieces = {}
    for n, im in sea.items():
        w, h = im.width // 16, im.height // 16; grid = []
        for j in range(h):
            row = []
            for i in range(w):
                cut = im.crop((i * 16, j * 16, i * 16 + 16, j * 16 + 16)); e = ents(cut, SEA_PAL)
                if not any(e): row.append(None); continue
                m = slot(); s.metas[m - 512] = s.metas[FLOOR_UW - 512][:4] + e; s.attrs[m - 512] = K.COVERED | MB['MB_NO_SURFACING']; row.append(m)
            grid.append(row)
        pieces[n] = grid
    # the kelp on the chambers' stone floor: seaweed you find Pokémon in (Emerald's own weed is drawn on the sea floor, so can't be used)
    for i, k in enumerate(r[0] for r in pieces['kelp']):
        m = slot(); s.metas[m - 512] = s.metas[kit[R.FLOOR] - 512][:4] + s.metas[k - 512][4:]; s.attrs[m - 512] = K.COVERED | MB['MB_SEAWEED_NO_SURFACING']; var[f'kelp{i}'] = m
    m = slot(); h = pieces['hatch'][1][1]; s.metas[m - 512] = s.metas[h - 512]; s.attrs[m - 512] = K.COVERED | MB['MB_SOUTH_ARROW_WARP']; var['hatch'] = m
    s.save()
    print('underwater: kit', len(kit), 'metatiles,', len(set(table.values())), 'colours; sea pieces', sum(1 for g in pieces.values() for r in g for v in r if v),
          'metatiles,', len(allc), 'colours;', len(s.tiles), 'tiles,', len(s.metas), 'metatiles,', len(blank), 'blank slots left')
    return s, kit, var, pieces



# ================================================================================================ E5-E7: the chambers
PASS = {0x288, 0x290, 0x2BC, 0x2BE, 0x2BF, 0x2C1, 0x2C2}                  # FireRed's chamber cells you can swim over
MAPSEC = 'ABYSSAL_RUINS'
P = 'AbyssalRuins_'
SPOTS = []                                                            # (map, local id, spot number, three squares)
ITEMS = []                                                            # item-ball flags to claim: (flag, note)
HEADER = []                                                           # lines for include/constants/abyssal_ruins.h


def item_flag(name, note):
    ITEMS.append((name, note)); return name


class Room:
    """one chamber: its grid, and its events as kit.py writes them"""
    def __init__(self, name, w, h, exit_x=None):
        self.name, self.g, self.w, self.h = name, R.room(w, h, exit_x), w, h
        self.objects, self.warps, self.steps, self.signs, self.cells = [], [], [], [], {}
        self.spots = 0

    def at(self, x, y, cell): self.g[y][x] = cell
    def slab(self, x, y, n, carved=()): R.slab(self.g, x, y, n, carved)
    def door(self, x, shut): R.door(self.g, x, shut)
    def gap(self, y, left): R.side_gap(self.g, y, left)
    def warp(self, x, y, kind, to, n): self.cells[(x, y)] = kind; self.warps.append(K.warp(x, y, 'MAP_' + K.const(to), n, z=3))
    def ball(self, x, y, item, flag=None, script='Common_EventScript_FindItem', hide=None, id=None):
        self.objects.append(K.obj('ITEM_BALL', x, y, script=script, move='NONE', flag=hide or flag, id=id) | {'trainer_sight_or_berry_tree_id': 'ITEM_' + item})
    def hidden(self, x, y, item, flag):
        self.signs.append(dict(type='hidden_item', x=x, y=y, elevation=3, item='ITEM_' + item, flag=flag, quantity=1, underfoot=False))
    def plaque(self, x, y, script):
        if self.g[y][x] == R.FLOOR: self.g[y][x] = R.PLAQUE
        self.signs.append(K.sign(x, y, P + self.name + '_EventScript_' + script))
    def spot(self, squares):
        """one of the day's twelve: an item ball on one of its three squares, hidden once picked up today"""
        n = len(SPOTS) + 1; self.spots += 1; lid = f'LOCALID_RUINS_SPOT_{n}'
        self.objects.append(K.obj('ITEM_BALL', squares[0][0], squares[0][1], script=f'{P}EventScript_Spot{n}', move='NONE', flag=f'FLAG_SEVII_DAILY_RUINS_{n}', id=lid))
        SPOTS.append((self.name, lid, n, squares))

    def blocks(self, kit, var):
        out = []
        for y, r in enumerate(self.g):
            for x, c in enumerate(r):
                kind = self.cells.get((x, y))
                if kind: m = var[kind]; solid = False
                elif c == 'weed': m = var['kelp1' if y and self.g[y - 1][x] == 'weed' else 'kelp0']; solid = False
                elif c[0] == 'u': m = c[1]; solid = True
                else: m = kit[c]; solid = c[1] not in PASS and c != ('d', 0x3B4)
                if c == ('d', 0x3B4) and y < 2: solid = True                   # an open doorway's top half is wall
                out.append(m | (SOLID if solid else 0) | ((0 if solid else 3) << 12))
        return out


def chambers_maps():
    rooms = {}
    def new(name, *a): r = Room(name, *a); rooms[name] = r; return r

    # 1. The Gate Hall: the hatch in the bottom wall, the wings west and east, the Deep Door north
    g = new('GateHall', 21, 15, 10)
    g.door(10, True); g.slab(3, 4, 5, (2,)); g.slab(13, 4, 5, (2,)); g.slab(3, 9, 4); g.slab(14, 9, 4)
    g.gap(7, True); g.gap(7, False)
    for x in list(range(3, 7)) + list(range(14, 18)):
        for y in (12, 13): g.at(x, y, 'weed')
    g.warp(10, 13, 'south', 'Underwater_EightIsland', 0)
    g.warp(0, 7, 'west', P + 'RubbleHall', 0); g.warp(0, 8, 'west', P + 'RubbleHall', 1)
    g.warp(20, 7, 'east', P + 'StillRoom', 0); g.warp(20, 8, 'east', P + 'StillRoom', 1)
    g.warps.append(K.warp(10, 2, 'MAP_' + K.const(P + 'Walk'), 0, z=3))             # the Deep Door: an arrow warp once it's open (ON_LOAD)
    g.plaque(10, 12, 'PlaqueBreath'); g.plaque(5, 5, 'PlaqueLamps'); g.plaque(15, 5, 'PlaqueWhere')
    g.hidden(2, 13, 'COMET_SHARD', item_flag('FLAG_ITEM_ABYSSAL_RUINS_COMET_SHARD', 'the Gate Hall'))
    g.ball(19, 12, 'RELIC_COPPER', item_flag('FLAG_ITEM_ABYSSAL_RUINS_GATE_COPPER', 'the Gate Hall'))
    g.spot([(2, 4), (8, 8), (5, 7)]); g.spot([(18, 4), (12, 8), (18, 11)])

    # 2. The Rubble Hall (west): six cracked stones; the third from the door hides the lamp
    r = new('RubbleHall', 19, 13)
    r.gap(7, False); r.slab(3, 4, 13, (6,))
    for x in range(13, 17):
        for y in (10, 11): r.at(x, y, 'weed')
    r.warp(18, 7, 'east', P + 'GateHall', 1); r.warp(18, 8, 'east', P + 'GateHall', 2)
    for i, x in enumerate((15, 13, 11, 9, 7, 5)):
        r.objects.append(K.obj('BREAKABLE_ROCK', x, 8, script=f'{P}RubbleHall_EventScript_Stone' if i == 2 else 'EventScript_RockSmash', move='NONE', flag=f'FLAG_TEMP_{0x11 + i:X}', id=f'LOCALID_RUINS_STONE_{i + 1}'))
    r.objects.append(K.obj('WISP', 11, 8, move='NONE', flag='FLAG_TEMP_1', id='LOCALID_RUINS_RUBBLE_LAMP'))
    r.plaque(9, 5, 'Plaque')
    r.ball(10, 10, 'FIST_PLATE', item_flag('FLAG_ITEM_ABYSSAL_RUINS_FIST_PLATE', 'the Rubble Hall'))
    r.ball(3, 10, 'RELIC_COPPER', item_flag('FLAG_ITEM_ABYSSAL_RUINS_RUBBLE_COPPER', 'the Rubble Hall'))
    r.hidden(0, 10, 'HELIX_FOSSIL', item_flag('FLAG_ITEM_ABYSSAL_RUINS_HELIX_FOSSIL', 'the Rubble Hall, in the wall'))
    r.spot([(3, 8), (16, 11), (8, 11)])

    # 3. The Still Room (east): the ring in the middle, the doorway north to the Dark Gallery
    s = new('StillRoom', 19, 13)
    s.gap(7, True); s.door(9, False); s.slab(4, 5, 4); s.slab(11, 5, 4)
    for x in range(8, 11):
        for y in range(8, 11): s.at(x, y, RING)
    s.warp(0, 7, 'west', P + 'GateHall', 3); s.warp(0, 8, 'west', P + 'GateHall', 4); s.warp(9, 2, 'north', P + 'DarkGallery', 0)
    s.objects.append(K.obj('WISP', 15, 1, move='NONE', flag='FLAG_TEMP_1', id='LOCALID_RUINS_STILL_LAMP'))
    s.ball(9, 7, 'SPOOKY_PLATE', script=f'{P}StillRoom_EventScript_SpookyPlate', hide='FLAG_TEMP_2', id='LOCALID_RUINS_STILL_PLATE')
    item_flag('FLAG_ITEM_ABYSSAL_RUINS_SPOOKY_PLATE', 'the Still Room, once the ring has heard you')
    s.plaque(6, 6, 'Plaque')
    s.ball(16, 10, 'PEARL', item_flag('FLAG_ITEM_ABYSSAL_RUINS_STILL_PEARL', 'the Still Room'))
    s.spot([(3, 10), (15, 9), (12, 11)])
    HEADER.append('#define RUINS_RING_X 8 // the Still Room\'s ring: x, y, its 3 x 3\n#define RUINS_RING_Y 8')

    # 4. The Dark Gallery (past the Still Room): dark unless a Chinchou or a Lanturn comes along
    d = new('DarkGallery', 23, 15, 11)
    for x, y, n in ((3, 4, 7), (13, 4, 7), (6, 8, 7), (14, 8, 7), (3, 11, 6), (13, 11, 6)): d.slab(x, y, n)
    d.warp(11, 13, 'south', P + 'StillRoom', 2)
    d.plaque(12, 13, 'Plaque'); d.signs.append(K.sign(18, 2, P + 'DarkGallery_EventScript_Lamp'))
    d.objects.append(K.obj('WISP', 18, 1, move='NONE', flag='FLAG_TEMP_1', id='LOCALID_RUINS_DARK_LAMP'))
    d.ball(21, 4, 'TOXIC_PLATE', item_flag('FLAG_ITEM_ABYSSAL_RUINS_TOXIC_PLATE', 'the Dark Gallery'))
    d.ball(2, 13, 'RELIC_STATUE', item_flag('FLAG_ITEM_ABYSSAL_RUINS_RELIC_STATUE', 'the Dark Gallery'))
    d.ball(2, 6, 'RELIC_SILVER', item_flag('FLAG_ITEM_ABYSSAL_RUINS_DARK_SILVER', 'the Dark Gallery'))
    d.spot([(2, 9), (21, 12), (12, 3)])

    # 5. The Walk (below the Deep Door): one way across the floor, in the Braille; off it, a current sweeps you back
    k = new('Walk', 19, 15, 9)
    k.door(9, False)
    k.warp(9, 13, 'south', P + 'GateHall', 5); k.warp(9, 2, 'north', P + 'GuardiansHall', 0)
    k.plaque(10, 13, 'Plaque')
    path = [(9, 12), (9, 11), (9, 10), (8, 10), (7, 10), (7, 9), (7, 8), (7, 7), (7, 6), (8, 6), (9, 6), (10, 6), (11, 6), (12, 6), (12, 5), (12, 4), (11, 4), (10, 4), (9, 4), (9, 3)]
    moves = ''.join({(0, -1): 'U', (-1, 0): 'L', (1, 0): 'R'}[(b[0] - a[0], b[1] - a[1])] for a, b in zip([(9, 13)] + path, path))
    assert moves == 'UUU' + 'LL' + 'UUUU' + 'RRRRR' + 'UU' + 'LLL' + 'U', moves  # the plaque: up three, left two, up four, right five, up two, left three, up one
    k.ball(10, 3, 'RELIC_VASE', item_flag('FLAG_ITEM_ABYSSAL_RUINS_RELIC_VASE', 'the Walk'))
    k.ball(6, 10, 'STAR_PIECE', item_flag('FLAG_ITEM_ABYSSAL_RUINS_WALK_STAR_PIECE', 'the Walk'))
    k.spot([(13, 5), (6, 8), (10, 11)])
    HEADER.append('#define RUINS_WALK_PATH ' + '{' + ', '.join('{%d, %d}' % c for c in path) + '}\n#define RUINS_WALK_START_X 9\n#define RUINS_WALK_START_Y 13')

    # 6. The Guardians' Hall: two statues onto the two square stones
    u = new('GuardiansHall', 21, 15, 10)
    u.door(10, True); u.slab(3, 4, 5); u.slab(13, 4, 5)
    for x in range(14, 18):
        for y in (12, 13): u.at(x, y, 'weed')
    u.at(6, 8, RING); u.at(14, 8, RING)
    u.warp(10, 13, 'south', P + 'Walk', 1)
    u.warps.append(K.warp(10, 2, 'MAP_' + K.const(P + 'EchoHalls'), 0, z=3))
    for i, (x, y) in enumerate(((4, 11), (16, 11))):
        u.objects.append(K.obj('TRICK_HOUSE_STATUE', x, y, script='EventScript_StrengthBoulder', move='NONE', id=f'LOCALID_RUINS_GUARDIAN_{i + 1}'))
    u.plaque(10, 12, 'Plaque')
    u.ball(18, 12, 'RELIC_BAND', item_flag('FLAG_ITEM_ABYSSAL_RUINS_RELIC_BAND', "the Guardians' Hall"))
    u.ball(2, 4, 'DOME_FOSSIL', item_flag('FLAG_ITEM_ABYSSAL_RUINS_DOME_FOSSIL', "the Guardians' Hall"))
    u.ball(19, 4, 'BIG_PEARL', item_flag('FLAG_ITEM_ABYSSAL_RUINS_BIG_PEARL', "the Guardians' Hall"))
    u.spot([(2, 8), (8, 12), (3, 13)]); u.spot([(18, 8), (12, 12), (19, 13)])
    HEADER.append('#define RUINS_STONES {{6, 8}, {14, 8}}')

    # 7. The Echo Halls: one room that stands for four; west, north, east, north
    e = new('EchoHalls', 17, 13, 8)
    e.door(8, False); e.gap(6, True); e.gap(6, False); e.slab(3, 4, 4); e.slab(10, 4, 4)
    e.warp(8, 11, 'south', P + 'GuardiansHall', 1)
    e.warps.append(K.warp(8, 2, 'MAP_' + K.const(P + 'OldestDoor'), 0, z=3))           # where you come back from the Oldest Door
    for x, y, way in ((0, 6, 'WEST'), (0, 7, 'WEST'), (8, 2, 'NORTH'), (16, 6, 'EAST'), (16, 7, 'EAST')):
        e.steps.append(K.step(x, y, 'VAR_TEMP_0', 0, f'{P}EchoHalls_EventScript_{way.title()}'))
    e.plaque(8, 10, 'Plaque')
    for i, (x, y, item, note) in enumerate(((3, 9, 'RELIC_GOLD', 'GOLD'), (13, 9, 'OLD_AMBER', 'AMBER'), (8, 4, 'RELIC_SILVER', 'SILVER'))):
        e.ball(x, y, item, script=f'{P}EchoHalls_EventScript_{note.title()}', hide=f'FLAG_TEMP_{i + 1}', id=f'LOCALID_RUINS_ECHO_{note}')
        item_flag(f'FLAG_ITEM_ABYSSAL_RUINS_ECHO_{note}', 'the last of the Echo Halls')
    e.spot([(2, 4), (14, 4), (5, 10)])

    # 8. The Oldest Door
    o = new('OldestDoor', 17, 13, 8)
    o.door(8, True); o.slab(3, 6, 4); o.slab(10, 6, 4)
    o.warp(8, 11, 'south', P + 'EchoHalls', 1)
    o.warps.append(K.warp(8, 2, 'MAP_' + K.const(P + 'Altar'), 0, z=3))
    o.signs.append(K.sign(8, 2, P + 'OldestDoor_EventScript_Plaque'))
    o.ball(3, 10, 'BIG_NUGGET', item_flag('FLAG_ITEM_ABYSSAL_RUINS_BIG_NUGGET', 'the Oldest Door'))
    o.ball(13, 10, 'ABILITY_CAPSULE', item_flag('FLAG_ITEM_ABYSSAL_RUINS_ABILITY_CAPSULE', 'the Oldest Door'))
    o.spot([(2, 8), (14, 8), (5, 11)])

    # 9. The Altar, and the Treasury behind it, drawn off to one side of the same map
    a = new('Altar', 23, 17, 11)
    a.door(11, True); a.slab(3, 4, 6, (2, 3)); a.slab(14, 4, 6, (2, 3)); a.slab(3, 9, 5); a.slab(15, 9, 5)
    TX, TW, TH = 31, 11, 9
    tr = R.room(TW, TH, 5)
    for row in a.g: row.extend([BLACK] * (TX + TW - 23))
    for y in range(17):
        for x in range(TW): a.g[y][TX + x] = tr[y][x] if y < TH else BLACK
    a.w = TX + TW
    a.at(TX + 5, 3, RING)
    a.warp(11, 15, 'south', P + 'OldestDoor', 1)
    a.warps.append(K.warp(11, 2, 'MAP_' + K.const(P + 'Altar'), 2, z=3))                # the treasury door: an arrow warp once it's open
    a.warp(TX + 5, 7, 'south', P + 'Altar', 1)
    a.steps.append(K.step(TX + 5, 3, 'VAR_TEMP_0', 0, f'{P}Altar_EventScript_Current'))
    a.plaque(11, 7, 'PlaqueAltar'); a.plaque(5, 5, 'PlaqueCity')
    for x, y, item, flag in ((TX + 3, 4, 'PIXIE_PLATE', 'PIXIE_PLATE'), (TX + 7, 4, 'RELIC_CROWN', 'RELIC_CROWN'), (TX + 2, 6, 'PP_MAX', 'PP_MAX'), (TX + 9, 6, 'RARE_BONE', 'RARE_BONE')):
        a.ball(x, y, item, item_flag('FLAG_ITEM_ABYSSAL_RUINS_' + flag, 'the Treasury'))
    a.spot([(5, 13), (2, 15), (8, 15)]); a.spot([(17, 13), (20, 15), (14, 15)])
    HEADER.append(f'#define RUINS_CURRENT_X 9 // where the current from the Treasury leaves you, in the Gate Hall\n#define RUINS_CURRENT_Y 12')
    assert len(SPOTS) == 12, len(SPOTS)
    return rooms


def check_room(r, blocks):
    """every object, sign reader and warp stands where it should: balls and people on open floor, reachable from the way in"""
    w = r.w; solid = lambda x, y: blocks[y * w + x] & SOLID
    for o in r.objects:
        if o['graphics_id'] != 'OBJ_EVENT_GFX_WISP': assert not solid(o['x'], o['y']), (r.name, o)
    for wp in r.warps: assert not solid(wp['x'], wp['y']) or (wp['y'] == 2 and r.g[2][wp['x']] == ('d', 0x3A9)), (r.name, wp)   # a shut door opens on load
    for s in SPOTS:
        if s[0] == r.name:
            for x, y in s[3]: assert not solid(x, y), (r.name, s)


def underwater(kit, var, pieces):
    """the sea floor under the bay: Route C's floor, set where the bay's dive water lies over open floor, the pieces as the mockup
    places them, and the hatch"""
    W_, H_ = 84, 38
    isl = layout_cells('EightIsland'); deep = {(i % W_, i // W_) for i, v in enumerate(isl) if v & 1023 in (0x14E, 0x14F)}
    c = route_c_floor(); cw, ch = 40, 24; assert len(c) == cw * ch
    def score(ox, oy):
        """how many of the bay's dive squares land on Route C's open floor"""
        n = 0
        for (x, y) in deep:
            cx, cy = x - ox, y - oy
            if not (0 <= cx < cw and 0 <= cy < ch): return -1
            n += not c[cy * cw + cx] & SOLID
        return n
    best, ox, oy = max((score(ox, oy), ox, oy) for ox in range(W_ - cw + 1) for oy in range(H_ - ch + 1))
    assert best >= len(deep) - 6, ('the bay fits badly', best, len(deep))  # the rest are opened out of the rock
    # the pieces as seafloor.place puts them, but kept off the dive water and a square round it
    g = [[v & 0x3FF for v in c[i:i + cw]] for i in range(0, len(c), cw)]; keep_off = {(x - ox + i, y - oy + j) for x, y in deep for i in (-1, 0, 1) for j in (-1, 0, 1)}
    used, spots = set(keep_off), []
    for n, x0, y0 in F.WANT:
        im, _ = S.raw(n); w, h = im.width // 16, im.height // 16
        for _, x, y in sorted(((x - x0) ** 2 + (y - y0) ** 2, x, y) for y in range(len(g) - h + 1) for x in range(cw - w + 1)):
            cells = {(x + i, y + j) for i in range(w) for j in range(h)}
            ring = {(x + i, y + j) for i in range(-1, w + 1) for j in range(-1, h + 1)}
            if all(g[cy][cx] in F.FLOORS for cx, cy in cells) and not ring & used:
                used |= cells; spots.append((n, x, y)); break
    piece_cells = {}
    for n, x, y in spots:
        for j, row in enumerate(pieces[n]):
            for i, m in enumerate(row):
                if m: piece_cells[(x + i, y + j)] = (n, m)
    out = [ROCK | SOLID] * (W_ * H_)
    for cy in range(ch):
        for cx in range(cw):
            v = c[cy * cw + cx]; x, y = cx + ox, cy + oy
            if v & 1023 == EMERGE and (x, y) not in deep: v = FLOOR_UW | (3 << 12)
            out[y * W_ + x] = v
    for (x, y) in deep: out[y * W_ + x] = EMERGE | (3 << 12)
    hatch = None
    for (cx, cy), (n, m) in piece_cells.items():
        x, y = cx + ox, cy + oy; solid = n in ('mound', 'boulders')
        if n == 'hatch' and (cx, cy) == next((px + 1, py + 1) for q, px, py in spots if q == 'hatch'): m = var['hatch']; hatch = (x, y); solid = False
        out[y * W_ + x] = m | (SOLID if solid else 0) | ((0 if solid else 3) << 12)
    assert hatch
    open_floor = [(x, y) for y in range(H_) for x in range(W_) if out[y * W_ + x] & 1023 == FLOOR_UW and not out[y * W_ + x] & SOLID]
    near = sorted(open_floor, key=lambda p: (p[0] - hatch[0]) ** 2 + (p[1] - hatch[1]) ** 2)
    balls = [near[12], near[40]]
    return out, (ox, oy), hatch, balls, sorted(deep)


# ================================================================================================ the scripts
BRAILLE = {
    'Breath': ['THE SEA LENDS', 'YOU BREATH.', 'IT WILL ASK', 'FOR IT BACK.'],
    'Lamps': ['THREE LAMPS', 'WAKE THE', 'DEEP DOOR.'],
    'Where': ['WEST: STONE.', 'EAST: STILL.', 'BEYOND: DARK.'],
    'Rubble': ['BREAK THE', 'THIRD STONE', 'FROM THE', 'DOOR.'],
    'Still': ['BE STILL.', 'THE ROOM', 'IS LISTENING.'],
    'Dark': ['NO SUN', 'REACHES HERE.', 'BRING A LIGHT', 'THAT SWIMS.'],
    'Walk': ['UP THREE. LEFT TWO.', 'UP FOUR. RIGHT FIVE.', 'UP TWO. LEFT THREE.', 'UP ONE.'],
    'Guardians': ['THE GUARDIANS', 'SIT ON THEIR', 'STONES. THEN', 'WE OPEN.'],
    'Echo': ['LEFT. AHEAD.', 'RIGHT. AHEAD.'],
    'Oldest': ['ONLY ONE', 'OLDER THAN', 'THE CITY', 'MAY PASS.'],
    'Altar': ['GIVE THE SEA', 'A PEARL.', 'THE SEA GIVES', 'BACK.'],
    'City': ['WE GAVE OUR', 'CITY TO THE', 'SEA, SO THE', 'SEA WOULD', 'KEEP IT.'],
}
WRITING = 'msgbox(format("There\'s writing on the stone, in raised dots."))'


def braille_raw(keys):
    out = ['raw `']
    for k in keys:
        lines = BRAILLE[k]; assert len(lines) <= 5 and all(len(l) <= 26 and re.fullmatch(r"[A-Z ,.?!:]+", l) for l in lines), k
        out += [f'AbyssalRuins_Braille_{k}:', '\tbrailleformat 0, 0, 0, 0, 0, 0']
        out += [f'\t.braille "{l}\\n"' for l in lines[:-1]] + [f'\t.braille "{lines[-1]}$"']
    return '\n'.join(out + ['`'])


def read(script, key, after=''):
    return f'''script {script} {{
    lockall
    {WRITING}
    braillemsgbox(AbyssalRuins_Braille_{key})
{after}    releaseall
}}
'''


def door_open(x, kit, var):
    return f'setmetatile({x}, 1, {kit[("d", 0x3B4)]:#x}, TRUE)\n        setmetatile({x}, 2, {var["north"]:#x}, FALSE)'


def scripts(rooms, kit, var):
    S = {}
    deep = 'flag(FLAG_RUINS_LAMP_RUBBLE) && flag(FLAG_RUINS_LAMP_STILL) && flag(FLAG_RUINS_LAMP_DARK)'
    spot_scripts = '\n'.join(f'script {P}EventScript_Spot{n} {{\n    setvar(VAR_0x8004, {n})\n    goto({P}EventScript_Spot)\n}}\n' for _, _, n, _ in SPOTS)
    S['GateHall'] = f'''// The Gate Hall: the hatch from the sea floor, the two wings, and the Deep Door (docs/orchid/eight_island.md, section 3).
// Written by dev_scripts/eight_island/install_ruins.py. The scripts every chamber shares are here too.
mapscripts {P}GateHall_MapScripts {{
    MAP_SCRIPT_ON_LOAD {{
        if ({deep}) {{
            {door_open(10, kit, var)}
        }}
    }}
    MAP_SCRIPT_ON_TRANSITION {{
        setflag(FLAG_RUINS_ENTERED)
        callnative(AbyssalRuins_Scatter)
    }}
}}

{read(P + 'GateHall_EventScript_PlaqueBreath', 'Breath')}
{read(P + 'GateHall_EventScript_PlaqueLamps', 'Lamps')}
{read(P + 'GateHall_EventScript_PlaqueWhere', 'Where')}
// ---- shared by every chamber
script {P}EventScript_Tug {{
    lockall
    msgbox(format("Your Pokémon tugs at you. It wants to go up."))
    releaseall
}}

script {P}EventScript_OutOfAir {{
    lockall
    msgbox(format("You're out of breath! Your Pokémon carries you up to the surface."))
    closemessage
    setvar(VAR_SEVII_AIR, RUINS_OUT_OF_AIR)
    warp(MAP_EIGHT_ISLAND, 45, 27)
    waitstate
    releaseall
}}

script {P}EventScript_LampLit {{
    if ({deep}) {{
        msgbox(format("Somewhere far off, stone grinds on stone."))
    }}
    return
}}

// the day's scatter: VAR_0x8004 is the spot
script {P}EventScript_Spot {{
    callnative(AbyssalRuins_SpotItem)
    finditem(VAR_0x8005)
}}

{spot_scripts}
{braille_raw(['Breath', 'Lamps', 'Where'])}
'''
    S['RubbleHall'] = f'''// The Rubble Hall (west): Rock Smash the third stone from the door, and the lamp behind it lights
mapscripts {P}RubbleHall_MapScripts {{
    MAP_SCRIPT_ON_TRANSITION {{
        callnative(AbyssalRuins_Scatter)
        if (flag(FLAG_RUINS_LAMP_RUBBLE)) {{
            setflag(FLAG_TEMP_13)
        }} else {{
            setflag(FLAG_TEMP_1)
        }}
    }}
}}

{read(P + 'RubbleHall_EventScript_Plaque', 'Rubble')}
// the third stone from the door: Rock Smash as EventScript_RockSmash does it, then the lamp
script {P}RubbleHall_EventScript_Stone {{
    lockall
    checkfieldmove(FIELD_MOVE_ROCK_SMASH, TRUE)
    if (var(VAR_RESULT) == PARTY_SIZE) {{
        goto(EventScript_CantSmashRock)
    }}
    setfieldeffectargument(0, VAR_RESULT)
    bufferpartymonnick(STR_VAR_1, VAR_RESULT)
    buffermovename(STR_VAR_2, MOVE_ROCK_SMASH)
    msgbox(format("This rock appears to be breakable. Would you like to use Rock Smash?"), MSGBOX_YESNO)
    if (var(VAR_RESULT) == NO) {{
        goto(EventScript_CancelSmash)
    }}
    msgbox(format("{{STR_VAR_1}} used {{STR_VAR_2}}!"))
    closemessage
    setfieldeffectargument(3, 0)
    dofieldeffect(FLDEFF_USE_ROCK_SMASH)
    waitstate
    applymovement(VAR_LAST_TALKED, {P}Movement_SmashRock)
    waitmovement(0)
    removeobject(VAR_LAST_TALKED)
    clearflag(FLAG_TEMP_1)
    addobject(LOCALID_RUINS_RUBBLE_LAMP)
    msgbox(format("The old lamp flickers, then burns blue."))
    setflag(FLAG_RUINS_LAMP_RUBBLE)
    call({P}EventScript_LampLit)
    releaseall
}}

movement {P}Movement_SmashRock {{
    rock_smash_break
}}

{braille_raw(['Rubble'])}
'''
    S['StillRoom'] = f'''// The Still Room (east): a minute on the ring without moving (src/abyssal_ruins.c counts it), and the lamp in the far wall lights
mapscripts {P}StillRoom_MapScripts {{
    MAP_SCRIPT_ON_TRANSITION {{
        callnative(AbyssalRuins_Scatter)
        if (!flag(FLAG_RUINS_LAMP_STILL)) {{
            setflag(FLAG_TEMP_1)
        }}
        if (!flag(FLAG_RUINS_LAMP_STILL) || flag(FLAG_ITEM_ABYSSAL_RUINS_SPOOKY_PLATE)) {{
            setflag(FLAG_TEMP_2)
        }}
    }}
}}

{read(P + 'StillRoom_EventScript_Plaque', 'Still')}
script {P}StillRoom_EventScript_Wake {{
    lockall
    playse(SE_M_HEAL_BELL)
    msgbox(format("The ring under your feet hums. A lamp in the wall wakes."))
    closemessage
    setflag(FLAG_RUINS_LAMP_STILL)
    clearflag(FLAG_TEMP_1)
    addobject(LOCALID_RUINS_STILL_LAMP)
    if (!flag(FLAG_ITEM_ABYSSAL_RUINS_SPOOKY_PLATE)) {{
        clearflag(FLAG_TEMP_2)
        addobject(LOCALID_RUINS_STILL_PLATE)
        msgbox(format("Something rises out of the floor."))
    }}
    call({P}EventScript_LampLit)
    releaseall
}}

script {P}StillRoom_EventScript_SpookyPlate {{
    finditem(ITEM_SPOOKY_PLATE)
    if (var(VAR_0x8007) == TRUE) {{
        setflag(FLAG_ITEM_ABYSSAL_RUINS_SPOOKY_PLATE)
    }}
}}

{braille_raw(['Still'])}
'''
    S['DarkGallery'] = f'''// The Dark Gallery: dark as a cave without Flash, unless a Chinchou or a Lanturn comes along (AbyssalRuins_HasLight)
mapscripts {P}DarkGallery_MapScripts {{
    MAP_SCRIPT_ON_TRANSITION {{
        callnative(AbyssalRuins_Scatter)
        if (!flag(FLAG_RUINS_LAMP_DARK)) {{
            setflag(FLAG_TEMP_1)
        }}
    }}
    MAP_SCRIPT_ON_FRAME_TABLE [
        VAR_TEMP_1, 0: {P}DarkGallery_EventScript_Light
    ]
}}

script {P}DarkGallery_EventScript_Light {{
    setvar(VAR_TEMP_1, 1)
    callnative(AbyssalRuins_LightMon)
    if (var(VAR_RESULT) < PARTY_SIZE) {{
        lockall
        bufferpartymonnick(STR_VAR_1, VAR_RESULT)
        msgbox(format("{{STR_VAR_1}}'s light fills the gallery."))
        releaseall
    }}
}}

{read(P + 'DarkGallery_EventScript_Plaque', 'Dark')}
script {P}DarkGallery_EventScript_Lamp {{
    lockall
    if (flag(FLAG_RUINS_LAMP_DARK)) {{
        msgbox(format("The old lamp burns blue."))
        releaseall
        end
    }}
    clearflag(FLAG_TEMP_1)
    addobject(LOCALID_RUINS_DARK_LAMP)
    msgbox(format("The old lamp flickers, then burns blue."))
    setflag(FLAG_RUINS_LAMP_DARK)
    call({P}EventScript_LampLit)
    releaseall
}}

{braille_raw(['Dark'])}
'''
    S['Walk'] = f'''// The Walk: one way across the floor, as the plaque spells it. Off it, a current sweeps you back (src/abyssal_ruins.c)
mapscripts {P}Walk_MapScripts {{
    MAP_SCRIPT_ON_TRANSITION {{
        callnative(AbyssalRuins_Scatter)
    }}
}}

{read(P + 'Walk_EventScript_Plaque', 'Walk')}
script {P}Walk_EventScript_Current {{
    lockall
    msgbox(format("A current catches you and carries you back!"))
    closemessage
    warpsilent(MAP_ABYSSAL_RUINS_WALK, 9, 13)
    waitstate
    releaseall
}}

{braille_raw(['Walk'])}
'''
    S['GuardiansHall'] = f'''// The Guardians' Hall: Strength, two statues onto the two square stones (AbyssalRuins_BoulderPushed)
mapscripts {P}GuardiansHall_MapScripts {{
    MAP_SCRIPT_ON_LOAD {{
        if (flag(FLAG_RUINS_GUARDIANS)) {{
            {door_open(10, kit, var)}
        }}
    }}
    MAP_SCRIPT_ON_TRANSITION {{
        setvar(VAR_SEVII_ECHO, 0)
        callnative(AbyssalRuins_Scatter)
        if (flag(FLAG_RUINS_GUARDIANS)) {{
            setobjectxyperm(LOCALID_RUINS_GUARDIAN_1, 6, 8)
            setobjectxyperm(LOCALID_RUINS_GUARDIAN_2, 14, 8)
        }}
    }}
}}

{read(P + 'GuardiansHall_EventScript_Plaque', 'Guardians')}
script {P}GuardiansHall_EventScript_Open {{
    lockall
    playse(SE_M_STRENGTH)
    msgbox(format("The guardians are home. The door opens."))
    closemessage
    setflag(FLAG_RUINS_GUARDIANS)
    {door_open(10, kit, var)}
    special(DrawWholeMapView)
    releaseall
}}

{braille_raw(['Guardians'])}
'''
    echo_items = '\n'.join(f'''script {P}EchoHalls_EventScript_{n.title()} {{
    finditem(ITEM_{item})
    if (var(VAR_0x8007) == TRUE) {{
        setflag(FLAG_ITEM_ABYSSAL_RUINS_ECHO_{n})
    }}
}}
''' for n, item in (('GOLD', 'RELIC_GOLD'), ('AMBER', 'OLD_AMBER'), ('SILVER', 'RELIC_SILVER')))
    S['EchoHalls'] = f'''// The Echo Halls: one room that stands for four. VAR_SEVII_ECHO counts the right turns (west, north, east, north); a wrong one
// brings you back to the first hall. The three items lie only in the last
mapscripts {P}EchoHalls_MapScripts {{
    MAP_SCRIPT_ON_TRANSITION {{
        callnative(AbyssalRuins_Scatter)
        if (var(VAR_SEVII_ECHO) != 3 || flag(FLAG_ITEM_ABYSSAL_RUINS_ECHO_GOLD)) {{
            setflag(FLAG_TEMP_1)
        }}
        if (var(VAR_SEVII_ECHO) != 3 || flag(FLAG_ITEM_ABYSSAL_RUINS_ECHO_AMBER)) {{
            setflag(FLAG_TEMP_2)
        }}
        if (var(VAR_SEVII_ECHO) != 3 || flag(FLAG_ITEM_ABYSSAL_RUINS_ECHO_SILVER)) {{
            setflag(FLAG_TEMP_3)
        }}
    }}
}}

{read(P + 'EchoHalls_EventScript_Plaque', 'Echo')}
script {P}EchoHalls_EventScript_West {{
    setvar(VAR_0x8004, 0)
    goto({P}EchoHalls_EventScript_Turn)
}}

script {P}EchoHalls_EventScript_North {{
    setvar(VAR_0x8004, 1)
    goto({P}EchoHalls_EventScript_Turn)
}}

script {P}EchoHalls_EventScript_East {{
    setvar(VAR_0x8004, 2)
    goto({P}EchoHalls_EventScript_Turn)
}}

script {P}EchoHalls_EventScript_Turn {{
    lockall
    if (flag(FLAG_RUINS_ECHO) && var(VAR_0x8004) == 1) {{
        warp(MAP_ABYSSAL_RUINS_OLDEST_DOOR, 0)
        waitstate
    }}
    if (var(VAR_SEVII_ECHO) == 0 && var(VAR_0x8004) == 0) {{
        setvar(VAR_SEVII_ECHO, 1)
    }} elif (var(VAR_SEVII_ECHO) == 1 && var(VAR_0x8004) == 1) {{
        setvar(VAR_SEVII_ECHO, 2)
    }} elif (var(VAR_SEVII_ECHO) == 2 && var(VAR_0x8004) == 2) {{
        setvar(VAR_SEVII_ECHO, 3)
    }} elif (var(VAR_SEVII_ECHO) == 3 && var(VAR_0x8004) == 1) {{
        setflag(FLAG_RUINS_ECHO)
        warp(MAP_ABYSSAL_RUINS_OLDEST_DOOR, 0)
        waitstate
    }} else {{
        setvar(VAR_SEVII_ECHO, 0)
    }}
    warpsilent(MAP_ABYSSAL_RUINS_ECHO_HALLS, 8, 11)
    waitstate
    releaseall
}}

{echo_items}
{braille_raw(['Echo'])}
'''
    S['OldestDoor'] = f'''// The Oldest Door: it opens for a Pokémon woken from a fossil (AbyssalRuins_FossilMon)
mapscripts {P}OldestDoor_MapScripts {{
    MAP_SCRIPT_ON_LOAD {{
        if (flag(FLAG_RUINS_OLDEST_DOOR)) {{
            {door_open(8, kit, var)}
        }}
    }}
    MAP_SCRIPT_ON_TRANSITION {{
        callnative(AbyssalRuins_Scatter)
    }}
}}

script {P}OldestDoor_EventScript_Plaque {{
    lockall
    {WRITING}
    braillemsgbox(AbyssalRuins_Braille_Oldest)
    if (!flag(FLAG_RUINS_OLDEST_DOOR)) {{
        callnative(AbyssalRuins_FossilMon)
        if (var(VAR_RESULT) < PARTY_SIZE) {{
            bufferpartymonnick(STR_VAR_1, VAR_RESULT)
            msgbox(format("{{STR_VAR_1}} swims up to the door. The door knows it, and opens."))
            closemessage
            setflag(FLAG_RUINS_OLDEST_DOOR)
            {door_open(8, kit, var)}
            special(DrawWholeMapView)
        }} else {{
            msgbox(format("The door doesn't move."))
        }}
    }}
    releaseall
}}

{braille_raw(['Oldest'])}
'''
    S['Altar'] = f'''// The Altar, and the Treasury behind its door (drawn off to the right of the same map). A Pearl opens it; the current in the
// Treasury carries you back up to the Gate Hall
mapscripts {P}Altar_MapScripts {{
    MAP_SCRIPT_ON_LOAD {{
        if (flag(FLAG_RUINS_ALTAR)) {{
            {door_open(11, kit, var)}
        }}
    }}
    MAP_SCRIPT_ON_TRANSITION {{
        callnative(AbyssalRuins_Scatter)
    }}
}}

script {P}Altar_EventScript_PlaqueAltar {{
    lockall
    {WRITING}
    braillemsgbox(AbyssalRuins_Braille_Altar)
    if (!flag(FLAG_RUINS_ALTAR)) {{
        checkitem(ITEM_PEARL)
        if (var(VAR_RESULT) == FALSE) {{
            msgbox(format("You don't have anything to give."))
        }} else {{
            msgbox(format("Give the sea a Pearl?"), MSGBOX_YESNO)
            if (var(VAR_RESULT) == YES) {{
                removeitem(ITEM_PEARL)
                msgbox(format("You placed the Pearl on the altar. The water stirs. The treasury door opens."))
                closemessage
                setflag(FLAG_RUINS_ALTAR)
                {door_open(11, kit, var)}
                special(DrawWholeMapView)
            }}
        }}
    }}
    releaseall
}}

{read(P + 'Altar_EventScript_PlaqueCity', 'City')}
script {P}Altar_EventScript_Current {{
    lockall
    msgbox(format("A strong current lifts you and carries you up!"))
    closemessage
    warpsilent(MAP_ABYSSAL_RUINS_GATE_HALL, 9, 12)
    waitstate
    releaseall
}}

{braille_raw(['Altar', 'City'])}
'''
    return S


# ================================================================================================ wild Pokémon (Kanto and Johto only)
WEED = [('CHINCHOU', 60, 63), ('SHELLDER', 60, 64), ('HORSEA', 61, 64), ('QWILFISH', 62, 65), ('LANTURN', 64, 66)]
WEED_NEAR = [('CHINCHOU', 60, 63), ('SHELLDER', 60, 64), ('CORSOLA', 61, 65), ('OCTILLERY', 62, 65), ('LANTURN', 64, 66)]
WEED_DEEP = [('CHINCHOU', 60, 63), ('HORSEA', 61, 64), ('QWILFISH', 62, 65), ('SEADRA', 63, 66), ('LANTURN', 64, 66)]
SEA_FLOOR = [('CHINCHOU', 60, 63), ('SHELLDER', 60, 64), ('CORSOLA', 61, 65), ('QWILFISH', 62, 65), ('LANTURN', 64, 66)]
SURF = [('TENTACOOL', 55, 60), ('TENTACRUEL', 58, 65), ('LAPRAS', 60, 65), ('MANTINE', 58, 63), ('MANTINE', 62, 65)]
FISH = [('MAGIKARP', 10, 20), ('KRABBY', 10, 20), ('MAGIKARP', 40, 50), ('KRABBY', 40, 50), ('REMORAID', 40, 50),
        ('GYARADOS', 60, 66), ('SEADRA', 60, 66), ('OCTILLERY', 60, 66), ('KINGLER', 60, 66), ('KINGDRA', 64, 66)]


def mons(rows): return [{'min_level': a, 'max_level': b, 'species': 'SPECIES_' + s} for s, a, b in rows]


def wild(name, water, rate=8, fish=None):
    f = 'src/data/wild_encounters.json'; t = K.rd(f); label = 'gSevii_' + name.replace('_', '')
    e = {'map': 'MAP_' + K.const(name), 'base_label': label, 'water_mons': {'encounter_rate': rate, 'mons': mons(water)}}
    if fish: e['fishing_mons'] = {'encounter_rate': 20, 'mons': mons(fish)}
    old = t.find(f'"base_label": "{label}"')
    if old >= 0: i = t.rindex('\n        {\n', 0, old) + 1; t = t[:i] + t[t.index('\n        },\n', i) + len('\n        },\n'):]
    i = t.index('"base_label": "gSevii_EightIsland"') if name != 'EightIsland' else t.index('"base_label": "gSevii_NineIsland') if '"base_label": "gSevii_NineIsland' in t else t.index('"base_label": "gSevii_SixIslandWaterPath"')
    a = t.rindex('\n        {\n', 0, i) + 1; b = t.index('\n        },\n', i) + len('\n        },\n')
    t = t[:b] + '        ' + json.dumps(e, indent=2).replace('\n', '\n        ') + ',\n' + t[b:]
    json.loads(t); K.wr(f, t)


# ================================================================================================ the island: the dive spot, and Billy on the beach
ISLAND_SCRIPTS_OLD = """mapscripts EightIsland_MapScripts {
    MAP_SCRIPT_ON_TRANSITION {
        setflag(FLAG_VISITED_EIGHT_ISLAND)
    }
}"""
ISLAND_SCRIPTS = """mapscripts EightIsland_MapScripts {
    MAP_SCRIPT_ON_TRANSITION {
        setflag(FLAG_VISITED_EIGHT_ISLAND)
        if (var(VAR_SEVII_AIR) != RUINS_OUT_OF_AIR || flag(FLAG_RUINS_OUT_OF_AIR_ONCE)) {
            setflag(FLAG_TEMP_1)
        }
    }
    MAP_SCRIPT_ON_FRAME_TABLE [
        VAR_SEVII_AIR, RUINS_OUT_OF_AIR: EightIsland_EventScript_CameTo
    ]
}

// out of air in the Abyssal Ruins (AbyssalRuins_EventScript_OutOfAir): you come to on Billy's beach. The first time, Billy is there
script EightIsland_EventScript_CameTo {
    lockall
    setvar(VAR_SEVII_AIR, 0)
    if (flag(FLAG_RUINS_OUT_OF_AIR_ONCE)) {
        msgbox(format("You came to on the beach. Your Pokémon looks relieved."))
        releaseall
        end
    }
    turnobject(LOCALID_PLAYER, DIR_EAST)
    msgbox(format("Goodness! Your Pokémon brought you all the way up. Are you all right?\\pThat happens to everyone who goes down there. You'll get further next time."))
    setflag(FLAG_RUINS_OUT_OF_AIR_ONCE)
    releaseall
}

script EightIsland_EventScript_BeachBilly {
    msgbox(format("Have a rest before you go down again. The ruins will still be there."), MSGBOX_NPC)
}"""

UNDERWATER_PORY = """// The sea floor under Eight Island's bay, and the hatch into the Abyssal Ruins. Your Pokémon can breathe here, so the air refills.
// Written by dev_scripts/eight_island/install_ruins.py
mapscripts Underwater_EightIsland_MapScripts {
    MAP_SCRIPT_ON_TRANSITION {
        setvar(VAR_SEVII_AIR, RUINS_AIR)
    }
}
"""


def island():
    f = 'data/maps/EightIsland/map.json'; d = json.loads(K.rd(f))
    d['connections'] = [{'map': 'MAP_UNDERWATER_EIGHT_ISLAND', 'offset': 0, 'direction': 'dive'}]
    d['object_events'] = [o for o in d['object_events'] if o.get('local_id') != 'LOCALID_EIGHT_BEACH_BILLY']
    d['object_events'].append(K.obj('GENTLEMAN', 46, 27, script='EightIsland_EventScript_BeachBilly', move='FACE_LEFT', flag='FLAG_TEMP_1', id='LOCALID_EIGHT_BEACH_BILLY'))
    K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    p = 'data/maps/EightIsland/scripts.pory'; t = K.rd(p)
    if 'EightIsland_EventScript_BeachBilly' in t:                     # written before: replace it whole
        a = t.index('mapscripts EightIsland_MapScripts {'); b = t.index('}', t.index('script EightIsland_EventScript_BeachBilly')) + 1
        t = t[:a] + ISLAND_SCRIPTS + t[b:]
    else:
        assert ISLAND_SCRIPTS_OLD in t; t = t.replace(ISLAND_SCRIPTS_OLD, ISLAND_SCRIPTS)
    K.wr(p, t)


HEADER_TOP = """#ifndef GUARD_CONSTANTS_ABYSSAL_RUINS_H
#define GUARD_CONSTANTS_ABYSSAL_RUINS_H

// Written by dev_scripts/eight_island/install_ruins.py, for src/abyssal_ruins.c: where things are in the chambers

"""


# ================================================================================================ main
def main():
    assert MB['MB_NO_SURFACING'] == 0x19 and MB['MB_SEAWEED_NO_SURFACING'] == 0x2A, 'behaviour numbers'
    specs = chambers(); s, kit, var, pieces = build_tileset(specs)
    rooms = chambers_maps()
    for name, note in ITEMS: X.claim(name, 'item', note, start=0x458)
    black = kit[BLACK] | SOLID
    for name, r in rooms.items():
        blocks = r.blocks(kit, var); check_room(r, blocks)
        K.layout(P + name, blocks, r.w, 'gTileset_General', 'gTileset_Underwater', border=[black] * 4)
        K.new_map(P + name, MAPSEC, objects=r.objects, warps=r.warps, steps=r.steps, signs=r.signs, music='MUS_SEALED_CHAMBER',
                  weather='UNDERWATER_BUBBLES', kind='UNDERWATER', flash=(name == 'DarkGallery'), show=(name == 'GateHall'))
    for name, text in scripts(rooms, kit, var).items(): K.wr(f'data/maps/{P}{name}/scripts.pory', text)

    # the sea floor under the bay
    cells, (ox, oy), hatch, balls, deep = underwater(kit, var, pieces)
    K.layout('Underwater_EightIsland', cells, 84, 'gTileset_General', 'gTileset_Underwater', border=[ROCK | SOLID] * 4)
    flags = [X.claim('FLAG_ITEM_UNDERWATER_EIGHT_ISLAND_' + n, 'item', 'the sea floor under the bay', start=0x458) for n in ('PEARL', 'STARDUST')]
    objs = [K.obj('ITEM_BALL', x, y, script='Common_EventScript_FindItem', move='NONE', flag=fl) | {'trainer_sight_or_berry_tree_id': 'ITEM_' + it}
            for (x, y), it, fl in zip(balls, ('PEARL', 'STARDUST'), flags)]
    K.new_map('Underwater_EightIsland', 'EIGHT_ISLAND', objects=objs, warps=[K.warp(hatch[0], hatch[1], 'MAP_' + K.const(P + 'GateHall'), 0, z=3)],
              music='MUS_UNDERWATER', weather='UNDERWATER_BUBBLES', kind='UNDERWATER', connections=[{'map': 'MAP_EIGHT_ISLAND', 'offset': 0, 'direction': 'emerge'}])
    K.wr('data/maps/Underwater_EightIsland/scripts.pory', UNDERWATER_PORY)
    island()

    # the C side's numbers
    spots = ', \\\n    '.join('{MAP_%s, %s, %d, {%s}}' % (K.const(P + m), lid, n, ', '.join('{%d, %d}' % q for q in sq)) for m, lid, n, sq in SPOTS)
    K.wr('include/constants/abyssal_ruins.h', HEADER_TOP + '\n'.join(HEADER) + '\n\n// the day\'s twelve spots: map, object, spot, its three squares\n#define RUINS_SPOTS { \\\n    ' + spots + ' \\\n}\n\n#endif // GUARD_CONSTANTS_ABYSSAL_RUINS_H\n')

    # wild Pokémon
    wild('EightIsland', SURF, rate=4, fish=FISH)
    wild('Underwater_EightIsland', SEA_FLOOR, rate=4)
    for name in rooms:
        if any(c == 'weed' for row in rooms[name].g for c in row):
            wild(P + name, WEED_NEAR if name in ('GateHall', 'RubbleHall') else WEED_DEEP if name == 'GuardiansHall' else WEED)
    print('rooms', ', '.join(f'{n} {r.w}x{r.h}' for n, r in rooms.items()), '| sea floor at', (ox, oy), 'hatch', hatch, '| item flags', len(ITEMS) + 2)


if __name__ == '__main__':
    main()
