"""Shared drawing for the Tiksi mockups (read only: nothing here writes to a tileset or a map).

Everything is drawn from metatiles already in the repo. A "look" is a palette edit: `Tiles.recolour` swaps whole colours, as a
new .pal file would, so each look costs a palette and not new tiles.
"""
import json, os, struct, sys
from functools import lru_cache
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
OUT = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'mockups')
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'rail_tileset'))
import tsio  # noqa: E402

PEOPLE = os.path.join(ROOT, 'graphics', 'object_events', 'pics', 'people')


def font(n, bold=False):
    return ImageFont.truetype('/System/Library/Fonts/Helvetica.ttc', n, index=1 if bold else 0)


def snap(c):
    """nearest colour the GBA can show"""
    return tuple(min(255, round(min(v, 248) / 8) * 8) for v in c)


class Tiles:
    def __init__(self, secondary, primary='general'):
        self.p = tsio.Pair('primary/' + primary, 'secondary/' + secondary)
        self.pals = {}

    def recolour(self, pal, colours):
        """colours: {index: rgb} for one palette"""
        cur = list(self.p.pal(pal))
        for i, c in colours.items():
            cur[i] = snap(c)
        self.pals[pal] = cur
        self.img.cache_clear()
        return self

    def pal(self, n):
        return self.pals.get(n) or self.p.pal(n)

    @lru_cache(None)
    def img(self, m, layers=(0, 1)):
        im = Image.new('RGBA', (16, 16), (0, 0, 0, 0))
        px = im.load()
        mt = self.p.meta(m)
        for li in layers:
            for i in range(4):
                e = mt[li * 4 + i]
                t, pal = self.p.tile(e & 1023), self.pal(e >> 12)
                for y in range(8):
                    for x in range(8):
                        v = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                        if v:
                            px[(i & 1) * 8 + x, (i >> 1) * 8 + y] = tuple(pal[v]) + (255,)
        return im


def person(im, name, x, y, frame=0, h=32):
    """an overworld sprite standing on cell x, y"""
    s = Image.open(os.path.join(PEOPLE, name + '.png'))
    w = 16 if s.height <= 32 else 32
    s = s.crop((frame * w, 0, frame * w + w, s.height))
    a = s.convert('RGBA')
    z = Image.new('L', s.size)
    z.putdata([255 if v else 0 for v in s.getdata()])
    a.putalpha(z)
    im.paste(a, (x * 16 + 8 - w // 2, y * 16 + 16 - s.height), a)


def maps(name):
    d = json.load(open(f'{ROOT}/data/maps/{name}/map.json'))
    return d


@lru_cache(None)
def layouts():
    return {l['id']: l for l in json.load(open(ROOT + '/data/layouts/layouts.json'))['layouts'] if l}


def layout(name):
    l = layouts()[maps(name)['layout']]
    raw = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read()
    return l, struct.unpack('<%dH' % (len(raw) // 2), raw)


def wrap(d, text, f, width):
    out = []
    for para in text.split('\n'):
        cur = ''
        for w in para.split():
            t = (cur + ' ' + w).strip()
            if d.textlength(t, font=f) > width and cur:
                out.append(cur); cur = w
            else:
                cur = t
        out.append(cur)
    return out


def paragraph(d, x, y, text, f, width, fill, lead=1.3):
    for line in wrap(d, text, f, width):
        d.text((x, y), line, font=f, fill=fill)
        y += int(f.size * lead)
    return y
