"""Phase G2: two ways to make Surf matter in southern Tosa. Mockups only, drawn from the maps as they are.

  1  Tosa Port's harbour opens onto Route 313: Surf off the quay, south into the open sea. No new tiles, only a
     connection both ways (Route 313's top edge is free east of Route 312).
  2  A creek from Moongrove Marsh's little pond, through the trees on the south side, out to Route 314. The
     marsh's own pond pieces; the mouth would need a sandy shore where it meets the sea.

usage: <venv python> -B dev_scripts/g2_moves/mock_sea_routes.py      writes dev_scripts/g2_moves/mockups/sea_routes.png
"""
import json, os, struct, sys
from PIL import Image, ImageDraw
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'train_ui'))
import render_layout as R
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mockups'); os.makedirs(OUT, exist_ok=True)
LAY = {l['id']: l for l in json.load(open(os.path.join(ROOT, 'data/layouts/layouts.json')))['layouts'] if l}
TS = {}


def grid(lid):
    l = LAY[lid]; w, h = l['width'], l['height']
    b = struct.unpack('<%dH' % (w * h), open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read())
    return [[b[y * w + x] & 0x3FF for x in range(w)] for y in range(h)], l


def draw(g, l, x0=0, y0=0, w=None, h=None):
    k = (l['primary_tileset'], l['secondary_tileset'])
    if k not in TS: TS[k] = (R.Tilesets(*k), {})
    ts, cache = TS[k]
    w = w or len(g[0]) - x0; h = h or len(g) - y0
    im = Image.new('RGB', (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            m = g[y0 + y][x0 + x]
            if m not in cache: cache[m] = ts.metatile(m)
            im.paste(cache[m], (x * 16, y * 16))
    return im


def stack(top, bottom, label_y=None):
    im = Image.new('RGB', (max(top.width, bottom.width), top.height + bottom.height)); im.paste(top, (0, 0)); im.paste(bottom, (0, top.height))
    d = ImageDraw.Draw(im); d.line([(0, top.height), (im.width, top.height)], fill=(255, 255, 255), width=1)
    return im


# 1  Tosa Port over Route 313
port, pl = grid('LAYOUT_TOSA_PORT'); r313, l313 = grid('LAYOUT_ROUTE313')
OFF = 82                                                     # Route 313 x under Tosa Port's x 0
one = stack(draw(port, pl, 0, 22, 38, 18), draw(r313, l313, OFF, 0, 38, 12))
d = ImageDraw.Draw(one, 'RGBA')
for y in range(31 * 16, 22 * 16 + 18 * 16 + 9 * 16, 24):    # Surf path off the quay's end, south into Route 313
    d.ellipse([19 * 16 + 4, y - 22 * 16 + 4 - 0, 19 * 16 + 12, y - 22 * 16 + 12], fill=(255, 255, 255, 200))
# 2  Moongrove Marsh's creek over Route 314
mm, ml = grid('LAYOUT_MOONGROVE_MARSH'); r314, l314 = grid('LAYOUT_ROUTE314')
for y in range(22, 40):
    mm[y][24], mm[y][25], mm[y][26], mm[y][27] = 0x0b8, 0x0a1, 0x0a1, 0x0ba
    for x in (22, 23, 28, 29):                               # a grass bank either side, cut through the tree line
        if y >= 37: mm[y][x] = 0x001
mm[18][24:28] = [0x0b0, 0x0b1, 0x0b1, 0x0b2]
two = stack(draw(mm, ml, 10, 14, 26, 26), draw(r314, l314, 60, 0, 26, 12))
K = 2
one, two = [i.resize((i.width * K, i.height * K), Image.NEAREST) for i in (one, two)]
S = Image.new('RGB', (one.width + two.width + 60, max(one.height, two.height) + 70), (250, 250, 246)); d = ImageDraw.Draw(S)
d.text((20, 14), "1  Tosa Port (top) joined to Route 313 (below the line): Surf off the quay. No new tiles.", fill=(30, 30, 30))
d.text((one.width + 40, 14), "2  Moongrove Marsh: a creek from the pond to Route 314 (below the line). Mouth needs a shore.", fill=(30, 30, 30))
S.paste(one, (20, 50)); S.paste(two, (one.width + 40, 50))
S.save(os.path.join(OUT, 'sea_routes.png')); print('ok', S.size)
