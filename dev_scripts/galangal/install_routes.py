"""The woods' two mouths on the routes, as mocked in galangal_3_route304/305 (26 December 2026).

Route 305's west end and Route 304's east end become a band of trees with the road running into a dark gap; the gap's edge column
is an arrow warp into Galangal Forest (west on 305, east on 304). The joins to the forest map go.
The dark gap is art.py's mouth0-3 in General's palette 2, less its speckle (see pack): four tiles go into gTileset_TosaPort's
last free tile slots and six metatiles (mouth0-3, and mouth3 as a west and an east arrow warp) into its highest free metatile slots, so sessions that take
the lowest free slots don't meet these.

usage: .venv/bin/python -B dev_scripts/galangal/install_routes.py [--write]
Without --write it reports the slots and what each route's cells become. Don't rerun --write after editing the routes in Porymap.
"""
import os, sys, json, glob, re
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import tslib
from tslib import MB
import art, forest as FO
import routes_mock as RM
ROOT = tslib.ROOT; REL = 'secondary/tosa_port'
ANIM = set(range(224, 228)) | set(range(496, 512))        # Slateport balloons; door frames are drawn over 496-511


def used(ts):
    """TosaPort metatile ids any layout, label or dev kit names, and tile numbers any of its metatiles use"""
    mids = set()
    for l in tslib.layouts()['layouts']:
        if l and l['secondary_tileset'] == 'gTileset_TosaPort':
            for r in tslib.read_bin(l['blockdata_filepath'], l['width']) + tslib.read_bin(l['border_filepath'], 2):
                mids |= {v & 1023 for v in r}
    for m in re.finditer(r'METATILE_TosaPort_\w+\s+0x([0-9A-Fa-f]+)', open(os.path.join(ROOT, 'include', 'constants', 'metatile_labels.h')).read()):
        mids.add(int(m.group(1), 16))
    for f in glob.glob(os.path.join(ROOT, 'dev_scripts', '**', 'kit*.json'), recursive=True):
        s = open(f).read()
        if 'tosa' in s.lower() or 'TosaPort' in s:
            mids |= {int(v, 16) for v in re.findall(r'"0x([0-9A-Fa-f]{3})"', s) if 0x200 <= int(v, 16) < 0x400}
    tiles = set()
    for i, (m, a) in enumerate(zip(ts.mt, ts.at)):
        if any(m) or a or (i + 512) in mids: tiles |= {e & 1023 for e in m}
    return mids, tiles


def slots(ts, need_mt, need_tiles):
    mids, tiles = used(ts)
    free_mt = [i + 512 for i, (m, a) in enumerate(zip(ts.mt, ts.at)) if not any(m) and not a and (i + 512) not in mids]
    free_t = [t for t in range(513, 512 + len(ts.tiles)) if t not in tiles and t - 512 not in ANIM]      # leftovers no metatile draws
    return free_mt, free_t


RAMP = [12, 13, 14, 15, 3, 4]          # palette 2's grass ramp, light to dark (art.mouth)
SOLID3 = 353                            # a General tile of index 3 only: mouth3, flat


def pack(ts):
    """add mouth0-3 (and the two warps) -> {name: metatile id}.
    Tosa Port has only four spare tiles (26 Dec 2026), so this is art.py's mouth without its speckle: mouth0 is General's grass
    (tiles 2 and 3), mouth1 and mouth2 the same two tiles shaded one and two steps down the ramp, mouth3 one flat shade"""
    g = tslib.general(); shade = lambda t, k: tuple(tuple(RAMP[min(5, RAMP.index(i) + k)] if i in RAMP else i for i in r) for r in g.tile(t))
    free_mt, free_t = slots(ts, 6, 4)
    print('TosaPort free: %d metatiles, %d tiles; need 6 and 4' % (len(free_mt), len(free_t)))
    assert len(free_mt) >= 6 and len(free_t) >= 4
    tn = {}
    for (t, k), slot in zip(((2, 1), (3, 1), (2, 2), (3, 2)), free_t[-4:]):
        ts.tiles[slot - 512] = shade(t, k); tn[t, k] = slot
    e = lambda t: t | 2 << 12
    quads = {0: [e(2), e(3), e(3), e(2)], 1: [e(tn[2, 1]), e(tn[3, 1]), e(tn[3, 1]), e(tn[2, 1])],
             2: [e(tn[2, 2]), e(tn[3, 2]), e(tn[3, 2]), e(tn[2, 2])], 3: [e(SOLID3)] * 4}
    ids = {}; names = ['mouth0', 'mouth1', 'mouth2', 'mouth3', 'mouth3_west_warp', 'mouth3_east_warp']
    beh = [MB['MB_NORMAL']] * 4 + [MB['MB_WEST_ARROW_WARP'], MB['MB_EAST_ARROW_WARP']]
    for name, mid, b in zip(names, free_mt[-6:], beh):
        ts.mt[mid - 512] = quads[int(name[5])] + [0, 0, 0, 0]; ts.at[mid - 512] = b      # NORMAL, art in the bottom layer
        ids[name] = mid
    return ids


def lay(ids):
    """-> {route: rows of cells}"""
    out = {}
    for m, x0, x1, rows, dark, end, warpx, wname in (('Route305', 0, 7, (16, 17), range(0, 8), (8, (0x118, 0x128)), 0, 'mouth3_west_warp'),
                                                     ('Route304', 42, 49, (14, 15), range(49, 41, -1), (41, (0x11A, 0x12A)), 49, 'mouth3_east_warp')):
        j = json.load(open(os.path.join(ROOT, 'data', 'maps', m, 'map.json')))
        l = next(l for l in tslib.layouts()['layouts'] if l and l['id'] == j['layout']); g = tslib.read_bin(l['blockdata_filepath'], l['width'])
        ids_only = [[v & 1023 for v in r] for r in g]
        RM.band(ids_only, x0, x1, rows, dark)
        for y, v in zip(rows, end[1]): ids_only[y][end[0]] = v
        new = [r[:] for r in g]
        for y in range(len(g)):
            for x in range(len(g[0])):
                v = ids_only[y][x]
                if isinstance(v, tuple): v = ids[v[1]] if x != warpx else ids[wname]
                if v == g[y][x] & 1023: continue
                walk = isinstance(ids_only[y][x], tuple) or x == end[0] and y in rows
                new[y][x] = v | (0 if walk else 1) << 10 | (3 if walk else 0) << 12
        out[m] = (l, j, new, [(warpx, y) for y in rows])
    return out


if __name__ == '__main__':
    ts = tslib.Set(REL); ids = pack(ts); print(ids)
    out = lay(ids)
    for m, (l, j, new, warps) in out.items():
        g = tslib.read_bin(l['blockdata_filepath'], l['width'])
        ch = [(x, y) for y in range(len(g)) for x in range(len(g[0])) if g[y][x] != new[y][x]]
        objs = [(o['x'], o['y'], o['graphics_id']) for o in j['object_events'] if (o['x'], o['y']) in ch and (new[o['y']][o['x']] >> 10 & 3)]
        print(m, 'cells changed', len(ch), 'x %d-%d' % (min(c[0] for c in ch), max(c[0] for c in ch)), 'people now on trees', objs, 'warps', warps)
    if '--write' in sys.argv:
        ts.save()
        dest = {'Route305': (0, 1), 'Route304': (2, 3)}
        for m, (l, j, new, warps) in out.items():
            tslib.write_bin(l['blockdata_filepath'], new)
            j['connections'] = [c for c in (j['connections'] or []) if c['map'] != 'MAP_GALANGAL_FOREST'] or None
            j['warp_events'] = [w for w in j['warp_events'] if w['dest_map'] != 'MAP_GALANGAL_FOREST'] + \
                [{'x': x, 'y': y, 'elevation': 0, 'dest_map': 'MAP_GALANGAL_FOREST', 'dest_warp_id': str(d)} for (x, y), d in zip(warps, dest[m])]
            open(os.path.join(ROOT, 'data', 'maps', m, 'map.json'), 'w').write(json.dumps(j, indent=2, ensure_ascii=False) + '\n')
        print('wrote')
