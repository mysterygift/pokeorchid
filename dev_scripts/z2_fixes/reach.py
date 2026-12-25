"""usage, from the repo root: .venv/bin/python dev_scripts/z2_fixes/reach.py . <git rev before> LAYOUT_A [LAYOUT_B ...]

Reachability before/after for the Z2 join layouts, with the game's collision and elevation rules.
State = (x, y, z). A move onto (x, y) needs collision 0; z != 0 and a target elevation not in {0, 15} must equal z
(IsElevationMismatchAt). After the move z = target elevation, unless target or source is 15 (ObjectEventUpdateElevation).
Surf: from land onto collision-0 elevation-1 water (z becomes 1); from z 1 onto elevation-3 land (CanStopSurfing).
Ledges (MB_JUMP_*) one way only: crossing in their direction lands two squares on. Object events block (except where they're
the target). Starts: every warp square and every square on a connection edge; targets: warps, connection edges, Trainers'
squares and item balls (a neighbour reachable), hidden items (the square or a neighbour)."""
import json, os, struct, subprocess, sys, re
from collections import deque
R = sys.argv[1]; BEFORE = sys.argv[2]; LAYS = sys.argv[3:]
os.chdir(R)
enum = re.findall(r'^\s+(MB_\w+),', open('include/constants/metatile_behaviors.h').read(), re.M)
MB = {n: i for i, n in enumerate(enum)}
JUMP = {MB['MB_JUMP_EAST']: (1, 0), MB['MB_JUMP_WEST']: (-1, 0), MB['MB_JUMP_NORTH']: (0, -1), MB['MB_JUMP_SOUTH']: (0, 1)}
layouts = {l['id']: l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if l}
hdr = open('src/data/tilesets/headers.h').read(); mt = open('src/data/tilesets/metatiles.h').read()
def attrs(ts):
    body = hdr[hdr.index('struct Tileset %s =' % ts):]; body = body[:body.index('};')]
    sym = re.search(r'\.metatileAttributes = (\w+)', body).group(1)
    path = re.search(sym + r'\[\] = INCBIN_U16\("([^"]+)"\)', mt).group(1)
    d = open(path, 'rb').read(); return list(struct.unpack('<%dH' % (len(d) // 2), d))
maps = {}
for m in os.listdir('data/maps'):
    p = 'data/maps/%s/map.json' % m
    if os.path.exists(p):
        j = json.load(open(p)); maps.setdefault(j['layout'], []).append(j)
def grid(lay, rev):
    path = lay['blockdata_filepath']
    d = subprocess.run(['git', 'show', '%s:%s' % (rev, path)], capture_output=True).stdout if rev else open(path, 'rb').read()
    return list(struct.unpack('<%dH' % (len(d) // 2), d))
def flood(cells, w, h, beh, starts, block):
    seen = set(); q = deque()
    for (x, y) in starts:
        z = cells[y * w + x] >> 12; s = (x, y, z); seen.add(s); q.append(s)
    while q:
        x, y, z = q.popleft()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, ny = x + dx, y + dy
            if not (0 <= nx < w and 0 <= ny < h) or (nx, ny) in block: continue
            c = cells[ny * w + nx]; col = (c >> 10) & 3; e = c >> 12; b = beh(c & 0x3FF)
            if b in JUMP:
                if JUMP[b] != (dx, dy): continue
                lx, ly = nx + dx, ny + dy
                if not (0 <= lx < w and 0 <= ly < h): continue
                lc = cells[ly * w + lx]
                if (lc >> 10) & 3: continue
                s = (lx, ly, lc >> 12)
                if s not in seen: seen.add(s); q.append(s)
                continue
            if col: continue
            src = cells[y * w + x] >> 12
            if z == 1 and e == 3: nz = 3                                      # stop surfing
            elif e == 1 and z not in (1,) and z != 0: nz = 1                  # start surfing
            elif z != 0 and e not in (0, 15) and e != z: continue
            else: nz = z if (e == 15 or src == 15) else e
            s = (nx, ny, nz)
            if s not in seen: seen.add(s); q.append(s)
    return {(x, y) for x, y, _ in seen}
bad = 0
for lid in LAYS:
    lay = layouts[lid]; w, h = lay['width'], lay['height']
    pa, sa = attrs(lay['primary_tileset']), attrs(lay['secondary_tileset'])
    beh = lambda m: (pa[m] if m < 512 else sa[m - 512]) & 0xFF
    for mp in maps.get(lid, [None]):
        if mp is None: print(lid, 'no map'); continue
        warps = [(e['x'], e['y']) for e in mp['warp_events']]
        edges = []
        for c in mp.get('connections') or []:
            d = c['direction']
            edges += [(x, 0) for x in range(w)] if d == 'up' else [(x, h - 1) for x in range(w)] if d == 'down' else \
                     [(0, y) for y in range(h)] if d == 'left' else [(w - 1, y) for y in range(h)] if d == 'right' else []
        objs = [(o['x'], o['y']) for o in mp['object_events']]
        trainers = [(o['x'], o['y']) for o in mp['object_events'] if o.get('trainer_type', 'TRAINER_TYPE_NONE') != 'TRAINER_TYPE_NONE']
        items = [(o['x'], o['y']) for o in mp['object_events'] if 'ITEM_BALL' in o['graphics_id']]
        hidden = [(o['x'], o['y']) for o in mp['bg_events'] if o.get('type') == 'hidden_item']
        block = set(objs)
        res = {}
        for tag, rev in (('before', BEFORE), ('after', None)):
            cells = grid(lay, rev)
            def walk(p): x, y = p; return 0 <= x < w and 0 <= y < h and not (cells[y * w + x] >> 10) & 3
            starts = [p for p in warps + edges if 0 <= p[0] < w and 0 <= p[1] < h and walk(p)]
            per = {}
            for s in starts:
                r = flood(cells, w, h, beh, [s], block - {s})
                near = lambda p: any((p[0] + dx, p[1] + dy) in r for dx, dy in ((0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)))
                per[s] = frozenset([('warp', p) for p in warps if p in r] + [('edge', p) for p in edges if p in r] +
                                   [('trainer', p) for p in trainers if near(p)] + [('item', p) for p in items + hidden if near(p)])
            res[tag] = per
        lost = []
        for s, got in res['before'].items():
            after = res['after'].get(s)
            if after is None: lost.append((s, 'start no longer walkable')); continue
            miss = got - after
            if miss: lost.append((s, sorted(miss)[:6], len(miss)))
        allb = set().union(*res['before'].values()) if res['before'] else set()
        alla = set().union(*res['after'].values()) if res['after'] else set()
        kinds = lambda S: {k: sum(1 for t, _ in S if t == k) for k in ('warp', 'edge', 'trainer', 'item')}
        print('%-38s %-28s starts %d  before %s  after %s  lost %s' % (lid, mp['name'][:28], len(res['before']), kinds(allb), kinds(alla), lost[:3] or 'none'))
        bad += bool(lost)
print('layouts with a lost way:', bad)
