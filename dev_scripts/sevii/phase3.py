"""S3, Three and Four Island: the two Gyms' maps, their people and Trainers, and the quests' people on the old maps. Scripts are written by hand.

Run after bramble_garden.py, cold_count.py, towns.py (ThreeIsland, FourIsland) and league_sprites.py install. It can run again.
usage: .venv/bin/python -B dev_scripts/sevii/phase3.py
"""
import json
import kit as K
import stoves as Z
from kit import obj, warp, sign, step
from phase2 import leader, trainer, put
from bramble_garden import ROOM, BEDS

K.front_pic('janine')


def swap(m, old, new):
    """moves something on an old map, if it hasn't moved yet"""
    f = f'data/maps/{m}/map.json'; t = K.rd(f); assert old in t or new in t, (m, old); K.wr(f, t.replace(old, new, 1) if old in t else t)


if __name__ == '__main__':
    # ---- Three Island
    leader('LEADER_JANINE', 'Janine', 'Janine', 'Female', [('Ariados', 63, 'Poison Jab, Megahorn, Sucker Punch, Sticky Web', 'Insomnia'), ('Weezing', 64, 'Sludge Bomb, Flamethrower, Will-O-Wisp, Explosion', 'Levitate'),
        ('Venomoth', 64, 'Quiver Dance, Bug Buzz, Sludge Bomb, Sleep Powder', 'Tinted Lens', 'Black Sludge'), ('Muk', 64, 'Gunk Shot, Shadow Sneak, Ice Punch, Minimize', 'Sticky Hold'), ('Crobat', 65, 'Cross Poison, Brave Bird, U-turn, Confuse Ray', 'Inner Focus', 'Sharp Beak')], 'Sevii: Three Island Gym')
    trainer('TILDA', 'Tilda', 'Lass', 'Lass', 'Female', 'Girl', [('Nidoqueen', 61, 'Earth Power, Sludge Bomb, Ice Beam, Crunch'), ('Roserade', 62, 'Petal Dance, Sludge Bomb, Stun Spore, Synthesis')], 'Sevii: Three Island Gym')
    trainer('BARNEY', 'Barney', 'Camper', 'Camper', 'Male', 'Male', [('Arbok', 61, 'Gunk Shot, Crunch, Glare, Earthquake'), ('Nidoking', 62, 'Earth Power, Sludge Bomb, Thunderbolt, Megahorn')], 'Sevii: Three Island Gym')
    trainer('SHONA', 'Shona', 'Picnicker', 'Picnicker', 'Female', 'Girl', [('Victreebel', 61, 'Leaf Blade, Poison Jab, Sleep Powder, Sucker Punch'), ('Vileplume', 62, 'Petal Dance, Sludge Bomb, Moonlight, Stun Spore')], 'Sevii: Three Island Gym')
    trainer('JIRO', 'Jiro', 'Ninja Boy', 'Ninja Boy', 'Male', 'Suspicious', [('Toxicroak', 61, 'Poison Jab, Brick Break, Sucker Punch, Swords Dance'), ('Drapion', 62, 'Cross Poison, Night Slash, Earthquake, Toxic Spikes')], 'Sevii: Three Island Gym')
    trainer('DINO', 'Dino', 'Biker Frlg', 'Biker Frlg', 'Male', 'Intense', [('Weezing', 59, 'Sludge Bomb, Assurance, Smokescreen, Explosion'), ('Houndoom', 60, 'Flamethrower, Crunch, Will-O-Wisp, Beat Up')], 'Sevii: the road on Three Island')
    trainer('DENZ', 'Denz', 'Biker Frlg', 'Biker Frlg', 'Male', 'Intense', [('Muk', 59, 'Gunk Shot, Crunch, Rock Slide, Screech'), ('Revavroom', 60, 'Gunk Shot, Iron Head, High Horsepower, Shift Gear')], 'Sevii: the road on Three Island')
    G = 'ThreeIsland_Gym_EventScript_'; ids = {'P': 'VAR_0', 'B': 'VAR_1', 'W': 'VAR_2', 'Y': 'VAR_3', 'R': 'JANINE'}; who = dict(P='Tilda', B='Barney', W='Shona', Y='Jiro', R='Janine'); folk, beds = [], []
    for b in BEDS:
        y = next(i for i, r in enumerate(ROOM) if b in r); x = ROOM[y].index(b)
        folk.append(obj(ids[b], x + 2, y + 3, G + who[b], id='LOCALID_THREE_ISLAND_GYM_' + who[b].upper())); beds += [sign(x + 1 + i, y + 2, G + 'Bed' + b, 'NORTH') for i in range(3)]
    thorns = [(x + 1, y + 2) for y, r in enumerate(ROOM) for x, c in enumerate(r) if c == '%']
    K.new_map('ThreeIsland_Gym', 'THREE_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=folk + [obj('GYM_GUY', 8, 14, G + 'Guide'), obj('GRAND_TABLE_COUNTER', 2, 14, G + 'Counter', 'NONE', 'FLAG_SEVII_ARC_FINISHED')],
        warps=[warp(x, 16, 'MAP_THREE_ISLAND', 7) for x in (9, 8, 10)], steps=[step(x, y, 'VAR_TEMP_0', 0, G + 'Thorns') for x, y in thorns], signs=beds + [sign(7, 14, G + 'Statue'), sign(11, 14, G + 'Statue')])
    E = 'ThreeIsland_EventScript_'
    put('ThreeIsland', drop=[E + 'Biker', E + 'AntiBiker1', E + 'AntiBiker2'] + [E + 'Biker' + c for c in 'ABCDE'] + [E + 'Disguise', E + 'JanineOnRoad'], warps=[warp(4, 23, 'MAP_THREE_ISLAND_GYM', 0)], objects=[
        obj('MAN_3', 10, 19, E + 'AntiBiker1', 'FACE_DOWN'), obj('MAN_3', 11, 20, E + 'AntiBiker2', 'FACE_LEFT'),
        obj('BIKER', 9, 22, E + 'BikerA', 'FACE_LEFT'), obj('BIKER', 10, 23, E + 'BikerB', 'FACE_LEFT', id='LOCALID_THREE_ISLAND_DINO'), obj('BIKER', 11, 22, E + 'BikerC', 'FACE_LEFT'),
        obj('BIKER', 9, 24, E + 'BikerD', 'FACE_LEFT', id='LOCALID_THREE_ISLAND_DENZ'), obj('BIKER', 11, 24, E + 'BikerE', 'FACE_LEFT'), obj('BIKER', 10, 25, E + 'Disguise', 'FACE_LEFT', 'FLAG_TEMP_11', 'LOCALID_THREE_ISLAND_DISGUISE'),
        obj('JANINE', 10, 25, E + 'JanineOnRoad', 'FACE_LEFT', 'FLAG_TEMP_12', 'LOCALID_THREE_ISLAND_JANINE')])
    for o in ('Biker6',): swap('ThreeIsland', '"graphics_id": "OBJ_EVENT_GFX_CYCLING_TRIATHLETE_M"', '"graphics_id": "OBJ_EVENT_GFX_BIKER"')
    # ---- Four Island
    leader('LEADER_LORELEI', 'Lorelei', 'Elite Four Lorelei Frlg', 'Female', [('Dewgong', 65, 'Ice Beam, Surf, Signal Beam, Rest', 'Thick Fat', 'Chesto Berry'), ('Cloyster', 65, 'Icicle Spear, Rock Blast, Razor Shell, Shell Smash', 'Skill Link'),
        ('Jynx', 66, 'Ice Beam, Psychic, Lovely Kiss, Focus Blast', 'Dry Skin'), ('Weavile', 66, 'Ice Punch, Night Slash, Low Kick, Ice Shard', 'Pressure'), ('Lapras', 67, 'Blizzard, Surf, Thunderbolt, Body Press', 'Water Absorb', 'Never-Melt Ice')], 'Sevii: Four Island Gym')
    trainer('SIGNE', 'Signe', 'Cooltrainer', 'Cooltrainer F', 'Female', 'Cool', [('Mamoswine', 62, 'Earthquake, Icicle Crash, Ice Shard, Rock Slide'), ('Froslass', 63, 'Ice Beam, Shadow Ball, Will-O-Wisp, Destiny Bond')], 'Sevii: Four Island Gym')
    trainer('BRAM', 'Bram', 'Cooltrainer', 'Cooltrainer M', 'Male', 'Cool', [('Walrein', 62, 'Surf, Blizzard, Body Slam, Rest'), ('Abomasnow', 63, 'Wood Hammer, Blizzard, Earthquake, Ice Shard')], 'Sevii: Four Island Gym')
    trainer('MAREN', 'Maren', 'Expert', 'Expert F', 'Female', 'Intense', [('Glalie', 62, 'Ice Beam, Crunch, Protect, Explosion'), ('Glaceon', 63, 'Ice Beam, Shadow Ball, Mirror Coat, Wish')], 'Sevii: Four Island Gym')
    trainer('STIG', 'Stig', 'Port Worker', 'Port Worker', 'Male', 'Male', [('Machamp', 60, 'Cross Chop, Ice Punch, Rock Slide, Bulk Up'), ('Sandslash', 60, 'Earthquake, Rock Slide, Slash, Swords Dance')], 'Sevii: Icefall Cave')
    trainer('BARLOW', 'Barlow', 'Port Worker', 'Port Worker', 'Male', 'Male', [('Magmar', 60, 'Flamethrower, Thunder Punch, Confuse Ray, Smokescreen'), ('Magmortar', 61, 'Flamethrower, Thunderbolt, Focus Blast, Lava Plume')], 'Sevii: Icefall Cave')
    G = 'FourIsland_Gym_EventScript_'; st = Z.parse(Z.ROOM)[1]
    K.new_map('FourIsland_Gym', 'FOUR_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=[
        obj('LORELEI', 10, 4, G + 'Lorelei', id='LOCALID_FOUR_ISLAND_GYM_LORELEI'), obj('GRAND_TABLE_COUNTER', 13, 3, G + 'Counter', 'NONE', 'FLAG_SEVII_ARC_FINISHED'), obj('GYM_GUY', 10, 28, G + 'Guide'),
        obj('WOMAN_5', 11, 14, G + 'Signe', trainer='NORMAL', sight=1), obj('MAN_3', 14, 14, G + 'Bram', trainer='NORMAL', sight=1), obj('EXPERT_F', 13, 21, G + 'Maren', trainer='NORMAL', sight=1)],
        warps=[warp(11, 30, 'MAP_FOUR_ISLAND', 8), warp(12, 30, 'MAP_FOUR_ISLAND', 8)],
        signs=[sign(x + 1, y + 8, G + 'Stove') for x, y in st] + [sign(5, 5, G + 'Stove'), sign(15, 5, G + 'Stove'), sign(14, 27, G + 'Bucket'), sign(9, 29, G + 'Statue'), sign(13, 29, G + 'Statue')])
    E = 'FourIsland_EventScript_'; swap('FourIsland', '"x": 13,\n      "y": 19,', '"x": 15,\n      "y": 21,')
    put('FourIsland', warps=[warp(12, 20, 'MAP_FOUR_ISLAND_GYM', 0)], objects=[obj('LORELEI', 37, 14, E + 'LoreleiByPond', 'FACE_LEFT', 'FLAG_TEMP_11', 'LOCALID_FOUR_ISLAND_LORELEI'), obj('SPECIES(LAPRAS)', 34, 14, E + 'LoreleiByPond', 'FACE_RIGHT', 'FLAG_TEMP_11', 'LOCALID_FOUR_ISLAND_LAPRAS', z=1)])
    E = 'FourIsland_IcefallCave_1F_EventScript_'
    put('FourIsland_IcefallCave_1F', objects=[obj('PORT_WORKER', 3, 7, E + 'Cutters', 'FACE_DOWN', 'FLAG_TEMP_11', 'LOCALID_ICEFALL_BARLOW'), obj('PORT_WORKER', 4, 8, E + 'Cutters', 'FACE_LEFT', 'FLAG_TEMP_11', 'LOCALID_ICEFALL_STIG')])
    E = 'FourIsland_IcefallCave_Back_EventScript_'
    put('FourIsland_IcefallCave_Back', objects=[obj('LORELEI', 11, 15, E + 'Scene', 'FACE_RIGHT', 'FLAG_TEMP_11', 'LOCALID_ICEFALL_LORELEI'), obj('SPECIES(LAPRAS)', 13, 15, E + 'Scene', 'FACE_UP', 'FLAG_TEMP_11', 'LOCALID_ICEFALL_LAPRAS')],
        steps=[step(x, 17, 'VAR_SEVII_FOUR', 2, E + 'Scene') for x in range(9, 15)])
    put('FourIsland_LoreleisHouse', drop=['FourIsland_LoreleisHouse_EventScript_Lorelei'])
    for m, n in (('ThreeIsland', 8), ('FourIsland', 9)): assert len(json.loads(K.rd(f'data/maps/{m}/map.json'))['warp_events']) == n, m
