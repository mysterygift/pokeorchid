"""Where two joined maps have different second tilesets, the game draws the neighbour's edge with the wrong one. This works out which squares that
touches, and checks that both tilesets draw each of them the same, down to tile and palette numbers (the old picture stays up while walking across).

The cure: gTileset_Tiksi holds the squares of a town that can be seen from a route, under the same numbers. Squares whose number, tiles or palette are
already taken get a copy under a spare number, and the town's map uses the copy near that edge. guests.json lists them, and tileset.py reads it.

usage: .venv/bin/python -B dev_scripts/tiksi/seams.py           checks every join between Tiksi's outdoor maps
       .venv/bin/python -B dev_scripts/tiksi/seams.py --plan    works out guests.json again and puts the copies on the towns' maps. Then run
                                                                tileset.py --install. Needed when Ube's or Furong's edge is redrawn

Cacti (25 December 2026): dev_scripts/tiksi_cacti/install.py patches the cacti into gTileset_Tiksi and gTileset_TiksiDesert (metatiles 0x207,
0x20B-0x20F, tiles after the last used one, palettes 08 / 06 indices 5-8 and 10-15) and onto Route 403 and the West Face. Writing a route's map.bin here
rewrites them from scratch, so run `.venv/bin/python -B dev_scripts/tiksi_cacti/install.py --write` again afterwards.
"""
import json, os, struct, sys
from tk import ROOT, layouts

NEAR = 8, 6                                                      # how far the screen reaches from the player, with a square to spare for scrolling


def layout(m):
    l = layouts()[json.load(open(f'{ROOT}/data/maps/{m}/map.json'))['layout']]; b = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read()
    return l, struct.unpack('<%dH' % (len(b) // 2), b)


def joins(m):
    """[(neighbour, dx, dy)]: the neighbour's square x, y is m's x + dx, y + dy"""
    l, _ = layout(m); o = []
    for c in json.load(open(f'{ROOT}/data/maps/{m}/map.json'))['connections'] or []:
        n = NAMES.get(c['map']); k = c['offset']
        if not n or c['direction'] not in ('up', 'down', 'left', 'right'): continue
        q, _ = layout(n); o.append((n, *{'up': (k, -q['height']), 'down': (k, l['height']), 'left': (-q['width'], k), 'right': (l['width'], k)}[c['direction']]))
    return o


def seen(m, n, dx, dy):
    """the squares of n that can be on screen while the player stands on m"""
    l, v = layout(m); q, _ = layout(n); w, h = l['width'], l['height']; o = set()
    for y in range(h):
        for x in range(w):
            if v[y * w + x] >> 10 & 3: continue
            a, b = x - dx, y - dy
            if -NEAR[0] <= a < q['width'] + NEAR[0] and -NEAR[1] <= b < q['height'] + NEAR[1]:
                o |= {(i, j) for i in range(max(0, a - NEAR[0]), min(q['width'], a + NEAR[0] + 1)) for j in range(max(0, b - NEAR[1]), min(q['height'], b + NEAR[1] + 1))}
    return o


NAMES = {d['id']: d['name'] for m in json.load(open(ROOT + '/data/maps/map_groups.json'))['gMapGroup_Tiksi'] for d in [json.load(open(f'{ROOT}/data/maps/{m}/map.json'))]}


def load(name):
    """what the game has in memory for one second tileset: entries, tiles and palettes as numbers"""
    import tsio
    folder = {'gTileset_Tiksi': ('tiksi', 'tiksi'), 'gTileset_TiksiDesert': ('tiksi_desert', 'tiksi_desert'), 'gTileset_TiksiNorth': ('tiksi_north', 'tiksi_north'), 'gTileset_DrakeCamp': ('drake_camp', 'drake_camp'), 'gTileset_TiksiSnow': ('tiksi_snow', 'tiksi_snow'), 'gTileset_Dewford_Tiksi': ('dewford', 'dewford_tiksi'), 'gTileset_UbeCity_Tiksi': ('ube_city', 'ube_city_tiksi'),
              'gTileset_Lavaridge_Tiksi': ('lavaridge', 'lavaridge_tiksi'), 'gTileset_Lilycove_Tiksi': ('lilycove', 'lilycove_tiksi'), 'gTileset_TanobyDelta_Tiksi': ('tanoby_delta', 'tanoby_delta_tiksi')}.get(name)
    if not folder: return None
    t = tsio.Tileset('secondary/' + folder[0]); return t, [tsio.load_pal(f'{ROOT}/data/tilesets/secondary/{folder[1]}/palettes/{n:02d}.pal') for n in range(16)]


def same(a, b, m):
    if m < 512: return True
    (s, p), (t, q) = a, b; e = [tuple(z.metatiles[m - 512]) if m - 512 < len(z.metatiles) else None for z in (s, t)]
    if e[0] != e[1] or e[0] is None: return False
    for k in e[0]:
        n, c = k & 1023, k >> 12
        if n >= 512:
            g = [z.tiles[n - 512] if n - 512 < len(z.tiles) else None for z in (s, t)]
            if g[0] != g[1]: return False
            used = {v for r in g[0] for v in r} - {0}
        else: used = set(range(1, 16))
        if c > 5 and any(tuple(p[c][v]) != tuple(q[c][v]) for v in used): return False
    return True


TOWNS = {'ube_city': ('UbeCity', 0x3F0, {12: 1}), 'dewford': ('FurongVillage', 0x3D9, {11: 1, 8: 2})}   # map, first spare number, palettes General has too
GUESTS = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'guests.json')


def plan():
    old = json.load(open(GUESTS)) if os.path.exists(GUESTS) else {}; out = {}
    for t, (m, spare, pals) in TOWNS.items():
        l, v = layout(m); v = list(v); w = l['width']; copies = {int(k): n for k, n in old.get(t, {}).get('copies', {}).items()}; back = {n: k for k, n in copies.items()}
        mt = open(f'{ROOT}/data/tilesets/secondary/{t}/metatiles.bin', 'rb').read(); ent = lambda i: struct.unpack_from('<8H', mt, (i - 512) * 16)
        sq = set().union(*(seen(r, n, dx, dy) for r in NAMES.values() if layout(r)[0]['secondary_tileset'] == 'gTileset_Tiksi' for n, dx, dy in joins(r) if n == m)); shown = set()
        for x, y in sorted(sq, key=lambda p: p[::-1]):
            e = v[y * w + x]; i = back.get(e & 1023, e & 1023)
            if i < 512: continue
            if i < 0x2C0 or any(k >> 12 in pals for k in ent(i)):
                if i not in copies: copies[i] = spare + len(copies)
                v[y * w + x] = e & ~1023 | copies[i]; shown.add(copies[i])
            else: shown.add(i)
        if copies and max(copies.values()) > 0x3FF: sys.exit('no spare numbers left in ' + t)
        for k, e in enumerate(v):                                    # a copy whose colours differ a little is used all over the town
            if t == 'dewford' and e & 1023 == 0x23A: v[k] = e & ~1023 | copies[0x23A]
        open(os.path.join(ROOT, l['blockdata_filepath']), 'wb').write(struct.pack('<%dH' % len(v), *v))
        out[t] = {'copies': copies, 'shown': sorted(shown)}; print(m, len(copies), 'copies,', len(shown), 'squares shown from the routes')
    json.dump(out, open(GUESTS, 'w'), indent=1)


def main():
    bad = 0
    for m in sorted(NAMES.values()):
        for n, dx, dy in joins(m):
            (l, v), (k, u) = layout(m), layout(n)
            if l['secondary_tileset'] == k['secondary_tileset']: continue
            a, b = load(l['secondary_tileset']), load(k['secondary_tileset'])
            if not a or not b: print(m, '->', n, 'not checked:', l['secondary_tileset'], k['secondary_tileset']); continue
            ids = {}
            for x, y in seen(m, n, dx, dy):
                i = u[y * k['width'] + x] & 1023
                if not same(a, b, i): ids.setdefault(i, []).append((x, y))
            print(m, 'sees', n + ':', 'ok' if not ids else {hex(i): len(p) for i, p in sorted(ids.items())}); bad += len(ids)
    return bad


if __name__ == '__main__': sys.exit(plan() if '--plan' in sys.argv else bool(main()))
