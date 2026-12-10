#!/usr/bin/env python3
"""Orchid snow: build the SnowTest map (gMapGroup_TrainTest) on gTileset_General_Snow + gTileset_SnowRoute.

A pine-ringed clearing under WEATHER_SNOW (light) with a sign, a boulder, tall grass and deep snow at every depth:
a shallow field with a deep core and a very deep heart (nested pieces), a plain deep field and a plain very
deep field. The south half (from row 11) switches to WEATHER_SNOW_HEAVY; row 10 switches back. The warp at (5, 6) is where the debug warp lands; walk east from it through every depth.

    python3 dev_scripts/snow_tileset/snow_test_map.py   # after snow_route.py; idempotent
"""
import json
import os
import struct

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))

W, H = 26, 20
GROUND, TALL_GRASS, SIGN, MOUND = 0x001, 0x00D, 0x01B, (0x083, 0x084, 0x08B, 0x08C)
TREE_TOP, TREE_MID, TREE_BOTTOM = (0x1D4, 0x1D5), (0x1DC, 0x1DD), (0x1E4, 0x1E5)
ELEV = 3

# gTileset_SnowRoute layout (snow_route.py): 13 pieces per field, fields in this order, from 0x200
PIECES = ['centre', 'n', 's', 'e', 'w', 'nw', 'ne', 'sw', 'se', 'inner_nw', 'inner_ne', 'inner_sw', 'inner_se']
FIELDS = [('shallow', None), ('deep', None), ('very_deep', None), ('deep', 'shallow'), ('very_deep', 'deep')]


def snow_metatile(depth, outside, piece):
    return 0x200 + FIELDS.index((depth, outside)) * len(PIECES) + PIECES.index(piece)


def piece_for(inside, x, y):
    """9-slice piece for cell x, y of a field (fields must be at least 2x2 everywhere)."""
    n, s, e, w = inside(x, y - 1), inside(x, y + 1), inside(x + 1, y), inside(x - 1, y)
    for ok, name in ((n or w, 'nw'), (n or e, 'ne'), (s or w, 'sw'), (s or e, 'se'),
                     (n, 'n'), (s, 's'), (e, 'e'), (w, 'w')):
        if not ok:
            return name
    for (dx, dy), name in (((-1, -1), 'inner_nw'), ((1, -1), 'inner_ne'), ((-1, 1), 'inner_sw'), ((1, 1), 'inner_se')):
        if not inside(x + dx, y + dy):
            return name
    return 'centre'


def build():
    grid = [[(GROUND, 0)] * W for _ in range(H)]

    def put(x, y, m, coll=0):
        grid[y][x] = (m, coll)

    # pine wall: 2 deep on every side
    for y in range(H):
        for x in range(W):
            if 2 <= x < W - 2 and 2 <= y < H - 2:
                continue
            row = TREE_TOP if y % 2 == 0 else (TREE_BOTTOM if y == H - 1 or y == 1 and 2 <= x < W - 2 else TREE_MID)
            put(x, y, row[x % 2], 1)
    put(4, 4, SIGN, 1)
    for i, m in enumerate(MOUND):
        put(17 + i % 2, 3 + i // 2, m, 1)
    for y in range(3, 7):
        for x in range(20, 23):
            put(x, y, TALL_GRASS)

    def field(depth, outside, x0, y0, x1, y1):
        inside = lambda x, y: x0 <= x <= x1 and y0 <= y <= y1
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                put(x, y, snow_metatile(depth, outside, piece_for(inside, x, y)))

    field('shallow', None, 7, 3, 14, 9)
    field('deep', 'shallow', 9, 4, 12, 8)
    field('very_deep', 'deep', 10, 5, 11, 7)
    field('deep', None, 16, 11, 22, 15)
    field('very_deep', None, 4, 12, 8, 15)
    return grid


def write_bins(grid):
    d = os.path.join(ROOT, 'data/layouts/SnowTest')
    os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, 'map.bin'), 'wb') as f:
        for row in grid:
            for m, coll in row:
                f.write(struct.pack('<H', m | coll << 10 | ELEV << 12))
    with open(os.path.join(d, 'border.bin'), 'wb') as f:
        for m in (TREE_TOP[0], TREE_TOP[1], TREE_MID[0], TREE_MID[1]):
            f.write(struct.pack('<H', m))


def insert_once(path, marker, anchor, text, before=False):
    s = open(path).read()
    if marker in s:
        return
    i = s.index(anchor)
    s = s[:i] + text + s[i:] if before else s[:i + len(anchor)] + text + s[i + len(anchor):]
    open(path, 'w').write(s)


LAYOUT = '''    {
      "id": "LAYOUT_SNOW_TEST",
      "name": "SnowTest_Layout",
      "width": %d,
      "height": %d,
      "primary_tileset": "gTileset_General_Snow",
      "secondary_tileset": "gTileset_SnowRoute",
      "border_filepath": "data/layouts/SnowTest/border.bin",
      "blockdata_filepath": "data/layouts/SnowTest/map.bin",
      "layout_version": "emerald"
    },
''' % (W, H)

MAP = {
    "id": "MAP_SNOW_TEST",
    "name": "SnowTest",
    "layout": "LAYOUT_SNOW_TEST",
    "music": "MUS_ROUTE113",
    "region": "REGION_HOENN",
    "region_map_section": "MAPSEC_FRIGO_CAVE",
    "requires_flash": False,
    "weather": "WEATHER_SNOW",
    "map_type": "MAP_TYPE_ROUTE",
    "allow_cycling": True,
    "allow_escaping": False,
    "allow_running": True,
    "show_map_name": False,
    "battle_scene": "MAP_BATTLE_SCENE_NORMAL",
    "connections": None,
    "object_events": [],
    "warp_events": [{"x": 5, "y": 6, "elevation": 0, "dest_map": "MAP_SNOW_TEST", "dest_warp_id": "0"}],
    # crossing row 11 southward brings on heavy snow; row 10 northward, the light snow again
    "coord_events": [{"type": "weather", "x": x, "y": y, "elevation": 3,
                      "weather": "COORD_EVENT_WEATHER_SNOW" if y == 10 else "COORD_EVENT_WEATHER_SNOW_HEAVY"}
                     for y in (10, 11) for x in range(2, W - 2)],
    "bg_events": [{"type": "sign", "x": 4, "y": 4, "elevation": 0,
                   "player_facing_dir": "BG_EVENT_PLAYER_FACING_NORTH", "script": "SnowTest_EventScript_Sign"}],
}

SCRIPTS = '''// Orchid snow test map (dev_scripts/snow_tileset/snow_test_map.py): deep snow at every depth under WEATHER_SNOW.

mapscripts SnowTest_MapScripts {}

script SnowTest_EventScript_Sign {
    msgbox(format("Snow test field. East: shallow, deep, then very deep snow. South: heavy snow, a very deep bank and a deep drift."), MSGBOX_SIGN)
    end
}
'''

MONS = [('SNORUNT', 10, 12), ('SWINUB', 10, 12), ('SNOVER', 10, 12), ('SPHEAL', 10, 12), ('SNOM', 10, 12),
        ('CUBCHOO', 10, 12), ('SNORUNT', 11, 13), ('SWINUB', 11, 13), ('VANILLITE', 11, 13), ('BERGMITE', 11, 13),
        ('SNEASEL', 12, 14), ('DELIBIRD', 12, 14)]


def encounters():
    mons = ',\n'.join('''              {
                "min_level": %d,
                "max_level": %d,
                "species": "SPECIES_%s"
              }''' % (lo, hi, sp) for sp, lo, hi in MONS)
    return '''        {
          "map": "MAP_SNOW_TEST",
          "base_label": "gSnowTest",
          "land_mons": {
            "encounter_rate": 20,
            "mons": [
%s
            ]
          }
        },
''' % mons


def main():
    write_bins(build())
    d = os.path.join(ROOT, 'data/maps/SnowTest')
    os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, 'map.json'), 'w') as f:
        json.dump(MAP, f, indent=2)
        f.write('\n')
    with open(os.path.join(d, 'scripts.pory'), 'w') as f:
        f.write(SCRIPTS)
    insert_once(os.path.join(ROOT, 'data/layouts/layouts.json'), 'LAYOUT_SNOW_TEST',
                '    {\n      "id": "LAYOUT_TOSA_RAIL_CONCOURSE"', LAYOUT, before=True)
    insert_once(os.path.join(ROOT, 'data/maps/map_groups.json'), '"SnowTest"',
                '    "ColdStorageTestOutside"', ',\n    "SnowTest"')
    insert_once(os.path.join(ROOT, 'data/event_scripts.s'), 'data/maps/SnowTest/scripts.inc',
                '\t.include "data/maps/ColdStorageTestOutside/scripts.inc"\n',
                '\t.include "data/maps/SnowTest/scripts.inc"\n')
    insert_once(os.path.join(ROOT, 'src/data/wild_encounters.json'), 'MAP_SNOW_TEST',
                '        {\n          "map": "MAP_SOUTHTOSARESERVE"', encounters(), before=True)
    print('SnowTest: %dx%d' % (W, H))


if __name__ == '__main__':
    main()
