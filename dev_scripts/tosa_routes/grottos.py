"""Six Hidden Grottos in the Tosa Reserve: a darker seam between two trees (gTileset_TosaReserve gets two squares for it), and behind each a
glade with one Pokémon that has its Hidden Ability. src/hidden_grotto.c holds the table; data/scripts/hidden_grotto.inc the shared scripts.
usage: grottos.py [--write]     once only"""
from land import *
import tslib, collections, re, struct
WRITE = '--write' in sys.argv; P = lambda *a: os.path.join(ROOT, *a); rd = lambda p: open(P(p)).read(); TSN = 'gTileset_TosaReserve'
# folder, near which square, Pokémon, level, glade, a square on the road and the field move's gate (None: open to anybody)
ROWS = [('SouthTosaReserve2', (80, 4), 'EEVEE', 20, 'A'), ('NorthTosaReserve', (36, 72), 'RIOLU', 28, 'B'), ('SouthTosaReserve3', (56, 74), 'ABSOL', 32, 'A'),
        ('EastTosaReserve', (84, 6), 'LARVITAR', 32, 'B'), ('EastTosaReserve2', (56, 28), 'HAWLUCHA', 30, 'B'), ('EastTosaReserve3', (38, 34), 'SLIGGOO', 40, 'A')]
START = {'SouthTosaReserve2': (60, 21), 'NorthTosaReserve': (20, 60), 'SouthTosaReserve3': (11, 60), 'EastTosaReserve': (50, 30), 'EastTosaReserve2': (30, 20), 'EastTosaReserve3': (60, 13)}


def seam():
    t = tslib.Set('secondary/tosa_reserve'); g = tslib.general(); used = {q & 1023 for m in t.mt for q in m}; out = {}
    while len(t.mt) < 512: t.mt.append([0] * 8); t.at.append(0)
    spare = [i for i in range(513, 1024) if i not in used and not any(map(any, t.tile(i)))]; free = [i for i in range(512, 1024) if not any(t.mt[i - 512])]
    print('spare tiles', len(spare), 'free squares', len(free)); new = {}
    dark = {1: 2, 2: 3, 3: 4, 4: 8, 6: 8, 8: 8, 12: 13, 13: 14, 14: 15, 15: 15}                                   # one step down General's palette 2, as g18_mew has it
    for old, col in ((0x1DD, 1), (0x1DC, 0)):
        e, a = g.meta(old); e = list(e)
        for k in (col, 2 + col):
            q = e[k]; T = g.tile(q & 1023); hf = q >> 10 & 1; vf = q >> 11 & 1; px = [[T[7 - y if vf else y][7 - x if hf else x] for x in range(8)] for y in range(8)]
            for y in range(8):
                for x in range(8):
                    d = 7 - x if col else x                                          # squares from the seam: two steps darker in the middle, one beside it
                    if k > 1 or y > 2:
                        for _ in range(2 if d < 3 else 1 if d < 6 else 0): px[y][x] = dark.get(px[y][x], px[y][x])
            px = tuple(map(tuple, px)); hit = next(((n, f) for n, d in new.items() for v, f in tslib.flips(d) if v == px), None)
            if hit is None: n = spare.pop(0); new[n] = px; t.tiles[n - 512] = px; hit = (n, 0)
            e[k] = hit[0] | hit[1] << 10 | q & 0xF000
        i = free.pop(0); t.mt[i - 512] = e; t.at[i - 512] = a & 0xFF00 | 0xDA; out[old] = i
    return t, out
PLAN = {'A': """
############
############
####...#####
###.....####
##~~~....###
##.......###
###......###
####....####
#####..#####
#####.######
#####.######""", 'B': """
############
############
#####..#####
###.....####
###......###
##.......###
##......####
###....#####
#####.######
#####.######
#####.######"""}


def glade(kind):
    """solid woodland (each # a whole tree, two squares by two) round an uneven clearing"""
    rows = PLAN[kind].strip().split('\n'); W, H = 24, 22; m = Land(W, H, TSN, 5, own=True); m.held = set(); at = lambda c: {(2 * x + i, 2 * y + j) for y, r in enumerate(rows) for x, v in enumerate(r) if v in c for i in (0, 1) for j in (0, 1)}
    m.room = at('.~'); m.way = set(R(10, 16, 11, 21))
    pond = set(R(5, 8, 8, 8) + R(4, 9, 9, 10)) if kind == 'A' else set()
    for q in pond: m.put(*q, WATER, 1); m.wet.add(q)
    trail = {'A': [[(10, 20), (11, 16), (12, 12), (12, 10)]], 'B': [[(10, 20), (10, 16), (11, 13), (12, 10)]]}[kind]; m.way = set(); m.trail(*trail, kind='pale')
    if kind == 'A': m.tall((14, 6, 2, 1.4), (15, 13, 1.6, 1.4)); m.bloom((10, 6, 1.6, 1), (16, 9, 1.4, 1.4), (8, 13, 1.4, 1)); m.solids((13, 5), (16, 11))
    else: m.tall((7, 11, 2.4, 1.6), (15, 8, 2, 1.4)); m.bloom((8, 7, 1.6, 1), (14, 13, 1.6, 1)); m.solids((7, 9), (15, 10)); m.trunk(11, 5, 3, True)
    for y, r in enumerate(rows):
        for x, v in enumerate(r):
            if v == '#': m.tree((2 * x, 2 * y))
    m.grow()
    if kind == 'A':
        m.banks(0, 0, W - 1, H - 1); D = {WATER: 0xA1, 0x188: 0xB0, 0x189: 0xB1, 0x18A: 0xB2, 0x190: 0xB8, 0x192: 0xBA, 0x198: 0xC0, 0x19A: 0xC2}
        for x, y in m.wet: m.g[y][x] = D.get(m.g[y][x], m.g[y][x])
    return m


def places():
    o = []
    for n, near, mon, lv, k in ROWS:
        d, l, g, s = load(n); w, h = l['width'], l['height']; ppl = {(e['x'], e['y']) for e in d['object_events'] if 'CUTTABLE' not in e['graphics_id'] and 'BREAK' not in e['graphics_id'] and 'BOULDER' not in e['graphics_id']}
        M = Map(g, s); seen = M.walk(START[n], ppl)[0]
        c = [(x, y) for y in range(1, h - 2) for x in range(1, w - 2) if g[y][x] == 0x1DD and g[y][x + 1] == 0x1DC and (x, y + 1) in seen and (x + 1, y + 1) in seen and g[y + 1][x] in (G, TALL, FLOW) and g[y + 1][x + 1] in (G, TALL, FLOW)]
        b = min(c, key=lambda q: abs(q[0] - near[0]) + abs(q[1] - near[1])); print(n, mon, 'at', b, 'of', len(c)); o.append(b)
    return o


if __name__ == '__main__':
    t, ids = seam(); print({hex(a): hex(b) for a, b in ids.items()}); at = places(); gl = {k: glade(k) for k in 'AB'}
    for k, m in gl.items():
        seen = m.walk((11, 20))[0]; print(k, 'open', len(seen), 'spot', (12, 9) in seen, 'edges', [q for q in seen if q[0] in (0, 23) or q[1] in (0, 21)], m.check()[:4])
        draw(m.g, TSN).convert('RGB').resize((768, 704), 0).save(sys.argv[1] + '/glade%s.png' % k)
    if WRITE:
        t.save()
        J = json.loads(rd('data/layouts/layouts.json')); G_ = json.loads(rd('data/maps/map_groups.json')); G_['group_order'].append('gMapGroup_ReserveGrottos'); G_['gMapGroup_ReserveGrottos'] = []; tab = []
        for k, m in gl.items():
            f = 'TosaReserve_Grotto' + k; os.makedirs(P('data/layouts', f), exist_ok=True)
            J['layouts'].append({'id': 'LAYOUT_TOSA_RESERVE_GROTTO_' + k, 'name': f + '_Layout', 'width': 24, 'height': 22, 'primary_tileset': 'gTileset_General', 'secondary_tileset': TSN, 'border_filepath': 'data/layouts/%s/border.bin' % f, 'blockdata_filepath': 'data/layouts/%s/map.bin' % f, 'layout_version': 'emerald'})
            w = [[v | (1 << 12 if (x, y) in m.wet else 1 << 10 | 3 << 12 if m.solid[y][x] else 3 << 12) for x, v in enumerate(r)] for y, r in enumerate(m.g)]
            open(P('data/layouts', f, 'map.bin'), 'wb').write(b''.join(struct.pack('<24H', *r) for r in w)); open(P('data/layouts', f, 'border.bin'), 'wb').write(open(P('data/layouts/NorthTosaReserve/border.bin'), 'rb').read())
        open(P('data/layouts/layouts.json'), 'w').write(json.dumps(J, indent=2, ensure_ascii=False) + '\n')
        for (n, _, mon, lv, k), (x, y) in zip(ROWS, at):
            d, l, g, s = load(n); f = n + '_Grotto'; mid = d['id'] + '_GROTTO'; G_['gMapGroup_ReserveGrottos'].append(f); os.makedirs(P('data/maps', f), exist_ok=True)
            trig = lambda x, y, s: {'type': 'trigger', 'x': x, 'y': y, 'elevation': 3, 'var': 'VAR_TEMP_2', 'var_value': '0', 'script': s}
            j = {'id': mid, 'name': f, 'layout': 'LAYOUT_TOSA_RESERVE_GROTTO_' + k, 'music': d['music'], 'region_map_section': d['region_map_section'], 'requires_flash': False, 'weather': 'WEATHER_SUNNY', 'map_type': 'MAP_TYPE_ROUTE', 'allow_cycling': True, 'allow_escaping': False, 'allow_running': True, 'show_map_name': False, 'battle_scene': 'MAP_BATTLE_SCENE_NORMAL', 'connections': None,
                 'object_events': [{'graphics_id': 'OBJ_EVENT_GFX_SPECIES(%s)' % mon, 'x': 12, 'y': 9, 'elevation': 3, 'movement_type': 'MOVEMENT_TYPE_LOOK_AROUND', 'movement_range_x': 0, 'movement_range_y': 0, 'trainer_type': 'TRAINER_TYPE_NONE', 'trainer_sight_or_berry_tree_id': '0', 'script': 'HiddenGrotto_EventScript_Pokemon', 'flag': 'FLAG_TEMP_1'}],
                 'warp_events': [], 'coord_events': [trig(a, 21, 'HiddenGrotto_EventScript_Leave') for a in (10, 11)], 'bg_events': []}
            open(P('data/maps', f, 'map.json'), 'w').write(json.dumps(j, indent=2, ensure_ascii=False) + '\n')
            open(P('data/maps', f, 'scripts.pory'), 'w').write('// A Hidden Grotto in the Tosa Reserve: data/scripts/hidden_grotto.inc, src/hidden_grotto.c\nmapscripts %s_MapScripts {\n    MAP_SCRIPT_ON_TRANSITION: HiddenGrotto_EventScript_OnTransition\n    MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE [\n        VAR_TEMP_4, 0: HiddenGrotto_EventScript_FaceNorth\n    ]\n}\n' % f)
            tab.append('    {%s, %d, %d, %d, %d, %s, 10, 19, 0, NULL, SPECIES_%s, %d, FLAG_CAUGHT_GROTTO_%s},' % (d['id'], x, y, x + 1, y, mid, mon, lv, mon))
            for q in {x_['id'] for x_ in J['layouts'] if x_ and (x_['id'] == d['layout'] or n == 'NorthTosaReserve' and x_['id'].startswith('LAYOUT_NORTH_TOSA_RESERVE'))}:
                p = P(next(x_ for x_ in J['layouts'] if x_['id'] == q)['blockdata_filepath']); b = bytearray(open(p, 'rb').read()); W = l['width']
                for i, o in ((0, 0x1DD), (1, 0x1DC)):
                    v = struct.unpack_from('<H', b, 2 * (y * W + x + i))[0]; assert v & 1023 == o; struct.pack_into('<H', b, 2 * (y * W + x + i), v & ~1023 | ids[o])
                open(p, 'wb').write(b)
        open(P('data/maps/map_groups.json'), 'w').write(json.dumps(G_, indent=2, ensure_ascii=False) + '\n')
        fl = rd('include/constants/flags.h')
        for _, _, mon, _, _ in ROWS:
            q = next(q for q in re.finditer(r'^#define (FLAG_\w+)\s+(0x\w+)\s+// FREE.*$', fl, re.M) if not q.group(1).startswith(('FLAG_ITEM_', 'FLAG_HIDE_'))); fl = fl.replace(q.group(0), '#define %-36s %s // Orchid: the Tosa Reserve grotto\'s Pokemon (was %s)' % ('FLAG_CAUGHT_GROTTO_' + mon, q.group(2), q.group(1)))
        open(P('include/constants/flags.h'), 'w').write(fl); print('\n'.join(tab))
