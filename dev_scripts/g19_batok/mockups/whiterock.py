"""The White Rock: the wishing rock G17 brings the Wish Tag to. The owner's pick (25 Dec): a small recoloured rock like the white
rock in vanilla Mossdeep City ("It's a white rock.", Mossdeep's sign at (57, 21)).

That rock is one metatile in gTileset_Mossdeep, 0x300: General's grass on the bottom layer (tiles 2 and 3, palette 2) and the
rock on the top layer (Mossdeep tiles 88, 89, 104, 105, palette 11). Batok's maps are General + Cave, so the copy lives in
gTileset_Cave: 4 tiles and 1 metatile, the rock's colours in Cave's free palette 12, General's grass under it as in Mossdeep.

V1  Mossdeep's rock as it is: pixels and colours 1:1 (7 colours), on Batok's grass.
V2  the colour and shading pass: the same pixels, recoloured. Mossdeep's creams are sun-bleached and warm, next to Batok's brown
    cliffs they read as grey-yellow; here they go chalk white with neutral grey shade, the outline is a mid grey, not dark, and a
    small shadow falls on the grass at its foot and right side, inside its own square, as under Emerald's buildings. 8 colours.

usage: .venv/bin/python -B dev_scripts/g19_batok/mockups/whiterock.py      writes whiterock.png
"""
from common import *
from tk import snap

MOSS = Tiles('mossdeep')
BATOK = Tiles('cave')
GRASS_ID = 0x001                     # Batok's outside grass (General)
ROCK_TILES = (88, 89, 104, 105)
ROCK_PAL = 11

# V2: Mossdeep palette 11 index -> new colour (indices the rock uses: 5, 9-14)
V2_COLOURS = {9: (248, 248, 248), 10: (240, 240, 240), 11: (224, 224, 224), 12: (200, 200, 208),
              13: (176, 176, 184), 14: (144, 144, 152), 5: (112, 112, 120)}
SHADOW = (40, 152, 104)              # a shade darker than the grass's own darkest speckle


def rock_index():
    """16 x 16 of palette indices (0 = clear)"""
    rows = [[0] * 16 for _ in range(16)]
    for t, (ox, oy) in zip(ROCK_TILES, ((0, 0), (8, 0), (0, 8), (8, 8))):
        tt = MOSS.p.tile(t)
        for y in range(8):
            for x in range(8):
                rows[oy + y][ox + x] = tt[y][x]
    return rows


def rock(colours=None, shadow=False):
    """the top layer alone, RGBA 16 x 16"""
    pal = MOSS.pal(ROCK_PAL)
    idx = rock_index()
    im = Image.new('RGBA', (16, 16))
    px = im.load()
    for y in range(16):
        for x in range(16):
            v = idx[y][x]
            if v:
                px[x, y] = snap((colours or {}).get(v, pal[v])) + (255,)
    if shadow:
        solid = {(x, y) for y in range(16) for x in range(16) if idx[y][x]}
        for y in range(16):
            for x in range(16):
                if (x, y) in solid or y < 9:
                    continue
                # below the rock and to its right: offset (1, 1) and (2, 1) of the rock's own shape
                if (x - 1, y - 1) in solid or (x - 2, y - 1) in solid:
                    px[x, y] = snap(SHADOW) + (255,)
    return im


def v1():
    return rock()


def v2():
    return rock(V2_COLOURS, shadow=True)


def on_grass(top, ids=GRASS_ID, t=BATOK):
    im = t.img(ids).copy()
    im.paste(top, (0, 0), top)
    return im


def colours(im):
    return len({im.getpixel((x, y))[:3] for x in range(im.width) for y in range(im.height) if im.getpixel((x, y))[3]})


def scene(top):
    """a patch of Batok's grass with the rock and the player beside it, 6 x 4 squares"""
    im = Image.new('RGBA', (96, 64))
    for y in range(4):
        for x in range(6):
            im.paste(BATOK.img(GRASS_ID), (x * 16, y * 16))
    im.paste(on_grass(top), (48, 16))
    p = sprite('people/brendan/walking', 0)
    im.paste(p, (32 + 8 - p.width // 2, 48 - p.height), p)
    return im


def vanilla_scene():
    """the rock where it is in Mossdeep City, (54-59, 19-22) of the vanilla map, from git"""
    import struct, subprocess
    raw = subprocess.run(['git', 'show', '1d1d50b3a2~1:data/layouts/MossdeepCity/map.bin'], cwd=ROOT, capture_output=True, check=True).stdout
    w = 80
    v = struct.unpack('<%dH' % (len(raw) // 2), raw)
    im = Image.new('RGBA', (96, 64))
    for j, y in enumerate(range(19, 23)):
        for i, x in enumerate(range(54, 60)):
            im.paste(MOSS.img(v[y * w + x] & 1023), (i * 16, j * 16))
    return im


def sheet():
    S = 5
    shots = [(vanilla_scene(), 'Mossdeep City today (vanilla, for reference)', (200, 200, 200)),
             (scene(v1()), 'V1: Mossdeep\'s rock 1:1, on Batok', (200, 200, 200)),
             (scene(v2()), 'V2: recoloured, with its shadow', (255, 214, 64))]
    pw = 96 * S
    W = 3 * pw + 4 * 40
    im = Image.new('RGB', (W, 64 * S + 520), (28, 30, 36))
    d = ImageDraw.Draw(im)
    d.text((40, 24), 'The White Rock: small, like Mossdeep\'s', font=font(32, True), fill=(255, 255, 255))
    paragraph(d, 40, 70, 'One metatile, the size of a boulder, at 5x. Mossdeep\'s white rock (gTileset_Mossdeep 0x300) copied into '
                         'gTileset_Cave, so it sits in Batok\'s General + Cave maps.', font(20), W - 80, (190, 196, 210))
    for i, (sc, label, c) in enumerate(shots):
        x = 40 + i * (pw + 40)
        im.paste(sc.resize((pw, 64 * S), Image.NEAREST), (x, 140))
        d.text((x, 150 + 64 * S), label, font=font(22, True), fill=c)
    # the metatile alone, both versions, larger
    y = 210 + 64 * S
    big = 12
    for i, (top, label) in enumerate(((v1(), 'V1  %d colours' % colours(v1())), (v2(), 'V2  %d colours' % colours(v2())))):
        x = 40 + i * (16 * big + 60)
        im.paste(on_grass(top).resize((16 * big, 16 * big), Image.NEAREST), (x, y))
        d.text((x, y + 16 * big + 8), label, font=font(20), fill=(210, 214, 224))
    tx = 40 + 2 * (16 * big + 60) + 20
    paragraph(d, tx, y, 'V1 keeps Mossdeep\'s colours exactly: warm creams, which beside Batok\'s brown cliffs look grey-yellow. '
                        'V2 keeps every pixel and only changes colours: chalk white with neutral grey shade, a softer outline, and a little '
                        'shadow on the grass at its foot and right, inside its own square.', font(20), W - tx - 40, (210, 214, 224))
    paragraph(d, tx, y + 130, 'Budget: 4 tiles and 1 metatile in gTileset_Cave (about 80 tiles and 98 metatile ids free), its colours in '
                              'Cave\'s free palette 12 (%d of 15). Solid, with a sign-style event so G17 can hang the Wish Tag scene on it. '
                              'Nothing else in G19 is new art.' % colours(v2()), font(20), W - tx - 40, (200, 205, 215))
    return im


if __name__ == '__main__':
    sheet().save(os.path.join(HERE, 'whiterock.png'))
