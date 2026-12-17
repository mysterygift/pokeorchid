"""S6, Seven Island: Crag's Gym, the quarry in Sevault Canyon, Tanoby Key and the seven chambers. Scripts are written by hand.

Run after boulder_floors.py, league_sprites.py install and towns.py SevenIsland. It can run again: it replaces what it put in.
usage: .venv/bin/python -B dev_scripts/sevii/phase6.py
"""
import json, re, struct
import kit as K
from kit import obj, warp, sign, step
from phase2 import LEADER, PLAIN, mon, put

CHAMBERS = dict(Monean=7, Liptoo=11, Weepth=13, Dilford=7, Scufib=13, Rixy=10, Viapois=10)                                              # the first of three carved slabs in the innermost wall, row 7
GYM, CANYON, KEY = 'SevenIsland_Gym', 'SevenIsland_SevaultCanyon', 'SevenIsland_SevaultCanyon_TanobyKey'
HOLES = (9, 11), (8, 12), (4, 13)                                       # the same squares on both floors (src/sevii_gyms.c: sHoles)
CARVING = 0x3A9                                                        # Tanoby Delta's carved slab, with an eye


def leader(const, name, pic, g, mons, note): K.trainer(const, note, 'Name: %s\n' % name + LEADER.format(pic=pic, g=g, m=g) + ''.join(mon(*m, iv=31) for m in mons), last=True)


def trainer(const, name, cls, pic, g, music, mons, note): K.trainer(const, note, PLAIN.format(name=name, cls=cls, pic=pic, g=g, m=music) + ''.join(mon(*m, iv=18) for m in mons), last=True)


def move(m, script, **at):
    """changes an old person's place, or how they stand"""
    f = f'data/maps/{m}/map.json'; d = json.loads(K.rd(f)); o = [o for o in d['object_events'] if o['script'] == script]; assert len(o) == 1; o[0].update(at); K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')


def chamber(name):
    """the chamber keeps its walls and floor. Its tileset becomes Tanoby Delta's, which is the same cave with carvings, and three slabs go in the innermost wall"""
    ID = 'LAYOUT_SEVEN_ISLAND_TANOBY_RUINS_%s_CHAMBER' % name.upper(); f = 'data/layouts/layouts.json'; t = K.rd(f)
    m = re.search(r'\{[^{}]*"id": "%s"[^{}]*\}' % ID, t); l = json.loads(m[0]); K.wr(f, t[:m.start()] + m[0].replace('"gTileset_Cave"', '"gTileset_TanobyChamber"') + t[m.end():])
    p = K.P(l['blockdata_filepath']); b = open(p, 'rb').read(); c = list(struct.unpack('<%dH' % (len(b) // 2), b)); w = l['width']; assert w == 23
    for x in range(CHAMBERS[name], CHAMBERS[name] + 3): assert c[8 * w + x] & 0xC00 == 0 and c[7 * w + x] & 1023 in (0x219, CARVING), name; c[7 * w + x] = CARVING | 0x400
    open(p, 'wb').write(struct.pack('<%dH' % len(c), *c))


def unown(name):
    """twelve lots of wild Unown. src/tanoby_delta.c says which letters"""
    f = 'src/data/wild_encounters.json'; t = K.rd(f); label = 'gSevii_SevenIsland%sChamber' % name
    if label in t: return
    e = {'map': 'MAP_SEVEN_ISLAND_TANOBY_RUINS_%s_CHAMBER' % name.upper(), 'base_label': label, 'land_mons': {'encounter_rate': 12, 'mons': [{'min_level': 55, 'max_level': 58, 'species': 'SPECIES_UNOWN'}] * 12}}
    i = t.index('"base_label": "gSevii_SevenIslandTanobyRuins"'); i = t.index('\n        },\n', i) + len('\n        },\n')
    t = t[:i] + '        ' + json.dumps(e, indent=2).replace('\n', '\n        ') + ',\n' + t[i:]; json.loads(t); K.wr(f, t)


if __name__ == '__main__':
    K.front_pic('crag'); K.gfx('crag', 'Seven Island Gym Leader (dev_scripts/sevii/league_sprites.py)')
    # ---- Trainers
    leader('LEADER_CRAG', 'Crag', 'Crag', 'Male', [('Golem', 68, 'Stone Edge, Earthquake, Sucker Punch, Explosion', 'Sturdy'), ('Aerodactyl', 69, 'Stone Edge, Dual Wingbeat, Crunch, Fire Fang', 'Pressure'),
        ('Gigalith', 69, 'Stone Edge, Heavy Slam, Superpower, Stealth Rock', 'Sand Stream', 'Smooth Rock'), ('Stonjourner', 70, 'Stone Edge, Body Press, Heavy Slam, Earthquake', 'Power Spot', 'Hard Stone'),
        ('Rhyperior', 71, 'Stone Edge, Earthquake, Megahorn, Ice Punch', 'Solid Rock', 'Leftovers')], 'Sevii: Seven Island Gym')
    trainer('BRANNOC', 'Brannoc', 'Black Belt', 'Black Belt', 'Male', 'Intense', [('Crustle', 64, 'Rock Slide, X-Scissor, Shell Smash, Earthquake', 'Sturdy'), ('Lycanroc-Midnight', 65, 'Stone Edge, Crunch, Brick Break, Counter')], 'Sevii: Seven Island Gym')
    trainer('OSSIAN', 'Ossian', 'Hiker', 'Hiker', 'Male', 'Hiker', [('Sudowoodo', 65, 'Rock Slide, Wood Hammer, Sucker Punch, Protect'), ('Probopass', 66, 'Power Gem, Flash Cannon, Thunder Wave, Earth Power')], 'Sevii: Seven Island Gym')
    trainer('DIGBY', 'Digby', 'Ruin Maniac', 'Ruin Maniac', 'Male', 'Hiker', [('Cradily', 66, 'Ancient Power, Giga Drain, Recover, Sludge Bomb'), ('Armaldo', 67, 'Rock Slide, X-Scissor, Aqua Jet, Swords Dance'), ('Carracosta', 68, 'Waterfall, Stone Edge, Crunch, Aqua Jet', 'Solid Rock')], 'Sevii: Seven Island Gym')
    trainer('BASTIAN', 'Bastian', 'Port Worker', 'Port Worker', 'Male', 'Male', [('Gurdurr', 64, 'Hammer Arm, Rock Slide, Bulk Up, Mach Punch'), ('Excadrill', 65, 'Drill Run, Iron Head, Rock Slide, Swords Dance')], 'Sevii: Sevault Canyon')
    trainer('WHITLOCK', 'Whitlock', 'Executive', 'Executive', 'Male', 'Rich', [('Persian', 64, 'Night Slash, Power Gem, Fake Out, Swift'), ('Bisharp', 65, 'Iron Head, Night Slash, Swords Dance, Brick Break'), ('Aggron', 66, 'Iron Head, Stone Edge, Earthquake, Protect')], 'Sevii: Sevault Canyon')
    # ---- the Gym
    G = GYM + '_1F_EventScript_'; B = GYM + '_B1F_EventScript_'; ROCK = ('PUSHABLE_BOULDER', 'EventScript_StrengthBoulder')
    boulder = lambda x, y, flag, id: obj(ROCK[0], x, y, ROCK[1], 'LOOK_AROUND', flag, id)                    # noqa: E731
    K.new_map(GYM + '_1F', 'SEVEN_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=[
        boulder(2, 11, 'FLAG_SEVII_BOULDER1_FELL', 'LOCALID_BOULDER_FLOORS_1'), boulder(3, 14, 'FLAG_SEVII_BOULDER2_FELL', 'LOCALID_BOULDER_FLOORS_2'),
        obj('GYM_GUY', 7, 18, G + 'Guide'), obj('BLACK_BELT', 11, 15, G + 'Brannoc', 'FACE_DOWN', trainer='NORMAL', sight=2)],
        warps=[warp(6, 19, 'MAP_SEVEN_ISLAND', 4), warp(11, 19, 'MAP_SEVEN_ISLAND_GYM_B1F', 0)] + [warp(x, y, 'MAP_SEVEN_ISLAND_GYM_B1F', 1 + i) for i, (x, y) in enumerate(HOLES)], signs=[sign(4, 19, G + 'Statue'), sign(8, 19, G + 'Statue')])
    K.new_map(GYM + '_B1F', 'SEVEN_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=[
        boulder(9, 11, 'FLAG_SEVII_HIDE_BOULDER_HOLE1', 'LOCALID_BOULDER_FLOORS_LOW1'), boulder(8, 12, 'FLAG_SEVII_HIDE_BOULDER_HOLE2', 'LOCALID_BOULDER_FLOORS_LOW2'), boulder(4, 13, 'FLAG_SEVII_HIDE_BOULDER_HOLE3', 'LOCALID_BOULDER_FLOORS_LOW3'),
        obj('CRAG', 6, 3, B + 'Crag', flag='FLAG_TEMP_11', id='LOCALID_SEVEN_ISLAND_GYM_CRAG'), obj('GRAND_TABLE_COUNTER', 9, 4, B + 'Counter', 'NONE', 'FLAG_SEVII_ARC_FINISHED'),
        obj('HIKER', 10, 14, B + 'Ossian', 'FACE_LEFT', trainer='NORMAL', sight=1), obj('MANIAC', 3, 6, B + 'Digby', 'FACE_RIGHT', trainer='NORMAL', sight=3)],
        warps=[warp(11, 19, 'MAP_SEVEN_ISLAND_GYM_1F', 1)] + [warp(x, y, 'MAP_SEVEN_ISLAND_GYM_1F', 2 + i) for i, (x, y) in enumerate(HOLES)], steps=[step(x, y, 'VAR_TEMP_9', 99, B + 'Switch') for x, y in ((4, 10), (5, 11))],
        signs=[sign(6, 8, B + 'Door', 'NORTH'), sign(4, 3, B + 'Monolith'), sign(8, 3, B + 'Monolith')])
    # ---- the town
    d = put('SevenIsland', warps=[warp(18, 10, 'MAP_SEVEN_ISLAND_GYM_1F', 0)], objects=[obj('LITTLE_BOY', 20, 11, 'SevenIsland_EventScript_Sweeper', 'FACE_LEFT', 'FLAG_TEMP_11')])
    assert len(d['warp_events']) == 5 and d['warp_events'][4]['x'] == 18
    for b in d['bg_events']:
        if b['script'].endswith('IslandSign'): b['x'], b['y'] = 13, 11
    K.wr('data/maps/SevenIsland/map.json', json.dumps(d, indent=2, ensure_ascii=False) + '\n'); move('SevenIsland', 'SevenIsland_EventScript_Scientist', movement_type='MOVEMENT_TYPE_LOOK_AROUND')
    # ---- the canyon
    E = CANYON + '_EventScript_'
    put(CANYON, warps=[warp(7, 17, 'MAP_SEVEN_ISLAND_SEVAULT_CANYON_TANOBY_KEY', 0)], objects=[obj('CRAG', 11, 4, E + 'Quarry', 'FACE_DOWN', 'FLAG_TEMP_11', 'LOCALID_CANYON_CRAG'), obj('CONSTRUCTION_WORKER', 10, 4, E + 'Quarry', 'FACE_RIGHT', 'FLAG_TEMP_11', 'LOCALID_CANYON_BASTIAN'), obj('EXECUTIVE', 12, 4, E + 'Quarry', 'FACE_LEFT', 'FLAG_TEMP_11', 'LOCALID_CANYON_WHITLOCK'),
        obj('BREAKABLE_ROCK', 9, 4, E + 'CutStone', 'LOOK_AROUND', 'FLAG_TEMP_11', 'LOCALID_CANYON_STONE1'), obj('BREAKABLE_ROCK', 13, 4, E + 'CutStone', 'LOOK_AROUND', 'FLAG_TEMP_11', 'LOCALID_CANYON_STONE2')],
        steps=[step(x, 5, 'VAR_SEVII_SEVEN', 1, E + 'Quarry') for x in (9, 10, 13)])
    # (Tanoby Key's way in was on FireRed's level 5, where nobody stands here, so it never opened)
    put(KEY, objects=[obj('CRAG', 8, 13, KEY + '_EventScript_Crag', 'FACE_LEFT', 'FLAG_TEMP_11', 'LOCALID_TANOBY_KEY_CRAG')])
    # ---- the chambers
    for n in CHAMBERS:
        M = 'SevenIsland_TanobyRuins_%sChamber' % n; chamber(n); unown(n)
        ball = {'Monean': (20, 3, 'STAR_PIECE'), 'Scufib': (7, 9, 'LIGHT_CLAY'), 'Rixy': (15, 9, 'PP_MAX')}.get(n)
        put(M, signs=[sign(x, 7, M + '_EventScript_Wall', 'NORTH') for x in range(CHAMBERS[n], CHAMBERS[n] + 3)],
            objects=([dict(graphics_id='OBJ_EVENT_GFX_ITEM_BALL', x=ball[0], y=ball[1], elevation=3, movement_type='MOVEMENT_TYPE_NONE', movement_range_x=0, movement_range_y=0, trainer_type='TRAINER_TYPE_NONE', trainer_sight_or_berry_tree_id='ITEM_' + ball[2], script='Common_EventScript_FindItem', flag='FLAG_ITEM_SEVII_TANOBY_' + ball[2])] if ball else [])
            + ([obj('CRAG', 13, 8, M + '_EventScript_Crag', 'FACE_LEFT', 'FLAG_TEMP_11', 'LOCALID_VIAPOIS_CRAG')] if n == 'Viapois' else []))
