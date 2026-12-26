#include "global.h"
#include "event_data.h"
#include "event_scripts.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "fldeff.h"
#include "gpu_regs.h"
#include "io_reg.h"
#include "main.h"
#include "malloc.h"
#include "map_preview_screen.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "region_map.h"
#include "rtc.h"
#include "script.h"
#include "string_util.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/water_plant.h"

static EWRAM_DATA bool8 sHasVisitedMapBefore = FALSE;
static EWRAM_DATA bool8 sAllocedBg0TilemapBuffer = FALSE;
static EWRAM_INIT u8 sPreviewArea = MPS_COUNT;       // the place the player is in, MPS_COUNT if it has no preview
static EWRAM_DATA bool8 sPreviewPending = FALSE;
static EWRAM_DATA bool8 sPreviewJustShown = FALSE;
static EWRAM_DATA bool8 sWalkInPreview = FALSE;

static void Task_MapPreviewScreen_FadeIn(u8 taskId);

static const u8 sKantuFallsMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/kantu_falls/tiles.png", ".gbapal");
static const u8 sKantuFallsMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/kantu_falls/tiles.png", ".4bpp.smol");
static const u8 sKantuFallsMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/kantu_falls/tilemap.bin.smolTM");
static const u8 sMtBatokMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/mt_batok/tiles.png", ".gbapal");
static const u8 sMtBatokMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/mt_batok/tiles.png", ".4bpp.smol");
static const u8 sMtBatokMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/mt_batok/tilemap.bin.smolTM");
static const u8 sAbandonedHouseMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/abandoned_house/tiles.png", ".gbapal");
static const u8 sAbandonedHouseMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/abandoned_house/tiles.png", ".4bpp.smol");
static const u8 sAbandonedHouseMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/abandoned_house/tilemap.bin.smolTM");
static const u8 sRailwayTunnelsMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/railway_tunnels/tiles.png", ".gbapal");
static const u8 sRailwayTunnelsMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/railway_tunnels/tiles.png", ".4bpp.smol");
static const u8 sRailwayTunnelsMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/railway_tunnels/tilemap.bin.smolTM");
static const u8 sPowerPlantMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/power_plant/tiles.png", ".gbapal");
static const u8 sPowerPlantMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/power_plant/tiles.png", ".4bpp.smol");
static const u8 sPowerPlantMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/power_plant/tilemap.bin.smolTM");
static const u8 sMoongroveMarshMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/moongrove_marsh/tiles.png", ".gbapal");
static const u8 sMoongroveMarshMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/moongrove_marsh/tiles.png", ".4bpp.smol");
static const u8 sMoongroveMarshMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/moongrove_marsh/tilemap.bin.smolTM");
static const u8 sHiddenBaseMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/hidden_base/tiles.png", ".gbapal");
static const u8 sHiddenBaseMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/hidden_base/tiles.png", ".4bpp.smol");
static const u8 sHiddenBaseMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/hidden_base/tilemap.bin.smolTM");
static const u8 sControlTowerMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/control_tower/tiles.png", ".gbapal");
static const u8 sControlTowerMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/control_tower/tiles.png", ".4bpp.smol");
static const u8 sControlTowerMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/control_tower/tilemap.bin.smolTM");
static const u8 sColdStorageMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/cold_storage/tiles.png", ".gbapal");
static const u8 sColdStorageMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/cold_storage/tiles.png", ".4bpp.smol");
static const u8 sColdStorageMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/cold_storage/tilemap.bin.smolTM");
static const u8 sRoute401MapPreviewPalette[] = INCGFX_U8("graphics/map_preview/route401/tiles.png", ".gbapal");
static const u8 sRoute401MapPreviewTiles[] = INCGFX_U8("graphics/map_preview/route401/tiles.png", ".4bpp.smol");
static const u8 sRoute401MapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/route401/tilemap.bin.smolTM");
static const u8 sRoute402MapPreviewPalette[] = INCGFX_U8("graphics/map_preview/route402/tiles.png", ".gbapal");
static const u8 sRoute402MapPreviewTiles[] = INCGFX_U8("graphics/map_preview/route402/tiles.png", ".4bpp.smol");
static const u8 sRoute402MapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/route402/tilemap.bin.smolTM");
static const u8 sRoute403MapPreviewPalette[] = INCGFX_U8("graphics/map_preview/route403/tiles.png", ".gbapal");
static const u8 sRoute403MapPreviewTiles[] = INCGFX_U8("graphics/map_preview/route403/tiles.png", ".4bpp.smol");
static const u8 sRoute403MapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/route403/tilemap.bin.smolTM");
static const u8 sRoute404MapPreviewPalette[] = INCGFX_U8("graphics/map_preview/route404/tiles.png", ".gbapal");
static const u8 sRoute404MapPreviewTiles[] = INCGFX_U8("graphics/map_preview/route404/tiles.png", ".4bpp.smol");
static const u8 sRoute404MapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/route404/tilemap.bin.smolTM");
static const u8 sRoute405MapPreviewPalette[] = INCGFX_U8("graphics/map_preview/route405/tiles.png", ".gbapal");
static const u8 sRoute405MapPreviewTiles[] = INCGFX_U8("graphics/map_preview/route405/tiles.png", ".4bpp.smol");
static const u8 sRoute405MapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/route405/tilemap.bin.smolTM");
static const u8 sRoute406MapPreviewPalette[] = INCGFX_U8("graphics/map_preview/route406/tiles.png", ".gbapal");
static const u8 sRoute406MapPreviewTiles[] = INCGFX_U8("graphics/map_preview/route406/tiles.png", ".4bpp.smol");
static const u8 sRoute406MapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/route406/tilemap.bin.smolTM");
static const u8 sRoute407MapPreviewPalette[] = INCGFX_U8("graphics/map_preview/route407/tiles.png", ".gbapal");
static const u8 sRoute407MapPreviewTiles[] = INCGFX_U8("graphics/map_preview/route407/tiles.png", ".4bpp.smol");
static const u8 sRoute407MapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/route407/tilemap.bin.smolTM");
static const u8 sRoute408MapPreviewPalette[] = INCGFX_U8("graphics/map_preview/route408/tiles.png", ".gbapal");
static const u8 sRoute408MapPreviewTiles[] = INCGFX_U8("graphics/map_preview/route408/tiles.png", ".4bpp.smol");
static const u8 sRoute408MapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/route408/tilemap.bin.smolTM");
static const u8 sRoute409MapPreviewPalette[] = INCGFX_U8("graphics/map_preview/route409/tiles.png", ".gbapal");
static const u8 sRoute409MapPreviewTiles[] = INCGFX_U8("graphics/map_preview/route409/tiles.png", ".4bpp.smol");
static const u8 sRoute409MapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/route409/tilemap.bin.smolTM");
static const u8 sRoute410MapPreviewPalette[] = INCGFX_U8("graphics/map_preview/route410/tiles.png", ".gbapal");
static const u8 sRoute410MapPreviewTiles[] = INCGFX_U8("graphics/map_preview/route410/tiles.png", ".4bpp.smol");
static const u8 sRoute410MapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/route410/tilemap.bin.smolTM");
static const u8 sMtDrakeMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/mt_drake/tiles.png", ".gbapal");
static const u8 sMtDrakeMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/mt_drake/tiles.png", ".4bpp.smol");
static const u8 sMtDrakeMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/mt_drake/tilemap.bin.smolTM");
static const u8 sFrigoCaveMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/frigo_cave/tiles.png", ".gbapal");
static const u8 sFrigoCaveMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/frigo_cave/tiles.png", ".4bpp.smol");
static const u8 sFrigoCaveMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/frigo_cave/tilemap.bin.smolTM");
static const u8 sTiksiTempleMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/tiksi_temple/tiles.png", ".gbapal");
static const u8 sTiksiTempleMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/tiksi_temple/tiles.png", ".4bpp.smol");
static const u8 sTiksiTempleMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/tiksi_temple/tilemap.bin.smolTM");
static const u8 sGavaniPathMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/gavani_path/tiles.png", ".gbapal");
static const u8 sGavaniPathMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/gavani_path/tiles.png", ".4bpp.smol");
static const u8 sGavaniPathMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/gavani_path/tilemap.bin.smolTM");
static const u8 sFerrumShrineMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/ferrum_shrine/tiles.png", ".gbapal");
static const u8 sFerrumShrineMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/ferrum_shrine/tiles.png", ".4bpp.smol");
static const u8 sFerrumShrineMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/ferrum_shrine/tilemap.bin.smolTM");
static const u8 sRegolisShrineMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/regolis_shrine/tiles.png", ".gbapal");
static const u8 sRegolisShrineMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/regolis_shrine/tiles.png", ".4bpp.smol");
static const u8 sRegolisShrineMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/regolis_shrine/tilemap.bin.smolTM");
static const u8 sRimbaWoodMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/rimba_wood/tiles.png", ".gbapal");
static const u8 sRimbaWoodMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/rimba_wood/tiles.png", ".4bpp.smol");
static const u8 sRimbaWoodMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/rimba_wood/tilemap.bin.smolTM");
static const u8 sTanobyDeltaMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/tanoby_delta/tiles.png", ".gbapal");
static const u8 sTanobyDeltaMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/tanoby_delta/tiles.png", ".4bpp.smol");
static const u8 sTanobyDeltaMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/tanoby_delta/tilemap.bin.smolTM");
static const u8 sOldTunnelsMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/old_tunnels/tiles.png", ".gbapal");
static const u8 sOldTunnelsMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/old_tunnels/tiles.png", ".4bpp.smol");
static const u8 sOldTunnelsMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/old_tunnels/tilemap.bin.smolTM");
static const u8 sLakeRasaMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/lake_rasa/tiles.png", ".gbapal");
static const u8 sLakeRasaMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/lake_rasa/tiles.png", ".4bpp.smol");
static const u8 sLakeRasaMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/lake_rasa/tilemap.bin.smolTM");
static const u8 sLakeIngatMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/lake_ingat/tiles.png", ".gbapal");
static const u8 sLakeIngatMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/lake_ingat/tiles.png", ".4bpp.smol");
static const u8 sLakeIngatMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/lake_ingat/tilemap.bin.smolTM");
static const u8 sLakeTekadMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/lake_tekad/tiles.png", ".gbapal");
static const u8 sLakeTekadMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/lake_tekad/tiles.png", ".4bpp.smol");
static const u8 sLakeTekadMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/lake_tekad/tilemap.bin.smolTM");
static const u8 sChallengersTrailMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/challengers_trail/tiles.png", ".gbapal");
static const u8 sChallengersTrailMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/challengers_trail/tiles.png", ".4bpp.smol");
static const u8 sChallengersTrailMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/challengers_trail/tilemap.bin.smolTM");
static const u8 sPokemonLeagueMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/pokemon_league/tiles.png", ".gbapal");
static const u8 sPokemonLeagueMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/pokemon_league/tiles.png", ".4bpp.smol");
static const u8 sPokemonLeagueMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/pokemon_league/tilemap.bin.smolTM");
static const u8 sAllotmentsMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/allotments/tiles.png", ".gbapal");
static const u8 sAllotmentsMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/allotments/tiles.png", ".4bpp.smol");
static const u8 sAllotmentsMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/allotments/tilemap.bin.smolTM");
static const u8 sMtEmberMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/mt_ember/tiles.png", ".gbapal");
static const u8 sMtEmberMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/mt_ember/tiles.png", ".4bpp.smol");
static const u8 sMtEmberMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/mt_ember/tilemap.bin.smolTM");
static const u8 sBerryForestMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/berry_forest/tiles.png", ".gbapal");
static const u8 sBerryForestMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/berry_forest/tiles.png", ".4bpp.smol");
static const u8 sBerryForestMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/berry_forest/tilemap.bin.smolTM");
static const u8 sIcefallCaveMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/icefall_cave/tiles.png", ".gbapal");
static const u8 sIcefallCaveMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/icefall_cave/tiles.png", ".4bpp.smol");
static const u8 sIcefallCaveMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/icefall_cave/tilemap.bin.smolTM");
static const u8 sDottedHoleMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/dotted_hole/tiles.png", ".gbapal");
static const u8 sDottedHoleMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/dotted_hole/tiles.png", ".4bpp.smol");
static const u8 sDottedHoleMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/dotted_hole/tilemap.bin.smolTM");
static const u8 sTanobyChambersMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/tanoby_chambers/tiles.png", ".gbapal");
static const u8 sTanobyChambersMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/tanoby_chambers/tiles.png", ".4bpp.smol");
static const u8 sTanobyChambersMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/tanoby_chambers/tilemap.bin.smolTM");
static const u8 sRocketWarehouseMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/rocket_warehouse/tiles.png", ".gbapal");
static const u8 sRocketWarehouseMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/rocket_warehouse/tiles.png", ".4bpp.smol");
static const u8 sRocketWarehouseMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/rocket_warehouse/tilemap.bin.smolTM");
static const u8 sDesalinationPlantMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/desalination_plant/tiles.png", ".gbapal");
static const u8 sDesalinationPlantMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/desalination_plant/tiles.png", ".4bpp.smol");
static const u8 sDesalinationPlantMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/desalination_plant/tilemap.bin.smolTM");
static const u8 sPatternBushMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/pattern_bush/tiles.png", ".gbapal");
static const u8 sPatternBushMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/pattern_bush/tiles.png", ".4bpp.smol");
static const u8 sPatternBushMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/pattern_bush/tilemap.bin.smolTM");
static const u8 sLostCaveMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/lost_cave/tiles.png", ".gbapal");
static const u8 sLostCaveMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/lost_cave/tiles.png", ".4bpp.smol");
static const u8 sLostCaveMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/lost_cave/tilemap.bin.smolTM");
static const u8 sMagmaPassMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/magma_pass/tiles.png", ".gbapal");
static const u8 sMagmaPassMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/magma_pass/tiles.png", ".4bpp.smol");
static const u8 sMagmaPassMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/magma_pass/tilemap.bin.smolTM");
static const u8 sTinShrineMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/tin_shrine/tiles.png", ".gbapal");
static const u8 sTinShrineMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/tin_shrine/tiles.png", ".4bpp.smol");
static const u8 sTinShrineMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/tin_shrine/tilemap.bin.smolTM");
static const u8 sBronzeShrineMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/bronze_shrine/tiles.png", ".gbapal");
static const u8 sBronzeShrineMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/bronze_shrine/tiles.png", ".4bpp.smol");
static const u8 sBronzeShrineMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/bronze_shrine/tilemap.bin.smolTM");
static const u8 sNineIslandMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/nine_island/tiles.png", ".gbapal");
static const u8 sNineIslandMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/nine_island/tiles.png", ".4bpp.smol");
static const u8 sNineIslandMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/nine_island/tilemap.bin.smolTM");
static const u8 sSovalTrenchMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/soval_trench/tiles.png", ".gbapal");
static const u8 sSovalTrenchMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/soval_trench/tiles.png", ".4bpp.smol");
static const u8 sSovalTrenchMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/soval_trench/tilemap.bin.smolTM");
static const u8 sDesalinationRebuiltMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/desalination_rebuilt/tiles.png", ".gbapal");
static const u8 sDesalinationRebuiltMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/desalination_rebuilt/tiles.png", ".4bpp.smol");
static const u8 sDesalinationRebuiltMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/desalination_rebuilt/tilemap.bin.smolTM");
static const u8 sResortGorgeousMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/resort_gorgeous/tiles.png", ".gbapal");
static const u8 sResortGorgeousMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/resort_gorgeous/tiles.png", ".4bpp.smol");
static const u8 sResortGorgeousMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/resort_gorgeous/tilemap.bin.smolTM");
static const u8 sNavelRockMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/navel_rock/tiles.png", ".gbapal");
static const u8 sNavelRockMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/navel_rock/tiles.png", ".4bpp.smol");
static const u8 sNavelRockMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/navel_rock/tilemap.bin.smolTM");
static const u8 sSeviiLabMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/sevii_lab/tiles.png", ".gbapal");
static const u8 sSeviiLabMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/sevii_lab/tiles.png", ".4bpp.smol");
static const u8 sSeviiLabMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/sevii_lab/tilemap.bin.smolTM");
static const u8 sAbyssalRuinsMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/abyssal_ruins/tiles.png", ".gbapal");
static const u8 sAbyssalRuinsMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/abyssal_ruins/tiles.png", ".4bpp.smol");
static const u8 sAbyssalRuinsMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/abyssal_ruins/tilemap.bin.smolTM");
static const u8 sKantuCaveMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/kantu_cave/tiles.png", ".gbapal");
static const u8 sKantuCaveMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/kantu_cave/tiles.png", ".4bpp.smol");
static const u8 sKantuCaveMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/kantu_cave/tilemap.bin.smolTM");
static const u8 sBattleGardenMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/battle_garden/tiles.png", ".gbapal");
static const u8 sBattleGardenMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/battle_garden/tiles.png", ".4bpp.smol");
static const u8 sBattleGardenMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/battle_garden/tilemap.bin.smolTM");
static const u8 sBattleParkMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/battle_park/tiles.png", ".gbapal");
static const u8 sBattleParkMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/battle_park/tiles.png", ".4bpp.smol");
static const u8 sBattleParkMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/battle_park/tilemap.bin.smolTM");
static const u8 sBattleSpireMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/battle_spire/tiles.png", ".gbapal");
static const u8 sBattleSpireMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/battle_spire/tiles.png", ".4bpp.smol");
static const u8 sBattleSpireMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/battle_spire/tilemap.bin.smolTM");
static const u8 sBattleClubMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/battle_club/tiles.png", ".gbapal");
static const u8 sBattleClubMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/battle_club/tiles.png", ".4bpp.smol");
static const u8 sBattleClubMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/battle_club/tilemap.bin.smolTM");
static const u8 sBattleDungeonMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/battle_dungeon/tiles.png", ".gbapal");
static const u8 sBattleDungeonMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/battle_dungeon/tiles.png", ".4bpp.smol");
static const u8 sBattleDungeonMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/battle_dungeon/tilemap.bin.smolTM");
static const u8 sBattleFactoryMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/battle_factory/tiles.png", ".gbapal");
static const u8 sBattleFactoryMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/battle_factory/tiles.png", ".4bpp.smol");
static const u8 sBattleFactoryMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/battle_factory/tilemap.bin.smolTM");
static const u8 sBattleMarketMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/battle_market/tiles.png", ".gbapal");
static const u8 sBattleMarketMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/battle_market/tiles.png", ".4bpp.smol");
static const u8 sBattleMarketMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/battle_market/tilemap.bin.smolTM");
static const u8 sBattleResortMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/battle_resort/tiles.png", ".gbapal");
static const u8 sBattleResortMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/battle_resort/tiles.png", ".4bpp.smol");
static const u8 sBattleResortMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/battle_resort/tilemap.bin.smolTM");
static const u8 sResortBoardwalkMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/resort_boardwalk/tiles.png", ".gbapal");
static const u8 sResortBoardwalkMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/resort_boardwalk/tiles.png", ".4bpp.smol");
static const u8 sResortBoardwalkMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/resort_boardwalk/tilemap.bin.smolTM");
static const u8 sNightSafariDayMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/night_safari_day/tiles.png", ".gbapal");
static const u8 sNightSafariDayMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/night_safari_day/tiles.png", ".4bpp.smol");
static const u8 sNightSafariDayMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/night_safari_day/tilemap.bin.smolTM");
static const u8 sNightSafariNightMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/night_safari/tiles.png", ".gbapal");
static const u8 sNightSafariNightMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/night_safari/tiles.png", ".4bpp.smol");
static const u8 sNightSafariNightMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/night_safari/tilemap.bin.smolTM");
static const u8 sMirageForestMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/mirage_forest/tiles.png", ".gbapal");
static const u8 sMirageForestMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/mirage_forest/tiles.png", ".4bpp.smol");
static const u8 sMirageForestMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/mirage_forest/tilemap.bin.smolTM");
static const u8 sHolonLakeMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/holon_lake/tiles.png", ".gbapal");
static const u8 sHolonLakeMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/holon_lake/tiles.png", ".4bpp.smol");
static const u8 sHolonLakeMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/holon_lake/tilemap.bin.smolTM");
static const u8 sAshfallCaveMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/ashfall_cave/tiles.png", ".gbapal");
static const u8 sAshfallCaveMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/ashfall_cave/tiles.png", ".4bpp.smol");
static const u8 sAshfallCaveMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/ashfall_cave/tilemap.bin.smolTM");
static const u8 sFarawayForestMapPreviewPalette[] = INCGFX_U8("graphics/map_preview/faraway_forest/tiles.png", ".gbapal");
static const u8 sFarawayForestMapPreviewTiles[] = INCGFX_U8("graphics/map_preview/faraway_forest/tiles.png", ".4bpp.smol");
static const u8 sFarawayForestMapPreviewTilemap[] = INCBIN_U8("graphics/map_preview/faraway_forest/tilemap.bin.smolTM");

// Orchid's own previews. The pictures come from dev_scripts/map_previews (install.py). The FRLG ones are kept, out of
// the ROM, in graphics/map_preview/frlg_originals.
static const struct MapPreviewScreen sMapPreviewScreenData[MPS_COUNT] = {
    [MPS_KANTU_FALLS] = {
        .mapsec = MAPSEC_KANTU_FALLS,
        .tilesptr = sKantuFallsMapPreviewTiles,
        .tilemapptr = sKantuFallsMapPreviewTilemap,
        .palptr = sKantuFallsMapPreviewPalette
    },
    [MPS_MT_BATOK] = {
        .mapsec = MAPSEC_MT_BATOK,
        .tilesptr = sMtBatokMapPreviewTiles,
        .tilemapptr = sMtBatokMapPreviewTilemap,
        .palptr = sMtBatokMapPreviewPalette
    },
    [MPS_ABANDONED_HOUSE] = {
        .mapsec = MAPSEC_ABANDONED_HOUSE,
        .tilesptr = sAbandonedHouseMapPreviewTiles,
        .tilemapptr = sAbandonedHouseMapPreviewTilemap,
        .palptr = sAbandonedHouseMapPreviewPalette
    },
    [MPS_RAILWAY_TUNNELS] = {
        .mapsec = MAPSEC_RAILWAY_TUNNELS,
        .tilesptr = sRailwayTunnelsMapPreviewTiles,
        .tilemapptr = sRailwayTunnelsMapPreviewTilemap,
        .palptr = sRailwayTunnelsMapPreviewPalette
    },
    [MPS_POWER_PLANT] = {
        .mapsec = MAPSEC_TOSA_POWER_PLANT,
        .tilesptr = sPowerPlantMapPreviewTiles,
        .tilemapptr = sPowerPlantMapPreviewTilemap,
        .palptr = sPowerPlantMapPreviewPalette
    },
    [MPS_MOONGROVE_MARSH] = {
        .mapsec = MAPSEC_MOONGROVE_MARSH,
        .tilesptr = sMoongroveMarshMapPreviewTiles,
        .tilemapptr = sMoongroveMarshMapPreviewTilemap,
        .palptr = sMoongroveMarshMapPreviewPalette
    },
    [MPS_HIDDEN_BASE] = {
        .mapsec = MAPSEC_CHANGU_AIRPORT,
        .byMap = TRUE,
        .name = COMPOUND_STRING("Hidden Base"),
        .tilesptr = sHiddenBaseMapPreviewTiles,
        .tilemapptr = sHiddenBaseMapPreviewTilemap,
        .palptr = sHiddenBaseMapPreviewPalette
    },
    [MPS_CONTROL_TOWER] = {
        .mapsec = MAPSEC_CHANGU_AIRPORT,
        .byMap = TRUE,
        .name = COMPOUND_STRING("Control Tower"),
        .tilesptr = sControlTowerMapPreviewTiles,
        .tilemapptr = sControlTowerMapPreviewTilemap,
        .palptr = sControlTowerMapPreviewPalette
    },
    [MPS_COLD_STORAGE] = {
        .mapsec = MAPSEC_TOSA_PORT,
        .byMap = TRUE,
        .name = COMPOUND_STRING("Cold Storage"),
        .tilesptr = sColdStorageMapPreviewTiles,
        .tilemapptr = sColdStorageMapPreviewTilemap,
        .palptr = sColdStorageMapPreviewPalette
    },
    [MPS_ROUTE_401] = {
        .mapsec = MAPSEC_ROUTE_401,
        .tilesptr = sRoute401MapPreviewTiles,
        .tilemapptr = sRoute401MapPreviewTilemap,
        .palptr = sRoute401MapPreviewPalette
    },
    [MPS_ROUTE_402] = {
        .mapsec = MAPSEC_ROUTE_402,
        .tilesptr = sRoute402MapPreviewTiles,
        .tilemapptr = sRoute402MapPreviewTilemap,
        .palptr = sRoute402MapPreviewPalette
    },
    [MPS_ROUTE_403] = {
        .mapsec = MAPSEC_ROUTE_403,
        .tilesptr = sRoute403MapPreviewTiles,
        .tilemapptr = sRoute403MapPreviewTilemap,
        .palptr = sRoute403MapPreviewPalette
    },
    [MPS_ROUTE_404] = {
        .mapsec = MAPSEC_ROUTE_404,
        .tilesptr = sRoute404MapPreviewTiles,
        .tilemapptr = sRoute404MapPreviewTilemap,
        .palptr = sRoute404MapPreviewPalette
    },
    [MPS_ROUTE_405] = {
        .mapsec = MAPSEC_ROUTE_405,
        .tilesptr = sRoute405MapPreviewTiles,
        .tilemapptr = sRoute405MapPreviewTilemap,
        .palptr = sRoute405MapPreviewPalette
    },
    [MPS_ROUTE_406] = {
        .mapsec = MAPSEC_ROUTE_406,
        .tilesptr = sRoute406MapPreviewTiles,
        .tilemapptr = sRoute406MapPreviewTilemap,
        .palptr = sRoute406MapPreviewPalette
    },
    [MPS_ROUTE_407] = {
        .mapsec = MAPSEC_ROUTE_407,
        .tilesptr = sRoute407MapPreviewTiles,
        .tilemapptr = sRoute407MapPreviewTilemap,
        .palptr = sRoute407MapPreviewPalette
    },
    [MPS_ROUTE_408] = {
        .mapsec = MAPSEC_ROUTE_408,
        .tilesptr = sRoute408MapPreviewTiles,
        .tilemapptr = sRoute408MapPreviewTilemap,
        .palptr = sRoute408MapPreviewPalette
    },
    [MPS_ROUTE_409] = {
        .mapsec = MAPSEC_ROUTE_409,
        .tilesptr = sRoute409MapPreviewTiles,
        .tilemapptr = sRoute409MapPreviewTilemap,
        .palptr = sRoute409MapPreviewPalette
    },
    [MPS_ROUTE_410] = {
        .mapsec = MAPSEC_ROUTE_410,
        .tilesptr = sRoute410MapPreviewTiles,
        .tilemapptr = sRoute410MapPreviewTilemap,
        .palptr = sRoute410MapPreviewPalette
    },
    [MPS_MT_DRAKE] = {
        .mapsec = MAPSEC_MT_DRAKE,
        .tilesptr = sMtDrakeMapPreviewTiles,
        .tilemapptr = sMtDrakeMapPreviewTilemap,
        .palptr = sMtDrakeMapPreviewPalette
    },
    [MPS_FRIGO_CAVE] = {
        .mapsec = MAPSEC_FRIGO_CAVE,
        .tilesptr = sFrigoCaveMapPreviewTiles,
        .tilemapptr = sFrigoCaveMapPreviewTilemap,
        .palptr = sFrigoCaveMapPreviewPalette
    },
    [MPS_TIKSI_TEMPLE] = {
        .mapsec = MAPSEC_TIKSI_TEMPLE,
        .tilesptr = sTiksiTempleMapPreviewTiles,
        .tilemapptr = sTiksiTempleMapPreviewTilemap,
        .palptr = sTiksiTempleMapPreviewPalette
    },
    [MPS_GAVANI_PATH] = {
        .mapsec = MAPSEC_GAVANI_PATH,
        .tilesptr = sGavaniPathMapPreviewTiles,
        .tilemapptr = sGavaniPathMapPreviewTilemap,
        .palptr = sGavaniPathMapPreviewPalette
    },
    [MPS_FERRUM_SHRINE] = {
        .mapsec = MAPSEC_FERRUM_SHRINE,
        .tilesptr = sFerrumShrineMapPreviewTiles,
        .tilemapptr = sFerrumShrineMapPreviewTilemap,
        .palptr = sFerrumShrineMapPreviewPalette
    },
    [MPS_REGOLIS_SHRINE] = {
        .mapsec = MAPSEC_REGOLIS_SHRINE,
        .tilesptr = sRegolisShrineMapPreviewTiles,
        .tilemapptr = sRegolisShrineMapPreviewTilemap,
        .palptr = sRegolisShrineMapPreviewPalette
    },
    [MPS_RIMBA_WOOD] = {
        .mapsec = MAPSEC_RIMBA_WOOD,
        .tilesptr = sRimbaWoodMapPreviewTiles,
        .tilemapptr = sRimbaWoodMapPreviewTilemap,
        .palptr = sRimbaWoodMapPreviewPalette
    },
    [MPS_TANOBY_DELTA] = {
        .mapsec = MAPSEC_TANOBY_DELTA,
        .tilesptr = sTanobyDeltaMapPreviewTiles,
        .tilemapptr = sTanobyDeltaMapPreviewTilemap,
        .palptr = sTanobyDeltaMapPreviewPalette
    },
    [MPS_OLD_TUNNELS] = {
        .mapsec = MAPSEC_OLD_TUNNELS,
        .tilesptr = sOldTunnelsMapPreviewTiles,
        .tilemapptr = sOldTunnelsMapPreviewTilemap,
        .palptr = sOldTunnelsMapPreviewPalette
    },
    [MPS_LAKE_RASA] = {
        .mapsec = MAPSEC_LAKE_RASA,
        .tilesptr = sLakeRasaMapPreviewTiles,
        .tilemapptr = sLakeRasaMapPreviewTilemap,
        .palptr = sLakeRasaMapPreviewPalette
    },
    [MPS_LAKE_INGAT] = {
        .mapsec = MAPSEC_LAKE_INGAT,
        .tilesptr = sLakeIngatMapPreviewTiles,
        .tilemapptr = sLakeIngatMapPreviewTilemap,
        .palptr = sLakeIngatMapPreviewPalette
    },
    [MPS_LAKE_TEKAD] = {
        .mapsec = MAPSEC_LAKE_TEKAD,
        .tilesptr = sLakeTekadMapPreviewTiles,
        .tilemapptr = sLakeTekadMapPreviewTilemap,
        .palptr = sLakeTekadMapPreviewPalette
    },
    [MPS_CHALLENGERS_TRAIL] = {
        .mapsec = MAPSEC_CHALLENGERS_TRAIL,
        .tilesptr = sChallengersTrailMapPreviewTiles,
        .tilemapptr = sChallengersTrailMapPreviewTilemap,
        .palptr = sChallengersTrailMapPreviewPalette
    },
    [MPS_POKEMON_LEAGUE] = {
        .mapsec = MAPSEC_LEAGUE_SUMMIT,
        .tilesptr = sPokemonLeagueMapPreviewTiles,
        .tilemapptr = sPokemonLeagueMapPreviewTilemap,
        .palptr = sPokemonLeagueMapPreviewPalette
    },
    [MPS_ALLOTMENTS] = {
        .mapsec = MAPSEC_PINESTAMP_TOWN,
        .byMap = TRUE,
        .name = COMPOUND_STRING("Allotments"),
        .tilesptr = sAllotmentsMapPreviewTiles,
        .tilemapptr = sAllotmentsMapPreviewTilemap,
        .palptr = sAllotmentsMapPreviewPalette
    },
    [MPS_MT_EMBER] = {
        .mapsec = MAPSEC_MT_EMBER,
        .tilesptr = sMtEmberMapPreviewTiles,
        .tilemapptr = sMtEmberMapPreviewTilemap,
        .palptr = sMtEmberMapPreviewPalette
    },
    [MPS_BERRY_FOREST] = {
        .mapsec = MAPSEC_BERRY_FOREST,
        .tilesptr = sBerryForestMapPreviewTiles,
        .tilemapptr = sBerryForestMapPreviewTilemap,
        .palptr = sBerryForestMapPreviewPalette
    },
    [MPS_ICEFALL_CAVE] = {
        .mapsec = MAPSEC_ICEFALL_CAVE,
        .tilesptr = sIcefallCaveMapPreviewTiles,
        .tilemapptr = sIcefallCaveMapPreviewTilemap,
        .palptr = sIcefallCaveMapPreviewPalette
    },
    [MPS_DOTTED_HOLE] = {
        .mapsec = MAPSEC_DOTTED_HOLE,
        .tilesptr = sDottedHoleMapPreviewTiles,
        .tilemapptr = sDottedHoleMapPreviewTilemap,
        .palptr = sDottedHoleMapPreviewPalette
    },
    [MPS_TANOBY_CHAMBERS] = {
        .mapsec = MAPSEC_TANOBY_CHAMBERS,
        .byMap = TRUE,
        .tilesptr = sTanobyChambersMapPreviewTiles,
        .tilemapptr = sTanobyChambersMapPreviewTilemap,
        .palptr = sTanobyChambersMapPreviewPalette
    },
    [MPS_ROCKET_WAREHOUSE] = {
        .mapsec = MAPSEC_ROCKET_WAREHOUSE,
        .byMap = TRUE,
        .tilesptr = sRocketWarehouseMapPreviewTiles,
        .tilemapptr = sRocketWarehouseMapPreviewTilemap,
        .palptr = sRocketWarehouseMapPreviewPalette
    },
    [MPS_DESALINATION_PLANT] = {
        .mapsec = MAPSEC_DESALINATION_PLANT,
        .tilesptr = sDesalinationPlantMapPreviewTiles,
        .tilemapptr = sDesalinationPlantMapPreviewTilemap,
        .palptr = sDesalinationPlantMapPreviewPalette
    },
    [MPS_PATTERN_BUSH] = {
        .mapsec = MAPSEC_PATTERN_BUSH,
        .tilesptr = sPatternBushMapPreviewTiles,
        .tilemapptr = sPatternBushMapPreviewTilemap,
        .palptr = sPatternBushMapPreviewPalette
    },
    [MPS_LOST_CAVE] = {
        .mapsec = MAPSEC_LOST_CAVE,
        .tilesptr = sLostCaveMapPreviewTiles,
        .tilemapptr = sLostCaveMapPreviewTilemap,
        .palptr = sLostCaveMapPreviewPalette
    },
    [MPS_MAGMA_PASS] = {
        .mapsec = MAPSEC_MAGMA_PASS,
        .tilesptr = sMagmaPassMapPreviewTiles,
        .tilemapptr = sMagmaPassMapPreviewTilemap,
        .palptr = sMagmaPassMapPreviewPalette
    },
    [MPS_TIN_SHRINE] = {
        .mapsec = MAPSEC_TIN_SHRINE,
        .tilesptr = sTinShrineMapPreviewTiles,
        .tilemapptr = sTinShrineMapPreviewTilemap,
        .palptr = sTinShrineMapPreviewPalette
    },
    [MPS_BRONZE_SHRINE] = {
        .mapsec = MAPSEC_BRONZE_SHRINE,
        .tilesptr = sBronzeShrineMapPreviewTiles,
        .tilemapptr = sBronzeShrineMapPreviewTilemap,
        .palptr = sBronzeShrineMapPreviewPalette
    },
    [MPS_NINE_ISLAND] = {
        .mapsec = MAPSEC_NINE_ISLAND,
        .tilesptr = sNineIslandMapPreviewTiles,
        .tilemapptr = sNineIslandMapPreviewTilemap,
        .palptr = sNineIslandMapPreviewPalette
    },
    [MPS_SOVAL_TRENCH] = {
        .mapsec = MAPSEC_SOVAL_TRENCH,
        .tilesptr = sSovalTrenchMapPreviewTiles,
        .tilemapptr = sSovalTrenchMapPreviewTilemap,
        .palptr = sSovalTrenchMapPreviewPalette
    },
    [MPS_DESALINATION_REBUILT] = {
        .mapsec = MAPSEC_DESALINATION_PLANT,
        .byMap = TRUE,
        .tilesptr = sDesalinationRebuiltMapPreviewTiles,
        .tilemapptr = sDesalinationRebuiltMapPreviewTilemap,
        .palptr = sDesalinationRebuiltMapPreviewPalette
    },
    [MPS_RESORT_GORGEOUS] = {
        .mapsec = MAPSEC_FIVE_RESORT_GORGEOUS,
        .tilesptr = sResortGorgeousMapPreviewTiles,
        .tilemapptr = sResortGorgeousMapPreviewTilemap,
        .palptr = sResortGorgeousMapPreviewPalette
    },
    [MPS_NAVEL_ROCK] = {
        .mapsec = MAPSEC_NAVEL_ROCK,
        .tilesptr = sNavelRockMapPreviewTiles,
        .tilemapptr = sNavelRockMapPreviewTilemap,
        .palptr = sNavelRockMapPreviewPalette
    },
    [MPS_SEVII_LAB] = {
        .mapsec = MAPSEC_SIX_SEVEN_STRAIT,
        .byMap = TRUE,
        .name = COMPOUND_STRING("Laboratory"),
        .tilesptr = sSeviiLabMapPreviewTiles,
        .tilemapptr = sSeviiLabMapPreviewTilemap,
        .palptr = sSeviiLabMapPreviewPalette
    },
    [MPS_ABYSSAL_RUINS] = {
        .mapsec = MAPSEC_ABYSSAL_RUINS,
        .tilesptr = sAbyssalRuinsMapPreviewTiles,
        .tilemapptr = sAbyssalRuinsMapPreviewTilemap,
        .palptr = sAbyssalRuinsMapPreviewPalette
    },
    [MPS_KANTU_CAVE] = {
        .mapsec = MAPSEC_KANTU_CAVE,
        .tilesptr = sKantuCaveMapPreviewTiles,
        .tilemapptr = sKantuCaveMapPreviewTilemap,
        .palptr = sKantuCaveMapPreviewPalette
    },
    [MPS_BATTLE_GARDEN] = {
        .mapsec = MAPSEC_BATTLE_FRONTIER,
        .byMap = TRUE,
        .name = COMPOUND_STRING("Battle Garden"),
        .tilesptr = sBattleGardenMapPreviewTiles,
        .tilemapptr = sBattleGardenMapPreviewTilemap,
        .palptr = sBattleGardenMapPreviewPalette
    },
    [MPS_BATTLE_PARK] = {
        .mapsec = MAPSEC_BATTLE_FRONTIER,
        .tilesptr = sBattleParkMapPreviewTiles,
        .tilemapptr = sBattleParkMapPreviewTilemap,
        .palptr = sBattleParkMapPreviewPalette
    },
    [MPS_BATTLE_SPIRE] = {
        .mapsec = MAPSEC_BATTLE_FRONTIER,
        .byMap = TRUE,
        .name = COMPOUND_STRING("Battle Spire"),
        .tilesptr = sBattleSpireMapPreviewTiles,
        .tilemapptr = sBattleSpireMapPreviewTilemap,
        .palptr = sBattleSpireMapPreviewPalette
    },
    [MPS_BATTLE_CLUB] = {
        .mapsec = MAPSEC_BATTLE_FRONTIER,
        .byMap = TRUE,
        .name = COMPOUND_STRING("Battle Club"),
        .tilesptr = sBattleClubMapPreviewTiles,
        .tilemapptr = sBattleClubMapPreviewTilemap,
        .palptr = sBattleClubMapPreviewPalette
    },
    [MPS_BATTLE_DUNGEON] = {
        .mapsec = MAPSEC_BATTLE_FRONTIER,
        .byMap = TRUE,
        .name = COMPOUND_STRING("Battle Dungeon"),
        .tilesptr = sBattleDungeonMapPreviewTiles,
        .tilemapptr = sBattleDungeonMapPreviewTilemap,
        .palptr = sBattleDungeonMapPreviewPalette
    },
    [MPS_BATTLE_FACTORY] = {
        .mapsec = MAPSEC_BATTLE_FRONTIER,
        .byMap = TRUE,
        .name = COMPOUND_STRING("Battle Factory"),
        .tilesptr = sBattleFactoryMapPreviewTiles,
        .tilemapptr = sBattleFactoryMapPreviewTilemap,
        .palptr = sBattleFactoryMapPreviewPalette
    },
    [MPS_BATTLE_MARKET] = {
        .mapsec = MAPSEC_BATTLE_FRONTIER,
        .byMap = TRUE,
        .name = COMPOUND_STRING("Battle Market"),
        .tilesptr = sBattleMarketMapPreviewTiles,
        .tilemapptr = sBattleMarketMapPreviewTilemap,
        .palptr = sBattleMarketMapPreviewPalette
    },
    [MPS_BATTLE_RESORT] = {
        .mapsec = MAPSEC_BATTLE_RESORT,
        .tilesptr = sBattleResortMapPreviewTiles,
        .tilemapptr = sBattleResortMapPreviewTilemap,
        .palptr = sBattleResortMapPreviewPalette
    },
    [MPS_RESORT_BOARDWALK] = {
        .mapsec = MAPSEC_RESORT_BOARDWALK,
        .tilesptr = sResortBoardwalkMapPreviewTiles,
        .tilemapptr = sResortBoardwalkMapPreviewTilemap,
        .palptr = sResortBoardwalkMapPreviewPalette
    },
    [MPS_NIGHT_SAFARI] = {
        .mapsec = MAPSEC_NIGHT_SAFARI,
        .tilesptr = sNightSafariDayMapPreviewTiles,
        .tilemapptr = sNightSafariDayMapPreviewTilemap,
        .palptr = sNightSafariDayMapPreviewPalette,
        .nightTilesptr = sNightSafariNightMapPreviewTiles,
        .nightTilemapptr = sNightSafariNightMapPreviewTilemap,
        .nightPalptr = sNightSafariNightMapPreviewPalette
    },
    [MPS_MIRAGE_FOREST] = {     // one picture for the four forest maps (and the Strange Cave, in the same place)
        .mapsec = MAPSEC_MIRAGE_FOREST,
        .tilesptr = sMirageForestMapPreviewTiles,
        .tilemapptr = sMirageForestMapPreviewTilemap,
        .palptr = sMirageForestMapPreviewPalette
    },
    [MPS_HOLON_LAKE] = {        // and its two dome caves
        .mapsec = MAPSEC_HOLON_LAKE,
        .tilesptr = sHolonLakeMapPreviewTiles,
        .tilemapptr = sHolonLakeMapPreviewTilemap,
        .palptr = sHolonLakeMapPreviewPalette
    },
    [MPS_ASHFALL_CAVE] = {
        .mapsec = MAPSEC_ASHFALL_CAVE,
        .tilesptr = sAshfallCaveMapPreviewTiles,
        .tilemapptr = sAshfallCaveMapPreviewTilemap,
        .palptr = sAshfallCaveMapPreviewPalette
    },
    [MPS_FARAWAY_FOREST] = {    // G18's hidden forest behind the Power Tree (vanilla's Faraway Island section, renamed)
        .mapsec = MAPSEC_FARAWAY_ISLAND,
        .tilesptr = sFarawayForestMapPreviewTiles,
        .tilemapptr = sFarawayForestMapPreviewTilemap,
        .palptr = sFarawayForestMapPreviewPalette
    },
};

static const struct WindowTemplate sMapNameWindow = {
    .bg = 0,
    .tilemapLeft = 0,
    .tilemapTop = 0,
    .width = 13,
    .height = 2,
    .paletteNum = 14,
    .baseBlock = 0x1C2
};

static const struct WindowTemplate sMapNameWindowLarge = {
    .bg = 0,
    .tilemapLeft = 0,
    .tilemapTop = 0,
    .width = 22,
    .height = 2,
    .paletteNum = 14,
    .baseBlock = 0x259
};

static const struct BgTemplate sMapPreviewBgTemplate[1] = {
    {
        .mapBaseIndex = 31
    }
};

#define MPS_SEEN_FIRST (8 * sizeof(((struct SaveBlock3 *)0)->mapPreviewsSeen))
STATIC_ASSERT(MPS_COUNT <= MPS_SEEN_FIRST + 8 * sizeof(((struct SaveBlock3 *)0)->mapPreviewsSeen2), MapPreviewsSeenIsBigEnough);

// The seen bits: the first 64 in mapPreviewsSeen, the rest in mapPreviewsSeen2 at the end of SaveBlock3
static u8 *MapPreviewSeenByte(u32 id)
{
    if (id < MPS_SEEN_FIRST)
        return &gSaveBlock3Ptr->mapPreviewsSeen[id / 8];
    return &gSaveBlock3Ptr->mapPreviewsSeen2[(id - MPS_SEEN_FIRST) / 8];
}

// The preview of any map, or MPS_COUNT. Places that share their city's map section go by the map instead.
static u32 GetMapPreviewId(u32 mapGroup, u32 mapNum)
{
    const struct MapHeader *header = Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum);
    u32 i;

    switch ((mapGroup << 8) | mapNum)
    {
    case MAP_CHANGU_AIRPORT_HIDDEN_BASE:
    case MAP_CHANGU_AIRPORT_HIDDEN_BASE_B1F:
    case MAP_CHANGU_AIRPORT_HIDDEN_BASE_B2F:
        return MPS_HIDDEN_BASE;
    case MAP_CHANGU_AIRPORT_TOWER:
    case MAP_CHANGU_AIRPORT_TOWER_FLOORS:
    case MAP_CHANGU_AIRPORT_TOWER_LIFT:
        return MPS_CONTROL_TOWER;
    case MAP_COLD_STORAGE_TEST:
        return MPS_COLD_STORAGE;
    case MAP_PINESTAMP_ALLOTMENTS:
        return MPS_ALLOTMENTS;
    case MAP_FIVE_ISLAND_ROCKET_WAREHOUSE: // indoors, but a place of its own
        return MPS_ROCKET_WAREHOUSE;
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER: // one picture for the seven, each with its own name on it
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_LIPTOO_CHAMBER:
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_WEEPTH_CHAMBER:
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_DILFORD_CHAMBER:
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_SCUFIB_CHAMBER:
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_RIXY_CHAMBER:
    case MAP_SEVEN_ISLAND_TANOBY_RUINS_VIAPOIS_CHAMBER:
        return MPS_TANOBY_CHAMBERS;
    case MAP_DESALINATION_PLANT: // as it was, then nothing for the crater and the building work, then the new plant (as the map's own script picks its layout)
        if (!FlagGet(FLAG_DESALINATION_PLANT_DESTROYED))
            return MPS_DESALINATION_PLANT;
        return VarGet(VAR_WATER_PLANT_STATE) >= WATER_PLANT_OPEN ? MPS_DESALINATION_REBUILT : MPS_COUNT;
    case MAP_FRIGO_CAVE_EXTERIOR: // its preview waits for the cave
        return MPS_COUNT;
    case MAP_SEVII_LAB: // under the strait, which is a sea route's map section
    case MAP_SEVII_LAB_MACHINE:
        return MPS_SEVII_LAB;
    // The Battle Park's attractions, each from its lobby on (the rooms behind it are indoors and keep the lobby's picture)
    case MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY:
    case MAP_BATTLE_SPIRE_FLOOR_01:
        return MPS_BATTLE_SPIRE;
    case MAP_BATTLE_FRONTIER_BATTLE_ARENA_LOBBY:
    case MAP_BATTLE_CLUB_FLOOR:
        return MPS_BATTLE_CLUB;
    case MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY:
        return MPS_BATTLE_DUNGEON;
    case MAP_BATTLE_FRONTIER_BATTLE_FACTORY_LOBBY:
        return MPS_BATTLE_FACTORY;
    case MAP_BATTLE_FRONTIER_BATTLE_PALACE_LOBBY:
    case MAP_BATTLE_MARKET_FLOOR:
        return MPS_BATTLE_MARKET;
    case MAP_BATTLE_FRONTIER_BATTLE_PIKE_LOBBY:
    case MAP_BATTLE_GARDEN_MEADOW: // the gardens are outdoors, so each needs saying
    case MAP_BATTLE_GARDEN_LOTUS_POND:
    case MAP_BATTLE_GARDEN_ORCHID_GARDEN:
    case MAP_BATTLE_GARDEN_PAVILION:
    case MAP_BATTLE_GARDEN_RAINFOREST:
        return MPS_BATTLE_GARDEN;
    }

    if (header->mapType == MAP_TYPE_INDOOR) // houses, and gatehouses on the way in
        return MPS_COUNT;

    for (i = 0; i < MPS_COUNT; i++)
    {
        if (!sMapPreviewScreenData[i].byMap && sMapPreviewScreenData[i].mapsec == header->regionMapSectionId)
            return i;
    }
    return MPS_COUNT;
}

static u32 GetCurrentMapPreviewId(void)
{
    return GetMapPreviewId((u8)gSaveBlock1Ptr->location.mapGroup, (u8)gSaveBlock1Ptr->location.mapNum);
}

static bool32 HasSeenMapPreview(u32 id)
{
    return (*MapPreviewSeenByte(id) >> (id % 8)) & 1;
}

// For the region map, which lights up the places the player has been to
bool32 MapPreview_HasSeenMapSec(u32 mapsec)
{
    u32 i;

    for (i = 0; i < MPS_COUNT; i++)
    {
        if (!sMapPreviewScreenData[i].byMap && sMapPreviewScreenData[i].mapsec == mapsec && HasSeenMapPreview(i))
            return TRUE;
    }
    return FALSE;
}

// For the Town Map's panel: the place's own picture. One found by its map (a building inside the place) isn't the place's.
u32 MapPreview_GetIdForMapSec(u32 mapsec)
{
    u32 i;

    for (i = 0; i < MPS_COUNT; i++)
    {
        if (!sMapPreviewScreenData[i].byMap && sMapPreviewScreenData[i].mapsec == mapsec)
            return i;
    }
    return MPS_COUNT;
}

// The picture as the place shows it now: the evening and night one from evening to dawn, if it has one.
// Only pictures on the usual three palettes (13 to 15) can be shown on the Town Map.
bool32 MapPreview_GetPicture(u32 id, const void **tiles, const void **tilemap, const void **pal)
{
    const struct MapPreviewScreen *preview;
    enum TimeOfDay time;

    if (id >= MPS_COUNT)
        return FALSE;
    preview = &sMapPreviewScreenData[id];
    if (preview->usesAllPalettes || preview->tilesptr == NULL)
        return FALSE;
    *tiles = preview->tilesptr;
    *tilemap = preview->tilemapptr;
    *pal = preview->palptr;
    time = GetTimeOfDay();
    if (preview->nightTilesptr != NULL && (time == TIME_EVENING || time == TIME_NIGHT))
    {
        *tiles = preview->nightTilesptr;
        *tilemap = preview->nightTilemapptr;
        *pal = preview->nightPalptr;
    }
    return TRUE;
}

// In a house or a gatehouse the player hasn't left the area yet
static bool32 IsMapPartOfAnyPreviewArea(u32 mapGroup, u32 mapNum)
{
    return GetMapPreviewId(mapGroup, mapNum) == MPS_COUNT
        && Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum)->mapType == MAP_TYPE_INDOOR;
}

// Called once for each change of map, by a warp or on foot, as soon as the new location is set.
// A place shows its preview every time it's entered from somewhere else, but not between its own maps.
void MapPreview_OnChangeMap(void)
{
    u32 group = (u8)gSaveBlock1Ptr->location.mapGroup, num = (u8)gSaveBlock1Ptr->location.mapNum;
    u32 id = GetMapPreviewId(group, num);

    sPreviewJustShown = FALSE;
    if (IsMapPartOfAnyPreviewArea(group, num) || id == sPreviewArea)
        return;
    sPreviewArea = id;
    sPreviewPending = id != MPS_COUNT;
}

// Whether a warp to this map is going to show a preview
bool32 MapPreview_WillShowFor(u32 mapGroup, u32 mapNum)
{
    u32 id = GetMapPreviewId(mapGroup, mapNum);

    return MPS_ENABLE_MAP_PREVIEWS && id != MPS_COUNT && id != sPreviewArea && !FlagGet(FLAG_HIDE_MAP_NAME_POPUP);
}

// A loaded save starts where it left off, with no preview.
void MapPreview_OnContinue(void)
{
    sPreviewArea = GetCurrentMapPreviewId();
    sPreviewPending = FALSE;
    sPreviewJustShown = FALSE;
}

bool32 ShouldRunMapPreview(void)
{
    return MPS_ENABLE_MAP_PREVIEWS && sPreviewPending && !FlagGet(FLAG_HIDE_MAP_NAME_POPUP) && GetCurrentMapPreviewId() != MPS_COUNT;
}

// The preview has the name on it already
bool32 MapPreview_ReplacesNamePopup(void)
{
    return sPreviewJustShown || ShouldRunMapPreview();
}

// Walking over the edge of a map loads nothing, so there the preview comes up after the first step.
bool32 TryStartWalkInMapPreview(void)
{
    if (!ShouldRunMapPreview())
        return FALSE;
    ScriptContext_SetupScript(EventScript_WalkInMapPreview);
    return TRUE;
}

// For EventScript_WalkInMapPreview, once the screen is black. Like a warp it leaves the field's windows alone: without them
// the name's window would bring a tilemap of its own and hide the picture. The heap is reset on the way back.
void ShowWalkInMapPreview(void)
{
    if (CurrentMapHasPreviewScreen(MPS_TYPE_FADE_IN))
    {
        sWalkInPreview = TRUE;
        SetMainCallback2(CB2_ReturnToFieldContinueScript);
    }
    else
    {
        SetMainCallback2(CB2_DoChangeMap);
        gMain.savedCallback = CB2_ReturnToFieldContinueScript;
    }
}

// The field is reloaded after every battle and menu too, so there it only counts straight after ShowWalkInMapPreview.
bool32 TakeWalkInMapPreview(void)
{
    bool32 walkIn = sWalkInPreview;

    sWalkInPreview = FALSE;
    return walkIn && ShouldRunMapPreview();
}

// How the picture comes and goes depends on where it leads, as in FireRed and LeafGreen: the open air dissolves out of it
// like Viridian Forest, caves have the white of the way in after it, and buildings fade to black.
static enum MapPreviewScreenType GetCurrentMapPreviewType(void)
{
    enum MapType mapType = GetCurrentMapType();

    if (IsMapTypeOutdoors(mapType))
        return MPS_TYPE_FADE_IN;
    if (mapType == MAP_TYPE_UNDERGROUND)
        return MPS_TYPE_CAVE;
    return MPS_TYPE_BASIC;
}

bool32 CurrentMapHasPreviewScreen(enum MapPreviewScreenType type)
{
    if (GetCurrentMapPreviewId() == MPS_COUNT)
        return FALSE;
    return type == MPS_TYPE_ANY || GetCurrentMapPreviewType() == type;
}

void MapPreview_InitBgs(void)
{
    InitBgsFromTemplates(0, sMapPreviewBgTemplate, NELEMS(sMapPreviewBgTemplate));
    ShowBg(0);
}

void MapPreview_LoadGfx(mapsec_u8_t mapsec)
{
    u32 idx = GetCurrentMapPreviewId();

    if (idx != MPS_COUNT)
    {
        const struct MapPreviewScreen *preview = &sMapPreviewScreenData[idx];
        const void *tiles = preview->tilesptr, *tilemap = preview->tilemapptr, *pal = preview->palptr;
        enum TimeOfDay time = GetTimeOfDay();

        if (preview->nightTilesptr != NULL && (time == TIME_EVENING || time == TIME_NIGHT)) // from evening to dawn
        {
            tiles = preview->nightTilesptr;
            tilemap = preview->nightTilemapptr;
            pal = preview->nightPalptr;
        }
        ResetTempTileDataBuffers();
        if (preview->usesAllPalettes)
            LoadPalette(pal, BG_PLTT_ID(0), 16 * PLTT_SIZE_4BPP);
        else
            LoadPalette(pal, BG_PLTT_ID(13), 3 * PLTT_SIZE_4BPP);

        DecompressAndCopyTileDataToVram(0, tiles, 0, 0, 0);
        if (GetBgTilemapBuffer(0) == NULL)
        {
            SetBgTilemapBuffer(0, Alloc(BG_SCREEN_SIZE));
            sAllocedBg0TilemapBuffer = TRUE;
        }
        else
        {
            sAllocedBg0TilemapBuffer = FALSE;
        }
        CopyToBgTilemapBuffer(0, tilemap, 0, 0x000);
        CopyBgTilemapBufferToVram(0);
    }
}

void MapPreview_Unload(s32 windowId)
{
    if (windowId != WINDOW_NONE)
        RemoveWindow(windowId);
    if (sAllocedBg0TilemapBuffer)
    {
        Free(GetBgTilemapBuffer(0));
    }
}

bool32 MapPreview_IsGfxLoadFinished(void)
{
    return FreeTempTileDataBuffersIfPossible();
}

u16 MapPreview_CreateMapNameWindow(mapsec_u8_t mapsec)
{
    u16 windowId;
    u32 xctr;
    s32 stringWidth;
    u32 fontId;
    #ifdef BUGFIX
    // Fixes access violations indicated below.
    u8 color[3];
    #else
    u8 color[0];
    #endif

    u32 idx = GetCurrentMapPreviewId();

    if (idx != MPS_COUNT && sMapPreviewScreenData[idx].name != NULL)
        StringCopy(gStringVar4, sMapPreviewScreenData[idx].name);
    else
        GetMapName(gStringVar4, mapsec, 0);
    // Use a longer window size if the map name is too long to fit.
    fontId = GetFontIdToFit(gStringVar4, FONT_NORMAL, 0, 104);
    stringWidth = GetStringWidth(fontId, gStringVar4, 0);
    if (stringWidth > 104)
    {
        windowId = AddWindow(&sMapNameWindowLarge);
        xctr = 177 - stringWidth;
    }
    else
    {
        xctr = 104 - stringWidth;
        windowId = AddWindow(&sMapNameWindow);
    }
    FillWindowPixelBuffer(windowId, PIXEL_FILL(1));
    PutWindowTilemap(windowId);
    color[0] = TEXT_COLOR_WHITE; // Access violation
    color[1] = TEXT_COLOR_RED; // Access violation
    color[2] = TEXT_COLOR_LIGHT_GRAY; // Access violation
    AddTextPrinterParameterized4(windowId, fontId, xctr / 2, 2, 0, 0, color/* Access violation */, -1, gStringVar4);
    return windowId;
}

#define tState      data[0]
#define tCounter    data[1]
#define tDuration   data[2]
#define tMapSecId   data[3]
#define tWindowId   data[4]

static bool32 IsLeavingCave(void)
{
    return GetMapPairFadeFromType(GetLastUsedWarpMapType(), GetCurrentMapType());
}

void RunMapPreviewScreenNonFade(u8 mapSecId)
{
    u8 taskId = CreateTask(Task_MapPreviewScreen_NonFade, 0);

    sPreviewPending = FALSE;
    sPreviewJustShown = TRUE;
    gTasks[taskId].tMapSecId = mapSecId;
}

void Task_MapPreviewScreen_NonFade(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    switch (tState)
    {
    case 0:
        SetWordTaskArg(taskId, 5, (uintptr_t)gMain.vblankCallback);
        SetVBlankCallback(NULL);
        MapPreview_InitBgs();
        MapPreview_LoadGfx(tMapSecId);
        BlendPalettes(PALETTES_ALL, 0x10, RGB_BLACK);
        tState++;
        break;
    case 1:
        if (!MapPreview_IsGfxLoadFinished())
        {
            u32 idx = GetCurrentMapPreviewId();

            if (!sMapPreviewScreenData[idx].nameDisabled)
            {
                tWindowId = MapPreview_CreateMapNameWindow(tMapSecId);
                CopyWindowToVram(tWindowId, COPYWIN_FULL);
            }
            tState++;
        }
        break;
    case 2:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            BeginNormalPaletteFade(PALETTES_ALL, -1, 16, 0, RGB_BLACK);
            SetVBlankCallback((IntrCallback)GetWordTaskArg(taskId, 5));
            tState++;
        }
        break;
    case 3:
        if (!UpdatePaletteFade())
        {
            tDuration = MapPreview_GetDuration();
            tState++;
        }
        break;
    case 4:
        tCounter++;
        if (tCounter > tDuration || JOY_NEW(B_BUTTON))
        {
            if (CurrentMapHasPreviewScreen(MPS_TYPE_CAVE) || IsLeavingCave())
                BeginNormalPaletteFade(PALETTES_ALL, -2, 0, 16, RGB_WHITE);
            else
                BeginNormalPaletteFade(PALETTES_ALL, MPS_BASIC_FADE_SPEED, 0, 16, RGB_BLACK);
            tState++;
        }
        break;
    case 5:
        if (!UpdatePaletteFade())
        {
            int i;
            for (i = 0; i < 16; i++)
            {
                data[i] = 0;
            }
            MapPreview_Unload(tWindowId);
            if (CurrentMapHasPreviewScreen(MPS_TYPE_CAVE))
                gTasks[taskId].func = Task_EnterCaveTransition2;
            else
                SetMainCallback2(gMain.savedCallback);
        }
        break;
    }
}

#undef tDuration
#undef tMapSecId
#undef tWindowId

#define tDuration       data[2]
#define tWindowId       data[3]
#define tBLDCNT         data[4]
#define tWININ          data[5]
#define tWINOUT         data[6]
#define tBlendEVA       data[7]
#define tBlendEVB       data[8]
#define tSavedPals      9 // and 10

#define PREVIEW_PALS_SIZE   (3 * PLTT_SIZE_4BPP)
#define DISSOLVE_STEPS      16
#define DISSOLVE_DELAY      2 // frames for each step
#define RESTORE_STEPS       16

// The open air: the picture lies over the map, which is already loaded, and dissolves into it. Call this once the map is drawn
// and before the field callback. The callback fades the picture in along with everything else, and whatever it waits to do
// (walk out of a door, land, go on with a script) waits for the picture too: see IsWeatherNotFadingIn.
void RunMapPreviewScreenFadeIn(mapsec_u8_t mapsec)
{
    u32 idx = GetCurrentMapPreviewId();
    u8 taskId = CreateTask(Task_MapPreviewScreen_FadeIn, 0xFF); // after the weather, which sets the blend registers as well
    s16 *data = gTasks[taskId].data;
    u16 *savedPals = Alloc(PREVIEW_PALS_SIZE);

    sPreviewPending = FALSE;
    sPreviewJustShown = TRUE;

    CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(13)], savedPals, PREVIEW_PALS_SIZE);
    SetWordTaskArg(taskId, tSavedPals, (uintptr_t)savedPals);
    tDuration = MapPreview_GetDuration();

    MapPreview_LoadGfx(mapsec);
    tWindowId = WINDOW_NONE;
    if (!sMapPreviewScreenData[idx].nameDisabled)
    {
        tWindowId = MapPreview_CreateMapNameWindow(mapsec);
        CopyWindowToVram(tWindowId, COPYWIN_FULL);
    }
}

bool32 FadeInMapPreviewScreenIsRunning(void)
{
    return FuncIsActiveTask(Task_MapPreviewScreen_FadeIn);
}

// The map has to wait for the picture before anything is faded in.
bool32 FadeInMapPreviewScreenIsLoading(void)
{
    return FadeInMapPreviewScreenIsRunning() && (MapPreview_IsGfxLoadFinished() || IsDma3ManagerBusyWithBgCopy());
}

// While the picture is up it has to cover every sprite. Translucent ones (shadows, fog, clouds) would come out solid in the
// dissolve, since the GBA only blends two layers, so they stay hidden until it's over.
void MapPreview_UpdateOamBuffer(void)
{
    u32 i;

    if (!FadeInMapPreviewScreenIsRunning())
        return;

    for (i = 0; i < ARRAY_COUNT(gMain.oamBuffer); i++)
    {
        struct OamData *oam = &gMain.oamBuffer[i];

        if (oam->objMode == ST_OAM_OBJ_BLEND)
        {
            oam->affineMode = ST_OAM_AFFINE_ERASE;
            oam->objMode = ST_OAM_OBJ_NORMAL;
        }
        else if (oam->priority == 0)
        {
            oam->priority = 1;
        }
    }
}

static void SetPreviewBlend(u32 eva, u32 evb)
{
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_OBJ | BLDCNT_TGT2_BD);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(eva, evb));
}

static void Task_MapPreviewScreen_FadeIn(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u16 *savedPals;

    switch (tState)
    {
    case 0: // the field callback's fade
        if (!gPaletteFade.active && gWeatherPtr->palProcessingState != WEATHER_PAL_STATE_SCREEN_FADING_IN)
        {
            // Some weather stops its fade just short of the picture's own colours
            CpuCopy16(&gPlttBufferUnfaded[BG_PLTT_ID(13)], &gPlttBufferFaded[BG_PLTT_ID(13)], PREVIEW_PALS_SIZE);
            tState++;
        }
        break;
    case 1:
        if (++tCounter > tDuration || JOY_NEW(B_BUTTON))
        {
            // Not before now: the weather has its own say in these when it starts
            tBLDCNT = GetGpuReg(REG_OFFSET_BLDCNT);
            tWININ = GetGpuReg(REG_OFFSET_WININ);
            tWINOUT = GetGpuReg(REG_OFFSET_WINOUT);
            SetGpuRegBits(REG_OFFSET_WININ, WININ_WIN0_CLR | WININ_WIN1_CLR);
            SetGpuRegBits(REG_OFFSET_WINOUT, WINOUT_WIN01_CLR);
            SetPreviewBlend(16, 0);
            tCounter = 0;
            tState++;
        }
        break;
    case 2:
        tCounter++;
        SetPreviewBlend(16 - tCounter / DISSOLVE_DELAY, tCounter / DISSOLVE_DELAY);
        if (tCounter == DISSOLVE_STEPS * DISSOLVE_DELAY)
        {
            FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 32, 32);
            CopyBgTilemapBufferToVram(0);
            tState++;
        }
        break;
    case 3:
        SetPreviewBlend(0, 16);
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            // An empty tilemap is all tile 0, which the picture has drawn over
            CpuFastFill16(0, (void *)BG_CHAR_ADDR(GetBgAttribute(0, BG_ATTR_CHARBASEINDEX)), TILE_SIZE_4BPP);
            MapPreview_Unload(tWindowId);
            savedPals = (u16 *)GetWordTaskArg(taskId, tSavedPals);
            LoadPalette(savedPals, BG_PLTT_ID(13), PREVIEW_PALS_SIZE);
            Free(savedPals);

            SetGpuReg(REG_OFFSET_BLDCNT, tBLDCNT);
            SetGpuReg(REG_OFFSET_WININ, tWININ);
            SetGpuReg(REG_OFFSET_WINOUT, tWINOUT);
            tBlendEVA = gWeatherPtr->targetBlendEVA;
            tBlendEVB = gWeatherPtr->targetBlendEVB;
            Weather_SetBlendCoeffs(0, 16);
            tCounter = 0;
            tState++;
        }
        break;
    case 4: // bring back the shadows and the weather
        tCounter++;
        Weather_SetBlendCoeffs(tBlendEVA * tCounter / RESTORE_STEPS, 16 - (16 - tBlendEVB) * tCounter / RESTORE_STEPS);
        if (tCounter == RESTORE_STEPS)
            DestroyTask(taskId);
        break;
    }
}

#undef tDuration
#undef tWindowId
#undef tBLDCNT
#undef tWININ
#undef tWINOUT
#undef tBlendEVA
#undef tBlendEVB
#undef tSavedPals

u16 MapPreview_GetDuration(void)
{
    u32 id = GetCurrentMapPreviewId();

    if (id == MPS_COUNT)
        return 0;
    if (HasSeenMapPreview(id))
        return MPS_DURATION_SHORT;

    *MapPreviewSeenByte(id) |= 1 << (id % 8);
    return MPS_DURATION_LONG;
}

void MapPreview_SetFlag(u16 flagId)
{
    if (!FlagGet(flagId))
    {
        sHasVisitedMapBefore = TRUE;
    }
    else
    {
        sHasVisitedMapBefore = FALSE;
    }
    FlagSet(flagId);
}

static void VblankCB_MapPreviewScript(void)
{
    TransferPlttBuffer();
}

static void CB2_MapPreviewScript(void)
{
    RunTasks();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

#define tTaskStep       data[0]
#define tFrameCounter   data[1]
#define tWindowId       data[2]
#define tDuration       data[3]

static void Task_MapPreviewScreen_Script(u8 taskId)
{
    s16 *data;

    data = gTasks[taskId].data;
    switch (tTaskStep)
    {
    case 0:
        if (!UpdatePaletteFade())
        {
            SetVBlankCallback(NULL);
            MapPreview_LoadGfx(gMapHeader.regionMapSectionId);
            BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
            gMain.savedCallback = CB2_ReturnToFieldContinueScript;
            SetMainCallback2(CB2_MapPreviewScript);
            tTaskStep++;
        }
        break;
    case 1:
        if (!MapPreview_IsGfxLoadFinished() && !IsDma3ManagerBusyWithBgCopy())
        {
            u32 idx = GetCurrentMapPreviewId();

            if (!sMapPreviewScreenData[idx].nameDisabled)
            {
                tWindowId = MapPreview_CreateMapNameWindow(gMapHeader.regionMapSectionId);
                CopyWindowToVram(tWindowId, COPYWIN_FULL);
            }
            tTaskStep++;
        }
        break;
    case 2:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            SetVBlankCallback(VblankCB_MapPreviewScript);
            FadeInFromBlack();
            tTaskStep++;
        }
        break;
    case 3:
        tFrameCounter++;
        if (tFrameCounter > tDuration || JOY_NEW(B_BUTTON))
        {
            BeginNormalPaletteFade(PALETTES_ALL, MPS_BASIC_FADE_SPEED, 0, 16, RGB_BLACK);
            tFrameCounter = 0;
            tTaskStep++;
        }
        break;
    case 4:
        if (!UpdatePaletteFade())
        {
            MapPreview_Unload(tWindowId);
            DestroyTask(taskId);
            SetMainCallback2(gMain.savedCallback);
        }
        break;
    }
}

void MapPreviewScript(struct ScriptContext *ctx)
{
    u32 duration = ScriptReadHalfword(ctx);
    u32 taskId;

    if (!CurrentMapHasPreviewScreen(MPS_TYPE_ANY))
        return;

    ScriptContext_Stop();
    FadeScreen(FADE_TO_BLACK, 0);
    taskId = CreateTask(Task_MapPreviewScreen_Script, 0);
    gTasks[taskId].tDuration = duration;
}
