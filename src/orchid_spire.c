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
#include "battle_util.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "frontier_util.h"
#include "orchid_battle.h"
#include "orchid_facilities.h"
#include "orchid_spire.h"
#include "overworld.h"
#include "string_util.h"
#include "constants/battle.h"
#include "constants/battle_frontier.h"
#include "constants/maps.h"
#include "constants/trainers.h"

#include "data/orchid_spire_floors.h"

#define SPIRE_KEY_LAYOUT  0x5350 // 'SP'
#define SPIRE_KEY_TRAINER 0x5452 // 'TR'
#define SPIRE_KEY_FIELD   0x4649 // 'FI'
#define SPIRE_KEY_TRIAL   0x5449 // 'TI'
#define SPIRE_KEY_CLIMBER 0x434C // 'CL'
#define SPIRE_CLIMBERS_PER_FLOOR 2
#define SPIRE_CLIMBER_MONS       2 // climbers bring two Pokémon; the guard brings three

// run.data
enum
{
    SPIRE_TOKENS,
    SPIRE_BOONS, // SPIRE_BOON_* bits, until the next Rest floor
    SPIRE_CLIMBERS_BEATEN, // bit per climber on the current floor
};

static EWRAM_DATA bool8 sClimberBattle = FALSE;
static EWRAM_DATA u8 sClimber = 0; // which climber is battling (VAR_0x8004 does not survive frontier_get)


static const u8 sBoonCosts[SPIRE_BOON_COUNT] = {3, 2, 3};
static const u8 *const sBoonNames[SPIRE_BOON_COUNT] =
{
    COMPOUND_STRING("Mountain Air"),
    COMPOUND_STRING("Sure Footing"),
    COMPOUND_STRING("Summit Focus"),
};
static const u8 *const sTrialNames[ORCHID_TRIAL_COUNT] =
{
    [ORCHID_TRIAL_NONE]      = COMPOUND_STRING("none"),
    [ORCHID_TRIAL_SWIFT]     = COMPOUND_STRING("win within five turns"),
    [ORCHID_TRIAL_STEADY]    = COMPOUND_STRING("don't switch out"),
    [ORCHID_TRIAL_UNSCATHED] = COMPOUND_STRING("don't let a Pokémon faint"),
    [ORCHID_TRIAL_VARIETY]   = COMPOUND_STRING("never use a move twice in a row"),
    [ORCHID_TRIAL_FAIR]      = COMPOUND_STRING("win without super-effective hits"),
    [ORCHID_TRIAL_BOLD]      = COMPOUND_STRING("don't use status moves"),
};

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

// Altitude: the puzzle type of the floor's layout sets the field (PLAN.md §13)
enum SpireField OrchidSpire_GetFloorField(u32 floor)
{
    static const u8 sMixed[] = {SPIRE_FIELD_PSYCHIC, SPIRE_FIELD_TAILWIND, SPIRE_FIELD_TRICK_ROOM};
    enum SpireField field;

    if (floor >= ORCHID_SPIRE_TOP_FLOOR || floor % ORCHID_SPIRE_REST_EVERY == 0)
        return SPIRE_FIELD_NONE;
    field = sSpireFloorFields[PuzzleLayout(floor)];
    if (field == SPIRE_FIELD_MIXED)
        field = sMixed[OrchidFacility_RandRange(SPIRE_KEY_FIELD + floor, ARRAY_COUNT(sMixed))];
    return field;
}

// 0 on floors 1-25, 1 on 26-50, 2 on 51-75, 3 on 76-100
u32 OrchidSpire_GetAltitudeBand(u32 floor)
{
    if (floor == 0)
        return 0;
    return min((floor - 1) / ORCHID_SPIRE_ALTITUDE_BAND, 3);
}

// Thin air, one more each band: Stealth Rock on your side, then the guard's lead +1 Speed, then
// Spikes. The Tycoon's floor has every band but no puzzle field.
void OrchidSpire_ApplyAltitude(u32 floor)
{
    u32 band = OrchidSpire_GetAltitudeBand(floor);

    memset(gQueuedStatBoosts, 0, sizeof(gQueuedStatBoosts));
    switch (OrchidSpire_GetFloorField(floor))
    {
    case SPIRE_FIELD_PSYCHIC:    SetStartingStatus(STARTING_STATUS_PSYCHIC_TERRAIN_TEMPORARY); break;
    case SPIRE_FIELD_TAILWIND:   SetStartingStatus(STARTING_STATUS_TAILWIND_OPPONENT_TEMPORARY); break;
    case SPIRE_FIELD_TRICK_ROOM: SetStartingStatus(STARTING_STATUS_TRICK_ROOM_TEMPORARY); break;
    case SPIRE_FIELD_SNOW:       SetStartingStatus(STARTING_STATUS_WEATHER_SNOW_TEMPORARY); break;
    default: break;
    }
    if (OrchidSpire_HasBoon(SPIRE_BOON_FOCUS))
    {
        gQueuedStatBoosts[B_POSITION_PLAYER_LEFT].stats |= 1 << STAT_SPEED;
        gQueuedStatBoosts[B_POSITION_PLAYER_LEFT].statChanges[STAT_SPEED] = 1;
    }
    if (OrchidSpire_HasBoon(SPIRE_BOON_FOOTING))
        band = 0;
    if (band >= 1)
        SetStartingStatus(STARTING_STATUS_STEALTH_ROCK_PLAYER);
    if (band >= 2)
    {
        gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].stats |= 1 << STAT_SPEED;
        gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].statChanges[STAT_SPEED] = 1;
    }
    if (band >= 3)
        SetStartingStatus(STARTING_STATUS_SPIKES_PLAYER_L1);
}

// ---- floor trials ----

u32 OrchidSpire_GetFloorTrial(u32 floor)
{
    if (floor == 0 || floor >= ORCHID_SPIRE_TOP_FLOOR || floor % ORCHID_SPIRE_REST_EVERY == 0)
        return ORCHID_TRIAL_NONE;
    return 1 + OrchidFacility_RandRange(SPIRE_KEY_TRIAL + floor, ORCHID_TRIAL_COUNT - 1);
}

u32 OrchidSpire_GetTokens(void)
{
    return gSaveBlock3Ptr->facilityRun.data[SPIRE_TOKENS];
}

bool32 OrchidSpire_HasBoon(u32 boon)
{
    return OrchidFacility_IsRunActive(ORCHID_FACILITY_SPIRE) && (gSaveBlock3Ptr->facilityRun.data[SPIRE_BOONS] & (1 << boon));
}

// callnative after a guard battle is won, before ClearFloor. VAR_0x8005 = 0 (no trial), 1 (cleared,
// a token earned) or 2 (failed). STR_VAR_2 = tokens. Mountain Air heals the team here.
void OrchidSpire_ScoreTrial(void)
{
    u32 i;

    gSpecialVar_0x8005 = 0;
    if (OrchidSpire_GetFloorTrial(CurrentFloor()) != ORCHID_TRIAL_NONE)
    {
        gSpecialVar_0x8005 = gOrchidBattleResult.trialFailed ? 2 : 1;
        if (!gOrchidBattleResult.trialFailed && gSaveBlock3Ptr->facilityRun.data[SPIRE_TOKENS] < 99)
            gSaveBlock3Ptr->facilityRun.data[SPIRE_TOKENS]++;
    }
    if (OrchidSpire_HasBoon(SPIRE_BOON_AIR))
    {
        for (i = 0; i < PARTY_SIZE; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
            u32 hp = GetMonData(mon, MON_DATA_HP), maxHP = GetMonData(mon, MON_DATA_MAX_HP);
            if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || hp == 0)
                continue;
            hp = min(hp + maxHP / 4, maxHP);
            SetMonData(mon, MON_DATA_HP, &hp);
        }
    }
    ConvertIntToDecimalStringN(gStringVar2, OrchidSpire_GetTokens(), STR_CONV_MODE_LEFT_ALIGN, 2);
}

// Rest floor shop: STR_VAR_1..3 = "Name (cost)" for each boon, or "Name (owned)"; VAR_RESULT = tokens
void OrchidSpire_BufferBoons(void)
{
    u8 *const dsts[SPIRE_BOON_COUNT] = {gStringVar1, gStringVar2, gStringVar3};
    u32 i;

    for (i = 0; i < SPIRE_BOON_COUNT; i++)
    {
        u8 *dst = StringCopy(dsts[i], sBoonNames[i]);
        if (OrchidSpire_HasBoon(i))
        {
            StringCopy(dst, COMPOUND_STRING(" (active)"));
        }
        else
        {
            dst = StringCopy(dst, COMPOUND_STRING(" ("));
            dst = ConvertIntToDecimalStringN(dst, sBoonCosts[i], STR_CONV_MODE_LEFT_ALIGN, 1);
            StringCopy(dst, COMPOUND_STRING(" tokens)"));
        }
    }
    gSpecialVar_Result = OrchidSpire_GetTokens();
}

// VAR_RESULT = boon. VAR_RESULT = TRUE if bought.
void OrchidSpire_BuyBoon(void)
{
    u32 boon = gSpecialVar_Result;
    u8 *data = gSaveBlock3Ptr->facilityRun.data;

    gSpecialVar_Result = FALSE;
    if (boon >= SPIRE_BOON_COUNT || OrchidSpire_HasBoon(boon) || data[SPIRE_TOKENS] < sBoonCosts[boon])
        return;
    data[SPIRE_TOKENS] -= sBoonCosts[boon];
    data[SPIRE_BOONS] |= 1 << boon;
    gSpecialVar_Result = TRUE;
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

// The climbers on a floor: weaker than its guard (never the harder table) and never the same trainer
static u16 GetClimberTrainer(u32 floor, u32 climber)
{
    u32 roll = OrchidFacility_Hash(SPIRE_KEY_CLIMBER + floor * 4 + climber);
    u16 id = GetScaledFrontierTrainerIdFromRoll(FloorChallenge(floor), FALSE, roll);

    if (id == OrchidSpire_GetFloorTrainer(floor))
        id = GetScaledFrontierTrainerIdFromRoll(FloorChallenge(floor), FALSE, roll + 1);
    return id;
}

bool32 OrchidSpire_IsClimberBattle(void)
{
    return sClimberBattle && OrchidFacility_IsRunActive(ORCHID_FACILITY_SPIRE);
}

u32 OrchidSpire_GetClimberMonCount(u32 monsCount)
{
    return min(monsCount, (u32)SPIRE_CLIMBER_MONS);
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
    u32 i, floor = CurrentFloor();
    u32 progress = gSaveBlock3Ptr->facilityRun.progress;

    gSpecialVar_Result = FALSE;
    if (CurrentMap() != OrchidSpire_GetFloorMap(floor) && progress != 0 && CurrentMap() == OrchidSpire_GetFloorMap(progress))
    {
        floor = progress;
        gSpecialVar_Result = TRUE;
    }

    SetFacilityPtrsGetLevel();
    for (i = 0; i < SPIRE_CLIMBERS_PER_FLOOR; i++)
    {
        bool32 beaten = gSpecialVar_Result || (gSaveBlock3Ptr->facilityRun.data[SPIRE_CLIMBERS_BEATEN] & (1 << i));
        TRAINER_BATTLE_PARAM.opponentA = GetClimberTrainer(floor, i);
        SetBattleFacilityTrainerGfxId(TRAINER_BATTLE_PARAM.opponentA, 1 + i);
        VarSet(VAR_TEMP_2 + i, beaten); // the climbers' sight triggers only fire at 0
    }
    TRAINER_BATTLE_PARAM.opponentA = OrchidSpire_GetFloorTrainer(floor);
    SetBattleFacilityTrainerGfxId(TRAINER_BATTLE_PARAM.opponentA, 0);
    ConvertIntToDecimalStringN(gStringVar1, floor, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// callnative, before a climber battle (VAR_0x8004 = which climber): the floor's field and altitude
// apply, but nothing is scored
void OrchidSpire_PrepareClimberBattle(void)
{
    u32 floor = CurrentFloor();

    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_TOWER);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    SetFacilityPtrsGetLevel();
    sClimber = gSpecialVar_0x8004 % SPIRE_CLIMBERS_PER_FLOOR;
    TRAINER_BATTLE_PARAM.opponentA = GetClimberTrainer(floor, sClimber);
    OrchidSpire_ApplyAltitude(floor);
    sClimberBattle = TRUE;
}

// callnative, after a climber battle is won
void OrchidSpire_ClimberBeaten(void)
{
    u32 climber = sClimber;

    gSaveBlock3Ptr->facilityRun.data[SPIRE_CLIMBERS_BEATEN] |= 1 << climber;
    VarSet(VAR_TEMP_2 + climber, TRUE);
    sClimberBattle = FALSE;
}

// callnative, before the guard battle: the opponent is re-derived (a battle reload clears it)
void OrchidSpire_PrepareFloorBattle(void)
{
    u32 floor = CurrentFloor();

    sClimberBattle = FALSE;
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_TOWER);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    SetFacilityPtrsGetLevel();
    if (floor >= ORCHID_SPIRE_TOP_FLOOR)
        TRAINER_BATTLE_PARAM.opponentA = TRAINER_FRONTIER_BRAIN;
    else
        TRAINER_BATTLE_PARAM.opponentA = OrchidSpire_GetFloorTrainer(floor);
    ConvertIntToDecimalStringN(gStringVar1, floor, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringCopy(gStringVar2, sTrialNames[OrchidSpire_GetFloorTrial(floor)]);
    gSpecialVar_0x8005 = OrchidSpire_GetFloorTrial(floor) != ORCHID_TRIAL_NONE;
    OrchidSpire_ApplyAltitude(floor);
}

// callnative after OrchidSpire_PrepareFloorBattle: the guard explains this floor's battle conditions.
// STR_VAR_3 = the field from the floor's puzzle (VAR_0x8006 = TRUE if there is one);
// gStringVar4 = the altitude hazards (VAR_0x8007 = TRUE if there are any).
void OrchidSpire_BufferFloorConditions(void)
{
    static const u8 *const sFieldText[] =
    {
        [SPIRE_FIELD_PSYCHIC]    = COMPOUND_STRING("This floor hums with psychic power.\nWe battle on Psychic Terrain!"),
        [SPIRE_FIELD_TAILWIND]   = COMPOUND_STRING("The draft that drives these floors\nis at my back. I get a Tailwind!"),
        [SPIRE_FIELD_TRICK_ROOM] = COMPOUND_STRING("The warp pads twist space up here.\nWe battle in Trick Room!"),
        [SPIRE_FIELD_SNOW]       = COMPOUND_STRING("The ice keeps this floor freezing.\nIt's snowing in here!"),
    };
    static const u8 *const sAltitudeText[] =
    {
        [1] = COMPOUND_STRING("Above floor 25 the air is thin.\nLoose stones float around your side."),
        [2] = COMPOUND_STRING("Above floor 50 the air is thin.\nLoose stones float around your side.\pI'm used to the air up here,\nso I start with +1 Speed!"),
        [3] = COMPOUND_STRING("Above floor 75 the air is thinnest.\nStones and spikes are on your side.\pI'm used to the air up here,\nso I start with +1 Speed!"),
    };
    u32 floor = CurrentFloor();
    enum SpireField field = OrchidSpire_GetFloorField(floor);
    u32 band = OrchidSpire_HasBoon(SPIRE_BOON_FOOTING) ? 0 : OrchidSpire_GetAltitudeBand(floor);

    gSpecialVar_0x8006 = field != SPIRE_FIELD_NONE && field < ARRAY_COUNT(sFieldText) && sFieldText[field] != NULL;
    if (gSpecialVar_0x8006)
        StringExpandPlaceholders(gStringVar3, sFieldText[field]);
    gSpecialVar_0x8007 = band != 0;
    if (gSpecialVar_0x8007)
        StringExpandPlaceholders(gStringVar4, sAltitudeText[band]);
}

// callnative, after the guard is beaten (or on arriving at a Rest floor): count the floor and
// point the stairs at the next one
void OrchidSpire_ClearFloor(void)
{
    gSaveBlock3Ptr->facilityRun.progress = CurrentFloor();
    if (CurrentFloor() <= ORCHID_SPIRE_TOP_FLOOR)
        SetStairsToFloor(CurrentFloor());
    gSaveBlock3Ptr->facilityRun.data[SPIRE_CLIMBERS_BEATEN] = 0;
}

// callnative, ON_TRANSITION of the Rest floor. Guarded so a second load of the map can't count twice.
void OrchidSpire_EnterRestFloor(void)
{
    if (CurrentFloor() % ORCHID_SPIRE_REST_EVERY == 0)
    {
        OrchidSpire_ClearFloor();
        gSaveBlock3Ptr->facilityRun.data[SPIRE_BOONS] = 0; // boons last until the next Rest floor
    }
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

// Debug menu: the Spire Tycoon on floor 100 (silver or gold is picked by the debug Brain override).
void OrchidSpire_DebugSetupBrain(void)
{
    OrchidFacility_StartRun(ORCHID_FACILITY_SPIRE, FRONTIER_LVL_50);
    gSaveBlock3Ptr->facilityRun.progress = ORCHID_SPIRE_TOP_FLOOR - 1;
    OrchidSpire_PrepareFloorBattle();
}
