// Battle Garden: catch a team with Park Balls, then beat 7 elite trainers with it. Runs in the Battle
// Pike's slot (ORCHID_FACILITY_GARDEN == FRONTIER_FACILITY_PIKE). Your own party waits at the counter
// (SavePlayerParty) and every set starts from an empty party: no loaners, even below three.
//   run.progress = court battles won this run; set = progress / 7
//   run.data[GARDEN_PHASE] = catching or battling
// Catch phase: Safari rules through four walled gardens (BattleGarden_Meadow, _LotusPond, _Rainforest,
// _OrchidGarden). Every wild Pokémon is a full set from the Orchid competitive pool (gOrchidFactoryMons),
// at the flat level, so whatever you catch is ready to battle. Each set's beds are drawn from the run seed:
// tiers 1-2 in the outer beds, tiers 3-4 in the inner ones, and the farther in you are, the more of the
// inner ones you meet (none in the Meadow, all in the Orchid garden).
// Battle phase: frontier trainers with tier 3-4 teams, battles 1-6 of a set at BattleGarden_Pavilion and
// battle 7 in BattleGarden_Glasshouse, where the Head Gardener (the Pike's Brain slot) closes sets 3 and 7.
#include "global.h"
#include "battle.h"
#include "battle_frontier.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_scripts.h"
#include "frontier_util.h"
#include "orchid_battle.h"
#include "orchid_facilities.h"
#include "orchid_garden.h"
#include "party_menu.h"
#include "pokemon.h"
#include "random.h"
#include "safari_zone.h"
#include "string_util.h"
#include "constants/battle_frontier.h"
#include "constants/maps.h"
#include "constants/orchid_factory.h"
#include "constants/trainers.h"

enum
{
    GARDEN_PHASE,
    GARDEN_PETALS, // 6 bytes, by party slot: petals (low nibble), GARDEN_BLOOMED
};

#define GARDEN_PETALS_TO_BLOOM 3
#define GARDEN_BLOOMED (1 << 7) // can't evolve: starts every battle +1 in its best stat

enum
{
    PHASE_NONE,
    PHASE_CATCH,
    PHASE_BATTLE,
};

#define GARDEN_KEY_BED     0x4742 // 'GB'
#define GARDEN_KEY_TRAINER 0x4754 // 'GT'
#define GARDEN_KEY_MON     0x474D // 'GM'

extern const u8 BattleGarden_EventScript_CatchOver[];
extern const u8 BattleGarden_EventScript_RetirePrompt[];

static u32 CurrentSet(void)
{
    return gSaveBlock3Ptr->facilityRun.progress / ORCHID_GARDEN_BATTLES_PER_SET;
}

static u32 NextBattle(void)
{
    return gSaveBlock3Ptr->facilityRun.progress + 1;
}

bool32 OrchidGarden_IsCatchPhase(void)
{
    return OrchidFacility_IsRunActive(ORCHID_FACILITY_GARDEN)
        && gSaveBlock3Ptr->facilityRun.data[GARDEN_PHASE] == PHASE_CATCH;
}

bool32 OrchidGarden_IsBattlePhase(void)
{
    return OrchidFacility_IsRunActive(ORCHID_FACILITY_GARDEN)
        && gSaveBlock3Ptr->facilityRun.data[GARDEN_PHASE] == PHASE_BATTLE
        && VarGet(VAR_FRONTIER_FACILITY) == FRONTIER_FACILITY_PIKE;
}

// The set (index into gOrchidFactoryMons) living in one slot of this set's outer or inner beds.
// Slots are distinct within a bed (a shuffle of the bed's tiers, keyed by the set number).
u16 OrchidGarden_GetBedSet(bool32 inner, u32 slot)
{
    u32 first = inner ? ORCHID_FACTORY_TIER3_FIRST : ORCHID_FACTORY_TIER1_FIRST;
    u32 last = inner ? ORCHID_FACTORY_TIER4_LAST : ORCHID_FACTORY_TIER2_LAST;
    u32 key = GARDEN_KEY_BED + (CurrentSet() << 4) + (inner ? 8 : 0);

    return first + OrchidFacility_PermutedIndex(slot, last - first + 1, key);
}

// How far into the gardens you are: 0 in the Meadow, 1 the Lotus pond, 2 the Rainforest, 3 the Orchid garden
static u32 GardenDepth(void)
{
    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_BATTLE_GARDEN_MEADOW))
        return 0;
    switch (gSaveBlock1Ptr->location.mapNum)
    {
    case MAP_NUM(MAP_BATTLE_GARDEN_LOTUS_POND):    return 1;
    case MAP_NUM(MAP_BATTLE_GARDEN_RAINFOREST):    return 2;
    case MAP_NUM(MAP_BATTLE_GARDEN_ORCHID_GARDEN): return 3;
    default:                                       return 0;
    }
}

// CreateWildMon hook during the catch phase: an outer or inner bed's slot, by how far in you are
void OrchidGarden_CreateWildMon(void)
{
    bool32 inner = Random() % ORCHID_GARDEN_DEPTHS < GardenDepth();
    u32 slot = Random() % (inner ? ORCHID_GARDEN_INNER_SLOTS : ORCHID_GARDEN_OUTER_SLOTS);
    const struct TrainerMon *set = &gOrchidFactoryMons[OrchidGarden_GetBedSet(inner, slot)];
    u32 level = OrchidFacility_GetFlatLevel(gSaveBlock3Ptr->facilityRun.lvlMode);

    ZeroEnemyPartyMons();
    CreateFacilityMon(set, level, 16 + Random() % 16, READ_OTID_FROM_SAVE, 0, &gParties[B_TRAINER_OPPONENT_A][0]);
}

u16 OrchidGarden_GetOpponent(u32 battle)
{
    u32 challenge = min(3 + (battle - 1) / ORCHID_GARDEN_BATTLES_PER_SET, 7u);

    if (battle == ORCHID_GARDEN_SILVER_BATTLE || battle == ORCHID_GARDEN_GOLD_BATTLE)
        return TRAINER_FRONTIER_BRAIN;
    return GetScaledFrontierTrainerIdFromRoll(challenge, TRUE, OrchidFacility_Hash(GARDEN_KEY_TRAINER + battle));
}

// FillFrontierTrainerParty hook: elites bring three tier 3-4 sets (tier 4 only at Lv 100)
void OrchidGarden_FillOpponentParty(u32 monCount)
{
    u32 battle = NextBattle();
    u32 first = gSaveBlock3Ptr->facilityRun.lvlMode == FRONTIER_LVL_50 ? ORCHID_FACTORY_TIER3_FIRST : ORCHID_FACTORY_TIER4_FIRST;
    u32 size = ORCHID_FACTORY_TIER4_LAST - first + 1;
    u32 start = OrchidFacility_RandRange(GARDEN_KEY_MON + battle, size);
    u32 level = SetFacilityPtrsGetLevel();
    u32 otId = Random32();
    u16 chosen[MAX_FRONTIER_PARTY_SIZE];
    u32 i, j, n = 0;

    for (i = 0; i < size && n < monCount; i++)
    {
        const struct TrainerMon *mon = &gOrchidFactoryMons[first + (start + i * 7) % size];
        for (j = 0; j < n; j++)
        {
            const struct TrainerMon *other = &gOrchidFactoryMons[chosen[j]];
            if (other->species == mon->species || (mon->heldItem != ITEM_NONE && other->heldItem == mon->heldItem))
                break;
        }
        if (j != n)
            continue;
        chosen[n] = mon - gOrchidFactoryMons;
        CreateFacilityMon(mon, level, MAX_PER_STAT_IVS, otId, 0, &gParties[B_TRAINER_OPPONENT_A][n]);
        n++;
    }
}

bool32 OrchidGarden_IsCatchOver(void)
{
    return gNumSafariBalls == 0 || CalculatePlayerPartyCount() >= PARTY_SIZE;
}

// Safari hooks (safari_zone.c): NULL outside the Garden, so the Safari Zone's own scripts run
const u8 *OrchidGarden_GetSafariEndScript(bool32 retire)
{
    if (!OrchidGarden_IsCatchPhase())
        return NULL;
    return retire ? BattleGarden_EventScript_RetirePrompt : BattleGarden_EventScript_CatchOver;
}

// ---- callnatives ----

void OrchidGarden_StartRun(void)
{
    OrchidFacility_StartRun(ORCHID_FACILITY_GARDEN, gSaveBlock2Ptr->frontier.lvlMode);
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_PIKE);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = 0;
    OrchidGarden_StartCatchPhase();
}

// Empties the party and hands out the Park Balls (Safari rules, counted in gNumSafariBalls). The real party is already saved.
void OrchidGarden_StartCatchPhase(void)
{
    ZeroPlayerPartyMons();
    gPartiesCount[B_TRAINER_PLAYER] = 0;
    gSaveBlock3Ptr->facilityRun.data[GARDEN_PHASE] = PHASE_CATCH;
    memset(&gSaveBlock3Ptr->facilityRun.data[GARDEN_PETALS], 0, PARTY_SIZE);
    SetSafariZoneFlag();
    gNumSafariBalls = ORCHID_GARDEN_PARK_BALLS;
    gSafariZoneStepCounter = ORCHID_GARDEN_STEPS;
}

// STR_VAR_1 = Pokémon caught, STR_VAR_2 = Park Balls left
void OrchidGarden_GetCatchStatus(void)
{
    ConvertIntToDecimalStringN(gStringVar1, CalculatePlayerPartyCount(), STR_CONV_MODE_LEFT_ALIGN, 1);
    ConvertIntToDecimalStringN(gStringVar2, gNumSafariBalls, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// VAR_RESULT = Pokémon caught (also STR_VAR_1). The catch is healed and flattened for the court.
void OrchidGarden_EndCatchPhase(void)
{
    u32 count = CalculatePlayerPartyCount();

    ResetSafariZoneFlag();
    gNumSafariBalls = 0;
    gSafariZoneStepCounter = 0;
    gSaveBlock3Ptr->facilityRun.data[GARDEN_PHASE] = PHASE_BATTLE;
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_PIKE);
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 1);
    gSpecialVar_Result = count;
}

// Before each court battle: opponent + sprite (VAR_OBJ_GFX_ID_0), STR_VAR_1 = battle of the set,
// STR_VAR_2 = set number. VAR_RESULT = TRUE when the Head Gardener is up.
void OrchidGarden_PrepareBattle(void)
{
    u32 battle = NextBattle();
    u32 inSet = (battle - 1) % ORCHID_GARDEN_BATTLES_PER_SET;

    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_PIKE);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = inSet;
    SetFacilityPtrsGetLevel();
    TRAINER_BATTLE_PARAM.opponentA = OrchidGarden_GetOpponent(battle);
    if (TRAINER_BATTLE_PARAM.opponentA == TRAINER_FRONTIER_BRAIN)
        SetFrontierBrainObjEventGfx(FRONTIER_FACILITY_PIKE);
    else
        SetBattleFacilityTrainerGfxId(TRAINER_BATTLE_PARAM.opponentA, 0);
    ConvertIntToDecimalStringN(gStringVar1, inSet + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
    ConvertIntToDecimalStringN(gStringVar2, CurrentSet() + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringCopy(gStringVar3, OrchidBattle_GetSeasonName(OrchidBattle_GetSeason(battle, 0)));
    gSpecialVar_Result = TRAINER_BATTLE_PARAM.opponentA == TRAINER_FRONTIER_BRAIN;
}

// Bloom: the best stat of a bloomed Pokémon (its highest of Atk/Def/SpA/SpD/Spe)
bool32 OrchidGarden_IsBloomed(u32 slot, u32 *stat)
{
    struct Pokemon *mon;
    u32 s, best = 0;

    if (slot >= PARTY_SIZE || !(gSaveBlock3Ptr->facilityRun.data[GARDEN_PETALS + slot] & GARDEN_BLOOMED))
        return FALSE;
    mon = &gParties[B_TRAINER_PLAYER][slot];
    *stat = STAT_ATK;
    for (s = STAT_ATK; s <= STAT_SPDEF; s++)
    {
        u32 value = GetMonData(mon, MON_DATA_ATK + (s - STAT_ATK));
        if (value > best)
        {
            best = value;
            *stat = s;
        }
    }
    return TRUE;
}

static enum Species BloomTarget(enum Species species)
{
    const struct Evolution *evos = GetSpeciesEvolutions(species);
    u32 i;

    if (evos == NULL)
        return SPECIES_NONE;
    for (i = 0; evos[i].method != EVOLUTIONS_END; i++)
    {
        if (evos[i].targetSpecies != SPECIES_NONE && !gSpeciesInfo[evos[i].targetSpecies].isFrontierBanned)
            return evos[i].targetSpecies;
    }
    return SPECIES_NONE;
}

// After a court win: petals from the battle; a Pokémon with 3 blooms (evolves, or goes into full
// bloom if it can't). VAR_0x8005 = TRUE if one bloomed; STR_VAR_3 = what happened.
static void AddPetals(void)
{
    u8 *petals = &gSaveBlock3Ptr->facilityRun.data[GARDEN_PETALS];
    u32 slot;

    gSpecialVar_0x8005 = FALSE;
    for (slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES), target;
        u32 count = min((petals[slot] & 0xF) + gOrchidBattleResult.petals[slot], 15);

        if (species == SPECIES_NONE)
            continue;
        petals[slot] = (petals[slot] & GARDEN_BLOOMED) | count;
        if (count < GARDEN_PETALS_TO_BLOOM || gSpecialVar_0x8005)
            continue;
        petals[slot] &= GARDEN_BLOOMED; // spend the petals
        target = BloomTarget(species);
        GetMonNickname(mon, gStringVar3);
        if (target != SPECIES_NONE)
        {
            u32 hpLost = GetMonData(mon, MON_DATA_MAX_HP) - GetMonData(mon, MON_DATA_HP);
            u32 hp;
            StringAppend(gStringVar3, COMPOUND_STRING(" bloomed into "));
            StringAppend(gStringVar3, GetSpeciesName(target));
            StringAppend(gStringVar3, COMPOUND_STRING("!"));
            SetMonData(mon, MON_DATA_SPECIES, &target);
            CalculateMonStats(mon);
            hp = GetMonData(mon, MON_DATA_MAX_HP) > hpLost ? GetMonData(mon, MON_DATA_MAX_HP) - hpLost : 1;
            SetMonData(mon, MON_DATA_HP, &hp);
        }
        else if (!(petals[slot] & GARDEN_BLOOMED))
        {
            petals[slot] |= GARDEN_BLOOMED;
            StringAppend(gStringVar3, COMPOUND_STRING(" is in full bloom! It starts\nevery battle stronger."));
        }
        else
        {
            continue;
        }
        gSpecialVar_0x8005 = TRUE;
    }
}

// After a court win. VAR_RESULT = ORCHID_GARDEN_NEXT_BATTLE, _SET_OVER or _GIVE_SYMBOL.
// The record (pikeRecordStreaks) counts whole sets.
void OrchidGarden_WinBattle(void)
{
    u32 battle = NextBattle();
    struct OrchidFacilityRun *run = &gSaveBlock3Ptr->facilityRun;

    run->progress++;
    AddPetals();
    if (gSaveBlock2Ptr->frontier.pikeRecordStreaks[run->lvlMode] < CurrentSet())
        gSaveBlock2Ptr->frontier.pikeRecordStreaks[run->lvlMode] = CurrentSet();
    if (battle == ORCHID_GARDEN_SILVER_BATTLE && !FlagGet(FLAG_SYS_GARDEN_SILVER))
        gSpecialVar_Result = ORCHID_GARDEN_GIVE_SYMBOL;
    else if (battle == ORCHID_GARDEN_GOLD_BATTLE && !FlagGet(FLAG_SYS_GARDEN_GOLD))
        gSpecialVar_Result = ORCHID_GARDEN_GIVE_SYMBOL;
    else if (run->progress % ORCHID_GARDEN_BATTLES_PER_SET == 0)
        gSpecialVar_Result = ORCHID_GARDEN_SET_OVER;
    else
        gSpecialVar_Result = ORCHID_GARDEN_NEXT_BATTLE;
}

// VAR_RESULT = battles won so far in this set (6: the glasshouse is next)
void OrchidGarden_GetBattleInSet(void)
{
    gSpecialVar_Result = gSaveBlock3Ptr->facilityRun.progress % ORCHID_GARDEN_BATTLES_PER_SET;
}

// STR_VAR_1 = sets cleared this run, VAR_RESULT = the same
void OrchidGarden_GetSets(void)
{
    ConvertIntToDecimalStringN(gStringVar1, CurrentSet(), STR_CONV_MODE_LEFT_ALIGN, 2);
    gSpecialVar_Result = CurrentSet();
}

void OrchidGarden_EndRun(void)
{
    ResetSafariZoneFlag();
    gNumSafariBalls = 0;
    gSafariZoneStepCounter = 0;
    OrchidFacility_EndRun();
}

// Debug menu: the Head Gardener's silver (battle 21) or gold (battle 49) battle.
void OrchidGarden_DebugSetupBrain(bool32 gold)
{
    OrchidFacility_StartRun(ORCHID_FACILITY_GARDEN, FRONTIER_LVL_50);
    gSaveBlock3Ptr->facilityRun.progress = (gold ? ORCHID_GARDEN_GOLD_BATTLE : ORCHID_GARDEN_SILVER_BATTLE) - 1;
    gSaveBlock3Ptr->facilityRun.data[GARDEN_PHASE] = PHASE_BATTLE;
    OrchidGarden_PrepareBattle();
}
