"""G15: Holon Lake (mockups/lake.py): South Tosa Reserve's gatehouse on its north edge (to the village through the lake gateway), and the
pieces its scripts lay: the three tuned pillars and the two opened domes. Its squares and people otherwise stay as they are."""
import common as C
import lake as LK, kit as K

GATE_DOOR = (25, 6)


def run():
    ids, people, S, P = LK.layout('dim', 3)
    d0, w, h, c = LK.hr.load('HolonLake')
    col = [[(c[y * w + x] >> 10 & 3, c[y * w + x] >> 12) for x in range(w)] for y in range(h)]
    gx, gy = LK.GATE_AT
    for j, r in enumerate(P['gate_ns']):
        for i, m in enumerate(r):
            if m is not None: col[gy + j][gx + i] = (1, 0)
    x, y = GATE_DOOR; col[y][x] = (0, 0)
    for x, y in ((25, 7), (25, 8)): col[y][x] = (0, 3)
    for y in range(0, 4):                                          # the old path up to the edge, grown over
        for x in (30, 31): col[y][x] = (1, 0)
    C.write_layout('HolonLake', ids, col, (0xC6, 0xC7, 0xC7, 0xC6))
    d = C.base_json('data/maps/HolonLake/map.json')
    d['connections'] = []
    d['warp_events'] = [C.warp(GATE_DOOR[0], GATE_DOOR[1], 'MAP_HOLON_VILLAGE_HOLON_LAKE_GATEWAY', 1),
                        C.warp(LK.DOMES['west'][0], LK.DOMES['west'][1] + 1, 'MAP_HOLON_CRYSTAL_CAVE', 0),
                        C.warp(LK.DOMES['east'][0], LK.DOMES['east'][1] + 1, 'MAP_HOLON_DRAGONS_HOLLOW', 0)]
    # the pillars: one sign each, its own script; the Researcher by the west dome gives the Transceiver and the nudge
    pil = {(16, 33): 'Strong', (33, 33): 'Steady', (24, 19): 'Faint'}
    for b in d['bg_events']:
        if (b['x'], b['y']) in pil: b['script'] = 'HolonLake_EventScript_Pillar' + pil[b['x'], b['y']]
    d['object_events'].append(C.obj('OBJ_EVENT_GFX_HOLON_RESEARCHER', 9, 11, 'HolonLake_EventScript_DomeResearcher', '0', 'MOVEMENT_TYPE_FACE_LEFT'))
    C.write_map_json('HolonLake', d)
    consts = {'HOLON_PILLAR_LIT_TOP': P['pillar_lit'][0], 'HOLON_PILLAR_LIT_MID': P['pillar_lit'][1], 'HOLON_PILLAR_LIT_FOOT': P['pillar_lit'][2],
              'HOLON_PILLAR_TOP': 0x35E, 'HOLON_PILLAR_MID': 0x35F, 'HOLON_PILLAR_FOOT': 0x360,
              'HOLON_DOME_OPEN_TOP': P['dome_door'][0], 'HOLON_DOME_OPEN_FOOT': P['dome_door'][1]}
    for k, (x, y) in LK.DOMES.items():
        consts['HOLON_DOME_SEALED_TOP_' + k.upper()] = ids[y][x]; consts['HOLON_DOME_SEALED_FOOT_' + k.upper()] = ids[y + 1][x]
    return consts


if __name__ == '__main__':
    print(run())
