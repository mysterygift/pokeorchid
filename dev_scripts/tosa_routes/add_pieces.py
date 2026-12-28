"""Adds pieces the game already has to an installed second tileset, in its empty numbers, tile slots and palettes. Nothing is redrawn.
usage: add_pieces.py <tileset folder> [--write]      run once per tileset (it refuses when pieces_<folder>.json is there)"""
import sys, os, json, make_tileset as mk
from make_tileset import tslib, src, HERE
WANT = {'bura_city': ['fence', 'bench', 'log']}


def look(s, e):
    g = tslib.general(); r = []
    for q in e:
        t = s.tile(q & 1023) if q & 1023 >= 512 else g.tile(q & 1023); f = q >> 10 & 3; t = [x[::-1] if f & 1 else x for x in (t[::-1] if f & 2 else t)]; pal = (s if q >> 12 >= 6 else g).pals[q >> 12]
        r.append(tuple(tuple(pal[v] if v else None for v in x) for x in t))
    return r


if __name__ == '__main__':
    n = sys.argv[1]; path = os.path.join(HERE, 'pieces_%s.json' % n)
    if os.path.exists(path): raise SystemExit('already added')
    o = tslib.Set('secondary/' + n); g = tslib.general(); before = [look(o, e) for e in o.mt]
    while len(o.mt) < 512: o.mt.append([0] * 8); o.at.append(0)
    while len(o.tiles) < 512: o.tiles.append(mk.CLEAR)
    used = {q & 1023 for e in o.mt for q in e}; spare = [t for t in range(513, 1024) if t not in used and not any(map(any, o.tiles[t - 512]))]; free = [i for i in range(0x200, 0x400) if not any(o.mt[i - 512]) and not o.at[i - 512]]
    busy = {q >> 12 for e in o.mt for q in e if q & 1023}; pals = {p: [None] * 16 for p in range(6, 13) if p not in busy}; print('free tiles', len(spare), 'numbers', len(free), 'palettes', list(pals))
    ids = {}; index = {}
    for name, sn, lst in [x for x in mk.EXTRAS if x[0] in WANT[n]]:
        s = src(sn); ways = {}
        for i in lst:
            for q in s.meta(i)[0]:
                if q >> 12 >= 6:
                    t = q & 1023; ways.setdefault(q >> 12, set()).update({s.pals[q >> 12][v] for r in (s.tile(t) if t >= 512 else g.tile(t)) for v in r if v})
        at = {}
        for k, want in ways.items():
            fit = sorted((len(want - set(p)), a) for a, p in pals.items() if len(want - set(p)) <= p[1:].count(None)); at[k] = fit[0][1]
            for c in sorted(want - set(pals[at[k]])): pals[at[k]][pals[at[k]].index(None, 1)] = c
        for i in lst:
            e, a = s.meta(i); out = []
            for q in e:
                t, f, p = q & 1023, q >> 10 & 3, q >> 12
                if p < 6 and t < 512: out.append(q); continue
                raw = s.tile(t) if t >= 512 else g.tile(t)
                if not any(map(any, raw)): out.append(0); continue
                np = p if p < 6 else at[p]; px = raw if p < 6 else tuple(tuple(pals[np].index(s.pals[p][v], 1) if v else 0 for v in r) for r in raw)
                if px in index: t, k = index[px]
                else:
                    t, k = spare.pop(0), 0; o.tiles[t - 512] = px
                    for z, kk in tslib.flips(px): index.setdefault(z, (t, kk))
                out.append(t | (f ^ k) << 10 | np << 12)
            j = free.pop(); o.mt[j - 512] = out; o.at[j - 512] = a; ids['%s:%03X' % (name, i)] = j
    for p, v in pals.items(): o.pals[p] = [c or (0, 0, 0) for c in v] if any(v) else o.pals[p]
    print('changed old pieces', [hex(512 + i) for i, b in enumerate(before) if any(o.mt[i]) and 512 + i not in ids.values() and look(o, o.mt[i]) != b], 'look different', [k for name, sn, lst in mk.EXTRAS if name in WANT[n] for i in lst for k in ['%s:%03X' % (name, i)] if look(o, o.mt[ids[k] - 512]) != look(src(sn), src(sn).meta(i)[0])])
    print('left: tiles', len(spare), 'numbers', len(free))
    if '--write' in sys.argv: o.save(); json.dump(ids, open(path, 'w'), indent=0)
