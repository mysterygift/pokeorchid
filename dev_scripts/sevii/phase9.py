"""S9, Navel Rock: the Rock's rooms back from git, the ticket, the climb, Lance at the top, his Gym (the Quiet Walk) and the quake.

Run after phase8.py, quiet_walk.py and sleep_bubble.py. It can run again: it replaces what it put in. Scripts are written by hand.
usage: .venv/bin/python -B dev_scripts/sevii/phase9.py
"""
import json, re, struct, subprocess
import kit as K
import dragons as Q
from kit import obj, warp, sign, step
from phase2 import mon, put
from phase6 import leader, trainer
from phase5 import ball

GONE = 'e397b2d3741cea45687ca50f5eabe72fad4efb8e'                     # the commit that took Navel Rock out
ROOMS = ['Entrance', 'B1F', 'Fork'] + ['Up%d' % i for i in range(1, 5)] + ['Top'] + ['Down%02d' % i for i in range(1, 12)] + ['Bottom']
SPECIES = dict(A='DRAGONAIR', B='FLYGON', D='ALTARIA', H='DRAGONAIR', E='FLYGON', F='ALTARIA', G='FLYGON')
SLEEPERS = ('DRATINI', 'BAGON')
WAYS = {Q.U: 'DIR_NORTH', Q.D: 'DIR_SOUTH', Q.L: 'DIR_WEST', Q.R: 'DIR_EAST'}


def git(path): return subprocess.run(['git', 'show', GONE + '^:' + path], capture_output=True, cwd=K.ROOT, check=True).stdout


def flags(rows, first):
    f = 'include/constants/sevii.h'; t = K.rd(f)
    for n, _ in rows: t = re.sub(r'#define %s +\(.*\n' % n, '', t)
    at = t.index('\n', t.index('#define FLAG_ITEM_SEVII_NINE_ISLAND_PP_UP')) + 1
    K.wr(f, t[:at] + ''.join(f'#define {n}'.ljust(35) + f' (SEVII_FLAGS_NINE + 0x{first + i:02X})' + (f' // {c}' if c else '') + '\n' for i, (n, c) in enumerate(rows)) + t[at:])
    t = K.rd(f)
    if 'SEVII_NINE_TICKET' not in t:
        at = t.index('\n', t.index('#define SEVII_SEVEN_DONE')) + 1
        K.wr(f, t[:at] + '#define SEVII_NINE_TICKET           1 // the Rock is open: a ticket, or the keeper\'s word\n#define SEVII_NINE_GYM_OPEN         2 // the measurers have gone from the top, and Lance is in his Gym\n' + t[at:])


def rock():
    """the rooms as Emerald had them, on Nine Island instead of their own islet"""
    lay = {l['id']: l for l in json.loads(git('data/layouts/layouts.json'))['layouts'] if l.get('id', '').startswith('LAYOUT_NAVEL_ROCK')}
    for r in ROOMS:
        d = json.loads(git(f'data/maps/NavelRock_{r}/map.json')); l = lay[d['layout']]; name = l['name'][:-len('_Layout')]
        b = git(l['blockdata_filepath']); bd = git(l['border_filepath']); K.layout(name, list(struct.unpack('<%dH' % (len(b) // 2), b)), l['width'], 'gTileset_General', 'gTileset_NavelRock', list(struct.unpack('<%dH' % (len(bd) // 2), bd)))
        assert K.const(name) == d['layout'][7:], (name, d['layout'])
        ws = [warp(w['x'], w['y'], w['dest_map'], w['dest_warp_id'], w['elevation']) for w in d['warp_events']]
        if r == 'Entrance': ws[1] = warp(10, 26, 'MAP_NINE_ISLAND', 10)
        K.new_map('NavelRock_' + r, 'NAVEL_ROCK', objects=PEOPLE.get(r, []), warps=ws, steps=STEPS.get(r, []), signs=SIGNS.get(r, []), music='MUS_RG_SEVII_CAVE', weather=d['weather'][8:], kind='UNDERGROUND', escape=True, show=r in ('Entrance', 'Top', 'Bottom'), layout=d['layout'])
        if not K.os.path.exists(K.P(f'data/maps/NavelRock_{r}/scripts.pory')): K.wr(f'data/maps/NavelRock_{r}/scripts.pory', f'mapscripts NavelRock_{r}_MapScripts {{}}\n')


E = lambda m: f'NavelRock_{m}_EventScript_'                           # noqa: E731
PEOPLE = {
    'Entrance': [obj('EXECUTIVE', 11, 6, E('Entrance') + 'Guide', 'FACE_DOWN'), obj('TUBER_M', 8, 8, E('Entrance') + 'Boy', 'WANDER_AROUND', rx=2, ry=1), obj('WOMAN_2', 14, 7, E('Entrance') + 'Mother', 'FACE_LEFT')],
    'B1F': [obj('BEAUTY', 12, 6, E('B1F') + 'Lady', 'FACE_LEFT')],
    'Fork': [obj('HIKER', 9, 7, E('Fork') + 'Bram', 'FACE_DOWN', trainer='NORMAL', sight=1), obj('HOLON_RESEARCHER', 17, 7, E('Fork') + 'Varga', 'FACE_UP', trainer='NORMAL', sight=1), ball(23, 16, 'MAX_ELIXIR', 'NAVEL_ROCK')],
    'Top': [obj('LANCE', 12, 11, E('Top') + 'Lance', 'FACE_UP', 'FLAG_SEVII_NINE_LANCE_LEFT', 'LOCALID_NAVEL_TOP_LANCE'), obj('HOLON_RESEARCHER', 12, 13, E('Top') + 'Lance', 'FACE_UP', 'FLAG_SEVII_NINE_LANCE_LEFT', 'LOCALID_NAVEL_TOP_PELL'),
            obj('HOLON_RESEARCHER', 11, 16, E('Top') + 'Lance', 'FACE_UP', 'FLAG_SEVII_NINE_LANCE_LEFT', 'LOCALID_NAVEL_TOP_QUIST'), ball(12, 9, 'SACRED_ASH', 'NAVEL_ROCK')],
    'Bottom': [obj('HIKER', 10, 19, E('Bottom') + 'Climber', 'FACE_RIGHT'), ball(13, 12, 'BIG_NUGGET', 'NAVEL_ROCK')]}
STEPS = {'Top': [step(x, 18, 'VAR_SEVII_NINE', 1, E('Top') + 'Scene') for x in range(10, 15)]}
SIGNS = {'Top': [sign(12, 8, E('Top') + 'Nest', 'NORTH')], 'Bottom': [sign(11, 11, E('Bottom') + 'Nest', 'NORTH')]}


def gym():
    """the hall, its dragons and Lance. The rules' table goes to src/data/sevii_quiet_walk.h"""
    G = 'NineIsland_Gym_EventScript_'; objs, wakers, sleepers = [], [], []
    for top, rows, into, out in Q.ROWS:
        for y, r in enumerate(rows):
            for x, v in enumerate(r):
                if v == 'z':
                    n = len(sleepers); sleepers.append(n); objs.append(obj('SPECIES_X', x + 1, top + y, G + 'Sleeper', 'NONE', id='LOCALID_QUIET_WALK_Z%d' % n)); objs[-1]['graphics_id'] = 'OBJ_EVENT_GFX_SPECIES(%s)' % SLEEPERS[n % 2]
                elif v in Q.WAKERS:
                    wakers.append((v, x + 1, top + y)); objs.append(obj('SPECIES_X', x + 1, top + y, G + 'Sleeper', 'NONE', id='LOCALID_QUIET_WALK_' + v)); objs[-1]['graphics_id'] = 'OBJ_EVENT_GFX_SPECIES(%s)' % SPECIES[v]
    h = ['// Lance\'s Gym, the Quiet Walk: written by dev_scripts/sevii/phase9.py from dragons.py, which proves the way through. Don\'t edit by hand.',
         '#define QUIET_WALK_PERIOD %d' % Q.PERIOD, '', 'struct QuietWalkLook { u8 dir; u8 beats; };',
         'struct QuietWalkDragon { u8 localId; u8 x, y; u8 start; u8 count; u16 species; struct QuietWalkLook looks[2]; };', 'struct QuietWalkStretch { u8 bottom; u8 x; };', '',
         'static const struct QuietWalkDragon sQuietWalkDragons[] =', '{']
    for v, x, y in wakers:
        _, start, seq = Q.WAKERS[v]; h.append('    {LOCALID_QUIET_WALK_%s, %d, %d, %d, %d, SPECIES_%s, {%s}},' % (v, x, y, start, len(seq), SPECIES[v], ', '.join('{%s, %d}' % (WAYS[w], n) for w, n in seq)))
    h += ['};', '', 'static const u8 sQuietWalkSleepers[] = {%s};' % ', '.join('LOCALID_QUIET_WALK_Z%d' % n for n in sleepers), '',
          '// where each stretch puts the player back: its bottom row, below the middle of the stairs they came up', 'static const struct QuietWalkStretch sQuietWalkStretches[] =', '{']
    h += ['    {%d, %d},' % (top + 7, (into[0] + into[1]) // 2 + 1) for top, rows, into, out in Q.ROWS] + ['};', '']
    K.wr('src/data/sevii_quiet_walk.h', '\n'.join(h))
    objs += [obj('LANCE', 7, 5, G + 'Lance', id='LOCALID_NINE_ISLAND_GYM_LANCE'), obj('GRAND_TABLE_COUNTER', 9, 4, G + 'Counter', 'NONE', 'FLAG_SEVII_ARC_FINISHED'), obj('GYM_GUY', 4, 42, G + 'Guide'),
             obj('MAN_3', 12, 27, G + 'Garrick', 'FACE_LEFT', trainer='NORMAL', sight=3), obj('MAN_3', 2, 17, G + 'Wyn', 'FACE_RIGHT', trainer='NORMAL', sight=3)]
    K.new_map('NineIsland_Gym', 'NINE_ISLAND', music='MUS_RG_GYM', scene='GYM', objects=objs, warps=[warp(7, 45, 'MAP_NINE_ISLAND', 11)], signs=[sign(5, 44, G + 'Statue'), sign(9, 44, G + 'Statue')])


if __name__ == '__main__':
    flags([('FLAG_SEVII_NINE_SWEEPER', "the shrine keeper's word: the ticket seller lets the player up for nothing"), ('FLAG_SEVII_NINE_LANCE_LEFT', 'the measurers are beaten, and Lance has flown down to his Gym'),
           ('FLAG_SEVII_CELIO_QUAKE', "Celio has told the player what's gone from the machine"), ('FLAG_ITEM_SEVII_NAVEL_ROCK_MAX_ELIXIR', ''), ('FLAG_ITEM_SEVII_NAVEL_ROCK_SACRED_ASH', ''), ('FLAG_ITEM_SEVII_NAVEL_ROCK_BIG_NUGGET', '')], 6)
    # ---- Trainers
    leader('LEADER_LANCE', 'Lance', 'Elite Four Lance Frlg', 'Male', [('Gyarados', 70, 'Waterfall, Ice Fang, Earthquake, Dragon Dance', 'Intimidate'), ('Charizard', 71, 'Flamethrower, Air Slash, Dragon Pulse, Focus Blast', 'Blaze'),
        ('Aerodactyl', 71, 'Stone Edge, Earthquake, Dual Wingbeat, Ice Fang', 'Unnerve'), ('Salamence', 72, 'Dragon Claw, Fire Fang, Earthquake, Dragon Dance', 'Intimidate', 'Lum Berry'),
        ('Haxorus', 73, 'Outrage, Earthquake, Poison Jab, Swords Dance', 'Mold Breaker', 'Life Orb'), ('Dragonite', 74, 'Extreme Speed, Dragon Claw, Fire Punch, Dragon Dance', 'Multiscale', 'Leftovers')], 'Sevii: Nine Island Gym')
    trainer('GARRICK', 'Garrick', 'Dragon Tamer', 'Dragon Tamer', 'Male', 'Intense', [('Druddigon', 66, 'Dragon Claw, Sucker Punch, Fire Punch, Glare'), ('Kingdra', 67, 'Dragon Pulse, Surf, Ice Beam, Focus Energy')], 'Sevii: Nine Island Gym')
    trainer('WYN', 'Wyn', 'Dragon Tamer', 'Dragon Tamer', 'Male', 'Intense', [('Altaria', 67, 'Dragon Pulse, Moonblast, Cotton Guard, Roost'), ('Flygon', 67, 'Earthquake, Dragon Claw, Crunch, U-turn'), ('Goodra', 68, 'Dragon Pulse, Sludge Bomb, Fire Blast, Rain Dance')], 'Sevii: Nine Island Gym')
    trainer('BRAM', 'Bram', 'Hiker', 'Hiker', 'Male', 'Hiker', [('Golem', 64, 'Rock Slide, Earthquake, Explosion, Rollout'), ('Tyranitar', 65, 'Crunch, Stone Edge, Earthquake, Dragon Dance')], 'Sevii: Navel Rock')
    trainer('VARGA', 'Varga', 'Holon Researcher', 'Holon Researcher', 'Female', 'Holon', [('Magneton', 64, 'Thunderbolt, Flash Cannon, Tri Attack, Thunder Wave'), ('Probopass', 65, 'Power Gem, Flash Cannon, Earth Power, Thunder Wave')], 'Sevii: Navel Rock')
    trainer('PELL', 'Pell', 'Holon Researcher', 'Holon Researcher', 'Male', 'Holon', [('Porygon2', 66, 'Tri Attack, Ice Beam, Thunderbolt, Recover'), ('Magnezone', 67, 'Thunderbolt, Flash Cannon, Volt Switch, Mirror Coat')], 'Sevii: Navel Rock, the top')
    trainer('QUIST', 'Quist', 'Holon Researcher', 'Holon Researcher', 'Male', 'Holon', [('Bronzong', 66, 'Psychic, Gyro Ball, Earthquake, Trick Room'), ('Klefki', 66, 'Flash Cannon, Dazzling Gleam, Thunder Wave, Spikes'), ('Electrode', 67, 'Thunderbolt, Volt Switch, Foul Play, Explosion')], 'Sevii: Navel Rock, the top')
    rock(); gym()
    # ---- Nine Island: the way up the Rock and the Gym's door
    N = 'NineIsland_EventScript_'; d = json.loads(K.rd('data/maps/NineIsland/map.json')); assert len(d['warp_events']) in (10, 12)
    for o in d['object_events']:
        if o['script'] == N + 'TicketSeller': o['local_id'] = 'LOCALID_NINE_TICKET_SELLER'
    d['warp_events'] = d['warp_events'][:10] + [warp(25, 14, 'MAP_NAVEL_ROCK_ENTRANCE', 1), warp(36, 19, 'MAP_NINE_ISLAND_GYM', 0)]
    d['bg_events'] = [b for b in d['bg_events'] if b['script'] != N + 'GymNotice']; K.wr('data/maps/NineIsland/map.json', json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    f = 'data/layouts/NineIsland/map.bin'; b = bytearray(open(K.P(f), 'rb').read()); i = (19 * 52 + 36) * 2; v = struct.unpack_from('<H', b, i)[0] & 0x3FF; struct.pack_into('<H', b, i, v); open(K.P(f), 'wb').write(b)   # the Gym's door: no collision
    f = 'src/sevii_gyms.c'; t = K.rd(f)
    if 'MAP_NINE_ISLAND_GYM,' not in t:
        t = t.replace('extern const u8 SevenIsland_EventScript_GymNotice[];\n', 'extern const u8 SevenIsland_EventScript_GymNotice[];\nextern const u8 NineIsland_EventScript_GymNotice[];\n', 1)
        t = t.replace('    {MAP_SEVEN_ISLAND_GYM_1F, VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN, SevenIsland_EventScript_GymNotice},\n', '    {MAP_SEVEN_ISLAND_GYM_1F, VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN, SevenIsland_EventScript_GymNotice},\n    {MAP_NINE_ISLAND_GYM, VAR_SEVII_NINE, SEVII_NINE_GYM_OPEN, NineIsland_EventScript_GymNotice},\n', 1); K.wr(f, t)
    f = 'data/scripts/debug.inc'; t = K.rd(f)
    if 'Debug_EventScript_SeviiOpenNine' not in t:
        t = t.replace('\tcall_if_lt VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN, Debug_EventScript_SeviiOpenSeven\n', '\tcall_if_lt VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN, Debug_EventScript_SeviiOpenSeven\n\tcall_if_lt VAR_SEVII_NINE, SEVII_NINE_GYM_OPEN, Debug_EventScript_SeviiOpenNine\n', 1)
        t = t.replace('Debug_Text_SeviiOpenGyms:\n', 'Debug_EventScript_SeviiOpenNine::\n\tsetvar VAR_SEVII_NINE, SEVII_NINE_GYM_OPEN\n\tsetflag FLAG_SEVII_NINE_LANCE_LEFT\n\treturn\n\nDebug_Text_SeviiOpenGyms:\n', 1); K.wr(f, t)
    assert 'Debug_EventScript_SeviiOpenNine::' in K.rd(f)
