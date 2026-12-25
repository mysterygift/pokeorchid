"""The Pokémon Fossil Lab outside: FireRed's Cinnabar Island Pokémon Lab (gTileset_CinnabarIsland_Frlg, metatiles 0x2A0-0x2BD),
re-coloured and lightly edited to sit with Orchid's Sevii houses. Two options, each as a first pass (V1: colours and the edits) and
a second (V2: perspective, colour and shading, with dev_scripts/tile_depth/depth.py's rules: shadow along the foot and up the right
side inside the building's own cells, one step darker under the rim and down each pillar's right edge). Read only.

Option 1, Sea-glass: white walls, a band of teal glazed tiles where FireRed has its orange stripe, round portholes. A sea station.
Option 2, Straits jade: warm sandstone walls, jade glazed tiles like the temple roofs on the mainland, green louvred shutters.
Neither keeps FireRed's orange and red, which the Sevii rules keep off new buildings.

usage: .venv/bin/python -B dev_scripts/eight_island/lab_exterior.py   -> mockups/lab_exterior_options.png
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'sevii'))
from frlg import FTiles                                               # noqa: E402
from sv import *                                                      # noqa: E402,F403
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, 'mockups')

# FireRed's colours, light to dark, by part
BODY = [(255, 255, 246), (230, 230, 189), (197, 197, 156), (172, 172, 131), (123, 123, 82)]
BODY_X = {(230, 222, 164): 1}
TRIM = [(213, 197, 131), (205, 180, 106), (197, 172, 106), (172, 148, 74)]               # the rim's gold line and the door handle
ROOF = [(255, 205, 139), (238, 148, 115), (222, 106, 98), (205, 82, 74), (172, 32, 41)]
BASE = [(164, 230, 197), (139, 222, 189), (115, 205, 164), (106, 189, 156), (65, 180, 139), (74, 156, 123)]
GLASS = [(246, 246, 255), (205, 222, 238), (172, 189, 205), (156, 213, 255), (148, 164, 180), (98, 164, 222), (74, 131, 197)]

OPTIONS = {
    1: dict(name='Option 1: Sea-glass', sub='White walls, teal glazed tiles, round portholes. A station by the sea.',
            body=[(255, 255, 255), (222, 230, 238), (189, 205, 222), (156, 172, 197), (98, 115, 148)],
            trim=[(197, 213, 230), (172, 189, 213), (156, 172, 197), (123, 139, 172)],
            roof=[(180, 238, 230), (123, 213, 205), (74, 180, 189), (49, 148, 164), (32, 106, 123)],
            base=[(172, 205, 222), (156, 189, 213), (131, 164, 197), (115, 148, 189), (98, 131, 172), (82, 115, 156)],
            window='porthole'),
    2: dict(name='Option 2: Straits jade', sub='Sandstone walls, jade glazed tiles like the mainland temples, green louvred shutters.',
            body=[(255, 246, 230), (238, 222, 189), (213, 197, 156), (189, 164, 123), (131, 106, 74)],
            trim=[(172, 131, 90), (156, 115, 74), (148, 106, 65), (115, 82, 57)],
            roof=[(189, 238, 197), (139, 213, 164), (90, 180, 131), (57, 148, 106), (32, 98, 74)],
            base=[(222, 205, 164), (205, 189, 148), (189, 172, 131), (172, 156, 115), (156, 139, 98), (139, 123, 90)],
            window='shutter'),
}


def original():
    """the 7 x 4 Lab and its 2 x 1 sign, drawn in FireRed's own tiles; ground pixels made clear"""
    g = old('data/layouts/CinnabarIsland_Frlg/map.bin', 24)
    t = FTiles('cinnabar_island_frlg', 'general_frlg')
    lab = draw([r[5:12] for r in g[6:10]], t).convert('RGBA')
    sign = draw([g[10][9:11]], t).convert('RGBA')
    grass = set(draw([g[5][5:12] + g[10][5:9]], t).convert('RGBA').getdata())   # the grass and sand round it
    grass -= {c + (255,) for c in BODY + TRIM + ROOF + GLASS}
    for im in (lab, sign): clear_ground(im, grass)
    return lab, sign


def clear_ground(im, grass):
    """flood from the edges over the grass colours: that is the ground, not the building"""
    px = im.load(); w, h = im.size
    q = [(x, y) for x in range(w) for y in (0, h - 1)] + [(x, y) for y in range(h) for x in (0, w - 1)]
    seen = set()
    while q:
        x, y = q.pop()
        if (x, y) in seen or not (0 <= x < w and 0 <= y < h) or px[x, y] not in grass: continue
        seen.add((x, y)); px[x, y] = (0, 0, 0, 0)
        q += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    # the sand under the left-hand corners, and FireRed's own shadow along the foot: ground too, flooded from the corners
    sand = {(213, 197, 131), (230, 222, 164), (197, 172, 106), (172, 148, 74), (205, 180, 106), (123, 123, 131)}
    q = [(0, 0), (0, h - 1), (w - 1, 0), (w - 1, h - 1)] + [(x, h - 1) for x in range(w)]
    while q:
        x, y = q.pop()
        if not (0 <= x < w and 0 <= y < h) or not px[x, y][3] or px[x, y][:3] not in sand: continue
        px[x, y] = (0, 0, 0, 0); q += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]


def part(c):
    c = c[:3]
    for name, ramp in (('body', BODY), ('trim', TRIM), ('roof', ROOF), ('base', BASE)):
        if c in ramp: return name, ramp.index(c)
    if c in BODY_X: return 'body', BODY_X[c]
    return None, None


def windows(im):
    """the two blue slots in the wall: their boxes"""
    px = im.load(); w, h = im.size; boxes = []
    pts = [(x, y) for y in range(30, h) for x in range(w) if px[x, y][3] and px[x, y][:3] in ((98, 164, 222), (74, 131, 197), (156, 213, 255))]
    for side in (pts and [p for p in pts if p[0] < w // 2 - 8], [p for p in pts if p[0] > w // 2 + 8]):
        if side: boxes.append((min(p[0] for p in side), min(p[1] for p in side), max(p[0] for p in side), max(p[1] for p in side)))
    return boxes


def v1(o):
    lab, sign = original(); out = []
    for im in (lab,):
        im = im.copy(); px = im.load()
        for y in range(im.height):
            for x in range(im.width):
                if not px[x, y][3]: continue
                k, i = part(px[x, y])
                if k: px[x, y] = o[k][min(i, len(o[k]) - 1)] + (255,)
        out.append(im)
    out.append(sign); lab = out[0]; px = lab.load(); body = o['body']
    for x0, y0, x1, y1 in windows(original()[0]):
        cx, cy = (x0 + x1) / 2, (y0 + y1) / 2
        for y in range(y0 - 2, y1 + 3):
            for x in range(x0 - 1, x1 + 2): px[x, y] = body[2] + (255,)               # wall where the slot was
        if o['window'] == 'porthole':                                                  # a round window, 6 across, framed
            for y in range(int(cy) - 4, int(cy) + 5):
                for x in range(int(cx) - 4, int(cx) + 5):
                    r = ((x - cx) ** 2 + (y - cy) ** 2) ** .5
                    if r <= 2.6: px[x, y] = ((156, 213, 255) if (x < cx and y < cy) else (98, 164, 222)) + (255,)
                    elif r <= 3.8: px[x, y] = o['trim'][3] + (255,)
        else:                                                                          # a pair of louvred shutters
            sh = [(139, 197, 156), (90, 156, 115), (57, 115, 82)]
            for y in range(y0 - 2, y1 + 3):
                for x in range(x0, x1 + 1):
                    px[x, y] = (sh[2] if x in (x0, x1, (x0 + x1) // 2) else sh[0] if (y - y0) % 2 == 0 else sh[1]) + (255,)
    return lab, out[1]


def darker(o, c):
    for ramp in (o['body'], o['trim'], o['roof'], o['base']):
        if c[:3] in ramp: return ramp[min(ramp.index(c[:3]) + 1, len(ramp) - 1)] + (255,)
    return tuple(int(v * .8) for v in c[:3]) + (255,)


def v2(o, ground):
    """V1, then: shadow on the ground along the foot and up the right side (inside the Lab's own 7 x 4 cells); the wall one step
    darker for a pixel under the rim and down the right edge of each pillar, so the rim and the pillars stand forward"""
    lab, sign = v1(o); src = lab.copy(); s = src.load(); px = lab.load(); w, h = lab.size
    solid = lambda x, y: 0 <= x < w and 0 <= y < h and s[x, y][3]  # noqa: E731
    for y in range(h):
        for x in range(w):
            if s[x, y][3]:
                k, _ = part_of(o, s[x, y])
                if k == 'body' and solid(x, y - 1) and part_of(o, s[x, y - 1]) == ('body', 4) and part_of(o, s[x, y])[1] < 3:
                    px[x, y] = darker(o, s[x, y])                                      # under each rail
                if k in ('body', 'base') and x >= w - 14: px[x, y] = darker(o, px[x, y])  # the far end of the capsule, turned away
                if k == 'body' and solid(x + 1, y) and part_of(o, s[x + 1, y])[0] is None and s[x + 1, y][:3] in ((65, 74, 106), (90, 90, 115)):
                    px[x, y] = darker(o, s[x, y])                                      # the right edge of a pillar, and of the far end
                continue
            if any(solid(x - i, y - j) for i in range(0, 4) for j in range(0, 3)):         # in the lee of the walls: right and below
                px[x, y] = ground
    return lab, sign


def part_of(o, c):
    c = c[:3]
    for name in ('body', 'trim', 'roof', 'base'):
        if c in o[name]: return name, o[name].index(c)
    return None, None


def shade_of(grass):
    return tuple(max(0, int(v * .78) // 8 * 8) for v in grass)


def lab_image(option, version='V2'):
    """the Lab for island.py: a 7 x 4 metatile RGBA picture, its door at the bottom of the middle column"""
    o = OPTIONS[option]
    if version == 'V1': return v1(o)[0]
    t = Tiles('sevii_islands'); g = draw([[1]], t).convert('RGB'); c = g.getpixel((2, 2))
    return v2(o, shade_of(c) + (255,))[0]


def on_grass(im, sign=None, k=4):
    t = Tiles('sevii_islands'); cells = [[1] * 9 for _ in range(6)]
    bg = draw(cells, t).convert('RGBA'); bg.alpha_composite(im, (16, 16))
    if sign: bg.alpha_composite(sign, (16 * 5, 16 * 5))
    return bg.convert('RGB').resize((bg.width * k, bg.height * k), 0)


if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True)
    t = Tiles('sevii_islands'); grass = draw([[1]], t).convert('RGB').getpixel((2, 2)); ground = shade_of(grass) + (255,)
    lab, sign = original()
    cols = [('FireRed, as it is', on_grass(lab, sign))]
    for n, o in OPTIONS.items():
        a = v1(o); b = v2(o, ground)
        cols.append(('%s, V1' % o['name'], on_grass(*a))); cols.append(('%s, V2' % o['name'], on_grass(*b)))
    cw, ch = cols[0][1].size; pad = 40
    sheet = Image.new('RGB', (pad + 3 * (cw + pad), 170 + 2 * (ch + 90) + 120), BG); d = ImageDraw.Draw(sheet)
    d.text((pad, 24), 'The Fossil Lab outside: Cinnabar\'s Lab, made to fit Orchid', font=font(46, True), fill=INK)
    d.text((pad, 86), 'FireRed\'s Cinnabar Lab (7 x 4 metatiles, door 1 wide, 0x2A0-0x2BD of gTileset_CinnabarIsland_Frlg), at 4x on Sevii grass. Pick an option; V2 is what would go in.', font=font(22), fill=SOFT)
    spots = [(0, 0), (1, 0), (2, 0), (1, 1), (2, 1)]
    for (cap, im), (cx, cy) in zip(cols, spots):
        x = pad + cx * (cw + pad); y = 150 + cy * (ch + 90)
        d.text((x, y), cap, font=font(24, True), fill=GOLD); sheet.paste(im, (x, y + 40))
    y = 150 + ch + 90 + 40
    for line in ('1: ' + OPTIONS[1]['sub'], '2: ' + OPTIONS[2]['sub'],
                 'Both keep FireRed\'s shape, its glass door and its sign. Only the colours and the two windows change, so nothing new is drawn but the portholes or the shutters. Neither keeps the orange and red stripe.',
                 'V2: a shadow on the grass along the foot and up the right side, inside the Lab\'s own cells; the wall a step darker under the top rail and down the right of each pillar; the far end of the capsule a step darker.'):
        y = paragraph(d, pad, y, line, font(21), cw, SOFT, 1.3) + 14
    sheet.save(os.path.join(OUT, 'lab_exterior_options.png')); print('lab_exterior_options.png', sheet.size)
