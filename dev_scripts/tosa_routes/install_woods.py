"""Puts woods.py's five shut woods into the Reserve: map squares (every North Reserve layout alike), the things in their gates, a Ranger by
each, an item at the far end, and a table of wild Pokémon of their own (the header after the map's, src/research.c sCorners).
usage: install_woods.py [--write]      once only"""
from woods import *
import re, tslib
WRITE = '--write' in sys.argv; P = lambda *a: os.path.join(ROOT, *a); rd = lambda p: open(P(p)).read(); OUT = {}
SCR = {'CUTTABLE_TREE': 'EventScript_CutTree', 'BREAKABLE_ROCK': 'EventScript_RockSmash', 'PUSHABLE_BOULDER': 'EventScript_StrengthBoulder'}
# module name: the Ranger (sprite, near, facing, words), the item at the far end, wild Pokémon (species, low, high)
INFO = {
 'Cut': ('SouthTosaReserve2', 'ReserveWood2', ('POKEMON_RANGER_F', (59, 18), 'DOWN', "We let these trees close up so the shy ones get some peace. If the Rangers have signed for your Cut, you're welcome in."), 'PP_UP', (81, 7),
   [('SHROOMISH', 16, 19), ('PARAS', 16, 19), ('SLAKOTH', 16, 19), ('DEERLING', 16, 19), ('NYMBLE', 16, 19), ('PHANTUMP', 17, 20), ('VENIPEDE', 17, 20), ('KECLEON', 18, 21)]),
 'Rock Smash': ('NorthTosaReserve', 'ReserveWood', ('POKEMON_RANGER_M', (22, 67), 'LEFT', "A rockfall shut that wood off years ago. Everything in there's got quite used to not being bothered."), 'RARE_CANDY', (29, 87), None),
 'Strength': ('SouthTosaReserve3', 'ReserveWood3', ('POKEMON_RANGER_M', (32, 52), 'DOWN', "We rolled those boulders across to keep the poachers out. It takes a strong Pokémon to shift them."), 'SCOPE_LENS', (52, 73),
   [('VIGOROTH', 28, 31), ('TANGELA', 28, 31), ('SHIINOTIC', 28, 31), ('LEAVANNY', 28, 31), ('PINSIR', 29, 32), ('HERACROSS', 29, 32), ('CHERRIM', 28, 31), ('CHANSEY', 30, 33)]),
 'Surf': ('EastTosaReserve3', 'ReserveWoodEast3', ('POKEMON_RANGER_F', (88, 24), 'LEFT', "That pond runs back a long way, right under the trees. I've heard things calling from the far side."), 'ABILITY_CAPSULE', (36, 39),
   [('TROPIUS', 32, 35), ('AUDINO', 32, 35), ('TREVENANT', 32, 35), ('SCOLIPEDE', 32, 35), ('SAWSBUCK', 32, 35), ('GOGOAT', 32, 35), ('DRAMPA', 33, 36), ('SNORLAX', 34, 36)]),
 'Cut in the East': ('EastTosaReserve', 'ReserveWoodEast', ('POKEMON_RANGER_M', (66, 29), 'DOWN', "The savannah lot out here love the sun. The ones in that wood really don't."), 'WIDE_LENS', (64, 8),
   [('EXEGGCUTE', 30, 33), ('PARASECT', 30, 33), ('SCYTHER', 30, 33), ('WHIRLIPEDE', 30, 33), ('VIGOROTH', 30, 33), ('LUXIO', 30, 33), ('ABSOL', 31, 34), ('KANGASKHAN', 31, 34)])}
L = json.loads(rd('data/layouts/layouts.json'))['layouts']; W_ = json.loads(rd('src/data/wild_encounters.json')); en = W_['wild_encounter_groups'][0]['encounters']; flags = rd('include/constants/flags.h'); BAD = []; boxes = []
sp = rd('include/constants/species.h')
for name, f, start, deep in ALL:
    m = report(name, f(), start, deep); N, tab, (gfx, near, face, words), item, far, mons = INFO[name]; assert N == m.n; J = json.loads(rd('data/maps/%s/map.json' % N)); ch = m.changed(); wet = set(m.wet); bs = m.body
    lays = [l for l in L if l and (l['id'] == J['layout'] or N == 'NorthTosaReserve' and l['id'].startswith('LAYOUT_NORTH_TOSA_RESERVE'))]
    for l in lays:
        w = tslib.read_bin(l['blockdata_filepath'], m.W); odd = [q for q in ch if (w[q[1]][q[0]] & 1023) != m.was[q[1]][q[0]]]
        if odd: BAD.append((l['id'], 'differs here', odd[:5]))
        for x, y in ch: w[y][x] = m.g[y][x] | ((1 << 12) if (x, y) in wet else (1 << 10 | 3 << 12) if m.solid[y][x] else 3 << 12)
        OUT[l['blockdata_filepath']] = w
    print('  ', [l['id'] for l in lays], len(ch), 'squares')
    seen = m.walk(start)[0]; ppl = {(o['x'], o['y']) for o in J['object_events']}
    for q in ppl:
        if q in set(ch) and m.solid[q[1]][q[0]]: BAD.append((N, 'somebody stands in a tree', q))
    def spot(p, inside):
        c = [q for q in seen if (q in bs) == inside and q not in ppl and q not in wet and m.g[q[1]][q[0]] in (G, TALL, FLOW, 0x1D9, 0x121) and all((q[0] + i, q[1] + j) in seen for i in (-1, 0, 1) for j in (-1, 0, 1)) or inside and q in bs and q not in ppl and q not in wet and m.g[q[1]][q[0]] == G]
        q = min(c, key=lambda q: abs(q[0] - p[0]) + abs(q[1] - p[1])); ppl.add(q); return q
    ev = lambda g, x, y, mv, s, fl='0', v='0': J['object_events'].append({'graphics_id': 'OBJ_EVENT_GFX_' + g, 'x': x, 'y': y, 'elevation': 3, 'movement_type': 'MOVEMENT_TYPE_' + mv, 'movement_range_x': 0, 'movement_range_y': 0, 'trainer_type': 'TRAINER_TYPE_NONE', 'trainer_sight_or_berry_tree_id': v, 'script': s, 'flag': fl})
    n = 0
    for kind, qs in m.gates:
        for x, y in qs: ev(kind, x, y, 'NONE', SCR[kind], '0' if 'BOULDER' in kind else 'FLAG_TEMP_%X' % (0x18 + n)); n += 1
    x, y = spot(near, False); ev(gfx, x, y, 'FACE_' + face, N + '_EventScript_WoodRanger'); print('   Ranger', (x, y), end=' ')
    fl = 'FLAG_ITEM_%s_%s' % (re.sub(r'(?<=[a-z])(?=[A-Z])', '_', N).upper(), item); q = re.findall(r'^#define ((?:FLAG_ITEM_|FLAG_HIDE_)\w+)\s+(0x\w+)\s+// FREE.*$', flags, re.M)[0]
    flags = re.sub(r'^#define %s\s.*$' % q[0], '#define %-59s %s // Orchid: item ball (was %s)' % (fl, q[1], q[0]), flags, flags=re.M)
    x, y = spot(far, True); ev('ITEM_BALL', x, y, 'NONE', 'Common_EventScript_FindItem', fl, 'ITEM_' + item); print('item', (x, y), item)
    s = rd('data/maps/%s/scripts.pory' % N).replace(' Placeholder map."', '"').rstrip('\n') + '\n\n// The shut wood (dev_scripts/tosa_routes/woods.py)\nscript %s_EventScript_WoodRanger {\n    msgbox(format("%s"), MSGBOX_NPC)\n}\n' % (N, words)
    OUT['data/maps/%s/scripts.pory' % N] = s; OUT['data/maps/%s/map.json' % N] = json.dumps(J, indent=2, ensure_ascii=False) + '\n'
    xs, ys = [q[0] for q in bs], [q[1] for q in bs]; boxes.append((J['id'], min(xs), min(ys), max(xs), max(ys)))
    if mons:
        for a, _, _ in mons:
            if not re.search(r'\bSPECIES_%s\b' % a, sp): BAD.append(('no such Pokémon', a))
        same = [i for i, e in enumerate(en) if e['map'] == J['id']]; base = en[same[0]]; pick = [0, 1, 2, 3, 4, 5, 0, 1, 6, 7, 6, 7]
        e = {'map': J['id'], 'base_label': 'g' + tab, 'land_mons': {'encounter_rate': 20, 'mons': [{'min_level': mons[i][1], 'max_level': mons[i][2], 'species': 'SPECIES_' + mons[i][0]} for i in pick]}}
        for k in ('water_mons', 'fishing_mons'):
            if k in base: e[k] = base[k]
        if same != list(range(same[0], same[-1] + 1)) or len(same) > 2: BAD.append(('headers', N, same))
        en.insert(same[-1] + 1, e)
OUT['src/data/wild_encounters.json'] = json.dumps(W_, indent=2, ensure_ascii=False) + '\n'; OUT['include/constants/flags.h'] = flags
r = rd('src/research.c'); a = '    { MAP_SOUTHTOSARESERVE, 32, 39, 45, 47 },\n'; assert r.count(a) == 1
OUT['src/research.c'] = r.replace(a, a + '    // the shut woods behind a field move (dev_scripts/tosa_routes/woods.py); North Reserve\'s shares the hollow\'s table\n' + ''.join('    { %s, %d, %d, %d, %d },\n' % b for b in boxes))
print('BAD', BAD, boxes)
if WRITE and not BAD:
    for p, t in OUT.items():
        if isinstance(t, str): open(P(p), 'w').write(t)
        else: tslib.write_bin(p, t)
    print('wrote', len(OUT))
