"""S4, Five Island: Morty's Gym, Resort Gorgeous and its rooms, the Water Labyrinth, Lost Cave, and the people in his quest. Scripts are written by hand.
The punks' warehouse is punks.py's.

Run after vault.py, lost_cave.py, resort.py, resort_rooms.py, things.py and league_sprites.py install. It can run again: it replaces what it put in.
usage: .venv/bin/python -B dev_scripts/sevii/phase4.py
"""
import json, re, shutil
import kit as K
import lost_cave as L
from kit import obj, warp, sign, step
from phase2 import leader, trainer, put
from phase3 import swap
from phase5 import ball, join, wild
from phase6 import move

TOWN, GYM, RESORT, SEA, CAVE, PILLAR = 'FiveIsland', 'FiveIsland_Gym', 'FiveIsland_ResortGorgeous', 'FiveIsland_WaterLabyrinth', 'FiveIsland_LostCave', 'FiveIsland_MemorialPillar'
WISPS = (1, 34), (8, 25), (8, 11), (6, 14)                             # src/sevii_gyms.c: sWispHomes
FIND = {10: ('SILK_SCARF', 5, 2), 11: ('LAX_INCENSE', 5, 5), 12: ('SEA_INCENSE', 5, 5), 13: ('MAX_REVIVE', 5, 5), 14: ('RARE_CANDY', 5, 5)}
PLACES = ('FIVE_RESORT_GORGEOUS', 'Resort Gorgeous', RESORT, 16, 9, 3), ('FIVE_WATER_LABYRINTH', 'Water Labyrinth', SEA, 14, 10, 3)


def unguard(c, n):
    """a person FireRed has and this game leaves out: moves their picture, tables and pointer in front of the #if"""
    D = 'src/data/object_events/'
    for f, pat in (('object_event_graphics.h', r'const u16 gObjectEventPic_%s\[\].*\n' % c), ('object_event_pic_tables.h', r'static const struct SpriteFrameImage sPicTable_%s\[\] = \{\n.*?\n\};\n\n?' % c),
                   ('object_event_graphics_info.h', r'const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_%s = \{\n.*?\n\};\n\n?' % c), ('object_event_graphics_info_pointers.h', r'    \[OBJ_EVENT_GFX_%s\].*\n' % n)):
        t = K.rd(D + f); i = t.index('#if IS_FRLG'); m = re.search(pat, t, re.S if 'table' in f or 'info.h' in f else 0); assert m, (f, c)
        if m.start() > i: t = t[:m.start()] + t[m.end():]; K.wr(D + f, t[:i] + m[0] + t[i:])


def looks():
    """Morty, the wisp and the big counter as people and things on the map"""
    note = '(dev_scripts/sevii/league_sprites.py)'
    K.front_pic('morty'); K.gfx('morty', 'Five Island Gym Leader ' + note)
    K.gfx('wisp', "the spirits of Five Island (dev_scripts/sevii/things.py)", folder='misc', h=16, still=True, frames=range(4))
    K.gfx('big_counter', "the counter under Resort Gorgeous: facing down it's on, facing up it's off (dev_scripts/sevii/things.py)", folder='misc', w=64, h=64, still=True, frames=(0, 1, 0))
    f = 'src/data/object_events/object_event_anims.h'; t = K.rd(f)
    if 'sAnimTable_Wisp[]' not in t:
        t = t.replace('static const union AnimCmd *const sAnimTable_Inanimate[] = {', 'static const union AnimCmd sAnim_Wisp[] =\n{\n' + ''.join(f'    ANIMCMD_FRAME({i}, 8),\n' for i in range(4)) + '    ANIMCMD_JUMP(0),\n};\n\n'
                      '// The same flicker, whichever way it\'s going\nstatic const union AnimCmd *const sAnimTable_Wisp[] = {\n    [0 ... ANIM_STD_COUNT - 1] = sAnim_Wisp,\n};\n\n'
                      'static const union AnimCmd sAnim_CounterOn[] =\n{\n    ANIMCMD_FRAME(0, 8),\n    ANIMCMD_JUMP(0),\n};\n\nstatic const union AnimCmd sAnim_CounterOff[] =\n{\n    ANIMCMD_FRAME(1, 8),\n    ANIMCMD_JUMP(0),\n};\n\n'
                      'static const union AnimCmd *const sAnimTable_BigCounter[] = {\n    [ANIM_STD_FACE_SOUTH] = sAnim_CounterOn,\n    [ANIM_STD_FACE_NORTH] = sAnim_CounterOff,\n    [ANIM_STD_FACE_WEST ... ANIM_STD_GO_SOUTH] = sAnim_CounterOn,\n    [ANIM_STD_GO_NORTH] = sAnim_CounterOff,\n    [ANIM_STD_GO_WEST ... ANIM_STD_COUNT - 1] = sAnim_CounterOn,\n};\n\nstatic const union AnimCmd *const sAnimTable_Inanimate[] = {', 1); K.wr(f, t)
    f = 'src/data/object_events/object_event_graphics_info.h'; t = K.rd(f)
    for c, a in (('Wisp', 'Wisp'), ('BigCounter', 'BigCounter')):
        i = t.index('gObjectEventGraphicsInfo_%s = {' % c); j = t.index('};', i); t = t[:i] + re.sub(r'\.anims = \w+', '.anims = sAnimTable_' + a, t[i:j]).replace('.inanimate = TRUE', '.inanimate = FALSE') + t[j:]
    K.wr(f, t); unguard('Channeler', 'CHANNELER')


def region():
    """two new places on the region map, and Lost Cave's preview"""
    f = 'src/data/region_map/region_map_sections.json'; t = K.rd(f); d = json.loads(t)
    if not any(s['id'] == 'MAPSEC_' + PLACES[0][0] for s in d['map_sections']):
        for s in d['map_sections']:
            if s['id'] == 'MAPSEC_LOST_CAVE': s.clear(); s.update(id='MAPSEC_LOST_CAVE', name='Lost Cave', x=18, y=9, width=1, height=1)
        for ID, name, _, x, y, w in PLACES: d['map_sections'].append(dict(id='MAPSEC_' + ID, name=name, x=x, y=y, width=w, height=1))
        K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')
        f = 'src/data/region_map/region_map_layout_sevii45.h'; ls = K.rd(f).split('\n'); rows = [i for i, l in enumerate(ls) if l.startswith('    {MAPSEC')]
        for ID, _, _, x, y, w in PLACES:
            c = ls[rows[y]].strip()[1:-2].split(', '); assert len(c) == 28 and all(v == 'MAPSEC_NONE' for v in c[x:x + w]); c[x:x + w] = ['MAPSEC_' + ID] * w; ls[rows[y]] = '    {' + ', '.join(c) + '},'
        K.wr(f, '\n'.join(ls))
        f = 'src/region_map.c'; t = K.rd(f); at = '    [MAPSEC_FIVE_ISLE_MEADOW] = '
        t = t.replace(at, ''.join(f'    [MAPSEC_{ID}] = {{MAP_GROUP(MAP_{K.const(m)}), MAP_NUM(MAP_{K.const(m)}), HEAL_LOCATION_NONE}},\n' for ID, _, m, *_ in PLACES) + at, 1)
        t = re.sub(r'\[MAPSEC_LOST_CAVE\] = \{[^}]*\}', '[MAPSEC_LOST_CAVE] = {MAP_GROUP(MAP_FIVE_ISLAND_LOST_CAVE_ENTRANCE), MAP_NUM(MAP_FIVE_ISLAND_LOST_CAVE_ENTRANCE), HEAL_LOCATION_NONE}', t)
        t = t.replace('    case MAPSEC_FIVE_ISLE_MEADOW:\n', '    case MAPSEC_FIVE_ISLE_MEADOW:\n' + ''.join(f'    case MAPSEC_{p[0]}:\n' for p in PLACES), 1); assert t.count('case MAPSEC_FIVE_WATER_LABYRINTH:') == 1; K.wr(f, t)
        K.ins('src/regions.c', '        MAPSEC_RESORT_GORGEOUS,\n', ''.join(f'        MAPSEC_{p[0]},\n' for p in PLACES))
    f = 'include/map_preview_screen.h'
    if 'MPS_LOST_CAVE' not in K.rd(f):
        K.ins(f, '    MPS_COUNT', '    MPS_LOST_CAVE,\n'); f = 'src/map_preview_screen.c'; t = K.rd(f)
        a = [l for l in t.split('\n') if l.startswith('static const u8 sPatternBush')]; new = '\n'.join(l.replace('PatternBush', 'LostCave').replace('pattern_bush', 'lost_cave') for l in a); t = t.replace(a[-1], a[-1] + '\n' + new, 1)
        m = re.search(r'    \[MPS_PATTERN_BUSH\] = \{\n.*?\n    \},\n', t, re.S); t = t[:m.end()] + m[0].replace('PATTERN_BUSH', 'LOST_CAVE').replace('PatternBush', 'LostCave').replace('MPS_TYPE_BASIC', 'MPS_TYPE_CAVE') + t[m.end():]; K.wr(f, t)


def flags():
    f = 'include/constants/sevii.h'; t = K.rd(f)
    if 'FLAG_SEVII_RESORT_ROOM' in t: return
    at = re.search(r'#define SEVII_FLAGS_FIVE .*\n', t).end(); rows = [('FLAG_SEVII_RESORT_ROOM', "Tycoon Lee has given the player a room"), ('FLAG_SEVII_HOLON_CRATE', "the punks' heavy crate has been read"), ('FLAG_SEVII_LABYRINTH_EGG', 'the Egg from the old man on the Water Labyrinth')]
    rows += [('FLAG_ITEM_SEVII_LOST_CAVE_' + FIND[i][0], '') for i in FIND]
    K.wr(f, t[:at] + ''.join(f'#define {n}'.ljust(35) + f' (SEVII_FLAGS_FIVE + 0x{i:02X})' + (f' // {c}' if c else '') + '\n' for i, (n, c) in enumerate(rows)) + t[at:])


def cave():
    R = dict(music='MUS_RG_MT_MOON', kind='UNDERGROUND', scene='CAVE', run=True, bike=True, escape=True); M = 'MAP_FIVE_ISLAND_LOST_CAVE_'; E = CAVE + '_EventScript_'
    K.new_map(CAVE + '_Entrance', 'LOST_CAVE', show=True, warps=[warp(5, 8, 'MAP_FIVE_ISLAND_RESORT_GORGEOUS', 1), warp(5, 5, M + 'ROOM1', 2)], **R)
    for i in range(1, 15):
        ways, right, warps, steps, at = L.DOORS[i], L.ROOMS[i], [], [], {}
        for s, (x, y), back in (('N', (5, 1), 'S'), ('S', (5, 8), 'N')):           # always in this order, so that a room's north door comes first
            if s in ways:
                to = right.get(s, 1); n = 0 if back == 'N' or back not in L.DOORS[to] or 'N' not in L.DOORS[to] else 1; warps.append(warp(x, y, M + 'ROOM%d' % to, n, 0 if s == 'N' else 3))
        if i == 1: warps.append(warp(8, 2, M + 'ENTRANCE', 1, 3)); assert len(warps) == 3
        for s, x in (('E', 9), ('W', 1)):
            if s in ways: steps.append(step(x, 5, 'VAR_TEMP_0', 0, E + ('East' if s == 'E' else 'West') + 'ToRoom%d' % right.get(s, 1)))
        people = {1: [obj('HIKER', 5, 4, E + 'Lawson', 'FACE_DOWN', trainer='NORMAL', sight=2)], 4: [obj('HEX_MANIAC', 6, 4, E + 'Mavis', 'LOOK_AROUND', trainer='NORMAL', sight=2)],
                  10: [obj('MORTY', 5, 5, E + 'Morty', 'FACE_UP', 'FLAG_TEMP_11', 'LOCALID_LOST_CAVE_MORTY')] + [obj('WISP', x, 4, '0', 'WALK_IN_PLACE_DOWN', 'FLAG_TEMP_11', 'LOCALID_LOST_CAVE_WISP_%d' % n) for n, x in ((1, 4), (2, 6))]}.get(i, [])
        if i in FIND: it, x, y = FIND[i]; people = people + [ball(x, y, it, 'LOST_CAVE')]
        K.new_map(f'{CAVE}_Room{i}', 'LOST_CAVE', objects=people, warps=warps, steps=steps, **R)
        wild(f'{CAVE}_Room{i}', [('HAUNTER', 57, 59), ('GOLBAT', 57, 59), ('HAUNTER', 58, 60), ('GOLBAT', 58, 60), ('MURKROW', 57, 59), ('MISDREAVUS', 58, 60), ('MURKROW', 58, 60), ('MISDREAVUS', 58, 60), ('SABLEYE', 59, 61), ('DUSCLOPS', 59, 61), ('CROBAT', 61, 63), ('DUSCLOPS', 61, 63)], rate=7)
    routes = {(s, L.ROOMS[i].get(s, 1)) for i in L.DOORS for s in L.DOORS[i] if s in 'EW'}
    return '\n'.join(f'script {E}{"East" if s == "E" else "West"}ToRoom{n} {{\n    lockall\n    playse(SE_EXIT)\n    warp({M}ROOM{n}, {2 if s == "E" else 8}, 5)\n    waitstate\n    end\n}}\n' for s, n in sorted(routes))


if __name__ == '__main__':
    looks(); flags(); region()
    # ---- Trainers
    leader('LEADER_MORTY', 'Morty', 'Morty', 'Male', [('Sableye', 66, 'Foul Play, Will-O-Wisp, Recover, Night Shade', 'Prankster', 'Leftovers'), ('Drifblim', 66, 'Acrobatics, Shadow Ball, Thunderbolt, Destiny Bond', 'Unburden', 'Sitrus Berry'),
        ('Mismagius', 67, 'Shadow Ball, Mystical Fire, Dazzling Gleam, Confuse Ray', 'Levitate'), ('Dusknoir', 67, 'Shadow Punch, Earthquake, Ice Punch, Will-O-Wisp', 'Pressure'), ('Gengar', 68, 'Shadow Ball, Sludge Bomb, Focus Blast, Hypnosis', 'Cursed Body', 'Spell Tag')], 'Sevii: Five Island Gym')
    G, W = 'Sevii: Five Island Gym', 'Sevii: the cellars under Resort Gorgeous'
    trainer('PERPETUA', 'Perpetua', 'Channeler Frlg', 'Channeler Frlg', 'Female', 'Suspicious', [('Banette', 63, 'Shadow Claw, Sucker Punch, Will-O-Wisp, Knock Off'), ('Chandelure', 64, 'Flamethrower, Shadow Ball, Energy Ball, Confuse Ray')], G)
    trainer('EAMON', 'Eamon', 'Sage', 'Sage', 'Male', 'Intense', [('Cofagrigus', 64, 'Shadow Ball, Body Press, Protect, Will-O-Wisp'), ('Trevenant', 65, 'Wood Hammer, Shadow Claw, Leech Seed, Earthquake')], G)
    trainer('NETTLE', 'Nettle', 'Hex Maniac', 'Hex Maniac', 'Female', 'Suspicious', [('Froslass', 63, 'Ice Beam, Shadow Ball, Confuse Ray, Destiny Bond'), ('Misdreavus', 64, 'Shadow Ball, Power Gem, Mean Look, Perish Song', 'Levitate', 'Eviolite')], G)
    trainer('VOSS', 'Voss', 'Scientist Frlg', 'Scientist Frlg', 'Male', 'Suspicious', [('Magneton', 63, 'Thunderbolt, Flash Cannon, Tri Attack, Thunder Wave'), ('Electrode', 64, 'Thunderbolt, Light Screen, Taunt, Explosion')], W)
    trainer('LINDT', 'Lindt', 'Scientist Frlg', 'Scientist Frlg', 'Male', 'Suspicious', [('Porygon2', 64, 'Tri Attack, Ice Beam, Thunderbolt, Recover'), ('Rotom', 65, 'Thunderbolt, Shadow Ball, Will-O-Wisp, Discharge')], W)
    trainer('GILLIAN', 'Gillian', 'Lady', 'Lady', 'Female', 'Female', [('Delcatty', 62, 'Return, Sing, Ice Beam, Sucker Punch'), ('Milotic', 63, 'Surf, Ice Beam, Recover, Dragon Pulse')], 'Sevii: Resort Gorgeous')
    trainer('TOBIN', 'Tobin', 'Swimmer M', 'Swimmer M', 'Male', 'Swimmer', [('Sharpedo', 62, 'Waterfall, Crunch, Aqua Jet, Ice Fang'), ('Pelipper', 62, 'Surf, Hurricane, Roost, Ice Beam')], 'Sevii: Resort Gorgeous')
    trainer('LAWSON', 'Lawson', 'Ruin Maniac', 'Ruin Maniac', 'Male', 'Hiker', [('Graveler', 62, 'Rock Slide, Earthquake, Sucker Punch, Explosion'), ('Crobat', 62, 'Cross Poison, Air Slash, U-turn, Confuse Ray')], 'Sevii: Lost Cave')
    trainer('MAVIS', 'Mavis', 'Hex Maniac', 'Hex Maniac', 'Female', 'Suspicious', [('Dusclops', 62, 'Shadow Punch, Will-O-Wisp, Ice Beam, Protect', 'Pressure', 'Eviolite'), ('Honchkrow', 63, 'Night Slash, Drill Peck, Sucker Punch, Superpower')], 'Sevii: Lost Cave')
    # ---- the Gym
    E = GYM + '_B1F_EventScript_'; HOME = 'MAP_FIVE_ISLAND_GYM_1F'
    K.new_map(GYM + '_1F', 'FIVE_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=[obj('GYM_GUY', 7, 5, GYM + '_1F_EventScript_Guide')], warps=[warp(5, 7, 'MAP_FIVE_ISLAND', 2), warp(6, 7, 'MAP_FIVE_ISLAND', 2), warp(8, 1, 'MAP_FIVE_ISLAND_GYM_B1F', 0)],
        signs=[sign(3, 6, GYM + '_1F_EventScript_Statue'), sign(8, 6, GYM + '_1F_EventScript_Statue')] + [sign(x, 2, GYM + '_1F_EventScript_Lantern') for x in (1, 6)])
    K.new_map(GYM + '_B1F', 'FIVE_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=[obj('WISP', x, y, E + 'Wisp', 'FACE_DOWN', 'FLAG_TEMP_%d' % (11 + i), 'LOCALID_VAULT_WISP_%d' % (i + 1)) for i, (x, y) in enumerate(WISPS)] + [
        obj('MORTY', 5, 3, E + 'Morty', id='LOCALID_FIVE_ISLAND_GYM_MORTY'), obj('GRAND_TABLE_COUNTER', 7, 3, E + 'Counter', 'NONE', 'FLAG_SEVII_ARC_FINISHED'),
        obj('HEX_MANIAC', 2, 38, E + 'Nettle', 'FACE_RIGHT', trainer='NORMAL', sight=4), obj('CHANNELER', 8, 28, E + 'Perpetua', 'FACE_LEFT', trainer='NORMAL', sight=4), obj('SAGE', 2, 17, E + 'Eamon', 'FACE_RIGHT', trainer='NORMAL', sight=4)],
        warps=[warp(5, 40, HOME, 2), warp(6, 40, HOME, 2)], signs=[sign(x, y, E + 'Lantern') for x, y in ((1, 32), (1, 21), (9, 12), (1, 13), (2, 3), (8, 3), (2, 5), (8, 5))] + [sign(5, y, E + 'Door') for y in (30, 19, 8)])
    # ---- the town. The red house is the Gym now, and its woman lives next door. Her house's place in the list of maps goes to the resort
    old = 'FiveIsland_House1'
    if old in K.rd('data/maps/map_groups.json'):
        K.wr('data/maps/map_groups.json', K.rd('data/maps/map_groups.json').replace('"%s"' % old, '"%s_Lobby"' % RESORT, 1)); t = K.rd('data/event_scripts.s')
        K.wr('data/event_scripts.s', re.sub(r'\t\.include "data/maps/%s/scripts\.inc".*\n' % old, '\t.include "data/maps/%s_Lobby/scripts.inc"\n' % RESORT, t)); shutil.rmtree(K.P('data/maps', old))
        f = 'data/maps/FiveIsland/map.json'; d = json.loads(K.rd(f)); d['warp_events'][2].update(x=13, y=7, dest_map=HOME, dest_warp_id='0'); K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    put('FiveIsland_House2', objects=[obj('WOMAN_5', 6, 4, 'FiveIsland_House2_EventScript_Woman', 'FACE_LEFT')])
    E = TOWN + '_EventScript_'
    put(TOWN, objects=[obj('LITTLE_GIRL', 15, 8, E + 'Girl', 'FACE_LEFT')])
    join(TOWN, SEA, 'up', -48); R = dict(music='MUS_RG_SEVII_ROUTE', weather='SUNNY', kind='ROUTE', run=True, bike=True, show=True)
    # ---- the Water Labyrinth, and the island with the resort
    E = SEA + '_EventScript_'
    K.new_map(SEA, 'FIVE_WATER_LABYRINTH', **R, connections=[dict(map='MAP_FIVE_ISLAND_RESORT_GORGEOUS', offset=48, direction='up'), dict(map='MAP_FIVE_ISLAND', offset=48, direction='down')],
        objects=[obj('GENTLEMAN', 14, 11, E + 'EggGentleman'), obj('ARTIST', 9, 7, E + 'Alize', 'FACE_UP')]); wild(SEA, sea=True)
    E = RESORT + '_EventScript_'
    K.new_map(RESORT, 'FIVE_RESORT_GORGEOUS', **R, connections=[dict(map='MAP_FIVE_ISLAND_WATER_LABYRINTH', offset=-48, direction='down')],
        objects=[obj('LASS', 33, 8, E + 'Gillian', 'LOOK_AROUND', trainer='NORMAL', sight=3), obj('SWIMMER_M', 56, 7, E + 'Tobin', 'LOOK_AROUND', trainer='NORMAL', sight=3, z=1), obj('ARTIST', 33, 12, E + 'Celina', 'FACE_DOWN'),
                 obj('ARTIST', 12, 10, E + 'Rayna', 'FACE_UP'), obj('YOUNGSTER', 44, 10, E + 'Destin', 'FACE_RIGHT')],
        warps=[warp(39, 8, 'MAP_FIVE_ISLAND_RESORT_GORGEOUS_LOBBY', 1), warp(64, 13, 'MAP_FIVE_ISLAND_LOST_CAVE_ENTRANCE', 0)], signs=[sign(42, 9, E + 'Sign')]); wild(RESORT, sea=True)
    # ---- inside it
    LOBBY = RESORT + '_Lobby'; E = LOBBY + '_EventScript_'; IN = dict(music='MUS_RG_SEVII_45', run=True); HALL = 'MAP_' + K.const(LOBBY)
    K.new_map(LOBBY, 'FIVE_RESORT_GORGEOUS', **IN, group='gMapGroup_Sevii', objects=[obj('LINK_RECEPTIONIST', 1, 3, E + 'Desk'), obj('LASS', 12, 5, E + 'Selphy'), obj('GENTLEMAN', 10, 7, E + 'Guest', 'FACE_RIGHT'),
        obj('MORTY', 3, 2, E + 'Morty', 'FACE_LEFT', 'FLAG_TEMP_11', 'LOCALID_RESORT_LOBBY_MORTY')],
        warps=[warp(x, 10, 'MAP_FIVE_ISLAND_RESORT_GORGEOUS', 0) for x in (6, 7, 8)] + [warp(x, 1, 'MAP_FIVE_ISLAND_RESORT_GORGEOUS_SUITE', 0) for x in (6, 7, 8)],
        signs=[sign(x, y, E + 'Desk', 'NORTH') for x, y in ((0, 5), (1, 5), (2, 5))] + [sign(2, 1, E + 'CellarDoor', 'NORTH'), sign(12, 1, E + 'FreeRoomDoor', 'NORTH'), sign(4, 1, E + 'Papers', 'NORTH')])
    N = RESORT + '_Cellar'; E = N + '_EventScript_'
    K.new_map(N, 'FIVE_RESORT_GORGEOUS', **{**IN, 'music': 'MUS_RG_POKE_TOWER'}, objects=[obj('BIG_COUNTER', 7, 4, E + 'Counter', 'NONE', 'FLAG_TEMP_11', 'LOCALID_CELLAR_COUNTER'), obj('SCIENTIST_2', 5, 6, E + 'Voss', 'FACE_UP', 'FLAG_TEMP_11', 'LOCALID_CELLAR_VOSS'),
        obj('SCIENTIST_2', 9, 6, E + 'Lindt', 'FACE_UP', 'FLAG_TEMP_11', 'LOCALID_CELLAR_LINDT'), obj('MORTY', 8, 11, E + 'Morty', 'FACE_UP', 'FLAG_TEMP_11', 'LOCALID_CELLAR_MORTY')] +
        [obj('WISP', x, y, E + 'Wisp', 'WALK_IN_PLACE_DOWN', 'FLAG_TEMP_12', 'LOCALID_CELLAR_WISP_%d' % (i + 1)) for i, (x, y) in enumerate(((5, 4), (9, 4), (6, 2), (8, 2)))],
        warps=[warp(7, 12, HALL, 6), warp(8, 12, HALL, 6)], signs=[sign(x, y, E + 'Crates') for x, y in ((1, 4), (2, 4), (3, 4), (11, 4), (12, 4), (13, 4), (1, 8), (2, 8), (11, 8), (12, 8), (13, 8), (1, 11), (2, 11), (3, 11), (12, 11), (13, 11))])
    put(LOBBY, warps=[warp(2, 1, 'MAP_FIVE_ISLAND_RESORT_GORGEOUS_CELLAR', 0), warp(12, 1, 'MAP_FIVE_ISLAND_RESORT_GORGEOUS_ROOM', 0)])
    N = RESORT + '_Suite'; E = N + '_EventScript_'; office = json.loads(K.rd('data/maps/JuranCasino_Office/map.json'))
    K.new_map(N, 'FIVE_RESORT_GORGEOUS', **IN, layout='LAYOUT_JURAN_CASINO_OFFICE', objects=[obj('HOTELIER', 7, 3, E + 'Desk', flag='FLAG_TEMP_11', id='LOCALID_RESORT_SUITE_LEE'), obj('WOMAN_5', 7, 3, E + 'Desk', flag='FLAG_TEMP_12', id='LOCALID_RESORT_SUITE_MANAGER')],
        warps=[warp(x, 11, HALL, 4) for x in (7, 6, 8)], signs=[sign(s['x'], s['y'], E + s['script'].rsplit('_', 1)[1], s['player_facing_dir'].rsplit('_', 1)[1]) for s in office['bg_events']])
    N = RESORT + '_Room'; E = N + '_EventScript_'
    K.new_map(N, 'FIVE_RESORT_GORGEOUS', **IN, layout='LAYOUT_BATTLE_RESORT_VILLA_BEDROOM', warps=[warp(5, 9, HALL, 7), warp(6, 9, HALL, 7)], signs=[sign(x, y, E + 'Bed') for x in (8, 9, 10) for y in (3, 4)] + [sign(x, 1, E + 'Window', 'NORTH') for x in (1, 2, 3, 4)] + [sign(6, 2, E + 'Card')])
    ways = cave(); f = 'data/maps/FiveIsland_LostCave_Entrance/scripts.pory'; t = K.rd(f); i = t.index('// ---- The ways on'); K.wr(f, t[:i] + '// ---- The ways on, east and west (made by dev_scripts/sevii/phase4.py from lost_cave.py\'s list)\n' + ways)
    # ---- the pillar
    E = PILLAR + '_EventScript_'
    put(PILLAR, objects=[obj('GENTLEMAN', 11, 45, E + 'Surveyor', 'FACE_UP', 'FLAG_TEMP_11', 'LOCALID_PILLAR_SURVEYOR')] + [obj('WISP', x, y, E + 'Spirit', 'WALK_IN_PLACE_DOWN', 'FLAG_TEMP_12') for x, y in ((6, 42), (11, 43), (10, 40))])
    d = json.loads(K.rd('data/maps/FiveIsland/map.json')); assert len(d['warp_events']) == 4
