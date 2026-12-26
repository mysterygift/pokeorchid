#ifndef GUARD_MAP_PREVIEW_SCREEN_H
#define GUARD_MAP_PREVIEW_SCREEN_H

// Append only: the save remembers which have been seen by their place in this list (SaveBlock3.mapPreviewsSeen, then mapPreviewsSeen2)
enum MapPreviewScreenId
{
    MPS_KANTU_FALLS,
    MPS_MT_BATOK,
    MPS_ABANDONED_HOUSE,
    MPS_RAILWAY_TUNNELS,
    MPS_POWER_PLANT,
    MPS_MOONGROVE_MARSH,
    MPS_HIDDEN_BASE,
    MPS_CONTROL_TOWER,
    MPS_COLD_STORAGE,
    MPS_ROUTE_401,          // 401 to 410: no pictures any more, kept so later ids keep their seen bits
    MPS_ROUTE_402,
    MPS_ROUTE_403,
    MPS_ROUTE_404,
    MPS_ROUTE_405,
    MPS_ROUTE_406,
    MPS_ROUTE_407,
    MPS_ROUTE_408,
    MPS_ROUTE_409,
    MPS_ROUTE_410,
    MPS_MT_DRAKE,
    MPS_FRIGO_CAVE,
    MPS_TIKSI_TEMPLE,
    MPS_GAVANI_PATH,
    MPS_FERRUM_SHRINE,
    MPS_REGOLIS_SHRINE,
    MPS_RIMBA_WOOD,
    MPS_TANOBY_DELTA,
    MPS_OLD_TUNNELS,
    MPS_LAKE_RASA,
    MPS_LAKE_INGAT,
    MPS_LAKE_TEKAD,
    MPS_CHALLENGERS_TRAIL,
    MPS_POKEMON_LEAGUE,
    MPS_ALLOTMENTS,
    MPS_MT_EMBER,
    MPS_BERRY_FOREST,
    MPS_ICEFALL_CAVE,
    MPS_DOTTED_HOLE,
    MPS_TANOBY_CHAMBERS,
    MPS_ROCKET_WAREHOUSE,
    MPS_DESALINATION_PLANT,
    MPS_PATTERN_BUSH,
    MPS_LOST_CAVE,
    MPS_SOVAL_TRENCH,
    MPS_DESALINATION_REBUILT,
    MPS_NINE_ISLAND,
    MPS_BRONZE_SHRINE,
    MPS_TIN_SHRINE,
    MPS_MAGMA_PASS,
    MPS_RESORT_GORGEOUS,
    MPS_NAVEL_ROCK,
    MPS_SEVII_LAB,
    MPS_ABYSSAL_RUINS,
    MPS_KANTU_CAVE,
    MPS_BATTLE_GARDEN,
    MPS_BATTLE_PARK,
    MPS_BATTLE_SPIRE,
    MPS_BATTLE_CLUB,
    MPS_BATTLE_DUNGEON,
    MPS_BATTLE_FACTORY,
    MPS_BATTLE_MARKET,
    MPS_BATTLE_RESORT,
    MPS_RESORT_BOARDWALK,
    MPS_NIGHT_SAFARI,
    MPS_MIRAGE_FOREST,      // from here the seen bits are in SaveBlock3.mapPreviewsSeen2
    MPS_HOLON_LAKE,
    MPS_ASHFALL_CAVE,
    MPS_FARAWAY_FOREST,
    MPS_EIGHT_ISLAND,
    MPS_COUNT
};

enum MapPreviewScreenType
{
    MPS_TYPE_CAVE,    // before the map loads, then white and the way into the cave
    MPS_TYPE_FADE_IN, // over the map, then dissolves into it
    MPS_TYPE_BASIC,   // before the map loads, then black
    MPS_TYPE_ANY
};

struct MapPreviewScreen
{
    mapsec_u8_t mapsec;
    u8 usesAllPalettes:1;
    u8 nameDisabled:1;
    u8 byMap:1;       // found by its map, not its map section: see GetMapPreviewId
    u8 padding:5;
    const u8 *name;   // if it isn't the map section's
    const void *tilesptr;
    const void *tilemapptr;
    const void *palptr;
    const void *nightTilesptr;    // a second picture for the evening and night, if it has one
    const void *nightTilemapptr;
    const void *nightPalptr;
};

bool32 ShouldRunMapPreview(void);
u16 MapPreview_CreateMapNameWindow(mapsec_u8_t mapsec);
u16 MapPreview_GetDuration(void);
void MapPreview_OnChangeMap(void);
void MapPreview_OnContinue(void);
bool32 MapPreview_ReplacesNamePopup(void);
bool32 TryStartWalkInMapPreview(void);
void ShowWalkInMapPreview(void);
bool32 TakeWalkInMapPreview(void);
bool32 MapPreview_WillShowFor(u32 mapGroup, u32 mapNum);
bool32 CurrentMapHasPreviewScreen(enum MapPreviewScreenType type);
bool32 FadeInMapPreviewScreenIsRunning(void);
bool32 FadeInMapPreviewScreenIsLoading(void);
void MapPreview_UpdateOamBuffer(void);
void MapPreview_InitBgs(void);
void MapPreview_LoadGfx(mapsec_u8_t mapsec);
bool32 MapPreview_IsGfxLoadFinished(void);
void MapPreview_Unload(s32 windowId);
void RunMapPreviewScreenNonFade(u8 mapSecId);
void RunMapPreviewScreenFadeIn(mapsec_u8_t mapsec);
void Task_MapPreviewScreen_NonFade(u8 taskId);
void MapPreview_SetFlag(u16 flagId);
bool32 MapPreview_HasSeenMapSec(u32 mapsec);
u32 MapPreview_GetIdForMapSec(u32 mapsec);
bool32 MapPreview_GetPicture(u32 id, const void **tiles, const void **tilemap, const void **pal);

#endif //GUARD_MAP_PREVIEW_SCREEN_H
