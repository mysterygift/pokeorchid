"""The woods' two mouths on the routes: Route 305's west end and Route 304's east end become a band of the woods' canopy, as
Route 104's is, and the road runs into a dark gap in it. The warp is the gap's last column (an arrow warp, west on 305, east on 304).
Before / after at 3x, with the player. Both routes keep gTileset_TosaPort; the dark paving (Rustboro's 0x205) is copied into one of
Tosa Port's blank metatile slots when built.
usage: .venv/bin/python -B dev_scripts/galangal/routes_mock.py
"""
import os, struct, sys, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kit import *  # noqa
import forest as F
from PIL import Image


def load(m):
    l = {x['id']: x for x in json.load(open(ROOT + '/data/layouts/layouts.json'))['layouts'] if x}[json.load(open(f'{ROOT}/data/maps/{m}/map.json'))['layout']]
    b = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read(); w = l['width']
    v = struct.unpack('<%dH' % (len(b) // 2), b); return [[c & 1023 for c in v[y * w:(y + 1) * w]] for y in range(len(v) // w)]


def band(g, x0, x1, gap_rows, dark_cols):
    """fill columns x0..x1 with the woods' canopy (2 x 2 trees on the map's even grid), leaving the road's rows open"""
    H = len(g); tree = lambda i, j: (2 * j not in gap_rows) and x0 <= 2 * i <= x1 - 1 or not (0 <= 2 * j < H)
    for j in range(H // 2):
        for i in range(x0 // 2, (x1 + 1) // 2):
            if not tree(i, j): continue
            up, dn = tree(i, j - 1), tree(i, j + 1); lf, rt = tree(i - 1, j) or 2 * i - 2 < 0, tree(i + 1, j) or 2 * i + 2 >= len(g[0])
            a, b = 2 * i, 2 * j
            g[b][a] = (F.T_TL if lf else F.T_TL_SIDE) if up else F.T_TL_TOP
            g[b][a + 1] = (F.T_TR if rt else F.T_TR_SIDE) if up else F.T_TR_TOP
            g[b + 1][a] = F.T_BL if dn else (F.T_BL_FOOT if lf else F.T_BL_CORNER)
            g[b + 1][a + 1] = F.T_BR if dn else (F.T_BR_FOOT if rt else F.T_BR_CORNER)
    for y in gap_rows:
        for k, x in enumerate(dark_cols): g[y][x] = ('new', 'mouth%d' % (3 - k // 2))   # dark_cols: from the edge inwards, two of each shade


def shot(g, x0, y0, w, h, player, title):
    im = render(g); person(im, 'brendan/walking', *player)
    im = im.crop((x0 * 16, y0 * 16, (x0 + w) * 16, (y0 + h) * 16))
    return im.resize((im.width * 3, im.height * 3), Image.NEAREST)


def pair(a, b, title, sub):
    o = Image.new('RGBA', (a.width + b.width + 16, max(a.height, b.height) + 22), (24, 24, 28, 255)); d = ImageDraw.Draw(o)
    d.text((4, 2), 'NOW', font=font(14, True), fill=(255, 255, 255)); d.text((a.width + 20, 2), 'AFTER', font=font(14, True), fill=(255, 255, 255))
    o.alpha_composite(a, (0, 22)); o.alpha_composite(b, (a.width + 16, 22)); return label(o, title, sub)


if __name__ == '__main__':
    from PIL import ImageDraw
    import art; art.make(2)
    import kit; kit.ImageDraw = ImageDraw
    # Route 305: its west end, where the road met the old join, becomes the band; you walk west into the gap
    g0 = load('Route305'); g1 = [r[:] for r in g0]
    band(g1, 0, 7, (16, 17), range(0, 8)); g1[16][8], g1[17][8] = 0x118, 0x128      # the road's rounded end
    pair(shot(g0, 0, 8, 16, 18, (5, 16, 0, 'W'), ''), shot(g1, 0, 8, 16, 18, (5, 16, 0, 'W'), ''),
         'Route 305, west end: the way into Galangal Forest (3x)',
         'The old join to the wood goes. A band of the woods canopy closes the route, as on Route 104; the road runs into a dark gap.\n'
         'The warp is the gap\'s edge column (west arrow warp). You arrive in the wood at its east edge.').save(os.path.join(OUT, 'galangal_3_route305.png'))
    # Route 304: its east end; you come out of the wood here walking west, and the road carries on to Kantu Falls
    g0 = load('Route304'); g1 = [r[:] for r in g0]
    band(g1, 42, 49, (14, 15), range(49, 41, -1)); g1[14][41], g1[15][41] = 0x11A, 0x12A
    pair(shot(g0, 34, 6, 16, 18, (43, 14, 0, 'W'), ''), shot(g1, 34, 6, 16, 18, (43, 14, 0, 'W'), ''),
         'Route 304, east end: the way out of Galangal Forest (3x)',
         'The same band and gap. Leaving the wood at its west edge puts you here, walking west.').save(os.path.join(OUT, 'galangal_3_route304.png'))
