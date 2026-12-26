"""Draws Holon's maps on their real tiles for the G15 mockups. Installs nothing.

Holon's secondary tiles/metatiles and Holon Village's cells are read from the Z2 repair commit (1353b6de6d, on
claude/z2-fixes) when it isn't on dev yet, so the sheets show the repaired rocks, posts, bridges and 5x5 Mart.

usage: python -B dev_scripts/g15_holon/mockups/hr.py <MapName> <out.png> [scale]
"""
import json, os, struct, subprocess, sys, io
from PIL import Image, ImageDraw
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
D = lambda *p: os.path.join(ROOT, *p)                                  # noqa: E731
Z2 = '1353b6de6d'
Z2_FILES = {'data/tilesets/secondary/holon/tiles.png', 'data/tilesets/secondary/holon/metatiles.bin', 'data/layouts/HolonVillage/map.bin',
            'data/maps/HolonVillage/map.json'}
_cache = {}
BASE = os.environ.get('G15_BASE')        # the installer reads every file as it was at this commit (before G15), so it can be run again


def z2_merged():
    r = subprocess.run(['git', 'merge-base', '--is-ancestor', Z2, 'HEAD'], cwd=ROOT, capture_output=True)
    return r.returncode == 0


def blob(rel):
    """bytes of a repo file; Z2's version for the files it repaired, unless Z2 is in HEAD already"""
    if rel in _cache: return _cache[rel]
    data = None
    if BASE:
        r = subprocess.run(['git', 'show', f'{BASE}:{rel}'], cwd=ROOT, capture_output=True)
        if r.returncode == 0: data = r.stdout
    if data is None and rel in Z2_FILES and not z2_merged():
        r = subprocess.run(['git', 'show', f'{Z2}:{rel}'], cwd=ROOT, capture_output=True)
        if r.returncode == 0: data = r.stdout
    if data is None: data = open(D(rel), 'rb').read()
    _cache[rel] = data; return data


def load_pal(rel):
    l = blob(rel).decode().split('\n')[3:]
    return [tuple(int(v) for v in x.split()) for x in l if x.strip()]


class Tileset:
    def __init__(self, tiles_dir, pal_dir, meta_dir):
        im = Image.open(io.BytesIO(blob(f'data/tilesets/{tiles_dir}/tiles.png'))); px = im.load()
        self.tiles = [tuple(tuple(px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)) for y in range(8)) for ty in range(im.height // 8) for tx in range(im.width // 8)]
        self.pals = [load_pal(f'data/tilesets/{pal_dir}/palettes/{i:02d}.pal') for i in range(16 if 'secondary' in pal_dir else 6)]
        while len(self.pals) < 16: self.pals.append(self.pals[0])
        raw = blob(f'data/tilesets/{meta_dir}/metatiles.bin')
        self.meta = [list(struct.unpack_from('<8H', raw, i)) for i in range(0, len(raw), 16)]
        a = blob(f'data/tilesets/{meta_dir}/metatile_attributes.bin')
        self.attr = list(struct.unpack('<%dH' % (len(a) // 2), a))


class Pair:
    def __init__(self, prim, sec):
        self.p, self.s = prim, sec
    def tile(self, n):
        ts, i = (self.p, n) if n < 512 else (self.s, n - 512)
        return ts.tiles[i] if i < len(ts.tiles) else ((0,) * 8,) * 8
    def pal(self, n): return self.p.pals[n] if n < 6 else self.s.pals[n]
    def meta(self, n): return self.p.meta[n] if n < 512 else self.s.meta[n - 512]
    def attr(self, n):
        a = self.p.attr if n < 512 else self.s.attr; i = n if n < 512 else n - 512
        return a[i] if i < len(a) else 0
    def draw(self, im, n, ox, oy, layers=(0, 1)):
        px = im.load(); m = self.meta(n)
        for li in layers:
            for q in range(4):
                e = m[li * 4 + q]; t, pal = self.tile(e & 1023), self.pal(e >> 12)
                for y in range(8):
                    for x in range(8):
                        v = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                        if v or li == 0:
                            c = pal[v] if v else pal[0]
                            px[ox + (q & 1) * 8 + x, oy + (q >> 1) * 8 + y] = tuple(c[:3]) + (255,)
    def metatile_img(self, n):
        im = Image.new('RGBA', (16, 16)); self.draw(im, n, 0, 0); return im


def holon_pair():
    if 'pair' not in _cache:
        prim = Tileset('primary/general', 'primary/general_holon', 'primary/general')
        sec = Tileset('secondary/holon', 'secondary/holon', 'secondary/holon')
        _cache['pair'] = Pair(prim, sec)
    return _cache['pair']


def load(name):
    d = json.loads(blob(f'data/maps/{name}/map.json'))
    lay = next(l for l in json.loads(blob('data/layouts/layouts.json'))['layouts'] if l and l['id'] == d['layout'])
    w, h = lay['width'], lay['height']
    cells = list(struct.unpack('<%dH' % (w * h), blob(lay['blockdata_filepath'])[:2 * w * h]))
    return d, w, h, cells


def sprite(gfx):
    """an overworld sprite's first frame as RGBA, or None"""
    g = gfx.replace('OBJ_EVENT_GFX_', '').lower()
    special = {'brendan': 'graphics/object_events/pics/people/brendan/walking.png', 'may': 'graphics/object_events/pics/people/may/walking.png'}
    cands = [special[g]] if g in special else []
    cands += [f'graphics/object_events/pics/{k}/{g}.png' for k in ('people', 'pokemon', 'misc')]
    for c in cands:
        if os.path.exists(D(c)): break
    else: return None
    s = Image.open(D(c)); hgt = 32 if s.height >= 32 else s.height; w = 16 if s.width % 16 == 0 and s.height <= 32 else 32
    if s.height == 64: hgt, w = 64, 64
    sp = s.crop((0, 0, w, hgt)); a = sp.convert('RGBA')
    if sp.mode == 'P':
        mask = Image.new('L', sp.size); mask.putdata([255 if v else 0 for v in sp.get_flattened_data()]); a.putalpha(mask)
    return a


def put(im, a, x, y):
    """a sprite standing on cell (x, y)"""
    im.alpha_composite(a, (x * 16 + 8 - a.width // 2, y * 16 + 16 - a.height))


def render(name=None, cells=None, w=None, objects=True, pair=None, extra=()):
    pair = pair or holon_pair(); d = None
    if name: d, w, h, c0 = load(name); cells = cells or c0
    h = len(cells) // w
    im = Image.new('RGBA', (w * 16, h * 16), (0, 0, 0, 255)); tops = []
    for i, v in enumerate(cells):
        x, y, m = i % w * 16, i // w * 16, v & 1023
        pair.draw(im, m, x, y, layers=(0,))
        if pair.attr(m) >> 12 & 0xF == 1: pair.draw(im, m, x, y, layers=(1,))
        else: tops.append((m, x, y))
    sp = []
    if objects and d:
        for o in d['object_events']: sp.append((o['y'], o['x'], o['graphics_id']))
    sp += list(extra)
    for y, x, g in sorted(sp, key=lambda t: (t[0], t[1])):
        a = sprite(g) if isinstance(g, str) else g
        if a is None: ImageDraw.Draw(im).rectangle((x * 16 + 3, y * 16 - 10, x * 16 + 12, y * 16 + 14), fill=(200, 40, 40, 255))
        else: put(im, a, x, y)
    for m, x, y in tops: pair.draw_top(im, m, x, y) if hasattr(pair, 'draw_top') else _top(pair, im, m, x, y)
    return im, w, h


def _top(pair, im, n, ox, oy):
    px = im.load(); m = pair.meta(n)
    for q in range(4):
        e = m[4 + q]; t, pal = pair.tile(e & 1023), pair.pal(e >> 12)
        for y in range(8):
            for x in range(8):
                v = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                if v: px[ox + (q & 1) * 8 + x, oy + (q >> 1) * 8 + y] = tuple(pal[v][:3]) + (255,)


def grid(im, w, h, s=2, step=1):
    im = im.resize((im.width * s, im.height * s), Image.NEAREST); dr = ImageDraw.Draw(im)
    for x in range(0, w, step): dr.text((x * 16 * s + 2, 1), str(x), fill=(255, 255, 0, 255))
    for y in range(0, h, step): dr.text((1, y * 16 * s + 2), str(y), fill=(255, 255, 0, 255))
    for x in range(0, w * 16 * s, 16 * s): dr.line((x, 0, x, im.height), fill=(255, 255, 255, 40))
    for y in range(0, h * 16 * s, 16 * s): dr.line((0, y, im.width, y), fill=(255, 255, 255, 40))
    return im


if __name__ == '__main__':
    name, out = sys.argv[1], sys.argv[2]; s = int(sys.argv[3]) if len(sys.argv) > 3 else 2
    im, w, h = render(name)
    grid(im, w, h, s).save(out)


def _dirs(sym):
    """gTileset_X -> (tiles dir, palettes dir, metatiles dir), read off src/data/tilesets"""
    import re
    n = sym[len('gTileset_'):]
    hd = open(D('src/data/tilesets/headers.h')).read()
    m = re.search(r'const struct Tileset %s =\s*\{(.*?)\};' % sym, hd, re.S).group(1)
    t = re.search(r'\.tiles = gTilesetTiles_(\w+)', m).group(1); p = re.search(r'\.palettes = gTilesetPalettes_(\w+)', m).group(1)
    mt = re.search(r'\.metatiles = gMetatiles_(\w+)', m).group(1)
    g = open(D('src/data/tilesets/graphics.h')).read(); mh = open(D('src/data/tilesets/metatiles.h')).read()
    td = re.search(r'gTilesetTiles_%s\[\] = INC\w+\("data/tilesets/(\w+/\w+)/' % t, g).group(1)
    pd = re.search(r'gTilesetPalettes_%s\[\]\[16\] =\s*\{\s*INC\w+\("data/tilesets/(\w+/\w+)/palettes' % p, g).group(1)
    md = re.search(r'gMetatiles_%s\[\] = INCBIN_U16\("data/tilesets/(\w+/\w+)/metatiles' % mt, mh).group(1)
    return td, pd, md


def pair_of(prim, sec):
    k = ('pair', prim, sec)
    if k not in _cache:
        _cache[k] = Pair(Tileset(*_dirs(prim)), Tileset(*_dirs(sec)))
    return _cache[k]


def layout_of(name):
    """cells, w, h, pair of a layout by its folder name or LAYOUT_ id"""
    lay = next(l for l in json.loads(blob('data/layouts/layouts.json'))['layouts'] if l and (l['id'] == name or l['name'] == name + '_Layout' or l['blockdata_filepath'].split('/')[-2] == name))
    w, h = lay['width'], lay['height']
    cells = list(struct.unpack('<%dH' % (w * h), blob(lay['blockdata_filepath'])[:2 * w * h]))
    return cells, w, h, pair_of(lay['primary_tileset'], lay['secondary_tileset'])


OLD = '1d1d50b3a2~1'          # the last commit with Emerald's own Hoenn town maps (Rustboro City, for its stone-brick pieces)


def old_layout(folder, w, h):
    r = subprocess.run(['git', 'show', f'{OLD}:data/layouts/{folder}/map.bin'], cwd=ROOT, capture_output=True, check=True).stdout
    return list(struct.unpack('<%dH' % (w * h), r[:2 * w * h]))


class _OldTileset(Tileset):
    """a tileset as it was at OLD (vanilla Emerald's own pieces, before this game changed them)"""
    def __init__(self, d, n_pals):
        g = lambda rel: subprocess.run(['git', 'show', f'{OLD}:data/tilesets/{d}/{rel}'], cwd=ROOT, capture_output=True, check=True).stdout  # noqa: E731
        im = Image.open(io.BytesIO(g('tiles.png'))); px = im.load()
        self.tiles = [tuple(tuple(px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)) for y in range(8)) for ty in range(im.height // 8) for tx in range(im.width // 8)]
        self.pals = []
        for i in range(n_pals):
            l = g(f'palettes/{i:02d}.pal').decode().split('\n')[3:]
            self.pals.append([tuple(int(v) for v in x.split()) for x in l if x.strip()])
        while len(self.pals) < 16: self.pals.append(self.pals[0])
        raw = g('metatiles.bin'); self.meta = [list(struct.unpack_from('<8H', raw, i)) for i in range(0, len(raw), 16)]
        a = g('metatile_attributes.bin'); self.attr = list(struct.unpack('<%dH' % (len(a) // 2), a))


def old_pair(sec_dir, prim_dir='primary/general'):
    k = ('old', prim_dir, sec_dir)
    if k not in _cache: _cache[k] = Pair(_OldTileset(prim_dir, 6), _OldTileset(sec_dir, 16))
    return _cache[k]
