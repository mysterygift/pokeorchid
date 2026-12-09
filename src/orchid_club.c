// Battle Club: a nightclub streak of 7 battles a night, 9 PM to 3 AM. Runs in the Battle Arena's slot
// (ORCHID_FACILITY_CLUB == FRONTIER_FACILITY_ARENA) with Tower-style singles battles, and keeps its
// state in the shared facility run:
//   run.progress = battles won this run; night = progress / 7, battle of the night = progress % 7 + 1
// Before every battle the DJ spins a "vibe" from the deck below: a stat boost or drop on the leads
// (queued like a totem boost) and/or a field effect (the trainer starting-status flags). The deck
// leans wilder as the night goes on. Opponents bring music and dance teams from gOrchidClubMons.
#include "global.h"
#include "battle.h"
#include "battle_frontier.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "event_data.h"
#include "frontier_util.h"
#include "orchid_club.h"
#include "orchid_facilities.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/battle_frontier.h"
#include "constants/orchid_club.h"
#include "constants/trainers.h"

#define CLUB_KEY_TRAINER 0x434C5452 // 'CLTR'
#define CLUB_KEY_VIBE    0x434C5642 // 'CLVB'
#define CLUB_KEY_MON     0x434C4D4E // 'CLMN'

#include "data/battle_frontier/orchid_club_mons.h"

static const u16 sClubTiers[ORCHID_CLUB_TIER_COUNT][2] =
{
    {ORCHID_CLUB_TIER1_FIRST, ORCHID_CLUB_TIER1_LAST},
    {ORCHID_CLUB_TIER2_FIRST, ORCHID_CLUB_TIER2_LAST},
    {ORCHID_CLUB_TIER3_FIRST, ORCHID_CLUB_TIER3_LAST},
};

#define VIBE_STATUS(s) ((s) + 1) // 0 = no field effect

struct ClubVibe
{
    const u8 *name;
    const u8 *desc;
    u8 tier;
    u8 weight;
    u8 status;                   // VIBE_STATUS(STARTING_STATUS_*) or 0
    s8 mine[NUM_BATTLE_STATS];   // stat stages for your lead, indexed by STAT_* (Evasion unused)
    s8 foe[NUM_BATTLE_STATS];    // ... and the foe's lead
};

static const struct ClubVibe sClubVibes[] =
{
    // Warm-up
    { COMPOUND_STRING("Soundcheck"), COMPOUND_STRING("Nothing yet. The crowd is still\nwarming up."),
      ORCHID_CLUB_WARM_UP, 3 },
    { COMPOUND_STRING("Bass Drop"), COMPOUND_STRING("Your lead's Speed goes up!"),
      ORCHID_CLUB_WARM_UP, 3, .mine = {[STAT_SPEED] = 1} },
    { COMPOUND_STRING("Slow Jam"), COMPOUND_STRING("The foe's lead slows down!"),
      ORCHID_CLUB_WARM_UP, 2, .foe = {[STAT_SPEED] = -1} },
    { COMPOUND_STRING("Electro Swing"), COMPOUND_STRING("Electric Terrain for five turns!"),
      ORCHID_CLUB_WARM_UP, 2, VIBE_STATUS(STARTING_STATUS_ELECTRIC_TERRAIN_TEMPORARY) },
    { COMPOUND_STRING("Lo-fi Haze"), COMPOUND_STRING("Misty Terrain for five turns!"),
      ORCHID_CLUB_WARM_UP, 1, VIBE_STATUS(STARTING_STATUS_MISTY_TERRAIN_TEMPORARY) },
    // Peak
    { COMPOUND_STRING("Hype Track"), COMPOUND_STRING("Your lead's Attack and Sp. Atk\ngo up!"),
      ORCHID_CLUB_PEAK, 3, .mine = {[STAT_ATK] = 1, [STAT_SPATK] = 1} },
    { COMPOUND_STRING("Crowd Surf"), COMPOUND_STRING("A tailwind blows behind you,\nbut the foe toughens up!"),
      ORCHID_CLUB_PEAK, 2, VIBE_STATUS(STARTING_STATUS_TAILWIND_PLAYER_TEMPORARY), .foe = {[STAT_DEF] = 1, [STAT_SPDEF] = 1} },
    { COMPOUND_STRING("Reverse Remix"), COMPOUND_STRING("Trick Room for five turns!"),
      ORCHID_CLUB_PEAK, 2, VIBE_STATUS(STARTING_STATUS_TRICK_ROOM_TEMPORARY) },
    { COMPOUND_STRING("Mosh Pit"), COMPOUND_STRING("Both leads hit harder, but drop\ntheir guard!"),
      ORCHID_CLUB_PEAK, 2, .mine = {[STAT_ATK] = 1, [STAT_DEF] = -1}, .foe = {[STAT_ATK] = 1, [STAT_DEF] = -1} },
    { COMPOUND_STRING("Psy-Trance"), COMPOUND_STRING("Psychic Terrain for five turns!"),
      ORCHID_CLUB_PEAK, 1, VIBE_STATUS(STARTING_STATUS_PSYCHIC_TERRAIN_TEMPORARY) },
    { COMPOUND_STRING("Grass Roots"), COMPOUND_STRING("Grassy Terrain for five turns!"),
      ORCHID_CLUB_PEAK, 1, VIBE_STATUS(STARTING_STATUS_GRASSY_TERRAIN_TEMPORARY) },
    // Last call
    { COMPOUND_STRING("Headbanger"), COMPOUND_STRING("Your lead's Attack sharply rises,\nbut its Defense falls!"),
      ORCHID_CLUB_LAST_CALL, 2, .mine = {[STAT_ATK] = 2, [STAT_DEF] = -1} },
    { COMPOUND_STRING("Lights Out"), COMPOUND_STRING("The lights cut out! Both leads\nlose accuracy."),
      ORCHID_CLUB_LAST_CALL, 2, .mine = {[STAT_ACC] = -1}, .foe = {[STAT_ACC] = -1} },
    { COMPOUND_STRING("Overdrive"), COMPOUND_STRING("Your lead's Sp. Atk and Speed go\nup, and so does the foe's Sp. Atk!"),
      ORCHID_CLUB_LAST_CALL, 1, .mine = {[STAT_SPATK] = 1, [STAT_SPEED] = 1}, .foe = {[STAT_SPATK] = 1} },
    { COMPOUND_STRING("Wonder Wall"), COMPOUND_STRING("Wonder Room for the whole\nbattle!"),
      ORCHID_CLUB_LAST_CALL, 1, VIBE_STATUS(STARTING_STATUS_WONDER_ROOM) },
    { COMPOUND_STRING("Magic Hour"), COMPOUND_STRING("Magic Room for the whole\nbattle!"),
      ORCHID_CLUB_LAST_CALL, 1, VIBE_STATUS(STARTING_STATUS_MAGIC_ROOM) },
    { COMPOUND_STRING("Afterparty"), COMPOUND_STRING("Your lead feels incredible!\nAll its stats go up."),
      ORCHID_CLUB_LAST_CALL, 1, .mine = {[STAT_ATK] = 1, [STAT_DEF] = 1, [STAT_SPEED] = 1, [STAT_SPATK] = 1, [STAT_SPDEF] = 1} },
    { COMPOUND_STRING("Encore Anthem"), COMPOUND_STRING("A tailwind blows behind the foe!\nYour lead braces itself."),
      ORCHID_CLUB_LAST_CALL, 1, VIBE_STATUS(STARTING_STATUS_TAILWIND_OPPONENT), .mine = {[STAT_DEF] = 1, [STAT_SPDEF] = 1} },
};

static const u8 *const sNightHours[ORCHID_CLUB_BATTLES_PER_NIGHT] =
{
    COMPOUND_STRING("9 PM"),
    COMPOUND_STRING("10 PM"),
    COMPOUND_STRING("11 PM"),
    COMPOUND_STRING("midnight"),
    COMPOUND_STRING("1 AM"),
    COMPOUND_STRING("2 AM"),
    COMPOUND_STRING("3 AM"),
};

static u32 NextBattle(void)
{
    return gSaveBlock3Ptr->facilityRun.progress + 1;
}

bool32 OrchidClub_IsActive(void)
{
    return OrchidFacility_IsRunActive(ORCHID_FACILITY_CLUB) && VarGet(VAR_FRONTIER_FACILITY) == FRONTIER_FACILITY_ARENA;
}

// battle = 1-based count of battles in this run
u32 OrchidClub_GetTier(u32 battle)
{
    u32 inNight = (battle - 1) % ORCHID_CLUB_BATTLES_PER_NIGHT; // 0..6
    u32 night = (battle - 1) / ORCHID_CLUB_BATTLES_PER_NIGHT;
    u32 tier = inNight < 2 ? ORCHID_CLUB_WARM_UP : inNight < 5 ? ORCHID_CLUB_PEAK : ORCHID_CLUB_LAST_CALL;

    tier += night;
    if (gSaveBlock3Ptr->facilityRun.lvlMode != FRONTIER_LVL_50 && night == 0 && tier < ORCHID_CLUB_LAST_CALL)
        tier++; // Lv 100 skips the gentlest warm-up
    return min(tier, (u32)ORCHID_CLUB_LAST_CALL);
}

u32 OrchidClub_GetVibeCount(void)
{
    return ARRAY_COUNT(sClubVibes);
}

u32 OrchidClub_GetVibeTier(u32 vibe)
{
    return sClubVibes[vibe].tier;
}

// Weighted pick from every vibe up to the night's tier; the newest tier counts extra, so strong
// effects get likelier as the night goes on.
u32 OrchidClub_GetVibe(u32 battle)
{
    u32 tier = OrchidClub_GetTier(battle);
    u32 i, total = 0, roll;

    for (i = 0; i < ARRAY_COUNT(sClubVibes); i++)
    {
        if (sClubVibes[i].tier < tier)
            total += sClubVibes[i].weight;
        else if (sClubVibes[i].tier == tier)
            total += sClubVibes[i].weight * (tier + 1);
    }
    roll = OrchidFacility_RandRange(CLUB_KEY_VIBE + battle, total);
    for (i = 0; i < ARRAY_COUNT(sClubVibes); i++)
    {
        u32 w = 0;
        if (sClubVibes[i].tier < tier)
            w = sClubVibes[i].weight;
        else if (sClubVibes[i].tier == tier)
            w = sClubVibes[i].weight * (tier + 1);
        if (roll < w)
            return i;
        roll -= w;
    }
    return 0;
}

static void QueueStages(u32 battler, const s8 *stages)
{
    u32 stat;

    // Accuracy is the last stat the queue has room for (statChanges is indexed by STAT_*)
    for (stat = STAT_ATK; stat <= STAT_ACC; stat++)
    {
        if (stages[stat] != 0)
        {
            gQueuedStatBoosts[battler].stats |= 1 << stat;
            gQueuedStatBoosts[battler].statChanges[stat] = stages[stat];
        }
    }
}

// Sets up the vibe for the next battle. Returns TRUE if it changes anything.
bool32 OrchidClub_ApplyVibe(u32 vibe)
{
    const struct ClubVibe *v = &sClubVibes[vibe];

    memset(gQueuedStatBoosts, 0, sizeof(gQueuedStatBoosts));
    if (v->status)
        SetStartingStatus(v->status - 1);
    QueueStages(B_POSITION_PLAYER_LEFT, v->mine);
    QueueStages(B_POSITION_OPPONENT_LEFT, v->foe);
    return v->status || gQueuedStatBoosts[B_POSITION_PLAYER_LEFT].stats || gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].stats;
}

u16 OrchidClub_GetOpponent(u32 battle)
{
    u32 night = (battle - 1) / ORCHID_CLUB_BATTLES_PER_NIGHT;
    bool32 hard = (battle % ORCHID_CLUB_BATTLES_PER_NIGHT) == 0;

    if (battle == ORCHID_CLUB_SILVER_BATTLE || battle == ORCHID_CLUB_GOLD_BATTLE)
        return TRAINER_FRONTIER_BRAIN;
    if (gSaveBlock3Ptr->facilityRun.lvlMode != FRONTIER_LVL_50)
        night++;
    return GetScaledFrontierTrainerIdFromRoll(night, hard, OrchidFacility_Hash(CLUB_KEY_TRAINER + battle));
}

// FillFrontierTrainerParty hook: three sets from the tier of the current battle, no repeated species or item
void OrchidClub_FillOpponentParty(u32 monCount)
{
    u32 battle = NextBattle();
    u32 tier = OrchidClub_GetTier(battle);
    u32 first = sClubTiers[tier][0], size = sClubTiers[tier][1] - first + 1;
    u32 start = OrchidFacility_RandRange(CLUB_KEY_MON + battle, size);
    u32 level = SetFacilityPtrsGetLevel();
    u32 otId = Random32();
    u16 chosen[MAX_FRONTIER_PARTY_SIZE];
    u32 i, j, n = 0;

    for (i = 0; i < size && n < monCount; i++)
    {
        const struct TrainerMon *mon = &gOrchidClubMons[first + (start + i * 5) % size];
        for (j = 0; j < n; j++)
        {
            const struct TrainerMon *other = &gOrchidClubMons[chosen[j]];
            if (other->species == mon->species || (mon->heldItem != ITEM_NONE && other->heldItem == mon->heldItem))
                break;
        }
        if (j != n)
            continue;
        chosen[n] = mon - gOrchidClubMons;
        CreateFacilityMon(mon, level, MAX_PER_STAT_IVS, otId, 0, &gParties[B_TRAINER_OPPONENT_A][n]);
        n++;
    }
}

// ---- callnatives ----

void OrchidClub_StartRun(void)
{
    OrchidFacility_StartRun(ORCHID_FACILITY_CLUB, gSaveBlock2Ptr->frontier.lvlMode);
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_ARENA);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = 0;
}

// Before each battle: sets the opponent and its sprite (VAR_OBJ_GFX_ID_0), STR_VAR_1 = the hour,
// STR_VAR_2 = battle of the night. VAR_RESULT = TRUE when the Headliner is up.
void OrchidClub_PrepareBattle(void)
{
    u32 battle = NextBattle();
    u32 inNight = (battle - 1) % ORCHID_CLUB_BATTLES_PER_NIGHT;

    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_ARENA);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = inNight;
    SetFacilityPtrsGetLevel();
    TRAINER_BATTLE_PARAM.opponentA = OrchidClub_GetOpponent(battle);
    if (TRAINER_BATTLE_PARAM.opponentA == TRAINER_FRONTIER_BRAIN)
        SetFrontierBrainObjEventGfx(FRONTIER_FACILITY_ARENA);
    else
        SetBattleFacilityTrainerGfxId(TRAINER_BATTLE_PARAM.opponentA, 0);
    StringCopy(gStringVar1, sNightHours[inNight]);
    ConvertIntToDecimalStringN(gStringVar2, inNight + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
    gSpecialVar_Result = TRAINER_BATTLE_PARAM.opponentA == TRAINER_FRONTIER_BRAIN;
}

// STR_VAR_3 = track name, STR_VAR_2 = what it does
void OrchidClub_SpinVibe(void)
{
    u32 vibe = OrchidClub_GetVibe(NextBattle());

    OrchidClub_ApplyVibe(vibe);
    StringCopy(gStringVar3, sClubVibes[vibe].name);
    StringCopy(gStringVar2, sClubVibes[vibe].desc);
}

// After a win. VAR_RESULT = ORCHID_CLUB_NEXT_BATTLE, _NIGHT_OVER or _GIVE_SYMBOL (night over and the
// Headliner was beaten for a symbol the player doesn't have yet).
void OrchidClub_WinBattle(void)
{
    u32 battle = NextBattle();
    struct OrchidFacilityRun *run = &gSaveBlock3Ptr->facilityRun;

    run->progress++;
    if (gSaveBlock2Ptr->frontier.arenaRecordStreaks[run->lvlMode] < run->progress)
        gSaveBlock2Ptr->frontier.arenaRecordStreaks[run->lvlMode] = run->progress;
    if (battle == ORCHID_CLUB_SILVER_BATTLE && !FlagGet(FLAG_SYS_CLUB_SILVER))
        gSpecialVar_Result = ORCHID_CLUB_GIVE_SYMBOL;
    else if (battle == ORCHID_CLUB_GOLD_BATTLE && !FlagGet(FLAG_SYS_CLUB_GOLD))
        gSpecialVar_Result = ORCHID_CLUB_GIVE_SYMBOL;
    else if (run->progress % ORCHID_CLUB_BATTLES_PER_NIGHT == 0)
        gSpecialVar_Result = ORCHID_CLUB_NIGHT_OVER;
    else
        gSpecialVar_Result = ORCHID_CLUB_NEXT_BATTLE;
}

// STR_VAR_1 = battles won this run, VAR_RESULT = the same
void OrchidClub_GetStreak(void)
{
    ConvertIntToDecimalStringN(gStringVar1, gSaveBlock3Ptr->facilityRun.progress, STR_CONV_MODE_LEFT_ALIGN, 3);
    gSpecialVar_Result = gSaveBlock3Ptr->facilityRun.progress;
}

void OrchidClub_EndRun(void)
{
    memset(gQueuedStatBoosts, 0, sizeof(gQueuedStatBoosts));
    OrchidFacility_EndRun();
}
