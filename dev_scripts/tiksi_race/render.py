"""Draws a Tiksi map on its real tiles, with a grid, for the climbing race mockups.

usage: .venv/bin/python -B dev_scripts/tiksi_race/render.py <MapName> <out.png> [scale]
"""
import json, os, struct, sys
from PIL import Image, ImageDraw
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
D = lambda *p: os.path.join(ROOT, *p)


def load_pal(path):
    l = open(path).read().split('\n')[3:]
    return [tuple(int(v) for v in x.split()) for x in l if x.strip()]


class Tileset:
    def __init__(self, kind, name, tiles_from=None):
        d = D('data', 'tilesets', kind, name); t = D('data', 'tilesets', kind, tiles_from or name)
        im = Image.open(os.path.join(t, 'tiles.png')); px = im.load()
        self.tiles = [tuple(tuple(px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)) for y in range(8)) for ty in range(im.height // 8) for tx in range(im.width // 8)]
        self.pals = [load_pal(os.path.join(d, 'palettes', '%02d.pal' % i)) for i in range(16)]
        raw = open(os.path.join(t if tiles_from and not os.path.exists(os.path.join(d, 'metatiles.bin')) else d, 'metatiles.bin'), 'rb').read()
        self.meta = [list(struct.unpack_from('<8H', raw, i)) for i in range(0, len(raw), 16)]
        a = open(os.path.join(d if os.path.exists(os.path.join(d, 'metatile_attributes.bin')) else t, 'metatile_attributes.bin'), 'rb').read()
        self.attr = list(struct.unpack('<%dH' % (len(a) // 2), a))


def folder(sym):
    h = open(D('src', 'data', 'tilesets', 'graphics.h')).read()
    import re
    m = re.search(r'gTilesetTiles_' + sym[len('gTileset_'):] + r'\[\] = INCGFX_U32\("data/tilesets/(\w+)/(\w+)/tiles', h)
    p = re.search(r'gTilesetPalettes_' + sym[len('gTileset_'):] + r'\[\]\[16\] =\s*\{\s*INCBIN_U16\("data/tilesets/(\w+)/(\w+)/palettes', h)
    return m and (m.group(1), m.group(2)), p and (p.group(1), p.group(2))


class Pair:
    def __init__(self, prim, sec):
        self.p = Tileset('primary', prim[1], prim[0]); self.s = Tileset('secondary', sec[1], sec[0])
    def tile(self, n):
        ts, i = (self.p, n) if n < 512 else (self.s, n - 512)
        return ts.tiles[i] if i < len(ts.tiles) else ((0,) * 8,) * 8
    def pal(self, n): return self.p.pals[n] if n < 6 else self.s.pals[n]
    def meta(self, n): return self.p.meta[n] if n < 512 else self.s.meta[n - 512]
    def attr(self, n): return self.p.attr[n] if n < 512 else self.s.attr[n - 512]
    def draw(self, im, n, ox, oy, layers=(0, 1)):
        px = im.load(); m = self.meta(n)
        for li in layers:
            for q in range(4):
                e = m[li * 4 + q]; t, pal = self.tile(e & 1023), self.pal(e >> 12)
                for y in range(8):
                    for x in range(8):
                        v = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                        if v or li == 0 and q >= 0 and False: pass
                        if v:
                            px[ox + (q & 1) * 8 + x, oy + (q >> 1) * 8 + y] = tuple(pal[v][:3]) + (255,)


def load(name):
    d = json.load(open(D('data', 'maps', name, 'map.json')))
    lay = next(l for l in json.load(open(D('data', 'layouts', 'layouts.json')))['layouts'] if l and l['id'] == d['layout'])
    w, h = lay['width'], lay['height']
    cells = list(struct.unpack('<%dH' % (w * h), open(D(lay['blockdata_filepath']), 'rb').read()[:2 * w * h]))
    known = {'gTileset_General_Tiksi': ('general', 'general_tiksi'), 'gTileset_General': ('general', 'general'), 'gTileset_DrakeCamp': ('drake_camp', 'drake_camp'),
             'gTileset_Tiksi': ('tiksi', 'tiksi'), 'gTileset_MtDrake': ('mt_drake', 'mt_drake')}
    (pt, pp), (st, sp) = known[lay['primary_tileset']], known[lay['secondary_tileset']]
    pair = Pair((pt, pp), (st, sp))
    return d, w, h, cells, pair


def person(im, gfx, x, y, frame=0, flip=False):
    g = gfx.replace('OBJ_EVENT_GFX_', '').lower()
    special = {'sneasler': D('graphics', 'pokemon', 'sneasler', 'overworld.png'), 'brendan': D('graphics', 'object_events', 'pics', 'people', 'brendan', 'walking.png')}
    for path in ((special[g],) if g in special else ()) + (D('graphics', 'object_events', 'pics', 'people', g + '.png'), D('graphics', 'object_events', 'pics', 'pokemon', g + '.png'), D('graphics', 'object_events', 'pics', 'misc', g + '.png')):
        if os.path.exists(path): break
    else:
        ImageDraw.Draw(im).rectangle((x * 16 + 3, y * 16 - 10, x * 16 + 12, y * 16 + 14), fill=(200, 40, 40, 255)); return
    s = Image.open(path); hgt = 32 if s.height >= 32 else s.height; w = 16 if s.height == 32 and s.width % 16 == 0 else 32
    if s.height == 64: hgt, w = 32, 32
    sp = s.crop((frame * w, 0, frame * w + w, hgt))
    if flip: sp = sp.transpose(Image.FLIP_LEFT_RIGHT)
    a = sp.convert('RGBA')
    if sp.mode == 'P':
        mask = Image.new('L', sp.size); mask.putdata([255 if v else 0 for v in list(sp.get_flattened_data() if hasattr(sp, 'get_flattened_data') else sp.getdata())]); a.putalpha(mask)
    im.alpha_composite(a, (x * 16 + 8 - w // 2, y * 16 + 16 - hgt))


def render(name, cells=None, extra=(), objects=True, crop=None):
    d, w, h, c0, pair = load(name); cells = cells or c0
    im = Image.new('RGBA', (w * 16, h * 16), (0, 0, 0, 255)); tops = []
    for i, v in enumerate(cells):
        x, y, m = i % w * 16, i // w * 16, v & 1023
        pair.draw(im, m, x, y, layers=(0,))
        if pair.attr(m) >> 12 == 1: pair.draw(im, m, x, y, layers=(1,))
        else: tops.append((m, x, y))
    sp = []
    if objects:
        for o in d['object_events']:
            mv = o['movement_type']; f = {'MOVEMENT_TYPE_FACE_UP': (1, 0), 'MOVEMENT_TYPE_FACE_LEFT': (2, 0), 'MOVEMENT_TYPE_FACE_RIGHT': (2, 1)}.get(mv, (0, 0))
            sp.append((o['y'], o['x'], o['graphics_id'], f))
    for e in extra: sp.append(e)
    for y, x, g, f in sorted(sp): person(im, g, x, y, *f)
    for m, x, y in tops: pair.draw(im, m, x, y, layers=(1,))
    return im, pair, w, h


if __name__ == '__main__':
    name, out = sys.argv[1], sys.argv[2]; s = int(sys.argv[3]) if len(sys.argv) > 3 else 2
    im, pair, w, h = render(name)
    im = im.resize((im.width * s, im.height * s), Image.NEAREST); dr = ImageDraw.Draw(im)
    for x in range(w):
        dr.text((x * 16 * s + 2, 1), str(x), fill=(255, 255, 0, 255))
    for y in range(h):
        dr.text((1, y * 16 * s + 2), str(y), fill=(255, 255, 0, 255))
    for x in range(0, w * 16 * s, 16 * s): dr.line((x, 0, x, im.height), fill=(255, 255, 255, 50))
    for y in range(0, h * 16 * s, 16 * s): dr.line((0, y, im.width, y), fill=(255, 255, 255, 50))
    im.save(out)
