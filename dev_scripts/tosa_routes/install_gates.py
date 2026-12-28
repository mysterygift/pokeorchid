"""The story's road blocks (docs/orchid/story_plan.md has the table). usage: install_gates.py [--write]     once
Each turns a player back only on the way out into the next part of Tosa, and opens for the Badge named, any later one, or anybody who has already been to the
place beyond. DOOR gates are one person on the only square in front of a door, gone for whoever comes out of it; ROAD gates are a line across a map join."""
import json, os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')); rd = lambda p: open(os.path.join(R, p)).read(); OUT = {}
G = lambda n, *more: ' || '.join(['flag(FLAG_BADGE0%d_GET)' % k for k in range(n, 9)] + ['flag(%s)' % f for f in more])
def load(n): return json.loads(OUT.get('data/maps/%s/map.json' % n) or rd('data/maps/%s/map.json' % n))
def obj(gfx, x, y, face, script, flag='0'):
    return {'graphics_id': 'OBJ_EVENT_GFX_' + gfx, 'x': x, 'y': y, 'elevation': 3, 'movement_type': 'MOVEMENT_TYPE_FACE_' + face, 'movement_range_x': 1, 'movement_range_y': 1, 'trainer_type': 'TRAINER_TYPE_NONE', 'trainer_sight_or_berry_tree_id': '0', 'script': script, 'flag': flag}
def put(n, j): OUT['data/maps/%s/map.json' % n] = json.dumps(j, indent=2, ensure_ascii=False) + '\n'
def script(n, body, on=None):
    p = 'data/maps/%s/scripts.pory' % n; t = OUT.get(p) or rd(p)
    if on:
        e = 'mapscripts %s_MapScripts {}' % n; call = '        call(%s)\n' % on
        if e in t: t = t.replace(e, e[:-1] + '\n    MAP_SCRIPT_ON_TRANSITION {\n' + call + '    }\n}')
        else: a = '    MAP_SCRIPT_ON_TRANSITION {\n'; assert t.count(a) == 1, n; t = t.replace(a, a + call)
    OUT[p] = t.rstrip('\n') + '\n\n// --- Story gate: dev_scripts/tosa_routes/install_gates.py ---\n' + body
DOOR = [  # map, square, way they face, came-in-from-the-far-side test, Badge, person, words
    ('TimahCity_Route302_Gateway', (11, 5), 'LEFT', 'var(VAR_TEMP_7) >= 8', 1, 'HIKER', "Off to Mt. Batok? Hana likes to see every Trainer in her Gym first.\\pCome back with her Badge, and I'll be out of your way."),
    ('FaberTown', (56, 26), 'DOWN', 'var(VAR_TEMP_7) == 56 && var(VAR_TEMP_8) <= 26', 2, 'BLACK_BELT', "Meru's got me minding the tunnel. It's a long way east, and she wants to know you're ready for it.\\pShow me her Badge and I'll move. I don't argue with Meru."),
    ('ChanguCity', (15, 14), 'DOWN', 'var(VAR_TEMP_7) == 15 && var(VAR_TEMP_8) <= 14', 6, 'OFFICE_LADY', "I look after Larry's diary, and it's full. He only sees Trainers who've beaten Marina in Corral City.\\pHe'd rather not see anybody, if I'm honest."),
]
for n, (x, y), face, far, badge, gfx, words in DOOR:
    j = load(n); s = n + '_EventScript_Gate'; j['object_events'].append(obj(gfx, x, y, face, s + 'Person', 'FLAG_TEMP_9')); put(n, j)
    script(n, """script %sPlace {
    getplayerxy(VAR_TEMP_7, VAR_TEMP_8)
    if (%s) {
        setflag(FLAG_TEMP_9)
    } elif (%s) {
        setflag(FLAG_TEMP_9)    // on the way out: nobody is ever shut in
    }
    return
}

script %sPerson {
    msgbox(format("%s"), MSGBOX_NPC)
}
""" % (s, G(badge), far, s, words), s + 'Place')
ROAD = [  # map, line, the way that is stopped, step back, person, Badge, been there, words, words once open
    ('EastTosaReserve3', [(98, y) for y in range(10, 16)], 'EAST', 'walk_left face_right', (98, 13), 'LEFT', 4, 'FLAG_VISITED_MAUVILLE_CITY', 'WORKER_M',
     "Whoa, stop there! The wind's brought a cable down on the Senoko road, and it's live.\\pAnybody Tork has trained knows how to get past one of those. Have you got his Badge? No? Then not today.", "Tork's lot can walk past anything. Senoko City's just ahead."),
    ('Route310', [(x, 2) for x in range(16, 24)], 'SOUTH', 'walk_up face_down', (20, 2), 'UP', 5, 'FLAG_VISITED_LILYCOVE_CITY', 'POKEMON_RANGER_M',
     "Hold on! There are some very big Pokémon on the Juran road this season.\\pWe're only letting Trainers through once they've got five Badges.", "Straight on for Juran City. Keep to the path if you're tired."),
    ('Route305', [(x, 62) for x in range(94, 100)], 'NORTH', 'walk_down face_up', (96, 62), 'DOWN', 4, None, 'POKEMON_RANGER_F',
     "Sorry, not this way! It gets wild from here to Galangal Forest.\\pCome back with four Badges, and I'll wave you through.", "Galangal Forest's at the far end. Don't wander off the path in there!"),
]
for n, line, d, back, (px, py), face, badge, been, gfx, words, open_ in ROAD:
    j = load(n); s = n + '_EventScript_Gate'; c = G(badge, *([been] if been else [])); j['object_events'].append(obj(gfx, px, py, face, s + 'Person'))
    j['coord_events'] = j.get('coord_events', []) + [{'type': 'trigger', 'x': x, 'y': y, 'elevation': 3, 'var': 'VAR_TEMP_7', 'var_value': '1', 'script': s} for x, y in line if (x, y) != (px, py)]; put(n, j)
    script(n, """// VAR_TEMP_7 is 1 while the way %s is shut. Coming back the other way is never stopped
script %sPlace {
    if (%s) {
        setvar(VAR_TEMP_7, 0)
    } else {
        setvar(VAR_TEMP_7, 1)
    }
    return
}

script %s {
    specialvar(VAR_RESULT, GetPlayerFacingDirection)    // VAR_FACING is only set by talking to something
    if (var(VAR_RESULT) != DIR_%s) {
        end
    }
    lockall
    playse(SE_PIN)
    msgbox(format("%s"))
    closemessage
    applymovement(LOCALID_PLAYER, moves(%s))
    waitmovement(0)
    releaseall
    end
}

script %sPerson {
    if (var(VAR_TEMP_7) == 1) {
        msgbox(format("%s"), MSGBOX_NPC)
    } else {
        msgbox(format("%s"), MSGBOX_NPC)
    }
    end
}
""" % (d.lower(), s, c, s, d, words, back, s, words, open_), s + 'Place')
# HM03's giver stood in a gatehouse nobody could get into since Senoko City and the Reserve were joined directly
j = load('SenokoCity'); q = next(o for o in load('SenokoCity_EastTosaReserve3_Gateway')['object_events'] if o['script'].endswith('_Aide')); assert not any(o['script'] == q['script'] for o in j['object_events'])
j['object_events'].append({**q, 'x': 3, 'y': 20, 'movement_type': 'MOVEMENT_TYPE_FACE_LEFT'}); put('SenokoCity', j)
for p in OUT: print(p)
if '_EventScript_GatePlace' in rd('data/maps/FaberTown/scripts.pory'): raise SystemExit('already installed')
if '--write' in sys.argv:
    for p, t in OUT.items(): open(os.path.join(R, p), 'w').write(t)
