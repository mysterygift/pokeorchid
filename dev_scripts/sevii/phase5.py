"""S5, Six Island: Lucy's Gym, the Green Path, Outcast Island, Pattern Bush and Altering Cave, and the people in her quest. Scripts are written by hand.

Run after six_routes.py, silk_curtains.py and towns.py SixIsland. It can run again: it replaces what it put in.
usage: .venv/bin/python -B dev_scripts/sevii/phase5.py
"""
import json
import kit as K
from kit import obj, warp, sign, step
from phase2 import mon, put
from phase6 import leader, trainer, move

GYM, GREEN, OUTCAST, BUSH, CAVE, WATER, VALLEY = 'SixIsland_Gym', 'SixIsland_GreenPath', 'SixIsland_OutcastIsland', 'SixIsland_PatternBush', 'SixIsland_AlteringCave', 'SixIsland_WaterPath', 'SixIsland_RuinValley'
LIGHTS = (12, 14, 'VOLBEAT'), (20, 11, 'ILLUMISE'), (28, 16, 'VOLBEAT'), (36, 12, 'ILLUMISE'), (43, 16, 'VOLBEAT'), (50, 12, 'ILLUMISE')   # six to see on the way across...
BEHIND = (56, 24, 'VOLBEAT')                                                                                                              # ...and the one behind Lucy


def ball(x, y, item, flag): return dict(graphics_id='OBJ_EVENT_GFX_ITEM_BALL', x=x, y=y, elevation=3, movement_type='MOVEMENT_TYPE_NONE', movement_range_x=0, movement_range_y=0, trainer_type='TRAINER_TYPE_NONE', trainer_sight_or_berry_tree_id='ITEM_' + item, script='Common_EventScript_FindItem', flag='FLAG_ITEM_SEVII_%s_%s' % (flag, item))


def join(m, to, direction, offset):
    f = f'data/maps/{m}/map.json'; d = json.loads(K.rd(f)); c = dict(map='MAP_' + K.const(to), offset=offset, direction=direction)
    d['connections'] = [x for x in d['connections'] or [] if x['map'] != c['map']] + [c]; K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')


def wild(m, land=None, rate=21, sea=False):
    """wild Pokemon, after the Water Path's. sea: the Water Path's own water and fishing. land: twelve of (species, from, to)"""
    f = 'src/data/wild_encounters.json'; t = K.rd(f); label = 'gSevii_' + m.replace('_', ''); old = t.find(f'"base_label": "{label}"')
    if old >= 0: i = t.rindex('\n        {\n', 0, old) + 1; t = t[:i] + t[t.index('\n        },\n', i) + len('\n        },\n'):]
    e = {'map': 'MAP_' + K.const(m), 'base_label': label}
    if land: assert len(land) == 12; e['land_mons'] = {'encounter_rate': rate, 'mons': [{'min_level': a, 'max_level': b, 'species': 'SPECIES_' + s} for s, a, b in land]}
    i = t.index('"base_label": "gSevii_SixIslandWaterPath"'); a = t.rindex('\n        {\n', 0, i) + 1; b = t.index('\n        },\n', i) + len('\n        },\n')
    if sea: w = json.loads(t[a:b].rstrip().rstrip(',')); e.update(water_mons=w['water_mons'], fishing_mons=w['fishing_mons'])
    t = t[:b] + '        ' + json.dumps(e, indent=2).replace('\n', '\n        ') + ',\n' + t[b:]; json.loads(t); K.wr(f, t)


if __name__ == '__main__':
    # ---- Trainers
    leader('LEADER_LUCY', 'Lucy', 'Pike Queen Lucy', 'Female', [('Shuckle', 67, 'Toxic, Wrap, Rock Slide, Sticky Web', 'Sturdy', 'Leftovers'), ('Heracross', 68, 'Megahorn, Close Combat, Stone Edge, Night Slash', 'Guts', 'Flame Orb'),
        ('Galvantula', 68, 'Thunder, Bug Buzz, Energy Ball, Volt Switch', 'Compound Eyes', 'Focus Sash'), ('Scolipede', 69, 'Megahorn, Poison Jab, Earthquake, Protect', 'Speed Boost'),
        ('Centiskorch', 70, 'Fire Lash, Leech Life, Power Whip, Coil', 'Flash Fire', 'Sitrus Berry')], 'Sevii: Six Island Gym')
    SIX = 'Sevii: Six Island Gym'
    trainer('HOLLIS', 'Hollis', 'Bug Maniac', 'Bug Maniac', 'Male', 'Suspicious', [('Ariados', 64, 'Megahorn, Poison Jab, Sucker Punch, Sticky Web'), ('Leavanny', 65, 'Leaf Blade, X-Scissor, Swords Dance, Protect')], SIX)
    trainer('CICELY', 'Cicely', 'Lady', 'Lady', 'Female', 'Female', [('Masquerain', 65, 'Bug Buzz, Air Slash, Hydro Pump, Stun Spore', 'Intimidate'), ('Frosmoth', 66, 'Ice Beam, Bug Buzz, Giga Drain, Quiver Dance', 'Shield Dust')], SIX)
    trainer('THADDEUS', 'Thaddeus', 'Gentleman', 'Gentleman', 'Male', 'Rich', [('Escavalier', 66, 'Iron Head, Megahorn, Drill Run, Swords Dance', 'Shell Armor'), ('Accelgor', 66, 'Bug Buzz, Focus Blast, Sludge Bomb, Giga Drain', 'Sticky Hold'), ('Vespiquen', 67, 'Attack Order, Defend Order, Power Gem, Acrobatics', 'Pressure')], SIX)
    trainer('UNA_AND_KIT', 'Una & Kit', 'Young Couple', 'Young Couple', 'Male', 'Girl', [('Volbeat', 65, 'Tail Glow, Bug Buzz, Thunderbolt, Helping Hand', 'Prankster'), ('Illumise', 65, 'Encore, Bug Buzz, Wish, Dazzling Gleam', 'Prankster')], SIX)
    f = 'src/data/trainers.party'; t = K.rd(f); i = t.index('=== TRAINER_UNA_AND_KIT ==='); K.wr(f, t[:i] + t[i:].replace('Double Battle: No', 'Double Battle: Yes', 1))
    for const, name, cls, pic, g, music, mons, where in (
            ('MERLE', 'Merle', 'Bug Catcher', 'Bug Catcher', 'Male', 'Male', [('Butterfree', 60, 'Bug Buzz, Psychic, Sleep Powder, Air Slash', 'Compound Eyes'), ('Beedrill', 60, 'Poison Jab, X-Scissor, Drill Run, Protect')], 'Pattern Bush'),
            ('WILF', 'Wilf', 'Bug Catcher', 'Bug Catcher', 'Male', 'Male', [('Dustox', 59, 'Bug Buzz, Sludge Bomb, Psychic, Moonlight'), ('Kricketune', 60, 'X-Scissor, Night Slash, Sing, Aerial Ace'), ('Ledian', 60, 'Bug Buzz, Mach Punch, Roost, Air Slash')], 'Pattern Bush'),
            ('TANSY', 'Tansy', 'Picnicker', 'Picnicker', 'Female', 'Girl', [('Vivillon', 61, 'Hurricane, Bug Buzz, Sleep Powder, Energy Ball', 'Compound Eyes'), ('Parasect', 61, 'Seed Bomb, X-Scissor, Spore, Leech Life', 'Dry Skin')], 'Pattern Bush'),
            ('OSBERT', 'Osbert', 'Bug Maniac', 'Bug Maniac', 'Male', 'Suspicious', [('Pinsir', 62, 'X-Scissor, Superpower, Stone Edge, Vital Throw', 'Mold Breaker'), ('Scizor', 62, 'Bullet Punch, X-Scissor, Night Slash, Swords Dance', 'Technician')], 'Pattern Bush'),
            ('DEWEY', 'Dewey', 'Camper', 'Camper', 'Male', 'Male', [('Yanmega', 61, 'Air Slash, Bug Buzz, Ancient Power, Protect', 'Speed Boost'), ('Sudowoodo', 60, 'Rock Slide, Wood Hammer, Sucker Punch, Low Kick')], 'Pattern Bush'),
            ('CORIN', 'Corin', 'Psychic', 'Psychic M', 'Male', 'Intense', [('Orbeetle', 61, 'Psychic, Bug Buzz, Shadow Ball, Calm Mind'), ('Beheeyem', 61, 'Psychic, Thunderbolt, Energy Ball, Recover')], 'Pattern Bush'),
            ('SELWYN', 'Selwyn', 'Fisherman', 'Fisherman', 'Male', 'Hiker', [('Kingdra', 62, 'Waterfall, Ice Beam, Dragon Pulse, Dragon Dance'), ('Gyarados', 63, 'Waterfall, Crunch, Ice Fang, Dragon Dance', 'Intimidate')], 'Outcast Island'),
            ('CASPIAN', 'Caspian', 'Swimmer M', 'Swimmer M', 'Male', 'Swimmer', [('Qwilfish', 60, 'Poison Jab, Waterfall, Destiny Bond, Crunch'), ('Tentacruel', 61, 'Surf, Sludge Bomb, Ice Beam, Giga Drain')], 'Outcast Island'),
            ('NERYS', 'Nerys', 'Swimmer F', 'Swimmer F', 'Female', 'Swimmer', [('Lanturn', 60, 'Surf, Thunderbolt, Ice Beam, Confuse Ray', 'Volt Absorb'), ('Starmie', 61, 'Surf, Psychic, Thunderbolt, Recover', 'Natural Cure')], 'Outcast Island'),
            ('OSWIN', 'Oswin', 'Psychic', 'Psychic M', 'Male', 'Intense', [('Slowking', 62, 'Surf, Psychic, Slack Off, Ice Beam', 'Regenerator'), ('Claydol', 62, 'Earth Power, Psychic, Ice Beam, Rapid Spin')], 'the Green Path')):
        trainer(const, name, cls, pic, g, music, mons, 'Sevii: ' + where)
    # ---- the Gym: the front hall, the hall you come back to, what's behind a curtain, and Lucy
    G, T = GYM + '_EventScript_', 'SixIsland_Gym_BehindCurtain_EventScript_'; HOME = 'MAP_SIX_ISLAND_GYM'
    yanma = lambda n: obj('SPECIES(YANMA)', 3, 4, G + 'Yanma', 'WALK_IN_PLACE_DOWN', '0', n)                                            # noqa: E731
    doors = lambda: [sign(x, 3, G + 'Curtain%d' % i, 'NORTH') for i, x in enumerate((2, 6, 10), 1)]                                    # noqa: E731
    K.new_map(GYM, 'SIX_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=[yanma('LOCALID_SILK_YANMA'), obj('GYM_GUY', 8, 12, G + 'Guide')],
        warps=[warp(6, 14, 'MAP_SIX_ISLAND', 4), warp(7, 14, 'MAP_SIX_ISLAND', 4)], signs=doors() + [sign(3, 12, G + 'Statue'), sign(9, 12, G + 'Statue')])
    K.new_map(GYM + '_Hall', 'SIX_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=[yanma('LOCALID_SILK_YANMA_HALL')], warps=[warp(5, 10, HOME, 0), warp(6, 10, HOME, 0)], signs=doors())
    K.new_map(GYM + '_BehindCurtain', 'SIX_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=[
        obj('MANIAC', 4, 6, T + 'Hollis', flag='FLAG_TEMP_11', id='LOCALID_SILK_HOLLIS'), obj('LASS', 4, 6, T + 'Cicely', flag='FLAG_TEMP_12', id='LOCALID_SILK_CICELY'), obj('GENTLEMAN', 4, 6, T + 'Thaddeus', flag='FLAG_TEMP_13', id='LOCALID_SILK_THADDEUS'),
        obj('GIRL_3', 3, 6, T + 'Pair', flag='FLAG_TEMP_14', id='LOCALID_SILK_UNA'), obj('BOY_2', 5, 6, T + 'Pair', flag='FLAG_TEMP_14', id='LOCALID_SILK_KIT'),
        obj('SPECIES(BUTTERFREE)', 4, 6, T + 'Butterfree', 'WALK_IN_PLACE_DOWN', 'FLAG_TEMP_15', 'LOCALID_SILK_BUTTERFREE'), obj('OLD_WOMAN', 3, 6, T + 'Tea', flag='FLAG_TEMP_16', id='LOCALID_SILK_TEA')],
        warps=[warp(4, 10, HOME, 0), warp(5, 10, HOME, 0)], steps=[step(4, 3, 'VAR_TEMP_9', 0, T + 'Through')], signs=[sign(4, 3, T + 'Curtain', 'NORTH')])
    K.new_map(GYM + '_Stage', 'SIX_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=[obj('LUCY', 5, 5, GYM + '_Stage_EventScript_Lucy', id='LOCALID_SIX_ISLAND_GYM_LUCY'), obj('GRAND_TABLE_COUNTER', 9, 5, GYM + '_Stage_EventScript_Counter', 'NONE', 'FLAG_SEVII_ARC_FINISHED')],
        warps=[warp(5, 12, HOME, 0), warp(6, 12, HOME, 0)])
    # ---- the town, and Lucy's house
    d = put('SixIsland', warps=[warp(21, 18, HOME, 0)], objects=[obj('WOMAN_4', 18, 19, 'SixIsland_EventScript_Weaver', 'FACE_RIGHT', 'FLAG_TEMP_11'), obj('LUCY', 21, 19, 'SixIsland_EventScript_Lucy', 'FACE_LEFT', 'FLAG_TEMP_12', 'LOCALID_SIX_ISLAND_LUCY')])
    assert len(d['warp_events']) == 5 and d['warp_events'][4]['x'] == 21
    H = WATER + '_House2'; put(H, objects=[obj('LUCY', 4, 4, H + '_EventScript_Lucy', 'FACE_RIGHT', 'FLAG_TEMP_11', 'LOCALID_HOUSE_LUCY'), obj('SPECIES(SHUCKLE)', 2, 4, H + '_EventScript_Shuckle', 'FACE_DOWN', 'FLAG_TEMP_11', 'LOCALID_HOUSE_SHUCKLE')])
    # ---- the routes
    R = dict(group='gMapGroup_SeviiLeague', music='MUS_RG_SEVII_ROUTE', weather='SUNNY', kind='ROUTE', run=True, bike=True, show=True); E = GREEN + '_EventScript_'
    K.new_map(GREEN, 'SIX_GREEN_PATH', **R, connections=[dict(map='MAP_SIX_ISLAND_OUTCAST_ISLAND', offset=0, direction='up'), dict(map='MAP_SIX_ISLAND_WATER_PATH', offset=0, direction='right')],
        objects=[obj('PSYCHIC_M', 12, 8, E + 'Oswin', 'LOOK_AROUND', trainer='NORMAL', sight=2), ball(10, 9, 'ULTRA_BALL', 'GREEN_PATH')],
        warps=[warp(63, 10, 'MAP_SIX_ISLAND_PATTERN_BUSH', 1), warp(64, 10, 'MAP_SIX_ISLAND_PATTERN_BUSH', 1), warp(45, 10, 'MAP_SIX_ISLAND_PATTERN_BUSH', 4), warp(46, 10, 'MAP_SIX_ISLAND_PATTERN_BUSH', 4)],
        signs=[sign(40, 10, E + 'WestSign'), sign(69, 10, E + 'EastSign')])
    E = OUTCAST + '_EventScript_'
    K.new_map(OUTCAST, 'SIX_OUTCAST_ISLAND', **R, connections=[dict(map='MAP_SIX_ISLAND_GREEN_PATH', offset=0, direction='down')],
        objects=[obj('FISHERMAN', 12, 16, E + 'Selwyn', 'FACE_UP', trainer='NORMAL', sight=2), obj('SWIMMER_M', 13, 34, E + 'Caspian', 'LOOK_AROUND', trainer='NORMAL', sight=3, z=1), obj('SWIMMER_F', 14, 61, E + 'Nerys', 'LOOK_AROUND', trainer='NORMAL', sight=3, z=1),
                 ball(11, 16, 'PP_UP', 'OUTCAST_ISLAND'), ball(16, 23, 'STAR_PIECE', 'OUTCAST_ISLAND'), ball(6, 24, 'NET_BALL', 'OUTCAST_ISLAND')],
        warps=[warp(7, 21, 'MAP_SIX_ISLAND_ALTERING_CAVE', 0)])
    E = BUSH + '_EventScript_'; person = lambda gfx, x, y, n, move, sight=3: obj(gfx, x, y, E + n, move, 'FLAG_TEMP_12', trainer='NORMAL', sight=sight)                                                   # noqa: E731
    glow = lambda x, y, s, flag: [obj('SPECIES(%s)' % s, x, y, E + 'Glow', 'WALK_IN_PLACE_DOWN', flag), obj('LIGHT_SPRITE', x, y, '0', 'NONE', flag)]                                                     # noqa: E731
    K.new_map(BUSH, 'PATTERN_BUSH', **{**R, 'music': 'MUS_RG_VIRIDIAN_FOREST', 'weather': 'NONE'}, objects=[obj('LUCY', 22, 5, E + 'Lucy', 'FACE_UP', 'FLAG_TEMP_11', 'LOCALID_PATTERN_BUSH_LUCY'),
        person('BUG_CATCHER', 51, 8, 'Merle', 'LOOK_AROUND'), person('BUG_CATCHER', 12, 13, 'Wilf', 'FACE_LEFT_AND_RIGHT'), person('PICNICKER', 39, 7, 'Tansy', 'FACE_DOWN_AND_LEFT'), person('MANIAC', 33, 14, 'Osbert', 'FACE_DOWN_AND_UP'),
        person('CAMPER', 21, 18, 'Dewey', 'LOOK_AROUND'), person('PSYCHIC_M', 47, 19, 'Corin', 'LOOK_AROUND'), ball(38, 16, 'SILVER_POWDER', 'PATTERN_BUSH')] + [o for l in LIGHTS for o in glow(*l, 'FLAG_TEMP_13')] + glow(*BEHIND, 'FLAG_TEMP_14'),
        warps=[warp(54, 26, 'MAP_SIX_ISLAND_GREEN_PATH', 0), warp(55, 26, 'MAP_SIX_ISLAND_GREEN_PATH', 0), warp(56, 26, 'MAP_SIX_ISLAND_GREEN_PATH', 1), warp(3, 26, 'MAP_SIX_ISLAND_GREEN_PATH', 2), warp(4, 26, 'MAP_SIX_ISLAND_GREEN_PATH', 2), warp(5, 26, 'MAP_SIX_ISLAND_GREEN_PATH', 3)])
    K.new_map(CAVE, 'ALTERING_CAVE_FRLG', music='MUS_RG_MT_MOON', kind='UNDERGROUND', scene='CAVE', run=True, bike=True, show=True, escape=True, objects=[obj('HIKER', 15, 19, CAVE + '_EventScript_Hiker', 'LOOK_AROUND'), ball(30, 11, 'ABILITY_CAPSULE', 'ALTERING_CAVE')],
        warps=[warp(18, 22, 'MAP_SIX_ISLAND_OUTCAST_ISLAND', 0)])
    join(WATER, GREEN, 'left', 0)
    wild(GREEN, sea=True); wild(OUTCAST, sea=True)
    wild(BUSH, [('BUTTERFREE', 56, 59), ('BEEDRILL', 56, 59), ('ARIADOS', 57, 60), ('LEDIAN', 57, 60), ('VOLBEAT', 57, 60), ('ILLUMISE', 57, 60), ('HERACROSS', 58, 61), ('PINSIR', 58, 61), ('HERACROSS', 60, 62), ('PINSIR', 60, 62), ('HERACROSS', 62, 63), ('PINSIR', 62, 63)])
    wild(CAVE, [('GOLBAT', 57, 59), ('GOLBAT', 58, 60), ('AMPHAROS', 58, 60), ('FORRETRESS', 58, 60), ('HOUNDOOM', 58, 60), ('URSARING', 58, 60), ('AMBIPOM', 58, 61), ('STANTLER', 58, 61), ('SHUCKLE', 59, 62), ('SMEARGLE', 59, 62), ('CROBAT', 61, 63), ('SMEARGLE', 61, 63)], rate=7)
    # ---- Ruin Valley by night: the people near the Dotted Hole are gone for the scene, and two others come out of it
    E = VALLEY + '_EventScript_'
    for who in ('Scientist', 'Hector', 'Larry'): move(VALLEY, E + who, flag='FLAG_TEMP_11')
    put(VALLEY, objects=[obj('LUCY', 20, 28, E + 'Watch', 'FACE_RIGHT', 'FLAG_TEMP_12', 'LOCALID_RUIN_VALLEY_LUCY'), obj('SCIENTIST_2', 24, 24, flag='FLAG_TEMP_13', id='LOCALID_RUIN_VALLEY_COAT'), obj('PORT_WORKER', 24, 25, flag='FLAG_TEMP_14', id='LOCALID_RUIN_VALLEY_KEY')])
