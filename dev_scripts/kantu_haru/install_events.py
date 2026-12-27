"""Haru's battle, the Trainers and the finds for Kantu Falls' islets and Route 304. One-shot: python -B install_events.py --write"""
from lib import *
import re, kantu, route304
WRITE = '--write' in sys.argv
P = lambda *a: os.path.join(ROOT, *a)
FACE = {'N': 'UP', 'S': 'DOWN', 'E': 'RIGHT', 'W': 'LEFT'}
CLS = {'fisherman': ('Fisherman', 'Male', 'Hiker'), 'camper': ('Camper', 'Male', 'Male'), 'picnicker': ('Picnicker', 'Female', 'Girl'), 'bug_catcher': ('Bug Catcher', 'Male', 'Male'),
       'youngster': ('Youngster', 'Male', 'Male'), 'lass': ('Lass', 'Female', 'Girl'), 'hiker': ('Hiker', 'Male', 'Hiker'), 'pokefan_m': ('Pokefan', 'Male', 'Male')}
K, R4 = 'KantuFalls', 'Route304'
TR = [  # map, key, name, sprite, x, y, facing, sight, slot, team, intro, defeat, after
    (K, 'ROSLI', 'Rosli', 'fisherman', 49, 77, 'W', 3, 465, [('Goldeen', 26), ('Poliwhirl', 27)],
     "Shh! You'll scare the fish! …Too late. Battle me instead.", "The big one got away.",
     "The best fishing is where the river comes in. The best view's two bridges up."),
    (K, 'DARREN', 'Darren', 'camper', 50, 68, 'W', 2, 466, [('Lombre', 27), ('Bibarel', 27)],
     "You took the long way round! I like that in a Trainer.", "I should've taken the other bridge.",
     "The left bridge is quicker. The right one's got more Pokémon."),
    (K, 'AISHAH', 'Aishah', 'picnicker', 52, 65, 'W', 2, 467, [('Marill', 27), ('Skiploom', 27)],
     "I found a spot with nobody in it, and now there's you!", "Oh well. It's a good spot for two.",
     "You can hop down that ledge, but you can't hop back up."),
    (K, 'JUN_WEI', 'Jun Wei', 'bug_catcher', 60, 57, 'W', 3, 468, [('Ledian', 29), ('Masquerain', 29)],
     "The trees start here, and so do the Bug Pokémon!", "Squashed!",
     "It only gets thicker from here. By Galangal Forest you can't see the sky."),
    (R4, 'FAIZAL', 'Faizal', 'bug_catcher', 33, 5, 'S', 3, 477, [('Ariados', 31), ('Heracross', 32)],
     "I climbed all the way up here for the tall grass. It's worth it!", "My Bugs want to go home.",
     "Just hop off the ledge to get down. Everybody does."),
    (R4, 'RYAN', 'Ryan', 'camper', 28, 22, 'W', 3, 478, [('Breloom', 31), ('Lombre', 31)],
     "Nobody comes this way! Are you lost, or are you brave?", "Brave, then.",
     "This way comes out right by the forest. You haven't missed anything."),
    (R4, 'BALA', 'Bala', 'hiker', 46, 23, 'W', 3, 479, [('Graveler', 31), ('Boldore', 32)],
     "I came for the mountains, and I've been stuck in these trees for an hour!", "Now I'm lost AND beaten.",
     "Which way's Mt. Batok? …That way? But I've just come from there!"),
    (R4, 'ASHWIN', 'Ashwin', 'youngster', 36, 13, 'S', 3, 480, [('Trumbeak', 31), ('Ambipom', 32)],
     "Last one to the forest's a rotten Exeggcute!", "You're fast AND strong. That's not fair.",
     "The road stops here. After this you've got to follow the worn bits of grass."),
    (R4, 'XIN_YI', 'Xin Yi', 'lass', 50, 16, 'W', 3, 497, [('Dolliv', 32), ('Skiploom', 32)],
     "It's so quiet in here. Shall we make some noise?", "That was loud enough for me.",
     "Follow the trees round, and look for where it goes dark. That's the forest."),
    (R4, 'MR_LIM', 'Mr. Lim', 'pokefan_m', 60, 5, 'W', 4, 498, [('Passimian', 33), ('Tropius', 33)],
     "My Tropius and I come here for a picnic every weekend. Care to join us?", "Well, that's lunch over.",
     "Tropius grows the fruit and I bring the plates. It's a good arrangement."),
]
HARU = ('TRAINER_HARU_KANTU_FALLS', 250, [('Togetic', 31), ('Haunter', 31), ('Quilava', 32), ('Fraxure (M) @ Sitrus Berry', 33)])
FINDS = [(K, 47, 78, 'MYSTIC_WATER'), (K, 48, 64, 'SUPER_POTION'), (K, 58, 59, 'NET_BALL'), (K, 57, 78, 'PEARL_STRING'),
         (R4, 38, 5, 'MIRACLE_SEED'), (R4, 25, 3, 'HYPER_POTION'), (R4, 52, 24, 'REVIVE'), (R4, 64, 4, 'SUPER_REPEL')]
HIDE = [0x321, 0x325, 0x32A, 0x32D, 0x333, 0x334, 0x335, 0x336]
LEVEL_IV = 12

grids = {K: kantu.build(), R4: route304.build()}


def obj(gfx, x, y, move, script, flag='0', tt='TRAINER_TYPE_NONE', sight='0', **k):
    assert not grids[k.pop('m')].solid[y][x], (gfx, x, y)
    return {**k, 'graphics_id': 'OBJ_EVENT_GFX_' + gfx, 'x': x, 'y': y, 'elevation': 3, 'movement_type': 'MOVEMENT_TYPE_' + move, 'movement_range_x': 0, 'movement_range_y': 0,
            'trainer_type': tt, 'trainer_sight_or_berry_tree_id': str(sight), 'script': script, 'flag': flag}


opp = open(P('include/constants/opponents.h')).read(); flags = open(P('include/constants/flags.h')).read(); party = open(P('src/data/trainers.party')).read()


def claim(name, slot, where):
    global opp
    m = re.search(r'^#define (TRAINER_\w+)(\s+)%d\s+// FREE.*$' % slot, opp, re.M); assert m, slot
    opp = opp.replace(m.group(0), '#define %-43s %d  // %s (was %s)' % (name, slot, where, m.group(1))); return m.group(1)


def entry(old, name, shown, cls, pic, gender, music, team, ai='Basic Trainer', iv=LEVEL_IV):
    global party
    i = party.index('=== %s ===' % old); j = party.index('\n=== ', i) + 1; v = ' / '.join('%d %s' % (iv, s) for s in ('HP', 'Atk', 'Def', 'SpA', 'SpD', 'Spe'))
    party = party[:i] + '=== %s ===\nName: %s\nClass: %s\nPic: %s\nGender: %s\nMusic: %s\nDouble Battle: No\nAI: %s\n\n' % (name, shown, cls, pic, gender, music, ai) + \
        ''.join('%s\nLevel: %d\nIVs: %s\n\n' % (s, l, v) for s, l in team) + party[j:]


ev = {K: [], R4: []}; scripts = {K: '', R4: ''}
for m, key, name, gfx, x, y, f, sight, slot, team, intro, defeat, after in TR:
    t = 'TRAINER_%s_%s' % (key, 'KANTU' if m == K else 'ROUTE304'); c, gender, music = CLS[gfx]; k = key.title().replace('_', '')
    entry(claim(t, slot, 'Kantu Falls' if m == K else 'Route 304'), t, name, c, c if gfx != 'pokefan_m' else 'Pokefan M', gender, music, team)
    ev[m].append(obj(gfx.upper(), x, y, 'FACE_' + FACE[f], '%s_EventScript_%s' % (m, k), tt='TRAINER_TYPE_NORMAL', sight=sight, m=m))
    scripts[m] += '\nscript %s_EventScript_%s {\n    trainerbattle_single(%s, %s_Text_%sIntro, %s_Text_%sDefeat)\n    msgbox(format("%s"), MSGBOX_AUTOCLOSE)\n    end\n}\n\ntext %s_Text_%sIntro {\n    format("%s")\n}\n\ntext %s_Text_%sDefeat {\n    format("%s")\n}\n' % (m, k, t, m, k, m, k, after, m, k, intro, m, k, defeat)
entry(claim(HARU[0], HARU[1], 'Kantu Falls'), HARU[0], 'Haru', 'Pkmn Trainer 1', 'Wally', 'Male', 'Male', HARU[2], 'Basic Trainer / Ace Pokemon', 20)
for (m, x, y, item), n in zip(FINDS, HIDE):
    name = 'FLAG_ITEM_%s_%s' % ('KANTU_FALLS' if m == K else 'ROUTE304', item)
    q = re.search(r'^#define (FLAG_\w+)\s+0x%X\s+// FREE.*$' % n, flags, re.M); assert q, hex(n)
    flags = flags.replace(q.group(0), '#define %-59s 0x%X // Orchid: item ball (was %s)' % (name, n, q.group(1)))
    ev[m].append(obj('ITEM_BALL', x, y, 'NONE', 'Common_EventScript_FindItem', name, sight='ITEM_' + item, m=m))
a = '#define FLAG_TEMP_WATER_SITE_HIDE_7'; i = flags.index('\n', flags.index(a)) + 1
flags = flags[:i] + '#define FLAG_TEMP_KANTU_HIDE_HARU_BATTLE        FLAG_TEMP_8 // Orchid: hides Haru on the last islet, except between Tork\'s Badge and the warm river\n' + flags[i:]
ev[K].append(obj('WALLY', *kantu.HARU, 'FACE_UP', 'KantuFalls_EventScript_HaruIslet', 'FLAG_TEMP_KANTU_HIDE_HARU_BATTLE', m=K, local_id='LOCALID_KANTU_FALLS_HARU_ISLET'))

HARU_S = r'''
// --- Haru on the last islet (dev_scripts/kantu_haru): from Tork's Badge until he is beaten, or until the river turns warm ---
// Everybody has to cross one of these squares. VAR_TEMP_A is 1 while Haru is there. The scene and his lines are the owner's (27 Dec 2026)
%s
// only if somebody gets to him without crossing a trigger
script KantuFalls_EventScript_HaruIslet {
    lock
    faceplayer
    msgbox(format("Haru: {PLAYER}! Fancy seeing you here. Aren't the falls magnificent?"))
    release
}

script KantuFalls_EventScript_HaruHarmony {
    msgbox(format("Haru: It's a prime example of people and Pokémon living harmoniously. It can be done!"))
    closemessage
    delay(48)
    return
}

script KantuFalls_EventScript_HaruBattle {
    setvar(VAR_TEMP_A, 0)
    msgbox(format("Haru: I've been training a lot since we last spoke outside Tosa {PLAYER}. I hope you have been too. Show me what you've got!"))
    closemessage
    trainerbattle_no_intro(TRAINER_HARU_KANTU_FALLS, KantuFalls_Text_HaruIsletDefeat)
    msgbox(format("Haru: The bond between you and your Pokémon is something else {PLAYER}. I think you're going to make an incredible trainer."))
    msgbox(format("Haru: That said, remember there's more to life than battle - speak and connect with the people around you, you'll never know how your relationships will bear fruit!"))
    msgbox(format("Haru: I'll see you around {PLAYER}. Hopefully soon."))
    closemessage
    return
}

text KantuFalls_Text_HaruIsletDefeat {
    format("What strength!")
}
'''
# where the player steps -> name, how Haru turns, walks up (ending face to face), comes back after his step left, walks to the north
# bridge (37,61), which way the player turns, and the player's own step first (from the north they move on to the islet, so that he has room)
WAYS = {(41, 61): ('North', 'right', 'walk_up * 2, walk_right', 'walk_right', 'walk_left * 3', 'WEST', ''),
        (41, 63): ('Middle', 'right', 'walk_right', 'walk_right', 'walk_left * 3, walk_up * 2', 'WEST', ''),
        (41, 64): ('South', 'right', 'walk_down, walk_right', 'walk_right', 'walk_left * 3, walk_up * 3', 'WEST', ''),
        (41, 65): ('Bridge', 'down', 'walk_down, walk_right * 2, face_down', 'walk_right, face_down', 'walk_left * 4, walk_up * 3', 'NORTH', ''),
        (37, 61): ('Crossing', 'left', 'walk_up, walk_left, face_up', 'walk_right, face_up', 'walk_left, walk_up', 'SOUTH', 'walk_right')}
HARU_WAY = '''script KantuFalls_EventScript_HaruIslet%s {
    lockall
    applymovement(LOCALID_KANTU_FALLS_HARU_ISLET, moves(face_%s, delay_16, emote_exclamation_mark, delay_16))
    waitmovement(0)
%s    applymovement(LOCALID_KANTU_FALLS_HARU_ISLET, moves(%s))
    waitmovement(0)
    turnobject(LOCALID_PLAYER, DIR_%s)
    msgbox(format("Haru: {PLAYER}! Fancy seeing you here. Aren't the falls magnificent?"))
    closemessage
    applymovement(LOCALID_KANTU_FALLS_HARU_ISLET, moves(face_left, delay_16, walk_left))
    waitmovement(0)
    call(KantuFalls_EventScript_HaruHarmony)
    applymovement(LOCALID_KANTU_FALLS_HARU_ISLET, moves(%s))
    waitmovement(0)
    call(KantuFalls_EventScript_HaruBattle)
    applymovement(LOCALID_KANTU_FALLS_HARU_ISLET, moves(%s, walk_up * 4, walk_left, walk_up * 4))
    waitmovement(0)
    removeobject(LOCALID_KANTU_FALLS_HARU_ISLET)
    releaseall
}

'''
assert {t for t in kantu.TRIGGERS if not grids[K].solid[t[1]][t[0]]} == set(WAYS)
trig = ''.join(HARU_WAY % (n, turn, '    applymovement(LOCALID_PLAYER, moves(%s))
    waitmovement(0)
' % own if own else '', up, face, back, off) for n, turn, up, back, off, face, own in WAYS.values())
scripts[K] += HARU_S % trig

for m in (K, R4):
    f = P('data/maps', m, 'map.json'); j = json.load(open(f)); s = open(P('data/maps', m, 'scripts.pory')).read()
    if m == K:
        j['coord_events'] += [{'type': 'trigger', 'x': x, 'y': y, 'elevation': 3, 'var': 'VAR_TEMP_A', 'var_value': '1', 'script': 'KantuFalls_EventScript_HaruIslet' + w[0]} for (x, y), w in WAYS.items()]
        h = '    MAP_SCRIPT_ON_TRANSITION {\n'; assert h in s
        s = s.replace(h, h + '''        if (flag(FLAG_BADGE04_GET) && !defeated(TRAINER_HARU_KANTU_FALLS) && var(VAR_WATER_PLANT_STATE) < WATER_PLANT_WARM_RIVER) {
            clearflag(FLAG_TEMP_KANTU_HIDE_HARU_BATTLE)
            setvar(VAR_TEMP_A, 1)
        } else {
            setflag(FLAG_TEMP_KANTU_HIDE_HARU_BATTLE)
            setvar(VAR_TEMP_A, 0)
        }
''', 1)
    else:
        for o in j['object_events']: o['x'], o['y'] = 12, 17
        for b in j['bg_events']: b['x'], b['y'] = 5, 13
        for k, w in enumerate(j['warp_events']): w['x'], w['y'] = 75, 14 + k
        s = s.replace('Route 304 Placeholder map.', 'Route 304\\nWest: Kantu Falls\\lEast: Galangal Forest')
    j['object_events'] += ev[m]; assert len(j['object_events']) <= 64
    spots = [(o['x'], o['y']) for o in ev[m]]; assert len(set(spots)) == len(spots)
    if WRITE:
        open(f, 'w').write(json.dumps(j, indent=2, ensure_ascii=False) + '\n'); open(P('data/maps', m, 'scripts.pory'), 'w').write(s.rstrip('\n') + '\n' + scripts[m])
if WRITE:
    for p, t in (('include/constants/opponents.h', opp), ('include/constants/flags.h', flags), ('src/data/trainers.party', party)): open(P(p), 'w').write(t)
print('ok', {m: len(v) for m, v in ev.items()})
