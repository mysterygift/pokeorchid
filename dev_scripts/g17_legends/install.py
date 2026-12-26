"""SUPERSEDED 26 December: the crater is now drawn by crater2.py and installed by install_crater2.py on its own tileset
(gTileset_MeteorCrater, 26 x 26). This script still holds the flags and the Wish Tag edits, which are done; never rerun it with
--write (it refuses once installed.json says the meteorite moved).

G17 install: the crater off Ruin Valley (map, layout, meteorite tiles), Ruin Valley's warp, the Wish Tag's item slot, the claimed flags
and the no-catching switch. The scripts (.pory) are written by hand; this writes only data and headers.

    .venv/bin/python -B dev_scripts/g17_legends/install.py [--meteor v1|v2] [--write]

Without --write it only says what it would do. It is safe to rerun after editing the map in Porymap only if you rerun with the same
meteor: it rewrites SixIsland_MeteorCrater's map.bin from crater_map.py (so Porymap edits to the crater are lost; the map.json events
are kept). It never touches Ruin Valley's map.bin. To swap V1/V2 after the owner picks: rerun with --meteor and --write; the
meteorite's metatile slots are reused (installed.json remembers them).
"""
import json, os, re, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import crater_map as C                     # noqa: E402
import meteor as M                         # noqa: E402

WRITE = '--write' in sys.argv
METEOR = sys.argv[sys.argv.index('--meteor') + 1] if '--meteor' in sys.argv else 'v2'
P = lambda *a: os.path.join(ROOT, *a)
TS = P('data/tilesets/secondary/sevii_islands')
NAME = 'SixIsland_MeteorCrater'
MAPID, LAYOUTID = 'MAP_SIX_ISLAND_METEOR_CRATER', 'LAYOUT_SIX_ISLAND_METEOR_CRATER'
STATE = os.path.join(HERE, 'installed.json')
AVOID_TILES = set(range(128, 160)) | set(range(448, 452))      # InitTilesetAnim_Rustboro writes these secondary tiles
SAND_ATTR = None


def rd(f): return open(P(f), encoding='utf-8').read()


def wr(f, t):
    if WRITE:
        os.makedirs(os.path.dirname(P(f)), exist_ok=True)
        open(P(f), 'w', encoding='utf-8', newline='').write(t)
    print(('wrote ' if WRITE else 'would write ') + f)


def state():
    return json.load(open(STATE)) if os.path.exists(STATE) else {}


# ------------------------------------------------------------------ the meteorite's tiles and metatiles
def pack_meteor():
    a = M.v1() if METEOR == 'v1' else M.v2()
    cells = M.CENTRE if METEOR == 'v1' else M.RING
    st = state()
    im = Image.open(os.path.join(TS, 'tiles.png'))
    assert im.mode == 'P'
    tw = im.width // 8
    px = im.load()
    meta = bytearray(open(os.path.join(TS, 'metatiles.bin'), 'rb').read())
    attr = bytearray(open(os.path.join(TS, 'metatile_attributes.bin'), 'rb').read())
    gattr = open(P('data/tilesets/primary/general/metatile_attributes.bin'), 'rb').read()
    sand_attr = struct.unpack_from('<H', gattr, C.SAND * 2)[0]
    # free up what an earlier install used, then find room
    for t in st.get('tiles', []):
        for y in range(8):
            for x in range(8):
                px[(t % tw) * 8 + x, (t // tw) * 8 + y] = 0
    for m in st.get('metatiles', []):
        meta[(m - 512) * 16:(m - 512) * 16 + 16] = bytes(16)
        struct.pack_into('<H', attr, (m - 512) * 2, 0)
    entries = struct.unpack('<%dH' % (len(meta) // 2), bytes(meta))
    reft = {e & 0x3FF for e in entries}
    blank = lambda t: all(px[(t % tw) * 8 + x, (t // tw) * 8 + y] & 15 == 0 for x in range(8) for y in range(8))
    free_t = [t for t in range(1, 512) if t not in AVOID_TILES and blank(t) and 512 + t not in reft]
    used_m = set()
    for l in json.load(open(P('data/layouts/layouts.json')))['layouts']:
        if l.get('secondary_tileset') != 'gTileset_SeviiIslands' or l['id'] == LAYOUTID: continue
        for f in (l['blockdata_filepath'], l['border_filepath']):
            d = open(P(f), 'rb').read()
            used_m |= {v & 0x3FF for v in struct.unpack('<%dH' % (len(d) // 2), d)}
    free_m = [512 + i for i in range(512) if meta[i * 16:i * 16 + 16] == bytes(16) and 512 + i not in used_m]
    # the general tiles, for reuse (plain sand quads stay General's)
    gim = Image.open(P('data/tilesets/primary/general/tiles.png'))
    gpx, gw = gim.load(), gim.width // 8
    known = {}

    def key_forms(t):
        return [(t, 0), (tuple(r[::-1] for r in t), 1), (t[::-1], 2), (tuple(r[::-1] for r in t[::-1]), 3)]
    for n in (264, 280):                                        # sand 0x124's two tiles, palette 5
        t = tuple(tuple(gpx[(n % gw) * 8 + x, (n // gw) * 8 + y] & 15 for x in range(8)) for y in range(8))
        for k, f in key_forms(t): known.setdefault(k, (n, f))
    new_tiles, ids, newmeta = [], {}, []
    for cx, cy in cells:
        ent = []
        for q in range(4):
            x0, y0 = cx * 16 + (q % 2) * 8, cy * 16 + (q // 2) * 8
            t = tuple(tuple(a.px[y0 + y][x0 + x] for x in range(8)) for y in range(8))
            if t not in known:
                n = free_t.pop(0)
                new_tiles.append(n)
                for y in range(8):
                    for x in range(8):
                        px[(n % tw) * 8 + x, (n // tw) * 8 + y] = t[y][x]
                for k, f in key_forms(t): known.setdefault(k, (512 + n, f))
            n, f = known[t]
            ent.append(n | (f << 10) | (M.PAL << 12))
        m = free_m.pop(0)
        newmeta.append(m)
        e = ent + [0, 0, 0, 0]
        struct.pack_into('<8H', meta, (m - 512) * 16, *e)
        struct.pack_into('<H', attr, (m - 512) * 2, sand_attr)
        ids[cx, cy] = m
    print('meteor %s: %d new tiles, %d metatiles; %d tiles and %d metatiles still free' % (METEOR, len(new_tiles), len(newmeta), len(free_t), len(free_m)))
    if WRITE:
        im.save(os.path.join(TS, 'tiles.png'), bits=4)
        open(os.path.join(TS, 'metatiles.bin'), 'wb').write(meta)
        open(os.path.join(TS, 'metatile_attributes.bin'), 'wb').write(attr)
        json.dump({'meteor': METEOR, 'tiles': new_tiles, 'metatiles': newmeta,
                   'cells': {'%d,%d' % k: v for k, v in ids.items()}}, open(STATE, 'w'), indent=1)
    return ids


# ------------------------------------------------------------------ the crater's layout, map, group and include
def crater(ids):
    g = C.grid()
    for (cx, cy), m in ids.items():
        g[C.METEOR[1] - 1 + cy][C.METEOR[0] - 1 + cx] = m
    solid = C.solid()
    cells = []
    for y in range(C.H):
        for x in range(C.W):
            v = g[y][x]
            col = 1 if (x, y) in solid else 0
            if (x, y) == C.MOUTH: col = 0
            cells.append(v | (col << 10) | (3 << 12))      # elevation 3, as Ruin Valley's ground
    d = 'data/layouts/' + NAME
    if WRITE:
        os.makedirs(P(d), exist_ok=True)
        open(P(d, 'map.bin'), 'wb').write(struct.pack('<%dH' % len(cells), *cells))
        open(P(d, 'border.bin'), 'wb').write(struct.pack('<4H', *([C.ROCK | (1 << 10) | (3 << 12)] * 4)))
    print(('wrote ' if WRITE else 'would write ') + d + '/map.bin, border.bin')
    t = rd('data/layouts/layouts.json')
    e = json.dumps({'id': LAYOUTID, 'name': NAME + '_Layout', 'width': C.W, 'height': C.H, 'primary_tileset': 'gTileset_General',
                    'secondary_tileset': 'gTileset_SeviiIslands', 'border_filepath': d + '/border.bin', 'blockdata_filepath': d + '/map.bin',
                    'layout_version': 'emerald'}, indent=2).replace('\n', '\n    ')
    m = re.search(r'\{\s*"id": "%s".*?\}' % LAYOUTID, t, re.S)
    t = t[:m.start()] + e + t[m.end():] if m else t[:t.rindex('}\n  ]') + 1] + ',\n    ' + e + t[t.rindex('}\n  ]') + 1:]
    json.loads(t)
    wr('data/layouts/layouts.json', t)

    f = 'data/maps/%s/map.json' % NAME
    if not os.path.exists(P(f)):
        tri = dict(local_id='LOCALID_CRATER_TRIANGLE', graphics_id='OBJ_EVENT_GFX_DEOXYS_TRIANGLE', x=C.SPOTS[0][0], y=C.SPOTS[0][1],
                   elevation=3, movement_type='MOVEMENT_TYPE_FACE_DOWN', movement_range_x=1, movement_range_y=1, trainer_type='TRAINER_TYPE_NONE',
                   trainer_sight_or_berry_tree_id='0', script='SixIsland_MeteorCrater_EventScript_Triangle', flag='FLAG_TEMP_11')
        objs = [tri]
        for i, (form, gfx) in enumerate((('ATTACK', 'DEOXYS_ATTACK'), ('DEFENSE', 'DEOXYS_DEFENSE'), ('SPEED', 'DEOXYS_SPEED'), ('NORMAL', 'DEOXYS'))):
            objs.append(dict(local_id='LOCALID_CRATER_DEOXYS_' + form, graphics_id='OBJ_EVENT_GFX_SPECIES(%s)' % gfx, x=C.SPOTS[-1][0],
                             y=C.SPOTS[-1][1], elevation=3, movement_type='MOVEMENT_TYPE_FACE_DOWN', movement_range_x=1, movement_range_y=1,
                             trainer_type='TRAINER_TYPE_NONE', trainer_sight_or_berry_tree_id='0', script='SixIsland_MeteorCrater_EventScript_Deoxys',
                             flag='FLAG_TEMP_%d' % (12 + i)))
        mj = dict(id=MAPID, name=NAME, layout=LAYOUTID, music='MUS_NONE', region_map_section='MAPSEC_RUIN_VALLEY', requires_flash=False,
                  weather='WEATHER_SUNNY', map_type='MAP_TYPE_ROUTE', allow_cycling=False, allow_escaping=False, allow_running=True,
                  show_map_name=False, floor_number=0, battle_scene='MAP_BATTLE_SCENE_NORMAL', connections=None, object_events=objs,
                  warp_events=[dict(x=C.MOUTH[0], y=C.MOUTH[1], elevation=3, dest_map='MAP_SIX_ISLAND_RUIN_VALLEY', dest_warp_id='1')],
                  coord_events=[], bg_events=[])
        wr(f, json.dumps(mj, indent=2, ensure_ascii=False) + '\n')
    g = json.loads(rd('data/maps/map_groups.json'))
    if NAME not in g['gMapGroup_Sevii']:
        g['gMapGroup_Sevii'].append(NAME)                    # at the end, so no other map's number moves
        wr('data/maps/map_groups.json', json.dumps(g, indent=2) + '\n')
    t = rd('data/event_scripts.s')
    line = '\t.include "data/maps/%s/scripts.inc"\n' % NAME
    if line not in t:
        i = t.rindex('\t.include "data/maps/')
        i = t.index('\n', i) + 1
        wr('data/event_scripts.s', t[:i] + line + t[i:])


def ruin_valley():
    f = 'data/maps/SixIsland_RuinValley/map.json'
    m = json.loads(rd(f))
    want = dict(x=42, y=30, elevation=3, dest_map=MAPID, dest_warp_id='0')
    if not any(w.get('dest_map') == MAPID for w in m['warp_events']):
        m['warp_events'].append(want)
        wr(f, json.dumps(m, indent=2, ensure_ascii=False) + '\n')


# ------------------------------------------------------------------ headers: flags, the no-catching switch, the Wish Tag
FLAGS = [  # (number, old name, new name, note)
    (0x14F, 'FLAG_CHOSE_ROOT_FOSSIL', 'FLAG_RECEIVED_WISH_TAG', 'the old woman on the Boardwalk has given the Wish Tag'),
    (0x150, 'FLAG_CHOSE_CLAW_FOSSIL', 'FLAG_CAUGHT_JIRACHI', 'caught at the White Rock. Until then it comes back whenever the Tag is shown'),
    (0x151, 'FLAG_RECEIVED_POWDER_JAR', 'FLAG_WILD_NO_CATCHING', 'WE_FLAG_NO_CATCHING: Poke Balls refused, for Deoxys\'s first three Forms. Cleared after a whiteout too'),
    (0x139, 'FLAG_BEAT_MAGMA_GRUNT_JAGGED_PASS', 'FLAG_METEORITE_FELL', 'the meteorite has come down off Ruin Valley (after the Sevii arc): opens the crater'),
    (0x137, 'FLAG_WALLACE_GOES_TO_SKY_PILLAR', 'FLAG_DEOXYS_BEAT_ATTACK', 'Deoxys\'s Attack Form beaten in the crater: it comes back as Defense'),
    (0x136, 'FLAG_MET_SCOTT_RUSTBORO', 'FLAG_DEOXYS_BEAT_DEFENSE', 'Defense Form beaten: Speed next'),
    (0x135, 'FLAG_MET_MAXIE_SOOTOPOLIS', 'FLAG_DEOXYS_BEAT_SPEED', 'Speed Form beaten: Normal Form next, which can be caught'),
    (0x134, 'FLAG_MET_ARCHIE_SOOTOPOLIS', 'FLAG_CAUGHT_DEOXYS', 'Normal Form caught. Until then it comes back to the crater'),
]


def headers():
    t = rd('include/constants/flags.h')
    for n, old, new, note in FLAGS:
        if re.search(r'#define\s+%s\b' % new, t): continue
        m = re.search(r'^#define\s+%s\s+(0x[0-9A-Fa-f]+)\s*//\s*FREE.*$' % old, t, re.M)
        assert m and int(m.group(1), 16) == n, (old, 'not FREE any more')
        t = t[:m.start()] + '#define %s %s // Orchid G17: %s (was %s)' % (new, m.group(1), note, old) + t[m.end():]
    wr('include/constants/flags.h', t)
    t = rd('include/config/wild_encounter.h')
    t2 = re.sub(r'#define WE_FLAG_NO_CATCHING\s+0\s', '#define WE_FLAG_NO_CATCHING          FLAG_WILD_NO_CATCHING ', t)
    if t2 != t: wr('include/config/wild_encounter.h', t2)
    t = rd('include/config/wild_encounter.h')
    if 'constants/flags.h' not in t and 'FLAG_WILD_NO_CATCHING' in t2:
        pass
    t = rd('include/constants/items.h')
    t2 = t.replace('    ITEM_SCANNER = 737,', "    ITEM_WISH_TAG = 737, // Orchid G17: was Scanner, which nobody gives. The Boardwalk's old woman gives it once the three Tycoons are beaten; Jirachi comes to it at the White Rock")
    if t2 != t: wr('include/constants/items.h', t2)
    t = rd('src/data/items.h')
    if '[ITEM_WISH_TAG]' in t: return
    old = t[t.index('    [ITEM_SCANNER] ='):t.index('    [ITEM_STORAGE_KEY] =')]
    new = '''    [ITEM_WISH_TAG] =
    {
        .name = ITEM_NAME("Wish Tag"),
        .price = 0,
        .description = COMPOUND_STRING(
            "A paper tag for a\\n"
            "wish. They say you\\n"
            "tie it to a rock."),
        .importance = 1,
        .pocket = POCKET_KEY_ITEMS,
        .type = ITEM_USE_BAG_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_CannotUse,
        .iconPic = gItemIcon_CleanseTag,
        .iconPalette = gItemIconPalette_SpellTag,
    },

'''
    if '[ITEM_WISH_TAG]' not in t:
        wr('src/data/items.h', t.replace(old, new))


if __name__ == '__main__':
    if WRITE and state().get('meteor') == 'moved':
        sys.exit('the crater moved to gTileset_MeteorCrater (install_crater2.py): not rewriting it')
    headers()
    ids = pack_meteor()
    crater(ids)
    ruin_valley()
    if not WRITE: print('(dry run: add --write)')
