"""G15 (Holon's places): what every install step shares. Paths, the commit every file is read from, and writers for tilesets,
layouts, maps and the C tables.

Every step reads Holon's files as they were at BASE (before G15), so running the install again gives the same files. It also means
a later edit in Porymap to a map G15 wrote is lost if the install runs again: don't rerun it once the maps have been edited.
"""
import io, json, os, re, struct, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
BASE = 'cff79bc575'                       # origin/dev merged into the G15 branch, just before the install
os.environ['G15_BASE'] = BASE
HERE = os.path.dirname(os.path.abspath(__file__))
MOCK = os.path.join(HERE, 'mockups')
for p_ in (MOCK, os.path.join(ROOT, 'dev_scripts', 'tiksi'), os.path.join(ROOT, 'dev_scripts', 'g3_city_hall')):
    if p_ not in sys.path: sys.path.insert(0, p_)
from PIL import Image                     # noqa: E402


def P(*a): return os.path.join(ROOT, *a)


def base(rel):
    """a file's bytes at BASE"""
    return subprocess.run(['git', 'show', f'{BASE}:{rel}'], cwd=ROOT, capture_output=True, check=True).stdout


def base_json(rel): return json.loads(base(rel))


# ---------------------------------------------------------------- tilesets
def jasc(p): return 'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(c[:3]) for c in p)


def write_secondary(folder, tiles, metas, attrs, pals):
    """tiles: [8 rows of 8] each (or flat 64); metas: [8 entries]; attrs; pals: 16 x 16 colours. -> counts"""
    d = P('data', 'tilesets', 'secondary', folder); os.makedirs(d + '/palettes', exist_ok=True)
    flat = []
    for t in tiles:
        if t is None: flat.append(None); continue
        f = [v for r in t for v in r] if len(t) == 8 else list(t)
        flat.append(f)
    while len(flat) > 1 and (flat[-1] is None or not any(flat[-1])): flat.pop()
    assert len(flat) <= 512 and len(metas) <= 512, (folder, len(flat), len(metas))
    rows = -(-len(flat) // 16); im = Image.new('P', (128, rows * 8), 0); px = im.load()
    im.putpalette([v for c in pals[0] for v in c[:3]] + [0] * (768 - 48))
    for i, t in enumerate(flat):
        if not t: continue
        for k, v in enumerate(t): px[i % 16 * 8 + k % 8, i // 16 * 8 + k // 8] = v
    im.save(d + '/tiles.png', bits=4)
    open(d + '/metatiles.bin', 'wb').write(b''.join(struct.pack('<8H', *m) for m in metas))
    open(d + '/metatile_attributes.bin', 'wb').write(struct.pack('<%dH' % len(attrs), *attrs))
    for i in range(16): open(d + '/palettes/%02d.pal' % i, 'w', newline='').write(jasc(pals[i]))
    return len(flat), len(metas)


def register_secondary(sym, folder, callback='NULL', note=''):
    """gTileset_<sym> in src/data/tilesets/{graphics,metatiles,headers}.h, once"""
    files = {
        'src/data/tilesets/graphics.h': (f'gTilesetTiles_{sym}[]',
            f'\n// {note}\nconst u32 gTilesetTiles_{sym}[] = INCGFX_U32("data/tilesets/secondary/{folder}/tiles.png", ".4bpp.fastSmol");\n'
            f'const u16 gTilesetPalettes_{sym}[][16] =\n{{\n' +
            ''.join(f'    INCGFX_U16("data/tilesets/secondary/{folder}/palettes/{i:02d}.pal", ".gbapal"),\n' for i in range(16)) + '};\n'),
        'src/data/tilesets/metatiles.h': (f'gMetatiles_{sym}[]',
            f'\n// {note}\nconst u16 gMetatiles_{sym}[] = INCBIN_U16("data/tilesets/secondary/{folder}/metatiles.bin");\n'
            f'const u16 gMetatileAttributes_{sym}[] = INCBIN_U16("data/tilesets/secondary/{folder}/metatile_attributes.bin");\n'),
        'src/data/tilesets/headers.h': (f'gTileset_{sym} =',
            f'\n// {note}\nconst struct Tileset gTileset_{sym} =\n{{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n'
            f'    .tiles = gTilesetTiles_{sym},\n    .palettes = gTilesetPalettes_{sym},\n'
            f'    .metatiles = gMetatiles_{sym},\n    .metatileAttributes = gMetatileAttributes_{sym},\n    .callback = {callback},\n}};\n'),
    }
    for rel, (key, text) in files.items():
        s = open(P(rel)).read()
        if key not in s: open(P(rel), 'w').write(s.rstrip('\n') + '\n' + text)
    hd = P('include', 'tilesets.h'); s = open(hd).read()
    if f'gTileset_{sym};' not in s:
        s = s.replace('\n#endif //GUARD_tilesets_H', f'extern const struct Tileset gTileset_{sym};\n\n#endif //GUARD_tilesets_H')
        open(hd, 'w').write(s)


def save_derived(d, folder):
    """a cavern.Derived (a recoloured gTileset_Cave with pieces) as a secondary tileset"""
    return write_secondary(folder, d.tiles, d.metas, d.at, d.pals)


def save_set(S, folder):
    """a mockups kit.Set as a secondary tileset"""
    metas = [list(m) for m in S.s.meta]; attrs = list(S.s.attr)
    while metas and not any(metas[-1]): metas.pop(); attrs.pop()
    return write_secondary(folder, S.s.tiles, metas, attrs, S.s.pals)


# ---------------------------------------------------------------- layouts and maps
def cell(m, col): return (m & 1023) | col[0] << 10 | col[1] << 12


def write_layout(folder, ids, cols, border=(0x0E, 0x0E, 0x0E, 0x0E)):
    h, w = len(ids), len(ids[0]); d = P('data', 'layouts', folder); os.makedirs(d, exist_ok=True)
    open(d + '/map.bin', 'wb').write(struct.pack('<%dH' % (w * h), *(cell(ids[y][x], cols[y][x]) for y in range(h) for x in range(w))))
    open(d + '/border.bin', 'wb').write(struct.pack('<4H', *border))
    assert (w + 15) * (h + 14) <= 10240, (folder, w, h)
    return w, h


def set_layout(lid, folder, w, h, prim, sec):
    """add or update a layout in data/layouts/layouts.json"""
    path = P('data', 'layouts', 'layouts.json'); j = json.load(open(path))
    entry = {'id': lid, 'name': folder + '_Layout', 'width': w, 'height': h, 'primary_tileset': prim, 'secondary_tileset': sec,
             'border_filepath': f'data/layouts/{folder}/border.bin', 'blockdata_filepath': f'data/layouts/{folder}/map.bin', 'layout_version': 'emerald'}
    for i, l in enumerate(j['layouts']):
        if l and l.get('id') == lid:
            j['layouts'][i] = {**l, **{k: v for k, v in entry.items() if k not in ('name', 'border_filepath', 'blockdata_filepath')}}; break
    else: j['layouts'].append(entry)
    open(path, 'w').write(json.dumps(j, indent=2, ensure_ascii=False) + '\n')


def add_to_group(group, name, after=None):
    path = P('data', 'maps', 'map_groups.json'); j = json.load(open(path)); g = j[group]
    if name not in g:
        if after and after in g: g.insert(g.index(after) + 1, name)
        else: g.append(name)
    open(path, 'w').write(json.dumps(j, indent=2, ensure_ascii=False) + '\n')


def write_map_json(name, d):
    os.makedirs(P('data', 'maps', name), exist_ok=True)
    open(P('data', 'maps', name, 'map.json'), 'w').write(json.dumps(d, indent=2, ensure_ascii=False) + '\n')


def obj(gfx, x, y, script='0x0', flag='0', move='MOVEMENT_TYPE_FACE_DOWN', elev=3, trainer='TRAINER_TYPE_NONE', sight='0', rx=0, ry=0, local=None):
    o = {'graphics_id': gfx, 'x': x, 'y': y, 'elevation': elev, 'movement_type': move, 'movement_range_x': rx, 'movement_range_y': ry,
         'trainer_type': trainer, 'trainer_sight_or_berry_tree_id': str(sight), 'script': script, 'flag': flag}
    if local: o = {'local_id': local, **o}
    return o


def warp(x, y, dest, wid, elev=0): return {'x': x, 'y': y, 'elevation': elev, 'dest_map': dest, 'dest_warp_id': str(wid)}


def sign(x, y, script, facing='BG_EVENT_PLAYER_FACING_ANY', elev=0):
    return {'type': 'sign', 'x': x, 'y': y, 'elevation': elev, 'player_facing_dir': facing, 'script': script}


def item_ball(x, y, item, flag, elev=3):
    return obj('OBJ_EVENT_GFX_ITEM_BALL', x, y, 'Common_EventScript_FindItem', flag, 'MOVEMENT_TYPE_LOOK_AROUND', elev, 'TRAINER_TYPE_NONE', item)


def hidden(x, y, item, flag, elev=3):
    return {'type': 'hidden_item', 'x': x, 'y': y, 'elevation': elev, 'item': item, 'flag': flag, 'quantity': 1, 'underfoot': False}


def write_c(rel, text):
    os.makedirs(os.path.dirname(P(rel)), exist_ok=True); open(P(rel), 'w').write(text)


def sub(rel, old, new, count=1):
    """replace text in a file, once; already replaced is fine"""
    s = open(P(rel)).read()
    if new in s and old not in s: return
    assert old in s, (rel, old[:80])
    open(P(rel), 'w').write(s.replace(old, new, count))


def black_void(folder):
    """Metatile 0x200 is the caves' fill and border. Its tiles are all tile 0, and a normal metatile leaves the bottom layer to the
    game's own filler (General's tile 0x14, palette 3), so it showed white static in the game while the mockups drew it black.
    Give its bottom layer a solid black tile of the tileset's own (palette 6), its top layer nothing."""
    base = P('data', 'tilesets', 'secondary', folder)
    im = Image.open(os.path.join(base, 'tiles.png'))
    pal = [tuple(int(v) for v in l.split()) for l in open(os.path.join(base, 'palettes', '06.pal')).read().split('\n')[3:19]]
    black = next(i for i in range(1, 16) if pal[i] == (0, 0, 0))
    cols, px = im.width // 8, im.load()
    tile = next(t for t in range(cols * (im.height // 8))
                if all(px[t % cols * 8 + x, t // cols * 8 + y] == black for x in range(8) for y in range(8)))
    raw = bytearray(open(os.path.join(base, 'metatiles.bin'), 'rb').read())
    struct.pack_into('<8H', raw, 0, *([(512 + tile) | 6 << 12] * 4 + [0] * 4))
    open(os.path.join(base, 'metatiles.bin'), 'wb').write(raw)
    return tile

