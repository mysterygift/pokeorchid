"""S7, the sea routes: the four of them redrawn, with a sea floor to dive to under each, and Soval Trench with its cave shut. Scripts are written by hand.

It can run again: it replaces what it put in. sea_maps.py draws the maps and proves them.
usage: .venv/bin/python -B dev_scripts/sevii/phase7.py
"""
import json, re, struct
import kit as K
import sea_maps as S
from kit import obj
from phase5 import ball, join
from phase6 import trainer

SIZE = {}
AT = {}                                                               # what's under everybody's feet, for the check


def sea(k):
    """the route's own layout and its sea floor's"""
    s, ways, (g, f) = S.ROUTES[k](); S.check(k, s, ways, g, f, None); up, down = f'SeviiSeaRoute{k}', f'Underwater_SeviiSeaRoute{k}'
    K.layout(up, S.cells(s), s.w, 'gTileset_General', 'gTileset_SeviiIslands', border=[0x1170] * 4); K.layout(down, S.under_cells(g, f), s.w, 'gTileset_General', 'gTileset_Underwater', border=[0x613] * 4)
    AT[up] = [[v for v in S.cells(s)[y * s.w:y * s.w + s.w]] for y in range(s.h)]; AT[down] = [[v for v in S.under_cells(g, f)[y * s.w:y * s.w + s.w]] for y in range(s.h)]


def people(m, objects):
    """these and nobody else. Sand is at 3 and the sea at 1, so each stands at the height of the square"""
    f = f'data/maps/{m}/map.json'; d = json.loads(K.rd(f)); seen = set()
    for o in objects:
        v = AT[m][o['y']][o['x']]; assert not v >> 10 & 3, (m, o['script'], 'is in a rock'); assert (o['x'], o['y']) not in seen; seen.add((o['x'], o['y'])); o['elevation'] = v >> 12
        assert (v >> 12 == 3) == (not o['graphics_id'].startswith('OBJ_EVENT_GFX_SWIMMER')) , (m, o['script'], o['x'], o['y'])
    d['object_events'] = objects; K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')


def wild(k, five):
    """what lives in the weed on the sea floor: five of (species, from, to), commonest first"""
    f = 'src/data/wild_encounters.json'; t = K.rd(f); label = 'gSevii_UnderwaterSeviiSeaRoute' + k; old = t.find(f'"base_label": "{label}"')
    if old >= 0: i = t.rindex('\n        {\n', 0, old) + 1; t = t[:i] + t[t.index('\n        },\n', i) + len('\n        },\n'):]
    e = {'map': 'MAP_UNDERWATER_SEVII_SEA_ROUTE_' + k, 'base_label': label, 'water_mons': {'encounter_rate': 4, 'mons': [{'min_level': a, 'max_level': b, 'species': 'SPECIES_' + s} for s, a, b in five]}}
    b = t.index('\n        },\n', t.index(f'"base_label": "gSevii_SeviiSeaRoute{k}"')) + len('\n        },\n')
    t = t[:b] + '        ' + json.dumps(e, indent=2).replace('\n', '\n        ') + ',\n' + t[b:]; json.loads(t); K.wr(f, t)


def flags(rows):
    f = 'include/constants/sevii.h'; t = K.rd(f); t = re.sub(r'#define FLAG_\w+ +\(SEVII_FLAGS_SEA \+.*\n', '', t); at = re.search(r'#define SEVII_FLAGS_SEA .*\n', t).end()
    at = t.index('#define SEVII_FLAGS_SEA'); at = t.index('\n', at) + 1; assert len(rows) <= 24
    K.wr(f, t[:at] + ''.join(f'#define {n}'.ljust(35) + f' (SEVII_FLAGS_SEA + 0x{i:02X})' + (f' // {c}' if c else '') + '\n' for i, (n, c) in enumerate(rows)) + t[at:])


def trench():
    """Soval Trench's name, its place on the region map, and its preview"""
    f = 'src/data/region_map/region_map_sections.json'; d = json.loads(K.rd(f))
    if not any(s['id'] == 'MAPSEC_SOVAL_TRENCH' for s in d['map_sections']): d['map_sections'].append(dict(id='MAPSEC_SOVAL_TRENCH', name='Soval Trench', height=0, width=0)); K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    if 'MAPSEC_SOVAL_TRENCH' not in K.rd('src/region_map.c'): K.ins('src/region_map.c', '    {MAPSEC_AQUA_HIDEOUT,               MAPSEC_LILYCOVE_CITY},\n', '    {MAPSEC_SOVAL_TRENCH,               MAPSEC_SIX_SEVEN_STRAIT},\n')
    if 'MAPSEC_SOVAL_TRENCH' not in K.rd('src/regions.c'): K.ins('src/regions.c', '        MAPSEC_OUTCAST_ISLAND,\n', '        MAPSEC_SOVAL_TRENCH,\n')
    if '    case MAPSEC_SOVAL_TRENCH:\n' not in K.rd('src/region_map.c'): K.ins('src/region_map.c', '    case MAPSEC_SIX_SEVEN_STRAIT:\n        return REGION_MAP_SEVII67;\n', '    case MAPSEC_SOVAL_TRENCH:\n')
    f = 'include/map_preview_screen.h'
    if 'MPS_SOVAL_TRENCH' not in K.rd(f):
        K.ins(f, '    MPS_COUNT', '    MPS_SOVAL_TRENCH,\n'); f = 'src/map_preview_screen.c'; t = K.rd(f); n = lambda s: s.replace('LostCave', 'SovalTrench').replace('lost_cave', 'soval_trench').replace('LOST_CAVE', 'SOVAL_TRENCH')      # noqa: E731
        a = [x for x in t.split('\n') if x.startswith('static const u8 sLostCave')]; t = t.replace(a[-1], a[-1] + '\n' + '\n'.join(map(n, a)), 1)
        m = re.search(r'    \[MPS_LOST_CAVE\] = \{\n.*?\n    \},\n', t, re.S); t = t[:m.end()] + n(m[0]) + t[m.end():]; K.wr(f, t)


if __name__ == '__main__':
    for k in 'ABCD': sea(k)
    ITEMS = {'A': [('HEART_SCALE', 18, 5), ('PEARL_STRING', 35, 6)], 'B': [('DEEP_SEA_SCALE', 27, 5), ('MAX_ELIXIR', 30, 17)], 'C': [('DEEP_SEA_TOOTH', 34, 7), ('SPLASH_PLATE', 19, 20)], 'D': [('RARE_CANDY', 12, 48), ('PP_MAX', 17, 27), ('COMET_SHARD', 25, 50)]}
    flags([('FLAG_SEVII_TRENCH_OPEN', "the boulder has gone from Soval Trench's cave. Hides it"), ('FLAG_SEVII_SEA_DIVE_BALLS', "the quiet angler's present")]
          + [(f'FLAG_ITEM_SEVII_UNDERWATER_{i}', '') for k in 'ABCD' for i, *_ in ITEMS[k]] + [('FLAG_ITEM_SEVII_SEA_ROUTE_D_SHELL_BELL', ''), ('FLAG_ITEM_SEVII_SEA_ROUTE_A_BIG_NUGGET', 'in the lagoon you dive into'), ('FLAG_ITEM_SEVII_SEA_ROUTE_C_BOTTLE_CAP', 'in the lagoon you dive into')])
    SEA = 'Sevii: the sea between '
    trainer('POSY', 'Posy', 'Tuber F', 'Tuber F', 'Female', 'Girl', [('Azumarill', 58, 'Waterfall, Play Rough, Aqua Jet, Rain Dance', 'Huge Power'), ('Pelipper', 58, 'Surf, Air Slash, Roost, Protect')], SEA + 'One and Two Island')
    trainer('KIP', 'Kip', 'Tuber M', 'Tuber M', 'Male', 'Male', [('Kingler', 59, 'Crabhammer, X-Scissor, Rock Slide, Swords Dance', 'Hyper Cutter'), ('Crawdaunt', 59, 'Crabhammer, Crunch, Aerial Ace, Protect')], SEA + 'One and Two Island')
    trainer('MIRELA', 'Mirela', 'Swimmer F', 'Swimmer F', 'Female', 'Swimmer', [('Mantine', 60, 'Surf, Air Slash, Confuse Ray, Roost', 'Water Absorb'), ('Lumineon', 61, 'Surf, Ice Beam, U-turn, Safeguard')], SEA + 'Two and Three Island')
    trainer('CADOC', 'Cadoc', 'Swimmer M', 'Swimmer M', 'Male', 'Swimmer', [('Sharpedo', 64, 'Waterfall, Crunch, Ice Fang, Protect', 'Speed Boost'), ('Walrein', 64, 'Surf, Blizzard, Body Slam, Rest', 'Thick Fat')], SEA + 'Six and Seven Island')
    trainer('THALASSA', 'Thalassa', 'Swimmer F', 'Swimmer F', 'Female', 'Swimmer', [('Cloyster', 64, 'Icicle Spear, Razor Shell, Shell Smash, Protect', 'Skill Link'), ('Milotic', 65, 'Surf, Ice Beam, Recover, Dragon Pulse', 'Marvel Scale')], SEA + 'Six and Seven Island')
    # the lagoons behind the rocks, which you dive into (sea_maps.pocket)
    trainer('NERISSA', 'Nerissa', 'Swimmer F', 'Swimmer F', 'Female', 'Swimmer', [('Lapras', 61, 'Surf, Ice Beam, Thunderbolt, Sing', 'Water Absorb'), ('Dewgong', 60, 'Surf, Ice Beam, Encore, Protect', 'Thick Fat')], SEA + 'Two and Three Island, in the lagoon')
    trainer('BRAN', 'Bran', 'Fisherman', 'Fisherman', 'Male', 'Hiker', [('Gyarados', 62, 'Waterfall, Crunch, Dragon Dance, Earthquake', 'Moxie'), ('Barraskewda', 62, 'Liquidation, Close Combat, Psychic Fangs, Aqua Jet'), ('Whiscash', 62, 'Earthquake, Waterfall, Stone Edge, Rest')], SEA + 'Four and Five Island, in the lagoon')
    trainer('MORWENNA', 'Morwenna', 'Swimmer F', 'Swimmer F', 'Female', 'Swimmer', [('Dhelmise', 65, 'Anchor Shot, Power Whip, Shadow Claw, Earthquake', 'Steelworker'), ('Dragalge', 65, 'Sludge Bomb, Draco Meteor, Focus Blast, Toxic Spikes'), ('Jellicent', 65, 'Scald, Shadow Ball, Recover, Will-O-Wisp', 'Cursed Body')], SEA + 'Six and Seven Island, in the lagoon')
    E = lambda k: f'SeviiSeaRoute{k}_EventScript_'                    # noqa: E731
    find = lambda k, i, x, y: ball(x, y, i, 'SEA_ROUTE_' + k)         # noqa: E731
    people('SeviiSeaRouteA', [find('A', 'PEARL', 22, 8), find('A', 'BIG_NUGGET', 8, 7), obj('SWIMMER_M', 14, 13, E('A') + 'Swimmer1', 'FACE_LEFT_AND_RIGHT', trainer='NORMAL', sight=3, rx=2, ry=1), obj('SWIMMER_F', 25, 11, E('A') + 'Swimmer2', 'WANDER_AROUND', rx=2, ry=1),
        obj('TUBER_F', 15, 8, E('A') + 'Posy', 'LOOK_AROUND', trainer='NORMAL', sight=2), obj('TUBER_M', 19, 9, E('A') + 'Kip', 'FACE_UP', trainer='NORMAL', sight=2)])
    people('SeviiSeaRouteB', [find('B', 'STAR_PIECE', 6, 17), obj('SWIMMER_F', 11, 15, E('B') + 'Nerissa', 'FACE_LEFT', trainer='NORMAL', sight=2), obj('SWIMMER_M', 7, 8, E('B') + 'Swimmer1', 'WANDER_AROUND', rx=2, ry=1), obj('SWIMMER_F', 17, 13, E('B') + 'Mirela', 'FACE_LEFT_AND_RIGHT', trainer='NORMAL', sight=3), obj('SWIMMER_M', 31, 16, E('B') + 'Swimmer3', 'WANDER_AROUND', rx=2, ry=1)])
    people('SeviiSeaRouteC', [find('C', 'BIG_PEARL', 25, 18), obj('SWIMMER_M', 11, 10, E('C') + 'Swimmer1', 'FACE_LEFT_AND_RIGHT', trainer='NORMAL', sight=3, rx=2, ry=1), obj('SWIMMER_F', 29, 9, E('C') + 'Swimmer2', 'FACE_DOWN_AND_UP', trainer='NORMAL', sight=3, rx=2, ry=1),
        obj('SWIMMER_M', 34, 14, E('C') + 'Swimmer3', 'WANDER_AROUND', rx=2, ry=1), obj('FISHERMAN', 16, 16, E('C') + 'Amos', 'FACE_DOWN'),
        find('C', 'BOTTLE_CAP', 24, 5), obj('FISHERMAN', 22, 4, E('C') + 'Bran', 'FACE_LEFT', trainer='NORMAL', sight=3)])
    people('SeviiSeaRouteD', [find('D', 'SHELL_BELL', 34, 46), obj('SWIMMER_M', 20, 11, E('D') + 'Swimmer1', 'WANDER_AROUND', rx=2, ry=1), obj('SWIMMER_F', 22, 18, E('D') + 'Swimmer2', 'WANDER_AROUND', rx=2, ry=1),
        obj('SWIMMER_M', 24, 8, E('D') + 'Cadoc', 'FACE_LEFT_AND_RIGHT', trainer='NORMAL', sight=3), obj('SWIMMER_F', 22, 44, E('D') + 'Thalassa', 'FACE_LEFT_AND_RIGHT', trainer='NORMAL', sight=3),
        obj('SWIMMER_F', 32, 23, E('D') + 'Morwenna', 'FACE_LEFT', trainer='NORMAL', sight=3)])
    SECT = dict(A='ONE_TWO_STRAIT', B='TWO_THREE_STRAIT', C='FOUR_FIVE_STRAIT', D='SOVAL_TRENCH'); trench()
    for k in 'ABCD':
        u = 'Underwater_SeviiSeaRoute' + k; o = [dict(ball(x, y, i, 'UNDERWATER')) for i, x, y in ITEMS[k]]
        if k == 'D': o.append(obj('PUSHABLE_BOULDER', 4, 5, u + '_EventScript_Boulder', 'NONE', 'FLAG_SEVII_TRENCH_OPEN', 'LOCALID_TRENCH_BOULDER'))
        K.new_map(u, SECT[k], music='MUS_UNDERWATER', weather='UNDERWATER_BUBBLES', kind='UNDERWATER', scene='NORMAL', connections=[dict(map='MAP_SEVII_SEA_ROUTE_' + k, offset=0, direction='emerge')]); people(u, o)
        join('SeviiSeaRoute' + k, u, 'dive', 0)
    wild('A', [('CORSOLA', 56, 59), ('CLAMPERL', 56, 59), ('LUVDISC', 56, 60), ('MANTYKE', 56, 58), ('LANTURN', 58, 61)])
    wild('B', [('LANTURN', 57, 60), ('CLAMPERL', 57, 60), ('SEADRA', 58, 61), ('HUNTAIL', 59, 61), ('GOREBYSS', 59, 61)])
    wild('C', [('CORSOLA', 59, 62), ('SEADRA', 59, 62), ('STARYU', 58, 60), ('STARMIE', 60, 63), ('GOREBYSS', 60, 63)])
    wild('D', [('LANTURN', 61, 64), ('HUNTAIL', 61, 64), ('RELICANTH', 62, 65), ('GOREBYSS', 62, 65), ('KINGDRA', 64, 66)])
