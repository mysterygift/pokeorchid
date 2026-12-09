#include "global.h"
#include "battle_factory.h"
#include "battle_frontier.h"
#include "event_data.h"
#include "frontier_util.h"
#include "load_save.h"
#include "battle.h"
#include "orchid_club.h"
#include "orchid_facilities.h"
#include "orchid_spire.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/battle_factory.h"
#include "constants/battle_frontier.h"
#include "constants/orchid_club.h"
#include "constants/orchid_factory.h"
#include "constants/maps.h"
#include "constants/trainers.h"

TEST("Orchid facilities: every block of the pool is a full shuffle")
{
    u32 block, i, seen;

    gSaveBlock3Ptr->facilityRun.seed = 0x1234ABCD;
    for (block = 0; block < 5; block++)
    {
        seen = 0;
        for (i = 0; i < 20; i++)
            seen |= 1u << OrchidFacility_PermutedIndex(block * 20 + i, 20, 77);
        EXPECT_EQ(seen, (1u << 20) - 1);
    }
}

TEST("Orchid facilities: seeded picks repeat for the same seed and differ between seeds")
{
    u32 i, a[20], same = 0;

    gSaveBlock3Ptr->facilityRun.seed = 0xC0FFEE;
    for (i = 0; i < 20; i++)
        a[i] = OrchidFacility_PermutedIndex(i, 20, 3);
    for (i = 0; i < 20; i++)
        EXPECT_EQ(OrchidFacility_PermutedIndex(i, 20, 3), a[i]);
    gSaveBlock3Ptr->facilityRun.seed = 0xBEEF;
    for (i = 0; i < 20; i++)
        same += (OrchidFacility_PermutedIndex(i, 20, 3) == a[i]);
    EXPECT_LT(same, 20);
}

TEST("Orchid facilities: Open Level opponents are a flat Lv 100")
{
    EXPECT_EQ(GetFrontierEnemyMonLevel(FRONTIER_LVL_OPEN), 100);
    EXPECT_EQ(GetFrontierEnemyMonLevel(FRONTIER_LVL_50), 50);
}

TEST("Orchid facilities: setting a level keeps the HP ratio")
{
    struct Pokemon mon;
    u32 hp, oldMaxHP;

    CreateMon(&mon, SPECIES_WOBBUFFET, 30, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&mon);
    oldMaxHP = GetMonData(&mon, MON_DATA_MAX_HP);
    hp = oldMaxHP / 2;
    EXPECT_GT(hp, 0);
    SetMonData(&mon, MON_DATA_HP, &hp);
    OrchidFacility_SetMonLevel(&mon, 100);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), 100);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), hp * GetMonData(&mon, MON_DATA_MAX_HP) / oldMaxHP);
}

TEST("Orchid facilities: a flattened party is saved at its real levels")
{
    struct Pokemon *saved;

    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 30, 1, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_WYNAUT, 75, 2, OTID_STRUCT_PLAYER_ID);
    gPartiesCount[B_TRAINER_PLAYER] = 2;
    gSaveBlock2Ptr->frontier.lvlMode = FRONTIER_LVL_50;
    OrchidFacility_FlattenPlayerParty();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 50);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_LEVEL), 50);

    // vanilla write-backs (Sketch reset, Pike, Pyramid) go through SavePlayerPartyMon, in any slot order
    SavePlayerPartyMon(3, &gParties[B_TRAINER_PLAYER][1]);
    SavePlayerPartyMon(4, &gParties[B_TRAINER_PLAYER][0]);
    saved = GetSavedPlayerPartyMon(3);
    EXPECT_EQ(GetMonData(saved, MON_DATA_LEVEL), 75);
    saved = GetSavedPlayerPartyMon(4);
    EXPECT_EQ(GetMonData(saved, MON_DATA_LEVEL), 30);

    // flattening again mid-challenge (resume, re-entering a room) keeps the real EXP on record
    OrchidFacility_FlattenPlayerParty();
    SavePlayerPartyMon(4, &gParties[B_TRAINER_PLAYER][0]);
    EXPECT_EQ(GetMonData(GetSavedPlayerPartyMon(4), MON_DATA_LEVEL), 30);

    OrchidFacility_ClearFlatParty();
    EXPECT(!OrchidFacility_IsFlatPartyActive());
}


TEST("Orchid Factory: every pool set builds with its own species, item, ability and moves")
{
    u32 i, j;
    struct Pokemon mon;

    for (i = 0; i < ORCHID_FACTORY_MON_COUNT; i++)
    {
        const struct TrainerMon *fmon = &gOrchidFactoryMons[i];
        CreateFacilityMon(fmon, 50, 31, 0, 0, &mon);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_SPECIES), fmon->species);
        EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), fmon->heldItem);
        EXPECT_EQ(GetMonAbility(&mon), fmon->ability);
        for (j = 0; j < MAX_MON_MOVES; j++)
        {
            EXPECT_NE(fmon->moves[j], MOVE_NONE);
            EXPECT_EQ(GetMonData(&mon, MON_DATA_MOVE1 + j), fmon->moves[j]);
        }
    }
}

static void SetUpFactory(enum FrontierLevelMode lvlMode, u32 winStreak)
{
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_FACTORY);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    gSaveBlock2Ptr->frontier.lvlMode = lvlMode;
    gSaveBlock2Ptr->frontier.factoryWinStreaks[FRONTIER_MODE_SINGLES][lvlMode] = winStreak;
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = 0;
}

TEST("Orchid Factory: a fresh Lv 50 run rents tier 1-2 sets and meets tier 1")
{
    u32 i, j;

    SetUpFactory(FRONTIER_LVL_50, 0);
    gSpecialVar_0x8004 = BATTLE_FACTORY_FUNC_GENERATE_RENTAL_MONS;
    CallBattleFactoryFunction();
    for (i = 0; i < PARTY_SIZE; i++)
    {
        EXPECT_LE(gSaveBlock2Ptr->frontier.rentalMons[i].monId, ORCHID_FACTORY_TIER2_LAST);
        for (j = 0; j < i; j++)
            EXPECT_NE(gOrchidFactoryMons[gSaveBlock2Ptr->frontier.rentalMons[i].monId].species,
                      gOrchidFactoryMons[gSaveBlock2Ptr->frontier.rentalMons[j].monId].species);
    }
    gSpecialVar_0x8004 = BATTLE_FACTORY_FUNC_GENERATE_OPPONENT_MONS;
    CallBattleFactoryFunction();
    for (i = 0; i < FRONTIER_PARTY_SIZE; i++)
        EXPECT_LE(gFrontierTempParty[i], ORCHID_FACTORY_TIER1_LAST);
}

TEST("Orchid Factory: a long streak meets tier 3-4 sets")
{
    u32 i;

    SetUpFactory(FRONTIER_LVL_OPEN, 6 * FRONTIER_STAGES_PER_CHALLENGE);
    gSpecialVar_0x8004 = BATTLE_FACTORY_FUNC_GENERATE_RENTAL_MONS;
    CallBattleFactoryFunction();
    for (i = 0; i < PARTY_SIZE; i++)
        EXPECT_GE(gSaveBlock2Ptr->frontier.rentalMons[i].monId, ORCHID_FACTORY_TIER3_FIRST);
    gSpecialVar_0x8004 = BATTLE_FACTORY_FUNC_GENERATE_OPPONENT_MONS;
    CallBattleFactoryFunction();
    for (i = 0; i < FRONTIER_PARTY_SIZE; i++)
        EXPECT_GE(gFrontierTempParty[i], ORCHID_FACTORY_TIER3_FIRST);
}

TEST("Orchid Spire: rest floors every 10th, the Top at 100, and no layout twice in a row")
{
    u32 floor;

    OrchidFacility_StartRun(ORCHID_FACILITY_SPIRE, FRONTIER_LVL_50);
    for (floor = 1; floor <= ORCHID_SPIRE_TOP_FLOOR; floor++)
    {
        u16 map = OrchidSpire_GetFloorMap(floor);
        if (floor == ORCHID_SPIRE_TOP_FLOOR)
            EXPECT_EQ(map, MAP_BATTLE_SPIRE_TOP);
        else if (floor % ORCHID_SPIRE_REST_EVERY == 0)
            EXPECT_EQ(map, MAP_BATTLE_SPIRE_REST);
        else
        {
            EXPECT_NE(map, MAP_BATTLE_SPIRE_REST);
            EXPECT_NE(map, MAP_BATTLE_SPIRE_TOP);
            if (floor > 1)
                EXPECT_NE(map, OrchidSpire_GetFloorMap(floor - 1));
        }
    }
}

TEST("Orchid Spire: a floor's guard is the same every time for the same run")
{
    u32 floor;
    u16 first[10];

    OrchidFacility_StartRun(ORCHID_FACILITY_SPIRE, FRONTIER_LVL_50);
    for (floor = 1; floor <= 10; floor++)
        first[floor - 1] = OrchidSpire_GetFloorTrainer(floor);
    for (floor = 1; floor <= 10; floor++)
    {
        EXPECT_EQ(OrchidSpire_GetFloorTrainer(floor), first[floor - 1]);
        EXPECT_LT(first[floor - 1], FRONTIER_TRAINERS_COUNT);
    }
}

TEST("Orchid Spire: clearing a floor counts it and points the stairs at the next floor")
{
    u16 next;

    OrchidFacility_StartRun(ORCHID_FACILITY_SPIRE, FRONTIER_LVL_50);
    OrchidSpire_ClearFloor();
    EXPECT_EQ(gSaveBlock3Ptr->facilityRun.progress, 1);
    next = OrchidSpire_GetFloorMap(2);
    EXPECT_EQ(gSaveBlock1Ptr->dynamicWarp.mapGroup, MAP_GROUP(next));
    EXPECT_EQ(gSaveBlock1Ptr->dynamicWarp.mapNum, MAP_NUM(next));
}

TEST("Orchid Club: the night warms up, peaks and hits last call, and later nights start hotter")
{
    OrchidFacility_StartRun(ORCHID_FACILITY_CLUB, FRONTIER_LVL_50);
    EXPECT_EQ(OrchidClub_GetTier(1), ORCHID_CLUB_WARM_UP);
    EXPECT_EQ(OrchidClub_GetTier(2), ORCHID_CLUB_WARM_UP);
    EXPECT_EQ(OrchidClub_GetTier(3), ORCHID_CLUB_PEAK);
    EXPECT_EQ(OrchidClub_GetTier(5), ORCHID_CLUB_PEAK);
    EXPECT_EQ(OrchidClub_GetTier(6), ORCHID_CLUB_LAST_CALL);
    EXPECT_EQ(OrchidClub_GetTier(7), ORCHID_CLUB_LAST_CALL);
    EXPECT_EQ(OrchidClub_GetTier(8), ORCHID_CLUB_PEAK);       // night 2 warm-up
    EXPECT_EQ(OrchidClub_GetTier(15), ORCHID_CLUB_LAST_CALL); // night 3 is all last call
    OrchidFacility_StartRun(ORCHID_FACILITY_CLUB, FRONTIER_LVL_OPEN);
    EXPECT_EQ(OrchidClub_GetTier(1), ORCHID_CLUB_PEAK);       // Lv 100 skips the gentle warm-up
}

TEST("Orchid Club: vibes are seeded and never come from a later tier than the battle's")
{
    u32 battle, run;

    for (run = 0; run < 4; run++)
    {
        OrchidFacility_StartRun(ORCHID_FACILITY_CLUB, FRONTIER_LVL_50);
        for (battle = 1; battle <= 21; battle++)
        {
            u32 vibe = OrchidClub_GetVibe(battle);
            EXPECT_LT(vibe, OrchidClub_GetVibeCount());
            EXPECT_LE(OrchidClub_GetVibeTier(vibe), OrchidClub_GetTier(battle));
            EXPECT_EQ(OrchidClub_GetVibe(battle), vibe);
        }
    }
}

TEST("Orchid Club: the Headliner plays battles 21 and 49, frontier trainers the rest")
{
    u32 battle;

    OrchidFacility_StartRun(ORCHID_FACILITY_CLUB, FRONTIER_LVL_50);
    for (battle = 1; battle <= 49; battle++)
    {
        if (battle == ORCHID_CLUB_SILVER_BATTLE || battle == ORCHID_CLUB_GOLD_BATTLE)
            EXPECT_EQ(OrchidClub_GetOpponent(battle), TRAINER_FRONTIER_BRAIN);
        else
            EXPECT_LT(OrchidClub_GetOpponent(battle), FRONTIER_TRAINERS_COUNT);
    }
}

TEST("Orchid Club: opponents bring three Club sets from the battle's tier, no repeats")
{
    u32 battle, i, j;
    static const u16 tiers[][2] = {
        {ORCHID_CLUB_TIER1_FIRST, ORCHID_CLUB_TIER1_LAST},
        {ORCHID_CLUB_TIER2_FIRST, ORCHID_CLUB_TIER2_LAST},
        {ORCHID_CLUB_TIER3_FIRST, ORCHID_CLUB_TIER3_LAST},
    };

    OrchidFacility_StartRun(ORCHID_FACILITY_CLUB, FRONTIER_LVL_50);
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_ARENA);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    gSaveBlock2Ptr->frontier.lvlMode = FRONTIER_LVL_50;
    for (battle = 1; battle <= 14; battle++)
    {
        u32 tier = OrchidClub_GetTier(battle);
        gSaveBlock3Ptr->facilityRun.progress = battle - 1;
        ZeroEnemyPartyMons();
        OrchidClub_FillOpponentParty(FRONTIER_PARTY_SIZE);
        for (i = 0; i < FRONTIER_PARTY_SIZE; i++)
        {
            enum Species species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_SPECIES);
            enum Item item = GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_HELD_ITEM);
            bool32 inTier = FALSE;
            for (j = tiers[tier][0]; j <= tiers[tier][1]; j++)
            {
                if (gOrchidClubMons[j].species == species)
                    inTier = TRUE;
            }
            EXPECT(inTier);
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_LEVEL), 50);
            for (j = 0; j < i; j++)
            {
                EXPECT_NE(GetMonData(&gParties[B_TRAINER_OPPONENT_A][j], MON_DATA_SPECIES), species);
                if (item != ITEM_NONE)
                    EXPECT_NE(GetMonData(&gParties[B_TRAINER_OPPONENT_A][j], MON_DATA_HELD_ITEM), item);
            }
        }
    }
}

TEST("Orchid Club: wins count up, the night ends after seven, and the Headliner gives a symbol")
{
    u32 i;

    OrchidFacility_StartRun(ORCHID_FACILITY_CLUB, FRONTIER_LVL_50);
    FlagClear(FLAG_SYS_CLUB_SILVER);
    for (i = 1; i <= 21; i++)
    {
        OrchidClub_WinBattle();
        EXPECT_EQ(gSaveBlock3Ptr->facilityRun.progress, i);
        if (i == 21)
            EXPECT_EQ(gSpecialVar_Result, ORCHID_CLUB_GIVE_SYMBOL);
        else if (i % 7 == 0)
            EXPECT_EQ(gSpecialVar_Result, ORCHID_CLUB_NIGHT_OVER);
        else
            EXPECT_EQ(gSpecialVar_Result, ORCHID_CLUB_NEXT_BATTLE);
    }
    EXPECT_GE(gSaveBlock2Ptr->frontier.arenaRecordStreaks[FRONTIER_LVL_50], 21);
}
