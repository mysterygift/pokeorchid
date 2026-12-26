"""G15: Holon Village as a stone-brick town on its own tileset, gTileset_HolonVillage (mockups/village.py, the owner's picks: grey
houses, V2 paving, its own tileset reached through the two gatehouses).

Nothing moves: every door, warp and person keeps its square. The houses grow a column west and a row north; the paths become
Rustboro's paving; lamps along the road; a fountain south of the tower; the strip of each field nearest the tower grey. The
connections to the forest and the lake go: the forest is through Route 302's gatehouse on the west edge, the lake down the path off
the south edge, onto the warp into the lake's gatehouse, as at Telok Town.
"""
import common as C
import village as V, kit as K

GATE_DOOR = (3, 38)
SOUTH = [(30, 71), (31, 71)]
SIGN_MOVES = {(3, 36): (5, 36)}                # the town sign stood where the gatehouse now is


def run():
    ids, people, S, P, c, w, nf = V.layout(2)
    h = len(ids); col = [[(c[y * w + x] >> 10 & 3, c[y * w + x] >> 12) for x in range(w)] for y in range(h)]
    solid = set()
    for _, x, y, _ in V.houses(c, w):
        for j in range(5):
            for i in range(5):
                if (x - 2 + i, y - 4 + j) != (x, y): solid.add((x - 2 + i, y - 4 + j))
    for x, y in V.LAMPS: solid |= {(x, y), (x, y - 1)}
    fx, fy = V.FOUNTAIN_AT; solid |= {(fx + i, fy + j) for i in range(3) for j in range(3)}
    gx, gy = V.GATE_AT
    for j, r in enumerate(P['gate']):
        for i, m in enumerate(r):
            if m is not None: solid.add((gx + i, gy + j))
    for x, y in solid: col[y][x] = (1, 0)
    # the way into the gatehouse: the ground beside it, as an arrow warp west; the way to the lake: the path's foot, arrow warps south
    x, y = GATE_DOOR; g = ids[y][x]
    ids[y][x] = S._meta(list(S.pair.meta(g)), S.pair.attr(g) & 0xff00 | 0x63, 'gatehouse', 'gate arrow (west)'); col[y][x] = (0, 0)
    for x, y in SOUTH:
        g = ids[y][x]
        ids[y][x] = S._meta(list(S.pair.meta(g)), S.pair.attr(g) & 0xff00 | 0x65, 'paving', 'south arrow %d' % x); col[y][x] = (0, 0)
    t, m = C.save_set(S, 'holon_village'); print('gTileset_HolonVillage', t, 'tiles', m, 'metatiles', S.report())
    C.register_secondary('HolonVillage', 'holon_village', 'InitTilesetAnim_Fortree',
                         "Orchid G15: Holon Village's stone-brick town, a copy of gTileset_Holon (dev_scripts/g15_holon/inst_village.py)")
    C.write_layout('HolonVillage', ids, col, (0xC6, 0xC7, 0xC7, 0xC6))
    C.set_layout('LAYOUT_HOLON_VILLAGE', 'HolonVillage', w, h, 'gTileset_General_Holon', 'gTileset_HolonVillage')
    d = C.base_json('data/maps/HolonVillage/map.json')
    d['connections'] = []
    d['warp_events'] += [C.warp(GATE_DOOR[0], GATE_DOOR[1], 'MAP_HOLON_VILLAGE_HOLON_MIRAGE_FOREST_GATEWAY', 0)]
    d['warp_events'] += [C.warp(x, y, 'MAP_HOLON_VILLAGE_HOLON_LAKE_GATEWAY', 0) for x, y in SOUTH]
    # Holon's own people (the owner, 26 Dec): no female Holon Farmer, so the Fieldworker stands in for her (the sprites session's pick)
    gfx = {'HolonVillage_EventScript_FarmerNw': 'OBJ_EVENT_GFX_HOLON_FARMER', 'HolonVillage_EventScript_FarmerN': 'OBJ_EVENT_GFX_HOLON_FARMER',
           'HolonVillage_EventScript_FarmerSe': 'OBJ_EVENT_GFX_HOLON_FIELDWORKER', 'HolonVillage_EventScript_Lass': 'OBJ_EVENT_GFX_LASS'}
    for o in d['object_events']:
        o['graphics_id'] = gfx.get(o['script'], o['graphics_id'])
    for b in d['bg_events']:
        if (b['x'], b['y']) in SIGN_MOVES: b['x'], b['y'] = SIGN_MOVES[b['x'], b['y']]
    C.write_map_json('HolonVillage', d)
    return d['warp_events']


if __name__ == '__main__':
    run()
