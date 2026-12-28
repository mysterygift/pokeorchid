"""Looks for pieces cut in half and pieces on the wrong layer on the maps this folder has laid.
halves.py            1. pairs of neighbouring squares found on no other map in the game (as they were before this work)
                     2. every tree square: tip over crown over trunk, side by side, and the tip's top half drawn above people
"""
from wild import *
import subprocess, struct, collections
MAPS = ['Route302', 'Route305', 'Route306', 'Route308', 'Route309', 'Route310', 'DampPath', 'NorthTosaReserve', 'SouthTosaReserve2', 'SouthTosaReserve3', 'EastTosaReserve', 'EastTosaReserve3', 'Route311_West', 'Route311_East', 'Route312', 'Route313', 'Route314']
BASE = 'a5e3530b65'; show = lambda p: subprocess.run(['git', 'show', '%s:%s' % (BASE, p)], cwd=ROOT, capture_output=True).stdout
Lo = [l for l in json.loads(show('data/layouts/layouts.json'))['layouts'] if l]; Ln = {l['id']: l for l in json.load(open(ROOT + '/data/layouts/layouts.json'))['layouts'] if l}
mine = {json.load(open(ROOT + '/data/maps/%s/map.json' % n))['layout']: n for n in MAPS}
def cells(b, w, h): v = struct.unpack('<%dH' % (len(b) // 2), b); return [[c & 1023 for c in v[y * w:(y + 1) * w]] for y in range(h)]
seen = collections.Counter()
key = lambda v, ts: v if v < 512 else (ts, v)
def pairs(g, w, h, ts):
    for y in range(h):
        for x in range(w):
            if x + 1 < w: yield ('H', key(g[y][x], ts), key(g[y][x + 1], ts)), (x, y)
            if y + 1 < h: yield ('V', key(g[y][x], ts), key(g[y + 1][x], ts)), (x, y)
for l in Lo:
    if l['primary_tileset'] != 'gTileset_General' or l['id'] in mine and not mine[l['id']].endswith(('Reserve', 'Reserve2', 'Reserve3')): continue
    try: b = open(ROOT + '/' + l['blockdata_filepath'], 'rb').read() if l['id'] not in mine else show(l['blockdata_filepath']); g = cells(b, l['width'], l['height'])
    except Exception: continue
    for p, _ in pairs(g, l['width'], l['height'], l['secondary_tileset']): seen[p] += 1
h = lambda v: '%03X' % v if isinstance(v, int) else '%s:%03X' % (v[0][9:], v[1])
if __name__ == "__main__":
    for lid, n in mine.items():
        l = Ln[lid]; w, hh, ts = l['width'], l['height'], l['secondary_tileset']; g = cells(open(ROOT + '/' + l['blockdata_filepath'], 'rb').read(), w, hh); odd = collections.defaultdict(list)
        for p, q in pairs(g, w, hh, ts):
            if seen[p] == 0: odd[p].append(q)
        print('=====', n, ts, len(odd), 'new pairs'); print('  '.join('%s %s-%s x%d @%s' % (p[0], h(p[1]), h(p[2]), len(q), q[0]) for p, q in sorted(odd.items(), key=lambda t: -len(t[1])) if isinstance(p[1], int) and isinstance(p[2], int)))
    print('\n######## pieces cut in half')
    L2 = {0x1D4, 0x1D6}; R2 = {0x1D5, 0x1D7}
    for lid, n in mine.items():
        l = Ln[lid]; w, hh, ts = l['width'], l['height'], l['secondary_tileset']; g = cells(open(ROOT + '/' + l['blockdata_filepath'], 'rb').read(), w, hh); g = [[{0x207: 0x1DD, 0x20C: 0x1DC}.get(v, v) if ts == 'gTileset_TosaReserve' else v for v in r] for r in g]; I = lambda x, y: g[y][x] if 0 <= x < w and 0 <= y < hh else None   # a grotto's seam is still two tree feet
        old = mine[lid].endswith(('Reserve', 'Reserve2', 'Reserve3')) and cells(show(l['blockdata_filepath']), w, hh); bad = []
        for y in range(hh):
            for x in range(w):
                v = g[y][x]; e = lambda why: bad.append((why, x, y, '%03X' % v)) if not (old and old[y][x] == v and all(0 <= x + i < w and 0 <= y + j < hh and old[y + j][x + i] == I(x + i, y + j) for i, j in ((0, 1), (1, 0), (0, -1), (-1, 0)) if I(x + i, y + j) is not None)) else None
                for a, b in ((L2, R2), ({0x1DC, 0x1F3}, {0x1DD, 0x1F2}), ({0x1E4}, {0x1E5}), ({0x1CE, 0x1C6}, {0x1CF, 0x1C7, 0x1F3})):
                    if v in a and I(x + 1, y) not in b | {None}: e('left half alone')
                    if v in b and not (v == 0x1F3 and 0x1CE in a) and I(x - 1, y) not in a | {None}: e('right half alone')
                if v in L2 | R2:
                    if I(x, y - 1) not in {None, 0x1CE, 0x1CF, 0x1C6, 0x1C7, 0x1E4, 0x1E5, 0x1F2, 0x1F3}: e('no tip')
                    if I(x, y + 1) not in {None, 0x1DC, 0x1DD, 0x1E4, 0x1E5, 0x1F2, 0x1F3}: e('no trunk')
                if v in (0x1CE, 0x1CF, 0x1C6, 0x1C7, 0x1E4, 0x1E5, 0x1F2, 0x1F3) and I(x, y + 1) not in L2 | R2 | {None}: e('tip over nothing')
                if v in (0x1DC, 0x1DD, 0x1E4, 0x1E5, 0x1F2, 0x1F3) and I(x, y - 1) not in L2 | R2 | {None}: e('trunk under nothing')
                if v in (0x0FD, 0x12E) and I(x, y + 1) not in (0x00E, 0x0F8, 0x0FC, None): e('small tip')
                if v in (0x00E, 0x0F8) and I(x, y - 1) not in (0x0FD, 0x12E, 0x0F8, None): e('small crown')
                if v in (0x00E, 0x0FC) and I(x, y + 1) not in (0x016, None): e('small trunk')
                for base, stop in ((0x118, {0x0CF, 0x0AF, 0x0A7}), (0x1D0, set())):
                    if v in {base + 8 * j + i for i in range(3) for j in range(3)}:
                        own = lambda q: q is None or q in {base + 8 * j + i for i in range(3) for j in range(3)} | {0x0CF, 0x0AF, 0x0A7, 0x0C7} or 0x118 <= q <= 0x12A or 0x1D0 <= q <= 0x1E2 and q not in L2 | R2 | {0x1DC, 0x1DD} or q > 511
                        i, j = (v - base) % 8, (v - base) // 8
                        if i > 0 and not own(I(x - 1, y)): e('path cut, west')
                        if i < 2 and not own(I(x + 1, y)): e('path cut, east')
                        if j > 0 and not own(I(x, y - 1)): e('path cut, north')
                        if j < 2 and not own(I(x, y + 1)): e('path cut, south')
        print('==', n, len(bad)); print('  ', bad[:60])
        o2 = collections.Counter(); at = {}
        for p, q in pairs(g, w, hh, ts):
            if seen[p] == 0 and (not isinstance(p[1], int) or not isinstance(p[2], int)): o2[p] += 1; at.setdefault(p, q)
        print('   secondary:', '  '.join('%s %s-%s x%d@%s' % (p[0], h(p[1]).split(':')[-1], h(p[2]).split(':')[-1], c, at[p]) for p, c in o2.most_common(400)) if ts != 'gTileset_TosaRoutes' else len(o2))
