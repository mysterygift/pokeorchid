"""G18 install: Mew in the Faraway Forest. Builds from the same code that drew the approved mockups (dev_scripts/g18_mew/mockups/).

    .venv/bin/python -B dev_scripts/g18_mew/install.py            # check only: prints what it would write
    .venv/bin/python -B dev_scripts/g18_mew/install.py --write    # writes the files below

Writes:
  data/tilesets/secondary/holon/{tiles.png, metatiles.bin, metatile_attributes.bin}
      + rock slabs V2 (3), the owner's Power Tree with two steps of shadow (replaces G15's: its 26 ids reused, 16 more),
        the Hidden Grotto's two darker tree feet (V1, behaviour MB_HIDDEN_GROTTO). Palettes untouched.
  data/layouts/HolonFarawayForest/{map.bin, border.bin}, its entry in layouts.json, the map in gMapGroup_Holon
  data/maps/HolonFarawayForest/map.json (scripts.pory is written by hand)
  data/layouts/HolonMirageForest_East/map.bin: the new Power Tree at (15,2)-(20,8) and the grotto's feet at (22,0)-(23,0)

Patches the installed tileset as it stands (never reruns dev_scripts/g15_holon/inst_*.py). Run it once: a second --write would
release the new tree instead of G15's. It refuses if the Power Tree's ids no longer hold G15's tree.
"""
import io, json, os, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(HERE, 'mockups'))
import ff_art as A                                                              # noqa: E402
import ff_tree as T                                                             # noqa: E402
import ff_grotto as Gr                                                          # noqa: E402
import ff_map as F                                                              # noqa: E402
import hr                                                                       # noqa: E402

P = lambda *a: os.path.join(ROOT, *a)                                           # noqa: E731
MB_HIDDEN_GROTTO = 0xDA                         # include/constants/metatile_behaviors.h (was MB_UNUSED_DA); checked against the compiler
NAME, LAYOUT, MAP = 'HolonFarawayForest', 'LAYOUT_HOLON_FARAWAY_FOREST', 'MAP_HOLON_FARAWAY_FOREST'
NE = 'HolonMirageForest_East'
SPECIES = {'tropius': 'TROPIUS', 'exeggutor': 'EXEGGUTOR', 'treecko_d': 'TREECKO_DELTA', 'totodile_d': 'TOTODILE_DELTA',
           'charmander_d': 'CHARMANDER_DELTA', 'trapinch': 'TRAPINCH', 'swablu_d': 'SWABLU_DELTA'}
LOCAL = {k: 'LOCALID_FARAWAY_' + v.replace('_DELTA', '') for k, v in SPECIES.items()}
LOCAL['mew'] = 'LOCALID_FARAWAY_MEW'


def pack():
    pk = A.build(2)                                                              # slabs first: the map's ids are the mockup's
    old = pk.s.meta[0x219 - 512:0x233 - 512]
    tree_tiles = {e & 1023 for m in old for e in m if e & 1023 >= 512}
    assert len(tree_tiles) > 40, 'gTileset_Holon 0x219-0x232 no longer look like G15\'s Power Tree: was this run already?'
    _, rows, solid, _ = T.build(2, pk)
    _, grotto, _ = Gr.build(1, pk)
    for m in grotto.values():
        a = pk.s.attr[m - 512]; pk.s.attr[m - 512] = (a & ~0xFF) | MB_HIDDEN_GROTTO
    return pk, rows, solid, grotto


def write_tiles(pk):
    d = P('data', 'tilesets', 'secondary', 'holon')
    old = Image.open(d + '/tiles.png'); pal = old.getpalette()
    tiles = list(pk.s.tiles)
    while len(tiles) > 1 and not any(any(r) for r in tiles[-1]): tiles.pop()
    assert len(tiles) <= 512, len(tiles)          # 496-511 are the door slots: the packer never fills them
    rows = max(-(-len(tiles) // 16), old.height // 8)
    im = Image.new('P', (128, rows * 8), 0); im.putpalette(pal); px = im.load()
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8): px[i % 16 * 8 + x, i // 16 * 8 + y] = t[y][x]
    im.save(d + '/tiles.png', bits=4)
    metas = [list(m) for m in pk.s.meta]; attrs = list(pk.s.attr)
    assert len(metas) == len(attrs) <= 512
    open(d + '/metatiles.bin', 'wb').write(b''.join(struct.pack('<8H', *m) for m in metas))
    open(d + '/metatile_attributes.bin', 'wb').write(struct.pack('<%dH' % len(attrs), *attrs))
    return len(tiles), len(metas)


def ne_cells(rows, solid, grotto):
    d, w, h, cells = hr.load(NE); cells = list(cells); ox, oy = T.OLD_AT
    for y in range(oy, oy + 5):
        for x in range(ox, ox + 5):
            if 0x219 <= cells[y * w + x] & 1023 <= 0x232: cells[y * w + x] = 0x001 | 3 << 12
    assert not any(0x219 <= c & 1023 <= 0x232 for c in cells), 'G15\'s tree is also somewhere else on the map'
    x0, y0 = T.NEW_AT
    for j, r in enumerate(rows):
        for i, m in enumerate(r):
            cells[(y0 + j) * w + x0 + i] = m | ((1 << 10) if solid[j][i] else (3 << 12))
    for (x, y), m in grotto.items():
        assert cells[y * w + x] & 1023 in (0x016, 0x017), (x, y, hex(cells[y * w + x]))
        cells[y * w + x] = m | (cells[y * w + x] & ~1023)
    return w, h, cells


def obj(local, gfx, x, y, script, flag, move='MOVEMENT_TYPE_FACE_DOWN'):
    return {'local_id': local, 'graphics_id': gfx, 'x': x, 'y': y, 'elevation': 3, 'movement_type': move, 'movement_range_x': 1,
            'movement_range_y': 1, 'trainer_type': 'TRAINER_TYPE_NONE', 'trainer_sight_or_berry_tree_id': '0', 'script': script, 'flag': flag}


def map_json():
    objs = []
    for i, k in enumerate(F.GROUP):
        x, y = F.GATHER[k]
        objs.append(obj(LOCAL[k], 'OBJ_EVENT_GFX_SPECIES(%s)' % SPECIES[k], x, y, 'FarawayForest_EventScript_Pokemon', 'FLAG_TEMP_%d' % (i + 1)))
    x, y = F.GATHER['mew']
    objs.append(obj(LOCAL['mew'], 'OBJ_EVENT_GFX_VAR_0', x, y, 'FarawayForest_EventScript_Mew', 'FLAG_TEMP_8'))
    trig = lambda x, y, var, script: {'type': 'trigger', 'x': x, 'y': y, 'elevation': 3, 'var': var, 'var_value': '0', 'script': script}  # noqa: E731
    return {
        'id': MAP, 'name': NAME, 'layout': LAYOUT, 'music': 'MUS_RG_VIRIDIAN_FOREST', 'region_map_section': 'MAPSEC_FARAWAY_ISLAND',
        'requires_flash': False, 'weather': 'WEATHER_NONE', 'map_type': 'MAP_TYPE_ROUTE', 'allow_cycling': True, 'allow_escaping': False,
        'allow_running': True, 'show_map_name': True, 'battle_scene': 'MAP_BATTLE_SCENE_NORMAL', 'connections': None,
        'object_events': objs, 'warp_events': [],
        'coord_events': [trig(22, 34, 'VAR_TEMP_1', 'FarawayForest_EventScript_Gathering'), trig(23, 34, 'VAR_TEMP_1', 'FarawayForest_EventScript_Gathering'),
                         trig(22, 39, 'VAR_TEMP_2', 'FarawayForest_EventScript_Leave'), trig(23, 39, 'VAR_TEMP_2', 'FarawayForest_EventScript_Leave')],
        'bg_events': []}


def main(write):
    pk, rows, solid, grotto = pack(); r = pk.report()
    ids, col, mpk = F.layout(2)
    for k in (1, 2, 3):
        assert mpk.pieces['slab%d' % k] == pk.pieces['slab%d' % k], 'slab ids differ between the map and the tileset'
    w, h = len(ids[0]), len(ids)
    print('tileset:', r, '| grotto', {k: hex(v) for k, v in grotto.items()})
    print('tree rows:', [[hex(m) for m in rr] for rr in rows])
    print('map %dx%d, (w+15)*(h+14) = %d' % (w, h, (w + 15) * (h + 14)))
    nw, nh, cells = ne_cells(rows, solid, grotto)                           # checked before anything is written
    if not write: return
    print('tiles.png %d tiles, %d metatiles' % write_tiles(pk))
    # the new map
    d = P('data', 'layouts', NAME); os.makedirs(d, exist_ok=True)
    open(d + '/map.bin', 'wb').write(struct.pack('<%dH' % (w * h), *((ids[y][x] & 1023) | col[y][x][0] << 10 | col[y][x][1] << 12
                                                                    for y in range(h) for x in range(w))))
    open(d + '/border.bin', 'wb').write(struct.pack('<4H', 0xC6, 0xC7, 0xC7, 0xC6))
    lj = json.load(open(P('data', 'layouts', 'layouts.json')))
    if not any(l and l.get('id') == LAYOUT for l in lj['layouts']):
        lj['layouts'].append({'id': LAYOUT, 'name': NAME + '_Layout', 'width': w, 'height': h, 'primary_tileset': 'gTileset_General_Holon',
                              'secondary_tileset': 'gTileset_Holon', 'border_filepath': 'data/layouts/%s/border.bin' % NAME,
                              'blockdata_filepath': 'data/layouts/%s/map.bin' % NAME, 'layout_version': 'emerald'})
        open(P('data', 'layouts', 'layouts.json'), 'w').write(json.dumps(lj, indent=2, ensure_ascii=False) + '\n')
    mg = json.load(open(P('data', 'maps', 'map_groups.json')))
    if NAME not in mg['gMapGroup_Holon']:
        mg['gMapGroup_Holon'].append(NAME)
        open(P('data', 'maps', 'map_groups.json'), 'w').write(json.dumps(mg, indent=2, ensure_ascii=False) + '\n')
    os.makedirs(P('data', 'maps', NAME), exist_ok=True)
    open(P('data', 'maps', NAME, 'map.json'), 'w').write(json.dumps(map_json(), indent=2, ensure_ascii=False) + '\n')
    # Mirage Forest's north-east map
    lay = next(l for l in lj['layouts'] if l and l.get('id') == 'LAYOUT_HOLON_MIRAGE_FOREST_EAST')
    open(P(lay['blockdata_filepath']), 'wb').write(struct.pack('<%dH' % (nw * nh), *cells))
    print('wrote', NAME, 'and', NE)


if __name__ == '__main__':
    main('--write' in sys.argv)
