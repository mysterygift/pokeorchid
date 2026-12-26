// Orchid: places with a battle background of their own. Written by
// dev_scripts/battle_backgrounds/install.py --game: don't edit by hand. Graphics only:
// the battle environment itself (Secret Power, Nature Power, Camouflage, the intro
// and the entry animation) still comes from the ground the player stands on.

static const u32 sBattleBackdropTiles_DampPath[] = INCGFX_U32("graphics/battle_environment/place_damp_path/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_DampPath[] = INCGFX_U32("graphics/battle_environment/place_damp_path/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_DampPath[] = INCGFX_U16("graphics/battle_environment/place_damp_path/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_DampPath[] = INCGFX_U16("graphics/battle_environment/place_damp_path/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_DampPath =
{
    .tileset = sBattleBackdropTiles_DampPath,
    .tilemap = sBattleBackdropTilemap_DampPath,
    .palette = sBattleBackdropPalette_DampPath,
    .paletteNight = sBattleBackdropPaletteNight_DampPath,
};

static const u32 sBattleBackdropTiles_GalangalForest[] = INCGFX_U32("graphics/battle_environment/place_galangal_forest/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_GalangalForest[] = INCGFX_U32("graphics/battle_environment/place_galangal_forest/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_GalangalForest[] = INCGFX_U16("graphics/battle_environment/place_galangal_forest/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_GalangalForest[] = INCGFX_U16("graphics/battle_environment/place_galangal_forest/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_GalangalForest =
{
    .tileset = sBattleBackdropTiles_GalangalForest,
    .tilemap = sBattleBackdropTilemap_GalangalForest,
    .palette = sBattleBackdropPalette_GalangalForest,
    .paletteNight = sBattleBackdropPaletteNight_GalangalForest,
};

static const u32 sBattleBackdropTiles_KantuPeak[] = INCGFX_U32("graphics/battle_environment/place_kantu_peak/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KantuPeak[] = INCGFX_U32("graphics/battle_environment/place_kantu_peak/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KantuPeak[] = INCGFX_U16("graphics/battle_environment/place_kantu_peak/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KantuPeak[] = INCGFX_U16("graphics/battle_environment/place_kantu_peak/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KantuPeak =
{
    .tileset = sBattleBackdropTiles_KantuPeak,
    .tilemap = sBattleBackdropTilemap_KantuPeak,
    .palette = sBattleBackdropPalette_KantuPeak,
    .paletteNight = sBattleBackdropPaletteNight_KantuPeak,
};

static const u32 sBattleBackdropTiles_Route315[] = INCGFX_U32("graphics/battle_environment/place_route315/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_Route315[] = INCGFX_U32("graphics/battle_environment/place_route315/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_Route315[] = INCGFX_U16("graphics/battle_environment/place_route315/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_Route315[] = INCGFX_U16("graphics/battle_environment/place_route315/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_Route315 =
{
    .tileset = sBattleBackdropTiles_Route315,
    .tilemap = sBattleBackdropTilemap_Route315,
    .palette = sBattleBackdropPalette_Route315,
    .paletteNight = sBattleBackdropPaletteNight_Route315,
};

static const u32 sBattleBackdropTiles_Route403[] = INCGFX_U32("graphics/battle_environment/place_route403/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_Route403[] = INCGFX_U32("graphics/battle_environment/place_route403/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_Route403[] = INCGFX_U16("graphics/battle_environment/place_route403/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_Route403[] = INCGFX_U16("graphics/battle_environment/place_route403/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_Route403 =
{
    .tileset = sBattleBackdropTiles_Route403,
    .tilemap = sBattleBackdropTilemap_Route403,
    .palette = sBattleBackdropPalette_Route403,
    .paletteNight = sBattleBackdropPaletteNight_Route403,
};

static const u32 sBattleBackdropTiles_VictoryVillage[] = INCGFX_U32("graphics/battle_environment/place_victory_village/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_VictoryVillage[] = INCGFX_U32("graphics/battle_environment/place_victory_village/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_VictoryVillage[] = INCGFX_U16("graphics/battle_environment/place_victory_village/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_VictoryVillage[] = INCGFX_U16("graphics/battle_environment/place_victory_village/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_VictoryVillage =
{
    .tileset = sBattleBackdropTiles_VictoryVillage,
    .tilemap = sBattleBackdropTilemap_VictoryVillage,
    .palette = sBattleBackdropPalette_VictoryVillage,
    .paletteNight = sBattleBackdropPaletteNight_VictoryVillage,
};

// A single map. Checked first, so a map can differ from the rest of its section.
static const struct { u8 mapGroup, mapNum; const struct BattleBackdrop *backdrop; } sBattleBackdropsByMap[] =
{
    { MAP_GROUP(MAP_POKEMON_LEAGUE), MAP_NUM(MAP_POKEMON_LEAGUE), &sBattleBackdrop_VictoryVillage },
};

// Every outdoor or underground map in a region map section (indoor maps keep theirs).
static const struct { u16 mapSec; const struct BattleBackdrop *backdrop; } sBattleBackdropsByMapSec[] =
{
    { MAPSEC_DAMP_PATH, &sBattleBackdrop_DampPath },
    { MAPSEC_GALANGAL_FOREST, &sBattleBackdrop_GalangalForest },
    { MAPSEC_KANTU_PEAK, &sBattleBackdrop_KantuPeak },
    { MAPSEC_ROUTE_315, &sBattleBackdrop_Route315 },
    { MAPSEC_ROUTE_403, &sBattleBackdrop_Route403 },
};
