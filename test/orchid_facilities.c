#include "global.h"
#include "frontier_util.h"
#include "load_save.h"
#include "orchid_facilities.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/battle_frontier.h"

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

