"""Install the owner's cacti (approved 25 December 2026: "install the cacti on both maps") on Route 403 and Mt. Drake's West Face.

Same cut, remap, packing and placement as the mockups (cacti.py, mock_maps.py): nothing is redrawn and nothing moves. It patches the
installed files in place:
  data/tilesets/secondary/tiksi_desert/  tiles.png (22 tiles from 401), palettes/06.pal (indices 5-8, 10-15), metatiles.bin, metatile_attributes.bin
  data/tilesets/secondary/tiksi/         tiles.png (22 tiles from 251), palettes/08.pal (indices 5-8, 10-15), metatiles.bin, metatile_attributes.bin
  data/layouts/Route403/map.bin, data/layouts/MtDrake_WestFace/map.bin
Metatiles 0x207, 0x20B-0x20F in both sets: barrel, flowered barrel, small saguaro foot / top, tall saguaro foot / top.

dev_scripts/tiksi/desert.py --install and dev_scripts/tiksi/tileset.py --install write these files from scratch, so after either of them
(or after redrawing either map) run this again.

usage: .venv/bin/python -B dev_scripts/tiksi_cacti/install.py [--write]      without --write it only checks
"""
import io, os, struct, sys
os.environ['TIKSI_CACTI_REV'] = 'HEAD'
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cacti as C
C.D = lambda *p: os.path.join(C.CACHE if p[0] == 'vanilla' else C.REPO, *p)   # this checkout's own files (only the vanilla palettes from the cache)
import mock_maps as M
from PIL import Image

# what the approved mockups show (02_route403.png, 03_mt_drake_west_face.png): foot cell and kind
MOCKUP = {
    'Route403': [(21, 48, 'saguaro_tall'), (19, 49, 'barrel'), (4, 57, 'saguaro_small'), (6, 58, 'barrel'), (17, 8, 'saguaro_tall'), (19, 9, 'barrel'),
                 (7, 47, 'saguaro_small'), (4, 48, 'saguaro_small'), (6, 49, 'barrel'), (9, 49, 'barrel_flower'), (4, 70, 'saguaro_tall'), (2, 71, 'barrel'),
                 (3, 73, 'barrel'), (21, 19, 'barrel'), (19, 18, 'saguaro_small'), (18, 20, 'barrel'), (6, 36, 'saguaro_tall'), (5, 38, 'barrel'),
                 (3, 35, 'barrel'), (4, 20, 'barrel'), (3, 22, 'barrel'), (2, 19, 'barrel'), (21, 31, 'barrel'), (20, 28, 'barrel'), (13, 26, 'barrel'),
                 (15, 27, 'barrel'), (16, 67, 'barrel'), (15, 65, 'barrel'), (15, 69, 'barrel'), (19, 67, 'barrel')],
    'MtDrake_WestFace': [(8, 30, 'barrel'), (6, 29, 'barrel'), (17, 19, 'barrel_flower'), (18, 17, 'barrel'), (16, 21, 'barrel'), (7, 16, 'saguaro_tall'),
                         (7, 19, 'barrel'), (7, 8, 'saguaro_tall'), (10, 8, 'saguaro_tall'), (5, 9, 'barrel'), (4, 7, 'barrel')],
}
MAPS = (('Route403', 'tiksi_desert', 403, 11, 'Route403'), ('MtDrake_WestFace', 'tiksi', 7, 4, 'MtDrake_WestFace'))
REPO = C.REPO


def check_free(kit, pair_before):
    """the ids and indices the cacti take must still be unused in the files being patched"""
    for mid in C.IDS:
        assert not any(pair_before.meta(mid)), '%s: metatile %#x is no longer blank' % (pair_before.s.name, mid)
    free = C.pal_free(pair_before, kit.slot)
    assert set(C.INDICES) <= set(free), '%s: palette %02d indices %s are in use' % (pair_before.s.name, kit.slot, sorted(set(C.INDICES) - set(free)))
    used = pair_before.used_tiles()
    assert all(t not in used for t in range(kit.first_tile, kit.first_tile + len(kit.new_tiles)))
    assert kit.first_tile + len(kit.new_tiles) <= 496, 'tiles 496-511 of a secondary are for opening doors'


def write_tiles(path, tiles):
    old = Image.open(path)
    rows = (len(tiles) + 15) // 16
    im = Image.new('P', (128, rows * 8))
    im.putpalette(old.getpalette())
    px = im.load()
    for n, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[n % 16 * 8 + x, n // 16 * 8 + y] = t[y][x]
    # the tiles that were there stay exactly as they were
    o = old.load()
    for y in range(old.height):
        for x in range(old.width):
            assert (o[x, y] & 15) == px[x, y] or (y // 8 * 16 + x // 8) in WRITTEN, (path, x, y)
    b = io.BytesIO()
    im.save(b, 'PNG', bits=4)
    return b.getvalue()


WRITTEN = set()


def write_pal(_, pal):
    out = 'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(c[:3]) for c in pal)
    return out.encode()


def main(write):
    art = C.cut()
    m, _ = C.remap(art, C.SAND_SHADE)
    files = {}
    for name, sec, seed, clusters, lay in MAPS:
        before = C.Pair(sec)
        if any(before.meta(C.IDS[0])):
            print('%s: metatile %#x is taken, so the cacti are already in this set: %s skipped. If only its map was redrawn, '
                  'rerun the set\'s generator too and then this' % (sec, C.IDS[0], name))
            continue
        kit = C.Kit(sec, art, m)
        check_free(kit, before)
        mp = M.Map(name, sec)
        placed = mp.scatter(kit, seed, clusters)
        assert placed == MOCKUP[name], '%s: the placement no longer matches the mockup (the map changed?)\n%s' % (name, placed)
        v = mp.verify(kit)
        assert v['lost'] == 0 and v['longer'] == 0 and v['sight_clear'], v
        d = os.path.join(REPO, 'data', 'tilesets', 'secondary', sec)
        WRITTEN.clear()
        WRITTEN.update(range(kit.first_tile, kit.first_tile + len(kit.new_tiles)))
        files[os.path.join(d, 'tiles.png')] = write_tiles(os.path.join(d, 'tiles.png'), kit.pair.s.tiles)
        files[os.path.join(d, 'palettes', '%02d.pal' % kit.slot)] = write_pal(None, kit.pair.s.pals[kit.slot])
        files[os.path.join(d, 'metatiles.bin')] = b''.join(struct.pack('<8H', *mt) for mt in kit.pair.s.meta)
        files[os.path.join(d, 'metatile_attributes.bin')] = struct.pack('<%dH' % len(kit.pair.s.attr), *kit.pair.s.attr)
        files[os.path.join(REPO, 'data', 'layouts', lay, 'map.bin')] = struct.pack('<%dH' % len(mp.after), *mp.after)
        # only the cactus cells change on the map
        diff = [i for i, (a, b) in enumerate(zip(mp.cells, mp.after)) if a != b]
        cells = sum(len(kit.place()[k]) for _, _, k in placed)
        assert len(diff) == cells, (name, len(diff), cells)
        print('%-17s %d cacti, %d cells, %d tiles from %d, palette %02d, ids %s, walks %s' % (name, len(placed), cells, len(kit.new_tiles), kit.first_tile,
              kit.slot, ' '.join('%#x' % i for i in C.IDS), v))
    # the layouts sit where layouts.json says
    for f in files:
        assert os.path.exists(f), f
    changed = [f for f, b in files.items() if open(f, 'rb').read() != b]
    for f in changed:
        print(('wrote ' if write else 'would write ') + os.path.relpath(f, REPO))
        if write:
            open(f, 'wb').write(files[f])
    if not changed:
        print('already installed')


if __name__ == '__main__':
    main('--write' in sys.argv)
