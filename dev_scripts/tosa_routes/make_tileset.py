"""gTileset_TosaRoutes: one second tileset for Tosa's in-between routes, put together only from pieces the game already has.
usage: python -B make_tileset.py [--write]        run once (it refuses when the tileset is registered)

  guests   whatever Changu City, the airport, Juran City, the Industrial Park and Challenger Gate show across a join, under the same
           numbers and tile slots, so nothing flickers when you walk over it
  extras   fences, hay, crops, benches, logs, bridges, reeds, notice boards, lamps, the tent and the wood's mouth, listed in pieces.json
"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(HERE, '..', '..')); sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'galangal'))
import tslib
S = {}
def src(n):
    if n not in S: S[n] = tslib.Set('secondary/' + n)
    return S[n]
rr = lambda a, b: list(range(a, b + 1))
CLEAR = tuple(tuple([0] * 8) for _ in range(8))
GUESTS = [('changu_city', [0x203, *rr(0x208, 0x20C), 0x213, 0x214, *rr(0x210, 0x212), 0x216, 0x217, *rr(0x218, 0x21A), 0x21C, 0x21E, 0x21F, 0x23E, 0x2DF, 0x224, 0x226, 0x243, 0x24D, 0x2C0, 0x2C1, 0x2C2, *rr(0x2C8, 0x2CB), *rr(0x2D0, 0x2D4), 0x2DC]),
          ('tosa_port', [*rr(0x290, 0x292), *rr(0x298, 0x29A), *rr(0x2A0, 0x2A2), *rr(0x2A8, 0x2AA), *rr(0x2B0, 0x2B2)])]
EXTRAS = [  # name, source, ids
    ('fence', 'pinestamp_allotments', [0x2A8, 0x2A9, 0x2AA, 0x2AB, 0x2B0, 0x2B1]), ('bale', 'pinestamp_allotments', [0x298, 0x299, 0x2A0, 0x2A1]),
    ('crop', 'pinestamp_allotments', [0x206, 0x207, 0x208, 0x20E, 0x20F, 0x210, 0x216, 0x217, 0x218, 0x21E, 0x21F, *rr(0x222, 0x235), 0x238, *rr(0x23B, 0x240), 0x242, 0x244, 0x245]),
    ('barrel', 'pinestamp_allotments', [0x269]),
    ('bench', 'tosa_reserve', rr(0x300, 0x30D)), ('log', 'tosa_reserve', [*rr(0x310, 0x317), 0x31E, 0x31F]),
    ('bridge', 'tosa_reserve_shrines', [0x325, 0x32D, 0x3B0, 0x326, 0x32E, 0x3B1]), ('bridge_we', 'tosa_reserve', [*rr(0x318, 0x31D), *rr(0x320, 0x324), *rr(0x328, 0x32C)]),
    ('reed', 'tosa_reserve', rr(0x330, 0x334)), ('board', 'tosa_reserve', [0x355, 0x356, 0x357, 0x35D, 0x35E, 0x35F]),
    ('lamp', 'juran_city', [0x205, 0x21E, 0x302, 0x2ED, 0x341]), ('barrier', 'tosa_port', [0x2E6, 0x2E7, 0x2E8, *rr(0x2EC, 0x2F5), 0x32E, 0x32F, 0x33E, 0x33F]),
    ('deck', 'tosa_port', rr(0x3D8, 0x3EB)), ('mouth', 'galangal', [*rr(0x204, 0x20B), 0x21D, 0x21E, *rr(0x224, 0x242)]), ('tent', 'galangal', [*rr(0x20C, 0x211), *rr(0x214, 0x218)]),
]


def build():
    out = tslib.Set.__new__(tslib.Set); base = src('changu_city'); g = tslib.general()
    out.rel = 'secondary/tosa_routes'; out.dir = os.path.join(tslib.TS, out.rel); out.secondary = True; out.base = 512; out.png_pal = base.png_pal
    out.tiles = [CLEAR] * 512; out.mt = [[0] * 8 for _ in range(512)]; out.at = [0] * 512; taken = {}
    pals = {i: ([None] * 16) for i in range(6, 13)}; fixed = {}
    # colours: guests keep their palette numbers, so theirs come first
    def cols(s, e, t):
        n = e & 1023; return {v for r in (s.tile(n) if n >= 512 else g.tile(n)) for v in r} - {0}
    for n, ids in GUESTS:
        s = src(n)
        for i in ids:
            e, a = s.meta(i); assert any(e), (n, hex(i))
            for q in e:
                t, p = q & 1023, q >> 12
                if t >= 512:
                    if t in taken and out.tiles[t - 512] != s.tile(t): print('slot clash', n, hex(i), hex(t)); continue
                    out.tiles[t - 512] = s.tile(t); taken[t] = 1
                if p >= 6 and (t >= 512 or any(map(any, g.tile(t)))):
                    for v in cols(s, q, t):
                        c = s.pals[p][v]; assert pals[p][v] in (None, c), (n, hex(i), p, v); pals[p][v] = c
            out.mt[i - 512] = list(e); out.at[i - 512] = a
    print('guests:', len(taken), 'tiles; palettes', {p: sum(x is not None for x in v) for p, v in pals.items()})
    # extras: every (source, palette) needs its colours somewhere; big ones first
    need = {}
    for name, n, ids in EXTRAS:
        s = src(n)
        for i in ids:
            e, _ = s.meta(i); assert any(e), (name, hex(i))
            for q in e:
                if q >> 12 >= 6: need.setdefault((n, q >> 12, name), set()).update(cols(s, q, q & 1023))
    where = {}
    def cost(p, want): have = {c for c in pals[p][1:] if c}; return len(want - have), 15 - len(have)
    for k in sorted(need, key=lambda k: -len({src(k[0]).pals[k[1]][v] for v in need[k]})):
        want = {src(k[0]).pals[k[1]][v] for v in need[k]}; best = sorted((cost(p, want)[0], p) for p in pals if cost(p, want)[0] <= cost(p, want)[1])
        if not best: raise SystemExit('no palette room for %s: %d colours; %s' % (k, len(want), {p: cost(p, want) for p in pals}))
        p = best[0][1]; where[k] = p
        for c in sorted(want - {c for c in pals[p][1:] if c}): pals[p][pals[p].index(None, 1)] = c
    print('palettes', {p: sum(x is not None for x in v[1:]) for p, v in pals.items()}); print({('%s %d %s' % k): p for k, p in where.items()})
    index = {}
    for t in taken:
        for f, k in tslib.flips(out.tiles[t - 512]): index.setdefault(f, (t, k))
    spare = [t for t in range(513, 1024) if t not in taken]; free = [i for i in range(0x200, 0x400) if not any(out.mt[i - 512])]; ids = {}
    # extras keep their old number when it is free and unclaimed, else take the first spare one
    for name, n, lst in EXTRAS:
        s = src(n)
        for i in lst:
            e, a = s.meta(i); o = []
            for q in e:
                t, f, p = q & 1023, q >> 10 & 3, q >> 12
                if p < 6:
                    if t < 512: o.append(q); continue
                    px, np = s.tile(t), p
                else:
                    raw = s.tile(t) if t >= 512 else g.tile(t); np = where[n, p, name]
                    if not any(map(any, raw)): o.append(0); continue
                    m = {v: (pals[np].index(s.pals[p][v], 1) if v else 0) for r in raw for v in r}; px = tuple(tuple(m[v] for v in r) for r in raw)
                if px in index: t, k = index[px]
                else:
                    t, k = spare.pop(0), 0; out.tiles[t - 512] = px
                    for z, kk in tslib.flips(px): index.setdefault(z, (t, kk))
                o.append(t | (f ^ k) << 10 | np << 12)
            j = i if i in free else free[0]; free.remove(j); out.mt[j - 512] = o; out.at[j - 512] = a; ids['%s:%03X' % (name, i)] = j
    print('tiles left', len(spare), 'metatiles left', len(free))
    out.pals = [list(g.pals[i]) if i < 6 or i > 12 else [c or (0, 0, 0) for c in pals[i]] for i in range(16)]
    return out, ids


if __name__ == '__main__':
    out, ids = build()
    # proof: every extra looks exactly like the piece it came from
    def look(s, e):
        g = tslib.general(); r = []
        for k, q in enumerate(e):
            t = s.tile(q & 1023) if q & 1023 >= 512 else g.tile(q & 1023); f = q >> 10 & 3; t = [x[::-1] if f & 1 else x for x in (t[::-1] if f & 2 else t)]; pal = (s if q >> 12 >= 6 else g).pals[q >> 12]
            r.append(tuple(tuple(pal[v] if v else None for v in x) for x in t))
        return r
    bad = [k for name, n, lst in EXTRAS for i in lst for k in ['%s:%03X' % (name, i)] if look(out, out.mt[ids[k] - 512]) != look(src(n), src(n).meta(i)[0])]
    bad += [(n, hex(i)) for n, l in GUESTS for i in l if look(out, out.mt[i - 512]) != look(src(n), src(n).meta(i)[0])]
    print('look different:', bad)
    if '--write' in sys.argv:
        os.makedirs(os.path.join(out.dir, 'palettes'), exist_ok=True); out.save(); json.dump(ids, open(os.path.join(HERE, 'pieces.json'), 'w'), indent=0)
        print('registered', tslib.register('TosaRoutes', 'secondary/tosa_routes', "The routes between Tosa's towns: dev_scripts/tosa_routes/make_tileset.py"))
