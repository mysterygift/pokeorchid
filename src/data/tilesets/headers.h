#include "fieldmap.h"

// Whether a palette has a night version, located at ((x + 9) % 16).pal
#define SWAP_PAL(x) ((x) < NUM_PALS_IN_PRIMARY ? 1 << (x) : 1 << ((x) - NUM_PALS_IN_PRIMARY))

const struct Tileset gTileset_SecretBase =
{
    .isCompressed = FALSE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_SecretBase,
    .palettes = gTilesetPalettes_SecretBase,
    .metatiles = gMetatiles_SecretBasePrimary,
    .metatileAttributes = gMetatileAttributes_SecretBasePrimary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseRedCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseRedCave,
    .palettes = gTilesetPalettes_SecretBaseRedCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset *const gTilesetPointer_SecretBase = &gTileset_SecretBase;
const struct Tileset *const gTilesetPointer_SecretBaseRedCave = &gTileset_SecretBaseRedCave;

#if !IS_FRLG

const struct Tileset gTileset_General =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_General,
    .palettes = gTilesetPalettes_General,
    .metatiles = gMetatiles_General,
    .metatileAttributes = gMetatileAttributes_General,
    .callback = InitTilesetAnim_General,
};

// Orchid Holon: a palettes-only copy of gTileset_General (same tiles / metatiles / attributes / animations,
// greens desaturated in palettes 00-05). Primary of the Holon outdoor maps; field_door.c treats it as General.
const struct Tileset gTileset_General_Holon =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_General,
    .palettes = gTilesetPalettes_GeneralHolon,
    .metatiles = gMetatiles_General,
    .metatileAttributes = gMetatileAttributes_General,
    .callback = InitTilesetAnim_General,
};

// Tiksi: a palettes-only copy of gTileset_General with everything dried out. Primary of every outdoor map in Tiksi, because walking from one
// map to the next never reloads the primary; field_door.c treats it as General. See dev_scripts/tiksi/tileset.py.
const struct Tileset gTileset_General_Tiksi =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_General,
    .palettes = gTilesetPalettes_GeneralTiksi,
    .metatiles = gMetatiles_General,
    .metatileAttributes = gMetatileAttributes_General,
    .callback = InitTilesetAnim_General,
};

// Orchid snow: gTileset_General with every surface snowed over (own tiles and palettes, General's metatiles,
// attributes and animations), so any General map turns wintry by swapping its primary. field_door.c treats it
// as General; field-effect palettes swap in field_snow.c.
const struct Tileset gTileset_General_Snow =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_GeneralSnow,
    .palettes = gTilesetPalettes_GeneralSnow,
    .metatiles = gMetatiles_General,
    .metatileAttributes = gMetatileAttributes_General,
    .callback = InitTilesetAnim_General,
};

// Orchid snow: deep snow fields (MB_SNOW_SHALLOW / DEEP / VERY_DEEP), paired with gTileset_General_Snow.
const struct Tileset gTileset_SnowRoute =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SnowRoute,
    .palettes = gTilesetPalettes_SnowRoute,
    .metatiles = gMetatiles_SnowRoute,
    .metatileAttributes = gMetatileAttributes_SnowRoute,
    .callback = NULL,
};

const struct Tileset gTileset_Petalburg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Petalburg,
    .palettes = gTilesetPalettes_Petalburg,
    .metatiles = gMetatiles_Petalburg,
    .metatileAttributes = gMetatileAttributes_Petalburg,
    .callback = InitTilesetAnim_Petalburg,
};

const struct Tileset gTileset_Rustboro =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Rustboro,
    .palettes = gTilesetPalettes_Rustboro,
    .metatiles = gMetatiles_Rustboro,
    .metatileAttributes = gMetatileAttributes_Rustboro,
    .callback = InitTilesetAnim_Rustboro,
};

const struct Tileset gTileset_Dewford =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Dewford,
    .palettes = gTilesetPalettes_Dewford,
    .metatiles = gMetatiles_Dewford,
    .metatileAttributes = gMetatileAttributes_Dewford,
    .callback = InitTilesetAnim_Dewford,
};

const struct Tileset gTileset_Slateport =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Slateport,
    .palettes = gTilesetPalettes_Slateport,
    .metatiles = gMetatiles_Slateport,
    .metatileAttributes = gMetatileAttributes_Slateport,
    .callback = InitTilesetAnim_Slateport,
};

const struct Tileset gTileset_Mauville =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Mauville,
    .palettes = gTilesetPalettes_Mauville,
    .metatiles = gMetatiles_Mauville,
    .metatileAttributes = gMetatileAttributes_Mauville,
    .callback = InitTilesetAnim_Mauville,
};

const struct Tileset gTileset_Lavaridge =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lavaridge,
    .palettes = gTilesetPalettes_Lavaridge,
    .metatiles = gMetatiles_Lavaridge,
    .metatileAttributes = gMetatileAttributes_Lavaridge,
    .callback = InitTilesetAnim_Lavaridge,
};

const struct Tileset gTileset_Fallarbor =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Fallarbor,
    .palettes = gTilesetPalettes_Fallarbor,
    .metatiles = gMetatiles_Fallarbor,
    .metatileAttributes = gMetatileAttributes_Fallarbor,
    .callback = InitTilesetAnim_Fallarbor,
};

const struct Tileset gTileset_Fortree =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Fortree,
    .palettes = gTilesetPalettes_Fortree,
    .metatiles = gMetatiles_Fortree,
    .metatileAttributes = gMetatileAttributes_Fortree,
    .callback = InitTilesetAnim_Fortree,
};

// Orchid Holon: used only by the three Holon outdoor maps, paired with gTileset_General_Holon.
const struct Tileset gTileset_Holon =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Holon,
    .palettes = gTilesetPalettes_Holon,
    .metatiles = gMetatiles_Holon,
    .metatileAttributes = gMetatileAttributes_Holon,
    .callback = InitTilesetAnim_Fortree,
};

const struct Tileset gTileset_Lilycove =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lilycove,
    .palettes = gTilesetPalettes_Lilycove,
    .metatiles = gMetatiles_Lilycove,
    .metatileAttributes = gMetatileAttributes_Lilycove,
    .callback = InitTilesetAnim_Lilycove,
};

const struct Tileset gTileset_Mossdeep =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Mossdeep,
    .palettes = gTilesetPalettes_Mossdeep,
    .metatiles = gMetatiles_Mossdeep,
    .metatileAttributes = gMetatileAttributes_Mossdeep,
    .callback = InitTilesetAnim_Mossdeep,
};

const struct Tileset gTileset_EverGrande =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EverGrande,
    .palettes = gTilesetPalettes_EverGrande,
    .metatiles = gMetatiles_EverGrande,
    .metatileAttributes = gMetatileAttributes_EverGrande,
    .callback = InitTilesetAnim_EverGrande,
};

const struct Tileset gTileset_Pacifidlog =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Pacifidlog,
    .palettes = gTilesetPalettes_Pacifidlog,
    .metatiles = gMetatiles_Pacifidlog,
    .metatileAttributes = gMetatileAttributes_Pacifidlog,
    .callback = InitTilesetAnim_Pacifidlog,
};

const struct Tileset gTileset_Sootopolis =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Sootopolis,
    .palettes = gTilesetPalettes_Sootopolis,
    .metatiles = gMetatiles_Sootopolis,
    .metatileAttributes = gMetatileAttributes_Sootopolis,
    .callback = InitTilesetAnim_Sootopolis,
};

const struct Tileset gTileset_BattleFrontierOutsideWest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFrontierOutsideWest,
    .palettes = gTilesetPalettes_BattleFrontierOutsideWest,
    .metatiles = gMetatiles_BattleFrontierOutsideWest,
    .metatileAttributes = gMetatileAttributes_BattleFrontierOutsideWest,
    .callback = InitTilesetAnim_BattleFrontierOutsideWest,
};

const struct Tileset gTileset_BattleFrontierOutsideEast =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFrontierOutsideEast,
    .palettes = gTilesetPalettes_BattleFrontierOutsideEast,
    .metatiles = gMetatiles_BattleFrontierOutsideEast,
    .metatileAttributes = gMetatileAttributes_BattleFrontierOutsideEast,
    .callback = InitTilesetAnim_BattleFrontierOutsideEast,
};

const struct Tileset gTileset_Building =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_InsideBuilding,
    .palettes = gTilesetPalettes_InsideBuilding,
    .metatiles = gMetatiles_InsideBuilding,
    .metatileAttributes = gMetatileAttributes_InsideBuilding,
    .callback = InitTilesetAnim_Building,
};

const struct Tileset gTileset_Shop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Shop,
    .palettes = gTilesetPalettes_Shop,
    .metatiles = gMetatiles_Shop,
    .metatileAttributes = gMetatileAttributes_Shop,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonCenter =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonCenter,
    .palettes = gTilesetPalettes_PokemonCenter,
    .metatiles = gMetatiles_PokemonCenter,
    .metatileAttributes = gMetatileAttributes_PokemonCenter,
    .callback = NULL,
};

const struct Tileset gTileset_Cave =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Cave,
    .palettes = gTilesetPalettes_Cave,
    .metatiles = gMetatiles_Cave,
    .metatileAttributes = gMetatileAttributes_Cave,
    .callback = InitTilesetAnim_Cave,
};

const struct Tileset gTileset_PokemonSchool =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonSchool,
    .palettes = gTilesetPalettes_PokemonSchool,
    .metatiles = gMetatiles_PokemonSchool,
    .metatileAttributes = gMetatileAttributes_PokemonSchool,
    .callback = NULL,
};

const struct Tileset gTileset_UrbanInterior =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UrbanInterior,
    .palettes = gTilesetPalettes_UrbanInterior,
    .metatiles = gMetatiles_UrbanInterior,
    .metatileAttributes = gMetatileAttributes_UrbanInterior,
    .callback = NULL,
};

// Tosa Rail platforms, wall colour-coded by line (dev_scripts/station_tileset/platform_tileset.py),
// plus the underground station dungeon tiles (dev_scripts/station_dungeon/install.py)
const struct Tileset gTileset_UrbanPlatform =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UrbanPlatform,
    .palettes = gTilesetPalettes_UrbanPlatform,
    .metatiles = gMetatiles_UrbanPlatform,
    .metatileAttributes = gMetatileAttributes_UrbanPlatform,
    .callback = InitTilesetAnim_UrbanPlatform,
};

const struct Tileset gTileset_HawkerCentre =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HawkerCentre,
    .palettes = gTilesetPalettes_HawkerCentre,
    .metatiles = gMetatiles_HawkerCentre,
    .metatileAttributes = gMetatileAttributes_HawkerCentre,
    .callback = NULL,
};

// Orchard Avenue, in Changu Airport's terminal: the hawker centre's shell with the avenue's own stalls
// (dev_scripts/orchard_avenue/build.py).
const struct Tileset gTileset_OrchardAvenue =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_OrchardAvenue,
    .palettes = gTilesetPalettes_OrchardAvenue,
    .metatiles = gMetatiles_OrchardAvenue,
    .metatileAttributes = gMetatileAttributes_OrchardAvenue,
    .callback = NULL,
};

// Ube City (Tiksi): its own copy of gTileset_Rustboro plus the Silph Co. office (Mossdeep's Space Center,
// roof cleared, recoloured lilac-grey; dev_scripts/tiksi_maps/ube_silph.py). Keeps Rustboro's animations.
const struct Tileset gTileset_UbeCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UbeCity,
    .palettes = gTilesetPalettes_UbeCity,
    .metatiles = gMetatiles_UbeCity,
    .metatileAttributes = gMetatileAttributes_UbeCity,
    .callback = InitTilesetAnim_Rustboro,
};

// Tanoby Delta (Tiksi): the Tanoby Ruins chamber facade ported from FRLG's Sevii Islands 6-7 onto
// Emerald's General primary (dev_scripts/tiksi_maps/port_tanoby.py). Sea, sand and rock are Emerald's.
const struct Tileset gTileset_TanobyDelta =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TanobyDelta,
    .palettes = gTilesetPalettes_TanobyDelta,
    .metatiles = gMetatiles_TanobyDelta,
    .metatileAttributes = gMetatileAttributes_TanobyDelta,
    .callback = NULL,
};

// Tiksi's routes, over gTileset_General_Tiksi: carved stones, and General's terrain again with pale sand for grass.
const struct Tileset gTileset_Tiksi =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Tiksi,
    .palettes = gTilesetPalettes_Tiksi,
    .metatiles = gMetatiles_Tiksi,
    .metatileAttributes = gMetatileAttributes_Tiksi,
    .callback = NULL,
};

// Tiksi's towns and Tanoby Delta: palettes-only copies, so their grass matches gTileset_General_Tiksi.
const struct Tileset gTileset_Dewford_Tiksi =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Dewford,
    .palettes = gTilesetPalettes_DewfordTiksi,
    .metatiles = gMetatiles_Dewford,
    .metatileAttributes = gMetatileAttributes_Dewford,
    .callback = InitTilesetAnim_Dewford,
};

const struct Tileset gTileset_Lavaridge_Tiksi =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lavaridge,
    .palettes = gTilesetPalettes_LavaridgeTiksi,
    .metatiles = gMetatiles_Lavaridge,
    .metatileAttributes = gMetatileAttributes_Lavaridge,
    .callback = InitTilesetAnim_Lavaridge,
};

const struct Tileset gTileset_Lilycove_Tiksi =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lilycove,
    .palettes = gTilesetPalettes_LilycoveTiksi,
    .metatiles = gMetatiles_Lilycove,
    .metatileAttributes = gMetatileAttributes_Lilycove,
    .callback = InitTilesetAnim_Lilycove,
};

const struct Tileset gTileset_UbeCity_Tiksi =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UbeCity,
    .palettes = gTilesetPalettes_UbeCityTiksi,
    .metatiles = gMetatiles_UbeCity,
    .metatileAttributes = gMetatileAttributes_UbeCity,
    .callback = InitTilesetAnim_Rustboro,
};

const struct Tileset gTileset_TanobyDelta_Tiksi =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TanobyDelta,
    .palettes = gTilesetPalettes_TanobyDeltaTiksi,
    .metatiles = gMetatiles_TanobyDelta,
    .metatileAttributes = gMetatileAttributes_TanobyDelta,
    .callback = NULL,
};

// Tosa Port's own copy of gTileset_Slateport (same metatile IDs, Cold Storage included) with the
// ferry jetty added; see dev_scripts/ferry_jetty. Shares Slateport's tile animation.
const struct Tileset gTileset_TosaPort =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TosaPort,
    .palettes = gTilesetPalettes_TosaPort,
    .metatiles = gMetatiles_TosaPort,
    .metatileAttributes = gMetatileAttributes_TosaPort,
    .callback = InitTilesetAnim_Slateport,
};

// Pokétopia Gate and the coast road: gTileset_TosaPort's pieces that the Gate and Corral City use, at the same ids and tile slots, with the
// Safari Zone building and beach parasols in place of the harbour; see dev_scripts/battle_resort/install_coast.py. None of it is animated
const struct Tileset gTileset_PoketopiaCoast =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PoketopiaCoast,
    .palettes = gTilesetPalettes_PoketopiaCoast,
    .metatiles = gMetatiles_PoketopiaCoast,
    .metatileAttributes = gMetatileAttributes_PoketopiaCoast,
    .callback = NULL,
};

// The Battle Park, a pair of its own: it only meets other maps through doors. The primary is gTileset_General (same numbers and animations)
// with what the park doesn't use taken out to make room; field_door.c treats it as General. See dev_scripts/battle_resort/install_park.py.
const struct Tileset gTileset_BattleParkPrimary =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_BattleParkPrimary,
    .palettes = gTilesetPalettes_BattleParkPrimary,
    .metatiles = gMetatiles_BattleParkPrimary,
    .metatileAttributes = gMetatileAttributes_BattleParkPrimary,
    .callback = InitTilesetAnim_General,
};

const struct Tileset gTileset_BattlePark =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattlePark,
    .palettes = gTilesetPalettes_BattlePark,
    .metatiles = gMetatiles_BattlePark,
    .metatileAttributes = gMetatileAttributes_BattlePark,
    .callback = InitTilesetAnim_BattlePark,
};

// Battle Resort: the white and grey houses, the villa and its pool, and pieces borrowed from other towns. Its decking has Tosa Port's numbers;
// see dev_scripts/battle_resort/install_resort.py. None of it is animated
const struct Tileset gTileset_BattleResort =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleResort,
    .palettes = gTilesetPalettes_BattleResort,
    .metatiles = gMetatiles_BattleResort,
    .metatileAttributes = gMetatileAttributes_BattleResort,
    .callback = NULL,
};

// The boardwalk to Battle Resort: snack stalls, parasols, yachts. Its decking has Tosa Port's numbers;
// see dev_scripts/battle_resort/install_resort.py. None of it is animated
const struct Tileset gTileset_ResortBoardwalk =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ResortBoardwalk,
    .palettes = gTilesetPalettes_ResortBoardwalk,
    .metatiles = gMetatiles_ResortBoardwalk,
    .metatileAttributes = gMetatileAttributes_ResortBoardwalk,
    .callback = NULL,
};

// Juran City: gTileset_TosaPort's pieces that the town uses, at the same ids and tile slots, with the towers, the flats and the casino
// in place of the rest; see dev_scripts/juran_city/install.py. None of it is animated
const struct Tileset gTileset_JuranCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_JuranCity,
    .palettes = gTilesetPalettes_JuranCity,
    .metatiles = gMetatiles_JuranCity,
    .metatileAttributes = gMetatileAttributes_JuranCity,
    .callback = NULL,
};

// The League's summit: the palace, its raked sand and the gate; see dev_scripts/league_town/install.py
const struct Tileset gTileset_LeagueSummit =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LeagueSummit,
    .palettes = gTilesetPalettes_LeagueSummit,
    .metatiles = gMetatiles_LeagueSummit,
    .metatileAttributes = gMetatileAttributes_LeagueSummit,
    .callback = NULL,
};

// Victory Village, below it: gTileset_TosaPort's pieces that the town uses, at the same ids and tile slots, with the inn, the lodge, the stalls
// and the practice court. The two maps meet where only gTileset_General shows
const struct Tileset gTileset_VictoryVillage =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_VictoryVillage,
    .palettes = gTilesetPalettes_VictoryVillage,
    .metatiles = gMetatiles_VictoryVillage,
    .metatileAttributes = gMetatileAttributes_VictoryVillage,
    .callback = NULL,
};

// The Tosa Reserve maps: field nurse's tent (from Slateport), wooden viewpoint platform, and the gTileset_TosaPort
// pieces visible across the Reserve's borders, at TosaPort's ids; see dev_scripts/tosa_reserve_tileset/build.py.
const struct Tileset gTileset_TosaReserve =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TosaReserve,
    .palettes = gTilesetPalettes_TosaReserve,
    .metatiles = gMetatiles_TosaReserve,
    .metatileAttributes = gMetatileAttributes_TosaReserve,
    .callback = NULL,
};

// gTileset_TosaReserve at the same ids, with the waterfall and forest temples and shrines where that one keeps its
// neighbours' town pieces, so only for maps that don't border a town; see dev_scripts/tosa_reserve_tileset/install_shrines.py.
const struct Tileset gTileset_TosaReserveShrines =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TosaReserveShrines,
    .palettes = gTilesetPalettes_TosaReserveShrines,
    .metatiles = gMetatiles_TosaReserveShrines,
    .metatileAttributes = gMetatileAttributes_TosaReserveShrines,
    .callback = NULL,
};

// Timah City Gym: Celadon's garden in General's colours, beds, sprinklers and their animated water;
// see dev_scripts/timah_gym/install.py.
const struct Tileset gTileset_TimahGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TimahGym,
    .palettes = gTilesetPalettes_TimahGym,
    .metatiles = gMetatiles_TimahGym,
    .metatileAttributes = gMetatileAttributes_TimahGym,
    .callback = InitTilesetAnim_TimahGym,
};

// Bura City Gym: Maria's giant cat tower, its own pair of tilesets; see dev_scripts/bura_gym/install.py.
const struct Tileset gTileset_BuraGymPrimary =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_BuraGymPrimary,
    .palettes = gTilesetPalettes_BuraGymPrimary,
    .metatiles = gMetatiles_BuraGymPrimary,
    .metatileAttributes = gMetatileAttributes_BuraGymPrimary,
    .callback = NULL,
};

const struct Tileset gTileset_BuraGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BuraGym,
    .palettes = gTilesetPalettes_BuraGym,
    .metatiles = gMetatiles_BuraGym,
    .metatileAttributes = gMetatileAttributes_BuraGym,
    .callback = NULL,
};

// Changu City Gym: Larry's office block, its own pair of tilesets; see dev_scripts/changu_gym/install.py.
const struct Tileset gTileset_ChanguGymPrimary =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_ChanguGymPrimary,
    .palettes = gTilesetPalettes_ChanguGymPrimary,
    .metatiles = gMetatiles_ChanguGymPrimary,
    .metatileAttributes = gMetatileAttributes_ChanguGymPrimary,
    .callback = NULL,
};

const struct Tileset gTileset_ChanguGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ChanguGym,
    .palettes = gTilesetPalettes_ChanguGym,
    .metatiles = gMetatiles_ChanguGym,
    .metatileAttributes = gMetatileAttributes_ChanguGym,
    .callback = NULL,
};

// Corral City Gym: Marina's glass floor over the sea, paired with gTileset_General; see dev_scripts/corral_gym/install.py.
const struct Tileset gTileset_CorralGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CorralGym,
    .palettes = gTilesetPalettes_CorralGym,
    .metatiles = gMetatiles_CorralGym,
    .metatileAttributes = gMetatileAttributes_CorralGym,
    .callback = InitTilesetAnim_CorralGym,
};

// Faber Town Gym: Norman's hall with Meru's ring, heavy bags and plaque; see dev_scripts/faber_gym/install.py.
const struct Tileset gTileset_FaberGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FaberGym,
    .palettes = gTilesetPalettes_FaberGym,
    .metatiles = gMetatiles_FaberGym,
    .metatileAttributes = gMetatileAttributes_FaberGym,
    .callback = NULL,
};

// Moongrove City Gym: the mangroves, Tork's deck and the boathouse, over General's sea; see dev_scripts/moongrove_gym/install.py.
const struct Tileset gTileset_MoongroveGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MoongroveGym,
    .palettes = gTilesetPalettes_MoongroveGym,
    .metatiles = gMetatiles_MoongroveGym,
    .metatileAttributes = gMetatileAttributes_MoongroveGym,
    .callback = InitTilesetAnim_MoongroveGym,
};

const struct Tileset gTileset_MoongroveMarsh =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MoongroveMarsh,
    .palettes = gTilesetPalettes_MoongroveMarsh,
    .metatiles = gMetatiles_MoongroveMarsh,
    .metatileAttributes = gMetatileAttributes_MoongroveMarsh,
    .callback = InitTilesetAnim_MoongroveGym,
};

// Route 111's sand, rocks, grass edges and Mirage Tower at gTileset_Mauville's ids, plus the stepped desert temple and the
// Arcanine statue; see dev_scripts/tosa_reserve_tileset/install_shrines.py.
const struct Tileset gTileset_Desert =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Desert,
    .palettes = gTilesetPalettes_Desert,
    .metatiles = gMetatiles_Desert,
    .metatileAttributes = gMetatileAttributes_Desert,
    .callback = NULL,
};

// Pinestamp Town: walnut log houses, power lines, lanterns, benches and the weekly market's stalls. The town, its festival and the
// allotments share slots for what can be seen across their borders; see dev_scripts/pinestamp_tileset/install.py.
const struct Tileset gTileset_Pinestamp =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Pinestamp,
    .palettes = gTilesetPalettes_Pinestamp,
    .metatiles = gMetatiles_Pinestamp,
    .metatileAttributes = gMetatileAttributes_Pinestamp,
    .callback = NULL,
};

// Pinestamp Town during the harvest festival: same street as gTileset_Pinestamp, with the gate, bunting and game stalls.
const struct Tileset gTileset_PinestampFestival =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PinestampFestival,
    .palettes = gTilesetPalettes_PinestampFestival,
    .metatiles = gMetatiles_PinestampFestival,
    .metatileAttributes = gMetatileAttributes_PinestampFestival,
    .callback = NULL,
};

// The allotments west of Pinestamp: beds and crops, barn, shed, greenhouse, hay, yard and fences.
// Inside the cottage on the allotments: the secret base's blocks, for the furniture, and log walls, a bed and a kitchen
const struct Tileset gTileset_PinestampCottage =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PinestampCottage,
    .palettes = gTilesetPalettes_PinestampCottage,
    .metatiles = gMetatiles_PinestampCottage,
    .metatileAttributes = gMetatileAttributes_PinestampCottage,
    .callback = NULL,
};

// Inside Villa de Pula and the furniture dealer's: the secret base's blocks, for the furniture, and the villa's own walls
const struct Tileset gTileset_VillaDePula =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_VillaDePula,
    .palettes = gTilesetPalettes_VillaDePula,
    .metatiles = gMetatiles_VillaDePula,
    .metatileAttributes = gMetatileAttributes_VillaDePula,
    .callback = NULL,
};

const struct Tileset gTileset_PinestampAllotments =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PinestampAllotments,
    .palettes = gTilesetPalettes_PinestampAllotments,
    .metatiles = gMetatiles_PinestampAllotments,
    .metatileAttributes = gMetatileAttributes_PinestampAllotments,
    .callback = NULL,
};

// The rice terraces north of them: paddies, clay banks and the aquifer
const struct Tileset gTileset_PinestampTerraces =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PinestampTerraces,
    .palettes = gTilesetPalettes_PinestampTerraces,
    .metatiles = gMetatiles_PinestampTerraces,
    .metatileAttributes = gMetatileAttributes_PinestampTerraces,
    .callback = NULL,
};

const struct Tileset gTileset_PinestampRanch =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PinestampRanch,
    .palettes = gTilesetPalettes_PinestampRanch,
    .metatiles = gMetatiles_PinestampRanch,
    .metatileAttributes = gMetatileAttributes_PinestampRanch,
    .callback = NULL,
};

// Changu Airport, outside and in: Slateport's shipyard and warehouses, the Cold Storage, runway and tarmac, and the
// terminal interior. See dev_scripts/airport_tileset/build.py.
const struct Tileset gTileset_ChanguAirport =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ChanguAirport,
    .palettes = gTilesetPalettes_ChanguAirport,
    .metatiles = gMetatiles_ChanguAirport,
    .metatileAttributes = gMetatileAttributes_ChanguAirport,
    .callback = InitTilesetAnim_ChanguAirport,
};

// Changu Airport's cargo terminal: ribbed steel warehouse walls, belts, racking and freight.
// See dev_scripts/airport_ops_tileset/install.py.
const struct Tileset gTileset_ChanguCargo =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ChanguCargo,
    .palettes = gTilesetPalettes_ChanguCargo,
    .metatiles = gMetatiles_ChanguCargo,
    .metatileAttributes = gMetatileAttributes_ChanguCargo,
    .callback = NULL,
};

// Changu Airport's control tower: the cab, the hall, and the lift between them.
// See dev_scripts/airport_ops_tileset/install.py.
const struct Tileset gTileset_ChanguTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ChanguTower,
    .palettes = gTilesetPalettes_ChanguTower,
    .metatiles = gMetatiles_ChanguTower,
    .metatileAttributes = gMetatileAttributes_ChanguTower,
    .callback = NULL,
};

// The hidden base under Changu Airport's cargo terminal.
// See dev_scripts/airport_ops_tileset/install.py.
const struct Tileset gTileset_ChanguBase =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ChanguBase,
    .palettes = gTilesetPalettes_ChanguBase,
    .metatiles = gMetatiles_ChanguBase,
    .metatileAttributes = gMetatileAttributes_ChanguBase,
    .callback = NULL,
};

// The abandoned house from outside: the ruin, cobbles and weeds. See dev_scripts/abandoned_house_tileset/build.py.
const struct Tileset gTileset_AbandonedHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AbandonedHouse,
    .palettes = gTilesetPalettes_AbandonedHouse,
    .metatiles = gMetatiles_AbandonedHouse,
    .metatileAttributes = gMetatileAttributes_AbandonedHouse,
    .callback = NULL,
};

// The abandoned house's rooms: the wooden house and its basement. See dev_scripts/abandoned_house_tileset/build.py.
const struct Tileset gTileset_AbandonedHouseInside =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AbandonedHouseInside,
    .palettes = gTilesetPalettes_AbandonedHouseInside,
    .metatiles = gMetatiles_AbandonedHouseInside,
    .metatileAttributes = gMetatileAttributes_AbandonedHouseInside,
    .callback = NULL,
};

// The manor's wooden rooms, with their furniture. See dev_scripts/abandoned_house_tileset/manor.py.
const struct Tileset gTileset_AbandonedManor =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_AbandonedManor,
    .palettes = gTilesetPalettes_AbandonedManor,
    .metatiles = gMetatiles_AbandonedManor,
    .metatileAttributes = gMetatileAttributes_AbandonedManor,
    .callback = NULL,
};

const struct Tileset gTileset_ColdStorage =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ColdStorage,
    .palettes = gTilesetPalettes_ColdStorage,
    .metatiles = gMetatiles_ColdStorage,
    .metatileAttributes = gMetatileAttributes_ColdStorage,
    .callback = NULL,
};

const struct Tileset gTileset_InkaGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_InkaGym,
    .palettes = gTilesetPalettes_InkaGym,
    .metatiles = gMetatiles_InkaGym,
    .metatileAttributes = gMetatileAttributes_InkaGym,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonFanClub =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonFanClub,
    .palettes = gTilesetPalettes_PokemonFanClub,
    .metatiles = gMetatiles_PokemonFanClub,
    .metatileAttributes = gMetatileAttributes_PokemonFanClub,
    .callback = NULL,
};

const struct Tileset gTileset_Unused1 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Unused1,
    .palettes = gTilesetPalettes_Unused1,
    .metatiles = gMetatiles_Unused1,
    .metatileAttributes = gMetatileAttributes_Unused1,
    .callback = NULL,
};

const struct Tileset gTileset_MeteorFalls =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MeteorFalls,
    .palettes = gTilesetPalettes_MeteorFalls,
    .metatiles = gMetatiles_MeteorFalls,
    .metatileAttributes = gMetatileAttributes_MeteorFalls,
    .callback = NULL,
};

const struct Tileset gTileset_OceanicMuseum =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_OceanicMuseum,
    .palettes = gTilesetPalettes_OceanicMuseum,
    .metatiles = gMetatiles_OceanicMuseum,
    .metatileAttributes = gMetatileAttributes_OceanicMuseum,
    .callback = NULL,
};

const struct Tileset gTileset_CableClub =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CableClub,
    .palettes = gTilesetPalettes_CableClub,
    .metatiles = gMetatiles_CableClub,
    .metatileAttributes = gMetatileAttributes_CableClub,
    .callback = NULL,
};

const struct Tileset gTileset_SeashoreHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeashoreHouse,
    .palettes = gTilesetPalettes_SeashoreHouse,
    .metatiles = gMetatiles_SeashoreHouse,
    .metatileAttributes = gMetatileAttributes_SeashoreHouse,
    .callback = NULL,
};

const struct Tileset gTileset_PrettyPetalFlowerShop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PrettyPetalFlowerShop,
    .palettes = gTilesetPalettes_PrettyPetalFlowerShop,
    .metatiles = gMetatiles_PrettyPetalFlowerShop,
    .metatileAttributes = gMetatileAttributes_PrettyPetalFlowerShop,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonDayCare =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonDayCare,
    .palettes = gTilesetPalettes_PokemonDayCare,
    .metatiles = gMetatiles_PokemonDayCare,
    .metatileAttributes = gMetatileAttributes_PokemonDayCare,
    .callback = NULL,
};

const struct Tileset gTileset_Facility =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Facility,
    .palettes = gTilesetPalettes_Facility,
    .metatiles = gMetatiles_Facility,
    .metatileAttributes = gMetatileAttributes_Facility,
    .callback = NULL,
};

const struct Tileset gTileset_BikeShop =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BikeShop,
    .palettes = gTilesetPalettes_BikeShop,
    .metatiles = gMetatiles_BikeShop,
    .metatileAttributes = gMetatileAttributes_BikeShop,
    .callback = InitTilesetAnim_BikeShop,
};

const struct Tileset gTileset_RusturfTunnel =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RusturfTunnel,
    .palettes = gTilesetPalettes_RusturfTunnel,
    .metatiles = gMetatiles_RusturfTunnel,
    .metatileAttributes = gMetatileAttributes_RusturfTunnel,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseBrownCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseBrownCave,
    .palettes = gTilesetPalettes_SecretBaseBrownCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseTree =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseTree,
    .palettes = gTilesetPalettes_SecretBaseTree,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseShrub =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseShrub,
    .palettes = gTilesetPalettes_SecretBaseShrub,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseBlueCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseBlueCave,
    .palettes = gTilesetPalettes_SecretBaseBlueCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_SecretBaseYellowCave =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SecretBaseYellowCave,
    .palettes = gTilesetPalettes_SecretBaseYellowCave,
    .metatiles = gMetatiles_SecretBaseSecondary,
    .metatileAttributes = gMetatileAttributes_SecretBaseSecondary,
    .callback = NULL,
};

const struct Tileset gTileset_InsideOfTruck =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_InsideOfTruck,
    .palettes = gTilesetPalettes_InsideOfTruck,
    .metatiles = gMetatiles_InsideOfTruck,
    .metatileAttributes = gMetatileAttributes_InsideOfTruck,
    .callback = NULL,
};

const struct Tileset gTileset_Unused2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Unused2,
    .palettes = gTilesetPalettes_Unused2,
    .metatiles = gMetatiles_Unused2,
    .metatileAttributes = gMetatileAttributes_Unused2,
    .callback = NULL,
};

const struct Tileset gTileset_Contest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Contest,
    .palettes = gTilesetPalettes_Contest,
    .metatiles = gMetatiles_Contest,
    .metatileAttributes = gMetatileAttributes_Contest,
    .callback = NULL,
};

const struct Tileset gTileset_LilycoveMuseum =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LilycoveMuseum,
    .palettes = gTilesetPalettes_LilycoveMuseum,
    .metatiles = gMetatiles_LilycoveMuseum,
    .metatileAttributes = gMetatileAttributes_LilycoveMuseum,
    .callback = NULL,
};

const struct Tileset gTileset_BrendansMaysHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BrendansMaysHouse,
    .palettes = gTilesetPalettes_BrendansMaysHouse,
    .metatiles = gMetatiles_BrendansMaysHouse,
    .metatileAttributes = gMetatileAttributes_BrendansMaysHouse,
    .callback = NULL,
};

const struct Tileset gTileset_Lab =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lab,
    .palettes = gTilesetPalettes_Lab,
    .metatiles = gMetatiles_Lab,
    .metatileAttributes = gMetatileAttributes_Lab,
    .callback = NULL,
};

// Orchid Holon: gTileset_Lab's tiles and palettes with its own metatiles (+ an encounter copy of the
// lab floor). Only Holon Research Tower 2F uses it; gTileset_Lab stays untouched.
const struct Tileset gTileset_HolonLab =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lab,
    .palettes = gTilesetPalettes_Lab,
    .metatiles = gMetatiles_HolonLab,
    .metatileAttributes = gMetatileAttributes_HolonLab,
    .callback = NULL,
};

// Ube City's Silph Co. office: gTileset_Lab's tiles and palettes again, with its furniture standing on the office's floor. dev_scripts/tiksi/ube.py
const struct Tileset gTileset_SilphCoTiksi =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lab,
    .palettes = gTilesetPalettes_Lab,
    .metatiles = gMetatiles_SilphCoTiksi,
    .metatileAttributes = gMetatileAttributes_SilphCoTiksi,
    .callback = NULL,
};

// Gavani Path's three puzzle rooms: gTileset_Cave's pale rock, with red and blue crystal walls. Written by dev_scripts/tiksi/gavani.py
const struct Tileset gTileset_GavaniPath =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GavaniPath,
    .palettes = gTilesetPalettes_GavaniPath,
    .metatiles = gMetatiles_GavaniPath,
    .metatileAttributes = gMetatileAttributes_GavaniPath,
    .callback = NULL,
};

// Inside Mt. Drake: gTileset_Cave's brown rock in purple, with Holon's pillars and stones, and handholds. Written by dev_scripts/tiksi/drake.py
const struct Tileset gTileset_MtDrake =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MtDrake,
    .palettes = gTilesetPalettes_MtDrake,
    .metatiles = gMetatiles_MtDrake,
    .metatileAttributes = gMetatileAttributes_MtDrake,
    .callback = NULL,
};

// Ferrum Shrine's three puzzle rooms: gTileset_Cave's dark rock, with chasms and lodestone. Written by dev_scripts/tiksi/ferrum.py
const struct Tileset gTileset_FerrumShrine =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FerrumShrine,
    .palettes = gTilesetPalettes_FerrumShrine,
    .metatiles = gMetatiles_FerrumShrine,
    .metatileAttributes = gMetatileAttributes_FerrumShrine,
    .callback = NULL,
};

// Route 403: gTileset_Tiksi's own pieces under the same numbers, then deep sand and buried ruins. Written by dev_scripts/tiksi/desert.py
const struct Tileset gTileset_TiksiDesert =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TiksiDesert,
    .palettes = gTilesetPalettes_TiksiDesert,
    .metatiles = gMetatiles_TiksiDesert,
    .metatileAttributes = gMetatileAttributes_TiksiDesert,
    .callback = NULL,
};

// Routes 406 and 408 (Tiksi), which touch Tanglyn Town: the same numbers below 0x2C0, then the town's pieces that can be seen from them, cracked earth and an old wall.
const struct Tileset gTileset_TiksiNorth =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TiksiNorth,
    .palettes = gTilesetPalettes_TiksiNorth,
    .metatiles = gMetatiles_TiksiNorth,
    .metatileAttributes = gMetatileAttributes_TiksiNorth,
    .callback = NULL,
};

// Regolis Shrine's three puzzle rooms: gTileset_Cave's brown rock, with sandfalls, cracks and dunes. Written by dev_scripts/tiksi/regolis.py
const struct Tileset gTileset_RegolisShrine =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RegolisShrine,
    .palettes = gTilesetPalettes_RegolisShrine,
    .metatiles = gMetatiles_RegolisShrine,
    .metatileAttributes = gMetatileAttributes_RegolisShrine,
    .callback = NULL,
};

// Tanglyn Town's Mural Hall: some of gTileset_LilycoveMuseum, and six slabs of painted rock. Written by dev_scripts/tiksi/murals.py
const struct Tileset gTileset_MuralHall =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MuralHall,
    .palettes = gTilesetPalettes_MuralHall,
    .metatiles = gMetatiles_MuralHall,
    .metatileAttributes = gMetatileAttributes_MuralHall,
    .callback = NULL,
};

// Drake Base Camp and Mt. Drake's North Face: gTileset_Tiksi's numbers below 0x2C0, then the camp's buildings and tents. Written by dev_scripts/tiksi/camp.py
const struct Tileset gTileset_DrakeCamp =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DrakeCamp,
    .palettes = gTilesetPalettes_DrakeCamp,
    .metatiles = gMetatiles_DrakeCamp,
    .metatileAttributes = gMetatileAttributes_DrakeCamp,
    .callback = NULL,
};

// Route 409 and Frigo Cave's outside: gTileset_Tiksi's numbers below 0x2C0, then Kantu Peak's snow, pack ice and the lodge. Written by dev_scripts/tiksi/snow.py
const struct Tileset gTileset_TiksiSnow =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TiksiSnow,
    .palettes = gTilesetPalettes_TiksiSnow,
    .metatiles = gMetatiles_TiksiSnow,
    .metatileAttributes = gMetatileAttributes_TiksiSnow,
    .callback = NULL,
};

// Frigo Cave: gTileset_Cave's blue ice, with thin ice, icicles and a natural mouth. Written by dev_scripts/tiksi/frigo.py
const struct Tileset gTileset_FrigoCave =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FrigoCave,
    .palettes = gTilesetPalettes_FrigoCave,
    .metatiles = gMetatiles_FrigoCave,
    .metatileAttributes = gMetatileAttributes_FrigoCave,
    .callback = NULL,
};

// The Tiksi Temple on Mt. Drake's summit: broken stone above a sea of cloud. Written by dev_scripts/tiksi/temple.py
const struct Tileset gTileset_TiksiTemple =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TiksiTemple,
    .palettes = gTilesetPalettes_TiksiTemple,
    .metatiles = gMetatiles_TiksiTemple,
    .metatileAttributes = gMetatileAttributes_TiksiTemple,
    .callback = NULL,
};

// Inside Tanoby Delta: the cave's pale rock in the delta's sandstone. Written by dev_scripts/tiksi/chamber.py
const struct Tileset gTileset_TanobyChamber =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TanobyChamber,
    .palettes = gTilesetPalettes_TanobyChamber,
    .metatiles = gMetatiles_TanobyChamber,
    .metatileAttributes = gMetatileAttributes_TanobyChamber,
    .callback = NULL,
};

// The vents under Mt. Drake: the cave's rock turned red, with lava and steam vents. Written by dev_scripts/tiksi/vents.py
const struct Tileset gTileset_DrakeVents =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DrakeVents,
    .palettes = gTilesetPalettes_DrakeVents,
    .metatiles = gMetatiles_DrakeVents,
    .metatileAttributes = gMetatileAttributes_DrakeVents,
    .callback = InitTilesetAnim_Cave,
};

const struct Tileset gTileset_Underwater =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Underwater,
    .palettes = gTilesetPalettes_Underwater,
    .metatiles = gMetatiles_Underwater,
    .metatileAttributes = gMetatileAttributes_Underwater,
    .callback = InitTilesetAnim_Underwater,
};

const struct Tileset gTileset_PetalburgGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PetalburgGym,
    .palettes = gTilesetPalettes_PetalburgGym,
    .metatiles = gMetatiles_PetalburgGym,
    .metatileAttributes = gMetatileAttributes_PetalburgGym,
    .callback = NULL,
};

const struct Tileset gTileset_SootopolisGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SootopolisGym,
    .palettes = gTilesetPalettes_SootopolisGym,
    .metatiles = gMetatiles_SootopolisGym,
    .metatileAttributes = gMetatileAttributes_SootopolisGym,
    .callback = InitTilesetAnim_SootopolisGym,
};

const struct Tileset gTileset_GenericBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GenericBuilding,
    .palettes = gTilesetPalettes_GenericBuilding,
    .metatiles = gMetatiles_GenericBuilding,
    .metatileAttributes = gMetatileAttributes_GenericBuilding,
    .callback = NULL,
};

// The casino in Juran City: the floor, and the rigged machines
const struct Tileset gTileset_JuranCasino =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_JuranCasino,
    .palettes = gTilesetPalettes_JuranCasino,
    .metatiles = gMetatiles_JuranCasino,
    .metatileAttributes = gMetatileAttributes_JuranCasino,
    .callback = NULL,
};

// Behind them: the stores, the counting room and the office
const struct Tileset gTileset_JuranCasinoBack =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_JuranCasinoBack,
    .palettes = gTilesetPalettes_JuranCasinoBack,
    .metatiles = gMetatiles_JuranCasinoBack,
    .metatileAttributes = gMetatileAttributes_JuranCasinoBack,
    .callback = NULL,
};

const struct Tileset gTileset_MauvilleGameCorner =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MauvilleGameCorner,
    .palettes = gTilesetPalettes_MauvilleGameCorner,
    .metatiles = gMetatiles_MauvilleGameCorner,
    .metatileAttributes = gMetatileAttributes_MauvilleGameCorner,
    .callback = NULL,
};

const struct Tileset gTileset_RustboroGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RustboroGym,
    .palettes = gTilesetPalettes_RustboroGym,
    .metatiles = gMetatiles_RustboroGym,
    .metatileAttributes = gMetatileAttributes_RustboroGym,
    .callback = NULL,
};

const struct Tileset gTileset_DewfordGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DewfordGym,
    .palettes = gTilesetPalettes_DewfordGym,
    .metatiles = gMetatiles_DewfordGym,
    .metatileAttributes = gMetatileAttributes_DewfordGym,
    .callback = NULL,
};

const struct Tileset gTileset_MauvilleGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MauvilleGym,
    .palettes = gTilesetPalettes_MauvilleGym,
    .metatiles = gMetatiles_MauvilleGym,
    .metatileAttributes = gMetatileAttributes_MauvilleGym,
    .callback = InitTilesetAnim_MauvilleGym,
};

const struct Tileset gTileset_LavaridgeGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LavaridgeGym,
    .palettes = gTilesetPalettes_LavaridgeGym,
    .metatiles = gMetatiles_LavaridgeGym,
    .metatileAttributes = gMetatileAttributes_LavaridgeGym,
    .callback = NULL,
};

const struct Tileset gTileset_TrickHousePuzzle =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TrickHousePuzzle,
    .palettes = gTilesetPalettes_TrickHousePuzzle,
    .metatiles = gMetatiles_TrickHousePuzzle,
    .metatileAttributes = gMetatileAttributes_TrickHousePuzzle,
    .callback = NULL,
};

const struct Tileset gTileset_FortreeGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FortreeGym,
    .palettes = gTilesetPalettes_FortreeGym,
    .metatiles = gMetatiles_FortreeGym,
    .metatileAttributes = gMetatileAttributes_FortreeGym,
    .callback = NULL,
};

const struct Tileset gTileset_MossdeepGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MossdeepGym,
    .palettes = gTilesetPalettes_MossdeepGym,
    .metatiles = gMetatiles_MossdeepGym,
    .metatileAttributes = gMetatileAttributes_MossdeepGym,
    .callback = NULL,
};

const struct Tileset gTileset_InsideShip =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_InsideShip,
    .palettes = gTilesetPalettes_InsideShip,
    .metatiles = gMetatiles_InsideShip,
    .metatileAttributes = gMetatileAttributes_InsideShip,
    .callback = NULL,
};

const struct Tileset gTileset_EliteFour =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EliteFour,
    .palettes = gTilesetPalettes_EliteFour,
    .metatiles = gMetatiles_EliteFour,
    .metatileAttributes = gMetatileAttributes_EliteFour,
    .callback = InitTilesetAnim_EliteFour,
};

const struct Tileset gTileset_BattleFrontier =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFrontier,
    .palettes = gTilesetPalettes_BattleFrontier,
    .metatiles = gMetatiles_BattleFrontier,
    .metatileAttributes = gMetatileAttributes_BattleFrontier,
    .callback = NULL,
};

const struct Tileset gTileset_BattlePalace =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattlePalace,
    .palettes = gTilesetPalettes_BattlePalace,
    .metatiles = gMetatiles_BattlePalace,
    .metatileAttributes = gMetatileAttributes_BattlePalace,
    .callback = NULL,
};

const struct Tileset gTileset_BattleDome =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleDome,
    .palettes = gTilesetPalettes_BattleDome,
    .metatiles = gMetatiles_BattleDome,
    .metatileAttributes = gMetatileAttributes_BattleDome,
    .callback = InitTilesetAnim_BattleDome,
};

const struct Tileset gTileset_BattleFactory =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFactory,
    .palettes = gTilesetPalettes_BattleFactory,
    .metatiles = gMetatiles_BattleFactory,
    .metatileAttributes = gMetatileAttributes_BattleFactory,
    .callback = NULL,
};

const struct Tileset gTileset_BattlePike =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattlePike,
    .palettes = gTilesetPalettes_BattlePike,
    .metatiles = gMetatiles_BattlePike,
    .metatileAttributes = gMetatileAttributes_BattlePike,
    .callback = NULL,
};

const struct Tileset gTileset_BattleArena =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleArena,
    .palettes = gTilesetPalettes_BattleArena,
    .metatiles = gMetatiles_BattleArena,
    .metatileAttributes = gMetatileAttributes_BattleArena,
    .callback = NULL,
};

const struct Tileset gTileset_BattlePyramid =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattlePyramid,
    .palettes = gTilesetPalettes_BattlePyramid,
    .metatiles = gMetatiles_BattlePyramid,
    .metatileAttributes = gMetatileAttributes_BattlePyramid,
    .callback = InitTilesetAnim_BattlePyramid,
};

const struct Tileset gTileset_MirageTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MirageTower,
    .palettes = gTilesetPalettes_MirageTower,
    .metatiles = gMetatiles_MirageTower,
    .metatileAttributes = gMetatileAttributes_MirageTower,
    .callback = NULL,
};

const struct Tileset gTileset_MossdeepGameCorner =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MossdeepGameCorner,
    .palettes = gTilesetPalettes_MossdeepGameCorner,
    .metatiles = gMetatiles_MossdeepGameCorner,
    .metatileAttributes = gMetatileAttributes_MossdeepGameCorner,
    .callback = NULL,
};

const struct Tileset gTileset_IslandHarbor =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IslandHarbor,
    .palettes = gTilesetPalettes_IslandHarbor,
    .metatiles = gMetatiles_IslandHarbor,
    .metatileAttributes = gMetatileAttributes_IslandHarbor,
    .callback = NULL,
};

const struct Tileset gTileset_TrainerHill =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TrainerHill,
    .palettes = gTilesetPalettes_TrainerHill,
    .metatiles = gMetatiles_TrainerHill,
    .metatileAttributes = gMetatileAttributes_TrainerHill,
    .callback = NULL,
};

const struct Tileset gTileset_NavelRock =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_NavelRock,
    .palettes = gTilesetPalettes_NavelRock,
    .metatiles = gMetatiles_NavelRock,
    .metatileAttributes = gMetatileAttributes_NavelRock,
    .callback = NULL,
};

const struct Tileset gTileset_BattleFrontierRankingHall =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleFrontierRankingHall,
    .palettes = gTilesetPalettes_BattleFrontierRankingHall,
    .metatiles = gMetatiles_BattleFrontierRankingHall,
    .metatileAttributes = gMetatileAttributes_BattleFrontierRankingHall,
    .callback = NULL,
};

const struct Tileset gTileset_BattleTent =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleTent,
    .palettes = gTilesetPalettes_BattleTent,
    .metatiles = gMetatiles_BattleTent,
    .metatileAttributes = gMetatileAttributes_BattleTent,
    .callback = NULL,
};

const struct Tileset gTileset_MysteryEventsHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MysteryEventsHouse,
    .palettes = gTilesetPalettes_MysteryEventsHouse,
    .metatiles = gMetatiles_MysteryEventsHouse,
    .metatileAttributes = gMetatileAttributes_MysteryEventsHouse,
    .callback = NULL,
};

const struct Tileset gTileset_UnionRoom =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UnionRoom,
    .palettes = gTilesetPalettes_UnionRoom,
    .metatiles = gMetatiles_UnionRoom,
    .metatileAttributes = gMetatileAttributes_UnionRoom,
    .callback = NULL,
};

#else

// FRLG tilesets
const struct Tileset gTileset_BuildingFrlg =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_Building_Frlg,
    .palettes = gTilesetPalettes_Building_Frlg,
    .metatiles = gMetatiles_Building_Frlg,
    .metatileAttributes = gMetatileAttributes_Building_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_General_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_General_Frlg,
    .palettes = gTilesetPalettes_General_Frlg,
    .metatiles = gMetatiles_General_Frlg,
    .metatileAttributes = gMetatileAttributes_General_Frlg,
    .callback = InitTilesetAnim_General_Frlg,
};

const struct Tileset gTileset_PalletTown =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PalletTown,
    .palettes = gTilesetPalettes_PalletTown,
    .metatiles = gMetatiles_PalletTown,
    .metatileAttributes = gMetatileAttributes_PalletTown,
    .callback = NULL,
};

const struct Tileset gTileset_ViridianCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ViridianCity,
    .palettes = gTilesetPalettes_ViridianCity,
    .metatiles = gMetatiles_ViridianCity,
    .metatileAttributes = gMetatileAttributes_ViridianCity,
    .callback = NULL,
};

const struct Tileset gTileset_PewterCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PewterCity,
    .palettes = gTilesetPalettes_PewterCity,
    .metatiles = gMetatiles_PewterCity,
    .metatileAttributes = gMetatileAttributes_PewterCity,
    .callback = NULL,
};

const struct Tileset gTileset_CeruleanCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeruleanCity,
    .palettes = gTilesetPalettes_CeruleanCity,
    .metatiles = gMetatiles_CeruleanCity,
    .metatileAttributes = gMetatileAttributes_CeruleanCity,
    .callback = NULL,
};

const struct Tileset gTileset_LavenderTown =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_LavenderTown,
    .palettes = gTilesetPalettes_LavenderTown,
    .metatiles = gMetatiles_LavenderTown,
    .metatileAttributes = gMetatileAttributes_LavenderTown,
    .callback = NULL,
};

const struct Tileset gTileset_VermilionCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_VermilionCity,
    .palettes = gTilesetPalettes_VermilionCity,
    .metatiles = gMetatiles_VermilionCity,
    .metatileAttributes = gMetatileAttributes_VermilionCity,
    .callback = NULL,
};

const struct Tileset gTileset_CeladonCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeladonCity,
    .palettes = gTilesetPalettes_CeladonCity,
    .metatiles = gMetatiles_CeladonCity,
    .metatileAttributes = gMetatileAttributes_CeladonCity,
    .callback = InitTilesetAnim_CeladonCity,
};

const struct Tileset gTileset_FuchsiaCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FuchsiaCity,
    .palettes = gTilesetPalettes_FuchsiaCity,
    .metatiles = gMetatiles_FuchsiaCity,
    .metatileAttributes = gMetatileAttributes_FuchsiaCity,
    .callback = NULL,
};

const struct Tileset gTileset_CinnabarIsland =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CinnabarIsland,
    .palettes = gTilesetPalettes_CinnabarIsland,
    .metatiles = gMetatiles_CinnabarIsland,
    .metatileAttributes = gMetatileAttributes_CinnabarIsland,
    .callback = NULL,
};

const struct Tileset gTileset_IndigoPlateau =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IndigoPlateau,
    .palettes = gTilesetPalettes_IndigoPlateau,
    .metatiles = gMetatiles_IndigoPlateau,
    .metatileAttributes = gMetatileAttributes_IndigoPlateau,
    .callback = NULL,
};

const struct Tileset gTileset_SaffronCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SaffronCity,
    .palettes = gTilesetPalettes_SaffronCity,
    .metatiles = gMetatiles_SaffronCity,
    .metatileAttributes = gMetatileAttributes_SaffronCity,
    .callback = NULL,
};

const struct Tileset gTileset_Mart =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Mart,
    .palettes = gTilesetPalettes_Mart,
    .metatiles = gMetatiles_Mart,
    .metatileAttributes = gMetatileAttributes_Mart,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonCenterFrlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonCenter_Frlg,
    .palettes = gTilesetPalettes_PokemonCenter_Frlg,
    .metatiles = gMetatiles_PokemonCenter_Frlg,
    .metatileAttributes = gMetatileAttributes_PokemonCenter_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_Cave_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Cave_Frlg,
    .palettes = gTilesetPalettes_Cave_Frlg,
    .metatiles = gMetatiles_Cave_Frlg,
    .metatileAttributes = gMetatileAttributes_Cave_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_Museum =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Museum,
    .palettes = gTilesetPalettes_Museum,
    .metatiles = gMetatiles_Museum,
    .metatileAttributes = gMetatileAttributes_Museum,
    .callback = NULL,
};

const struct Tileset gTileset_CableClub_Frlg =
{
    .isCompressed = FALSE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CableClub_Frlg,
    .palettes = gTilesetPalettes_CableClub_Frlg,
    .metatiles = gMetatiles_CableClub_Frlg,
    .metatileAttributes = gMetatileAttributes_CableClub_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_BikeShop_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BikeShop_Frlg,
    .palettes = gTilesetPalettes_BikeShop_Frlg,
    .metatiles = gMetatiles_BikeShop_Frlg,
    .metatileAttributes = gMetatileAttributes_BikeShop_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_GenericBuilding1 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GenericBuilding1,
    .palettes = gTilesetPalettes_GenericBuilding1,
    .metatiles = gMetatiles_GenericBuilding1,
    .metatileAttributes = gMetatileAttributes_GenericBuilding1,
    .callback = NULL,
};

const struct Tileset gTileset_Lab_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Lab_Frlg,
    .palettes = gTilesetPalettes_Lab_Frlg,
    .metatiles = gMetatiles_Lab_Frlg,
    .metatileAttributes = gMetatileAttributes_Lab_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_FuchsiaGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FuchsiaGym,
    .palettes = gTilesetPalettes_FuchsiaGym,
    .metatiles = gMetatiles_FuchsiaGym,
    .metatileAttributes = gMetatileAttributes_FuchsiaGym,
    .callback = NULL,
};

const struct Tileset gTileset_ViridianGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ViridianGym,
    .palettes = gTilesetPalettes_ViridianGym,
    .metatiles = gMetatiles_ViridianGym,
    .metatileAttributes = gMetatileAttributes_ViridianGym,
    .callback = NULL,
};

const struct Tileset gTileset_HoennBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HoennBuilding,
    .palettes = gTilesetPalettes_HoennBuilding,
    .metatiles = gMetatiles_HoennBuilding,
    .metatileAttributes = gMetatileAttributes_HoennBuilding,
    .callback = NULL,
};

const struct Tileset gTileset_GameCorner =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GameCorner,
    .palettes = gTilesetPalettes_GameCorner,
    .metatiles = gMetatiles_GameCorner,
    .metatileAttributes = gMetatileAttributes_GameCorner,
    .callback = NULL,
};

const struct Tileset gTileset_PewterGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PewterGym,
    .palettes = gTilesetPalettes_PewterGym,
    .metatiles = gMetatiles_PewterGym,
    .metatileAttributes = gMetatileAttributes_PewterGym,
    .callback = NULL,
};

const struct Tileset gTileset_CeruleanGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeruleanGym,
    .palettes = gTilesetPalettes_CeruleanGym,
    .metatiles = gMetatiles_CeruleanGym,
    .metatileAttributes = gMetatileAttributes_CeruleanGym,
    .callback = NULL,
};

const struct Tileset gTileset_VermilionGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_VermilionGym,
    .palettes = gTilesetPalettes_VermilionGym,
    .metatiles = gMetatiles_VermilionGym,
    .metatileAttributes = gMetatileAttributes_VermilionGym,
    .callback = InitTilesetAnim_VermilionGym,
};

const struct Tileset gTileset_CeladonGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeladonGym,
    .palettes = gTilesetPalettes_CeladonGym,
    .metatiles = gMetatiles_CeladonGym,
    .metatileAttributes = gMetatileAttributes_CeladonGym,
    .callback = InitTilesetAnim_CeladonGym,
};

const struct Tileset gTileset_SaffronGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SaffronGym,
    .palettes = gTilesetPalettes_SaffronGym,
    .metatiles = gMetatiles_SaffronGym,
    .metatileAttributes = gMetatileAttributes_SaffronGym,
    .callback = NULL,
};

const struct Tileset gTileset_CinnabarGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CinnabarGym,
    .palettes = gTilesetPalettes_CinnabarGym,
    .metatiles = gMetatiles_CinnabarGym,
    .metatileAttributes = gMetatileAttributes_CinnabarGym,
    .callback = NULL,
};

const struct Tileset gTileset_SSAnne =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SSAnne,
    .palettes = gTilesetPalettes_SSAnne,
    .metatiles = gMetatiles_SSAnne,
    .metatileAttributes = gMetatileAttributes_SSAnne,
    .callback = NULL,
};

const struct Tileset gTileset_ViridianForest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ViridianForest,
    .palettes = gTilesetPalettes_ViridianForest,
    .metatiles = gMetatiles_ViridianForest,
    .metatileAttributes = gMetatileAttributes_ViridianForest,
    .callback = NULL,
};

const struct Tileset gTileset_UnusedGatehouse1 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UnusedGatehouse1,
    .palettes = gTilesetPalettes_UnusedGatehouse1,
    .metatiles = gMetatiles_UnusedGatehouse1,
    .metatileAttributes = gMetatileAttributes_UnusedGatehouse1,
    .callback = NULL,
};

const struct Tileset gTileset_RockTunnel =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RockTunnel,
    .palettes = gTilesetPalettes_RockTunnel,
    .metatiles = gMetatiles_RockTunnel,
    .metatileAttributes = gMetatileAttributes_RockTunnel,
    .callback = NULL,
};

const struct Tileset gTileset_DiglettsCave =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DiglettsCave,
    .palettes = gTilesetPalettes_DiglettsCave,
    .metatiles = gMetatiles_DiglettsCave,
    .metatileAttributes = gMetatileAttributes_DiglettsCave,
    .callback = NULL,
};

const struct Tileset gTileset_SeafoamIslands =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeafoamIslands,
    .palettes = gTilesetPalettes_SeafoamIslands,
    .metatiles = gMetatiles_SeafoamIslands,
    .metatileAttributes = gMetatileAttributes_SeafoamIslands,
    .callback = NULL,
};

const struct Tileset gTileset_UnusedGatehouse2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UnusedGatehouse2,
    .palettes = gTilesetPalettes_UnusedGatehouse2,
    .metatiles = gMetatiles_UnusedGatehouse2,
    .metatileAttributes = gMetatileAttributes_UnusedGatehouse2,
    .callback = NULL,
};

const struct Tileset gTileset_CeruleanCave =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_CeruleanCave,
    .palettes = gTilesetPalettes_CeruleanCave,
    .metatiles = gMetatiles_CeruleanCave,
    .metatileAttributes = gMetatileAttributes_CeruleanCave,
    .callback = NULL,
};

const struct Tileset gTileset_DepartmentStore =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DepartmentStore,
    .palettes = gTilesetPalettes_DepartmentStore,
    .metatiles = gMetatiles_DepartmentStore,
    .metatileAttributes = gMetatileAttributes_DepartmentStore,
    .callback = NULL,
};

const struct Tileset gTileset_GenericBuilding2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_GenericBuilding2,
    .palettes = gTilesetPalettes_GenericBuilding2,
    .metatiles = gMetatiles_GenericBuilding2,
    .metatileAttributes = gMetatileAttributes_GenericBuilding2,
    .callback = NULL,
};

const struct Tileset gTileset_PowerPlant =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PowerPlant,
    .palettes = gTilesetPalettes_PowerPlant,
    .metatiles = gMetatiles_PowerPlant,
    .metatileAttributes = gMetatileAttributes_PowerPlant,
    .callback = NULL,
};

const struct Tileset gTileset_SeaCottage =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeaCottage,
    .palettes = gTilesetPalettes_SeaCottage,
    .metatiles = gMetatiles_SeaCottage,
    .metatileAttributes = gMetatileAttributes_SeaCottage,
    .callback = NULL,
};

const struct Tileset gTileset_SilphCo =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Condominiums,
    .palettes = gTilesetPalettes_Condominiums,
    .metatiles = gMetatiles_SilphCo,
    .metatileAttributes = gMetatileAttributes_SilphCo,
    .callback = InitTilesetAnim_SilphCo,
};

const struct Tileset gTileset_UndergroundPath =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_UndergroundPath,
    .palettes = gTilesetPalettes_UndergroundPath,
    .metatiles = gMetatiles_UndergroundPath,
    .metatileAttributes = gMetatileAttributes_UndergroundPath,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonTower,
    .palettes = gTilesetPalettes_PokemonTower,
    .metatiles = gMetatiles_PokemonTower,
    .metatileAttributes = gMetatileAttributes_PokemonTower,
    .callback = NULL,
};

const struct Tileset gTileset_SafariZoneBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SafariZoneBuilding,
    .palettes = gTilesetPalettes_SafariZoneBuilding,
    .metatiles = gMetatiles_SafariZoneBuilding,
    .metatileAttributes = gMetatileAttributes_SafariZoneBuilding,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonMansion =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonMansion,
    .palettes = gTilesetPalettes_PokemonMansion,
    .metatiles = gMetatiles_PokemonMansion,
    .metatileAttributes = gMetatileAttributes_PokemonMansion,
    .callback = NULL,
};

const struct Tileset gTileset_RestaurantHotel =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_RestaurantHotel,
    .palettes = gTilesetPalettes_RestaurantHotel,
    .metatiles = gMetatiles_RestaurantHotel,
    .metatileAttributes = gMetatileAttributes_RestaurantHotel,
    .callback = NULL,
};

const struct Tileset gTileset_School =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_School,
    .palettes = gTilesetPalettes_School,
    .metatiles = gMetatiles_School,
    .metatileAttributes = gMetatileAttributes_School,
    .callback = NULL,
};

const struct Tileset gTileset_FanClubDaycare =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_FanClubDaycare,
    .palettes = gTilesetPalettes_FanClubDaycare,
    .metatiles = gMetatiles_FanClubDaycare,
    .metatileAttributes = gMetatileAttributes_FanClubDaycare,
    .callback = NULL,
};

const struct Tileset gTileset_Condominiums =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Condominiums,
    .palettes = gTilesetPalettes_Condominiums,
    .metatiles = gMetatiles_Condominiums,
    .metatileAttributes = gMetatileAttributes_Condominiums,
    .callback = NULL,
};

const struct Tileset gTileset_BurgledHouse =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BurgledHouse,
    .palettes = gTilesetPalettes_BurgledHouse,
    .metatiles = gMetatiles_BurgledHouse,
    .metatileAttributes = gMetatileAttributes_BurgledHouse,
    .callback = NULL,
};

const struct Tileset gTileset_MtEmber =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MtEmber,
    .palettes = gTilesetPalettes_MtEmber,
    .metatiles = gMetatiles_MtEmber,
    .metatileAttributes = gMetatileAttributes_MtEmber,
    .callback = InitTilesetAnim_MtEmber,
};

const struct Tileset gTileset_BerryForest =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BerryForest,
    .palettes = gTilesetPalettes_BerryForest,
    .metatiles = gMetatiles_BerryForest,
    .metatileAttributes = gMetatileAttributes_BerryForest,
    .callback = NULL,
};

const struct Tileset gTileset_NavelRock_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_NavelRock_Frlg,
    .palettes = gTilesetPalettes_NavelRock_Frlg,
    .metatiles = gMetatiles_NavelRock_Frlg,
    .metatileAttributes = gMetatileAttributes_NavelRock_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_TanobyRuins =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TanobyRuins,
    .palettes = gTilesetPalettes_TanobyRuins,
    .metatiles = gMetatiles_TanobyRuins,
    .metatileAttributes = gMetatileAttributes_TanobyRuins,
    .callback = NULL,
};

const struct Tileset gTileset_SeviiIslands123 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiIslands123,
    .palettes = gTilesetPalettes_SeviiIslands123,
    .metatiles = gMetatiles_SeviiIslands123,
    .metatileAttributes = gMetatileAttributes_SeviiIslands123,
    .callback = NULL,
};

const struct Tileset gTileset_SeviiIslands45 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiIslands45,
    .palettes = gTilesetPalettes_SeviiIslands45,
    .metatiles = gMetatiles_SeviiIslands45,
    .metatileAttributes = gMetatileAttributes_SeviiIslands45,
    .callback = NULL,
};

const struct Tileset gTileset_SeviiIslands67 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiIslands67,
    .palettes = gTilesetPalettes_SeviiIslands67,
    .metatiles = gMetatiles_SeviiIslands67,
    .metatileAttributes = gMetatileAttributes_SeviiIslands67,
    .callback = NULL,
};

const struct Tileset gTileset_TrainerTower =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TrainerTower,
    .palettes = gTilesetPalettes_TrainerTower,
    .metatiles = gMetatiles_TrainerTower,
    .metatileAttributes = gMetatileAttributes_TrainerTower,
    .callback = NULL,
};

const struct Tileset gTileset_IslandHarbor_Frlg =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IslandHarbor_Frlg,
    .palettes = gTilesetPalettes_IslandHarbor_Frlg,
    .metatiles = gMetatiles_IslandHarbor_Frlg,
    .metatileAttributes = gMetatileAttributes_IslandHarbor_Frlg,
    .callback = NULL,
};

const struct Tileset gTileset_PokemonLeague =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PokemonLeague,
    .palettes = gTilesetPalettes_PokemonLeague,
    .metatiles = gMetatiles_PokemonLeague,
    .metatileAttributes = gMetatileAttributes_PokemonLeague,
    .callback = NULL,
};

const struct Tileset gTileset_HallOfFame =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HallOfFame,
    .palettes = gTilesetPalettes_HallOfFame,
    .metatiles = gMetatiles_HallOfFame,
    .metatileAttributes = gMetatileAttributes_HallOfFame,
    .callback = NULL,
};

#endif // IS_FRLG

const struct Tileset gTileset_OrchidCentre =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_OrchidCentre,
    .palettes = gTilesetPalettes_OrchidCentre,
    .metatiles = gMetatiles_OrchidCentre,
    .metatileAttributes = gMetatileAttributes_OrchidCentre,
    .callback = NULL,
};

// Wavebreak Voyages: Changu City Battle Cafe (copy of OrchidCentre, deep-red walls + charcoal floor)
const struct Tileset gTileset_ChanguCafe =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ChanguCafe,
    .palettes = gTilesetPalettes_ChanguCafe,
    .metatiles = gMetatiles_ChanguCafe,
    .metatileAttributes = gMetatileAttributes_ChanguCafe,
    .callback = NULL,
};

const struct Tileset gTileset_OrchidMart =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_OrchidMart,
    .palettes = gTilesetPalettes_OrchidMart,
    .metatiles = gMetatiles_OrchidMart,
    .metatileAttributes = gMetatileAttributes_OrchidMart,
    .callback = NULL,
};

// Sevii Islands begin
// Sevii Islands (Wavebreak Voyages): Sevii-only copy of gTileset_Rustboro (same metatile ids, city-only
// metatiles blanked) plus cottages, market stall, Onix tails, Memorial Pillar, Dotted Hole, Rocket
// Warehouse and arrow-warp duplicates (dev_scripts/voyages/sevii). Keeps Rustboro's animations.
const struct Tileset gTileset_SeviiIslands =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiIslands,
    .palettes = gTilesetPalettes_SeviiIslands,
    .metatiles = gMetatiles_SeviiIslands,
    .metatileAttributes = gMetatileAttributes_SeviiIslands,
    .callback = InitTilesetAnim_Rustboro,
};
// Sevii Islands end

// Gateway interiors (dev_scripts/gateways/tileset.py)
const struct Tileset gTileset_Gateway =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Gateway,
    .palettes = gTilesetPalettes_Gateway,
    .metatiles = gMetatiles_Gateway,
    .metatileAttributes = gMetatileAttributes_Gateway,
    .callback = InitTilesetAnim_Gateway,
};

// Snowy pieces for a gTileset_General map: General_Snow's terrain, SnowRoute's deep snow, and drifts over bare rock and grass,
// so Kantu Peak joins Kantu Falls without a warp and turns to snow part way up; see dev_scripts/kantu_falls/peak_tileset.py.
const struct Tileset gTileset_KantuPeak =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_KantuPeak,
    .palettes = gTilesetPalettes_KantuPeak,
    .metatiles = gMetatiles_KantuPeak,
    .metatileAttributes = gMetatileAttributes_KantuPeak,
    .callback = NULL,
};

const struct Tileset gTileset_SenokoGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SenokoGym,
    .palettes = gTilesetPalettes_SenokoGym,
    .metatiles = gMetatiles_SenokoGym,
    .metatileAttributes = gMetatileAttributes_SenokoGym,
    .callback = InitTilesetAnim_SenokoGym,
};

// Wind turbines, and the gTileset_TosaPort pieces around the Power Plant at TosaPort's ids; see dev_scripts/power_plant_tileset/install.py
const struct Tileset gTileset_WindPowerPlant =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_WindPowerPlant,
    .palettes = gTilesetPalettes_WindPowerPlant,
    .metatiles = gMetatiles_WindPowerPlant,
    .metatileAttributes = gMetatileAttributes_WindPowerPlant,
    .callback = InitTilesetAnim_WindPowerPlant,
};

// The road from Inka City and the Desalination Plant as you find it. Inka City's last columns are at gTileset_TosaPort's ids and tile slots, and the road and
// pipes between the two maps at the same ones as in gTileset_DesalinationRuin; see dev_scripts/desalination_plant/install.py
const struct Tileset gTileset_DesalinationPlant =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DesalinationPlant,
    .palettes = gTilesetPalettes_DesalinationPlant,
    .metatiles = gMetatiles_DesalinationPlant,
    .metatileAttributes = gMetatileAttributes_DesalinationPlant,
    .callback = NULL,
};

// The plant's filter hall and valve hall. The water in the channels is gTileset_General's, and filtered water is the same tiles in palette 12.
// Packed by dev_scripts/desalination_plant/install_inside.py
const struct Tileset gTileset_DesalinationInside =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DesalinationInside,
    .palettes = gTilesetPalettes_DesalinationInside,
    .metatiles = gMetatiles_DesalinationInside,
    .metatileAttributes = gMetatileAttributes_DesalinationInside,
    .callback = NULL,
};

// The plant's boiler hall. Palette 11 is Boiler 2's alone, in palette 10's order, so that src/desalination_plant.c can light it
const struct Tileset gTileset_DesalinationBoiler =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DesalinationBoiler,
    .palettes = gTilesetPalettes_DesalinationBoiler,
    .metatiles = gMetatiles_DesalinationBoiler,
    .metatileAttributes = gMetatileAttributes_DesalinationBoiler,
    .callback = NULL,
};

// The Desalination Plant afterwards: the crater is gTileset_General's own cliffs, with palettes of its own for the burnt ground
const struct Tileset gTileset_DesalinationRuin =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DesalinationRuin,
    .palettes = gTilesetPalettes_DesalinationRuin,
    .metatiles = gMetatiles_DesalinationRuin,
    .metatileAttributes = gMetatileAttributes_DesalinationRuin,
    .callback = NULL,
};

// The plant's building work and the plant rebuilt, two more layouts of the same map. The bottom rows, which Route 315 can see, are at gTileset_DesalinationPlant's ids and
// tile slots. Packed by dev_scripts/desalination_plant/install_rebuilt.py, like the hall inside
const struct Tileset gTileset_DesalinationSite =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DesalinationSite,
    .palettes = gTilesetPalettes_DesalinationSite,
    .metatiles = gMetatiles_DesalinationSite,
    .metatileAttributes = gMetatileAttributes_DesalinationSite,
    .callback = NULL,
};

const struct Tileset gTileset_DesalinationRebuilt =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DesalinationRebuilt,
    .palettes = gTilesetPalettes_DesalinationRebuilt,
    .metatiles = gMetatiles_DesalinationRebuilt,
    .metatileAttributes = gMetatileAttributes_DesalinationRebuilt,
    .callback = NULL,
};

// The rebuilt plant's membrane hall. The water is gTileset_General's, as in gTileset_DesalinationInside
const struct Tileset gTileset_DesalinationMembranes =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_DesalinationMembranes,
    .palettes = gTilesetPalettes_DesalinationMembranes,
    .metatiles = gMetatiles_DesalinationMembranes,
    .metatileAttributes = gMetatileAttributes_DesalinationMembranes,
    .callback = NULL,
};

// The Power Plant outdoors: dev_scripts/power_plant/install_outside.py
const struct Tileset gTileset_PowerPlantOutside =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_PowerPlantOutside,
    .palettes = gTilesetPalettes_PowerPlantOutside,
    .metatiles = gMetatiles_PowerPlantOutside,
    .metatileAttributes = gMetatileAttributes_PowerPlantOutside,
    .callback = InitTilesetAnim_PowerPlantOutside,
};

// The Power Plant outdoors: dev_scripts/power_plant/install_outside.py
const struct Tileset gTileset_PowerPlantTurbines =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PowerPlantTurbines,
    .palettes = gTilesetPalettes_PowerPlantTurbines,
    .metatiles = gMetatiles_PowerPlantTurbines,
    .metatileAttributes = gMetatileAttributes_PowerPlantTurbines,
    .callback = InitTilesetAnim_PowerPlantTurbines,
};

// Sevii: Celio's Gym (dev_scripts/sevii/switchboard.py)
const struct Tileset gTileset_SwitchboardGym =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SwitchboardGym,
    .palettes = gTilesetPalettes_SwitchboardGym,
    .metatiles = gMetatiles_SwitchboardGym,
    .metatileAttributes = gMetatileAttributes_SwitchboardGym,
    .callback = NULL,
};

// Sevii: Lostelle's Gym (dev_scripts/sevii/mirror_hall.py)
const struct Tileset gTileset_MirrorHall =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MirrorHall,
    .palettes = gTilesetPalettes_MirrorHall,
    .metatiles = gMetatiles_MirrorHall,
    .metatileAttributes = gMetatileAttributes_MirrorHall,
    .callback = NULL,
};

const struct Tileset gTileset_PowerPlantInside =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PowerPlantInside,
    .palettes = gTilesetPalettes_PowerPlantInside,
    .metatiles = gMetatiles_PowerPlantInside,
    .metatileAttributes = gMetatileAttributes_PowerPlantInside,
    .callback = InitTilesetAnim_PowerPlantInside,
};

const struct Tileset gTileset_PowerPlantGantry =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PowerPlantGantry,
    .palettes = gTilesetPalettes_PowerPlantGantry,
    .metatiles = gMetatiles_PowerPlantGantry,
    .metatileAttributes = gMetatileAttributes_PowerPlantGantry,
    .callback = InitTilesetAnim_PowerPlantGantry,
};

const struct Tileset gTileset_PowerPlantBasement =
{
    .isCompressed = TRUE,
    .isSecondary = FALSE,
    .tiles = gTilesetTiles_PowerPlantBasement,
    .palettes = gTilesetPalettes_PowerPlantBasement,
    .metatiles = gMetatiles_PowerPlantBasement,
    .metatileAttributes = gMetatileAttributes_PowerPlantBasement,
    .callback = InitTilesetAnim_PowerPlantBasement,
};

const struct Tileset gTileset_PowerPlantBasement2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PowerPlantBasement2,
    .palettes = gTilesetPalettes_PowerPlantBasement2,
    .metatiles = gMetatiles_PowerPlantBasement2,
    .metatileAttributes = gMetatileAttributes_PowerPlantBasement2,
    .callback = NULL,
};

// Sevii: Janine's Gym (dev_scripts/sevii/bramble_garden.py)
const struct Tileset gTileset_BrambleGarden =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BrambleGarden,
    .palettes = gTilesetPalettes_BrambleGarden,
    .metatiles = gMetatiles_BrambleGarden,
    .metatileAttributes = gMetatileAttributes_BrambleGarden,
    .callback = NULL,
};

// Sevii: Lorelei's Gym (dev_scripts/sevii/cold_count.py)
const struct Tileset gTileset_ColdCount =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ColdCount,
    .palettes = gTilesetPalettes_ColdCount,
    .metatiles = gMetatiles_ColdCount,
    .metatileAttributes = gMetatileAttributes_ColdCount,
    .callback = NULL,
};

// Sevii: Crag's Gym (dev_scripts/sevii/boulder_floors.py)
const struct Tileset gTileset_BoulderFloors =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BoulderFloors,
    .palettes = gTilesetPalettes_BoulderFloors,
    .metatiles = gMetatiles_BoulderFloors,
    .metatileAttributes = gMetatileAttributes_BoulderFloors,
    .callback = NULL,
};

// Sevii: Lucy's Gym on Six Island: the Battle Pike's tiles in other colours (dev_scripts/sevii/silk_curtains.py)
const struct Tileset gTileset_SilkCurtains =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SilkCurtains,
    .palettes = gTilesetPalettes_SilkCurtains,
    .metatiles = gMetatiles_SilkCurtains,
    .metatileAttributes = gMetatileAttributes_SilkCurtains,
    .callback = NULL,
};

// Sevii: Morty's Gym (dev_scripts/sevii/vault.py)
const struct Tileset gTileset_Vault =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Vault,
    .palettes = gTilesetPalettes_Vault,
    .metatiles = gMetatiles_Vault,
    .metatileAttributes = gMetatileAttributes_Vault,
    .callback = NULL,
};

// Sevii: the punks' den in the old Rocket Warehouse (dev_scripts/sevii/punks.py)
const struct Tileset gTileset_PunkDen =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_PunkDen,
    .palettes = gTilesetPalettes_PunkDen,
    .metatiles = gMetatiles_PunkDen,
    .metatileAttributes = gMetatileAttributes_PunkDen,
    .callback = NULL,
};

// The water plant at Kantu Falls (dev_scripts/water_plant/install_site.py): gTileset_TosaReserveShrines as that map uses it, with the site at stages 2 and 3
const struct Tileset gTileset_KantuFallsDigging =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_KantuFallsDigging,
    .palettes = gTilesetPalettes_KantuFallsDigging,
    .metatiles = gMetatiles_KantuFallsDigging,
    .metatileAttributes = gMetatileAttributes_KantuFallsDigging,
    .callback = NULL,
};

// The same at stage 4
const struct Tileset gTileset_KantuFallsBuilding =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_KantuFallsBuilding,
    .palettes = gTilesetPalettes_KantuFallsBuilding,
    .metatiles = gMetatiles_KantuFallsBuilding,
    .metatileAttributes = gMetatileAttributes_KantuFallsBuilding,
    .callback = NULL,
};

// The same at stages 5 and 6
const struct Tileset gTileset_KantuFallsRiver =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_KantuFallsRiver,
    .palettes = gTilesetPalettes_KantuFallsRiver,
    .metatiles = gMetatiles_KantuFallsRiver,
    .metatileAttributes = gMetatileAttributes_KantuFallsRiver,
    .callback = NULL,
};

// The same at stage 7, the visitor centre
const struct Tileset gTileset_KantuFallsCentre =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_KantuFallsCentre,
    .palettes = gTilesetPalettes_KantuFallsCentre,
    .metatiles = gMetatiles_KantuFallsCentre,
    .metatileAttributes = gMetatileAttributes_KantuFallsCentre,
    .callback = NULL,
};

// The Reserve's wells (dev_scripts/water_plant/install_site.py): gTileset_TosaReserve as North Tosa Reserve uses it, with the wells at every stage
const struct Tileset gTileset_TosaReserveWells =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TosaReserveWells,
    .palettes = gTilesetPalettes_TosaReserveWells,
    .metatiles = gMetatiles_TosaReserveWells,
    .metatileAttributes = gMetatileAttributes_TosaReserveWells,
    .callback = NULL,
};

// Sevii: Lance's Gym (dev_scripts/sevii/quiet_walk.py)
const struct Tileset gTileset_QuietWalk =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_QuietWalk,
    .palettes = gTilesetPalettes_QuietWalk,
    .metatiles = gMetatiles_QuietWalk,
    .metatileAttributes = gMetatileAttributes_QuietWalk,
    .callback = NULL,
};

// The inside of a Tosa Rail train, with the sea going by; see dev_scripts/train_carriage/install.py.
const struct Tileset gTileset_TrainCarriage =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TrainCarriage,
    .palettes = gTilesetPalettes_TrainCarriage,
    .metatiles = gMetatiles_TrainCarriage,
    .metatileAttributes = gMetatileAttributes_TrainCarriage,
    .callback = InitTilesetAnim_TrainCarriage,
};

// Kantu Peak at stage 5 (dev_scripts/water_plant/install_site.py): gTileset_KantuPeak, with the ice caps melting
const struct Tileset gTileset_KantuPeakMelting =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_KantuPeakMelting,
    .palettes = gTilesetPalettes_KantuPeakMelting,
    .metatiles = gMetatiles_KantuPeakMelting,
    .metatileAttributes = gMetatileAttributes_KantuPeakMelting,
    .callback = NULL,
};

// Kantu Cave's three new rooms (dev_scripts/water_plant/install_cave.py): the blocks of gTileset_Cave they use, with heaters, warm pools, icicles and the Spring
const struct Tileset gTileset_KantuCaveIce =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_KantuCaveIce,
    .palettes = gTilesetPalettes_KantuCaveIce,
    .metatiles = gMetatiles_KantuCaveIce,
    .metatileAttributes = gMetatileAttributes_KantuCaveIce,
    .callback = NULL,
};

// Kantu Cave's first room from stage 5 (dev_scripts/water_plant/install_cave.py): the blocks of gTileset_Cave it uses, with the opening melted in its back wall and Team Torrent's machines
const struct Tileset gTileset_KantuCaveOpened =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_KantuCaveOpened,
    .palettes = gTilesetPalettes_KantuCaveOpened,
    .metatiles = gMetatiles_KantuCaveOpened,
    .metatileAttributes = gMetatileAttributes_KantuCaveOpened,
    .callback = NULL,
};

// Sevii: the whirlpools round the Bronze Shrine, and the shrine (dev_scripts/sevii/whirlpool.py)
const struct Tileset gTileset_SeviiWhirl =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiWhirl,
    .palettes = gTilesetPalettes_SeviiWhirl,
    .metatiles = gMetatiles_SeviiWhirl,
    .metatileAttributes = gMetatileAttributes_SeviiWhirl,
    .callback = InitTilesetAnim_SeviiWhirl,
};

// Sevii: Lavaridge's, for Ember Vents, the Tin Shrine and Magma Pass, with a tin shrine (dev_scripts/sevii/phase11.py)
const struct Tileset gTileset_SeviiEmber =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiEmber,
    .palettes = gTilesetPalettes_SeviiEmber,
    .metatiles = gMetatiles_SeviiEmber,
    .metatileAttributes = gMetatileAttributes_SeviiEmber,
    .callback = InitTilesetAnim_Lavaridge,
};

// The visitor centre's room at Kantu Falls (dev_scripts/water_plant/install_centre.py): sheet 14, with the right half of the back wall bare for Professor Palm's findings
const struct Tileset gTileset_KantuFallsVisitorCentre =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_KantuFallsVisitorCentre,
    .palettes = gTilesetPalettes_KantuFallsVisitorCentre,
    .metatiles = gMetatiles_KantuFallsVisitorCentre,
    .metatileAttributes = gMetatileAttributes_KantuFallsVisitorCentre,
    .callback = NULL,
};

// Sevii: Eight Island: a copy of gTileset_SeviiIslands with the owner's palms and the Fossil Lab (dev_scripts/eight_island/install_e1.py)
const struct Tileset gTileset_EightIsland =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_EightIsland,
    .palettes = gTilesetPalettes_EightIsland,
    .metatiles = gMetatiles_EightIsland,
    .metatileAttributes = gMetatileAttributes_EightIsland,
    .callback = InitTilesetAnim_Rustboro,
};

// Sevii: the owner's pieces for the longer sea routes, at half size (dev_scripts/sevii_sea_routes/install.py)
const struct Tileset gTileset_SeviiSea =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_SeviiSea,
    .palettes = gTilesetPalettes_SeviiSea,
    .metatiles = gMetatiles_SeviiSea,
    .metatileAttributes = gMetatileAttributes_SeviiSea,
    .callback = NULL,
};

// Marlin Co.'s Unit 2 at the Industrial Park, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_IndustrialParkUnit2 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IndustrialParkUnit2,
    .palettes = gTilesetPalettes_IndustrialParkUnit2,
    .metatiles = gMetatiles_IndustrialParkUnit2,
    .metatileAttributes = gMetatileAttributes_IndustrialParkUnit2,
    .callback = NULL,
};

// Marlin Co.'s Unit 4 at the Industrial Park, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_IndustrialParkUnit4 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IndustrialParkUnit4,
    .palettes = gTilesetPalettes_IndustrialParkUnit4,
    .metatiles = gMetatiles_IndustrialParkUnit4,
    .metatileAttributes = gMetatileAttributes_IndustrialParkUnit4,
    .callback = NULL,
};

// Marlin Co.'s Unit 3 at the Industrial Park, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_IndustrialParkUnit3 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IndustrialParkUnit3,
    .palettes = gTilesetPalettes_IndustrialParkUnit3,
    .metatiles = gMetatiles_IndustrialParkUnit3,
    .metatileAttributes = gMetatileAttributes_IndustrialParkUnit3,
    .callback = NULL,
};

// Marlin Co.'s Unit 1 office at the Industrial Park, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_IndustrialParkUnit1Office =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IndustrialParkUnit1Office,
    .palettes = gTilesetPalettes_IndustrialParkUnit1Office,
    .metatiles = gMetatiles_IndustrialParkUnit1Office,
    .metatileAttributes = gMetatileAttributes_IndustrialParkUnit1Office,
    .callback = NULL,
};

// Marlin Co.'s Unit 1 at the Industrial Park, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_IndustrialParkUnit1 =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_IndustrialParkUnit1,
    .palettes = gTilesetPalettes_IndustrialParkUnit1,
    .metatiles = gMetatiles_IndustrialParkUnit1,
    .metatileAttributes = gMetatileAttributes_IndustrialParkUnit1,
    .callback = NULL,
};

// Sevii: the Battle Garden's gardens (dev_scripts/battle_garden/install_gardens.py)
const struct Tileset gTileset_BattleGarden =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleGarden,
    .palettes = gTilesetPalettes_BattleGarden,
    .metatiles = gMetatiles_BattleGarden,
    .metatileAttributes = gMetatileAttributes_BattleGarden,
    .callback = NULL,
};

// Sevii: the Battle Garden's gardens (dev_scripts/battle_garden/install_gardens.py)
const struct Tileset gTileset_BattleGardenPavilion =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BattleGardenPavilion,
    .palettes = gTilesetPalettes_BattleGardenPavilion,
    .metatiles = gMetatiles_BattleGardenPavilion,
    .metatileAttributes = gMetatileAttributes_BattleGardenPavilion,
    .callback = NULL,
};

// Marlin Co.'s The hold on Matt's ship off Wavebreak Town, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_MattShipHold =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MattShipHold,
    .palettes = gTilesetPalettes_MattShipHold,
    .metatiles = gMetatiles_MattShipHold,
    .metatileAttributes = gMetatileAttributes_MattShipHold,
    .callback = NULL,
};

// Marlin Co.'s The engine room on Matt's ship off Wavebreak Town, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_MattShipEngineroom =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MattShipEngineroom,
    .palettes = gTilesetPalettes_MattShipEngineroom,
    .metatiles = gMetatiles_MattShipEngineroom,
    .metatileAttributes = gMetatileAttributes_MattShipEngineroom,
    .callback = NULL,
};

// Marlin Co.'s The pump room on Matt's ship off Wavebreak Town, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_MattShipPumproom =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MattShipPumproom,
    .palettes = gTilesetPalettes_MattShipPumproom,
    .metatiles = gMetatiles_MattShipPumproom,
    .metatileAttributes = gMetatileAttributes_MattShipPumproom,
    .callback = NULL,
};

// Marlin Co.'s The passage on Matt's ship off Wavebreak Town, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_MattShipPassage =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MattShipPassage,
    .palettes = gTilesetPalettes_MattShipPassage,
    .metatiles = gMetatiles_MattShipPassage,
    .metatileAttributes = gMetatileAttributes_MattShipPassage,
    .callback = NULL,
};

// Marlin Co.'s The cabins on Matt's ship off Wavebreak Town, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_MattShipCabins =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MattShipCabins,
    .palettes = gTilesetPalettes_MattShipCabins,
    .metatiles = gMetatiles_MattShipCabins,
    .metatileAttributes = gMetatileAttributes_MattShipCabins,
    .callback = NULL,
};

// Marlin Co.'s The canteen on Matt's ship off Wavebreak Town, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_MattShipCanteen =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MattShipCanteen,
    .palettes = gTilesetPalettes_MattShipCanteen,
    .metatiles = gMetatiles_MattShipCanteen,
    .metatileAttributes = gMetatileAttributes_MattShipCanteen,
    .callback = NULL,
};

// Marlin Co.'s The bridge on Matt's ship off Wavebreak Town, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_MattShipBridge =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MattShipBridge,
    .palettes = gTilesetPalettes_MattShipBridge,
    .metatiles = gMetatiles_MattShipBridge,
    .metatileAttributes = gMetatileAttributes_MattShipBridge,
    .callback = NULL,
};

// Bura City and Route 309: gTileset_TosaPort with the TV studio (same ids and tile slots for everything TosaPort's maps use here)
const struct Tileset gTileset_BuraCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BuraCity,
    .palettes = gTilesetPalettes_BuraCity,
    .metatiles = gMetatiles_BuraCity,
    .metatileAttributes = gMetatileAttributes_BuraCity,
    .callback = InitTilesetAnim_BuraCity,
};

// Inside the Bura City TV studio (primary gTileset_Building)
const struct Tileset gTileset_TVStudio =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TVStudio,
    .palettes = gTilesetPalettes_TVStudio,
    .metatiles = gMetatiles_TVStudio,
    .metatileAttributes = gMetatileAttributes_TVStudio,
    .callback = NULL,
};

// Orchid: Changu City's copy of gTileset_TosaPort with City Hall; dev_scripts/g3_city_hall/install.py
const struct Tileset gTileset_ChanguCity =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ChanguCity,
    .palettes = gTilesetPalettes_ChanguCity,
    .metatiles = gMetatiles_ChanguCity,
    .metatileAttributes = gMetatileAttributes_ChanguCity,
    .callback = NULL,
};

// Orchid: Inside Changu City Hall (primary gTileset_Building); dev_scripts/g3_city_hall/install.py
const struct Tileset gTileset_ChanguCityHall =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ChanguCityHall,
    .palettes = gTilesetPalettes_ChanguCityHall,
    .metatiles = gMetatiles_ChanguCityHall,
    .metatileAttributes = gMetatileAttributes_ChanguCityHall,
    .callback = NULL,
};

// Orchid G4: inside the Bura City library (primary gTileset_Building); dev_scripts/g4_bura_library/install.py
const struct Tileset gTileset_BuraLibrary =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_BuraLibrary,
    .palettes = gTilesetPalettes_BuraLibrary,
    .metatiles = gMetatiles_BuraLibrary,
    .metatileAttributes = gMetatileAttributes_BuraLibrary,
    .callback = NULL,
};

// Marlin Co.'s Deck on Matt's ship off Wavebreak Town, W7 (dev_scripts/water_plant/w7_install.py)
const struct Tileset gTileset_MattShipDeck =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MattShipDeck,
    .palettes = gTilesetPalettes_MattShipDeck,
    .metatiles = gMetatiles_MattShipDeck,
    .metatileAttributes = gMetatileAttributes_MattShipDeck,
    .callback = NULL,
};

// The Night Safari's trails (dev_scripts/night_safari/install.py)
const struct Tileset gTileset_NightSafari =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_NightSafari,
    .palettes = gTilesetPalettes_NightSafari,
    .metatiles = gMetatiles_NightSafari,
    .metatileAttributes = gMetatileAttributes_NightSafari,
    .callback = NULL,
};

// Orchid G15: Holon Village's stone-brick town, a copy of gTileset_Holon (dev_scripts/g15_holon/inst_village.py)
const struct Tileset gTileset_HolonVillage =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HolonVillage,
    .palettes = gTilesetPalettes_HolonVillage,
    .metatiles = gMetatiles_HolonVillage,
    .metatileAttributes = gMetatileAttributes_HolonVillage,
    .callback = InitTilesetAnim_Fortree,
};

// Orchid G15: HolonCrystalCave, a copy of gTileset_Cave (dev_scripts/g15_holon/inst_caves.py)
const struct Tileset gTileset_HolonCrystal =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HolonCrystal,
    .palettes = gTilesetPalettes_HolonCrystal,
    .metatiles = gMetatiles_HolonCrystal,
    .metatileAttributes = gMetatileAttributes_HolonCrystal,
    .callback = InitTilesetAnim_Cave,
};

// Orchid G15: HolonDragonsHollow, a copy of gTileset_Cave (dev_scripts/g15_holon/inst_caves.py)
const struct Tileset gTileset_HolonHollow =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HolonHollow,
    .palettes = gTilesetPalettes_HolonHollow,
    .metatiles = gMetatiles_HolonHollow,
    .metatileAttributes = gMetatileAttributes_HolonHollow,
    .callback = InitTilesetAnim_Cave,
};

// Orchid G15: HolonStrangeCave, a copy of gTileset_Cave (dev_scripts/g15_holon/inst_caves.py)
const struct Tileset gTileset_HolonStrange =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_HolonStrange,
    .palettes = gTilesetPalettes_HolonStrange,
    .metatiles = gMetatiles_HolonStrange,
    .metatileAttributes = gMetatileAttributes_HolonStrange,
    .callback = InitTilesetAnim_Cave,
};

// Orchid G15: Ashfall Cave, a copy of gTileset_Cave (dev_scripts/g15_holon/inst_ashfall.py)
const struct Tileset gTileset_Ashfall =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Ashfall,
    .palettes = gTilesetPalettes_Ashfall,
    .metatiles = gMetatiles_Ashfall,
    .metatileAttributes = gMetatileAttributes_Ashfall,
    .callback = InitTilesetAnim_Cave,
};

// The meteorite's crater off Ruin Valley (G17): scorched sand, the pit, the pieces. Written by dev_scripts/g17_legends/install_crater2.py
const struct Tileset gTileset_MeteorCrater =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_MeteorCrater,
    .palettes = gTilesetPalettes_MeteorCrater,
    .metatiles = gMetatiles_MeteorCrater,
    .metatileAttributes = gMetatileAttributes_MeteorCrater,
    .callback = NULL,
};

// Galangal Forest: covered copies of the woods trees, the Reserve logs, Drake Base Camp's tent, galangal, the drying rack and the woods' mouth. Written by dev_scripts/galangal/install_forest.py
const struct Tileset gTileset_Galangal =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_Galangal,
    .palettes = gTilesetPalettes_Galangal,
    .metatiles = gMetatiles_Galangal,
    .metatileAttributes = gMetatileAttributes_Galangal,
    .callback = NULL,
};

// Challenger's Trail's cliff: chains V3 down General's rock faces, climbed by ChallengersTrail_EventScript_Chain. Written by dev_scripts/galangal/install_trail.py
const struct Tileset gTileset_ChallengersCliff =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_ChallengersCliff,
    .palettes = gTilesetPalettes_ChallengersCliff,
    .metatiles = gMetatiles_ChallengersCliff,
    .metatileAttributes = gMetatileAttributes_ChallengersCliff,
    .callback = NULL,
};

// The routes between Tosa's towns: dev_scripts/tosa_routes/make_tileset.py
const struct Tileset gTileset_TosaRoutes =
{
    .isCompressed = TRUE,
    .isSecondary = TRUE,
    .tiles = gTilesetTiles_TosaRoutes,
    .palettes = gTilesetPalettes_TosaRoutes,
    .metatiles = gMetatiles_TosaRoutes,
    .metatileAttributes = gMetatileAttributes_TosaRoutes,
    .callback = NULL,
};
