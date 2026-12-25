"""Cassia's table at the Juran City casino (docs/orchid/battle_garden_and_cassia.md). Run again whenever: each step puts its piece in once.

Cassia, the fortune-teller from S13, is the casino's new manager once it reopens: she stands behind the office desk where an unnamed
manager stood. Talk to her and she runs her table: three croupiers and then her, each battle under a Pokémon tarot card that you
pick (src/tarot.c), redrawn every three turns. The rules in battle are src/orchid_battle.c's KIND_TAROT.
- a class of her own, Tarot Queen (frontier brain music), and one for her staff, Croupier
- TRAINER_CASSIA and three croupiers in FREE slots below 600
- the office: Cassia's sprite on the manager, and her croupiers standing by
- FLAG_CASSIA_TABLE_CLEARED, claimed from a FREE flag: her prize the first time round

    .venv/bin/python -B dev_scripts/cassia_table/tarot.py install
    .venv/bin/python -B dev_scripts/cassia_table/install.py
"""
import json, os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'sevii'))
import kit as K     # noqa: E402


def sub(f, a, b, count=1):
    t = K.rd(f)
    if b in t and a not in t: return
    assert t.count(a) == count, (f, a[:80], t.count(a))
    K.wr(f, t.replace(a, b))


def classes():
    sub('include/constants/trainers.h', '    TRAINER_CLASS_ELECTRICIAN,\n\n    TRAINER_CLASS_COUNT,',
        '    TRAINER_CLASS_ELECTRICIAN,\n    TRAINER_CLASS_TAROT_QUEEN, // Orchid: Cassia (dev_scripts/cassia_table/install.py)\n    TRAINER_CLASS_CROUPIER,    // Orchid: her staff\n\n    TRAINER_CLASS_COUNT,')
    sub('src/battle_main.c', '    [TRAINER_CLASS_ELECTRICIAN] =          { _("Electrician"), 10 },\n',
        '    [TRAINER_CLASS_ELECTRICIAN] =          { _("Electrician"), 10 },\n    [TRAINER_CLASS_TAROT_QUEEN] =          { _("Tarot Queen"), 20, BALL_LUXURY },\n    [TRAINER_CLASS_CROUPIER] =             { _("Croupier"), 12, BALL_LUXURY },\n')
    sub('src/pokemon.c', '        case TRAINER_CLASS_HEAD_GARDENER:\n        case TRAINER_CLASS_PYRAMID_KING:',
        '        case TRAINER_CLASS_HEAD_GARDENER:\n        case TRAINER_CLASS_TAROT_QUEEN:\n        case TRAINER_CLASS_PYRAMID_KING:')


def mon(name, level, moves=None, item=None, ability=None):
    s = name + (f' @ {item}' if item else '') + f'\nLevel: {level}\nIVs: 24 HP / 24 Atk / 24 Def / 24 SpA / 24 SpD / 24 Spe\n'
    if ability: s += f'Ability: {ability}\n'
    if moves: s += ''.join(f'- {m}\n' for m in moves)
    return s + '\n'


def head(name, cls, pic, gender):
    return f'Name: {name}\nClass: {cls}\nPic: {pic}\nGender: {gender}\nMusic: {gender}\nDouble Battle: No\nAI: Basic Trainer / Smart Switching\n\n'


TEAMS = {
    'CROUPIER_VINCE': (head('Vince', 'Croupier', 'Gentleman', 'Male'),
                       [mon('Persian', 46, ['Pay Day', 'Fake Out', 'Slash', 'U-turn']), mon('Slowking', 46, ['Psychic', 'Surf', 'Slack Off', 'Trick Room']),
                        mon('Klefki', 47, ['Play Rough', 'Flash Cannon', 'Thunder Wave', 'Swagger'])]),
    'CROUPIER_MAE': (head('Mae', 'Croupier', 'Beauty', 'Female'),
                     [mon('Delcatty', 47, ['Double-Edge', 'Sucker Punch', 'Wild Charge', 'Fake Out']), mon('Wigglytuff', 47, ['Hyper Voice', 'Play Rough', 'Sing', 'Wish']),
                      mon('Swoobat', 48, ['Psychic', 'Air Slash', 'Calm Mind', 'Heat Wave'])]),
    'CROUPIER_IRIS': (head('Iris', 'Croupier', 'Lady', 'Female'),
                      [mon('Grumpig', 48, ['Psychic', 'Power Gem', 'Shadow Ball', 'Rest']), mon('Mr. Mime', 48, ['Psychic', 'Dazzling Gleam', 'Reflect', 'Light Screen']),
                       mon('Gothitelle', 49, ['Psychic', 'Thunderbolt', 'Shadow Ball', 'Calm Mind'])]),
    'CASSIA': (head('Cassia', 'Tarot Queen', 'Cassia', 'Female'),
               [mon('Seviper', 50, ['Poison Jab', 'Crunch', 'Glare', 'Flamethrower']), mon('Mismagius', 50, ['Shadow Ball', 'Dazzling Gleam', 'Mystical Fire', 'Nasty Plot']),
                mon('Xatu', 50, ['Psychic', 'Air Slash', 'Future Sight', 'Roost']), mon('Bronzong', 50, ['Gyro Ball', 'Earthquake', 'Trick Room', 'Hypnosis']),
                mon('Absol', 51, ['Night Slash', 'Psycho Cut', 'Sucker Punch', 'Swords Dance']),
                mon('Togekiss', 52, ['Air Slash', 'Dazzling Gleam', 'Aura Sphere', 'Roost'], item='Sitrus Berry', ability='Serene Grace')]),
}


def trainers():
    for name, (h, mons) in TEAMS.items():
        K.trainer(name, f"Orchid: Cassia's table (dev_scripts/cassia_table/install.py)", h + ''.join(mons))


def flag():
    sub('include/constants/flags.h', '#define FLAG_BIRCH_AIDE_MET                  0x58 // FREE',
        "#define FLAG_CASSIA_TABLE_CLEARED            0x58 // Orchid: Cassia's table cleared once, her prize given (was FLAG_BIRCH_AIDE_MET)")


CROUPIERS = [('LOCALID_JURAN_CASINO_VINCE', 'OBJ_EVENT_GFX_GENTLEMAN', 4, 4, 'MOVEMENT_TYPE_FACE_RIGHT'),
             ('LOCALID_JURAN_CASINO_MAE', 'OBJ_EVENT_GFX_BEAUTY', 10, 4, 'MOVEMENT_TYPE_FACE_LEFT'),
             ('LOCALID_JURAN_CASINO_IRIS', 'OBJ_EVENT_GFX_WOMAN_2', 12, 6, 'MOVEMENT_TYPE_FACE_LEFT')]


def office():
    f = 'data/maps/JuranCasino_Office/map.json'; d = json.loads(K.rd(f))
    for o in d['object_events']:
        if o['graphics_id'] == 'OBJ_EVENT_GFX_WOMAN_5' and o['flag'] == 'FLAG_TEMP_3':
            o['graphics_id'] = 'OBJ_EVENT_GFX_CASSIA'; o['local_id'] = 'LOCALID_JURAN_CASINO_CASSIA'
    have = {o.get('local_id') for o in d['object_events']}
    for lid, gfx, x, y, move in CROUPIERS:
        if lid in have: continue
        d['object_events'].append({'local_id': lid, 'graphics_id': gfx, 'x': x, 'y': y, 'elevation': 3, 'movement_type': move, 'movement_range_x': 0,
                                   'movement_range_y': 0, 'trainer_type': 'TRAINER_TYPE_NONE', 'trainer_sight_or_berry_tree_id': '0',
                                   'script': 'JuranCasino_Office_EventScript_Croupier', 'flag': 'FLAG_TEMP_3'})
    K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    sub('data/maps/JuranCasino_Office/scripts.pory', '''    if (var(VAR_RESULT) >= JURAN_CASINO_REOPENED) {
        msgbox(format("Welcome! I'm the new manager. The hotel belongs to the city now, and so does the casino.\\pI'm told I have you to thank for the desk. If it's all the same, I'd rather not know what's in the bottom drawer."))
        releaseall
        end
    }''', '''    if (var(VAR_RESULT) >= JURAN_CASINO_REOPENED) {
        releaseall
        goto(JuranCasino_EventScript_Cassia) // data/scripts/cassia_table.pory
    }''')


if __name__ == '__main__':
    classes(); trainers(); flag(); office()
