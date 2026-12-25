"""The White Rock: the one new piece G19 needs (the wishing rock G17 brings the Wish Tag to). Nothing in the game is a white standing
stone on grass: General's big rocks (0x150-0x17E) have water drawn round them, and the cave's pale stones are on cave floor.

V1  General's 3x3 rock in water (0x172-0x184, as cliffs.py's BIG), recoloured chalk white and set on Batok's grass.
V2  the perspective, colour and shading pass: a taller rounded stone, its whole lit top seen from above, sides lit left to dark right,
    a coloured outline (mid grey along the lit top and left, the dark grey only where it meets the ground, no black), a soft grass shadow
    to the right and below, flat bands (no dithering: small props stay flat). 3 x 3 metatiles, in one new palette.

Both are drawn over General's grass (metatile 0x001), so each 8x8 tile mixes stone and grass and needs one palette with both:
the grass greens copied from General's palette 02, then the stone's greys. gTileset_Cave's palette 12 is free.

usage: .venv/bin/python -B dev_scripts/g19_batok/mockups/whiterock.py      writes whiterock.png
"""
import math
from common import *

T = Tiles('cave')
GRASS_ID = 0x001
BIG = [[0x172, 0x17B, 0x174], [0x17A, 0x71, 0x17C], [0x182, 0x79, 0x184]]


def grass(w, h):
    im = Image.new('RGBA', (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            im.paste(T.img(GRASS_ID), (x * 16, y * 16))
    return im


# stone ramp, lit to dark: GBA-safe (multiples of 8)
STONE = [(248, 248, 240), (224, 224, 216), (192, 192, 192), (152, 152, 160), (112, 112, 128)]
SHADOW = None                              # the grass's own darker green, found below


def grass_cols():
    g = T.img(GRASS_ID)
    cols = sorted({g.getpixel((x, y))[:3] for x in range(16) for y in range(16)}, key=sum)
    return cols


def v1():
    """General's big rock in water (3 x 3), its rock recoloured to STONE by brightness, its water pixels replaced by grass"""
    src = Image.new('RGBA', (48, 48))
    for j in range(3):
        for i in range(3):
            src.paste(T.img(BIG[j][i]), (i * 16, j * 16))
    out = grass(3, 3)
    px, op = src.load(), out.load()
    for y in range(48):
        for x in range(48):
            r, g, b, a = px[x, y]
            if not a or b > r + 30 or (r, g, b) == px[0, 0][:3]: continue
            lum = (r + g + b) / 3
            k = 0 if lum > 200 else 1 if lum > 165 else 2 if lum > 130 else 3 if lum > 100 else 4
            op[x, y] = STONE[k] + (255,)
    return out


def v2():
    """a rounded standing stone seen from above and in front: an egg-shaped solid shaded by its own surface, light from the top left"""
    out = grass(3, 3)
    op = out.load()
    shade = grass_cols()[0]
    cx, cy, rx, ry, foot = 23.5, 27.0, 20.0, 18.0, 44.5
    L = (-.6, -.7, .5)
    n = math.sqrt(sum(v * v for v in L)); L = tuple(v / n for v in L)
    inside = {}
    for y in range(48):
        for x in range(48):
            ax, ay = x + .5 - cx, y + .5 - cy
            th = math.atan2(ay, ax)
            r = 1 + .05 * math.sin(3 * th + .6) + .035 * math.cos(5 * th)          # weathered, not a ball
            dx, dy = ax / (rx * r), ay / (ry * r)
            if dx * dx + dy * dy > 1 or y + .5 > foot: continue
            nz = math.sqrt(max(0, 1 - dx * dx - dy * dy))
            if dy < -.45:                                                          # a flattish crown: the top face, seen from above
                dy, nz = dy * .5 - .35, nz + .25
            v = dx * L[0] + dy * L[1] + nz * L[2]
            inside[x, y] = v
    for y in range(48):                                   # the shadow on the grass, right and below
        for x in range(48):
            if (x, y) in inside: continue
            if y >= 30 and any((x - a, y - b) in inside for a, b in ((3, 1), (4, 2), (2, 2), (5, 1))):
                op[x, y] = shade + (255,)
    for (x, y), v in inside.items():
        k = 0 if v > .85 else 1 if v > .55 else 2 if v > .2 else 3
        op[x, y] = STONE[k] + (255,)
    for (x, y), v in inside.items():                      # coloured outline
        edge = [(a, b) for a, b in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)) if (a, b) not in inside]
        if not edge: continue
        dark = x + .5 > cx + 2 or y > cy + 6
        op[x, y] = (STONE[4] if dark else STONE[2]) + (255,)
    for x, y in ((15, 13), (16, 13), (15, 14)):           # a glint on the lit crown
        op[x, y] = STONE[0] + (255,)
    for x, y in ((21, 29), (22, 30), (23, 31), (23, 32), (29, 26), (29, 27), (30, 28)):   # two weathered grooves
        op[x, y] = STONE[3] + (255,)
    return out


def tiles_used(im):
    """unique 8x8 tiles (flips merged) and colours"""
    seen, cols = set(), set()
    for ty in range(0, im.height, 8):
        for tx in range(0, im.width, 8):
            t = im.crop((tx, ty, tx + 8, ty + 8))
            d = tuple(t.get_flattened_data())
            variants = [d, tuple(t.transpose(Image.FLIP_LEFT_RIGHT).get_flattened_data()), tuple(t.transpose(Image.FLIP_TOP_BOTTOM).get_flattened_data()),
                        tuple(t.transpose(Image.FLIP_LEFT_RIGHT).transpose(Image.FLIP_TOP_BOTTOM).get_flattened_data())]
            seen.add(min(variants))
            cols |= {p[:3] for p in d}
    return len(seen), len(cols)


def sheet():
    a, b = v1(), v2()
    S = 4
    scene = lambda rock: _scene(rock)
    left, right = scene(a), scene(b)
    f1, f2, f3 = font(30, True), font(20), font(18)
    W = left.width * S + right.width * S + 120
    H = left.height * S + 360
    im = Image.new('RGB', (W, H), (28, 30, 36))
    d = ImageDraw.Draw(im)
    d.text((30, 20), 'The White Rock: V1 and V2', font=f1, fill=(255, 255, 255))
    d.text((30, 62), 'The one new piece in G19: 3 x 3 metatiles on Batok\'s grass, at 4x, the player beside it.', font=f2, fill=(190, 196, 210))
    im.paste(left.resize((left.width * S, left.height * S), Image.NEAREST), (30, 110))
    im.paste(right.resize((right.width * S, right.height * S), Image.NEAREST), (90 + left.width * S, 110))
    y = 120 + left.height * S
    na, ca = tiles_used(a); nb, cb = tiles_used(b)
    d.text((30, y), 'V1: General\'s rock-in-water piece, recoloured', font=font(22, True), fill=(200, 200, 200))
    d.text((90 + left.width * S, y), 'V2: perspective, colour and shading pass', font=font(22, True), fill=(255, 214, 64))
    y += 34
    for x0, txt in ((30, 'Still reads as a cone poking out of water: flat, no top face, a hard dark rim all round. %d unique tiles, %d colours.' % (na, ca)),
                    (90 + left.width * S, 'Whole lit top seen from above, sides lit left to dark right, mid-grey outline on the lit side and dark grey only '
                                          'where it stands, a grass shadow right and below. Flat bands, no black. %d unique tiles, %d colours.' % (nb, cb))):
        paragraph(d, x0, y, txt, f3, left.width * S, (220, 222, 230))
    paragraph(d, 30, y + 130, 'Budget for V2: 9 metatiles and %d tiles in gTileset_Cave (98 metatile ids and about 80 tiles free), one palette: 12, '
                              'free today (the grass greens copied from General\'s 02, then five greys: %d colours of 15). Every other square of G19 is a metatile '
                              'the game already has.' % (nb, cb), f3, W - 60, (200, 205, 215))
    return im, (na, ca, nb, cb)


def _scene(rock):
    """the rock in a little patch of grass, the player beside it"""
    g = grass(7, 5).convert('RGBA')
    g.paste(rock, (16, 16), rock)
    p = sprite('people/brendan/walking', 0)
    g.paste(p, (16 * 5 + 8 - p.width // 2, 16 * 4 - p.height), p)
    return g


if __name__ == '__main__':
    im, n = sheet()
    im.save(os.path.join(HERE, 'whiterock.png'))
    print(n)
