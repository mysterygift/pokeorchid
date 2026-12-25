"""Linden, the Head Gardener: head of the Tosa Reserve's Pokémon Rangers, from Almia (docs/orchid/battle_garden_and_cassia.md).

The owner picked look B, the Almia veteran (head_gardener.py): FireRed's Pokémon Ranger in her red Almia jacket with navy shorts.
This is her second pass, drawn on top of that recolour:
- the cap's yellow stripes become the Reserve's green leaf (the stripe's palette slot turns green, so nothing else changes colour);
- a green Reserve band round her jacket sleeve;
- the walking sprite gets the same leaf on its cap, in the one colour slot the Ranger's sheet leaves unused (5), so she gets her own
  palette, as Cassia did.
Writes mockups/linden.png; with "install", graphics/trainers/front_pics/linden.png and the walking sprite and its palette.

    .venv/bin/python -B dev_scripts/battle_garden/linden.py [install]
"""
import os, sys
from PIL import Image, ImageDraw
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(HERE, '..', 'sevii'))
from pike_brain import FRONT, OW                                        # noqa: E402
import head_gardener as H                                               # noqa: E402

G = os.path.join(HERE, '..', '..', 'graphics')
_, _, BASE, _, FRONT_PAL, OW_PAL = H.LOOKS[1]
LEAF, LEAF_DARK = '6aac41', '2f6a29'


def pal_set(im, change):
    p = im.getpalette()[:48]
    for i, c in change.items(): p[3 * i:3 * i + 3] = [int(c[k:k + 2], 16) for k in (0, 2, 4)]
    im.putpalette(p)


def put(im, x0, y0, rows):
    """Index art: '.' leaves the pixel, a hex digit sets that palette index."""
    for j, r in enumerate(rows):
        for i, c in enumerate(r):
            if c != '.': im.putpixel((x0 + i, y0 + j), int(c, 16))


def front():
    im = Image.open(FRONT + BASE + '.png').copy()
    pal_set(im, {**FRONT_PAL, 10: LEAF})
    # the cap badge: the old stripes (rows 6 to 8) cleared to the cap's colour, then a leaf on a short stem
    put(im, 33, 6, ['.bbbb.', '.bbbb.', '..bbbb'])
    put(im, 33, 5, ['....aa', '..aaad', '.aaad.', 'aadd..'])
    # the Reserve band round her forearm, between the jacket's own outlines
    put(im, 19, 26, ['aa', 'aaa'])
    return im


def ow():
    im = Image.open(OW + 'pokemon_ranger_f.png').copy()
    pal_set(im, {**OW_PAL, 5: LEAF})
    for f in (0, 3, 4): put(im, f * 16 + 7, 13, ['55'])                  # facing you: the leaf on the cap's front
    for f in (2, 7, 8): put(im, f * 16 + 3, 13, ['55'])                  # side on: at the front of the cap
    return im


def sheet():
    o = Image.new('RGB', (760, 360), (40, 48, 40)); d = ImageDraw.Draw(o)
    d.text((16, 10), 'Linden, Head Gardener (V2): the Almia veteran, with the Reserve\'s leaf on her cap and a green band on her sleeve', fill=(230, 240, 200))
    before = Image.open(FRONT + BASE + '.png').copy(); pal_set(before, FRONT_PAL)
    o.paste(before.convert('RGB').resize((192, 192), Image.NEAREST), (16, 34)); d.text((16, 230), 'V1 (picked)', fill=(170, 186, 170))
    o.paste(front().convert('RGB').resize((192, 192), Image.NEAREST), (224, 34)); d.text((224, 230), 'V2', fill=(230, 240, 200))
    w = ow().convert('RGB')
    for j, f in enumerate((0, 1, 2, 3, 7)): o.paste(w.crop((f * 16, 0, f * 16 + 16, 32)).resize((48, 96), Image.NEAREST), (440 + j * 60, 60))
    d.text((440, 166), 'walking sprite, V2', fill=(230, 240, 200))
    zoom = front().convert('RGB').crop((24, 0, 48, 28)).resize((144, 168), Image.NEAREST); o.paste(zoom, (440, 186)); d.text((590, 190), 'the cap and sleeve, 6x', fill=(170, 186, 170))
    out = os.path.join(HERE, 'mockups', 'linden.png'); o.save(out); print(out)


def install():
    front().save(os.path.join(G, 'trainers', 'front_pics', 'linden.png'))
    w = ow(); w.save(os.path.join(G, 'object_events', 'pics', 'people', 'linden.png'))
    p = w.getpalette()[:48]
    with open(os.path.join(G, 'object_events', 'palettes', 'linden.pal'), 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n' + ''.join(f'{p[i * 3]} {p[i * 3 + 1]} {p[i * 3 + 2]}\n' for i in range(16)))


if __name__ == '__main__':
    sheet()
    if 'install' in sys.argv[1:]: install()
