"""Phase G2: the diver's house, option B as the owner picked it (25 December): Corral City's grey-roofed house at the east
end of the Pokétopia Coast Road, by the beach (mockups/diver_house.png). The coast road's tileset was made from Corral
City's, so the house's metatiles are already there under the same numbers: this copies Corral City's blocks (8..13, 2..5)
to (29..34, 35..38), turns the two trees it stands among into grass, puts a door warp at (31, 38) and adds the interior,
PoketopiaCoastRoad_DiverHouse, on Corral City's own vanilla layout (LAYOUT_PACIFIDLOG_TOWN_HOUSE2). Run once; it refuses
to run twice.

usage: python3 dev_scripts/g2_moves/install_diver_house.py
"""
import json, os, struct, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
P = lambda *a: os.path.join(ROOT, *a)
NAME, ID = 'PoketopiaCoastRoad_DiverHouse', 'MAP_POKETOPIA_COAST_ROAD_DIVER_HOUSE'
HOUSE = (29, 35)                 # top left on the coast road
DOOR = (HOUSE[0] + 2, HOUSE[1] + 3)
GRASS = 0x3001                   # the coast road's plain grass, elevation 3
TREES = [(28, 35), (28, 36), (28, 37), (34, 34), (35, 34), (35, 35), (35, 36)]   # the tree squares the house leaves showing


def blocks(layout, w):
    b = open(P('data', 'layouts', layout, 'map.bin'), 'rb').read()
    return list(struct.unpack('<%dH' % (len(b) // 2), b)), w


def main():
    if os.path.exists(P('data', 'maps', NAME)):
        sys.exit(f'{NAME} is already in: nothing done')
    corral, cw = blocks('CorralCity', 44)
    coast, w = blocks('PoketopiaCoastRoad', 40)
    for x, y in TREES:
        coast[y * w + x] = GRASS
    for dy in range(4):
        for dx in range(6):
            coast[(HOUSE[1] + dy) * w + HOUSE[0] + dx] = corral[(2 + dy) * cw + 8 + dx]
    assert coast[DOOR[1] * w + DOOR[0]] & 0x3FF == 0x2DC, 'the door is not where it should be'
    open(P('data', 'layouts', 'PoketopiaCoastRoad', 'map.bin'), 'wb').write(struct.pack('<%dH' % len(coast), *coast))

    mp = P('data', 'maps', 'PoketopiaCoastRoad', 'map.json')
    m = json.load(open(mp, encoding='utf-8'))
    door_id = len(m['warp_events'])
    m['warp_events'].append({'x': DOOR[0], 'y': DOOR[1], 'elevation': 0, 'dest_map': ID, 'dest_warp_id': '0'})
    json.dump(m, open(mp, 'w', encoding='utf-8'), indent=2, ensure_ascii=False); open(mp, 'a').write('\n')

    os.makedirs(P('data', 'maps', NAME))
    house = {
        'id': ID, 'name': NAME, 'layout': 'LAYOUT_PACIFIDLOG_TOWN_HOUSE2', 'music': m['music'], 'region': 'REGION_HOENN',
        'region_map_section': m['region_map_section'], 'requires_flash': False, 'weather': 'WEATHER_NONE',
        'map_type': 'MAP_TYPE_INDOOR', 'allow_cycling': False, 'allow_escaping': False, 'allow_running': False,
        'show_map_name': False, 'battle_scene': 'MAP_BATTLE_SCENE_NORMAL', 'connections': None,
        'object_events': [{
            'graphics_id': 'OBJ_EVENT_GFX_MAN_4', 'x': 3, 'y': 5, 'elevation': 3, 'movement_type': 'MOVEMENT_TYPE_FACE_DOWN',
            'movement_range_x': 0, 'movement_range_y': 0, 'trainer_type': 'TRAINER_TYPE_NONE',
            'trainer_sight_or_berry_tree_id': '0', 'script': NAME + '_EventScript_Diver', 'flag': '0'}],
        'warp_events': [{'x': x, 'y': 8, 'elevation': 0, 'dest_map': 'MAP_POKETOPIA_COAST_ROAD', 'dest_warp_id': str(door_id)}
                        for x in (4, 5)],
        'coord_events': [], 'bg_events': []}
    hp = P('data', 'maps', NAME, 'map.json')
    json.dump(house, open(hp, 'w', encoding='utf-8'), indent=2, ensure_ascii=False); open(hp, 'a').write('\n')

    gp = P('data', 'maps', 'map_groups.json')
    g = json.load(open(gp, encoding='utf-8'))
    g['gMapGroup_BattlePark'].append(NAME)            # the coast road's own group
    json.dump(g, open(gp, 'w', encoding='utf-8'), indent=2, ensure_ascii=False); open(gp, 'a').write('\n')

    ep = P('data', 'event_scripts.s')
    s = open(ep, encoding='utf-8').read()
    anchor = '\t.include "data/maps/CorralCity_House4/scripts.inc"\n'
    assert anchor in s
    open(ep, 'w', encoding='utf-8').write(s.replace(anchor, anchor + f'\t.include "data/maps/{NAME}/scripts.inc"\n', 1))
    print('ok: house at', HOUSE, 'door', DOOR, 'warp', door_id)


main()
