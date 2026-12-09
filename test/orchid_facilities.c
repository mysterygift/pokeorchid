#include "global.h"
#include "battle_factory.h"
#include "battle_frontier.h"
#include "event_data.h"
#include "frontier_util.h"
#include "load_save.h"
#include "battle.h"
#include "orchid_club.h"
#include "orchid_facilities.h"
#include "orchid_garden.h"
#include "orchid_dungeon.h"
#include "orchid_market.h"
#include "string_util.h"
#include "frontier_util.h"
#include "constants/frontier_util.h"
#include "safari_zone.h"
#include "wild_encounter.h"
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

TEST("Orchid Garden: each bed holds distinct sets from its tiers, the same for the whole set")
{
    u32 slot, other;

    OrchidFacility_StartRun(ORCHID_FACILITY_GARDEN, FRONTIER_LVL_50);
    for (slot = 0; slot < ORCHID_GARDEN_OUTER_SLOTS; slot++)
    {
        u16 set = OrchidGarden_GetBedSet(FALSE, slot);
        EXPECT_GE(set, ORCHID_FACTORY_TIER1_FIRST);
        EXPECT_LE(set, ORCHID_FACTORY_TIER2_LAST);
        EXPECT_EQ(OrchidGarden_GetBedSet(FALSE, slot), set);
        for (other = 0; other < slot; other++)
            EXPECT_NE(OrchidGarden_GetBedSet(FALSE, other), set);
    }
    for (slot = 0; slot < ORCHID_GARDEN_INNER_SLOTS; slot++)
    {
        u16 set = OrchidGarden_GetBedSet(TRUE, slot);
        EXPECT_GE(set, ORCHID_FACTORY_TIER3_FIRST);
        EXPECT_LE(set, ORCHID_FACTORY_TIER4_LAST);
    }
}

TEST("Orchid Garden: wild Pokémon in the catch phase are pool sets at the flat level")
{
    u32 i, j;

    OrchidFacility_StartRun(ORCHID_FACILITY_GARDEN, FRONTIER_LVL_50);
    OrchidGarden_StartCatchPhase();
    EXPECT(OrchidGarden_IsCatchPhase());
    EXPECT_EQ(gNumSafariBalls, ORCHID_GARDEN_SAFARI_BALLS);
    EXPECT_EQ(CalculatePlayerPartyCount(), 0);
    for (i = 0; i < 2; i++)
    {
        bool32 inner = (i == 1);
        gSaveBlock1Ptr->pos.y = inner ? 3 : 15;
        CreateWildMon(SPECIES_ODDISH, 50);
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES);
        bool32 found = FALSE;
        EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 50);
        for (j = 0; j < (inner ? ORCHID_GARDEN_INNER_SLOTS : ORCHID_GARDEN_OUTER_SLOTS); j++)
        {
            const struct TrainerMon *set = &gOrchidFactoryMons[OrchidGarden_GetBedSet(inner, j)];
            if (set->species == species && GetMonData(mon, MON_DATA_MOVE1) == set->moves[0]
             && GetMonData(mon, MON_DATA_HELD_ITEM) == set->heldItem)
                found = TRUE;
        }
        EXPECT(found);
    }
    OrchidGarden_EndRun();
    EXPECT(!GetSafariZoneFlag());
}

TEST("Orchid Garden: catching ends at six Pokémon or no Safari Balls")
{
    u32 i;

    OrchidFacility_StartRun(ORCHID_FACILITY_GARDEN, FRONTIER_LVL_50);
    OrchidGarden_StartCatchPhase();
    EXPECT(!OrchidGarden_IsCatchOver());
    gNumSafariBalls = 0;
    EXPECT(OrchidGarden_IsCatchOver());
    gNumSafariBalls = 3;
    for (i = 0; i < PARTY_SIZE; i++)
        CreateMon(&gParties[B_TRAINER_PLAYER][i], SPECIES_ODDISH, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(OrchidGarden_IsCatchOver());
    OrchidGarden_EndCatchPhase();
    EXPECT_EQ(gSpecialVar_Result, PARTY_SIZE);
    EXPECT(!OrchidGarden_IsCatchPhase());
    OrchidGarden_EndRun();
}

TEST("Orchid Garden: elites bring tier 3-4 sets, the Head Gardener closes sets 3 and 7")
{
    u32 battle, i, j;

    OrchidFacility_StartRun(ORCHID_FACILITY_GARDEN, FRONTIER_LVL_50);
    for (battle = 1; battle <= 49; battle++)
    {
        if (battle == ORCHID_GARDEN_SILVER_BATTLE || battle == ORCHID_GARDEN_GOLD_BATTLE)
            EXPECT_EQ(OrchidGarden_GetOpponent(battle), TRAINER_FRONTIER_BRAIN);
        else
            EXPECT_LT(OrchidGarden_GetOpponent(battle), FRONTIER_TRAINERS_COUNT);
    }
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_PIKE);
    gSaveBlock2Ptr->frontier.lvlMode = FRONTIER_LVL_50;
    ZeroEnemyPartyMons();
    OrchidGarden_FillOpponentParty(FRONTIER_PARTY_SIZE);
    for (i = 0; i < FRONTIER_PARTY_SIZE; i++)
    {
        enum Species species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_SPECIES);
        bool32 inTier = FALSE;
        for (j = ORCHID_FACTORY_TIER3_FIRST; j <= ORCHID_FACTORY_TIER4_LAST; j++)
        {
            if (gOrchidFactoryMons[j].species == species)
                inTier = TRUE;
        }
        EXPECT(inTier);
        for (j = 0; j < i; j++)
            EXPECT_NE(GetMonData(&gParties[B_TRAINER_OPPONENT_A][j], MON_DATA_SPECIES), species);
    }
}

TEST("Orchid Garden: a set is seven wins and the record counts sets")
{
    u32 i;

    OrchidFacility_StartRun(ORCHID_FACILITY_GARDEN, FRONTIER_LVL_50);
    FlagClear(FLAG_SYS_GARDEN_SILVER);
    gSaveBlock2Ptr->frontier.pikeRecordStreaks[FRONTIER_LVL_50] = 0;
    for (i = 1; i <= 21; i++)
    {
        OrchidGarden_WinBattle();
        if (i == 21)
            EXPECT_EQ(gSpecialVar_Result, ORCHID_GARDEN_GIVE_SYMBOL);
        else if (i % 7 == 0)
            EXPECT_EQ(gSpecialVar_Result, ORCHID_GARDEN_SET_OVER);
        else
            EXPECT_EQ(gSpecialVar_Result, ORCHID_GARDEN_NEXT_BATTLE);
    }
    EXPECT_EQ(gSaveBlock2Ptr->frontier.pikeRecordStreaks[FRONTIER_LVL_50], 3);
}

TEST("Orchid Dungeon: 30 floors, the Pyramid's tables cycle through 7, the top is floor 30")
{
    u32 floor;

    OrchidFacility_StartRun(ORCHID_FACILITY_DUNGEON, FRONTIER_LVL_50);
    OrchidDungeon_StartRun();
    EXPECT_EQ(OrchidDungeon_GetFloor(), 1);
    for (floor = 2; floor <= ORCHID_DUNGEON_FLOORS; floor++)
    {
        OrchidDungeon_NextFloor();
        EXPECT_EQ(OrchidDungeon_GetFloor(), floor);
        EXPECT_EQ(gSaveBlock2Ptr->frontier.curChallengeBattleNum, (floor - 1) % 7);
        EXPECT_EQ(gSpecialVar_Result, floor == ORCHID_DUNGEON_FLOORS);
    }
    EXPECT(OrchidDungeon_IsMinibossFloor(7));
    EXPECT(OrchidDungeon_IsMinibossFloor(28));
    EXPECT(!OrchidDungeon_IsMinibossFloor(30));
    OrchidDungeon_EndRun();
    EXPECT(!OrchidDungeon_IsActive());
}

TEST("Orchid Dungeon: nurses are rare, never back to back, never on or just before a guardian floor")
{
    u32 run, floor, total = 0;

    for (run = 0; run < 20; run++)
    {
        OrchidDungeon_StartRun();
        for (floor = 1; floor <= ORCHID_DUNGEON_FLOORS; floor++)
        {
            if (!OrchidDungeon_IsNurseFloor(floor))
                continue;
            total++;
            EXPECT_GT(floor, 1);
            EXPECT_LT(floor, ORCHID_DUNGEON_FLOORS);
            EXPECT(!OrchidDungeon_IsMinibossFloor(floor));
            EXPECT(!OrchidDungeon_IsMinibossFloor(floor + 1));
            EXPECT(!OrchidDungeon_IsNurseFloor(floor - 1));
            EXPECT(!OrchidDungeon_IsShopFloor(floor));
        }
    }
    EXPECT_GT(total, 20 * 1);
    EXPECT_LT(total, 20 * 7);
}

TEST("Orchid Dungeon: relic choices are distinct, seeded, and skip relics you own")
{
    u8 a[ORCHID_DUNGEON_RELIC_CHOICES], b[ORCHID_DUNGEON_RELIC_CHOICES];
    u32 i, n;

    OrchidDungeon_StartRun();
    n = OrchidDungeon_GetRelicChoices(3, a);
    EXPECT_EQ(n, 3);
    EXPECT_NE(a[0], a[1]);
    EXPECT_NE(a[1], a[2]);
    EXPECT_NE(a[0], a[2]);
    OrchidDungeon_GetRelicChoices(3, b);
    for (i = 0; i < n; i++)
        EXPECT_EQ(a[i], b[i]);
    gSpecialVar_Result = a[0];
    OrchidDungeon_TakeRelic();
    EXPECT(OrchidDungeon_HasRelic(a[0]));
    n = OrchidDungeon_GetRelicChoices(3, b);
    for (i = 0; i < n; i++)
        EXPECT_NE(b[i], a[0]);
    for (i = 0; i < RELIC_COUNT - 2; i++)
    {
        gSpecialVar_Result = i;
        OrchidDungeon_TakeRelic();
    }
    EXPECT_EQ(OrchidDungeon_GetRelicChoices(5, b), 2);
}

TEST("Orchid Dungeon: deeper floors have more and nastier curses; the Clover halves them")
{
    u32 floor, id, cursed[3] = {0};

    OrchidDungeon_StartRun();
    EXPECT_EQ(OrchidDungeon_GetCursePercent(5), 10);
    EXPECT_EQ(OrchidDungeon_GetCursePercent(25), 25);
    for (floor = 1; floor <= 29; floor++)
    {
        for (id = 1; id <= 40; id++)
        {
            s32 curse = OrchidDungeon_GetCurse(floor, id);
            if (curse < 0)
                continue;
            cursed[(floor - 1) / 10]++;
            if (floor <= 10)
                EXPECT_LT(curse, CURSE_BURN);
            else if (floor <= 20)
                EXPECT_LT(curse, CURSE_SLEEP);
        }
    }
    EXPECT_LT(cursed[0], cursed[2]);
    gSpecialVar_Result = RELIC_CLOVER;
    OrchidDungeon_TakeRelic();
    EXPECT_EQ(OrchidDungeon_GetCursePercent(25), 12);
}

TEST("Orchid Dungeon: curses hit the lead; the Purity Amulet stops status curses")
{
    struct Pokemon *lead = &gParties[B_TRAINER_PLAYER][0];
    u32 zero = 0, hp;

    OrchidDungeon_StartRun();
    ZeroPlayerPartyMons();
    CreateMon(lead, SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    hp = GetMonData(lead, MON_DATA_MAX_HP);
    SetMonData(lead, MON_DATA_HP, &hp);
    EXPECT(OrchidDungeon_ApplyCurse(CURSE_POISON, 1, 1));
    EXPECT_EQ(GetMonData(lead, MON_DATA_STATUS), STATUS1_POISON);
    SetMonData(lead, MON_DATA_STATUS, &zero);
    hp = GetMonData(lead, MON_DATA_MAX_HP);
    OrchidDungeon_ApplyCurse(CURSE_HP_DOWN, 1, 1);
    EXPECT_EQ(GetMonData(lead, MON_DATA_HP), hp - hp / 4);
    hp = 1;
    SetMonData(lead, MON_DATA_HP, &hp);
    OrchidDungeon_ApplyCurse(CURSE_HP_DOWN, 1, 1);
    EXPECT_EQ(GetMonData(lead, MON_DATA_HP), 1);
    OrchidDungeon_ApplyCurse(CURSE_PP_DRAIN, 1, 1);
    EXPECT(GetMonData(lead, MON_DATA_PP1) == 0 || GetMonData(lead, MON_DATA_PP2) == 0
        || GetMonData(lead, MON_DATA_PP3) == 0 || GetMonData(lead, MON_DATA_PP4) == 0);
    gSpecialVar_Result = RELIC_AMULET;
    OrchidDungeon_TakeRelic();
    EXPECT(!OrchidDungeon_ApplyCurse(CURSE_BURN, 1, 1));
    EXPECT_EQ(GetMonData(lead, MON_DATA_STATUS), 0);
}

TEST("Orchid Dungeon: relics and a stat curse are queued for the next battle, the curse only once")
{
    OrchidDungeon_StartRun();
    gSpecialVar_Result = RELIC_SWIFT;
    OrchidDungeon_TakeRelic();
    gSpecialVar_Result = RELIC_POWER;
    OrchidDungeon_TakeRelic();
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    OrchidDungeon_ApplyCurse(CURSE_STAT_DROP, 1, 1);
    OrchidDungeon_QueueBattleBoosts();
    EXPECT_EQ(gQueuedStatBoosts[B_POSITION_PLAYER_LEFT].statChanges[STAT_SPEED] + gQueuedStatBoosts[B_POSITION_PLAYER_LEFT].statChanges[STAT_ATK]
            + gQueuedStatBoosts[B_POSITION_PLAYER_LEFT].statChanges[STAT_DEF] + gQueuedStatBoosts[B_POSITION_PLAYER_LEFT].statChanges[STAT_SPATK]
            + gQueuedStatBoosts[B_POSITION_PLAYER_LEFT].statChanges[STAT_SPDEF], 1);
    OrchidDungeon_QueueBattleBoosts();
    EXPECT_EQ(gQueuedStatBoosts[B_POSITION_PLAYER_LEFT].statChanges[STAT_SPEED], 1);
    EXPECT_EQ(gQueuedStatBoosts[B_POSITION_PLAYER_LEFT].statChanges[STAT_ATK], 1);
    memset(gQueuedStatBoosts, 0, sizeof(gQueuedStatBoosts));
}

TEST("Orchid Dungeon: trainers pay coins and the Kecleon shop spends them")
{
    u32 slot;

    OrchidDungeon_StartRun();
    EXPECT_EQ(OrchidDungeon_GetCoins(), 0);
    gSpecialVar_Result = 0;
    OrchidDungeon_BuyShopOffer();
    EXPECT_EQ(gSpecialVar_Result, ORCHID_DUNGEON_NO_COINS);
    for (slot = 0; slot < 10; slot++)
        OrchidDungeon_AfterTrainerBattle();
    EXPECT_EQ(OrchidDungeon_GetCoins(), 10 * OrchidDungeon_GetCoinsPerTrainer(1));
    gSpecialVar_Result = 0;
    OrchidDungeon_BuyShopOffer();
    EXPECT_EQ(gSpecialVar_Result, ORCHID_DUNGEON_BOUGHT);
    EXPECT_EQ(OrchidDungeon_GetCoins(), 20 - OrchidDungeon_GetShopPrice(1, 0));
    EXPECT(CheckBagHasItem(OrchidDungeon_GetShopItem(1, 0), 1));
    gSpecialVar_Result = 0;
    OrchidDungeon_BuyShopOffer();
    EXPECT_EQ(gSpecialVar_Result, ORCHID_DUNGEON_SOLD_OUT);
    gSpecialVar_Result = RELIC_PURSE;
    OrchidDungeon_TakeRelic();
    EXPECT_EQ(OrchidDungeon_GetCoinsPerTrainer(1), 4);
}

TEST("Orchid Dungeon: guardians are boosted tier 3-4 sets and the Dungeon Master always waits up top")
{
    u32 floor;

    OrchidDungeon_StartRun();
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_PYRAMID);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    for (floor = 7; floor <= 28; floor += 7)
    {
        u32 set = OrchidDungeon_GetMinibossSet(floor);
        EXPECT_GE(set, ORCHID_FACTORY_TIER3_FIRST);
        EXPECT_LE(set, ORCHID_FACTORY_TIER4_LAST);
    }
    gSaveBlock3Ptr->facilityRun.data[0] = 28;
    OrchidDungeon_SetupMiniboss();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES), gOrchidFactoryMons[OrchidDungeon_GetMinibossSet(28)].species);
    EXPECT_EQ(gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].statChanges[STAT_SPEED], 1);
    memset(gQueuedStatBoosts, 0, sizeof(gQueuedStatBoosts));
    FlagClear(FLAG_SYS_DUNGEON_SILVER);
    FlagClear(FLAG_SYS_DUNGEON_GOLD);
    EXPECT_EQ(GetFrontierBrainStatus(), FRONTIER_BRAIN_SILVER);
    FlagSet(FLAG_SYS_DUNGEON_SILVER);
    EXPECT_EQ(GetFrontierBrainStatus(), FRONTIER_BRAIN_GOLD);
    FlagSet(FLAG_SYS_DUNGEON_GOLD);
    EXPECT_EQ(GetFrontierBrainStatus(), FRONTIER_BRAIN_STREAK_LONG);
    OrchidDungeon_EndRun();
}

static void StartMarketTest(void)
{
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_WYNAUT, 50, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    gSaveBlock2Ptr->frontier.lvlMode = FRONTIER_LVL_50;
    OrchidMarket_StartRun();
}

TEST("Orchid Market: the order asks for today's base and a main the market sells")
{
    u32 set, stall;

    StartMarketTest();
    for (set = 0; set < 7; set++)
    {
        struct OrchidMarketOrder order;
        bool32 sold = FALSE;
        OrchidMarket_GetOrder(set, &order);
        EXPECT_EQ(order.base, OrchidMarket_GetStallOffer(set, STALL_NOODLES));
        EXPECT_EQ(OrchidMarket_GetCategory(order.main), ING_CAT_MAIN);
        for (stall = 0; stall < ORCHID_MARKET_STALLS; stall++)
            sold |= (OrchidMarket_GetStallOffer(set, stall) == order.main);
        EXPECT(sold);
        EXPECT_LT(order.flavor, MKT_FLAVOR_COUNT);
        EXPECT_LE(order.heatMin, order.heatMax);
    }
    OrchidMarket_EndRun();
}

TEST("Orchid Market: stalls close once beaten, two sell out at rush hour, all close after six")
{
    u32 stall, open = 0, soldOut = 0;

    StartMarketTest();
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_PALACE);
    for (stall = 0; stall < ORCHID_MARKET_STALLS; stall++)
        EXPECT_EQ(OrchidMarket_GetStallStatus(stall), STALL_OPEN);
    // Win three stalls that aren't rush-hour sell-outs
    for (stall = 0; stall < ORCHID_MARKET_STALLS && gSaveBlock3Ptr->facilityRun.data[0] < ORCHID_MARKET_RUSH_HOUR; stall++)
    {
        gSpecialVar_0x8004 = stall;
        OrchidMarket_PrepareStallBattle();
        OrchidMarket_WinBattle();
        EXPECT_EQ(OrchidMarket_GetStallStatus(stall), STALL_VISITED);
    }
    for (stall = 0; stall < ORCHID_MARKET_STALLS; stall++)
    {
        u32 status = OrchidMarket_GetStallStatus(stall);
        open += (status == STALL_OPEN);
        soldOut += (status == STALL_SOLD_OUT);
    }
    EXPECT_LE(soldOut, 2);
    EXPECT_GE(open, ORCHID_MARKET_STALL_BATTLES - ORCHID_MARKET_RUSH_HOUR);
    for (stall = 0; stall < ORCHID_MARKET_STALLS && gSaveBlock3Ptr->facilityRun.data[0] < ORCHID_MARKET_STALL_BATTLES; stall++)
    {
        if (OrchidMarket_GetStallStatus(stall) != STALL_OPEN)
            continue;
        gSpecialVar_0x8004 = stall;
        OrchidMarket_PrepareStallBattle();
        OrchidMarket_WinBattle();
    }
    EXPECT_EQ(gSpecialVar_Result, ORCHID_MARKET_GO_COOK);
    for (stall = 0; stall < ORCHID_MARKET_STALLS; stall++)
        EXPECT_NE(OrchidMarket_GetStallStatus(stall), STALL_OPEN);
    OrchidMarket_EndRun();
}

TEST("Orchid Market: a seventh ingredient waits for room in the basket")
{
    u32 i;

    StartMarketTest();
    for (i = 0; i < ORCHID_MARKET_BASKET_SIZE; i++)
        EXPECT(OrchidMarket_AddToBasket(ING_CHERI, 1, FALSE));
    EXPECT(!OrchidMarket_AddToBasket(ING_CRAB, 3, TRUE));
    gSpecialVar_Result = 2;
    OrchidMarket_SwapPending();
    EXPECT_EQ(OrchidMarket_GetBasketItem(2), ING_CRAB);
    EXPECT_EQ(OrchidMarket_GetBasketStars(2), 3);
    EXPECT(OrchidMarket_IsBasketFresh(2));
    OrchidMarket_EndRun();
}

TEST("Orchid Market: the pot is graded on the order, flavour, heat, quality and combos")
{
    struct OrchidMarketOrder order;
    u32 good, bad, f, spice = ING_NONE, i;
    static const u8 spices[] = {ING_CHESTO, ING_PECHA, ING_RAWST, ING_ASPEAR};

    StartMarketTest();
    OrchidMarket_GetOrder(0, &order);
    // No main: the order fails whatever else is in the pot
    OrchidMarket_AddToBasket(order.base, 3, TRUE);
    EXPECT_EQ(OrchidMarket_ScorePot(1 << 0, NULL), GRADE_FAILED);
    OrchidMarket_AddToBasket(order.main, 3, TRUE);
    for (i = 0; i < ARRAY_COUNT(spices); i++)
    {
        for (f = 0; f < MKT_FLAVOR_COUNT; f++)
        {
            if (f == order.flavor && OrchidMarket_GetFlavorValue(spices[i], f) >= 3)
                spice = spices[i];
        }
    }
    if (order.flavor == MKT_FLAVOR_SPICY)
        spice = ING_CHILLI;
    OrchidMarket_AddToBasket(spice, 3, TRUE);
    OrchidMarket_ScorePot(0x7, &good);
    OrchidMarket_ScorePot(0x3, &bad);
    EXPECT_GE(OrchidMarket_ScorePot(0x7, NULL), GRADE_B);
    EXPECT_GT(good, bad);
    OrchidMarket_EndRun();
}

TEST("Orchid Market: a snack queues a stat boost for the next battle and leaves the basket")
{
    StartMarketTest();
    OrchidMarket_AddToBasket(ING_CHILLI, 3, FALSE);
    gSpecialVar_Result = 0;
    OrchidMarket_Snack();
    EXPECT_EQ(OrchidMarket_GetBasketItem(0), ING_NONE);
    gSpecialVar_0x8004 = STALL_TEA;
    OrchidMarket_PrepareStallBattle();
    EXPECT_EQ(gQueuedStatBoosts[B_POSITION_PLAYER_LEFT].statChanges[STAT_ATK], 2);
    EXPECT_EQ(gQueuedStatBoosts[B_POSITION_PLAYER_RIGHT].statChanges[STAT_ATK], 2);
    memset(gQueuedStatBoosts, 0, sizeof(gQueuedStatBoosts));
    OrchidMarket_EndRun();
}

TEST("Orchid Market: stall-holders bring their stall's types, the Head Chef dines on 21 and 49")
{
    u32 i, matches = 0;

    StartMarketTest();
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_PALACE);
    EXPECT_EQ(OrchidMarket_GetOpponent(21), TRAINER_FRONTIER_BRAIN);
    EXPECT_EQ(OrchidMarket_GetOpponent(49), TRAINER_FRONTIER_BRAIN);
    EXPECT_LT(OrchidMarket_GetOpponent(7), FRONTIER_TRAINERS_COUNT);
    gSpecialVar_0x8004 = STALL_FISHMONGER;
    OrchidMarket_PrepareStallBattle();
    ZeroEnemyPartyMons();
    OrchidMarket_FillOpponentParty(FRONTIER_DOUBLES_PARTY_SIZE);
    for (i = 0; i < FRONTIER_DOUBLES_PARTY_SIZE; i++)
    {
        enum Species species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_SPECIES);
        EXPECT_NE(species, SPECIES_NONE);
        matches += (GetSpeciesType(species, 0) == TYPE_WATER || GetSpeciesType(species, 1) == TYPE_WATER);
    }
    EXPECT_GE(matches, 2);
    OrchidMarket_EndRun();
}

TEST("Orchid Market: serving the dish ends the set; the Head Chef gives the symbol")
{
    u32 i;

    StartMarketTest();
    gSaveBlock3Ptr->facilityRun.progress = 20;
    OrchidMarket_AddToBasket(ING_RICE, 1, FALSE);
    OrchidMarket_AddToBasket(ING_CHICKEN, 1, FALSE);
    for (i = 0; i < 2; i++)
    {
        gSpecialVar_Result = i;
        OrchidMarket_PotToggle();
    }
    OrchidMarket_Cook();
    EXPECT_GE(gSpecialVar_Result, GRADE_C);
    EXPECT_EQ(OrchidMarket_GetBasketItem(0), ING_NONE);
    OrchidMarket_PrepareServing();
    EXPECT(gSpecialVar_Result);
    OrchidMarket_WinBattle();
    EXPECT_EQ(gSpecialVar_Result, ORCHID_MARKET_GIVE_SYMBOL);
    EXPECT_EQ(OrchidMarket_GetSet(), 3);
    memset(gQueuedStatBoosts, 0, sizeof(gQueuedStatBoosts));
    OrchidMarket_EndRun();
}

TEST("Orchid facilities: symbols are named as silver and gold Pokétopia Pass stamps")
{
    VarSet(VAR_FRONTIER_FACILITY, ORCHID_FACILITY_GARDEN);
    FlagClear(FLAG_SYS_GARDEN_SILVER);
    FlagClear(FLAG_SYS_GARDEN_GOLD);
    OrchidFacility_BufferStamp();
    EXPECT_EQ(StringCompare(gStringVar1, COMPOUND_STRING("silver Bloom Stamp")), 0);
    FlagSet(FLAG_SYS_GARDEN_SILVER);
    OrchidFacility_BufferStamp();
    EXPECT_EQ(StringCompare(gStringVar1, COMPOUND_STRING("gold Bloom Stamp")), 0);
    VarSet(VAR_FRONTIER_FACILITY, ORCHID_FACILITY_MARKET);
    FlagClear(FLAG_SYS_MARKET_SILVER);
    FlagClear(FLAG_SYS_MARKET_GOLD);
    OrchidFacility_BufferStamp();
    EXPECT_EQ(StringCompare(gStringVar1, COMPOUND_STRING("silver Spice Stamp")), 0);
}
