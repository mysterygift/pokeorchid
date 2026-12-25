"""The sea floor over the Abyssal Ruins (Underwater_EightIsland), dressed with the owner's supplied pieces. Read only.

The floor itself is Orchid's own: Underwater_SeviiSeaRouteC as it is on dev, so the dive map matches the other Sevii sea floors. On it
go the owner's pieces from sheet2 and sheet3 (supplied.py): rocks, a boulder row, kelp, the pale silt patch (where the daily
silt is), the trench and the hatch that leads into the ruins. Two looks:
  A, onto gTileset_Underwater's own ramps (supplied.onto_underwater): the purple and blue-grey of every Emerald sea floor;
  B, the sheet's own teal, recoloured onto the nearest vanilla colours (supplied.piece), as in supplied_pieces.png.

usage: .venv/bin/python -B dev_scripts/eight_island/seafloor.py   -> mockups/ruins_seafloor.png
"""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'sevii'))
from sv import *                                                      # noqa: E402,F403
import supplied as S                                                  # noqa: E402
HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, 'mockups')
K = 3
W = 40
FLOORS = {681}                                                        # the open sea floor of gTileset_Underwater, as Route C uses it

# piece, where it should go (x, y): moved to the nearest spot where the whole piece lies on open floor
WANT = [('hatch', 20, 6), ('mound', 8, 5), ('floor', 30, 16), ('boulders', 12, 13), ('trench', 26, 12),
        ('kelp', 6, 8), ('kelp', 15, 5), ('kelp', 33, 10), ('kelp', 22, 15)]   # the tuft comes with its own square of ground, so it stays off


def floor_map():
    d = open(os.path.join(ROOT, 'data', 'layouts', 'Underwater_SeviiSeaRouteC', 'map.bin'), 'rb').read()
    v = struct.unpack('<%dH' % (len(d) // 2), d)
    return [[x & 0x3FF for x in v[i:i + W]] for i in range(0, len(v), W)]


def place(g):
    used, out = set(), []
    for n, x0, y0 in WANT:
        im, _ = S.raw(n); w, h = im.width // 16, im.height // 16
        spots = sorted(((x - x0) ** 2 + (y - y0) ** 2, x, y) for y in range(len(g) - h + 1) for x in range(W - w + 1))
        for _, x, y in spots:
            cells = {(x + i, y + j) for i in range(w) for j in range(h)}
            ring = {(x + i, y + j) for i in range(-1, w + 1) for j in range(-1, h + 1)}
            if all(g[cy][cx] in FLOORS for cx, cy in cells) and not ring & used:
                used |= cells; out.append((n, x, y)); break
    return out


def panel(g, spots, art):
    im = draw(g, Tiles('underwater')).convert('RGBA')
    for n, x, y in spots:
        a = art(n)
        if n == 'hatch':                                              # the way down: the opening is the ruins' dark
            dark = Image.new('RGBA', a.size, (0, 0, 0, 0)); dark.paste((16, 0, 123, 255), (8, 8, a.width - 8, a.height - 10)); im.alpha_composite(dark, (x * 16, y * 16))
        im.alpha_composite(a, (x * 16, y * 16))
    return im.convert('RGB').resize((im.width * K, im.height * K), 0)


def main():
    os.makedirs(OUT, exist_ok=True)
    g = floor_map(); spots = place(g)
    a = panel(g, spots, S.onto_underwater); b = panel(g, spots, S.piece)
    pad = 40; o = Image.new('RGB', (pad * 2 + a.width, 160 + (a.height + 80) * 2 + 260), BG); d = ImageDraw.Draw(o)
    d.text((pad, 24), 'The sea floor over the ruins, with the owner\'s pieces', font=font(50, True), fill=INK)
    d.text((pad, 92), 'Underwater_EightIsland, drawn on Orchid\'s own Sevii sea floor (Underwater_SeviiSeaRouteC as it is). 3x.', font=font(26), fill=SOFT)
    y = 150
    for cap, im in (('A: the pieces on gTileset_Underwater\'s own colours (purple and blue-grey), one to one, light and dark kept', a),
                    ('B: the pieces in the sheet\'s teal (nearest vanilla colours, as in supplied_pieces.png)', b)):
        d.text((pad, y), cap, font=font(28, True), fill=GOLD); o.paste(im, (pad, y + 44)); y += im.height + 80
    for i, line in enumerate((
            'Pieces: the hatch (sheet3) is the way into the ruins, filled with the ruins\' dark; the trench, the big rock, the boulder row and kelp',
            '(sheet2); the pale silt patch (sheet2) is where the daily silt is dug. Every piece is solid except the silt, which you swim over.',
            'A sits with every other Sevii sea floor. B keeps the sheet\'s look, but its teal and greens are new to the sea floor and clash with the purple.',
            'My pick: A on the sea floor; the carved stone (sheet3) goes inside the ruins, either side of the Deep Door, in the Tanoby colours.')):
        d.text((pad, y + i * 36), line, font=font(24), fill=SOFT)
    o = o.crop((0, 0, o.width, y + 4 * 36 + 30)); o.save(os.path.join(OUT, 'ruins_seafloor.png')); print('ruins_seafloor.png', o.size, spots)


if __name__ == '__main__':
    main()
