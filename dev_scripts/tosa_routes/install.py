"""Puts one of the routes in this folder into the game: map, people, Trainers, items, wild Pokémon.
usage: install.py <module> [--write]       once each: never again with --write after editing that map in Porymap (it refuses)

A route module has NAME, build() and any of: TS, TR, TALK, BALLS, SIGNS, WILD, IV, HEAD, SCRIPTS, KEEP (old script -> new place), edit(J).
A build may set m.raw {(x, y): word} for squares kept exactly as they were and m.z {(x, y): height}.
"""
from wild import *
import re, importlib, tslib
WRITE = '--write' in sys.argv; mod = importlib.import_module(sys.argv[1]); N = mod.NAME; P = lambda *a: os.path.join(ROOT, *a); OUT = []
FACE = {'N': 'UP', 'S': 'DOWN', 'E': 'RIGHT', 'W': 'LEFT'}; DIR = {'N': (0, -1), 'S': (0, 1), 'E': (1, 0), 'W': (-1, 0)}
get = lambda *n: [getattr(mod, k, d) for k, d in n]
TR, TALK, BALLS, SIGNS, WILD, IV, HEAD, SCRIPTS, KEEP = get(('TR', []), ('TALK', []), ('BALLS', []), ('SIGNS', []), ('WILD', {}), ('IV', 8), ('HEAD', 'mapscripts %s_MapScripts {}\n' % N), ('SCRIPTS', ''), ('KEEP', {}))
CLS = {'fisherman': ('Fisherman', 'Male', 'Hiker'), 'swimmer_m': ('Swimmer M', 'Male', 'Swimmer'), 'swimmer_f': ('Swimmer F', 'Female', 'Swimmer'), 'camper': ('Camper', 'Male', 'Male'), 'picnicker': ('Picnicker', 'Female', 'Girl'), 'bug_catcher': ('Bug Catcher', 'Male', 'Male'), 'youngster': ('Youngster', 'Male', 'Male'),
       'lass': ('Lass', 'Female', 'Girl'), 'hiker': ('Hiker', 'Male', 'Hiker'), 'black_belt': ('Black Belt', 'Male', 'Intense'), 'pokemon_breeder_f': ('Pkmn Breeder', 'Female', 'Female'), 'farmer_f': ('Farmer', 'Female', 'Female'),
       'farmer_m': ('Farmer', 'Male', 'Hiker'), 'beauty': ('Beauty', 'Female', 'Female'), 'woman_2': ('Aroma Lady', 'Female', 'Female'), 'school_kid_f': ('School Kid', 'Female', 'Female'), 'school_kid_m': ('School Kid', 'Male', 'Male'),
       'man_3': ('Cooltrainer', 'Male', 'Cool'), 'woman_5': ('Cooltrainer', 'Female', 'Cool'), 'psychic_m': ('Psychic', 'Male', 'Intense'), 'expert_m': ('Expert', 'Male', 'Intense'), 'expert_f': ('Expert', 'Female', 'Intense'),
       'maniac': ('Pokemaniac', 'Male', 'Suspicious'), 'running_triathlete_m': ('Triathlete', 'Male', 'Swimmer'), 'running_triathlete_f': ('Triathlete', 'Female', 'Swimmer'), 'cycling_triathlete_m': ('Triathlete', 'Male', 'Swimmer'),
       'cycling_triathlete_f': ('Triathlete', 'Female', 'Swimmer'), 'gentleman': ('Gentleman', 'Male', 'Rich'), 'rich_boy': ('Rich Boy', 'Male', 'Rich'), 'dragon_tamer': ('Dragon Tamer', 'Male', 'Cool'), 'ninja_boy': ('Ninja Boy', 'Male', 'Suspicious'),
       'office_lady': ('Office Lady', 'Female', 'Female'), 'reporter_f': ('Office Lady', 'Female', 'Female'), 'road_hog': ('Road Hog', 'Male', 'Intense'), 'rocker_dp': ('Rocker', 'Male', 'Intense'), 'punk': ('Punk', 'Male', 'Suspicious')}
CLS.update(getattr(mod, 'CLS', {}))
PIC = {'pokemon_breeder_f': 'Pokemon Breeder F', 'farmer_f': 'Farmer F', 'farmer_m': 'Farmer M', 'school_kid_f': 'School Kid F', 'school_kid_m': 'School Kid M', 'man_3': 'Cooltrainer M', 'woman_5': 'Cooltrainer F', 'psychic_m': 'Psychic M', 'expert_m': 'Expert M',
       'expert_f': 'Expert F', 'running_triathlete_m': 'Running Triathlete M', 'running_triathlete_f': 'Running Triathlete F', 'cycling_triathlete_m': 'Cycling Triathlete M', 'cycling_triathlete_f': 'Cycling Triathlete F'}
PIC.update(getattr(mod, 'PIC', {}))
rd = lambda p: open(P(p)).read()
def dump(p, j): OUT.append((p, json.dumps(j, indent=2, ensure_ascii=False) + '\n'))
m = mod.build(); J = json.loads(rd('data/maps/%s/map.json' % N)); L = json.loads(rd('data/layouts/layouts.json')); lay = next(l for l in L['layouts'] if l and l['id'] == J['layout'])
raw = getattr(m, 'raw', {}); z = getattr(m, 'z', {})
w = [[raw.get((x, y), v | 1 << 12 if v in WET else v | (1 << 10 if m.solid[y][x] else z.get((x, y), 3) << 12)) for x, v in enumerate(r)] for y, r in enumerate(m.g)]
sol = lambda x, y: w[y][x] >> 10 & 3
if (lay['width'], lay['height']) == (m.W, m.H) and tslib.read_bin(lay['blockdata_filepath'], m.W) == w: raise SystemExit('already installed')
lay['width'], lay['height'], lay['secondary_tileset'] = m.W, m.H, m.ts; dump('data/layouts/layouts.json', L); OUT.append((lay['blockdata_filepath'], w))
if hasattr(mod, 'BORDER'): OUT.append((lay['border_filepath'], mod.BORDER))
opp, flags, party = rd('include/constants/opponents.h'), rd('include/constants/flags.h'), rd('src/data/trainers.party'); old = rd('data/maps/%s/scripts.pory' % N)
if '_%s ' % N.upper() in opp and TR: raise SystemExit('its Trainers are already in')
BAD = []


def obj(gfx, x, y, move, script, flag='0', tt='TRAINER_TYPE_NONE', sight='0', h=None, **k):
    if sol(x, y): BAD.append(('stands in something', gfx, x, y))
    h = w[y][x] >> 12 if h is None else h
    return {**k, 'graphics_id': 'OBJ_EVENT_GFX_' + gfx.upper(), 'x': x, 'y': y, 'elevation': 3 if h in (0, 15) else h, 'movement_type': 'MOVEMENT_TYPE_' + move, 'movement_range_x': 0, 'movement_range_y': 0, 'trainer_type': tt, 'trainer_sight_or_berry_tree_id': str(sight), 'script': script, 'flag': flag}
slots = [int(x) for x in re.findall(r'^#define TRAINER_\w+\s+(\d+)\s+// FREE', opp, re.M)]; F_ = lambda k: re.findall(r'^#define (%s\w+)\s+0x\w+\s+// FREE' % k, flags, re.M); balls = F_('FLAG_ITEM_') + F_('FLAG_HIDE_'); story = [f for f in F_('FLAG_') if f not in balls]
if getattr(mod, 'STORY', 0): balls = story = [f for f in story if 'ITEM_' not in f]                    # the item ball flags have run out
def claim(name):
    global opp
    n = slots.pop(0); q = re.search(r'^#define (TRAINER_\w+)(\s+)%d\s+// FREE.*$' % n, opp, re.M); opp = opp.replace(q.group(0), '#define %-43s %d  // %s (was %s)' % (name, n, re.sub(r'(\d+)', r' \1', N) if 'Route' in N else J['name'], q.group(1))); return q.group(1)
def entry(old, name, shown, cls, pic, gender, music, team):
    global party
    i = party.index('=== %s ===' % old); j = party.index('\n=== ', i) + 1; v = ' / '.join('%d %s' % (IV, s) for s in ('HP', 'Atk', 'Def', 'SpA', 'SpD', 'Spe'))
    party = party[:i] + '=== %s ===\nName: %s\nClass: %s\nPic: %s\nGender: %s\nMusic: %s\nDouble Battle: No\nAI: Basic Trainer\n\n' % (name, shown, cls, pic, gender, music) + ''.join('%s\nLevel: %d\nIVs: %s\n\n' % (s, l, v) for s, l in team) + party[j:]
def claim_flag(name, old, note):
    global flags
    q = re.search(r'^#define %s\s+(0x\w+)\s+// FREE.*$' % old, flags, re.M); flags = flags.replace(q.group(0), '#define %-59s %s // Orchid: %s (was %s)' % (name, q.group(1), note, old))

for f_ in getattr(mod, 'FLAGS', []): claim_flag(f_[0], story.pop(0), f_[1])


def settle(x, y, f=None, sight=0, item=0):
    """the nearest square to (x, y) where somebody can stand: reached on foot, not on a road two wide, not in a neck, and looking along open ground (across a way, if there is one)"""
    if not hasattr(m, 'room'): taken.add((x, y)); return x, y, f
    best = None
    for b in range(max(1, y - 6), min(m.H - 1, y + 7)):
        for a in range(max(1, x - 6), min(m.W - 1, x + 7)):
            if (a, b) not in walk or any(abs(a - c) + abs(b - d) < 2 for c, d in taken) or m.g[b][a] in LEDGES or m.g[b][a] not in getattr(m, 'stand', (G, TALL, FLOW, 0x071)): continue
            if not item and sum((a + i, b + j) in walk for i in (-1, 0, 1) for j in (-1, 0, 1)) < 8: continue
            for d in ([f] if not sight else 'NSEW'):
                if d in DIR and any((a + DIR[d][0] * i, b + DIR[d][1] * i) not in walk or m.g[b + DIR[d][1] * i][a + DIR[d][0] * i] in LEDGES for i in range(1, max(1, sight) + 1)): continue
                way = not sight or any((a + DIR[d][0] * i, b + DIR[d][1] * i) in m.way for i in range(1, sight + 1))
                k = (abs(a - x) + abs(b - y) + (d != f) * 1.5 + (not way) * 5, a, b, d)
                if best is None or k < best: best = k
    if best is None: BAD.append(('nowhere to stand near', x, y)); return x, y, f
    taken.add(best[1:3]); return best[1:]
walk = m.seek(mod.START); taken = {(o['x'], o['y']) for o in J['object_events']} if not KEEP else set()
taken |= {(a['x'], a['y'] + 1) for a in J['warp_events']} | {q for q in mod.START and [mod.START]}
if hasattr(m, 'room'):
    for k in list(KEEP):
        if KEEP[k] and isinstance(k, str) and 'x' in KEEP[k]: a, b, _ = settle(KEEP[k]['x'], KEEP[k]['y']); KEEP[k].update(x=a, y=b)
    TR = [(n, g_, *settle(x, y, f, s_), s_, *r) for n, g_, x, y, f, s_, *r in TR]; TALK = [(g_, *settle(x, y, f), *r) for g_, x, y, f, *r in TALK]; BALLS = [(*settle(x, y, item=1)[:2], i) for x, y, i in BALLS]


ev, sc = [], ''; NPC = '\nscript %s_EventScript_%s {\n    msgbox(format("%s"), %s)\n}\n'; TEAMS = []
for o in J['object_events']:
    k = o['script'] if o['script'] != 'NULL' else (o['x'], o['y'])
    if k in KEEP:
        if KEEP[k] is None: continue
        o.update(KEEP[k])
    if o['flag'].startswith('FLAG_ITEM_%s' % N.upper()) and o['flag'] not in flags: claim_flag(o['flag'], balls.pop(0), 'item ball')
    if sol(o['x'], o['y']): BAD.append(('kept person stands in something', k, o['x'], o['y']))
    ev.append(o)
for name, gfx, x, y, f, sight, team, intro, defeat, after in TR:
    k = re.sub(r'\W', '', name.title()); t = 'TRAINER_%s_%s' % (re.sub(r'\W+', '_', name).strip('_').upper(), re.sub(r'(?<=[a-z])(?=[A-Z])', '_', N).upper()); c, gender, music = CLS[gfx]; assert len(name) <= 10, name
    entry(claim(t), t, name, c, PIC.get(gfx, c), gender, music, team); TEAMS.append(t)
    for i in range(1, sight + 1):
        a, b = x + DIR[f][0] * i, y + DIR[f][1] * i
        if not (0 <= a < m.W and 0 <= b < m.H) or sol(a, b): BAD.append(('sight stops', name, i)) if i == 1 else print('  sight of', name, 'stops at', i); break
    ev.append(obj(gfx, x, y, 'FACE_' + FACE[f], '%s_EventScript_%s' % (N, k), tt='TRAINER_TYPE_NORMAL', sight=sight))
    tail = after if after.startswith('{') else 'msgbox(format("%s"), MSGBOX_AUTOCLOSE)' % after
    sc += '\nscript %s_EventScript_%s {\n    trainerbattle_single(%s, %s_Text_%sIntro, %s_Text_%sDefeat)\n    %s\n    end\n}\n\ntext %s_Text_%sIntro {\n    format("%s")\n}\n\ntext %s_Text_%sDefeat {\n    format("%s")\n}\n' % (N, k, t, N, k, N, k, tail.strip('{}').strip(), N, k, intro, N, k, defeat)
for gfx, x, y, f, k, text in TALK:
    ev.append(obj(gfx, x, y, ('FACE_' + FACE[f]) if f in FACE else f, '%s_EventScript_%s' % (N, k)))
    if text: sc += NPC % (N, k, text, 'MSGBOX_NPC')
for x, y, item in BALLS:
    n = 'FLAG_ITEM_%s_%s' % (re.sub(r'(?<=[a-z])(?=[A-Z])', '_', N).upper(), item); claim_flag(n, balls.pop(0), 'item ball'); ev.append(obj('item_ball', x, y, 'NONE', 'Common_EventScript_FindItem', n, sight='ITEM_' + item))
def sign(x, y, k, t, f='ANY'):
    global sc
    J['bg_events'].append({'type': 'sign', 'x': x, 'y': y, 'elevation': 0, 'player_facing_dir': 'BG_EVENT_PLAYER_FACING_' + f, 'script': k if t is None else '%s_EventScript_%s' % (N, k)})
    if t is not None: sc += NPC % (N, k, t, 'MSGBOX_SIGN')
J['bg_events'] = [b for b in J['bg_events'] if 'Placeholder' not in b.get('script', '')]
for s_ in SIGNS: sign(*s_)
J['object_events'] = ev
if hasattr(mod, 'edit'): mod.edit(J, m)
at = [(o['x'], o['y']) for o in ev]; BAD += [('two in one place', c) for c in {c for c in at if at.count(c) > 1}]
if len(ev) > 60: BAD.append(('too many people', len(ev)))
dump('data/maps/%s/map.json' % N, J)
# scripts: the old ones that are still used stay, the placeholder's sign goes
old = re.sub(r'script \w+PlaceholderSign \{.*?\n\}\n+', '', old, flags=re.S); old = re.sub(r'^mapscripts \w+ \{\}\n', '', old)
old = mod.old(old) if hasattr(mod, 'old') else old
head = '' if re.search(r'^mapscripts ', old, re.M) else HEAD
OUT.append(('data/maps/%s/scripts.pory' % N, (head + '\n' + old.strip('\n') + '\n' + SCRIPTS + sc).lstrip('\n').replace('\n\n\n', '\n\n')))
W_ = json.loads(rd('src/data/wild_encounters.json')); en = W_['wild_encounter_groups'][0]['encounters']
for suffix, (kind, rate, mons) in ((a, b) for a, bs in WILD.items() for b in bs):
    e = next((e for e in en if e['map'] == J['id'] and e['base_label'].endswith('_Night') == (suffix == 'night')), None)
    if e is None:
        same = [i for i, e in enumerate(en) if e['map'] == J['id']]; e = {'map': J['id'], 'base_label': 'g' + N + ('_Night' if suffix == 'night' else '')}; en.insert(same[-1] + 1 if same else len(en), e)
    e[kind] = {'encounter_rate': rate, 'mons': [{'min_level': a, 'max_level': b, 'species': 'SPECIES_' + s} for s, a, b in mons]}
if WILD: dump('src/data/wild_encounters.json', W_)
OUT += [('include/constants/opponents.h', opp), ('include/constants/flags.h', flags), ('src/data/trainers.party', party)]
for p, a, b in getattr(mod, 'SUBS', []):
    i = next((i for i, o in enumerate(OUT) if o[0] == p), None); t = OUT[i][1] if i is not None else rd(p); assert t.count(a) == 1, (p, a, t.count(a)); t = t.replace(a, b)
    if i is None: OUT.append((p, t))
    else: OUT[i] = (p, t)


def flood(start, h=3, block=()):
    e = lambda x, y: w[y][x] >> 12; seen = {(*start, h)}; q = [(*start, h)]
    while q:
        x, y, k = q.pop()
        for d, (dx, dy) in DIR.items():
            a, b = x + dx, y + dy
            if not (0 <= a < m.W and 0 <= b < m.H): continue
            if LEDGES.get(m.g[b][a]) == d: a, b = a + dx, b + dy
            if not (0 <= a < m.W and 0 <= b < m.H) or sol(a, b) or (a, b) in block or m.g[b][a] in WET and (a, b) not in raw: continue
            if k and e(a, b) not in (0, 15) and e(a, b) != k: continue
            s = (a, b, k if e(a, b) == 15 or e(x, y) == 15 else e(a, b))
            if s not in seen: seen.add(s); q.append(s)
    return seen
if hasattr(m, 'sea'): flood = lambda start, h=3, block=(): m.flood(start, block=block)
got = flood(mod.START); at = {c[:2] for c in got}; want = [(o['x'], o['y']) for o in ev] + [(a['x'], a['y']) for a in J['warp_events']] + list(getattr(mod, 'WANT', []))
near = lambda c: c in at or any((c[0] + a, c[1] + b) in at for a, b in DIR.values()) or any((c[0] + 2 * a, c[1] + 2 * b) in at for a, b in DIR.values())
print(N, m.W, m.H, 'walked', len(at), 'of', sum(not sol(x, y) and m.g[y][x] not in WET for y in range(m.H) for x in range(m.W)), 'missed', [c for c in want if not near(c)])
ppl = {(o['x'], o['y']) for o in ev if o['flag'] == '0' or 'ITEM' in o['flag']}; thru = {c[:2] for c in flood(mod.START, block=ppl)}; print('shut in by people', [c for c in getattr(mod, 'WANT', []) if c not in thru])
print('trapped', [c for c in ([] if hasattr(m, 'sea') else trap(m, mod.START)) if c not in raw][:5]); print('checks', m.prove(mod.START)); print('odd rock', [o for o in m.odd_rock() if (o[1], o[2]) not in raw][:10]); print('BAD', BAD)
bad_ = [i for i in {o['graphics_id'] for o in ev} if i + ',' not in rd('include/constants/event_objects.h') and i not in rd('include/constants/event_objects.h')]; print('unknown sprites', [i for i in bad_ if 'SPECIES' not in i])
print('left: trainers', len(slots), 'item flags', len(balls), 'story', len(story))
m.picture([(o['graphics_id'][14:].lower(), o['x'], o['y'], {'UP': 'N', 'DOWN': 'S', 'LEFT': 'W', 'RIGHT': 'E'}.get(o['movement_type'].split('_')[-1], 'S')) for o in ev if 'ITEM_BALL' not in o['graphics_id'] and 'SPECIES' not in o['graphics_id']], [(o['x'], o['y']) for o in ev if 'ITEM_BALL' in o['graphics_id']]).convert('RGB').save(OUT_ := os.path.join(HERE, 'mockups', mod.__name__ + '.png'))
if WRITE:
    if BAD: raise SystemExit('not written')
    for p, t in OUT:
        os.makedirs(os.path.dirname(P(p)), exist_ok=True)
        if isinstance(t, str): open(P(p), 'w').write(t)
        else: tslib.write_bin(p, t)
    print('wrote', len(OUT), 'files')
