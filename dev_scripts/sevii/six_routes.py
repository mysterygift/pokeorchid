"""S5: Six Island's Green Path, Outcast Island and Pattern Bush, back in their old places, and Altering Cave.

FireRed's maps left with 8ee39561d7. dev_scripts/voyages/sevii/frlg_translate.py draws them again in Sevii's own tiles, square for square, as it did for the
other routes; a few squares are put right by hand below. Altering Cave is Emerald's own copy of the same room, from before e397b2d374.
Run it once: afterwards the maps in data/layouts are the real ones.
usage: .venv/bin/python -B dev_scripts/sevii/six_routes.py
"""
import os, struct, subprocess, sys, tempfile
import kit as K
sys.path.insert(0, os.path.join(K.HERE, '..', 'voyages', 'sevii'))
import mock_batch3 as m3, frlg_translate as ft                        # noqa: E401,E402,F401 (m3 adds the Sevii tileset pair)

GRASS, TREE, SAND = 0x3001, (0x5D4, 0x5D5, 0x5DC, 0x5DD), 0x3124
NORTH, SOUTH = 0x33D1, 0x33D4                                         # grass you leave by
BOULDER = 0x4E2


def translated(name):
    out = tempfile.mkdtemp(); return [list(r) for r in ft.run([name], {name: 'sevii'}, out)[name][2]]


def green_path(g):
    for r in g: r[:] = [NORTH if v & 1023 == 0x3CE else v for v in r]
    # the sand by the east sign starts a square further on, clear of the trees
    for y, row in ((11, (GRASS, 0x3118, 0x3119, 0x311A)), (12, (0x31CF, 0x3128, 0x3129, 0x312A))): g[y][66:70] = row
    # the islet in the west: all sand, with two boulders
    for y in range(6, 12):
        for x in range(8, 18): g[y][x] = 0x1170
    for y in range(6, 12): g[y][9:17] = {6: [0x111B] + [0x111C] * 6 + [0x111D], 11: [0x112B] + [0x112C] * 6 + [0x112D]}.get(y, [0x1123] + [SAND] * 6 + [0x1125])
    g[8][11] = g[9][14] = BOULDER
    # the way out to sea in the west. FireRed has a bank there, level with the water, which Sevii's tiles don't: it's a small beach
    g[13][37] = 0x47B
    for y in (14, 15): g[y][36:42] = [0x1123] + [SAND] * 4 + [0x475]
    g[16][36:42] = [0x112B] + [0x112C] * 4 + [0x47B]; g[17][36:42] = [0x1170] * 5 + [0x1189]; g[18][37:42] = [0x1170] * 5


def pattern_bush(g):
    for x0 in (3, 54):
        g[26][x0:x0 + 3] = [SOUTH] * 3; g[27][x0:x0 + 3] = [0x3118, 0x3119, 0x311A]


def old(path): return subprocess.run(['git', '-C', K.ROOT, 'show', 'e397b2d374^:' + path], capture_output=True, check=True).stdout


if __name__ == '__main__':
    words = lambda b: struct.unpack('<%dH' % (len(b) // 2), b)                                                                   # noqa: E731
    sea = words(open(K.P('data/layouts/SixIsland_WaterPath/border.bin'), 'rb').read())
    for n, fix, border in (('GreenPath', green_path, sea), ('OutcastIsland', None, sea), ('PatternBush', pattern_bush, TREE)):
        g = translated('SixIsland_' + n)
        if fix: fix(g)
        K.layout('SixIsland_' + n, [v for r in g for v in r], len(g[0]), 'gTileset_General', 'gTileset_SeviiIslands', border)
    K.layout('SixIsland_AlteringCave', words(old('data/layouts/AlteringCave/map.bin')), 32, 'gTileset_General', 'gTileset_Cave', words(old('data/layouts/AlteringCave/border.bin')))
