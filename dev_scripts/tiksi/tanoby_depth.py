"""Tanoby Delta's perspective pass (mockups only): the six pillars outside, the three stones in the middle chamber, the line cut
over the doors and the six squares in the floor, and four side chambers that no longer share one look.

V1 is the first pass: each pillar and stone gets its own shape and Unown letter, drawn flat, front on, and the side chambers are
told apart with pieces gTileset_TanobyChamber already has (gems, pits, worn floor). V2 is the perspective and shading pass on top:
every solid is its plan pulled up (dev_scripts/tile_depth/depth.Stage), so its top face shows, lit from the top left, with a
coloured outline and a shadow on the ground in the ground's own colours.

Colours: only the delta's pillar palette (gTileset_TanobyDelta_Tiksi palette 6, which gTileset_TanobyChamber copies as palette 12).
Nothing here writes a tileset or a map.

usage: .venv/bin/python -B dev_scripts/tiksi/tanoby_depth.py          writes mockups/tanoby_depth_*.png
"""
import json
import os
import struct
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [os.path.join(ROOT, 'dev_scripts/rail_tileset'), os.path.join(ROOT, 'dev_scripts/tile_depth')]
import tsio                                                                     # noqa: E402
import depth                                                                    # noqa: E402

OUT = os.path.join(HERE, 'mockups')
S1, S2, S3, S4 = (230, 222, 164), (213, 197, 131), (197, 172, 106), (172, 148, 74)          # sandstone, lit to dark
B1, B2, B3, B4, B5 = (222, 230, 238), (172, 189, 205), (123, 123, 131), (90, 90, 115), (65, 74, 106)   # pale blue to navy
G1, G4, G6 = (238, 230, 139), (232, 216, 96), (200, 176, 72)                                    # gold
PAL6 = {S1, S2, S3, S4, B1, B2, B3, B4, B5, G1, G4, G6}


class Art:
    def __init__(s, w=16, h=48):
        s.w, s.h, s.px = w, h, [[None] * w for _ in range(h)]

    def put(s, x, y, c):
        if 0 <= x < s.w and 0 <= y < s.h:
            s.px[y][x] = c

    def img(s):
        im = Image.new('RGBA', (s.w, s.h))
        for y in range(s.h):
            for x in range(s.w):
                if s.px[y][x]:
                    im.putpixel((x, y), s.px[y][x] + (255,))
        return im


# ------------------------------------------------------------------ Unown letters, cut into the stone
GLYPH = {
    'T': ["#####", "..#..", ".#o#.", "..#..", "..#.."],
    'S': [".####", "#....", ".#o#.", "....#", "####."],
    'V': ["#...#", "#...#", ".#o#.", ".#.#.", "..#.."],
    'H': ["#...#", "#...#", "##o##", "#...#", "#...#"],
    'O': [".###.", "#...#", "#.o.#", "#...#", ".###."],
    'open': [".###.", "#.o.#", ".###."],
    'shut': ["#...#", ".###."],
    'I': ["#", "o", "#", "#"], 'M': ["#.#", "#o#", "#.#"], 'E': ["##", "o.", "##"],
}


def cut(a, x0, y0, g, stroke=B4, lip=S1, eye=B1):
    """a letter cut into the face: dark in the cut, the lower lip catches the light"""
    rows = GLYPH[g] if isinstance(g, str) else g
    for j, r in enumerate(rows):
        for i, c in enumerate(r):
            if c in '#o':
                a.put(x0 + i, y0 + j, eye if c == 'o' else stroke)
    for j, r in enumerate(rows):
        for i, c in enumerate(r):
            below = rows[j + 1][i] if j + 1 < len(rows) and i < len(rows[j + 1]) else '.'
            if c == '#' and below == '.' and lip:
                a.put(x0 + i, y0 + j + 1, lip)


def outline(a, dark=B4, lit=B3):
    """ink right and below, a softer grey along the top and left: never one colour all round"""
    full = {(x, y) for y in range(a.h) for x in range(a.w) if a.px[y][x]}
    for x, y in list(full):
        r, d, l, u = (x + 1, y) not in full, (x, y + 1) not in full, (x - 1, y) not in full, (x, y - 1) not in full
        if r or d:
            a.px[y][x] = dark
        elif l or u:
            a.px[y][x] = lit
    return a


# ------------------------------------------------------------------ the solids
G = 41                      # screen row of plan y = 0 at z = 0, so a plinth 6 deep ends on the cell's last row


def side_sand(x0, x1):
    def f(x, z, face):
        if face == 'l':
            return S1
        if face == 'r':
            return S4
        return S2 if (x - x0) < (x1 - x0 + 1) * .55 else S3
    return f


def top_sand(x, y):
    return S1 if x + y < 15 else G1 if (x + y) % 7 == 0 else S1


def plinth(st, flat):
    m = depth.chamfer(1, 14, 0, 6, 0 if flat else 1)
    st.block(m, 0, 4, S3 if flat else S2, (lambda *_: S3) if flat else side_sand(1, 14))


def shaft(st, z0, z1, flat, x0=3, x1=12, y0=1, y1=5, c=1):
    m = depth.chamfer(x0, x1, y0, y1, 0 if flat else c)
    st.block(m, z0, z1, S2 if flat else top_sand, (lambda *_: S2) if flat else side_sand(x0, x1))
    return z1


def flatten(st, flat):
    """the first pass is a front elevation: squash every plan to its front row"""
    if not flat:
        return st
    dot = st.dot
    st.dot = lambda x, y, z, c: dot(x, 6, z, c) if y >= 5 else None
    return st


def pyramid(st, z0, h, x0, x1, y0, y1, tip=G4, faces=(S1, S4, S3)):
    m = {(x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}
    cx, cy = (x0 + x1) / 2, (y0 + y1) / 2

    def ht(x, y):
        return z0 + h * (1 - max(abs(x - cx) / ((x1 - x0) / 2 + .5), abs(y - cy) / ((y1 - y0) / 2 + .5)))

    def col(x, y, z):
        if z >= z0 + h - 1:
            return tip
        dx, dy = x - cx, y - cy
        if abs(dx) * (y1 - y0) > abs(dy) * (x1 - x0):
            return faces[0] if dx < 0 else faces[1]
        return faces[0] if dy < 0 else faces[2]
    st.surface(m, ht, col)


def pillar(kind, flat=False):
    """16 x 48, one map cell wide and three tall, the same footprint as the old pillar"""
    a = Art()
    st = flatten(depth.Stage(a, G), flat)
    plinth(st, flat)
    if kind in ('open', 'shut'):                          # the shore pair: obelisks with gold tips, an eye open and an eye shut
        z = shaft(st, 4, 30, flat, 4, 11, 1, 5)
        pyramid(st, z, 7, 4, 11, 1, 5)
        cut(a, 6, 21 if kind == 'open' else 22, kind)
        cut(a, 6, 29, 'O')
    elif kind == 'T':                                      # TIME: a capital with a sundial on top
        shaft(st, 4, 29, flat)
        m = depth.chamfer(2, 13, 0, 6, 0 if flat else 1)
        st.block(m, 29, 32, S1, (lambda *_: S3) if flat else side_sand(2, 13))
        if not flat:
            for x, y in depth.ring(depth.oval(10, 6)):
                st.dot(3 + x, y, 32, S3)
            for k in range(5):
                st.dot(8, 3, 33 + k, B4 if k < 4 else B3)
                if k < 3:
                    st.dot(9, 3, 33 + k, B5)
            for x in (5, 6, 7):
                st.dot(x, 4, 32, S4)                        # the gnomon's shadow, falling right and down
        else:
            for k in range(4):
                st.dot(8, 6, 33 + k, B4)
        cut(a, 6, 25, 'T')
    elif kind == 'S':                                      # SPACE: a round column holding a pale sphere
        if flat:
            shaft(st, 4, 30, True, 4, 11)
            for k, r in enumerate((2, 4, 5, 5, 5, 4, 2)):
                for x in range(8 - r, 8 + r):
                    st.dot(x, 6, 31 + k, B2)
        else:
            depth.turned(st, 8, 3, [5] * 26, 4, [S1, S2, S2, S3, S4])
            depth.turned(st, 8, 3, [6, 6], 30, [S1, S1, S2, S3, S4])
            depth.turned(st, 8, 3, [2, 4, 5, 5.5, 5.5, 5, 4, 2.5], 32, [B1, B1, B2, B2, B3])
        cut(a, 6, 26, 'S')
    elif kind == 'V':                                      # VOID: snapped off at a slant, hollow inside, a piece fallen at its foot
        m = depth.chamfer(3, 12, 1, 5, 0 if flat else 1)
        if flat:
            st.block(m, 4, 20, S2, lambda *_: S2)
            for x in range(3, 13):
                for z in range(20, 20 + (x - 3)):
                    st.dot(x, 6, z, S2)
        else:
            st.block(m, 4, 19, S2, side_sand(3, 12))
            st.surface(m, lambda x, y: 19 + (x - 3) * .9 - (y - 1) * .4,
                       lambda x, y, z: B5 if 5 <= x <= 9 and 2 <= y <= 4 else S1 if x < 7 else S3,
                       edge=lambda x, n: (S2 if x < 8 else S3) if n < 9 else None)
            st.block(depth.chamfer(12, 14, 5, 6, 0), 4, 7, S3, lambda *_: S4)
        cut(a, 6, 33, 'V')
    elif kind == 'H':                                      # HEART: three steps, a gold stone set in the middle one
        for k, (x0, x1, y0, y1, z0, z1) in enumerate(((2, 13, 0, 6, 4, 14), (3, 12, 1, 5, 14, 24), (5, 10, 2, 4, 24, 32))):
            m = depth.chamfer(x0, x1, y0, y1, 0 if flat else 1)
            st.block(m, z0, z1, S2 if flat else S1, (lambda *_: S2) if flat else side_sand(x0, x1))
        gy = 25
        for x, y in ((7, 0), (8, 0), (6, 1), (7, 1), (8, 1), (9, 1), (7, 2), (8, 2)):
            a.put(x, gy + y, G4 if y < 1 or x < 8 else G6)
        a.put(7, gy, G1)
        cut(a, 6, 36, 'H')
    elif kind == 'plain':                                  # what the Chamber of Origin and anywhere else keeps
        z = shaft(st, 4, 32, flat)
        m = depth.chamfer(2, 13, 0, 6, 0 if flat else 1)
        st.block(m, z, z + 3, S1, (lambda *_: S3) if flat else side_sand(2, 13))
    outline(a)
    return a


def stone(kind, flat=False):
    """the three sleeping stones in the middle chamber, on the pillars' cells. Each has its word cut in it"""
    a = Art()
    st = flatten(depth.Stage(a, G), flat)
    word = {'time': 'T', 'space': 'S', 'void': 'V'}[kind]
    if kind == 'time':                                     # a cut blue crystal on a sandstone foot
        st.block(depth.chamfer(2, 13, 0, 6, 0 if flat else 1), 0, 4, S2 if flat else S1, (lambda *_: S3) if flat else side_sand(2, 13))
        m = depth.chamfer(4, 11, 1, 5, 0 if flat else 2)
        st.block(m, 4, 18, B2 if flat else (lambda x, y: B1 if x < 8 else B2),
                 (lambda *_: B2) if flat else (lambda x, z, f: B1 if f == 'l' else B4 if f == 'r' else B2 if x < 8 else B3))
        if flat:
            for k, r in enumerate((4, 3, 2, 1)):
                for x in range(8 - r, 8 + r):
                    st.dot(x, 6, 18 + k * 2, B2)
                    st.dot(x, 6, 19 + k * 2, B2)
        else:
            pyramid(st, 18, 7, 4, 11, 1, 5, tip=B1, faces=(B1, B4, B2))
        cut(a, 6, 31, word, stroke=B5, lip=B1, eye=B1)
    elif kind == 'space':                                  # a pale round stone, like a pearl, in a sandstone cup
        if flat:
            prof = (5, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 5, 4, 3)
            for k, r in enumerate(prof):
                for x in range(8 - r, 8 + r):
                    st.dot(x, 6, 5 + k, B2)
            st.block(depth.chamfer(2, 13, 0, 6, 0), 0, 5, S3, lambda *_: S3)
        else:
            depth.turned(st, 8, 3, [6.5, 6.5, 6, 5.5, 5], 0, [S1, S2, S2, S3, S4])
            depth.turned(st, 8, 3, [4, 5.5, 6.5, 7, 7, 7, 7, 6.5, 6, 5.5, 4.5, 3, 1.5], 4, [B1, B1, B2, B2, B3, B4])
        cut(a, 6, G - 5 - 10, word, lip=B1)
    elif kind == 'void':                                   # a dark slab with a hole straight through it, and nothing in the hole
        m = depth.chamfer(1, 14, 2, 5, 0 if flat else 1)
        st.block(m, 0, 30, B4 if flat else (lambda x, y: B3 if x < 7 else B4),
                 (lambda *_: B4) if flat else (lambda x, z, f: B3 if f == 'l' else B5 if f == 'r' else B4 if x < 8 else B5))
        for y in range(22, 29):
            for x in range(6, 10):
                if not ((x in (6, 9)) and y in (22, 28)):
                    a.px[y][x] = None
        cut(a, 6, 34, word, stroke=B5 if flat else (32, 32, 48), lip=B3, eye=B2)
    if kind != 'void':
        outline(a)
    else:
        outline(a, dark=(41, 49, 90), lit=B3)
    return a


# ------------------------------------------------------------------ maps
LAY = {l['name']: l for l in json.load(open(os.path.join(ROOT, 'data/layouts/layouts.json')))['layouts'] if l and 'name' in l}


def pair(sec, tiksi=False):
    p = tsio.Pair('primary/general', 'secondary/' + sec)
    if tiksi:
        for k, d in ((0, 'primary/general_tiksi'), (1, 'secondary/tanoby_delta_tiksi')):
            t = (p.p, p.s)[k]
            t.pals = [tsio.load_pal(os.path.join(ROOT, 'data/tilesets', d, 'palettes/%02d.pal' % i))
                      if os.path.exists(os.path.join(ROOT, 'data/tilesets', d, 'palettes/%02d.pal' % i)) else t.pals[i] for i in range(16)]
    return p


def cells(name):
    l = LAY[name]
    raw = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read()
    v = [c & 1023 for c in struct.unpack('<%dH' % (l['width'] * l['height']), raw)]
    return [v[y * l['width']:(y + 1) * l['width']] for y in range(l['height'])]


def draw(p, ids):
    im = Image.new('RGB', (len(ids[0]) * 16, len(ids) * 16))
    for y, r in enumerate(ids):
        for x, m in enumerate(r):
            p.render_meta(im, m, x * 16, y * 16)
    return im


def shade(im, art, x0, y0, base):
    """the solid's shadow on the ground: right and below, one step darker in the ground's own colours"""
    w = [(x, y) for y in range(art.h) for x in range(art.w) if art.px[y][x]]
    if not w:
        return
    by = max(y for _, y in w)
    foot = [x for x, y in w if y >= by - 1]
    cells = depth.ground_shadow(min(foot), by - 5, max(foot), by - 1, 3)
    cells |= {(x + 2, y + 1) for x, y in w if y > 8}
    px = im.load()
    for x, y in cells:
        X, Y = x0 + x, y0 + y
        if 0 <= X < im.width and 0 <= Y < im.height and not (0 <= x < art.w and 0 <= y < art.h and art.px[y][x]):
            px[X, Y] = base.get(px[X, Y], px[X, Y])


def darker_of(im, box):
    """{colour: the next darker colour of the same ground}, from what the ground there is drawn with"""
    cols = sorted({c for c in im.crop(box).getdata()}, key=lambda c: sum(c))
    out = {}
    for i, c in enumerate(cols):
        lower = [d for d in cols[:i] if sum(c) - sum(d) >= 30 and abs((c[0] - c[2]) - (d[0] - d[2])) < 60]
        if lower:
            out[c] = lower[-1]
    return out


def place(im, art, cx, cy_top, under, base=None):
    """art over the map, on the cell column cx, cells cy_top .. cy_top + 2; under: an image of plain ground for those cells"""
    im.paste(under, (cx * 16, cy_top * 16))
    if base is not None:
        shade(im, art, cx * 16, cy_top * 16, base)
    t = art.img()
    im.paste(t, (cx * 16, cy_top * 16), t)


def put_meta(im, p, m, x, y):
    t = Image.new('RGB', (16, 16))
    p.render_meta(t, m, 0, 0)
    im.paste(t, (x * 16, y * 16))


def lintel_marks(a, flat):
    """the six Unown of the line, into a 48 x 16 Art: the whole lintel, west to east"""
    marks = [["#.#", "#o#", "#.#"], ["###", ".o.", ".#."], ["#.", "#o", "##"], ["#.#", ".o.", "#.#"], [".#.", "#o#", ".#."], ["##", "o#", "##"]]
    x = 8                                                                     # cut into the plain stone above the band
    for g in marks:
        cut(a, x, 1, g, stroke=B4, lip=None if flat else S1)
        x += len(g[0]) + 3


def lintel_line(im, cx, cy, flat):
    """the line cut over the door: six Unown over the lintel's middle"""
    a = Art(48, 16)
    lintel_marks(a, flat)
    t = a.img()
    im.paste(t, ((cx - 1) * 16, cy * 16), t)


def floor_square(im, cx, cy, darker, lighter, worn):
    """a square cut into the floor, worn in places: dark along its top and left edge, lit along the bottom and right"""
    px = im.load()
    x0, y0 = cx * 16 + 2, cy * 16 + 2
    for i in range(12):
        for (x, y, d) in ((x0 + i, y0, 1), (x0, y0 + i, 1), (x0 + i, y0 + 11, 0), (x0 + 11, y0 + i, 0)):
            if (i * 7 + cx * 3 + cy) % 9 in worn:
                continue
            px[x, y] = (176, 148, 96) if d else (240, 232, 184)          # the floor's own palette (chamber.STONE 5 and 2)


# ------------------------------------------------------------------ sheets
def font(n):
    for f in ('/System/Library/Fonts/Supplemental/Arial.ttf', '/Library/Fonts/Arial.ttf'):
        if os.path.exists(f):
            return ImageFont.truetype(f, n)
    return ImageFont.load_default()


def board(title, sub, rows, scale):
    """rows: [(row caption, [(caption, image)])]"""
    gap, head = 22, 34 + 19 * (sub.count('\n') + 1) + 14
    rows = [(c, [(n, i.resize((i.width * scale, i.height * scale), Image.NEAREST)) for n, i in r]) for c, r in rows]
    W = max(max(sum(i.width + gap for _, i in r) for _, r in rows) + gap, int(font(26).getlength(title)) + 2 * gap,
            max(int(font(15).getlength(s)) for s in sub.split('\n')) + 2 * gap)
    H = head + sum(max(i.height for _, i in r) + 58 for _, r in rows)
    out = Image.new('RGB', (W, H), (32, 32, 44))
    d = ImageDraw.Draw(out)
    d.text((gap, 12), title, fill=(240, 240, 240), font=font(26))
    d.multiline_text((gap, 40), sub, fill=(170, 170, 186), font=font(15), spacing=2)
    y = head
    for cap, r in rows:
        d.text((gap, y + 4), cap, fill=(250, 214, 120), font=font(20))
        x = gap
        for n, i in r:
            d.text((x, y + 30), n, fill=(220, 220, 230), font=font(15))
            out.paste(i, (x, y + 52))
            x += i.width + gap
        y += max(i.height for _, i in r) + 58
    return out


def tiles_used(arts):
    """unique 8 x 8 tiles (flips merged) the pieces would need"""
    seen = set()
    for a in arts:
        for ty in range(0, a.h, 8):
            for tx in range(0, a.w, 8):
                t = tuple(tuple(a.px[ty + y][tx + x] for x in range(8)) for y in range(8))
                if all(c is None for r in t for c in r):
                    continue
                fl = [t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1])]
                seen.add(min(str(f) for f in fl))
    return len(seen)


def check(arts):
    off = sum(1 for a in arts for r in a.px for c in r if c and c not in PAL6 and c != (41, 49, 90) and c != (32, 32, 48))
    return off


OUTSIDE = [((19, 8), 'open'), ((26, 8), 'shut'), ((19, 21), 'T'), ((27, 21), 'S'), ((21, 24), 'V'), ((25, 24), 'H')]
NAMES = {'open': 'shore W', 'shut': 'shore E', 'T': 'TIME', 'S': 'SPACE', 'V': 'VOID', 'H': 'HEART', 'plain': 'plain'}


def outside():
    p = pair('tanoby_delta', True)
    ids = cells('TanobyDelta_Layout')
    before = draw(p, ids)
    base = darker_of(before, (17 * 16, 12 * 16, 30 * 16, 20 * 16))
    ims = {}
    for flat in (True, False):
        im = before.copy()
        for (x, y), k in OUTSIDE:
            ux, uy = (21, 8) if y < 12 else (17, 24)                     # a column of plain sand on the shore / the island
            under = before.crop((ux * 16, uy * 16, ux * 16 + 16, uy * 16 + 48))
            place(im, pillar(k, flat), x, y, under, None if flat else base)
        ims[flat] = im
    crop = (15 * 16, 5 * 16, 32 * 16, 28 * 16)
    old = before.crop((19 * 16, 8 * 16, 20 * 16, 11 * 16))
    bg = before.getpixel((18 * 16 + 8, 22 * 16 + 8))
    pieces = [('old', old)] + [(NAMES[k], on_bg(pillar(k, True).img(), bg)) for _, k in OUTSIDE]
    pieces2 = [('', on_bg(Image.new('RGBA', (16, 48)), bg))] + [(NAMES[k], on_bg(pillar(k).img(), bg)) for _, k in OUTSIDE] + [(NAMES['plain'], on_bg(pillar('plain').img(), bg))]
    v1 = [pillar(k, True) for _, k in OUTSIDE]
    v2 = [pillar(k) for _, k in OUTSIDE] + [pillar('plain')]
    sub = ('Same cells and collision as the old pillar. V1: %d tiles, V2: %d tiles (gTileset_TanobyDelta has 448 free).\nColours outside '
           'palette 6: %d.\nShore pair: an eye open and an eye shut, as on the doors.\nOn the island each pillar has its chamber\'s letter and stands on that side. Plain: the Origin chamber\'s.' % (tiles_used(v1), tiles_used(v2), check(v1 + v2)))
    b = board('Tanoby Delta: the six pillars', sub,
              [('V1, first pass: own shape and letter, flat', [(n, i.convert('RGB') if i.mode == 'RGBA' else i) for n, i in pieces]),
               ('V2, perspective and shading', [(n, i) for n, i in pieces2])], 5)
    m = board('Tanoby Delta, the middle island and the shore', 'Before, V1 and V2 in the map', [
        ('', [('Before', before.crop(crop)), ('V1', ims[True].crop(crop)), ('V2', ims[False].crop(crop))])], 2)
    return b, m


def on_bg(img, bg=(213, 197, 131)):
    im = Image.new('RGB', img.size, bg)
    im.paste(img, (0, 0), img)
    return im


def chamber_rooms():
    p = pair('tanoby_chamber')
    mids = cells('TanobyDelta_Middle_Layout')
    floor = 0x333
    plain = Image.new('RGB', (16, 48))
    for k in range(3):
        put_meta(plain, p, floor, 0, k)
    sides = cells('TanobyDelta_Chamber_Layout')
    before_m = draw(p, mids)
    base = darker_of(before_m, (5 * 16, 19 * 16, 18 * 16, 27 * 16))
    lighter = {v: k for k, v in base.items()}
    out = {}
    for flat in (True, False):
        im = before_m.copy()
        for (x, y), k in (((6, 6), 'time'), ((16, 6), 'space'), ((11, 10), 'void')):
            place(im, stone(k, flat), x, y - 2, plain, None if flat else base)
        for (x, y), k in (((4, 20), 'T'), ((18, 20), 'S'), ((4, 25), 'V'), ((18, 25), 'H')):
            place(im, pillar(k, flat), x, y - 2, plain, None if flat else base)
        lintel_line(im, 11, 16, flat)
        lintel_line(im, 11, 2, flat)
        for c in ((11, 20), (15, 22), (15, 25), (11, 26), (7, 25), (7, 22)):
            floor_square(im, *c, base, lighter, worn=(2, 5) if not flat else ())
        out[flat] = im
    stones = board('Tanoby Delta, middle chamber: the three stones, the line over the doors, the six squares',
                   'TIME, SPACE and VOID stand where the pillars were, on the same cells, and are read the same way. The four pillars by the door '
                   'are the four chambers\' own.\nV1 %d tiles, V2 %d tiles for the stones.' % (
                       tiles_used([stone(k, True) for k in ('time', 'space', 'void')]), tiles_used([stone(k) for k in ('time', 'space', 'void')])),
                   [('The stones', [('V1 time', on_bg(stone('time', True).img())), ('V1 space', on_bg(stone('space', True).img())),
                                    ('V1 void', on_bg(stone('void', True).img())), ('V2 time', on_bg(stone('time').img())),
                                    ('V2 space', on_bg(stone('space').img())), ('V2 void', on_bg(stone('void').img()))])], 5)
    room = board('Tanoby Delta, middle chamber', 'Before, V1 and V2', [('', [('Before', before_m), ('V1', out[True]), ('V2', out[False])])], 2)

    # the four side chambers: one map each, told apart by what's already in the tileset (V1), then their own pillars (V2)
    before_s = draw(p, sides)
    GEM_R, GEM_B, PIT, ROUGH = (0x326, 0x327, 0x348, 0x349), (0x31E, 0x31F, 0x34A, 0x34B), 0x2FE, 0x31B
    looks = {
        'TIME': [((x, y), ROUGH) for x, y in ((9, 4), (12, 5), (13, 7), (12, 9), (6, 9), (5, 7), (6, 5))],
        'SPACE': [((x, y), m) for (x, y), m in zip(((5, 5), (13, 5), (6, 8), (12, 8), (11, 4)), GEM_B + (GEM_B[0],))],
        'VOID': [((x, y), PIT) for x, y in ((6, 5), (12, 5), (5, 7), (13, 7), (7, 9), (11, 9))],
        'HEART': [((x, y), m) for (x, y), m in zip(((5, 5), (13, 5), (6, 8), (12, 8), (7, 4)), GEM_R + (GEM_R[0],))],
    }
    letter = {'TIME': 'T', 'SPACE': 'S', 'VOID': 'V', 'HEART': 'H'}
    crop = (3 * 16, 2 * 16, 16 * 16, 24 * 16)
    rows = [('Before: all four rooms', [('Time, Space, Void, Heart', before_s.crop(crop))])]
    for flat in (True, False):
        r = []
        for name, marks in looks.items():
            im = before_s.copy()
            for y in range(3, 11):
                for x in range(4, 15):
                    if sides[y][x] == ROUGH:
                        put_meta(im, p, floor, x, y)
            for (x, y), m in marks:
                put_meta(im, p, m, x, y)
            if not flat:
                for x, y in ((4, 16), (14, 16), (4, 20), (14, 20)):
                    place(im, pillar(letter[name]), x, y - 2, plain, base)
                lintel_line(im, 9, 12, False)
            else:
                for x, y in ((4, 16), (14, 16), (4, 20), (14, 20)):
                    place(im, pillar(letter[name], True), x, y - 2, plain)
            r.append((name, im.crop(crop)))
        rows.append(('V1: existing gems, pits and worn floor, flat pillars' if flat else 'V2: the same, with the chamber\'s own pillars in 3/4 view and the line over the door', r))
    four = board('Tanoby Delta: four side chambers, four rooms', 'The rooms keep their shape, door, Unown, item and ways out. '
                 'TIME: worn floor in a ring. SPACE: blue crystals. VOID: pits. HEART: red crystals.', rows, 2)
    return stones, room, four


if __name__ == '__main__' and not {'--fix', '--final'} & set(sys.argv):
    os.makedirs(OUT, exist_ok=True)
    b, m = outside()
    st, room, four = chamber_rooms()
    for n, im in (('pillars', b), ('island', m), ('stones', st), ('middle', room), ('side_rooms', four)):
        im.save(os.path.join(OUT, 'tanoby_depth_%s.png' % n))
        print(n, im.size)


# ------------------------------------------------------------------ the owner's pick (18 Dec): keep the old pillar, fix only its perspective
G2 = (222, 197, 139)
PAL6.add(G2)


def old_pillar(p):
    """the delta's pillar as it is, 16 x 48 (0x20C-0x20E), ground left out"""
    a = Art()
    for k, m in enumerate((0x20C, 0x20D, 0x20E)):
        for i, e in enumerate(p.meta(m)):
            if e >> 12 != 6:
                continue
            t, pal = p.tile(e & 1023), p.pal(6)
            for y in range(8):
                for x in range(8):
                    v = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                    if v:
                        a.put((i & 1) * 8 + x, k * 16 + (i >> 1 & 1) * 8 + y, pal[v])
    return a


def fixed_pillar(old):
    """the same slab and letters, built as a solid (depth.Stage): its plan has the corners cut, so a top face shows above the front
    and a narrow lit bevel on the left and a dark one on the right. The front is the old pillar's own front, row for row, panels and
    letters unchanged. Outline grey along the top and left, navy on the right and the foot, as before"""
    a = Art()
    st = depth.Stage(a, 40)                                     # stands 2 px higher, so its shadow fits in its own cell
    m = depth.chamfer(1, 14, 0, 5, 2)

    def top(x, y):
        return G1 if y == 5 and 3 <= x <= 12 else S1

    def side(x, z, face):
        if face == 'l':
            return S1
        if face == 'r':
            return S4
        r = 45 - z
        return old.px[r if r <= 43 else r + 2][x]                   # two of the base's three plain rows go
    st.block(m, 0, 40, top, side)
    for y in range(a.h):                                        # the old frame's navy on the front edges goes; outline() puts its own
        for x in range(a.w):
            if a.px[y][x] == B5:
                a.px[y][x] = S2
    outline(a, dark=B5, lit=B3)
    for r in a.px:                                              # 1 px to the left, so the shade on its right fits in the cell
        r[:] = r[1:] + [None]
    return a


def foot_shadow(im, cx, cy, darker):
    """shade along the foot and up the right side, as Emerald's town buildings cast it: one step darker in the ground's own
    colours, the right strip starting a little below the top at 45 degrees; all inside the pillar's own three cells"""
    px = im.load()
    cells = {(x, y) for y in (46, 47) for x in range(1, 16)} - {(1, 47)}
    cells |= {(x, y) for x in (14, 15) for y in range(9 + (x - 14), 46)}
    for x, y in cells:
        if True:
            X, Y = cx * 16 + x, cy * 16 + y
            px[X, Y] = darker.get(px[X, Y], px[X, Y])


def pillar_fix_sheet():
    pd = pair('tanoby_delta', True)
    old = old_pillar(pd)
    new = fixed_pillar(old)
    ids = cells('TanobyDelta_Layout')
    before = draw(pd, ids)
    base = darker_of(before, (17 * 16, 12 * 16, 30 * 16, 20 * 16))
    after = before.copy()
    for (x, y), _ in OUTSIDE:
        ux, uy = (21, 8) if y < 12 else (17, 24)
        place(after, new, x, y, before.crop((ux * 16, uy * 16, ux * 16 + 16, uy * 16 + 48)))
        foot_shadow(after, x, y, base)
    bg = before.getpixel((18 * 16 + 8, 22 * 16 + 8))
    pc = pair('tanoby_chamber')
    plain = Image.new('RGB', (16, 48))
    for k in range(3):
        put_meta(plain, pc, 0x333, 0, k)
    rooms = []
    for name, lay, ps in (('Side chamber (all four)', 'TanobyDelta_Chamber_Layout', ((4, 16), (14, 16), (4, 20), (14, 20))),
                          ('Middle chamber', 'TanobyDelta_Middle_Layout', ((6, 6), (16, 6), (11, 10), (4, 20), (18, 20), (4, 25), (18, 25)))):
        b = draw(pc, cells(lay))
        cbase = darker_of(b, (5 * 16, 19 * 16, 13 * 16, 23 * 16))
        a = b.copy()
        for x, y in ps:
            place(a, new, x, y - 2, plain)
            foot_shadow(a, x, y - 2, cbase)
        rooms.append((name, b, a))
    crop = (15 * 16, 5 * 16, 32 * 16, 28 * 16)
    rows = [('The pillar: the same slab and letters, only the perspective changed', [
        ('Before', on_bg(old.img(), bg)), ('After', on_bg(new.img(), bg))]),
        ('The Delta: the shore pair and the island\'s four', [('Before', before.crop(crop)), ('After', after.crop(crop))])]
    for name, b, a in rooms:
        c = (2 * 16, 1 * 16, b.width - 2 * 16, b.height - 2 * 16)
        rows.append((name, [('Before', b.crop(c)), ('After', a.crop(c))]))
    pieces = board('Tanoby Delta: the old pillar, perspective fixed', 'Built as a solid with its corners cut: the top face shows, with a lit front edge, and a narrow lit side on the left and a dark one on the right.\n'
                   'The front is the old one, row for row. Outline grey along the top and left, navy on the right and the foot.\n'
                   'The shadow runs along the foot and up the right side, as under Emerald\'s town buildings, inside the pillar\'s own cells. '
                   'Same cells, collision and letters. %d tiles (the old one used %d). Colours outside its palette: %d.' % (
                       tiles_used([new]), tiles_used([old]), check([new])), rows[:1], 8)
    maps = board('Tanoby Delta: the old pillar, perspective fixed, in the maps', 'Before and after. The chambers draw the same pillar.',
                 rows[1:], 2)
    pieces.save(os.path.join(OUT, 'tanoby_pillar_fix.png'))
    maps.save(os.path.join(OUT, 'tanoby_pillar_fix_maps.png'))
    print(pieces.size, maps.size)


if __name__ == '__main__' and '--fix' in sys.argv:
    pillar_fix_sheet()


# ------------------------------------------------------------------ the owner's pick (18 Dec): the fixed old pillar, and the rest kept
def lifted(art, dx=-1, dy=-2):
    """moved up and left, so a building-style shadow fits inside the piece's own cells"""
    b = Art(art.w, art.h)
    for y in range(art.h):
        for x in range(art.w):
            if art.px[y][x] and 0 <= x + dx < art.w and 0 <= y + dy < art.h:
                b.px[y + dy][x + dx] = art.px[y][x]
    return b


def art_shadow(im, cx, cy, art, darker):
    """Emerald's town-building shadow for any piece: two rows under its foot and two columns down its right side, starting a
    little below its top at 45 degrees, one step darker in the ground's own colours, never under the piece itself"""
    px = im.load()
    for x, y in shadow_mask(art):
        X, Y = cx * 16 + x, cy * 16 + y
        px[X, Y] = darker.get(px[X, Y], px[X, Y])


def shadow_mask(art):
    """where art_shadow() shades, in the piece's own 16 x 48"""
    full = {(x, y) for y in range(art.h) for x in range(art.w) if art.px[y][x]}
    top = min(y for _, y in full)
    sh = set()
    for x in {x for x, _ in full}:
        b = max(y for X, y in full if X == x)
        sh |= {(x + i, b + j) for i in (0, 1) for j in (1, 2)}
    for y in range(top + 3, art.h):
        row = [x for x, Y in full if Y == y]
        if row:
            r = max(row)
            sh |= {(r + i, y + i - 1) for i in (1, 2)} | {(r + 1, y), (r + 2, y)}
    return {(x, y) for x, y in sh - full if 0 <= x < 16 and 0 <= y < 48}


def put_piece(im, art, cx, cy_top, under, darker):
    im.paste(under, (cx * 16, cy_top * 16))
    art_shadow(im, cx, cy_top, art, darker)
    t = art.img()
    im.paste(t, (cx * 16, cy_top * 16), t)


def combined_sheets():
    pd = pair('tanoby_delta', True)
    pil = fixed_pillar(old_pillar(pd))
    stones = {k: lifted(stone(k)) for k in ('time', 'space', 'void')}
    p = pair('tanoby_chamber')
    plain = Image.new('RGB', (16, 48))
    for k in range(3):
        put_meta(plain, p, 0x333, 0, k)
    mids = cells('TanobyDelta_Middle_Layout')
    before_m = draw(p, mids)
    base = darker_of(before_m, (5 * 16, 19 * 16, 18 * 16, 27 * 16))
    m = before_m.copy()
    for (x, y), k in (((6, 6), 'time'), ((16, 6), 'space'), ((11, 10), 'void')):
        put_piece(m, stones[k], x, y - 2, plain, base)
    for x, y in ((4, 20), (18, 20), (4, 25), (18, 25)):
        put_piece(m, pil, x, y - 2, plain, base)
    lintel_line(m, 11, 16, False)
    lintel_line(m, 11, 2, False)
    for c in ((11, 20), (15, 22), (15, 25), (11, 26), (7, 25), (7, 22)):
        floor_square(m, *c, base, {}, worn=(2, 5))
    bg = before_m.getpixel((8 * 16 + 8, 21 * 16 + 8))
    pieces = [('TIME', on_bg(stones['time'].img(), bg)), ('SPACE', on_bg(stones['space'].img(), bg)), ('VOID', on_bg(stones['void'].img(), bg)),
              ('pillar', on_bg(pil.img(), bg))]
    pieces = [(n, i.resize((i.width * 3, i.height * 3), Image.NEAREST)) for n, i in pieces]          # 6x on the sheet
    mid = board('Tanoby Delta, middle chamber: the fixed pillar, the three stones, the line over the doors, the six squares',
                'TIME, SPACE and VOID stand where the old pillars were, on the same cells, and are read the same way. Every shadow runs along '
                'the foot and up the right side, inside the piece\'s own cells.', [
                    ('The pieces', pieces), ('The room', [('Before', before_m), ('After', m)])], 2)
    sides = cells('TanobyDelta_Chamber_Layout')
    before_s = draw(p, sides)
    GEM_R, GEM_B, PIT, ROUGH = (0x326, 0x327, 0x348, 0x349), (0x31E, 0x31F, 0x34A, 0x34B), 0x2FE, 0x31B
    looks = {
        'TIME': [((x, y), ROUGH) for x, y in ((9, 4), (12, 5), (13, 7), (12, 9), (6, 9), (5, 7), (6, 5))],
        'SPACE': [((x, y), m_) for (x, y), m_ in zip(((5, 5), (13, 5), (6, 8), (12, 8), (11, 4)), GEM_B + (GEM_B[0],))],
        'VOID': [((x, y), PIT) for x, y in ((6, 5), (12, 5), (5, 7), (13, 7), (7, 9), (11, 9))],
        'HEART': [((x, y), m_) for (x, y), m_ in zip(((5, 5), (13, 5), (6, 8), (12, 8), (7, 4)), GEM_R + (GEM_R[0],))],
    }
    crop = (3 * 16, 2 * 16, 16 * 16, 24 * 16)
    r = [('Before (all four)', before_s.crop(crop))]
    for name, marks in looks.items():
        im = before_s.copy()
        for y in range(3, 11):
            for x in range(4, 15):
                if sides[y][x] == ROUGH:
                    put_meta(im, p, 0x333, x, y)
        for (x, y), m_ in marks:
            put_meta(im, p, m_, x, y)
        for x, y in ((4, 16), (14, 16), (4, 20), (14, 20)):
            put_piece(im, pil, x, y - 2, plain, base)
        lintel_line(im, 9, 12, False)
        r.append((name, im.crop(crop)))
    four = board('Tanoby Delta: four side chambers, four rooms', 'Same shape, door, Unown, item and ways out. TIME: worn floor in a ring. '
                 'SPACE: blue crystals. VOID: pits. HEART: red crystals. All from pieces the tileset already has.\n'
                 'The fixed pillar and the line over the door in each.', [('', r)], 2)
    mid.save(os.path.join(OUT, 'tanoby_final_middle.png'))
    four.save(os.path.join(OUT, 'tanoby_final_side_rooms.png'))
    print(mid.size, four.size, 'stones tiles', tiles_used(list(stones.values())), 'off', check(list(stones.values()) + [pil]))


if __name__ == '__main__' and '--final' in sys.argv:
    combined_sheets()
