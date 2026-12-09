// Battle Spire: climb 100 floors with 3 Pokémon. Runs in the Battle Tower's slot
// (ORCHID_FACILITY_SPIRE == FRONTIER_FACILITY_TOWER) and keeps its state in the shared facility run:
//   run.progress = floors cleared (0 at the start, 100 after the Tycoon)
// Floor f (1-based) is the Rest floor on every 10th floor, the Top on floor 100, and otherwise one
// of the puzzle layouts, picked by OrchidFacility_PermutedIndex so each block of floors uses every
// layout once before any repeats. Trainers come from the floor number, so a repeated layout still
// brings a new opponent.
#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "frontier_util.h"
#include "orchid_facilities.h"
#include "orchid_spire.h"
#include "overworld.h"
#include "string_util.h"
#include "constants/battle_frontier.h"
#include "constants/maps.h"
#include "constants/trainers.h"

#include "data/orchid_spire_floors.h"

#define SPIRE_KEY_LAYOUT  0x5350 // 'SP'
#define SPIRE_KEY_TRAINER 0x5452 // 'TR'

static u32 CurrentFloor(void)
{
    return gSaveBlock3Ptr->facilityRun.progress + 1;
}

// Layout for each puzzle floor. Two floors in a row never share a layout (a block boundary of the
// shuffle could repeat one), which lets a reloaded map tell "this floor" from "the next floor".
static u32 PuzzleLayout(u32 floor)
{
    u32 f, layout = 0, prev = 0xFF;

    for (f = 1; f <= floor; f++)
    {
        if (f % ORCHID_SPIRE_REST_EVERY == 0)
        {
            prev = 0xFF;
            continue;
        }
        layout = OrchidFacility_PermutedIndex(f, ARRAY_COUNT(sSpireFloorMaps), SPIRE_KEY_LAYOUT);
        if (layout == prev)
            layout = (layout + 1) % ARRAY_COUNT(sSpireFloorMaps);
        prev = layout;
    }
    return layout;
}

u16 OrchidSpire_GetFloorMap(u32 floor)
{
    if (floor >= ORCHID_SPIRE_TOP_FLOOR)
        return MAP_BATTLE_SPIRE_TOP;
    if (floor % ORCHID_SPIRE_REST_EVERY == 0)
        return MAP_BATTLE_SPIRE_REST;
    return sSpireFloorMaps[PuzzleLayout(floor)];
}

static u16 CurrentMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
}

// Challenge row (0-7) of the frontier trainer table for a floor; the floor before each Rest floor
// pulls from the harder table, like the 7th battle of a Tower set.
static u32 FloorChallenge(u32 floor)
{
    return (floor - 1) * 8 / (ORCHID_SPIRE_TOP_FLOOR - 1);
}

u16 OrchidSpire_GetFloorTrainer(u32 floor)
{
    bool32 hard = (floor % ORCHID_SPIRE_REST_EVERY) == ORCHID_SPIRE_REST_EVERY - 1;
    return GetScaledFrontierTrainerIdFromRoll(FloorChallenge(floor), hard, OrchidFacility_Hash(SPIRE_KEY_TRAINER + floor));
}

bool32 OrchidSpire_InSpire(void)
{
    return OrchidFacility_IsRunActive(ORCHID_FACILITY_SPIRE)
        && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_BATTLE_SPIRE_REST);
}

static void WarpToMap(u16 map)
{
    SetWarpDestination(MAP_GROUP(map), MAP_NUM(map), 0, -1, -1);
    DoWarp();
    ResetInitialPlayerAvatarState();
}

static void SetStairsToFloor(u32 floor)
{
    u16 map = OrchidSpire_GetFloorMap(floor);
    SetDynamicWarp(0, MAP_GROUP(map), MAP_NUM(map), 0);
}

// callnative, from the lobby once the 3 Pokémon are chosen and the party is set
void OrchidSpire_StartRun(void)
{
    OrchidFacility_StartRun(ORCHID_FACILITY_SPIRE, gSaveBlock2Ptr->frontier.lvlMode);
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_TOWER);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = 0;
}

// callnative + waitstate
void OrchidSpire_WarpToCurrentFloor(void)
{
    WarpToMap(OrchidSpire_GetFloorMap(CurrentFloor()));
}

// callnative, ON_TRANSITION of every puzzle floor: dresses the guard and buffers the floor number.
// VAR_RESULT = TRUE when this is a reload of the floor just cleared (a teleport pad warps within the
// map), so the script keeps the guard hidden.
void OrchidSpire_EnterFloor(void)
{
    u32 floor = CurrentFloor();
    u32 progress = gSaveBlock3Ptr->facilityRun.progress;

    gSpecialVar_Result = FALSE;
    if (CurrentMap() != OrchidSpire_GetFloorMap(floor) && progress != 0 && CurrentMap() == OrchidSpire_GetFloorMap(progress))
    {
        floor = progress;
        gSpecialVar_Result = TRUE;
    }

    SetFacilityPtrsGetLevel();
    TRAINER_BATTLE_PARAM.opponentA = OrchidSpire_GetFloorTrainer(floor);
    SetBattleFacilityTrainerGfxId(TRAINER_BATTLE_PARAM.opponentA, 0);
    ConvertIntToDecimalStringN(gStringVar1, floor, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// callnative, before the guard battle: the opponent is re-derived (a battle reload clears it)
void OrchidSpire_PrepareFloorBattle(void)
{
    u32 floor = CurrentFloor();

    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_TOWER);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    SetFacilityPtrsGetLevel();
    if (floor >= ORCHID_SPIRE_TOP_FLOOR)
        TRAINER_BATTLE_PARAM.opponentA = TRAINER_FRONTIER_BRAIN;
    else
        TRAINER_BATTLE_PARAM.opponentA = OrchidSpire_GetFloorTrainer(floor);
    ConvertIntToDecimalStringN(gStringVar1, floor, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// callnative, after the guard is beaten (or on arriving at a Rest floor): count the floor and
// point the stairs at the next one
void OrchidSpire_ClearFloor(void)
{
    gSaveBlock3Ptr->facilityRun.progress = CurrentFloor();
    if (CurrentFloor() <= ORCHID_SPIRE_TOP_FLOOR)
        SetStairsToFloor(CurrentFloor());
}

// callnative, ON_TRANSITION of the Rest floor. Guarded so a second load of the map can't count twice.
void OrchidSpire_EnterRestFloor(void)
{
    if (CurrentFloor() % ORCHID_SPIRE_REST_EVERY == 0)
        OrchidSpire_ClearFloor();
    ConvertIntToDecimalStringN(gStringVar1, gSaveBlock3Ptr->facilityRun.progress, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// callnative: VAR_RESULT = floors cleared, also buffered in STR_VAR_1
void OrchidSpire_GetFloorsCleared(void)
{
    ConvertIntToDecimalStringN(gStringVar1, gSaveBlock3Ptr->facilityRun.progress, STR_CONV_MODE_LEFT_ALIGN, 3);
    gSpecialVar_Result = gSaveBlock3Ptr->facilityRun.progress;
}

void OrchidSpire_EndRun(void)
{
    OrchidFacility_EndRun();
}
