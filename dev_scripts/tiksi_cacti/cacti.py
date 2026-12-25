"""The owner's four cacti (Dawn Bronze's Public Gen 3 Tileset) for Tiksi's desert maps. Mockups only: nothing here writes to data/.

Everything is read from origin/dev (`git archive` into a cache), so the mockups don't depend on what a worktree has checked out.

  cut()        the four cacti off sheet1_towns.png (saved at 2x: halved), white = transparent
  remap()      each colour 1:1 onto a vanilla Emerald colour (palettes as they were before Orchid's first commit), shading kept:
               any two colours that touch keep their light/dark order. The ground shadow goes onto the map's own sand shade
  Kit          the cacti packed as 8x8 tiles and metatiles for one tileset: palette slot, colour indices, ids
  Map          a layout drawn on its real tiles, with people, and the cacti placed on it

usage: .venv/bin/python -B dev_scripts/tiksi_cacti/cacti.py        writes 01_cacti_cut_and_remap.png
"""
import colorsys, itertools, json, math, os, struct, subprocess, sys, tempfile
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..'))
CACHE = os.path.join(tempfile.gettempdir(), 'tiksi_cacti_dev')
VANILLA_REV = '09a9dffd2c^'          # the parent of Orchid's first commit: pokeemerald-expansion as it came
SHEET = 'dev_scripts/supplied_art/sevii_tilesets_2026-12-25/sheet1_towns.png'
PY = '/Users/arandavies/Documents/pokedev/.venv/bin/python'

NEEDED = ['data/tilesets/primary/general', 'data/tilesets/primary/general_tiksi', 'data/tilesets/secondary/tiksi',
          'data/tilesets/secondary/tiksi_desert', 'data/tilesets/secondary/tiksi_north', 'data/layouts', 'data/maps',
          'src/data/tilesets/metatiles.h', 'src/data/tilesets/headers.h', 'graphics/object_events/pics/people', 'graphics/object_events/pics/misc', 'dev_scripts/tiksi/walk.py', SHEET]


def snapshot():
    """origin/dev's files in CACHE (refreshed when origin/dev moves). install.py sets TIKSI_CACTI_REV=HEAD to read this checkout's own commit"""
    rev = subprocess.check_output(['git', '-C', REPO, 'rev-parse', os.environ.get('TIKSI_CACTI_REV', 'origin/dev')], text=True).strip()
    stamp = os.path.join(CACHE, '.rev')
    if not (os.path.exists(stamp) and open(stamp).read() == rev + str(len(NEEDED))):
        subprocess.run(['rm', '-rf', CACHE], check=True)
        os.makedirs(CACHE)
        a = subprocess.Popen(['git', '-C', REPO, 'archive', rev] + NEEDED, stdout=subprocess.PIPE)
        subprocess.run(['tar', '-x', '-C', CACHE], stdin=a.stdout, check=True)
        a.wait()
        v = os.path.join(CACHE, 'vanilla')
        os.makedirs(v)
        a = subprocess.Popen(['git', '-C', REPO, 'archive', VANILLA_REV, 'data/tilesets'], stdout=subprocess.PIPE)
        subprocess.run(['tar', '-x', '-C', v, '*.pal'], stdin=a.stdout, check=True)
        a.wait()
        open(stamp, 'w').write(rev + str(len(NEEDED)))
    return rev


REV = snapshot()
D = lambda *p: os.path.join(CACHE, *p)


def font(n, bold=False):
    return ImageFont.truetype('/System/Library/Fonts/Helvetica.ttc', n, index=1 if bold else 0)


def load_pal(path):
    v = open(path).read().split()
    return [tuple(map(int, v[3 + i * 3:6 + i * 3])) for i in range(int(v[2]))]


def lum(c):
    return 0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2]


def lab(c):
    def f(t):
        return t ** (1 / 3) if t > 0.008856 else 7.787 * t + 16 / 116
    r, g, b = [((v / 255 + 0.055) / 1.055) ** 2.4 if v / 255 > 0.04045 else v / 255 / 12.92 for v in c]
    x, y, z = (0.4124 * r + 0.3576 * g + 0.1805 * b) / 0.9505, 0.2126 * r + 0.7152 * g + 0.0722 * b, (0.0193 * r + 0.1192 * g + 0.9505 * b) / 1.089
    return 116 * f(y) - 16, 500 * (f(x) - f(y)), 200 * (f(y) - f(z))


def dist(a, b):
    return math.dist(lab(a), lab(b))


# ---------------------------------------------------------------- the art

# (name, cell x, cell y, cells tall) on the halved sheet: 16 px cells
CACTI = [('barrel', 0, 1264, 1), ('barrel_flower', 0, 1280, 1), ('saguaro_small', 0, 1296, 2), ('saguaro_tall', 0, 1328, 2)]
WHITE = (255, 255, 255)
SHADOW = (120, 72, 72)       # the sheet's ground shadow under each cactus


def cut():
    """{name: RGBA image at game size}. The sheet is at 2x (every 2x2 block is one colour), white is its background"""
    sh = Image.open(D(SHEET)).convert('RGB')
    out = {}
    for name, x, y, h in CACTI:
        big = sh.crop((x * 2, y * 2, x * 2 + 32, (y + 16 * h) * 2))
        px = big.load()
        assert all(px[i, j] == px[i - i % 2, j - j % 2] for i in range(32) for j in range(32 * h)), name + ' is not 2x'
        im = Image.new('RGBA', (16, 16 * h), (0, 0, 0, 0))
        for j in range(16 * h):
            for i in range(16):
                c = px[i * 2, j * 2]
                if c != WHITE:
                    im.putpixel((i, j), c + (255,))
        out[name] = im
    return out


def colours(art):
    s = set()
    for im in art.values():
        s |= {im.getpixel((x, y))[:3] for y in range(im.height) for x in range(im.width) if im.getpixel((x, y))[3]}
    return sorted(s, key=lum, reverse=True)


def touching(art):
    """pairs of colours that sit side by side somewhere"""
    pairs = set()
    for im in art.values():
        px = im.load()
        for y in range(im.height):
            for x in range(im.width):
                a = px[x, y]
                if not a[3]:
                    continue
                for dx, dy in ((1, 0), (0, 1)):
                    if x + dx < im.width and y + dy < im.height:
                        b = px[x + dx, y + dy]
                        if b[3] and b[:3] != a[:3]:
                            pairs.add(tuple(sorted((a[:3], b[:3]))))
    return pairs


def vanilla_colours():
    """every colour of every vanilla Emerald tileset palette (FRLG's left out), with where it comes from"""
    found = {}
    base = D('vanilla', 'data', 'tilesets')
    for kind in ('primary', 'secondary'):
        for ts in sorted(os.listdir(os.path.join(base, kind))):
            if ts.endswith('_frlg'):
                continue
            pd = os.path.join(base, kind, ts, 'palettes')
            if not os.path.isdir(pd):
                continue
            for f in sorted(os.listdir(pd)):
                for i, c in enumerate(load_pal(os.path.join(pd, f))[1:], 1):
                    if c != (0, 0, 0):
                        found.setdefault(c, '%s %s[%d]' % (ts, f[:2], i))
    return found


def remap(art, shadow_to):
    """{sheet colour: new colour}. 1:1 onto vanilla colours, nearest first, so that every pair of touching colours keeps its
    light/dark order; the ground shadow becomes `shadow_to`, the map's own sand shade"""
    src = [c for c in colours(art) if c != SHADOW]
    van = vanilla_colours()
    cands = {c: sorted(van, key=lambda v: dist(c, v))[:8] for c in src}
    pairs = [p for p in touching(art) if SHADOW not in p]
    best = [None, 1e9]

    def ok(m):
        for a, b in pairs:
            if a in m and b in m and (lum(a) - lum(b)) * (lum(m[a]) - lum(m[b])) <= 0:
                return False
        return True

    def go(i, m, cost):
        if cost >= best[1]:
            return
        if i == len(src):
            best[:] = [dict(m), cost]
            return
        c = src[i]
        for v in cands[c]:
            if v in m.values():
                continue
            m[c] = v
            if ok(m):
                go(i + 1, m, cost + dist(c, v))
            del m[c]

    go(0, {}, 0)
    m = best[0]
    assert m, 'no order-keeping mapping'
    for a, b in touching(art):                                          # the shadow keeps its order too
        if SHADOW in (a, b):
            o = b if a == SHADOW else a
            assert (lum(SHADOW) - lum(o)) * (lum(shadow_to) - lum(m[o])) > 0 or o == SHADOW, ('shadow order', o)
    m[SHADOW] = shadow_to
    return m, {v: van[v] for v in m.values() if v in van}


def recolour(im, m):
    out = im.copy()
    px = out.load()
    for y in range(out.height):
        for x in range(out.width):
            p = px[x, y]
            if p[3]:
                px[x, y] = m[p[:3]] + (255,)
    return out


# ---------------------------------------------------------------- tilesets

class Tileset:
    def __init__(self, kind, name, tiles_from=None, meta_from=None):
        d = D('data', 'tilesets', kind, name)
        self.name = name
        t = D('data', 'tilesets', kind, tiles_from or name)
        mt = D('data', 'tilesets', kind, meta_from or tiles_from or name)
        im = Image.open(os.path.join(t, 'tiles.png'))
        px = im.load()
        self.tiles = [tuple(tuple(px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)) for y in range(8))
                      for ty in range(im.height // 8) for tx in range(im.width // 8)]
        self.pals = [list(load_pal(os.path.join(d, 'palettes', '%02d.pal' % i))) for i in range(16)]
        raw = open(os.path.join(mt, 'metatiles.bin'), 'rb').read()
        self.meta = [list(struct.unpack_from('<8H', raw, i)) for i in range(0, len(raw), 16)]
        a = open(os.path.join(mt, 'metatile_attributes.bin'), 'rb').read()
        self.attr = list(struct.unpack('<%dH' % (len(a) // 2), a))


class Pair:
    def __init__(self, secondary):
        self.p = Tileset('primary', 'general_tiksi', tiles_from='general')
        self.s = Tileset('secondary', secondary)

    def copy(self):
        import copy
        return copy.deepcopy(self)

    def tile(self, n):
        ts, i = (self.p, n) if n < 512 else (self.s, n - 512)
        return ts.tiles[i] if i < len(ts.tiles) else ((0,) * 8,) * 8

    def pal(self, n):
        return self.p.pals[n] if n < 6 else self.s.pals[n]

    def meta(self, n):
        return self.p.meta[n] if n < 512 else self.s.meta[n - 512]

    def attr(self, n):
        return self.p.attr[n] if n < 512 else self.s.attr[n - 512]

    def layer_type(self, n):
        return self.attr(n) >> 12

    def draw(self, im, n, ox, oy, layers=(0, 1)):
        px = im.load()
        m = self.meta(n)
        for li in layers:
            for q in range(4):
                e = m[li * 4 + q]
                t, pal = self.tile(e & 1023), self.pal(e >> 12)
                for y in range(8):
                    for x in range(8):
                        v = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                        if v:
                            X, Y = ox + (q & 1) * 8 + x, oy + (q >> 1) * 8 + y
                            if 0 <= X < im.width and 0 <= Y < im.height:
                                px[X, Y] = tuple(pal[v][:3]) + (255,) if im.mode == 'RGBA' else tuple(pal[v][:3])

    def used_tiles(self, extra_meta=()):
        u = set()
        for m in self.s.meta + list(extra_meta):
            for e in m:
                if e & 1023 >= 512:
                    u.add((e & 1023) - 512)
        return u

    def blank_ids(self):
        return [512 + i for i, m in enumerate(self.s.meta) if not any(m)]


# palette slot per tileset, and the colour indices the cacti use there (free in both: nothing in either tileset draws with them)
SLOT = {'tiksi_desert': 6, 'tiksi': 8}
INDICES = (5, 6, 7, 8, 10, 11, 12, 13, 14, 15)
IDS = (0x207, 0x20B, 0x20C, 0x20D, 0x20E, 0x20F)   # blank in gTileset_Tiksi, _TiksiDesert and _TiksiNorth (before the "twins" at 0x210)
MB_NORMAL = 0x00
GROUND = 0x211                                      # the plain sand both maps are mostly made of
SAND_SHADE = (208, 176, 112)                       # the sand's own darker shade (palette 09 index 14), for the ground shadow


def pal_free(pair, slot):
    """colour indices of a palette that no tile of the secondary set draws with"""
    used = set()
    for m in pair.s.meta:
        for e in m:
            if e >> 12 == slot:
                for row in pair.tile(e & 1023):
                    used |= set(row)
    return [i for i in range(1, 16) if i not in used]


class Kit:
    """the cacti packed into one Tiksi tileset (in memory)"""
    PIECES = [('barrel', 0, 0, 'C'), ('barrel_flower', 0, 0, 'C'), ('saguaro_small', 0, 1, 'C'), ('saguaro_small', 0, 0, 'N'),
              ('saguaro_tall', 0, 1, 'C'), ('saguaro_tall', 0, 0, 'N')]
    # id order: barrel, flowered barrel, small saguaro foot, small top, tall foot, tall top. C = covered + solid, N = normal + walkable

    def __init__(self, secondary, art, m):
        self.pair = Pair(secondary)
        self.slot = SLOT[secondary]
        free = pal_free(self.pair, self.slot)
        assert set(INDICES) <= set(free), (secondary, free)
        cols = colours({k: recolour(v, m) for k, v in art.items()})
        assert len(cols) <= len(INDICES)
        pal = self.pair.s.pals[self.slot]
        self.old_pal = list(pal)
        self.index = {}
        for i, c in zip(INDICES, cols):
            pal[i] = c
            self.index[c] = i
        self.new_tiles = []                     # 8x8 tiles appended to the secondary
        self.first_tile = max(self.pair.used_tiles()) + 1          # after the last tile any metatile points at
        self.ids = {}
        ground = self.pair.meta(GROUND)
        gattr = self.pair.attr(GROUND)
        lookup = {}
        for (name, cx, cy, kind), mid in zip(self.PIECES, IDS):
            im = recolour(art[name], m).crop((cx * 16, cy * 16, cx * 16 + 16, cy * 16 + 16))
            top = []
            for q in range(4):
                qx, qy = (q & 1) * 8, (q >> 1) * 8
                t = tuple(tuple(self.index[im.getpixel((qx + x, qy + y))[:3]] if im.getpixel((qx + x, qy + y))[3] else 0
                                for x in range(8)) for y in range(8))
                if not any(any(r) for r in t):
                    top.append(0)
                    continue
                e = None
                for hf, vf in ((0, 0), (1, 0), (0, 1), (1, 1)):      # reuse a flipped copy where there is one
                    f = tuple(tuple(t[7 - y if vf else y][7 - x if hf else x] for x in range(8)) for y in range(8))
                    if f in lookup:
                        e = lookup[f] | hf << 10 | vf << 11
                        break
                if e is None:
                    n = 512 + self.first_tile + len(self.new_tiles)
                    self.new_tiles.append(t)
                    lookup[t] = n
                    e = n
                top.append(e | self.slot << 12)
            meta = list(ground[:4]) + top
            if kind == 'C':
                attr = MB_NORMAL | 1 << 12                     # covered: under sprites, solid (collision set on the map cell)
            else:
                attr = (gattr & 0xFF) | 0 << 12                # normal: the top layer over sprites, the sand's own behaviour
            self.pair.s.meta[mid - 512] = meta
            self.pair.s.attr[mid - 512] = attr
            self.ids[(name, cy, kind)] = mid
        # place the new tiles where the game will read them
        need = self.first_tile + len(self.new_tiles)
        while len(self.pair.s.tiles) < need:
            self.pair.s.tiles.append(((0,) * 8,) * 8)
        for i, t in enumerate(self.new_tiles):
            self.pair.s.tiles[self.first_tile + i] = t

    def counts(self):
        """tiles, colours, per-8x8 clashes (a tile whose pixels need colours its palette lacks)"""
        clashes = 0
        for mid in IDS:
            for e in self.pair.meta(mid)[4:]:
                if not e:
                    continue
                pal = self.pair.pal(e >> 12)
                for row in self.pair.tile(e & 1023):
                    for v in row:
                        if v and (v not in INDICES and v not in self.index.values()):
                            clashes += 1
        tiles_used = len(self.pair.used_tiles())
        return dict(new_tiles=len(self.new_tiles), first_tile=self.first_tile, tiles_after=tiles_used, tile_limit=512,
                    colours=len(self.index), slot=self.slot, indices=sorted(self.index.values()), clashes=clashes,
                    ids=[hex(i) for i in IDS])

    def place(self):
        """{piece: [(dx, dy, metatile, collision)]}: a cactus's cells relative to its foot"""
        i = self.ids
        return {'barrel': [(0, 0, i[('barrel', 0, 'C')], 1)],
                'barrel_flower': [(0, 0, i[('barrel_flower', 0, 'C')], 1)],
                'saguaro_small': [(0, 0, i[('saguaro_small', 1, 'C')], 1), (0, -1, i[('saguaro_small', 0, 'N')], 0)],
                'saguaro_tall': [(0, 0, i[('saguaro_tall', 1, 'C')], 1), (0, -1, i[('saguaro_tall', 0, 'N')], 0)]}


# ---------------------------------------------------------------- the 01 sheet

def label(d, xy, text, size=14, bold=False, fill=(40, 40, 40)):
    d.text(xy, text, font=font(size, bold), fill=fill)


def checker(w, h, s=4):
    im = Image.new('RGB', (w, h), (236, 236, 236))
    d = ImageDraw.Draw(im)
    for y in range(0, h, s):
        for x in range(0, w, s):
            if (x // s + y // s) % 2:
                d.rectangle((x, y, x + s - 1, y + s - 1), fill=(214, 214, 214))
    return im


def sheet01(path):
    art = cut()
    m, src = remap(art, SAND_SHADE)
    kit = Kit('tiksi_desert', art, m)
    kit2 = Kit('tiksi', art, m)
    S = 6
    W = 1500
    im = Image.new('RGB', (W, 2000), (250, 250, 247))
    d = ImageDraw.Draw(im)
    label(d, (24, 18), 'Tiksi cacti: the owner\'s four, cut and remapped', 26, True)
    label(d, (24, 54), 'Cut from sheet1_towns.png (Dawn Bronze\'s Public Gen 3 Tileset, saved at 2x, so halved); no pixel redrawn. Each colour moved 1:1 '
                       'onto a vanilla Emerald colour,', 15)
    label(d, (24, 74), 'nearest first, with every pair of touching colours keeping its light/dark order. The ground shadow goes onto the sand\'s own '
                       'darker shade. Shown at %dx.' % S, 15)
    y0 = 120
    names = ['barrel', 'barrel_flower', 'saguaro_small', 'saguaro_tall']
    titles = {'barrel': 'Barrel cactus', 'barrel_flower': 'With a flower', 'saguaro_small': 'Small saguaro', 'saguaro_tall': 'Tall saguaro'}
    # rows: original on white, original on checker, remapped on checker, remapped on Route 403's sand (as packed, from the kit)
    for k, n in enumerate(names):
        x = 24 + (k % 2) * 520
        if k == 2:
            y0 += 16 * S + 90
        a = art[n]
        r = recolour(a, m)
        h = a.height
        label(d, (x, y0), titles[n], 17, True)
        label(d, (x, y0 + 22), '1 metatile' if h == 16 else '2 metatiles: top walk-behind', 13, fill=(110, 110, 110))
        yy = y0 + 46
        for cap, img, bg in (('sheet', a, 'white'), ('cut', a, 'chk'), ('remapped', r, 'chk')):
            b = Image.new('RGB', (16, h), WHITE) if bg == 'white' else checker(16 * S, h * S, S * 2).resize((16, h))
            b.paste(img, (0, 0), img)
            big = b.resize((16 * S, h * S), Image.NEAREST)
            if bg == 'chk':
                c = checker(16 * S, h * S, S * 2)
                c.paste(img.resize((16 * S, h * S), Image.NEAREST), (0, 0), img.resize((16 * S, h * S), Image.NEAREST))
                big = c
            im.paste(big, (x, yy))
            d.rectangle((x - 1, yy - 1, x + 16 * S, yy + h * S), outline=(190, 190, 190))
            label(d, (x, yy + h * S + 4), cap, 13, fill=(110, 110, 110))
            x2 = x
            x += 16 * S + 16
        # as packed in the desert set, on its sand
        g = Image.new('RGB', (16, h), (0, 0, 0))
        for k, (dx, dy, mid, col) in enumerate(sorted(kit.place()[n], key=lambda t: t[1])):
            kit.pair.draw(g, mid, 0, (dy + (h // 16 - 1)) * 16)
        im.paste(g.resize((16 * S, h * S), Image.NEAREST), (x, yy))
        label(d, (x, yy + h * S + 4), 'packed, on 403\'s sand', 13, fill=(110, 110, 110))
    # palette table
    y = y0 + 32 * S + 100
    label(d, (24, y), 'Colour by colour', 20, True)
    y += 34
    order = sorted(m, key=lambda c: (c == SHADOW, -lum(c)))
    role = {(112, 200, 96): 'body, light', (96, 168, 104): 'body', (80, 120, 104): 'body, dark', (72, 80, 80): 'outline',
            (64, 56, 40): 'outline, shadow side', (120, 72, 72): 'ground shadow', (208, 224, 208): 'petal, light', (224, 184, 168): 'petal',
            (191, 185, 154): 'petal, shade', (224, 144, 104): 'flower centre'}
    for c in order:
        n = m[c]
        d.rectangle((24, y, 64, y + 26), fill=c, outline=(120, 120, 120))
        label(d, (74, y + 5), '%-3d %-3d %-3d' % c, 14)
        d.text((190, y + 1), '->', font=font(18, True), fill=(90, 90, 90))
        d.rectangle((230, y, 270, y + 26), fill=n, outline=(120, 120, 120))
        label(d, (280, y + 5), '%d %d %d' % n, 14)
        label(d, (400, y + 5), role.get(c, ''), 14)
        label(d, (580, y + 5), src.get(n, 'the sand\'s own shade (gTileset_TiksiDesert palette 09 [14])'), 14, fill=(100, 100, 100))
        label(d, (1030, y + 5), 'index %d' % kit.index[n], 14, fill=(100, 100, 100))
        y += 32
    # where it goes
    y += 18
    c1, c2 = kit.counts(), kit2.counts()
    label(d, (24, y), 'Where it goes', 20, True)
    y += 34
    lines = [
        'Ten colours, at indices %s of a palette that already exists in each set; none of those indices is drawn with by any tile there today:' % ', '.join(map(str, INDICES)),
        '    gTileset_TiksiDesert (Route 403): palette %02d, the deep sand\'s (only indices 1-3 in use)' % c1['slot'],
        '    gTileset_Tiksi (Mt. Drake\'s faces, 401, 402, 404...): palette %02d, Ube\'s (only indices 2, 3, 4 and 9 in use)' % c2['slot'],
        'Same indices in both, so the tiles are identical; only the palette number in the metatiles differs. No palette slot used up: the desert\'s palette 10 stays free.',
        'Metatiles %s in both sets (blank today in Tiksi, TiksiDesert and TiksiNorth): barrel, flowered barrel, small saguaro foot and top, tall foot and top.' % ', '.join(c1['ids']),
        'Feet are covered (under the player) and solid; the saguaros\' tops are normal (drawn over the player), walkable, with the sand\'s own behaviour.',
        'Tiles: %d new 8x8 tiles in each set (flipped copies reused). TiksiDesert: %d used after, of 512. Tiksi: %d used after, of 512.' % (c1['new_tiles'], c1['tiles_after'], c2['tiles_after']),
        'Clashes per 8x8: %d in TiksiDesert, %d in Tiksi (every tile\'s colours are in its palette).' % (c1['clashes'], c2['clashes']),
        'gTileset_TiksiNorth (406, 408) can\'t take the flowered one: its palettes have at most 6 free indices. The other three would fit in its palette 06 (a separate pass).',
    ]
    for t in lines:
        label(d, (24, y), t, 15)
        y += 24
    # packed tiles strip
    y += 16
    label(d, (24, y), 'The %d packed tiles, TiksiDesert palette %02d (x%d)' % (len(kit.new_tiles), kit.slot, S), 15, True)
    y += 26
    pal = kit.pair.s.pals[kit.slot]
    for k, t in enumerate(kit.new_tiles):
        tim = Image.new('RGB', (8, 8), (255, 0, 255))
        for yy in range(8):
            for xx in range(8):
                if t[yy][xx]:
                    tim.putpixel((xx, yy), pal[t[yy][xx]])
        im.paste(tim.resize((8 * S, 8 * S), Image.NEAREST), (24 + k * (8 * S + 6), y))
    y += 8 * S + 20
    im = im.crop((0, 0, W, y))
    im.save(path)
    return kit, kit2, m


if __name__ == '__main__':
    k1, k2, m = sheet01(os.path.join(HERE, '01_cacti_cut_and_remap.png'))
    print('origin/dev', REV[:10])
    print('desert', k1.counts())
    print('tiksi ', k2.counts())
    for a, b in m.items():
        print(a, '->', b)
