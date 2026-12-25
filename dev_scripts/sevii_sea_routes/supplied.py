"""Pieces cut from the owner's supplied sheets (25 December 2026), for the sea-route mockups. Read only.

Source: the Public Gen 3 Tileset by Dawn Bronze and others (dev_scripts/supplied_art/sevii_tilesets_2026-12-25/, credited).
The pixels are cut as they are, never redrawn. Each piece's colours are then moved one to one onto colours found in
vanilla Emerald's outdoor tileset palettes (the Underwater set's for sea-floor pieces), as
dev_scripts/abandoned_house_tileset/colours.py does by hand. Installed, each piece takes a palette slot of its own. The match is the cheapest one-to-one pairing of the
piece's colours with the palette's (Hungarian method); check() then proves no two touching pixels swap light for dark.
"""
import collections, os, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'abandoned_house_tileset'))
from colours import lum, check                                       # noqa: E402

SHEETS = os.path.join(ROOT, 'dev_scripts', 'supplied_art', 'sevii_tilesets_2026-12-25')

# name: (sheet, x, y, w, h in 16 px squares, palette pool, what it is for)
PIECES = {
    'palm': ('sheet1_towns', 6, 14, 4, 4, 'land', 'a palm on a beach'),
    'palm_sand': ('sheet1_towns', 10, 14, 4, 4, 'land', 'a palm on sand, its foot in a sandy patch'),
    'parasol_blue': ('sheet1_towns', 10, 68, 4, 5, 'land', 'a beach parasol, blue'),
    'parasol_red': ('sheet1_towns', 10, 74, 4, 5, 'land', 'a beach parasol, red'),
    'parasol_green': ('sheet1_towns', 10, 80, 4, 5, 'land', 'a beach parasol, green'),
    'sailboat': ('sheet1_towns', 0, 71, 6, 5, 'land', 'a moored sailboat'),
    'pine': ('sheet1_towns', 8, 170, 4, 6, 'land', 'a pine'),
    'pine_dark': ('sheet1_towns', 12, 170, 4, 6, 'land', 'a dark pine'),
    'tree_pair': ('sheet1_towns', 12, 6, 2, 6, 'land', 'two round trees, one behind the other'),
    'tree_small': ('sheet1_towns', 14, 10, 2, 2, 'land', 'a small round tree'),
    'canopy': ('sheet1_towns', 0, 96, 12, 4, 'land', 'a wood seen from above (16 colours: one more than a palette holds, so not used)'),
    'boulders': ('sheet3_cliffs_ruins', 10, 8, 6, 4, 'land', 'grey boulders'),
    'weed_shallows': ('sheet3_cliffs_ruins', 10, 32, 4, 4, 'water', 'shallow water with weed tufts'),
    'kelp': ('sheet2_underwater', 6, 12, 2, 4, 'under', 'kelp'),
    'seafloor': ('sheet2_underwater', 0, 6, 6, 5, 'under', 'sea-floor sand'),
    'reef_rocks': ('sheet2_underwater', 6, 6, 8, 2, 'under', 'sea-floor rocks'),
    'sea_weeds': ('sheet2_underwater', 6, 2, 4, 4, 'under', 'sea-floor weeds (no light/dark-safe match on Underwater colours: not used)'),
}


def pal(path):
    l = open(path).read().split('\n')[3:19]
    return [tuple(int(v) for v in s.split()) for s in l if s.strip()]


VANILLA = ('battle_frontier_outside_east', 'battle_frontier_outside_west', 'cave', 'dewford', 'ever_grande', 'fallarbor', 'fortree', 'lavaridge',
           'lilycove', 'mauville', 'mossdeep', 'pacifidlog', 'petalburg', 'rustboro', 'slateport', 'sootopolis', 'underwater', 'navel_rock',
           'island_harbor', 'inside_ship', 'facility', 'meteor_falls', 'seashore_house')


def pools():
    """every colour of the vanilla Emerald outdoor tileset palettes (General and the towns), and of the Underwater set"""
    t = os.path.join(ROOT, 'data', 'tilesets')
    land = set()
    for i in range(16): land |= set(pal(f'{t}/primary/general/palettes/{i:02}.pal')[1:])
    for n in VANILLA:
        if n == 'underwater': continue
        for i in range(6, 13): land |= set(pal(f'{t}/secondary/{n}/palettes/{i:02}.pal')[1:])
    under = set(pal(f'{t}/primary/general/palettes/00.pal')[1:])
    for i in range(6, 13): under |= set(pal(f'{t}/secondary/underwater/palettes/{i:02}.pal')[1:])
    return {'land': [('vanilla Emerald', sorted(land))], 'water': [('vanilla Emerald', sorted(land))], 'under': [('Emerald Underwater', sorted(under))]}


def dist(a, b):
    r = (a[0] + b[0]) / 2
    return ((2 + r / 256) * (a[0] - b[0]) ** 2 + 4 * (a[1] - b[1]) ** 2 + (2 + (255 - r) / 256) * (a[2] - b[2]) ** 2) ** .5 + 3 * abs(lum(a) - lum(b))


def hungarian(cost):
    """rows <= cols; returns col for each row (the classic O(n^3) potentials method)"""
    n, m = len(cost), len(cost[0]); INF = float('inf'); u = [0] * (n + 1); v = [0] * (m + 1); p = [0] * (m + 1); way = [0] * (m + 1)
    for i in range(1, n + 1):
        p[0] = i; j0 = 0; minv = [INF] * (m + 1); used = [False] * (m + 1)
        while True:
            used[j0] = True; i0 = p[j0]; d = INF; j1 = 0
            for j in range(1, m + 1):
                if not used[j]:
                    c = cost[i0 - 1][j - 1] - u[i0] - v[j]
                    if c < minv[j]: minv[j] = c; way[j] = j0
                    if minv[j] < d: d = minv[j]; j1 = j
            for j in range(m + 1):
                if used[j]: u[p[j]] += d; v[j] -= d
                else: minv[j] -= d
            j0 = j1
            if p[j0] == 0: break
        while True:
            j1 = way[j0]; p[j0] = p[j1]; j0 = j1
            if not j0: break
    out = [0] * n
    for j in range(1, m + 1):
        if p[j]: out[p[j] - 1] = j - 1
    return out


half_size = True


def cut(name, full=False):
    s, x, y, w, h, _, _ = PIECES[name]
    im = Image.open(os.path.join(SHEETS, s + '.png')).convert('RGBA').crop((x * 16, y * 16, (x + w) * 16, (y + h) * 16))
    px = im.load()
    for j in range(im.height):
        for i in range(im.width):
            if px[i, j][3] < 128 or px[i, j][:3] == (255, 255, 255): px[i, j] = (0, 0, 0, 0)     # the sheets' pure white is their background
            else: px[i, j] = px[i, j][:3] + (255,)
    return im if full or not half_size else half(im)


def half(im):
    """the owner asked for every piece at half size: each 2 by 2 block of pixels becomes its commonest colour (the darker
    on a tie, so outlines survive), and see-through where three or more of the four are"""
    px = im.load(); w, h = im.width // 2, (im.height // 2 + 15) // 16 * 16      # height padded up to whole squares, at the top
    out = Image.new('RGBA', (w, h), (0, 0, 0, 0)); po = out.load(); pad = h - im.height // 2
    for j in range(im.height // 2):
        for i in range(w):
            q = [px[2 * i + a, 2 * j + b] for a in (0, 1) for b in (0, 1)]; o = [c for c in q if c[3]]
            if len(o) < 2: continue
            n = collections.Counter(o); top = max(n.values())
            po[i, j + pad] = min((c for c in n if n[c] == top), key=lambda c: sum(c[:3]))
    return out


def remap(name):
    """the piece, recoloured: (image, palette name, {source: target}, colours, light/dark swaps)"""
    im = cut(name); cols = sorted({c[:3] for c in im.get_flattened_data() if c[3]})
    best = None
    for pn, p in pools()[PIECES[name][5]]:
        tgt = list(dict.fromkeys(p))
        if len(cols) > min(15, len(tgt)): continue                     # one palette holds 15 colours and see-through
        a = hungarian([[dist(c, t) for t in tgt] for c in cols]); table = {c: tgt[j] for c, j in zip(cols, a)}
        out = im.copy(); px = out.load()
        for j in range(out.height):
            for i in range(out.width):
                if px[i, j][3]: px[i, j] = table[px[i, j][:3]] + (255,)
        cost = (sum(check(im, out, table).values()), sum(dist(c, tgt[j]) for c, j in zip(cols, a)))   # no swaps first, then closest
        if best is None or cost < best[0]: best = (cost, pn, table)
    if best is None: return im, None, {}, len(cols), None
    out = im.copy(); px = out.load()
    for j in range(out.height):
        for i in range(out.width):
            if px[i, j][3]: px[i, j] = best[2][px[i, j][:3]] + (255,)
    return out, best[1], best[2], len(cols), check(im, out, best[2])


def sheet(out):
    """every piece as cut (left) and moved onto its palette (right), at 3x"""
    sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'tiksi'))
    from tk import font
    from PIL import ImageDraw
    K, BG, rows, y = 3, (24, 26, 34), [], 0
    for n, p in PIECES.items():
        a = cut(n, True); b, pn, _, k, bad = remap(n); rows.append((n, p, a, b, pn, k, bad))
    W = 1900; H = sum(r[2].height * K + 96 for r in rows) + 150
    o = Image.new('RGB', (W, H), BG); d = ImageDraw.Draw(o)
    d.text((30, 24), 'Pieces cut from the supplied sheets: as cut (left), and at half size on vanilla Emerald colours, one to one (right), 3x', font=font(34, True), fill=(255, 255, 255))
    y = 100
    for n, p, a, b, pn, k, bad in rows:
        d.text((30, y), f'{n}: {p[6]}', font=font(26, True), fill=(255, 210, 90))
        d.text((30, y + 32), f'{p[0]}.png, squares {p[1]}, {p[2]}, {p[3]} by {p[4]}. {k} colours -> ' + (f'{pn}, one to one, no light/dark swaps' if pn and not bad else f'{pn}, {sum(bad.values())} swaps' if pn else 'too many for one palette: not used'), font=font(22), fill=(206, 212, 226))
        y += 66
        for i, im in enumerate((a, b) if pn else (a,)):
            big = im.resize((im.width * K, im.height * K), Image.NEAREST); bg = Image.new('RGBA', big.size, (110, 150, 120, 255)); bg.alpha_composite(big)
            o.paste(bg.convert('RGB'), (30 + i * (big.width + 40), y))
        y += max(a.height, b.height if pn else 0) * K + 30
    o.crop((0, 0, W, y)).save(out)


def underwater(out):
    """Route A's sea floor today (left) and the same floor with sheet 2's sand, rocks and kelp laid on it (right), 3x"""
    import random
    from PIL import ImageDraw
    sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'sevii')); import sv
    import land; g = land.s7_grid('Underwater_SeviiSeaRouteA'); T = sv.Tiles('underwater')
    a = sv.draw(g, T).convert('RGBA'); b = a.copy()
    rocks = remap('reef_rocks')[0]; kelp = remap('kelp')[0]
    H, W = len(g), len(g[0])
    rock = lambda x, y: not (0 <= x < W and 0 <= y < H) or g[y][x] == 0x213
    floor = [(x, y) for y in range(H) for x in range(W) if not any(rock(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1))]   # wall edges stay vanilla
    fs = set(floor); rnd = random.Random(7); spots = rnd.sample(floor, len(floor))
    used = set()
    for x, y in spots:                                                # kelp where one square stands clear, rocks where two do
        if len(used) > 40: break
        if all((x, y + j) in fs and (x, y + j) not in used for j in range(kelp.height // 16)) and rnd.random() < .5:
            b.alpha_composite(kelp, (x * 16, y * 16)); used |= {(x, y + j) for j in range(kelp.height // 16)}
        elif all((x + i, y) in fs and (x + i, y) not in used for i in range(2)):
            b.alpha_composite(rocks.crop((0, 0, 32, 16)), (x * 16, y * 16)); used |= {(x + i, y) for i in range(2)}
    K = 3; w, h = a.width * K, a.height * K
    im = Image.new('RGB', (w * 2 + 90, h + 150), sv.BG); d = ImageDraw.Draw(im)
    im.paste(a.resize((w, h), Image.NEAREST), (30, 110)); im.paste(b.resize((w, h), Image.NEAREST), (60 + w, 110))
    d.text((30, 20), "Under Route A: today (left), and with sheet 2's rocks and kelp, at half size, on Emerald's own floor (right), 3x", font=sv.font(30, True), fill=sv.INK)
    d.text((30, 64), 'Pieces remapped one to one onto Emerald Underwater colours.', font=sv.font(22), fill=sv.SOFT)
    im.save(out)


if __name__ == '__main__':                                           # supplied.py [pieces.png [underwater.png]]
    for n in PIECES:
        im, pn, table, k, bad = remap(n)
        print(f'{n:14} {k:3} colours -> {pn}', 'swaps: %d' % sum(bad.values()) if bad else ('' if pn else 'TOO MANY COLOURS'))
    if len(sys.argv) > 1: sheet(sys.argv[1])
    if len(sys.argv) > 2: underwater(sys.argv[2])
