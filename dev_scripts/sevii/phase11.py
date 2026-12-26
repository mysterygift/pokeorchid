"""S11, the shrines and the caves: Whirl Sea and the Bronze Shrine (Lugia), Ember Vents and the Tin Shrine (Ho-Oh), Soval
Trench (Kyogre) and Magma Pass (Maxie, then Groudon).

Run after whirlpool.py --install. It can run again: it replaces what it put in. Scripts are written by hand.
usage: .venv/bin/python -B dev_scripts/sevii/phase11.py
"""
import json, os, re, shutil, struct, subprocess
import kit as K
import shrine_areas as A
import caves as C
from kit import obj, warp, step
from phase5 import ball, wild, join
from phase6 import trainer
from sea import WATER, SAND, ROCK, SHALLOW_IN_SEA, SAND_IN_SHALLOW

GIT = 'e397b2d374^'                                                   # the commit before Hoenn's caves were deleted
GROUP = 'gMapGroup_SeviiLeague'


def flags():
    f = 'include/constants/sevii.h'; t = K.rd(f)
    rows = [('FLAG_SEVII_GOT_WHIRLPOOL', "Marina's present at Resort Gorgeous: HM05 Whirlpool"), ('FLAG_SEVII_CAUGHT_LUGIA', 'the Bronze Shrine. Until then it comes back'),
            ('FLAG_SEVII_CAUGHT_HO_OH', 'the Tin Shrine'), ('FLAG_SEVII_CAUGHT_KYOGRE', 'the end of Soval Trench'), ('FLAG_SEVII_CAUGHT_GROUDON', 'the far end of Magma Pass'),
            ('FLAG_SEVII_MAXIE_GONE', "he's said his piece in Magma Pass and gone"), ('FLAG_SEVII_BRONZE_SAGE', 'the sage at the Bronze Shrine has spoken'), ('FLAG_SEVII_TIN_SAGE', 'and at the Tin Shrine'),
            ('FLAG_ITEM_SEVII_EMBER_VENTS_FIRE_STONE', ''), ('FLAG_ITEM_SEVII_EMBER_VENTS_MAX_REVIVE', ''), ('FLAG_ITEM_SEVII_EMBER_VENTS_HEAT_ROCK', ''),
            ('FLAG_ITEM_SEVII_MAGMA_PASS_MAGMARIZER', ''), ('FLAG_ITEM_SEVII_MAGMA_PASS_PP_MAX', ''), ('FLAG_ITEM_SEVII_WHIRL_SEA_PEARL_STRING', '')]
    for n, _ in rows: t = re.sub(r'#define %s +\(.*\n' % n, '', t)
    at = t.index('\n', t.index('#define SEVII_FLAGS_SHRINES ')) + 1; assert len(rows) <= 32
    K.wr(f, t[:at] + ''.join(f'#define {n}'.ljust(35) + f' (SEVII_FLAGS_SHRINES + 0x{i:02X})' + (f' // {c}' if c else '') + '\n' for i, (n, c) in enumerate(rows)) + t[at:])


# ---------------------------------------------------------------- names, the region map and the previews (the art is already in graphics/map_preview)
def place(sec, name, parent, region, camel, folder, like='LostCave'):
    f = 'src/data/region_map/region_map_sections.json'; d = json.loads(K.rd(f))
    if not any(s['id'] == sec for s in d['map_sections']): d['map_sections'].append(dict(id=sec, name=name, height=0, width=0)); K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    if f'    {{{sec},' not in K.rd('src/region_map.c'): K.ins('src/region_map.c', '    {MAPSEC_SOVAL_TRENCH,               MAPSEC_SIX_SEVEN_STRAIT},\n', f'    {{{sec},'.ljust(40) + f'{parent}}},\n')
    if f'        {sec},\n' not in K.rd('src/regions.c'): K.ins('src/regions.c', '        MAPSEC_SOVAL_TRENCH,\n', f'        {sec},\n')
    if f'    case {sec}:\n' not in K.rd('src/region_map.c'): K.ins('src/region_map.c', f'    case {parent}:\n        return {region};\n' if parent == 'MAPSEC_SIX_SEVEN_STRAIT' else f'    case {parent}:\n', f'    case {sec}:\n')
    mps = 'MPS_' + sec[7:]; f = 'include/map_preview_screen.h'
    if mps not in K.rd(f):
        K.ins(f, '    MPS_COUNT', f'    {mps},\n'); f = 'src/map_preview_screen.c'; t = K.rd(f)
        n = lambda s: s.replace(like, camel).replace('lost_cave', folder).replace('LOST_CAVE', sec[7:])      # noqa: E731
        a = [x for x in t.split('\n') if x.startswith('static const u8 s' + like)]; t = t.replace(a[-1], a[-1] + '\n' + '\n'.join(map(n, a)), 1)
        m = re.search(r'    \[MPS_LOST_CAVE\] = \{\n.*?\n    \},\n', t, re.S); t = t[:m.end()] + n(m[0]) + t[m.end():]; K.wr(f, t)


def places():
    place('MAPSEC_BRONZE_SHRINE', 'Bronze Shrine', 'MAPSEC_SIX_SEVEN_STRAIT', 'REGION_MAP_SEVII67', 'BronzeShrine', 'bronze_shrine')
    place('MAPSEC_TIN_SHRINE', 'Tin Shrine', 'MAPSEC_MT_EMBER', 'REGION_MAP_SEVII123', 'TinShrine', 'tin_shrine')
    place('MAPSEC_MAGMA_PASS', 'Magma Pass', 'MAPSEC_MT_EMBER', 'REGION_MAP_SEVII123', 'MagmaPass', 'magma_pass')


# ---------------------------------------------------------------- gTileset_SeviiEmber: Lavaridge's, for the new caves, with its palette 9 made tin
def ember_set():
    d = K.P('data/tilesets/secondary/sevii_ember'); src = K.P('data/tilesets/secondary/lavaridge')
    if os.path.isdir(d): shutil.rmtree(d)
    shutil.copytree(src, d, ignore=shutil.ignore_patterns('anim', '*.4bpp*', '*.gbapal'))
    p = K.tsio.Pair('primary/general', 'secondary/lavaridge'); tin = list(p.pal(1))
    for k, v in A.TIN.items(): tin[k] = v
    open(os.path.join(d, 'palettes', '09.pal'), 'w', newline='\r\n').write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in tin))
    raw = bytearray(open(os.path.join(d, 'metatiles.bin'), 'rb').read())
    for m in (0x3F6, 0x3F7, 0x3FE, 0x3FF):                           # Lavaridge's shrine, its top layer in tin
        for i in range(4, 8):
            o = (m - 512) * 16 + i * 2; e = struct.unpack_from('<H', raw, o)[0]
            if e >> 12 == 1: struct.pack_into('<H', raw, o, e & 0x0FFF | 9 << 12)
    open(os.path.join(d, 'metatiles.bin'), 'wb').write(raw)
    a = bytearray(open(os.path.join(d, 'metatile_attributes.bin'), 'rb').read()); struct.pack_into('<H', a, (0x20E - 512) * 2, 0x1065)   # the cave's way out, south
    open(os.path.join(d, 'metatile_attributes.bin'), 'wb').write(a)
    K.tileset('SeviiEmber', 'sevii_ember', callback='InitTilesetAnim_Lavaridge', note="Lavaridge's, for Ember Vents, the Tin Shrine and Magma Pass, with a tin shrine (dev_scripts/sevii/phase11.py)")
    return {512 + i for i, m in enumerate(p.s.metatiles) if any(e & 1023 and e >> 12 == 9 for e in m)}


# ---------------------------------------------------------------- collision
def cave_cells(g, room, solid=(0x30D, 0x0E1, 0x2C5, 0x2CC, 0x3F6, 0x3F7, 0x3FE, 0x3FF, 0x3B7, 0x3BF)):
    """the floor at 3, everything else shut; a door is open at 0 and the way out is the floor"""
    out = []
    for y, r in enumerate(g):
        for x, v in enumerate(r):
            if v == 0x25E: out.append(v)
            elif v in (0x20D, 0x20E, 0x20F) or ((x, y) in room and v not in solid): out.append(v | 3 << 12)
            else: out.append(v | 1 << 10)
    return out


def sea_cells(s):
    land = {1, 4, 0xAF, 0xCF}
    out = []
    for y, r in enumerate(s.g):
        for x, v in enumerate(r):
            if A.WHIRL0 <= v < A.WHIRL0 + 6: out.append(v | 1 << 10 | 1 << 12)
            elif v == 0xA7: out.append(v)
            elif v in (WATER, 0x14E, 0x14F): out.append(v | 1 << 12)
            elif s.open(x, y) or v in land: out.append(v | 3 << 12)
            else: out.append(v | 1 << 10)
    return out


def git_layout(name, w):
    raw = subprocess.run(['git', 'show', f'{GIT}:data/layouts/{name}/map.bin'], capture_output=True, cwd=K.ROOT, check=True).stdout
    return list(struct.unpack('<%dH' % (len(raw) // 2), raw))


def scripts(m):
    if not os.path.exists(K.P(f'data/maps/{m}/scripts.pory')): K.wr(f'data/maps/{m}/scripts.pory', f'mapscripts {m}_MapScripts {{}}\n')


# ---------------------------------------------------------------- the maps
WS, BS, EV, TS, MP, MD, UT, TE, TD = ('SeviiWhirlSea', 'SeviiBronzeShrine', 'MtEmber_Vents', 'MtEmber_TinShrine', 'MtEmber_MagmaPass', 'MtEmber_MagmaPassDepths',
                                      'Underwater_SovalTrench', 'SovalTrench_Entrance', 'SovalTrench_End')
M = lambda n: 'MAP_' + K.const(n)                                     # noqa: E731


def lugia():
    s = A.whirl_sea(); K.layout(WS, sea_cells(s), s.w, 'gTileset_General', 'gTileset_SeviiWhirl', border=[0x1170] * 4)
    K.new_map(WS, 'SIX_SEVEN_STRAIT', music='MUS_RG_SEVII_67', kind='OCEAN_ROUTE', show=True, run=True, bike=True, group=GROUP,
              connections=[dict(map='MAP_SEVII_SEA_ROUTE_D', offset=-80, direction='down')], warps=[warp(20, 17, M(BS), 0)],
              objects=[ball(17, 26, 'PEARL_STRING', 'WHIRL_SEA')])
    join('SeviiSeaRouteD', WS, 'up', 80)                              # D grew 80 squares west (dev_scripts/sevii_sea_routes)
    g, _, _, _ = A.bronze_hollow(); walk = {1, 2, 4, A.EXIT}
    K.layout(BS, [v | 3 << 12 if v in walk else v | 1 << 10 for r in g for v in r], len(g[0]), 'gTileset_General', 'gTileset_SeviiWhirl', border=[ROCK | 1 << 10] * 4)
    K.new_map(BS, 'BRONZE_SHRINE', music='MUS_RG_SEVII_DUNGEON', kind='ROUTE', show=True, group=GROUP,
              warps=[warp(12, 17, M(WS), 0, 3), warp(13, 17, M(WS), 0, 3)],
              objects=[obj('SAGE', 10, 9, 'SeviiBronzeShrine_EventScript_Sage', 'FACE_DOWN', id='LOCALID_BRONZE_SAGE'),
                       obj('LUGIA', 13, 9, 'SeviiBronzeShrine_EventScript_Lugia', 'FACE_DOWN', 'FLAG_TEMP_11', 'LOCALID_BRONZE_LUGIA')],
              steps=[step(x, 15, 'VAR_TEMP_1', 0, 'SeviiBronzeShrine_EventScript_SageStops') for x in (12, 13)])
    for m in (WS, BS): scripts(m)


def ho_oh():
    g, _, _, _ = A.vents(); room = A.ROOMS['vents']; K.layout(EV, cave_cells(g, room), len(g[0]), 'gTileset_General', 'gTileset_SeviiEmber', border=[A.RED | 1 << 10] * 4)
    K.new_map(EV, 'MT_EMBER', music='MUS_RG_SEVII_CAVE', weather='FOG_HORIZONTAL', kind='UNDERGROUND', escape=True, run=True, group=GROUP,
              warps=[warp(16, 43, 'MAP_MT_EMBER_EXTERIOR', 6, 3), warp(12, 4, M(TS), 0)],
              objects=[obj('HIKER', 23, 30, 'MtEmber_Vents_EventScript_Dunstan', 'FACE_LEFT', trainer='NORMAL', sight=3),
                       obj('NINJA_BOY', 9, 23, 'MtEmber_Vents_EventScript_Sora', 'FACE_RIGHT', trainer='NORMAL', sight=4),
                       obj('BLACK_BELT', 23, 16, 'MtEmber_Vents_EventScript_Bertram', 'FACE_LEFT', trainer='NORMAL', sight=3),
                       ball(7, 21, 'FIRE_STONE', 'EMBER_VENTS'), ball(25, 6, 'HEAT_ROCK', 'EMBER_VENTS'), ball(24, 36, 'MAX_REVIVE', 'EMBER_VENTS')])
    g, _, _, _ = A.tin_crater(); room = A.ROOMS['tin']; K.layout(TS, cave_cells(g, room), len(g[0]), 'gTileset_General', 'gTileset_SeviiEmber', border=[A.RED | 1 << 10] * 4)
    K.new_map(TS, 'TIN_SHRINE', music='MUS_RG_SEVII_DUNGEON', weather='FOG_HORIZONTAL', kind='ROUTE', show=True, group=GROUP, warps=[warp(8, 5, M(EV), 1)],
              objects=[obj('SAGE', 12, 10, 'MtEmber_TinShrine_EventScript_Sage', 'FACE_DOWN', id='LOCALID_TIN_SAGE'),
                       obj('HOOH', 15, 10, 'MtEmber_TinShrine_EventScript_HoOh', 'FACE_DOWN', 'FLAG_TEMP_11', 'LOCALID_TIN_HO_OH')],
              steps=[step(x, 8, 'VAR_TEMP_1', 0, 'MtEmber_TinShrine_EventScript_SageStops') for x in range(5, 23) if (x, 8) in room and g[8][x] not in (0x30D, 0x0E1, 0x2C5, 0x2CC)])
    for m in (EV, TS): scripts(m)
    add_warp('MtEmber_Exterior', warp(48, 19, M(EV), 0), 6)


def groudon():
    g, _, _, _ = A.magma_pass(); room = A.ROOMS['magma']; K.layout(MP, cave_cells(g, room), len(g[0]), 'gTileset_General', 'gTileset_SeviiEmber', border=[A.RED | 1 << 10] * 4)
    K.new_map(MP, 'MAGMA_PASS', music='MUS_RG_SEVII_CAVE', weather='FOG_HORIZONTAL', kind='UNDERGROUND', escape=True, run=True, show=True, group=GROUP,
              warps=[warp(32, 5, 'MAP_MT_EMBER_RUBY_PATH_B5F', 1), warp(19, 33, M(MD), 0, 3)],
              objects=[obj('MAXIE', 18, 18, 'MtEmber_MagmaPass_EventScript_MaxieScene', 'FACE_UP', 'FLAG_SEVII_MAXIE_GONE', 'LOCALID_MAGMA_PASS_MAXIE'),
                       ball(9, 27, 'MAGMARIZER', 'MAGMA_PASS'), ball(33, 9, 'PP_MAX', 'MAGMA_PASS')],
              steps=[step(25, y, 'VAR_TEMP_1', 0, 'MtEmber_MagmaPass_EventScript_MaxieScene') for y in range(13, 22) if (25, y) in room and g[y][25] != 0x0E1])
    # the depths: Magma Hideout's top floor with Team Magma's machines gone. Its old collision stays, the cleared squares are floor
    raw = git_layout('MagmaHideout_4F', 59); g = C.groudon(); w = 59; cells = []
    for i, v in enumerate(raw):
        x, y = i % w, i // w; n = g[y][x]
        cells.append(n | (raw[i] & 0xFC00) if n == C.MOVED.get(v & 1023, v & 1023) else n | (3 << 12 if n == C.FLOOR else 1 << 10))
    K.layout(MD, cells, w, 'gTileset_General', 'gTileset_SeviiEmber', border=[C.WALL | 1 << 10] * 4)
    K.new_map(MD, 'MAGMA_PASS', music='MUS_RG_SEVII_CAVE', weather='FOG_HORIZONTAL', kind='UNDERGROUND', escape=True, run=True, group=GROUP,
              warps=[warp(46, 7, M(MP), 1), warp(20, 21, M(MP), 1)],
              objects=[obj('GROUDON_FRONT', 16, 17, 'MtEmber_MagmaPassDepths_EventScript_Groudon', 'FACE_DOWN', 'FLAG_TEMP_11', 'LOCALID_DEPTHS_GROUDON', z=0)],
              steps=[step(x, 21, 'VAR_TEMP_1', 0, 'MtEmber_MagmaPassDepths_EventScript_Groudon', z=0) for x in (15, 16, 17)])
    for m in (MP, MD): scripts(m)
    add_warp('MtEmber_RubyPath_B5F', warp(7, 2, M(MP), 0), 1)


def kyogre():
    for name, old, w, tiles in ((UT, 'Underwater_MarineCave', 20, 'gTileset_Underwater'), (TE, 'MarineCave_Entrance', 20, 'gTileset_Cave'), (TD, 'MarineCave_End', 27, 'gTileset_Cave')):
        border = subprocess.run(['git', 'show', f'{GIT}:data/layouts/{old}/border.bin'], capture_output=True, cwd=K.ROOT, check=True).stdout
        K.layout(name, git_layout(old, w), w, 'gTileset_General', tiles, border=list(struct.unpack('<4H', border)))
    K.new_map(UT, 'SOVAL_TRENCH', music='MUS_UNDERWATER', weather='UNDERWATER_BUBBLES', kind='UNDERWATER', group=GROUP, warps=[warp(9, 8, 'MAP_UNDERWATER_SEVII_SEA_ROUTE_D', 0)])
    K.new_map(TE, 'SOVAL_TRENCH', music='MUS_RG_SEVII_CAVE', kind='UNDERGROUND', show=True, group=GROUP, warps=[warp(14, 1, M(TD), 0, 3)])
    K.new_map(TD, 'SOVAL_TRENCH', music='MUS_RG_SEVII_CAVE', kind='UNDERGROUND', group=GROUP, warps=[warp(20, 4, M(TE), 0)],
              objects=[obj('KYOGRE_FRONT', 9, 22, 'SovalTrench_End_EventScript_Kyogre', 'FACE_DOWN', 'FLAG_TEMP_11', 'LOCALID_TRENCH_KYOGRE', z=1)],
              steps=[step(x, 26, 'VAR_TEMP_1', 0, 'SovalTrench_End_EventScript_Kyogre') for x in range(5, 15)])
    for m in (UT, TE, TD): scripts(m)
    add_warp('Underwater_SeviiSeaRouteD', warp(84, 4, M(UT), 0), 0)   # S7's floor sits 80 squares east since the sea routes grew
    f = 'data/layouts/Underwater_SeviiSeaRouteD/map.bin'; b = bytearray(open(K.P(f), 'rb').read()); i = (4 * 120 + 84) * 2
    assert struct.unpack_from('<H', b, i)[0] & 1023 == 0x22E; struct.pack_into('<H', b, i, 0x22E); open(K.P(f), 'wb').write(b)     # the cave mouth: open now


def add_warp(m, w, n):
    """w as warp n of m: n is the next free number the first time, and the same one after"""
    f = f'data/maps/{m}/map.json'; d = json.loads(K.rd(f)); ws = d['warp_events']
    if len(ws) > n: assert (ws[n]['x'], ws[n]['y']) == (w['x'], w['y']), (m, ws[n]); ws[n] = w
    else: assert len(ws) == n, (m, len(ws)); ws.append(w)
    K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')


# ---------------------------------------------------------------- people and wild Pokemon
def trainers():
    note = 'Sevii: Ember Vents'
    trainer('DUNSTAN', 'Dunstan', 'Hiker', 'Hiker', 'Male', 'Hiker', [('Coalossal', 68, 'Heat Crash, Stone Edge, Rapid Spin, Stealth Rock', 'Flame Body'), ('Golem', 68, 'Earthquake, Stone Edge, Heavy Slam, Explosion', 'Sturdy'), ('Torkoal', 69, 'Lava Plume, Earth Power, Yawn, Shell Smash', 'Drought')], note)
    trainer('SORA', 'Sora', 'Ninja Boy', 'Ninja Boy', 'Male', 'Suspicious', [('Ninjask', 68, 'X-Scissor, Aerial Ace, Swords Dance, Baton Pass', 'Speed Boost'), ('Salazzle', 69, 'Flamethrower, Sludge Bomb, Fake Out, Toxic', 'Corrosion')], note)
    trainer('BERTRAM', 'Bertram', 'Black Belt', 'Black Belt', 'Male', 'Intense', [('Blaziken', 69, 'Blaze Kick, Close Combat, Thunder Punch, Bulk Up', 'Speed Boost'), ('Hariyama', 68, 'Close Combat, Knock Off, Heavy Slam, Fake Out', 'Thick Fat')], note)


def wilds():
    hot = [('MAGCARGO', 62, 64), ('TORKOAL', 62, 64), ('CAMERUPT', 62, 64), ('MAGMAR', 61, 63), ('HEATMOR', 62, 64), ('GOLEM', 62, 64), ('MAGCARGO', 63, 65), ('CAMERUPT', 63, 65), ('CENTISKORCH', 63, 65), ('MAGMORTAR', 64, 66), ('CENTISKORCH', 64, 66), ('MAGMORTAR', 65, 67)]
    wild(EV, hot, rate=9); wild(MP, hot[:6] + [('MAGMAR', 63, 65), ('MAGCARGO', 64, 66), ('COALOSSAL', 64, 66), ('MAGMORTAR', 64, 66), ('COALOSSAL', 65, 67), ('MAGMORTAR', 66, 68)], rate=9)
    wild(WS, sea=True)


def check():
    """everybody stands on a floor, and every warp is on a square it can be used from"""
    for m in (WS, BS, EV, TS, MP, MD, TE, TD):
        d = json.loads(K.rd(f'data/maps/{m}/map.json')); L = json.loads(K.rd('data/layouts/layouts.json'))
        lay = next(l for l in L['layouts'] if l.get('id') == d['layout']); w = lay['width']; b = open(K.P(lay['blockdata_filepath']), 'rb').read(); c = struct.unpack('<%dH' % (len(b) // 2), b)
        for o in d['object_events']:
            v = c[o['y'] * w + o['x']]
            if v >> 10 & 3 and 'GROUDON' not in o['graphics_id'] and 'KYOGRE' not in o['graphics_id']: print(m, o['graphics_id'], o['x'], o['y'], 'stands in a wall', hex(v))
        for e in d['warp_events'] + d['coord_events']:
            v = c[e['y'] * w + e['x']]
            if v >> 10 & 3: print(m, 'warp/step in a wall at', e['x'], e['y'], hex(v))


if __name__ == '__main__':
    flags(); places(); nine = ember_set()
    lugia(); ho_oh(); groudon(); kyogre(); trainers(); wilds()
    for m in (EV, TS, MP, MD):                                        # nothing here may use the palette that's now tin, but the shrine
        b = open(K.P(f'data/layouts/{m}/map.bin'), 'rb').read(); used = {v & 1023 for v in struct.unpack('<%dH' % (len(b) // 2), b)}
        assert not used & nine, (m, sorted(map(hex, used & nine)))
    check()
