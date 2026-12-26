"""Export the new intro (direction B, mocked in mock.py, bow.py and arrive.py, approved 2026-12-26) to game assets.

Writes graphics/orchid_intro/ and src/data/orchid_intro_layout.h:
  palm.png              Palm's picture for the call's portrait disc (cut round at runtime): the owner's art, edited in place, not written here
  ticket.png/.bin/.pal  BG1: the Seagallop boarding pass with an empty photo slot and a blank passenger line
  photo_m.png/.pal      the two ID prints (44x52 at x 0) and the slot photos (34x42 at x 48), blitted into BG0
  photo_f.png/.pal        windows, one palette row each
  gold_frame.png/.pal   OBJ 64x64: the gold frame round the chosen print
  sky.png/.bin/.pal     bow scene BG1: sky and clouds (scrolls with the bob)
  bow.png/.bin/.pal     bow scene BG0: the Seagallop's foredeck, seen from its cabin roof
  sea.png/.pal          bow scene BG2: a 128x128 seamless sea texture for the affine (mode 7) plane, 8bpp
  island.png/.pal       OBJ 128x64 x ISLE_FRAMES: the title screen's island at growing sizes
  foam_*.png/.pal       OBJ: the whitewater beside and between the bow's prongs, FOAM_FRAMES a bob

usage: .venv/bin/python -B dev_scripts/new_intro/export.py"""
import math
import os
import struct
import sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import kit_intro as KI  # noqa: E402
import mock as M  # noqa: E402
import bow as B  # noqa: E402

OUT = os.path.join(ROOT, 'graphics', 'orchid_intro')
HDR = os.path.join(ROOT, 'src', 'data', 'orchid_intro_layout.h')
W, H = 240, 160
defs = []


def define(name, value, note=''):
    defs.append('#define %-28s %s%s' % (name, value, ('   // ' + note) if note else ''))


# ------------------------------------------------------------------ helpers
def rgb5(c):
    return tuple((v >> 3) << 3 for v in c[:3])


def write_pal(path, cols, n=16):
    cols = [tuple(c[:3]) for c in cols] + [(0, 0, 0)] * (n - len(cols))
    with open(path, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n%d\n' % n)
        for c in cols:
            f.write('%d %d %d\n' % c)


def save_p(rows, w, h, pal, path):
    """rows: index grid; pal: list of rgb (index 0 = transparent)."""
    im = Image.new('P', (w, h), 0)
    flat = []
    for c in pal + [(0, 0, 0)] * (256 - len(pal)):
        flat += list(c[:3])
    im.putpalette(flat)
    px = im.load()
    for y in range(h):
        for x in range(w):
            px[x, y] = rows[y][x]
    im.save(path)


def index_image(im, pal, key_alpha=True):
    """RGBA -> index rows against pal (index 0 = transparent); every opaque colour must be in pal exactly."""
    px = im.load()
    look = {tuple(c[:3]): i for i, c in enumerate(pal) if i}
    rows = []
    for y in range(im.height):
        row = []
        for x in range(im.width):
            p = px[x, y]
            if key_alpha and p[3] < 128:
                row.append(0)
            else:
                row.append(look[tuple(p[:3])])
        rows.append(row)
    return rows


def snap(im, pal):
    """Every opaque pixel to its nearest colour in pal[1:]."""
    out = im.copy()
    px = out.load()
    for y in range(out.height):
        for x in range(out.width):
            p = px[x, y]
            if p[3] < 128:
                px[x, y] = (0, 0, 0, 0)
                continue
            c = min(pal[1:], key=lambda q: (q[0] - p[0]) ** 2 + (q[1] - p[1]) ** 2 + (q[2] - p[2]) ** 2)
            px[x, y] = tuple(c[:3]) + (255,)
    return out


def quantise(im, n):
    """The n colours that keep an image closest: merge the nearest pair of used colours (weighted) until n remain."""
    from collections import Counter
    px = im.load()
    cnt = Counter(px[x, y][:3] for y in range(im.height) for x in range(im.width) if px[x, y][3] >= 128)
    cols = dict(cnt)
    while len(cols) > n:
        ks = list(cols)
        best = None
        for i in range(len(ks)):
            for j in range(i + 1, len(ks)):
                a, b = ks[i], ks[j]
                d = sum((a[k] - b[k]) ** 2 for k in range(3)) * min(cols[a], cols[b])
                if best is None or d < best[0]:
                    best = (d, a, b)
        _, a, b = best
        keep, drop = (a, b) if cols[a] >= cols[b] else (b, a)
        cols[keep] += cols.pop(drop)
    return [(0, 0, 0)] + sorted(cols, key=lambda c: sum(c))


def tiles_of(rows, w, h, base=None, flips=True):
    """8x8 tiles, deduped with flips. Returns (tiles, cells) with cells (index, hflip, vflip) row-major."""
    tiles = [tuple([0] * 64)] if base is None else list(base)
    look = {}
    for i, t in enumerate(tiles):
        look.setdefault(t, (i, 0, 0))
    cells = []
    for ty in range(h // 8):
        for tx in range(w // 8):
            t = tuple(rows[ty * 8 + y][tx * 8 + x] for y in range(8) for x in range(8))
            hit = look.get(t)
            if hit is None and flips:
                for hf, vf in ((1, 0), (0, 1), (1, 1)):
                    f = tuple(t[(7 - y if vf else y) * 8 + (7 - x if hf else x)] for y in range(8) for x in range(8))
                    if f in look and look[f][1:] == (0, 0):
                        hit = (look[f][0], hf, vf)
                        break
            if hit is None:
                tiles.append(t)
                hit = (len(tiles) - 1, 0, 0)
                look[t] = hit
            cells.append(hit)
    return tiles, cells


def save_tiles(tiles, pal, path, per_row=16):
    rows_n = (len(tiles) + per_row - 1) // per_row
    rows = [[0] * (per_row * 8) for _ in range(rows_n * 8)]
    for i, t in enumerate(tiles):
        ox, oy = (i % per_row) * 8, (i // per_row) * 8
        for j, c in enumerate(t):
            rows[oy + j // 8][ox + j % 8] = c
    save_p(rows, per_row * 8, rows_n * 8, pal, path)


def write_map(path, cells, cols, pal_num, width=32, height=32):
    out = bytearray()
    for cy in range(height):
        for cx in range(width):
            if cx < cols and cy * cols + cx < len(cells) and cy < len(cells) // cols:
                i, hf, vf = cells[cy * cols + cx]
                out += struct.pack('<H', i | (hf << 10) | (vf << 11) | (pal_num << 12) if i else 0)
            else:
                out += struct.pack('<H', 0)
    open(path, 'wb').write(out)


def rgba_to_rows(im, pal):
    return index_image(snap(im, pal), pal)


# ------------------------------------------------------------------ the call
TICKET_PAL = [(0, 0, 0), (248, 240, 224), (224, 208, 184), (176, 160, 136), (248, 248, 248), (208, 64, 72),
              (144, 32, 48), (240, 128, 120), (40, 40, 64), (48, 64, 120), (120, 112, 104), (120, 160, 192),
              (168, 208, 232), (156, 164, 189), (98, 98, 123), (246, 213, 24)]


def export_ticket():
    im = Image.new('RGBA', (W, H), (0, 0, 0, 0))
    M.ticket(im)
    rows = rgba_to_rows(im, TICKET_PAL)
    tiles, cells = tiles_of(rows, W, H)
    assert len(tiles) <= 512, len(tiles)
    save_tiles(tiles, TICKET_PAL, os.path.join(OUT, 'ticket.png'))
    write_map(os.path.join(OUT, 'ticket.bin'), cells, 30, 3)
    write_pal(os.path.join(OUT, 'ticket.pal'), TICKET_PAL)
    define('TICKET_PAL_ROW', 3)
    define('TICKET_IDX_PAPER', TICKET_PAL.index((248, 240, 224)))
    define('TICKET_IDX_VALUE', TICKET_PAL.index((48, 64, 120)))
    define('TICKET_IDX_VALUE_SH', TICKET_PAL.index((224, 208, 184)))
    fx, fy = M.TX0 + 6, M.TY0 + 18
    define('TICKET_SLOT_X', fx + 2, 'the photo slot inside its border (34x42)')
    define('TICKET_SLOT_Y', fy + 2)
    define('TICKET_NAME_X', M.TX0 + 52, 'the passenger value, as mock.ticket prints it')
    define('TICKET_NAME_Y', M.TY0 + 42 + 11)
    define('TICKET_NAME_W', (M.TX0 + 106 - 6) - (M.TX0 + 52), 'its column')
    return len(tiles)


def export_photos():
    for g, tag in ((0, 'm'), (1, 'f')):
        pr = M.id_photo(g)                                        # 44x52
        slot = Image.new('RGBA', (34, 42), M.PHOTO_BG)
        slot.alpha_composite(KI.player(g).crop((13, 0, 47, 42)))
        sheet = Image.new('RGBA', (88, 56), (0, 0, 0, 0))
        sheet.paste(pr, (0, 0))
        sheet.paste(slot, (48, 0))
        pal = quantise(sheet, 15)
        rows = rgba_to_rows(sheet, pal)
        save_p(rows, 88, 56, pal, os.path.join(OUT, 'photo_%s.png' % tag))
        write_pal(os.path.join(OUT, 'photo_%s.pal' % tag), pal)
    define('PHOTO_SHEET_W', 88)
    define('PHOTO_PRINT_W', 44)
    define('PHOTO_PRINT_H', 52)
    define('PHOTO_SLOT_SRC_X', 48)
    define('PHOTO_SLOT_W', 34)
    define('PHOTO_SLOT_H', 42)
    define('PHOTO_PRINT_Y', 34, 'mock B7: prints at x 64 and 132, y 34')
    define('PHOTO_PRINT_X0', 64)
    define('PHOTO_PRINT_X1', 132)
    # the gold frame, 4 px outside the print
    gold = [(0, 0, 0), (216, 128, 32), (248, 208, 88)]
    rows = [[0] * 64 for _ in range(64)]
    w, h = 44, 52
    for t, c in ((0, 1), (1, 2), (2, 2), (3, 1)):
        for xx in range(-4 + t, w + 4 - t):
            rows[-4 + t + 4][xx + 4] = rows[h + 3 - t + 4][xx + 4] = c
        for yy in range(-4 + t, h + 4 - t):
            rows[yy + 4][-4 + t + 4] = rows[yy + 4][w + 3 - t + 4] = c
    save_p(rows, 64, 64, gold, os.path.join(OUT, 'gold_frame.png'))
    write_pal(os.path.join(OUT, 'gold_frame.pal'), gold)


# ------------------------------------------------------------------ the bow
def hexpal(d, keys):
    return [tuple(int(d[k][i:i + 2], 16) for i in (0, 2, 4)) for k in keys]


def export_sky():
    a = B.back(0, 74)
    im = a.image().convert('RGBA')
    sky_c = tuple(int(B.BACK['sky'][i:i + 2], 16) for i in (0, 2, 4))
    sk2 = tuple(int(B.BACK['sk2'][i:i + 2], 16) for i in (0, 2, 4))
    big = Image.new('RGBA', (256, 256), sk2 + (255,))
    big.paste(im.crop((0, 0, W, B.HZ)), (0, 0))
    big.paste(im.crop((W - 16, 0, W, B.HZ)), (W, 0))             # the BG is 256 wide
    for y in range(248, 256):                                     # wraps above row 0 when the bob lifts the horizon
        for x in range(256):
            big.putpixel((x, y), sky_c + (255,))
    pal = quantise(big, 15)
    rows = rgba_to_rows(big, pal)
    tiles, cells = tiles_of(rows, 256, 256)
    save_tiles(tiles, pal, os.path.join(OUT, 'sky.png'))
    write_map(os.path.join(OUT, 'sky.bin'), cells, 32, 1)
    write_pal(os.path.join(OUT, 'sky.pal'), pal)
    define('SKY_PAL_ROW', 1)
    return len(tiles)


FRONT_KEY = (255, 0, 255)


def front_rgba(**kw):
    im = B.front(**kw).image().convert('RGBA')
    px = im.load()
    for y in range(H):
        for x in range(W):
            if px[x, y][:3] == FRONT_KEY:
                px[x, y] = (0, 0, 0, 0)
    return im


def export_bow():
    im = front_rgba(foam=False)
    pal = [(0, 0, 0)] + sorted({p[:3] for p in im.getdata() if p[3]}, key=sum)
    assert len(pal) <= 16, len(pal)
    rows = index_image(im, pal)
    tiles, cells = tiles_of(rows, W, H)
    save_tiles(tiles, pal, os.path.join(OUT, 'bow.png'))
    write_map(os.path.join(OUT, 'bow.bin'), cells, 30, 0)
    write_pal(os.path.join(OUT, 'bow.pal'), pal)
    define('BOW_PAL_ROW', 0)
    return im, len(tiles)


def periodic_noise(x, y, px_, py_, seed):
    """Value noise on a px_ x py_ lattice that wraps, smoothstep-blended."""
    import random
    r = random.Random(seed)
    if not hasattr(periodic_noise, 'cache'):
        periodic_noise.cache = {}
    key = (px_, py_, seed)
    if key not in periodic_noise.cache:
        periodic_noise.cache[key] = [[r.random() for _ in range(px_)] for _ in range(py_)]
    g = periodic_noise.cache[key]
    x0, y0 = int(math.floor(x)), int(math.floor(y))
    fx, fy = x - x0, y - y0
    sx, sy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
    v = lambda i, j: g[j % py_][i % px_]  # noqa: E731
    a = v(x0, y0) + (v(x0 + 1, y0) - v(x0, y0)) * sx
    b = v(x0, y0 + 1) + (v(x0 + 1, y0 + 1) - v(x0, y0 + 1)) * sx
    return a + (b - a) * sy


SEA_TEX = 128                     # texels a side
SEA_UNITS = 16.0                  # world units the texture covers (8 texels a unit)


def export_sea():
    keys = ['se0', 'se1', 'se2', 'se3']
    cols = hexpal(B.BACK, keys)
    rows = []
    for ty in range(SEA_TEX):
        row = []
        for tx in range(SEA_TEX):
            x = tx / SEA_TEX * SEA_UNITS
            z = ty / SEA_TEX * SEA_UNITS
            # the mock's sea: noise(x / 3, z / 1.1) -> a lattice of 16/3.2 = 5 cells across and 16/1.14 = 14 down
            u = .55 * periodic_noise(x / 3.2, z / 1.143, 5, 14, 7) + .45 * periodic_noise(x / 1.6, z / .571, 10, 28, 8)
            if u > .70 and (tx % 3):
                c = 3
            else:
                c = 2 if u > .52 else 1 if u > .36 else 0
            row.append(0xF1 + c)
        rows.append(row)
    # 8bpp tiles, no flips (affine BGs can't flip)
    tiles, cells = [], []
    look = {}
    for cy in range(SEA_TEX // 8):
        for cx in range(SEA_TEX // 8):
            t = tuple(rows[cy * 8 + y][cx * 8 + x] for y in range(8) for x in range(8))
            if t not in look:
                look[t] = len(tiles)
                tiles.append(t)
            cells.append(look[t])
    assert len(tiles) <= 256, len(tiles)
    im = Image.new('P', (128, ((len(tiles) + 15) // 16) * 8), 0)
    flat = [0] * 768
    for i, c in enumerate(cols):
        flat[(0xF1 + i) * 3:(0xF1 + i) * 3 + 3] = list(c)
    im.putpalette(flat)
    px = im.load()
    for i, t in enumerate(tiles):
        for j, c in enumerate(t):
            px[(i % 16) * 8 + j % 8, (i // 16) * 8 + j // 8] = c
    im.save(os.path.join(OUT, 'sea.png'))
    open(os.path.join(OUT, 'sea_map.bin'), 'wb').write(bytes(cells))
    write_pal(os.path.join(OUT, 'sea.pal'), [(0, 0, 0)] + cols)
    define('SEA_PAL_INDEX', '0xF1', 'the sea colours sit at BG palette 0xF1-0xF4 (8bpp)')
    define('SEA_TEX', SEA_TEX)
    define('SEA_TEXELS_PER_UNIT', int(SEA_TEX / SEA_UNITS))
    return len(tiles)


ISLE_FRAMES = 6


def export_island():
    big, _ = B.title_island()
    frames = []
    for i in range(ISLE_FRAMES):
        s = .30 + .20 * i / (ISLE_FRAMES - 1)
        im, foot = B.island_at(s)
        frames.append((im, foot))
    pal = [(0, 0, 0)] + sorted({p[:3] for im, _ in frames for p in im.getdata() if p[3]}, key=sum)
    assert len(pal) <= 16, len(pal)
    sheet = Image.new('RGBA', (128, 64 * ISLE_FRAMES), (0, 0, 0, 0))
    feet = []
    for i, (im, foot) in enumerate(frames):
        assert im.width <= 128 and im.height <= 64, im.size
        x = 64 - im.width // 2
        y = 64 - im.height                                        # bottom of the sprite = the island's sea line + its surf
        sheet.alpha_composite(im, (x, 64 * i + y))
        feet.append(64 - (im.height - foot))                      # rows from the sprite top to the horizon
    rows = index_image(sheet, pal)
    save_p(rows, 128, 64 * ISLE_FRAMES, pal, os.path.join(OUT, 'island.png'))
    write_pal(os.path.join(OUT, 'island.pal'), pal)
    define('ISLE_FRAMES', ISLE_FRAMES)
    define('ISLE_HORIZON_ROWS', '{ %s }' % ', '.join(str(f) for f in feet), 'per frame: sprite top to its waterline')
    define('ISLE_X', 128, "the island's centre, a little right of the bow")


FOAM_FRAMES = 8
FOAM_Y0 = 96                       # the foam band: two 64x64 sprites a side, x 0-127 and mirrored


def export_foam(deck):
    """The whitewater over one bob: the bow waves on the sea beside the prongs and the churn between them. Only the
    left half is kept; the game mirrors it (the bow is symmetric) and draws it under the deck (BG0), so the deck
    hides what it covers. One sheet per sprite column, FOAM_FRAMES frames each, streamed into OBJ VRAM a frame at a
    time."""
    frames = []
    for i in range(FOAM_FRAMES):
        ph = i / FOAM_FRAMES * 2 * math.pi
        bob = round(2.5 * math.sin(ph))
        dip = max(0.0, math.sin(ph))
        t = i * 6
        a = B.Art(dict(B.BACK, key='ff00ff'))
        for y in range(H):
            for x in range(W):
                a.set(x, y, 'key')
        c = B.persp.Cam(a, (0, B.CAM - B.SEA, 0), 0, 150, 120, B.HZ + bob)
        c.ground(0, lambda x, z, px, t=t, dip=dip: B.wake(x, z, t, dip) or None, 60)
        wim = a.image().convert('RGBA')
        f = front_rgba(t=t, dip=dip)
        g = front_rgba(t=t, dip=dip, foam=False)
        im = Image.new('RGBA', (128, 64), (0, 0, 0, 0))
        wp, fp, gp, op = wim.load(), f.load(), g.load(), im.load()
        for y in range(FOAM_Y0, H):
            for x in range(120):
                if fp[x, y] != gp[x, y]:
                    op[x, y - FOAM_Y0] = fp[x, y]                 # foam the front layer draws in the gap
                elif wp[x, y][:3] != (255, 0, 255):
                    op[x, y - FOAM_Y0] = wp[x, y]
        frames.append(im)
    pal = [(0, 0, 0)] + sorted({p[:3] for im in frames for p in im.getdata() if p[3]}, key=sum)
    assert len(pal) <= 16, pal
    for col in range(2):
        sheet = Image.new('RGBA', (64, 64 * FOAM_FRAMES), (0, 0, 0, 0))
        for i, im in enumerate(frames):
            sheet.paste(im.crop((64 * col, 0, 64 * col + 64, 64)), (0, 64 * i))
        save_p(index_image(sheet, pal), 64, 64 * FOAM_FRAMES, pal, os.path.join(OUT, 'foam_%d.png' % col))
    write_pal(os.path.join(OUT, 'foam.pal'), pal)
    define('FOAM_FRAMES', FOAM_FRAMES)
    define('FOAM_Y0', FOAM_Y0, 'two 64x64 sprites at x 0 and 64, mirrored at 176 and 112')
    return len(pal) - 1


def export_scene_consts():
    define('BOW_HZ', B.HZ, 'the horizon at rest')
    define('BOW_CAM_FX', round((B.CAM - B.SEA) * 150 * 256), 'eye height over the sea x focal length, 24.8')
    define('BOW_FOCAL', 150)
    define('BOW_SPEED', round(B.SPEED * SEA_TEX / SEA_UNITS * 256 / 6), 'texels a frame, 24.8 (mock: SPEED a 6-frame step)')


def main():
    os.makedirs(OUT, exist_ok=True)
    n = export_ticket()
    export_photos()
    s = export_sky()
    deck, b = export_bow()
    sea = export_sea()
    export_island()
    info = export_foam(deck)
    export_scene_consts()
    with open(HDR, 'w') as f:
        f.write('// Generated by dev_scripts/new_intro/export.py - do not edit.\n')
        f.write('\n'.join(defs) + '\n')
    print('ticket %d tiles, sky %d, bow %d, sea %d (8bpp); foam %d colours' % (n, s, b, sea, info))


if __name__ == '__main__':
    main()
