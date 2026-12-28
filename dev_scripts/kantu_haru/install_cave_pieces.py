"""Eight new pieces at the end of gTileset_Cave (0x39F-0x3A6): the wooden bridge and rungs the outside of Mt. Batok already uses (tiles
from gTileset_TosaReserveShrines, General's palette 2) on cave floor and cave wall, and General's shore corner 0x179 the other way
round (its partner 0x178 now holds something else). Run once with --write; it stops if the pieces are there already."""
import os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(HERE, '..', '..')); sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'rail_tileset'))
import tsio
from PIL import Image
d = os.path.join(ROOT, 'data/tilesets/secondary/cave/'); shr = tsio.Pair('primary/general', 'secondary/tosa_reserve_shrines'); cave = tsio.Pair('primary/general', 'secondary/cave')
if len(cave.s.metatiles) != 0x39F - 512: sys.exit('gTileset_Cave has %d metatiles, not 415: nothing changed' % len(cave.s.metatiles))
first = 436; tiles = []; seen = {}
def tile(e):
    n = e & 1023
    if n < 512 or not n: return e
    if n not in seen: seen[n] = 512 + first + len(tiles); tiles.append(shr.s.tiles[n - 512])
    return e & ~1023 | seen[n]
metas, attrs = [], []
for m in (0x3D8, 0x3D9, 0x3DA, 0x3DE, 0x3DF, 0x3E0): metas.append(tuple(cave.meta(0x211)[:4]) + tuple(tile(e) for e in shr.meta(m)[4:])); attrs.append(0x0000)
metas.append(tuple(cave.meta(0x219)[:4]) + tuple(tile(e) for e in shr.meta(0x3EB)[4:])); attrs.append(0x1000)
q = cave.meta(0x179); metas.append(tuple(q[i ^ 1] ^ 0x400 if q[i ^ 1] & 1023 else 0 for i in range(8))); attrs.append(cave.attr(0x179))
assert not any(any(any(r) for r in cave.s.tiles[i]) for i in range(first, len(cave.s.tiles)))
print(len(tiles), 'tiles from', first, [hex(e) for e in metas[-1]])
if '--write' in sys.argv:
    im = Image.open(d + 'tiles.png'); n = first + len(tiles); o = Image.new('P', (128, max(im.height, -(-n // 16) * 8))); o.putpalette(im.getpalette()); o.paste(im, (0, 0)); px = o.load()
    for k, t in enumerate(tiles):
        i = first + k
        for y in range(8):
            for x in range(8): px[i % 16 * 8 + x, i // 16 * 8 + y] = t[y][x]
    o.save(d + 'tiles.png', bits=4)
    open(d + 'metatiles.bin', 'ab').write(b''.join(struct.pack('<8H', *m) for m in metas)); open(d + 'metatile_attributes.bin', 'ab').write(struct.pack('<8H', *attrs))
    p = os.path.join(ROOT, 'src/data/tilesets/graphics.h'); s = open(p).read(); a = 'secondary/cave/tiles.png", ".4bpp.fastSmol", "-num_tiles 425 -Wnum_tiles"'; assert s.count(a) == 1
    open(p, 'w').write(s.replace(a, a.replace('425', str(n)))); print('written')
