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

static const u32 sBattleBackdropTiles_InAshfall[] = INCGFX_U32("graphics/battle_environment/place_in_ashfall/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InAshfall[] = INCGFX_U32("graphics/battle_environment/place_in_ashfall/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InAshfall[] = INCGFX_U16("graphics/battle_environment/place_in_ashfall/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InAshfall[] = INCGFX_U16("graphics/battle_environment/place_in_ashfall/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InAshfall =
{
    .tileset = sBattleBackdropTiles_InAshfall,
    .tilemap = sBattleBackdropTilemap_InAshfall,
    .palette = sBattleBackdropPalette_InAshfall,
    .paletteNight = sBattleBackdropPaletteNight_InAshfall,
};

static const u32 sBattleBackdropTiles_InCasino[] = INCGFX_U32("graphics/battle_environment/place_in_casino/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InCasino[] = INCGFX_U32("graphics/battle_environment/place_in_casino/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InCasino[] = INCGFX_U16("graphics/battle_environment/place_in_casino/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InCasino[] = INCGFX_U16("graphics/battle_environment/place_in_casino/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InCasino =
{
    .tileset = sBattleBackdropTiles_InCasino,
    .tilemap = sBattleBackdropTilemap_InCasino,
    .palette = sBattleBackdropPalette_InCasino,
    .paletteNight = sBattleBackdropPaletteNight_InCasino,
};

static const u32 sBattleBackdropTiles_InChanguBase[] = INCGFX_U32("graphics/battle_environment/place_in_changu_base/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InChanguBase[] = INCGFX_U32("graphics/battle_environment/place_in_changu_base/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InChanguBase[] = INCGFX_U16("graphics/battle_environment/place_in_changu_base/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InChanguBase[] = INCGFX_U16("graphics/battle_environment/place_in_changu_base/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InChanguBase =
{
    .tileset = sBattleBackdropTiles_InChanguBase,
    .tilemap = sBattleBackdropTilemap_InChanguBase,
    .palette = sBattleBackdropPalette_InChanguBase,
    .paletteNight = sBattleBackdropPaletteNight_InChanguBase,
};

static const u32 sBattleBackdropTiles_InChanguTower[] = INCGFX_U32("graphics/battle_environment/place_in_changu_tower/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InChanguTower[] = INCGFX_U32("graphics/battle_environment/place_in_changu_tower/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InChanguTower[] = INCGFX_U16("graphics/battle_environment/place_in_changu_tower/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InChanguTower[] = INCGFX_U16("graphics/battle_environment/place_in_changu_tower/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InChanguTower =
{
    .tileset = sBattleBackdropTiles_InChanguTower,
    .tilemap = sBattleBackdropTilemap_InChanguTower,
    .palette = sBattleBackdropPalette_InChanguTower,
    .paletteNight = sBattleBackdropPaletteNight_InChanguTower,
};

static const u32 sBattleBackdropTiles_InColdStore[] = INCGFX_U32("graphics/battle_environment/place_in_cold_store/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InColdStore[] = INCGFX_U32("graphics/battle_environment/place_in_cold_store/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InColdStore[] = INCGFX_U16("graphics/battle_environment/place_in_cold_store/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InColdStore[] = INCGFX_U16("graphics/battle_environment/place_in_cold_store/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InColdStore =
{
    .tileset = sBattleBackdropTiles_InColdStore,
    .tilemap = sBattleBackdropTilemap_InColdStore,
    .palette = sBattleBackdropPalette_InColdStore,
    .paletteNight = sBattleBackdropPaletteNight_InColdStore,
};

static const u32 sBattleBackdropTiles_InDesal[] = INCGFX_U32("graphics/battle_environment/place_in_desal/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InDesal[] = INCGFX_U32("graphics/battle_environment/place_in_desal/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InDesal[] = INCGFX_U16("graphics/battle_environment/place_in_desal/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InDesal[] = INCGFX_U16("graphics/battle_environment/place_in_desal/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InDesal =
{
    .tileset = sBattleBackdropTiles_InDesal,
    .tilemap = sBattleBackdropTilemap_InDesal,
    .palette = sBattleBackdropPalette_InDesal,
    .paletteNight = sBattleBackdropPaletteNight_InDesal,
};

static const u32 sBattleBackdropTiles_InHolonLab[] = INCGFX_U32("graphics/battle_environment/place_in_holon_lab/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InHolonLab[] = INCGFX_U32("graphics/battle_environment/place_in_holon_lab/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InHolonLab[] = INCGFX_U16("graphics/battle_environment/place_in_holon_lab/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InHolonLab[] = INCGFX_U16("graphics/battle_environment/place_in_holon_lab/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InHolonLab =
{
    .tileset = sBattleBackdropTiles_InHolonLab,
    .tilemap = sBattleBackdropTilemap_InHolonLab,
    .palette = sBattleBackdropPalette_InHolonLab,
    .paletteNight = sBattleBackdropPaletteNight_InHolonLab,
};

static const u32 sBattleBackdropTiles_InPowerPlant[] = INCGFX_U32("graphics/battle_environment/place_in_power_plant/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InPowerPlant[] = INCGFX_U32("graphics/battle_environment/place_in_power_plant/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InPowerPlant[] = INCGFX_U16("graphics/battle_environment/place_in_power_plant/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InPowerPlant[] = INCGFX_U16("graphics/battle_environment/place_in_power_plant/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InPowerPlant =
{
    .tileset = sBattleBackdropTiles_InPowerPlant,
    .tilemap = sBattleBackdropTilemap_InPowerPlant,
    .palette = sBattleBackdropPalette_InPowerPlant,
    .paletteNight = sBattleBackdropPaletteNight_InPowerPlant,
};

static const u32 sBattleBackdropTiles_InPunkDen[] = INCGFX_U32("graphics/battle_environment/place_in_punk_den/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InPunkDen[] = INCGFX_U32("graphics/battle_environment/place_in_punk_den/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InPunkDen[] = INCGFX_U16("graphics/battle_environment/place_in_punk_den/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InPunkDen[] = INCGFX_U16("graphics/battle_environment/place_in_punk_den/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InPunkDen =
{
    .tileset = sBattleBackdropTiles_InPunkDen,
    .tilemap = sBattleBackdropTilemap_InPunkDen,
    .palette = sBattleBackdropPalette_InPunkDen,
    .paletteNight = sBattleBackdropPaletteNight_InPunkDen,
};

static const u32 sBattleBackdropTiles_InResortGorgeous[] = INCGFX_U32("graphics/battle_environment/place_in_resort_gorgeous/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InResortGorgeous[] = INCGFX_U32("graphics/battle_environment/place_in_resort_gorgeous/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InResortGorgeous[] = INCGFX_U16("graphics/battle_environment/place_in_resort_gorgeous/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InResortGorgeous[] = INCGFX_U16("graphics/battle_environment/place_in_resort_gorgeous/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InResortGorgeous =
{
    .tileset = sBattleBackdropTiles_InResortGorgeous,
    .tilemap = sBattleBackdropTilemap_InResortGorgeous,
    .palette = sBattleBackdropPalette_InResortGorgeous,
    .paletteNight = sBattleBackdropPaletteNight_InResortGorgeous,
};

static const u32 sBattleBackdropTiles_InSeviiLab[] = INCGFX_U32("graphics/battle_environment/place_in_sevii_lab/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InSeviiLab[] = INCGFX_U32("graphics/battle_environment/place_in_sevii_lab/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InSeviiLab[] = INCGFX_U16("graphics/battle_environment/place_in_sevii_lab/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InSeviiLab[] = INCGFX_U16("graphics/battle_environment/place_in_sevii_lab/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InSeviiLab =
{
    .tileset = sBattleBackdropTiles_InSeviiLab,
    .tilemap = sBattleBackdropTilemap_InSeviiLab,
    .palette = sBattleBackdropPalette_InSeviiLab,
    .paletteNight = sBattleBackdropPaletteNight_InSeviiLab,
};

static const u32 sBattleBackdropTiles_InShip[] = INCGFX_U32("graphics/battle_environment/place_in_ship/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InShip[] = INCGFX_U32("graphics/battle_environment/place_in_ship/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InShip[] = INCGFX_U16("graphics/battle_environment/place_in_ship/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InShip[] = INCGFX_U16("graphics/battle_environment/place_in_ship/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InShip =
{
    .tileset = sBattleBackdropTiles_InShip,
    .tilemap = sBattleBackdropTilemap_InShip,
    .palette = sBattleBackdropPalette_InShip,
    .paletteNight = sBattleBackdropPaletteNight_InShip,
};

static const u32 sBattleBackdropTiles_InSilph[] = INCGFX_U32("graphics/battle_environment/place_in_silph/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InSilph[] = INCGFX_U32("graphics/battle_environment/place_in_silph/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InSilph[] = INCGFX_U16("graphics/battle_environment/place_in_silph/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InSilph[] = INCGFX_U16("graphics/battle_environment/place_in_silph/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InSilph =
{
    .tileset = sBattleBackdropTiles_InSilph,
    .tilemap = sBattleBackdropTilemap_InSilph,
    .palette = sBattleBackdropPalette_InSilph,
    .paletteNight = sBattleBackdropPaletteNight_InSilph,
};

static const u32 sBattleBackdropTiles_InUnits[] = INCGFX_U32("graphics/battle_environment/place_in_units/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_InUnits[] = INCGFX_U32("graphics/battle_environment/place_in_units/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_InUnits[] = INCGFX_U16("graphics/battle_environment/place_in_units/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_InUnits[] = INCGFX_U16("graphics/battle_environment/place_in_units/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_InUnits =
{
    .tileset = sBattleBackdropTiles_InUnits,
    .tilemap = sBattleBackdropTilemap_InUnits,
    .palette = sBattleBackdropPalette_InUnits,
    .paletteNight = sBattleBackdropPaletteNight_InUnits,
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

static const u32 sBattleBackdropTiles_KmDrakeCave[] = INCGFX_U32("graphics/battle_environment/place_km_drake_cave/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmDrakeCave[] = INCGFX_U32("graphics/battle_environment/place_km_drake_cave/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmDrakeCave[] = INCGFX_U16("graphics/battle_environment/place_km_drake_cave/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmDrakeCave[] = INCGFX_U16("graphics/battle_environment/place_km_drake_cave/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmDrakeCave =
{
    .tileset = sBattleBackdropTiles_KmDrakeCave,
    .tilemap = sBattleBackdropTilemap_KmDrakeCave,
    .palette = sBattleBackdropPalette_KmDrakeCave,
    .paletteNight = sBattleBackdropPaletteNight_KmDrakeCave,
};

static const u32 sBattleBackdropTiles_KmDrakeSide[] = INCGFX_U32("graphics/battle_environment/place_km_drake_side/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmDrakeSide[] = INCGFX_U32("graphics/battle_environment/place_km_drake_side/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmDrakeSide[] = INCGFX_U16("graphics/battle_environment/place_km_drake_side/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmDrakeSide[] = INCGFX_U16("graphics/battle_environment/place_km_drake_side/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmDrakeSide =
{
    .tileset = sBattleBackdropTiles_KmDrakeSide,
    .tilemap = sBattleBackdropTilemap_KmDrakeSide,
    .palette = sBattleBackdropPalette_KmDrakeSide,
    .paletteNight = sBattleBackdropPaletteNight_KmDrakeSide,
};

static const u32 sBattleBackdropTiles_KmFerrum[] = INCGFX_U32("graphics/battle_environment/place_km_ferrum/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmFerrum[] = INCGFX_U32("graphics/battle_environment/place_km_ferrum/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmFerrum[] = INCGFX_U16("graphics/battle_environment/place_km_ferrum/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmFerrum[] = INCGFX_U16("graphics/battle_environment/place_km_ferrum/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmFerrum =
{
    .tileset = sBattleBackdropTiles_KmFerrum,
    .tilemap = sBattleBackdropTilemap_KmFerrum,
    .palette = sBattleBackdropPalette_KmFerrum,
    .paletteNight = sBattleBackdropPaletteNight_KmFerrum,
};

static const u32 sBattleBackdropTiles_KmFrigoCave[] = INCGFX_U32("graphics/battle_environment/place_km_frigo_cave/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmFrigoCave[] = INCGFX_U32("graphics/battle_environment/place_km_frigo_cave/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmFrigoCave[] = INCGFX_U16("graphics/battle_environment/place_km_frigo_cave/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmFrigoCave[] = INCGFX_U16("graphics/battle_environment/place_km_frigo_cave/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmFrigoCave =
{
    .tileset = sBattleBackdropTiles_KmFrigoCave,
    .tilemap = sBattleBackdropTilemap_KmFrigoCave,
    .palette = sBattleBackdropPalette_KmFrigoCave,
    .paletteNight = sBattleBackdropPaletteNight_KmFrigoCave,
};

static const u32 sBattleBackdropTiles_KmFrigoOutside[] = INCGFX_U32("graphics/battle_environment/place_km_frigo_outside/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmFrigoOutside[] = INCGFX_U32("graphics/battle_environment/place_km_frigo_outside/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmFrigoOutside[] = INCGFX_U16("graphics/battle_environment/place_km_frigo_outside/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmFrigoOutside[] = INCGFX_U16("graphics/battle_environment/place_km_frigo_outside/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmFrigoOutside =
{
    .tileset = sBattleBackdropTiles_KmFrigoOutside,
    .tilemap = sBattleBackdropTilemap_KmFrigoOutside,
    .palette = sBattleBackdropPalette_KmFrigoOutside,
    .paletteNight = sBattleBackdropPaletteNight_KmFrigoOutside,
};

static const u32 sBattleBackdropTiles_KmGavani[] = INCGFX_U32("graphics/battle_environment/place_km_gavani/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmGavani[] = INCGFX_U32("graphics/battle_environment/place_km_gavani/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmGavani[] = INCGFX_U16("graphics/battle_environment/place_km_gavani/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmGavani[] = INCGFX_U16("graphics/battle_environment/place_km_gavani/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmGavani =
{
    .tileset = sBattleBackdropTiles_KmGavani,
    .tilemap = sBattleBackdropTilemap_KmGavani,
    .palette = sBattleBackdropPalette_KmGavani,
    .paletteNight = sBattleBackdropPaletteNight_KmGavani,
};

static const u32 sBattleBackdropTiles_KmHolonLake[] = INCGFX_U32("graphics/battle_environment/place_km_holon_lake/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmHolonLake[] = INCGFX_U32("graphics/battle_environment/place_km_holon_lake/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmHolonLake[] = INCGFX_U16("graphics/battle_environment/place_km_holon_lake/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmHolonLake[] = INCGFX_U16("graphics/battle_environment/place_km_holon_lake/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmHolonLake =
{
    .tileset = sBattleBackdropTiles_KmHolonLake,
    .tilemap = sBattleBackdropTilemap_KmHolonLake,
    .palette = sBattleBackdropPalette_KmHolonLake,
    .paletteNight = sBattleBackdropPaletteNight_KmHolonLake,
};

static const u32 sBattleBackdropTiles_KmHolonVillage[] = INCGFX_U32("graphics/battle_environment/place_km_holon_village/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmHolonVillage[] = INCGFX_U32("graphics/battle_environment/place_km_holon_village/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmHolonVillage[] = INCGFX_U16("graphics/battle_environment/place_km_holon_village/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmHolonVillage[] = INCGFX_U16("graphics/battle_environment/place_km_holon_village/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmHolonVillage =
{
    .tileset = sBattleBackdropTiles_KmHolonVillage,
    .tilemap = sBattleBackdropTilemap_KmHolonVillage,
    .palette = sBattleBackdropPalette_KmHolonVillage,
    .paletteNight = sBattleBackdropPaletteNight_KmHolonVillage,
};

static const u32 sBattleBackdropTiles_KmMirageForest[] = INCGFX_U32("graphics/battle_environment/place_km_mirage_forest/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmMirageForest[] = INCGFX_U32("graphics/battle_environment/place_km_mirage_forest/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmMirageForest[] = INCGFX_U16("graphics/battle_environment/place_km_mirage_forest/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmMirageForest[] = INCGFX_U16("graphics/battle_environment/place_km_mirage_forest/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmMirageForest =
{
    .tileset = sBattleBackdropTiles_KmMirageForest,
    .tilemap = sBattleBackdropTilemap_KmMirageForest,
    .palette = sBattleBackdropPalette_KmMirageForest,
    .paletteNight = sBattleBackdropPaletteNight_KmMirageForest,
};

static const u32 sBattleBackdropTiles_KmRegolis[] = INCGFX_U32("graphics/battle_environment/place_km_regolis/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmRegolis[] = INCGFX_U32("graphics/battle_environment/place_km_regolis/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmRegolis[] = INCGFX_U16("graphics/battle_environment/place_km_regolis/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmRegolis[] = INCGFX_U16("graphics/battle_environment/place_km_regolis/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmRegolis =
{
    .tileset = sBattleBackdropTiles_KmRegolis,
    .tilemap = sBattleBackdropTilemap_KmRegolis,
    .palette = sBattleBackdropPalette_KmRegolis,
    .paletteNight = sBattleBackdropPaletteNight_KmRegolis,
};

static const u32 sBattleBackdropTiles_KmTanoby[] = INCGFX_U32("graphics/battle_environment/place_km_tanoby/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmTanoby[] = INCGFX_U32("graphics/battle_environment/place_km_tanoby/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmTanoby[] = INCGFX_U16("graphics/battle_environment/place_km_tanoby/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmTanoby[] = INCGFX_U16("graphics/battle_environment/place_km_tanoby/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmTanoby =
{
    .tileset = sBattleBackdropTiles_KmTanoby,
    .tilemap = sBattleBackdropTilemap_KmTanoby,
    .palette = sBattleBackdropPalette_KmTanoby,
    .paletteNight = sBattleBackdropPaletteNight_KmTanoby,
};

static const u32 sBattleBackdropTiles_KmTanobyChamber[] = INCGFX_U32("graphics/battle_environment/place_km_tanoby_chamber/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmTanobyChamber[] = INCGFX_U32("graphics/battle_environment/place_km_tanoby_chamber/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmTanobyChamber[] = INCGFX_U16("graphics/battle_environment/place_km_tanoby_chamber/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmTanobyChamber[] = INCGFX_U16("graphics/battle_environment/place_km_tanoby_chamber/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmTanobyChamber =
{
    .tileset = sBattleBackdropTiles_KmTanobyChamber,
    .tilemap = sBattleBackdropTilemap_KmTanobyChamber,
    .palette = sBattleBackdropPalette_KmTanobyChamber,
    .paletteNight = sBattleBackdropPaletteNight_KmTanobyChamber,
};

static const u32 sBattleBackdropTiles_KmTunnels[] = INCGFX_U32("graphics/battle_environment/place_km_tunnels/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KmTunnels[] = INCGFX_U32("graphics/battle_environment/place_km_tunnels/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KmTunnels[] = INCGFX_U16("graphics/battle_environment/place_km_tunnels/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KmTunnels[] = INCGFX_U16("graphics/battle_environment/place_km_tunnels/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KmTunnels =
{
    .tileset = sBattleBackdropTiles_KmTunnels,
    .tilemap = sBattleBackdropTilemap_KmTunnels,
    .palette = sBattleBackdropPalette_KmTunnels,
    .paletteNight = sBattleBackdropPaletteNight_KmTunnels,
};

static const u32 sBattleBackdropTiles_KrDrakeBaseCamp[] = INCGFX_U32("graphics/battle_environment/place_kr_drake_base_camp/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KrDrakeBaseCamp[] = INCGFX_U32("graphics/battle_environment/place_kr_drake_base_camp/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KrDrakeBaseCamp[] = INCGFX_U16("graphics/battle_environment/place_kr_drake_base_camp/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KrDrakeBaseCamp[] = INCGFX_U16("graphics/battle_environment/place_kr_drake_base_camp/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KrDrakeBaseCamp =
{
    .tileset = sBattleBackdropTiles_KrDrakeBaseCamp,
    .tilemap = sBattleBackdropTilemap_KrDrakeBaseCamp,
    .palette = sBattleBackdropPalette_KrDrakeBaseCamp,
    .paletteNight = sBattleBackdropPaletteNight_KrDrakeBaseCamp,
};

static const u32 sBattleBackdropTiles_KrRimbaWood[] = INCGFX_U32("graphics/battle_environment/place_kr_rimba_wood/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KrRimbaWood[] = INCGFX_U32("graphics/battle_environment/place_kr_rimba_wood/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KrRimbaWood[] = INCGFX_U16("graphics/battle_environment/place_kr_rimba_wood/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KrRimbaWood[] = INCGFX_U16("graphics/battle_environment/place_kr_rimba_wood/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KrRimbaWood =
{
    .tileset = sBattleBackdropTiles_KrRimbaWood,
    .tilemap = sBattleBackdropTilemap_KrRimbaWood,
    .palette = sBattleBackdropPalette_KrRimbaWood,
    .paletteNight = sBattleBackdropPaletteNight_KrRimbaWood,
};

static const u32 sBattleBackdropTiles_KrRoute401[] = INCGFX_U32("graphics/battle_environment/place_kr_route401/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KrRoute401[] = INCGFX_U32("graphics/battle_environment/place_kr_route401/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KrRoute401[] = INCGFX_U16("graphics/battle_environment/place_kr_route401/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KrRoute401[] = INCGFX_U16("graphics/battle_environment/place_kr_route401/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KrRoute401 =
{
    .tileset = sBattleBackdropTiles_KrRoute401,
    .tilemap = sBattleBackdropTilemap_KrRoute401,
    .palette = sBattleBackdropPalette_KrRoute401,
    .paletteNight = sBattleBackdropPaletteNight_KrRoute401,
};

static const u32 sBattleBackdropTiles_KrRoute402[] = INCGFX_U32("graphics/battle_environment/place_kr_route402/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KrRoute402[] = INCGFX_U32("graphics/battle_environment/place_kr_route402/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KrRoute402[] = INCGFX_U16("graphics/battle_environment/place_kr_route402/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KrRoute402[] = INCGFX_U16("graphics/battle_environment/place_kr_route402/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KrRoute402 =
{
    .tileset = sBattleBackdropTiles_KrRoute402,
    .tilemap = sBattleBackdropTilemap_KrRoute402,
    .palette = sBattleBackdropPalette_KrRoute402,
    .paletteNight = sBattleBackdropPaletteNight_KrRoute402,
};

static const u32 sBattleBackdropTiles_KrRoute404[] = INCGFX_U32("graphics/battle_environment/place_kr_route404/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KrRoute404[] = INCGFX_U32("graphics/battle_environment/place_kr_route404/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KrRoute404[] = INCGFX_U16("graphics/battle_environment/place_kr_route404/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KrRoute404[] = INCGFX_U16("graphics/battle_environment/place_kr_route404/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KrRoute404 =
{
    .tileset = sBattleBackdropTiles_KrRoute404,
    .tilemap = sBattleBackdropTilemap_KrRoute404,
    .palette = sBattleBackdropPalette_KrRoute404,
    .paletteNight = sBattleBackdropPaletteNight_KrRoute404,
};

static const u32 sBattleBackdropTiles_KrRoute405[] = INCGFX_U32("graphics/battle_environment/place_kr_route405/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KrRoute405[] = INCGFX_U32("graphics/battle_environment/place_kr_route405/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KrRoute405[] = INCGFX_U16("graphics/battle_environment/place_kr_route405/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KrRoute405[] = INCGFX_U16("graphics/battle_environment/place_kr_route405/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KrRoute405 =
{
    .tileset = sBattleBackdropTiles_KrRoute405,
    .tilemap = sBattleBackdropTilemap_KrRoute405,
    .palette = sBattleBackdropPalette_KrRoute405,
    .paletteNight = sBattleBackdropPaletteNight_KrRoute405,
};

static const u32 sBattleBackdropTiles_KrRoute406[] = INCGFX_U32("graphics/battle_environment/place_kr_route406/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KrRoute406[] = INCGFX_U32("graphics/battle_environment/place_kr_route406/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KrRoute406[] = INCGFX_U16("graphics/battle_environment/place_kr_route406/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KrRoute406[] = INCGFX_U16("graphics/battle_environment/place_kr_route406/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KrRoute406 =
{
    .tileset = sBattleBackdropTiles_KrRoute406,
    .tilemap = sBattleBackdropTilemap_KrRoute406,
    .palette = sBattleBackdropPalette_KrRoute406,
    .paletteNight = sBattleBackdropPaletteNight_KrRoute406,
};

static const u32 sBattleBackdropTiles_KrRoute407[] = INCGFX_U32("graphics/battle_environment/place_kr_route407/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KrRoute407[] = INCGFX_U32("graphics/battle_environment/place_kr_route407/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KrRoute407[] = INCGFX_U16("graphics/battle_environment/place_kr_route407/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KrRoute407[] = INCGFX_U16("graphics/battle_environment/place_kr_route407/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KrRoute407 =
{
    .tileset = sBattleBackdropTiles_KrRoute407,
    .tilemap = sBattleBackdropTilemap_KrRoute407,
    .palette = sBattleBackdropPalette_KrRoute407,
    .paletteNight = sBattleBackdropPaletteNight_KrRoute407,
};

static const u32 sBattleBackdropTiles_KrRoute408[] = INCGFX_U32("graphics/battle_environment/place_kr_route408/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KrRoute408[] = INCGFX_U32("graphics/battle_environment/place_kr_route408/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KrRoute408[] = INCGFX_U16("graphics/battle_environment/place_kr_route408/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KrRoute408[] = INCGFX_U16("graphics/battle_environment/place_kr_route408/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KrRoute408 =
{
    .tileset = sBattleBackdropTiles_KrRoute408,
    .tilemap = sBattleBackdropTilemap_KrRoute408,
    .palette = sBattleBackdropPalette_KrRoute408,
    .paletteNight = sBattleBackdropPaletteNight_KrRoute408,
};

static const u32 sBattleBackdropTiles_KrRoute409[] = INCGFX_U32("graphics/battle_environment/place_kr_route409/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KrRoute409[] = INCGFX_U32("graphics/battle_environment/place_kr_route409/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KrRoute409[] = INCGFX_U16("graphics/battle_environment/place_kr_route409/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KrRoute409[] = INCGFX_U16("graphics/battle_environment/place_kr_route409/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KrRoute409 =
{
    .tileset = sBattleBackdropTiles_KrRoute409,
    .tilemap = sBattleBackdropTilemap_KrRoute409,
    .palette = sBattleBackdropPalette_KrRoute409,
    .paletteNight = sBattleBackdropPaletteNight_KrRoute409,
};

static const u32 sBattleBackdropTiles_KrRoute410[] = INCGFX_U32("graphics/battle_environment/place_kr_route410/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_KrRoute410[] = INCGFX_U32("graphics/battle_environment/place_kr_route410/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_KrRoute410[] = INCGFX_U16("graphics/battle_environment/place_kr_route410/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_KrRoute410[] = INCGFX_U16("graphics/battle_environment/place_kr_route410/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_KrRoute410 =
{
    .tileset = sBattleBackdropTiles_KrRoute410,
    .tilemap = sBattleBackdropTilemap_KrRoute410,
    .palette = sBattleBackdropPalette_KrRoute410,
    .paletteNight = sBattleBackdropPaletteNight_KrRoute410,
};

static const u32 sBattleBackdropTiles_LgChampion[] = INCGFX_U32("graphics/battle_environment/place_lg_champion/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_LgChampion[] = INCGFX_U32("graphics/battle_environment/place_lg_champion/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_LgChampion[] = INCGFX_U16("graphics/battle_environment/place_lg_champion/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_LgChampion[] = INCGFX_U16("graphics/battle_environment/place_lg_champion/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_LgChampion =
{
    .tileset = sBattleBackdropTiles_LgChampion,
    .tilemap = sBattleBackdropTilemap_LgChampion,
    .palette = sBattleBackdropPalette_LgChampion,
    .paletteNight = sBattleBackdropPaletteNight_LgChampion,
};

static const u32 sBattleBackdropTiles_LgRoom1Ghost[] = INCGFX_U32("graphics/battle_environment/place_lg_room1_ghost/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_LgRoom1Ghost[] = INCGFX_U32("graphics/battle_environment/place_lg_room1_ghost/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_LgRoom1Ghost[] = INCGFX_U16("graphics/battle_environment/place_lg_room1_ghost/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_LgRoom1Ghost[] = INCGFX_U16("graphics/battle_environment/place_lg_room1_ghost/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_LgRoom1Ghost =
{
    .tileset = sBattleBackdropTiles_LgRoom1Ghost,
    .tilemap = sBattleBackdropTilemap_LgRoom1Ghost,
    .palette = sBattleBackdropPalette_LgRoom1Ghost,
    .paletteNight = sBattleBackdropPaletteNight_LgRoom1Ghost,
};

static const u32 sBattleBackdropTiles_LgRoom2Fire[] = INCGFX_U32("graphics/battle_environment/place_lg_room2_fire/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_LgRoom2Fire[] = INCGFX_U32("graphics/battle_environment/place_lg_room2_fire/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_LgRoom2Fire[] = INCGFX_U16("graphics/battle_environment/place_lg_room2_fire/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_LgRoom2Fire[] = INCGFX_U16("graphics/battle_environment/place_lg_room2_fire/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_LgRoom2Fire =
{
    .tileset = sBattleBackdropTiles_LgRoom2Fire,
    .tilemap = sBattleBackdropTilemap_LgRoom2Fire,
    .palette = sBattleBackdropPalette_LgRoom2Fire,
    .paletteNight = sBattleBackdropPaletteNight_LgRoom2Fire,
};

static const u32 sBattleBackdropTiles_LgRoom3Steel[] = INCGFX_U32("graphics/battle_environment/place_lg_room3_steel/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_LgRoom3Steel[] = INCGFX_U32("graphics/battle_environment/place_lg_room3_steel/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_LgRoom3Steel[] = INCGFX_U16("graphics/battle_environment/place_lg_room3_steel/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_LgRoom3Steel[] = INCGFX_U16("graphics/battle_environment/place_lg_room3_steel/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_LgRoom3Steel =
{
    .tileset = sBattleBackdropTiles_LgRoom3Steel,
    .tilemap = sBattleBackdropTilemap_LgRoom3Steel,
    .palette = sBattleBackdropPalette_LgRoom3Steel,
    .paletteNight = sBattleBackdropPaletteNight_LgRoom3Steel,
};

static const u32 sBattleBackdropTiles_LgRoom4[] = INCGFX_U32("graphics/battle_environment/place_lg_room4/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_LgRoom4[] = INCGFX_U32("graphics/battle_environment/place_lg_room4/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_LgRoom4[] = INCGFX_U16("graphics/battle_environment/place_lg_room4/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_LgRoom4[] = INCGFX_U16("graphics/battle_environment/place_lg_room4/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_LgRoom4 =
{
    .tileset = sBattleBackdropTiles_LgRoom4,
    .tilemap = sBattleBackdropTilemap_LgRoom4,
    .palette = sBattleBackdropPalette_LgRoom4,
    .paletteNight = sBattleBackdropPaletteNight_LgRoom4,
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

static const u32 sBattleBackdropTiles_SaBerryForest[] = INCGFX_U32("graphics/battle_environment/place_sa_berry_forest/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaBerryForest[] = INCGFX_U32("graphics/battle_environment/place_sa_berry_forest/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaBerryForest[] = INCGFX_U16("graphics/battle_environment/place_sa_berry_forest/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaBerryForest[] = INCGFX_U16("graphics/battle_environment/place_sa_berry_forest/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaBerryForest =
{
    .tileset = sBattleBackdropTiles_SaBerryForest,
    .tilemap = sBattleBackdropTilemap_SaBerryForest,
    .palette = sBattleBackdropPalette_SaBerryForest,
    .paletteNight = sBattleBackdropPaletteNight_SaBerryForest,
};

static const u32 sBattleBackdropTiles_SaBondBridge[] = INCGFX_U32("graphics/battle_environment/place_sa_bond_bridge/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaBondBridge[] = INCGFX_U32("graphics/battle_environment/place_sa_bond_bridge/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaBondBridge[] = INCGFX_U16("graphics/battle_environment/place_sa_bond_bridge/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaBondBridge[] = INCGFX_U16("graphics/battle_environment/place_sa_bond_bridge/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaBondBridge =
{
    .tileset = sBattleBackdropTiles_SaBondBridge,
    .tilemap = sBattleBackdropTilemap_SaBondBridge,
    .palette = sBattleBackdropPalette_SaBondBridge,
    .paletteNight = sBattleBackdropPaletteNight_SaBondBridge,
};

static const u32 sBattleBackdropTiles_SaCapeBrink[] = INCGFX_U32("graphics/battle_environment/place_sa_cape_brink/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaCapeBrink[] = INCGFX_U32("graphics/battle_environment/place_sa_cape_brink/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaCapeBrink[] = INCGFX_U16("graphics/battle_environment/place_sa_cape_brink/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaCapeBrink[] = INCGFX_U16("graphics/battle_environment/place_sa_cape_brink/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaCapeBrink =
{
    .tileset = sBattleBackdropTiles_SaCapeBrink,
    .tilemap = sBattleBackdropTilemap_SaCapeBrink,
    .palette = sBattleBackdropPalette_SaCapeBrink,
    .paletteNight = sBattleBackdropPaletteNight_SaCapeBrink,
};

static const u32 sBattleBackdropTiles_SaDunsparceTunnel[] = INCGFX_U32("graphics/battle_environment/place_sa_dunsparce_tunnel/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaDunsparceTunnel[] = INCGFX_U32("graphics/battle_environment/place_sa_dunsparce_tunnel/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaDunsparceTunnel[] = INCGFX_U16("graphics/battle_environment/place_sa_dunsparce_tunnel/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaDunsparceTunnel[] = INCGFX_U16("graphics/battle_environment/place_sa_dunsparce_tunnel/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaDunsparceTunnel =
{
    .tileset = sBattleBackdropTiles_SaDunsparceTunnel,
    .tilemap = sBattleBackdropTilemap_SaDunsparceTunnel,
    .palette = sBattleBackdropPalette_SaDunsparceTunnel,
    .paletteNight = sBattleBackdropPaletteNight_SaDunsparceTunnel,
};

static const u32 sBattleBackdropTiles_SaFourIsland[] = INCGFX_U32("graphics/battle_environment/place_sa_four_island/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaFourIsland[] = INCGFX_U32("graphics/battle_environment/place_sa_four_island/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaFourIsland[] = INCGFX_U16("graphics/battle_environment/place_sa_four_island/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaFourIsland[] = INCGFX_U16("graphics/battle_environment/place_sa_four_island/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaFourIsland =
{
    .tileset = sBattleBackdropTiles_SaFourIsland,
    .tilemap = sBattleBackdropTilemap_SaFourIsland,
    .palette = sBattleBackdropPalette_SaFourIsland,
    .paletteNight = sBattleBackdropPaletteNight_SaFourIsland,
};

static const u32 sBattleBackdropTiles_SaIcefallCave[] = INCGFX_U32("graphics/battle_environment/place_sa_icefall_cave/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaIcefallCave[] = INCGFX_U32("graphics/battle_environment/place_sa_icefall_cave/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaIcefallCave[] = INCGFX_U16("graphics/battle_environment/place_sa_icefall_cave/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaIcefallCave[] = INCGFX_U16("graphics/battle_environment/place_sa_icefall_cave/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaIcefallCave =
{
    .tileset = sBattleBackdropTiles_SaIcefallCave,
    .tilemap = sBattleBackdropTilemap_SaIcefallCave,
    .palette = sBattleBackdropPalette_SaIcefallCave,
    .paletteNight = sBattleBackdropPaletteNight_SaIcefallCave,
};

static const u32 sBattleBackdropTiles_SaKindleRoad[] = INCGFX_U32("graphics/battle_environment/place_sa_kindle_road/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaKindleRoad[] = INCGFX_U32("graphics/battle_environment/place_sa_kindle_road/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaKindleRoad[] = INCGFX_U16("graphics/battle_environment/place_sa_kindle_road/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaKindleRoad[] = INCGFX_U16("graphics/battle_environment/place_sa_kindle_road/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaKindleRoad =
{
    .tileset = sBattleBackdropTiles_SaKindleRoad,
    .tilemap = sBattleBackdropTilemap_SaKindleRoad,
    .palette = sBattleBackdropPalette_SaKindleRoad,
    .paletteNight = sBattleBackdropPaletteNight_SaKindleRoad,
};

static const u32 sBattleBackdropTiles_SaMtEmber[] = INCGFX_U32("graphics/battle_environment/place_sa_mt_ember/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaMtEmber[] = INCGFX_U32("graphics/battle_environment/place_sa_mt_ember/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaMtEmber[] = INCGFX_U16("graphics/battle_environment/place_sa_mt_ember/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaMtEmber[] = INCGFX_U16("graphics/battle_environment/place_sa_mt_ember/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaMtEmber =
{
    .tileset = sBattleBackdropTiles_SaMtEmber,
    .tilemap = sBattleBackdropTilemap_SaMtEmber,
    .palette = sBattleBackdropPalette_SaMtEmber,
    .paletteNight = sBattleBackdropPaletteNight_SaMtEmber,
};

static const u32 sBattleBackdropTiles_SaMtEmberExterior[] = INCGFX_U32("graphics/battle_environment/place_sa_mt_ember_exterior/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaMtEmberExterior[] = INCGFX_U32("graphics/battle_environment/place_sa_mt_ember_exterior/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaMtEmberExterior[] = INCGFX_U16("graphics/battle_environment/place_sa_mt_ember_exterior/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaMtEmberExterior[] = INCGFX_U16("graphics/battle_environment/place_sa_mt_ember_exterior/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaMtEmberExterior =
{
    .tileset = sBattleBackdropTiles_SaMtEmberExterior,
    .tilemap = sBattleBackdropTilemap_SaMtEmberExterior,
    .palette = sBattleBackdropPalette_SaMtEmberExterior,
    .paletteNight = sBattleBackdropPaletteNight_SaMtEmberExterior,
};

static const u32 sBattleBackdropTiles_SaOneIsland[] = INCGFX_U32("graphics/battle_environment/place_sa_one_island/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaOneIsland[] = INCGFX_U32("graphics/battle_environment/place_sa_one_island/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaOneIsland[] = INCGFX_U16("graphics/battle_environment/place_sa_one_island/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaOneIsland[] = INCGFX_U16("graphics/battle_environment/place_sa_one_island/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaOneIsland =
{
    .tileset = sBattleBackdropTiles_SaOneIsland,
    .tilemap = sBattleBackdropTilemap_SaOneIsland,
    .palette = sBattleBackdropPalette_SaOneIsland,
    .paletteNight = sBattleBackdropPaletteNight_SaOneIsland,
};

static const u32 sBattleBackdropTiles_SaThreeIsland[] = INCGFX_U32("graphics/battle_environment/place_sa_three_island/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaThreeIsland[] = INCGFX_U32("graphics/battle_environment/place_sa_three_island/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaThreeIsland[] = INCGFX_U16("graphics/battle_environment/place_sa_three_island/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaThreeIsland[] = INCGFX_U16("graphics/battle_environment/place_sa_three_island/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaThreeIsland =
{
    .tileset = sBattleBackdropTiles_SaThreeIsland,
    .tilemap = sBattleBackdropTilemap_SaThreeIsland,
    .palette = sBattleBackdropPalette_SaThreeIsland,
    .paletteNight = sBattleBackdropPaletteNight_SaThreeIsland,
};

static const u32 sBattleBackdropTiles_SaThreeIslePort[] = INCGFX_U32("graphics/battle_environment/place_sa_three_isle_port/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaThreeIslePort[] = INCGFX_U32("graphics/battle_environment/place_sa_three_isle_port/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaThreeIslePort[] = INCGFX_U16("graphics/battle_environment/place_sa_three_isle_port/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaThreeIslePort[] = INCGFX_U16("graphics/battle_environment/place_sa_three_isle_port/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaThreeIslePort =
{
    .tileset = sBattleBackdropTiles_SaThreeIslePort,
    .tilemap = sBattleBackdropTilemap_SaThreeIslePort,
    .palette = sBattleBackdropPalette_SaThreeIslePort,
    .paletteNight = sBattleBackdropPaletteNight_SaThreeIslePort,
};

static const u32 sBattleBackdropTiles_SaTreasureBeach[] = INCGFX_U32("graphics/battle_environment/place_sa_treasure_beach/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaTreasureBeach[] = INCGFX_U32("graphics/battle_environment/place_sa_treasure_beach/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaTreasureBeach[] = INCGFX_U16("graphics/battle_environment/place_sa_treasure_beach/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaTreasureBeach[] = INCGFX_U16("graphics/battle_environment/place_sa_treasure_beach/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaTreasureBeach =
{
    .tileset = sBattleBackdropTiles_SaTreasureBeach,
    .tilemap = sBattleBackdropTilemap_SaTreasureBeach,
    .palette = sBattleBackdropPalette_SaTreasureBeach,
    .paletteNight = sBattleBackdropPaletteNight_SaTreasureBeach,
};

static const u32 sBattleBackdropTiles_SaTwoIsland[] = INCGFX_U32("graphics/battle_environment/place_sa_two_island/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SaTwoIsland[] = INCGFX_U32("graphics/battle_environment/place_sa_two_island/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SaTwoIsland[] = INCGFX_U16("graphics/battle_environment/place_sa_two_island/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SaTwoIsland[] = INCGFX_U16("graphics/battle_environment/place_sa_two_island/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SaTwoIsland =
{
    .tileset = sBattleBackdropTiles_SaTwoIsland,
    .tilemap = sBattleBackdropTilemap_SaTwoIsland,
    .palette = sBattleBackdropPalette_SaTwoIsland,
    .paletteNight = sBattleBackdropPaletteNight_SaTwoIsland,
};

static const u32 sBattleBackdropTiles_SbAlteringCave[] = INCGFX_U32("graphics/battle_environment/place_sb_altering_cave/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbAlteringCave[] = INCGFX_U32("graphics/battle_environment/place_sb_altering_cave/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbAlteringCave[] = INCGFX_U16("graphics/battle_environment/place_sb_altering_cave/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbAlteringCave[] = INCGFX_U16("graphics/battle_environment/place_sb_altering_cave/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbAlteringCave =
{
    .tileset = sBattleBackdropTiles_SbAlteringCave,
    .tilemap = sBattleBackdropTilemap_SbAlteringCave,
    .palette = sBattleBackdropPalette_SbAlteringCave,
    .paletteNight = sBattleBackdropPaletteNight_SbAlteringCave,
};

static const u32 sBattleBackdropTiles_SbCanyonEntrance[] = INCGFX_U32("graphics/battle_environment/place_sb_canyon_entrance/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbCanyonEntrance[] = INCGFX_U32("graphics/battle_environment/place_sb_canyon_entrance/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbCanyonEntrance[] = INCGFX_U16("graphics/battle_environment/place_sb_canyon_entrance/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbCanyonEntrance[] = INCGFX_U16("graphics/battle_environment/place_sb_canyon_entrance/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbCanyonEntrance =
{
    .tileset = sBattleBackdropTiles_SbCanyonEntrance,
    .tilemap = sBattleBackdropTilemap_SbCanyonEntrance,
    .palette = sBattleBackdropPalette_SbCanyonEntrance,
    .paletteNight = sBattleBackdropPaletteNight_SbCanyonEntrance,
};

static const u32 sBattleBackdropTiles_SbFiveIsland[] = INCGFX_U32("graphics/battle_environment/place_sb_five_island/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbFiveIsland[] = INCGFX_U32("graphics/battle_environment/place_sb_five_island/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbFiveIsland[] = INCGFX_U16("graphics/battle_environment/place_sb_five_island/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbFiveIsland[] = INCGFX_U16("graphics/battle_environment/place_sb_five_island/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbFiveIsland =
{
    .tileset = sBattleBackdropTiles_SbFiveIsland,
    .tilemap = sBattleBackdropTilemap_SbFiveIsland,
    .palette = sBattleBackdropPalette_SbFiveIsland,
    .paletteNight = sBattleBackdropPaletteNight_SbFiveIsland,
};

static const u32 sBattleBackdropTiles_SbFiveMeadow[] = INCGFX_U32("graphics/battle_environment/place_sb_five_meadow/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbFiveMeadow[] = INCGFX_U32("graphics/battle_environment/place_sb_five_meadow/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbFiveMeadow[] = INCGFX_U16("graphics/battle_environment/place_sb_five_meadow/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbFiveMeadow[] = INCGFX_U16("graphics/battle_environment/place_sb_five_meadow/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbFiveMeadow =
{
    .tileset = sBattleBackdropTiles_SbFiveMeadow,
    .tilemap = sBattleBackdropTilemap_SbFiveMeadow,
    .palette = sBattleBackdropPalette_SbFiveMeadow,
    .paletteNight = sBattleBackdropPaletteNight_SbFiveMeadow,
};

static const u32 sBattleBackdropTiles_SbGreenPath[] = INCGFX_U32("graphics/battle_environment/place_sb_green_path/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbGreenPath[] = INCGFX_U32("graphics/battle_environment/place_sb_green_path/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbGreenPath[] = INCGFX_U16("graphics/battle_environment/place_sb_green_path/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbGreenPath[] = INCGFX_U16("graphics/battle_environment/place_sb_green_path/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbGreenPath =
{
    .tileset = sBattleBackdropTiles_SbGreenPath,
    .tilemap = sBattleBackdropTilemap_SbGreenPath,
    .palette = sBattleBackdropPalette_SbGreenPath,
    .paletteNight = sBattleBackdropPaletteNight_SbGreenPath,
};

static const u32 sBattleBackdropTiles_SbMemorialPillar[] = INCGFX_U32("graphics/battle_environment/place_sb_memorial_pillar/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbMemorialPillar[] = INCGFX_U32("graphics/battle_environment/place_sb_memorial_pillar/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbMemorialPillar[] = INCGFX_U16("graphics/battle_environment/place_sb_memorial_pillar/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbMemorialPillar[] = INCGFX_U16("graphics/battle_environment/place_sb_memorial_pillar/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbMemorialPillar =
{
    .tileset = sBattleBackdropTiles_SbMemorialPillar,
    .tilemap = sBattleBackdropTilemap_SbMemorialPillar,
    .palette = sBattleBackdropPalette_SbMemorialPillar,
    .paletteNight = sBattleBackdropPaletteNight_SbMemorialPillar,
};

static const u32 sBattleBackdropTiles_SbOutcastIsland[] = INCGFX_U32("graphics/battle_environment/place_sb_outcast_island/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbOutcastIsland[] = INCGFX_U32("graphics/battle_environment/place_sb_outcast_island/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbOutcastIsland[] = INCGFX_U16("graphics/battle_environment/place_sb_outcast_island/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbOutcastIsland[] = INCGFX_U16("graphics/battle_environment/place_sb_outcast_island/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbOutcastIsland =
{
    .tileset = sBattleBackdropTiles_SbOutcastIsland,
    .tilemap = sBattleBackdropTilemap_SbOutcastIsland,
    .palette = sBattleBackdropPalette_SbOutcastIsland,
    .paletteNight = sBattleBackdropPaletteNight_SbOutcastIsland,
};

static const u32 sBattleBackdropTiles_SbPatternBush[] = INCGFX_U32("graphics/battle_environment/place_sb_pattern_bush/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbPatternBush[] = INCGFX_U32("graphics/battle_environment/place_sb_pattern_bush/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbPatternBush[] = INCGFX_U16("graphics/battle_environment/place_sb_pattern_bush/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbPatternBush[] = INCGFX_U16("graphics/battle_environment/place_sb_pattern_bush/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbPatternBush =
{
    .tileset = sBattleBackdropTiles_SbPatternBush,
    .tilemap = sBattleBackdropTilemap_SbPatternBush,
    .palette = sBattleBackdropPalette_SbPatternBush,
    .paletteNight = sBattleBackdropPaletteNight_SbPatternBush,
};

static const u32 sBattleBackdropTiles_SbRuinValley[] = INCGFX_U32("graphics/battle_environment/place_sb_ruin_valley/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbRuinValley[] = INCGFX_U32("graphics/battle_environment/place_sb_ruin_valley/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbRuinValley[] = INCGFX_U16("graphics/battle_environment/place_sb_ruin_valley/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbRuinValley[] = INCGFX_U16("graphics/battle_environment/place_sb_ruin_valley/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbRuinValley =
{
    .tileset = sBattleBackdropTiles_SbRuinValley,
    .tilemap = sBattleBackdropTilemap_SbRuinValley,
    .palette = sBattleBackdropPalette_SbRuinValley,
    .paletteNight = sBattleBackdropPaletteNight_SbRuinValley,
};

static const u32 sBattleBackdropTiles_SbSevaultCanyon[] = INCGFX_U32("graphics/battle_environment/place_sb_sevault_canyon/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbSevaultCanyon[] = INCGFX_U32("graphics/battle_environment/place_sb_sevault_canyon/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbSevaultCanyon[] = INCGFX_U16("graphics/battle_environment/place_sb_sevault_canyon/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbSevaultCanyon[] = INCGFX_U16("graphics/battle_environment/place_sb_sevault_canyon/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbSevaultCanyon =
{
    .tileset = sBattleBackdropTiles_SbSevaultCanyon,
    .tilemap = sBattleBackdropTilemap_SbSevaultCanyon,
    .palette = sBattleBackdropPalette_SbSevaultCanyon,
    .paletteNight = sBattleBackdropPaletteNight_SbSevaultCanyon,
};

static const u32 sBattleBackdropTiles_SbSevenIsland[] = INCGFX_U32("graphics/battle_environment/place_sb_seven_island/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbSevenIsland[] = INCGFX_U32("graphics/battle_environment/place_sb_seven_island/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbSevenIsland[] = INCGFX_U16("graphics/battle_environment/place_sb_seven_island/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbSevenIsland[] = INCGFX_U16("graphics/battle_environment/place_sb_seven_island/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbSevenIsland =
{
    .tileset = sBattleBackdropTiles_SbSevenIsland,
    .tilemap = sBattleBackdropTilemap_SbSevenIsland,
    .palette = sBattleBackdropPalette_SbSevenIsland,
    .paletteNight = sBattleBackdropPaletteNight_SbSevenIsland,
};

static const u32 sBattleBackdropTiles_SbSixIsland[] = INCGFX_U32("graphics/battle_environment/place_sb_six_island/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbSixIsland[] = INCGFX_U32("graphics/battle_environment/place_sb_six_island/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbSixIsland[] = INCGFX_U16("graphics/battle_environment/place_sb_six_island/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbSixIsland[] = INCGFX_U16("graphics/battle_environment/place_sb_six_island/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbSixIsland =
{
    .tileset = sBattleBackdropTiles_SbSixIsland,
    .tilemap = sBattleBackdropTilemap_SbSixIsland,
    .palette = sBattleBackdropPalette_SbSixIsland,
    .paletteNight = sBattleBackdropPaletteNight_SbSixIsland,
};

static const u32 sBattleBackdropTiles_SbTanobyChamber[] = INCGFX_U32("graphics/battle_environment/place_sb_tanoby_chamber/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbTanobyChamber[] = INCGFX_U32("graphics/battle_environment/place_sb_tanoby_chamber/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbTanobyChamber[] = INCGFX_U16("graphics/battle_environment/place_sb_tanoby_chamber/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbTanobyChamber[] = INCGFX_U16("graphics/battle_environment/place_sb_tanoby_chamber/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbTanobyChamber =
{
    .tileset = sBattleBackdropTiles_SbTanobyChamber,
    .tilemap = sBattleBackdropTilemap_SbTanobyChamber,
    .palette = sBattleBackdropPalette_SbTanobyChamber,
    .paletteNight = sBattleBackdropPaletteNight_SbTanobyChamber,
};

static const u32 sBattleBackdropTiles_SbTanobyRuins[] = INCGFX_U32("graphics/battle_environment/place_sb_tanoby_ruins/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbTanobyRuins[] = INCGFX_U32("graphics/battle_environment/place_sb_tanoby_ruins/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbTanobyRuins[] = INCGFX_U16("graphics/battle_environment/place_sb_tanoby_ruins/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbTanobyRuins[] = INCGFX_U16("graphics/battle_environment/place_sb_tanoby_ruins/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbTanobyRuins =
{
    .tileset = sBattleBackdropTiles_SbTanobyRuins,
    .tilemap = sBattleBackdropTilemap_SbTanobyRuins,
    .palette = sBattleBackdropPalette_SbTanobyRuins,
    .paletteNight = sBattleBackdropPaletteNight_SbTanobyRuins,
};

static const u32 sBattleBackdropTiles_SbWaterPath[] = INCGFX_U32("graphics/battle_environment/place_sb_water_path/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SbWaterPath[] = INCGFX_U32("graphics/battle_environment/place_sb_water_path/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SbWaterPath[] = INCGFX_U16("graphics/battle_environment/place_sb_water_path/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SbWaterPath[] = INCGFX_U16("graphics/battle_environment/place_sb_water_path/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SbWaterPath =
{
    .tileset = sBattleBackdropTiles_SbWaterPath,
    .tilemap = sBattleBackdropTilemap_SbWaterPath,
    .palette = sBattleBackdropPalette_SbWaterPath,
    .paletteNight = sBattleBackdropPaletteNight_SbWaterPath,
};

static const u32 sBattleBackdropTiles_ScLostCave[] = INCGFX_U32("graphics/battle_environment/place_sc_lost_cave/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_ScLostCave[] = INCGFX_U32("graphics/battle_environment/place_sc_lost_cave/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_ScLostCave[] = INCGFX_U16("graphics/battle_environment/place_sc_lost_cave/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_ScLostCave[] = INCGFX_U16("graphics/battle_environment/place_sc_lost_cave/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_ScLostCave =
{
    .tileset = sBattleBackdropTiles_ScLostCave,
    .tilemap = sBattleBackdropTilemap_ScLostCave,
    .palette = sBattleBackdropPalette_ScLostCave,
    .paletteNight = sBattleBackdropPaletteNight_ScLostCave,
};

static const u32 sBattleBackdropTiles_ScMagmaPass[] = INCGFX_U32("graphics/battle_environment/place_sc_magma_pass/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_ScMagmaPass[] = INCGFX_U32("graphics/battle_environment/place_sc_magma_pass/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_ScMagmaPass[] = INCGFX_U16("graphics/battle_environment/place_sc_magma_pass/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_ScMagmaPass[] = INCGFX_U16("graphics/battle_environment/place_sc_magma_pass/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_ScMagmaPass =
{
    .tileset = sBattleBackdropTiles_ScMagmaPass,
    .tilemap = sBattleBackdropTilemap_ScMagmaPass,
    .palette = sBattleBackdropPalette_ScMagmaPass,
    .paletteNight = sBattleBackdropPaletteNight_ScMagmaPass,
};

static const u32 sBattleBackdropTiles_ScNavelRock[] = INCGFX_U32("graphics/battle_environment/place_sc_navel_rock/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_ScNavelRock[] = INCGFX_U32("graphics/battle_environment/place_sc_navel_rock/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_ScNavelRock[] = INCGFX_U16("graphics/battle_environment/place_sc_navel_rock/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_ScNavelRock[] = INCGFX_U16("graphics/battle_environment/place_sc_navel_rock/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_ScNavelRock =
{
    .tileset = sBattleBackdropTiles_ScNavelRock,
    .tilemap = sBattleBackdropTilemap_ScNavelRock,
    .palette = sBattleBackdropPalette_ScNavelRock,
    .paletteNight = sBattleBackdropPaletteNight_ScNavelRock,
};

static const u32 sBattleBackdropTiles_ScNavelRockTop[] = INCGFX_U32("graphics/battle_environment/place_sc_navel_rock_top/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_ScNavelRockTop[] = INCGFX_U32("graphics/battle_environment/place_sc_navel_rock_top/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_ScNavelRockTop[] = INCGFX_U16("graphics/battle_environment/place_sc_navel_rock_top/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_ScNavelRockTop[] = INCGFX_U16("graphics/battle_environment/place_sc_navel_rock_top/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_ScNavelRockTop =
{
    .tileset = sBattleBackdropTiles_ScNavelRockTop,
    .tilemap = sBattleBackdropTilemap_ScNavelRockTop,
    .palette = sBattleBackdropPalette_ScNavelRockTop,
    .paletteNight = sBattleBackdropPaletteNight_ScNavelRockTop,
};

static const u32 sBattleBackdropTiles_SxEightIsland[] = INCGFX_U32("graphics/battle_environment/place_sx_eight_island/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SxEightIsland[] = INCGFX_U32("graphics/battle_environment/place_sx_eight_island/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SxEightIsland[] = INCGFX_U16("graphics/battle_environment/place_sx_eight_island/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SxEightIsland[] = INCGFX_U16("graphics/battle_environment/place_sx_eight_island/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SxEightIsland =
{
    .tileset = sBattleBackdropTiles_SxEightIsland,
    .tilemap = sBattleBackdropTilemap_SxEightIsland,
    .palette = sBattleBackdropPalette_SxEightIsland,
    .paletteNight = sBattleBackdropPaletteNight_SxEightIsland,
};

static const u32 sBattleBackdropTiles_SxNineIsland[] = INCGFX_U32("graphics/battle_environment/place_sx_nine_island/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SxNineIsland[] = INCGFX_U32("graphics/battle_environment/place_sx_nine_island/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SxNineIsland[] = INCGFX_U16("graphics/battle_environment/place_sx_nine_island/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SxNineIsland[] = INCGFX_U16("graphics/battle_environment/place_sx_nine_island/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SxNineIsland =
{
    .tileset = sBattleBackdropTiles_SxNineIsland,
    .tilemap = sBattleBackdropTilemap_SxNineIsland,
    .palette = sBattleBackdropPalette_SxNineIsland,
    .paletteNight = sBattleBackdropPaletteNight_SxNineIsland,
};

static const u32 sBattleBackdropTiles_SxResortGorgeous[] = INCGFX_U32("graphics/battle_environment/place_sx_resort_gorgeous/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SxResortGorgeous[] = INCGFX_U32("graphics/battle_environment/place_sx_resort_gorgeous/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SxResortGorgeous[] = INCGFX_U16("graphics/battle_environment/place_sx_resort_gorgeous/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SxResortGorgeous[] = INCGFX_U16("graphics/battle_environment/place_sx_resort_gorgeous/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SxResortGorgeous =
{
    .tileset = sBattleBackdropTiles_SxResortGorgeous,
    .tilemap = sBattleBackdropTilemap_SxResortGorgeous,
    .palette = sBattleBackdropPalette_SxResortGorgeous,
    .paletteNight = sBattleBackdropPaletteNight_SxResortGorgeous,
};

static const u32 sBattleBackdropTiles_SxStraitFourFive[] = INCGFX_U32("graphics/battle_environment/place_sx_strait_four_five/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SxStraitFourFive[] = INCGFX_U32("graphics/battle_environment/place_sx_strait_four_five/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SxStraitFourFive[] = INCGFX_U16("graphics/battle_environment/place_sx_strait_four_five/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SxStraitFourFive[] = INCGFX_U16("graphics/battle_environment/place_sx_strait_four_five/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SxStraitFourFive =
{
    .tileset = sBattleBackdropTiles_SxStraitFourFive,
    .tilemap = sBattleBackdropTilemap_SxStraitFourFive,
    .palette = sBattleBackdropPalette_SxStraitFourFive,
    .paletteNight = sBattleBackdropPaletteNight_SxStraitFourFive,
};

static const u32 sBattleBackdropTiles_SxStraitOneTwo[] = INCGFX_U32("graphics/battle_environment/place_sx_strait_one_two/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SxStraitOneTwo[] = INCGFX_U32("graphics/battle_environment/place_sx_strait_one_two/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SxStraitOneTwo[] = INCGFX_U16("graphics/battle_environment/place_sx_strait_one_two/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SxStraitOneTwo[] = INCGFX_U16("graphics/battle_environment/place_sx_strait_one_two/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SxStraitOneTwo =
{
    .tileset = sBattleBackdropTiles_SxStraitOneTwo,
    .tilemap = sBattleBackdropTilemap_SxStraitOneTwo,
    .palette = sBattleBackdropPalette_SxStraitOneTwo,
    .paletteNight = sBattleBackdropPaletteNight_SxStraitOneTwo,
};

static const u32 sBattleBackdropTiles_SxStraitSixSeven[] = INCGFX_U32("graphics/battle_environment/place_sx_strait_six_seven/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SxStraitSixSeven[] = INCGFX_U32("graphics/battle_environment/place_sx_strait_six_seven/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SxStraitSixSeven[] = INCGFX_U16("graphics/battle_environment/place_sx_strait_six_seven/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SxStraitSixSeven[] = INCGFX_U16("graphics/battle_environment/place_sx_strait_six_seven/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SxStraitSixSeven =
{
    .tileset = sBattleBackdropTiles_SxStraitSixSeven,
    .tilemap = sBattleBackdropTilemap_SxStraitSixSeven,
    .palette = sBattleBackdropPalette_SxStraitSixSeven,
    .paletteNight = sBattleBackdropPaletteNight_SxStraitSixSeven,
};

static const u32 sBattleBackdropTiles_SxStraitTwoThree[] = INCGFX_U32("graphics/battle_environment/place_sx_strait_two_three/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SxStraitTwoThree[] = INCGFX_U32("graphics/battle_environment/place_sx_strait_two_three/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SxStraitTwoThree[] = INCGFX_U16("graphics/battle_environment/place_sx_strait_two_three/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SxStraitTwoThree[] = INCGFX_U16("graphics/battle_environment/place_sx_strait_two_three/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SxStraitTwoThree =
{
    .tileset = sBattleBackdropTiles_SxStraitTwoThree,
    .tilemap = sBattleBackdropTilemap_SxStraitTwoThree,
    .palette = sBattleBackdropPalette_SxStraitTwoThree,
    .paletteNight = sBattleBackdropPaletteNight_SxStraitTwoThree,
};

static const u32 sBattleBackdropTiles_SxWaterLabyrinth[] = INCGFX_U32("graphics/battle_environment/place_sx_water_labyrinth/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_SxWaterLabyrinth[] = INCGFX_U32("graphics/battle_environment/place_sx_water_labyrinth/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_SxWaterLabyrinth[] = INCGFX_U16("graphics/battle_environment/place_sx_water_labyrinth/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_SxWaterLabyrinth[] = INCGFX_U16("graphics/battle_environment/place_sx_water_labyrinth/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_SxWaterLabyrinth =
{
    .tileset = sBattleBackdropTiles_SxWaterLabyrinth,
    .tilemap = sBattleBackdropTilemap_SxWaterLabyrinth,
    .palette = sBattleBackdropPalette_SxWaterLabyrinth,
    .paletteNight = sBattleBackdropPaletteNight_SxWaterLabyrinth,
};

static const u32 sBattleBackdropTiles_TmBattleResort[] = INCGFX_U32("graphics/battle_environment/place_tm_battle_resort/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TmBattleResort[] = INCGFX_U32("graphics/battle_environment/place_tm_battle_resort/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TmBattleResort[] = INCGFX_U16("graphics/battle_environment/place_tm_battle_resort/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TmBattleResort[] = INCGFX_U16("graphics/battle_environment/place_tm_battle_resort/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TmBattleResort =
{
    .tileset = sBattleBackdropTiles_TmBattleResort,
    .tilemap = sBattleBackdropTilemap_TmBattleResort,
    .palette = sBattleBackdropPalette_TmBattleResort,
    .paletteNight = sBattleBackdropPaletteNight_TmBattleResort,
};

static const u32 sBattleBackdropTiles_TmChallengersTrail[] = INCGFX_U32("graphics/battle_environment/place_tm_challengers_trail/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TmChallengersTrail[] = INCGFX_U32("graphics/battle_environment/place_tm_challengers_trail/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TmChallengersTrail[] = INCGFX_U16("graphics/battle_environment/place_tm_challengers_trail/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TmChallengersTrail[] = INCGFX_U16("graphics/battle_environment/place_tm_challengers_trail/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TmChallengersTrail =
{
    .tileset = sBattleBackdropTiles_TmChallengersTrail,
    .tilemap = sBattleBackdropTilemap_TmChallengersTrail,
    .palette = sBattleBackdropPalette_TmChallengersTrail,
    .paletteNight = sBattleBackdropPaletteNight_TmChallengersTrail,
};

static const u32 sBattleBackdropTiles_TmMtBatok[] = INCGFX_U32("graphics/battle_environment/place_tm_mt_batok/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TmMtBatok[] = INCGFX_U32("graphics/battle_environment/place_tm_mt_batok/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TmMtBatok[] = INCGFX_U16("graphics/battle_environment/place_tm_mt_batok/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TmMtBatok[] = INCGFX_U16("graphics/battle_environment/place_tm_mt_batok/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TmMtBatok =
{
    .tileset = sBattleBackdropTiles_TmMtBatok,
    .tilemap = sBattleBackdropTilemap_TmMtBatok,
    .palette = sBattleBackdropPalette_TmMtBatok,
    .paletteNight = sBattleBackdropPaletteNight_TmMtBatok,
};

static const u32 sBattleBackdropTiles_TmPoketopiaCoastRoad[] = INCGFX_U32("graphics/battle_environment/place_tm_poketopia_coast_road/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TmPoketopiaCoastRoad[] = INCGFX_U32("graphics/battle_environment/place_tm_poketopia_coast_road/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TmPoketopiaCoastRoad[] = INCGFX_U16("graphics/battle_environment/place_tm_poketopia_coast_road/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TmPoketopiaCoastRoad[] = INCGFX_U16("graphics/battle_environment/place_tm_poketopia_coast_road/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TmPoketopiaCoastRoad =
{
    .tileset = sBattleBackdropTiles_TmPoketopiaCoastRoad,
    .tilemap = sBattleBackdropTilemap_TmPoketopiaCoastRoad,
    .palette = sBattleBackdropPalette_TmPoketopiaCoastRoad,
    .paletteNight = sBattleBackdropPaletteNight_TmPoketopiaCoastRoad,
};

static const u32 sBattleBackdropTiles_TmRailwayTunnels[] = INCGFX_U32("graphics/battle_environment/place_tm_railway_tunnels/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TmRailwayTunnels[] = INCGFX_U32("graphics/battle_environment/place_tm_railway_tunnels/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TmRailwayTunnels[] = INCGFX_U16("graphics/battle_environment/place_tm_railway_tunnels/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TmRailwayTunnels[] = INCGFX_U16("graphics/battle_environment/place_tm_railway_tunnels/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TmRailwayTunnels =
{
    .tileset = sBattleBackdropTiles_TmRailwayTunnels,
    .tilemap = sBattleBackdropTilemap_TmRailwayTunnels,
    .palette = sBattleBackdropPalette_TmRailwayTunnels,
    .paletteNight = sBattleBackdropPaletteNight_TmRailwayTunnels,
};

static const u32 sBattleBackdropTiles_TmResortBoardwalk[] = INCGFX_U32("graphics/battle_environment/place_tm_resort_boardwalk/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TmResortBoardwalk[] = INCGFX_U32("graphics/battle_environment/place_tm_resort_boardwalk/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TmResortBoardwalk[] = INCGFX_U16("graphics/battle_environment/place_tm_resort_boardwalk/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TmResortBoardwalk[] = INCGFX_U16("graphics/battle_environment/place_tm_resort_boardwalk/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TmResortBoardwalk =
{
    .tileset = sBattleBackdropTiles_TmResortBoardwalk,
    .tilemap = sBattleBackdropTilemap_TmResortBoardwalk,
    .palette = sBattleBackdropPalette_TmResortBoardwalk,
    .paletteNight = sBattleBackdropPaletteNight_TmResortBoardwalk,
};

static const u32 sBattleBackdropTiles_TmSafariGrassland[] = INCGFX_U32("graphics/battle_environment/place_tm_safari_grassland/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TmSafariGrassland[] = INCGFX_U32("graphics/battle_environment/place_tm_safari_grassland/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TmSafariGrassland[] = INCGFX_U16("graphics/battle_environment/place_tm_safari_grassland/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TmSafariGrassland[] = INCGFX_U16("graphics/battle_environment/place_tm_safari_grassland/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TmSafariGrassland =
{
    .tileset = sBattleBackdropTiles_TmSafariGrassland,
    .tilemap = sBattleBackdropTilemap_TmSafariGrassland,
    .palette = sBattleBackdropPalette_TmSafariGrassland,
    .paletteNight = sBattleBackdropPaletteNight_TmSafariGrassland,
};

static const u32 sBattleBackdropTiles_TmSafariGrove[] = INCGFX_U32("graphics/battle_environment/place_tm_safari_grove/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TmSafariGrove[] = INCGFX_U32("graphics/battle_environment/place_tm_safari_grove/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TmSafariGrove[] = INCGFX_U16("graphics/battle_environment/place_tm_safari_grove/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TmSafariGrove[] = INCGFX_U16("graphics/battle_environment/place_tm_safari_grove/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TmSafariGrove =
{
    .tileset = sBattleBackdropTiles_TmSafariGrove,
    .tilemap = sBattleBackdropTilemap_TmSafariGrove,
    .palette = sBattleBackdropPalette_TmSafariGrove,
    .paletteNight = sBattleBackdropPaletteNight_TmSafariGrove,
};

static const u32 sBattleBackdropTiles_TmSafariRainforest[] = INCGFX_U32("graphics/battle_environment/place_tm_safari_rainforest/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TmSafariRainforest[] = INCGFX_U32("graphics/battle_environment/place_tm_safari_rainforest/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TmSafariRainforest[] = INCGFX_U16("graphics/battle_environment/place_tm_safari_rainforest/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TmSafariRainforest[] = INCGFX_U16("graphics/battle_environment/place_tm_safari_rainforest/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TmSafariRainforest =
{
    .tileset = sBattleBackdropTiles_TmSafariRainforest,
    .tilemap = sBattleBackdropTilemap_TmSafariRainforest,
    .palette = sBattleBackdropPalette_TmSafariRainforest,
    .paletteNight = sBattleBackdropPaletteNight_TmSafariRainforest,
};

static const u32 sBattleBackdropTiles_TmSafariRidge[] = INCGFX_U32("graphics/battle_environment/place_tm_safari_ridge/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TmSafariRidge[] = INCGFX_U32("graphics/battle_environment/place_tm_safari_ridge/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TmSafariRidge[] = INCGFX_U16("graphics/battle_environment/place_tm_safari_ridge/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TmSafariRidge[] = INCGFX_U16("graphics/battle_environment/place_tm_safari_ridge/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TmSafariRidge =
{
    .tileset = sBattleBackdropTiles_TmSafariRidge,
    .tilemap = sBattleBackdropTilemap_TmSafariRidge,
    .palette = sBattleBackdropPalette_TmSafariRidge,
    .paletteNight = sBattleBackdropPaletteNight_TmSafariRidge,
};

static const u32 sBattleBackdropTiles_TmSafariRiverbank[] = INCGFX_U32("graphics/battle_environment/place_tm_safari_riverbank/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TmSafariRiverbank[] = INCGFX_U32("graphics/battle_environment/place_tm_safari_riverbank/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TmSafariRiverbank[] = INCGFX_U16("graphics/battle_environment/place_tm_safari_riverbank/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TmSafariRiverbank[] = INCGFX_U16("graphics/battle_environment/place_tm_safari_riverbank/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TmSafariRiverbank =
{
    .tileset = sBattleBackdropTiles_TmSafariRiverbank,
    .tilemap = sBattleBackdropTilemap_TmSafariRiverbank,
    .palette = sBattleBackdropPalette_TmSafariRiverbank,
    .paletteNight = sBattleBackdropPaletteNight_TmSafariRiverbank,
};

static const u32 sBattleBackdropTiles_TrInkaSeawall[] = INCGFX_U32("graphics/battle_environment/place_tr_inka_seawall/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TrInkaSeawall[] = INCGFX_U32("graphics/battle_environment/place_tr_inka_seawall/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TrInkaSeawall[] = INCGFX_U16("graphics/battle_environment/place_tr_inka_seawall/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TrInkaSeawall[] = INCGFX_U16("graphics/battle_environment/place_tr_inka_seawall/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TrInkaSeawall =
{
    .tileset = sBattleBackdropTiles_TrInkaSeawall,
    .tilemap = sBattleBackdropTilemap_TrInkaSeawall,
    .palette = sBattleBackdropPalette_TrInkaSeawall,
    .paletteNight = sBattleBackdropPaletteNight_TrInkaSeawall,
};

static const u32 sBattleBackdropTiles_TrRoute302[] = INCGFX_U32("graphics/battle_environment/place_tr_route302/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TrRoute302[] = INCGFX_U32("graphics/battle_environment/place_tr_route302/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TrRoute302[] = INCGFX_U16("graphics/battle_environment/place_tr_route302/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TrRoute302[] = INCGFX_U16("graphics/battle_environment/place_tr_route302/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TrRoute302 =
{
    .tileset = sBattleBackdropTiles_TrRoute302,
    .tilemap = sBattleBackdropTilemap_TrRoute302,
    .palette = sBattleBackdropPalette_TrRoute302,
    .paletteNight = sBattleBackdropPaletteNight_TrRoute302,
};

static const u32 sBattleBackdropTiles_TrRoute303[] = INCGFX_U32("graphics/battle_environment/place_tr_route303/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TrRoute303[] = INCGFX_U32("graphics/battle_environment/place_tr_route303/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TrRoute303[] = INCGFX_U16("graphics/battle_environment/place_tr_route303/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TrRoute303[] = INCGFX_U16("graphics/battle_environment/place_tr_route303/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TrRoute303 =
{
    .tileset = sBattleBackdropTiles_TrRoute303,
    .tilemap = sBattleBackdropTilemap_TrRoute303,
    .palette = sBattleBackdropPalette_TrRoute303,
    .paletteNight = sBattleBackdropPaletteNight_TrRoute303,
};

static const u32 sBattleBackdropTiles_TrRoute304[] = INCGFX_U32("graphics/battle_environment/place_tr_route304/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TrRoute304[] = INCGFX_U32("graphics/battle_environment/place_tr_route304/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TrRoute304[] = INCGFX_U16("graphics/battle_environment/place_tr_route304/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TrRoute304[] = INCGFX_U16("graphics/battle_environment/place_tr_route304/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TrRoute304 =
{
    .tileset = sBattleBackdropTiles_TrRoute304,
    .tilemap = sBattleBackdropTilemap_TrRoute304,
    .palette = sBattleBackdropPalette_TrRoute304,
    .paletteNight = sBattleBackdropPaletteNight_TrRoute304,
};

static const u32 sBattleBackdropTiles_TrRoute305[] = INCGFX_U32("graphics/battle_environment/place_tr_route305/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TrRoute305[] = INCGFX_U32("graphics/battle_environment/place_tr_route305/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TrRoute305[] = INCGFX_U16("graphics/battle_environment/place_tr_route305/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TrRoute305[] = INCGFX_U16("graphics/battle_environment/place_tr_route305/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TrRoute305 =
{
    .tileset = sBattleBackdropTiles_TrRoute305,
    .tilemap = sBattleBackdropTilemap_TrRoute305,
    .palette = sBattleBackdropPalette_TrRoute305,
    .paletteNight = sBattleBackdropPaletteNight_TrRoute305,
};

static const u32 sBattleBackdropTiles_TrRoute306[] = INCGFX_U32("graphics/battle_environment/place_tr_route306/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TrRoute306[] = INCGFX_U32("graphics/battle_environment/place_tr_route306/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TrRoute306[] = INCGFX_U16("graphics/battle_environment/place_tr_route306/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TrRoute306[] = INCGFX_U16("graphics/battle_environment/place_tr_route306/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TrRoute306 =
{
    .tileset = sBattleBackdropTiles_TrRoute306,
    .tilemap = sBattleBackdropTilemap_TrRoute306,
    .palette = sBattleBackdropPalette_TrRoute306,
    .paletteNight = sBattleBackdropPaletteNight_TrRoute306,
};

static const u32 sBattleBackdropTiles_TrRoute307[] = INCGFX_U32("graphics/battle_environment/place_tr_route307/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TrRoute307[] = INCGFX_U32("graphics/battle_environment/place_tr_route307/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TrRoute307[] = INCGFX_U16("graphics/battle_environment/place_tr_route307/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TrRoute307[] = INCGFX_U16("graphics/battle_environment/place_tr_route307/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TrRoute307 =
{
    .tileset = sBattleBackdropTiles_TrRoute307,
    .tilemap = sBattleBackdropTilemap_TrRoute307,
    .palette = sBattleBackdropPalette_TrRoute307,
    .paletteNight = sBattleBackdropPaletteNight_TrRoute307,
};

static const u32 sBattleBackdropTiles_TrRoute308[] = INCGFX_U32("graphics/battle_environment/place_tr_route308/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TrRoute308[] = INCGFX_U32("graphics/battle_environment/place_tr_route308/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TrRoute308[] = INCGFX_U16("graphics/battle_environment/place_tr_route308/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TrRoute308[] = INCGFX_U16("graphics/battle_environment/place_tr_route308/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TrRoute308 =
{
    .tileset = sBattleBackdropTiles_TrRoute308,
    .tilemap = sBattleBackdropTilemap_TrRoute308,
    .palette = sBattleBackdropPalette_TrRoute308,
    .paletteNight = sBattleBackdropPaletteNight_TrRoute308,
};

static const u32 sBattleBackdropTiles_TrRoute309[] = INCGFX_U32("graphics/battle_environment/place_tr_route309/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TrRoute309[] = INCGFX_U32("graphics/battle_environment/place_tr_route309/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TrRoute309[] = INCGFX_U16("graphics/battle_environment/place_tr_route309/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TrRoute309[] = INCGFX_U16("graphics/battle_environment/place_tr_route309/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TrRoute309 =
{
    .tileset = sBattleBackdropTiles_TrRoute309,
    .tilemap = sBattleBackdropTilemap_TrRoute309,
    .palette = sBattleBackdropPalette_TrRoute309,
    .paletteNight = sBattleBackdropPaletteNight_TrRoute309,
};

static const u32 sBattleBackdropTiles_TrRoute310[] = INCGFX_U32("graphics/battle_environment/place_tr_route310/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TrRoute310[] = INCGFX_U32("graphics/battle_environment/place_tr_route310/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TrRoute310[] = INCGFX_U16("graphics/battle_environment/place_tr_route310/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TrRoute310[] = INCGFX_U16("graphics/battle_environment/place_tr_route310/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TrRoute310 =
{
    .tileset = sBattleBackdropTiles_TrRoute310,
    .tilemap = sBattleBackdropTilemap_TrRoute310,
    .palette = sBattleBackdropPalette_TrRoute310,
    .paletteNight = sBattleBackdropPaletteNight_TrRoute310,
};

static const u32 sBattleBackdropTiles_TrRoute311[] = INCGFX_U32("graphics/battle_environment/place_tr_route311/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TrRoute311[] = INCGFX_U32("graphics/battle_environment/place_tr_route311/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TrRoute311[] = INCGFX_U16("graphics/battle_environment/place_tr_route311/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TrRoute311[] = INCGFX_U16("graphics/battle_environment/place_tr_route311/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TrRoute311 =
{
    .tileset = sBattleBackdropTiles_TrRoute311,
    .tilemap = sBattleBackdropTilemap_TrRoute311,
    .palette = sBattleBackdropPalette_TrRoute311,
    .paletteNight = sBattleBackdropPaletteNight_TrRoute311,
};

static const u32 sBattleBackdropTiles_TtAbandonedHouse[] = INCGFX_U32("graphics/battle_environment/place_tt_abandoned_house/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtAbandonedHouse[] = INCGFX_U32("graphics/battle_environment/place_tt_abandoned_house/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtAbandonedHouse[] = INCGFX_U16("graphics/battle_environment/place_tt_abandoned_house/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtAbandonedHouse[] = INCGFX_U16("graphics/battle_environment/place_tt_abandoned_house/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtAbandonedHouse =
{
    .tileset = sBattleBackdropTiles_TtAbandonedHouse,
    .tilemap = sBattleBackdropTilemap_TtAbandonedHouse,
    .palette = sBattleBackdropPalette_TtAbandonedHouse,
    .paletteNight = sBattleBackdropPaletteNight_TtAbandonedHouse,
};

static const u32 sBattleBackdropTiles_TtChallengerGate[] = INCGFX_U32("graphics/battle_environment/place_tt_challenger_gate/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtChallengerGate[] = INCGFX_U32("graphics/battle_environment/place_tt_challenger_gate/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtChallengerGate[] = INCGFX_U16("graphics/battle_environment/place_tt_challenger_gate/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtChallengerGate[] = INCGFX_U16("graphics/battle_environment/place_tt_challenger_gate/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtChallengerGate =
{
    .tileset = sBattleBackdropTiles_TtChallengerGate,
    .tilemap = sBattleBackdropTilemap_TtChallengerGate,
    .palette = sBattleBackdropPalette_TtChallengerGate,
    .paletteNight = sBattleBackdropPaletteNight_TtChallengerGate,
};

static const u32 sBattleBackdropTiles_TtChanguCity[] = INCGFX_U32("graphics/battle_environment/place_tt_changu_city/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtChanguCity[] = INCGFX_U32("graphics/battle_environment/place_tt_changu_city/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtChanguCity[] = INCGFX_U16("graphics/battle_environment/place_tt_changu_city/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtChanguCity[] = INCGFX_U16("graphics/battle_environment/place_tt_changu_city/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtChanguCity =
{
    .tileset = sBattleBackdropTiles_TtChanguCity,
    .tilemap = sBattleBackdropTilemap_TtChanguCity,
    .palette = sBattleBackdropPalette_TtChanguCity,
    .paletteNight = sBattleBackdropPaletteNight_TtChanguCity,
};

static const u32 sBattleBackdropTiles_TtCorralCity[] = INCGFX_U32("graphics/battle_environment/place_tt_corral_city/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtCorralCity[] = INCGFX_U32("graphics/battle_environment/place_tt_corral_city/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtCorralCity[] = INCGFX_U16("graphics/battle_environment/place_tt_corral_city/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtCorralCity[] = INCGFX_U16("graphics/battle_environment/place_tt_corral_city/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtCorralCity =
{
    .tileset = sBattleBackdropTiles_TtCorralCity,
    .tilemap = sBattleBackdropTilemap_TtCorralCity,
    .palette = sBattleBackdropPalette_TtCorralCity,
    .paletteNight = sBattleBackdropPaletteNight_TtCorralCity,
};

static const u32 sBattleBackdropTiles_TtFurongVillage[] = INCGFX_U32("graphics/battle_environment/place_tt_furong_village/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtFurongVillage[] = INCGFX_U32("graphics/battle_environment/place_tt_furong_village/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtFurongVillage[] = INCGFX_U16("graphics/battle_environment/place_tt_furong_village/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtFurongVillage[] = INCGFX_U16("graphics/battle_environment/place_tt_furong_village/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtFurongVillage =
{
    .tileset = sBattleBackdropTiles_TtFurongVillage,
    .tilemap = sBattleBackdropTilemap_TtFurongVillage,
    .palette = sBattleBackdropPalette_TtFurongVillage,
    .paletteNight = sBattleBackdropPaletteNight_TtFurongVillage,
};

static const u32 sBattleBackdropTiles_TtJuranCity[] = INCGFX_U32("graphics/battle_environment/place_tt_juran_city/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtJuranCity[] = INCGFX_U32("graphics/battle_environment/place_tt_juran_city/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtJuranCity[] = INCGFX_U16("graphics/battle_environment/place_tt_juran_city/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtJuranCity[] = INCGFX_U16("graphics/battle_environment/place_tt_juran_city/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtJuranCity =
{
    .tileset = sBattleBackdropTiles_TtJuranCity,
    .tilemap = sBattleBackdropTilemap_TtJuranCity,
    .palette = sBattleBackdropPalette_TtJuranCity,
    .paletteNight = sBattleBackdropPaletteNight_TtJuranCity,
};

static const u32 sBattleBackdropTiles_TtMoongroveCity[] = INCGFX_U32("graphics/battle_environment/place_tt_moongrove_city/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtMoongroveCity[] = INCGFX_U32("graphics/battle_environment/place_tt_moongrove_city/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtMoongroveCity[] = INCGFX_U16("graphics/battle_environment/place_tt_moongrove_city/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtMoongroveCity[] = INCGFX_U16("graphics/battle_environment/place_tt_moongrove_city/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtMoongroveCity =
{
    .tileset = sBattleBackdropTiles_TtMoongroveCity,
    .tilemap = sBattleBackdropTilemap_TtMoongroveCity,
    .palette = sBattleBackdropPalette_TtMoongroveCity,
    .paletteNight = sBattleBackdropPaletteNight_TtMoongroveCity,
};

static const u32 sBattleBackdropTiles_TtPinestampTown[] = INCGFX_U32("graphics/battle_environment/place_tt_pinestamp_town/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtPinestampTown[] = INCGFX_U32("graphics/battle_environment/place_tt_pinestamp_town/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtPinestampTown[] = INCGFX_U16("graphics/battle_environment/place_tt_pinestamp_town/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtPinestampTown[] = INCGFX_U16("graphics/battle_environment/place_tt_pinestamp_town/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtPinestampTown =
{
    .tileset = sBattleBackdropTiles_TtPinestampTown,
    .tilemap = sBattleBackdropTilemap_TtPinestampTown,
    .palette = sBattleBackdropPalette_TtPinestampTown,
    .paletteNight = sBattleBackdropPaletteNight_TtPinestampTown,
};

static const u32 sBattleBackdropTiles_TtTanglynTown[] = INCGFX_U32("graphics/battle_environment/place_tt_tanglyn_town/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtTanglynTown[] = INCGFX_U32("graphics/battle_environment/place_tt_tanglyn_town/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtTanglynTown[] = INCGFX_U16("graphics/battle_environment/place_tt_tanglyn_town/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtTanglynTown[] = INCGFX_U16("graphics/battle_environment/place_tt_tanglyn_town/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtTanglynTown =
{
    .tileset = sBattleBackdropTiles_TtTanglynTown,
    .tilemap = sBattleBackdropTilemap_TtTanglynTown,
    .palette = sBattleBackdropPalette_TtTanglynTown,
    .paletteNight = sBattleBackdropPaletteNight_TtTanglynTown,
};

static const u32 sBattleBackdropTiles_TtTelokTown[] = INCGFX_U32("graphics/battle_environment/place_tt_telok_town/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtTelokTown[] = INCGFX_U32("graphics/battle_environment/place_tt_telok_town/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtTelokTown[] = INCGFX_U16("graphics/battle_environment/place_tt_telok_town/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtTelokTown[] = INCGFX_U16("graphics/battle_environment/place_tt_telok_town/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtTelokTown =
{
    .tileset = sBattleBackdropTiles_TtTelokTown,
    .tilemap = sBattleBackdropTilemap_TtTelokTown,
    .palette = sBattleBackdropPalette_TtTelokTown,
    .paletteNight = sBattleBackdropPaletteNight_TtTelokTown,
};

static const u32 sBattleBackdropTiles_TtTimahCity[] = INCGFX_U32("graphics/battle_environment/place_tt_timah_city/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtTimahCity[] = INCGFX_U32("graphics/battle_environment/place_tt_timah_city/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtTimahCity[] = INCGFX_U16("graphics/battle_environment/place_tt_timah_city/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtTimahCity[] = INCGFX_U16("graphics/battle_environment/place_tt_timah_city/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtTimahCity =
{
    .tileset = sBattleBackdropTiles_TtTimahCity,
    .tilemap = sBattleBackdropTilemap_TtTimahCity,
    .palette = sBattleBackdropPalette_TtTimahCity,
    .paletteNight = sBattleBackdropPaletteNight_TtTimahCity,
};

static const u32 sBattleBackdropTiles_TtTosaPort[] = INCGFX_U32("graphics/battle_environment/place_tt_tosa_port/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtTosaPort[] = INCGFX_U32("graphics/battle_environment/place_tt_tosa_port/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtTosaPort[] = INCGFX_U16("graphics/battle_environment/place_tt_tosa_port/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtTosaPort[] = INCGFX_U16("graphics/battle_environment/place_tt_tosa_port/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtTosaPort =
{
    .tileset = sBattleBackdropTiles_TtTosaPort,
    .tilemap = sBattleBackdropTilemap_TtTosaPort,
    .palette = sBattleBackdropPalette_TtTosaPort,
    .paletteNight = sBattleBackdropPaletteNight_TtTosaPort,
};

static const u32 sBattleBackdropTiles_TtWavebreakTown[] = INCGFX_U32("graphics/battle_environment/place_tt_wavebreak_town/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TtWavebreakTown[] = INCGFX_U32("graphics/battle_environment/place_tt_wavebreak_town/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TtWavebreakTown[] = INCGFX_U16("graphics/battle_environment/place_tt_wavebreak_town/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TtWavebreakTown[] = INCGFX_U16("graphics/battle_environment/place_tt_wavebreak_town/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TtWavebreakTown =
{
    .tileset = sBattleBackdropTiles_TtWavebreakTown,
    .tilemap = sBattleBackdropTilemap_TtWavebreakTown,
    .palette = sBattleBackdropPalette_TtWavebreakTown,
    .paletteNight = sBattleBackdropPaletteNight_TtWavebreakTown,
};

static const u32 sBattleBackdropTiles_TwDesalinationPlant[] = INCGFX_U32("graphics/battle_environment/place_tw_desalination_plant/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwDesalinationPlant[] = INCGFX_U32("graphics/battle_environment/place_tw_desalination_plant/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwDesalinationPlant[] = INCGFX_U16("graphics/battle_environment/place_tw_desalination_plant/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwDesalinationPlant[] = INCGFX_U16("graphics/battle_environment/place_tw_desalination_plant/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwDesalinationPlant =
{
    .tileset = sBattleBackdropTiles_TwDesalinationPlant,
    .tilemap = sBattleBackdropTilemap_TwDesalinationPlant,
    .palette = sBattleBackdropPalette_TwDesalinationPlant,
    .paletteNight = sBattleBackdropPaletteNight_TwDesalinationPlant,
};

static const u32 sBattleBackdropTiles_TwEastTosaReserve[] = INCGFX_U32("graphics/battle_environment/place_tw_east_tosa_reserve/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwEastTosaReserve[] = INCGFX_U32("graphics/battle_environment/place_tw_east_tosa_reserve/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwEastTosaReserve[] = INCGFX_U16("graphics/battle_environment/place_tw_east_tosa_reserve/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwEastTosaReserve[] = INCGFX_U16("graphics/battle_environment/place_tw_east_tosa_reserve/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwEastTosaReserve =
{
    .tileset = sBattleBackdropTiles_TwEastTosaReserve,
    .tilemap = sBattleBackdropTilemap_TwEastTosaReserve,
    .palette = sBattleBackdropPalette_TwEastTosaReserve,
    .paletteNight = sBattleBackdropPaletteNight_TwEastTosaReserve,
};

static const u32 sBattleBackdropTiles_TwKantuFalls[] = INCGFX_U32("graphics/battle_environment/place_tw_kantu_falls/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwKantuFalls[] = INCGFX_U32("graphics/battle_environment/place_tw_kantu_falls/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwKantuFalls[] = INCGFX_U16("graphics/battle_environment/place_tw_kantu_falls/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwKantuFalls[] = INCGFX_U16("graphics/battle_environment/place_tw_kantu_falls/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwKantuFalls =
{
    .tileset = sBattleBackdropTiles_TwKantuFalls,
    .tilemap = sBattleBackdropTilemap_TwKantuFalls,
    .palette = sBattleBackdropPalette_TwKantuFalls,
    .paletteNight = sBattleBackdropPaletteNight_TwKantuFalls,
};

static const u32 sBattleBackdropTiles_TwLakeIngat[] = INCGFX_U32("graphics/battle_environment/place_tw_lake_ingat/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwLakeIngat[] = INCGFX_U32("graphics/battle_environment/place_tw_lake_ingat/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwLakeIngat[] = INCGFX_U16("graphics/battle_environment/place_tw_lake_ingat/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwLakeIngat[] = INCGFX_U16("graphics/battle_environment/place_tw_lake_ingat/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwLakeIngat =
{
    .tileset = sBattleBackdropTiles_TwLakeIngat,
    .tilemap = sBattleBackdropTilemap_TwLakeIngat,
    .palette = sBattleBackdropPalette_TwLakeIngat,
    .paletteNight = sBattleBackdropPaletteNight_TwLakeIngat,
};

static const u32 sBattleBackdropTiles_TwLakeRasa[] = INCGFX_U32("graphics/battle_environment/place_tw_lake_rasa/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwLakeRasa[] = INCGFX_U32("graphics/battle_environment/place_tw_lake_rasa/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwLakeRasa[] = INCGFX_U16("graphics/battle_environment/place_tw_lake_rasa/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwLakeRasa[] = INCGFX_U16("graphics/battle_environment/place_tw_lake_rasa/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwLakeRasa =
{
    .tileset = sBattleBackdropTiles_TwLakeRasa,
    .tilemap = sBattleBackdropTilemap_TwLakeRasa,
    .palette = sBattleBackdropPalette_TwLakeRasa,
    .paletteNight = sBattleBackdropPaletteNight_TwLakeRasa,
};

static const u32 sBattleBackdropTiles_TwLakeTekad[] = INCGFX_U32("graphics/battle_environment/place_tw_lake_tekad/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwLakeTekad[] = INCGFX_U32("graphics/battle_environment/place_tw_lake_tekad/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwLakeTekad[] = INCGFX_U16("graphics/battle_environment/place_tw_lake_tekad/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwLakeTekad[] = INCGFX_U16("graphics/battle_environment/place_tw_lake_tekad/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwLakeTekad =
{
    .tileset = sBattleBackdropTiles_TwLakeTekad,
    .tilemap = sBattleBackdropTilemap_TwLakeTekad,
    .palette = sBattleBackdropPalette_TwLakeTekad,
    .paletteNight = sBattleBackdropPaletteNight_TwLakeTekad,
};

static const u32 sBattleBackdropTiles_TwMoongroveMarsh[] = INCGFX_U32("graphics/battle_environment/place_tw_moongrove_marsh/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwMoongroveMarsh[] = INCGFX_U32("graphics/battle_environment/place_tw_moongrove_marsh/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwMoongroveMarsh[] = INCGFX_U16("graphics/battle_environment/place_tw_moongrove_marsh/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwMoongroveMarsh[] = INCGFX_U16("graphics/battle_environment/place_tw_moongrove_marsh/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwMoongroveMarsh =
{
    .tileset = sBattleBackdropTiles_TwMoongroveMarsh,
    .tilemap = sBattleBackdropTilemap_TwMoongroveMarsh,
    .palette = sBattleBackdropPalette_TwMoongroveMarsh,
    .paletteNight = sBattleBackdropPaletteNight_TwMoongroveMarsh,
};

static const u32 sBattleBackdropTiles_TwNorthTosaReserve[] = INCGFX_U32("graphics/battle_environment/place_tw_north_tosa_reserve/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwNorthTosaReserve[] = INCGFX_U32("graphics/battle_environment/place_tw_north_tosa_reserve/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwNorthTosaReserve[] = INCGFX_U16("graphics/battle_environment/place_tw_north_tosa_reserve/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwNorthTosaReserve[] = INCGFX_U16("graphics/battle_environment/place_tw_north_tosa_reserve/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwNorthTosaReserve =
{
    .tileset = sBattleBackdropTiles_TwNorthTosaReserve,
    .tilemap = sBattleBackdropTilemap_TwNorthTosaReserve,
    .palette = sBattleBackdropPalette_TwNorthTosaReserve,
    .paletteNight = sBattleBackdropPaletteNight_TwNorthTosaReserve,
};

static const u32 sBattleBackdropTiles_TwPowerPlant[] = INCGFX_U32("graphics/battle_environment/place_tw_power_plant/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwPowerPlant[] = INCGFX_U32("graphics/battle_environment/place_tw_power_plant/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwPowerPlant[] = INCGFX_U16("graphics/battle_environment/place_tw_power_plant/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwPowerPlant[] = INCGFX_U16("graphics/battle_environment/place_tw_power_plant/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwPowerPlant =
{
    .tileset = sBattleBackdropTiles_TwPowerPlant,
    .tilemap = sBattleBackdropTilemap_TwPowerPlant,
    .palette = sBattleBackdropPalette_TwPowerPlant,
    .paletteNight = sBattleBackdropPaletteNight_TwPowerPlant,
};

static const u32 sBattleBackdropTiles_TwQuietCove[] = INCGFX_U32("graphics/battle_environment/place_tw_quiet_cove/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwQuietCove[] = INCGFX_U32("graphics/battle_environment/place_tw_quiet_cove/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwQuietCove[] = INCGFX_U16("graphics/battle_environment/place_tw_quiet_cove/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwQuietCove[] = INCGFX_U16("graphics/battle_environment/place_tw_quiet_cove/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwQuietCove =
{
    .tileset = sBattleBackdropTiles_TwQuietCove,
    .tilemap = sBattleBackdropTilemap_TwQuietCove,
    .palette = sBattleBackdropPalette_TwQuietCove,
    .paletteNight = sBattleBackdropPaletteNight_TwQuietCove,
};

static const u32 sBattleBackdropTiles_TwQuietCoveSeaCave[] = INCGFX_U32("graphics/battle_environment/place_tw_quiet_cove_sea_cave/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwQuietCoveSeaCave[] = INCGFX_U32("graphics/battle_environment/place_tw_quiet_cove_sea_cave/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwQuietCoveSeaCave[] = INCGFX_U16("graphics/battle_environment/place_tw_quiet_cove_sea_cave/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwQuietCoveSeaCave[] = INCGFX_U16("graphics/battle_environment/place_tw_quiet_cove_sea_cave/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwQuietCoveSeaCave =
{
    .tileset = sBattleBackdropTiles_TwQuietCoveSeaCave,
    .tilemap = sBattleBackdropTilemap_TwQuietCoveSeaCave,
    .palette = sBattleBackdropPalette_TwQuietCoveSeaCave,
    .paletteNight = sBattleBackdropPaletteNight_TwQuietCoveSeaCave,
};

static const u32 sBattleBackdropTiles_TwSouthTosaReserve1[] = INCGFX_U32("graphics/battle_environment/place_tw_south_tosa_reserve_1/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwSouthTosaReserve1[] = INCGFX_U32("graphics/battle_environment/place_tw_south_tosa_reserve_1/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwSouthTosaReserve1[] = INCGFX_U16("graphics/battle_environment/place_tw_south_tosa_reserve_1/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwSouthTosaReserve1[] = INCGFX_U16("graphics/battle_environment/place_tw_south_tosa_reserve_1/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwSouthTosaReserve1 =
{
    .tileset = sBattleBackdropTiles_TwSouthTosaReserve1,
    .tilemap = sBattleBackdropTilemap_TwSouthTosaReserve1,
    .palette = sBattleBackdropPalette_TwSouthTosaReserve1,
    .paletteNight = sBattleBackdropPaletteNight_TwSouthTosaReserve1,
};

static const u32 sBattleBackdropTiles_TwSouthTosaReserve2[] = INCGFX_U32("graphics/battle_environment/place_tw_south_tosa_reserve_2/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwSouthTosaReserve2[] = INCGFX_U32("graphics/battle_environment/place_tw_south_tosa_reserve_2/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwSouthTosaReserve2[] = INCGFX_U16("graphics/battle_environment/place_tw_south_tosa_reserve_2/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwSouthTosaReserve2[] = INCGFX_U16("graphics/battle_environment/place_tw_south_tosa_reserve_2/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwSouthTosaReserve2 =
{
    .tileset = sBattleBackdropTiles_TwSouthTosaReserve2,
    .tilemap = sBattleBackdropTilemap_TwSouthTosaReserve2,
    .palette = sBattleBackdropPalette_TwSouthTosaReserve2,
    .paletteNight = sBattleBackdropPaletteNight_TwSouthTosaReserve2,
};

static const u32 sBattleBackdropTiles_TwSouthTosaReserve3[] = INCGFX_U32("graphics/battle_environment/place_tw_south_tosa_reserve_3/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TwSouthTosaReserve3[] = INCGFX_U32("graphics/battle_environment/place_tw_south_tosa_reserve_3/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TwSouthTosaReserve3[] = INCGFX_U16("graphics/battle_environment/place_tw_south_tosa_reserve_3/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TwSouthTosaReserve3[] = INCGFX_U16("graphics/battle_environment/place_tw_south_tosa_reserve_3/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TwSouthTosaReserve3 =
{
    .tileset = sBattleBackdropTiles_TwSouthTosaReserve3,
    .tilemap = sBattleBackdropTilemap_TwSouthTosaReserve3,
    .palette = sBattleBackdropPalette_TwSouthTosaReserve3,
    .paletteNight = sBattleBackdropPaletteNight_TwSouthTosaReserve3,
};

static const u32 sBattleBackdropTiles_TxGardenLotusPond[] = INCGFX_U32("graphics/battle_environment/place_tx_garden_lotus_pond/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TxGardenLotusPond[] = INCGFX_U32("graphics/battle_environment/place_tx_garden_lotus_pond/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TxGardenLotusPond[] = INCGFX_U16("graphics/battle_environment/place_tx_garden_lotus_pond/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TxGardenLotusPond[] = INCGFX_U16("graphics/battle_environment/place_tx_garden_lotus_pond/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TxGardenLotusPond =
{
    .tileset = sBattleBackdropTiles_TxGardenLotusPond,
    .tilemap = sBattleBackdropTilemap_TxGardenLotusPond,
    .palette = sBattleBackdropPalette_TxGardenLotusPond,
    .paletteNight = sBattleBackdropPaletteNight_TxGardenLotusPond,
};

static const u32 sBattleBackdropTiles_TxGardenMeadow[] = INCGFX_U32("graphics/battle_environment/place_tx_garden_meadow/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TxGardenMeadow[] = INCGFX_U32("graphics/battle_environment/place_tx_garden_meadow/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TxGardenMeadow[] = INCGFX_U16("graphics/battle_environment/place_tx_garden_meadow/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TxGardenMeadow[] = INCGFX_U16("graphics/battle_environment/place_tx_garden_meadow/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TxGardenMeadow =
{
    .tileset = sBattleBackdropTiles_TxGardenMeadow,
    .tilemap = sBattleBackdropTilemap_TxGardenMeadow,
    .palette = sBattleBackdropPalette_TxGardenMeadow,
    .paletteNight = sBattleBackdropPaletteNight_TxGardenMeadow,
};

static const u32 sBattleBackdropTiles_TxGardenOrchid[] = INCGFX_U32("graphics/battle_environment/place_tx_garden_orchid/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TxGardenOrchid[] = INCGFX_U32("graphics/battle_environment/place_tx_garden_orchid/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TxGardenOrchid[] = INCGFX_U16("graphics/battle_environment/place_tx_garden_orchid/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TxGardenOrchid[] = INCGFX_U16("graphics/battle_environment/place_tx_garden_orchid/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TxGardenOrchid =
{
    .tileset = sBattleBackdropTiles_TxGardenOrchid,
    .tilemap = sBattleBackdropTilemap_TxGardenOrchid,
    .palette = sBattleBackdropPalette_TxGardenOrchid,
    .paletteNight = sBattleBackdropPaletteNight_TxGardenOrchid,
};

static const u32 sBattleBackdropTiles_TxGardenRainforest[] = INCGFX_U32("graphics/battle_environment/place_tx_garden_rainforest/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TxGardenRainforest[] = INCGFX_U32("graphics/battle_environment/place_tx_garden_rainforest/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TxGardenRainforest[] = INCGFX_U16("graphics/battle_environment/place_tx_garden_rainforest/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TxGardenRainforest[] = INCGFX_U16("graphics/battle_environment/place_tx_garden_rainforest/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TxGardenRainforest =
{
    .tileset = sBattleBackdropTiles_TxGardenRainforest,
    .tilemap = sBattleBackdropTilemap_TxGardenRainforest,
    .palette = sBattleBackdropPalette_TxGardenRainforest,
    .paletteNight = sBattleBackdropPaletteNight_TxGardenRainforest,
};

static const u32 sBattleBackdropTiles_TxKantuCave[] = INCGFX_U32("graphics/battle_environment/place_tx_kantu_cave/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TxKantuCave[] = INCGFX_U32("graphics/battle_environment/place_tx_kantu_cave/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TxKantuCave[] = INCGFX_U16("graphics/battle_environment/place_tx_kantu_cave/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TxKantuCave[] = INCGFX_U16("graphics/battle_environment/place_tx_kantu_cave/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TxKantuCave =
{
    .tileset = sBattleBackdropTiles_TxKantuCave,
    .tilemap = sBattleBackdropTilemap_TxKantuCave,
    .palette = sBattleBackdropPalette_TxKantuCave,
    .paletteNight = sBattleBackdropPaletteNight_TxKantuCave,
};

static const u32 sBattleBackdropTiles_TxMattShipDeck[] = INCGFX_U32("graphics/battle_environment/place_tx_matt_ship_deck/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TxMattShipDeck[] = INCGFX_U32("graphics/battle_environment/place_tx_matt_ship_deck/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TxMattShipDeck[] = INCGFX_U16("graphics/battle_environment/place_tx_matt_ship_deck/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TxMattShipDeck[] = INCGFX_U16("graphics/battle_environment/place_tx_matt_ship_deck/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TxMattShipDeck =
{
    .tileset = sBattleBackdropTiles_TxMattShipDeck,
    .tilemap = sBattleBackdropTilemap_TxMattShipDeck,
    .palette = sBattleBackdropPalette_TxMattShipDeck,
    .paletteNight = sBattleBackdropPaletteNight_TxMattShipDeck,
};

static const u32 sBattleBackdropTiles_TxMtBatokFace[] = INCGFX_U32("graphics/battle_environment/place_tx_mt_batok_face/tiles.png", ".4bpp.smol");
static const u32 sBattleBackdropTilemap_TxMtBatokFace[] = INCGFX_U32("graphics/battle_environment/place_tx_mt_batok_face/map.bin", ".smolTM");
static const u16 sBattleBackdropPalette_TxMtBatokFace[] = INCGFX_U16("graphics/battle_environment/place_tx_mt_batok_face/palette.pal", ".gbapal");
static const u16 sBattleBackdropPaletteNight_TxMtBatokFace[] = INCGFX_U16("graphics/battle_environment/place_tx_mt_batok_face/palette_night.pal", ".gbapal");
static const struct BattleBackdrop sBattleBackdrop_TxMtBatokFace =
{
    .tileset = sBattleBackdropTiles_TxMtBatokFace,
    .tilemap = sBattleBackdropTilemap_TxMtBatokFace,
    .palette = sBattleBackdropPalette_TxMtBatokFace,
    .paletteNight = sBattleBackdropPaletteNight_TxMtBatokFace,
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

// A single map. Checked first, so a map can differ from the rest of its section (NULL: no picture).
static const struct { u8 mapGroup, mapNum; const struct BattleBackdrop *backdrop; } sBattleBackdropsByMap[] =
{
    { MAP_GROUP(MAP_ABANDONED_HOUSE), MAP_NUM(MAP_ABANDONED_HOUSE), &sBattleBackdrop_TtAbandonedHouse },
    { MAP_GROUP(MAP_BATTLE_GARDEN_LOTUS_POND), MAP_NUM(MAP_BATTLE_GARDEN_LOTUS_POND), &sBattleBackdrop_TxGardenLotusPond },
    { MAP_GROUP(MAP_BATTLE_GARDEN_MEADOW), MAP_NUM(MAP_BATTLE_GARDEN_MEADOW), &sBattleBackdrop_TxGardenMeadow },
    { MAP_GROUP(MAP_BATTLE_GARDEN_ORCHID_GARDEN), MAP_NUM(MAP_BATTLE_GARDEN_ORCHID_GARDEN), &sBattleBackdrop_TxGardenOrchid },
    { MAP_GROUP(MAP_BATTLE_GARDEN_RAINFOREST), MAP_NUM(MAP_BATTLE_GARDEN_RAINFOREST), &sBattleBackdrop_TxGardenRainforest },
    { MAP_GROUP(MAP_CHANGU_AIRPORT_HIDDEN_BASE), MAP_NUM(MAP_CHANGU_AIRPORT_HIDDEN_BASE), &sBattleBackdrop_InChanguBase },
    { MAP_GROUP(MAP_CHANGU_AIRPORT_HIDDEN_BASE_B1F), MAP_NUM(MAP_CHANGU_AIRPORT_HIDDEN_BASE_B1F), &sBattleBackdrop_InChanguBase },
    { MAP_GROUP(MAP_CHANGU_AIRPORT_HIDDEN_BASE_B2F), MAP_NUM(MAP_CHANGU_AIRPORT_HIDDEN_BASE_B2F), &sBattleBackdrop_InChanguBase },
    { MAP_GROUP(MAP_CHANGU_AIRPORT_TOWER), MAP_NUM(MAP_CHANGU_AIRPORT_TOWER), &sBattleBackdrop_InChanguTower },
    { MAP_GROUP(MAP_CHANGU_AIRPORT_TOWER_FLOORS), MAP_NUM(MAP_CHANGU_AIRPORT_TOWER_FLOORS), &sBattleBackdrop_InChanguTower },
    { MAP_GROUP(MAP_COLD_STORAGE_TEST), MAP_NUM(MAP_COLD_STORAGE_TEST), &sBattleBackdrop_InColdStore },
    { MAP_GROUP(MAP_DESALINATION_PLANT_BOILER_HALL), MAP_NUM(MAP_DESALINATION_PLANT_BOILER_HALL), &sBattleBackdrop_InDesal },
    { MAP_GROUP(MAP_DESALINATION_PLANT_FILTER_HALL), MAP_NUM(MAP_DESALINATION_PLANT_FILTER_HALL), &sBattleBackdrop_InDesal },
    { MAP_GROUP(MAP_DESALINATION_PLANT_MEMBRANE_HALL), MAP_NUM(MAP_DESALINATION_PLANT_MEMBRANE_HALL), &sBattleBackdrop_InDesal },
    { MAP_GROUP(MAP_DESALINATION_PLANT_VALVE_HALL), MAP_NUM(MAP_DESALINATION_PLANT_VALVE_HALL), &sBattleBackdrop_InDesal },
    { MAP_GROUP(MAP_EVER_GRANDE_CITY_CHAMPIONS_ROOM), MAP_NUM(MAP_EVER_GRANDE_CITY_CHAMPIONS_ROOM), &sBattleBackdrop_LgChampion },
    { MAP_GROUP(MAP_EVER_GRANDE_CITY_DRAKES_ROOM), MAP_NUM(MAP_EVER_GRANDE_CITY_DRAKES_ROOM), &sBattleBackdrop_LgRoom4 },
    { MAP_GROUP(MAP_EVER_GRANDE_CITY_GLACIAS_ROOM), MAP_NUM(MAP_EVER_GRANDE_CITY_GLACIAS_ROOM), &sBattleBackdrop_LgRoom3Steel },
    { MAP_GROUP(MAP_EVER_GRANDE_CITY_PHOEBES_ROOM), MAP_NUM(MAP_EVER_GRANDE_CITY_PHOEBES_ROOM), &sBattleBackdrop_LgRoom2Fire },
    { MAP_GROUP(MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM), MAP_NUM(MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM), &sBattleBackdrop_LgRoom1Ghost },
    { MAP_GROUP(MAP_FIVE_ISLAND_RESORT_GORGEOUS_CELLAR), MAP_NUM(MAP_FIVE_ISLAND_RESORT_GORGEOUS_CELLAR), &sBattleBackdrop_InResortGorgeous },
    { MAP_GROUP(MAP_FIVE_ISLAND_RESORT_GORGEOUS_SUITE), MAP_NUM(MAP_FIVE_ISLAND_RESORT_GORGEOUS_SUITE), &sBattleBackdrop_InResortGorgeous },
    { MAP_GROUP(MAP_FIVE_ISLAND_ROCKET_WAREHOUSE), MAP_NUM(MAP_FIVE_ISLAND_ROCKET_WAREHOUSE), &sBattleBackdrop_InPunkDen },
    { MAP_GROUP(MAP_FRIGO_CAVE_EXTERIOR), MAP_NUM(MAP_FRIGO_CAVE_EXTERIOR), &sBattleBackdrop_KmFrigoOutside },
    { MAP_GROUP(MAP_HOLON_RESEARCH_TOWER_1F), MAP_NUM(MAP_HOLON_RESEARCH_TOWER_1F), &sBattleBackdrop_InHolonLab },
    { MAP_GROUP(MAP_HOLON_RESEARCH_TOWER_2F), MAP_NUM(MAP_HOLON_RESEARCH_TOWER_2F), &sBattleBackdrop_InHolonLab },
    { MAP_GROUP(MAP_INDUSTRIAL_PARK_UNIT1), MAP_NUM(MAP_INDUSTRIAL_PARK_UNIT1), &sBattleBackdrop_InUnits },
    { MAP_GROUP(MAP_INDUSTRIAL_PARK_UNIT1_OFFICE), MAP_NUM(MAP_INDUSTRIAL_PARK_UNIT1_OFFICE), &sBattleBackdrop_InUnits },
    { MAP_GROUP(MAP_INDUSTRIAL_PARK_UNIT2), MAP_NUM(MAP_INDUSTRIAL_PARK_UNIT2), &sBattleBackdrop_InUnits },
    { MAP_GROUP(MAP_INDUSTRIAL_PARK_UNIT3), MAP_NUM(MAP_INDUSTRIAL_PARK_UNIT3), &sBattleBackdrop_InUnits },
    { MAP_GROUP(MAP_INDUSTRIAL_PARK_UNIT4), MAP_NUM(MAP_INDUSTRIAL_PARK_UNIT4), &sBattleBackdrop_InUnits },
    { MAP_GROUP(MAP_JURAN_CASINO), MAP_NUM(MAP_JURAN_CASINO), &sBattleBackdrop_InCasino },
    { MAP_GROUP(MAP_JURAN_CASINO_COUNTING_ROOM), MAP_NUM(MAP_JURAN_CASINO_COUNTING_ROOM), &sBattleBackdrop_InCasino },
    { MAP_GROUP(MAP_JURAN_CASINO_MACHINES), MAP_NUM(MAP_JURAN_CASINO_MACHINES), &sBattleBackdrop_InCasino },
    { MAP_GROUP(MAP_JURAN_CASINO_OFFICE), MAP_NUM(MAP_JURAN_CASINO_OFFICE), &sBattleBackdrop_InCasino },
    { MAP_GROUP(MAP_JURAN_CASINO_STORES), MAP_NUM(MAP_JURAN_CASINO_STORES), &sBattleBackdrop_InCasino },
    { MAP_GROUP(MAP_MATT_SHIP_BRIDGE), MAP_NUM(MAP_MATT_SHIP_BRIDGE), &sBattleBackdrop_InShip },
    { MAP_GROUP(MAP_MATT_SHIP_CABINS), MAP_NUM(MAP_MATT_SHIP_CABINS), &sBattleBackdrop_InShip },
    { MAP_GROUP(MAP_MATT_SHIP_CANTEEN), MAP_NUM(MAP_MATT_SHIP_CANTEEN), &sBattleBackdrop_InShip },
    { MAP_GROUP(MAP_MATT_SHIP_DECK), MAP_NUM(MAP_MATT_SHIP_DECK), &sBattleBackdrop_TxMattShipDeck },
    { MAP_GROUP(MAP_MATT_SHIP_ENGINE_ROOM), MAP_NUM(MAP_MATT_SHIP_ENGINE_ROOM), &sBattleBackdrop_InShip },
    { MAP_GROUP(MAP_MATT_SHIP_HOLD), MAP_NUM(MAP_MATT_SHIP_HOLD), &sBattleBackdrop_InShip },
    { MAP_GROUP(MAP_MATT_SHIP_PASSAGE), MAP_NUM(MAP_MATT_SHIP_PASSAGE), &sBattleBackdrop_InShip },
    { MAP_GROUP(MAP_MATT_SHIP_PUMP_ROOM), MAP_NUM(MAP_MATT_SHIP_PUMP_ROOM), &sBattleBackdrop_InShip },
    { MAP_GROUP(MAP_MT_BATOK_LOWER_FACE), MAP_NUM(MAP_MT_BATOK_LOWER_FACE), &sBattleBackdrop_TxMtBatokFace },
    { MAP_GROUP(MAP_MT_BATOK_SUMMIT), MAP_NUM(MAP_MT_BATOK_SUMMIT), &sBattleBackdrop_TxMtBatokFace },
    { MAP_GROUP(MAP_MT_BATOK_UPPER_FACE), MAP_NUM(MAP_MT_BATOK_UPPER_FACE), &sBattleBackdrop_TxMtBatokFace },
    { MAP_GROUP(MAP_MT_DRAKE_NORTH_FACE), MAP_NUM(MAP_MT_DRAKE_NORTH_FACE), &sBattleBackdrop_KmDrakeSide },
    { MAP_GROUP(MAP_MT_DRAKE_PEAK), MAP_NUM(MAP_MT_DRAKE_PEAK), &sBattleBackdrop_KmDrakeSide },
    { MAP_GROUP(MAP_MT_DRAKE_SOUTH_FACE), MAP_NUM(MAP_MT_DRAKE_SOUTH_FACE), &sBattleBackdrop_KmDrakeSide },
    { MAP_GROUP(MAP_MT_DRAKE_WEST_FACE), MAP_NUM(MAP_MT_DRAKE_WEST_FACE), &sBattleBackdrop_KmDrakeSide },
    { MAP_GROUP(MAP_MT_EMBER_EXTERIOR), MAP_NUM(MAP_MT_EMBER_EXTERIOR), &sBattleBackdrop_SaMtEmberExterior },
    { MAP_GROUP(MAP_MT_EMBER_SUMMIT), MAP_NUM(MAP_MT_EMBER_SUMMIT), &sBattleBackdrop_SaMtEmberExterior },
    { MAP_GROUP(MAP_NAVEL_ROCK_TOP), MAP_NUM(MAP_NAVEL_ROCK_TOP), &sBattleBackdrop_ScNavelRockTop },
    { MAP_GROUP(MAP_NIGHT_SAFARI_GRASSLAND_TRAIL), MAP_NUM(MAP_NIGHT_SAFARI_GRASSLAND_TRAIL), &sBattleBackdrop_TmSafariGrassland },
    { MAP_GROUP(MAP_NIGHT_SAFARI_RAINFOREST_TRAIL), MAP_NUM(MAP_NIGHT_SAFARI_RAINFOREST_TRAIL), &sBattleBackdrop_TmSafariRainforest },
    { MAP_GROUP(MAP_NIGHT_SAFARI_RIDGE_TRAIL), MAP_NUM(MAP_NIGHT_SAFARI_RIDGE_TRAIL), &sBattleBackdrop_TmSafariRidge },
    { MAP_GROUP(MAP_NIGHT_SAFARI_RIVERBANK_TRAIL), MAP_NUM(MAP_NIGHT_SAFARI_RIVERBANK_TRAIL), &sBattleBackdrop_TmSafariRiverbank },
    { MAP_GROUP(MAP_NIGHT_SAFARI_SMUGGLERS_GROVE), MAP_NUM(MAP_NIGHT_SAFARI_SMUGGLERS_GROVE), &sBattleBackdrop_TmSafariGrove },
    { MAP_GROUP(MAP_POKEMON_LEAGUE), MAP_NUM(MAP_POKEMON_LEAGUE), &sBattleBackdrop_VictoryVillage },
    { MAP_GROUP(MAP_POWER_PLANT_BASEMENT), MAP_NUM(MAP_POWER_PLANT_BASEMENT), &sBattleBackdrop_InPowerPlant },
    { MAP_GROUP(MAP_POWER_PLANT_HALL_1F), MAP_NUM(MAP_POWER_PLANT_HALL_1F), &sBattleBackdrop_InPowerPlant },
    { MAP_GROUP(MAP_POWER_PLANT_HALL_2F), MAP_NUM(MAP_POWER_PLANT_HALL_2F), &sBattleBackdrop_InPowerPlant },
    { MAP_GROUP(MAP_POWER_PLANT_STATION_CELLAR), MAP_NUM(MAP_POWER_PLANT_STATION_CELLAR), &sBattleBackdrop_InPowerPlant },
    { MAP_GROUP(MAP_POWER_PLANT_SWITCHING_STATION), MAP_NUM(MAP_POWER_PLANT_SWITCHING_STATION), &sBattleBackdrop_InPowerPlant },
    { MAP_GROUP(MAP_QUIET_COVE_SEA_CAVE), MAP_NUM(MAP_QUIET_COVE_SEA_CAVE), &sBattleBackdrop_TwQuietCoveSeaCave },
    { MAP_GROUP(MAP_SEVII_LAB), MAP_NUM(MAP_SEVII_LAB), &sBattleBackdrop_InSeviiLab },
    { MAP_GROUP(MAP_SEVII_LAB_MACHINE), MAP_NUM(MAP_SEVII_LAB_MACHINE), &sBattleBackdrop_InSeviiLab },
    { MAP_GROUP(MAP_TANOBY_DELTA), MAP_NUM(MAP_TANOBY_DELTA), &sBattleBackdrop_KmTanoby },
    { MAP_GROUP(MAP_THREE_ISLAND_DUNSPARCE_TUNNEL), MAP_NUM(MAP_THREE_ISLAND_DUNSPARCE_TUNNEL), &sBattleBackdrop_SaDunsparceTunnel },
    { MAP_GROUP(MAP_UBE_CITY_SILPH_CO_1F), MAP_NUM(MAP_UBE_CITY_SILPH_CO_1F), &sBattleBackdrop_InSilph },
    { MAP_GROUP(MAP_UBE_CITY_SILPH_CO_2F), MAP_NUM(MAP_UBE_CITY_SILPH_CO_2F), &sBattleBackdrop_InSilph },
    { MAP_GROUP(MAP_UBE_CITY_SILPH_CO_3F), MAP_NUM(MAP_UBE_CITY_SILPH_CO_3F), &sBattleBackdrop_InSilph },
    { MAP_GROUP(MAP_CHALLENGERS_TRAIL_CLIFFS), MAP_NUM(MAP_CHALLENGERS_TRAIL_CLIFFS), NULL }, // keeps its environment's background
    { MAP_GROUP(MAP_LAKE_INGAT_CAVE), MAP_NUM(MAP_LAKE_INGAT_CAVE), NULL }, // keeps its environment's background
    { MAP_GROUP(MAP_LAKE_RASA_CAVE), MAP_NUM(MAP_LAKE_RASA_CAVE), NULL }, // keeps its environment's background
    { MAP_GROUP(MAP_LAKE_TEKAD_CAVE), MAP_NUM(MAP_LAKE_TEKAD_CAVE), NULL }, // keeps its environment's background
    { MAP_GROUP(MAP_SNOW_TEST), MAP_NUM(MAP_SNOW_TEST), NULL }, // keeps its environment's background
};

// Every outdoor or underground map in a region map section (indoor maps keep theirs).
static const struct { u16 mapSec; const struct BattleBackdrop *backdrop; } sBattleBackdropsByMapSec[] =
{
    { MAPSEC_ALTERING_CAVE_FRLG, &sBattleBackdrop_SbAlteringCave },
    { MAPSEC_ASHFALL_CAVE, &sBattleBackdrop_InAshfall },
    { MAPSEC_BATTLE_RESORT, &sBattleBackdrop_TmBattleResort },
    { MAPSEC_BERRY_FOREST, &sBattleBackdrop_SaBerryForest },
    { MAPSEC_BOND_BRIDGE, &sBattleBackdrop_SaBondBridge },
    { MAPSEC_CANYON_ENTRANCE, &sBattleBackdrop_SbCanyonEntrance },
    { MAPSEC_CAPE_BRINK, &sBattleBackdrop_SaCapeBrink },
    { MAPSEC_CHALLENGERS_TRAIL, &sBattleBackdrop_TmChallengersTrail },
    { MAPSEC_CHALLENGER_GATE, &sBattleBackdrop_TtChallengerGate },
    { MAPSEC_CHANGU_CITY, &sBattleBackdrop_TtChanguCity },
    { MAPSEC_CORRAL_CITY, &sBattleBackdrop_TtCorralCity },
    { MAPSEC_DAMP_PATH, &sBattleBackdrop_DampPath },
    { MAPSEC_DESALINATION_PLANT, &sBattleBackdrop_TwDesalinationPlant },
    { MAPSEC_DILFORD_CHAMBER, &sBattleBackdrop_SbTanobyChamber },
    { MAPSEC_DRAKE_BASE_CAMP, &sBattleBackdrop_KrDrakeBaseCamp },
    { MAPSEC_EAST_TOSA_RESERVE, &sBattleBackdrop_TwEastTosaReserve },
    { MAPSEC_EIGHT_ISLAND, &sBattleBackdrop_SxEightIsland },
    { MAPSEC_FERRUM_SHRINE, &sBattleBackdrop_KmFerrum },
    { MAPSEC_FIVE_ISLAND, &sBattleBackdrop_SbFiveIsland },
    { MAPSEC_FIVE_ISLE_MEADOW, &sBattleBackdrop_SbFiveMeadow },
    { MAPSEC_FIVE_RESORT_GORGEOUS, &sBattleBackdrop_SxResortGorgeous },
    { MAPSEC_FIVE_WATER_LABYRINTH, &sBattleBackdrop_SxWaterLabyrinth },
    { MAPSEC_FOUR_FIVE_STRAIT, &sBattleBackdrop_SxStraitFourFive },
    { MAPSEC_FOUR_ISLAND, &sBattleBackdrop_SaFourIsland },
    { MAPSEC_FRIGO_CAVE, &sBattleBackdrop_KmFrigoCave },
    { MAPSEC_FURONG_VILLAGE, &sBattleBackdrop_TtFurongVillage },
    { MAPSEC_GALANGAL_FOREST, &sBattleBackdrop_GalangalForest },
    { MAPSEC_GAVANI_PATH, &sBattleBackdrop_KmGavani },
    { MAPSEC_HOLON_LAKE, &sBattleBackdrop_KmHolonLake },
    { MAPSEC_HOLON_VILLAGE, &sBattleBackdrop_KmHolonVillage },
    { MAPSEC_ICEFALL_CAVE, &sBattleBackdrop_SaIcefallCave },
    { MAPSEC_INKA_SEAWALL, &sBattleBackdrop_TrInkaSeawall },
    { MAPSEC_JURAN_CITY, &sBattleBackdrop_TtJuranCity },
    { MAPSEC_KANTU_CAVE, &sBattleBackdrop_TxKantuCave },
    { MAPSEC_KANTU_FALLS, &sBattleBackdrop_TwKantuFalls },
    { MAPSEC_KANTU_PEAK, &sBattleBackdrop_KantuPeak },
    { MAPSEC_KINDLE_ROAD, &sBattleBackdrop_SaKindleRoad },
    { MAPSEC_LAKE_INGAT, &sBattleBackdrop_TwLakeIngat },
    { MAPSEC_LAKE_RASA, &sBattleBackdrop_TwLakeRasa },
    { MAPSEC_LAKE_TEKAD, &sBattleBackdrop_TwLakeTekad },
    { MAPSEC_LIPTOO_CHAMBER, &sBattleBackdrop_SbTanobyChamber },
    { MAPSEC_LOST_CAVE, &sBattleBackdrop_ScLostCave },
    { MAPSEC_MAGMA_PASS, &sBattleBackdrop_ScMagmaPass },
    { MAPSEC_MEMORIAL_PILLAR, &sBattleBackdrop_SbMemorialPillar },
    { MAPSEC_MIRAGE_FOREST, &sBattleBackdrop_KmMirageForest },
    { MAPSEC_FARAWAY_ISLAND, &sBattleBackdrop_KmMirageForest },     // Orchid G18: the Faraway Forest
    { MAPSEC_MONEAN_CHAMBER, &sBattleBackdrop_SbTanobyChamber },
    { MAPSEC_MOONGROVE_CITY, &sBattleBackdrop_TtMoongroveCity },
    { MAPSEC_MOONGROVE_MARSH, &sBattleBackdrop_TwMoongroveMarsh },
    { MAPSEC_MT_BATOK, &sBattleBackdrop_TmMtBatok },
    { MAPSEC_MT_DRAKE, &sBattleBackdrop_KmDrakeCave },
    { MAPSEC_MT_EMBER, &sBattleBackdrop_SaMtEmber },
    { MAPSEC_NAVEL_ROCK, &sBattleBackdrop_ScNavelRock },
    { MAPSEC_NIGHT_SAFARI, &sBattleBackdrop_TmSafariGrassland },
    { MAPSEC_NINE_ISLAND, &sBattleBackdrop_SxNineIsland },
    { MAPSEC_NORTH_TOSA_RESERVE, &sBattleBackdrop_TwNorthTosaReserve },
    { MAPSEC_OLDALE_TOWN, &sBattleBackdrop_TtTelokTown },
    { MAPSEC_OLD_TUNNELS, &sBattleBackdrop_KmTunnels },
    { MAPSEC_ONE_ISLAND, &sBattleBackdrop_SaOneIsland },
    { MAPSEC_ONE_TWO_STRAIT, &sBattleBackdrop_SxStraitOneTwo },
    { MAPSEC_PATTERN_BUSH, &sBattleBackdrop_SbPatternBush },
    { MAPSEC_PINESTAMP_TOWN, &sBattleBackdrop_TtPinestampTown },
    { MAPSEC_POKETOPIA_GATE, &sBattleBackdrop_TmPoketopiaCoastRoad },
    { MAPSEC_QUIET_COVE, &sBattleBackdrop_TwQuietCove },
    { MAPSEC_RAILWAY_TUNNELS, &sBattleBackdrop_TmRailwayTunnels },
    { MAPSEC_REGOLIS_SHRINE, &sBattleBackdrop_KmRegolis },
    { MAPSEC_RESORT_BOARDWALK, &sBattleBackdrop_TmResortBoardwalk },
    { MAPSEC_RIMBA_WOOD, &sBattleBackdrop_KrRimbaWood },
    { MAPSEC_RIXY_CHAMBER, &sBattleBackdrop_SbTanobyChamber },
    { MAPSEC_ROUTE_302, &sBattleBackdrop_TrRoute302 },
    { MAPSEC_ROUTE_303, &sBattleBackdrop_TrRoute303 },
    { MAPSEC_ROUTE_304, &sBattleBackdrop_TrRoute304 },
    { MAPSEC_ROUTE_305, &sBattleBackdrop_TrRoute305 },
    { MAPSEC_ROUTE_306, &sBattleBackdrop_TrRoute306 },
    { MAPSEC_ROUTE_307, &sBattleBackdrop_TrRoute307 },
    { MAPSEC_ROUTE_308, &sBattleBackdrop_TrRoute308 },
    { MAPSEC_ROUTE_309, &sBattleBackdrop_TrRoute309 },
    { MAPSEC_ROUTE_310, &sBattleBackdrop_TrRoute310 },
    { MAPSEC_ROUTE_311, &sBattleBackdrop_TrRoute311 },
    { MAPSEC_ROUTE_315, &sBattleBackdrop_Route315 },
    { MAPSEC_ROUTE_316, &sBattleBackdrop_TrRoute302 },
    { MAPSEC_ROUTE_401, &sBattleBackdrop_KrRoute401 },
    { MAPSEC_ROUTE_402, &sBattleBackdrop_KrRoute402 },
    { MAPSEC_ROUTE_403, &sBattleBackdrop_Route403 },
    { MAPSEC_ROUTE_404, &sBattleBackdrop_KrRoute404 },
    { MAPSEC_ROUTE_405, &sBattleBackdrop_KrRoute405 },
    { MAPSEC_ROUTE_406, &sBattleBackdrop_KrRoute406 },
    { MAPSEC_ROUTE_407, &sBattleBackdrop_KrRoute407 },
    { MAPSEC_ROUTE_408, &sBattleBackdrop_KrRoute408 },
    { MAPSEC_ROUTE_409, &sBattleBackdrop_KrRoute409 },
    { MAPSEC_ROUTE_410, &sBattleBackdrop_KrRoute410 },
    { MAPSEC_RUIN_VALLEY, &sBattleBackdrop_SbRuinValley },
    { MAPSEC_SCUFIB_CHAMBER, &sBattleBackdrop_SbTanobyChamber },
    { MAPSEC_SEVAULT_CANYON, &sBattleBackdrop_SbSevaultCanyon },
    { MAPSEC_SEVEN_ISLAND, &sBattleBackdrop_SbSevenIsland },
    { MAPSEC_SIX_GREEN_PATH, &sBattleBackdrop_SbGreenPath },
    { MAPSEC_SIX_ISLAND, &sBattleBackdrop_SbSixIsland },
    { MAPSEC_SIX_OUTCAST_ISLAND, &sBattleBackdrop_SbOutcastIsland },
    { MAPSEC_SIX_SEVEN_STRAIT, &sBattleBackdrop_SxStraitSixSeven },
    { MAPSEC_SOUTH_TOSA_RESERVE_1, &sBattleBackdrop_TwSouthTosaReserve1 },
    { MAPSEC_SOUTH_TOSA_RESERVE_2, &sBattleBackdrop_TwSouthTosaReserve2 },
    { MAPSEC_SOUTH_TOSA_RESERVE_3, &sBattleBackdrop_TwSouthTosaReserve3 },
    { MAPSEC_TANGLYN_TOWN, &sBattleBackdrop_TtTanglynTown },
    { MAPSEC_TANOBY_DELTA, &sBattleBackdrop_KmTanobyChamber },
    { MAPSEC_TANOBY_RUINS, &sBattleBackdrop_SbTanobyRuins },
    { MAPSEC_THREE_ISLAND, &sBattleBackdrop_SaThreeIsland },
    { MAPSEC_THREE_ISLE_PORT, &sBattleBackdrop_SaThreeIslePort },
    { MAPSEC_TIMAH_CITY, &sBattleBackdrop_TtTimahCity },
    { MAPSEC_TOSA_PORT, &sBattleBackdrop_TtTosaPort },
    { MAPSEC_TOSA_POWER_PLANT, &sBattleBackdrop_TwPowerPlant },
    { MAPSEC_TREASURE_BEACH, &sBattleBackdrop_SaTreasureBeach },
    { MAPSEC_TWO_ISLAND, &sBattleBackdrop_SaTwoIsland },
    { MAPSEC_TWO_THREE_STRAIT, &sBattleBackdrop_SxStraitTwoThree },
    { MAPSEC_VIAPOIS_CHAMBER, &sBattleBackdrop_SbTanobyChamber },
    { MAPSEC_WATER_PATH, &sBattleBackdrop_SbWaterPath },
    { MAPSEC_WAVEBREAK_TOWN, &sBattleBackdrop_TtWavebreakTown },
    { MAPSEC_WEEPTH_CHAMBER, &sBattleBackdrop_SbTanobyChamber },
};
