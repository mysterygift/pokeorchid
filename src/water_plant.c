#include "global.h"
#include "event_data.h"
#include "fieldmap.h"
#include "overworld.h"
#include "script.h"
#include "water_plant.h"
#include "constants/power_plant.h"
#include "constants/desalination_plant.h"
#include "constants/flags.h"
#include "constants/map_event_ids.h"
#include "constants/map_types.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"
#include "constants/vars.h"
#include "constants/water_plant.h"

// The story after the Desalination Plant: docs/orchid/water_plant.md, and water_plant_build.md for what's built.
extern const u8 KantuFalls_EventScript_MeruCall[];

// The towns' lines are in their own scripts, and go by VAR_WATER_PLANT_STATE

// The flags that move the story on. W7 puts its own here. Until then nothing sets it, and the story waits at WATER_PLANT_COURTNEY_BEATEN
#define FLAG_WATER_PLANT_COURTNEY  FLAG_KANTU_COURTNEY_DEFEATED // W6: Kantu Cave's Spring
#define FLAG_WATER_PLANT_MATT      FLAG_MATT_SHIP_DEFEATED // W7: Matt beaten on his ship's bridge

// Stages 2 to 4 count these, in any order
static const u16 sMilestones[] =
{
    FLAG_BADGE06_GET,
    FLAG_CHANGU_TOWER_MATT_DEFEATED,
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

// Where the petition's tables are, and who comes out to theirs. `indoors` is where that person is the rest of the time
static const struct
{
    u16 town;
    u16 indoors;
    u16 badge; // they only come out once this is set
    u8 x, y;   // the table's middle square. It's three wide
} sPetitionTowns[] =
{
    {MAP_CHANGU_CITY, MAP_UNDEFINED, 0, 21, 13},
    {MAP_FABER_TOWN, MAP_FABER_TOWN_GYM, FLAG_BADGE02_GET, 28, 26}, // Meru
    {MAP_PINESTAMP_TOWN, MAP_UNDEFINED, 0, 13, 30},
    {MAP_OLDALE_TOWN, MAP_TELOK_TOWN_PALM_LABS, FLAG_DESALINATION_PLANT_DESTROYED, 35, 8}, // Telok Town, and Palm
    {MAP_TIMAH_CITY, MAP_TIMAH_CITY_GYM, FLAG_BADGE01_GET, 16, 32}, // Hana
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
        // Somebody with a milestone behind them already would miss the petition, as the next town would count the vote
        if (!FlagGet(FLAG_WATER_PETITION_LAUNCHED) && VarGet(VAR_WATER_PETITION) == WATER_PETITION_NOT_SIGNED)
            return FALSE;
        // fallthrough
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
static void MoveStage(void)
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

// VAR_RESULT = WATER_PETITION_PASSED or _REFUSED. Only means anything from WATER_PLANT_APPROVED on
void WaterPetition_GetResult(void)
{
    if (WATER_PETITION_CAN_STOP_PLANT && VarGet(VAR_WATER_PETITION) == WATER_PETITION_AGAINST)
        gSpecialVar_Result = WATER_PETITION_REFUSED;
    else
        gSpecialVar_Result = WATER_PETITION_PASSED;
}

// VAR_RESULT = which of sPetitionTowns this is
void WaterPetition_GetTown(void)
{
    u32 i, map = gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8);

    for (i = 0; i < ARRAY_COUNT(sPetitionTowns); i++)
    {
        if (map == sPetitionTowns[i].town)
            break;
    }
    gSpecialVar_Result = i;
}

static void SetHidden(u32 flag, bool32 hidden)
{
    if (hidden)
        FlagSet(flag);
    else
        FlagClear(flag);
}

// The petition's people are on their maps all the time, behind temporary flags
static void PlacePetition(void)
{
    u32 i, map = gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8), stage = VarGet(VAR_WATER_PLANT_STATE);

    for (i = 0; i < ARRAY_COUNT(sPetitionTowns); i++)
    {
        bool32 isOut = stage == WATER_PLANT_PETITION && FlagGet(sPetitionTowns[i].badge);

        if (map == sPetitionTowns[i].indoors)
        {
            SetHidden(FLAG_TEMP_PETITION_HIDE_NOTABLE, isOut);
            return;
        }
        if (map == sPetitionTowns[i].town)
        {
            SetHidden(FLAG_TEMP_PETITION_HIDE_NOTABLE, !isOut);
            SetHidden(FLAG_TEMP_PETITION_HIDE_CROWD, stage != WATER_PLANT_PETITION);
            SetHidden(FLAG_TEMP_PETITION_HIDE_CLERK, stage != WATER_PLANT_PETITION && stage != WATER_PLANT_APPROVED);
            SetHidden(FLAG_TEMP_PETITION_HIDE_THANKS, stage < WATER_PLANT_PETITION || stage > WATER_PLANT_BUILDING);
            if (map == MAP_CHANGU_CITY) // the launch's triggers
                VarSet(VAR_TEMP_E, stage == WATER_PLANT_PETITION && !FlagGet(FLAG_WATER_PETITION_LAUNCHED));
            // These two usually wander about where the table goes
            if (map == MAP_CHANGU_CITY && stage == WATER_PLANT_PETITION)
                SetObjEventTemplateCoords(LOCALID_CHANGU_COMMUTER, 22, 18);
            if (map == MAP_TIMAH_CITY && stage == WATER_PLANT_PETITION)
                SetObjEventTemplateCoords(LOCALID_TIMAH_PICNICKER, 10, 32);
            return;
        }
    }
}

// Everybody who's at the building site or the wells is on those two maps all the time, and only this stage's people show.
// The maps' own scripts pick the layout. Torrent's two on Kantu Peak are there at the same stage as the warm river
static void PlaceSite(void)
{
    u32 i, map = gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8), stage = VarGet(VAR_WATER_PLANT_STATE);

    if (map != MAP_KANTU_FALLS && map != MAP_NORTH_TOSA_RESERVE && map != MAP_KANTU_PEAK)
        return;
    for (i = WATER_PLANT_PETITION; i < WATER_PLANT_STAGE_COUNT; i++)
        SetHidden(FLAG_TEMP_WATER_SITE_HIDE_1 + i - WATER_PLANT_PETITION, i != stage);
    if (map == MAP_KANTU_FALLS && stage == WATER_PLANT_WARM_RIVER)
    {
        SetObjEventTemplateCoords(LOCALID_KANTU_FALLS_SAGE, 49, 41); // out from behind the trees, to meet the player
        VarSet(VAR_TEMP_E, !FlagGet(FLAG_KANTU_FALLS_HARU_SEEN));    // Haru's triggers
    }
}

// Meru rings once, in the first town the player is in at WATER_PLANT_WARM_RIVER. From ProcessPlayerFieldInput, so nothing else is going on
bool32 WaterPlant_TryCall(void)
{
    if (VarGet(VAR_WATER_PLANT_STATE) != WATER_PLANT_WARM_RIVER || FlagGet(FLAG_KANTU_FALLS_MERU_CALLED) || !IsTown())
        return FALSE;
    FlagSet(FLAG_KANTU_FALLS_MERU_CALLED);
    ScriptContext_SetupScript(KantuFalls_EventScript_MeruCall);
    return TRUE;
}

// From RunOnLoadMapScript, on every map. The table's sprite only blocks its own square, so the ground blocks the other two
void WaterPlant_OnLoadMap(void)
{
    u32 i, map = gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8);

    if (VarGet(VAR_WATER_PLANT_STATE) != WATER_PLANT_PETITION)
        return;
    for (i = 0; i < ARRAY_COUNT(sPetitionTowns); i++)
    {
        if (map == sPetitionTowns[i].town)
        {
            MapGridSetMetatileImpassabilityAt(sPetitionTowns[i].x - 1 + MAP_OFFSET, sPetitionTowns[i].y + MAP_OFFSET, TRUE);
            MapGridSetMetatileImpassabilityAt(sPetitionTowns[i].x + 1 + MAP_OFFSET, sPetitionTowns[i].y + MAP_OFFSET, TRUE);
        }
    }
}

// From RunOnTransitionMapScript, on every map
void WaterPlant_OnEnterMap(void)
{
    MoveStage();
    PlacePetition();
    PlaceSite();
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
            VarSet(VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED);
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

// Kantu Peak and its cave have no wild Pokémon until Courtney has gone (W6). Then they come back to the cold
bool32 WaterPlant_NoWildMonsYet(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_KANTU_PEAK) && VarGet(VAR_WATER_PLANT_STATE) < WATER_PLANT_COURTNEY_BEATEN;
}
