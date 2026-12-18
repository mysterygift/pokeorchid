"""Installs Tanoby Delta's approved perspective pass (18 Dec 2026), drawn by tanoby_depth.py:

- the old pillar with its perspective fixed, and a building-style shadow (along the foot and up the right side, inside its
  own cells): in gTileset_TanobyDelta, a new top (0x20F) over 0x20D-0x20E redrawn in place; 0x20C keeps its old look, as
  Sevii's Tanoby Ruins uses it to shut its chamber doors. In gTileset_TanobyChamber, 0x39F-0x3A1 redrawn in place
- the three stones in the middle chamber (TIME, SPACE, VOID), new metatiles on the old pillars' cells
- the line cut over the doors (the lintel, shut or open), redrawn in place
- the six worn squares round the Unown's ring, a new floor metatile
- four side chambers: TIME keeps LAYOUT_TANOBY_DELTA_CHAMBER with its worn floor turned into a ring (the same number of cells,
  as that's where wild Pokemon are found); SPACE, VOID and HEART get layouts of their own with crystals or pits on the plain floor

Metatiles are redrawn by their ids, so maps that place them change with them. Collision, elevation and behaviours stay as
they were. New 8 x 8 tiles go after the last one, then into slots no metatile uses.

usage: .venv/bin/python -B dev_scripts/tiksi/tanoby_install.py [--write]
"""
import json
import os
import shutil
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import tanoby_depth as T                                                       # noqa: E402

ROOT = T.ROOT
TS = os.path.join(ROOT, 'data/tilesets/secondary')


class Set:
    """a secondary tileset's tiles (palette indices), metatiles and attributes, edited in memory"""

    def __init__(s, name, primary):
        s.name, s.dir = name, os.path.join(TS, name)
        s.img = Image.open(os.path.join(s.dir, 'tiles.png'))
        assert s.img.mode == 'P'
        w, h = s.img.size
        px = s.img.load()
        s.tiles = [tuple(tuple(px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)) for y in range(8))
                   for ty in range(h // 8) for tx in range(w // 8)]
        raw = open(os.path.join(s.dir, 'metatiles.bin'), 'rb').read()
        s.metas = [list(struct.unpack_from('<8H', raw, i)) for i in range(0, len(raw), 16)]
        araw = open(os.path.join(s.dir, 'metatile_attributes.bin'), 'rb').read()
        s.attrs = list(struct.unpack('<%dH' % (len(araw) // 2), araw))
        assert len(s.attrs) == len(s.metas)
        s.prim = T.tsio.Tileset('primary/' + primary)
        used = {(e & 1023) - 512 for m in s.metas for e in m if e & 1023 >= 512}
        s.spare = [i for i in range(len(s.tiles)) if i not in used and any(any(r) for r in s.tiles[i])] + \
                  [i for i in range(len(s.tiles)) if i not in used and not any(any(r) for r in s.tiles[i]) and i]
        s.added = 0

    def tile(s, n):
        return s.prim.tiles[n] if n < 512 else s.tiles[n - 512]

    def quad(s, e):
        """an entry as 8 x 8 palette indices, flips applied"""
        t = s.tile(e & 1023)
        rows = [list(r[::-1]) if e & 1024 else list(r) for r in t]
        return rows[::-1] if e & 2048 else rows

    def find_or_add(s, q):
        """the entry for this 8 x 8 (flips allowed), adding the tile if it isn't there"""
        q = tuple(tuple(r) for r in q)
        if not any(any(r) for r in q):
            return 0
        for flip, f in ((0, q), (1024, tuple(r[::-1] for r in q)), (2048, q[::-1]), (3072, tuple(r[::-1] for r in q[::-1]))):
            for i, t in enumerate(s.tiles):
                if t == f:
                    return (512 + i) | flip
        if len(s.tiles) < 512:
            s.tiles.append(q)
            i = len(s.tiles) - 1
        else:
            i = s.spare.pop(0)
            s.tiles[i] = q
        s.added += 1
        return 512 + i

    def save(s):
        n = len(s.tiles)
        w = 128
        h = (n + 15) // 16 * 8
        im = Image.new('P', (w, h))
        im.putpalette(s.img.getpalette())
        px = im.load()
        for i, t in enumerate(s.tiles):
            for y in range(8):
                for x in range(8):
                    px[(i % 16) * 8 + x, (i // 16) * 8 + y] = t[y][x]
        im.save(os.path.join(s.dir, 'tiles.png'), bits=4)
        open(os.path.join(s.dir, 'metatiles.bin'), 'wb').write(b''.join(struct.pack('<8H', *m) for m in s.metas))
        open(os.path.join(s.dir, 'metatile_attributes.bin'), 'wb').write(struct.pack('<%dH' % len(s.attrs), *s.attrs))


def index_of(pal, c):
    c = {(32, 32, 48): T.B5, (41, 49, 90): T.B5}.get(c, c)                     # the void stone's two darkest: navy in this palette
    return pal.index(c, 1)


def piece(s, ids, art, pal_no, pal, under, darker, shadow=True):
    """art (16 x 48) over three metatiles: the art in the top layer, the ground below in the bottom layer with the shadow cut in.
    ids: the three metatile ids, top to bottom (redrawn, or new if they're past the end). under: the plain ground metatile"""
    mask = T.shadow_mask(art) if shadow else set()
    ground = s.metas[under - 512][:4]
    for k, m in enumerate(ids):
        bottom, top = [], []
        for i in range(4):
            qx, qy = (i & 1) * 8, k * 16 + (i >> 1) * 8
            g = s.quad(ground[i])
            pg = ground[i] >> 12
            for y in range(8):
                for x in range(8):
                    if (qx + x, qy + y) in mask:
                        g[y][x] = darker.get(g[y][x], g[y][x])
            bottom.append(s.find_or_add(g) | pg << 12)
            q = [[index_of(pal, art.px[qy + y][qx + x]) if art.px[qy + y][qx + x] else 0 for x in range(8)] for y in range(8)]
            e = s.find_or_add(q)
            top.append(e | pal_no << 12 if e else 0)
        meta = bottom + top
        if m - 512 < len(s.metas):
            s.metas[m - 512] = meta
        else:
            assert m - 512 == len(s.metas)
            s.metas.append(meta)
            s.attrs.append(s.attrs[ids[k] - 512] if False else 0)
    return ids


def lintel(s, m, x0, pal):
    """cut a third of the line (x0 .. x0 + 15 of the 48 px line) into the top half of a lintel metatile's top layer"""
    a = T.Art(48, 16)
    T.lintel_marks(a, False)
    e = s.metas[m - 512]
    for i in (0, 1):
        q = s.quad(e[4 + i]) if e[4 + i] & 1023 else [[0] * 8 for _ in range(8)]
        for y in range(8):
            for x in range(8):
                c = a.px[y][x0 + i * 8 + x]
                if c:
                    q[y][x] = index_of(pal, c)
        n = s.find_or_add(q)
        e[4 + i] = n | 12 << 12 if n else 0


# ------------------------------------------------------------------ maps
LAYOUTS = os.path.join(ROOT, 'data/layouts/layouts.json')


def read_map(name):
    l = [l for l in json.load(open(LAYOUTS))['layouts'] if l and l.get('name') == name][0]
    raw = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read()
    v = list(struct.unpack('<%dH' % (l['width'] * l['height']), raw))
    return l, [v[y * l['width']:(y + 1) * l['width']] for y in range(l['height'])]


def setm(rows, x, y, m, collision=None):
    v = rows[y][x]
    c = v >> 10 & 3 if collision is None else collision
    rows[y][x] = m | c << 10 | (v & 0xF000)


def write_rows(l, rows):
    open(os.path.join(ROOT, l['blockdata_filepath']), 'wb').write(struct.pack('<%dH' % sum(len(r) for r in rows), *[c for r in rows for c in r]))


FLOOR, ROUGH = 0x333, 0x31B
GEM_R, GEM_B = (0x326, 0x327, 0x348, 0x349), (0x31E, 0x31F, 0x34A, 0x34B)
SIDE_LOOKS = {                       # on the plain floor round each room's patch of worn floor, which stays where it is
    'Space': [((5, 5), GEM_B[0]), ((13, 5), GEM_B[1]), ((6, 8), GEM_B[2]), ((12, 8), GEM_B[3]), ((12, 4), GEM_B[0])],
    'Void': [((5, 5), 'pit'), ((13, 5), 'pit'), ((5, 7), 'pit'), ((13, 7), 'pit'), ((6, 9), 'pit'), ((12, 9), 'pit')],
    'Heart': [((5, 5), GEM_R[0]), ((13, 5), GEM_R[1]), ((6, 8), GEM_R[2]), ((12, 8), GEM_R[3]), ((6, 4), GEM_R[0])],
}
RING_OUT = [(8, 6), (9, 6), (10, 6), (8, 7), (9, 7), (10, 7)]                  # TIME: the middle of the patch is cleared ...
RING_IN = [(5, 6), (5, 7), (13, 6), (13, 7), (6, 4), (12, 4)]                  # ... and as many cells go round its edge


def main(write):
    pd_ = T.pair('tanoby_delta', True)
    pil = T.fixed_pillar(T.old_pillar(pd_))
    stones = {k: T.lifted(T.stone(k)) for k in ('time', 'space', 'void')}

    # outside: palette 6 over General's sand (palette 5); one step darker in palette 5's sand ramp
    d = Set('tanoby_delta', 'general')
    pal6 = T.tsio.load_pal(os.path.join(TS, 'tanoby_delta_tiksi/palettes/06.pal'))
    # the top is a new metatile: Sevii's Tanoby Ruins sets 0x20C in its seven chamber doorways as the stone that shuts them,
    # so 0x20C keeps its old look. The middle and foot, placed only in the Delta, are redrawn where they are
    TOP = 512 + len(d.metas)
    piece(d, (TOP, 0x20D, 0x20E), pil, 6, pal6, 0x20C, {11: 12, 12: 13, 13: 14})

    # inside: palette 12 over the chamber floor (palette 7, chamber.STONE: 1 lightest .. 7)
    c = Set('tanoby_chamber', 'general')
    pal12 = T.tsio.load_pal(os.path.join(TS, 'tanoby_chamber/palettes/12.pal'))
    dark7 = {1: 2, 2: 3, 3: 4, 4: 5, 5: 6, 6: 7}
    floor_bottom = list(c.metas[FLOOR - 512])
    c.metas[0x39F - 512][:4] = floor_bottom                                    # the pillar's own ground, before redrawing
    piece(c, (0x39F, 0x3A0, 0x3A1), pil, 12, pal12, FLOOR, dark7)
    n = len(c.metas) + 512
    ST = {}
    for k in ('time', 'space', 'void'):
        ST[k] = piece(c, (n, n + 1, n + 2), stones[k], 12, pal12, FLOOR, dark7)
        c.attrs[n - 512], c.attrs[n + 1 - 512], c.attrs[n + 2 - 512] = c.attrs[0x39F - 512], c.attrs[0x3A0 - 512], c.attrs[0x3A1 - 512]
        n += 3
    for m in (0x3A2, 0x3A8, 0x3A3, 0x3A4):                                     # lintel west, shut and open middles, east
        lintel(c, m, {0x3A2: 0, 0x3A8: 16, 0x3A3: 16, 0x3A4: 32}[m], pal12)
    SQUARE = n
    g = [c.quad(e) for e in floor_bottom]
    sq = [[0] * 16 for _ in range(16)]
    for i in range(4):
        for y in range(8):
            for x in range(8):
                sq[(i >> 1) * 8 + y][(i & 1) * 8 + x] = g[i][y][x]
    for i in range(12):
        for (x, y, dk) in ((2 + i, 2, 1), (2, 2 + i, 1), (2 + i, 13, 0), (13, 2 + i, 0)):
            if (i * 7 + 3) % 9 in (2, 5):
                continue
            sq[y][x] = 5 if dk else 2                                           # chamber.STONE 5 in the cut, 2 on the lit lip
    meta = []
    for i in range(4):
        q = [[sq[(i >> 1) * 8 + y][(i & 1) * 8 + x] for x in range(8)] for y in range(8)]
        meta.append(c.find_or_add(q) | floor_bottom[i] & 0xF000)
    c.metas.append(meta + [0, 0, 0, 0])
    c.attrs.append(c.attrs[FLOOR - 512])
    PIT = SQUARE + 1
    c.metas.append(list(c.metas[0x2FE - 512]))                                  # the dark pit, without the doorway it was drawn as
    c.attrs.append(0)
    print('gTileset_TanobyDelta: %d tiles added, %d in all' % (d.added, len(d.tiles)))
    print('gTileset_TanobyChamber: %d tiles added, %d in all, %d metatiles' % (c.added, len(c.tiles), len(c.metas)))

    # the maps
    ld, delta = read_map('TanobyDelta_Layout')
    tops = 0
    for y, r in enumerate(delta):
        for x, v in enumerate(r):
            if v & 1023 == 0x20C:
                assert delta[y + 1][x] & 1023 == 0x20D
                setm(delta, x, y, TOP)
                tops += 1
    assert tops == 6, tops
    lm, mid = read_map('TanobyDelta_Middle_Layout')
    for (x, y), k in (((6, 6), 'time'), ((16, 6), 'space'), ((11, 10), 'void')):
        for j in range(3):
            assert mid[y - 2 + j][x] & 1023 == 0x39F + j
            setm(mid, x, y - 2 + j, ST[k][j])
    for x, y in ((11, 20), (15, 22), (15, 25), (11, 26), (7, 25), (7, 22)):
        assert mid[y][x] & 1023 == FLOOR
        setm(mid, x, y, SQUARE)
    lc, side = read_map('TanobyDelta_Chamber_Layout')
    looks = {}
    for name, marks in SIDE_LOOKS.items():
        rows = [r[:] for r in side]
        for (x, y), m in marks:
            assert rows[y][x] & 1023 == FLOOR, (name, x, y)
            setm(rows, x, y, PIT if m == 'pit' else m, 1)
        looks[name] = rows
    for x, y in RING_OUT:
        assert side[y][x] & 1023 == ROUGH
        setm(side, x, y, FLOOR)
    for x, y in RING_IN:
        assert side[y][x] & 1023 == FLOOR
        setm(side, x, y, ROUGH)
    if not write:
        return d, c, mid, side, looks
    d.save()
    write_rows(ld, delta)
    c.save()
    write_rows(lm, mid)
    write_rows(lc, side)
    data = json.load(open(LAYOUTS))
    for name, rows in looks.items():
        lname = 'TanobyDelta_%sChamber' % name
        folder = os.path.join(ROOT, 'data/layouts', lname)
        os.makedirs(folder, exist_ok=True)
        shutil.copy(os.path.join(ROOT, lc['border_filepath']), os.path.join(folder, 'border.bin'))
        entry = dict(lc, id='LAYOUT_TANOBY_DELTA_%s_CHAMBER' % name.upper(), name=lname + '_Layout',
                     border_filepath='data/layouts/%s/border.bin' % lname, blockdata_filepath='data/layouts/%s/map.bin' % lname)
        if not any(l and l.get('id') == entry['id'] for l in data['layouts']):
            i = next(k for k, l in enumerate(data['layouts']) if l and l.get('id') == lc['id'])
            data['layouts'].insert(i + 1, entry)
        write_rows(entry, rows)
        mp = os.path.join(ROOT, 'data/maps/TanobyDelta_%sChamber/map.json' % name)
        t = open(mp).read()
        assert '"layout": "%s"' % lc['id'] in t
        open(mp, 'w').write(t.replace('"layout": "%s"' % lc['id'], '"layout": "%s"' % entry['id']))
    txt = json.dumps(data, indent=2) + '\n'
    open(LAYOUTS, 'w').write(txt)
    print('written')


if __name__ == '__main__':
    main('--write' in sys.argv)
