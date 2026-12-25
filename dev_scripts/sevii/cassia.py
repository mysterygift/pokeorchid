"""S13: Cassia, Pike Mistress, who takes Lucy's place at the Battle Pike (the owner picked look A of pike_brain.py).

First pass: the Hex Maniac recoloured into the Pike's charcoal and gold (pike_brain.py). Second pass, here: her own details,
drawn into the recoloured body.
- Battle picture: the crystal ball is gone. She holds three cards fanned in front of her, the three curtains: two show
  their pale backs with a gold spot, the middle one its face, with a red fang. (Gold backs were tried first and vanished
  into her hair.) Light from the top left, so each card's lit edge is on the left
  and top, the dark edge right and bottom, and the middle card casts a shadow on the right one. A gold band round the hat.
- Walking sprite: her own palette (the Hex Maniac's is shared with other people), the band, and the cards in her hands.

    .venv/bin/python -B dev_scripts/sevii/cassia.py            # mockups/cassia.png, before and after
    .venv/bin/python -B dev_scripts/sevii/cassia.py install    # graphics/trainers/front_pics/cassia.png and the walking sprite
"""
import os, sys
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pike_brain import LOOKS, FRONT, OW, HERE, G

_, NAME, BASE, _, FC, OC = LOOKS[0]

# battle picture: palette index for each letter; '.' keeps the pixel
K, W, L, S, Y, D, R = 8, 14, 9, 10, 13, 12, 11
FRONT_PAL = dict(FC)
# the band and cards (y, x0, row); letters: k ink, w white, l pale, s grey, y gold, d dark gold, r red, 6/7 robe, o leave
CARDS = [(25 + i, 26, row) for i, row in enumerate([
    '....swwwk...',
    '....swwwk...',
    '.ww.swrwkww.',
    'wlllsrrwkslk',
    'wlylswrwksyk',
    '.wllswwwkslk',
    '.wllslllkslk',
    '..wkkkkkkkk.',
    '...kk...kk..',
])]
BAND = [(15, 24, 'yyyyyyyyddddddd')]
LET = {'k': K, 'w': W, 'l': L, 's': S, 'y': Y, 'd': D, 'r': R, '6': 6, '7': 7}


def stamp(px, rows):
    for y, x0, row in rows:
        for i, c in enumerate(row):
            # her fingers stay in front of the cards
            if c != '.' and not (y >= 31 and px[x0 + i, y] in (1, 2, 3, 4)): px[x0 + i, y] = LET[c]


def front():
    im = Image.open(FRONT + BASE + '.png').copy(); p = im.getpalette()[:48]
    for i, c in FRONT_PAL.items(): p[3 * i:3 * i + 3] = [int(c[k:k + 2], 16) for k in (0, 2, 4)]
    im.putpalette(p); px = im.load()
    # where the ball was and no card goes: the robe behind it
    for y in range(28, 34):
        for x in range(28, 37):
            if px[x, y] in (9, 10, 14): px[x, y] = 6
    stamp(px, CARDS); stamp(px, BAND)
    return im


# walking sprite: her own palette
OW_PAL = {8: '7b738b', 9: '4a4a5a', 10: '20202c', 5: 'e6bd41', 11: 'a47b20', 14: 'ffffff'}


def walk():
    im = Image.open(OW + BASE + '.png').copy(); p = im.getpalette()[:48]
    for i, c in OW_PAL.items(): p[3 * i:3 * i + 3] = [int(c[k:k + 2], 16) for k in (0, 2, 4)]
    im.putpalette(p); px = im.load()
    for f in range(9):
        x0 = f * 16
        # the band across the hood, where it meets the brow
        for x in range(16):
            if px[x0 + x, 16] in (12, 13): px[x0 + x, 16] = 5 if x < 8 else 11
    # cards in her hands, facing you (frames 0, 3, 4) and walking away they're hidden
    for f in (0, 3, 4):
        x0 = f * 16
        for (x, y), v in {(6, 23): 5, (7, 23): 14, (8, 23): 14, (9, 23): 11, (6, 24): 11, (7, 24): 14, (8, 24): 11, (9, 24): 11}.items():
            if px[x0 + x, y] not in (0, 15, 1, 2, 3, 4): px[x0 + x, y] = v
    return im


def sheet():
    o = Image.new('RGB', (900, 420), (40, 40, 48)); d = ImageDraw.Draw(o)
    from pike_brain import recolour
    before = recolour(FRONT + BASE + '.png', FC).resize((256, 256), Image.NEAREST); o.paste(before, (16, 30)); d.text((16, 10), 'first pass', fill=(200, 200, 210))
    after = front().convert('RGB').resize((256, 256), Image.NEAREST); o.paste(after, (288, 30)); d.text((288, 10), 'second pass: cards, hat band', fill=(240, 230, 200))
    zoom = front().convert('RGB').crop((18, 10, 50, 40)).resize((256, 240), Image.NEAREST); o.paste(zoom, (560, 30)); d.text((560, 10), 'close up', fill=(200, 200, 210))
    w0, w1 = recolour(OW + BASE + '.png', OC), walk().convert('RGB')
    for j in range(9):
        o.paste(w0.crop((j * 16, 0, j * 16 + 16, 32)).resize((32, 64), Image.NEAREST), (16 + j * 40, 300))
        o.paste(w1.crop((j * 16, 0, j * 16 + 16, 32)).resize((32, 64), Image.NEAREST), (400 + j * 40, 300))
    d.text((16, 285), 'walking: first pass', fill=(200, 200, 210)); d.text((400, 285), 'second pass: own palette, band, cards', fill=(240, 230, 200))
    out = os.path.join(HERE, 'mockups', 'cassia.png'); o.save(out); print(out)


def install():
    front().save(os.path.join(G, 'trainers/front_pics/cassia.png'))
    w = walk(); w.save(os.path.join(G, 'object_events/pics/people/cassia.png')); p = w.getpalette()[:48]
    with open(os.path.join(G, 'object_events/palettes/cassia.pal'), 'w', newline='') as h:
        h.write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(p[i:i + 3]) for i in range(0, 48, 3)))


if __name__ == '__main__':
    sheet()
    if 'install' in sys.argv: install()
