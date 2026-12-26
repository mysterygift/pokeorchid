"""Timah City's sandy path, where it meets North Tosa Reserve's top edge, drew as garbage from the Reserve: the Reserve draws Timah's
squares with its own tileset (gTileset_TosaReserve), which had other pieces under Lilycove's path numbers. (Found by dev-merger, 26 December 2026.)

The fix copies the path piece into both tilesets under numbers neither used: metatile 0x206, tiles 0x3D3-0x3D4, palette 8 colours 9, 10 and 15
(the path's pale sand, beige and mint, set in both palettes; the Reserve already had the mint at 15). Then the six path squares within sight of the
join, (20-21, 34-36), use 0x206. It draws exactly as Lilycove's 0x234 did.

    .venv/bin/python -B dev_scripts/timah_reserve_seam/install.py           check only
    .venv/bin/python -B dev_scripts/timah_reserve_seam/install.py --write   install (run once; it refuses if the slots are no longer free)
"""
import os, struct, sys
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
TS = {k: os.path.join(ROOT, 'data', 'tilesets', 'secondary', k) for k in ('lilycove', 'tosa_reserve')}
META, TILES, PAL = 0x206, (0x3D3, 0x3D4), 8
SRC_META = 0x234                                  # Lilycove's sandy path
REMAP = {2: 9, 3: 10, 13: 15}                     # Lilycove palette 9 -> palette 8 colours
COLOURS = {9: (222, 222, 180), 10: (189, 189, 156), 15: (115, 197, 164)}
CELLS = [(20, 34), (20, 35), (20, 36), (21, 34), (21, 35), (21, 36)]
TIMAH = os.path.join(ROOT, 'data', 'layouts', 'TimahCity', 'map.bin')
WRITE = '--write' in sys.argv


def ents(k):
    b = open(os.path.join(TS[k], 'metatiles.bin'), 'rb').read(); return [list(struct.unpack_from('<8H', b, i * 16)) for i in range(len(b) // 16)]


def attrs(k):
    b = open(os.path.join(TS[k], 'metatile_attributes.bin'), 'rb').read(); return list(struct.unpack('<%dH' % (len(b) // 2), b))


def pal(k):
    t = open(os.path.join(TS[k], 'palettes', '%02d.pal' % PAL)).read().split(); return [tuple(map(int, t[3 + i * 3:6 + i * 3])) for i in range(16)]


def write_pal(k, p):
    open(os.path.join(TS[k], 'palettes', '%02d.pal' % PAL), 'w', newline='').write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in p))


def tile(im, n):
    x, y = n % 16 * 8, n // 16 * 8; return [im.getpixel((x + i, y + j)) & 15 for j in range(8) for i in range(8)]


def put(im, n, px):
    x, y = n % 16 * 8, n // 16 * 8
    for j in range(8):
        for i in range(8): im.putpixel((x + i, y + j), px[j * 8 + i])


lily, resv = ents('lilycove'), ents('tosa_reserve')
src = lily[SRC_META - 512]
assert all(k >> 12 == 9 and k & 0xC00 == 0 for k in src[:4]) and not any(src[4:]), 'Lilycove 0x234 is no longer the plain path'
assert not any(resv[META - 512]), 'Reserve 0x206 is taken'
li = Image.open(os.path.join(TS['lilycove'], 'tiles.png')); ri = Image.open(os.path.join(TS['tosa_reserve'], 'tiles.png'))
need = (max(TILES) - 512) // 16 + 1
if li.height < need * 8:
    big = Image.new('P', (128, need * 8), 0); big.putpalette(li.getpalette()); big.paste(li, (0, 0)); li = big
new = {}
for s in sorted({k & 1023 for k in src[:4]}):
    px = tile(Image.open(os.path.join(TS['lilycove'], 'tiles.png')), s - 512)
    assert set(px) <= set(REMAP), (hex(s), set(px))
    new[s] = [REMAP[v] for v in px]
slot = dict(zip(sorted(new), TILES))
for k, im in (('lilycove', li), ('tosa_reserve', ri)):
    for t in TILES:
        assert not any(tile(im, t - 512)), '%s tile %s is not blank' % (k, hex(t))
    used = {e & 1023 for m in ents(k) for e in m}
    assert not (used & set(TILES)), '%s uses %s' % (k, hex(t))
for k in TS:
    p = pal(k)
    for i, c in COLOURS.items():
        print(k, 'palette 8 colour', i, p[i], '->', c)
entry = [slot[k & 1023] | k & 0xC00 | PAL << 12 for k in src[:4]] + [0] * 4
print('metatile', hex(META), [hex(e) for e in entry])
b = open(TIMAH, 'rb').read(); v = list(struct.unpack('<%dH' % (len(b) // 2), b))
for x, y in CELLS:
    print('Timah', (x, y), hex(v[y * 42 + x] & 1023), '->', hex(META))
if not WRITE:
    sys.exit(0)
for k, im in (('lilycove', li), ('tosa_reserve', ri)):
    for s, t in slot.items(): put(im, t - 512, new[s])
    im.save(os.path.join(TS[k], 'tiles.png'))
    p = pal(k)
    for i, c in COLOURS.items(): p[i] = c
    write_pal(k, p)
    e = ents(k); e[META - 512] = entry
    open(os.path.join(TS[k], 'metatiles.bin'), 'wb').write(b''.join(struct.pack('<8H', *m) for m in e))
    a = attrs(k); a[META - 512] = attrs('lilycove')[SRC_META - 512]
    open(os.path.join(TS[k], 'metatile_attributes.bin'), 'wb').write(struct.pack('<%dH' % len(a), *a))
for x, y in CELLS:
    v[y * 42 + x] = v[y * 42 + x] & ~1023 | META
open(TIMAH, 'wb').write(struct.pack('<%dH' % len(v), *v))
print('written')
