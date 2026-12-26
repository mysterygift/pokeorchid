"""G15: Heatran moves from Mt. Drake B1F to Ashfall Cave B4F (the owner, 26 Dec). On Mt. Drake B1F the Magma Stone lies where Heatran
stood, a 16 x 16 object in its own palette (volcano.stone_ow V2), taken with A once Team Torrent is finished; the three new items
(Magma Stone, Holon Transceiver, Holon Fossil) go into items.h; Eight Island's Lab revives the Holon Fossil as Kabuto Delta."""
import json
from PIL import Image
import common as C
import volcano as V


def indexed(rgba, pal):
    """an RGBA picture back to its palette's indices (0 is clear)"""
    o = Image.new('P', rgba.size, 0)
    flat = []
    for c in (pal + [(0, 0, 0)] * 16)[:16]: flat += list(c[:3])
    o.putpalette(flat)
    s = rgba.load()
    for y in range(rgba.height):
        for x in range(rgba.width):
            r, g, b, a = s[x, y]
            if a: o.putpixel((x, y), pal.index((r, g, b)))
    return o


def sprite():
    pal = [tuple(c) for c in V.STONE_PAL]
    indexed(V.stone_ow(2), pal).save(C.P('graphics/object_events/pics/misc/magma_stone.png'))
    open(C.P('graphics/object_events/palettes/magma_stone.pal'), 'w').write(C.jasc((pal + [(0, 0, 0)] * 16)[:16]))
    # the Bag's icon: the Meteorite's, recoloured (V2)
    ic = V.stone_icon(2); cols = []
    for y in range(ic.height):
        for x in range(ic.width):
            p = ic.getpixel((x, y))
            if p[3] and p[:3] not in cols: cols.append(p[:3])
    ipal = [(0, 0, 0)] + cols
    indexed(ic, ipal).save(C.P('graphics/items/icons/magma_stone.png'))
    open(C.P('graphics/items/icon_palettes/magma_stone.pal'), 'w').write(C.jasc((ipal + [(0, 0, 0)] * 16)[:16]))

    C.sub('include/constants/event_objects.h', '    OBJ_EVENT_GFX_SIGNAL_MACHINE_DEAD, // Orchid G10: and with its cable pulled\n',
          '    OBJ_EVENT_GFX_SIGNAL_MACHINE_DEAD, // Orchid G10: and with its cable pulled\n'
          '    OBJ_EVENT_GFX_MAGMA_STONE,    // Orchid G15: the Magma Stone on Mt. Drake B1F (dev_scripts/g15_holon/inst_drake.py, V2)\n')
    C.sub('include/constants/event_objects.h', '#define OBJ_EVENT_PAL_TAG_NONE                    0x11FF\n',
          '#define OBJ_EVENT_PAL_TAG_MAGMA_STONE             0x117C // Orchid G15: the Magma Stone (dev_scripts/g15_holon/inst_drake.py)\n'
          '#define OBJ_EVENT_PAL_TAG_NONE                    0x11FF\n')
    C.sub('src/data/object_events/object_event_graphics.h',
          'const u16 gObjectEventPal_SignalMachine[] = INCGFX_U16("graphics/object_events/palettes/signal_machine.pal", ".gbapal");\n',
          'const u16 gObjectEventPal_SignalMachine[] = INCGFX_U16("graphics/object_events/palettes/signal_machine.pal", ".gbapal");\n'
          'const u32 gObjectEventPic_MagmaStone[] = INCGFX_U32("graphics/object_events/pics/misc/magma_stone.png", ".4bpp");\n'
          'const u16 gObjectEventPal_MagmaStone[] = INCGFX_U16("graphics/object_events/palettes/magma_stone.pal", ".gbapal");\n')
    C.sub('src/data/object_events/object_event_pic_tables.h', 'static const struct SpriteFrameImage sPicTable_SignalMachineDead[] = {\n',
          'static const struct SpriteFrameImage sPicTable_MagmaStone[] = {\n    overworld_frame(gObjectEventPic_MagmaStone, 2, 2, 0),\n};\n\n'
          'static const struct SpriteFrameImage sPicTable_SignalMachineDead[] = {\n')
    C.sub('src/data/object_events/object_event_graphics_info.h', 'const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SignalMachineDead = {\n',
          '// Orchid G15: the Magma Stone lying on Mt. Drake B1F (16x16, its own palette)\n'
          'const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_MagmaStone = {\n'
          '    .tileTag = TAG_NONE,\n    .paletteTag = OBJ_EVENT_PAL_TAG_MAGMA_STONE,\n    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,\n'
          '    .size = 128,\n    .width = 16,\n    .height = 16,\n    .paletteSlot = PALSLOT_NPC_SPECIAL,\n    .shadowSize = SHADOW_SIZE_NONE,\n'
          '    .inanimate = TRUE,\n    .compressed = FALSE,\n    .tracks = TRACKS_NONE,\n    .oam = &gObjectEventBaseOam_16x16,\n'
          '    .subspriteTables = sOamTables_16x16,\n    .anims = sAnimTable_Inanimate,\n    .images = sPicTable_MagmaStone,\n};\n\n'
          'const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SignalMachineDead = {\n')
    C.sub('src/data/object_events/object_event_graphics_info_pointers.h',
          'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SignalMachineDead;\n',
          'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_SignalMachineDead;\n'
          'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_MagmaStone; // Orchid G15\n')
    C.sub('src/data/object_events/object_event_graphics_info_pointers.h',
          '    [OBJ_EVENT_GFX_SIGNAL_MACHINE_DEAD] = &gObjectEventGraphicsInfo_SignalMachineDead,\n',
          '    [OBJ_EVENT_GFX_SIGNAL_MACHINE_DEAD] = &gObjectEventGraphicsInfo_SignalMachineDead,\n'
          '    [OBJ_EVENT_GFX_MAGMA_STONE] = &gObjectEventGraphicsInfo_MagmaStone, // Orchid G15: Mt. Drake B1F\n')
    C.sub('src/event_object_movement.c',
          '    {gObjectEventPal_SignalMachine,         OBJ_EVENT_PAL_TAG_SIGNAL_MACHINE}, // Orchid G10: the Tiksi Temple\n',
          '    {gObjectEventPal_SignalMachine,         OBJ_EVENT_PAL_TAG_SIGNAL_MACHINE}, // Orchid G10: the Tiksi Temple\n'
          '    {gObjectEventPal_MagmaStone,            OBJ_EVENT_PAL_TAG_MAGMA_STONE}, // Orchid G15: Mt. Drake B1F\n')


ITEM = '''    [%s] = // Orchid G15: %s
    {
        .name = ITEM_NAME("%s"),
        .pluralName = ITEM_PLURAL_NAME("%s"),
        .price = 0,
        .description = COMPOUND_STRING(
            "%s\\n"
            "%s\\n"
            "%s"),
        .importance = 1,
        .pocket = %s,
        .type = ITEM_USE_BAG_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_CannotUse,
        .iconPic = %s,
        .iconPalette = %s,
    },
'''


def items():
    import re
    rel = 'src/data/items.h'; s = open(C.P(rel)).read()
    new = {
        'ITEM_KEY_TO_ROOM_2': ITEM % ('ITEM_MAGMA_STONE', 'was Key to Room 2. On Mt. Drake B1F; it wakes Heatran in Ashfall Cave (icon: the Meteorite\'s, recoloured, V2)',
                                      'Magma Stone', 'Magma Stones', *V.BAG_TEXT, 'POCKET_KEY_ITEMS', 'gItemIcon_MagmaStone', 'gItemIconPalette_MagmaStone'),
        'ITEM_KEY_TO_ROOM_4': ITEM % ('ITEM_HOLON_TRANSCEIVER', 'was Key to Room 4. From the Researcher by Holon Lake\'s west dome (icon: the Devon Scope\'s)',
                                      'Holon Transceiver', 'Holon Transceivers', 'Picks up the hum of', "Holon Lake's stone", 'pillars.', 'POCKET_KEY_ITEMS',
                                      'gItemIcon_DevonScope', 'gItemIconPalette_DevonScope'),
        'ITEM_KEY_TO_ROOM_6': ITEM % ('ITEM_HOLON_FOSSIL', 'was Key to Room 6. From the crystal cave; Eight Island\'s Lab brings back Kabuto Delta (icon: the Dome Fossil\'s)',
                                      'Holon Fossil', 'Holon Fossils', 'A fossil grown through', 'with crystal, found', 'under Holon Lake.', 'POCKET_ITEMS',
                                      'gItemIcon_DomeFossil', 'gItemIconPalette_KantoFossil'),
    }
    for old, txt in new.items():
        m = re.search(r'    \[%s\] =\n    \{.*?\n    \},\n' % old, s, re.S)
        if not m: continue
        s = s[:m.start()] + txt + s[m.end():]
    open(C.P(rel), 'w').write(s)
    C.sub('src/data/graphics/items.h', 'const u32 gItemIcon_AlphKey[]',
          'const u32 gItemIcon_MagmaStone[] = INCGFX_U32("graphics/items/icons/magma_stone.png", ".4bpp.smol"); // Orchid G15\n'
          'const u16 gItemIconPalette_MagmaStone[] = INCGFX_U16("graphics/items/icon_palettes/magma_stone.pal", ".gbapal");\nconst u32 gItemIcon_AlphKey[]')
    C.sub('include/graphics.h', 'extern const u32 gItemIcon_AlphKey[];\n',
          'extern const u32 gItemIcon_MagmaStone[]; // Orchid G15\nextern const u16 gItemIconPalette_MagmaStone[];\nextern const u32 gItemIcon_AlphKey[];\n')
    C.sub('src/eight_island.c', '    {ITEM_DOME_FOSSIL,   SPECIES_KABUTO},\n',
          '    {ITEM_DOME_FOSSIL,   SPECIES_KABUTO},\n    {ITEM_HOLON_FOSSIL,  SPECIES_KABUTO_DELTA}, // Orchid G15: from the crystal cave under Holon Lake\n')


def drake():
    p = C.P('data/maps/MtDrake_B1F/map.json'); d = json.load(open(p))
    for o in d['object_events']:
        if o.get('local_id') == 'LOCALID_MT_DRAKE_HEATRAN':
            o.update({'local_id': 'LOCALID_MT_DRAKE_MAGMA_STONE', 'graphics_id': 'OBJ_EVENT_GFX_MAGMA_STONE', 'script': 'MtDrake_B1F_EventScript_MagmaStone'})
    open(p, 'w').write(json.dumps(d, indent=2) + '\n')
    rel = 'data/maps/MtDrake_B1F/scripts.pory'; s = open(C.P(rel)).read()
    a = s.index('    // Asleep until Team Torrent'); b = s.index('script MtDrake_B1F_EventScript_Embla')
    s = s[:a] + '''    // Orchid G15: the Magma Stone lies where Heatran stood (Heatran is in Ashfall Cave now, on Holon). It's there once Team Torrent is finished.
    MAP_SCRIPT_ON_TRANSITION {
        if (!flag(FLAG_TEAM_TORRENT_FINISHED) || flag(FLAG_ITEM_MT_DRAKE_B1F_MAGMA_STONE)) {
            setflag(FLAG_TEMP_11)
        }
    }
}

script MtDrake_B1F_EventScript_MagmaStone {
    lock
    msgbox(format("A round stone is sunk into the hottest rock in the mountain. Something heavy stood on it for a long time."))
    giveitem(ITEM_MAGMA_STONE)
    if (var(VAR_RESULT) == FALSE) {
        release
        end
    }
    setflag(FLAG_ITEM_MT_DRAKE_B1F_MAGMA_STONE)
    removeobject(LOCALID_MT_DRAKE_MAGMA_STONE)
    release
}

''' + s[b:]
    open(C.P(rel), 'w').write(s)


def run():
    sprite(); items(); drake()


if __name__ == '__main__':
    run()
