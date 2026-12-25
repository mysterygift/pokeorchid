"""No square of a sea route traps the player: every state (square, surfing or not, height) the player can reach from a join
can still get back to a join. Uses the game's own rules, as the emulator run found them:
  walking: a square's collision bits stop you; heights must match unless either is 0 (or the square is 15, which keeps yours);
           ledges are one-way (MB_JUMP_*); facing surfable water from height 3 with a height mismatch, Surf gets you on
  surfing: surfable squares only, at a matching height; land at height 3 with a mismatch gets you off
  currents carry you on; dive spots and the lagoons you only surface into are the emulator run's job (seadrive.py)
Run from the repo root: python3 dev_scripts/sevii_sea_routes/no_traps.py"""
import collections, json, re, struct, sys

T = open('include/constants/metatile_behaviors.h').read(); body = T[T.index('{'):T.index('}')]
MB = [re.match(r'\s*(MB_\w+)', l).group(1) for l in body.splitlines() if re.match(r'\s*MB_\w+', l)]; MBI = {n: i for i, n in enumerate(MB)}
bits = open('src/metatile_behavior.c').read()
SURF = {MBI[n] for n, f in re.findall(r'\[(MB_\w+)\]\s*=\s*([^,\n]+)', bits) if 'TILE_FLAG_SURFABLE' in f and n in MBI}
LEDGE = {MBI['MB_JUMP_EAST']: (1, 0), MBI['MB_JUMP_WEST']: (-1, 0), MBI['MB_JUMP_NORTH']: (0, -1), MBI['MB_JUMP_SOUTH']: (0, 1)}
CURRENT = {MBI[n]: d for n, d in (('MB_EASTWARD_CURRENT', (1, 0)), ('MB_WESTWARD_CURRENT', (-1, 0)), ('MB_NORTHWARD_CURRENT', (0, -1)),
                                  ('MB_SOUTHWARD_CURRENT', (0, 1)))}
L = {l['id']: l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if 'id' in l}
TS = {}
for f in open('src/data/tilesets/headers.h').read().split('const struct Tileset ')[1:]:
    name = f.split(' ')[0]; m = re.search(r'\.metatileAttributes = (\w+)', f); TS[name] = m.group(1) if m else None
ATTR = dict(re.findall(r'const u16 (gMetatileAttributes_\w+)\[\] = INCBIN_U16\("([^"]+)"\)', open('src/data/tilesets/metatiles.h').read()))


def attrs(ts):
    raw = open(ATTR[TS[ts]], 'rb').read(); return struct.unpack(f'<{len(raw) // 2}H', raw)


def check(m):
    d = json.load(open(f'data/maps/{m}/map.json')); l = L[d['layout']]; w, h = l['width'], l['height']
    raw = open(l['blockdata_filepath'], 'rb').read(); c = struct.unpack(f'<{w * h}H', raw)
    pa, sa = attrs(l['primary_tileset']), attrs(l['secondary_tileset'])
    def beh(v):                                                                   # noqa: E306
        k = v & 1023; return (pa[k] if k < 512 else sa[k - 512] if k - 512 < len(sa) else 0) & 0xFF
    occ = {(o['x'], o['y']) for o in d['object_events'] if 'ITEM' not in o.get('script', '') or True}
    sides = {j['direction'] for j in d['connections'] if j['direction'] in ('left', 'right', 'up', 'down')}

    def out(x, y): return (x < 0 and 'left' in sides) or (x >= w and 'right' in sides) or (y < 0 and 'up' in sides) or (y >= h and 'down' in sides)

    def moves(s):
        x, y, sf, el = s
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nx, ny = x + dx, y + dy
            if out(nx, ny): yield 'OUT'; continue
            if not (0 <= nx < w and 0 <= ny < h) or (nx, ny) in occ: continue
            v = c[nx + ny * w]; b = beh(v); ne = v >> 12
            if v & 0xC00: continue
            if b in CURRENT and sf:                                               # carried on to the end of the current
                cx, cy = nx, ny
                while 0 <= cx < w and 0 <= cy < h and beh(c[cx + cy * w]) in CURRENT:
                    ddx, ddy = CURRENT[beh(c[cx + cy * w])]; tx, ty = cx + ddx, cy + ddy
                    if out(tx, ty): break
                    if not (0 <= tx < w and 0 <= ty < h) or c[tx + ty * w] & 0xC00: break
                    cx, cy = tx, ty
                yield (cx, cy, True, 1); continue
            mis = el != 0 and ne not in (0, 15) and ne != el
            if mis:
                if not sf and el == 3 and b in SURF: yield (nx, ny, True, ne)
                elif sf and ne == 3: yield (nx, ny, False, 3)
                continue
            if b in LEDGE and not sf:
                if LEDGE[b] == (dx, dy): yield (nx + dx, ny + dy, False, el)      # jump over
                continue
            if sf and b not in SURF: continue
            yield (nx, ny, sf, el if ne == 15 else ne)

    starts = set()
    for y in range(h):
        for x in range(w):
            v = c[x + y * w]
            if v & 0xC00 or (x, y) in occ: continue
            edge = (x == 0 and 'left' in sides) or (x == w - 1 and 'right' in sides) or (y == 0 and 'up' in sides) or (y == h - 1 and 'down' in sides)
            if edge: starts.add((x, y, beh(v) in SURF, v >> 12))
    seen = set(starts); q = collections.deque(starts); g = collections.defaultdict(set); exits = set()
    while q:
        s = q.popleft()
        for t in moves(s):
            if t == 'OUT': exits.add(s); continue
            g[t].add(s)
            if t not in seen: seen.add(t); q.append(t)
    back = set(exits); q = collections.deque(exits)
    while q:
        s = q.popleft()
        for p in g[s]:
            if p not in back: back.add(p); q.append(p)
    traps = sorted(seen - back)
    land = sum(1 for s in seen if not s[2])
    print(f'{m}: {len(seen)} states reached from the joins ({land} on foot), {len(traps)} that cannot get back to a join'
          + (': ' + ', '.join(f'{x},{y}{" surfing" if sf else ""}' for x, y, sf, _ in traps[:12]) if traps else ''))
    return traps


bad = [m for m in ('SeviiSeaRouteA', 'SeviiSeaRouteB', 'SeviiSeaRouteC', 'SeviiSeaRouteC2', 'SeviiSeaRouteD2', 'SeviiSeaRouteD') if check(m)]
sys.exit(1 if bad else 0)
