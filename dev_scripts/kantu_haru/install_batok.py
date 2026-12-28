"""Mt. Batok laid again as one climb: its eight cave floors (batok_caves.py) and the Lower Face, Upper Face and Summit.
One-shot: python -B install_batok.py [--write]      never again with --write after editing these maps in Porymap (it refuses anyway)

  caves     heights: 3 floor, 1 water, 4 a deck, 15 a deck you can also walk under, 0 the square of rock at each end of a deck
  outside   the maps move to gTileset_TosaReserveShrines, which gains the White Rock and falls you can't ride (the bridge crosses them)
  saves     one made inside before today continues at that map's first way in (src/overworld.c)
"""
from lib import *
import re, tslib, batok_caves, lower_face, upper_face, summit
WRITE = '--write' in sys.argv; P = lambda *a: os.path.join(ROOT, *a); OUT = []; load = lambda p: json.load(open(P(p)))
dump = lambda p, j: OUT.append((p, json.dumps(j, indent=2, ensure_ascii=False) + '\n'))
L = load('data/layouts/layouts.json'); lay = lambda n: next(l for l in L['layouts'] if l and l['id'] == 'LAYOUT_MT_BATOK_' + n)
if lay('1F')['width'] != 44: raise SystemExit('already installed')
FACE = {'U': 'UP', 'D': 'DOWN', 'L': 'LEFT', 'R': 'RIGHT'}; J = {}; W = {}; near = lambda c: [(c[0] + i, c[1] + j) for i, j in ((0, 1), (0, -1), (1, 0), (-1, 0))]


def events(n, people, items, hidden, warps):
    """today's events, moved: people by script, things by flag, ways in by number"""
    j = load('data/maps/MtBatok_%s/map.json' % n); left = {**people, **items}
    for o in j['object_events']:
        k = o['script'].split('_')[-1] if 'ITEM_BALL' not in o['graphics_id'] else o['flag'].split('_BATOK_')[1].split(n.upper().replace('LOWERFACE', 'LOWER_FACE').replace('UPPERFACE', 'UPPER_FACE') + '_')[1]
        if k in left:
            c = left.pop(k); o.update(x=c[0], y=c[1])
            if len(c) > 2 and c[2] in FACE: o['movement_type'] = 'MOVEMENT_TYPE_FACE_' + FACE[c[2]]
        elif 'BOULDER' in o['graphics_id'] or k in ('RockPokemon', '0', '0x0', ''): pass
        else: raise SystemExit((n, 'no place for', k))
    for b in j['bg_events']:
        if b['type'] == 'hidden_item': c = hidden[b['flag'].split(n.upper() + '_')[1]]; b.update(x=c[0], y=c[1])
    assert not left, (n, left); assert len(warps) == len(j['warp_events']), (n, warps)
    for q, c in zip(j['warp_events'], warps): q.update(x=c[0], y=c[1])
    J[n] = j; return j


# ---- the caves
for n, f in batok_caves.MAPS.items():
    m = f(); assert not m.err and not m.odd(), (n, m.err, m.odd()); w = m.marks['warp']
    if n == '3F': w = w[::-1]                                                   # Faber Town's way out is number 0
    j = events(n, m.people, m.items, m.hidden, w); O = j['object_events']
    old = [o for o in O if 'BOULDER' in o['graphics_id']]; new = m.marks.get('boulder', [])
    if new:
        i = O.index(old[0]); keep = [o for o in O if o not in old]; O[:] = keep[:i] + [{**old[0], 'x': x, 'y': y} for x, y in new] + keep[i:]
    else: assert not old, n
    rock = [o for o in O if o['script'].endswith('RockPokemon')]
    if rock:                                                                       # left of, above and right of the mat: nobody gets by
        x, y = w[0]
        for o, c in zip(rock, ((x - 1, y), (x, y - 1), (x + 1, y))): assert m.land(*c) and not m.solid[c[1]][c[0]], (n, c); o.update(x=c[0], y=c[1])
    W[n] = [[v | (1 << 10 if m.solid[y][x] else 0) | m.el(x, y) << 12 for x, v in enumerate(r)] for y, r in enumerate(m.g)]
    l = lay(n.upper()); l['width'], l['height'] = m.W, m.H

# ---- the outside
sh, cv = tslib.Set('secondary/tosa_reserve_shrines'), tslib.Set('secondary/cave'); gen = tslib.general()
used = {v & 1023 for i in KR.L.values() if i['secondary_tileset'] == 'gTileset_TosaReserveShrines' for r in tslib.read_bin(i['blockdata_filepath'], i['width']) for v in r}
ids = [i + 512 for i, q in enumerate(sh.mt) if not any(q) and i + 512 not in used and i > 1][-5:]; assert len(ids) == 5
print('Shrines pieces', [hex(i) for i in ids]); ROCKID = ids[0]; CALM = dict(zip((0x0B9, 0x0BB, 0x0B3, 0x0BC), ids[1:]))
inuse = {v & 1023 for q in sh.mt for v in q}; spare = [i for i, t in enumerate(sh.tiles) if not any(map(any, t)) and i + 512 not in inuse and i][-4:]; assert len(spare) == 4, spare
GREY = (189, 189, 189), (213, 213, 213), (255, 255, 255), (255, 255, 255), (189, 189, 189), (131, 131, 139), (131, 131, 139), (65, 180, 131); pal = gen.pals[3]
to = [0] + [pal.index(c, 1) for c in GREY]; q, a = cv.meta(0x39E)
for k, i in enumerate(spare): sh.tiles[i] = tuple(tuple(to[v] for v in r) for r in cv.tiles[(q[4 + k] & 1023) - 512])
sh.mt[ROCKID - 512] = list(q[:4]) + [512 + i | 3 << 12 for i in spare]; sh.at[ROCKID - 512] = a
for v, i in CALM.items(): sh.mt[i - 512] = list(gen.mt[v]); sh.at[i - 512] = gen.at[v] & 0xF000 | tslib.MB['MB_NORMAL']
OUTSIDE = {
    'LowerFace': (lower_face, dict(Hiker=(10, 45), Samy=(27, 46, 'L'), Irfan=(28, 32, 'L'), Joanne=(8, 22, 'R'), Daniel=(28, 10, 'L')),
                  dict(MAX_REPEL=(37, 49), SHARP_BEAK=(1, 32), HP_UP=(41, 12))),
    'UpperFace': (upper_face, dict(Rajan=(17, 51, 'L'), Goh=(24, 38, 'L'), Zainal=(27, 28, 'L'), Shanti=(37, 29, 'L'), Faridah=(18, 5, 'R')),
                  dict(FULL_RESTORE=(42, 41), CALCIUM=(1, 25), MAX_REVIVE=(41, 49))),
    'Summit': (summit, dict(Meru=(22, 11, 'D'), Hiker=(17, 23)), dict(PP_MAX=(9, 8)))}
G_ = {}
for n, (mod, people, items) in OUTSIDE.items():
    m = mod.build(); mod.dress(m); assert not m.err and not m.odd(), (n, m.err, m.odd()); G_[n] = m
    doors = sorted(((x, y) for y in range(m.H) for x in range(m.W) if m.g[y][x] == 0x0A7), key=lambda c: -c[1])
    if n == 'UpperFace': by = {c[0]: c for c in doors}; doors = [by[x] for x in (6, 10, 40, 26)]; doors[1:2] = sorted((c for c in ((x, y) for y in range(m.H) for x in range(m.W) if m.g[y][x] == 0x0A7) if c[0] == 10), key=lambda c: -c[1])
    j = events(n, people, items, {}, doors)
    for c in [*people.values(), *items.values()]: assert not m.solid[c[1]][c[0]], (n, 'stands on rock', c)
    g = [r[:] for r in m.g]
    if n == 'UpperFace':
        (x, y), = [(x, y) for y in range(m.H) for x in range(m.W) if g[y][x] == ('gTileset_Cave', 0x39E)]; g[y][x] = ROCKID; assert (x, y) == (41, 15)
        j['bg_events'][0].update(x=x, y=y); q = next(o for o in j['object_events'] if o.get('local_id') == 'LOCALID_BATOK_JIRACHI'); q.update(x=x, y=y - 7)
    if n == 'LowerFace':                                                              # nobody can ride up through the bridge
        top, foot = m.st_w[:2]
        for y in range(top, foot):
            for x in range(m.W): g[y][x] = CALM.get(g[y][x], g[y][x])
    FALLS = {0x0B9, 0x0BB, 0x0B3, 0x0BC}
    W[n] = [[v | 1 << 12 if v in WET or v in FALLS else v | (1 << 10 if m.solid[y][x] else 3 << 12) for x, v in enumerate(r)] for y, r in enumerate(g)]
    l = lay({'LowerFace': 'LOWER_FACE', 'UpperFace': 'UPPER_FACE', 'Summit': 'SUMMIT'}[n]); l.update(width=m.W, height=m.H, secondary_tileset='gTileset_TosaReserveShrines')
for n in J:
    l = lay({'LowerFace': 'LOWER_FACE', 'UpperFace': 'UPPER_FACE'}.get(n, n.upper())); OUT.append((l['blockdata_filepath'], W[n])); s = [(o['x'], o['y']) for o in J[n]['object_events']]; assert len(set(s)) == len(s), (n, s); dump('data/maps/MtBatok_%s/map.json' % n, J[n])
dump('data/layouts/layouts.json', L)

# ---- proof: every way, person and thing on foot, with the game's heights; and what needs a move
def flood(n, start, block=(), surf=False):
    g = W[n]; hh, ww = len(g), len(g[0]); e = lambda x, y: g[y][x] >> 12; seen = {(*start, 3)}; q = [(*start, 3)]
    while q:
        x, y, k = q.pop()
        for a, b in near((x, y)):
            if not (0 <= a < ww and 0 <= b < hh) or g[b][a] >> 10 & 3 or (a, b) in block: continue
            z = e(a, b)
            if z == 1 and not surf: continue
            if k == 1 and z in (3, 0) or z == 1 and k in (3, 0): t = z or 3
            elif k and z not in (0, 15) and z != k: continue
            else: t = k if z == 15 or e(x, y) == 15 else z
            if (a, b, t) not in seen: seen.add((a, b, t)); q.append((a, b, t))
    return {c[:2] for c in seen}
for n in ('LowerFace', 'UpperFace', 'Summit'):
    ob = [(o['x'], o['y']) for o in J[n]['object_events'] if o['flag'] != 'FLAG_TEMP_11']; w = [(c['x'], c['y']) for c in J[n]['warp_events']]; s = set()
    for c in w or [(22, 33)]: s |= flood(n, c if not w else (c[0], c[1] + 1), ob)
    print(n, 'missed', [c for c in ob + w if not any(k in s for k in near(c))], 'stairs ends', [len(flood(n, (c[0], c[1] + 1), ob)) for c in w])
u = flood('UpperFace', (26, 13)); assert (22, 0) in u and (40, 15) in u and (22, 0) not in flood('UpperFace', (6, 48)); s = flood('LowerFace', (6, 45), [(o['x'], o['y']) for o in J['LowerFace']['object_events']]); assert (23, 8) in s

# ---- scripts, the flag and the rescue
flags = open(P('include/constants/flags.h')).read(); q = re.search(r'^#define FLAG_BATOK_RELAID_SEEN(\s+)0x156 //.*$', flags, re.M); f = re.search(r'^#define (FLAG_\w+)\s+(0x\w+)\s+// FREE.*$', flags, re.M)
flags = flags.replace(q.group(0), '#define FLAG_BATOK_G19_SEEN                  0x156 // not free: old saves have it set (it was FLAG_BATOK_RELAID_SEEN until 28 December 2026)')
flags = flags.replace(f.group(0), '#define %-59s %s // Orchid: a save made since the whole of Mt. Batok was laid again (was %s)' % ('FLAG_BATOK_RELAID_SEEN', f.group(2), f.group(1))); OUT.append(('include/constants/flags.h', flags)); print('flag', f.group(1), f.group(2))
def edit(p, *subs):
    t = open(P(p)).read()
    for a, b in subs: assert t.count(a) == 1, (p, a, t.count(a)); t = t.replace(a, b)
    OUT.append((p, t))
pory = lambda n: 'data/maps/MtBatok_%s/scripts.pory' % n; SEEN = '        setflag(FLAG_BATOK_RELAID_SEEN)    // an older save is moved to a way in (src/overworld.c)\n'
for n in ('LowerFace', 'Summit', 'East_3F', 'East_4F', 'Crevice'):
    h = 'mapscripts MtBatok_%s_MapScripts {}' % n; x = [(h, h[:-1] + '\n    MAP_SCRIPT_ON_TRANSITION {\n' + SEEN + '    }\n}')]
    edit(pory(n), *x)
x, y = J['UpperFace']['bg_events'][0]['x'], J['UpperFace']['bg_events'][0]['y']
edit(pory('UpperFace'), ('        setflag(FLAG_TEMP_11)\n    }\n}', SEEN + '        setflag(FLAG_TEMP_11)\n    }\n}'), ('if (var(VAR_0x8005) == 9)', 'if (var(VAR_0x8005) == %d)' % (y - 1)),
     ("There's a quiet spot at the east end of the top shelf.", "There's a quiet spot over the bridge, at the east end of the top shelf."))
for n, a, b in (('East_1F', 33, 30), ('East_2F', 6, 28)):
    w = J[n]['warp_events'][0]; edit(pory(n), ('setvar(VAR_0x8004, %d)' % a, 'setvar(VAR_0x8004, %d)' % w['x']), ('setvar(VAR_0x8005, %d)' % b, 'setvar(VAR_0x8005, %d)' % w['y']))
edit('src/overworld.c', ("""// G19: Mt. Batok's five caves were re-laid over the old placeholder boxes, so a save made in one before G19 can stand the
// player in what is now rock or water. Saves made since carry FLAG_BATOK_RELAID_SEEN (each cave sets it on entry); one
// without it continues at that cave's first warp, with the cave loaded fresh.
""", """// All of Mt. Batok was laid again on 28 December 2026, so a save made inside before that can stand the player in what is now rock
// or water. Saves made since carry FLAG_BATOK_RELAID_SEEN (each map sets it on entry); one without it continues at that map's
// first warp, with the map loaded fresh. The Summit has no warp, so that one comes up in the middle, on the stairs to the top.
"""), ('{MAP_MT_BATOK_1F, MAP_MT_BATOK_2F, MAP_MT_BATOK_3F, MAP_MT_BATOK_EAST_1F, MAP_MT_BATOK_EAST_2F}', """{
        MAP_MT_BATOK_1F, MAP_MT_BATOK_2F, MAP_MT_BATOK_3F, MAP_MT_BATOK_EAST_1F, MAP_MT_BATOK_EAST_2F, MAP_MT_BATOK_EAST_3F,
        MAP_MT_BATOK_EAST_4F, MAP_MT_BATOK_CREVICE, MAP_MT_BATOK_LOWER_FACE, MAP_MT_BATOK_UPPER_FACE, MAP_MT_BATOK_SUMMIT
    }"""))
print('Summit middle', [hex(W['Summit'][17][x]) for x in (21, 22)])
for n in J: print(n, [(w['x'], w['y']) for w in J[n]['warp_events']])
if WRITE:
    sh.save()
    for p, t in OUT:
        if isinstance(t, str): open(P(p), 'w').write(t)
        else: tslib.write_bin(p, t)
    print('wrote', len(OUT), 'files')
