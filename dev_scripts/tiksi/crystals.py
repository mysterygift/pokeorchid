"""Crystal art for Gavani Path: walls of shards that stand up or sink into the floor, and the big crystals you touch.

Every pixel is an index into palette 7 of gTileset_Cave (pale rock 1-7, white 8, blues 9-11, reds 12-14, darkest 15), which already
holds both colours, so nothing here needs a new palette. Pieces are dicts {(x, y): index}; y grows downwards and the piece stands on y = 0.
"""
RED = dict(hi=8, lit=12, mid=13, dark=14, ink=15)
BLUE = dict(hi=8, lit=9, mid=10, dark=11, ink=15)
TONES = {'r': RED, 'b': BLUE}


def shard(p, cx, base, h, w, lean, c, cap=None, glint=True, keep=True):
    """one upright prism: a pointed cap over three faces, lit from the top left, outlined in its own dark"""
    cap = cap or max(3, w)
    px = {}
    for j in range(h):
        y = base - h + 1 + j
        half = w if j >= cap else max(1, round(w * (j + 1) / cap))      # width of this row
        mid = cx + round(lean * (1 - j / max(1, h - 1)) * h)
        x0 = mid - half // 2
        for i in range(half):
            u = (i + .5) / half
            v = c['lit'] if u < .38 else c['mid'] if u < .72 else c['dark']
            if j < cap and u >= .38 and u < .72: v = c['lit'] if j < cap * .6 else c['mid']
            px[x0 + i, y] = v
    # outline: the dark of the same colour, and the darkest only along the foot and the shaded side
    edge = {}
    for (x, y) in px:
        for dx, dy in ((-1, 0), (1, 0), (0, -1)):
            q = (x + dx, y + dy)
            if q not in px: edge[q] = c['ink'] if dx == 1 else c['dark']
    p.update(edge); p.update(px)
    if glint and h > 7:
        rows = [y for (x, y) in px if y >= base - h + 1 + cap]
        if rows:
            y0 = min(rows); xs = [x for (x, y) in px if y == y0]
            for k in range(min(4, len(set(rows)) - 1)):
                xx = [x for (x, y) in px if y == y0 + k]
                p[min(xx), y0 + k] = c['hi']
        top = min(px, key=lambda q: q[1]); p[top] = c['hi']


# each wall cell is 16 wide, centred on x = 0. (dx, foot, height, width, lean), back to front
STYLE = {
    'needles': dict(wall=[(-6, -6, 15, 3, 0), (4, -7, 18, 3, 0), (-1, -4, 21, 5, 0), (6, -2, 13, 4, 0), (-5, -1, 12, 4, 0), (1, 0, 9, 3, 0)],
                    alt=[(5, -7, 16, 3, 0), (-4, -6, 20, 4, 0), (3, -4, 17, 5, 0), (-6, -2, 11, 3, 0), (6, -1, 10, 3, 0), (-1, 0, 13, 4, 0)]),
    'clusters': dict(wall=[(-5, -6, 13, 6, -.16), (5, -6, 14, 6, .16), (0, -3, 20, 8, 0), (-5, -1, 8, 5, -.2), (5, -1, 9, 5, .2)],
                     alt=[(-4, -6, 16, 7, -.1), (5, -6, 12, 6, .2), (2, -2, 16, 8, .04), (-5, -1, 10, 6, -.12), (6, 0, 6, 4, .1)]),
    'fangs': dict(wall=[(-4, -5, 19, 7, .12), (5, -6, 15, 6, .2), (2, -1, 14, 7, .2), (-5, 0, 10, 5, .2)],
                  alt=[(-5, -6, 14, 6, .2), (4, -5, 20, 7, .12), (-3, -1, 13, 7, .2), (6, 0, 9, 5, .16)], cap=2.2),
}


def wall(style, colour, alt=False, drop=0):
    """one cell of standing shards. drop: how far they have slid into the floor, for the moment they move"""
    s, p = STYLE[style], {}
    for dx, f, h, w, lean in s['alt' if alt else 'wall']:
        one = {}; shard(one, dx, f + drop, h, w, lean, TONES[colour], cap=round(w * s.get('cap', 1)))
        p.update({k: v for k, v in one.items() if k[1] <= f})
    return p


def sunk(style, colour, alt=False):
    """the same wall once it has dropped: the flat tops of the shards, level with the floor. Walked over."""
    s, c, p = STYLE[style], TONES[colour], {}
    for dx, f, h, w, lean in s['alt' if alt else 'wall']:
        y0, w2 = round(f * 1.35) - 4, max(5, min(7, w + 1))
        rows = ((1, w2 - 1), (0, w2), (0, w2), (1, w2 - 1))
        for j, (a, b) in enumerate(rows):
            for i in range(a, b):
                x, y = dx - w2 // 2 + i, y0 + j
                for q, v in (((x - 1, y), 6), ((x + 1, y), 7), ((x, y - 1), 7), ((x, y + 1), 3)): p[q] = v
        for j, (a, b) in enumerate(rows):
            for i in range(a, b):
                p[dx - w2 // 2 + i, y0 + j] = c['dark'] if j == 0 or i == b - 1 else c['lit'] if i + j < w2 // 2 + 1 else c['mid']
    return p


HEART = {
    'needles': [(-5, -6, 15, 4, -.1), (5, -6, 13, 4, .14), (2, -7, 22, 5, .06), (-1, -4, 27, 6, 0), (-5, -3, 9, 3, -.25), (5, -3, 8, 3, .25)],
    'clusters': [(-5, -6, 15, 6, -.24), (5, -6, 17, 6, .2), (0, -4, 26, 9, 0), (-5, -3, 8, 5, -.4), (5, -3, 9, 5, .35)],
    'fangs': [(5, -6, 18, 7, .22), (-1, -4, 27, 9, .08), (-6, -4, 11, 5, .1), (5, -3, 9, 5, .3)],
}


def heart(style, colour, rock, lit=True):
    """the big crystal you touch: one cell wide, two high, growing out of the cave's own broken rock (metatile 0x331, as {(x, y): index}).
    Dull while its walls stand."""
    c, p = TONES[colour], {}
    for dx, f, h, w, lean in HEART[style]:
        shard(p, dx, f, h, w, lean, c, cap=round(w * STYLE[style].get('cap', 1)))
    if not lit:
        dull = {c['hi']: c['mid'], c['lit']: c['mid'], c['mid']: c['dark']}
        p = {k: dull.get(v, v) for k, v in p.items()}
    out = dict(rock); out.update(p)
    out.update({(x, y): v for (x, y), v in rock.items() if y > -4 - (abs(x) > 5)})
    return out


def rock(tiles, m=0x331):
    """the stones of a rock metatile, without the floor round them"""
    floor, p = tiles.p.meta(0x333), {}
    for li in (0, 1):
        for i in range(4):
            e = tiles.p.meta(m)[li * 4 + i]
            if li == 0 and e == floor[i]: continue
            t = tiles.p.tile(e & 1023)
            for y in range(8):
                for x in range(8):
                    v = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                    if v: p[(i & 1) * 8 + x - 8, (i >> 1) * 8 + y - 14] = v
    return p


def paste(im, p, x, y, pal):
    """stand a piece on map cell (x, y) of an image"""
    px = im.load()
    for (i, j), v in p.items():
        a, b = x * 16 + 8 + i, y * 16 + 14 + j
        if 0 <= a < im.width and 0 <= b < im.height: px[a, b] = tuple(pal[v]) + ((255,) if im.mode == 'RGBA' else ())
