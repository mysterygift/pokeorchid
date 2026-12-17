#include "global.h"
#include "event_data.h"
#include "overworld.h"
#include "water_plant.h"
#include "constants/desalination_plant.h"
#include "constants/flags.h"
#include "constants/map_types.h"
#include "constants/region_map_sections.h"
#include "constants/vars.h"
#include "constants/water_plant.h"

// The story after the Desalination Plant: docs/orchid/water_plant.md, and water_plant_build.md for what's built.
// The towns' lines are in their own scripts, and go by VAR_WATER_PLANT_STATE

// Matt in Changu's control tower. The flag is being renamed: drop whichever name is gone
#ifdef FLAG_CHANGU_TOWER_MATT_DEFEATED
#define FLAG_WATER_PLANT_TOWER  FLAG_CHANGU_TOWER_MATT_DEFEATED
#else
#define FLAG_WATER_PLANT_TOWER  FLAG_CHANGU_TOWER_ARCHIE_DEFEATED
#endif

// Phases W6 and W7 put their flags here. Until then nothing sets them, and the story waits at WATER_PLANT_WARM_RIVER
#define FLAG_WATER_PLANT_COURTNEY  0 // W6: FLAG_KANTU_COURTNEY_DEFEATED
#define FLAG_WATER_PLANT_MATT      0 // W7: FLAG_MATT_SHIP_DEFEATED

// Stages 2 to 4 count these, in any order
static const u16 sMilestones[] =
{
    FLAG_BADGE06_GET,
    FLAG_WATER_PLANT_TOWER,
    FLAG_BADGE07_GET,
};

static const mapsec_u16_t sTowns[] =
{
    MAPSEC_OLDALE_TOWN, // Telok Town
    MAPSEC_TOSA_PORT,
    MAPSEC_MOONGROVE_CITY,
    MAPSEC_TIMAH_CITY,
    MAPSEC_FABER_TOWN,
    MAPSEC_PINESTAMP_TOWN,
    MAPSEC_CHANGU_CITY,
    MAPSEC_BURA_CITY,
    MAPSEC_JURAN_CITY,
    MAPSEC_CORRAL_CITY,
    MAPSEC_SENOKO_CITY,
    MAPSEC_WAVEBREAK_TOWN,
    MAPSEC_CHALLENGER_GATE,
    MAPSEC_PKMN_LEAGUE, // Victory Village
    MAPSEC_INKA_CITY,
};

static bool32 IsTown(void)
{
    if (gMapHeader.mapType != MAP_TYPE_TOWN && gMapHeader.mapType != MAP_TYPE_CITY)
        return FALSE;
    for (u32 i = 0; i < ARRAY_COUNT(sTowns); i++)
    {
        if (gMapHeader.regionMapSectionId == sTowns[i])
            return TRUE;
    }
    return FALSE;
}

static bool32 CanStageBegin(u32 stage)
{
    u32 i, count = 0;

    switch (stage)
    {
    case WATER_PLANT_PETITION:
    case WATER_PLANT_WARM_RIVER: // just the next town
        return TRUE;
    case WATER_PLANT_APPROVED:
    case WATER_PLANT_DIGGING:
    case WATER_PLANT_BUILDING:
        for (i = 0; i < ARRAY_COUNT(sMilestones); i++)
            count += FlagGet(sMilestones[i]) ? 1 : 0;
        return count >= stage - WATER_PLANT_PETITION;
    case WATER_PLANT_COURTNEY_BEATEN:
        return FlagGet(FLAG_WATER_PLANT_COURTNEY);
    case WATER_PLANT_OPEN:
        return FlagGet(FLAG_WATER_PLANT_MATT);
    default:
        return FALSE;
    }
}

// Before every map's ON_TRANSITION, so the town's own scripts already see the new stage. One stage at most each time the player enters a town,
// so a save that has everything behind it still sees them all. Houses, Gyms and gatehouses don't count as leaving: only another place outdoors
void WaterPlant_OnEnterMap(void)
{
    u32 place = gMapHeader.regionMapSectionId + 1, stage;

    if (!FlagGet(FLAG_DESALINATION_PLANT_DESTROYED))
        return;
    if (!IsTown())
    {
        if (IsMapTypeOutdoors(gMapHeader.mapType) && VarGet(VAR_WATER_PLANT_TOWN) != place)
            VarSet(VAR_WATER_PLANT_TOWN, 0);
        return;
    }
    if (VarGet(VAR_WATER_PLANT_TOWN) == place)
        return;
    VarSet(VAR_WATER_PLANT_TOWN, place);
    stage = VarGet(VAR_WATER_PLANT_STATE) + 1;
    if (CanStageBegin(stage))
        VarSet(VAR_WATER_PLANT_STATE, stage);
}

// The debug menu. The two plants go along with it, or Inka City would be out of step: standing for WATER_PLANT_NONE, over and done with for the rest.
// The player counts as having just entered the town they're in, so the stage stays put until they leave and come back, or reach another
void WaterPlant_DebugSetStage(u32 stage)
{
    bool32 destroyed = stage != WATER_PLANT_NONE;

    if (destroyed != FlagGet(FLAG_DESALINATION_PLANT_DESTROYED))
    {
        if (destroyed)
        {
            FlagSet(FLAG_POWER_PLANT_SAVED);
            FlagSet(FLAG_DESALINATION_PLANT_DESTROYED);
        }
        else
        {
            FlagClear(FLAG_DESALINATION_PLANT_DESTROYED);
        }
        VarSet(VAR_DESALINATION_STORY, destroyed ? DESALINATION_OVER : DESALINATION_NOT_THERE);
        VarSet(VAR_DESALINATION_VALVES, 0);
        FlagClear(FLAG_INKA_CITY_LIGHTS_BACK);
    }
    VarSet(VAR_WATER_PLANT_STATE, stage);
    VarSet(VAR_WATER_PLANT_TOWN, destroyed && IsTown() ? gMapHeader.regionMapSectionId + 1 : 0);
}
