"""Shared drawing for the Sevii plan's mockups. Read only: nothing here writes to a map, a script or a tileset.

Every square is a metatile that's already in the game (General, Sevii Islands and the sets named by each mockup).
"""
import os, re, struct, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'tiksi'))
from tk import *                                                      # noqa: E402,F403
OUT = os.path.join(HERE, 'mockups')
BG, INK, GOLD, SOFT, RED, BLUE = (24, 26, 34), (255, 255, 255), (255, 210, 90), (206, 212, 226), (255, 92, 80), (120, 200, 255)


def snake(n):
    n = n.replace('gTileset_', '')
    return re.sub(r'(?<=[a-z0-9])(?=[A-Z])|(?<=[A-Za-z])(?=[0-9])', '_', n).lower()


def grid(name):
    """an installed map as rows of metatile ids"""
    l, c = layout(name); w = l['width']
    return [[c[y * w + x] & 1023 for x in range(w)] for y in range(l['height'])]


def old(path, w):
    """a layout that has been deleted, from the commit before it went"""
    c = subprocess.run(['git', 'log', '--format=%H', '--all', '--diff-filter=D', '--', path], capture_output=True, text=True, cwd=ROOT).stdout.split()[-1]
    raw = subprocess.run(['git', 'show', c + '^:' + path], capture_output=True, cwd=ROOT).stdout
    v = struct.unpack('<%dH' % (len(raw) // 2), raw)
    return [[a & 1023 for a in v[i:i + w]] for i in range(0, len(v), w)]


def cut(g, x0, y0, x1, y1):
    return [r[x0:x1 + 1] for r in g[y0:y1 + 1]]


def stamp(g, x, y, rows, skip=()):
    for j, r in enumerate(rows):
        for i, v in enumerate(r):
            if v is not None and v not in skip: g[y + j][x + i] = v


def draw(g, t):
    im = Image.new('RGBA', (len(g[0]) * 16, len(g) * 16), (0, 0, 0, 255))
    for y, r in enumerate(g):
        for x, v in enumerate(r): a = t.img(v); im.paste(a, (x * 16, y * 16), a)
    return im


def label(d, x, y, t, f, fill=INK):
    for a in (-2, 0, 2):
        for b in (-2, 0, 2): d.text((x + a, y + b), t, font=f, fill=BG)
    d.text((x, y), t, font=f, fill=fill)


def pin(d, x, y, n, fill=GOLD, r=15, ink=BG):
    d.ellipse((x - r - 2, y - r - 2, x + r + 2, y + r + 2), fill=BG); d.ellipse((x - r, y - r, x + r, y + r), fill=fill)
    f = font(19, True); d.text((x - d.textlength(str(n), font=f) / 2, y - 11), str(n), font=f, fill=ink)


def notes(d, x, y, width, items, size=19, fill=GOLD):
    for n, head, body in items:
        pin(d, x + 16, y + 14, n, fill); d.text((x + 44, y + 2), head, font=font(size + 3, True), fill=GOLD)
        y = paragraph(d, x + 44, y + 30, body, font(size), width - 50, SOFT, 1.25) + 12
    return y


TOWNS = {}
GYM = [[0x1AA, 0x1AB, 0x1AB, 0x1AB, 0x1AB, 0x1AC], [0x1B2, 0x1B3, 0x1B3, 0x1B3, 0x1B3, 0x1B4], [0x1B8, 0x1B9, 0x1BA, 0x1B3, 0x1BB, 0x1BC],
       [0x1C0, 0x1C1, 0x1C2, 0x1C5, 0x1C3, 0x1C4], [0x1C8, 0x1C9, 0x1CA, 0x1CD, 0x1CB, 0x1CC]]   # General's own Gym


def piece(name):
    """buildings as they stand in the Sevii towns today"""
    if not TOWNS:
        g = {m: grid(m) for m in ('OneIsland', 'TwoIsland', 'ThreeIsland', 'FourIsland', 'FiveIsland', 'SixIsland')}
        TOWNS.update(centre=cut(g['OneIsland'], 12, 1, 16, 5), hut=cut(g['OneIsland'], 7, 8, 11, 12), dark=cut(g['OneIsland'], 17, 6, 21, 10),
                     red=cut(g['FiveIsland'], 11, 3, 14, 6), mart=cut(g['SixIsland'], 18, 7, 22, 11), stall=cut(g['TwoIsland'], 27, 1, 30, 5), shop=cut(g['FourIsland'], 30, 20, 35, 23),
                     harbour=cut(g['FiveIsland'], 9, 15, 15, 19), sill=cut(g['OneIsland'], 10, 18, 14, 18), planks=cut(g['OneIsland'], 11, 16, 13, 17), gym=GYM)
    return TOWNS[name]
