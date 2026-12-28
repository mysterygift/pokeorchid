"""Puts the tunnel (tunnel.py) between Faber Town's cave mouth, Route 307's, and the two ways into Mt. Batok's east side.
usage: install_tunnel.py [--write]     once: it refuses when the map is there"""
import json, os, re, shutil, sys
from tunnel import tunnel, ROOT
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts/galangal')); import tslib
P = lambda p: os.path.join(ROOT, p); rd = lambda p: open(P(p)).read(); N, ID = 'MtBatok_Tunnel', 'MAP_MT_BATOK_TUNNEL'; OUT = {}
if os.path.exists(P('data/maps/' + N)): raise SystemExit('already installed')
m = tunnel(); assert not m.err and not m.odd(); W = m.marks['warp']; dump = lambda p, j: OUT.__setitem__(p, json.dumps(j, indent=2, ensure_ascii=False) + '\n')
L = json.loads(rd('data/layouts/layouts.json')); e2 = next(l for l in L['layouts'] if l and l['id'] == 'LAYOUT_MT_BATOK_EAST_2F')
L['layouts'].append({**e2, 'id': 'LAYOUT_MT_BATOK_TUNNEL', 'name': N + '_Layout', 'width': m.W, 'height': m.H, 'border_filepath': 'data/layouts/%s/border.bin' % N, 'blockdata_filepath': 'data/layouts/%s/map.bin' % N}); dump('data/layouts/layouts.json', L)
g = json.loads(rd('data/maps/map_groups.json')); g['gMapGroup_MtBatok'].append(N); dump('data/maps/map_groups.json', g)
load = lambda n: json.loads(rd('data/maps/%s/map.json' % n)); E2 = load('MtBatok_East_2F'); rocks = [o for o in E2['object_events'] if o['script'].endswith('RockPokemon')]; assert len(rocks) == 3
# the four ends
ends = [('FaberTown', 3, 'MAP_MT_BATOK_EAST_2F'), ('Route307', 0, 'MAP_MT_BATOK_EAST_1F'), ('MtBatok_East_2F', 0, 'MAP_FABER_TOWN'), ('MtBatok_East_1F', 0, 'MAP_ROUTE307')]; warps = []
for i, (n, k, was) in enumerate(ends):
    j = load(n); w = j['warp_events'][k]; assert w['dest_map'] == was, (n, w); w.update(dest_map=ID, dest_warp_id=str(i)); dump('data/maps/%s/map.json' % n, j)
    warps.append({'x': W[i][0], 'y': W[i][1], 'elevation': 3 if i < 2 else 0, 'dest_map': j['id'], 'dest_warp_id': str(k)})
def obj(gfx, x, y, move, script, flag='0', tt='TRAINER_TYPE_NONE', sight='0'):
    return {'graphics_id': gfx, 'x': x, 'y': y, 'elevation': 3, 'movement_type': 'MOVEMENT_TYPE_' + move, 'movement_range_x': 1, 'movement_range_y': 1, 'trainer_type': tt, 'trainer_sight_or_berry_tree_id': str(sight), 'script': script, 'flag': flag}
PEOPLE = m.people; TR = [('Benedict', 'HIKER', 'Hiker', 'Hiker', 'Male', 'Hiker', [('Geodude', 19), ('Rolycoly', 19), ('Onix', 20)], 5,
                          "They say it took ten years to cut this tunnel. Give me ten minutes!", "It took you about two.", "The road drops down to the farms on the far side. My knees prefer going that way."),
                         ('Laila', 'PICNICKER', 'Picnicker', 'Picnicker', 'Female', 'Girl', [('Deerling', 19), ('Buneary', 20)], 5,
                          "You're squinting! You've come from Faber Town, haven't you?", "I'm the one squinting now.", "It's all grass and flowers outside. After that, it's Pinestamp Town.")]
ev = [obj('OBJ_EVENT_GFX_HIKER', *PEOPLE['Hiker'][:2], 'FACE_DOWN', N + '_EventScript_Hiker')]; FACE = {'L': 'LEFT', 'R': 'RIGHT', 'D': 'DOWN', 'U': 'UP'}
opp, party = rd('include/constants/opponents.h'), rd('src/data/trainers.party')
sc = """// The road from Faber Town to Route 307. Mt. Batok's east side opens off it through two doorways, and the rock Pokémon sleep in front of
// both until the fifth Badge. They're only there for a player who comes in from outside, so nobody walking out of the mountain is shut in.
mapscripts %s_MapScripts {
    MAP_SCRIPT_ON_TRANSITION {
        setflag(FLAG_TEMP_1)
        getplayerxy(VAR_TEMP_2, VAR_TEMP_3)
        if (!flag(FLAG_BADGE05_GET) && var(VAR_TEMP_3) > %d) {
            clearflag(FLAG_TEMP_1)
        }
    }
}

script %s_EventScript_Hiker {
    if (flag(FLAG_BADGE05_GET)) {
        msgbox(format("Those Gigalith got up and moved over! I've never seen them do that for anybody."), MSGBOX_NPC)
    } else {
        msgbox(format("Keep to the low road and you'll come out on Route 307. Up the steps it's all rock Pokémon, fast asleep."), MSGBOX_NPC)
    }
    end
}
""" % (N, W[2][1] + 8, N)
for name, gfx, cls, pic, sex, music, team, sight, a, b, c in TR:
    x, y, d = PEOPLE[name]; t = 'TRAINER_%s_BATOK_TUNNEL' % name.upper(); q = re.search(r'^#define (TRAINER_\w+)(\s+)(\d+)\s+// FREE.*$', opp, re.M); old = q.group(1)
    opp = opp.replace(q.group(0), '#define %-43s %s  // Mt. Batok, the tunnel (was %s)' % (t, q.group(3), old)); i = party.index('=== %s ===' % old); j = party.index('\n=== ', i) + 1
    party = party[:i] + '=== %s ===\nName: %s\nClass: %s\nPic: %s\nGender: %s\nMusic: %s\nDouble Battle: No\nAI: Basic Trainer\n\n' % (t, name, cls, pic, sex, music) + ''.join('%s\nLevel: %d\nIVs: 8 HP / 8 Atk / 8 Def / 8 SpA / 8 SpD / 8 Spe\n\n' % s for s in team) + party[j:]
    ev.append(obj('OBJ_EVENT_GFX_' + gfx, x, y, 'FACE_' + FACE[d], '%s_EventScript_%s' % (N, name), tt='TRAINER_TYPE_NORMAL', sight=sight)); dx = {'L': -1, 'R': 1}[d]
    assert all(m.land(x + dx * k, y) and not m.solid[y][x + dx * k] for k in range(1, sight + 1)), name
    sc += '\nscript {0}_EventScript_{1} {{\n    trainerbattle_single({2}, {0}_Text_{1}Intro, {0}_Text_{1}Defeat)\n    msgbox(format("{5}"), MSGBOX_AUTOCLOSE)\n    end\n}}\n\ntext {0}_Text_{1}Intro {{\n    format("{3}")\n}}\n\ntext {0}_Text_{1}Defeat {{\n    format("{4}")\n}}\n'.format(N, name, t, a, b, c)
OUT['include/constants/opponents.h'] = opp; OUT['src/data/trainers.party'] = party
for k, (x, y) in enumerate(m.marks['rock']): ev.append({**rocks[k % 3], 'x': x, 'y': y})
dump('data/maps/%s/map.json' % N, {**{k: v for k, v in E2.items() if k not in ('object_events', 'warp_events', 'coord_events', 'bg_events')}, 'id': ID, 'name': N, 'layout': 'LAYOUT_MT_BATOK_TUNNEL', 'object_events': ev, 'warp_events': warps, 'coord_events': [], 'bg_events': []})
OUT['data/maps/%s/scripts.pory' % N] = sc; es = rd('data/event_scripts.s'); a = '\t.include "data/maps/MtBatok_Crevice/scripts.inc"\n'; assert es.count(a) == 1; OUT['data/event_scripts.s'] = es.replace(a, a + a.replace('Crevice', 'Tunnel'))
# wild Pokemon: 3F's, a little further on
w = json.loads(rd('src/data/wild_encounters.json')); add = []
for grp in w['wild_encounter_groups']:
    E = grp.get('encounters', []); i = [k for k, e in enumerate(E) if e.get('map') == 'MAP_MT_BATOK_3F']
    for k in i:
        e = json.loads(json.dumps(E[k])); e['map'] = ID; e['base_label'] = e['base_label'].replace('3F', 'Tunnel')
        for s in ('land_mons', 'water_mons', 'rock_smash_mons', 'fishing_mons'):
            for q in e.get(s, {}).get('mons', []): q['min_level'] += 3; q['max_level'] += 2
        add.append((i[-1] + 1 + len(add), e))
    for at, e in add: E.insert(at, e)
    if add: break
dump('src/data/wild_encounters.json', w); print([(e['base_label'], [(q['species'], q['min_level'], q['max_level']) for q in e['land_mons']['mons']]) for _, e in add])
rows = [[v | (1 << 10 if m.solid[y][x] else 0) | m.el(x, y) << 12 for x, v in enumerate(r)] for y, r in enumerate(m.g)]
print({p: len(t) for p, t in OUT.items()}, warps)
if '--write' in sys.argv:
    for d in ('data/maps/' + N, 'data/layouts/' + N): os.makedirs(P(d))
    shutil.copyfile(P(e2['border_filepath']), P('data/layouts/%s/border.bin' % N)); tslib.write_bin('data/layouts/%s/map.bin' % N, rows)
    for p, t in OUT.items(): open(P(p), 'w').write(t)
    print('written')
