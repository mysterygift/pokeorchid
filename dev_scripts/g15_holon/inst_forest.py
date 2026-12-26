"""G15: Mirage Forest as four maps of 80 x 56 (mockups/forest.py, the owner's round 4), its weather, and gTileset_Holon.

  SW  HolonMirageForest          today's map, the landing (Stern at (3,28))
  NW  HolonMirageForest_North    the lagoon and the Cursed Shrine, the Power Spot, the north trail
  NE  HolonMirageForest_East     the gully and the Power Tree, the hills, the volcano, the gatehouse to the village
  SE  HolonMirageForest_South    the coral coast and the south woods

The weather (VAR_HOLON_FOREST_WEATHER: 0 clear, 1 sun, 2 rain, 3 hail) is the Adventurer's, at the camp. Each weather's squares, where they
differ from clear weather's, go in src/data/holon_forest_weather.h, which Holon_ForestWeather() lays when a forest map loads.
"""
import common as C
import forest as F, kit as K

WEATHERS = ('clear', 'sun', 'rain', 'hail')
MAPID = {'SW': 'MAP_HOLON_MIRAGE_FOREST', 'NW': 'MAP_HOLON_MIRAGE_FOREST_NORTH', 'NE': 'MAP_HOLON_MIRAGE_FOREST_EAST', 'SE': 'MAP_HOLON_MIRAGE_FOREST_SOUTH'}
NAME = {'SW': 'HolonMirageForest', 'NW': 'HolonMirageForest_North', 'NE': 'HolonMirageForest_East', 'SE': 'HolonMirageForest_South'}
LAYOUT = {k: 'LAYOUT_' + v[4:] for k, v in MAPID.items()}
TREES = (0xC6, 0xC7, 0xC7, 0xC6)
OPPOSITE = {'up': 'down', 'down': 'up', 'left': 'right', 'right': 'left'}

# the people (world squares, from the mockup), as the game's objects: gfx, script, movement, trainer
PEOPLE = {
    'adventurer':   ((17, 81), 'OBJ_EVENT_GFX_EXPERT_M', 'HolonForest_EventScript_Adventurer', 'MOVEMENT_TYPE_FACE_DOWN', None),
    'castform':     ((18, 81), 'OBJ_EVENT_GFX_SPECIES(CASTFORM)', 'HolonForest_EventScript_Castform', 'MOVEMENT_TYPE_FACE_DOWN', None),
    'camper_n':     ((40, 22), 'OBJ_EVENT_GFX_CAMPER', 'HolonForest_EventScript_CamperNorth', 'MOVEMENT_TYPE_WANDER_AROUND', None),
    'researcher_g': ((100, 10), 'OBJ_EVENT_GFX_HOLON_RESEARCHER', 'HolonMirageForest_EventScript_Researcher2', 'MOVEMENT_TYPE_FACE_LEFT', 3),
    'hiker':        ((133, 17), 'OBJ_EVENT_GFX_HIKER', 'HolonForest_EventScript_Hiker', 'MOVEMENT_TYPE_FACE_LEFT', 4),
    'fisherman':    ((60, 103), 'OBJ_EVENT_GFX_FISHERMAN', 'HolonForest_EventScript_Fisherman', 'MOVEMENT_TYPE_FACE_DOWN', None),
    'picnicker':    ((46, 93), 'OBJ_EVENT_GFX_PICNICKER', 'HolonForest_EventScript_Picnicker', 'MOVEMENT_TYPE_FACE_RIGHT', 3),
    'bug_catcher':  ((151, 72), 'OBJ_EVENT_GFX_BUG_CATCHER', 'HolonForest_EventScript_BugCatcher', 'MOVEMENT_TYPE_FACE_LEFT', 3),
    'researcher_s': ((128, 66), 'OBJ_EVENT_GFX_HOLON_RESEARCHER', 'HolonMirageForest_EventScript_Researcher1', 'MOVEMENT_TYPE_FACE_DOWN', 4),
    'camper_e':     ((96, 36), 'OBJ_EVENT_GFX_CAMPER', 'HolonForest_EventScript_CamperEast', 'MOVEMENT_TYPE_FACE_DOWN', None),
    'lass':         ((124, 92), 'OBJ_EVENT_GFX_LASS', 'HolonMirageForest_EventScript_Lass', 'MOVEMENT_TYPE_WANDER_AROUND', None),
    'black_belt':   ((40, 46), 'OBJ_EVENT_GFX_BLACK_BELT', 'HolonForest_EventScript_BlackBelt', 'MOVEMENT_TYPE_FACE_DOWN', 3),
}
# the item balls: square, item, flag (claimed in claim_flags)
ITEMS = [((74, 80), 'ITEM_RARE_CANDY', 'FLAG_ITEM_HOLON_FOREST_RARE_CANDY'), ((138, 11), 'ITEM_LEAF_STONE', 'FLAG_ITEM_HOLON_FOREST_LEAF_STONE'),
         ((55, 25), 'ITEM_PP_MAX', 'FLAG_ITEM_HOLON_FOREST_PP_MAX'), ((15, 9), 'ITEM_NEVER_MELT_ICE', 'FLAG_ITEM_HOLON_FOREST_NEVER_MELT_ICE'),
         ((152, 42), 'ITEM_FULL_RESTORE', 'FLAG_ITEM_HOLON_FOREST_FULL_RESTORE'), ((62, 52), 'ITEM_BIG_ROOT', 'FLAG_ITEM_HOLON_FOREST_BIG_ROOT'),
         ((112, 66), 'ITEM_MYSTIC_WATER', 'FLAG_ITEM_HOLON_FOREST_MYSTIC_WATER'), ((24, 102), 'ITEM_STAR_PIECE', 'FLAG_ITEM_HOLON_FOREST_STAR_PIECE')]
FREE_ITEM_FLAGS = ['FLAG_ITEM_ROUTE_119_SUPER_REPEL', 'FLAG_ITEM_ROUTE_119_ZINC', 'FLAG_ITEM_ROUTE_119_ELIXIR_1', 'FLAG_ITEM_ROUTE_119_LEAF_STONE',
                   'FLAG_ITEM_ROUTE_119_RARE_CANDY', 'FLAG_ITEM_ROUTE_119_HYPER_POTION_1', 'FLAG_ITEM_ROUTE_120_NUGGET', 'FLAG_ITEM_ROUTE_120_FULL_HEAL']
SIGNS = [((19, 81), 'HolonMirageForest_EventScript_Sign')]
# warps out of the forest, world squares -> where they go (map, warp id). The Strange Cave's two doors, the volcano, the gatehouse
WARPS = [((16, 10), 'MAP_HOLON_STRANGE_CAVE', 0), ((52, 18), 'MAP_HOLON_STRANGE_CAVE', 1), (F.VOLCANO_CAVE, 'MAP_ASHFALL_CAVE_1F', 0),
         ((156, 26), 'MAP_HOLON_VILLAGE_HOLON_MIRAGE_FOREST_GATEWAY', 1)]
LANDING_Y = 28


def named(S, name):
    return next(m for m, (g, n) in S.new_meta.items() if n == name)


def doors(S, ids):
    """the dome doorway's foot is a door you walk into (both domes, here and at the lake); the gatehouse's way in is the ground
    beside it as an arrow warp, as at Timah City"""
    m = named(S, 'dome_door_1'); S.s.attr[m - 512] = S.s.attr[m - 512] & 0xff00 | 0x60
    x, y = 156, 26; g = ids[y][x]
    arrow = S._meta(list(S.pair.meta(g)), S.pair.attr(g) & 0xff00 | 0x62, 'gatehouse', 'gate arrow (east)')
    ids[y][x] = arrow


def lay():
    out = {}
    for w in WEATHERS:
        ids, col, people, tags, S = F.layout(w)
        doors(S, ids)
        jy = F.LANDING[1]                                         # the jetty, as today's: the ship on the sea, the planks raised (4), a step down (0)
        for y in (jy, jy + 1):
            for x in range(0, 3): ids[y][x] = K.SEA; col[y][x] = (0, 1)
            ids[y][3] = 0x216 if y == jy else 0x21E
            for x in (4, 5): ids[y][x] = 0x210 if y == jy else 0x218
            for x in range(3, 6): col[y][x] = (0, 4)
            col[y][6] = (0, 0)
        for (x, y), *_ in WARPS: col[y][x] = (0, 0)
        out[w] = ids, col, people, tags, S
    return out


def local(x, y):
    k, a, b = F.local(x, y); return k, a, b


def crop(g, k):
    x0, y0, w, h = F.MAPS[k]; return [r[x0:x0 + w] for r in g[y0:y0 + h]]


def weather_table(L):
    ids0, col0 = L['clear'][:2]; rows = []
    for wi, w in enumerate(WEATHERS):
        if w == 'clear': continue
        ids, col = L[w][:2]
        for y in range(F.H):
            for x in range(F.W):
                if (ids[y][x], col[y][x]) != (ids0[y][x], col0[y][x]):
                    k, a, b = local(x, y); rows.append((k, wi, a, b, C.cell(ids[y][x], col[y][x]), C.cell(ids0[y][x], col0[y][x])))
    text = ['// G15: Mirage Forest\'s squares in each weather, where they differ from clear weather (dev_scripts/g15_holon/inst_forest.py writes this)',
            'static const struct HolonForestCell sHolonForestWeather[] =', '{']
    for k, wi, a, b, c, c0 in rows:
        text.append('    {MAP_NUM(%s), %d, %d, %d, 0x%04X, 0x%04X},' % (MAPID[k], wi, a, b, c, c0))
    text += ['};', '']
    C.write_c('src/data/holon_forest_weather.h', '\n'.join(text))
    return len(rows)


def objects(L):
    people = {k: [] for k in F.MAPS}; signs = {k: [] for k in F.MAPS}; warps = {k: [] for k in F.MAPS}
    for (x, y), gfx, script, move, sight in PEOPLE.values():
        k, a, b = local(x, y)
        o = C.obj(gfx, a, b, script, '0', move, 3, 'TRAINER_TYPE_NORMAL' if sight else 'TRAINER_TYPE_NONE', sight or 0,
                  1 if 'WANDER' in move else 0, 1 if 'WANDER' in move else 0)
        people[k].append(o)
    for (x, y), item, flag in ITEMS:
        k, a, b = local(x, y); people[k].append(C.item_ball(a, b, item, flag))
    for (x, y), script in SIGNS:
        k, a, b = local(x, y); signs[k].append(C.sign(a, b, script))
    for (x, y), dest, wid in WARPS:
        k, a, b = local(x, y); warps[k].append(C.warp(a, b, dest, wid))
    return people, signs, warps


def connections():
    out = {k: [] for k in F.MAPS}
    for a, side, b in F.JOINS:
        out[a].append({'map': MAPID[b], 'offset': 0, 'direction': side})
        out[b].append({'map': MAPID[a], 'offset': 0, 'direction': OPPOSITE[side]})
    return out


def run():
    L = lay()
    ids, col, _, _, S = L['clear']
    t, m = C.save_set(S, 'holon'); print('gTileset_Holon', t, 'tiles', m, 'metatiles', S.report())
    conn = connections(); people, signs, warps = objects(L)
    old = C.base_json('data/maps/HolonMirageForest/map.json')
    for k in F.MAPS:
        x0, y0, w, h = F.MAPS[k]
        C.write_layout(NAME[k], crop(ids, k), crop(col, k), TREES)
        C.set_layout(LAYOUT[k], NAME[k], w, h, 'gTileset_General_Holon', 'gTileset_Holon')
        d = {'id': MAPID[k], 'name': NAME[k], 'layout': LAYOUT[k], **{q: old[q] for q in ('music', 'region_map_section', 'requires_flash', 'weather', 'map_type',
             'allow_cycling', 'allow_escaping', 'allow_running', 'show_map_name', 'battle_scene')}, 'connections': conn[k]}
        objs = people[k]
        if k == 'SW':                                            # the ship and Stern, as G14 left them, at the new landing
            keep = [o for o in old['object_events'] if o.get('local_id') in ('LOCALID_HOLON_BOAT', 'LOCALID_HOLON_STERN')]
            for o in keep: o['y'] = LANDING_Y
            objs = keep + objs
        d.update({'object_events': objs, 'warp_events': warps[k], 'coord_events': [], 'bg_events': signs[k], 'region': old.get('region', 'REGION_HOENN')})
        C.write_map_json(NAME[k], d)
        if k != 'SW': C.add_to_group('gMapGroup_Holon', NAME[k], after='HolonMirageForest' if k == 'NW' else NAME[{'NE': 'NW', 'SE': 'NE'}[k]])
    n = weather_table(L); print('weather squares', n)
    return L


if __name__ == '__main__':
    run()
