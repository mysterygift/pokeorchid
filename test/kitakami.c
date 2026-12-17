#include "global.h"
#include "allotment.h"
#include "clock.h"
#include "event_data.h"
#include "fake_rtc.h"
#include "item.h"
#include "kitakami.h"
#include "load_save.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "ranch.h"
#include "roamer.h"
#include "rtc.h"
#include "wild_encounter.h"
#include "test/test.h"
#include "constants/allotment.h"
#include "constants/items.h"
#include "constants/kitakami.h"
#include "constants/moves.h"
#include "constants/ranch.h"
#include "constants/siirtc.h"
#include "constants/species.h"
#include "constants/vars.h"

#define CARMINE (&gSaveBlock3Ptr->kitakami)

// With a barn, and as many terraces as it says
static struct Allotment *StartTerraces(u32 terraces)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    Allotment_DebugReset();
    Ranch_DebugReset();
    memset(CARMINE, 0, sizeof(*CARMINE));
    ClearBag();
    farm->state = ALLOTMENT_STATE_STARTED;
    farm->terraces = terraces;
    Allotment_Build(ALLOTMENT_UPGRADE_BARN);
    DoTimeBasedEvents();
    return farm;
}

static void CutFirstPaddy(void)
{
    gSaveBlock3Ptr->allotment.goods[ALLOTMENT_GOOD_RICE] = 0;
    EXPECT(Allotment_PlantPaddy(0));
    Allotment_DebugRice();
    EXPECT(Allotment_CutPaddy(0) != 0);
}

static void GoToWeekday(u32 weekday, u32 hour)
{
    do
    {
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
        RtcCalcLocalTime();
    } while (GetDayOfWeek() != weekday);
    FakeRtc_ForwardTimeTo(hour, 0, 0);
    DoTimeBasedEvents();
    RtcCalcLocalTime();
}

// Every place in the pocket has something else in it
static void FillBag(void)
{
    u32 item;

    for (item = 1; item < ITEMS_COUNT && CheckBagHasSpace(ITEM_HEALTH_MOCHI, 1); item++)
    {
        if (GetItemPocket(item) == GetItemPocket(ITEM_HEALTH_MOCHI) && (item < ITEM_HEALTH_MOCHI || item > ITEM_FRESH_START_MOCHI))
            AddBagItem(item, 1);
    }
    EXPECT(!CheckBagHasSpace(ITEM_HEALTH_MOCHI, 1));
}

TEST("Kitakami: it's 88 bytes, after the ranch, with nothing behind it")
{
    EXPECT_EQ(sizeof(struct Roamer), 28);
    EXPECT_EQ(sizeof(struct Kitakami), 88);
    EXPECT_EQ(offsetof(struct SaveBlock3, kitakami), offsetof(struct SaveBlock3, ranch) + sizeof(struct Ranch));
    EXPECT_EQ(sizeof(struct SaveBlock3), offsetof(struct SaveBlock3, kitakami) + sizeof(struct Kitakami));
}

TEST("Kitakami: the first strip that's cut brings Carmine, and no strip after that undoes anything")
{
    StartTerraces(1);
    Kitakami_PlaceOnTerraces();
    EXPECT(FlagGet(FLAG_TEMP_PINESTAMP_HIDE_CARMINE));
    EXPECT_EQ(VarGet(VAR_TEMP_1), 0);
    CutFirstPaddy();
    EXPECT_EQ(CARMINE->story, KITAKAMI_STORY_RICE_CUT);
    Kitakami_PlaceOnTerraces();
    EXPECT(!FlagGet(FLAG_TEMP_PINESTAMP_HIDE_CARMINE));
    EXPECT_EQ(VarGet(VAR_TEMP_1), 1);
    Kitakami_Meet();
    CutFirstPaddy();
    EXPECT_EQ(CARMINE->story, KITAKAMI_STORY_MET);
    CARMINE->story = KITAKAMI_STORY_CAUGHT;
    CutFirstPaddy();
    EXPECT_EQ(CARMINE->story, KITAKAMI_STORY_CAUGHT);
}

TEST("Kitakami: the stall's open on market days from 6 to 20, and Carmine's always in exactly one place")
{
    u32 weekday, hour, open;

    StartTerraces(1);
    GoToWeekday(WEEKDAY_WED, 12);
    EXPECT(!Kitakami_IsStallOpen()); // they haven't met
    CARMINE->story = KITAKAMI_STORY_MET;
    for (weekday = 0; weekday < WEEKDAY_COUNT; weekday++)
    {
        for (hour = 1; hour < 24; hour++)
        {
            if (hour != 1 && hour != 5 && hour != 6 && hour != 19 && hour != 20 && hour != 23)
                continue;
            GoToWeekday(weekday, hour);
            open = (weekday == WEEKDAY_WED || weekday == WEEKDAY_SAT) && hour >= 6 && hour < 20;
            EXPECT_EQ(Kitakami_IsStallOpen(), open);
            Kitakami_PlaceInTown();
            EXPECT_EQ(FlagGet(FLAG_TEMP_PINESTAMP_HIDE_CARMINE), !open);
            Kitakami_PlaceOnTerraces();
            EXPECT_EQ(FlagGet(FLAG_TEMP_PINESTAMP_HIDE_CARMINE), open);
        }
    }
}

TEST("Kitakami: meeting Carmine on a market day opens the stall at the next one, not that one")
{
    StartTerraces(1);
    GoToWeekday(WEEKDAY_WED, 10);
    CutFirstPaddy();
    Kitakami_Meet();
    EXPECT(!Kitakami_IsStallOpen());
    GoToWeekday(WEEKDAY_SAT, 10);
    EXPECT(Kitakami_IsStallOpen());
}

TEST("Kitakami: every terrace is three more mochi a market, at four rice each")
{
    u32 terraces = 0;
    struct Allotment *farm;

    PARAMETRIZE { terraces = 0; }
    PARAMETRIZE { terraces = 1; }
    PARAMETRIZE { terraces = 2; }
    PARAMETRIZE { terraces = 4; }
    farm = StartTerraces(terraces);
    farm->goods[ALLOTMENT_GOOD_RICE] = 99;
    EXPECT_EQ(Kitakami_CountCanMake(), terraces * 3);
    EXPECT(!Kitakami_MakeMochi(ITEM_SWIFT_MOCHI, terraces * 3 + 1));
    EXPECT(!Kitakami_MakeMochi(ITEM_SWIFT_MOCHI, 0));
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE], 99);
    if (terraces == 0)
        return;
    EXPECT(Kitakami_MakeMochi(ITEM_SWIFT_MOCHI, 1));
    EXPECT(Kitakami_MakeMochi(ITEM_HEALTH_MOCHI, terraces * 3 - 1));
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE], 99 - terraces * 12);
    EXPECT_EQ(Kitakami_CountLeft(), 0);
    Kitakami_CheckMochi();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_MOCHI_GONE);
    Kitakami_GetTip();
    EXPECT_EQ(gSpecialVar_Result, terraces == 4 ? KITAKAMI_TIP_NONE : KITAKAMI_TIP_TERRACES);
}

TEST("Kitakami: the rice in the store is the other limit, and a small store gets told about barns")
{
    struct Allotment *farm = StartTerraces(4);

    farm->goods[ALLOTMENT_GOOD_RICE] = 3;
    Kitakami_CheckMochi();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_MOCHI_NO_RICE);
    EXPECT(!Kitakami_MakeMochi(ITEM_MUSCLE_MOCHI, 1));
    Kitakami_GetTip();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_TIP_NONE);

    farm->upgrades = 0;
    farm->goods[ALLOTMENT_GOOD_RICE] = Allotment_GetStoreLimit();
    EXPECT_EQ(Kitakami_CountCanMake(), 7);
    EXPECT(Kitakami_MakeMochi(ITEM_MUSCLE_MOCHI, 7));
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE], 2);
    Kitakami_CheckMochi();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_MOCHI_NO_RICE);
    Kitakami_GetTip();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_TIP_BARN);
    farm->terraces = 2; // 24 rice fits without one
    CARMINE->mochiMade = 5;
    Kitakami_GetTip();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_TIP_NONE);
}

TEST("Kitakami: there's a whole new batch at each market, and what wasn't made isn't owed")
{
    struct Allotment *farm = StartTerraces(1);

    CARMINE->story = KITAKAMI_STORY_MET;
    GoToWeekday(WEEKDAY_WED, 10);
    farm->goods[ALLOTMENT_GOOD_RICE] = 99;
    EXPECT(Kitakami_MakeMochi(ITEM_RESIST_MOCHI, 3));
    EXPECT(!Kitakami_MakeMochi(ITEM_RESIST_MOCHI, 1));
    FakeRtc_ForwardTimeTo(18, 0, 0);
    DoTimeBasedEvents();
    EXPECT(!Kitakami_MakeMochi(ITEM_RESIST_MOCHI, 1)); // the same market
    GoToWeekday(WEEKDAY_SAT, 10);
    EXPECT_EQ(Kitakami_CountLeft(), 3);
    EXPECT(Kitakami_MakeMochi(ITEM_RESIST_MOCHI, 1));
    GoToWeekday(WEEKDAY_WED, 10);
    EXPECT_EQ(Kitakami_CountLeft(), 3);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE], 99 - 16);
}

TEST("Kitakami: a full Bag keeps the rice, the batch and the free mochi")
{
    struct Allotment *farm = StartTerraces(1);

    farm->goods[ALLOTMENT_GOOD_RICE] = 12;
    FillBag();
    gSpecialVar_0x8005 = ITEM_HEALTH_MOCHI;
    gSpecialVar_0x8006 = 1;
    Kitakami_SwapRice();
    EXPECT(!gSpecialVar_Result);
    Kitakami_TakeFreeMochi();
    EXPECT(!gSpecialVar_Result);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE], 12);
    EXPECT_EQ(Kitakami_CountLeft(), 3);
    Kitakami_CheckFreeMochi();
    EXPECT(gSpecialVar_Result);
    ClearBag();
    Kitakami_TakeFreeMochi();
    EXPECT(gSpecialVar_Result);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE], 12);
    Kitakami_CheckFreeMochi();
    EXPECT(!gSpecialVar_Result);
    Kitakami_TakeFreeMochi(); // just the one
    EXPECT(!gSpecialVar_Result);
}

TEST("Kitakami: one tale a market, in order and round again, and none with the free mochi")
{
    u32 i;

    StartTerraces(1);
    EXPECT(Kitakami_GiveFreeMochi(ITEM_GENIUS_MOCHI));
    EXPECT_EQ(Kitakami_NextTale(), KITAKAMI_TALE_NONE);
    for (i = 0; i < KITAKAMI_TALE_COUNT * 2 + 1; i++)
    {
        Allotment_NewDay(1);
        EXPECT_EQ(Kitakami_NextTale(), i % KITAKAMI_TALE_COUNT);
        EXPECT_EQ(Kitakami_NextTale(), KITAKAMI_TALE_NONE);
    }
}

TEST("Kitakami: each mochi trains the stat it says, and a Fresh-Start Mochi clears the lot")
{
    static const u8 sStats[] = {MON_DATA_HP_EV, MON_DATA_ATK_EV, MON_DATA_DEF_EV, MON_DATA_SPATK_EV, MON_DATA_SPDEF_EV, MON_DATA_SPEED_EV};
    struct Pokemon mon;
    u32 i, j;

    CreateRandomMonWithIVs(&mon, SPECIES_WOBBUFFET, 50, USE_RANDOM_IVS);
    for (i = 0; i < KITAKAMI_MOCHI_COUNT; i++)
    {
        EXPECT(!PokemonUseItemEffects(&mon, Kitakami_GetMochi(i), 0, 0, FALSE));
        for (j = 0; j < KITAKAMI_MOCHI_COUNT; j++)
            EXPECT_EQ(GetMonData(&mon, sStats[j]), j <= i ? 10 : 0);
    }
    EXPECT_EQ(GetItemPrice(ITEM_FRESH_START_MOCHI), 300);
}

// ---------------------------------------------------------------- the three on the run

static void StartHunt(void)
{
    StartTerraces(4);
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    Kitakami_StartHunt();
}

static void CatchRoamer(u32 i)
{
    struct Pokemon mon;

    CreateRoamerMonInstance(KITAKAMI_ROAMER(i));
    mon = gParties[B_TRAINER_OPPONENT_A][0];
    gEncounteredRoamerIndex = KITAKAMI_ROAMER(i);
    UpdateRoamerHPStatus(&mon);
    SetRoamerInactive(KITAKAMI_ROAMER(i));
    GiveCapturedMonToPlayer(&mon);
}

TEST("Kitakami: the hunt puts all three on Tosa's routes, and leaves the game's own roamer alone")
{
    u32 i;
    u8 group, num;
    struct Roamer before = gSaveBlock1Ptr->roamer[0];

    StartHunt();
    EXPECT_EQ(memcmp(&before, &gSaveBlock1Ptr->roamer[0], sizeof(before)), 0);
    EXPECT_EQ(GetRoamer(0), &gSaveBlock1Ptr->roamer[0]);
    for (i = 0; i < KITAKAMI_ROAMER_COUNT; i++)
    {
        EXPECT_EQ(GetRoamer(KITAKAMI_ROAMER(i)), &CARMINE->roamers[i]);
        EXPECT(CARMINE->roamers[i].active);
        EXPECT_EQ(CARMINE->roamers[i].species, Kitakami_GetRoamerSpecies(i));
        EXPECT_EQ(CARMINE->roamers[i].level, 60);
        GetRoamerLocation(KITAKAMI_ROAMER(i), &group, &num);
        EXPECT_EQ(group, MAP_GROUP(MAP_ROUTE302));
        EXPECT(GetSetPokedexFlag(SpeciesToNationalPokedexNum(Kitakami_GetRoamerSpecies(i)), FLAG_GET_SEEN));
        EXPECT(!GetSetPokedexFlag(SpeciesToNationalPokedexNum(Kitakami_GetRoamerSpecies(i)), FLAG_GET_CAUGHT));
    }
    EXPECT(GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_PECHARUNT), FLAG_GET_SEEN));
    EXPECT(IsNationalPokedexEnabled());
}

// If one ever got stuck, this would time out. Every map has to have wild Pokémon in grass, or it couldn't be met there
TEST("Kitakami: they never get stuck, and go everywhere with grass and nowhere else")
{
    u32 i, j, seen = 0, visits[128] = {0};
    u8 group, num;

    StartHunt();
    for (i = 0; i < 60000; i++)
    {
        GetRoamerLocation(KITAKAMI_ROAMER(0), &group, &num);
        EXPECT_EQ(group, MAP_GROUP(MAP_ROUTE302));
        EXPECT(num < ARRAY_COUNT(visits));
        visits[num]++;
        gSaveBlock1Ptr->location.mapGroup = group; // the player's hot on its heels, so the rule about two moves ago counts
        gSaveBlock1Ptr->location.mapNum = num;
        UpdateLocationHistoryForRoamer();
        RoamerMove(KITAKAMI_ROAMER(0));
    }
    for (i = 0; i < ARRAY_COUNT(visits); i++)
    {
        if (visits[i] == 0)
            continue;
        seen++;
        for (j = 0; gWildMonHeaders[j].mapGroup != MAP_GROUP(MAP_UNDEFINED); j++)
        {
            if (gWildMonHeaders[j].mapGroup == MAP_GROUP(MAP_ROUTE302) && gWildMonHeaders[j].mapNum == i)
                break;
        }
        EXPECT(gWildMonHeaders[j].encounterTypes[0].landMonsInfo != NULL);
    }
    EXPECT_EQ(seen, 17);
}

TEST("Kitakami: their moves are the ones planned, and their wounds stay until the next meeting")
{
    static const u16 sMoves[KITAKAMI_ROAMER_COUNT][MAX_MON_MOVES] = {
        {MOVE_COUNTER, MOVE_POISON_JAB, MOVE_BRUTAL_SWING, MOVE_CRUNCH},
        {MOVE_POISON_JAB, MOVE_PSYCHIC, MOVE_SLUDGE_WAVE, MOVE_NASTY_PLOT},
        {MOVE_TAIL_SLAP, MOVE_BEAT_UP, MOVE_CROSS_POISON, MOVE_FLATTER},
    };
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 i, j, hp = 17, status = STATUS1_POISON;

    StartHunt();
    for (i = 0; i < KITAKAMI_ROAMER_COUNT; i++)
    {
        CreateRoamerMonInstance(KITAKAMI_ROAMER(i));
        EXPECT_EQ(GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP));
        for (j = 0; j < MAX_MON_MOVES; j++)
        {
            EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1 + j), sMoves[i][j]);
            EXPECT(GetMonData(mon, MON_DATA_PP1 + j) != 0);
        }
        SetMonData(mon, MON_DATA_HP, &hp);
        SetMonData(mon, MON_DATA_STATUS, &status);
        gEncounteredRoamerIndex = KITAKAMI_ROAMER(i);
        UpdateRoamerHPStatus(mon);
        Kitakami_NewDay(); // which only helps the ones that were knocked out
        CreateRoamerMonInstance(KITAKAMI_ROAMER(i));
        EXPECT_EQ(GetMonData(mon, MON_DATA_HP), 17);
        EXPECT_EQ(GetMonData(mon, MON_DATA_STATUS), STATUS1_POISON);
    }
}

TEST("Kitakami: one that's knocked out is back the next day, well again")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 hp = 0, personality;

    StartHunt();
    personality = CARMINE->roamers[1].personality;
    CreateRoamerMonInstance(KITAKAMI_ROAMER(1));
    SetMonData(mon, MON_DATA_HP, &hp);
    gEncounteredRoamerIndex = KITAKAMI_ROAMER(1);
    UpdateRoamerHPStatus(mon);
    SetRoamerInactive(KITAKAMI_ROAMER(1));
    EXPECT(!CARMINE->roamers[1].active);
    CatchRoamer(0);
    CatchRoamer(2);
    Kitakami_GetHunt();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_HUNT_RESTING);
    EXPECT_EQ(gSpecialVar_0x8004, 1);
    EXPECT(!CARMINE->roamers[1].active); // talking about it isn't enough
    GoToWeekday(WEEKDAY_SUN, 10);
    EXPECT(CARMINE->roamers[1].active);
    EXPECT(!CARMINE->roamers[0].active);
    EXPECT(!CARMINE->roamers[2].active);
    CreateRoamerMonInstance(KITAKAMI_ROAMER(1));
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP));
    EXPECT_EQ(GetMonData(mon, MON_DATA_PERSONALITY), personality);
}

TEST("Kitakami: one that's let go sets off again, but only if it isn't anywhere")
{
    u32 i, where = 0;
    struct BoxPokemon mon;

    PARAMETRIZE { where = 0; } // gone
    PARAMETRIZE { where = 1; } // the party
    PARAMETRIZE { where = 2; } // the last box
    PARAMETRIZE { where = 3; } // the day care
    PARAMETRIZE { where = 4; } // the ranch
    StartHunt();
    for (i = 0; i < KITAKAMI_ROAMER_COUNT; i++)
        CatchRoamer(i);
    Kitakami_GetHunt();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_HUNT_OVER);
    mon = gParties[B_TRAINER_PLAYER][1].box;
    EXPECT_EQ(GetBoxMonData(&mon, MON_DATA_SPECIES), SPECIES_MUNKIDORI);
    if (where != 1)
        ZeroMonData(&gParties[B_TRAINER_PLAYER][1]);
    if (where == 2)
        gPokemonStoragePtr->boxes[TOTAL_BOXES_COUNT - 1][IN_BOX_COUNT - 1] = mon;
    if (where == 3)
        gSaveBlock1Ptr->daycare.mons[1].mon = mon;
    if (where == 4)
        *Ranch_GetMon(RANCH_HERD_COUNT - 1) = mon;
    Kitakami_NewDay();
    EXPECT(!CARMINE->roamers[1].active); // Carmine's the one who notices
    Kitakami_GetHunt();
    EXPECT_EQ(gSpecialVar_Result, where == 0 ? KITAKAMI_HUNT_LET_GO : KITAKAMI_HUNT_OVER);
    EXPECT_EQ(CARMINE->roamers[1].active, where == 0);
    EXPECT(!CARMINE->roamers[0].active);
    ZeroBoxMonData(&gSaveBlock1Ptr->daycare.mons[1].mon);
    ZeroBoxMonData(Ranch_GetMon(RANCH_HERD_COUNT - 1));
    if (where != 0)
        return;
    Kitakami_GetHunt();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_HUNT_RUMOUR);
    EXPECT_EQ(gSpecialVar_0x8004, 1);
}

TEST("Kitakami: once Pecharunt's caught, nothing comes back")
{
    StartHunt();
    CatchRoamer(0);
    CARMINE->story = KITAKAMI_STORY_CAUGHT;
    ZeroPlayerPartyMons();
    SetRoamerInactive(KITAKAMI_ROAMER(1));
    CARMINE->roamers[1].hp = 0;
    Kitakami_GetHunt();
    Kitakami_NewDay();
    EXPECT(!CARMINE->roamers[0].active);
    EXPECT(!CARMINE->roamers[1].active);
}

TEST("Kitakami: a Champion gets the truth, but not before the free mochi, and not on the day they met")
{
    StartTerraces(2);
    CARMINE->story = KITAKAMI_STORY_MET;
    CARMINE->freeMochi = TRUE;
    FlagClear(FLAG_SYS_GAME_CLEAR);
    Kitakami_CheckTalk();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_TALK_NONE);
    FlagSet(FLAG_SYS_GAME_CLEAR);
    CARMINE->freeMochi = FALSE;
    Kitakami_CheckTalk();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_TALK_NONE);
    CARMINE->freeMochi = TRUE;
    CARMINE->metToday = TRUE;
    Kitakami_CheckTalk();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_TALK_NONE);
    Kitakami_NewDay();
    Kitakami_CheckTalk();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_TALK_TRUTH);
    EXPECT_EQ(gSpecialVar_0x8004, 2); // terraces in the way
    Kitakami_Tell();
    EXPECT(IsNationalPokedexEnabled());
    Kitakami_CheckTalk();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_TALK_GO_UP);
    Kitakami_StartHunt();
    Kitakami_CheckTalk();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_TALK_HUNT_BEGUN);
    Kitakami_CheckTalk();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_TALK_HUNT);
    Kitakami_CatchPecharunt();
    Kitakami_CheckTalk();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_TALK_THANKS);
    Kitakami_CheckTalk();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_TALK_NONE);
    FlagClear(FLAG_SYS_GAME_CLEAR);
}

TEST("Kitakami: Pecharunt comes out for all three in the party, whatever state they're in, and for nothing less")
{
    u32 i, who = 0, hp = 0;
    static const u16 species[] = {SPECIES_OKIDOGI, SPECIES_MUNKIDORI, SPECIES_FEZANDIPITI};

    for (i = 0; i < 8; i++)
        PARAMETRIZE { who = i; }
    StartHunt();
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 50, 1, OTID_STRUCT_PLAYER_ID);
    for (i = 0; i < ARRAY_COUNT(species); i++)
    {
        if (!(who & (1 << i)))
            continue;
        CalculatePlayerPartyCount();
        CreateMon(&gParties[B_TRAINER_PLAYER][gPartiesCount[B_TRAINER_PLAYER]], species[i], 60, 1, OTID_STRUCT_PLAYER_ID);
        SetMonData(&gParties[B_TRAINER_PLAYER][gPartiesCount[B_TRAINER_PLAYER]], MON_DATA_HP, &hp);
    }
    CalculatePlayerPartyCount();
    Kitakami_CheckAquifer();
    EXPECT_EQ(gSpecialVar_Result, who == 7 ? KITAKAMI_AQUIFER_READY : KITAKAMI_AQUIFER_MISSING);
}

TEST("Kitakami: Pecharunt's at the water once a day until it's caught, at Lv. 70 with the moves planned")
{
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];

    StartHunt();
    Kitakami_StartPecharunt();
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_PECHARUNT);
    EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 70);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE1), MOVE_SHADOW_BALL);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE2), MOVE_MALIGNANT_CHAIN);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE3), MOVE_TOXIC);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE4), MOVE_NASTY_PLOT);
    Kitakami_CheckAquifer();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_AQUIFER_TOMORROW);
    EXPECT_EQ(CARMINE->story, KITAKAMI_STORY_SEEN);
    Kitakami_NewDay();
    Kitakami_CheckAquifer();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_AQUIFER_MISSING);
    Kitakami_CatchPecharunt();
    Kitakami_CheckAquifer();
    EXPECT_EQ(gSpecialVar_Result, KITAKAMI_AQUIFER_OVER);
    ZeroEnemyPartyMons();
}
