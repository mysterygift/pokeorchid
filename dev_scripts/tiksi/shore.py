"""gTileset_TiksiNorth, the second tileset of Routes 406 and 408 (phase 7): both touch Tanglyn Town, whose pieces can't share numbers with gTileset_Tiksi's.

  0x200-0x2BF  gTileset_Tiksi's, so Routes 404 and 409 agree at the joins. Its bridge (0x208-0x20A) isn't here
  0x2C0-       Tanglyn's squares that can be seen from the two routes, under the numbers they have in the town (as seams.py does for Ube City and Furong Village). Squares whose own
               number is below 0x2C0 have a copy near the end of gTileset_Lilycove, and the town's map uses the copy there. tanglyn.json lists them
  0x300-0x333  cracked earth, as in gTileset_Tiksi
  the rest     what is left of an old wall outside the town, and fallen stones, from desert.py's ruins
Palettes 06 (the ruins), 08, 10 and 12 (Tanglyn's) are its own.

usage: .venv/bin/python -B dev_scripts/tiksi/shore.py --plan        works out tanglyn.json and puts the copies in the town's tileset and map. Needed when Tanglyn's edge is redrawn
       .venv/bin/python -B dev_scripts/tiksi/shore.py --install     writes the tileset
"""
import json, os, struct, sys
import tileset as T
from tk import ROOT, tsio
from desert import Desert, ruin, STONE
from tk import snap

GUESTS = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'tanglyn.json')
TOWNPALS, STONEPAL = (8, 10, 12), 6
PLANS = {'north': ('#', '#', 'O'), 'south': ('O', '#', '#', '#', '#', '.', '#', '#', '#', '#', '#'), 'stub': ('#.', '##'), 'bit': ('##.#',), 'pair': ('O..O',)}


HOUSE = ((0x22D, 0x22E, 0x22E, 0x25F), (0x235, 0x236, 0x236, 0x237), (0x23D, 0x23E, 0x23F, 0x24D), (0x245, 0x246, 0x247, 0x255))     # Tanglyn's house, for the last one on Route 408


def driftwood(second=True):
    """a bleached trunk lying on the sand, 32 x 16, in the scrub's palette. Second pass: lit along the top, dark under it, the sawn look gone from its ends, and a shadow on the sand"""
    o = [[0] * 32 for _ in range(16)]; mid = lambda x: 8 - (x - 4) * .09; rad = lambda x: 3.2 - x * .045 + (.5 if x % 11 < 3 else 0)
    for x in range(3, 29):
        m, r = mid(x), rad(x) if second else 2.6
        for y in range(16):
            t = (y - m) / r
            if abs(t) <= 1: o[y][x] = (12 if t < -.45 else 13 if t < .1 else 15 if t < .6 else 2) if second else 13
        if second:
            b = int(m + r) + 1
            for y in range(b, b + 2):
                if y < 16 and not o[y][x]: o[y][x] = 3 if y == b else 0
    for i in range(6):                                                                     # a stub of a branch, up and to the right
        x, y = 13 + i, int(mid(13) - 2 - i * .8)
        for q in (0, 1): o[y][x + q] = (12 if q == 0 else 15) if second else 13
    if second:
        for x, y in ((7, 8), (8, 8), (9, 8), (16, 7), (17, 7), (18, 7), (22, 7), (23, 7)): o[y][x] = 15                       # the grain
        for y in range(6, 11): o[y][3] = 2 if y in (6, 10) else 15; o[y][4] = 15 if y in (6, 10) else 14                       # the broken end, in shade
    return o


class Shore(Desert):
    folder = 'tiksi_north'
    def __init__(s, second=True):
        g = json.load(open(GUESTS)); L = tsio.Tileset('secondary/lilycove'); pal = T.town('lilycove'); shown = [i for i in g['shown']]
        keep = {k: tuple(m) for k, m in enumerate(T.META[:0xC0]) if not 8 <= k <= 0xA}
        s.metas = [keep.get(k, (0,) * 8) for k in range(512)]; s.at = [T.ATTR[k] if k in keep else 0 for k in range(512)]; s.tiles, s.index = [[[0] * 8 for _ in range(8)]], {}
        s.pals = [list(p) for p in T.PALS]; s.pals[STONEPAL] = [(0, 0, 0)] * 16
        for i, v in STONE.items(): s.pals[STONEPAL][i] = snap(v)
        for n in TOWNPALS: s.pals[n] = pal[n]
        held = {}
        for i in shown:
            m = L.metatiles[i - 512]; s.metas[i - 512] = tuple(m); s.at[i - 512] = L.attrs[i - 512]
            for e in m:
                if e & 1023 >= 512: held[(e & 1023) - 512] = L.tiles[(e & 1023) - 512]
        blank = [[0] * 8 for _ in range(8)]; s.tiles = [held.get(k, blank) for k in range(max(held) + 1)]; s.free = [k for k in range(1, len(s.tiles)) if k not in held]
        for k, t in held.items(): s.index.setdefault(bytes(v for r in t for v in r), k)
        s.index.setdefault(bytes(64), 0)
        move = lambda e: e if e & 1023 < 512 else s.tile(T.TILES[(e & 1023) - 512]) ^ e & 0xc00 | e & 0xf000
        for k in keep: s.metas[k] = tuple(move(e) for e in keep[k])
        for k in range(T.CRACK - 512, T.CRACK - 512 + len(T.SHAPES) * 4): s.metas[k] = tuple(move(e) for e in T.META[k]); s.at[k] = T.ATTR[k]
        s.taken = {k for k, m in enumerate(s.metas) if any(m)}; s.next = iter(k for k in range(0x134, 512) if k not in s.taken); s.ruins = {}
        sand = T.NORTH[1]
        for k, (name, plan) in enumerate(PLANS.items()):
            o, stand = ruin(plan, 90 + k * 5); cells = {}
            for j in range(-1, len(plan) + 1):
                for i in range(-1, len(plan[0]) + 1):
                    a = [[o.get((i * 16 + x, j * 16 + y)) or 0 for x in range(16)] for y in range(16)]
                    if any(map(any, a)): cells[i, j] = (s.add(a, STONEPAL, 0x1000 if (i, j) in stand else s.at[sand - 512] & 255, sand), (i, j) in stand)
            s.ruins[name] = cells
        a = driftwood(second); s.drift = [s.add([r[i:i + 16] for r in a], T.SCRUB, 0x1000, 0x121) for i in (0, 16)]          # phase 8, for Route 408
        s.house = {}
        for j, r in enumerate(HOUSE):
            for i, m in enumerate(r):
                move = lambda e: e if e & 1023 < 512 else s.tile(L.tiles[(e & 1023) - 512]) ^ e & 0xc00 | e & 0xf000
                k = next(s.next); s.metas[k] = tuple(map(move, L.metatiles[m - 512])); s.at[k] = 0x1060 if (i, j) == (1, 3) else L.attrs[m - 512]; s.house[i, j] = 512 + k
        if len(s.tiles) > 496: sys.exit('gTileset_TiksiNorth is full')
        while not any(s.metas[-1]): s.metas.pop(); s.at.pop()

    def add(s, art, pal, at, under):
        q = [s.tile([r[(i & 1) * 8:(i & 1) * 8 + 8] for r in art[(i >> 1) * 8:(i >> 1) * 8 + 8]]) for i in range(4)]; e = [v | pal << 12 if v & 1023 != 512 else 0 for v in q]
        m = tuple(s.metas[under - 512][:4]) + tuple(e) if under >= 512 else tuple(T.GEN.metatiles[under][:4]) + tuple(e)
        for i, n in enumerate(s.metas):
            if n == m and s.at[i] == at and i >= 0x134: return 512 + i
        i = next(s.next); s.metas[i] = m; s.at[i] = at; return 512 + i


def plan():
    """copies of Tanglyn's visible squares that clash, into spare numbers of gTileset_Lilycove; palettes the routes can't have are swapped for the nearest they can"""
    from seams import layout, joins, seen, NAMES
    old = json.load(open(GUESTS)) if os.path.exists(GUESTS) else {'copies': {}}; copies = {int(k): v for k, v in old['copies'].items()}; back = {v: k for k, v in copies.items()}
    l, v = layout('TanglynTown'); v = list(v); w = l['width']; d = os.path.join(ROOT, 'data/tilesets/secondary/lilycove'); t = tsio.Tileset('secondary/lilycove'); mt = [tuple(m) for m in t.metatiles]; at = list(t.attrs)
    pal = T.town('lilycove'); gen = T.general(); allow = {**{n: gen[n] for n in range(6)}, **{n: pal[n] for n in TOWNPALS}}
    def entry(e):
        if e & 1023 < 512 and e >> 12 < 6 or e >> 12 in allow: return e
        used = {c for r in (T.GEN.tiles[e & 1023] if e & 1023 < 512 else t.tiles[(e & 1023) - 512]) for c in r} - {0}; n = min(allow, key=lambda n: sum(abs(a - b) for c in used for a, b in zip(allow[n][c], pal[e >> 12][c]))); return e & 0xfff | n << 12
    spare = [i for i in range(0x2C0 - 512, 512) if (i >= len(mt) or not any(mt[i])) and i + 512 not in back and not T.CRACK <= i + 512 < T.CRACK + 52]
    sq = set().union(*(seen(r, n, dx, dy) for r in ('Route406', 'Route408') for n, dx, dy in joins(r) if n == 'TanglynTown')); shown = set()
    for x, y in sorted(sq, key=lambda p: p[::-1]):
        e = v[y * w + x]; i = back.get(e & 1023, e & 1023)
        if i < 512: continue
        m = tuple(map(entry, mt[i - 512]))
        if i < 0x2C0 or T.CRACK <= i < T.CRACK + 52 or m != mt[i - 512]:
            if i not in copies: copies[i] = spare.pop(0) + 512
            k = copies[i] - 512; mt += [(0,) * 8] * (k + 1 - len(mt)); at += [0] * (k + 1 - len(at)); mt[k] = m; at[k] = at[i - 512]; v[y * w + x] = e & ~1023 | copies[i]; shown.add(copies[i])
        else: shown.add(i)
    json.dump({'copies': copies, 'shown': sorted(shown)}, open(GUESTS, 'w'), indent=1)
    open(os.path.join(ROOT, l['blockdata_filepath']), 'wb').write(struct.pack('<%dH' % len(v), *v)); open(d + '/metatiles.bin', 'wb').write(b''.join(struct.pack('<8H', *m) for m in mt)); open(d + '/metatile_attributes.bin', 'wb').write(struct.pack('<%dH' % len(at), *at))
    print(len(copies), 'copies', len(shown), 'shown', len(mt), 'metatiles')


if __name__ == '__main__':
    if '--plan' in sys.argv: plan()
    else:
        D = Shore(); print(len(D.tiles), 'tiles', hex(511 + len(D.metas)))
        if '--install' in sys.argv: D.save()
