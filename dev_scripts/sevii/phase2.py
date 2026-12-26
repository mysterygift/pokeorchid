"""S2, One and Two Island: the two Gyms' maps, their people and Trainers, and the quests' people on the old maps. Scripts are written by hand.

Run after switchboard.py, mirror_hall.py, league_sprites.py install and things.py. It can run again: it replaces what it put in.
usage: .venv/bin/python -B dev_scripts/sevii/phase2.py
"""
import json
import kit as K
from kit import obj, warp, sign, step

for n in ('celio', 'lostelle'): K.front_pic(n)
K.gfx('lostelle', 'Two Island Gym Leader (dev_scripts/sevii/league_sprites.py)')
K.gfx('janine', 'Three Island Gym Leader (dev_scripts/sevii/league_sprites.py)')
K.gfx('grand_table_counter', "Tycoon Lee's counters, one in every Gym (dev_scripts/sevii/things.py)", folder='misc', still=True)

LEADER = 'Class: Leader\nPic: {pic}\nGender: {g}\nMusic: {m}\nItems: Full Restore / Full Restore\nDouble Battle: No\nAI: Basic Trainer / Smart Trainer / Ace Pokemon\n'
PLAIN = 'Name: {name}\nClass: {cls}\nPic: {pic}\nGender: {g}\nMusic: {m}\nDouble Battle: No\nAI: Basic Trainer\n'


def mon(name, lv, moves, ability=None, item=None, iv=24):
    return '\n%s%s\nLevel: %d\n' % (name, ' @ ' + item if item else '', lv) + ('Ability: %s\n' % ability if ability else '') + 'IVs: ' + ' / '.join('%d %s' % (iv, s) for s in ('HP', 'Atk', 'Def', 'SpA', 'SpD', 'Spe')) + '\n' + ''.join('- %s\n' % m for m in moves.split(', '))


def leader(const, name, pic, g, mons, note): K.trainer(const, note, 'Name: %s\n' % name + LEADER.format(pic=pic, g=g, m=g) + ''.join(mon(*m, iv=31) for m in mons))


def trainer(const, name, cls, pic, g, music, mons, note): K.trainer(const, note, PLAIN.format(name=name, cls=cls, pic=pic, g=g, m=music) + ''.join(mon(*m, iv=18) for m in mons))


def put(m, objects=(), warps=(), signs=(), steps=(), drop=()):
    """adds to an old map, replacing what has the same script, or the same warp square"""
    f = f'data/maps/{m}/map.json'; d = json.loads(K.rd(f))
    for key, new, same in (('object_events', objects, lambda a, b: a['script'] == b['script'] and a['x'] == b['x'] and a['y'] == b['y'] or a.get('local_id') and a.get('local_id') == b.get('local_id')), ('warp_events', warps, lambda a, b: (a['x'], a['y']) == (b['x'], b['y'])),
                           ('bg_events', signs, lambda a, b: (a['x'], a['y']) == (b['x'], b['y'])), ('coord_events', steps, lambda a, b: (a['x'], a['y'], a['script']) == (b['x'], b['y'], b['script']))):
        if key == 'object_events': d[key] = [o for o in d[key] if o['script'] not in drop]
        for n in new:
            i = next((i for i, o in enumerate(d[key] or []) if same(o, n)), None)
            if i is None: d[key] = (d[key] or []) + [n]
            else: d[key][i] = n
    K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n'); return d


if __name__ == '__main__':
    # ---- One Island
    leader('LEADER_CELIO', 'Celio', 'Celio', 'Male', [('Klinklang', 60, 'Gear Grind, Wild Charge, Shift Gear, Return', 'Clear Body'), ('Forretress', 61, 'Gyro Ball, Earthquake, Stealth Rock, Explosion', 'Sturdy', 'Leftovers'),
        ('Skarmory', 61, 'Steel Wing, Drill Peck, Spikes, Roost', 'Sturdy'), ('Bronzong', 62, 'Psychic, Flash Cannon, Earthquake, Hypnosis', 'Levitate'), ('Magnezone', 63, 'Thunderbolt, Flash Cannon, Tri Attack, Signal Beam', 'Sturdy', 'Magnet')], 'Sevii: One Island Gym')
    trainer('DIRK', 'Dirk', 'Guitarist', 'Guitarist', 'Male', 'Intense', [('Metang', 58, 'Meteor Mash, Zen Headbutt, Hammer Arm, Bullet Punch'), ('Exploud', 59, 'Hyper Voice, Crunch, Fire Punch, Screech')], 'Sevii: One Island Gym')
    trainer('ORRIN', 'Orrin', 'Hiker', 'Hiker', 'Male', 'Hiker', [('Steelix', 58, 'Iron Tail, Earthquake, Crunch, Sandstorm'), ('Aggron', 59, 'Iron Head, Rock Slide, Take Down, Protect')], 'Sevii: One Island Gym')
    trainer('WES', 'Wes', 'Port Worker', 'Port Worker', 'Male', 'Male', [('Excadrill', 58, 'Drill Run, Iron Head, Rock Slide, Swords Dance'), ('Ferrothorn', 59, 'Power Whip, Gyro Ball, Leech Seed, Protect')], 'Sevii: One Island Gym')
    G = 'OneIsland_Gym_EventScript_'
    K.new_map('OneIsland_Gym', 'ONE_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=[
        obj('CELIO', 15, 3, G + 'Celio', flag='FLAG_TEMP_11', id='LOCALID_ONE_ISLAND_GYM_CELIO'), obj('GRAND_TABLE_COUNTER', 17, 3, G + 'Counter', 'NONE', 'FLAG_SEVII_ARC_FINISHED'),
        obj('GYM_GUY', 13, 31, G + 'Guide'), obj('MAN_5', 4, 17, G + 'Dirk', 'FACE_UP', trainer='NORMAL', sight=2),
        obj('HIKER', 14, 17, G + 'Orrin', 'FACE_UP', trainer='NORMAL', sight=2), obj('PORT_WORKER', 24, 17, G + 'Wes', 'FACE_UP', trainer='NORMAL', sight=2)],
        warps=[warp(14, 32, 'MAP_ONE_ISLAND', 4), warp(15, 32, 'MAP_ONE_ISLAND', 4)],
        steps=[step(x, y, 'VAR_TEMP_0', 0, G + 'Pad') for x, y in ((14, 27), (2, 14), (6, 14), (12, 14), (22, 14), (16, 14), (26, 14), (14, 9))],
        signs=[sign(10 + i, 24, G + 'Socket', 'NORTH') for i in range(8)] + [sign(12, 31, G + 'Statue'), sign(16, 31, G + 'Statue')])
    d = put('OneIsland', warps=[warp(9, 5, 'MAP_ONE_ISLAND_GYM', 0)]); assert len(d['warp_events']) == 5 and d['warp_events'][4]['y'] == 5
    put('OneIsland_PokemonCenter_1F', objects=[obj('CELIO', 17, 6, 'OneIsland_PokemonCenter_1F_EventScript_Celio', 'FACE_UP', 'FLAG_SEVII_HIDE_CELIO_CENTER', 'LOCALID_ONE_ISLAND_CELIO')])
    E = 'OneIsland_KindleRoad_EmberSpa_EventScript_'
    put('OneIsland_KindleRoad_EmberSpa', objects=[obj('LINK_RECEPTIONIST', 14, 8, E + 'Attendant', id='LOCALID_EMBER_SPA_ATTENDANT'), obj('GRAND_TABLE_COUNTER', 12, 8, E + 'Counter', 'NONE', 'FLAG_SEVII_ARC_FINISHED')])
    # ---- Two Island
    leader('LEADER_LOSTELLE', 'Lostelle', 'Lostelle', 'Female', [('Mr. Mime', 61, 'Psychic, Dazzling Gleam, Light Screen, Reflect', 'Filter'), ('Slowbro', 62, 'Psychic, Surf, Slack Off, Calm Mind', 'Own Tempo', 'Leftovers'),
        ('Espeon', 62, 'Psychic, Shadow Ball, Dazzling Gleam, Morning Sun', 'Synchronize'), ('Gardevoir', 63, 'Psychic, Moonblast, Thunderbolt, Will-O-Wisp', 'Trace'), ('Hypno', 64, 'Hypnosis, Dream Eater, Psychic, Focus Blast', 'Insomnia', 'Twisted Spoon')], 'Sevii: Two Island Gym')
    trainer('ELIO', 'Elio', 'Psychic', 'Psychic M', 'Male', 'Intense', [('Wobbuffet', 58, 'Counter, Mirror Coat, Safeguard, Destiny Bond'), ('Alakazam', 60, 'Psychic, Shadow Ball, Reflect, Recover')], 'Sevii: Two Island Gym')
    trainer('MARLA', 'Marla', 'Beauty', 'Beauty', 'Female', 'Female', [('Jynx', 59, 'Ice Beam, Psychic, Lovely Kiss, Dream Eater'), ('Grumpig', 60, 'Psychic, Power Gem, Confuse Ray, Magic Coat')], 'Sevii: Two Island Gym')
    trainer('ISOLDE', 'Isolde', 'Hex Maniac', 'Hex Maniac', 'Female', 'Suspicious', [('Claydol', 60, 'Psychic, Earth Power, Cosmic Power, Ancient Power'), ('Musharna', 61, 'Psychic, Moonlight, Hypnosis, Dream Eater')], 'Sevii: Two Island Gym')
    G = 'TwoIsland_Gym_EventScript_'; rooms = ((24, 25), (14, 15))
    K.new_map('TwoIsland_Gym', 'TWO_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=[
        obj('VAR_0', 6, 24, '0', 'COPY_PLAYER_MIRROR', 'FLAG_TEMP_11', 'LOCALID_MIRROR_REFLECTION'), obj('LOSTELLE', 5, 3, G + 'Lostelle', id='LOCALID_TWO_ISLAND_GYM_LOSTELLE'), obj('GRAND_TABLE_COUNTER', 8, 2, G + 'Counter', 'NONE', 'FLAG_SEVII_ARC_FINISHED'),
        obj('GYM_GUY', 7, 29, G + 'Guide'), obj('PSYCHIC_M', 2, 25, G + 'Elio', 'FACE_RIGHT', trainer='NORMAL', sight=2), obj('BEAUTY', 2, 15, G + 'Marla', 'FACE_RIGHT', trainer='NORMAL', sight=2), obj('HEX_MANIAC', 8, 5, G + 'Isolde', 'FACE_LEFT', trainer='NORMAL', sight=4)],
        warps=[warp(5, 30, 'MAP_TWO_ISLAND', 4), warp(6, 30, 'MAP_TWO_ISLAND', 4)],
        steps=[step(x, b, 'TRIGGER_RUN_IMMEDIATELY', 0, G + 'Enter') for b, _ in rooms for x in range(1, 5)] + [step(x, l, 'TRIGGER_RUN_IMMEDIATELY', 0, G + 'Leave') for _, l in rooms for x in range(1, 5)] + [step(4, y, 'TRIGGER_RUN_IMMEDIATELY', 0, G + 'Leave') for y in (17, 7)] + [step(2, 18, 'VAR_TEMP_0', 0, G + 'Pad'), step(2, 10, 'VAR_TEMP_0', 0, G + 'Pad')],
        signs=[sign(2, 29, G + 'Statue'), sign(8, 29, G + 'Statue')])
    t = K.rd('data/maps/TwoIsland/map.json'); K.wr('data/maps/TwoIsland/map.json', t.replace('"x": 40,\n      "y": 10,', '"x": 38,\n      "y": 10,'))
    d = put('TwoIsland', warps=[warp(45, 9, 'MAP_TWO_ISLAND_GYM', 0)]); assert len(d['warp_events']) == 5
    put('TwoIsland_JoyfulGameCorner', objects=[obj('GENTLEMAN', 19, 9, 'TwoIsland_JoyfulGameCorner_EventScript_GrandTableMan', 'FACE_RIGHT', 'FLAG_TEMP_11', 'LOCALID_JOYFUL_GRAND_TABLE')])
    E = 'ThreeIsland_BerryForest_EventScript_'
    put('ThreeIsland_BerryForest', drop=[E + 'Lostelle'], objects=[obj('LOSTELLE', 4, 8, E + 'Scene', 'FACE_UP', 'FLAG_TEMP_11', 'LOCALID_BERRY_FOREST_LOSTELLE'), obj('LITTLE_BOY', 4, 6, E + 'Scene', 'FACE_UP', 'FLAG_TEMP_11', 'LOCALID_BERRY_FOREST_BOY'),
        obj('SPECIES(HYPNO)', 6, 6, E + 'Scene', 'FACE_LEFT', 'FLAG_TEMP_11', 'LOCALID_BERRY_FOREST_HYPNO'), obj('JANINE', 7, 8, E + 'Scene', 'FACE_LEFT', 'FLAG_TEMP_11', 'LOCALID_BERRY_FOREST_JANINE')],
        steps=[step(x, 10, 'VAR_SEVII_TWO', 1, E + 'Scene') for x in (3, 4, 5)])
