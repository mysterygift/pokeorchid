"""G15: Ashfall Cave, five floors inside Mirage Forest's volcano (mockups/volcano.py, the layout the owner approved 26 Dec), on General +
gTileset_Ashfall (a copy of gTileset_Cave in the brown rock, its lava, the sunk boulders and the footprints).

  1F   the mouth, a long winding cave                in from Mirage Forest East (77,8)
  B1F  the first boulder                             one river; the far bank opens at one square
  B2F  a bigger winding cave, lava in its bends
  B3F  two boulders, two rivers (round 3's room)      the dig (Old Amber) and the hole down
  B4F  Heatran's chamber                             the footprints wake it, with the Magma Stone

A boulder pushed onto lava sinks: its top is a stepping stone (src/holon_places.c, Ashfall_BoulderIntoLava).
"""
import common as C
import volcano as V

FLOORS = ['1F', 'B1F', 'B2F', 'B3F', 'B4F']
NAME = {f: 'AshfallCave_' + f for f in FLOORS}
MAPID = {f: 'MAP_ASHFALL_CAVE_' + f for f in FLOORS}
TRAINERS = {   # (floor, x, y): gfx, script, facing, sight
    ('1F', 9, 11): ('OBJ_EVENT_GFX_BLACK_BELT', 'AshfallCave_EventScript_Dax', 'MOVEMENT_TYPE_FACE_RIGHT', 3),
    ('1F', 28, 17): ('OBJ_EVENT_GFX_CAMPER', 'AshfallCave_EventScript_Tobin', 'MOVEMENT_TYPE_FACE_DOWN', 3),
    ('B2F', 18, 12): ('OBJ_EVENT_GFX_BLACK_BELT', 'AshfallCave_EventScript_Kade', 'MOVEMENT_TYPE_FACE_LEFT', 3),
    ('B2F', 31, 22): ('OBJ_EVENT_GFX_HIKER', 'AshfallCave_EventScript_Gorran', 'MOVEMENT_TYPE_FACE_UP', 3),
    ('B2F', 12, 26): ('OBJ_EVENT_GFX_PICNICKER', 'AshfallCave_EventScript_Sela', 'MOVEMENT_TYPE_FACE_RIGHT', 3),
}
NPCS = {('1F', 13, 23): ('OBJ_EVENT_GFX_HIKER', 'AshfallCave_EventScript_Hiker', 'MOVEMENT_TYPE_FACE_DOWN')}
ITEMS = {'1F': [(V.F1_ITEM, 'ITEM_FIRE_STONE', 'FLAG_ITEM_ASHFALL_CAVE_FIRE_STONE')],
         'B2F': [(V.B2F_ITEM, 'ITEM_MAX_ELIXIR', 'FLAG_ITEM_ASHFALL_CAVE_MAX_ELIXIR')],
         'B3F': [(V.FOSSIL, 'ITEM_OLD_AMBER', 'FLAG_ITEM_ASHFALL_CAVE_OLD_AMBER')]}
BOULDERS = {'B1F': V.B1F_BOULDERS, 'B3F': V.BOULDERS}
HEATRAN_FLAG = 'FLAG_TEMP_11'                # set on entering (B4F's ON_TRANSITION), so it's hidden; the stone wakes it


def links():
    """the warps on each floor, in order, and where each goes: 1F's mat and ladder; every lower floor's ladder up, then its way on"""
    w = {}
    for i, f in enumerate(FLOORS):
        ids, col, d, room, people, (a, b) = V.floor(f)
        up = ('MAP_HOLON_MIRAGE_FOREST_EAST', 0) if i == 0 else (MAPID[FLOORS[i - 1]], 1)
        w[f] = [C.warp(a[0], a[1], *up)]
        if b: w[f].append(C.warp(b[0], b[1], MAPID[FLOORS[i + 1]], 0))
    return w


def run():
    T = V.tileset(2)
    t, m = C.save_derived(T, 'ashfall'); print('gTileset_Ashfall', t, 'tiles', m, 'metatiles'); C.black_void('ashfall')
    C.register_secondary('Ashfall', 'ashfall', 'InitTilesetAnim_Cave', "Orchid G15: Ashfall Cave, a copy of gTileset_Cave (dev_scripts/g15_holon/inst_ashfall.py)")
    W = links()
    for f in FLOORS:
        ids, col, d, room, people, _ = V.floor(f)
        for nm, v in d.names.items():                               # each floor drew on its own copy: lay it in the shared tileset's numbers
            if v != T.names[nm]:
                ids = [[T.names[nm] if c == v else c for c in r] for r in ids]
        w, h = C.write_layout(NAME[f], ids, col, (V.VOID,) * 4)
        lid = 'LAYOUT_' + MAPID[f][4:]
        C.set_layout(lid, NAME[f], w, h, 'gTileset_General', 'gTileset_Ashfall')
        objs = []
        for k, (x, y) in enumerate(BOULDERS.get(f, [])):            # first, so their local ids are 1 and 2 (src/holon_places.c hides them by FLAG_TEMP_1, 2)
            objs.append(C.obj('OBJ_EVENT_GFX_PUSHABLE_BOULDER', x, y, 'EventScript_StrengthBoulder', 'FLAG_TEMP_%d' % (k + 1), 'MOVEMENT_TYPE_LOOK_AROUND', 3,
                              local='LOCALID_ASHFALL_BOULDER_%d' % (k + 1)))
        for (fl, x, y), (gfx, script, move, sight) in TRAINERS.items():
            if fl == f: objs.append(C.obj(gfx, x, y, script, '0', move, 3, 'TRAINER_TYPE_NORMAL', sight))
        for (fl, x, y), (gfx, script, move) in NPCS.items():
            if fl == f: objs.append(C.obj(gfx, x, y, script, '0', move, 3))
        for (x, y), item, flag in ITEMS.get(f, []): objs.append(C.item_ball(x, y, item, flag))
        bgs = []
        if f == 'B4F':
            hx, hy = V.HEATRAN_AT
            objs.append(C.obj('OBJ_EVENT_GFX_SPECIES(HEATRAN)', hx, hy, 'AshfallCave_EventScript_Footprints', HEATRAN_FLAG, 'MOVEMENT_TYPE_FACE_DOWN', 3,
                              local='LOCALID_ASHFALL_HEATRAN'))
            bgs.append(C.sign(hx, hy, 'AshfallCave_EventScript_Footprints', 'BG_EVENT_PLAYER_FACING_NORTH'))
        d_ = {'id': MAPID[f], 'name': NAME[f], 'layout': lid, 'music': 'MUS_RG_MT_MOON' if f != 'B4F' else 'MUS_SEALED_CHAMBER', 'region_map_section': 'MAPSEC_ASHFALL_CAVE',
              'requires_flash': False, 'weather': 'WEATHER_NONE', 'map_type': 'MAP_TYPE_UNDERGROUND', 'allow_cycling': False, 'allow_escaping': True,
              'allow_running': True, 'show_map_name': True, 'battle_scene': 'MAP_BATTLE_SCENE_NORMAL', 'connections': None,
              'object_events': objs, 'warp_events': W[f], 'coord_events': [], 'bg_events': bgs, 'region': 'REGION_HOENN'}
        C.write_map_json(NAME[f], d_)
        C.add_to_group('gMapGroup_Holon', NAME[f])
    # the metatiles its C needs: lava (the three upper banks), the lower banks and the sunk boulders
    return {'ASHFALL_LAVA_L': 0x365, 'ASHFALL_LAVA_M': 0x366, 'ASHFALL_LAVA_R': 0x367,
            'ASHFALL_SUNK_L': T.names['sunk0'], 'ASHFALL_SUNK_M': T.names['sunk1'], 'ASHFALL_SUNK_R': T.names['sunk2']}


if __name__ == '__main__':
    print(run())
