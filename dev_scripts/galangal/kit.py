"""Shared drawing for the Galangal Forest and Challenger's Trail mockups (read only: nothing here writes a tileset or a map).

A map is a grid of cells. A cell is a General / gTileset_TosaPort metatile id (int), or (tileset, id) for a piece borrowed from
another tileset (it gets copied into the map's own tileset when built), or ('new', name) for art drawn for this work.
Heights come from dev_scripts/kantu_falls/cliffs.py, so every cliff face is General's own rock.
"""
import os, sys
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
OUT = os.path.join(ROOT, 'dev_scripts', 'galangal', 'mockups')
os.makedirs(OUT, exist_ok=True)
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'kantu_falls'))
import render as KR  # noqa: E402

PEOPLE = os.path.join(ROOT, 'graphics', 'object_events', 'pics', 'people')
_ts = {}


def ts(name='gTileset_TosaPort'):
    if name not in _ts: _ts[name] = KR.TS(name)
    return _ts[name]


NEW = {}  # name -> 16x16 RGBA image, filled by the art modules


def cell_img(c):
    if isinstance(c, int): return ts().img(c & 1023).convert('RGBA')
    if c[0] == 'new': return NEW[c[1]]
    if c[0] == 'over':                      # ('over', under, top): a prop drawn over a ground cell
        im = cell_img(c[1]).copy(); im.alpha_composite(cell_img(c[2])); return im
    return ts(c[0]).img(c[1]).convert('RGBA')


def render(g, scale=1):
    h, w = len(g), len(g[0]); im = Image.new('RGBA', (w * 16, h * 16)); cache = {}
    for y in range(h):
        for x in range(w):
            k = g[y][x]
            if k not in cache: cache[k] = cell_img(k)
            im.paste(cache[k], (x * 16, y * 16))
    return im if scale == 1 else im.resize((im.width * scale, im.height * scale), Image.NEAREST)


def person(im, name, x, y, frame=0, face=None):
    """an overworld sprite standing on cell x, y (frame 0 south, 1 north, 2 west; east is west flipped)"""
    p = os.path.join(PEOPLE, name + '.png')
    if not os.path.exists(p): p = os.path.join(PEOPLE, name, 'walking.png')
    s = Image.open(p)
    fw = 16 if s.width % 32 and s.height <= 32 else (32 if s.height > 32 else 16)
    flip = False
    if face is not None: frame, flip = {'S': (0, False), 'N': (1, False), 'W': (2, False), 'E': (2, True)}[face]
    s = s.crop((frame * fw, 0, frame * fw + fw, s.height))
    a = s.convert('RGBA'); z = Image.new('L', s.size); z.putdata([255 if v else 0 for v in s.getdata()]); a.putalpha(z)
    if flip: a = a.transpose(Image.FLIP_LEFT_RIGHT)
    im.alpha_composite(a, (x * 16 + 8 - fw // 2, y * 16 + 16 - s.height))


def font(n, bold=False):
    return ImageFont.truetype('/System/Library/Fonts/Helvetica.ttc', n, index=1 if bold else 0)


def label(im, text, sub=None):
    """a caption strip above the picture"""
    f, g = font(18, True), font(13)
    lines = [l for l in (sub or '').split('\n') if l]
    hh = 30 + 18 * len(lines)
    o = Image.new('RGBA', (max(im.width, 700), im.height + hh), (24, 24, 28, 255)); d = ImageDraw.Draw(o)
    d.text((8, 6), text, font=f, fill=(255, 255, 255))
    for i, l in enumerate(lines): d.text((8, 30 + 18 * i), l, font=g, fill=(200, 200, 200))
    o.alpha_composite(im, (0, hh)); return o


def ruler(im, w, h, k=16, step=4):
    o = Image.new('RGBA', (im.width + 22, im.height + 14), (24, 24, 28, 255)); o.alpha_composite(im, (22, 14)); d = ImageDraw.Draw(o)
    for x in range(0, w, step): d.text((22 + x * k + 1, 1), str(x), fill=(255, 255, 255))
    for y in range(0, h, step): d.text((1, 14 + y * k), str(y), fill=(255, 255, 255))
    return o


def marks(im, pts, k=16):
    """numbered pins: [(x, y, text, colour)]"""
    d = ImageDraw.Draw(im); f = font(max(9, k * 10 // 16), True)
    for x, y, t, c in pts:
        cx, cy = x * k + k // 2, y * k + k // 2; r = max(6, k * 7 // 16)
        d.ellipse((cx - r, cy - r, cx + r, cy + r), fill=c, outline=(255, 255, 255))
        d.text((cx, cy), t, font=f, fill=(255, 255, 255), anchor='mm')
    return im
