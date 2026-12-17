"""S8, Nine Island: the village and its rooms, the ferry, flying there, the region map and the preview. Scripts are written by hand.

It can run again: it replaces what it put in. nine_island.py draws the village.
usage: .venv/bin/python -B dev_scripts/sevii/phase8.py
"""
import collections, json, re, struct
import kit as K
import nine_island as N
import towns
from kit import obj, warp, sign
from phase5 import ball, wild

DOOR = dict(hut=(1, 3), dark=(2, 3), centre=(2, 4), mart=(2, 4), gym=(3, 4))      # where a building's door is in its piece
HOUSES = [('House1', 'hut', 12, 23), ('GuestHouse1', 'dark', 18, 23), ('House2', 'hut', 25, 23), ('House3', 'dark', 34, 23), ('House4', 'dark', 21, 34), ('House5', 'hut', 29, 34), ('GuestHouse2', 'dark', 35, 34)]


def village():
    """whole blocks: each metatile laid as it usually is in General's towns and the other islands"""
    m, g = N.terraces(); N.dress_terraces(g); towns.blocks(); own = collections.defaultdict(collections.Counter)
    for l in json.loads(K.rd('data/layouts/layouts.json'))['layouts']:
        if l.get('secondary_tileset') == 'gTileset_SeviiIslands' and 'NineIsland' not in l['name']:
            b = open(K.P(l['blockdata_filepath']), 'rb').read()
            for v in struct.unpack('<%dH' % (len(b) // 2), b): own[v & 1023][v & 0xFC00] += 1
    f = lambda v: v | ((own[v] if v >= 512 or sum(own[v].values()) > 20 else towns.BLOCKS[v]).most_common(1)[0][0])      # noqa: E731
    c = [[f(v) for v in r] for r in g]
    for x in (24, 25, 26): assert c[44][x] >> 10 & 3 == 0, 'the pier'
    return c


def walk(c, start):
    """every square you can walk to"""
    seen, q = {start}, [start]
    while q:
        x, y = q.pop()
        for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= a < N.W and 0 <= b < N.H and (a, b) not in seen and not c[b][a] >> 10 & 3 and c[b][a] >> 12 in (0, 3, 15): seen.add((a, b)); q.append((a, b))
    return seen


def flags(rows):
    f = 'include/constants/sevii.h'; t = K.rd(f); t = re.sub(r'#define FLAG_\w+ +\(SEVII_FLAGS_NINE \+ 0x0.\).*\n', '', t); at = t.index('\n', t.index('#define SEVII_FLAGS_NINE')) + 1; assert len(rows) <= 16
    K.wr(f, t[:at] + ''.join(f'#define {n}'.ljust(35) + f' (SEVII_FLAGS_NINE + 0x{i:02X})' + (f' // {c}' if c else '') + '\n' for i, (n, c) in enumerate(rows)) + t[at:])


def preview(snake, like='lost_cave'):
    """graphics/map_preview/<snake> is shown for MAPSEC_<SNAKE>"""
    f = 'include/map_preview_screen.h'; N_ = snake.upper()
    if 'MPS_' + N_ in K.rd(f): return
    K.ins(f, '    MPS_COUNT', f'    MPS_{N_},\n'); f = 'src/map_preview_screen.c'; t = K.rd(f); n = lambda s: s.replace(K.camel(like), K.camel(snake)).replace(like, snake).replace(like.upper(), N_)      # noqa: E731
    a = [x for x in t.split('\n') if x.startswith('static const u8 s%sMapPreview' % K.camel(like))]; t = t.replace(a[-1], a[-1] + '\n' + '\n'.join(map(n, a)), 1)
    m = re.search(r'    \[MPS_%s\] = \{\n.*?\n    \},\n' % like.upper(), t, re.S); K.wr(f, t[:m.end()] + n(m[0]) + t[m.end():])


def region_map():
    """Nine Island is the peaked islet that FireRed's map always had south of Six Island, with the Rock as its top half"""
    f = 'src/data/region_map/region_map_sections.json'; d = json.loads(K.rd(f))
    if any(s['id'] == 'MAPSEC_NINE_ISLAND' for s in d['map_sections']): return
    d['map_sections'].append(dict(id='MAPSEC_NINE_ISLAND', name='Nine Island', x=18, y=13, width=1, height=1))
    for s in d['map_sections']:
        if s['id'] == 'MAPSEC_NAVEL_ROCK': s.update(name='Navel Rock', x=18, y=12, width=1, height=1)
    K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    f = 'src/data/region_map/region_map_layout_sevii67.h'; ls = K.rd(f).split('\n'); rows = [i for i, l in enumerate(ls) if l.startswith('    {MAPSEC')]
    for x, y, s in ((18, 13, 'NINE_ISLAND'), (18, 12, 'NAVEL_ROCK')): c = ls[rows[y]].strip()[1:-2].split(', '); assert len(c) == 28 and c[x] == 'MAPSEC_NONE'; c[x] = 'MAPSEC_' + s; ls[rows[y]] = '    {' + ', '.join(c) + '},'
    K.wr(f, '\n'.join(ls))
    f = 'src/data/region_map/orchid_map_v2_voyages.h'; t = K.rd(f); at = '    {  5,  9, TRUE,  MAPSEC_CANYON_ENTRANCE,      0x000 },\n'
    t = t.replace(at, at + '    { 18, 13, FALSE, MAPSEC_NINE_ISLAND,          0x000 },\n    { 18, 12, TRUE,  MAPSEC_NAVEL_ROCK,           0x000 },\n', 1).replace('#define ORCHID_V2_NODES_Sevii67 3', '#define ORCHID_V2_NODES_Sevii67 5'); assert 'Sevii67 5' in t; K.wr(f, t)
    f = 'src/region_map.c'; t = K.rd(f)
    for a, b in (('    MAPSEC_FARAWAY_ISLAND,\n    MAPSEC_NAVEL_ROCK\n', '    MAPSEC_FARAWAY_ISLAND\n'), ('    case MAPSEC_SOVAL_TRENCH:\n', '    case MAPSEC_SOVAL_TRENCH:\n    case MAPSEC_NINE_ISLAND:\n    case MAPSEC_NAVEL_ROCK:\n'),
                 ('    [MAPSEC_SEVEN_ISLAND] = {', '    [MAPSEC_NINE_ISLAND] = {MAP_GROUP(MAP_NINE_ISLAND), MAP_NUM(MAP_NINE_ISLAND), HEAL_LOCATION_NINE_ISLAND},\n    [MAPSEC_SEVEN_ISLAND] = {'),
                 ('    case MAPSEC_SEVEN_ISLAND:\n        return FlagGet(', '    case MAPSEC_NINE_ISLAND:\n        return FlagGet(FLAG_VISITED_NINE_ISLAND) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;\n    case MAPSEC_SEVEN_ISLAND:\n        return FlagGet('),
                 ('        .flag = FLAG_WORLD_MAP_SIX_ISLAND,\n    },\n', '        .flag = FLAG_WORLD_MAP_SIX_ISLAND,\n    },\n    {\n        .regionMapType = REGION_MAP_SEVII67,\n        .mapsec = MAPSEC_NINE_ISLAND,\n        .flag = FLAG_VISITED_NINE_ISLAND,\n    },\n'),
                 ('"ISLES 6-7"', '"ISLES 6-9"')): assert t.count(a) == 1, (t.count(a), a); t = t.replace(a, b)
    K.wr(f, t); K.ins('src/regions.c', '        MAPSEC_SOVAL_TRENCH,\n', '        MAPSEC_NINE_ISLAND,\n        MAPSEC_NAVEL_ROCK,\n')
    b = bytearray(open(K.P('graphics/pokenav/region_map/map_sevii_67.bin'), 'rb').read()); b[15 * 64 + 19] = b[10 * 64 + 6]; open(K.P('graphics/pokenav/region_map/map_sevii_67.bin'), 'wb').write(b)      # the red ball every town has
    b = bytearray(open(K.P('graphics/pokedex/region_map_sevii67.bin'), 'rb').read()); i, j = (15 * 32 + 19) * 2, (10 * 32 + 6) * 2; b[i:i + 2] = b[j:j + 2]; open(K.P('graphics/pokedex/region_map_sevii67.bin'), 'wb').write(b)
    f = 'src/data/heal_locations.json'; d = json.loads(K.rd(f)); d['heal_locations'].append(dict(id='HEAL_LOCATION_NINE_ISLAND', map='MAP_NINE_ISLAND', x=18, y=20, respawn_map='MAP_NINE_ISLAND_POKEMON_CENTER_1F', respawn_npc='LOCALID_NINE_ISLAND_NURSE')); K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    K.ins('data/scripts/debug.inc', '\tsetflag FLAG_WORLD_MAP_SEVEN_ISLAND\n', '\tsetflag FLAG_VISITED_NINE_ISLAND\n')


def ferry():
    """the old sailor offers Nine Island as well, at every harbour, once there are seven Badges"""
    f = 'data/scripts/sevii.inc'; t = K.rd(f)
    if 'SeviiFerry_EventScript_CheckNine' not in t:
        new = ('@ VAR_RESULT: whether the sailor goes to Nine Island, which takes the other seven Badges. He says so once\nSeviiFerry_EventScript_CheckNine::\n' + ''.join(f'\tgoto_if_unset FLAG_SEVII_BADGE0{i}_GET, SeviiFerry_EventScript_NotNine\n' for i in range(1, 8))
               + '\tgoto_if_set FLAG_SEVII_NINE_FERRY, SeviiFerry_EventScript_Nine\n\tmsgbox SeviiFerry_Text_NineOffer, MSGBOX_DEFAULT\n\tsetflag FLAG_SEVII_NINE_FERRY\nSeviiFerry_EventScript_Nine::\n\tsetvar VAR_RESULT, TRUE\n\treturn\n\nSeviiFerry_EventScript_NotNine::\n\tsetvar VAR_RESULT, FALSE\n\treturn\n\n')
        at = '@ The old sailor from Wavebreak'; assert at in t; t = t.replace(at, new + at, 1); at = 'SeviiFerry_Text_Stay_Option:'
        t = t.replace(at, 'SeviiFerry_Text_NineIsland:\n\t.string "NINE ISLAND$"\n\nSeviiFerry_Text_NineOffer:\n\t.string "Seven Badges, is it? Well, now.\\n"\n\t.string "Then there\'s one more island for you.\\p"\n\t.string "It\'s a longer crossing, so I don\'t\\n"\n\t.string "offer it to everyone. Nine Island.\\p"\n\t.string "And before you ask, there\'s no Eight.\\n"\n\t.string "I\'ve looked.$"\n\n' + at, 1); K.wr(f, t)
    W = ['One', 'Two', 'Three', 'Four', 'Five', 'Six', 'Seven']
    for w in W:
        m = w + 'Island_Harbor'; f = f'data/maps/{m}/scripts.pory'; t = K.rd(f); U = w.upper()
        if 'SailorNine' in t: continue
        a = re.search(r'\tmessage SeviiFerry_Text_WhereTo\n.*?\tend\n', t, re.S); menu = a[0]; assert menu.count('\tcase ') == (7 if w == 'One' else 6)
        nine = menu.replace('\tcase 6, ', '\tcase 7, ').replace(m + '_Text_OtherVoyages' if w == 'One' else 'SeviiFerry_Text_Stay_Option', 'SeviiFerry_Text_NineIsland, ' + (m + '_Text_OtherVoyages' if w == 'One' else 'SeviiFerry_Text_Stay_Option'))
        nine = re.sub(r'(\tcase 5, \w+\n)', r'\1\tcase 6, %s_EventScript_ToNineIsland\n' % m, nine); assert nine.count('\tcase ') == menu.count('\tcase ') + 1 and nine.count('Text_NineIsland') == 1
        t = t[:a.start()] + f'\tcall SeviiFerry_EventScript_CheckNine\n\tgoto_if_eq VAR_RESULT, TRUE, {m}_EventScript_SailorNine\n' + menu + f'\n{m}_EventScript_SailorNine::\n' + nine + f'\n{m}_EventScript_ToNineIsland::\n\tsetvar VAR_0x8004, LOCALID_{U}_ISLAND_HARBOR_BOAT\n\tsetvar VAR_0x8005, LOCALID_{U}_ISLAND_HARBOR_SAILOR\n\tcall SeviiFerry_EventScript_Board\n\twarp MAP_NINE_ISLAND_HARBOR, 8, 4\n\twaitstate\n\trelease\n\tend\n' + t[a.end():]
        K.wr(f, t)
    m = 'NineIsland_Harbor'; E = m + '_EventScript_'
    s = f'mapscripts {m}_MapScripts {{}}\n\nraw `\n{E}Sailor::\n\tlock\n\tfaceplayer\n\tmessage SeviiFerry_Text_WhereTo\n\twaitmessage\n\tdynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, ' + ', '.join(f'SeviiFerry_Text_{w}Island' for w in W) + ', SeviiFerry_Text_Stay_Option\n\tswitch VAR_RESULT\n' + ''.join(f'\tcase {i}, {E}To{w}Island\n' for i, w in enumerate(W)) + '\tmsgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT\n\trelease\n\tend\n'
    for w in W: s += f'\n{E}To{w}Island::\n\tsetvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT\n\tsetvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR\n\tcall SeviiFerry_EventScript_Board\n\twarp MAP_{w.upper()}_ISLAND_HARBOR, 8, 4\n\twaitstate\n\trelease\n\tend\n'
    K.wr(f'data/maps/{m}/scripts.pory', s + '`\n')


def room(name, like, objects=None, **kw):
    """a room made as another island's is: its layout, its people where they stood, and its doors to warp n of the village"""
    d = json.loads(K.rd(f'data/maps/{like}/map.json')); n = kw.pop('n'); old = like.split('_')[0]; L = K.const(old)
    s = json.dumps(d).replace(old, 'NineIsland').replace(L, 'NINE_ISLAND').replace('MAP_SCENE_NINE', 'MAP_SCENE_NINE'); d2 = json.loads(s)
    K.new_map('NineIsland_' + name, 'NINE_ISLAND', objects=d2['object_events'] if objects is None else objects, warps=[warp(w['x'], w['y'], 'MAP_NINE_ISLAND', n, w['elevation']) for w in d['warp_events']], music=d['music'], layout=kw.get('layout') or d['layout'])


if __name__ == '__main__':
    flags([('FLAG_VISITED_NINE_ISLAND', 'set on entering the island (fly, region map)'), ('FLAG_SEVII_NINE_FERRY', "the old sailor's said that he goes there"), ('FLAG_SEVII_NINE_DRAGON_SCALE', "the fisher's present"),
           ('FLAG_ITEM_SEVII_NINE_ISLAND_DRAGON_FANG', ''), ('FLAG_ITEM_SEVII_NINE_ISLAND_MAX_REVIVE', ''), ('FLAG_ITEM_SEVII_NINE_ISLAND_PP_UP', '')])
    c = village(); K.layout('NineIsland', [v for r in c for v in r], N.W, 'gTileset_General', 'gTileset_SeviiIslands', border=[0x1170] * 4); ok = walk(c, (25, 45)); E = 'NineIsland_EventScript_'
    doors = [(25, 46, 'HARBOR'), (16 + 2, 15 + 4, 'POKEMON_CENTER_1F'), (13 + 2, 34 + 4, 'MART')] + [(x + DOOR[p][0], y + DOOR[p][1], K.const(n)) for n, p, x, y in HOUSES]
    people = [obj('EXECUTIVE', 25, 15, E + 'TicketSeller'), obj('EXPERT_M', 21, 17, E + 'ShrineKeeper'), obj('MART_EMPLOYEE', 29, 18, E + 'Stall'), obj('HIKER', 33, 20, E + 'Hiker', 'FACE_LEFT'), obj('LITTLE_GIRL', 24, 30, E + 'Girl', 'FACE_RIGHT'), obj('LITTLE_BOY', 25, 30, E + 'Boy', 'FACE_LEFT'),
              obj('WOMAN_2', 34, 28, E + 'Woman', 'WANDER_LEFT_AND_RIGHT', rx=2), obj('CAMPER', 16, 30, E + 'Camper', 'LOOK_AROUND'), obj('OLD_MAN', 29, 40, E + 'OldMan', 'FACE_RIGHT'), obj('OLD_WOMAN', 30, 40, E + 'OldWoman', 'FACE_LEFT'), obj('POKEFAN_F', 22, 41, E + 'Pokefan', 'LOOK_AROUND'),
              ball(9, 24, 'DRAGON_FANG', 'NINE_ISLAND'), ball(37, 41, 'PP_UP', 'NINE_ISLAND'), ball(14, 14, 'MAX_REVIVE', 'NINE_ISLAND')]
    for o in people:
        x, y = o['x'], o['y']; stall = o['script'] == E + 'Stall'; assert stall or (x, y) in ok and not any((x, y) == d[:2] for d in doors), (o['script'], x, y, hex(c[y][x]))
        if o['movement_type'] == 'MOVEMENT_TYPE_WANDER_LEFT_AND_RIGHT': assert all((x + i, y) in ok for i in (-2, -1, 1, 2))
    for x, y, n in doors: assert (x, y) in ok or (x, y + 1) in ok, ('no way to', n, x, y, hex(c[y][x]))
    print(len(ok), 'squares to walk on; the highest:', min(y for _, y in ok), 'the edge:', [p for p in ok if p[0] in (0, N.W - 1) or p[1] in (0, N.H - 1)][:4])
    K.new_map('NineIsland', 'NINE_ISLAND', objects=people, warps=[warp(x, y, 'MAP_NINE_ISLAND_' + n, 0, 3 if n == 'HARBOR' else 0) for x, y, n in doors],
              signs=[sign(23, 18, E + 'RockSign'), sign(27, 38, E + 'GuestHouseSign'), sign(23, 41, E + 'IslandSign'), sign(36, 19, E + 'GymNotice', 'NORTH')], music='MUS_RG_SEVII_67', weather='SUNNY', kind='TOWN', run=True, bike=True, show=True)
    f = 'data/maps/NineIsland_Harbor/map.json'
    for name, like in (('Harbor', 'SevenIsland_Harbor'), ('PokemonCenter_1F', 'SevenIsland_PokemonCenter_1F'), ('Mart', 'SevenIsland_Mart')): room(name, like, n=[d[2] for d in doors].index(K.const(name)))
    # the guest houses: Lorelei's front room with two more beds
    l = next(x for x in json.loads(K.rd('data/layouts/layouts.json'))['layouts'] if x.get('id') == 'LAYOUT_FOUR_ISLAND_LORELEIS_HOUSE'); b = open(K.P(l['blockdata_filepath']), 'rb').read(); g = list(struct.unpack('<%dH' % (len(b) // 2), b)); w = l['width']
    for y in (4, 6):
        for j in (0, 1):
            for i in (0, 1): g[(y + j) * w + i] = g[(2 + j) * w + i]
    K.layout('NineIsland_GuestHouse', g, w, l['primary_tileset'], l['secondary_tileset'], border=[0x601] * 4)
    R = lambda n: f'NineIsland_{n}_EventScript_'                      # noqa: E731
    IN = {'House1': ('LAYOUT_HOUSE4_FRLG', [obj('WOMAN_5', 7, 4, R('House1') + 'Mother', 'FACE_LEFT'), obj('BOY_1', 2, 5, R('House1') + 'Son', 'LOOK_AROUND')]), 'House2': ('LAYOUT_SEVEN_ISLAND_HOUSE_ROOM1', [obj('OLD_WOMAN', 7, 5, R('House2') + 'KeepersWife', 'FACE_LEFT')]),
          'House3': ('LAYOUT_THREE_ISLAND_HOUSE1', [obj('SCIENTIST_1', 3, 3, R('House3') + 'Scientist', 'FACE_UP')]), 'House4': ('LAYOUT_HOUSE3_FRLG', [obj('FISHERMAN', 7, 5, R('House4') + 'Fisher', 'FACE_LEFT')]),
          'House5': ('LAYOUT_HOUSE3_FRLG', [obj('OLD_MAN', 7, 4, R('House5') + 'Grandfather', 'FACE_LEFT'), obj('LASS', 2, 4, R('House5') + 'Lass', 'LOOK_AROUND')]),
          'GuestHouse1': ('LAYOUT_NINE_ISLAND_GUEST_HOUSE', [obj('OLD_WOMAN', 8, 5, R('GuestHouse1') + 'Host', 'FACE_DOWN'), obj('MAN_3', 3, 3, R('GuestHouse1') + 'Guest', 'LOOK_AROUND')]), 'GuestHouse2': ('LAYOUT_NINE_ISLAND_GUEST_HOUSE', [obj('FAT_MAN', 8, 5, R('GuestHouse2') + 'Host', 'FACE_DOWN'), obj('BEAUTY', 3, 3, R('GuestHouse2') + 'Guest', 'LOOK_AROUND')])}
    for n, (lay, o) in IN.items():
        i = [d[2] for d in doors].index(K.const(n)); K.new_map('NineIsland_' + n, 'NINE_ISLAND', objects=o, warps=[warp(4, 7, 'MAP_NINE_ISLAND', i), warp(3, 7, 'MAP_NINE_ISLAND', i)], music='MUS_RG_SEVII_67', layout=lay)
    region_map(); preview('nine_island'); ferry(); wild('NineIsland', sea=True)
