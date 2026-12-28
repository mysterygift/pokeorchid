"""Where a player can walk at a given point in the story: a flood over every map's squares, joins, doors and warps, with whoever stands in
the way and whatever the scripts turn you back for. reach.stage(...) is used by gates.py; run alone it prints the towns reached with nothing."""
import json, glob, os, re, struct, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'galangal'))
import tslib
from tslib import MB
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')); rd = lambda p: open(os.path.join(ROOT, p)).read()
L = {l['id']: l for l in json.loads(rd('data/layouts/layouts.json'))['layouts'] if l}; M = {}
for p in glob.glob(ROOT + '/data/maps/*/map.json'): d = json.load(open(p)); d.setdefault('warp_events', []); d.setdefault('object_events', []); d['f'] = p.split('/')[-2]; M[d['id']] = d
NAME = {v: k for k, v in MB.items()}; SETS = {}
hd = rd('src/data/tilesets/headers.h'); gh = rd('src/data/tilesets/metatiles.h')
def attrs(ts):
    if ts not in SETS:
        i = re.search(r'%s =\s*\{.*?metatileAttributes = (\w+)' % ts, hd, re.S)
        q = i and re.search(r'%s\[\] = INC\w+\("([^"]+)"' % i.group(1), gh); b = open(os.path.join(ROOT, q.group(1)), 'rb').read() if q else b''; SETS[ts] = [v & 0xFF for v in struct.unpack('<%dH' % (len(b) // 2), b)]
    return SETS[ts]
G = {}
def grid(m):
    if m not in G:
        l = L[M[m]['layout']]; b = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read(); a, c = attrs(l['primary_tileset']), attrs(l['secondary_tileset']); W = l['width']; v = struct.unpack('<%dH' % (len(b) // 2), b)
        beh = lambda i: (a[i] if i < len(a) else 0) if i < 512 else (c[i - 512] if i - 512 < len(c) else 0)
        G[m] = (W, l['height'], [(w >> 10 & 3, w >> 12, NAME.get(beh(w & 1023), '')) for w in v])
    return G[m]
D = {'N': (0, -1), 'S': (0, 1), 'W': (-1, 0), 'E': (1, 0)}; JUMP = {'MB_JUMP_SOUTH': 'S', 'MB_JUMP_EAST': 'E', 'MB_JUMP_WEST': 'W', 'MB_JUMP_NORTH': 'N'}
WET = lambda b: 'WATER' in b and 'SHALLOW' not in b and 'PUDDLE' not in b or b in ('MB_SEAWEED', 'MB_WATERFALL')
CON = {'up': 'N', 'down': 'S', 'left': 'W', 'right': 'E'}
def flood(starts, flags, surf=False, shut=(), clear=(), trains=None, off=()):
    """starts [(map, x, y, height)]; flags: names set; shut {(map, x, y)} squares the scripts turn you back from; clear: script names that don't block"""
    seen = set(); q = list(starts); par = {}; solid = {}
    def people(m):
        if m not in solid:
            solid[m] = {(o['x'], o['y']) for o in M[m]['object_events'] if o['graphics_id'] != 'OBJ_EVENT_GFX_ITEM_BALL' and not o['movement_type'].startswith(('MOVEMENT_TYPE_WANDER', 'MOVEMENT_TYPE_WALK_')) and o['script'] not in clear and (o['flag'] in ('0', '', 'FLAG_NONE') or o['flag'] not in flags and 'TEMP' not in o['flag'])}
        return solid[m]
    for s in starts: par[s] = None
    seen.update(starts)
    def add(n, c):
        if n not in seen and n[0] not in off: seen.add(n); par[n] = c; q.append(n)
    def land(m, x, y, h, c):
        W, H, g = grid(m)
        if not (0 <= x < W and 0 <= y < H): return
        col, z, b = g[y * W + x]
        if col or (m, x, y) in shut or (x, y) in people(m): return
        if WET(b) and z in (1, 0) or b == 'MB_WATERFALL':
            if surf: add((m, x, y, 1), c)
            return
        if h == 1 and z == 3 or h in (0, 15) or z in (0, 15) or z == h: add((m, x, y, h if z == 15 else z), c)
    while q:
        c = m, x, y, h = q.pop(); W, H, g = grid(m); d = M[m]
        for w in d['warp_events']:
            k = abs(w['x'] - x) + abs(w['y'] - y); on = w['y'] * W + w['x']                             # on the mat, or in front of a solid door
            if (k == 0 or k == 1 and on < len(g) and g[on][0]) and w['dest_map'] in M:
                t = M[w['dest_map']]['warp_events']; i = str(w['dest_warp_id'])
                if i.isdigit() and int(i) < len(t):
                    a, b = t[int(i)]['x'], t[int(i)]['y']; W2, H2, g2 = grid(w['dest_map'])
                    if a < W2 and b < H2: add((w['dest_map'], a, b, 0), c)
        for k, (dx, dy) in D.items():
            a, b = x + dx, y + dy
            if 0 <= a < W and 0 <= b < H:
                if JUMP.get(g[b * W + a][2]) == k: land(m, a + dx, b + dy, 0, c)
                else: land(m, a, b, h, c)
            else:
                for cn in d.get('connections') or []:
                    if CON.get(cn['direction']) == k and cn['map'] in M:
                        W2, H2, _ = grid(cn['map']); o = cn['offset']; land(cn['map'], *((a - o, H2 - 1 if k == 'N' else 0) if k in 'NS' else (W2 - 1 if k == 'W' else 0, b - o)), h, c)
        for t in (trains or {}).get(m, ()): add(t, c)
    return seen, par
RESET = set(re.findall(r'setflag (FLAG_\w+)', rd('data/scripts/new_game.inc'))) if os.path.exists(ROOT + '/data/scripts/new_game.inc') else set()
def towns(seen): return sorted({m[4:] for m, *_ in seen if M[m]['map_type'] in ('MAP_TYPE_TOWN', 'MAP_TYPE_CITY', 'MAP_TYPE_ROUTE', 'MAP_TYPE_OCEAN_ROUTE')})
if __name__ == '__main__':
    print(len(RESET)); s, p = flood([('MAP_TOSA_PORT', 20, 20, 0)], RESET); print(len(s), towns(s)); print(sorted({m[4:] for m, *_ in s})[:200])
