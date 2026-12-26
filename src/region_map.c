#include "global.h"
#include "graphics.h"
#include "main.h"
#include "text.h"
#include "map_preview_screen.h"
#include "menu.h"
#include "malloc.h"
#include "gpu_regs.h"
#include "palette.h"
#include "party_menu.h"
#include "trig.h"
#include "overworld.h"
#include "event_data.h"
#include "secret_base.h"
#include "string_util.h"
#include "international_string_util.h"
#include "strings.h"
#include "text_window.h"
#include "constants/songs.h"
#include "m4a.h"
#include "field_effect.h"
#include "field_specials.h"
#include "fldeff.h"
#include "regions.h"
#include "region_map.h"
#include "decompress.h"
#include "constants/region_map_sections.h"
#include "heal_location.h"
#include "constants/field_specials.h"
#include "constants/heal_locations.h"
#include "constants/rgb.h"
#include "constants/weather.h"
#include "constants/train_stations.h"
#include "train_travel.h"

/*
 *  This file handles region maps generally, and the map used when selecting a fly destination.
 *  Specific features of other region map uses are handled elsewhere
 *
 *  For the region map in the pokenav, see pokenav_region_map.c
 *  For the region map in the pokedex, see pokdex_area_screen.c/pokedex_area_region_map.c
 *  For the region map that can be viewed on the wall of pokemon centers, see field_region_map.c
 *
 */

#define MAP_WIDTH 28
#define MAP_HEIGHT 15
#define MAPCURSOR_X_MIN 1
#define MAPCURSOR_Y_MIN 2
#define MAPCURSOR_X_MAX (MAPCURSOR_X_MIN + MAP_WIDTH - 1)
#define MAPCURSOR_Y_MAX (MAPCURSOR_Y_MIN + MAP_HEIGHT - 1)

#define FLYDESTICON_RED_OUTLINE 6

enum {
    TAG_CURSOR,
    TAG_PLAYER_ICON,
    TAG_FLY_ICON,
};

// Window IDs for the fly map
enum {
    WIN_MAPSEC_NAME,
    WIN_MAPSEC_NAME_TALL, // For fly destinations with subtitles (just Ever Grande)
    WIN_FLY_TO_WHERE,
    WIN_FLY_TITLE,  // Orchid: "FLY" in the header
};

struct MultiNameFlyDest
{
    const u8 *const *name;
    mapsec_u16_t mapSecId;
    u16 flag;
};

#include "data/region_map/orchid_map_v2.h"
#include "data/region_map/orchid_map_v2_tiksi.h"
#include "data/region_map/orchid_map_v2_voyages.h"

// MAP v2 data per region: Tosa (export_map_v2.py) and Tiksi (export_region_map_tiksi.py)
struct OrchidRegionMapV2
{
    const struct OrchidMapNode *nodes;
    const struct OrchidMapTube *tubes;
    const u32 *components;
    const u32 *frameGfx;    // frame tiles (shared layout) + this region's tube tiles
    u8 nodeCount;
    u16 tubeCount;
};

#define ORCHID_MAP_MAX_NODES max(ARRAY_COUNT(sOrchidMapNodes), ARRAY_COUNT(sOrchidMapNodes_Tiksi))
STATIC_ASSERT(ORCHID_MAP_MAX_NODES <= 32, OrchidMapNodesFitVisitedMask);

static EWRAM_DATA struct RegionMap *sRegionMap = NULL;
// MAP v2 (export_map_v2.py): set by RegionMap_LoadOrchidMapV2 for the Town Map / Fly map / phone MAP app
static EWRAM_DATA bool8 sOrchidMapV2 = FALSE;
static EWRAM_DATA const struct OrchidRegionMapV2 *sOrchidRegion = NULL;
// Orchid: the region map shown instead of the player's own (phone MAP L/R); 0 = none, else type + 1
static EWRAM_DATA u8 sViewedRegionMapType = 0;
static EWRAM_DATA u8 sOrchidNodeSpriteIds[ORCHID_MAP_MAX_NODES] = {0};
static EWRAM_DATA u8 sOrchidRailChipSpriteId = 0;
#define ORCHID_MAP_HEAD_RAISE 11

static EWRAM_DATA struct {
    void (*callback)(void);
    u16 state;
    mapsec_u16_t mapSecId;
    struct RegionMap regionMap;
    u8 tileBuffer[0x1c0];
    u8 nameBuffer[0x26]; // never read
    bool8 choseFlyLocation;
} *sFlyMap = NULL;

static bool32 sDrawFlyDestTextWindow;

static u8 ProcessRegionMapInput_Full(void);
static u8 MoveRegionMapCursor_Full(void);
static u8 ProcessRegionMapInput_Zoomed(void);
static u8 MoveRegionMapCursor_Zoomed(void);
static void CalcZoomScrollParams(s16 scrollX, s16 scrollY, s16 c, s16 d, u16 e, u16 f, u8 rotation);
static mapsec_u16_t GetMapSecIdAt(u16 x, u16 y);
static void RegionMap_SetBG2XAndBG2Y(s16 x, s16 y);
static void InitMapBasedOnPlayerLocation(void);
static u8 GetMapsecType(mapsec_u16_t mapSecId);
static mapsec_u16_t CorrectSpecialMapSecId_Internal(mapsec_u16_t mapSecId);
static mapsec_u16_t GetTerraOrMarineCaveMapSecId(void);
static void GetMarineCaveCoords(u16 *x, u16 *y);
static bool32 IsPlayerInAquaHideout(mapsec_u8_t mapSecId);
static void GetPositionOfCursorWithinMapSec(void);
static bool8 RegionMap_IsMapSecIdInNextRow(u16 y);
static void SpriteCB_CursorMapFull(struct Sprite *sprite);
static void FreeRegionMapCursorSprite(void);
static void HideRegionMapPlayerIcon(void);
static void UnhideRegionMapPlayerIcon(void);
static void SpriteCB_PlayerIconMapZoomed(struct Sprite *sprite);
static void SpriteCB_PlayerIconMapFull(struct Sprite *sprite);
static void SpriteCB_PlayerIcon(struct Sprite *sprite);
static void VBlankCB_FlyMap(void);
static void CB2_FlyMap(void);
static void SetFlyMapCallback(void callback(void));
static void DrawFlyDestTextWindow(void);
static void UNUSED LoadFlyDestIcons(void);
static void CreateFlyDestIcons(void);
static void TryCreateRedOutlineFlyDestIcons(void);
static void SpriteCB_FlyDestIcon(struct Sprite *sprite);
static void CB_FadeInFlyMap(void);
static void CB_HandleFlyMapInput(void);
static void CB_ExitFlyMap(void);

static const u16 sRegionMapCursorPal[] = INCGFX_U16("graphics/pokenav/region_map/cursor.pal", ".gbapal");
static const u32 sRegionMapCursorSmallGfxLZ[] = INCGFX_U32("graphics/pokenav/region_map/cursor_small.png", ".4bpp.smol");
static const u32 sRegionMapCursorLargeGfxLZ[] = INCGFX_U32("graphics/pokenav/region_map/cursor_large.png", ".4bpp.smol");
static const u16 sRegionMapBg_Pal[] = INCGFX_U16("graphics/pokenav/region_map/map.pal", ".gbapal");
static const u32 sRegionMapBg_GfxLZ[] = INCGFX_U32("graphics/pokenav/region_map/map.png", ".8bpp.smol", "-num_tiles 250 -Wnum_tiles"); // Orchid: Tosa terrain (export_region_map.py, MAP v2)
static const u32 sRegionMapBg_TilemapLZ[] = INCGFX_U32("graphics/pokenav/region_map/map.bin", ".smolTM");
static const u16 sRegionMapPlayerIcon_BrendanPal[] = INCGFX_U16("graphics/pokenav/region_map/brendan_icon.png", ".gbapal");
static const u8 sRegionMapPlayerIcon_BrendanGfx[] = INCGFX_U8("graphics/pokenav/region_map/brendan_icon.png", ".4bpp");
static const u16 sRegionMapPlayerIcon_MayPal[] = INCGFX_U16("graphics/pokenav/region_map/may_icon.png", ".gbapal");
static const u8 sRegionMapPlayerIcon_MayGfx[] = INCGFX_U8("graphics/pokenav/region_map/may_icon.png", ".4bpp");
static const u16 sRegionMapPlayerIcon_RedPal[] = INCGFX_U16("graphics/pokenav/region_map/red_icon.pal", ".gbapal");
static const u8 sRegionMapPlayerIcon_RedGfx[] = INCGFX_U8("graphics/pokenav/region_map/red_icon.png", ".4bpp");
static const u16 sRegionMapPlayerIcon_LeafPal[] = INCGFX_U16("graphics/pokenav/region_map/leaf_icon.pal", ".gbapal");
static const u8 sRegionMapPlayerIcon_LeafGfx[] = INCGFX_U8("graphics/pokenav/region_map/leaf_icon.png", ".4bpp");

#include "town_map_preview.h"
#include "data/region_map/region_map_layout.h"
#include "data/region_map/region_map_layout_kanto.h"
#include "data/region_map/region_map_layout_sevii123.h"
#include "data/region_map/region_map_layout_sevii45.h"
#include "data/region_map/region_map_layout_sevii67.h"
#include "data/region_map/region_map_layout_tiksi.h"
#include "data/region_map/region_map_layout_voyages.h"
#include "data/region_map/region_map_entries.h"

static const mapsec_u16_t sRegionMap_SpecialPlaceLocations[][2] =
{
    {MAPSEC_UNDERWATER_105,             MAPSEC_ROUTE_105},
    {MAPSEC_UNDERWATER_124,             MAPSEC_ROUTE_124},
    #ifdef BUGFIX
    {MAPSEC_UNDERWATER_125,             MAPSEC_ROUTE_125},
    #else
    {MAPSEC_UNDERWATER_125,             MAPSEC_ROUTE_129}, // BUG: Map will incorrectly display the name of Route 129 when diving on Route 125 (for Marine Cave only)
    #endif
    {MAPSEC_UNDERWATER_126,             MAPSEC_ROUTE_126},
    {MAPSEC_UNDERWATER_127,             MAPSEC_ROUTE_127},
    {MAPSEC_UNDERWATER_128,             MAPSEC_ROUTE_128},
    {MAPSEC_UNDERWATER_129,             MAPSEC_ROUTE_129},
    {MAPSEC_UNDERWATER_SOOTOPOLIS,      MAPSEC_SOOTOPOLIS_CITY},
    {MAPSEC_UNDERWATER_SEAFLOOR_CAVERN, MAPSEC_ROUTE_128},
    {MAPSEC_BRONZE_SHRINE,              MAPSEC_SIX_SEVEN_STRAIT},
    {MAPSEC_TIN_SHRINE,                 MAPSEC_MT_EMBER},
    {MAPSEC_MAGMA_PASS,                 MAPSEC_MT_EMBER},
    {MAPSEC_SOVAL_TRENCH,               MAPSEC_SIX_SEVEN_STRAIT},
    {MAPSEC_AQUA_HIDEOUT,               MAPSEC_LILYCOVE_CITY},
    {MAPSEC_AQUA_HIDEOUT_OLD,           MAPSEC_LILYCOVE_CITY},
    {MAPSEC_MAGMA_HIDEOUT,              MAPSEC_ROUTE_112},
    {MAPSEC_UNDERWATER_SEALED_CHAMBER,  MAPSEC_ROUTE_134},
    {MAPSEC_PETALBURG_WOODS,            MAPSEC_ROUTE_104},
    {MAPSEC_JAGGED_PASS,                MAPSEC_ROUTE_112},
    {MAPSEC_MT_PYRE,                    MAPSEC_ROUTE_122},
    {MAPSEC_SKY_PILLAR,                 MAPSEC_ROUTE_131},
    {MAPSEC_MIRAGE_TOWER,               MAPSEC_ROUTE_111},
    {MAPSEC_TRAINER_HILL,               MAPSEC_ROUTE_111},
    {MAPSEC_DESERT_UNDERPASS,           MAPSEC_ROUTE_114},
    {MAPSEC_ALTERING_CAVE,              MAPSEC_ROUTE_103},
    {MAPSEC_ARTISAN_CAVE,               MAPSEC_ROUTE_103},
    {MAPSEC_ABANDONED_SHIP,             MAPSEC_ROUTE_108},
    {MAPSEC_NONE,                       MAPSEC_NONE}
};

static const mapsec_u16_t sMarineCaveMapSecIds[] =
{
    MAPSEC_MARINE_CAVE,
    MAPSEC_UNDERWATER_MARINE_CAVE,
    MAPSEC_UNDERWATER_MARINE_CAVE
};

static const mapsec_u16_t sTerraOrMarineCaveMapSecIds[ABNORMAL_WEATHER_LOCATIONS] =
{
    [ABNORMAL_WEATHER_ROUTE_114_NORTH - 1] = MAPSEC_ROUTE_114,
    [ABNORMAL_WEATHER_ROUTE_114_SOUTH - 1] = MAPSEC_ROUTE_114,
    [ABNORMAL_WEATHER_ROUTE_115_WEST  - 1] = MAPSEC_ROUTE_115,
    [ABNORMAL_WEATHER_ROUTE_115_EAST  - 1] = MAPSEC_ROUTE_115,
    [ABNORMAL_WEATHER_ROUTE_116_NORTH - 1] = MAPSEC_ROUTE_116,
    [ABNORMAL_WEATHER_ROUTE_116_SOUTH - 1] = MAPSEC_ROUTE_116,
    [ABNORMAL_WEATHER_ROUTE_118_EAST  - 1] = MAPSEC_ROUTE_118,
    [ABNORMAL_WEATHER_ROUTE_118_WEST  - 1] = MAPSEC_ROUTE_118,
    [ABNORMAL_WEATHER_ROUTE_105_NORTH - 1] = MAPSEC_ROUTE_105,
    [ABNORMAL_WEATHER_ROUTE_105_SOUTH - 1] = MAPSEC_ROUTE_105,
    [ABNORMAL_WEATHER_ROUTE_125_WEST  - 1] = MAPSEC_ROUTE_125,
    [ABNORMAL_WEATHER_ROUTE_125_EAST  - 1] = MAPSEC_ROUTE_125,
    [ABNORMAL_WEATHER_ROUTE_127_NORTH - 1] = MAPSEC_ROUTE_127,
    [ABNORMAL_WEATHER_ROUTE_127_SOUTH - 1] = MAPSEC_ROUTE_127,
    [ABNORMAL_WEATHER_ROUTE_129_WEST  - 1] = MAPSEC_ROUTE_129,
    [ABNORMAL_WEATHER_ROUTE_129_EAST  - 1] = MAPSEC_ROUTE_129
};

#define MARINE_CAVE_COORD(location) (ABNORMAL_WEATHER_##location - MARINE_CAVE_LOCATIONS_START)

static const struct UCoords16 sMarineCaveLocationCoords[MARINE_CAVE_LOCATIONS] =
{
    [MARINE_CAVE_COORD(ROUTE_105_NORTH)] = {0, 10},
    [MARINE_CAVE_COORD(ROUTE_105_SOUTH)] = {0, 12},
    [MARINE_CAVE_COORD(ROUTE_125_WEST)]  = {24, 3},
    [MARINE_CAVE_COORD(ROUTE_125_EAST)]  = {25, 4},
    [MARINE_CAVE_COORD(ROUTE_127_NORTH)] = {25, 6},
    [MARINE_CAVE_COORD(ROUTE_127_SOUTH)] = {25, 7},
    [MARINE_CAVE_COORD(ROUTE_129_WEST)]  = {24, 10},
    [MARINE_CAVE_COORD(ROUTE_129_EAST)]  = {24, 10}
};

static const mapsec_u8_t sMapSecAquaHideoutOld[] =
{
    MAPSEC_AQUA_HIDEOUT_OLD
};

static const struct OamData sRegionMapCursorOam =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 1
};

static const union AnimCmd sRegionMapCursorAnim1[] =
{
    ANIMCMD_FRAME(0, 20),
    ANIMCMD_FRAME(4, 20),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sRegionMapCursorAnim2[] =
{
    ANIMCMD_FRAME( 0, 10),
    ANIMCMD_FRAME(16, 10),
    ANIMCMD_FRAME(32, 10),
    ANIMCMD_FRAME(16, 10),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sRegionMapCursorAnimTable[] =
{
    sRegionMapCursorAnim1,
    sRegionMapCursorAnim2
};

static const struct SpritePalette sRegionMapCursorSpritePalette =
{
    .data = sRegionMapCursorPal,
    .tag = TAG_CURSOR
};

static const struct SpriteTemplate sRegionMapCursorSpriteTemplate =
{
    .tileTag = TAG_CURSOR,
    .paletteTag = TAG_CURSOR,
    .oam = &sRegionMapCursorOam,
    .anims = sRegionMapCursorAnimTable,
    .callback = SpriteCB_CursorMapFull
};

static const struct OamData sRegionMapPlayerIconOam =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 2
};

static const union AnimCmd sRegionMapPlayerIconAnim1[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

static const union AnimCmd *const sRegionMapPlayerIconAnimTable[] =
{
    sRegionMapPlayerIconAnim1
};

// Event islands that don't appear on map. (Southern Island does)
static const mapsec_u8_t sMapSecIdsOffMap[] =
{
    MAPSEC_BIRTH_ISLAND,
    // Orchid G18: MAPSEC_FARAWAY_ISLAND is the Faraway Forest now, drawn on Mirage Forest's spot of the Holon map
};

static const u16 sFlyTargetIcons_Pal[] = INCGFX_U16("graphics/pokenav/region_map/fly_target_icons.png", ".gbapal");
static const u32 sFlyTargetIcons_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/fly_target_icons.png", ".4bpp.smol");

static const u16 ALIGNED(4) sPokedexAreaMap_Pal[] = INCGFX_U16("graphics/pokedex/region_map.pal", ".gbapal");
static const u32 sPokedexAreaMap_Gfx[] = INCGFX_U32("graphics/pokedex/region_map.png", ".8bpp.smol", "-num_tiles 249 -Wnum_tiles"); // Orchid: Tosa
static const u32 sPokedexAreaMap_Tilemap[] = INCGFX_U32("graphics/pokedex/region_map.bin", ".smolTM");

static const u16 ALIGNED(4) sPokedexAreaMapKanto_Pal[] = INCGFX_U16("graphics/pokedex/region_map_kanto.pal", ".gbapal");
static const u32 sPokedexAreaMapKanto_Gfx[] = INCGFX_U32("graphics/pokedex/region_map_kanto.png", ".8bpp.smol");
static const u32 sPokedexAreaMapKanto_Tilemap[] = INCGFX_U32("graphics/pokedex/region_map_kanto.bin", ".smolTM");
static const u16 ALIGNED(4) sRegionMapKanto_Pal[] = INCGFX_U16("graphics/pokenav/region_map/map_kanto.pal", ".gbapal");
static const u32 sRegionMapKanto_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/map_kanto.png", ".8bpp.smol");
static const u32 sRegionMapKanto_Tilemap[] = INCGFX_U32("graphics/pokenav/region_map/map_kanto.bin", ".smolTM");

static const u16 ALIGNED(4) sPokedexAreaMapSevii123_Pal[] = INCGFX_U16("graphics/pokedex/region_map_sevii123.pal", ".gbapal");
static const u32 sPokedexAreaMapSevii123_Gfx[] = INCGFX_U32("graphics/pokedex/region_map_sevii123.png", ".8bpp.smol");
static const u32 sPokedexAreaMapSevii123_Tilemap[] = INCGFX_U32("graphics/pokedex/region_map_sevii123.bin", ".smolTM");
static const u16 ALIGNED(4) sRegionMapSevii123_Pal[] = INCGFX_U16("graphics/pokenav/region_map/map_sevii_123.pal", ".gbapal");
static const u32 sRegionMapSevii123_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/map_sevii_123.png", ".8bpp.smol");
static const u32 sRegionMapSevii123_Tilemap[] = INCGFX_U32("graphics/pokenav/region_map/map_sevii_123.bin", ".smolTM");

static const u16 ALIGNED(4) sPokedexAreaMapSevii45_Pal[] = INCGFX_U16("graphics/pokedex/region_map_sevii45.pal", ".gbapal");
static const u32 sPokedexAreaMapSevii45_Gfx[] = INCGFX_U32("graphics/pokedex/region_map_sevii45.png", ".8bpp.smol");
static const u32 sPokedexAreaMapSevii45_Tilemap[] = INCGFX_U32("graphics/pokedex/region_map_sevii45.bin", ".smolTM");
static const u16 ALIGNED(4) sRegionMapSevii45_Pal[] = INCGFX_U16("graphics/pokenav/region_map/map_sevii_45.pal", ".gbapal");
static const u32 sRegionMapSevii45_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/map_sevii_45.png", ".8bpp.smol");
static const u32 sRegionMapSevii45_Tilemap[] = INCGFX_U32("graphics/pokenav/region_map/map_sevii_45.bin", ".smolTM");

static const u16 ALIGNED(4) sPokedexAreaMapSevii67_Pal[] = INCGFX_U16("graphics/pokedex/region_map_sevii67.pal", ".gbapal");
static const u32 sPokedexAreaMapSevii67_Gfx[] = INCGFX_U32("graphics/pokedex/region_map_sevii67.png", ".8bpp.smol");
static const u32 sPokedexAreaMapSevii67_Tilemap[] = INCGFX_U32("graphics/pokedex/region_map_sevii67.bin", ".smolTM");
static const u16 ALIGNED(4) sRegionMapSevii67_Pal[] = INCGFX_U16("graphics/pokenav/region_map/map_sevii_67.pal", ".gbapal");
static const u32 sRegionMapSevii67_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/map_sevii_67.png", ".8bpp.smol");
static const u32 sRegionMapSevii67_Tilemap[] = INCGFX_U32("graphics/pokenav/region_map/map_sevii_67.bin", ".smolTM");

// Orchid: Tiksi (export_region_map_tiksi.py). -num_tiles must match the exporter's "terrain tiles" /
// "dex tiles" counts (the sheets are padded to 16 tiles per row).
static const u16 ALIGNED(4) sPokedexAreaMapTiksi_Pal[] = INCGFX_U16("graphics/pokedex/region_map_tiksi.pal", ".gbapal");
static const u32 sPokedexAreaMapTiksi_Gfx[] = INCGFX_U32("graphics/pokedex/region_map_tiksi.png", ".8bpp.smol", "-num_tiles 212 -Wnum_tiles");
static const u32 sPokedexAreaMapTiksi_Tilemap[] = INCGFX_U32("graphics/pokedex/region_map_tiksi.bin", ".smolTM");
static const u16 ALIGNED(4) sRegionMapTiksi_Pal[] = INCGFX_U16("graphics/pokenav/region_map/map_tiksi.pal", ".gbapal");
static const u32 sRegionMapTiksi_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/map_tiksi.png", ".8bpp.smol", "-num_tiles 219 -Wnum_tiles");
static const u32 sRegionMapTiksi_Tilemap[] = INCGFX_U32("graphics/pokenav/region_map/map_tiksi.bin", ".smolTM");

// Wavebreak Voyages (dev_scripts/voyages/export_region_maps.py). The Dex AREA screen reuses the same 8bpp tiles
// and palette with its own u16 tilemap.
static const u16 ALIGNED(4) sRegionMapEon_Pal[] = INCGFX_U16("graphics/pokenav/region_map/map_eon.pal", ".gbapal");
static const u32 sRegionMapEon_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/map_eon.png", ".8bpp.smol", "-num_tiles 125 -Wnum_tiles");
static const u32 sRegionMapEon_Tilemap[] = INCGFX_U32("graphics/pokenav/region_map/map_eon.bin", ".smolTM");
static const u32 sPokedexAreaMapEon_Tilemap[] = INCGFX_U32("graphics/pokedex/region_map_eon.bin", ".smolTM");
// Holon: the user's terrain art (Tiksi recipe); its Dex AREA copy has the routes + markers baked in.
static const u16 ALIGNED(4) sRegionMapHolon_Pal[] = INCGFX_U16("graphics/pokenav/region_map/map_holon.pal", ".gbapal");
static const u32 sRegionMapHolon_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/map_holon.png", ".8bpp.smol", "-num_tiles 255 -Wnum_tiles");
static const u32 sRegionMapHolon_Tilemap[] = INCGFX_U32("graphics/pokenav/region_map/map_holon.bin", ".smolTM");
static const u16 ALIGNED(4) sPokedexAreaMapHolon_Pal[] = INCGFX_U16("graphics/pokedex/region_map_holon.pal", ".gbapal");
static const u32 sPokedexAreaMapHolon_Gfx[] = INCGFX_U32("graphics/pokedex/region_map_holon.png", ".8bpp.smol", "-num_tiles 255 -Wnum_tiles");
// Newmoon + Fullmoon share one map: the Gen 4 Sinnoh map redrawn Gen 3-style, under Eon's intro clouds
// (dev_scripts/voyages/regionmap/sinnoh_moons.py).
static const u16 ALIGNED(4) sRegionMapSinnoh_Pal[] = INCGFX_U16("graphics/pokenav/region_map/map_sinnoh.pal", ".gbapal");
static const u32 sRegionMapSinnoh_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/map_sinnoh.png", ".8bpp.smol", "-num_tiles 161 -Wnum_tiles");
static const u32 sRegionMapSinnoh_Tilemap[] = INCGFX_U32("graphics/pokenav/region_map/map_sinnoh.bin", ".smolTM");
static const u32 sPokedexAreaMapHolon_Tilemap[] = INCGFX_U32("graphics/pokedex/region_map_holon.bin", ".smolTM");
static const u32 sPokedexAreaMapSinnoh_Tilemap[] = INCGFX_U32("graphics/pokedex/region_map_sinnoh.bin", ".smolTM");

const struct RegionMapInfo gRegionMapInfos[] =
{
    [REGION_MAP_HOENN]    =
    {
        .dexMapPalette = sPokedexAreaMap_Pal,
        .dexMapGfx = sPokedexAreaMap_Gfx,
        .dexMapTilemap = sPokedexAreaMap_Tilemap,
        .dexMapPaletteSize = sizeof(sPokedexAreaMap_Pal),
        .regionMapPalette = sRegionMapBg_Pal,
        .regionMapGfx = sRegionMapBg_GfxLZ,
        .regionMapTilemap = sRegionMapBg_TilemapLZ,
    },
    [REGION_MAP_KANTO]    =
    {
        .dexMapPalette = sPokedexAreaMapKanto_Pal,
        .dexMapGfx = sPokedexAreaMapKanto_Gfx,
        .dexMapTilemap = sPokedexAreaMapKanto_Tilemap,
        .dexMapPaletteSize = sizeof(sPokedexAreaMapKanto_Pal),
        .regionMapPalette = sRegionMapKanto_Pal,
        .regionMapGfx = sRegionMapKanto_Gfx,
        .regionMapTilemap = sRegionMapKanto_Tilemap,
    },
    [REGION_MAP_SEVII123] =
    {
        .dexMapPalette = sPokedexAreaMapSevii123_Pal,
        .dexMapGfx = sPokedexAreaMapSevii123_Gfx,
        .dexMapTilemap = sPokedexAreaMapSevii123_Tilemap,
        .dexMapPaletteSize = sizeof(sPokedexAreaMapSevii123_Pal),
        .regionMapPalette = sRegionMapSevii123_Pal,
        .regionMapGfx = sRegionMapSevii123_Gfx,
        .regionMapTilemap = sRegionMapSevii123_Tilemap,
    },
    [REGION_MAP_SEVII45]  =
    {
        .dexMapPalette = sPokedexAreaMapSevii45_Pal,
        .dexMapGfx = sPokedexAreaMapSevii45_Gfx,
        .dexMapTilemap = sPokedexAreaMapSevii45_Tilemap,
        .dexMapPaletteSize = sizeof(sPokedexAreaMapSevii45_Pal),
        .regionMapPalette = sRegionMapSevii45_Pal,
        .regionMapGfx = sRegionMapSevii45_Gfx,
        .regionMapTilemap = sRegionMapSevii45_Tilemap,
    },
    [REGION_MAP_SEVII67]  =
    {
        .dexMapPalette = sPokedexAreaMapSevii67_Pal,
        .dexMapGfx = sPokedexAreaMapSevii67_Gfx,
        .dexMapTilemap = sPokedexAreaMapSevii67_Tilemap,
        .dexMapPaletteSize = sizeof(sPokedexAreaMapSevii67_Pal),
        .regionMapPalette = sRegionMapSevii67_Pal,
        .regionMapGfx = sRegionMapSevii67_Gfx,
        .regionMapTilemap = sRegionMapSevii67_Tilemap,
    },
    [REGION_MAP_TIKSI]    =
    {
        .dexMapPalette = sPokedexAreaMapTiksi_Pal,
        .dexMapGfx = sPokedexAreaMapTiksi_Gfx,
        .dexMapTilemap = sPokedexAreaMapTiksi_Tilemap,
        .dexMapPaletteSize = sizeof(sPokedexAreaMapTiksi_Pal),
        .regionMapPalette = sRegionMapTiksi_Pal,
        .regionMapGfx = sRegionMapTiksi_Gfx,
        .regionMapTilemap = sRegionMapTiksi_Tilemap,
    },
    [REGION_MAP_EON] =
    {
        .dexMapPalette = sRegionMapEon_Pal,
        .dexMapGfx = sRegionMapEon_Gfx,
        .dexMapTilemap = sPokedexAreaMapEon_Tilemap,
        .dexMapPaletteSize = sizeof(sRegionMapEon_Pal),
        .regionMapPalette = sRegionMapEon_Pal,
        .regionMapGfx = sRegionMapEon_Gfx,
        .regionMapTilemap = sRegionMapEon_Tilemap,
    },
    [REGION_MAP_HOLON] =
    {
        .dexMapPalette = sPokedexAreaMapHolon_Pal,
        .dexMapGfx = sPokedexAreaMapHolon_Gfx,
        .dexMapTilemap = sPokedexAreaMapHolon_Tilemap,
        .dexMapPaletteSize = sizeof(sPokedexAreaMapHolon_Pal),
        .regionMapPalette = sRegionMapHolon_Pal,
        .regionMapGfx = sRegionMapHolon_Gfx,
        .regionMapTilemap = sRegionMapHolon_Tilemap,
    },
    [REGION_MAP_SINNOH] =
    {
        .dexMapPalette = sRegionMapSinnoh_Pal,
        .dexMapGfx = sRegionMapSinnoh_Gfx,
        .dexMapTilemap = sPokedexAreaMapSinnoh_Tilemap,
        .dexMapPaletteSize = sizeof(sRegionMapSinnoh_Pal),
        .regionMapPalette = sRegionMapSinnoh_Pal,
        .regionMapGfx = sRegionMapSinnoh_Gfx,
        .regionMapTilemap = sRegionMapSinnoh_Tilemap,
    },
};
STATIC_ASSERT(ARRAY_COUNT(gRegionMapInfos) == REGION_MAP_COUNT, RegionMapInfosCoverEveryType);

static const u8 sMapHealLocations[][3] =
{
    [MAPSEC_TOSA_PORT] = {MAP_GROUP(MAP_TOSA_PORT), MAP_NUM(MAP_TOSA_PORT), HEAL_LOCATION_TOSA_PORT_MAYS_HOUSE},
    [MAPSEC_OLDALE_TOWN] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_OLDALE_TOWN},
    [MAPSEC_DEWFORD_TOWN] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_OLDALE_TOWN},
    [MAPSEC_LAVARIDGE_TOWN] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_OLDALE_TOWN},
    [MAPSEC_FALLARBOR_TOWN] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_OLDALE_TOWN},
    [MAPSEC_VERDANTURF_TOWN] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_OLDALE_TOWN},
    [MAPSEC_PACIFIDLOG_TOWN] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_OLDALE_TOWN},
    [MAPSEC_PETALBURG_CITY] = {MAP_GROUP(MAP_TIMAH_CITY), MAP_NUM(MAP_TIMAH_CITY), HEAL_LOCATION_TIMAH_CITY},
    [MAPSEC_SLATEPORT_CITY] = {MAP_GROUP(MAP_CHANGU_CITY), MAP_NUM(MAP_CHANGU_CITY), HEAL_LOCATION_CHANGU_CITY},
    [MAPSEC_MAUVILLE_CITY] = {MAP_GROUP(MAP_SENOKO_CITY), MAP_NUM(MAP_SENOKO_CITY), HEAL_LOCATION_SENOKO_CITY},
    [MAPSEC_RUSTBORO_CITY] = {MAP_GROUP(MAP_INKA_CITY), MAP_NUM(MAP_INKA_CITY), HEAL_LOCATION_INKA_CITY},
    [MAPSEC_FORTREE_CITY] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_OLDALE_TOWN},
    [MAPSEC_LILYCOVE_CITY] = {MAP_GROUP(MAP_JURAN_CITY), MAP_NUM(MAP_JURAN_CITY), HEAL_LOCATION_JURAN_CITY},
    [MAPSEC_MOSSDEEP_CITY] = {MAP_GROUP(MAP_MOONGROVE_CITY), MAP_NUM(MAP_MOONGROVE_CITY), HEAL_LOCATION_MOONGROVE_CITY},
    [MAPSEC_SOOTOPOLIS_CITY] = {MAP_GROUP(MAP_CORRAL_CITY), MAP_NUM(MAP_CORRAL_CITY), HEAL_LOCATION_CORRAL_CITY},
    [MAPSEC_EVER_GRANDE_CITY] = {MAP_GROUP(MAP_CHALLENGER_GATE), MAP_NUM(MAP_CHALLENGER_GATE), HEAL_LOCATION_CHALLENGER_GATE},
    [MAPSEC_SOUTH_TOSA_RESERVE] = {MAP_GROUP(MAP_SOUTHTOSARESERVE), MAP_NUM(MAP_SOUTHTOSARESERVE), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_102] = {MAP_GROUP(MAP_ROUTE302), MAP_NUM(MAP_ROUTE302), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_103] = {MAP_GROUP(MAP_ROUTE303), MAP_NUM(MAP_ROUTE303), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_104] = {MAP_GROUP(MAP_ROUTE304), MAP_NUM(MAP_ROUTE304), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_105] = {MAP_GROUP(MAP_ROUTE305), MAP_NUM(MAP_ROUTE305), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_106] = {MAP_GROUP(MAP_ROUTE306), MAP_NUM(MAP_ROUTE306), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_107] = {MAP_GROUP(MAP_ROUTE307), MAP_NUM(MAP_ROUTE307), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_108] = {MAP_GROUP(MAP_ROUTE308), MAP_NUM(MAP_ROUTE308), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_109] = {MAP_GROUP(MAP_ROUTE309), MAP_NUM(MAP_ROUTE309), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_110] = {MAP_GROUP(MAP_ROUTE310), MAP_NUM(MAP_ROUTE310), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_111] = {MAP_GROUP(MAP_ROUTE311_WEST), MAP_NUM(MAP_ROUTE311_WEST), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_112] = {MAP_GROUP(MAP_ROUTE312), MAP_NUM(MAP_ROUTE312), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_113] = {MAP_GROUP(MAP_ROUTE313), MAP_NUM(MAP_ROUTE313), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_114] = {MAP_GROUP(MAP_ROUTE314), MAP_NUM(MAP_ROUTE314), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_115] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_116] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_117] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_118] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_119] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_120] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_121] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_122] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_123] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_124] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_125] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_126] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_127] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_128] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_129] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_130] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_131] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_132] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_133] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_134] = {MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_BURA_CITY] = {MAP_GROUP(MAP_BURA_CITY), MAP_NUM(MAP_BURA_CITY), HEAL_LOCATION_BURA_CITY},
    [MAPSEC_FABER_TOWN] = {MAP_GROUP(MAP_FABER_TOWN), MAP_NUM(MAP_FABER_TOWN), HEAL_LOCATION_FABER_TOWN},
    [MAPSEC_PINESTAMP_TOWN] = {MAP_GROUP(MAP_PINESTAMP_TOWN), MAP_NUM(MAP_PINESTAMP_TOWN), HEAL_LOCATION_PINESTAMP_TOWN},
    [MAPSEC_WAVEBREAK_TOWN] = {MAP_GROUP(MAP_WAVEBREAK_TOWN), MAP_NUM(MAP_WAVEBREAK_TOWN), HEAL_LOCATION_WAVEBREAK_TOWN},
    [MAPSEC_POKETOPIA_GATE] = {MAP_GROUP(MAP_POKETOPIA_GATE), MAP_NUM(MAP_POKETOPIA_GATE), HEAL_LOCATION_NONE}, // no Centre: lands at the station door
    [MAPSEC_BATTLE_RESORT] = {MAP_GROUP(MAP_BATTLE_RESORT), MAP_NUM(MAP_BATTLE_RESORT), HEAL_LOCATION_BATTLE_RESORT}, // no Centre: lands at the inn
    [MAPSEC_TANGLYN_TOWN] = {MAP_GROUP(MAP_TANGLYN_TOWN), MAP_NUM(MAP_TANGLYN_TOWN), HEAL_LOCATION_TANGLYN_TOWN},   // Tiksi
    [MAPSEC_DRAKE_BASE_CAMP] = {MAP_GROUP(MAP_DRAKE_BASE_CAMP), MAP_NUM(MAP_DRAKE_BASE_CAMP), HEAL_LOCATION_DRAKE_BASE_CAMP},   // Tiksi
    [MAPSEC_UBE_CITY] = {MAP_GROUP(MAP_UBE_CITY), MAP_NUM(MAP_UBE_CITY), HEAL_LOCATION_UBE_CITY},   // Tiksi
    [MAPSEC_FURONG_VILLAGE] = {MAP_GROUP(MAP_FURONG_VILLAGE), MAP_NUM(MAP_FURONG_VILLAGE), HEAL_LOCATION_FURONG_VILLAGE},   // Tiksi
    [MAPSEC_INDIGO_PLATEAU] = {MAP_GROUP(MAP_INDIGO_PLATEAU_EXTERIOR), MAP_NUM(MAP_INDIGO_PLATEAU_EXTERIOR), HEAL_LOCATION_INDIGO_PLATEAU},
    [MAPSEC_SAFFRON_CITY] = {MAP_GROUP(MAP_SAFFRON_CITY), MAP_NUM(MAP_SAFFRON_CITY), HEAL_LOCATION_SAFFRON_CITY},
    [MAPSEC_ROUTE_4_POKECENTER] = {MAP_GROUP(MAP_ROUTE4), MAP_NUM(MAP_ROUTE4), HEAL_LOCATION_ROUTE4},
    [MAPSEC_ROUTE_10_POKECENTER] = {MAP_GROUP(MAP_ROUTE10), MAP_NUM(MAP_ROUTE10), HEAL_LOCATION_ROUTE10},
    [MAPSEC_ROUTE_12] = {MAP_GROUP(MAP_ROUTE12), MAP_NUM(MAP_ROUTE12), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_13] = {MAP_GROUP(MAP_ROUTE13), MAP_NUM(MAP_ROUTE13), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_14] = {MAP_GROUP(MAP_ROUTE14), MAP_NUM(MAP_ROUTE14), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_15] = {MAP_GROUP(MAP_ROUTE15), MAP_NUM(MAP_ROUTE15), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_16] = {MAP_GROUP(MAP_ROUTE16), MAP_NUM(MAP_ROUTE16), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_17] = {MAP_GROUP(MAP_ROUTE17), MAP_NUM(MAP_ROUTE17), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_18] = {MAP_GROUP(MAP_ROUTE18), MAP_NUM(MAP_ROUTE18), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_19] = {MAP_GROUP(MAP_ROUTE19), MAP_NUM(MAP_ROUTE19), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_20] = {MAP_GROUP(MAP_ROUTE20), MAP_NUM(MAP_ROUTE20), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_21] = {MAP_GROUP(MAP_ROUTE21_NORTH), MAP_NUM(MAP_ROUTE21_NORTH), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_22] = {MAP_GROUP(MAP_ROUTE22), MAP_NUM(MAP_ROUTE22), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_23] = {MAP_GROUP(MAP_ROUTE23), MAP_NUM(MAP_ROUTE23), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_24] = {MAP_GROUP(MAP_ROUTE24), MAP_NUM(MAP_ROUTE24), HEAL_LOCATION_NONE},
    [MAPSEC_ROUTE_25] = {MAP_GROUP(MAP_ROUTE25), MAP_NUM(MAP_ROUTE25), HEAL_LOCATION_NONE},
    [MAPSEC_VIRIDIAN_FOREST] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_MT_MOON] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_S_S_ANNE] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_UNDERGROUND_PATH] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_UNDERGROUND_PATH_2] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_DIGLETTS_CAVE] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_KANTO_VICTORY_ROAD] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROCKET_HIDEOUT] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_SILPH_CO] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_POKEMON_MANSION] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_KANTO_SAFARI_ZONE] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_POKEMON_LEAGUE] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROCK_TUNNEL] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_SEAFOAM_ISLANDS] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_POKEMON_TOWER] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_CERULEAN_CAVE] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_POWER_PLANT] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ONE_ISLAND] = {MAP_GROUP(MAP_ONE_ISLAND), MAP_NUM(MAP_ONE_ISLAND), HEAL_LOCATION_ONE_ISLAND},
    [MAPSEC_TWO_ISLAND] = {MAP_GROUP(MAP_TWO_ISLAND), MAP_NUM(MAP_TWO_ISLAND), HEAL_LOCATION_TWO_ISLAND},
    [MAPSEC_THREE_ISLAND] = {MAP_GROUP(MAP_THREE_ISLAND), MAP_NUM(MAP_THREE_ISLAND), HEAL_LOCATION_THREE_ISLAND},
    [MAPSEC_FOUR_ISLAND] = {MAP_GROUP(MAP_FOUR_ISLAND), MAP_NUM(MAP_FOUR_ISLAND), HEAL_LOCATION_FOUR_ISLAND},
    [MAPSEC_FIVE_ISLAND] = {MAP_GROUP(MAP_FIVE_ISLAND), MAP_NUM(MAP_FIVE_ISLAND), HEAL_LOCATION_FIVE_ISLAND},
    [MAPSEC_EIGHT_ISLAND] = {MAP_GROUP(MAP_EIGHT_ISLAND), MAP_NUM(MAP_EIGHT_ISLAND), HEAL_LOCATION_EIGHT_ISLAND},
    [MAPSEC_NINE_ISLAND] = {MAP_GROUP(MAP_NINE_ISLAND), MAP_NUM(MAP_NINE_ISLAND), HEAL_LOCATION_NINE_ISLAND},
    [MAPSEC_SEVEN_ISLAND] = {MAP_GROUP(MAP_SEVEN_ISLAND), MAP_NUM(MAP_SEVEN_ISLAND), HEAL_LOCATION_SEVEN_ISLAND},
    [MAPSEC_SIX_ISLAND] = {MAP_GROUP(MAP_SIX_ISLAND), MAP_NUM(MAP_SIX_ISLAND), HEAL_LOCATION_SIX_ISLAND},
    [MAPSEC_KINDLE_ROAD] = {MAP_GROUP(MAP_ONE_ISLAND_KINDLE_ROAD), MAP_NUM(MAP_ONE_ISLAND_KINDLE_ROAD), HEAL_LOCATION_NONE},
    [MAPSEC_TREASURE_BEACH] = {MAP_GROUP(MAP_ONE_ISLAND_TREASURE_BEACH), MAP_NUM(MAP_ONE_ISLAND_TREASURE_BEACH), HEAL_LOCATION_NONE},
    [MAPSEC_CAPE_BRINK] = {MAP_GROUP(MAP_TWO_ISLAND_CAPE_BRINK), MAP_NUM(MAP_TWO_ISLAND_CAPE_BRINK), HEAL_LOCATION_NONE},
    [MAPSEC_BOND_BRIDGE] = {MAP_GROUP(MAP_THREE_ISLAND_BOND_BRIDGE), MAP_NUM(MAP_THREE_ISLAND_BOND_BRIDGE), HEAL_LOCATION_NONE},
    [MAPSEC_THREE_ISLE_PORT] = {MAP_GROUP(MAP_THREE_ISLAND_PORT), MAP_NUM(MAP_THREE_ISLAND_PORT), HEAL_LOCATION_NONE},
    [MAPSEC_HOLON_VILLAGE] = {MAP_GROUP(MAP_HOLON_VILLAGE), MAP_NUM(MAP_HOLON_VILLAGE), HEAL_LOCATION_HOLON_VILLAGE},
    [MAPSEC_MIRAGE_FOREST] = {MAP_GROUP(MAP_HOLON_MIRAGE_FOREST), MAP_NUM(MAP_HOLON_MIRAGE_FOREST), HEAL_LOCATION_NONE},
    [MAPSEC_FIVE_RESORT_GORGEOUS] = {MAP_GROUP(MAP_FIVE_ISLAND_RESORT_GORGEOUS), MAP_NUM(MAP_FIVE_ISLAND_RESORT_GORGEOUS), HEAL_LOCATION_NONE},
    [MAPSEC_FIVE_WATER_LABYRINTH] = {MAP_GROUP(MAP_FIVE_ISLAND_WATER_LABYRINTH), MAP_NUM(MAP_FIVE_ISLAND_WATER_LABYRINTH), HEAL_LOCATION_NONE},
    [MAPSEC_FIVE_ISLE_MEADOW] = {MAP_GROUP(MAP_FIVE_ISLAND_MEADOW), MAP_NUM(MAP_FIVE_ISLAND_MEADOW), HEAL_LOCATION_NONE},
    [MAPSEC_MEMORIAL_PILLAR] = {MAP_GROUP(MAP_FIVE_ISLAND_MEMORIAL_PILLAR), MAP_NUM(MAP_FIVE_ISLAND_MEMORIAL_PILLAR), HEAL_LOCATION_NONE},
    [MAPSEC_RESEARCH_TOWER] = {MAP_GROUP(MAP_HOLON_RESEARCH_TOWER_1F), MAP_NUM(MAP_HOLON_RESEARCH_TOWER_1F), HEAL_LOCATION_NONE},
    [MAPSEC_HOLON_LAKE] = {MAP_GROUP(MAP_HOLON_LAKE), MAP_NUM(MAP_HOLON_LAKE), HEAL_LOCATION_NONE},
    [MAPSEC_WATER_PATH] = {MAP_GROUP(MAP_SIX_ISLAND_WATER_PATH), MAP_NUM(MAP_SIX_ISLAND_WATER_PATH), HEAL_LOCATION_NONE},
    [MAPSEC_RUIN_VALLEY] = {MAP_GROUP(MAP_SIX_ISLAND_RUIN_VALLEY), MAP_NUM(MAP_SIX_ISLAND_RUIN_VALLEY), HEAL_LOCATION_NONE},
    [MAPSEC_SIX_GREEN_PATH] = {MAP_GROUP(MAP_SIX_ISLAND_GREEN_PATH), MAP_NUM(MAP_SIX_ISLAND_GREEN_PATH), HEAL_LOCATION_NONE},
    [MAPSEC_SIX_OUTCAST_ISLAND] = {MAP_GROUP(MAP_SIX_ISLAND_OUTCAST_ISLAND), MAP_NUM(MAP_SIX_ISLAND_OUTCAST_ISLAND), HEAL_LOCATION_NONE},
    [MAPSEC_TRAINER_TOWER] = {MAP_GROUP(MAP_SEVEN_ISLAND_TRAINER_TOWER), MAP_NUM(MAP_SEVEN_ISLAND_TRAINER_TOWER), HEAL_LOCATION_NONE},
    [MAPSEC_CANYON_ENTRANCE] = {MAP_GROUP(MAP_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE), MAP_NUM(MAP_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE), HEAL_LOCATION_NONE},
    [MAPSEC_SEVAULT_CANYON] = {MAP_GROUP(MAP_SEVEN_ISLAND_SEVAULT_CANYON), MAP_NUM(MAP_SEVEN_ISLAND_SEVAULT_CANYON), HEAL_LOCATION_NONE},
    [MAPSEC_TANOBY_RUINS] = {MAP_GROUP(MAP_SEVEN_ISLAND_TANOBY_RUINS), MAP_NUM(MAP_SEVEN_ISLAND_TANOBY_RUINS), HEAL_LOCATION_NONE},
    [MAPSEC_SEVII_ISLE_22] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_SEVII_ISLE_23] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_SEVII_ISLE_24] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_NEWMOON_ISLAND] = {MAP_GROUP(MAP_NEWMOON_ISLAND), MAP_NUM(MAP_NEWMOON_ISLAND), HEAL_LOCATION_NONE},
    [MAPSEC_MT_EMBER] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_BERRY_FOREST] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ICEFALL_CAVE] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_ROCKET_WAREHOUSE] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_TRAINER_TOWER_2] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_DOTTED_HOLE] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_LOST_CAVE] = {MAP_GROUP(MAP_FIVE_ISLAND_LOST_CAVE_ENTRANCE), MAP_NUM(MAP_FIVE_ISLAND_LOST_CAVE_ENTRANCE), HEAL_LOCATION_NONE},
    [MAPSEC_PATTERN_BUSH] = {MAP_GROUP(MAP_SIX_ISLAND_PATTERN_BUSH), MAP_NUM(MAP_SIX_ISLAND_PATTERN_BUSH), HEAL_LOCATION_NONE},
    [MAPSEC_ALTERING_CAVE_FRLG] = {MAP_GROUP(MAP_SIX_ISLAND_ALTERING_CAVE), MAP_NUM(MAP_SIX_ISLAND_ALTERING_CAVE), HEAL_LOCATION_NONE},
    [MAPSEC_TANOBY_CHAMBERS] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_THREE_ISLE_PATH] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_TANOBY_KEY] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_FULLMOON_ISLAND] = {MAP_GROUP(MAP_FULLMOON_ISLAND), MAP_NUM(MAP_FULLMOON_ISLAND), HEAL_LOCATION_NONE},
    [MAPSEC_MONEAN_CHAMBER] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_LIPTOO_CHAMBER] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_WEEPTH_CHAMBER] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_DILFORD_CHAMBER] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_SCUFIB_CHAMBER] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_RIXY_CHAMBER] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_VIAPOIS_CHAMBER] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
    [MAPSEC_EMBER_SPA] = {MAP_GROUP(MAP_PALLET_TOWN), MAP_NUM(MAP_PALLET_TOWN), HEAL_LOCATION_NONE},
};

static const u8 *const sEverGrandeCityNames[] =
{
    gText_PokemonLeague,
    gText_PokemonCenter
};

static const struct MultiNameFlyDest sMultiNameFlyDestinations[] =
{
    {
        .name = sEverGrandeCityNames,
        .mapSecId = MAPSEC_EVER_GRANDE_CITY,
        .flag = FLAG_LANDMARK_POKEMON_LEAGUE
    }
};

static const struct BgTemplate sFlyMapBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 3,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 28,
        .screenSize = 2,
        .paletteMode = 1,
        .priority = 2
    }
};

// Orchid frame (export_region_map.py): transparent text windows, palette 1 = the frame's kit palette
static const struct WindowTemplate sFlyMapWindowTemplates[] =
{
    [WIN_MAPSEC_NAME] = {.bg = 0, .tilemapLeft = 1, .tilemapTop = 17, .width = 15, .height = 3, .paletteNum = 1, .baseBlock = 0x01},
    [WIN_MAPSEC_NAME_TALL] = {.bg = 0, .tilemapLeft = 16, .tilemapTop = 2, .width = 14, .height = 4, .paletteNum = 1, .baseBlock = 0x2E},
    [WIN_FLY_TO_WHERE] = {.bg = 0, .tilemapLeft = 16, .tilemapTop = 17, .width = 14, .height = 3, .paletteNum = 1, .baseBlock = 0x66},
    [WIN_FLY_TITLE] = {.bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = 30, .height = 2, .paletteNum = 1, .baseBlock = 0x90},
    DUMMY_WIN_TEMPLATE
};

static const u8 sFlyMapText_Ink[3] = {TEXT_COLOR_TRANSPARENT, 1, 5};    // INK on PANEL_SHADE
static const u8 sFlyMapText_Label[3] = {TEXT_COLOR_TRANSPARENT, 3, 7};  // WHITE on ACCENT_DARK
static const u8 sFlyMapText_Soft[3] = {TEXT_COLOR_TRANSPARENT, 2, 5};   // INK_SOFT on PANEL_SHADE

static const struct SpritePalette sFlyTargetIconsSpritePalette =
{
    .data = sFlyTargetIcons_Pal,
    .tag = TAG_FLY_ICON
};

static const mapsec_u16_t sRedOutlineFlyDestinations[][2] =
{
    {
        FLAG_LANDMARK_BATTLE_FRONTIER,
        MAPSEC_BATTLE_FRONTIER
    },
    {
        -1,
        MAPSEC_NONE
    }
};

static const struct OamData sFlyDestIcon_OamData =
{
    .shape = SPRITE_SHAPE(8x8),
    .size = SPRITE_SIZE(8x8),
    .priority = 2
};

static const union AnimCmd sFlyDestIcon_Anim_8x8CanFly[] =
{
    ANIMCMD_FRAME( 0, 5),
    ANIMCMD_END
};

static const union AnimCmd sFlyDestIcon_Anim_16x8CanFly[] =
{
    ANIMCMD_FRAME( 1, 5),
    ANIMCMD_END
};

static const union AnimCmd sFlyDestIcon_Anim_8x16CanFly[] =
{
    ANIMCMD_FRAME( 3, 5),
    ANIMCMD_END
};

static const union AnimCmd sFlyDestIcon_Anim_8x8CantFly[] =
{
    ANIMCMD_FRAME( 5, 5),
    ANIMCMD_END
};

static const union AnimCmd sFlyDestIcon_Anim_16x8CantFly[] =
{
    ANIMCMD_FRAME( 6, 5),
    ANIMCMD_END
};

static const union AnimCmd sFlyDestIcon_Anim_8x16CantFly[] =
{
    ANIMCMD_FRAME( 8, 5),
    ANIMCMD_END
};

// Only used by Battle Frontier
static const union AnimCmd sFlyDestIcon_Anim_RedOutline[] =
{
    ANIMCMD_FRAME(10, 5),
    ANIMCMD_END
};

static const union AnimCmd *const sFlyDestIcon_Anims[] =
{
    [SPRITE_SHAPE(8x8)]       = sFlyDestIcon_Anim_8x8CanFly,
    [SPRITE_SHAPE(16x8)]      = sFlyDestIcon_Anim_16x8CanFly,
    [SPRITE_SHAPE(8x16)]      = sFlyDestIcon_Anim_8x16CanFly,
    [SPRITE_SHAPE(8x8)  + 3]  = sFlyDestIcon_Anim_8x8CantFly,
    [SPRITE_SHAPE(16x8) + 3]  = sFlyDestIcon_Anim_16x8CantFly,
    [SPRITE_SHAPE(8x16) + 3]  = sFlyDestIcon_Anim_8x16CantFly,
    [FLYDESTICON_RED_OUTLINE] = sFlyDestIcon_Anim_RedOutline
};

static const struct SpriteTemplate sFlyDestIconSpriteTemplate =
{
    .tileTag = TAG_FLY_ICON,
    .paletteTag = TAG_FLY_ICON,
    .oam = &sFlyDestIcon_OamData,
    .anims = sFlyDestIcon_Anims,
};

void InitRegionMap(struct RegionMap *regionMap, bool8 zoomed)
{
    InitRegionMapData(regionMap, NULL, zoomed);
    while (LoadRegionMapGfx());
}

void InitRegionMapData(struct RegionMap *regionMap, const struct BgTemplate *template, bool8 zoomed)
{
    sRegionMap = regionMap;
    sOrchidMapV2 = FALSE;
    sRegionMap->initStep = 0;
    sRegionMap->zoomed = zoomed;
    sRegionMap->inputCallback = zoomed == TRUE ? ProcessRegionMapInput_Zoomed : ProcessRegionMapInput_Full;
    if (template != NULL)
    {
        sRegionMap->bgNum = template->bg;
        sRegionMap->charBaseIdx = template->charBaseIndex;
        sRegionMap->mapBaseIdx = template->mapBaseIndex;
        sRegionMap->bgManaged = TRUE;
    }
    else
    {
        sRegionMap->bgNum = 2;
        sRegionMap->charBaseIdx = 2;
        sRegionMap->mapBaseIdx = 28;
        sRegionMap->bgManaged = FALSE;
    }
}

void ShowRegionMapForPokedexAreaScreen(struct RegionMap *regionMap)
{
    sRegionMap = regionMap;
    InitMapBasedOnPlayerLocation();
    sRegionMap->playerIconSpritePosX = sRegionMap->cursorPosX;
    sRegionMap->playerIconSpritePosY = sRegionMap->cursorPosY;
}

// Orchid: phone MAP L/R shows the other region. The override only changes what is drawn and which
// cursor grid / places are used; the player's own region (GetCurrentRegion) is untouched.
static enum RegionMapType GetViewedRegionMapType(void)
{
    if (sViewedRegionMapType != 0)
        return sViewedRegionMapType - 1;
    return GetRegionMapType(gMapHeader.regionMapSectionId);
}

void RegionMap_SetViewedRegionMapType(enum RegionMapType type)
{
    sViewedRegionMapType = type + 1;
}

void RegionMap_ClearViewedRegionMapType(void)
{
    sViewedRegionMapType = 0;
}

enum RegionMapType RegionMap_GetViewedRegionMapType(void)
{
    return GetViewedRegionMapType();
}

bool32 RegionMap_IsViewingOtherRegion(void)
{
    return GetViewedRegionMapType() != GetRegionMapType(gMapHeader.regionMapSectionId);
}

bool8 LoadRegionMapGfx(void)
{
    enum RegionMapType regionMapType;
    switch (sRegionMap->initStep)
    {
    case 0:
        regionMapType = GetViewedRegionMapType();
        if (sRegionMap->bgManaged)
            DecompressAndCopyTileDataToVram(sRegionMap->bgNum, gRegionMapInfos[regionMapType].regionMapGfx, 0, 0, 0);
        else
            DecompressDataWithHeaderVram(gRegionMapInfos[regionMapType].regionMapGfx, (u16 *)BG_CHAR_ADDR(2));
        break;
    case 1:
        regionMapType = GetViewedRegionMapType();
        if (sRegionMap->bgManaged)
        {
            if (!FreeTempTileDataBuffersIfPossible())
                DecompressAndCopyTileDataToVram(sRegionMap->bgNum, gRegionMapInfos[regionMapType].regionMapTilemap, 0, 0, 1);
        }
        else
        {
            DecompressDataWithHeaderVram(gRegionMapInfos[regionMapType].regionMapTilemap, (u16 *)BG_SCREEN_ADDR(28));
        }
        break;
    case 2:
        regionMapType = GetViewedRegionMapType();
        if (!FreeTempTileDataBuffersIfPossible())
            LoadPalette(gRegionMapInfos[regionMapType].regionMapPalette, BG_PLTT_ID(7), 3 * PLTT_SIZE_4BPP);
        break;
    case 3:
        DecompressDataWithHeaderWram(sRegionMapCursorSmallGfxLZ, sRegionMap->cursorSmallImage);
        break;
    case 4:
        DecompressDataWithHeaderWram(sRegionMapCursorLargeGfxLZ, sRegionMap->cursorLargeImage);
        break;
    case 5:
        InitMapBasedOnPlayerLocation();
        sRegionMap->playerIconSpritePosX = sRegionMap->cursorPosX;
        sRegionMap->playerIconSpritePosY = sRegionMap->cursorPosY;
        sRegionMap->mapSecId = CorrectSpecialMapSecId_Internal(sRegionMap->mapSecId);
        sRegionMap->mapSecType = GetMapsecType(sRegionMap->mapSecId);
        GetMapName(sRegionMap->mapSecName, sRegionMap->mapSecId, MAP_NAME_LENGTH);
        break;
    case 6:
        if (sRegionMap->zoomed == FALSE)
        {
            CalcZoomScrollParams(0, 0, 0, 0, 0x100, 0x100, 0);
        }
        else
        {
            sRegionMap->scrollX = sRegionMap->cursorPosX * 8 - 0x34;
            sRegionMap->scrollY = sRegionMap->cursorPosY * 8 - 0x44;
            sRegionMap->zoomedCursorPosX = sRegionMap->cursorPosX;
            sRegionMap->zoomedCursorPosY = sRegionMap->cursorPosY;
            CalcZoomScrollParams(sRegionMap->scrollX, sRegionMap->scrollY, 0x38, 0x48, 0x80, 0x80, 0);
        }
        break;
    case 7:
        GetPositionOfCursorWithinMapSec();
        UpdateRegionMapVideoRegs();
        sRegionMap->cursorSprite = NULL;
        sRegionMap->playerIconSprite = NULL;
        sRegionMap->cursorMovementFrameCounter = 0;
        sRegionMap->blinkPlayerIcon = FALSE;
        if (sRegionMap->bgManaged)
        {
            SetBgAttribute(sRegionMap->bgNum, BG_ATTR_SCREENSIZE, 2);
            SetBgAttribute(sRegionMap->bgNum, BG_ATTR_CHARBASEINDEX, sRegionMap->charBaseIdx);
            SetBgAttribute(sRegionMap->bgNum, BG_ATTR_MAPBASEINDEX, sRegionMap->mapBaseIdx);
            SetBgAttribute(sRegionMap->bgNum, BG_ATTR_WRAPAROUND, 1);
            SetBgAttribute(sRegionMap->bgNum, BG_ATTR_PALETTEMODE, 1);
        }
        sRegionMap->initStep++;
        return FALSE;
    default:
        return FALSE;
    }
    sRegionMap->initStep++;
    return TRUE;
}

void BlendRegionMap(u16 color, u32 coeff)
{
    BlendPalettes(0x380, coeff, color);
    CpuCopy16(&gPlttBufferFaded[BG_PLTT_ID(7)], &gPlttBufferUnfaded[BG_PLTT_ID(7)], 3 * PLTT_SIZE_4BPP);
}

void FreeRegionMapIconResources(void)
{
    RegionMap_FreeOrchidMapV2();
    if (sRegionMap->cursorSprite != NULL)
    {
        DestroySprite(sRegionMap->cursorSprite);
        FreeSpriteTilesByTag(sRegionMap->cursorTileTag);
        FreeSpritePaletteByTag(sRegionMap->cursorPaletteTag);
    }
    if (sRegionMap->playerIconSprite != NULL)
    {
        DestroySprite(sRegionMap->playerIconSprite);
        FreeSpriteTilesByTag(sRegionMap->playerIconTileTag);
        FreeSpritePaletteByTag(sRegionMap->playerIconPaletteTag);
    }
}

u8 DoRegionMapInputCallback(void)
{
    return sRegionMap->inputCallback();
}

static u8 ProcessRegionMapInput_Full(void)
{
    u8 input;

    input = MAP_INPUT_NONE;
    sRegionMap->cursorDeltaX = 0;
    sRegionMap->cursorDeltaY = 0;
    if (JOY_HELD(DPAD_UP) && sRegionMap->cursorPosY > MAPCURSOR_Y_MIN)
    {
        sRegionMap->cursorDeltaY = -1;
        input = MAP_INPUT_MOVE_START;
    }
    if (JOY_HELD(DPAD_DOWN) && sRegionMap->cursorPosY < MAPCURSOR_Y_MAX)
    {
        sRegionMap->cursorDeltaY = +1;
        input = MAP_INPUT_MOVE_START;
    }
    if (JOY_HELD(DPAD_LEFT) && sRegionMap->cursorPosX > MAPCURSOR_X_MIN)
    {
        sRegionMap->cursorDeltaX = -1;
        input = MAP_INPUT_MOVE_START;
    }
    if (JOY_HELD(DPAD_RIGHT) && sRegionMap->cursorPosX < MAPCURSOR_X_MAX)
    {
        sRegionMap->cursorDeltaX = +1;
        input = MAP_INPUT_MOVE_START;
    }
    if (JOY_NEW(A_BUTTON))
    {
        input = MAP_INPUT_A_BUTTON;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        input = MAP_INPUT_B_BUTTON;
    }
    else if (JOY_NEW(R_BUTTON))
    {
        input = MAP_INPUT_R_BUTTON;
    }
    if (input == MAP_INPUT_MOVE_START)
    {
        sRegionMap->cursorMovementFrameCounter = 4;
        sRegionMap->inputCallback = MoveRegionMapCursor_Full;
    }
    return input;
}

static u8 MoveRegionMapCursor_Full(void)
{
    mapsec_u16_t mapSecId;

    if (sRegionMap->cursorMovementFrameCounter != 0)
        return MAP_INPUT_MOVE_CONT;

    if (sRegionMap->cursorDeltaX > 0)
    {
        sRegionMap->cursorPosX++;
    }
    if (sRegionMap->cursorDeltaX < 0)
    {
        sRegionMap->cursorPosX--;
    }
    if (sRegionMap->cursorDeltaY > 0)
    {
        sRegionMap->cursorPosY++;
    }
    if (sRegionMap->cursorDeltaY < 0)
    {
        sRegionMap->cursorPosY--;
    }

    mapSecId = GetMapSecIdAt(sRegionMap->cursorPosX, sRegionMap->cursorPosY);
    sRegionMap->mapSecType = GetMapsecType(mapSecId);
    if (mapSecId != sRegionMap->mapSecId)
    {
        sRegionMap->mapSecId = mapSecId;
        GetMapName(sRegionMap->mapSecName, sRegionMap->mapSecId, MAP_NAME_LENGTH);
    }
    GetPositionOfCursorWithinMapSec();
    sRegionMap->inputCallback = ProcessRegionMapInput_Full;
    return MAP_INPUT_MOVE_END;
}

static u8 ProcessRegionMapInput_Zoomed(void)
{
    u8 input;

    input = MAP_INPUT_NONE;
    sRegionMap->zoomedCursorDeltaX = 0;
    sRegionMap->zoomedCursorDeltaY = 0;
    if (JOY_HELD(DPAD_UP) && sRegionMap->scrollY > -0x34)
    {
        sRegionMap->zoomedCursorDeltaY = -1;
        input = MAP_INPUT_MOVE_START;
    }
    if (JOY_HELD(DPAD_DOWN) && sRegionMap->scrollY < 0x3c)
    {
        sRegionMap->zoomedCursorDeltaY = +1;
        input = MAP_INPUT_MOVE_START;
    }
    if (JOY_HELD(DPAD_LEFT) && sRegionMap->scrollX > -0x2c)
    {
        sRegionMap->zoomedCursorDeltaX = -1;
        input = MAP_INPUT_MOVE_START;
    }
    if (JOY_HELD(DPAD_RIGHT) && sRegionMap->scrollX < 0xac)
    {
        sRegionMap->zoomedCursorDeltaX = +1;
        input = MAP_INPUT_MOVE_START;
    }
    if (JOY_NEW(A_BUTTON))
    {
        input = MAP_INPUT_A_BUTTON;
    }
    if (JOY_NEW(B_BUTTON))
    {
        input = MAP_INPUT_B_BUTTON;
    }
    else if (JOY_NEW(R_BUTTON))
    {
        input = MAP_INPUT_R_BUTTON;
    }
    if (input == MAP_INPUT_MOVE_START)
    {
        sRegionMap->inputCallback = MoveRegionMapCursor_Zoomed;
        sRegionMap->zoomedCursorMovementFrameCounter = 0;
    }
    return input;
}

static u8 MoveRegionMapCursor_Zoomed(void)
{
    u16 x;
    u16 y;
    mapsec_u16_t mapSecId;

    sRegionMap->scrollY += sRegionMap->zoomedCursorDeltaY;
    sRegionMap->scrollX += sRegionMap->zoomedCursorDeltaX;
    RegionMap_SetBG2XAndBG2Y(sRegionMap->scrollX, sRegionMap->scrollY);
    sRegionMap->zoomedCursorMovementFrameCounter++;
    if (sRegionMap->zoomedCursorMovementFrameCounter == 8)
    {
        x = (sRegionMap->scrollX + 0x2c) / 8 + 1;
        y = (sRegionMap->scrollY + 0x34) / 8 + 2;
        if (x != sRegionMap->zoomedCursorPosX || y != sRegionMap->zoomedCursorPosY)
        {
            sRegionMap->zoomedCursorPosX = x;
            sRegionMap->zoomedCursorPosY = y;
            mapSecId = GetMapSecIdAt(x, y);
            sRegionMap->mapSecType = GetMapsecType(mapSecId);
            if (mapSecId != sRegionMap->mapSecId)
            {
                sRegionMap->mapSecId = mapSecId;
                GetMapName(sRegionMap->mapSecName, sRegionMap->mapSecId, MAP_NAME_LENGTH);
            }
            GetPositionOfCursorWithinMapSec();
        }
        sRegionMap->zoomedCursorMovementFrameCounter = 0;
        sRegionMap->inputCallback = ProcessRegionMapInput_Zoomed;
        return MAP_INPUT_MOVE_END;
    }
    return MAP_INPUT_MOVE_CONT;
}

void SetRegionMapDataForZoom(void)
{
    if (sRegionMap->zoomed == FALSE)
    {
        sRegionMap->scrollY = 0;
        sRegionMap->scrollX = 0;
        sRegionMap->unk_040 = 0;
        sRegionMap->unk_03c = 0;
        sRegionMap->unk_060 = sRegionMap->cursorPosX * 8 - 0x34;
        sRegionMap->unk_062 = sRegionMap->cursorPosY * 8 - 0x44;
        sRegionMap->unk_044 = (sRegionMap->unk_060 << 8) / 16;
        sRegionMap->unk_048 = (sRegionMap->unk_062 << 8) / 16;
        sRegionMap->zoomedCursorPosX = sRegionMap->cursorPosX;
        sRegionMap->zoomedCursorPosY = sRegionMap->cursorPosY;
        sRegionMap->unk_04c = 0x10000;
        sRegionMap->unk_050 = -0x800;
    }
    else
    {
        sRegionMap->unk_03c = sRegionMap->scrollX * 0x100;
        sRegionMap->unk_040 = sRegionMap->scrollY * 0x100;
        sRegionMap->unk_060 = 0;
        sRegionMap->unk_062 = 0;
        sRegionMap->unk_044 = -(sRegionMap->unk_03c / 16);
        sRegionMap->unk_048 = -(sRegionMap->unk_040 / 16);
        sRegionMap->cursorPosX = sRegionMap->zoomedCursorPosX;
        sRegionMap->cursorPosY = sRegionMap->zoomedCursorPosY;
        sRegionMap->unk_04c = 0x8000;
        sRegionMap->unk_050 = 0x800;
    }
    sRegionMap->unk_06e = 0;
    FreeRegionMapCursorSprite();
    HideRegionMapPlayerIcon();
}

bool8 UpdateRegionMapZoom(void)
{
    bool8 retVal;

    if (sRegionMap->unk_06e >= 16)
    {
        return FALSE;
    }
    sRegionMap->unk_06e++;
    if (sRegionMap->unk_06e == 16)
    {
        sRegionMap->unk_044 = 0;
        sRegionMap->unk_048 = 0;
        sRegionMap->scrollX = sRegionMap->unk_060;
        sRegionMap->scrollY = sRegionMap->unk_062;
        sRegionMap->unk_04c = (sRegionMap->zoomed == FALSE) ? (128 << 8) : (256 << 8);
        sRegionMap->zoomed = !sRegionMap->zoomed;
        sRegionMap->inputCallback = (sRegionMap->zoomed == FALSE) ? ProcessRegionMapInput_Full : ProcessRegionMapInput_Zoomed;
        CreateRegionMapCursor(sRegionMap->cursorTileTag, sRegionMap->cursorPaletteTag);
        UnhideRegionMapPlayerIcon();
        retVal = FALSE;
    }
    else
    {
        sRegionMap->unk_03c += sRegionMap->unk_044;
        sRegionMap->unk_040 += sRegionMap->unk_048;
        sRegionMap->scrollX = sRegionMap->unk_03c >> 8;
        sRegionMap->scrollY = sRegionMap->unk_040 >> 8;
        sRegionMap->unk_04c += sRegionMap->unk_050;
        if ((sRegionMap->unk_044 < 0 && sRegionMap->scrollX < sRegionMap->unk_060) || (sRegionMap->unk_044 > 0 && sRegionMap->scrollX > sRegionMap->unk_060))
        {
            sRegionMap->scrollX = sRegionMap->unk_060;
            sRegionMap->unk_044 = 0;
        }
        if ((sRegionMap->unk_048 < 0 && sRegionMap->scrollY < sRegionMap->unk_062) || (sRegionMap->unk_048 > 0 && sRegionMap->scrollY > sRegionMap->unk_062))
        {
            sRegionMap->scrollY = sRegionMap->unk_062;
            sRegionMap->unk_048 = 0;
        }
        if (sRegionMap->zoomed == FALSE)
        {
            if (sRegionMap->unk_04c < (128 << 8))
            {
                sRegionMap->unk_04c = (128 << 8);
                sRegionMap->unk_050 = 0;
            }
        }
        else
        {
            if (sRegionMap->unk_04c > (256 << 8))
            {
                sRegionMap->unk_04c = (256 << 8);
                sRegionMap->unk_050 = 0;
            }
        }
        retVal = TRUE;
    }
    CalcZoomScrollParams(sRegionMap->scrollX, sRegionMap->scrollY, 0x38, 0x48, sRegionMap->unk_04c >> 8, sRegionMap->unk_04c >> 8, 0);
    return retVal;
}

static void CalcZoomScrollParams(s16 scrollX, s16 scrollY, s16 c, s16 d, u16 e, u16 f, u8 rotation)
{
    s32 var1;
    s32 var2;
    s32 var3;
    s32 var4;

    sRegionMap->bg2pa = e * gSineTable[rotation + 64] >> 8;
    sRegionMap->bg2pc = e * -gSineTable[rotation] >> 8;
    sRegionMap->bg2pb = f * gSineTable[rotation] >> 8;
    sRegionMap->bg2pd = f * gSineTable[rotation + 64] >> 8;

    var1 = (scrollX << 8) + (c << 8);
    var2 = d * sRegionMap->bg2pb + sRegionMap->bg2pa * c;
    sRegionMap->bg2x = var1 - var2;

    var3 = (scrollY << 8) + (d << 8);
    var4 = sRegionMap->bg2pd * d + sRegionMap->bg2pc * c;
    sRegionMap->bg2y = var3 - var4;

    sRegionMap->needUpdateVideoRegs = TRUE;
}

static void RegionMap_SetBG2XAndBG2Y(s16 x, s16 y)
{
    sRegionMap->bg2x = (x << 8) + 0x1c00;
    sRegionMap->bg2y = (y << 8) + 0x2400;
    sRegionMap->needUpdateVideoRegs = TRUE;
}

void UpdateRegionMapVideoRegs(void)
{
    if (sRegionMap->needUpdateVideoRegs)
    {
        SetGpuReg(REG_OFFSET_BG2PA, sRegionMap->bg2pa);
        SetGpuReg(REG_OFFSET_BG2PB, sRegionMap->bg2pb);
        SetGpuReg(REG_OFFSET_BG2PC, sRegionMap->bg2pc);
        SetGpuReg(REG_OFFSET_BG2PD, sRegionMap->bg2pd);
        SetGpuReg(REG_OFFSET_BG2X_L, sRegionMap->bg2x);
        SetGpuReg(REG_OFFSET_BG2X_H, sRegionMap->bg2x >> 16);
        SetGpuReg(REG_OFFSET_BG2Y_L, sRegionMap->bg2y);
        SetGpuReg(REG_OFFSET_BG2Y_H, sRegionMap->bg2y >> 16);
        sRegionMap->needUpdateVideoRegs = FALSE;
    }
}

void PokedexAreaScreen_UpdateRegionMapVariablesAndVideoRegs(s16 x, s16 y)
{
    CalcZoomScrollParams(x, y, 0x38, 0x48, 0x100, 0x100, 0);
    UpdateRegionMapVideoRegs();
    if (sRegionMap->playerIconSprite != NULL)
    {
        sRegionMap->playerIconSprite->x2 = -x;
        sRegionMap->playerIconSprite->y2 = -y;
    }
}

// Wavebreak Voyages: which voyage region map a section belongs to (REGION_MAP_COUNT = not a voyage section).
// The sections keep REGION_TOSA as their region (music, evolution, daycare); only the map differs.
static enum RegionMapType GetVoyageRegionMapType(u32 mapSecId)
{
    switch (mapSecId)
    {
    case MAPSEC_ONE_ISLAND:
    case MAPSEC_TWO_ISLAND:
    case MAPSEC_THREE_ISLAND:
    case MAPSEC_KINDLE_ROAD:
    case MAPSEC_TREASURE_BEACH:
    case MAPSEC_CAPE_BRINK:
    case MAPSEC_BOND_BRIDGE:
    case MAPSEC_THREE_ISLE_PORT:
    case MAPSEC_TIN_SHRINE:
    case MAPSEC_MAGMA_PASS:
    case MAPSEC_MT_EMBER:
    case MAPSEC_BERRY_FOREST:
    case MAPSEC_EMBER_SPA:
    case MAPSEC_ONE_TWO_STRAIT:
    case MAPSEC_TWO_THREE_STRAIT:
        return REGION_MAP_SEVII123;
    case MAPSEC_FOUR_ISLAND:
    case MAPSEC_FIVE_ISLAND:
    case MAPSEC_FIVE_ISLE_MEADOW:
    case MAPSEC_FIVE_RESORT_GORGEOUS:
    case MAPSEC_FIVE_WATER_LABYRINTH:
    case MAPSEC_MEMORIAL_PILLAR:
    case MAPSEC_ICEFALL_CAVE:
    case MAPSEC_ROCKET_WAREHOUSE:
    case MAPSEC_LOST_CAVE:
    case MAPSEC_FOUR_FIVE_STRAIT:
        return REGION_MAP_SEVII45;
    case MAPSEC_SIX_ISLAND:
    case MAPSEC_SEVEN_ISLAND:
    case MAPSEC_WATER_PATH:
    case MAPSEC_RUIN_VALLEY:
    case MAPSEC_SIX_GREEN_PATH:
    case MAPSEC_SIX_OUTCAST_ISLAND:
    case MAPSEC_TRAINER_TOWER:
    case MAPSEC_TRAINER_TOWER_2:
    case MAPSEC_CANYON_ENTRANCE:
    case MAPSEC_SEVAULT_CANYON:
    case MAPSEC_TANOBY_RUINS:
    case MAPSEC_DOTTED_HOLE:
    case MAPSEC_PATTERN_BUSH:
    case MAPSEC_ALTERING_CAVE_FRLG:
    case MAPSEC_TANOBY_CHAMBERS:
    case MAPSEC_TANOBY_KEY:
    case MAPSEC_MONEAN_CHAMBER:
    case MAPSEC_LIPTOO_CHAMBER:
    case MAPSEC_WEEPTH_CHAMBER:
    case MAPSEC_DILFORD_CHAMBER:
    case MAPSEC_SCUFIB_CHAMBER:
    case MAPSEC_RIXY_CHAMBER:
    case MAPSEC_VIAPOIS_CHAMBER:
    case MAPSEC_SOVAL_TRENCH:
    case MAPSEC_NINE_ISLAND:
    case MAPSEC_NAVEL_ROCK:
    case MAPSEC_EIGHT_ISLAND:
    case MAPSEC_ABYSSAL_RUINS:
    case MAPSEC_BRONZE_SHRINE:
    case MAPSEC_SIX_SEVEN_STRAIT:
        return REGION_MAP_SEVII67;
    case MAPSEC_EON_ISLAND:
        return REGION_MAP_EON;
    case MAPSEC_HOLON_VILLAGE:
    case MAPSEC_MIRAGE_FOREST:
    case MAPSEC_RESEARCH_TOWER:
    case MAPSEC_HOLON_LAKE:
    case MAPSEC_ASHFALL_CAVE:   // Orchid G15: inside Mirage Forest's volcano
    case MAPSEC_FARAWAY_ISLAND: // Orchid G18: the Faraway Forest, hidden in Mirage Forest (no spot of its own)
        return REGION_MAP_HOLON;
    case MAPSEC_NEWMOON_ISLAND:
    case MAPSEC_FULLMOON_ISLAND:
        return REGION_MAP_SINNOH;
    default:
        return REGION_MAP_COUNT;
    }
}

bool32 IsSeviiMapSec(u32 mapSecId)
{
    enum RegionMapType type = GetVoyageRegionMapType(mapSecId);
    return type == REGION_MAP_SEVII123 || type == REGION_MAP_SEVII45 || type == REGION_MAP_SEVII67;
}

enum RegionMapType GetRegionMapType(u32 mapSecId)
{
    enum RegionMapType voyage = GetVoyageRegionMapType(mapSecId);

    if (voyage != REGION_MAP_COUNT)
        return voyage;
    switch (GetRegionForSectionId(mapSecId))
    {
    case REGION_TIKSI:
        return REGION_MAP_TIKSI;
    case REGION_KANTO:
        switch (GetKantoSubregion(mapSecId))
        {
        case KANTO_SUBREGION_SEVII123:
            return REGION_MAP_SEVII123;
        case KANTO_SUBREGION_SEVII45:
            return REGION_MAP_SEVII45;
        case KANTO_SUBREGION_SEVII67:
            return REGION_MAP_SEVII67;
        case KANTO_SUBREGION_KANTO:
        default:
            return REGION_MAP_KANTO;
        }
    case REGION_HOENN:
    default:
        return REGION_MAP_HOENN;
    }
}

static mapsec_u16_t GetMapSecIdAt(u16 x, u16 y)
{
    if (y < MAPCURSOR_Y_MIN || y > MAPCURSOR_Y_MAX || x < MAPCURSOR_X_MIN || x > MAPCURSOR_X_MAX)
    {
        return MAPSEC_NONE;
    }
    y -= MAPCURSOR_Y_MIN;
    x -= MAPCURSOR_X_MIN;

    switch (GetViewedRegionMapType())
    {
    case REGION_MAP_TIKSI:
        return sRegionMapSections_Tiksi[y][x];
    case REGION_MAP_SEVII123:
        return sRegionMapSections_Sevii123[y][x];
    case REGION_MAP_SEVII45:
        return sRegionMapSections_Sevii45[y][x];
    case REGION_MAP_SEVII67:
        return sRegionMapSections_Sevii67[y][x];
    case REGION_MAP_KANTO:
        return sRegionMapSections_Kanto[y][x];
    case REGION_MAP_EON:
        return sRegionMapSections_Eon[y][x];
    case REGION_MAP_HOLON:
        return sRegionMapSections_Holon[y][x];
    case REGION_MAP_SINNOH:
        return sRegionMapSections_Sinnoh[y][x];
    case REGION_MAP_HOENN:
    default:
        return sRegionMap_MapSectionLayout[y][x];
    }
}

// Orchid: the name of the region the player is in, for map headers and the Rotom Phone
const u8 *GetRegionMapRegionName(void)
{
    switch (GetViewedRegionMapType())
    {
    case REGION_MAP_TIKSI:
        return COMPOUND_STRING("TIKSI");
    case REGION_MAP_SEVII123:
    case REGION_MAP_SEVII45:
    case REGION_MAP_SEVII67:
        return COMPOUND_STRING("SEVII ISLANDS");
    case REGION_MAP_EON:
        return COMPOUND_STRING("EON ISLAND");
    case REGION_MAP_HOLON:
        return COMPOUND_STRING("HOLON");
    case REGION_MAP_SINNOH:
        return COMPOUND_STRING("SINNOH");
    default:
        return COMPOUND_STRING("TOSA");
    }
}

// Wavebreak Voyages: the Sevii cluster shown, right-aligned in the MAP header (NULL = none)
const u8 *GetRegionMapSubAreaName(void)
{
    switch (GetViewedRegionMapType())
    {
    case REGION_MAP_SEVII123:
        return COMPOUND_STRING("ISLES 1-3");
    case REGION_MAP_SEVII45:
        return COMPOUND_STRING("ISLES 4-5");
    case REGION_MAP_SEVII67:
        return COMPOUND_STRING("ISLES 6-9");
    default:
        return NULL;
    }
}

// Orchid: where the cursor / player head goes when the current section has no cell on its region's map
static mapsec_u16_t GetRegionMapFallbackMapSec(void)
{
    switch (GetViewedRegionMapType())
    {
    case REGION_MAP_TIKSI:
        return MAPSEC_FURONG_VILLAGE;   // where the ferry from Tosa lands (export_region_map_tiksi.py FALLBACK)
    case REGION_MAP_SEVII123:
        return MAPSEC_ONE_ISLAND;       // voyages: where the Sailor / ferry lands
    case REGION_MAP_SEVII45:
        return MAPSEC_FOUR_ISLAND;
    case REGION_MAP_SEVII67:
        return MAPSEC_SEVEN_ISLAND;
    case REGION_MAP_EON:
        return MAPSEC_EON_ISLAND;
    case REGION_MAP_HOLON:
        return MAPSEC_MIRAGE_FOREST;
    case REGION_MAP_SINNOH:
        return MAPSEC_NEWMOON_ISLAND;
    default:
        return MAPSEC_TOSA_PORT;
    }
}

static void InitMapBasedOnPlayerLocation(void)
{
    const struct MapHeader *mapHeader;
    u16 mapWidth;
    u16 mapHeight;
    u16 x;
    u16 y;
    u16 dimensionScale;
    u16 xOnMap;
    struct WarpData *warp;

    if (RegionMap_IsViewingOtherRegion())
    {
        sRegionMap->mapSecId = GetRegionMapFallbackMapSec();
        sRegionMap->cursorPosX = gRegionMapEntries[sRegionMap->mapSecId].x + MAPCURSOR_X_MIN;
        sRegionMap->cursorPosY = gRegionMapEntries[sRegionMap->mapSecId].y + MAPCURSOR_Y_MIN;
        return;
    }

    // Orchid: the S.S. Tidal's maps are Tycoon Choi's ship now, and it never leaves Tosa Port
    switch (GetMapTypeByGroupAndId(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum))
    {
    default:
    case MAP_TYPE_TOWN:
    case MAP_TYPE_CITY:
    case MAP_TYPE_ROUTE:
    case MAP_TYPE_UNDERWATER:
    case MAP_TYPE_OCEAN_ROUTE:
        sRegionMap->mapSecId = gMapHeader.regionMapSectionId;
        sRegionMap->playerIsInCave = FALSE;
        mapWidth = gMapHeader.mapLayout->width;
        mapHeight = gMapHeader.mapLayout->height;
        x = gSaveBlock1Ptr->pos.x;
        y = gSaveBlock1Ptr->pos.y;
        if (sRegionMap->mapSecId == MAPSEC_UNDERWATER_SEAFLOOR_CAVERN || sRegionMap->mapSecId == MAPSEC_UNDERWATER_MARINE_CAVE)
            sRegionMap->playerIsInCave = TRUE;
        break;
    case MAP_TYPE_UNDERGROUND:
    case MAP_TYPE_UNKNOWN:
        if (gMapHeader.allowEscaping)
        {
            mapHeader = Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->escapeWarp.mapGroup, gSaveBlock1Ptr->escapeWarp.mapNum);
            sRegionMap->mapSecId = mapHeader->regionMapSectionId;
            sRegionMap->playerIsInCave = TRUE;
            mapWidth = mapHeader->mapLayout->width;
            mapHeight = mapHeader->mapLayout->height;
            x = gSaveBlock1Ptr->escapeWarp.x;
            y = gSaveBlock1Ptr->escapeWarp.y;
        }
        else
        {
            sRegionMap->mapSecId = gMapHeader.regionMapSectionId;
            sRegionMap->playerIsInCave = TRUE;
            mapWidth = 1;
            mapHeight = 1;
            x = 1;
            y = 1;
        }
        break;
    case MAP_TYPE_SECRET_BASE:
        mapHeader = Overworld_GetMapHeaderByGroupAndId((u16)gSaveBlock1Ptr->dynamicWarp.mapGroup, (u16)gSaveBlock1Ptr->dynamicWarp.mapNum);
        sRegionMap->mapSecId = mapHeader->regionMapSectionId;
        sRegionMap->playerIsInCave = TRUE;
        mapWidth = mapHeader->mapLayout->width;
        mapHeight = mapHeader->mapLayout->height;
        x = gSaveBlock1Ptr->dynamicWarp.x;
        y = gSaveBlock1Ptr->dynamicWarp.y;
        break;
    case MAP_TYPE_INDOOR:
        sRegionMap->mapSecId = gMapHeader.regionMapSectionId;
        if (sRegionMap->mapSecId != MAPSEC_DYNAMIC)
        {
            warp = &gSaveBlock1Ptr->escapeWarp;
            mapHeader = Overworld_GetMapHeaderByGroupAndId(warp->mapGroup, warp->mapNum);
        }
        else
        {
            warp = &gSaveBlock1Ptr->dynamicWarp;
            mapHeader = Overworld_GetMapHeaderByGroupAndId(warp->mapGroup, warp->mapNum);
            sRegionMap->mapSecId = mapHeader->regionMapSectionId;
        }

        if (IsPlayerInAquaHideout(sRegionMap->mapSecId))
            sRegionMap->playerIsInCave = TRUE;
        else
            sRegionMap->playerIsInCave = FALSE;

        mapWidth = mapHeader->mapLayout->width;
        mapHeight = mapHeader->mapLayout->height;
        x = warp->x;
        y = warp->y;
        break;
    }

    xOnMap = x;

    // Orchid: vanilla Hoenn / unused Kanto sections have no cell on the Tosa / Tiksi map (width/height 0,
    // see dev_scripts/orchid_ui/export_region_map*.py); show the cursor on the region's fallback place.
    if (gRegionMapEntries[sRegionMap->mapSecId].width == 0 || gRegionMapEntries[sRegionMap->mapSecId].height == 0)
    {
        sRegionMap->mapSecId = GetRegionMapFallbackMapSec();
        mapWidth = mapHeight = 1;
        x = y = 0;
    }

    dimensionScale = mapWidth / gRegionMapEntries[sRegionMap->mapSecId].width;
    if (dimensionScale == 0)
    {
        dimensionScale = 1;
    }
    x /= dimensionScale;
    if (x >= gRegionMapEntries[sRegionMap->mapSecId].width)
    {
        x = gRegionMapEntries[sRegionMap->mapSecId].width - 1;
    }

    dimensionScale = mapHeight / gRegionMapEntries[sRegionMap->mapSecId].height;
    if (dimensionScale == 0)
    {
        dimensionScale = 1;
    }
    y /= dimensionScale;
    if (y >= gRegionMapEntries[sRegionMap->mapSecId].height)
    {
        y = gRegionMapEntries[sRegionMap->mapSecId].height - 1;
    }

    switch (sRegionMap->mapSecId)
    {
    case MAPSEC_ROUTE_114:
        if (y != 0)
            x = 0;
        break;
    case MAPSEC_ROUTE_126:
    case MAPSEC_UNDERWATER_126:
        x = 0;
        if (gSaveBlock1Ptr->pos.x > 32)
            x++;
        if (gSaveBlock1Ptr->pos.x > 51)
            x++;

        y = 0;
        if (gSaveBlock1Ptr->pos.y > 37)
            y++;
        if (gSaveBlock1Ptr->pos.y > 56)
            y++;
        break;
    case MAPSEC_ROUTE_121:
        x = 0;
        if (xOnMap > 14)
            x++;
        if (xOnMap > 28)
            x++;
        if (xOnMap > 54)
            x++;
        break;
    case MAPSEC_UNDERWATER_MARINE_CAVE:
        GetMarineCaveCoords(&sRegionMap->cursorPosX, &sRegionMap->cursorPosY);
        return;
    case MAPSEC_ONE_TWO_STRAIT:
    case MAPSEC_TWO_THREE_STRAIT:
    case MAPSEC_FOUR_FIVE_STRAIT:
    case MAPSEC_SIX_SEVEN_STRAIT:
        // Wavebreak Voyages: the straits are L-shaped / long on the map; follow the cell list instead of the bbox
        {
            u32 i, progress, idx;
            for (i = 0; i < ARRAY_COUNT(sVoyageStraitCells); i++)
            {
                const struct VoyageStraitCells *s = &sVoyageStraitCells[i];
                if (s->mapsec != sRegionMap->mapSecId || mapWidth == 0 || mapHeight == 0)
                    continue;
                progress = (gSaveBlock1Ptr->pos.x * 256) / mapWidth;
                if (s->diagonal)
                    progress = (progress + (gSaveBlock1Ptr->pos.y * 256) / mapHeight) / 2;
                // Sevii sea routes: where a strait is two maps, each takes its share of the cells, by how long it takes to cross
                {
                    static const struct { u16 map; u8 start, span, diagonal; } sTwoMapStraits[] = {
                        {MAP_SEVII_SEA_ROUTE_C, 0, 133, TRUE}, {MAP_UNDERWATER_SEVII_SEA_ROUTE_C, 0, 133, TRUE},
                        {MAP_SEVII_SEA_ROUTE_C2, 133, 123, FALSE}, {MAP_UNDERWATER_SEVII_SEA_ROUTE_C2, 133, 123, FALSE},
                        {MAP_SEVII_SEA_ROUTE_D2, 0, 135, FALSE}, {MAP_UNDERWATER_SEVII_SEA_ROUTE_D2, 0, 135, FALSE},
                        {MAP_SEVII_SEA_ROUTE_D, 135, 121, FALSE},
                    };
                    u32 j, here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
                    for (j = 0; j < ARRAY_COUNT(sTwoMapStraits); j++)
                    {
                        if (sTwoMapStraits[j].map != here)
                            continue;
                        progress = (gSaveBlock1Ptr->pos.x * 256) / mapWidth;
                        if (sTwoMapStraits[j].diagonal)
                            progress = (progress + (gSaveBlock1Ptr->pos.y * 256) / mapHeight) / 2;
                        progress = sTwoMapStraits[j].start + progress * sTwoMapStraits[j].span / 256;
                        break;
                    }
                }
                idx = (progress * s->count) / 256;
                if (idx >= s->count)
                    idx = s->count - 1;
                sRegionMap->cursorPosX = s->cells[idx][0] + MAPCURSOR_X_MIN;
                sRegionMap->cursorPosY = s->cells[idx][1] + MAPCURSOR_Y_MIN;
                return;
            }
        }
        break;
    }
    sRegionMap->cursorPosX = gRegionMapEntries[sRegionMap->mapSecId].x + x + MAPCURSOR_X_MIN;
    sRegionMap->cursorPosY = gRegionMapEntries[sRegionMap->mapSecId].y + y + MAPCURSOR_Y_MIN;
}

// Battle Resort is shut until the Battle Park opens, even for a save that has been there already (see CorralCity/scripts.pory)
static bool32 CanFlyToLocation(u32 mapsec, u32 visitedFlag)
{
    if (mapsec == MAPSEC_BATTLE_RESORT && !FlagGet(FLAG_TEAM_TORRENT_FINISHED))
        return FALSE;
    return FlagGet(visitedFlag);
}

static u8 GetMapsecType(mapsec_u16_t mapSecId)
{
    switch (mapSecId)
    {
    case MAPSEC_NONE:
        return MAPSECTYPE_NONE;
    case MAPSEC_TOSA_PORT:
        return FlagGet(FLAG_VISITED_TOSA_PORT) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_OLDALE_TOWN:
        return FlagGet(FLAG_VISITED_TELOK_TOWN) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_DEWFORD_TOWN:
        return FlagGet(FLAG_VISITED_DEWFORD_TOWN) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_LAVARIDGE_TOWN:
        return FlagGet(FLAG_VISITED_LAVARIDGE_TOWN) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_FALLARBOR_TOWN:
        return FlagGet(FLAG_VISITED_FALLARBOR_TOWN) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_VERDANTURF_TOWN:
        return FlagGet(FLAG_VISITED_VERDANTURF_TOWN) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_PACIFIDLOG_TOWN:
        return FlagGet(FLAG_VISITED_PACIFIDLOG_TOWN) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_PETALBURG_CITY:
        return FlagGet(FLAG_VISITED_PETALBURG_CITY) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_SLATEPORT_CITY:
        return FlagGet(FLAG_VISITED_SLATEPORT_CITY) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_MAUVILLE_CITY:
        return FlagGet(FLAG_VISITED_MAUVILLE_CITY) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_RUSTBORO_CITY:
        return FlagGet(FLAG_VISITED_RUSTBORO_CITY) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_FORTREE_CITY:
        return FlagGet(FLAG_VISITED_FORTREE_CITY) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_LILYCOVE_CITY:
        return FlagGet(FLAG_VISITED_LILYCOVE_CITY) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_MOSSDEEP_CITY:
        return FlagGet(FLAG_VISITED_MOSSDEEP_CITY) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_SOOTOPOLIS_CITY:
        return FlagGet(FLAG_VISITED_SOOTOPOLIS_CITY) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_EVER_GRANDE_CITY:
        return FlagGet(FLAG_VISITED_EVER_GRANDE_CITY) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_BATTLE_FRONTIER:
        return FlagGet(FLAG_LANDMARK_BATTLE_FRONTIER) ? MAPSECTYPE_BATTLE_FRONTIER : MAPSECTYPE_NONE;
    case MAPSEC_EON_ISLAND:     // was Southern Island; only on the Eon voyage map
        return MAPSECTYPE_ROUTE;
    case MAPSEC_HOLON_VILLAGE:  // Wavebreak Voyages: Holon's only town (Fly target on the Holon map)
        return FlagGet(FLAG_VISITED_HOLON_VILLAGE) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_BURA_CITY:
        return FlagGet(FLAG_VISITED_BURA_CITY) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_FABER_TOWN:
        return FlagGet(FLAG_VISITED_FABER_TOWN) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_PINESTAMP_TOWN:
        return FlagGet(FLAG_VISITED_PINESTAMP_TOWN) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_WAVEBREAK_TOWN:
        return FlagGet(FLAG_VISITED_WAVEBREAK_TOWN) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_POKETOPIA_GATE:
        return FlagGet(FLAG_VISITED_POKETOPIA_GATE) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_BATTLE_RESORT:
        return CanFlyToLocation(MAPSEC_BATTLE_RESORT, FLAG_VISITED_BATTLE_RESORT) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_TANGLYN_TOWN:   // Tiksi
        return FlagGet(FLAG_VISITED_TANGLYN_TOWN) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_DRAKE_BASE_CAMP:   // Tiksi
        return FlagGet(FLAG_VISITED_DRAKE_BASE_CAMP) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_UBE_CITY:   // Tiksi
        return FlagGet(FLAG_VISITED_UBE_CITY) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_FURONG_VILLAGE:   // Tiksi
        return FlagGet(FLAG_VISITED_FURONG_VILLAGE) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_INDIGO_PLATEAU:
        return FlagGet(FLAG_WORLD_MAP_INDIGO_PLATEAU_EXTERIOR) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_SAFFRON_CITY:
        return FlagGet(FLAG_WORLD_MAP_SAFFRON_CITY) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_ONE_ISLAND:
        return FlagGet(FLAG_WORLD_MAP_ONE_ISLAND) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_TWO_ISLAND:
        return FlagGet(FLAG_WORLD_MAP_TWO_ISLAND) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_THREE_ISLAND:
        return FlagGet(FLAG_WORLD_MAP_THREE_ISLAND) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_FOUR_ISLAND:
        return FlagGet(FLAG_WORLD_MAP_FOUR_ISLAND) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_FIVE_ISLAND:
        return FlagGet(FLAG_WORLD_MAP_FIVE_ISLAND) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_EIGHT_ISLAND:
        return FlagGet(FLAG_VISITED_EIGHT_ISLAND) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_NINE_ISLAND:
        return FlagGet(FLAG_VISITED_NINE_ISLAND) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_SEVEN_ISLAND:
        return FlagGet(FLAG_WORLD_MAP_SEVEN_ISLAND) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_SIX_ISLAND:
        return FlagGet(FLAG_WORLD_MAP_SIX_ISLAND) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_ROUTE_4_POKECENTER:
        return FlagGet(FLAG_WORLD_MAP_ROUTE4_POKEMON_CENTER_1F) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    case MAPSEC_ROUTE_10_POKECENTER:
        return FlagGet(FLAG_WORLD_MAP_ROUTE10_POKEMON_CENTER_1F) ? MAPSECTYPE_CITY_CANFLY : MAPSECTYPE_CITY_CANTFLY;
    default:
        return MAPSECTYPE_ROUTE;
    }
}

mapsec_u16_t GetRegionMapSecIdAt(u16 x, u16 y)
{
    return GetMapSecIdAt(x, y);
}

static mapsec_u16_t CorrectSpecialMapSecId_Internal(mapsec_u16_t mapSecId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMarineCaveMapSecIds); i++)
    {
        if (sMarineCaveMapSecIds[i] == mapSecId)
        {
            return GetTerraOrMarineCaveMapSecId();
        }
    }
    for (i = 0; sRegionMap_SpecialPlaceLocations[i][0] != MAPSEC_NONE; i++)
    {
        if (sRegionMap_SpecialPlaceLocations[i][0] == mapSecId)
        {
            return sRegionMap_SpecialPlaceLocations[i][1];
        }
    }
    return mapSecId;
}

static mapsec_u16_t GetTerraOrMarineCaveMapSecId(void)
{
    s16 idx;

    idx = VarGet(VAR_ABNORMAL_WEATHER_LOCATION) - 1;

    if (idx < 0 || idx > ABNORMAL_WEATHER_LOCATIONS - 1)
        idx = 0;

    return sTerraOrMarineCaveMapSecIds[idx];
}

static void GetMarineCaveCoords(u16 *x, u16 *y)
{
    u16 idx;

    idx = VarGet(VAR_ABNORMAL_WEATHER_LOCATION);
    if (idx < MARINE_CAVE_LOCATIONS_START || idx > ABNORMAL_WEATHER_LOCATIONS)
    {
        idx = MARINE_CAVE_LOCATIONS_START;
    }
    idx -= MARINE_CAVE_LOCATIONS_START;

    *x = sMarineCaveLocationCoords[idx].x + MAPCURSOR_X_MIN;
    *y = sMarineCaveLocationCoords[idx].y + MAPCURSOR_Y_MIN;
}

// Probably meant to be an "IsPlayerInIndoorDungeon" function, but in practice it only has the one mapsec
// Additionally, because the mapsec doesnt exist in Emerald, this function always returns FALSE
static bool32 IsPlayerInAquaHideout(mapsec_u8_t mapSecId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMapSecAquaHideoutOld); i++)
    {
        if (sMapSecAquaHideoutOld[i] == mapSecId)
            return TRUE;
    }
    return FALSE;
}

mapsec_u16_t CorrectSpecialMapSecId(mapsec_u16_t mapSecId)
{
    return CorrectSpecialMapSecId_Internal(mapSecId);
}

static void GetPositionOfCursorWithinMapSec(void)
{
    u16 x;
    u16 y;
    u16 posWithinMapSec;

    if (sRegionMap->mapSecId == MAPSEC_NONE)
    {
        sRegionMap->posWithinMapSec = 0;
        return;
    }
    if (!sRegionMap->zoomed)
    {
        x = sRegionMap->cursorPosX;
        y = sRegionMap->cursorPosY;
    }
    else
    {
        x = sRegionMap->zoomedCursorPosX;
        y = sRegionMap->zoomedCursorPosY;
    }
    posWithinMapSec = 0;
    while (1)
    {
        if (x <= MAPCURSOR_X_MIN)
        {
            if (RegionMap_IsMapSecIdInNextRow(y))
            {
                y--;
                x = MAPCURSOR_X_MAX + 1;
            }
            else
            {
                break;
            }
        }
        else
        {
            x--;
            if (GetMapSecIdAt(x, y) == sRegionMap->mapSecId)
            {
                posWithinMapSec++;
            }
        }
    }
    sRegionMap->posWithinMapSec = posWithinMapSec;
}

static bool8 RegionMap_IsMapSecIdInNextRow(u16 y)
{
    u16 x;

    if (y-- == 0)
    {
        return FALSE;
    }
    for (x = MAPCURSOR_X_MIN; x <= MAPCURSOR_X_MAX; x++)
    {
        if (GetMapSecIdAt(x, y) == sRegionMap->mapSecId)
        {
            return TRUE;
        }
    }
    return FALSE;
}

static void SpriteCB_CursorMapFull(struct Sprite *sprite)
{
    if (sRegionMap->cursorMovementFrameCounter != 0)
    {
        sprite->x += 2 * sRegionMap->cursorDeltaX;
        sprite->y += 2 * sRegionMap->cursorDeltaY;
        sRegionMap->cursorMovementFrameCounter--;
    }
}

static void SpriteCB_CursorMapZoomed(struct Sprite *sprite)
{

}

void CreateRegionMapCursor(u16 tileTag, u16 paletteTag)
{
    u8 spriteId;
    struct SpriteTemplate template;
    struct SpritePalette palette;
    struct SpriteSheet sheet;

    palette = sRegionMapCursorSpritePalette;
    template = sRegionMapCursorSpriteTemplate;
    sheet.tag = tileTag;
    template.tileTag = tileTag;
    sRegionMap->cursorTileTag = tileTag;
    palette.tag = paletteTag;
    template.paletteTag = paletteTag;
    sRegionMap->cursorPaletteTag = paletteTag;
    if (!sRegionMap->zoomed)
    {
        sheet.data = sRegionMap->cursorSmallImage;
        sheet.size = sizeof(sRegionMap->cursorSmallImage);
        template.callback = SpriteCB_CursorMapFull;
    }
    else
    {
        sheet.data = sRegionMap->cursorLargeImage;
        sheet.size = sizeof(sRegionMap->cursorLargeImage);
        template.callback = SpriteCB_CursorMapZoomed;
    }
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&palette);
    spriteId = CreateSpriteUnchecked(&template, 56, 72, 0);
    if (spriteId != MAX_SPRITES)
    {
        sRegionMap->cursorSprite = &gSprites[spriteId];
        if (sRegionMap->zoomed == TRUE)
        {
            sRegionMap->cursorSprite->oam.size = SPRITE_SIZE(32x32);
            sRegionMap->cursorSprite->x -= 8;
            sRegionMap->cursorSprite->y -= 8;
            StartSpriteAnim(sRegionMap->cursorSprite, 1);
        }
        else
        {
            sRegionMap->cursorSprite->oam.size = SPRITE_SIZE(16x16);
            if (sOrchidMapV2)
                sRegionMap->cursorSprite->subpriority = 2;  // gold ring: over the nodes, under the head
            sRegionMap->cursorSprite->x = 8 * sRegionMap->cursorPosX + 4;
            sRegionMap->cursorSprite->y = 8 * sRegionMap->cursorPosY + 4;
        }
        sRegionMap->cursorSprite->data[1] = 2;
        sRegionMap->cursorSprite->data[2] = OBJ_PLTT_ID(IndexOfSpritePaletteTag(paletteTag)) + 1;
        sRegionMap->cursorSprite->data[3] = TRUE;
    }
}

static void FreeRegionMapCursorSprite(void)
{
    if (sRegionMap->cursorSprite != NULL)
    {
        DestroySprite(sRegionMap->cursorSprite);
        FreeSpriteTilesByTag(sRegionMap->cursorTileTag);
        FreeSpritePaletteByTag(sRegionMap->cursorPaletteTag);
    }
}

static void UNUSED SetUnkCursorSpriteData(void)
{
    sRegionMap->cursorSprite->data[3] = TRUE;
}

static void UNUSED ClearUnkCursorSpriteData(void)
{
    sRegionMap->cursorSprite->data[3] = FALSE;
}

void CreateRegionMapPlayerIcon(u16 tileTag, u16 paletteTag)
{
    u8 spriteId;
    struct SpriteSheet sheet = {sRegionMapPlayerIcon_BrendanGfx, 0x80, tileTag};
    struct SpritePalette palette = {sRegionMapPlayerIcon_BrendanPal, paletteTag};
    struct SpriteTemplate template = {tileTag, paletteTag, &sRegionMapPlayerIconOam, sRegionMapPlayerIconAnimTable, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy};

    if (IsEventIslandMapSecId(gMapHeader.regionMapSectionId) || RegionMap_IsViewingOtherRegion())
    {
        sRegionMap->playerIconSprite = NULL;    // Orchid: the player is not on the region being viewed
        return;
    }
    if (IS_FRLG && gSaveBlock2Ptr->playerGender == FEMALE)
    {
        sheet.data = sRegionMapPlayerIcon_LeafGfx;
        palette.data = sRegionMapPlayerIcon_LeafPal;
    }
    else if (gSaveBlock2Ptr->playerGender == FEMALE)
    {
        sheet.data = sRegionMapPlayerIcon_MayGfx;
        palette.data = sRegionMapPlayerIcon_MayPal;
    }
    else if (IS_FRLG)
    {
        sheet.data = sRegionMapPlayerIcon_RedGfx;
        palette.data = sRegionMapPlayerIcon_RedPal;
    }
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&palette);
    spriteId = CreateSprite(&template, 0, 0, 1);
    sRegionMap->playerIconSprite = &gSprites[spriteId];
    if (!sRegionMap->zoomed)
    {
        sRegionMap->playerIconSprite->x = sRegionMap->playerIconSpritePosX * 8 + 4;
        sRegionMap->playerIconSprite->y = sRegionMap->playerIconSpritePosY * 8 + 4;
        if (sOrchidMapV2)
        {
            sRegionMap->playerIconSprite->y -= ORCHID_MAP_HEAD_RAISE;   // the head sits on top of its node
            sRegionMap->playerIconSprite->oam.priority = 1;            // over the tube layer (BG1)
        }
        sRegionMap->playerIconSprite->callback = SpriteCB_PlayerIconMapFull;
    }
    else
    {
        sRegionMap->playerIconSprite->x = sRegionMap->playerIconSpritePosX * 16 - 0x30;
        sRegionMap->playerIconSprite->y = sRegionMap->playerIconSpritePosY * 16 - 0x42;
        sRegionMap->playerIconSprite->callback = SpriteCB_PlayerIconMapZoomed;
    }
}

static void HideRegionMapPlayerIcon(void)
{
    if (sRegionMap->playerIconSprite != NULL)
    {
        sRegionMap->playerIconSprite->invisible = TRUE;
        sRegionMap->playerIconSprite->callback = SpriteCallbackDummy;
    }
}

static void UnhideRegionMapPlayerIcon(void)
{
    if (sRegionMap->playerIconSprite != NULL)
    {
        if (sRegionMap->zoomed == TRUE)
        {
            sRegionMap->playerIconSprite->x = sRegionMap->playerIconSpritePosX * 16 - 0x30;
            sRegionMap->playerIconSprite->y = sRegionMap->playerIconSpritePosY * 16 - 0x42;
            sRegionMap->playerIconSprite->callback = SpriteCB_PlayerIconMapZoomed;
            sRegionMap->playerIconSprite->invisible = FALSE;
        }
        else
        {
            sRegionMap->playerIconSprite->x = sRegionMap->playerIconSpritePosX * 8 + 4;
            sRegionMap->playerIconSprite->y = sRegionMap->playerIconSpritePosY * 8 + 4;
            sRegionMap->playerIconSprite->x2 = 0;
            sRegionMap->playerIconSprite->y2 = 0;
            sRegionMap->playerIconSprite->callback = SpriteCB_PlayerIconMapFull;
            sRegionMap->playerIconSprite->invisible = FALSE;
        }
    }
}

#define sY       data[0]
#define sX       data[1]
#define sVisible data[2]
#define sTimer   data[7]

static void SpriteCB_PlayerIconMapZoomed(struct Sprite *sprite)
{
    sprite->x2 = -2 * sRegionMap->scrollX;
    sprite->y2 = -2 * sRegionMap->scrollY;
    sprite->sY = sprite->y + sprite->y2 + sprite->centerToCornerVecY;
    sprite->sX = sprite->x + sprite->x2 + sprite->centerToCornerVecX;
    if (sprite->sY < -8 || sprite->sY > DISPLAY_HEIGHT + 8 || sprite->sX < -8 || sprite->sX > DISPLAY_WIDTH + 8)
        sprite->sVisible = FALSE;
    else
        sprite->sVisible = TRUE;

    if (sprite->sVisible == TRUE)
        SpriteCB_PlayerIcon(sprite);
    else
        sprite->invisible = TRUE;
}

static void SpriteCB_PlayerIconMapFull(struct Sprite *sprite)
{
    SpriteCB_PlayerIcon(sprite);
}

static void SpriteCB_PlayerIcon(struct Sprite *sprite)
{
    if (sRegionMap->blinkPlayerIcon)
    {
        if (++sprite->sTimer > 16)
        {
            sprite->sTimer = 0;
            sprite->invisible = sprite->invisible ? FALSE : TRUE;
        }
    }
    else
    {
        sprite->invisible = FALSE;
    }
}

void TrySetPlayerIconBlink(void)
{
    if (sRegionMap->playerIsInCave)
        sRegionMap->blinkPlayerIcon = TRUE;
}

#undef sY
#undef sX
#undef sVisible
#undef sTimer

u8 *GetMapName(u8 *dest, mapsec_u16_t regionMapId, u16 padLength)
{
    u8 *str;
    u16 i;

    if (regionMapId == MAPSEC_SECRET_BASE)
    {
        str = GetSecretBaseMapName(dest);
    }
    else if (regionMapId < MAPSEC_NONE)
    {
        str = StringCopy(dest, gRegionMapEntries[regionMapId].name);
    }
    else
    {
        if (padLength == 0)
        {
            padLength = 18;
        }
        return StringFill(dest, CHAR_SPACE, padLength);
    }
    if (padLength != 0)
    {
        for (i = str - dest; i < padLength; i++)
        {
            *str++ = CHAR_SPACE;
        }
        *str = EOS;
    }
    return str;
}

// TODO: probably needs a better name
u8 *GetMapNameGeneric(u8 *dest, mapsec_u16_t mapSecId)
{
    switch (mapSecId)
    {
    case MAPSEC_DYNAMIC:
        return StringCopy(dest, gText_Ferry);
    case MAPSEC_SECRET_BASE:
        return StringCopy(dest, gText_SecretBase);
    default:
        return GetMapName(dest, mapSecId, 0);
    }
}

u8 *GetMapNameHandleAquaHideout(u8 *dest, mapsec_u16_t mapSecId)
{
    if (mapSecId == MAPSEC_AQUA_HIDEOUT_OLD)
        return StringCopy(dest, gText_Hideout);
    else
        return GetMapNameGeneric(dest, mapSecId);
}

static void GetMapSecDimensions(mapsec_u16_t mapSecId, u16 *x, u16 *y, u16 *width, u16 *height)
{
    *x = gRegionMapEntries[mapSecId].x;
    *y = gRegionMapEntries[mapSecId].y;
    *width = gRegionMapEntries[mapSecId].width;
    *height = gRegionMapEntries[mapSecId].height;
}

bool8 IsRegionMapZoomed(void)
{
    return sRegionMap->zoomed;
}

bool32 IsEventIslandMapSecId(mapsec_u8_t mapSecId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMapSecIdsOffMap); i++)
    {
        if (mapSecId == sMapSecIdsOffMap[i])
            return TRUE;
    }
    return FALSE;
}

void CB2_OpenFlyMap(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetGpuReg(REG_OFFSET_BG0HOFS, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS, 0);
        SetGpuReg(REG_OFFSET_BG1HOFS, 0);
        SetGpuReg(REG_OFFSET_BG1VOFS, 0);
        SetGpuReg(REG_OFFSET_BG2VOFS, 0);
        SetGpuReg(REG_OFFSET_BG2HOFS, 0);
        SetGpuReg(REG_OFFSET_BG3HOFS, 0);
        SetGpuReg(REG_OFFSET_BG3VOFS, 0);
        sFlyMap = Alloc(sizeof(*sFlyMap));
        if (sFlyMap == NULL)
        {
            SetMainCallback2(CB2_ReturnToFieldWithOpenMenu);
        }
        else
        {
            ResetPaletteFade();
            ResetSpriteData();
            FreeSpriteTileRanges();
            FreeAllSpritePalettes();
            gMain.state++;
        }
        break;
    case 1:
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(1, sFlyMapBgTemplates, ARRAY_COUNT(sFlyMapBgTemplates));
        gMain.state++;
        break;
    case 2:
        InitWindows(sFlyMapWindowTemplates);
        DeactivateAllTextPrinters();
        gMain.state++;
        break;
    case 3:
        ClearScheduledBgCopiesToVram();
        gMain.state++;
        break;
    case 4:
        InitRegionMap(&sFlyMap->regionMap, FALSE);
        RegionMap_LoadOrchidMapV2(TRUE);    // MAP v2: FLY frame, route tubes, place nodes
        CreateRegionMapCursor(TAG_CURSOR, TAG_CURSOR);
        CreateRegionMapPlayerIcon(TAG_PLAYER_ICON, TAG_PLAYER_ICON);
        sFlyMap->mapSecId = sFlyMap->regionMap.mapSecId;
        StringFill(sFlyMap->nameBuffer, CHAR_SPACE, MAP_NAME_LENGTH);
        sDrawFlyDestTextWindow = TRUE;
        DrawFlyDestTextWindow();
        gMain.state++;
        break;
    case 5:
    case 6:
        gMain.state++;
        break;
    case 7:
        {
            static const u8 sText_Fly[] = _("FLY");

            PutWindowTilemap(WIN_FLY_TITLE);
            FillWindowPixelBuffer(WIN_FLY_TITLE, PIXEL_FILL(0));
            AddTextPrinterParameterized4(WIN_FLY_TITLE, FONT_NORMAL, 23, 0, 0, 0, sFlyMapText_Label, TEXT_SKIP_DRAW, sText_Fly);
            CopyWindowToVram(WIN_FLY_TITLE, COPYWIN_GFX);
            sDrawFlyDestTextWindow = TRUE;
            DrawFlyDestTextWindow();
            ScheduleBgCopyTilemapToVram(0);
        }
        gMain.state++;
        break;
    case 8:
        // MAP v2: the place nodes replace the fly destination icons (LoadFlyDestIcons)
        gMain.state++;
        break;
    case 9:
        BlendPalettes(PALETTES_ALL, 16, 0);
        SetVBlankCallback(VBlankCB_FlyMap);
        gMain.state++;
        break;
    case 10:
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        ShowBg(0);
        ShowBg(1);
        ShowBg(2);
        SetFlyMapCallback(CB_FadeInFlyMap);
        SetMainCallback2(CB2_FlyMap);
        gMain.state++;
        break;
    }
}

static void VBlankCB_FlyMap(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_FlyMap(void)
{
    sFlyMap->callback();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
}

static void SetFlyMapCallback(void callback(void))
{
    sFlyMap->callback = callback;
    sFlyMap->state = 0;
}

// Orchid: the name goes in the tray's pill (narrow font if it would not fit), the prompt to its
// right: "Fly here?" on a town you can fly to, "FLY to where?" anywhere else.
static void DrawFlyDestTextWindow(void)
{
    static const u8 sText_FlyHere[] = _("Fly here");
    const u8 *name = sFlyMap->regionMap.mapSecName;
    u32 i;

    if (sDrawFlyDestTextWindow)
    {
        PutWindowTilemap(WIN_MAPSEC_NAME);
        PutWindowTilemap(WIN_FLY_TO_WHERE);
        sDrawFlyDestTextWindow = FALSE;
    }
    FillWindowPixelBuffer(WIN_MAPSEC_NAME, PIXEL_FILL(0));
    FillWindowPixelBuffer(WIN_FLY_TO_WHERE, PIXEL_FILL(0));
    if (sFlyMap->regionMap.mapSecType > MAPSECTYPE_NONE && sFlyMap->regionMap.mapSecType < NUM_MAPSEC_TYPES)
    {
        // vanilla subtitled destinations (Ever Grande) keep their subtitle, after the name
        for (i = 0; i < ARRAY_COUNT(sMultiNameFlyDestinations); i++)
        {
            if (sFlyMap->regionMap.mapSecId == sMultiNameFlyDestinations[i].mapSecId && FlagGet(sMultiNameFlyDestinations[i].flag))
                name = sMultiNameFlyDestinations[i].name[sFlyMap->regionMap.posWithinMapSec];
        }
        AddTextPrinterParameterized4(WIN_MAPSEC_NAME, GetFontIdToFit(name, FONT_NORMAL, 0, 116), 0, 2, 0, 0,
                                     sFlyMapText_Ink, TEXT_SKIP_DRAW, name);
    }
    // MAP v2 (mock_map.py): "Ⓐ Fly here" in the tray, only on a place you can fly to
    if (sFlyMap->regionMap.mapSecType == MAPSECTYPE_CITY_CANFLY || sFlyMap->regionMap.mapSecType == MAPSECTYPE_BATTLE_FRONTIER)
    {
        RegionMap_BlitOrchidKeypadA(WIN_FLY_TO_WHERE, 50, 10);
        AddTextPrinterParameterized4(WIN_FLY_TO_WHERE, FONT_NARROW, 62, 5, 0, 0, sFlyMapText_Soft, TEXT_SKIP_DRAW, sText_FlyHere);
    }
    RegionMap_UpdateOrchidTray();
    CopyWindowToVram(WIN_MAPSEC_NAME, COPYWIN_GFX);
    CopyWindowToVram(WIN_FLY_TO_WHERE, COPYWIN_GFX);
    ScheduleBgCopyTilemapToVram(0);
}


static void UNUSED LoadFlyDestIcons(void)
{
    struct SpriteSheet sheet;

    DecompressDataWithHeaderWram(sFlyTargetIcons_Gfx, sFlyMap->tileBuffer);
    sheet.data = sFlyMap->tileBuffer;
    sheet.size = sizeof(sFlyMap->tileBuffer);
    sheet.tag = TAG_FLY_ICON;
    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&sFlyTargetIconsSpritePalette);
    CreateFlyDestIcons();
    TryCreateRedOutlineFlyDestIcons();
}

struct FlyLocation
{
    enum RegionMapType regionMapType;
    u16 flag;
    u16 mapsec;
};

static const struct FlyLocation sFlyLocations[] =
{
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_TOSA_PORT,
        .flag = FLAG_VISITED_TOSA_PORT,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_OLDALE_TOWN,
        .flag = FLAG_VISITED_TELOK_TOWN,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_DEWFORD_TOWN,
        .flag = FLAG_VISITED_DEWFORD_TOWN,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_LAVARIDGE_TOWN,
        .flag = FLAG_VISITED_LAVARIDGE_TOWN,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_FALLARBOR_TOWN,
        .flag = FLAG_VISITED_FALLARBOR_TOWN,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_VERDANTURF_TOWN,
        .flag = FLAG_VISITED_VERDANTURF_TOWN,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_PACIFIDLOG_TOWN,
        .flag = FLAG_VISITED_PACIFIDLOG_TOWN,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_PETALBURG_CITY,
        .flag = FLAG_VISITED_PETALBURG_CITY,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_SLATEPORT_CITY,
        .flag = FLAG_VISITED_SLATEPORT_CITY,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_MAUVILLE_CITY,
        .flag = FLAG_VISITED_MAUVILLE_CITY,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_RUSTBORO_CITY,
        .flag = FLAG_VISITED_RUSTBORO_CITY,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_FORTREE_CITY,
        .flag = FLAG_VISITED_FORTREE_CITY,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_LILYCOVE_CITY,
        .flag = FLAG_VISITED_LILYCOVE_CITY,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_MOSSDEEP_CITY,
        .flag = FLAG_VISITED_MOSSDEEP_CITY,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_SOOTOPOLIS_CITY,
        .flag = FLAG_VISITED_SOOTOPOLIS_CITY,
    },
    {
        .regionMapType = REGION_MAP_HOENN,
        .mapsec = MAPSEC_EVER_GRANDE_CITY,
        .flag = FLAG_VISITED_EVER_GRANDE_CITY,
    },
    {
        .regionMapType = REGION_MAP_TIKSI,
        .mapsec = MAPSEC_TANGLYN_TOWN,
        .flag = FLAG_VISITED_TANGLYN_TOWN,
    },
    {
        .regionMapType = REGION_MAP_TIKSI,
        .mapsec = MAPSEC_DRAKE_BASE_CAMP,
        .flag = FLAG_VISITED_DRAKE_BASE_CAMP,
    },
    {
        .regionMapType = REGION_MAP_TIKSI,
        .mapsec = MAPSEC_UBE_CITY,
        .flag = FLAG_VISITED_UBE_CITY,
    },
    {
        .regionMapType = REGION_MAP_TIKSI,
        .mapsec = MAPSEC_FURONG_VILLAGE,
        .flag = FLAG_VISITED_FURONG_VILLAGE,
    },
    { .regionMapType = REGION_MAP_HOENN, .mapsec = MAPSEC_BURA_CITY,      .flag = FLAG_VISITED_BURA_CITY },
    { .regionMapType = REGION_MAP_HOENN, .mapsec = MAPSEC_FABER_TOWN,     .flag = FLAG_VISITED_FABER_TOWN },
    { .regionMapType = REGION_MAP_HOENN, .mapsec = MAPSEC_PINESTAMP_TOWN, .flag = FLAG_VISITED_PINESTAMP_TOWN },
    { .regionMapType = REGION_MAP_HOENN, .mapsec = MAPSEC_WAVEBREAK_TOWN, .flag = FLAG_VISITED_WAVEBREAK_TOWN },
    { .regionMapType = REGION_MAP_HOENN, .mapsec = MAPSEC_POKETOPIA_GATE, .flag = FLAG_VISITED_POKETOPIA_GATE },
    { .regionMapType = REGION_MAP_HOENN, .mapsec = MAPSEC_BATTLE_RESORT,  .flag = FLAG_VISITED_BATTLE_RESORT },
    { .regionMapType = REGION_MAP_HOLON, .mapsec = MAPSEC_HOLON_VILLAGE,  .flag = FLAG_VISITED_HOLON_VILLAGE },
    {
        .regionMapType = REGION_MAP_KANTO,
        .mapsec = MAPSEC_INDIGO_PLATEAU,
        .flag = FLAG_WORLD_MAP_INDIGO_PLATEAU_EXTERIOR,
    },
    {
        .regionMapType = REGION_MAP_KANTO,
        .mapsec = MAPSEC_SAFFRON_CITY,
        .flag = FLAG_WORLD_MAP_SAFFRON_CITY,
    },
    {
        .regionMapType = REGION_MAP_SEVII123,
        .mapsec = MAPSEC_ONE_ISLAND,
        .flag = FLAG_WORLD_MAP_ONE_ISLAND,
    },
    {
        .regionMapType = REGION_MAP_SEVII123,
        .mapsec = MAPSEC_TWO_ISLAND,
        .flag = FLAG_WORLD_MAP_TWO_ISLAND,
    },
    {
        .regionMapType = REGION_MAP_SEVII123,
        .mapsec = MAPSEC_THREE_ISLAND,
        .flag = FLAG_WORLD_MAP_THREE_ISLAND,
    },
    {
        .regionMapType = REGION_MAP_SEVII45,
        .mapsec = MAPSEC_FOUR_ISLAND,
        .flag = FLAG_WORLD_MAP_FOUR_ISLAND,
    },
    {
        .regionMapType = REGION_MAP_SEVII45,
        .mapsec = MAPSEC_FIVE_ISLAND,
        .flag = FLAG_WORLD_MAP_FIVE_ISLAND,
    },
    {
        .regionMapType = REGION_MAP_SEVII67,
        .mapsec = MAPSEC_SEVEN_ISLAND,
        .flag = FLAG_WORLD_MAP_SEVEN_ISLAND,
    },
    {
        .regionMapType = REGION_MAP_SEVII67,
        .mapsec = MAPSEC_SIX_ISLAND,
        .flag = FLAG_WORLD_MAP_SIX_ISLAND,
    },
    {
        .regionMapType = REGION_MAP_SEVII67,
        .mapsec = MAPSEC_NINE_ISLAND,
        .flag = FLAG_VISITED_NINE_ISLAND,
    },
    {
        .regionMapType = REGION_MAP_SEVII67,
        .mapsec = MAPSEC_EIGHT_ISLAND,
        .flag = FLAG_VISITED_EIGHT_ISLAND,
    },
    {
        .regionMapType = REGION_MAP_KANTO,
        .mapsec = MAPSEC_ROUTE_4_POKECENTER,
        .flag = FLAG_WORLD_MAP_ROUTE4_POKEMON_CENTER_1F,
    },
    {
        .regionMapType = REGION_MAP_KANTO,
        .mapsec = MAPSEC_ROUTE_10_POKECENTER,
        .flag = FLAG_WORLD_MAP_ROUTE10_POKEMON_CENTER_1F,
    },
};


// Sprite data for SpriteCB_FlyDestIcon
#define sIconMapSec   data[0]
#define sFlickerTimer data[1]

static void CreateFlyDestIcons(void)
{
    enum RegionMapType regionMapType = GetRegionMapType(gMapHeader.regionMapSectionId);
    u32 i;
    u16 x;
    u16 y;
    u16 width;
    u16 height;
    u16 shape;
    u8 spriteId;

    for (i = 0; i < ARRAY_COUNT(sFlyLocations); i++)
    {
        if (sFlyLocations[i].regionMapType != regionMapType)
            continue;

        GetMapSecDimensions(sFlyLocations[i].mapsec, &x, &y, &width, &height);
        if (width == 0 || height == 0)
            continue; // Orchid: vanilla Hoenn section with no cell on the Tosa map
        x = (x + MAPCURSOR_X_MIN) * 8 + 4;
        y = (y + MAPCURSOR_Y_MIN) * 8 + 4;

        if (width == 2)
            shape = SPRITE_SHAPE(16x8);
        else if (height == 2)
            shape = SPRITE_SHAPE(8x16);
        else
            shape = SPRITE_SHAPE(8x8);

        spriteId = CreateSpriteUnchecked(&sFlyDestIconSpriteTemplate, x, y, 10);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].oam.shape = shape;

            if (CanFlyToLocation(sFlyLocations[i].mapsec, sFlyLocations[i].flag))
                gSprites[spriteId].callback = SpriteCB_FlyDestIcon;
            else
                shape += 3;

            StartSpriteAnim(&gSprites[spriteId], shape);
            gSprites[spriteId].sIconMapSec = sFlyLocations[i].mapsec;
        }
    }
}

// Draw a red outline box on the mapsec if its corresponding flag has been set
// Only used for Battle Frontier, but set up to handle more
static void TryCreateRedOutlineFlyDestIcons(void)
{
    u16 i;
    u16 x;
    u16 y;
    u16 width;
    u16 height;
    mapsec_u16_t mapSecId;
    u8 spriteId;

    for (i = 0; sRedOutlineFlyDestinations[i][1] != MAPSEC_NONE; i++)
    {
        if (FlagGet(sRedOutlineFlyDestinations[i][0]))
        {
            mapSecId = sRedOutlineFlyDestinations[i][1];
            GetMapSecDimensions(mapSecId, &x, &y, &width, &height);
            if (width == 0 || height == 0)
                continue; // Orchid: no cell on the Tosa map
            x = (x + MAPCURSOR_X_MIN) * 8;
            y = (y + MAPCURSOR_Y_MIN) * 8;
            spriteId = CreateSpriteUnchecked(&sFlyDestIconSpriteTemplate, x, y, 10);
            if (spriteId != MAX_SPRITES)
            {
                gSprites[spriteId].oam.size = SPRITE_SIZE(16x16);
                gSprites[spriteId].callback = SpriteCB_FlyDestIcon;
                StartSpriteAnim(&gSprites[spriteId], FLYDESTICON_RED_OUTLINE);
                gSprites[spriteId].sIconMapSec = mapSecId;
            }
        }
    }
}

// Flickers fly destination icon color (by hiding the fly icon sprite) if the cursor is currently on it
static void SpriteCB_FlyDestIcon(struct Sprite *sprite)
{
    if (sFlyMap->regionMap.mapSecId == sprite->sIconMapSec)
    {
        if (++sprite->sFlickerTimer > 16)
        {
            sprite->sFlickerTimer = 0;
            sprite->invisible = sprite->invisible ? FALSE : TRUE;
        }
    }
    else
    {
        sprite->sFlickerTimer = 16;
        sprite->invisible = FALSE;
    }
}

#undef sIconMapSec
#undef sFlickerTimer

static void CB_FadeInFlyMap(void)
{
    switch (sFlyMap->state)
    {
    case 0:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        sFlyMap->state++;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            SetFlyMapCallback(CB_HandleFlyMapInput);
        }
        break;
    }
}

static void CB_HandleFlyMapInput(void)
{
    if (sFlyMap->state == 0)
    {
        switch (DoRegionMapInputCallback())
        {
        case MAP_INPUT_NONE:
        case MAP_INPUT_MOVE_START:
        case MAP_INPUT_MOVE_CONT:
            break;
        case MAP_INPUT_MOVE_END:
            DrawFlyDestTextWindow();
            break;
        case MAP_INPUT_A_BUTTON:
            if (sFlyMap->regionMap.mapSecType == MAPSECTYPE_CITY_CANFLY || sFlyMap->regionMap.mapSecType == MAPSECTYPE_BATTLE_FRONTIER)
            {
                m4aSongNumStart(SE_SELECT);
                sFlyMap->choseFlyLocation = TRUE;
                SetFlyMapCallback(CB_ExitFlyMap);
            }
            break;
        case MAP_INPUT_B_BUTTON:
            m4aSongNumStart(SE_SELECT);
            sFlyMap->choseFlyLocation = FALSE;
            SetFlyMapCallback(CB_ExitFlyMap);
            break;
        }
    }
}

static void CB_ExitFlyMap(void)
{
    switch (sFlyMap->state)
    {
    case 0:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        sFlyMap->state++;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            FreeRegionMapIconResources();
            if (sFlyMap->choseFlyLocation)
            {
                struct RegionMap* tempRegionMap = &sFlyMap->regionMap;

                SetFlyDestination(tempRegionMap);
                ReturnToFieldFromFlyMapSelect();
            }
            else
            {
                SetMainCallback2(CB2_ReturnToPartyMenuFromFlyMap);
            }
            TRY_FREE_AND_SET_NULL(sFlyMap);
            FreeAllWindowBuffers();
        }
        break;
    }
}

u32 FilterFlyDestination(struct RegionMap* regionMap)
{
    switch (regionMap->mapSecId)
    {
    case MAPSEC_SOUTHERN_ISLAND:
        return HEAL_LOCATION_SOUTHERN_ISLAND_EXTERIOR;
    case MAPSEC_BATTLE_FRONTIER:
        return HEAL_LOCATION_BATTLE_FRONTIER_OUTSIDE_EAST;
    case MAPSEC_TOSA_PORT:
        return (gSaveBlock2Ptr->playerGender == MALE ? HEAL_LOCATION_TOSA_PORT_MAYS_HOUSE : HEAL_LOCATION_TOSA_PORT_MAYS_HOUSE);
    case MAPSEC_EVER_GRANDE_CITY:
        return (FlagGet(FLAG_LANDMARK_POKEMON_LEAGUE) && regionMap->posWithinMapSec == 0 ? HEAL_LOCATION_EVER_GRANDE_CITY_POKEMON_LEAGUE : HEAL_LOCATION_EVER_GRANDE_CITY);
    default:
        if (sMapHealLocations[regionMap->mapSecId][2] != HEAL_LOCATION_NONE)
            return sMapHealLocations[regionMap->mapSecId][2];
        else
            return WARP_ID_NONE;
    }
}

// Debug menu Fly Flags: every Fly location in every region (Tosa, Tiksi, Holon, Sevii), plus Tiksi's
// region switch in the phone MAP. TRUE from RegionMap_AllFlyFlagsSet when all of them are set.
bool32 RegionMap_AllFlyFlagsSet(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sFlyLocations); i++)
    {
        if (sFlyLocations[i].flag != 0 && !FlagGet(sFlyLocations[i].flag))
            return FALSE;
    }
    return TRUE;
}

void RegionMap_SetAllFlyFlags(bool32 set)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sFlyLocations); i++)
    {
        if (sFlyLocations[i].flag == 0)
            continue;
        if (set)
            FlagSet(sFlyLocations[i].flag);
        else
            FlagClear(sFlyLocations[i].flag);
    }
    if (set)
        FlagSet(FLAG_VISITED_TIKSI);
    else
        FlagClear(FLAG_VISITED_TIKSI);
}

void SetFlyDestination(struct RegionMap* regionMap)
{
    u32 flyDestination = FilterFlyDestination(regionMap);

    if (flyDestination != WARP_ID_NONE)
        SetWarpDestinationToHealLocation(flyDestination);
    else if (regionMap->mapSecId == MAPSEC_POKETOPIA_GATE)
        SetWarpDestinationToMapWarp(MAP_GROUP(MAP_POKETOPIA_GATE), MAP_NUM(MAP_POKETOPIA_GATE), 0); // the station door
    else
        SetWarpDestinationToMapWarp(sMapHealLocations[regionMap->mapSecId][0], sMapHealLocations[regionMap->mapSecId][1], WARP_ID_NONE);
}

// ---------------------------------------------------------------- Orchid MAP v2
// dev_scripts/orchid_ui/export_map_v2.py, approved mock mock_map.py. The user's terrain stays on BG2; BG1
// (charblock 3, screenblock 30) holds the header + tray frame and the route tubes (gold once every place
// the route touches is visited, grey before, blue for sea routes); places are OBJ discs / diamonds.
static const u32 sOrchidMapFrame_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/orchid_frame.png", ".4bpp.smol");
static const u32 sOrchidMapFrameTiksi_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/orchid_frame_tiksi.png", ".4bpp.smol");
static const u32 sOrchidMapFrameVoyages_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/orchid_frame_voyages.png", ".4bpp.smol");
static const u32 sOrchidMapFrame_Tilemap[] = INCGFX_U32("graphics/pokenav/region_map/orchid_frame.bin", ".smolTM");
static const u32 sOrchidMapFrameFly_Tilemap[] = INCGFX_U32("graphics/pokenav/region_map/orchid_frame_fly.bin", ".smolTM");
static const u16 sOrchidMapFrame_Pal[] = INCGFX_U16("graphics/pokenav/region_map/orchid_frame.pal", ".gbapal");
static const u8 sOrchidMapNodes_Gfx[] = INCGFX_U8("graphics/pokenav/region_map/orchid_nodes.png", ".4bpp");
static const u8 sOrchidMapRailChip_Gfx[] = INCGFX_U8("graphics/pokenav/region_map/orchid_rail_chip.png", ".4bpp");
static const u8 sOrchidMapKeypadA_Gfx[] = INCGFX_U8("graphics/pokenav/region_map/orchid_keypad_a.png", ".4bpp");
static const u8 sOrchidMapSwitchHint_Gfx[] = INCGFX_U8("graphics/pokenav/region_map/orchid_switch_hint.png", ".4bpp");

#define TAG_ORCHID_MAP_NODES    0x7A30
#define TAG_ORCHID_MAP_CHIP     0x7A31
#define TAG_ORCHID_MAP_PAL      0x7A32
#define ORCHID_MAP_PAL_FRAME    1
#define ORCHID_MAP_PAL_GOLD     4
#define ORCHID_MAP_PAL_GREY     5
#define ORCHID_MAP_PAL_SEA      6

static const struct OamData sOrchidMapNodeOam = { .shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 1 };
static const struct OamData sOrchidMapChipOam = { .shape = SPRITE_SHAPE(32x16), .size = SPRITE_SIZE(32x16), .priority = 0 };
static const union AnimCmd sOrchidMapNode_Town[] = { ANIMCMD_FRAME(0, 0), ANIMCMD_END };
static const union AnimCmd sOrchidMapNode_TownGrey[] = { ANIMCMD_FRAME(4, 0), ANIMCMD_END };
static const union AnimCmd sOrchidMapNode_Landmark[] = { ANIMCMD_FRAME(8, 0), ANIMCMD_END };
static const union AnimCmd sOrchidMapNode_LandmarkGrey[] = { ANIMCMD_FRAME(12, 0), ANIMCMD_END };
static const union AnimCmd *const sOrchidMapNodeAnims[] =
{
    sOrchidMapNode_Town, sOrchidMapNode_TownGrey, sOrchidMapNode_Landmark, sOrchidMapNode_LandmarkGrey,
};
static const struct SpriteTemplate sOrchidMapNodeTemplate =
{
    .tileTag = TAG_ORCHID_MAP_NODES, .paletteTag = TAG_ORCHID_MAP_PAL, .oam = &sOrchidMapNodeOam,
    .anims = sOrchidMapNodeAnims, .images = NULL, .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};
static const struct SpriteTemplate sOrchidMapChipTemplate =
{
    .tileTag = TAG_ORCHID_MAP_CHIP, .paletteTag = TAG_ORCHID_MAP_PAL, .oam = &sOrchidMapChipOam,
    .anims = gDummySpriteAnimTable, .images = NULL, .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct OrchidRegionMapV2 sOrchidRegionMapsV2[] =
{
    [REGION_MAP_HOENN] =
    {
        .nodes = sOrchidMapNodes, .nodeCount = ARRAY_COUNT(sOrchidMapNodes),
        .tubes = sOrchidMapTubes, .tubeCount = ARRAY_COUNT(sOrchidMapTubes),
        .components = sOrchidMapComponents, .frameGfx = sOrchidMapFrame_Gfx,
    },
    [REGION_MAP_TIKSI] =
    {
        .nodes = sOrchidMapNodes_Tiksi, .nodeCount = ARRAY_COUNT(sOrchidMapNodes_Tiksi),
        .tubes = sOrchidMapTubes_Tiksi, .tubeCount = ARRAY_COUNT(sOrchidMapTubes_Tiksi),
        .components = sOrchidMapComponents_Tiksi, .frameGfx = sOrchidMapFrameTiksi_Gfx,
    },
    [REGION_MAP_SEVII123] =
    {
        .nodes = sOrchidMapNodes_Sevii123, .nodeCount = ORCHID_V2_NODES_Sevii123,
        .tubes = sOrchidMapTubes_Sevii123, .tubeCount = ORCHID_V2_TUBES_Sevii123,
        .components = sOrchidMapComponents_Sevii123, .frameGfx = sOrchidMapFrameVoyages_Gfx,
    },
    [REGION_MAP_SEVII45] =
    {
        .nodes = sOrchidMapNodes_Sevii45, .nodeCount = ORCHID_V2_NODES_Sevii45,
        .tubes = sOrchidMapTubes_Sevii45, .tubeCount = ORCHID_V2_TUBES_Sevii45,
        .components = sOrchidMapComponents_Sevii45, .frameGfx = sOrchidMapFrameVoyages_Gfx,
    },
    [REGION_MAP_SEVII67] =
    {
        .nodes = sOrchidMapNodes_Sevii67, .nodeCount = ORCHID_V2_NODES_Sevii67,
        .tubes = sOrchidMapTubes_Sevii67, .tubeCount = ORCHID_V2_TUBES_Sevii67,
        .components = sOrchidMapComponents_Sevii67, .frameGfx = sOrchidMapFrameVoyages_Gfx,
    },
    [REGION_MAP_EON] =
    {
        .nodes = sOrchidMapNodes_Eon, .nodeCount = ORCHID_V2_NODES_Eon,
        .tubes = sOrchidMapTubes_Eon, .tubeCount = ORCHID_V2_TUBES_Eon,
        .components = sOrchidMapComponents_Eon, .frameGfx = sOrchidMapFrameVoyages_Gfx,
    },
    [REGION_MAP_HOLON] =
    {
        .nodes = sOrchidMapNodes_Holon, .nodeCount = ORCHID_V2_NODES_Holon,
        .tubes = sOrchidMapTubes_Holon, .tubeCount = ORCHID_V2_TUBES_Holon,
        .components = sOrchidMapComponents_Holon, .frameGfx = sOrchidMapFrameVoyages_Gfx,
    },
    [REGION_MAP_SINNOH] =
    {
        .nodes = sOrchidMapNodes_Sinnoh, .nodeCount = ORCHID_V2_NODES_Sinnoh,
        .tubes = sOrchidMapTubes_Sinnoh, .tubeCount = ORCHID_V2_TUBES_Sinnoh,
        .components = sOrchidMapComponents_Sinnoh, .frameGfx = sOrchidMapFrameVoyages_Gfx,
    },
};

static const struct OrchidRegionMapV2 *GetOrchidRegionMapV2(void)
{
    enum RegionMapType type = GetViewedRegionMapType();

    if (type >= ARRAY_COUNT(sOrchidRegionMapsV2) || sOrchidRegionMapsV2[type].nodes == NULL)
        type = REGION_MAP_HOENN;
    return &sOrchidRegionMapsV2[type];
}

static bool32 OrchidMapPlaceVisited(mapsec_u16_t mapSecId)
{
    if (mapSecId == MAPSEC_HOLON_LAKE && FlagGet(FLAG_VISITED_HOLON_LAKE))   // Holon landmark with its own flag
        return TRUE;
    if (MapPreview_HasSeenMapSec(mapSecId))   // most landmarks: the preview screen remembers the first visit
        return TRUE;
    if (TownMap_HasVisitBit(mapSecId))   // any place, since the Town Map previews (town_map_preview.c)
        return TRUE;
    return GetMapsecType(mapSecId) == MAPSECTYPE_CITY_CANFLY || mapSecId == gMapHeader.regionMapSectionId;
}

// For the Town Map's panel: only places the player has been to show their picture and description
bool32 RegionMap_IsOrchidPlaceVisited(u32 mapSecId)
{
    return OrchidMapPlaceVisited(mapSecId);
}

void RegionMap_LoadOrchidMapV2(bool32 fly)
{
    u32 i, visited = 0;
    u16 *tilemap = Alloc(BG_SCREEN_SIZE);
    static const struct SpriteSheet sheets[] =
    {
        { sOrchidMapNodes_Gfx, 16 * 16 / 2 * 4, TAG_ORCHID_MAP_NODES },
        { sOrchidMapRailChip_Gfx, 32 * 16 / 2, TAG_ORCHID_MAP_CHIP },
        {}
    };
    static const struct SpritePalette pal = { sRegionMapCursorPal, TAG_ORCHID_MAP_PAL };

    const struct OrchidRegionMapV2 *region = GetOrchidRegionMapV2();

    sOrchidMapV2 = TRUE;
    sOrchidRegion = region;
    for (i = 0; i < region->nodeCount; i++)
    {
        if (OrchidMapPlaceVisited(region->nodes[i].mapsec))
            visited |= 1u << i;
    }

    DecompressDataWithHeaderVram(region->frameGfx, (void *)BG_CHAR_ADDR(3));
    if (tilemap != NULL)
    {
        DecompressDataWithHeaderWram(fly ? sOrchidMapFrameFly_Tilemap : sOrchidMapFrame_Tilemap, tilemap);
        for (i = 0; i < region->tubeCount; i++)
        {
            const struct OrchidMapTube *t = &region->tubes[i];
            u32 mask = region->components[t->component];
            u32 pal = ORCHID_MAP_PAL_GREY;

            if (mask != 0 && (mask & ~visited) == 0)
                pal = t->sea ? ORCHID_MAP_PAL_SEA : ORCHID_MAP_PAL_GOLD;
            tilemap[(t->y + MAPCURSOR_Y_MIN) * 32 + t->x + MAPCURSOR_X_MIN] = t->tile | (pal << 12);
        }
        for (i = 0; i < region->nodeCount; i++)
        {
            const struct OrchidMapNode *n = &region->nodes[i];
            u32 pal = (visited & (1u << i)) ? ORCHID_MAP_PAL_GOLD : ORCHID_MAP_PAL_GREY;
            tilemap[(n->y + MAPCURSOR_Y_MIN) * 32 + n->x + MAPCURSOR_X_MIN] = n->tube | (pal << 12);
        }
        CpuCopy16(tilemap, (void *)BG_SCREEN_ADDR(30), BG_SCREEN_SIZE);
        Free(tilemap);
    }
    LoadPalette(sOrchidMapFrame_Pal, BG_PLTT_ID(ORCHID_MAP_PAL_FRAME), PLTT_SIZE_4BPP);
    LoadPalette(sOrchidMapFrame_Pal + 16, BG_PLTT_ID(ORCHID_MAP_PAL_GOLD), 3 * PLTT_SIZE_4BPP);

    LoadSpriteSheets(sheets);
    LoadSpritePalette(&pal);
    for (i = 0; i < region->nodeCount; i++)
    {
        const struct OrchidMapNode *n = &region->nodes[i];
        u8 id = CreateSprite(&sOrchidMapNodeTemplate, (n->x + MAPCURSOR_X_MIN) * 8 + 4, (n->y + MAPCURSOR_Y_MIN) * 8 + 4, 3);
        sOrchidNodeSpriteIds[i] = id;
        if (id != MAX_SPRITES)
            StartSpriteAnim(&gSprites[id], (n->landmark ? 2 : 0) + ((visited & (1u << i)) ? 0 : 1));
    }
    // tray chip (mock: 18x14 box at x 216, y 141)
    sOrchidRailChipSpriteId = CreateSprite(&sOrchidMapChipTemplate, 216 + 16, 141 + 8, 0);
    RegionMap_UpdateOrchidTray();
}

void RegionMap_UpdateOrchidTray(void)
{
    u32 i;
    bool32 station = FALSE;

    if (!sOrchidMapV2 || sOrchidRailChipSpriteId == MAX_SPRITES)
        return;
    for (i = 0; i < TRAIN_STATION_COUNT; i++)
    {
        const struct TrainStation *st = GetTrainStation(i);
        if (Overworld_GetMapHeaderByGroupAndId(st->mapGroup, st->mapNum)->regionMapSectionId == sRegionMap->mapSecId
         && sRegionMap->mapSecId != MAPSEC_NONE)
            station = TRUE;
    }
    gSprites[sOrchidRailChipSpriteId].invisible = !station;
}

// The tray's "Ⓐ" keypad glyph in kit colours (the ROM font's glyph uses text colours 1/2)
void RegionMap_BlitOrchidKeypadA(u8 windowId, u16 x, u16 y)
{
    BlitBitmapToWindow(windowId, sOrchidMapKeypadA_Gfx, x, y, 8, 8);
}

// The phone MAP's region-switch hint (Ⓡ + folded map + swap arrows, 40x8, export_region_map_tiksi.py)
void RegionMap_BlitOrchidSwitchHint(u8 windowId, u16 x, u16 y)
{
    BlitBitmapToWindow(windowId, sOrchidMapSwitchHint_Gfx, x, y, 40, 8);
}

void RegionMap_FreeOrchidMapV2(void)
{
    u32 i;

    if (!sOrchidMapV2)
        return;
    for (i = 0; sOrchidRegion != NULL && i < sOrchidRegion->nodeCount; i++)
    {
        if (sOrchidNodeSpriteIds[i] != MAX_SPRITES)
            DestroySprite(&gSprites[sOrchidNodeSpriteIds[i]]);
    }
    if (sOrchidRailChipSpriteId != MAX_SPRITES)
        DestroySprite(&gSprites[sOrchidRailChipSpriteId]);
    FreeSpriteTilesByTag(TAG_ORCHID_MAP_NODES);
    FreeSpriteTilesByTag(TAG_ORCHID_MAP_CHIP);
    FreeSpritePaletteByTag(TAG_ORCHID_MAP_PAL);
    sOrchidMapV2 = FALSE;
}
