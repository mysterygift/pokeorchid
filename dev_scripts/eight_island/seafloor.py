"""The sea floor over the Abyssal Ruins (Underwater_EightIsland), dressed with the owner's supplied pieces. Read only.

The floor itself is Orchid's own: Underwater_SeviiSeaRouteC as it is on dev, so the dive map matches the other Sevii sea floors. On it
go the owner's pieces from sheet2 and sheet3 (supplied.py): rocks, a boulder row, kelp, a pale patch of sea floor, the trench and the hatch that leads into the ruins. Two looks:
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


# The sea floor's own colours, as Route C draws them (measured from the render): the purple of the rock and the open floor, and the
# blue-grey of the seaweed clumps. These are gTileset_Underwater's palette colours
ROCK = [(197, 164, 255), (180, 148, 255), (148, 115, 222), (115, 74, 205), (98, 57, 189), (74, 74, 222), (90, 49, 180), (74, 32, 156), (57, 16, 164)]
ROCK_FOR_PIECES = [c for c in ROCK if c != (74, 74, 222)]        # a bright blue the rock uses only on one edge tile
WEED = [(115, 148, 189), (82, 115, 156), (98, 57, 189), (57, 82, 131), (74, 32, 156), (32, 49, 106), (41, 49, 90)]
DARK = [(41, 49, 90), (32, 49, 106), (16, 0, 123), (0, 0, 0)]
KIND = {'mound': 'rock', 'boulders': 'rock', 'trench': 'rock', 'hatch': 'rock', 'floor': 'rock', 'kelp': 'weed'}


def teal_ramp():
    """option 1's target: vanilla colours in the new pieces' own band of teal (hue and strength measured from the big rock on the
    sheet), light to dark, so the old rock takes the same green-teal as the pieces"""
    import colorsys
    def band(c):
        h, l, s = colorsys.rgb_to_hls(*[v / 255 for v in c]); return 0.43 < h < 0.53 and 0.1 < s < 0.6
    return sorted({c for _, cols in S.palettes('sea') for c in cols if band(c)}, key=lambda c: S.lab(c)[0])


def option1_table(scene):
    """the old rock and floor (the purples) onto the teal, rank kept; the seaweed clumps' blue-grey onto the teal's darker end, so
    the whole floor reads teal. Black stays black"""
    ramp = teal_ramp()
    purple = [c for c in scene if c in ROCK]; weed = [c for c in scene if c in WEED and c not in ROCK]
    out = S.rank_map(purple, ramp)
    import colorsys
    def deep(c):
        h, l, s = colorsys.rgb_to_hls(*[v / 255 for v in c]); return 0.38 < h < 0.6 and s > 0.05 and S.lab(c)[0] < 50
    darks = sorted({c for _, cols in S.palettes('sea') for c in cols if deep(c)} - set(out.values()), key=lambda c: S.lab(c)[0])
    out.update(S.rank_map(weed, darks))
    return out


def panel(g, spots, art, scene_table=None, dark=(16, 0, 123)):
    im = draw(g, Tiles('underwater')).convert('RGBA')
    if scene_table: im = S.recolour_with(im, scene_table)
    for n, x, y in spots:
        a = art(n)
        if n == 'hatch':                                              # the way down: the opening is the ruins' dark
            hole = Image.new('RGBA', a.size, (0, 0, 0, 0)); hole.paste(dark + (255,), (8, 8, a.width - 8, a.height - 10)); im.alpha_composite(hole, (x * 16, y * 16))
        im.alpha_composite(a, (x * 16, y * 16))
    return im


def seams(im, spots, k=6, scale=1):
    """close-ups where the new pieces meet the old rock: the big rock against the wall, and the trench"""
    out = []
    for n in ('mound', 'trench'):
        for m, x, y in spots:
            if m == n:
                w, h = S.raw(n)[0].width // 16, S.raw(n)[0].height // 16
                q = 16 * scale; c = im.crop(((x - 1) * q, (y - 1) * q, (x + w + 1) * q, (y + h + 1) * q)).convert('RGB')
                out.append(c.resize((c.width * k, c.height * k), 0))
    return out


def main():
    os.makedirs(OUT, exist_ok=True)
    g = floor_map(); spots = place(g)
    scene = sorted({c[:3] for c in draw(g, Tiles('underwater')).convert('RGBA').getdata() if c[3]}, key=lambda c: S.lab(c)[0])
    t1 = option1_table(scene)
    tr = teal_ramp() + DARK[-1:]
    art1 = lambda n: S.onto_ramp(n, tr) if n in ('boulders', 'floor') else S.piece(n)     # noqa: E731  the two that came out pink and beige
    one = panel(g, spots, art1, t1, dark=sorted(t1.values(), key=lambda c: S.lab(c)[0])[0])
    two = panel(g, spots, lambda n: S.onto_ramp(n, (ROCK_FOR_PIECES if KIND[n] == 'rock' else WEED) + DARK))
    one, two = [im.resize((im.width * 2, im.height * 2), 0) for im in (one, two)]
    spots2 = spots
    pad, gap = 40, 40; W = pad * 2 + one.width * 2 + gap
    s1, s2 = seams(one, spots, k=2, scale=2), seams(two, spots, k=2, scale=2)
    sh = max(s.height for s in s1 + s2)
    o = Image.new('RGB', (W, 170 + one.height + 70 + sh + 70 + 360), BG); d = ImageDraw.Draw(o)
    d.text((pad, 24), 'The sea floor over the ruins: two ways to blend the new pieces into the rock', font=font(46, True), fill=INK)
    d.text((pad, 88), 'Underwater_EightIsland on Orchid\'s own Sevii sea floor (Underwater_SeviiSeaRouteC as it is), at 2x, with close-ups of the seams at 4x below.', font=font(24), fill=SOFT)
    y = 150
    for i, (cap, im) in enumerate((('Option 1: the rock turns teal, to match the new pieces', one), ('Option 2 (the owner\'s pick): the new pieces take the rock\'s own colours', two))):
        x = pad + i * (one.width + gap); d.text((x, y), cap, font=font(28, True), fill=GOLD); o.paste(im.convert('RGB'), (x, y + 44))
    y += 44 + one.height + 30
    for i, ss in enumerate((s1, s2)):
        x = pad + i * (one.width + gap); d.text((x, y), 'Seams: the big rock against the wall, and the trench', font=font(22, True), fill=GOLD)
        for s in ss: o.paste(s, (x, y + 34)); x += s.width + 20
    y += 34 + sh + 40
    lines = ('Both are one to one, and every colour keeps its place from light to dark, so the shading is untouched.',
             'Option 1: the purples of gTileset_Underwater\'s rock and open floor go onto teal and green (the colours the new pieces wear, with vanilla',
             '  teals between), lightest to lightest; the seaweed clumps\' blue-grey goes onto its darker end. The pieces are as in supplied_pieces.png, except the boulders and the',
             '  pale patch, which go onto the same teal so nothing pink or beige is left.',
             'Option 2: each rock piece (big rock, boulders, trench, hatch, pale patch) goes onto the rock\'s own purples and the kelp onto the',
             '  seaweed\'s own blue-greys, so nothing on the floor uses a colour the floor didn\'t have.',
             'Option 1 recolours palettes that six maps share: Underwater_CorralCity_Gym, Underwater_SeviiSeaRouteA, B, C and D, and Underwater_SovalTrench.',
             '  So Eight needs its own tileset struct, gTileset_UnderwaterEight: the same tiles and metatiles as gTileset_Underwater, its own palettes.',
             '  No tiles are copied. Option 2 changes nothing the other maps use.')
    for i, line in enumerate(lines): d.text((pad, y + i * 34), line, font=font(23), fill=SOFT)
    o = o.crop((0, 0, W, y + len(lines) * 34 + 30)); o.save(os.path.join(OUT, 'ruins_seafloor.png')); print('ruins_seafloor.png', o.size)
    print('option 1 table', t1)


if __name__ == '__main__':
    main()
