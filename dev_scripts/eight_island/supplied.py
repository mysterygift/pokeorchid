"""The owner's three supplied sheets (dev_scripts/supplied_art/sevii_tilesets_2026-12-25/, Dawn Bronze's Public Gen 3 Tileset), cut
for Eight Island and the Abyssal Ruins. Read only.

All three sheets are saved at 2x: every pixel is a 2 x 2 block (checked: no block breaks the rule), so they are halved first, which
gives the art back exactly on the 16 px grid. Each piece is cut as it is, then recoloured one to one onto colours from vanilla Emerald
tileset palettes, with the shading untouched: every colour keeps its own place, no two colours merge, and check() counts touching
pixels whose light/dark order flipped (memory: use-supplied-art-as-is, remap-supplied-art-to-gen3-colours).

usage: .venv/bin/python -B dev_scripts/eight_island/supplied.py   -> mockups/supplied_pieces.png
       from supplied import piece; piece('palm')                  -> the remapped RGBA piece, at 1x
"""
import os, sys
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
SHEETS = os.path.join(ROOT, 'dev_scripts', 'supplied_art', 'sevii_tilesets_2026-12-25')
OUT = os.path.join(HERE, 'mockups')
TS = os.path.join(ROOT, 'data', 'tilesets')

# vanilla Emerald tilesets each group may take its colours from (palettes 0-5 of a primary, 6-12 of a secondary). Pools are wide so
# that every colour finds a close partner of its own: a narrow pool forces teal onto green and silt onto pink
_SEC = range(6, 13)
_TOWNS = ['pacifidlog', 'dewford', 'slateport', 'lilycove', 'mossdeep', 'sootopolis', 'petalburg', 'fortree', 'ever_grande', 'battle_frontier_outside_west', 'battle_frontier_outside_east']
VANILLA = {
    'island': [('primary', 'general', range(6))] + [('secondary', s, _SEC) for s in _TOWNS],
    'sea': [('secondary', s, _SEC) for s in ('underwater', 'sootopolis', 'pacifidlog', 'cave', 'mossdeep', 'ever_grande', 'fortree', 'meteor_falls', 'dewford',
                                              'lilycove', 'slateport', 'petalburg', 'rustboro', 'mauville', 'lavaridge', 'fallarbor', 'navel_rock',
                                              'mirage_tower', 'battle_frontier_outside_west', 'battle_frontier_outside_east', 'inside_ship', 'facility',
                                              'oceanic_museum', 'contest')] + [('primary', 'general', range(6)), ('primary', 'building', range(6))],
    'ruin': [('secondary', s, _SEC) for s in ('underwater', 'sootopolis', 'cave', 'mossdeep', 'mirage_tower', 'navel_rock', 'battle_frontier', 'meteor_falls', 'pacifidlog', 'ever_grande', 'fortree')] + [('primary', 'general', range(6))],
}

# name: (sheet, box at 1x (x0, y0, x1, y1) on the 16 px grid, group, where it goes)
PIECES = {
    'palm':        ('sheet1_towns', (48, 112, 80, 144), 'island', "Eight Island: by the Center and on Billy's beach"),
    'palm_sand':   ('sheet1_towns', (80, 112, 112, 144), 'island', "Eight Island: on Billy's beach"),
    'parasol_blue': ('sheet1_towns', (80, 544, 112, 592), 'island', "Eight Island: Billy's beach"),
    'parasol_green': ('sheet1_towns', (80, 640, 112, 688), 'island', "Eight Island: Billy's beach"),
    'boat':        ('sheet1_towns', (0, 560, 48, 608), 'island', 'Eight Island: pulled up on the beach by the harbour'),
    'bench':       ('sheet1_towns', (48, 96, 80, 112), 'island', 'Eight Island: outside the Fossil Lab'),
    'kelp':        ('sheet2_underwater', (48, 96, 64, 128), 'sea', 'Sea floor over the ruins, and the weed rooms'),
    'tuft':        ('sheet2_underwater', (64, 16, 80, 32), 'sea', 'Sea floor over the ruins'),
    'mound':       ('sheet2_underwater', (0, 0, 48, 48), 'sea', 'Sea floor over the ruins: the big rocks'),
    'floor':       ('sheet2_underwater', (0, 48, 48, 96), 'sea', 'Sea floor over the ruins: a pale patch you swim over'),
    'boulders':    ('sheet2_underwater', (48, 48, 112, 64), 'sea', 'Sea floor over the ruins'),
    'trench':      ('sheet2_underwater', (64, 96, 128, 128), 'sea', 'Sea floor: the trench the hatch opens from'),
    'monolith':    ('sheet3_cliffs_ruins', (0, 352, 48, 416), 'ruin', 'Ruins: a carved stone either side of the Deep Door, and the Altar'),
    'hatch':       ('sheet3_cliffs_ruins', (48, 352, 96, 400), 'ruin', "Sea floor: the ruins' roof hatch (the way in)"),
    'fossil':      ('sheet3_cliffs_ruins', (96, 480, 128, 512), 'ruin', 'Rubble Hall: a fossil in the wall, where the Fossilized Fish is'),
}


def sheet(name, _c={}):
    if name not in _c:
        im = Image.open(os.path.join(SHEETS, name + '.png')).convert('RGBA')
        _c[name] = im.resize((im.width // 2, im.height // 2), Image.NEAREST)
    return _c[name]


def is_2x(name):
    im = Image.open(os.path.join(SHEETS, name + '.png')).convert('RGBA'); px = im.load(); w, h = im.size
    return all(px[x, y] == px[x + 1, y] == px[x, y + 1] == px[x + 1, y + 1] for y in range(0, h - 1, 2) for x in range(0, w - 1, 2))


def raw(name, _c={}):
    """the piece as cut. The sheets have an opaque white ground: white joined to the piece's edge is the ground and goes clear;
    white inside an outline (a parasol's panels, the boat's sail) stays"""
    if name in _c: return _c[name]
    s, box, _, _ = PIECES[name]
    assert all(v % 16 == 0 for v in box), name
    im = sheet(s).crop(box); px = im.load(); w, h = im.size; WHITE = (255, 255, 255, 255)
    todo = [(x, y) for x in range(w) for y in (0, h - 1)] + [(x, y) for y in range(h) for x in (0, w - 1)]
    while todo:
        x, y = todo.pop()
        if 0 <= x < w and 0 <= y < h and px[x, y] == WHITE:
            px[x, y] = (0, 0, 0, 0); todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    if name == 'hatch':                                   # an open frame: the white inside it is the sheet's ground too
        for y in range(h):
            for x in range(w):
                if px[x, y] == WHITE: px[x, y] = (0, 0, 0, 0)
    _c[name] = (im, box)
    return _c[name]


def jasc(path):
    v = open(path).read().split()[3:]
    return [tuple(int(c) for c in v[i:i + 3]) for i in range(0, len(v) - 2, 3)]


def palettes(group, _c={}):
    """every vanilla palette the group may use, by name: a tile in Gen 3 takes one palette, so a piece takes one too"""
    if group not in _c:
        out = []
        for kind, ts, pals in VANILLA[group]:
            for n in pals:
                p = os.path.join(TS, kind, ts, 'palettes', '%02d.pal' % n)
                if os.path.exists(p):
                    cols = list(dict.fromkeys(jasc(p)[1:]))
                    out.append(('%s %02d' % (ts, n), cols))
        _c[group] = out
    return _c[group]


def lab(c):
    def f(t): return t ** (1 / 3) if t > .008856 else 7.787 * t + 16 / 116
    r, g, b = [((v / 255 + .055) / 1.055) ** 2.4 if v / 255 > .04045 else v / 255 / 12.92 for v in c[:3]]
    x, y, z = (.4124 * r + .3576 * g + .1805 * b) / .9505, .2126 * r + .7152 * g + .0722 * b, (.0193 * r + .1192 * g + .9505 * b) / 1.089
    return 116 * f(y) - 16, 500 * (f(x) - f(y)), 200 * (f(y) - f(z))


def dist(a, b):
    la, lb = lab(a), lab(b); return sum((p - q) ** 2 for p, q in zip(la, lb)) ** .5


def assign(src, cand):
    """each sheet colour -> its own colour of the pool, nearest first (check() then proves the light/dark order held)"""
    pairs = sorted((dist(s, v), s, v) for s in src for v in cand); out, used = {}, set()
    for d, s, v in pairs:
        if s not in out and v not in used: out[s] = v; used.add(v)
    if len(out) < len(src): return None, 1e9
    # light/dark repair: two colours whose order flipped swap partners, only while both stay close to their own colour (so a
    # swap never carries a hue across, as a blind swap turned fronds orange)
    for _ in range(4):
        for a in src:
            for b in src:
                if lab(a)[0] < lab(b)[0] and lab(out[a])[0] > lab(out[b])[0] and dist(a, out[b]) < 20 and dist(b, out[a]) < 20:
                    out[a], out[b] = out[b], out[a]
    return out, sum(dist(s, out[s]) for s in src)


def table(name, _c={}):
    """the piece's colours onto colours from the group's vanilla palettes: one to one within the piece, nearest first. A piece is
    matched on its own, so two pieces never fight over the same few teals (installing packs them into palettes later)"""
    if name in _c: return _c[name]
    src = sorted({c[:3] for c in raw(name)[0].getdata() if c[3]})
    pool = sorted({c for _, cols in palettes(PIECES[name][2]) for c in cols})
    out, cost = assign(src, pool)
    used = sorted({pal for pal, cols in palettes(PIECES[name][2]) for c in out.values() if c in cols})
    _c[name] = (out, '%d colours, mean distance %.1f' % (len(src), cost / len(src)))
    return _c[name]


def piece(name):
    im, _ = raw(name); t = table(name)[0]; im = im.copy(); px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            c = px[x, y]
            if c[3]: px[x, y] = t[c[:3]] + (255,)
    return im


# gTileset_Underwater's own ramps (palettes 6-11), light to dark: for pieces that lie on Emerald's purple sea floor
UNDERWATER = {
    'grey': [(131, 164, 205), (115, 148, 189), (98, 131, 172), (82, 115, 156), (74, 98, 148), (57, 82, 131), (49, 65, 123), (32, 49, 106), (41, 49, 90), (41, 41, 41)],
    'lilac': [(222, 213, 255), (213, 213, 255), (197, 197, 238), (197, 197, 230), (180, 180, 222), (197, 172, 230), (172, 148, 213), (164, 131, 205), (139, 115, 180), (115, 98, 164)],
    'purple': [(213, 213, 255), (197, 164, 255), (180, 148, 255), (148, 115, 222), (115, 74, 205), (98, 57, 189), (90, 49, 180), (74, 32, 156), (57, 16, 164), (41, 8, 139), (16, 0, 123)],
}
UNDERWATER_RAMP = {'mound': 'grey', 'boulders': 'grey', 'trench': 'grey', 'hatch': 'grey', 'monolith': 'grey', 'floor': 'lilac', 'kelp': 'purple', 'tuft': 'purple', 'fossil': 'lilac'}


def rank_map(src, ramp):
    """colours -> ramp colours, one to one, keeping every colour's rank from light to dark; each takes the ramp colour nearest its
    own lightness that the order allows (a small dynamic programme)"""
    src = sorted(set(src), key=lambda c: lab(c)[0]); ramp = sorted(set(ramp), key=lambda c: lab(c)[0]); n, m = len(src), len(ramp)
    assert n <= m, (n, m)
    INF = 1e9; best = [[INF] * (m + 1) for _ in range(n + 1)]; take = [[False] * (m + 1) for _ in range(n + 1)]
    for j in range(m + 1): best[0][j] = 0
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            skip = best[i][j - 1]; use = best[i - 1][j - 1] + abs(lab(src[i - 1])[0] - lab(ramp[j - 1])[0])
            best[i][j], take[i][j] = (use, True) if use <= skip else (skip, False)
    out, i, j = {}, n, m
    while i:
        if take[i][j]: out[src[i - 1]] = ramp[j - 1]; i -= 1
        j -= 1
    return out


def recolour_with(im, table):
    im = im.copy(); px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            c = px[x, y]
            if c[3] and c[:3] in table: px[x, y] = table[c[:3]] + (255,)
    return im


def onto_ramp(name, ramp):
    """the piece onto a given ramp (the existing rock's own colours, say), rank kept"""
    im, _ = raw(name)
    return recolour_with(im, rank_map([c[:3] for c in im.getdata() if c[3]], ramp))


def onto_underwater(name):
    """the piece onto one of gTileset_Underwater's ramps, one to one, keeping every colour's light/dark rank (the hue becomes the
    sea floor's; the shading is untouched). The fit picks, in order, the ramp colours nearest each colour's lightness"""
    im, _ = raw(name); src = sorted({c[:3] for c in im.getdata() if c[3]}, key=lambda c: lab(c)[0])
    ramp = sorted(UNDERWATER[UNDERWATER_RAMP[name]], key=lambda c: lab(c)[0]); n, m = len(src), len(ramp)
    assert n <= m, name
    INF = 1e9; best = [[INF] * (m + 1) for _ in range(n + 1)]; take = [[False] * (m + 1) for _ in range(n + 1)]
    for j in range(m + 1): best[0][j] = 0
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            skip = best[i][j - 1]; use = best[i - 1][j - 1] + abs(lab(src[i - 1])[0] - lab(ramp[j - 1])[0])
            best[i][j], take[i][j] = (use, True) if use <= skip else (skip, False)
    out, i, j = {}, n, m
    while i:
        if take[i][j]: out[src[i - 1]] = ramp[j - 1]; i -= 1
        j -= 1
    im = im.copy(); px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            c = px[x, y]
            if c[3]: px[x, y] = out[c[:3]] + (255,)
    return im


def check(name):
    """touching pixels whose light/dark order flipped in the remap"""
    a, _ = raw(name); b = piece(name); pa, pb = a.load(), b.load(); n = 0
    for y in range(a.height):
        for x in range(a.width - 1):
            for (x2, y2) in ((x + 1, y), (x, y + 1)) if y + 1 < a.height else ((x + 1, y),):
                if pa[x, y][3] and pa[x2, y2][3]:
                    la, lb = lab(pa[x, y])[0], lab(pa[x2, y2])[0]; ma, mb = lab(pb[x, y])[0], lab(pb[x2, y2])[0]
                    if (la - lb) * (ma - mb) < 0 and abs(la - lb) > 2: n += 1
    return n


def font(n, bold=False):
    p = '/System/Library/Fonts/Supplemental/Arial%s.ttf' % (' Bold' if bold else '')
    return ImageFont.truetype(p, n) if os.path.exists(p) else ImageFont.load_default()


def main():
    os.makedirs(OUT, exist_ok=True)
    for s in ('sheet1_towns', 'sheet2_underwater', 'sheet3_cliffs_ruins'): print(s, 'saved at 2x:', is_2x(s))
    K = 4; rows = []
    for n, (s, _, g, where) in PIECES.items():
        a, box = raw(n); b = piece(n); rows.append((n, s, box, g, where, a, b, check(n)))
    colw = 2 * 64 * K + 40; W = 40 + colw * 2 + 1000; y = 150
    hts = [max(r[5].height * K, 120) + 60 for r in rows]
    half = (len(rows) + 1) // 2
    H = 150 + max(sum(hts[:half]), sum(hts[half:])) + 40
    o = Image.new('RGB', (40 + 2 * (colw + 720), H), (24, 26, 34)); d = ImageDraw.Draw(o)
    d.text((40, 24), "The owner's sheets, cut for Eight Island and the Abyssal Ruins", font=font(46, True), fill=(240, 240, 240))
    d.text((40, 86), 'Each piece as cut (left, halved from the 2x sheet) and recoloured 1:1 onto vanilla Emerald colours (right). No pixel is moved or redrawn. 4x.', font=font(22), fill=(190, 196, 210))
    for i, (n, s, box, g, where, a, b, bad) in enumerate(rows):
        col = 0 if i < half else 1; y = 150 + sum(hts[(0 if col == 0 else half):i])
        x = 40 + col * (colw + 720)
        for j, im in enumerate((a, b)):
            bg = Image.new('RGBA', im.size, (60, 64, 80, 255)); bg.alpha_composite(im)
            o.paste(bg.convert('RGB').resize((im.width * K, im.height * K), 0), (x + j * (64 * K + 20), y))
        tx = x + colw
        d.text((tx, y), n, font=font(24, True), fill=(255, 204, 80))
        d.text((tx, y + 32), '%s %d,%d-%d,%d  (%dx%d squares)' % (s, *box, (box[2] - box[0]) // 16, (box[3] - box[1]) // 16), font=font(18), fill=(190, 196, 210))
        d.text((tx, y + 56), where, font=font(18), fill=(190, 196, 210))
        d.text((tx, y + 80), 'onto vanilla colours (%s); flipped neighbours: %d' % (table(n)[1], bad), font=font(18), fill=(190, 196, 210) if not bad else (255, 120, 120))
    o.save(os.path.join(OUT, 'supplied_pieces.png')); print('supplied_pieces.png', o.size)
    for r in rows: print(' ', r[0], r[2], table(r[0])[1], 'flipped', r[7])


if __name__ == '__main__':
    main()
