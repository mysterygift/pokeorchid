"""Caves for Tiksi drawn from rows of text, in any of gTileset_Cave's rocks. Shared by every dungeon from phase 5 on.

A room is a list of strings. Heights: '#' rock, '.' floor, ',' rough floor (the only floor with wild Pokemon where `quiet`), '+' and '*' raised floor and raised rough floor,
'~' water (or lava, or ice, by skin), 's' a step between floor and raised floor. Any other letter is floor, and means what `marks` says: the caller places things on it.
Rock rises two steps above a floor to its south, so a wall with a floor below it is two squares tall.
"""
import hashlib, json, os, random, struct, sys
from tk import ROOT, OUT, Tiles, tsio, person, font, snap
from holds import HOLDS, MB, MB_ROCK_CLIMB
from PIL import Image, ImageDraw

# the pieces of each rock. n: lower ground to the north, and so on; c: inner corners; w: the same beside water
SKIN = {
    'brown': dict(n=(0x208, 0x209, 0x20A), w=0x210, e=0x212, s=(0x218, 0x219, 0x21A), csw=0x21C, cse=0x21B, floor=0x211, rough=0x201, rock=(0x202, 0x203), steps=0x204, door=(0x20B, 0x20C, 0x20D), mat=(0x258, 0x259, 0x25A),
                  up=0x23D, down=0x23F, wn=(0x26A, 0x26B, 0x26C), ws=(0x263, 0x264, 0x265), ww=0x27A, we=0x27C, wet=0x27B),
    'rust': dict(n=(0x2D0, 0x2D1, 0x2D2), w=0x2D8, e=0x2DA, s=(0x2E0, 0x2E1, 0x2E2), csw=0x2D4, cse=0x2D3, floor=0x2D9, rough=0x2DD, rock=(0x2D5, 0x2D6), steps=0x204, door=(0x20B, 0x20C, 0x20D), mat=(0x258, 0x259, 0x25A), up=0x23D, down=0x23F),
    'dark': dict(n=(0x2E8, 0x2E9, 0x2EA), w=0x2F0, e=0x2F2, s=(0x2F8, 0x2F9, 0x2FA), csw=0x2EC, cse=0x2EB, floor=0x2F1, rough=0x2F5, rock=(0x2ED, 0x2EE), steps=0x204, door=(0x30E, 0x2FE, 0x2FF), mat=(0x2E5, 0x2E6, 0x2E7), up=0x23D, down=0x23F),
    'pale': dict(n=(0x318, 0x332, 0x31A), w=0x320, e=0x322, s=(0x328, 0x329, 0x32A), csw=0x31D, cse=0x31C, floor=0x333, rough=0x31B, rock=(0x330, 0x331), steps=0x396, door=(0x32D, 0x32E, 0x32F), mat=(0x338, 0x339, 0x33A), up=0x33C, down=0x33D),
    'ice': dict(n=(0x378, 0x379, 0x37A), w=0x380, e=0x382, s=(0x388, 0x389, 0x38A), csw=0x37C, cse=0x37B, floor=0x381, rough=0x385, rock=(0x37D, 0x37E), steps=0x363, door=None, mat=None, up=0x38B, down=0x38B),
}
LAVA = dict(wn=(0x360, 0x361, 0x362), ws=None, wet=0x35F)
LOG = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'installed_maps.json')


class Room:
    def __init__(s, text, skin, seed=1):
        s.rows = [r for r in text.strip('\n').split('\n')]; s.w, s.h = len(s.rows[0]), len(s.rows)
        bad = [(i, len(r)) for i, r in enumerate(s.rows) if len(r) != s.w]
        assert not bad, ('rows of another length', s.w, bad)
        s.k = skin; s.seed = seed; s.over, s.solid, s.level = {}, set(), {}
        s.ht = [[0] * s.w for _ in range(s.h)]
        for y in range(s.h - 1, -1, -1):
            for x in range(s.w):
                c = s.rows[y][x]
                s.ht[y][x] = (2 if y == s.h - 1 else min(2, max(0, s.ht[y + 1][x]) + 1)) if c == '#' else 1 if s.up(x, y) else -1 if c == '~' else 0
    def up(s, x, y):
        """raised floor: marked so, or a letter standing among it"""
        c = s.rows[y][x]
        if c in '+s*': return True
        return c.isalpha() and sum(s.rows[b][a] in '+*' for a, b in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)) if 0 <= a < s.w and 0 <= b < s.h) >= 2

    def ch(s, x, y): return s.rows[min(max(y, 0), s.h - 1)][min(max(x, 0), s.w - 1)]
    def at(s, x, y): return s.ht[min(max(y, 0), s.h - 1)][min(max(x, 0), s.w - 1)]
    def find(s, c): return [(x, y) for y in range(s.h) for x in range(s.w) if s.rows[y][x] == c]
    def one(s, c):
        f = s.find(c); assert len(f) == 1, (c, f); return f[0]

    def shape(s, x, y):
        K = s.k; k = s.at(x, y)
        if k < 0: return K['wet']
        lo = {d: s.at(x + i, y + j) for d, i, j in (('n', 0, -1), ('s', 0, 1), ('w', -1, 0), ('e', 1, 0), ('sw', -1, 1), ('se', 1, 1))}
        L = {d: v < k for d, v in lo.items()}; wet = lambda d: lo[d] < 0 and 'wet' in K
        i = 0 if L['w'] else 2 if L['e'] else 1
        if L['s']: return K['ws'][i] if wet('s') else K['s'][i]
        if L['n']: return K['wn'][i] if wet('n') else K['n'][i]
        if L['w']: return K['ww'] if wet('w') else K['w']
        if L['e']: return K['we'] if wet('e') else K['e']
        if L['sw']: return K['csw']
        if L['se']: return K['cse']
        return None

    def walk(s, x, y):
        """can be walked on, before anything is put on it"""
        c = s.ch(x, y)
        if not (0 <= x < s.w and 0 <= y < s.h) or c in '#~': return False
        if c == 's': return True
        m = s.shape(x, y)                                        # the edge of raised ground is a drop, except its north edge
        return m is None or m in s.k['n'][1:2] or s.at(x, y) == 0 and m in s.k.get('wn', ())[1:2]

    def put(s, x, y, m, solid=None):
        s.over[x, y] = m
        if solid is not None: (s.solid.add if solid else s.solid.discard)((x, y))

    def door(s, x, y):
        """a way through the rock; (x, y) is the doorway, in the wall's lowest row. People walk into it from below"""
        for i in (-1, 0, 1):
            assert s.ch(x + i, y) == '#' and s.ch(x + i, y + 1) != '#', ('no wall for a door', x, y)
            s.put(x + i, y, s.k['door'][i + 1])
        s.level[x, y] = 0

    def mat(s, x, y):
        """a way out to the south: y is the last row of floor. Returns the square the warp goes on"""
        for i in (-1, 0, 1):
            assert s.ch(x + i, y) != '#' and s.ch(x + i, y + 1) == '#', ('no edge for a way out', x + i, y)
            s.put(x + i, y + 1, s.k['mat'][i + 1])
        s.exits = getattr(s, 'exits', []) + [(x, y)]
        return x, y

    def cells(s, extra=()):
        """-> ids [[...]], collisions [[(solid, height)]]"""
        R = random.Random(s.seed); spots = [(R.randrange(s.w), R.randrange(s.h), R.choice((2, 2, 3))) for _ in range(s.w * s.h // 40)]
        ids, col = [[0] * s.w for _ in range(s.h)], [[(1, 0)] * s.w for _ in range(s.h)]
        for y in range(s.h):
            for x in range(s.w):
                c = s.ch(x, y); m = s.shape(x, y)
                if c == 's': m = s.k['steps']
                if m is None: m = s.k['rough'] if c in ',*' or c != '#' and getattr(s, 'scatter', 0) and any((x - a) ** 2 + 1.6 * (y - b) ** 2 <= r * r for a, b, r in spots) else s.k['floor']
                ids[y][x] = s.over.get((x, y), m)
                if c == '~': col[y][x] = (1, 0) if getattr(s, 'deadly', 0) else (0, 1)
                elif s.walk(x, y) and (x, y) not in s.solid: col[y][x] = (0, 3)
                if (x, y) in s.level: col[y][x] = (0, s.level[x, y])
                if (x, y) in s.solid: col[y][x] = (1, 0)
        for x, y in getattr(s, 'exits', []): ids[y][x] = next(EXITS[k] for k, v in SKIN.items() if v is s.k)
        return ids, col

    def reach(s, col, start, swim=False, extra=None):
        seen, q = {start}, [start]
        while q:
            x, y = q.pop()
            for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)) + tuple((extra or {}).get((x, y), ())):
                if 0 <= a < s.w and 0 <= b < s.h and (a, b) not in seen and col[b][a][0] == 0 and (swim or s.ch(a, b) != '~'): seen.add((a, b)); q.append((a, b))
        return seen


def picture(t, ids, people=(), sprites=()):
    h, w = len(ids), len(ids[0]); im = Image.new('RGBA', (w * 16, h * 16), (0, 0, 0, 255))
    for y in range(h):
        for x in range(w): a = t.img(ids[y][x] & 1023); im.paste(a, (x * 16, y * 16), a)
    for rel, x, y in sprites:
        b = Image.open(os.path.join(ROOT, 'graphics', 'object_events', 'pics', rel + '.png')); z = Image.new('L', b.size); z.putdata([255 if v else 0 for v in b.tobytes()]); a = b.convert('RGBA'); a.putalpha(z)
        a = a.crop((0, 0, 16, 32 if b.height >= 32 else 16)); im.paste(a, (x * 16, y * 16 + 16 - a.height), a)
    for p in people: person(im, *p)
    return im.convert('RGB')


def write_map(name, ids, col, border=None):
    """writes data/layouts/<name>/map.bin, and stops if somebody has edited it since this last wrote it"""
    had = json.load(open(LOG)); h = lambda b: hashlib.sha1(b).hexdigest(); d = os.path.join(ROOT, 'data', 'layouts', name); f = d + '/map.bin'
    new = b''.join(struct.pack('<H', (ids[y][x] & 1023) | col[y][x][0] << 10 | col[y][x][1] << 12) for y in range(len(ids)) for x in range(len(ids[0])))
    if os.path.exists(f):
        now = h(open(f, 'rb').read())
        if now != h(new) and now != had.get(name) and name not in REPLACE: sys.exit(f'{name} was edited since it was last written, so nothing was changed')
        if name in had and now not in (had[name], h(new)): sys.exit(f'{name} was edited since it was last written, so nothing was changed')
    os.makedirs(d, exist_ok=True); open(f, 'wb').write(new)
    if border: open(d + '/border.bin', 'wb').write(struct.pack('<4H', *border))
    had[name] = h(new); json.dump(had, open(LOG, 'w'), indent=1); print('wrote', name, len(ids[0]), 'x', len(ids))


REPLACE = {'MtDrake_1F', 'MtDrake_WestFace', 'MtDrake_NorthFace', 'MtDrake_2F', 'MtDrake_3F', 'MtDrake_Peak', 'Route410'}                                                   # placeholder maps this plan redraws, the first time only


# ---- tilesets made from gTileset_Cave ---------------------------------------------------------------------------------------------------------
QUIET = {m for k in SKIN.values() for m in (k['floor'], k['n'][1])} | {0x26B, 0x361}        # smooth ground: no wild Pokemon where a room wants quiet floors
EXITS = {'brown': 0x23C, 'rust': 0x2DE, 'dark': 0x2F6, 'pale': 0x323, 'ice': 0x386}          # floor that leaves the room when you walk south off it


class Derived:
    """gTileset_Cave's tiles and metatiles in other colours, with pieces added after them. The cave's own numbers stay the same"""
    def __init__(s, pals=None, move=None, quiet=False):
        """pals: {palette: {slot: colour}}. move: {palette: new palette} for pieces drawn in the main tileset's colours"""
        c = tsio.Tileset('secondary/cave'); s.tiles = [[list(r) for r in t] for t in c.tiles]; s.pals = [[tuple(v) for v in p] for p in c.pals]
        while not any(any(r) for r in s.tiles[-1]): s.tiles.pop()
        for n, d in (pals or {}).items():
            for i, v in d.items(): s.pals[n][i] = snap(v)
        mv = move or {}; s.metas = [tuple(e & 0xfff | mv.get(e >> 12, e >> 12) << 12 if e else 0 for e in m) for m in c.metatiles]; s.at = list(c.attrs)
        if quiet:
            for m in QUIET:
                if s.at[m - 512] & 255 == 8: s.at[m - 512] &= 0xff00
        for k in SKIN.values():                                        # the cave's own doorways lead nowhere
            if k['door']: s.at[k['door'][1] - 512] = s.at[k['door'][1] - 512] & 0xff00 | 0x60
        s.names = {}; s.index = {}
        for i, t in enumerate(s.tiles): s.index.setdefault(bytes(v for r in t for v in r), i)

    def tile(s, px):
        """-> tile number with its flips, reusing one that is there already"""
        for f in range(4):
            q = [r[::-1] if f & 1 else r for r in (px[::-1] if f & 2 else px)]; b = bytes(v for r in q for v in r)
            if b in s.index: return 512 + s.index[b] | f << 10
        s.index[bytes(v for r in px for v in r)] = len(s.tiles); s.tiles.append([list(r) for r in px]); return 512 + len(s.tiles) - 1

    def add(s, name, under, art, pal, behaviour=0, over=False):
        """a new piece: `under` a cave metatile or None, `art` 16 x 16 slots of `pal` drawn on it. over: hides people behind it"""
        lo = [0] * 4
        if under is not None:
            m = s.metas[under - 512]
            assert not any(m[4:]) or under in (0,), ('the ground has two layers already', hex(under)); lo = list(m[:4])
        hi = [0] * 4
        for i in range(4):
            q = [[art[(i >> 1) * 8 + y][(i & 1) * 8 + x] for x in range(8)] for y in range(8)]
            if any(map(any, q)): hi[i] = s.tile(q) | pal << 12
        s.metas.append(tuple(lo + hi)); s.at.append(behaviour | (0 if over else 0x1000)); s.names[name] = 511 + len(s.metas); return s.names[name]

    def installed(s, folder):
        """the names as the installed secondary tileset `folder` numbers them. The pieces come after the cave's metatiles,
        so once gTileset_Cave has grown (G19 added one), they sit further on here than in the game: a check reads the
        installed maps, so it needs the installed numbers (the cave's own numbers don't move)"""
        shift = len(s.metas) - len(tsio.Tileset('secondary/' + folder).metatiles)
        return {k: v - shift for k, v in s.names.items()}

    def copy(s, name, m, behaviour):
        s.metas.append(s.metas[m - 512]); s.at.append(s.at[m - 512] & 0xff00 | behaviour); s.names[name] = 511 + len(s.metas); return s.names[name]

    def flat(s, m, pal):
        """a metatile as 16 x 16 slots of one palette; None if it uses another"""
        o = [[0] * 16 for _ in range(16)]
        for i, e in enumerate(s.metas[m - 512]):
            if not e or e & 1023 < 512: continue
            for y in range(8):
                for x in range(8):
                    v = s.tiles[(e & 1023) - 512][7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                    if v: o[(i >> 1 & 1) * 8 + y][(i & 1) * 8 + x] = v
        return o

    def view(s):
        """for picture()"""
        g = tsio.Pair('primary/general', 'secondary/cave'); pal = g.p.pals[:6] + s.pals[6:]; memo = {}
        class V:
            def img(v, m, layers=(0, 1)):
                if (m, layers) in memo: return memo[m, layers]
                im = Image.new('RGBA', (16, 16), (0, 0, 0, 0)); px = im.load(); mt = s.metas[m - 512] if m >= 512 else g.p.metatiles[m]
                for l in layers:
                    for i in range(4):
                        e = mt[l * 4 + i]; n = e & 1023; t = g.p.tiles[n] if n < 512 else s.tiles[n - 512] if n - 512 < len(s.tiles) else None
                        for y in range(8) if t else ():
                            for x in range(8):
                                c = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                                if c: px[(i & 1) * 8 + x, (i >> 1) * 8 + y] = tuple(pal[e >> 12][c]) + (255,)
                memo[m, layers] = im; return im
        return V()

    def save(s, folder):
        import io
        assert len(s.tiles) <= 512 and len(s.metas) <= 512, (len(s.tiles), len(s.metas))
        d = os.path.join(ROOT, 'data', 'tilesets', 'secondary', folder); log = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'installed.json'); had = json.load(open(log)); h = lambda b: hashlib.sha1(b).hexdigest()
        rows = -(-len(s.tiles) // 16); im = Image.new('P', (128, rows * 8)); px = im.load()
        for i, q in enumerate(s.tiles):
            for y in range(8):
                for x in range(8): px[i % 16 * 8 + x, i // 16 * 8 + y] = q[y][x]
        im.putpalette([v for c in s.pals[6] for v in c]); b = io.BytesIO(); im.save(b, 'PNG', bits=4)
        out = {'tiles.png': b.getvalue(), 'metatiles.bin': b''.join(struct.pack('<8H', *m) for m in s.metas), 'metatile_attributes.bin': struct.pack('<%dH' % len(s.at), *s.at)}
        for i, p in enumerate(s.pals): out[f'palettes/{i:02d}.pal'] = TSJ(p)
        for f, b in out.items():
            k = f'secondary/{folder}/{f}'
            if os.path.exists(f'{d}/{f}') and h(open(f'{d}/{f}', 'rb').read()) not in (had.get(k), h(b)): sys.exit(k + ' was edited since it was last written, so nothing was changed')
        os.makedirs(d + '/palettes', exist_ok=True)
        for f, b in out.items(): open(f'{d}/{f}', 'wb').write(b); had[f'secondary/{folder}/{f}'] = h(b)
        json.dump(had, open(log, 'w'), indent=1); print('wrote', folder, len(s.tiles), 'tiles', len(s.metas), 'metatiles', {k: hex(v) for k, v in s.names.items()})


def TSJ(p): return ('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(c) for c in p)).encode()


def holds(d, name, wall, pal):
    """the wall with handholds worn into it, as one flat picture so it costs one layer"""
    o = d.flat(wall, pal)
    for y, r in enumerate(HOLDS):
        for x, c in enumerate(r):
            if c != '.': o[y][x] = int(c)
    under = None; return d.add(name, under, o, pal, MB_ROCK_CLIMB)


