"""E1, Eight Island: its own tileset (gTileset_EightIsland, a copy of gTileset_SeviiIslands keeping only what the island uses, plus
the owner's palms, parasols and bench and the Sea-glass Lab), the island's layout B, its rooms, the ferry, the region map, flying,
the map preview, the islanders and the four Trainers, and the wild Pokemon.

It can run again: everything it writes it rewrites. Scripts (.pory) are written by hand.
usage: .venv/bin/python -B dev_scripts/eight_island/install_e1.py
"""
import collections, json, os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'sevii'))
import island as I                                                    # noqa: E402
import kit as K                                                       # noqa: E402
import towns                                                          # noqa: E402
from PIL import Image                                                 # noqa: E402

NAME, DIR = 'EightIsland', 'eight_island'
FREE_PALS = [7, 8, 11, 12]                                            # gTileset_SeviiIslands' palettes that layout B doesn't use
ANIM = set(range(512 + 128, 512 + 160)) | set(range(512 + 448, 512 + 452))   # InitTilesetAnim_Rustboro writes these tiles
SOLID = 0x400


def rgb5(c): return tuple(min(248, v // 8 * 8) for v in c[:3])


def new_art():
    """every piece to add, as (name, x, y, picture) on the island's grid: the props, and the Lab"""
    from supplied import piece as cut
    from lab_exterior import lab_image
    art = [(n, x, y, cut(n)) for n, x, y in I.PROPS]
    art += [('lab', x, y, lab_image(1)) for x, y in I.LABS]
    return art


def quarters(im):
    """a 16 x 16 picture's four 8 x 8 quarters, each as rows of colours (None where clear)"""
    px = im.load()
    return [[[rgb5(px[q % 2 * 8 + x, q // 2 * 8 + y]) if px[q % 2 * 8 + x, q // 2 * 8 + y][3] > 127 else None for x in range(8)] for y in range(8)] for q in range(4)]


def pack(sets, pals_free=FREE_PALS, tries=4000):
    """colour sets (one per 8 x 8 tile) into palettes of 15 colours. Greedy, biggest first, each set where it grows a palette least;
    if that fails, the same in shuffled orders until one fits"""
    import random
    uniq = sorted(set(map(frozenset, sets)), key=len, reverse=True); rnd = random.Random(8)
    for k in range(tries):
        order = uniq if k == 0 else sorted(uniq, key=lambda s: (-len(s) + rnd.random() * 3))
        pals = {p: set() for p in pals_free}; where = {}
        for s in order:
            fit = [(len(pals[p] | s) - len(pals[p]), rnd.random() if k else 0, p) for p in pals_free if len(pals[p] | s) <= 15]
            if not fit: break
            p = min(fit)[2]; pals[p] |= s; where[s] = p
        else:
            return pals, where
    raise AssertionError('no packing found')


def merge(cells):
    """the two closest colours among these cells become one (the one more pixels use), so they pack into fewer palettes"""
    sys.path.insert(0, HERE); from supplied import lab
    n = collections.Counter(c for _, _, _, q in cells for t in q for r in t for c in r if c); cs = list(n)
    d, a, b = min((sum((u - v) ** 2 for u, v in zip(lab(a), lab(b))) ** .5, a, b) for i, a in enumerate(cs) for b in cs[i + 1:])
    keep, gone = (a, b) if n[a] >= n[b] else (b, a); print('  merged', gone, 'into', keep, 'distance %.1f' % d)
    for _, _, _, q in cells:
        for t in q:
            for r in t:
                for i, c in enumerate(r):
                    if c == gone: r[i] = keep


def build_tileset(g):
    """gTileset_EightIsland: the island's own metatiles kept where they are (so its grid needs no renumbering), the rest blanked and
    their tiles freed (not the animated water's), then the new pieces' metatiles in the blank slots. Returns {(x, y): metatile}"""
    s = K.Set('sevii_islands', DIR, primary='general')
    used = {v for r in g for v in r if v >= 512}
    s.keep(used); s.free = [n for n in s.free if n not in ANIM]
    blank = [512 + i for i, m in enumerate(s.metas) if 512 + i not in used and not any(e & 1023 for e in m)]
    for i in range(len(s.metas)):
        if 512 + i not in used: s.metas[i] = (0,) * 8; s.attrs[i] = 0
    for p in FREE_PALS: assert not any(e >> 12 == p for v in used for e in s.metas[v - 512] if e & 1023), ('palette in use', p)
    art = new_art(); cells = []
    for n, x0, y0, im in art:
        for j in range(im.height // 16):
            for i in range(im.width // 16):
                q = quarters(im.crop((i * 16, j * 16, i * 16 + 16, j * 16 + 16)))
                if any(c for t in q for r in t for c in r): cells.append((n, x0 + i, y0 + j, q))
    pals, where = {}, {}
    for lab, ps in ((False, FREE_PALS[:2]), (True, FREE_PALS[2:])):        # the props in 7 and 8, the Lab in 11 and 12
        mine = [c for c in cells if (c[0] == 'lab') == lab]
        while True:
            try: p2, w2 = pack([x for x in ({c for r in t for c in r if c} for _, _, _, q in mine for t in q) if x], ps, tries=600); break
            except AssertionError: merge(mine)
        pals.update(p2); where.update(w2)
    for p, cols in pals.items():
        cols = sorted(cols, key=lambda c: -sum(c)); s.pals[p][:] = [(0, 0, 0)] + cols + [(0, 0, 0)] * (15 - len(cols))
    out, made = {}, {}
    for n, x, y, q in cells:
        ents = []
        for t in q:
            cs = frozenset(c for r in t for c in r if c)
            if not cs: ents.append(0); continue
            p = where[cs]
            cols = s.pals[p]; idx = [[cols.index(c) if c else 0 for c in r] for r in t]
            e = s.tile(idx); ents.append(e | p << 12)
        ground = g[y][x]; key = (ground, tuple(ents))
        if key not in made:
            lo = s.pair.meta(ground)[:4]; slot = blank.pop(0)
            s.metas[slot - 512] = tuple(lo) + tuple(ents); s.attrs[slot - 512] = K.COVERED; made[key] = slot
        out[(x, y)] = made[key]
    s.save(); print('tileset:', len(made), 'new metatiles,', len(blank), 'blank left,', len(s.tiles), 'tiles,', {p: len(v) for p, v in pals.items()}, 'colours a palette')
    return s, out


def blocks(g, new):
    """whole blocks: each old metatile laid as the other islands lay it; the new pieces solid, at the height of the ground under them"""
    towns.blocks(); own = collections.defaultdict(collections.Counter)
    for l in json.loads(K.rd('data/layouts/layouts.json'))['layouts']:
        if l.get('secondary_tileset') == 'gTileset_SeviiIslands':
            b = open(K.P(l['blockdata_filepath']), 'rb').read()
            for v in struct.unpack('<%dH' % (len(b) // 2), b): own[v & 1023][v & 0xFC00] += 1
    f = lambda v: v | ((own[v] if v >= 512 or sum(own[v].values()) > 20 else towns.BLOCKS[v]).most_common(1)[0][0])      # noqa: E731
    c = [[f(v) for v in r] for r in g]
    for (x, y), m in new.items():
        z = c[y][x] & 0xF000; c[y][x] = m | z | SOLID
    for n, x, y in I.DOORS:
        if n == 'lab': c[y][x] &= ~0xC00                              # the Lab's door is walked into
    return c


# ================================================================================================ the maps
import eight as X                                                     # noqa: E402

STORY = [('FLAG_SEVII_EIGHT_FERRY', "the old sailor's said that he goes there", 'FLAG_RECEIVED_WATMEL_BERRY'),
         ('FLAG_EIGHT_BILLY_MET', 'Billy has met the player', 'FLAG_RECEIVED_DURIN_BERRY'),
         ('FLAG_EIGHT_BILLY_SET', 'Billy has had a whole set: three Gold Bottle Caps given, his cases full', 'FLAG_RECEIVED_BELUE_BERRY'),
         ('FLAG_RUINS_LAMP_RUBBLE', 'the Rubble Hall lamp', 'FLAG_RECEIVED_CHARCOAL'), ('FLAG_RUINS_LAMP_STILL', 'the Still Room lamp', 'FLAG_RECEIVED_REPEAT_BALL'),
         ('FLAG_RUINS_LAMP_DARK', 'the Dark Gallery lamp', 'FLAG_RECEIVED_OLD_ROD'), ('FLAG_RUINS_GUARDIANS', "the Guardians' Hall door", 'FLAG_RETURNED_RED_OR_BLUE_ORB'),
         ('FLAG_RUINS_ECHO', 'through the Echo Halls', 'FLAG_RECEIVED_TM_SNATCH'), ('FLAG_RUINS_OLDEST_DOOR', 'the Oldest Door open', 'FLAG_RECEIVED_TM_DIG'),
         ('FLAG_RUINS_ALTAR', 'the Pearl given: the treasury is open', 'FLAG_RECEIVED_TM_BULLET_SEED'),
         ('FLAG_RUINS_OUT_OF_AIR_ONCE', "run out of air once: Billy's line on the beach", 'FLAG_RECEIVED_TM_HIDDEN_POWER'),
         ('FLAG_RUINS_ENTERED', "been down to the ruins: the aide's second line", 'FLAG_RECEIVED_TM_TORMENT'),
         ('FLAG_EIGHT_RESTORER_MET', "the restorer's first words", 'FLAG_RECEIVED_LAVARIDGE_EGG'),
         ('FLAG_EIGHT_LAB_GIFT', "the Director's Fossilized Bird", 'FLAG_RECEIVED_REVIVED_FOSSIL_MON'),
         ('FLAG_VISITED_EIGHT_ISLAND', 'been to the island: flying there', None), ('FLAG_EIGHT_HARBOR_WELCOME', "the sailor's line on landing", None),
         ('FLAG_EIGHT_BILLY_PALMS', 'Billy has told you about his palms', None)]
# where a building stands on layout B (after the island grew north) and its door's place in the piece
DOOR = dict(hut=(1, 3), dark=(2, 3), centre=(2, 4))


def walk(c, start):
    """every square you can walk to, from c's whole blocks"""
    h, w = len(c), len(c[0]); seen, q = {start}, [start]
    while q:
        x, y = q.pop()
        for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= a < w and 0 <= b < h and (a, b) not in seen and not c[b][a] >> 10 & 3 and c[b][a] >> 12 in (0, 3, 15): seen.add((a, b)); q.append((a, b))
    return seen


def doors(c):
    """the island's warps in order: harbour, Center, Billy's, the Lab, the house. island.py keeps each building's middle column; the
    warp goes on the door metatile itself (the hut's is left of middle)"""
    at = {n: (x, y) for n, x, y in I.DOORS}
    def door(n):
        x, y = at[n]
        for dx in (0, -1, 1, -2, 2):
            if c[y][x + dx] & 1023 in (0x282, 0x046): return x + dx, y
        return x, y
    return [((62, 22 + I.E), 'HARBOR'), (door('centre'), 'POKEMON_CENTER_1F'), (door('dark'), 'BILLYS_HOUSE'), (at['lab'], 'FOSSIL_LAB'), (door('hut'), 'HOUSE1')]


def rooms(dd):
    n = {k: i for i, (_, k) in enumerate(dd)}
    # Billy's house: Slateport's Oceanic Museum front hall, its stairs taken out (the owner: no upstairs)
    v = X.git_bin('data/layouts/SlateportCity_OceanicMuseum_1F/map.bin'); w = 20
    for y in (0, 1):
        for x in (5, 6, 7): v[y * w + x] = v[y * w + 0]
    # two glass wall cases, the museum's own (top 0x212/0x213, glass 0x21A/0x21B full, 0x21E/0x21F empty): both start empty
    for x0 in (2, 16):
        v[x0], v[x0 + 1], v[w + x0], v[w + x0 + 1] = 0x212 | SOLID, 0x213 | SOLID, 0x21E | SOLID, 0x21F | SOLID
    K.layout('EightIsland_BillysHouse', v, w, 'gTileset_Building', 'gTileset_OceanicMuseum', border=X.git_bin('data/layouts/SlateportCity_OceanicMuseum_1F/border.bin'))
    # the Lab: the Weather Institute's lab floor, its stairs to the floor above taken out
    l = next(x for x in json.loads(K.rd('data/layouts/layouts.json'))['layouts'] if x.get('name') == 'Route119_WeatherInstitute_1F_Layout')
    b = open(K.P(l['blockdata_filepath']), 'rb').read(); v = list(struct.unpack('<%dH' % (len(b) // 2), b)); w = l['width']
    for y, src in ((0, 15), (1, 15), (2, 15)):
        for x in (16, 17, 18): v[y * w + x] = v[y * w + src]
    K.layout('EightIsland_FossilLab', v, w, 'gTileset_Building', 'gTileset_Lab', border=list(struct.unpack('<4H', open(K.P(l['border_filepath']), 'rb').read())))
    E = lambda m: f'EightIsland_{m}_EventScript_'                     # noqa: E731
    back = lambda k, *xy: [K.warp(x, y, 'MAP_EIGHT_ISLAND', n[k]) for x, y in xy]   # noqa: E731
    K.new_map('EightIsland_BillysHouse', 'EIGHT_ISLAND', music='MUS_RG_SEVII_67', layout='LAYOUT_EIGHT_ISLAND_BILLYS_HOUSE', warps=back('BILLYS_HOUSE', (9, 8), (10, 8)),
              objects=[K.obj('GENTLEMAN', 10, 4, E('BillysHouse') + 'Billy', 'FACE_DOWN', id='LOCALID_EIGHT_BILLY'), K.obj('WOMAN_5', 3, 6, E('BillysHouse') + 'Housekeeper', 'WANDER_UP_AND_DOWN', ry=1)],
              signs=[K.sign(2, 1, E('BillysHouse') + 'CaseLeft', 'NORTH'), K.sign(3, 1, E('BillysHouse') + 'CaseLeft', 'NORTH'), K.sign(16, 1, E('BillysHouse') + 'CaseRight', 'NORTH'), K.sign(17, 1, E('BillysHouse') + 'CaseRight', 'NORTH'),
                     K.sign(9, 1, E('BillysHouse') + 'Books', 'NORTH'), K.sign(10, 1, E('BillysHouse') + 'Books', 'NORTH'), K.sign(12, 1, E('BillysHouse') + 'CityBook', 'NORTH'),
                     K.sign(13, 1, E('BillysHouse') + 'CityBook', 'NORTH'), K.sign(6, 6, E('BillysHouse') + 'Charts', 'NORTH'), K.sign(7, 6, E('BillysHouse') + 'Charts', 'NORTH')])
    K.new_map('EightIsland_FossilLab', 'EIGHT_ISLAND', music='MUS_RG_CINNABAR', layout='LAYOUT_EIGHT_ISLAND_FOSSIL_LAB', warps=back('FOSSIL_LAB', (9, 12), (10, 12)),
              objects=[K.obj('SCIENTIST_1', 1, 4, E('FossilLab') + 'Director', 'FACE_RIGHT'), K.obj('SCIENTIST_1', 14, 3, E('FossilLab') + 'Restorer', 'FACE_DOWN'),
                       K.obj('SCIENTIST_2', 5, 10, E('FossilLab') + 'Aide', 'FACE_DOWN'), K.obj('WOMAN_2', 14, 10, E('FossilLab') + 'Visitor', 'LOOK_AROUND')],
              signs=[K.sign(2, 1, E('FossilLab') + 'Machine', 'NORTH')])
    for name, like in (('Harbor', 'NineIsland_Harbor'), ('PokemonCenter_1F', 'NineIsland_PokemonCenter_1F'), ('House1', 'NineIsland_House1')):
        d = json.loads(K.rd(f'data/maps/{like}/map.json').replace('NineIsland', 'EightIsland').replace('NINE_ISLAND', 'EIGHT_ISLAND'))
        k = K.const(name); d['warp_events'] = [dict(w, dest_map='MAP_EIGHT_ISLAND', dest_warp_id=str(n[k])) for w in d['warp_events']]
        if name == 'PokemonCenter_1F': d['object_events'].append(K.obj('GENTLEMAN', 4, 6, E(name) + 'Gentleman', 'FACE_LEFT'))
        if name == 'House1': d['object_events'] = [K.obj('OLD_WOMAN', 7, 4, E(name) + 'OldWoman', 'FACE_LEFT'), K.obj('BOY_1', 2, 5, E(name) + 'Boy', 'LOOK_AROUND')]
        K.new_map('EightIsland_' + name, 'EIGHT_ISLAND', objects=d['object_events'], warps=d['warp_events'], music=d['music'], layout=d['layout'], kind=d['map_type'].replace('MAP_TYPE_', ''))


def island(c, dd):
    E = 'EightIsland_EventScript_'; ok = walk(c, (45, 25))
    wet = {(x, y) for y in range(len(c)) for x in range(len(c[0])) if c[y][x] >> 12 == 1 and not c[y][x] >> 10 & 3}
    items = [('BIG_PEARL', 'hidden', (44, 27)), ('PEARL', 'ball', (48, 26)), ('STAR_PIECE', 'hidden', (54, 15))]
    flag = {it: X.claim(f'FLAG_ITEM_EIGHT_ISLAND_{it}', 'item', start=0x458) for it, _, _ in items}
    people = [K.obj('WOMAN_2', 64, 22, E + 'Woman', 'WANDER_LEFT_AND_RIGHT', rx=1), K.obj('LITTLE_GIRL', 38, 22, E + 'Girl', 'LOOK_AROUND'),
              K.obj('SCIENTIST_1', 50, 21, E + 'Scientist', 'FACE_DOWN'), K.obj('SWIMMER_M', 43, 28, E + 'Diver', 'FACE_LEFT'),
              K.obj('SWIMMER_M', 26, 28, E + 'Duncan', 'FACE_LEFT_AND_RIGHT', trainer='NORMAL', sight=4, z=1),
              K.obj('SWIMMER_F', 70, 30, E + 'Coral', 'FACE_DOWN_AND_UP', trainer='NORMAL', sight=4, z=1),
              K.obj('HIKER', 44, 16, E + 'Hollis', 'FACE_DOWN', trainer='NORMAL', sight=3),
              K.obj('FISHERMAN', 48, 28, E + 'Ned', 'FACE_LEFT', trainer='NORMAL', sight=2)]
    for it, kind, (x, y) in items:
        if kind == 'ball': people.append(dict(K.obj('ITEM_BALL', x, y, 'Common_EventScript_FindItem', 'NONE', flag[it]), trainer_sight_or_berry_tree_id='ITEM_' + it))
    hidden = [dict(type='hidden_item', x=x, y=y, elevation=3, item='ITEM_' + it, flag=flag[it], quantity=1, underfoot=False) for it, kind, (x, y) in items if kind == 'hidden']
    for o in people:
        p = (o['x'], o['y']); assert p in ok or (o['elevation'] == 1 and p in wet), ('nowhere to stand', o['script'], p, hex(c[p[1]][p[0]]))
        assert not any(p == d or p == (d[0], d[1] + 1) for d, _ in dd), ('on a door', o['script'])
    for h in hidden: assert (h['x'], h['y']) in ok, ('hidden item on', h)
    for (x, y), k in dd: assert (x, y + 1) in ok or (x, y) in ok, ('no way to', k, x, y, hex(c[y][x]))
    print(len(ok), 'squares to walk on')
    K.new_map(NAME, 'EIGHT_ISLAND', objects=people, warps=[K.warp(x, y, 'MAP_EIGHT_ISLAND_' + k, 0, 3 if k == 'HARBOR' else 0) for (x, y), k in dd],
              signs=[K.sign(47, 23, E + 'IslandSign')] + hidden, music='MUS_RG_SEVII_67', weather='SUNNY', kind='TOWN', run=True, bike=True, show=True)


def main_maps():
    I.C.W = I.W; g, people, notes = I.layout_b(); s, new = build_tileset(g); c = blocks(g, new)
    K.tileset(NAME, DIR, callback='InitTilesetAnim_Rustboro', note="Eight Island: a copy of gTileset_SeviiIslands with the owner's palms and the Fossil Lab (dev_scripts/eight_island/install_e1.py)")
    K.layout(NAME, [v for r in c for v in r], I.W, 'gTileset_General', 'gTileset_' + NAME, border=[0x1170] * 4)
    for n, note, old in STORY: X.claim(n, 'story', note, old)
    dd = doors(c); rooms(dd); island(c, dd); check_rooms()
    return c


def check_rooms():
    """in every new room, everybody stands on a floor and every warp is on a square you can reach"""
    L = {l['id']: l for l in json.loads(K.rd('data/layouts/layouts.json'))['layouts'] if 'id' in l}
    for m in ('BillysHouse', 'FossilLab', 'PokemonCenter_1F', 'House1'):
        d = X.mapjson('EightIsland_' + m); l = L[d['layout']]; b = open(K.P(l['blockdata_filepath']), 'rb').read(); v = struct.unpack('<%dH' % (len(b) // 2), b); w = l['width']
        for o in d['object_events']:
            if not o['script'].startswith('EightIsland_'): continue          # Nine's nurse and cafe, behind their counters
            assert not v[o['y'] * w + o['x']] >> 10 & 3, ('solid under', m, o['graphics_id'], o['x'], o['y'], hex(v[o['y'] * w + o['x']]))


if __name__ == '__main__':
    c = main_maps()


# ================================================================================================ the ferry
ISLES = ['One', 'Two', 'Three', 'Four', 'Five', 'Six', 'Seven', 'Nine']
OFFER = ["Well, look at you! The Navel Cup, no less. They'll be talking about that on every pier from here to One Island.",
         "Listen, I owe you an apology. Remember when I told you there's no Eight? Turns out I was wrong.",
         "A fisherman on Seven Island showed me an old chart. There's an island out past the others so small that the printers put the big \"8\" right on top of it.",
         "I've been sailing past it for years and never once looked under the number! Ha!",
         "It's on my list now. Eight Island, whenever you're ready."]


def to(m, U, isle):
    D = isle.upper()
    return (f'{m}_EventScript_To{isle}Island::\n\tsetvar VAR_0x8004, LOCALID_{U}_ISLAND_HARBOR_BOAT\n\tsetvar VAR_0x8005, LOCALID_{U}_ISLAND_HARBOR_SAILOR\n'
            f'\tcall SeviiFerry_EventScript_Board\n\twarp MAP_{D}_ISLAND_HARBOR, 8, 4\n\twaitstate\n\trelease\n\tend\n')


def menu(m, label, isles):
    opts = ', '.join(f'SeviiFerry_Text_{i}Island' for i in isles)
    cases = ''.join(f'\tcase {k}, {m}_EventScript_To{i}Island\n' for k, i in enumerate(isles))
    return (f'{m}_EventScript_{label}::\n\tmessage SeviiFerry_Text_WhereTo\n\twaitmessage\n\tdynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, {opts}, SeviiFerry_Text_Stay_Option\n'
            f'\tswitch VAR_RESULT\n{cases}\tmsgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT\n\trelease\n\tend\n')


def ferry():
    f = 'data/scripts/sevii.inc'; t = K.rd(f)
    if 'SeviiFerry_EventScript_CheckEight::' not in t:
        i = t.index('SeviiFerry_EventScript_NotNine::'); i = t.index('\n\n', i) + 2
        t = t[:i] + ('@ Eight Island: once the Navel Cup is won (docs/orchid/eight_island.md, section 1)\nSeviiFerry_EventScript_CheckEight::\n'
                     '\tgoto_if_unset FLAG_SEVII_CUP_WON, SeviiFerry_EventScript_NotNine\n\tgoto_if_set FLAG_SEVII_EIGHT_FERRY, SeviiFerry_EventScript_Nine\n'
                     '\tmsgbox SeviiFerry_Text_EightOffer, MSGBOX_DEFAULT\n\tsetflag FLAG_SEVII_EIGHT_FERRY\n\tgoto SeviiFerry_EventScript_Nine\n\n') + t[i:]
        i = t.index('SeviiFerry_Text_NineOffer:')
        t = t[:i] + 'SeviiFerry_Text_EightIsland:\n\t.string "EIGHT ISLAND$"\n\n@ SeviiFerry_Text_EightOffer is in data/maps/EightIsland/scripts.pory\n\n' + t[i:]
        K.wr(f, t)
    for isle in ISLES:
        m = f'{isle}Island_Harbor'; U = isle.upper(); p = f'data/maps/{m}/scripts.pory'; t = K.rd(p)
        if 'SailorEight' in t: continue
        if isle == 'Nine':
            a = re.search(r'(%s_EventScript_Sailor::\n\tlock\n\tfaceplayer\n)' % m, t); assert a
            t = t[:a.end()] + f'\tcall SeviiFerry_EventScript_CheckEight\n\tgoto_if_eq VAR_RESULT, TRUE, {m}_EventScript_SailorEight\n' + t[a.end():]
            stops = ISLES[:7]
        else:
            a = t.index('\tcall SeviiFerry_EventScript_CheckNine\n')
            t = t[:a] + f'\tcall SeviiFerry_EventScript_CheckEight\n\tgoto_if_eq VAR_RESULT, TRUE, {m}_EventScript_SailorEight\n' + t[a:]
            line = re.search(r'%s_EventScript_SailorNine::\n\tmessage SeviiFerry_Text_WhereTo\n\twaitmessage\n\tdynmultichoice [^\n]*' % m, t)[0]
            stops = re.findall(r'SeviiFerry_Text_(\w+)Island', line)
        last = t.rindex('`')
        t = t[:last] + '\n' + menu(m, 'SailorEight', stops + ['Eight'] if isle != 'Nine' else stops + ['Eight']) + '\n' + to(m, U, 'Eight') + t[last:]
        K.wr(p, t)
    # Eight's own harbour: every island, Nine's first-visit line too
    m = 'EightIsland_Harbor'
    body = (f'{m}_EventScript_Sailor::\n\tlock\n\tfaceplayer\n\tgoto {m}_EventScript_Menu\n\n' + menu(m, 'Menu', ISLES) + '\n'
            + '\n'.join(to(m, 'EIGHT', i) for i in ISLES))
    K.wr(f'data/maps/{m}/scripts.pory', f'''mapscripts {m}_MapScripts {{
    MAP_SCRIPT_ON_FRAME_TABLE [
        VAR_TEMP_1, 0: {m}_EventScript_Welcome
    ]
}}

script {m}_EventScript_Welcome {{
    setvar(VAR_TEMP_1, 1)
    if (flag(FLAG_EIGHT_HARBOR_WELCOME)) {{ end }}
    setflag(FLAG_EIGHT_HARBOR_WELCOME)
    lock
    msgbox(format("Here we are. Small, isn't it? It's got a Pokémon Center, a Lab full of old bones, and a fellow called Billy who'll talk your ear off."))
    release
}}

raw `
{body}`
''')


if __name__ == '__main__' and 'ferry' in sys.argv:
    ferry()


# ================================================================================================ the region map
def paint_isle():
    """FireRed's unused island on the Sevii 4-5 map (tiles (11,9), (10-12,10)) copied onto the 6-7 map, east of Six Island, with
    the red ball every town has on its middle; both the Town Map's and the Pokédex area map's sheets"""
    from PIL import Image
    for d, fmt, w in (('graphics/pokenav/region_map/map_sevii_%s', 'B', 64), ('graphics/pokedex/region_map_sevii%s', 'H', 32)):
        src, dst = Image.open(K.P(d % '45' + '.png')), Image.open(K.P(d % '67' + '.png'))
        sv = struct.unpack('<%d%s' % (4096 // struct.calcsize(fmt) if fmt == 'B' else 1024, fmt), open(K.P(d % '45' + '.bin'), 'rb').read())
        b = open(K.P(d % '67' + '.bin'), 'rb').read(); n = len(b) // struct.calcsize(fmt); dv = list(struct.unpack('<%d%s' % (n, fmt), b))
        if dv[7 * w + 22] != 0: continue                                  # done already
        sp = src.getpalette(); dp = dst.getpalette(); look = {tuple(dp[i * 3:i * 3 + 3]): i for i in range(len(dp) // 3)}
        tile = lambda im, t: im.crop((t % 16 * 8, t // 16 * 8, t % 16 * 8 + 8, t // 16 * 8 + 8))   # noqa: E731
        used = max(dv) & 0x3FF; nxt = used + 1; assert nxt + 4 <= dst.width // 8 * dst.height // 8, 'no room on the sheet'
        out = dst.copy()
        def add(px):
            nonlocal nxt
            t = Image.new('P', (8, 8)); t.putpalette(dp); t.putdata(px); out.paste(t, (nxt % 16 * 8, nxt // 16 * 8)); nxt += 1; return nxt - 1
        for (sx, sy), (tx, ty) in (((11, 9), (22, 6)), ((10, 10), (21, 7)), ((11, 10), (22, 7)), ((12, 10), (23, 7))):
            if (tx, ty) == (22, 7): dv[ty * w + tx] = dv[10 * w + 6]; continue      # the red ball, as Nine Island has it
            dv[ty * w + tx] = add([look[tuple(sp[c * 3:c * 3 + 3])] for c in tile(src, sv[sy * w + sx] & 0x3FF).getdata()])
        out.save(K.P(d % '67' + '.png')); open(K.P(d % '67' + '.bin'), 'wb').write(struct.pack('<%d%s' % (n, fmt), *dv))


def region_map():
    f = 'src/data/region_map/region_map_sections.json'; d = json.loads(K.rd(f))
    if not any(s['id'] == 'MAPSEC_EIGHT_ISLAND' for s in d['map_sections']):
        i = next(i for i, s in enumerate(d['map_sections']) if s['id'] == 'MAPSEC_NINE_ISLAND') + 1
        d['map_sections'][i:i] = [dict(id='MAPSEC_EIGHT_ISLAND', name='Eight Island', x=21, y=5, width=1, height=1),
                                  dict(id='MAPSEC_ABYSSAL_RUINS', name='Abyssal Ruins', x=20, y=5, width=1, height=1)]
        K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    f = 'src/data/region_map/region_map_layout_sevii67.h'; ls = K.rd(f).split('\n'); rows = [i for i, l in enumerate(ls) if l.startswith('    {MAPSEC')]
    for x, y, s in ((21, 5, 'EIGHT_ISLAND'), (20, 5, 'ABYSSAL_RUINS')):
        c = ls[rows[y]].strip()[1:-2].split(', ')
        if c[x] == 'MAPSEC_' + s: continue
        assert len(c) == 28 and c[x] == 'MAPSEC_NONE', c[x]; c[x] = 'MAPSEC_' + s; ls[rows[y]] = '    {' + ', '.join(c) + '},'
    K.wr(f, '\n'.join(ls))
    f = 'src/data/region_map/orchid_map_v2_voyages.h'; t = K.rd(f)
    if 'MAPSEC_EIGHT_ISLAND' not in t:
        at = '    { 18, 12, TRUE,  MAPSEC_NAVEL_ROCK,           0x000 },\n'; assert at in t
        n = int(re.search(r'#define ORCHID_V2_NODES_Sevii67 (\d+)', t)[1])
        t = t.replace(at, at + '    { 21,  5, FALSE, MAPSEC_EIGHT_ISLAND,         0x000 },\n    { 20,  5, TRUE,  MAPSEC_ABYSSAL_RUINS,        0x000 },\n', 1)
        t = t.replace(f'#define ORCHID_V2_NODES_Sevii67 {n}', f'#define ORCHID_V2_NODES_Sevii67 {n + 2}'); K.wr(f, t)
    f = 'src/region_map.c'
    X.sub(f, '    case MAPSEC_NINE_ISLAND:\n    case MAPSEC_NAVEL_ROCK:\n', '    case MAPSEC_NINE_ISLAND:\n    case MAPSEC_NAVEL_ROCK:\n    case MAPSEC_EIGHT_ISLAND:\n    case MAPSEC_ABYSSAL_RUINS:\n')
    X.sub(f, '    [MAPSEC_NINE_ISLAND] = {', '    [MAPSEC_EIGHT_ISLAND] = {MAP_GROUP(MAP_EIGHT_ISLAND), MAP_NUM(MAP_EIGHT_ISLAND), HEAL_LOCATION_EIGHT_ISLAND},\n    [MAPSEC_NINE_ISLAND] = {')
    X.sub(f, '    case MAPSEC_NINE_ISLAND:\n        return FlagGet(', '    case MAPSEC_EIGHT_ISLAND:\n        return FlagGet(FLAG_VISITED_EIGHT_ISLAND) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;\n    case MAPSEC_NINE_ISLAND:\n        return FlagGet(')
    X.sub(f, '        .mapsec = MAPSEC_NINE_ISLAND,\n        .flag = FLAG_VISITED_NINE_ISLAND,\n    },\n',
          '        .mapsec = MAPSEC_NINE_ISLAND,\n        .flag = FLAG_VISITED_NINE_ISLAND,\n    },\n    {\n        .regionMapType = REGION_MAP_SEVII67,\n        .mapsec = MAPSEC_EIGHT_ISLAND,\n        .flag = FLAG_VISITED_EIGHT_ISLAND,\n    },\n')
    X.sub('src/regions.c', '        MAPSEC_NINE_ISLAND,\n        MAPSEC_NAVEL_ROCK,\n', '        MAPSEC_NINE_ISLAND,\n        MAPSEC_NAVEL_ROCK,\n        MAPSEC_EIGHT_ISLAND,\n        MAPSEC_ABYSSAL_RUINS,\n')
    paint_isle()
    f = 'src/data/heal_locations.json'; d = json.loads(K.rd(f))
    if not any(h['id'] == 'HEAL_LOCATION_EIGHT_ISLAND' for h in d['heal_locations']):
        d['heal_locations'].append(dict(id='HEAL_LOCATION_EIGHT_ISLAND', map='MAP_EIGHT_ISLAND', x=60, y=21, respawn_map='MAP_EIGHT_ISLAND_POKEMON_CENTER_1F', respawn_npc='LOCALID_EIGHT_ISLAND_NURSE'))
        K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    if 'FLAG_VISITED_EIGHT_ISLAND' not in K.rd('data/scripts/debug.inc'): K.ins('data/scripts/debug.inc', '\tsetflag FLAG_VISITED_NINE_ISLAND\n', '\tsetflag FLAG_VISITED_EIGHT_ISLAND\n')
    # the story's island weather (chapter 7, over long before the Navel Cup): beside Nine, as the plan has it
    X.sub('src/sevii_gyms.c', 'MAPSEC_SIX_ISLAND, MAPSEC_NINE_ISLAND, MAPSEC_OUTCAST_ISLAND,', 'MAPSEC_SIX_ISLAND, MAPSEC_NINE_ISLAND, MAPSEC_EIGHT_ISLAND, MAPSEC_OUTCAST_ISLAND,')


if __name__ == '__main__' and 'region' in sys.argv:
    region_map()


# ================================================================================================ Trainers and wild Pokémon
def mons(team):
    out = []
    for sp, lv, ability, item, moves in team:
        out.append(f'{sp}{" @ " + item if item else ""}\nLevel: {lv}\nAbility: {ability}\nIVs: 24 HP / 24 Atk / 24 Def / 24 SpA / 24 SpD / 24 Spe\n' + ''.join(f'- {m}\n' for m in moves))
    return '\n'.join(out)


TRAINERS = [
    ('ISAIAH_2', 'EIGHT_SWIMMER_M', 'Duncan', 'Swimmer M', 'Swimmer M', 'Male', 'Swimmer',
     [('Lapras', 70, 'Water Absorb', 'Leftovers', ['Freeze-Dry', 'Hydro Pump', 'Thunderbolt', 'Ice Shard']),
      ('Lanturn', 71, 'Volt Absorb', None, ['Scald', 'Thunderbolt', 'Ice Beam', 'Volt Switch'])]),
    ('ISAIAH_3', 'EIGHT_SWIMMER_F', 'Coral', 'Swimmer F', 'Swimmer F', 'Female', 'Swimmer',
     [('Starmie', 70, 'Natural Cure', None, ['Hydro Pump', 'Psychic', 'Ice Beam', 'Thunderbolt']),
      ('Mantine', 71, 'Water Absorb', 'Leftovers', ['Scald', 'Air Slash', 'Ice Beam', 'Roost'])]),
    ('ISAIAH_4', 'EIGHT_RUIN_MANIAC', 'Hollis', 'Ruin Maniac', 'Ruin Maniac', 'Male', 'Hiker',
     [('Omastar', 71, 'Swift Swim', 'White Herb', ['Shell Smash', 'Hydro Pump', 'Power Gem', 'Ice Beam']),
      ('Kabutops', 71, 'Swift Swim', None, ['Stone Edge', 'Waterfall', 'Swords Dance', 'Aqua Jet']),
      ('Aerodactyl', 72, 'Rock Head', 'Sitrus Berry', ['Head Smash', 'Earthquake', 'Dual Wingbeat', 'Crunch'])]),
    ('ISAIAH_5', 'EIGHT_FISHERMAN', 'Ned', 'Fisherman', 'Fisherman', 'Male', 'Hiker',
     [('Gyarados', 70, 'Intimidate', None, ['Waterfall', 'Ice Fang', 'Earthquake', 'Dragon Dance']),
      ('Kingdra', 70, 'Swift Swim', 'Mystic Water', ['Hydro Pump', 'Draco Meteor', 'Ice Beam', 'Flip Turn']),
      ('Octillery', 71, 'Sniper', 'Scope Lens', ['Hydro Pump', 'Ice Beam', 'Fire Blast', 'Gunk Shot'])]),
]


def trainers():
    for old, new, name, cls, pic, g, music, team in TRAINERS:
        X.trainer_slot(old, new, 'Eight Island')
        X.party(new, f'Name: {name}\nClass: {cls}\nPic: {pic}\nGender: {g}\nMusic: {music}\nDouble Battle: No\nAI: Basic Trainer\n\n' + mons(team))


def wild():
    sys.path.insert(0, os.path.join(HERE, '..', 'sevii')); import phase5
    phase5.wild('EightIsland', sea=True)


if __name__ == '__main__' and 'trainers' in sys.argv:
    trainers(); wild()
