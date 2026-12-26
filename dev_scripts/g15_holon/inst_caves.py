"""G15: the caves under Holon Lake's two domes and the Strange Cave behind the Cursed Shrine (mockups/caves.py), each on General + its own
copy of gTileset_Cave. The crystal cave's beams, crystals and target, and the hollow's bands and lodestones, are laid by
src/holon_places.c from the metatiles this writes to include/constants/holon_places.h."""
import common as C
import caves as CV
import cavern as CA

CAVES = {   # map, layout folder, tileset (symbol, folder), mapsec, music
    'crystal': ('HolonCrystalCave', ('HolonCrystal', 'holon_crystal'), 'MAPSEC_HOLON_LAKE', 'MUS_SEALED_CHAMBER'),
    'hollow': ('HolonDragonsHollow', ('HolonHollow', 'holon_hollow'), 'MAPSEC_HOLON_LAKE', 'MUS_SEALED_CHAMBER'),
    'strange': ('HolonStrangeCave', ('HolonStrange', 'holon_strange'), 'MAPSEC_MIRAGE_FOREST', 'MUS_CAVE_OF_ORIGIN'),
}


def mapid(name):
    import re
    return 'MAP_' + re.sub(r'(?<!^)(?=[A-Z])', '_', name).upper()


def header(name, sec, music):
    return {'id': mapid(name), 'name': name, 'layout': 'LAYOUT_' + mapid(name)[4:], 'music': music, 'region_map_section': sec, 'requires_flash': False,
            'weather': 'WEATHER_NONE', 'map_type': 'MAP_TYPE_UNDERGROUND', 'allow_cycling': False, 'allow_escaping': True, 'allow_running': True,
            'show_map_name': True, 'battle_scene': 'MAP_BATTLE_SCENE_NORMAL', 'connections': None, 'region': 'REGION_HOENN'}


def install(key, ids, col, d, objects, warps, bgs):
    name, (sym, folder), sec, music = CAVES[key]
    t, m = C.save_derived(d, folder); print(sym, t, 'tiles', m, 'metatiles'); C.black_void(folder)
    C.register_secondary(sym, folder, 'InitTilesetAnim_Cave', 'Orchid G15: %s, a copy of gTileset_Cave (dev_scripts/g15_holon/inst_caves.py)' % name)
    w, h = C.write_layout(name, ids, col, (0x200, 0x200, 0x200, 0x200))      # rock round the edge: the cave's own black
    C.set_layout('LAYOUT_' + mapid(name)[4:], name, w, h, 'gTileset_General', 'gTileset_' + sym)
    C.write_map_json(name, {**header(name, sec, music), 'object_events': objects, 'warp_events': warps, 'coord_events': [], 'bg_events': bgs})
    C.add_to_group('gMapGroup_Holon', name)


def crystal():
    out, col, d, room, pz, goal = CV.crystal_cave(2)
    ids = out['start'][0]
    # beams are laid by the game, so the map has the bare floor where they run and the crystals in their starting poses
    floor = CA.SKIN['pale']['floor']
    for name in ('beam_v', 'beam_h'):
        m = d.names.get(name)
        for y, r in enumerate(ids):
            for x, v in enumerate(r):
                if v == m: ids[y][x] = room.cells()[0][y][x]
    mat = (15, 24)
    objs = []                                                               # the Holon Fossil comes loose when the light reaches the crystal (its script)
    bgs = [C.sign(x, y, 'HolonCrystalCave_EventScript_Crystal%d' % int(n[1:]), 'BG_EVENT_PLAYER_FACING_ANY') for (x, y), (_, n) in sorted(pz.items(), key=lambda q: q[1][1])]
    bgs += [C.sign(25, 3, 'HolonCrystalCave_EventScript_Carving', 'BG_EVENT_PLAYER_FACING_NORTH')]
    bgs += [C.sign(goal[0] + i, goal[1] + j, 'HolonCrystalCave_EventScript_BigCrystal') for i in (0, 1) for j in (0, 1)]
    install('crystal', ids, col, d, objs, [C.warp(*mat, 'MAP_HOLON_LAKE', 1)], bgs)
    k = {'HOLON_CRYSTAL_BEAM_V': d.names['beam_v'], 'HOLON_CRYSTAL_BEAM_H': d.names['beam_h'], 'HOLON_CRYSTAL_FLOOR': floor}
    for key in ('prisms0', 'prisms1', 'prismb0', 'prismb1'): k['HOLON_CRYSTAL_' + key.upper()] = d.names[key]
    for ok in (0, 1):
        for i in (0, 1):
            for j in (0, 1): k['HOLON_CRYSTAL_TARGET%d_%d_%d' % (ok, i, j)] = d.names['target%d_%d_%d' % (ok, i, j)]
    return k, pz, goal


def hollow():
    out, col, d, room, bands, stones = CV.hollow(2)
    ids = out['A'][0]
    objs = []
    bgs = [C.sign(x, y, 'HolonDragonsHollow_EventScript_Lodestone') for x, y in stones]
    bgs += [C.sign(14, 3, 'HolonDragonsHollow_EventScript_Carving', 'BG_EVENT_PLAYER_FACING_NORTH'),
            C.sign(18, 3, 'HolonDragonsHollow_EventScript_Cable', 'BG_EVENT_PLAYER_FACING_NORTH')]
    install('hollow', ids, col, d, objs, [C.warp(16, 26, 'MAP_HOLON_LAKE', 2)], bgs)
    k = {}
    for dd, mb in (('n', 0x42), ('s', 0x43), ('e', 0x40), ('w', 0x41)):
        m = d.names.get('mag_' + dd)
        if m is None: m = d.add('mag_' + dd, CA.SKIN['brown']['floor'], CV.magnetite(2, dd).rows(), 12)
        d.at[m - 512] = d.at[m - 512] & 0xff00 | mb; k['HOLON_MAG_' + dd.upper()] = m
    k['HOLON_LODE_A'] = d.names['lodeA']; k['HOLON_LODE_B'] = d.names['lodeB']
    C.save_derived(d, CAVES['hollow'][1][1])                       # again, with the bands' pull in their behaviours
    C.black_void(CAVES['hollow'][1][1])
    return k, bands, stones


def strange():
    ids, col, d, room = CV.strange_cave(2)
    warps = [C.warp(7, 12, 'MAP_HOLON_MIRAGE_FOREST_NORTH', 0), C.warp(26, 12, 'MAP_HOLON_MIRAGE_FOREST_NORTH', 1)]
    install('strange', ids, col, d, [], warps, [])


def run():
    k1, pz, goal = crystal(); k2, bands, stones = hollow(); strange()
    return {**k1, **k2}, pz, goal, bands, stones


if __name__ == '__main__':
    print(run()[0])
