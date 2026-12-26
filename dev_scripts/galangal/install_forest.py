"""Galangal Forest as picked (26 December 2026): gTileset_Galangal and the 56 x 48 layout, drawn by the same code as the mockups.

gTileset_Galangal (secondary to General), all its pieces COVERED so nothing is drawn in the top map layer and the canopy
(src/orchid_canopy.c) lies over every tree:
  General's six woods-tree pieces that have a top layer, as COVERED copies (the crown tops are solid here, as the mockup's paths are)
  the Reserve's north-south logs over water (gTileset_TosaReserve 0x325 / 0x3B0 / 0x3A8 / 0x32D)
  Drake Base Camp's tent as it is (gTileset_DrakeCamp 0x2E0-0x2E8)
  galangal V2, the drying rack V2 and the woods' mouth (art.py), each one opaque picture in General's palette 2
The gates' edge columns are arrow warps: east at the east gate (back to Route 305), west at the west gate (out to Route 304).
Collision: walkable cells 0 / elevation 3, water 0 / 1, everything else 1 / 0 (ledges too, as vanilla has them).

usage: .venv/bin/python -B dev_scripts/galangal/install_forest.py [--write]
Without --write it renders the map back out of the new tileset to mockups/check_forest.png and changes nothing.
Don't rerun with --write after editing the map in Porymap: it rewrites the whole layout.
"""
import os, sys, json
sys.argv += []
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import forest as F, forest_mock as FM, art, tslib
from tslib import COVERED, MB

LAYOUT = 'LAYOUT_GALANGAL_FOREST'
REL = 'secondary/galangal'
BIN = 'data/layouts/GalangalForest/map.bin'
BORDER = 'data/layouts/GalangalForest/border.bin'


def build():
    f = F.Forest().build(); f.grid(); warn = FM.dress(f, 2)
    seen = FM.reach(f)
    s = tslib.Sec(); g = tslib.general()
    src = {'gTileset_TosaReserve': tslib.Set('secondary/tosa_reserve'), 'gTileset_DrakeCamp': tslib.Set('secondary/drake_camp')}
    def mid(v):
        if isinstance(v, int):
            e, a = g.meta(v)
            if any(x & 1023 for x in e[4:]) and (a >> 12) != COVERED: return s.copy(g, v, ('cov', v), layer=COVERED)
            return v
        if v[0] == 'new': return s.picture(v[1], art.NEW[v[1]], 2)
        return s.copy(src[v[0]], v[1], v, layer=COVERED)
    H, W = F.H, F.W
    out = [[0] * W for _ in range(H)]
    ok = lambda x, y: (x, y) in seen
    wet = tslib.wet_metatiles()
    for y in range(H):
        for x in range(W):
            v = f.g[y][x]; m = mid(v)
            gen = v if isinstance(v, int) else None
            if isinstance(v, tuple) and v[0] == 'gTileset_TosaReserve': col, el = 0, 3            # the logs: walked over, not swum under
            elif gen is not None and gen in wet: col, el = 0, 1
            elif ok(x, y) or FM.walkable(f, x, y): col, el = 0, 3
            else: col, el = 1, 0
            out[y][x] = [m, col, el]
    # the gates' edge columns: arrow warps
    for (i, j), beh in ((f.gate_e, MB['MB_EAST_ARROW_WARP']), (f.gate_w, MB['MB_WEST_ARROW_WARP'])):
        x = 2 * i + 1 if i else 0
        for y in (2 * j, 2 * j + 1):
            out[y][x][0] = s.picture(('mouth_warp', beh), art.NEW['mouth3'], 2, behaviour=beh)
    tree = [mid(F.T_TL), mid(F.T_TR), mid(F.T_BL), mid(F.T_BR)]
    return f, s, out, tree, warn


def render_back(out, path):
    """draw the layout from the tileset files just written (the check that the install is what was drawn)"""
    sys.path.insert(0, os.path.join(tslib.ROOT, 'dev_scripts', 'kantu_falls'))
    import render as KR
    t = KR.TS('gTileset_Galangal')
    from PIL import Image
    H, W = len(out), len(out[0]); im = Image.new('RGBA', (W * 16, H * 16)); cache = {}
    for y in range(H):
        for x in range(W):
            m = out[y][x][0]
            if m not in cache: cache[m] = t.img(m).convert('RGBA')
            im.paste(cache[m], (x * 16, y * 16))
    im.save(path)


def write_layout(out, tree):
    L = tslib.layouts()
    for l in L['layouts']:
        if l and l['id'] == LAYOUT:
            l['width'], l['height'] = len(out[0]), len(out); l['secondary_tileset'] = 'gTileset_Galangal'
    open(os.path.join(tslib.ROOT, 'data', 'layouts', 'layouts.json'), 'w').write(json.dumps(L, indent=2) + '\n')
    tslib.write_bin(BIN, [[m | c << 10 | e << 12 for m, c, e in r] for r in out])
    tslib.write_bin(BORDER, [[tree[0] | 1 << 10, tree[1] | 1 << 10], [tree[2] | 1 << 10, tree[3] | 1 << 10]])


if __name__ == '__main__':
    f, s, out, tree, warn = build()
    print('prop warnings', warn)
    print('tiles %d (of 512), metatiles %d (of 512), palettes %s' % (len(s.tiles), len(s.mt), [i for i in range(6, 16) if s.pals[i]]))
    if '--write' in sys.argv:
        n = s.write(REL)
        tslib.register('Galangal', REL, 'Galangal Forest: covered copies of the woods trees, the Reserve logs, Drake Base Camp\'s tent, galangal, '
                       'the drying rack and the woods\' mouth. Written by dev_scripts/galangal/install_forest.py')
        write_layout(out, tree)
        render_back(out, os.path.join(tslib.ROOT, 'dev_scripts', 'galangal', 'mockups', 'check_forest.png'))
        print('wrote', REL, BIN)
