"""Puts Sevii's new people, Trainers, tilesets and maps where the game wants them. The phases' own scripts call these; nothing here runs by itself.

Each function adds one thing once: asked again for something that's in already, it updates what can be updated and leaves the rest.
"""
import json, os, re, struct
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
P = lambda *p: os.path.join(ROOT, *p)                                 # noqa: E731


def rd(f): return open(P(f), encoding='utf-8', newline='').read()


def wr(f, t):
    os.makedirs(os.path.dirname(P(f)), exist_ok=True)
    with open(P(f), 'w', encoding='utf-8', newline='') as h: h.write(t)


def ins(f, before, what, last=False):
    """puts text in front of a marker"""
    t = rd(f); i = t.rindex(before) if last else t.index(before); wr(f, t[:i] + what + t[i:])


def camel(n): return ''.join(w[0].upper() + w[1:] for w in n.split('_'))


# ---------------------------------------------------------------- people and things
def front_pic(n):
    """graphics/trainers/front_pics/<n>.png as TRAINER_PIC_<N>"""
    N, C = n.upper(), camel(n)
    if f'TRAINER_PIC_{N},' in rd('include/constants/trainers.h'): return
    ins('include/constants/trainers.h', '    TRAINER_PIC_COUNT,', f'    TRAINER_PIC_{N},\n')
    f = 'src/data/graphics/trainers.h'; t = rd(f)
    a = re.search(r'const u16 gTrainerPalette_OldSailor\[\].*\n', t).end()
    t = t[:a] + f'const u32 gTrainerFrontPic_{C}[] = INCGFX_U32("graphics/trainers/front_pics/{n}.png", ".4bpp.smol");\nconst u16 gTrainerPalette_{C}[] = INCGFX_U16("graphics/trainers/front_pics/{n}.png", ".gbapal");\n' + t[a:]
    b = re.search(r'    \[TRAINER_PIC_OLD_SAILOR\] =\n    \{\n.*?\n    \},\n', t, re.S).end()
    t = t[:b] + f'    [TRAINER_PIC_{N}] =\n    {{\n        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_{C}, gTrainerPalette_{C}),\n    }},\n' + t[b:]
    wr(f, t)


def gfx(n, note, folder='people', w=16, h=32, still=False, pal=True, frames=None):
    """an overworld sprite, OBJ_EVENT_GFX_<N>. pal: its own palette file, or the tag of one that's there ('OBJ_EVENT_PAL_TAG_NPC_1')"""
    N, C, D = n.upper(), camel(n), 'src/data/object_events/'
    f = 'include/constants/event_objects.h'; t = rd(f)
    if f'OBJ_EVENT_GFX_{N},' in t: return
    t = t.replace('    NUM_OBJ_EVENT_GFX,\n', f'    OBJ_EVENT_GFX_{N},'.ljust(34) + f'// Orchid: {note}\n    NUM_OBJ_EVENT_GFX,\n', 1)
    tag = pal if isinstance(pal, str) else f'OBJ_EVENT_PAL_TAG_{N}'
    if pal is True:
        used = {int(x, 16) for x in re.findall(r'#define OBJ_EVENT_PAL_TAG_\w+\s+(0x[0-9A-Fa-f]+)', t)}; v = next(x for x in range(0x116B, 0x11FF) if x not in used)
        t = t.replace('#define OBJ_EVENT_PAL_TAG_NONE ', f'#define OBJ_EVENT_PAL_TAG_{N}'.ljust(50) + f'0x{v:04X} // Orchid: {note}\n#define OBJ_EVENT_PAL_TAG_NONE ', 1)
        ins('src/event_object_movement.c', '    {gObjectEventPal_PurpleMochi,', f'    {{gObjectEventPal_{C},'.ljust(44) + f'{tag}}},\n')
    wr(f, t)
    L = f'const u32 gObjectEventPic_{C}[] = INCGFX_U32("graphics/object_events/pics/{folder}/{n}.png", ".4bpp", "-mwidth {w // 8} -mheight {h // 8}");\n'
    if pal is True: L += f'const u16 gObjectEventPal_{C}[] = INCGFX_U16("graphics/object_events/palettes/{n}.pal", ".gbapal");\n'
    ins(D + 'object_event_graphics.h', 'const u32 gObjectEventPic_PurpleMochi[]', L)
    body = f'    overworld_ascending_frames(gObjectEventPic_{C}, {w // 8}, {h // 8}),\n' if not still else f'    obj_frame_tiles(gObjectEventPic_{C}),\n' if not frames else ''.join(f'    overworld_frame(gObjectEventPic_{C}, {w // 8}, {h // 8}, {k}),\n' for k in frames)
    ins(D + 'object_event_pic_tables.h', 'static const struct SpriteFrameImage sPicTable_PurpleMochi[]', f'static const struct SpriteFrameImage sPicTable_{C}[] = {{\n{body}}};\n\n')
    ins(D + 'object_event_graphics_info.h', 'const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_PurpleMochi = {', f'''const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{C} = {{
    .tileTag = TAG_NONE,
    .paletteTag = {tag},
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = {w * h // 2},
    .width = {w},
    .height = {h},
    .paletteSlot = PALSLOT_NPC_1,
    .shadowSize = SHADOW_SIZE_{'NONE' if still else 'M'},
    .inanimate = {'TRUE' if still else 'FALSE'},
    .compressed = FALSE,
    .tracks = TRACKS_{'NONE' if still else 'FOOT'},
    .oam = &gObjectEventBaseOam_{w}x{h},
    .subspriteTables = sOamTables_{w}x{h},
    .anims = sAnimTable_{'Inanimate' if still and not frames else 'Standard'},
    .images = sPicTable_{C},
}};

''')
    ins(D + 'object_event_graphics_info_pointers.h', 'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_PurpleMochi;', f'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{C};\n')
    ins(D + 'object_event_graphics_info_pointers.h', '    [OBJ_EVENT_GFX_PURPLE_MOCHI]', f'    [OBJ_EVENT_GFX_{N}] = &gObjectEventGraphicsInfo_{C},\n')


# ---------------------------------------------------------------- Trainers
def trainer(name, note, body, last=False):
    """TRAINER_<NAME> in the lowest slot marked FREE (Sevii), or the highest with last (once those are gone, a plain FREE below 600), and its entry in trainers.party. body: everything after the === line"""
    f, q = 'include/constants/opponents.h', 'src/data/trainers.party'; t, p = rd(f), rd(q); body = body.strip('\n') + '\n\n'
    was = re.search(r'#define TRAINER_%s\s.*' % name, t); assert not was or f'// {note}' in was[0], ('TRAINER_%s is already somebody else' % name, was and was[0])
    if not was:
        m = list(re.finditer(r'#define (TRAINER_\w+)(\s+)(\d+)\s+// FREE \(Sevii\)', t)) or [x for x in re.finditer(r'#define (TRAINER_\w+)(\s+)(\d+)\s+// FREE *$', t, re.M) if int(x[3]) < 600]   # then any plain FREE below 600 (600 and up are the water plant's)
        m = m and m[-1 if last else 0]; assert m, 'no FREE slot left below 600'
        old = m[1]; t = t[:m.start()] + f'#define TRAINER_{name}'.ljust(44) + m[3] + f'  // {note} (was {old})' + t[m.end():]; wr(f, t)
        p = p.replace(f'=== {old} ===', f'=== TRAINER_{name} ===', 1)
    i = p.index(f'=== TRAINER_{name} ==='); j = p.index('\n', i) + 1; k = p.find('\n=== ', j); k = len(p) if k < 0 else k + 1
    wr(q, p[:j] + body + p[k:])


# ---------------------------------------------------------------- tilesets, layouts and maps
def tileset(name, d, like='PokemonCenterFrlg', callback='NULL', note=''):
    """gTileset_<name> over data/tilesets/secondary/<d>, which is already filled"""
    if f'gTileset_{name} =' in rd('src/data/tilesets/headers.h'): return
    pals = ''.join(f'    INCGFX_U16("data/tilesets/secondary/{d}/palettes/{i:02d}.pal", ".gbapal"),\n' for i in range(16)); c = f'\n// Sevii: {note}\n' if note else '\n'
    for f, s in (('graphics.h', f'{c}const u32 gTilesetTiles_{name}[] = INCGFX_U32("data/tilesets/secondary/{d}/tiles.png", ".4bpp.fastSmol");\n\nconst u16 gTilesetPalettes_{name}[][16] =\n{{\n{pals}}};\n'),
                 ('metatiles.h', f'{c}const u16 gMetatiles_{name}[] = INCBIN_U16("data/tilesets/secondary/{d}/metatiles.bin");\nconst u16 gMetatileAttributes_{name}[] = INCBIN_U16("data/tilesets/secondary/{d}/metatile_attributes.bin");\n'),
                 ('headers.h', f'{c}const struct Tileset gTileset_{name} =\n{{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n    .tiles = gTilesetTiles_{name},\n    .palettes = gTilesetPalettes_{name},\n    .metatiles = gMetatiles_{name},\n    .metatileAttributes = gMetatileAttributes_{name},\n    .callback = {callback},\n}};\n')):
        t = rd('src/data/tilesets/' + f); wr('src/data/tilesets/' + f, t.rstrip('\n') + '\n' + s)


def layout(name, cells, w, primary, secondary, border=None):
    """data/layouts/<name> and its entry. cells: whole block values, row by row"""
    ID = 'LAYOUT_' + const(name); d = f'data/layouts/{name}'; os.makedirs(P(d), exist_ok=True); h = len(cells) // w; assert w * h == len(cells)
    assert (w + 15) * (h + 14) <= 0x2800, 'too big'
    open(P(d, 'map.bin'), 'wb').write(struct.pack('<%dH' % len(cells), *cells)); open(P(d, 'border.bin'), 'wb').write(struct.pack('<4H', *(border or [0] * 4)))
    f = 'data/layouts/layouts.json'; t = rd(f)
    e = json.dumps({'id': ID, 'name': name + '_Layout', 'width': w, 'height': h, 'primary_tileset': primary, 'secondary_tileset': secondary, 'border_filepath': d + '/border.bin', 'blockdata_filepath': d + '/map.bin', 'layout_version': 'emerald'}, indent=2).replace('\n', '\n    ')
    m = re.search(r'\{\s*"id": "%s".*?\}' % ID, t, re.S)
    if m: t = t[:m.start()] + e + t[m.end():]
    else: i = t.rindex('}\n  ]'); t = t[:i + 1] + ',\n    ' + e + t[i + 1:]
    json.loads(t); wr(f, t)


def const(name):
    """OneIsland_Gym_B1F -> ONE_ISLAND_GYM_B1F"""
    return re.sub(r'(?<=[a-z0-9])(?=[A-Z])(?<!\dF)(?!F\b)', '_', name).upper().replace('__', '_')


def obj(gfx, x, y, script='0', move='FACE_DOWN', flag='0', id=None, trainer='NONE', sight=0, rx=0, ry=0, z=3):
    o = {'local_id': id} if id else {}
    o.update(graphics_id='OBJ_EVENT_GFX_' + gfx, x=x, y=y, elevation=z, movement_type='MOVEMENT_TYPE_' + move, movement_range_x=rx, movement_range_y=ry, trainer_type='TRAINER_TYPE_' + trainer, trainer_sight_or_berry_tree_id=str(sight), script=script, flag=flag); return o


def warp(x, y, to, n, z=0): return dict(x=x, y=y, elevation=z, dest_map=to, dest_warp_id=str(n))


def sign(x, y, script, face='ANY', z=0): return dict(type='sign', x=x, y=y, elevation=z, player_facing_dir='BG_EVENT_PLAYER_FACING_' + face, script=script)


def step(x, y, var, val, script, z=3): return dict(type='trigger', x=x, y=y, elevation=z, var=var, var_value=str(val), script=script)


def new_map(name, mapsec, objects=(), warps=(), steps=(), signs=(), group='gMapGroup_SeviiLeague', music='MUS_GYM', weather='NONE', kind='INDOOR', scene='NORMAL', connections=None, layout=None, escape=False, run=False, bike=False, flash=False, show=False):
    """the map's json, its place in a group and its scripts' include. The .pory is written by hand"""
    d = dict(id='MAP_' + const(name), name=name, layout=layout or 'LAYOUT_' + const(name), music=music, region='REGION_HOENN', region_map_section='MAPSEC_' + mapsec, requires_flash=flash, weather='WEATHER_' + weather, map_type='MAP_TYPE_' + kind,
             allow_cycling=bike, allow_escaping=escape, allow_running=run, show_map_name=show, battle_scene='MAP_BATTLE_SCENE_' + scene, connections=connections, object_events=list(objects), warp_events=list(warps), coord_events=list(steps), bg_events=list(signs))
    wr(f'data/maps/{name}/map.json', json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    f = 'data/maps/map_groups.json'; g = json.loads(rd(f))
    if not any(name in v for k, v in g.items() if k.startswith('gMap')):
        if group not in g: g['group_order'].append(group); g[group] = []
        g[group].append(name); wr(f, json.dumps(g, indent=2) + '\n')
    f = 'data/event_scripts.s'; t = rd(f); line = f'\t.include "data/maps/{name}/scripts.inc"\n'
    if line not in t: i = t.rindex('\t.include "data/maps/'); i = t.index('\n', i) + 1; wr(f, t[:i] + line + t[i:])


# ---------------------------------------------------------------- making a tileset from one that's there
import shutil, sys                                                    # noqa: E402
from PIL import Image                                                 # noqa: E402
sys.path.insert(0, os.path.join(HERE, '..', 'rail_tileset')); import tsio                # noqa: E402
NORMAL, COVERED, SPLIT = 0, 0x1000, 0x2000                            # where a metatile's second layer goes: over people, under people, both


class Set:
    """a copy of a secondary tileset that can be recoloured and added to. Pictures are 16x16 RGBA, matched to one palette's colours"""

    def __init__(self, base, name, primary='building'):
        self.dir = P('data/tilesets/secondary', name); src = P('data/tilesets/secondary', base)
        if base != name:
            if os.path.isdir(self.dir): shutil.rmtree(self.dir)
            shutil.copytree(src, self.dir, ignore=shutil.ignore_patterns('anim', '*.4bpp*', '*.gbapal'))
        self.pair = tsio.Pair('primary/' + primary, 'secondary/' + name); s = self.s = self.pair.s
        self.tiles, self.pals, self.metas, self.attrs = s.tiles, s.pals, s.metatiles, s.attrs
        while len(self.tiles) > 1 and not any(map(any, self.tiles[-1])): self.tiles.pop()
        self.look, self.free = {}, []
        for base_n, ts in ((0, self.pair.p.tiles), (512, self.tiles)):
            for i, t in enumerate(ts): self._know(t, base_n + i)

    def _know(self, t, n):
        for f, u in ((0, t), (1024, [r[::-1] for r in t]), (2048, t[::-1]), (3072, [r[::-1] for r in t[::-1]])): self.look.setdefault(tuple(map(tuple, u)), n | f)

    def tile(self, t):
        k = tuple(map(tuple, t))
        if not any(map(any, t)): return 0
        if k not in self.look and self.free: n = self.free.pop(0); self.tiles[n - 512] = [list(r) for r in t]; self._know(t, n)
        if k not in self.look: self.tiles.append([list(r) for r in t]); self._know(t, 511 + len(self.tiles)); assert len(self.tiles) <= 512, 'full'
        return self.look[k]

    def keep(self, ids):
        """blanks every metatile but these and frees their tiles. Not for a tileset with animated tiles"""
        for i in range(len(self.metas)):
            if 512 + i not in ids: self.metas[i] = (0,) * 8; self.attrs[i] = 0
        used = {e & 1023 for m in self.metas for e in m}; self.free = [n for n in range(513, 512 + len(self.tiles)) if n not in used]; gone = set(self.free)
        for n in self.free: self.tiles[n - 512] = [[0] * 8 for _ in range(8)]
        self.look = {k: v for k, v in self.look.items() if v & 1023 not in gone}

    def cut(self, im, pal):
        """a 16x16 picture as four entries in palette pal"""
        im = im.convert('RGBA'); px = im.load(); cols = self.pair.pal(pal); out = []
        for q in range(4):
            t = [[0] * 8 for _ in range(8)]
            for y in range(8):
                for x in range(8):
                    r, g, b, a = px[q % 2 * 8 + x, q // 2 * 8 + y]
                    if a > 127: t[y][x] = min(range(1, 16), key=lambda i: sum((u - v) ** 2 for u, v in zip(cols[i], (r, g, b))))
            e = self.tile(t); out.append(e | pal << 12 if e else 0)
        return tuple(out)

    def img(self, n, layers=(0, 1)):
        im = Image.new('RGBA', (16, 16)); m = self.pair.meta(n)
        for li in layers:
            for i in range(4): self.pair.render_entry(im, m[li * 4 + i], i % 2 * 8, i // 2 * 8, transparent=True)
        return im

    def add(self, low, top=None, pal=None, kind=COVERED, behaviour=0, lowpal=None):
        """low: a metatile whose own squares go underneath (its bottom layer), a picture, or four entries. Returns the new metatile's number"""
        lo = self.pair.meta(low)[:4] if isinstance(low, int) else low if isinstance(low, tuple) else self.cut(low, pal if lowpal is None else lowpal)
        hi = (0, 0, 0, 0) if top is None else self.pair.meta(top)[4:] if isinstance(top, int) else top if isinstance(top, tuple) else self.cut(top, pal)
        self.metas.append(tuple(lo) + tuple(hi)); self.attrs.append(kind | behaviour); return 511 + len(self.metas)

    def palette(self, n, cols): self.pals[n][:] = [tuple(min(248, v // 8 * 8) for v in c) for c in cols]

    def tint(self, n, f): self.palette(n, [f(*c) for c in self.pals[n]])

    def save(self):
        rows = (len(self.tiles) + 15) // 16; im = Image.new('P', (128, rows * 8), 0); px = im.load(); pal = [v for c in self.pals[6] for v in c]; im.putpalette(pal + [0] * (768 - len(pal)))
        for i, t in enumerate(self.tiles):
            for y in range(8):
                for x in range(8): px[i % 16 * 8 + x, i // 16 * 8 + y] = t[y][x]
        im.save(os.path.join(self.dir, 'tiles.png'), bits=4)
        open(os.path.join(self.dir, 'metatiles.bin'), 'wb').write(b''.join(struct.pack('<8H', *m) for m in self.metas))
        open(os.path.join(self.dir, 'metatile_attributes.bin'), 'wb').write(struct.pack('<%dH' % len(self.attrs), *self.attrs))
        for i, c in enumerate(self.pals): open(os.path.join(self.dir, 'palettes', '%02d.pal' % i), 'w', newline='').write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(v) for v in c))

    def draw(self, cells, w, z=2):
        im = Image.new('RGB', (w * 16, len(cells) // w * 16))
        for i, v in enumerate(cells): self.pair.render_meta(im, v & 1023, i % w * 16, i // w * 16)
        return im.resize((im.width * z, im.height * z), 0)
