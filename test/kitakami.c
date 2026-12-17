#include "global.h"
#include "allotment.h"
#include "clock.h"
#include "event_data.h"
#include "fake_rtc.h"
#include "item.h"
#include "kitakami.h"
#include "pokemon.h"
#include "ranch.h"
#include "rtc.h"
#include "test/test.h"
#include "constants/allotment.h"
#include "constants/items.h"
#include "constants/kitakami.h"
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
