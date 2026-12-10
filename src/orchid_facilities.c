// Orchid battle facilities: the shared framework (dev_scripts/battle_facilities/PLAN.md §1).
// Run state + seeded random, flat Lv 50 / Lv 100 parties, difficulty bands and their AI flags.
#include "global.h"
#include "constants/frontier_util.h"
#include "constants/battle_frontier.h"
#include "orchid_dungeon.h"
#include "orchid_spire.h"
#include "orchid_market.h"
#include "orchid_garden.h"
#include "orchid_club.h"
#include "battle.h"
#include "battle_setup.h"
#include "event_data.h"
#include "frontier_util.h"
#include "orchid_facilities.h"
#include "pokemon.h"
#include "random.h"
#include "string_util.h"
#include "constants/battle_ai.h"
#include "constants/trainers.h"
#include "constants/orchid_factory.h"
#include "data.h"
#include "overworld.h"
#include "constants/maps.h"

#define POKETOPIA_PARK_WARP_SAFARI 8   // dev_scripts/battle_facilities/poketopia_park.py: the lodge door
#define CORRAL_CITY_WARP_SAFARI    8   // dev_scripts/tosa_maps/night_safari.py: the lodge door

// ---------------------------------------------------------------- run state

void OrchidFacility_StartRun(u32 facility, u32 lvlMode)
{
    struct OrchidFacilityRun *run = &gSaveBlock3Ptr->facilityRun;

    memset(run, 0, sizeof(*run));
    do
    {
        run->seed = Random32();
    } while (run->seed == 0); // 0 means "no run"
    run->facility = facility;
    run->lvlMode = lvlMode;
}

void OrchidFacility_EndRun(void)
{
    memset(&gSaveBlock3Ptr->facilityRun, 0, sizeof(gSaveBlock3Ptr->facilityRun));
}

bool32 OrchidFacility_IsRunActive(u32 facility)
{
    return gSaveBlock3Ptr->facilityRun.seed != 0 && gSaveBlock3Ptr->facilityRun.facility == facility;
}

u8 *OrchidFacility_GetRunData(void)
{
    return gSaveBlock3Ptr->facilityRun.data;
}

// ---------------------------------------------------------------- seeded random

// Stateless: mixes the run seed with a key (floor number, room id, ...), so any part of a run can be
// regenerated in any order, after a reset too. lowbias32 integer hash.
u32 OrchidFacility_Hash(u32 key)
{
    u32 x = gSaveBlock3Ptr->facilityRun.seed ^ (key * 0x9E3779B9);

    x ^= x >> 16;
    x *= 0x7FEB352D;
    x ^= x >> 15;
    x *= 0x846CA68B;
    x ^= x >> 16;
    return x;
}

u32 OrchidFacility_RandRange(u32 key, u32 n)
{
    if (n == 0)
        return 0;
    return OrchidFacility_Hash(key) % n;
}

// Fisher-Yates
void OrchidFacility_Shuffle(u8 *list, u32 count, u32 key)
{
    u32 i;

    for (i = count; i > 1; i--)
    {
        u32 j = OrchidFacility_RandRange(key + i, i);
        u8 tmp = list[i - 1];

        list[i - 1] = list[j];
        list[j] = tmp;
    }
}

// The index-th pick from a pool of poolSize (<= 32) items: every block of poolSize picks is its own
// shuffle of the pool, so a pool of 20 Spire layouts covers 100 floors as 5 different orders.
u32 OrchidFacility_PermutedIndex(u32 index, u32 poolSize, u32 key)
{
    u8 list[32];
    u32 i;

    if (poolSize == 0)
        return 0;
    if (poolSize > ARRAY_COUNT(list))
        poolSize = ARRAY_COUNT(list);
    for (i = 0; i < poolSize; i++)
        list[i] = i;
    OrchidFacility_Shuffle(list, poolSize, OrchidFacility_Hash(key ^ (index / poolSize) * 0x51ED27));
    return list[index % poolSize];
}

// ---------------------------------------------------------------- flat levels

// Your own Pokémon are set to exactly 50 or 100 for the challenge (scaled up or down) and must never be
// saved like that. Vanilla writes the challenge copies back to the save in several places (Sketch reset,
// Pike rooms, Pyramid floors, Dome), so the real EXP of every flattened Pokémon is remembered here and put
// back by SavePlayerPartyMon. The party in the save is never flattened, so after a reset the challenge
// flattens it again from there (SetSelectedPartyOrder).
struct FlatMon
{
    u32 personality;
    u32 exp;
};

EWRAM_DATA static bool8 sFlatPartyActive = FALSE;
EWRAM_DATA static struct FlatMon sFlatMons[PARTY_SIZE] = {0};

u32 OrchidFacility_GetFlatLevel(u32 lvlMode)
{
    switch (lvlMode)
    {
    case FRONTIER_LVL_50:
        return ORCHID_FLAT_LEVEL_50;
    case FRONTIER_LVL_OPEN:
        return ORCHID_FLAT_LEVEL_100;
    default:
        return 0; // tents and anything else keep real levels
    }
}

static void SetMonExpKeepHpRatio(struct Pokemon *mon, u32 exp)
{
    u32 hp = GetMonData(mon, MON_DATA_HP);
    u32 maxHP = GetMonData(mon, MON_DATA_MAX_HP);
    u32 newMaxHP;

    SetMonData(mon, MON_DATA_EXP, &exp);
    CalculateMonStats(mon);
    newMaxHP = GetMonData(mon, MON_DATA_MAX_HP);
    if (maxHP == 0 || hp >= maxHP)
    {
        hp = newMaxHP;
    }
    else if (hp != 0)
    {
        hp = hp * newMaxHP / maxHP;
        if (hp == 0)
            hp = 1;
    }
    SetMonData(mon, MON_DATA_HP, &hp);
}

void OrchidFacility_SetMonLevel(struct Pokemon *mon, u32 level)
{
    u32 species = GetMonData(mon, MON_DATA_SPECIES);

    if (level < 1 || level > MAX_LEVEL || species == SPECIES_NONE)
        return;
    SetMonExpKeepHpRatio(mon, gExperienceTables[gSpeciesInfo[species].growthRate][level]);
}

static struct FlatMon *FindFlatMon(u32 personality)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sFlatMons[i].personality == personality && sFlatMons[i].exp != 0)
            return &sFlatMons[i];
    }
    return NULL;
}

void OrchidFacility_FlattenPlayerParty(void)
{
    struct FlatMon flatMons[PARTY_SIZE] = {0};
    u32 level = OrchidFacility_GetFlatLevel(gSaveBlock2Ptr->frontier.lvlMode);
    u32 i;

    if (level == 0)
        return;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 personality = GetMonData(mon, MON_DATA_PERSONALITY);
        struct FlatMon *known = sFlatPartyActive ? FindFlatMon(personality) : NULL;

        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        flatMons[i].personality = personality;
        flatMons[i].exp = known ? known->exp : GetMonData(mon, MON_DATA_EXP); // already flat: keep the real EXP
        if (flatMons[i].exp == 0)
            flatMons[i].exp = 1; // 0 marks an empty entry
        OrchidFacility_SetMonLevel(mon, level);
    }
    memcpy(sFlatMons, flatMons, sizeof(sFlatMons));
    sFlatPartyActive = TRUE;
}

void OrchidFacility_ClearFlatParty(void)
{
    sFlatPartyActive = FALSE;
    memset(sFlatMons, 0, sizeof(sFlatMons));
}

bool32 OrchidFacility_IsFlatPartyActive(void)
{
    return sFlatPartyActive;
}

// SavePlayerPartyMon: a flattened Pokémon goes into the save at its real level.
struct Pokemon *OrchidFacility_UnflattenForSave(struct Pokemon *mon, struct Pokemon *scratch)
{
    struct FlatMon *known;

    if (!sFlatPartyActive)
        return mon;
    known = FindFlatMon(GetMonData(mon, MON_DATA_PERSONALITY));
    if (known == NULL || GetMonData(mon, MON_DATA_EXP) == known->exp)
        return mon;
    *scratch = *mon;
    SetMonExpKeepHpRatio(scratch, known->exp);
    return scratch;
}

// ---------------------------------------------------------------- difficulty

// Progress (battles won in the streak, or floor for floor-based runs) at which each band starts:
// ace, veteran, elite. The Frontier Brain is always ORCHID_BAND_BRAIN.
static const u16 sBandStarts[NUM_FRONTIER_FACILITIES][ORCHID_BAND_BRAIN - 1] =
{
    [ORCHID_FACILITY_SPIRE]   = {20, 40, 60},   // floors: 1-20, 21-40, 41-60, 61-99, Tycoon at 100
    [ORCHID_FACILITY_SPARE]   = {7, 21, 42},
    [ORCHID_FACILITY_MARKET]  = {7, 21, 42},
    [ORCHID_FACILITY_CLUB]    = {7, 21, 42},
    [ORCHID_FACILITY_FACTORY] = {7, 21, 42},
    [ORCHID_FACILITY_GARDEN]  = {0, 0, 7},      // court battles: elites from the start (band 3), band 4 after set 1
    [ORCHID_FACILITY_DUNGEON] = {7, 14, 21},    // floors: 1-7, 8-14, 15-21, 22-29, Dungeon Master at 30
};

// Facilities that count their own run progress (floors, or battles in a run) rather than the vanilla streak
static bool32 IsFloorBasedFacility(u32 facility)
{
    return facility == ORCHID_FACILITY_SPIRE || facility == ORCHID_FACILITY_DUNGEON
        || facility == ORCHID_FACILITY_CLUB || facility == ORCHID_FACILITY_GARDEN;
}

enum OrchidFacilityBand OrchidFacility_GetBand(void)
{
    u32 facility = VarGet(VAR_FRONTIER_FACILITY);
    u32 progress, band;

    if (facility >= NUM_FRONTIER_FACILITIES)
        return ORCHID_BAND_ROOKIE;
    if (TRAINER_BATTLE_PARAM.opponentA == TRAINER_FRONTIER_BRAIN)
        return ORCHID_BAND_BRAIN;
    if (IsFloorBasedFacility(facility) && OrchidFacility_IsRunActive(facility))
        progress = gSaveBlock3Ptr->facilityRun.progress;
    else
        progress = GetCurrentFacilityWinStreak();
    for (band = ORCHID_BAND_ROOKIE; band < ORCHID_BAND_BRAIN - 1; band++)
    {
        if (progress < sBandStarts[facility][band])
            break;
    }
    return band;
}

static const u64 sBandAiFlags[ORCHID_BAND_COUNT] =
{
    [ORCHID_BAND_ROOKIE]  = AI_FLAG_BASIC_TRAINER,
    [ORCHID_BAND_ACE]     = AI_FLAG_BASIC_TRAINER | AI_FLAG_HP_AWARE,
    [ORCHID_BAND_VETERAN] = AI_FLAG_BASIC_TRAINER | AI_FLAG_HP_AWARE | AI_FLAG_SMART_SWITCHING | AI_FLAG_ASSUME_STAB
                          | AI_FLAG_WEIGH_ABILITY_PREDICTION,
    [ORCHID_BAND_ELITE]   = AI_FLAG_SMART_TRAINER | AI_FLAG_HP_AWARE | AI_FLAG_ASSUMPTIONS,
    [ORCHID_BAND_BRAIN]   = AI_FLAG_SMART_TRAINER | AI_FLAG_HP_AWARE | AI_FLAG_PREDICTION,
};

u64 OrchidFacility_GetAiFlags(void)
{
    return sBandAiFlags[OrchidFacility_GetBand()];
}

#include "data/battle_frontier/orchid_factory_mons.h"

// ---------------------------------------------------------------- stamps
// Facility symbols are passport stamps in the Pokétopia Pass: silver for beating the Brain, gold for a
// rematch win. callnative before frontier_givesymbol: STR_VAR_1 = "silver Bloom Stamp" etc.
static const u8 *const sStampNames[NUM_FRONTIER_FACILITIES] =
{
    [ORCHID_FACILITY_SPIRE]   = COMPOUND_STRING("Summit Stamp"),
    [ORCHID_FACILITY_SPARE]   = COMPOUND_STRING("Stamp"),
    [ORCHID_FACILITY_MARKET]  = COMPOUND_STRING("Spice Stamp"),
    [ORCHID_FACILITY_CLUB]    = COMPOUND_STRING("Groove Stamp"),
    [ORCHID_FACILITY_FACTORY] = COMPOUND_STRING("Knowledge Stamp"),
    [ORCHID_FACILITY_GARDEN]  = COMPOUND_STRING("Bloom Stamp"),
    [ORCHID_FACILITY_DUNGEON] = COMPOUND_STRING("Brave Stamp"),
};

void OrchidFacility_BufferStamp(void)
{
    u32 facility = VarGet(VAR_FRONTIER_FACILITY);
    u8 *end;

    if (facility >= NUM_FRONTIER_FACILITIES)
        facility = ORCHID_FACILITY_SPARE;
    end = StringCopy(gStringVar1, GetPlayerSymbolCountForFacility(facility) == 0 ? COMPOUND_STRING("silver ") : COMPOUND_STRING("gold "));
    StringCopy(end, sStampNames[facility]);
}

// ---------------------------------------------------------------- debug: Frontier Brain battles

EWRAM_DATA u8 gOrchidDebugBrain = 0;
static EWRAM_DATA u8 sDebugBrainOldLvlMode = 0;

// callnative from Debug_EventScript_BrainBattle. VAR_0x8004 = facility, VAR_0x8005 = TRUE for gold.
// Sets up that facility's silver or gold Brain battle; VAR_RESULT = the FACILITY_BATTLE_* to start.
void OrchidFacility_DebugSetupBrain(void)
{
    u32 facility = gSpecialVar_0x8004;
    bool32 gold = gSpecialVar_0x8005;

    gOrchidDebugBrain = gold ? FRONTIER_BRAIN_GOLD : FRONTIER_BRAIN_SILVER;
    sDebugBrainOldLvlMode = gSaveBlock2Ptr->frontier.lvlMode;
    gSaveBlock2Ptr->frontier.lvlMode = FRONTIER_LVL_50;
    OrchidFacility_EndRun();
    VarSet(VAR_FRONTIER_FACILITY, facility);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = FRONTIER_STAGES_PER_CHALLENGE - 1;
    switch (facility)
    {
    case ORCHID_FACILITY_CLUB:    OrchidClub_DebugSetupBrain(gold);    break;
    case ORCHID_FACILITY_GARDEN:  OrchidGarden_DebugSetupBrain(gold);  break;
    case ORCHID_FACILITY_MARKET:  OrchidMarket_DebugSetupBrain(gold);  break;
    case ORCHID_FACILITY_SPIRE:   OrchidSpire_DebugSetupBrain();       break;
    case ORCHID_FACILITY_DUNGEON: OrchidDungeon_DebugSetupBrain();     break;
    default: break; // the Factory runs on vanilla rules, with no run state
    }
    SetFacilityPtrsGetLevel();
    TRAINER_BATTLE_PARAM.opponentA = TRAINER_FRONTIER_BRAIN;
    gSpecialVar_Result = facility == ORCHID_FACILITY_FACTORY ? FACILITY_BATTLE_FACTORY : FACILITY_BATTLE_TOWER;
}

// callnative after the battle
void OrchidFacility_DebugEndBrain(void)
{
    OrchidFacility_EndRun();
    gOrchidDebugBrain = 0;
    gSaveBlock2Ptr->frontier.lvlMode = sDebugBrainOldLvlMode;
}

// ---- Pokétopia: the Night Safari lodge has two front doors ----

// callnative, ON_TRANSITION of NightSafari_Gate: its exit is a dynamic warp back to whichever door the
// player came in by, Corral City or the Battle Park. Coming back from the trails leaves it alone.
void NightSafari_RememberEntrance(void)
{
    struct WarpData *dyn = &gSaveBlock1Ptr->dynamicWarp;

    if (gLastUsedWarp.mapGroup == MAP_GROUP(MAP_POKETOPIA_PARK) && gLastUsedWarp.mapNum == MAP_NUM(MAP_POKETOPIA_PARK))
        SetDynamicWarp(0, MAP_GROUP(MAP_POKETOPIA_PARK), MAP_NUM(MAP_POKETOPIA_PARK), POKETOPIA_PARK_WARP_SAFARI);
    else if (gLastUsedWarp.mapGroup == MAP_GROUP(MAP_CORRAL_CITY) && gLastUsedWarp.mapNum == MAP_NUM(MAP_CORRAL_CITY))
        SetDynamicWarp(0, MAP_GROUP(MAP_CORRAL_CITY), MAP_NUM(MAP_CORRAL_CITY), CORRAL_CITY_WARP_SAFARI);
    else if (!((dyn->mapGroup == MAP_GROUP(MAP_POKETOPIA_PARK) && dyn->mapNum == MAP_NUM(MAP_POKETOPIA_PARK))
            || (dyn->mapGroup == MAP_GROUP(MAP_CORRAL_CITY) && dyn->mapNum == MAP_NUM(MAP_CORRAL_CITY))))
        SetDynamicWarp(0, MAP_GROUP(MAP_CORRAL_CITY), MAP_NUM(MAP_CORRAL_CITY), CORRAL_CITY_WARP_SAFARI);
}
