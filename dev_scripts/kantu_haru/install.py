"""Install Kantu Falls' east side (all seven stages of the water plant) and the longer Route 304.

Each stage keeps its own cells wherever it differs from the plain layout; only the river's banks are worked out again for it, from
which of its squares can be Surfed on. Route 304 moves from gTileset_TosaPort to gTileset_Galangal, which already has the wood's
mouth; the Reserve's logs, stumps and mushrooms and the tree tips and trunks over the mouth's shade are added to it.
usage: python -B install.py [--write]      never again with --write after editing these maps in Porymap
"""
from lib import *
import kantu, route304, tslib, art
from tslib import MB, NORMAL, COVERED
WRITE = '--write' in sys.argv; S = '/private/tmp/claude-501/s/487875683413/scratchpad/'
SURF = {MB[n] for n in MB if n in ('MB_OCEAN_WATER', 'MB_DEEP_WATER', 'MB_INTERIOR_DEEP_WATER', 'MB_POND_WATER', 'MB_SOOTOPOLIS_DEEP_WATER', 'MB_UNUSED_SOOTOPOLIS_DEEP_WATER', 'MB_WATERFALL', 'MB_FAST_WATER')}
STAGES = ['', '_PEGS', '_DIGGING', '_BUILDING', '_WARM_RIVER', '_STOPPED', '_CENTRE']


def raw(lid): l = KR.L[lid]; return l, tslib.read_bin(l['blockdata_filepath'], l['width'])


def value(old, v, solid):
    """the cell's word: a changed square gets its collision and elevation from what it now is"""
    if old is not None and old & 1023 == v and (old >> 10 & 3 != 0) == bool(solid): return old
    if v in WET: return v | 1 << 12
    return v | (1 << 10 if solid else 3 << 12)


def do_kantu():
    m = kantu.build(); assert not m.check(), m.check()
    _, base = raw('LAYOUT_KANTU_FALLS'); new = [[value(base[y][x], m.g[y][x], m.solid[y][x]) for x in range(65)] for y in range(84)]
    out = {}
    for st in STAGES:
        l, g = raw('LAYOUT_KANTU_FALLS' + st); t = KR.TS(l['secondary_tileset'])
        o = [[new[y][x] if g[y][x] & 1023 == base[y][x] & 1023 else g[y][x] for x in range(65)] for y in range(84)]
        clash = [(x, y) for y in range(84) for x in range(65) if g[y][x] & 1023 != base[y][x] & 1023 and new[y][x] != base[y][x]]
        if st == '_WARM_RIVER':          # the river over its edge: the shore stands two squares further back, in place of loose squares of water
            for y, x0 in ((50, 39), (51, 37), (52, 36), (53, 36)):
                for x in range(x0, 44): o[y][x] = WATER | 1 << 12 if x < x0 + 2 else new[y][x] if g[y][x] & 1023 == WATER else o[y][x]
        wet = lambda x, y: t.at[o[y][x] & 1023] & 255 in SURF or o[y][x] & 1023 in WET | LOGS_
        redo = []
        for y in range(50, 83):
            for x in range(4, 65):
                v = o[y][x] & 1023
                if v not in (0x170, 0x188, 0x189, 0x18A, 0x190, 0x192, 0x198, 0x19A) or (x, y) == (21, 69) or 11 <= x <= 21 and y <= 59: continue
                n = lambda a, b: 0 <= a < 65 and not wet(a, b) and o[b][a] & 1023 not in ROCK
                U, L, R = n(x, y - 1), n(x - 1, y), n(x + 1, y)
                w = 0x188 if U and L else 0x18A if U and R else 0x189 if U else 0x190 if L else 0x192 if R else 0x198 if n(x - 1, y - 1) else 0x19A if n(x + 1, y - 1) else WATER
                if g[y][x] & 1023 != base[y][x] & 1023 and (y < 57 or v != 0x170) and x > 41: continue      # the stage's own ditch
                if w != v: redo.append((x, y, hex(v), hex(w))); o[y][x] = o[y][x] & ~1023 | w
        # every prop must be the same picture in this stage's own tileset
        b = KR.TS('gTileset_TosaReserveShrines'); bad = {hex(o[y][x] & 1023) for y in range(84) for x in range(65) if o[y][x] == new[y][x] and new[y][x] & 1023 >= 512 and t.img(o[y][x] & 1023).tobytes() != b.img(o[y][x] & 1023).tobytes()}
        print(st or 'plain', 'stage squares under mine', clash, 'banks redone', len(redo), redo[:6], 'pieces that differ', bad)
        out[st] = (l, o); KR.render(t, [r[30:] for r in o[38:]]).save(S + 'stage%s.png' % st)
    return out


LOGS_ = kantu.LOGS


def tiles304():
    s = tslib.Set('secondary/galangal'); g = tslib.general(); sh = tslib.Set('secondary/tosa_reserve_shrines')
    flips = tslib.flips; index = {}
    for i, t in enumerate(s.tiles): index.setdefault(t, i)
    free = [i for i, p in enumerate(s.pals) if 6 <= i < 13]; ids = {}
    used_pal = {e >> 12 for mt in s.mt for e in mt if e & 1023}
    def tile(t):
        for f, k in flips(t):
            if f in index: return 512 + index[f], k
        s.tiles.append(t); index[t] = len(s.tiles) - 1; return 512 + len(s.tiles) - 1, 0
    def pal(cols):
        for i in range(6, 13):
            if i in used_pal and list(s.pals[i]) == list(cols): return i
        for i in range(6, 13):
            if i not in used_pal: s.pals[i] = list(cols); used_pal.add(i); return i
        raise SystemExit('no palette left')
    def add(e, a):
        blank = [i for i, mt in enumerate(s.mt) if not any(mt) and i > 0]
        if blank and False: i = blank[0]; s.mt[i] = e; s.at[i] = a
        else: s.mt.append(e); s.at.append(a); i = len(s.mt) - 1
        return 512 + i
    def cp(v):
        e, a = sh.meta(v); o = []
        for w in e:
            t, f, p = w & 1023, w >> 10 & 3, w >> 12
            if t < 512 and p < 6: o.append(w); continue
            n, k = tile(sh.tile(t) if t >= 512 else g.tile(t)); o.append(n | (f ^ k) << 10 | (pal(sh.pals[p]) if p >= 6 else p) << 12)
        return add(o, a)
    lut = {}
    for i, c in enumerate(g.pals[2]):
        if i: lut.setdefault(tuple(c), i)
    def picture(im):
        px = im.load(); o = []
        for q in range(4):
            t = tuple(tuple(lut[px[(q & 1) * 8 + x, (q >> 1) * 8 + y][:3]] for x in range(8)) for y in range(8))
            n = next(((i, k) for f, k in flips(t) for i, gt in enumerate(g.tiles) if gt == f), None) or tile(t)
            o.append(n[0] | n[1] << 10 | 2 << 12)
        return o
    def mid(k):
        if k in ids: return ids[k]
        if k[0] == 'gTileset_TosaReserveShrines': ids[k] = cp(k[1])
        else:
            _, sh_, part, warp = k; mouth_img(k)
            bottom = picture(mouth_img(('mouth', sh_, part if part[:4] in ('foot', 'crow', 'unde') else 'plain', False)))
            tip = g.meta(0x1CE if part == 'tipL' else 0x1CF)[0][4:] if part[:3] == 'tip' else [0] * 4
            ids[k] = add(bottom + tip, (MB['MB_EAST_ARROW_WARP'] if warp else 0) | NORMAL << 12)
        return ids[k]
    return s, mid, ids


if __name__ == '__main__':
    ks = do_kantu()
    s, mid, ids = tiles304(); n0, t0 = len(s.mt), len(s.tiles)
    m = route304.build(); assert not m.check(), m.check()
    new = []
    for y in range(m.H):
        r = []
        for x in range(m.W):
            v = m.g[y][x]; w = v if isinstance(v, int) else mid(v)
            r.append(w | 1 << 12 if v in range(0x0C8, 0x0DB) and v in (0xC8, 0xC9, 0xCA, 0xD0, 0xD1, 0xD2, 0xD8, 0xD9, 0xDA) else value(None, w, m.solid[y][x]))
        new.append(r)
    print('galangal set: metatiles %d -> %d, tiles %d -> %d' % (n0, len(s.mt), t0, len(s.tiles)))
    near = {hex(new[y][x] & 1023) for y in range(30) for x in range(7) if new[y][x] & 1023 >= 512}; print('304 pieces Kantu Falls cannot draw', near)
    print('Kantu pieces 304 cannot draw', {(x, y) for y in range(19, 63) for x in range(58, 65) if ks[''][1][y][x] & 1023 >= 512})
    if WRITE:
        for l, o in ks.values(): tslib.write_bin(l['blockdata_filepath'], o)
        s.save(); L = tslib.layouts()
        for l in L['layouts']:
            if l and l['id'] == 'LAYOUT_ROUTE304':
                tslib.write_bin(l['blockdata_filepath'], new); l['width'] = m.W; l['secondary_tileset'] = 'gTileset_Galangal'
        open(os.path.join(ROOT, 'data/layouts/layouts.json'), 'w').write(json.dumps(L, indent=2, ensure_ascii=False) + '\n'); print('wrote')
