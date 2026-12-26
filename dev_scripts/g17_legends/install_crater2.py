"""G17 second pass: install the dramatic crater (crater2.py, V2, the owner's pick of 26 December) on its own tileset.

    .venv/bin/python -B dev_scripts/g17_legends/install_crater2.py [--write]

  - writes gTileset_MeteorCrater (data/tilesets/secondary/meteor_crater): the art's tiles, palettes 6-8, metatiles; General's own
    pieces (walls, rock, plain sand) are used as they are, by their General ids
  - points LAYOUT_SIX_ISLAND_METEOR_CRATER at it, 26 x 26, and rewrites its map.bin (collision from crater2.solid())
  - gives back to gTileset_SeviiIslands the tiles and metatiles the first meteorite took (installed.json), once no map uses them
  - adds the tileset to src/data/tilesets/{graphics,metatiles,headers}.h and include/tilesets.h

Never rerun with --write after editing the crater in Porymap: map.bin is rebuilt from crater2.py. map.json's events are kept.
The first install.py must not be rerun either (it would put the crater back on Sevii Islands at 26 x 24).
"""
import json, os, re, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'train_ui'))
import crater2 as K                         # noqa: E402
from render_layout import Tilesets          # noqa: E402

WRITE = '--write' in sys.argv
P = lambda *a: os.path.join(ROOT, *a)
TS = P('data/tilesets/secondary/meteor_crater')
SEVII = P('data/tilesets/secondary/sevii_islands')
LAYOUTID, NAME = 'LAYOUT_SIX_ISLAND_METEOR_CRATER', 'SixIsland_MeteorCrater'
STATE = os.path.join(HERE, 'installed.json')
MAX_TILE = 496                              # 496-511 are where door animations are drawn


def say(what):
    print(('wrote ' if WRITE else 'would write ') + what)


def pack():
    ts = Tilesets('gTileset_General', 'gTileset_SeviiIslands')
    a = K.draw(2, ts)
    plain = K.Canvas(ts, soot=False)
    gmeta = ts.pmeta
    gattr = open(P('data/tilesets/primary/general/metatile_attributes.bin'), 'rb').read()
    tiles = [tuple(tuple(0 for _ in range(8)) for _ in range(8))]          # tile 0 stays blank
    known = {tiles[0]: (0, 0)}
    metas, attrs, mkey = [], [], {}
    grid = [[0] * K.W for _ in range(K.H)]
    for cy in range(K.H):
        for cx in range(K.W):
            gid = a.ids[cy][cx]
            ent = list(gmeta[gid])
            changed = False
            for q in range(4):
                qx, qy = cx * 2 + (q & 1), cy * 2 + (q >> 1)
                t = tuple(tuple(a.px[qy * 8 + j][qx * 8 + i] for i in range(8)) for j in range(8))
                p = tuple(tuple(plain.px[qy * 8 + j][qx * 8 + i] for i in range(8)) for j in range(8))
                if t == p:
                    continue
                changed = True
                cols = {c for r in t for c in r}
                pal = next(n for n, Pl in K.PALS.items() if cols <= set(Pl[1:]))
                idx = tuple(tuple(K.PALS[pal].index(c) for c in r) for r in t)
                forms = [(idx, 0), (tuple(r[::-1] for r in idx), 1), (idx[::-1], 2), (tuple(r[::-1] for r in idx[::-1]), 3)]
                hit = next(((known[f], fl) for f, fl in forms if f in known), None)
                if hit is None:
                    known[idx] = (len(tiles), 0)
                    tiles.append(idx)
                    hit = ((len(tiles) - 1, 0), 0)
                (n, _), fl = hit
                ent[q] = (512 + n) | (fl << 10) | (pal << 12)
                ent[4 + q] = 0                                              # nothing over it
            if not changed:
                grid[cy][cx] = gid
                continue
            key = tuple(ent)
            if key not in mkey:
                mkey[key] = 512 + len(metas)
                metas.append(ent)
                attrs.append(struct.unpack_from('<H', gattr, gid * 2)[0])
            grid[cy][cx] = mkey[key]
    assert len(tiles) <= MAX_TILE, len(tiles)
    assert len(metas) <= 512, len(metas)
    print('gTileset_MeteorCrater: %d tiles (of %d), %d metatiles' % (len(tiles) - 1, MAX_TILE - 1, len(metas)))
    return tiles, metas, attrs, grid


def write_tileset(tiles, metas, attrs):
    im = Image.new('P', (128, 256), 0)
    pal6 = K.PALS[6]
    im.putpalette([v for c in pal6 for v in c])
    px = im.load()
    for n, t in enumerate(tiles):
        for j in range(8):
            for i in range(8):
                px[(n % 16) * 8 + i, (n // 16) * 8 + j] = t[j][i]
    if WRITE:
        os.makedirs(os.path.join(TS, 'palettes'), exist_ok=True)
        im.save(os.path.join(TS, 'tiles.png'), bits=4)
        for i in range(16):
            if i in K.PALS:
                cols = K.PALS[i]
                txt = 'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in cols)
            else:
                txt = open(os.path.join(SEVII, 'palettes', '%02d.pal' % i), newline='').read()
            open(os.path.join(TS, 'palettes', '%02d.pal' % i), 'w', newline='').write(txt)
        open(os.path.join(TS, 'metatiles.bin'), 'wb').write(b''.join(struct.pack('<8H', *e) for e in metas))
        open(os.path.join(TS, 'metatile_attributes.bin'), 'wb').write(b''.join(struct.pack('<H', v) for v in attrs))
    say('data/tilesets/secondary/meteor_crater/ (tiles.png, palettes, metatiles.bin, metatile_attributes.bin)')


def write_headers():
    edits = [
        ('src/data/tilesets/graphics.h', 'gTilesetTiles_MeteorCrater',
         '\nconst u32 gTilesetTiles_MeteorCrater[] = INCGFX_U32("data/tilesets/secondary/meteor_crater/tiles.png", ".4bpp.fastSmol");\n'
         'const u16 gTilesetPalettes_MeteorCrater[][16] =\n{\n' +
         ''.join('    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/%02d.pal", ".gbapal"),\n' % i for i in range(16)) + '};\n'),
        ('src/data/tilesets/metatiles.h', 'gMetatiles_MeteorCrater',
         '\nconst u16 gMetatiles_MeteorCrater[] = INCBIN_U16("data/tilesets/secondary/meteor_crater/metatiles.bin");\n'
         'const u16 gMetatileAttributes_MeteorCrater[] = INCBIN_U16("data/tilesets/secondary/meteor_crater/metatile_attributes.bin");\n'),
        ('src/data/tilesets/headers.h', 'gTileset_MeteorCrater =',
         '\n// The meteorite\'s crater off Ruin Valley (G17): scorched sand, the pit, the pieces. Written by dev_scripts/g17_legends/install_crater2.py\n'
         'const struct Tileset gTileset_MeteorCrater =\n{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n'
         '    .tiles = gTilesetTiles_MeteorCrater,\n    .palettes = gTilesetPalettes_MeteorCrater,\n    .metatiles = gMetatiles_MeteorCrater,\n'
         '    .metatileAttributes = gMetatileAttributes_MeteorCrater,\n    .callback = NULL,\n};\n'),
    ]
    for f, mark, text in edits:
        t = open(P(f), encoding='utf-8').read()
        if mark in t:
            continue
        t = t.rstrip('\n') + '\n' + text
        if WRITE:
            open(P(f), 'w', encoding='utf-8', newline='').write(t)
        say(f)
    f = 'include/tilesets.h'
    t = open(P(f), encoding='utf-8').read()
    if 'gTileset_MeteorCrater' not in t:
        line = 'extern const struct Tileset gTileset_TanobyChamber;\n'
        assert line in t
        t = t.replace(line, line + 'extern const struct Tileset gTileset_MeteorCrater;\n')
        if WRITE:
            open(P(f), 'w', encoding='utf-8', newline='').write(t)
        say(f)


def write_layout(grid):
    solid = K.solid()
    cells = []
    for y in range(K.H):
        for x in range(K.W):
            cells.append(grid[y][x] | ((1 if (x, y) in solid else 0) << 10) | (3 << 12))
    d = 'data/layouts/' + NAME
    if WRITE:
        open(P(d, 'map.bin'), 'wb').write(struct.pack('<%dH' % len(cells), *cells))
    say(d + '/map.bin (%d x %d)' % (K.W, K.H))
    t = open(P('data/layouts/layouts.json'), encoding='utf-8').read()
    m = re.search(r'\{\s*"id": "%s".*?\}' % LAYOUTID, t, re.S)
    e = m.group(0)
    e2 = re.sub(r'"height": \d+', '"height": %d' % K.H, re.sub(r'"width": \d+', '"width": %d' % K.W, e))
    e2 = e2.replace('"gTileset_SeviiIslands"', '"gTileset_MeteorCrater"')
    t = t[:m.start()] + e2 + t[m.end():]
    json.loads(t)
    if WRITE:
        open(P('data/layouts/layouts.json'), 'w', encoding='utf-8', newline='').write(t)
    say('data/layouts/layouts.json (%s on gTileset_MeteorCrater)' % LAYOUTID)


def free_sevii():
    """the first meteorite's tiles and metatiles in gTileset_SeviiIslands, blanked, if no other map uses the metatiles"""
    st = json.load(open(STATE))
    if st.get('meteor') == 'moved':
        return
    used = set()
    for l in json.load(open(P('data/layouts/layouts.json')))['layouts']:
        if l.get('secondary_tileset') != 'gTileset_SeviiIslands' or l['id'] == LAYOUTID:
            continue
        for f in (l['blockdata_filepath'], l['border_filepath']):
            dd = open(P(f), 'rb').read()
            used |= {v & 0x3FF for v in struct.unpack('<%dH' % (len(dd) // 2), dd)}
    clash = used & set(st['metatiles'])
    assert not clash, ('other Sevii maps use the old meteorite metatiles', sorted(clash))
    im = Image.open(os.path.join(SEVII, 'tiles.png'))
    tw, px = im.width // 8, im.load()
    meta = bytearray(open(os.path.join(SEVII, 'metatiles.bin'), 'rb').read())
    attr = bytearray(open(os.path.join(SEVII, 'metatile_attributes.bin'), 'rb').read())
    other = {e & 0x3FF for i, e in enumerate(struct.unpack('<%dH' % (len(meta) // 2), bytes(meta))) if 512 + i // 8 not in st['metatiles']}
    keep = [t for t in st['tiles'] if 512 + t in other]
    assert not keep, ('other Sevii metatiles use the old tiles', keep)
    for t in st['tiles']:
        for y in range(8):
            for x in range(8):
                px[(t % tw) * 8 + x, (t // tw) * 8 + y] = 0
    for m in st['metatiles']:
        meta[(m - 512) * 16:(m - 512) * 16 + 16] = bytes(16)
        struct.pack_into('<H', attr, (m - 512) * 2, 0)
    if WRITE:
        im.save(os.path.join(SEVII, 'tiles.png'), bits=4)
        open(os.path.join(SEVII, 'metatiles.bin'), 'wb').write(meta)
        open(os.path.join(SEVII, 'metatile_attributes.bin'), 'wb').write(attr)
        json.dump({'meteor': 'moved', 'note': 'the crater is on gTileset_MeteorCrater now (install_crater2.py); these Sevii Islands '
                   'tiles and metatiles were given back', 'freed_tiles': st['tiles'], 'freed_metatiles': st['metatiles']},
                  open(STATE, 'w'), indent=1)
    say('gTileset_SeviiIslands: %d tiles and %d metatiles given back' % (len(st['tiles']), len(st['metatiles'])))


if __name__ == '__main__':
    tiles, metas, attrs, grid = pack()
    write_tileset(tiles, metas, attrs)
    write_headers()
    write_layout(grid)
    free_sevii()
    if not WRITE:
        print('(dry run: add --write)')
