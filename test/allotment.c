#include "global.h"
#include "allotment.h"
#include "clock.h"
#include "cottage.h"
#include "data.h"
#include "decoration.h"
#include "decoration_inventory.h"
#include "event_data.h"
#include "fake_rtc.h"
#include "fieldmap.h"
#include "item.h"
#include "item_menu.h"
#include "juran_casino.h"
#include "malloc.h"
#include "money.h"
#include "orchard_avenue.h"
#include "overworld.h"
#include "pokemon.h"
#include "ranch.h"
#include "rtc.h"
#include "string_util.h"
#include "text.h"
#include "test/test.h"
#include "constants/allotment.h"
#include "constants/decorations.h"
#include "constants/items.h"
#include "constants/layouts.h"
#include "constants/map_groups.h"
#include "constants/metatile_labels.h"
#include "constants/moves.h"
#include "constants/orchard_avenue.h"
#include "constants/species.h"
#include "constants/siirtc.h"

static struct Allotment *StartFarm(void)
{
    Allotment_DebugReset();
    Allotment_DebugSeeds();
    Ranch_DebugReset(); // its goods have their own tests, in test/ranch.c
    return &gSaveBlock3Ptr->allotment;
}

// Whatever's done. Returns how many fitted
static u32 CollectJobs(void)
{
    u32 slot, count = 0;

    for (slot = 0; slot < ALLOTMENT_JOB_COUNT; slot++)
        count += Allotment_CollectJob(slot);
    return count;
}

TEST("Allotment: a plot takes four bytes of the save")
{
    EXPECT_EQ(sizeof(struct AllotmentPlot), 4);
    EXPECT_EQ(sizeof(struct AllotmentPaddy), 2);
    EXPECT_EQ(sizeof(struct Allotment), 4 + 4 * ALLOTMENT_PLOT_COUNT + ALLOTMENT_GOOD_CAPACITY * 2 + ALLOTMENT_SEED_CAPACITY + 8 + 4 * ALLOTMENT_JOB_COUNT + 8
                                        + ALLOTMENT_RESIDENT_COUNT + 8 + 4 * ALLOTMENT_ORDER_COUNT + 4 + 3 * ALLOTMENT_STALL_COUNT + 8
                                        + 4 + 2 * ALLOTMENT_PADDY_COUNT);
}

TEST("Allotment: Uncle Seng starts the player off with one bed's worth of seeds")
{
    Allotment_DebugReset();
    Allotment_GetState();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_STATE_NEW);
    Allotment_Offer();
    Allotment_GetState();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_STATE_OFFERED);
    Allotment_Start();
    Allotment_GetState();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_STATE_STARTED);
    EXPECT_EQ(gSaveBlock3Ptr->allotment.seeds[ALLOTMENT_GOOD_PAK_CHOI] + gSaveBlock3Ptr->allotment.seeds[ALLOTMENT_GOOD_CARROTS], ALLOTMENT_PLOTS_PER_BED);
    Allotment_Offer();
    EXPECT_EQ(gSaveBlock3Ptr->allotment.state, ALLOTMENT_STATE_STARTED);
}

TEST("Allotment: sowing uses a seed, and needs one and a bare plot")
{
    struct Allotment *farm = StartFarm();

    EXPECT(Allotment_Plant(0, ALLOTMENT_GOOD_WHEAT));
    EXPECT_EQ(farm->seeds[ALLOTMENT_GOOD_WHEAT], 11);
    EXPECT(!Allotment_Plant(0, ALLOTMENT_GOOD_CARROTS));
    farm->seeds[ALLOTMENT_GOOD_CARROTS] = 0;
    EXPECT(!Allotment_Plant(1, ALLOTMENT_GOOD_CARROTS));
    EXPECT(!Allotment_Plant(1, ALLOTMENT_GOOD_NONE));
    EXPECT_EQ((u32)farm->plots[1].crop, ALLOTMENT_GOOD_NONE);
}

TEST("Allotment: every crop is ripe after exactly its own time, however it's divided up")
{
    static const u8 sHours[ALLOTMENT_CROP_COUNT] =
    {
        [ALLOTMENT_GOOD_PAK_CHOI] = 2, [ALLOTMENT_GOOD_CARROTS] = 3, [ALLOTMENT_GOOD_STRAWBERRIES] = 4,
        [ALLOTMENT_GOOD_TOMATOES] = 5, [ALLOTMENT_GOOD_CABBAGES] = 6, [ALLOTMENT_GOOD_WHEAT] = 6,
        [ALLOTMENT_GOOD_EGGANT_BERRIES] = 8, [ALLOTMENT_GOOD_SWEETCORN] = 8, [ALLOTMENT_GOOD_PUMPKINS] = 12,
    };
    u32 i, crop = 0, step = 0, total;
    struct Allotment *farm;

    for (i = 1; i < ALLOTMENT_CROP_COUNT; i++)
    {
        PARAMETRIZE { crop = i; step = 1; }
        PARAMETRIZE { crop = i; step = 7; }
        PARAMETRIZE { crop = i; step = 1000; }
    }
    total = sHours[crop] * 60;
    farm = StartFarm();
    EXPECT(Allotment_Plant(5, crop));
    EXPECT_EQ(Allotment_GetMinutesToRipe(5), total);
    total--;
    for (; total != 0; total -= min(step, total))
        Allotment_TimeUpdate(min(step, total));
    EXPECT_EQ((u32)farm->plots[5].stage, ALLOTMENT_STAGE_YOUNG);
    EXPECT_EQ(Allotment_GetMinutesToRipe(5), 1);
    Allotment_TimeUpdate(1);
    EXPECT_EQ((u32)farm->plots[5].stage, ALLOTMENT_STAGE_RIPE);
    EXPECT_EQ(Allotment_GetMinutesToRipe(5), 0);
}

TEST("Allotment: a week away ripens everything and loses nothing")
{
    u32 plot;
    struct Allotment *farm = StartFarm();

    for (plot = 0; plot < ALLOTMENT_PLOTS_PER_BED; plot++)
        EXPECT(Allotment_Plant(plot, 1 + plot % (ALLOTMENT_CROP_COUNT - 1)));
    Allotment_TimeUpdate(7 * 24 * 60);
    Allotment_TimeUpdate(365 * 24 * 60);
    for (plot = 0; plot < ALLOTMENT_PLOTS_PER_BED; plot++)
    {
        EXPECT_EQ((u32)farm->plots[plot].stage, ALLOTMENT_STAGE_RIPE);
        EXPECT_EQ((u32)farm->plots[plot].crop, 1 + plot % (ALLOTMENT_CROP_COUNT - 1));
    }
    EXPECT_EQ((u32)farm->plots[ALLOTMENT_PLOTS_PER_BED].crop, ALLOTMENT_GOOD_NONE);
}

TEST("Allotment: watering counts once a stage, and the soil dries when the crop grows")
{
    StartFarm();
    EXPECT(!Allotment_Water(0));
    EXPECT(Allotment_Plant(0, ALLOTMENT_GOOD_CARROTS));
    EXPECT(Allotment_Water(0));
    EXPECT(Allotment_IsWatered(0));
    EXPECT(!Allotment_Water(0));
    Allotment_TimeUpdate(90);
    EXPECT(!Allotment_IsWatered(0));
    EXPECT(Allotment_Water(0));
    Allotment_TimeUpdate(90);
    EXPECT(!Allotment_IsWatered(0));
    EXPECT(!Allotment_Water(0));
    EXPECT_EQ(Allotment_GetYield(0), 4);
}

TEST("Allotment: the harvest grows with each watering")
{
    u32 crop = 0, waterings = 0, expected = 0;

    PARAMETRIZE { crop = ALLOTMENT_GOOD_CARROTS; waterings = 0; expected = 2; }
    PARAMETRIZE { crop = ALLOTMENT_GOOD_CARROTS; waterings = 1; expected = 3; }
    PARAMETRIZE { crop = ALLOTMENT_GOOD_CARROTS; waterings = 2; expected = 4; }
    PARAMETRIZE { crop = ALLOTMENT_GOOD_PUMPKINS; waterings = 0; expected = 1; }
    PARAMETRIZE { crop = ALLOTMENT_GOOD_PUMPKINS; waterings = 1; expected = 2; }
    PARAMETRIZE { crop = ALLOTMENT_GOOD_PUMPKINS; waterings = 2; expected = 3; }
    PARAMETRIZE { crop = ALLOTMENT_GOOD_WHEAT; waterings = 0; expected = 3; }
    PARAMETRIZE { crop = ALLOTMENT_GOOD_WHEAT; waterings = 1; expected = 4; }
    PARAMETRIZE { crop = ALLOTMENT_GOOD_WHEAT; waterings = 2; expected = 6; }

    struct Allotment *farm = StartFarm();
    EXPECT(Allotment_Plant(3, crop));
    if (waterings > 0)
        Allotment_Water(3);
    Allotment_TimeUpdate(Allotment_GetMinutesToRipe(3) / 2);
    if (waterings > 1)
        Allotment_Water(3);
    EXPECT_EQ(Allotment_Harvest(3), 0); // not ripe
    Allotment_TimeUpdate(Allotment_GetMinutesToRipe(3));
    EXPECT_EQ(Allotment_Harvest(3), expected);
    EXPECT_EQ(farm->goods[crop], expected);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_STRAW], crop == ALLOTMENT_GOOD_WHEAT);
    EXPECT_EQ((u32)farm->plots[3].crop, ALLOTMENT_GOOD_NONE);
    EXPECT_EQ(Allotment_Harvest(3), 0);
}

TEST("Allotment: a crop that won't fit in the store stays in the ground")
{
    struct Allotment *farm = StartFarm();

    Allotment_Plant(0, ALLOTMENT_GOOD_CARROTS);
    Allotment_TimeUpdate(24 * 60);
    farm->goods[ALLOTMENT_GOOD_CARROTS] = 29;
    EXPECT_EQ(Allotment_Harvest(0), 0);
    EXPECT_EQ((u32)farm->plots[0].crop, ALLOTMENT_GOOD_CARROTS);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS], 29);
    farm->goods[ALLOTMENT_GOOD_CARROTS] = 28;
    EXPECT_EQ(Allotment_Harvest(0), 2);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS], 30);
    EXPECT_EQ(Allotment_AddGoods(ALLOTMENT_GOOD_CARROTS, 5), 5);
    EXPECT_EQ(Allotment_AddGoods(ALLOTMENT_GOOD_STRAW, 35), 5);
}

TEST("Allotment: each stage has its own block, and the wet one follows the dry one")
{
    StartFarm();
    EXPECT_EQ(Allotment_GetPlotMetatile(0), METATILE_PinestampAllotments_Plot_Dry);
    Allotment_Plant(0, ALLOTMENT_GOOD_SWEETCORN);
    EXPECT_EQ(Allotment_GetPlotMetatile(0), METATILE_PinestampAllotments_Seedling_Dry);
    Allotment_Water(0);
    EXPECT_EQ(Allotment_GetPlotMetatile(0), METATILE_PinestampAllotments_Seedling_Wet);
    Allotment_TimeUpdate(4 * 60);
    EXPECT_EQ(Allotment_GetPlotMetatile(0), METATILE_PinestampAllotments_Young_Dry);
    Allotment_TimeUpdate(4 * 60);
    EXPECT_EQ(Allotment_GetPlotMetatile(0), METATILE_PinestampAllotments_Sweetcorn_Dry);
}

TEST("Allotment: an Eggant tree flowers before it fruits, and its crown reaches into the cell behind")
{
    StartFarm();
    Allotment_Plant(0, ALLOTMENT_GOOD_EGGANT_BERRIES);
    EXPECT_EQ(Allotment_GetPlotMetatile(0), METATILE_PinestampAllotments_Seedling_Dry);
    EXPECT_EQ(Allotment_GetCellBehindPlot(0), METATILE_PinestampAllotments_Trodden);
    Allotment_TimeUpdate(4 * 60);
    EXPECT_EQ(Allotment_GetPlotMetatile(0), METATILE_PinestampAllotments_EggantFlowers_Dry);
    EXPECT_EQ(Allotment_GetCellBehindPlot(0), METATILE_PinestampAllotments_EggantFlowers_CellBehind);
    Allotment_Water(0);
    EXPECT_EQ(Allotment_GetPlotMetatile(0), METATILE_PinestampAllotments_EggantFlowers_Wet);
    Allotment_TimeUpdate(4 * 60);
    EXPECT_EQ(Allotment_GetPlotMetatile(0), METATILE_PinestampAllotments_EggantBerries_Dry);
    EXPECT_EQ(Allotment_GetCellBehindPlot(0), METATILE_PinestampAllotments_EggantBerries_CellBehind);
}

TEST("Allotment: buying seeds takes the money, and stops when there isn't enough or the pouch is full")
{
    struct Allotment *farm = StartFarm();

    SetMoney(&gSaveBlock1Ptr->money, 200);
    gSpecialVar_Result = ALLOTMENT_GOOD_CARROTS;
    Allotment_BuySeeds();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_BUY_DONE);
    EXPECT_EQ(farm->seeds[ALLOTMENT_GOOD_CARROTS], 18);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 80);
    gSpecialVar_Result = ALLOTMENT_GOOD_CARROTS;
    Allotment_BuySeeds();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_BUY_NO_MONEY);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 80);
    farm->seeds[ALLOTMENT_GOOD_CARROTS] = 94;
    gSpecialVar_Result = ALLOTMENT_GOOD_CARROTS;
    Allotment_BuySeeds();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_BUY_NO_ROOM);
    EXPECT_EQ(farm->seeds[ALLOTMENT_GOOD_CARROTS], 94);
}

TEST("Allotment: a player with no seeds and nothing growing can always start again")
{
    u32 crop;
    struct Allotment *farm = StartFarm();

    Allotment_GetReport();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_REPORT_EMPTY);
    for (crop = 1; crop < ALLOTMENT_CROP_COUNT; crop++)
        farm->seeds[crop] = 0;
    Allotment_GetReport();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_REPORT_NO_SEEDS);
    Allotment_GiveSpareSeeds();
    Allotment_GetReport();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_REPORT_EMPTY);
    EXPECT(Allotment_Plant(0, ALLOTMENT_GOOD_PAK_CHOI));
}

// A market day on which `good` is neither in demand nor in a glut
static void SetOrdinaryDay(u32 good)
{
    u32 wanted, glut;

    do
    {
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
        RtcCalcLocalTime();
        Allotment_GetDemand(gLocalTime.days, &wanted, &glut);
    } while (wanted == good || glut == good);
}

TEST("Allotment: the next market is on the next Wednesday or Saturday, counting today")
{
    static const u8 sDaysToGo[WEEKDAY_COUNT] =
    {
        [WEEKDAY_SUN] = 3, [WEEKDAY_MON] = 2, [WEEKDAY_TUE] = 1, [WEEKDAY_WED] = 0,
        [WEEKDAY_THU] = 2, [WEEKDAY_FRI] = 1, [WEEKDAY_SAT] = 0,
    };
    u32 weekday;

    for (weekday = 0; weekday < WEEKDAY_COUNT; weekday++)
        EXPECT_EQ(Allotment_GetNextMarketDay(100, weekday), 100 + sDaysToGo[weekday]);
}

TEST("Allotment: one crop is in demand and a different one in a glut, the same all day, and they vary")
{
    u32 day, wanted, glut, again, againGlut, seen = 0, seenGlut = 0;

    for (day = 0; day < 300; day++)
    {
        Allotment_GetDemand(day, &wanted, &glut);
        Allotment_GetDemand(day, &again, &againGlut);
        EXPECT_EQ(wanted, again);
        EXPECT_EQ(glut, againGlut);
        EXPECT_NE(wanted, glut);
        EXPECT(wanted > ALLOTMENT_GOOD_NONE && wanted < ALLOTMENT_CROP_COUNT);
        EXPECT(glut > ALLOTMENT_GOOD_NONE && glut < ALLOTMENT_CROP_COUNT);
        seen |= 1 << wanted;
        seenGlut |= 1 << glut;
    }
    EXPECT_EQ(seen, (1 << ALLOTMENT_CROP_COUNT) - 2);
    EXPECT_EQ(seenGlut, (1 << ALLOTMENT_CROP_COUNT) - 2);
}

static u32 GetFullPrice(u32 good)
{
    static const u8 sPrices[ALLOTMENT_GOOD_COUNT] =
    {
        [ALLOTMENT_GOOD_CARROTS] = 40, [ALLOTMENT_GOOD_PAK_CHOI] = 30, [ALLOTMENT_GOOD_CABBAGES] = 110,
        [ALLOTMENT_GOOD_PUMPKINS] = 240, [ALLOTMENT_GOOD_STRAWBERRIES] = 65, [ALLOTMENT_GOOD_WHEAT] = 35,
        [ALLOTMENT_GOOD_SWEETCORN] = 110, [ALLOTMENT_GOOD_TOMATOES] = 70, [ALLOTMENT_GOOD_EGGANT_BERRIES] = 110,
        [ALLOTMENT_GOOD_RICE] = 40,
    };
    return sPrices[good];
}

TEST("Allotment: demand adds half to the price, and a glut takes off two fifths")
{
    u32 wanted, glut, full;

    StartFarm();
    do
    {
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
        RtcCalcLocalTime();
        Allotment_GetDemand(gLocalTime.days, &wanted, &glut);
    } while (wanted == ALLOTMENT_GOOD_WHEAT || glut == ALLOTMENT_GOOD_WHEAT); // the greengrocer doesn't buy it
    full = GetFullPrice(wanted);
    EXPECT_EQ(Allotment_GetSalePrice(wanted, ALLOTMENT_BUYER_GREENGROCER, 1), full * 150 / 100);
    full = GetFullPrice(glut);
    EXPECT_EQ(Allotment_GetSalePrice(glut, ALLOTMENT_BUYER_GREENGROCER, 1), full * 60 / 100);
}

TEST("Allotment: the first fifteen of a good fetch full price, the rest less, until the next market")
{
    struct Allotment *farm = StartFarm();

    SetOrdinaryDay(ALLOTMENT_GOOD_CARROTS);
    SetMoney(&gSaveBlock1Ptr->money, 0);
    farm->goods[ALLOTMENT_GOOD_CARROTS] = 30;
    EXPECT_EQ(Allotment_GetSalePrice(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_GREENGROCER, 30), 15 * 40 + 15 * 24);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_GREENGROCER, 10), 400);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_GREENGROCER, 10), 5 * 40 + 5 * 24);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS], 10);
    EXPECT_EQ(farm->sold[ALLOTMENT_GOOD_CARROTS], 20);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 720);
    EXPECT_EQ(farm->earned, 720);
    SetOrdinaryDay(ALLOTMENT_GOOD_CARROTS);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_GREENGROCER, 99), 400);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS], 0);
    EXPECT_EQ(farm->sold[ALLOTMENT_GOOD_CARROTS], 10);
}

TEST("Allotment: buyers only take their own goods, and the seed merchant takes anything at half price")
{
    u32 good, buyer, buyers;
    struct Allotment *farm = StartFarm();

    Allotment_DebugFillStore();
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_BAKER, 1), 0);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS], 12);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_MERCHANT, 12), 240);
    EXPECT_EQ(farm->sold[ALLOTMENT_GOOD_CARROTS], 0);
    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        for (buyers = 0, buyer = 0; buyer < ALLOTMENT_BUYER_MERCHANT; buyer++)
        {
            farm->goods[good] = 1;
            buyers += (Allotment_Sell(good, buyer, 1) != 0);
        }
        EXPECT(buyers != 0); // someone at the market wants it
    }
}

TEST("Allotment: selling everything comes to what the menu said")
{
    u32 buyer = 0, i, before, kinds;
    struct Allotment *farm = StartFarm();

    for (i = 0; i < ALLOTMENT_BUYER_KITCHEN; i++) // which never offers to
        PARAMETRIZE { buyer = i; }
    Allotment_DebugFillStore();
    for (i = 1; i < ALLOTMENT_GOOD_COUNT; i++)
        farm->goods[i] = 2 * i;
    Allotment_SetContract(ALLOTMENT_CONTRACT_SIGNED); // or the tycoon takes nothing
    SetMoney(&gSaveBlock1Ptr->money, 0);
    for (kinds = 0, before = 0, i = 1; i < ALLOTMENT_GOOD_COUNT; i++)
        before += Allotment_GetSalePrice(i, buyer, farm->goods[i]);
    gSpecialVar_0x8004 = buyer;
    gSpecialVar_0x8005 = ALLOTMENT_SELL_EVERYTHING;
    Allotment_CountGoodsToSell();
    kinds = gSpecialVar_Result;
    EXPECT(kinds != 0);
    Allotment_SellGoods();
    EXPECT(GetMoney(&gSaveBlock1Ptr->money) != 0);
    if (buyer == ALLOTMENT_BUYER_MERCHANT)
        EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), before);
    Allotment_CountGoodsToSell();
    EXPECT_EQ(gSpecialVar_Result, 0);
}

TEST("Allotment: a job takes its ingredients, then its time for each one, and goes into the store")
{
    struct Allotment *farm = StartFarm();

    EXPECT_EQ(Allotment_CountCanMake(ALLOTMENT_RECIPE_VEG_BOX), 0);
    EXPECT(!Allotment_StartJob(ALLOTMENT_RECIPE_VEG_BOX, 1));
    farm->goods[ALLOTMENT_GOOD_CARROTS] = 7;
    farm->goods[ALLOTMENT_GOOD_CABBAGES] = 5;
    farm->goods[ALLOTMENT_GOOD_TOMATOES] = 5;
    EXPECT_EQ(Allotment_CountCanMake(ALLOTMENT_RECIPE_VEG_BOX), 3);
    EXPECT(!Allotment_StartJob(ALLOTMENT_RECIPE_VEG_BOX, 4));
    EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_VEG_BOX, 2));
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS], 3);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CABBAGES], 3);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_TOMATOES], 3);
    EXPECT_EQ(farm->jobs[0].minutesLeft, 120);
    Allotment_TimeUpdate(119);
    EXPECT_EQ(CollectJobs(), 0);
    Allotment_TimeUpdate(500);
    EXPECT(CollectJobs() != 0);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_VEG_BOX], 2);
    EXPECT_EQ(farm->jobs[0].recipe, ALLOTMENT_RECIPE_NONE);
    EXPECT_EQ(CollectJobs(), 0);
}

TEST("Allotment: four jobs go at once, and one that doesn't fit in the store waits")
{
    u32 i;
    struct Allotment *farm = StartFarm();

    farm->goods[ALLOTMENT_GOOD_STRAW] = 30;
    for (i = 0; i < ALLOTMENT_JOB_COUNT; i++)
        EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_BASKET, 1));
    EXPECT(!Allotment_StartJob(ALLOTMENT_RECIPE_BASKET, 1));
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_STRAW], 14);
    Allotment_TimeUpdate(60);
    farm->goods[ALLOTMENT_GOOD_BASKET] = 29;
    EXPECT_EQ(CollectJobs(), 1);
    EXPECT_EQ(CollectJobs(), 0);
    EXPECT_EQ(farm->jobs[1].count, 1);
    farm->goods[ALLOTMENT_GOOD_BASKET] = 0;
    EXPECT_EQ(CollectJobs(), 3);
}

TEST("Allotment: what the work table makes is worth more than what goes into it")
{
    EXPECT(Allotment_GetSalePrice(ALLOTMENT_GOOD_VEG_BOX, ALLOTMENT_BUYER_MERCHANT, 1)
         > Allotment_GetSalePrice(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_MERCHANT, 2)
         + Allotment_GetSalePrice(ALLOTMENT_GOOD_CABBAGES, ALLOTMENT_BUYER_MERCHANT, 1)
         + Allotment_GetSalePrice(ALLOTMENT_GOOD_TOMATOES, ALLOTMENT_BUYER_MERCHANT, 1));
    EXPECT(Allotment_GetSalePrice(ALLOTMENT_GOOD_PICKLES, ALLOTMENT_BUYER_MERCHANT, 1)
         > Allotment_GetSalePrice(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_MERCHANT, 2)
         + Allotment_GetSalePrice(ALLOTMENT_GOOD_CABBAGES, ALLOTMENT_BUYER_MERCHANT, 1));
    EXPECT(Allotment_GetSalePrice(ALLOTMENT_GOOD_BASKET, ALLOTMENT_BUYER_MERCHANT, 1)
         > Allotment_GetSalePrice(ALLOTMENT_GOOD_STRAW, ALLOTMENT_BUYER_MERCHANT, 4));
}

TEST("Allotment: a night in the cottage grows the crops but doesn't pay Orchard Avenue")
{
    u32 hour = 0, day, takings;
    struct Allotment *farm = StartFarm();

    PARAMETRIZE { hour = 22; }
    PARAMETRIZE { hour = 2; }
    PARAMETRIZE { hour = 6; }
    FakeRtc_ForwardTimeTo(hour, 0, 0);
    Allotment_DebugReset();
    Allotment_DebugSeeds();
    OrchardAvenue_DebugReset();
    OrchardAvenue_AcceptOffer();
    OrchardAvenue_OpenShopOnPlot(0, ORCHARD_SHOP_MARKET);
    DoTimeBasedEvents();
    EXPECT(OrchardAvenue_GetDailyIncome() != 0);
    takings = gSaveBlock3Ptr->orchard.takings;
    EXPECT(Allotment_Plant(0, ALLOTMENT_GOOD_CARROTS));
    farm->awakeMinutes = 0;
    Allotment_CanSleep();
    EXPECT(!gSpecialVar_Result);
    Allotment_DebugTired();
    Allotment_CanSleep();
    EXPECT(gSpecialVar_Result);
    RtcCalcLocalTime();
    day = gLocalTime.days;

    Allotment_Sleep();
    RtcCalcLocalTime();
    EXPECT_EQ(gLocalTime.hours, 6);
    EXPECT_EQ(gLocalTime.minutes, 0);
    EXPECT_EQ(gLocalTime.days, day + (hour >= 6));
    EXPECT_EQ((u32)farm->plots[0].stage, ALLOTMENT_STAGE_RIPE);
    EXPECT_EQ(gSaveBlock3Ptr->orchard.takings, takings);
    EXPECT_EQ(farm->awakeMinutes, 0);

    // a day awake pays as it always has
    FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
    DoTimeBasedEvents();
    EXPECT(gSaveBlock3Ptr->orchard.takings > takings);
}

TEST("Allotment: the debug menu's next market is at 6 in the morning on a Wednesday or Saturday")
{
    u32 i, weekday;

    StartFarm();
    for (i = 0; i < 4; i++)
    {
        Allotment_DebugNextMarket();
        weekday = GetDayOfWeek();
        EXPECT(weekday == WEEKDAY_WED || weekday == WEEKDAY_SAT);
        EXPECT_EQ(gLocalTime.hours, 6);
    }
}

TEST("Allotment: the last lesson needs only the first bed, and lessons count in any order")
{
    u32 i;
    struct Allotment *farm;

    Allotment_DebugReset();
    Allotment_Start();
    farm = &gSaveBlock3Ptr->allotment;
    Allotment_GetLesson();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_LESSON_NOT_SET);
    Allotment_NextLesson();
    Allotment_GetLesson();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_LESSON_TO_DO);
    EXPECT(Allotment_Plant(0, ALLOTMENT_GOOD_CARROTS));
    Allotment_GetLesson();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_LESSON_DONE);
    EXPECT_EQ(gSpecialVar_0x8004, ALLOTMENT_LESSON_SOW);
    Allotment_Water(0);
    Allotment_TimeUpdate(24 * 60);
    EXPECT(Allotment_Harvest(0));
    farm->goods[ALLOTMENT_GOOD_STRAW] = 4;
    EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_BASKET, 1));
    Allotment_TimeUpdate(60);
    EXPECT(CollectJobs() != 0);
    farm->goods[ALLOTMENT_GOOD_PAK_CHOI] = 2;
    Allotment_Sell(ALLOTMENT_GOOD_PAK_CHOI, ALLOTMENT_BUYER_MERCHANT, 1); // that isn't the market
    EXPECT(!((farm->lessonsDone >> ALLOTMENT_LESSON_SELL) & 1));
    Allotment_Sell(ALLOTMENT_GOOD_PAK_CHOI, ALLOTMENT_BUYER_GREENGROCER, 1);
    for (i = ALLOTMENT_LESSON_SOW; i < ALLOTMENT_LESSON_COUNT; i++)
    {
        Allotment_GetLesson();
        EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_LESSON_DONE);
        Allotment_NextLesson();
    }
    Allotment_GetLesson();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_LESSONS_OVER);
    Allotment_NextLesson();
    EXPECT_EQ(farm->lesson, ALLOTMENT_LESSON_COUNT);
}

TEST("Allotment: the other beds can't be used until their land is clear")
{
    static const u8 sFirst[ALLOTMENT_BED_COUNT][3] = {{32, 21, 0}, {19, 22, ALLOTMENT_LAND_BRUSH}, {6, 21, ALLOTMENT_LAND_ROCKS}, {10, 34, ALLOTMENT_LAND_TREES}};
    u32 bed, land;

    StartFarm();
    for (bed = 1; bed < ALLOTMENT_BED_COUNT; bed++)
    {
        EXPECT_EQ(Allotment_GetPlotAt(sFirst[bed][0] + 7, sFirst[bed][1] + 7), ALLOTMENT_PLOT_COUNT);
        EXPECT_EQ(Allotment_GetLandAt(sFirst[bed][0] + 7, sFirst[bed][1] + 7), sFirst[bed][2]);
    }
    for (land = ALLOTMENT_LAND_BRUSH; land <= ALLOTMENT_LAND_TREES; land++)
    {
        Allotment_GetNextLand();
        EXPECT_EQ(gSpecialVar_Result, land);
        Allotment_ClearLand(land);
    }
    Allotment_GetNextLand();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_LAND_ROCKFALL);
    for (bed = 0; bed < ALLOTMENT_BED_COUNT; bed++)
    {
        EXPECT_EQ(Allotment_GetPlotAt(sFirst[bed][0] + 7, sFirst[bed][1] + 7), bed * ALLOTMENT_PLOTS_PER_BED);
        EXPECT_EQ(Allotment_GetPlotAt(sFirst[bed][0] + 5 + 7, sFirst[bed][1] + 2 + 7), bed * ALLOTMENT_PLOTS_PER_BED + 11);
        EXPECT_EQ(Allotment_GetLandAt(sFirst[bed][0] + 7, sFirst[bed][1] + 7), ALLOTMENT_LAND_NONE);
    }
}

TEST("Allotment: each piece of land needs the right Pokémon")
{
    u32 land, slot;
    u32 species = 0, level = 0, move = 0, expected[ALLOTMENT_LAND_COUNT] = {0};

    PARAMETRIZE { species = SPECIES_FARFETCHD; level = 10; move = MOVE_CUT; expected[ALLOTMENT_LAND_BRUSH] = ALLOTMENT_HELPER_READY; }
    PARAMETRIZE { species = SPECIES_FARFETCHD; level = 100; move = MOVE_PECK; }
    PARAMETRIZE { species = SPECIES_SCYTHER; level = 100; move = MOVE_PECK; expected[ALLOTMENT_LAND_YARD] = ALLOTMENT_HELPER_READY; }
    PARAMETRIZE { species = SPECIES_SCIZOR; level = 49; move = MOVE_PECK; expected[ALLOTMENT_LAND_YARD] = expected[ALLOTMENT_LAND_ROCKS] = ALLOTMENT_HELPER_READY; expected[ALLOTMENT_LAND_TREES] = ALLOTMENT_HELPER_TOO_LOW; }
    PARAMETRIZE { species = SPECIES_SCIZOR; level = 50; move = MOVE_PECK; expected[ALLOTMENT_LAND_YARD] = expected[ALLOTMENT_LAND_ROCKS] = expected[ALLOTMENT_LAND_TREES] = ALLOTMENT_HELPER_READY; }
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], species, level, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_MOVE1, &move);
    for (land = 1; land < ALLOTMENT_LAND_COUNT; land++)
    {
        EXPECT_EQ(Allotment_FindHelperFor(land, &slot), expected[land]);
        EXPECT_EQ(slot, expected[land] == ALLOTMENT_HELPER_NONE ? PARTY_SIZE : 1);
    }
}

TEST("Allotment: an upgrade waits for its land, and the tractor for its barn")
{
    u32 i, count;

    StartFarm();
    for (i = 0; i < ALLOTMENT_UPGRADE_COUNT; i++) // the cottage is already there
        EXPECT_EQ(Allotment_CanBuild(i), i == ALLOTMENT_UPGRADE_KITCHEN || i == ALLOTMENT_UPGRADE_EXTENSION);
    Allotment_Build(ALLOTMENT_UPGRADE_KITCHEN);
    Allotment_Build(ALLOTMENT_UPGRADE_EXTENSION);
    Allotment_PushUpgrades();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_UPGRADES_NO_LAND);
    Allotment_ClearLand(ALLOTMENT_LAND_BRUSH);
    EXPECT(Allotment_CanBuild(ALLOTMENT_UPGRADE_SCARECROW));
    Allotment_ClearLand(ALLOTMENT_LAND_YARD);
    EXPECT(!Allotment_CanBuild(ALLOTMENT_UPGRADE_TRACTOR));
    EXPECT(!Allotment_CanBuild(ALLOTMENT_UPGRADE_GREENHOUSE));
    Allotment_Build(ALLOTMENT_UPGRADE_BARN);
    EXPECT(!Allotment_CanBuild(ALLOTMENT_UPGRADE_BARN));
    EXPECT(Allotment_CanBuild(ALLOTMENT_UPGRADE_TRACTOR));
    Allotment_ClearLand(ALLOTMENT_LAND_TREES);
    for (i = count = 0; i < ALLOTMENT_UPGRADE_COUNT; i++)
        count += Allotment_CanBuild(i);
    EXPECT_EQ(count, ALLOTMENT_UPGRADE_COUNT - 3);
    for (i = 0; i < ALLOTMENT_UPGRADE_COUNT; i++)
        Allotment_Build(i);
    Allotment_PushUpgrades();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_UPGRADES_ALL_DONE);
}

TEST("Allotment: an upgrade is paid for once, and not without the money")
{
    StartFarm();
    SetMoney(&gSaveBlock1Ptr->money, 999);
    gSpecialVar_0x8004 = ALLOTMENT_UPGRADE_SCARECROW;
    Allotment_PayForUpgrade();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_BUY_NO_MONEY);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 999);
    SetMoney(&gSaveBlock1Ptr->money, 1500);
    Allotment_PayForUpgrade();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_BUY_DONE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 500);
    Allotment_BuildUpgrade();
    EXPECT(Allotment_HasUpgrade(ALLOTMENT_UPGRADE_SCARECROW));
}

TEST("Allotment: the barn holds 99 of each good")
{
    struct Allotment *farm = StartFarm();

    EXPECT_EQ(Allotment_AddGoods(ALLOTMENT_GOOD_WHEAT, 40), 10);
    Allotment_Build(ALLOTMENT_UPGRADE_BARN);
    EXPECT_EQ(Allotment_AddGoods(ALLOTMENT_GOOD_WHEAT, 40), 0);
    EXPECT_EQ(Allotment_AddGoods(ALLOTMENT_GOOD_WHEAT, 40), 11);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_WHEAT], 99);
}

TEST("Allotment: compost takes a quarter off the wait, and two goods make one")
{
    u32 crop, whole, wait;
    struct Allotment *farm = StartFarm();

    farm->goods[ALLOTMENT_GOOD_STRAW] = 29;
    EXPECT_EQ(Allotment_MakeCompost(ALLOTMENT_GOOD_STRAW, 29), 14);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_STRAW], 1);
    for (crop = 1; crop < ALLOTMENT_CROP_COUNT; crop++)
    {
        Allotment_Plant(crop, crop);
        whole = Allotment_GetMinutesToRipe(crop);
        EXPECT(Allotment_AddCompost(crop));
        EXPECT(!Allotment_AddCompost(crop));
        wait = Allotment_GetMinutesToRipe(crop);
        EXPECT_EQ(wait, whole / 2 * 3 / 4 * 2); // each stage loses its odd minute
        Allotment_TimeUpdate(wait - 1);
        EXPECT_EQ((u32)farm->plots[crop].stage, ALLOTMENT_STAGE_YOUNG);
        Allotment_TimeUpdate(1);
        EXPECT_EQ((u32)farm->plots[crop].stage, ALLOTMENT_STAGE_RIPE);
    }
    EXPECT_EQ(farm->compost, 14 - (ALLOTMENT_CROP_COUNT - 1));
}

TEST("Allotment: the sprinklers give every crop its full yield, with or without the greenhouse")
{
    u32 crop, greenhouse = 0, whole;
    struct Allotment *farm;

    PARAMETRIZE { greenhouse = FALSE; }
    PARAMETRIZE { greenhouse = TRUE; }
    farm = StartFarm();
    for (crop = 1; crop < ALLOTMENT_CROP_COUNT; crop++)
    {
        farm->upgrades = 0;
        Allotment_Plant(0, crop);
        whole = Allotment_GetMinutesToRipe(0);
        Allotment_Water(0);
        Allotment_TimeUpdate(whole / 2);
        Allotment_Water(0);
        Allotment_TimeUpdate(whole);
        Allotment_Plant(1, crop);
        Allotment_Build(ALLOTMENT_UPGRADE_SPRINKLERS); // in time for what's already there
        if (greenhouse)
            Allotment_Build(ALLOTMENT_UPGRADE_GREENHOUSE);
        Allotment_Plant(2, crop);
        EXPECT_EQ(Allotment_GetMinutesToRipe(2), greenhouse ? whole / 2 : whole);
        Allotment_TimeUpdate(whole);
        EXPECT_EQ(Allotment_GetYield(1), Allotment_GetYield(0));
        EXPECT_EQ(Allotment_GetYield(2), Allotment_GetYield(0));
        memset(farm->plots, 0, sizeof(farm->plots));
    }
}

TEST("Allotment: wild Pokémon nibble some crops, but not during the lessons or past a scarecrow")
{
    u32 plot, round, bitten, nibbled = 0, lesson = 0, upgrades = 0;
    struct Allotment *farm;

    PARAMETRIZE { lesson = ALLOTMENT_LESSON_SELL; }
    PARAMETRIZE { lesson = ALLOTMENT_LESSON_COUNT; }
    PARAMETRIZE { lesson = ALLOTMENT_LESSON_COUNT; upgrades = 1 << ALLOTMENT_UPGRADE_SCARECROW; }
    farm = StartFarm();
    farm->lesson = lesson;
    farm->upgrades = upgrades;
    for (round = 0; round < 5; round++)
    {
        for (plot = 0; plot < ALLOTMENT_PLOT_COUNT; plot++)
        {
            farm->seeds[ALLOTMENT_GOOD_CABBAGES] = 1;
            farm->goods[ALLOTMENT_GOOD_CABBAGES] = 0;
            Allotment_Plant(plot, ALLOTMENT_GOOD_CABBAGES);
            Allotment_Water(plot);
            Allotment_TimeUpdate(6 * 60);
            bitten = farm->plots[plot].nibbled;
            nibbled += bitten;
            EXPECT_EQ(Allotment_Harvest(plot), bitten ? 1 : 2);
        }
    }
    if (lesson == ALLOTMENT_LESSON_COUNT && upgrades == 0)
    {
        EXPECT_GT(nibbled, 15); // about 40 of the 240
        EXPECT_LT(nibbled, 80);
    }
    else
    {
        EXPECT_EQ(nibbled, 0);
    }
}

TEST("Allotment: the shed waters a row and the tractor sows and harvests a bed")
{
    struct Allotment *farm = StartFarm();
    u32 plot, watered = 0;

    // sPlot is the first until a script looks at another
    gSpecialVar_0x8006 = ALLOTMENT_GOOD_PAK_CHOI;
    gSpecialVar_0x8007 = FALSE;
    Allotment_CanUseTractor();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    Allotment_Build(ALLOTMENT_UPGRADE_TRACTOR);
    Allotment_Build(ALLOTMENT_UPGRADE_SHED);
    Allotment_CanUseTractor();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    gSpecialVar_0x8007 = TRUE;
    farm->seeds[ALLOTMENT_GOOD_PAK_CHOI] = 10; // two short
    Allotment_PlantPlot();
    EXPECT_EQ(gSpecialVar_Result, 10);
    farm->compost = 3;
    Allotment_CompostPlot();
    EXPECT_EQ(farm->compost, 0);
    Allotment_WaterPlot();
    for (plot = 0; plot < ALLOTMENT_PLOTS_PER_BED; plot++)
        watered += Allotment_IsWatered(plot);
    EXPECT_EQ(watered, 6);
    Allotment_TimeUpdate(2 * 60);
    Allotment_HarvestPlot();
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_PAK_CHOI], 6 * 3 + 4 * 2);
    EXPECT_EQ((u32)farm->plots[9].crop, ALLOTMENT_GOOD_NONE);
}

static void SetHearts(u32 resident, u32 hearts)
{
    gSaveBlock3Ptr->allotment.friendship[resident] = hearts * ALLOTMENT_FRIENDSHIP_MAX / ALLOTMENT_HEART_COUNT;
}

TEST("Allotment: a chat counts once a day with each person, and everybody has something new to say the next")
{
    u32 line;
    struct Allotment *farm = StartFarm();

    gSpecialVar_0x8004 = ALLOTMENT_RESIDENT_BAKER;
    Allotment_Chat();
    line = gSpecialVar_Result;
    Allotment_Chat();
    EXPECT_EQ(gSpecialVar_Result, line);
    EXPECT_EQ(farm->friendship[ALLOTMENT_RESIDENT_BAKER], 1);
    gSpecialVar_0x8004 = ALLOTMENT_RESIDENT_MILLER;
    Allotment_Chat();
    EXPECT_EQ(farm->friendship[ALLOTMENT_RESIDENT_MILLER], 1);
    FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
    gSpecialVar_0x8004 = ALLOTMENT_RESIDENT_BAKER;
    Allotment_Chat();
    EXPECT_NE(gSpecialVar_Result, line);
    EXPECT_EQ(farm->friendship[ALLOTMENT_RESIDENT_BAKER], 2);
}

TEST("Allotment: one gift a day each. Something made is worth more than a crop, and a favourite the most")
{
    struct Allotment *farm = StartFarm();
    u32 made, favourite;

    EXPECT(!Allotment_CanGive(ALLOTMENT_RESIDENT_CARVER)); // nothing to give
    Allotment_AddGoods(ALLOTMENT_GOOD_STRAW, 5);
    EXPECT(!Allotment_CanGive(ALLOTMENT_RESIDENT_CARVER)); // and nobody wants straw
    Allotment_AddGoods(ALLOTMENT_GOOD_CARROTS, 5);
    Allotment_AddGoods(ALLOTMENT_GOOD_VEG_BOX, 5);
    Allotment_AddGoods(ALLOTMENT_GOOD_SWEETCORN, 5);
    EXPECT(Allotment_CanGive(ALLOTMENT_RESIDENT_CARVER));

    EXPECT_EQ(Allotment_Give(ALLOTMENT_RESIDENT_CARVER, ALLOTMENT_GOOD_CARROTS), ALLOTMENT_GIFT_CROP);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS], 4);
    EXPECT_EQ(farm->friendship[ALLOTMENT_RESIDENT_CARVER], 3);
    EXPECT(!Allotment_CanGive(ALLOTMENT_RESIDENT_CARVER));
    EXPECT(Allotment_CanGive(ALLOTMENT_RESIDENT_BAKER));

    Allotment_NewDay(1);
    EXPECT(Allotment_CanGive(ALLOTMENT_RESIDENT_CARVER));
    EXPECT_EQ(Allotment_Give(ALLOTMENT_RESIDENT_CARVER, ALLOTMENT_GOOD_VEG_BOX), ALLOTMENT_GIFT_MADE);
    made = farm->friendship[ALLOTMENT_RESIDENT_CARVER] - 3;
    EXPECT_EQ(Allotment_Give(ALLOTMENT_RESIDENT_CARVER, ALLOTMENT_GOOD_SWEETCORN), ALLOTMENT_GIFT_FAVOURITE);
    favourite = farm->friendship[ALLOTMENT_RESIDENT_CARVER] - 3 - made;
    EXPECT(made > 3);
    EXPECT(favourite > made);
}

TEST("Allotment: friendship stops at five hearts")
{
    StartFarm();
    Allotment_AddFriendship(ALLOTMENT_RESIDENT_SENG, 95);
    EXPECT_EQ(Allotment_GetHearts(ALLOTMENT_RESIDENT_SENG), 4);
    Allotment_AddFriendship(ALLOTMENT_RESIDENT_SENG, 250);
    EXPECT_EQ(Allotment_GetHearts(ALLOTMENT_RESIDENT_SENG), ALLOTMENT_HEART_COUNT);
    EXPECT_EQ(Allotment_CountFriends(4), 1);
}

TEST("Allotment: each perk arrives at its own heart, and is mentioned once")
{
    static const struct { u8 perk, resident, hearts; } sCases[] =
    {
        {ALLOTMENT_PERK_PHONE,         ALLOTMENT_RESIDENT_SENG,      1},
        {ALLOTMENT_PERK_STAMPS,        ALLOTMENT_RESIDENT_COLLECTOR, 1},
        {ALLOTMENT_PERK_STAMPS_DOUBLE, ALLOTMENT_RESIDENT_COLLECTOR, 3},
        {ALLOTMENT_PERK_HEIRLOOM,      ALLOTMENT_RESIDENT_FAMILY,    2},
        {ALLOTMENT_PERK_HEIRLOOM_ALL,  ALLOTMENT_RESIDENT_FAMILY,    4},
        {ALLOTMENT_PERK_TABLE,         ALLOTMENT_RESIDENT_CARVER,    2},
        {ALLOTMENT_PERK_TOAST,         ALLOTMENT_RESIDENT_BAKER,     1},
        {ALLOTMENT_PERK_HONEY,         ALLOTMENT_RESIDENT_BEEKEEPER, 2},
        {ALLOTMENT_PERK_MILLER_SWAPS,  ALLOTMENT_RESIDENT_MILLER,    2},
        {ALLOTMENT_PERK_SEEDS,         ALLOTMENT_RESIDENT_MERCHANT,  1},
        {ALLOTMENT_PERK_SEEDS_ALL,     ALLOTMENT_RESIDENT_MERCHANT,  2},
        {ALLOTMENT_PERK_SEEDS_CHEAP,   ALLOTMENT_RESIDENT_MERCHANT,  3},
        {ALLOTMENT_PERK_MILLER_FLOUR,  ALLOTMENT_RESIDENT_MILLER,    3},
    };
    u32 i, hearts, resident, news = 0, perk;

    EXPECT_EQ(ARRAY_COUNT(sCases), ALLOTMENT_PERK_COUNT - 1);
    StartFarm();
    for (hearts = 0; hearts <= ALLOTMENT_HEART_COUNT; hearts++)
    {
        for (resident = 0; resident < ALLOTMENT_RESIDENT_COUNT; resident++)
            SetHearts(resident, hearts);
        for (i = 0; i < ARRAY_COUNT(sCases); i++)
            EXPECT_EQ(Allotment_HasPerk(sCases[i].perk), hearts >= sCases[i].hearts);
        for (resident = 0; resident < ALLOTMENT_RESIDENT_COUNT; resident++)
        {
            while ((perk = Allotment_TakePerkNews(resident)) != ALLOTMENT_PERK_NONE)
            {
                EXPECT_EQ(sCases[perk - 1].perk, perk);
                EXPECT_EQ(sCases[perk - 1].resident, resident);
                EXPECT_EQ(sCases[perk - 1].hearts, hearts);
                news++;
            }
        }
    }
    EXPECT_EQ(news, ARRAY_COUNT(sCases));
}

TEST("Allotment: finishing Uncle Seng's lessons earns his first heart")
{
    u32 i;

    StartFarm();
    for (i = 0; i < ALLOTMENT_LESSON_COUNT; i++)
        Allotment_NextLesson();
    EXPECT_EQ(gSaveBlock3Ptr->allotment.lesson, ALLOTMENT_LESSON_COUNT);
    EXPECT_EQ(Allotment_GetHearts(ALLOTMENT_RESIDENT_SENG), 1);
    Allotment_NextLesson();
    EXPECT_EQ(gSaveBlock3Ptr->allotment.friendship[ALLOTMENT_RESIDENT_SENG], 20);
}

TEST("Allotment: heirloom seeds add one to a plot, the easy crops first")
{
    struct Allotment *farm = StartFarm();

    Allotment_Plant(0, ALLOTMENT_GOOD_CARROTS);
    Allotment_Plant(1, ALLOTMENT_GOOD_PUMPKINS);
    farm->plots[0].watered = farm->plots[1].watered = 3;
    EXPECT_EQ(Allotment_GetYield(0), 4);
    EXPECT_EQ(Allotment_GetYield(1), 3);
    SetHearts(ALLOTMENT_RESIDENT_FAMILY, 2);
    EXPECT_EQ(Allotment_GetYield(0), 5);
    EXPECT_EQ(Allotment_GetYield(1), 3);
    SetHearts(ALLOTMENT_RESIDENT_FAMILY, 4);
    EXPECT_EQ(Allotment_GetYield(0), 5);
    EXPECT_EQ(Allotment_GetYield(1), 4);
}

TEST("Allotment: the pine carver's table halves everything made at it, and nothing made elsewhere")
{
    struct Allotment *farm = StartFarm();

    Allotment_AddGoods(ALLOTMENT_GOOD_CARROTS, 8);
    Allotment_AddGoods(ALLOTMENT_GOOD_CABBAGES, 4);
    Allotment_StartJob(ALLOTMENT_RECIPE_PICKLES, 2);
    EXPECT_EQ(farm->jobs[0].minutesLeft, 60);
    SetHearts(ALLOTMENT_RESIDENT_CARVER, 2);
    Allotment_StartJob(ALLOTMENT_RECIPE_PICKLES, 2);
    EXPECT_EQ(farm->jobs[1].minutesLeft, 30);
    EXPECT_EQ(Allotment_GetJobMinutes(ALLOTMENT_RECIPE_FLOUR, 2), 30);
    EXPECT_EQ(Allotment_GetJobMinutes(ALLOTMENT_RECIPE_BREAD, 2), 60);
}

TEST("Allotment: the first order comes after the first harvest, then one a day until there are three")
{
    u32 i, day, count;
    struct Allotment *farm = StartFarm();

    Allotment_NewDay(1);
    EXPECT_EQ(farm->orders[0].good, ALLOTMENT_GOOD_NONE);
    farm->lessonsDone = 1 << ALLOTMENT_LESSON_HARVEST;
    for (day = 1; day <= 3; day++)
    {
        Allotment_NewDay(1);
        for (i = 0, count = 0; i < ALLOTMENT_ORDER_COUNT; i++)
            count += (farm->orders[i].good != ALLOTMENT_GOOD_NONE);
        EXPECT_EQ(count, day);
    }
}

TEST("Allotment: orders can always be filled in time, and nobody asks for the same thing twice")
{
    u32 i, j, round, seen = 0, people = 0;
    struct Allotment *farm = StartFarm();

    for (round = 0; round < 400; round++)
    {
        // crops, then the work table's things, and cooking only with the recipes and a kitchen
        if (round == 200)
            Allotment_DebugRecipes();
        if (round == 220)
            farm->terraces = 1; // nor anything with rice in it
        if (round == 250)
            farm->stakes[ALLOTMENT_STALL_KUEH] = ALLOTMENT_STAKE_PARTNER;
        memset(farm->orders, 0, sizeof(farm->orders));
        farm->lessonsDone = (round < 100) ? 0 : 1 << ALLOTMENT_LESSON_MAKE;
        for (i = 0; i < ALLOTMENT_ORDER_COUNT; i++)
            Allotment_PostOrder();
        for (i = 0; i < ALLOTMENT_ORDER_COUNT; i++)
        {
            const struct AllotmentOrder *order = &farm->orders[i];

            EXPECT(order->good != ALLOTMENT_GOOD_NONE && order->good != ALLOTMENT_GOOD_STRAW);
            if (round < 100)
                EXPECT(order->good < ALLOTMENT_CROP_COUNT);
            if (round < 250)
                EXPECT(order->good <= ALLOTMENT_GOOD_BASKET || (round >= 220 && order->good == ALLOTMENT_GOOD_RICE));
            EXPECT(order->count >= 1 && order->count <= 10);
            EXPECT(order->daysLeft >= 3 && order->daysLeft <= 6); // so a weekday's name can't mean next week's
            EXPECT(order->resident < ALLOTMENT_RESIDENT_COUNT);
            seen |= 1 << order->good;
            people |= 1 << order->resident;
            for (j = 0; j < i; j++)
            {
                EXPECT_NE(farm->orders[j].good, order->good);
                EXPECT_NE(farm->orders[j].resident, order->resident);
            }
        }
    }
    EXPECT_EQ(seen, ((1 << ALLOTMENT_GOOD_WOOL) - 2) & ~(1 << ALLOTMENT_GOOD_STRAW) & ~(1 << ALLOTMENT_GOOD_FLOUR) & ~(1 << ALLOTMENT_GOOD_RICE_FLOUR));
    EXPECT_EQ(people, (1 << ALLOTMENT_RESIDENT_COUNT) - 1);
}

TEST("Allotment: an order pays half as much again, and takes the goods")
{
    struct Allotment *farm = StartFarm();

    SetMoney(&gSaveBlock1Ptr->money, 0);
    farm->orders[1] = (struct AllotmentOrder){ALLOTMENT_GOOD_CARROTS, 6, ALLOTMENT_RESIDENT_BAKER, 3};
    Allotment_AddGoods(ALLOTMENT_GOOD_CARROTS, 5);
    EXPECT(!Allotment_FillOrder(ALLOTMENT_RESIDENT_BAKER));
    EXPECT(!Allotment_FillOrder(ALLOTMENT_RESIDENT_MILLER));
    Allotment_AddGoods(ALLOTMENT_GOOD_CARROTS, 2);
    EXPECT(Allotment_FillOrder(ALLOTMENT_RESIDENT_BAKER));
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS], 1);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 360);
    EXPECT_EQ(farm->friendship[ALLOTMENT_RESIDENT_BAKER], 8);
    EXPECT_EQ(farm->stamps, 1);
    EXPECT_EQ(farm->orders[1].good, ALLOTMENT_GOOD_NONE);
    EXPECT(!Allotment_FillOrder(ALLOTMENT_RESIDENT_BAKER));

    SetHearts(ALLOTMENT_RESIDENT_COLLECTOR, 3);
    farm->orders[0] = (struct AllotmentOrder){ALLOTMENT_GOOD_CARROTS, 1, ALLOTMENT_RESIDENT_SENG, 0};
    EXPECT(Allotment_FillOrder(ALLOTMENT_RESIDENT_SENG));
    EXPECT_EQ(farm->stamps, 3);
}

TEST("Allotment: an order lasts to the end of its last day, however many days go by at once")
{
    u32 days;
    struct Allotment *farm;

    PARAMETRIZE { days = 1; }
    PARAMETRIZE { days = 4; }
    PARAMETRIZE { days = 5; }
    PARAMETRIZE { days = 400; }

    farm = StartFarm();
    farm->orders[0] = (struct AllotmentOrder){ALLOTMENT_GOOD_WHEAT, 6, ALLOTMENT_RESIDENT_SENG, 4};
    Allotment_NewDay(days);
    EXPECT_EQ(farm->orders[0].good, days <= 4 ? ALLOTMENT_GOOD_WHEAT : ALLOTMENT_GOOD_NONE);
    if (days <= 4)
        EXPECT_EQ(farm->orders[0].daysLeft, 4 - days);
}

TEST("Allotment: five stamps a prize, and the book starts again after the third")
{
    struct Allotment *farm = StartFarm();

    farm->stamps = 4;
    Allotment_CheckStamps();
    EXPECT_EQ(gSpecialVar_Result, ITEM_NONE);
    farm->stamps = 17;
    Allotment_CheckStamps();
    EXPECT_EQ(gSpecialVar_Result, ITEM_PP_UP);
    Allotment_TookStampPrize();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    Allotment_CheckStamps();
    EXPECT_EQ(gSpecialVar_Result, ITEM_ABILITY_CAPSULE);
    Allotment_TookStampPrize();
    Allotment_CheckStamps();
    EXPECT_EQ(gSpecialVar_Result, ITEM_GOLD_BOTTLE_CAP);
    Allotment_TookStampPrize();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_EQ(farm->stamps, 2);
    Allotment_CheckStamps();
    EXPECT_EQ(gSpecialVar_Result, ITEM_NONE);
}

TEST("Allotment: a swap takes one thing and gives another, or does nothing at all")
{
    struct Allotment *farm = StartFarm();
    u32 seeds = farm->seeds[ALLOTMENT_GOOD_PUMPKINS];

    // 10 wheat for 4 pumpkin seeds
    Allotment_AddGoods(ALLOTMENT_GOOD_WHEAT, 25);
    EXPECT_EQ(Allotment_DoSwap(3, ITEM_NONE), ALLOTMENT_SWAP_DONE);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_WHEAT], 15);
    EXPECT_EQ(farm->seeds[ALLOTMENT_GOOD_PUMPKINS], seeds + 4);
    SetHearts(ALLOTMENT_RESIDENT_MERCHANT, 2); // half as many again
    EXPECT_EQ(Allotment_DoSwap(3, ITEM_NONE), ALLOTMENT_SWAP_DONE);
    EXPECT_EQ(farm->seeds[ALLOTMENT_GOOD_PUMPKINS], seeds + 10);
    EXPECT_EQ(Allotment_DoSwap(3, ITEM_NONE), ALLOTMENT_SWAP_NOT_ENOUGH);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_WHEAT], 5);

    // 5 Berries for 4 compost
    AddBagItem(ITEM_ORAN_BERRY, 7);
    farm->compost = 98;
    EXPECT_EQ(Allotment_DoSwap(0, ITEM_ORAN_BERRY), ALLOTMENT_SWAP_NO_ROOM);
    EXPECT(CheckBagHasItem(ITEM_ORAN_BERRY, 7));
    farm->compost = 0;
    EXPECT_EQ(Allotment_DoSwap(0, ITEM_ORAN_BERRY), ALLOTMENT_SWAP_DONE);
    EXPECT_EQ(farm->compost, 4);
    EXPECT(CheckBagHasItem(ITEM_ORAN_BERRY, 2));
    EXPECT(!CheckBagHasItem(ITEM_ORAN_BERRY, 3));
    EXPECT_EQ(Allotment_DoSwap(0, ITEM_ORAN_BERRY), ALLOTMENT_SWAP_NOT_ENOUGH);

    // 2 baskets for 8 wheat, if the store has room
    Allotment_AddGoods(ALLOTMENT_GOOD_BASKET, 2);
    farm->goods[ALLOTMENT_GOOD_WHEAT] = 25;
    EXPECT_EQ(Allotment_DoSwap(2, ITEM_NONE), ALLOTMENT_SWAP_NO_ROOM);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_BASKET], 2);
}

TEST("Allotment: a treat comes once a day, and only from a friend")
{
    StartFarm();
    gSpecialVar_0x8004 = ALLOTMENT_PERK_HONEY;
    Allotment_CheckTreat();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    SetHearts(ALLOTMENT_RESIDENT_BEEKEEPER, 2);
    Allotment_CheckTreat();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    Allotment_TookTreat();
    Allotment_CheckTreat();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    Allotment_NewDay(1);
    Allotment_CheckTreat();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
}

TEST("Allotment: the seed merchant charges a good friend a fifth less, and the greengrocer doesn't")
{
    u32 seller, paid, hearts;
    struct Allotment *farm;

    PARAMETRIZE { seller = ALLOTMENT_BUYER_MERCHANT; hearts = 2; paid = 120; }
    PARAMETRIZE { seller = ALLOTMENT_BUYER_MERCHANT; hearts = 3; paid = 96; }
    PARAMETRIZE { seller = ALLOTMENT_BUYER_GREENGROCER; hearts = 3; paid = 120; }

    farm = StartFarm();
    SetHearts(ALLOTMENT_RESIDENT_MERCHANT, hearts);
    SetMoney(&gSaveBlock1Ptr->money, 1000);
    gSpecialVar_0x8004 = seller;
    gSpecialVar_Result = ALLOTMENT_GOOD_WHEAT;
    Allotment_BuySeeds();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_BUY_DONE);
    EXPECT_EQ(farm->seeds[ALLOTMENT_GOOD_WHEAT], 18);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 1000 - paid);
}

TEST("Allotment: Uncle Seng's report on the phone fits, whatever's going on")
{
    u32 i, length, lines, state;
    struct Allotment *farm;
    u8 *report = Alloc(1000);

    PARAMETRIZE { state = 0; } // nothing growing
    PARAMETRIZE { state = 1; } // dry
    PARAMETRIZE { state = 2; } // coming along
    PARAMETRIZE { state = 3; } // ripe, a full store and an order
    PARAMETRIZE { state = 4; } // and rice on the terraces, growing
    PARAMETRIZE { state = 5; } // nearly ripe
    PARAMETRIZE { state = 6; } // one strip ripe
    PARAMETRIZE { state = 7; } // all of it, and the longest of everything else
    PARAMETRIZE { state = 8; } // the day of the harvest festival
    PARAMETRIZE { state = 9; } // and the day before

    farm = StartFarm();
    if (state != 0)
    {
        for (i = 0; i < ALLOTMENT_PLOTS_PER_BED; i++)
            Allotment_Plant(i, ALLOTMENT_GOOD_STRAWBERRIES);
    }
    if (state == 2)
    {
        for (i = 0; i < ALLOTMENT_PLOTS_PER_BED; i++)
            Allotment_Water(i);
    }
    if (state >= 4)
    {
        farm->terraces = ALLOTMENT_TERRACE_COUNT;
        for (i = 0; i < (state == 6 ? 1 : ALLOTMENT_PADDY_COUNT); i++)
            EXPECT(Allotment_PlantPaddy(i));
        Allotment_TimeUpdate(state == 4 ? 60 : state == 5 ? 15 * 60 + 30 : 16 * 60);
    }
    if (state == 3 || state == 7)
    {
        Allotment_TimeUpdate(24 * 60);
        Allotment_AddGoods(ALLOTMENT_GOOD_STRAWBERRIES, 30);
        farm->orders[0] = (struct AllotmentOrder){ALLOTMENT_GOOD_STRAWBERRIES, 6, ALLOTMENT_RESIDENT_COLLECTOR, 3};
    }
    if (state >= 8)
        Allotment_DebugFestival();
    if (state == 9)
    {
        FakeRtc_AdvanceTimeBy(13, 0, 0, 0); // a day short of the next
        RtcCalcLocalTime();
        farm->festivalHeld = TRUE;
        EXPECT_EQ(Allotment_GetFestival(), ALLOTMENT_FESTIVAL_PLANNED);
    }
    Allotment_GetPhoneReport(report);
    length = StringLength(report);
    EXPECT(length > 60 && length < 600);
    // No more than two lines to a page, and none too wide for the box
    for (i = 0, lines = 1; i < length; i++)
    {
        if (report[i] == CHAR_PROMPT_CLEAR)
            lines = 1;
        else if (report[i] == CHAR_NEWLINE)
            EXPECT(++lines <= 2);
    }
    for (i = 0; i < length; i++)
    {
        if (report[i] == CHAR_PROMPT_CLEAR || report[i] == CHAR_PROMPT_SCROLL)
            report[i] = CHAR_NEWLINE; // GetStringWidth only starts a new line at these
    }
    EXPECT(GetStringWidth(FONT_NORMAL, report, 0) <= 208);
    Free(report);
}


#define MULCH(name) ITEM_TO_MULCH(ITEM_ ## name ## _MULCH)

TEST("Allotment: mulch goes on once a crop, on bare soil or a growing one, and stays for what's sown next")
{
    struct Allotment *farm = StartFarm();

    EXPECT(Allotment_SpreadMulch(0, MULCH(RICH)));
    EXPECT(!Allotment_SpreadMulch(0, MULCH(GROWTH)));
    EXPECT(!Allotment_SpreadMulch(1, 0));
    EXPECT(!Allotment_SpreadMulch(1, MULCH(AMAZE) + 1));
    EXPECT(Allotment_Plant(0, ALLOTMENT_GOOD_CARROTS));
    EXPECT_EQ((u32)farm->plots[0].mulch, MULCH(RICH));
    EXPECT(Allotment_Plant(1, ALLOTMENT_GOOD_CARROTS));
    Allotment_TimeUpdate(3 * 60);
    EXPECT(!Allotment_SpreadMulch(1, MULCH(RICH))); // too late
    EXPECT_EQ(Allotment_Harvest(0), 3);
    EXPECT_EQ(Allotment_Harvest(1), 2);
    EXPECT_EQ((u32)farm->plots[0].mulch, 0); // and it's used up
}

TEST("Allotment: what each mulch adds to a harvest, dry and watered")
{
    u32 mulch = 0, dry = 1, wet = 3;

    PARAMETRIZE { mulch = 0; }
    PARAMETRIZE { mulch = MULCH(GROWTH); }
    PARAMETRIZE { mulch = MULCH(STABLE); }
    PARAMETRIZE { mulch = MULCH(GOOEY); }
    PARAMETRIZE { mulch = MULCH(SURPRISE); }
    PARAMETRIZE { mulch = MULCH(RICH);  dry = 2; wet = 4; }
    PARAMETRIZE { mulch = MULCH(BOOST); dry = 1; wet = 5; }
    PARAMETRIZE { mulch = MULCH(AMAZE); dry = 2; wet = 6; }
    StartFarm();
    Allotment_Plant(0, ALLOTMENT_GOOD_PUMPKINS);
    Allotment_Plant(1, ALLOTMENT_GOOD_PUMPKINS);
    if (mulch != 0)
    {
        EXPECT(Allotment_SpreadMulch(0, mulch));
        EXPECT(Allotment_SpreadMulch(1, mulch));
    }
    Allotment_Water(1);
    Allotment_TimeUpdate(mulch == MULCH(GROWTH) ? 4 * 60 + 10 : 6 * 60);
    Allotment_Water(1);
    Allotment_TimeUpdate(6 * 60);
    EXPECT_EQ(Allotment_GetYield(0), dry);
    EXPECT_EQ(Allotment_GetYield(1), wet);
}

TEST("Allotment: Growth Mulch takes a third off what's left to wait, and more with compost")
{
    struct Allotment *farm = StartFarm();

    farm->compost = 1;
    Allotment_Plant(0, ALLOTMENT_GOOD_PUMPKINS);
    Allotment_Plant(1, ALLOTMENT_GOOD_PUMPKINS);
    Allotment_AddCompost(1);
    Allotment_TimeUpdate(120);
    EXPECT_EQ(Allotment_GetMinutesToRipe(0), 600);
    Allotment_SpreadMulch(0, MULCH(GROWTH));
    Allotment_SpreadMulch(1, MULCH(GROWTH));
    EXPECT_EQ(Allotment_GetMinutesToRipe(0), 240 * 67 / 100 + 360 * 67 / 100);
    EXPECT_LT(Allotment_GetMinutesToRipe(1), Allotment_GetMinutesToRipe(0));
    Allotment_TimeUpdate(Allotment_GetMinutesToRipe(0));
    EXPECT_EQ((u32)farm->plots[0].stage, ALLOTMENT_STAGE_RIPE);
}

TEST("Allotment: with Damp Mulch one watering is enough, whichever comes first")
{
    StartFarm();
    Allotment_SpreadMulch(0, MULCH(DAMP));
    Allotment_Plant(0, ALLOTMENT_GOOD_CARROTS);
    EXPECT(!Allotment_IsWatered(0));
    Allotment_Water(0);
    Allotment_Plant(1, ALLOTMENT_GOOD_CARROTS);
    Allotment_Water(1);
    Allotment_SpreadMulch(1, MULCH(DAMP));
    Allotment_TimeUpdate(90);
    EXPECT(Allotment_IsWatered(0));
    EXPECT(Allotment_IsWatered(1));
    Allotment_TimeUpdate(90);
    EXPECT_EQ(Allotment_Harvest(0), 4);
    EXPECT_EQ(Allotment_Harvest(1), 4);
}

TEST("Allotment: Stable Mulch keeps nibblers off and gives the seed back")
{
    u32 plot;
    struct Allotment *farm = StartFarm();

    farm->lesson = ALLOTMENT_LESSON_COUNT;
    farm->seeds[ALLOTMENT_GOOD_PAK_CHOI] = ALLOTMENT_PLOT_COUNT;
    for (plot = 0; plot < ALLOTMENT_PLOT_COUNT; plot++)
    {
        Allotment_SpreadMulch(plot, MULCH(STABLE));
        Allotment_Plant(plot, ALLOTMENT_GOOD_PAK_CHOI);
    }
    EXPECT_EQ(farm->seeds[ALLOTMENT_GOOD_PAK_CHOI], 0);
    Allotment_TimeUpdate(120);
    for (plot = 0; plot < ALLOTMENT_PLOT_COUNT; plot++)
    {
        farm->goods[ALLOTMENT_GOOD_PAK_CHOI] = 0;
        EXPECT_EQ(Allotment_Harvest(plot), 2);
    }
    EXPECT_EQ(farm->seeds[ALLOTMENT_GOOD_PAK_CHOI], ALLOTMENT_PLOT_COUNT);
}

TEST("Allotment: Gooey Mulch brings a crop up again, once")
{
    struct Allotment *farm = StartFarm();

    Allotment_SpreadMulch(0, MULCH(GOOEY));
    Allotment_Plant(0, ALLOTMENT_GOOD_TOMATOES);
    Allotment_TimeUpdate(5 * 60);
    EXPECT_EQ(Allotment_Harvest(0), 2);
    EXPECT_EQ((u32)farm->plots[0].crop, ALLOTMENT_GOOD_TOMATOES);
    EXPECT_EQ((u32)farm->plots[0].stage, ALLOTMENT_STAGE_YOUNG);
    EXPECT_EQ(Allotment_GetMinutesToRipe(0), 150);
    Allotment_Water(0);
    Allotment_TimeUpdate(150);
    EXPECT_EQ(Allotment_Harvest(0), 4);
    EXPECT_EQ((u32)farm->plots[0].crop, ALLOTMENT_GOOD_NONE);
}

TEST("Allotment: Surprise Mulch brings up something else about half the time, as a crop or its seeds")
{
    u32 plot, round, i, goods, seeds, found = 0, asGoods = 0;
    struct Allotment *farm = StartFarm();

    for (round = 0; round < 6; round++)
    {
        for (plot = 0; plot < ALLOTMENT_PLOT_COUNT; plot++)
        {
            memset(farm->goods, 0, sizeof(farm->goods));
            memset(farm->seeds, 0, sizeof(farm->seeds));
            farm->seeds[ALLOTMENT_GOOD_CABBAGES] = 1;
            Allotment_SpreadMulch(plot, MULCH(SURPRISE));
            Allotment_Plant(plot, ALLOTMENT_GOOD_CABBAGES);
            Allotment_TimeUpdate(6 * 60);
            Allotment_Harvest(plot);
            for (i = 1, goods = seeds = 0; i < ALLOTMENT_CROP_COUNT; i++)
            {
                goods += farm->goods[i];
                seeds += farm->seeds[i];
            }
            EXPECT(goods + seeds == 1 || goods + seeds == 3);
            found += (goods + seeds == 3);
            asGoods += (goods == 3);
        }
    }
    EXPECT_GT(found, 100); // about 144 of the 288
    EXPECT_LT(found, 190);
    EXPECT_LE(asGoods, found);
}

TEST("Allotment: a bag of mulch does a row of six, and what it added is reported once")
{
    u32 plot;
    struct Allotment *farm = StartFarm();

    ClearBag();
    AddBagItem(ITEM_STABLE_MULCH, 2);
    Allotment_CheckPlot(); // nobody's facing a plot, so it's the first one
    Allotment_CheckMulch();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    gSpecialVar_0x8006 = ITEM_STABLE_MULCH;
    Allotment_MulchRow();
    EXPECT(CheckBagHasItem(ITEM_STABLE_MULCH, 1));
    EXPECT(!CheckBagHasItem(ITEM_STABLE_MULCH, 2));
    for (plot = 0; plot < ALLOTMENT_PLOTS_PER_BED; plot++)
        EXPECT_EQ((u32)farm->plots[plot].mulch, plot < ALLOTMENT_PLOTS_PER_BED / 2 ? MULCH(STABLE) : 0);
    Allotment_CheckMulch();
    EXPECT_EQ(gSpecialVar_Result, FALSE); // the row's done
    Allotment_MulchRow();
    EXPECT(CheckBagHasItem(ITEM_STABLE_MULCH, 1)); // and another bag isn't wasted on it

    Allotment_Plant(0, ALLOTMENT_GOOD_CARROTS);
    Allotment_TimeUpdate(3 * 60);
    gSpecialVar_0x8007 = FALSE;
    Allotment_HarvestPlot();
    Allotment_GetExtra();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_EXTRA_SAVED_SEEDS);
    Allotment_GetExtra();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_EXTRA_NONE);
}

TEST("Allotment: what a mulch does is said in two lines that fit the box")
{
    u32 i;

    for (i = ITEM_GROWTH_MULCH; i <= ITEM_AMAZE_MULCH; i++)
    {
        gSpecialVar_0x8006 = i;
        Allotment_DescribeMulch();
        EXPECT(GetStringWidth(FONT_NORMAL, gStringVar2, 0) <= 208);
        EXPECT_EQ(GetItemFieldFunc(i) != NULL, TRUE);
    }
}

// ---- Making and stakes ----

TEST("Allotment: the miller grinds wheat there and then, and keeps a third, or a sixth from a friend")
{
    struct Allotment *farm = StartFarm();

    EXPECT_EQ(Allotment_Grind(3), ALLOTMENT_SWAP_NOT_ENOUGH);
    farm->goods[ALLOTMENT_GOOD_WHEAT] = 30;
    EXPECT_EQ(Allotment_Grind(2), ALLOTMENT_SWAP_NOT_ENOUGH);
    EXPECT_EQ(Allotment_Grind(3), ALLOTMENT_SWAP_DONE);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_WHEAT], 27);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_FLOUR], 2);
    EXPECT_EQ(Allotment_GetFlourFor(30), 20);
    SetHearts(ALLOTMENT_RESIDENT_MILLER, 2);
    EXPECT_EQ(Allotment_GetFlourFor(30), 20);
    SetHearts(ALLOTMENT_RESIDENT_MILLER, 3);
    EXPECT_EQ(Allotment_GetFlourFor(30), 25);
    farm->goods[ALLOTMENT_GOOD_FLOUR] = 29;
    EXPECT_EQ(Allotment_Grind(6), ALLOTMENT_SWAP_NO_ROOM);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_WHEAT], 27);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_FLOUR], 29);
}

TEST("Allotment: the hand mill comes with the barn and keeps all the flour")
{
    struct Allotment *farm = StartFarm();

    farm->goods[ALLOTMENT_GOOD_WHEAT] = 5;
    EXPECT(!Allotment_StartJob(ALLOTMENT_RECIPE_FLOUR, 5));
    Allotment_Build(ALLOTMENT_UPGRADE_BARN);
    EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_FLOUR, 5));
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_WHEAT], 0);
    Allotment_TimeUpdate(74);
    EXPECT_EQ(farm->jobs[0].minutesLeft, 1);
    Allotment_TimeUpdate(1);
    EXPECT(CollectJobs() != 0);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_FLOUR], 5);
}

TEST("Allotment: cooking needs both the recipe and a share in a kitchen, and any one kitchen will do")
{
    u32 stall = 0, i;
    struct Allotment *farm;

    for (i = 0; i < ALLOTMENT_STALL_COUNT; i++)
        PARAMETRIZE { stall = i; }
    farm = StartFarm();
    farm->goods[ALLOTMENT_GOOD_FLOUR] = 4;
    EXPECT(!Allotment_StartJob(ALLOTMENT_RECIPE_BREAD, 1));
    EXPECT(Allotment_LearnRecipe(ALLOTMENT_RECIPE_BREAD));
    EXPECT(!Allotment_LearnRecipe(ALLOTMENT_RECIPE_BREAD));
    EXPECT(!Allotment_StartJob(ALLOTMENT_RECIPE_BREAD, 1));
    Allotment_CanUseKitchen();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    farm->stakes[stall] = ALLOTMENT_STAKE_PARTNER;
    Allotment_CanUseKitchen();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_BREAD, 2));
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_FLOUR], 0);
    EXPECT_EQ(farm->jobs[0].minutesLeft, 60);
}

TEST("Allotment: wheat becomes flour becomes bread, and is worth more each time")
{
    struct Allotment *farm = StartFarm();
    u32 asWheat, asFlour, asBread, wanted, glut;

    Allotment_Build(ALLOTMENT_UPGRADE_BARN);
    Allotment_DebugRecipes();
    farm->stakes[ALLOTMENT_STALL_KUEH] = ALLOTMENT_STAKE_PARTNER;
    do // a day when nobody's after wheat, or sick of it
    {
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
        RtcCalcLocalTime();
        Allotment_GetDemand(gLocalTime.days, &wanted, &glut);
    } while (wanted == ALLOTMENT_GOOD_WHEAT || glut == ALLOTMENT_GOOD_WHEAT);
    farm->goods[ALLOTMENT_GOOD_WHEAT] = 4;
    asWheat = Allotment_GetSalePrice(ALLOTMENT_GOOD_WHEAT, ALLOTMENT_BUYER_BAKER, 4);
    EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_FLOUR, 4));
    Allotment_TimeUpdate(60);
    CollectJobs();
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_FLOUR], 4);
    asFlour = Allotment_GetSalePrice(ALLOTMENT_GOOD_FLOUR, ALLOTMENT_BUYER_BAKER, 4);
    EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_BREAD, 2));
    Allotment_TimeUpdate(60);
    CollectJobs();
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_BREAD], 2);
    asBread = Allotment_Sell(ALLOTMENT_GOOD_BREAD, ALLOTMENT_BUYER_BAKER, 2);
    EXPECT_EQ(asWheat, 4 * 38);  // ¥35, ¥60 and ¥215, and the baker's tenth
    EXPECT_EQ(asFlour, 4 * 66);
    EXPECT_EQ(asBread, 2 * 236);
}

TEST("Allotment: everything cooked is worth at least half as much again as what goes into it")
{
    static const struct { u8 made; u8 from[3]; u16 price; } sCases[] =
    {
        {ALLOTMENT_GOOD_BREAD,          {ALLOTMENT_GOOD_FLOUR, ALLOTMENT_GOOD_FLOUR}, 215},
        {ALLOTMENT_GOOD_PUMPKIN_TART,   {ALLOTMENT_GOOD_PUMPKINS, ALLOTMENT_GOOD_FLOUR}, 540},
        {ALLOTMENT_GOOD_STRAWBERRY_JAM, {ALLOTMENT_GOOD_STRAWBERRIES, ALLOTMENT_GOOD_STRAWBERRIES, ALLOTMENT_GOOD_STRAWBERRIES}, 350},
        {ALLOTMENT_GOOD_CORN_KUEH,      {ALLOTMENT_GOOD_SWEETCORN, ALLOTMENT_GOOD_SWEETCORN, ALLOTMENT_GOOD_FLOUR}, 500},
        {ALLOTMENT_GOOD_SAMBAL,         {ALLOTMENT_GOOD_EGGANT_BERRIES, ALLOTMENT_GOOD_EGGANT_BERRIES, ALLOTMENT_GOOD_TOMATOES}, 520},
        {ALLOTMENT_GOOD_RICE_DUMPLINGS, {ALLOTMENT_GOOD_RICE, ALLOTMENT_GOOD_RICE, ALLOTMENT_GOOD_PAK_CHOI}, 200},
        {ALLOTMENT_GOOD_PUMPKIN_KUEH,   {ALLOTMENT_GOOD_PUMPKINS, ALLOTMENT_GOOD_RICE_FLOUR}, 560},
    };
    u32 i, j, cost;

    StartFarm();
    for (i = 0; i < ARRAY_COUNT(sCases); i++)
    {
        for (cost = 0, j = 0; j < 3 && sCases[i].from[j] != ALLOTMENT_GOOD_NONE; j++)
            cost += (sCases[i].from[j] == ALLOTMENT_GOOD_FLOUR) ? 60 : (sCases[i].from[j] == ALLOTMENT_GOOD_RICE_FLOUR) ? 70 : GetFullPrice(sCases[i].from[j]);
        EXPECT_EQ(Allotment_GetStallPrice(sCases[i].made, ALLOTMENT_BUYER_MERCHANT, 0), sCases[i].price / 2);
        EXPECT(sCases[i].price * 2 >= cost * 3);
        EXPECT(sCases[i].price <= cost * 2);
    }
}

TEST("Allotment: Blukberry jam takes five Berries of one kind from the Bag")
{
    struct Allotment *farm = StartFarm();

    Allotment_DebugRecipes();
    farm->stakes[ALLOTMENT_STALL_HONEY] = ALLOTMENT_STAKE_PARTNER;
    AddBagItem(ITEM_ORAN_BERRY, 11);
    AddBagItem(ITEM_PECHA_BERRY, 4);
    Allotment_SetBerry(ITEM_NONE);
    EXPECT_EQ(Allotment_CountCanMake(ALLOTMENT_RECIPE_BERRY_JAM), 2); // with whichever there's most of
    EXPECT(!Allotment_StartJob(ALLOTMENT_RECIPE_BERRY_JAM, 1));       // until one's been chosen
    Allotment_SetBerry(ITEM_PECHA_BERRY);
    EXPECT_EQ(Allotment_CountCanMake(ALLOTMENT_RECIPE_BERRY_JAM), 0);
    Allotment_SetBerry(ITEM_ORAN_BERRY);
    EXPECT_EQ(Allotment_CountCanMake(ALLOTMENT_RECIPE_BERRY_JAM), 2);
    EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_BERRY_JAM, 2));
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_ORAN_BERRY), 1);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_PECHA_BERRY), 4);
    Allotment_TimeUpdate(120);
    CollectJobs();
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_BERRY_JAM], 2);
}

TEST("Allotment: Kaya Toast goes straight into the Bag")
{
    struct Allotment *farm = StartFarm();

    Allotment_DebugRecipes();
    farm->stakes[ALLOTMENT_STALL_BAKERY] = ALLOTMENT_STAKE_PARTNER;
    farm->goods[ALLOTMENT_GOOD_BREAD] = 3;
    EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_KAYA_TOAST, 3));
    Allotment_TimeUpdate(60);
    EXPECT(CollectJobs() != 0);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_KAYA_TOAST), 3);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_BREAD], 0);
}

TEST("Allotment: bread, jam, milk and Eggant Berries can go from the store into the Bag, and nothing else can")
{
    u32 good;
    struct Allotment *farm = StartFarm();

    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        EXPECT_EQ(Allotment_GetBagItem(good) != ITEM_NONE, good == ALLOTMENT_GOOD_BREAD || good == ALLOTMENT_GOOD_STRAWBERRY_JAM || good == ALLOTMENT_GOOD_BERRY_JAM
                                      || good == ALLOTMENT_GOOD_EGGANT_BERRIES || good == ALLOTMENT_GOOD_MILK);
    }
    farm->goods[ALLOTMENT_GOOD_EGGANT_BERRIES] = 2;
    EXPECT(Allotment_PackGoods(ALLOTMENT_GOOD_EGGANT_BERRIES, 2));
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_EGGANT_BERRY), 2);
    farm->goods[ALLOTMENT_GOOD_BREAD] = 4;
    farm->goods[ALLOTMENT_GOOD_BERRY_JAM] = 1;
    EXPECT(!Allotment_PackGoods(ALLOTMENT_GOOD_BREAD, 5));
    EXPECT(Allotment_PackGoods(ALLOTMENT_GOOD_BREAD, 3));
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_BREAD], 1);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_FARM_LOAF), 3);
    EXPECT(!Allotment_PackGoods(ALLOTMENT_GOOD_PICKLES, 0));
    EXPECT(Allotment_PackGoods(ALLOTMENT_GOOD_BERRY_JAM, 1));
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_FARM_JAM), 1);
}

TEST("Allotment: the right things in the right amounts make a recipe, and nothing's used up either way")
{
    static const struct { u8 goods[ALLOTMENT_MIX_MAX]; u8 result, recipe; } sCases[] =
    {
        {{ALLOTMENT_GOOD_FLOUR, ALLOTMENT_GOOD_FLOUR}, ALLOTMENT_MIX_LEARNT, ALLOTMENT_RECIPE_BREAD},
        {{ALLOTMENT_GOOD_FLOUR, ALLOTMENT_GOOD_PUMPKINS}, ALLOTMENT_MIX_LEARNT, ALLOTMENT_RECIPE_PUMPKIN_TART},
        {{ALLOTMENT_GOOD_STRAWBERRIES, ALLOTMENT_GOOD_STRAWBERRIES, ALLOTMENT_GOOD_STRAWBERRIES}, ALLOTMENT_MIX_LEARNT, ALLOTMENT_RECIPE_STRAWBERRY_JAM},
        {{ALLOTMENT_GOOD_SWEETCORN, ALLOTMENT_GOOD_FLOUR, ALLOTMENT_GOOD_SWEETCORN}, ALLOTMENT_MIX_LEARNT, ALLOTMENT_RECIPE_CORN_KUEH},
        {{ALLOTMENT_GOOD_TOMATOES, ALLOTMENT_GOOD_EGGANT_BERRIES, ALLOTMENT_GOOD_EGGANT_BERRIES}, ALLOTMENT_MIX_LEARNT, ALLOTMENT_RECIPE_SAMBAL},
        {{ALLOTMENT_GOOD_CARROTS, ALLOTMENT_GOOD_CABBAGES, ALLOTMENT_GOOD_CARROTS}, ALLOTMENT_MIX_KNOWN, ALLOTMENT_RECIPE_PICKLES},
        {{ALLOTMENT_GOOD_SWEETCORN, ALLOTMENT_GOOD_FLOUR}, ALLOTMENT_MIX_CLOSE, ALLOTMENT_RECIPE_NONE},
        {{ALLOTMENT_GOOD_FLOUR, ALLOTMENT_GOOD_FLOUR, ALLOTMENT_GOOD_FLOUR}, ALLOTMENT_MIX_CLOSE, ALLOTMENT_RECIPE_NONE},
        {{ALLOTMENT_GOOD_PAK_CHOI, ALLOTMENT_GOOD_STRAW}, ALLOTMENT_MIX_MISS, ALLOTMENT_RECIPE_NONE},
        {{ALLOTMENT_GOOD_STRAW, ALLOTMENT_GOOD_STRAW}, ALLOTMENT_MIX_MISS, ALLOTMENT_RECIPE_NONE}, // a basket takes four
        {{ALLOTMENT_GOOD_BREAD, ALLOTMENT_GOOD_BREAD}, ALLOTMENT_MIX_MISS, ALLOTMENT_RECIPE_NONE}, // toast is the baker's to teach
    };
    u32 i, j, count;
    struct Allotment *farm;

    for (i = 0; i < ARRAY_COUNT(sCases); i++)
    {
        u32 recipe = ALLOTMENT_RECIPE_NONE;

        farm = StartFarm();
        for (j = 1; j < ALLOTMENT_GOOD_COUNT; j++)
            farm->goods[j] = 3;
        for (count = 0; count < ALLOTMENT_MIX_MAX && sCases[i].goods[count] != ALLOTMENT_GOOD_NONE; count++)
            ;
        EXPECT_EQ(Allotment_MixGoods(sCases[i].goods, count, &recipe), sCases[i].result);
        if (sCases[i].result == ALLOTMENT_MIX_LEARNT)
        {
            EXPECT_EQ(Allotment_GetMixPlace(recipe), ALLOTMENT_MIX_NOWHERE); // no kitchen yet
            EXPECT(Allotment_KnowsRecipe(sCases[i].recipe));
            EXPECT_EQ(farm->recipesKnown, 1 << sCases[i].recipe);
            EXPECT_EQ(Allotment_MixGoods(sCases[i].goods, count, &recipe), ALLOTMENT_MIX_KNOWN);
            EXPECT_EQ(recipe, sCases[i].recipe);
        }
        else
        {
            EXPECT_EQ(farm->recipesKnown, 0);
        }
        for (j = 1; j < ALLOTMENT_GOOD_COUNT; j++)
            EXPECT_EQ(farm->goods[j], 3);
    }
}

TEST("Allotment: each stall teaches a partner its recipes, and a co-owner its best one")
{
    static const struct { u8 partner[2]; u8 best; } sCases[ALLOTMENT_STALL_COUNT] =
    {
        [ALLOTMENT_STALL_BAKERY]      = {{ALLOTMENT_RECIPE_BREAD, ALLOTMENT_RECIPE_KAYA_TOAST}, ALLOTMENT_RECIPE_PUMPKIN_TART},
        [ALLOTMENT_STALL_HONEY]       = {{ALLOTMENT_RECIPE_BERRY_JAM}, ALLOTMENT_RECIPE_STRAWBERRY_JAM},
        [ALLOTMENT_STALL_KUEH]        = {{ALLOTMENT_RECIPE_CORN_KUEH}, ALLOTMENT_RECIPE_PUMPKIN_KUEH},
        [ALLOTMENT_STALL_GREENGROCER] = {{ALLOTMENT_RECIPE_SAMBAL}, ALLOTMENT_RECIPE_RICE_DUMPLINGS},
    };
    u32 stall, i;
    struct Allotment *farm = StartFarm();

    for (stall = 0; stall < ALLOTMENT_STALL_COUNT; stall++)
    {
        EXPECT_EQ(Allotment_LearnFrom(stall), ALLOTMENT_RECIPE_NONE);
        farm->stakes[stall] = ALLOTMENT_STAKE_PARTNER;
        for (i = 0; i < 2 && sCases[stall].partner[i] != ALLOTMENT_RECIPE_NONE; i++)
            EXPECT_EQ(Allotment_LearnFrom(stall), sCases[stall].partner[i]);
        EXPECT_EQ(Allotment_LearnFrom(stall), ALLOTMENT_RECIPE_NONE);
        farm->stakes[stall] = ALLOTMENT_STAKE_CO_OWNER;
        if (sCases[stall].best != ALLOTMENT_RECIPE_NONE)
            EXPECT_EQ(Allotment_LearnFrom(stall), sCases[stall].best);
        EXPECT_EQ(Allotment_LearnFrom(stall), ALLOTMENT_RECIPE_NONE);
    }
    farm->terraces = 1; // rice flour only needs rice
    for (i = 1; i < ALLOTMENT_RECIPE_FEED; i++)
        EXPECT(Allotment_KnowsRecipe(i)); // so there's somebody to teach every one of them. The rest are Deng's: test/ranch.c
}

TEST("Allotment: a partner pays ¥2,000 and a co-owner ¥8,000 more, and that's all there is to buy")
{
    u32 stall = 0, i;
    struct Allotment *farm;

    for (i = 0; i < ALLOTMENT_STALL_COUNT; i++)
        PARAMETRIZE { stall = i; }
    farm = StartFarm();
    SetMoney(&gSaveBlock1Ptr->money, 1999);
    EXPECT_EQ(Allotment_BuyInto(stall), ALLOTMENT_BUY_NO_MONEY);
    EXPECT_EQ(farm->stakes[stall], ALLOTMENT_STAKE_NONE);
    SetMoney(&gSaveBlock1Ptr->money, 9999);
    EXPECT_EQ(Allotment_BuyInto(stall), ALLOTMENT_BUY_DONE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 7999);
    EXPECT_EQ(Allotment_BuyInto(stall), ALLOTMENT_BUY_NO_MONEY);
    SetMoney(&gSaveBlock1Ptr->money, 8000);
    EXPECT_EQ(Allotment_BuyInto(stall), ALLOTMENT_BUY_DONE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
    SetMoney(&gSaveBlock1Ptr->money, 50000);
    EXPECT_EQ(Allotment_BuyInto(stall), ALLOTMENT_BUY_NO_MONEY);
    EXPECT_EQ(farm->stakes[stall], ALLOTMENT_STAKE_CO_OWNER);
    for (i = 0; i < ALLOTMENT_STALL_COUNT; i++)
    {
        if (i != stall)
            EXPECT_EQ(farm->stakes[i], ALLOTMENT_STAKE_NONE);
    }
}

TEST("Allotment: a stall pays its partners a tenth more, and no other stall does")
{
    struct Allotment *farm = StartFarm();
    u32 day;

    EXPECT_EQ(Allotment_GetStallPrice(ALLOTMENT_GOOD_VEG_BOX, ALLOTMENT_BUYER_GREENGROCER, 0), 470);
    EXPECT_EQ(Allotment_GetStallPrice(ALLOTMENT_GOOD_BREAD, ALLOTMENT_BUYER_BAKER, 0), 236);
    farm->stakes[ALLOTMENT_STALL_GREENGROCER] = ALLOTMENT_STAKE_PARTNER;
    EXPECT_EQ(Allotment_GetStallPrice(ALLOTMENT_GOOD_VEG_BOX, ALLOTMENT_BUYER_GREENGROCER, 0), 517);
    EXPECT_EQ(Allotment_GetStallPrice(ALLOTMENT_GOOD_BREAD, ALLOTMENT_BUYER_BAKER, 0), 236);
    farm->stakes[ALLOTMENT_STALL_BAKERY] = ALLOTMENT_STAKE_CO_OWNER;
    EXPECT_EQ(Allotment_GetStallPrice(ALLOTMENT_GOOD_BREAD, ALLOTMENT_BUYER_BAKER, 0), 259);
    EXPECT_EQ(Allotment_GetStallPrice(ALLOTMENT_GOOD_BREAD, ALLOTMENT_BUYER_MERCHANT, 0), 107);
    EXPECT_EQ(Allotment_GetStallPrice(ALLOTMENT_GOOD_STRAW, ALLOTMENT_BUYER_FLORIST, 0), 20);
    for (day = 0; day < 50; day++) // only crops are ever in demand
        EXPECT_EQ(Allotment_GetStallPrice(ALLOTMENT_GOOD_BREAD, ALLOTMENT_BUYER_BAKER, day), 259);
}

TEST("Allotment: the greengrocer's partner pays a tenth less for seeds, and nobody else's does")
{
    u32 stall, paid;
    struct Allotment *farm;

    PARAMETRIZE { stall = ALLOTMENT_STALL_GREENGROCER; paid = 108; }
    PARAMETRIZE { stall = ALLOTMENT_STALL_BAKERY; paid = 120; }
    farm = StartFarm();
    farm->stakes[stall] = ALLOTMENT_STAKE_PARTNER;
    SetMoney(&gSaveBlock1Ptr->money, 1000);
    gSpecialVar_0x8004 = ALLOTMENT_BUYER_GREENGROCER;
    gSpecialVar_Result = ALLOTMENT_GOOD_WHEAT;
    Allotment_BuySeeds();
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 1000 - paid);
}

TEST("Allotment: a co-owner's cut is put by after each market, and only then")
{
    u32 day, market, before;
    struct Allotment *farm = StartFarm();

    FakeRtc_ForwardTimeTo(12, 0, 0);
    DoTimeBasedEvents();
    farm->stakes[ALLOTMENT_STALL_BAKERY] = ALLOTMENT_STAKE_CO_OWNER;
    farm->stakes[ALLOTMENT_STALL_HONEY] = ALLOTMENT_STAKE_PARTNER;
    for (day = 0; day < 14; day++)
    {
        RtcCalcLocalTime();
        market = (GetDayOfWeek() == WEEKDAY_WED || GetDayOfWeek() == WEEKDAY_SAT);
        farm->takings[ALLOTMENT_STALL_BAKERY] = 0;
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
        DoTimeBasedEvents();
        if (market)
            EXPECT(farm->takings[ALLOTMENT_STALL_BAKERY] >= 800 && farm->takings[ALLOTMENT_STALL_BAKERY] <= 1200); // a tenth of ¥10,000, give or take a fifth
        else
            EXPECT_EQ(farm->takings[ALLOTMENT_STALL_BAKERY], 0);
        EXPECT_EQ(farm->takings[ALLOTMENT_STALL_HONEY], 0);
    }

    farm->takings[ALLOTMENT_STALL_BAKERY] = 950;
    SetMoney(&gSaveBlock1Ptr->money, 100);
    gSpecialVar_0x8004 = ALLOTMENT_STALL_BAKERY;
    Allotment_CollectCut();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 1050);
    Allotment_CollectCut();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 1050);

    // a week away is two markets, and a month is no more than four
    before = farm->takings[ALLOTMENT_STALL_BAKERY];
    FakeRtc_AdvanceTimeBy(7, 0, 0, 0);
    DoTimeBasedEvents();
    EXPECT(farm->takings[ALLOTMENT_STALL_BAKERY] >= before + 1600 && farm->takings[ALLOTMENT_STALL_BAKERY] <= before + 2400);
    FakeRtc_AdvanceTimeBy(60, 0, 0, 0);
    DoTimeBasedEvents();
    EXPECT(farm->takings[ALLOTMENT_STALL_BAKERY] >= 3200 && farm->takings[ALLOTMENT_STALL_BAKERY] <= 4000);
}

// ---------------------------------------------------------------- Grand Table

// The player walks into town on a market day, `count` times
static void ComeToMarkets(u32 count)
{
    for (; count != 0; count--)
    {
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
        DoTimeBasedEvents();
        Allotment_ComeToMarket();
    }
}

// A farm with the tycoon's stall on the green for the first time, after this answer to his offer
static struct Allotment *MeetTycoon(u32 contract)
{
    struct Allotment *farm = StartFarm();

    Allotment_DebugEmptyStore();
    farm->act = ALLOTMENT_ACT_OFFER;
    farm->markets = 4;
    Allotment_SetContract(contract);
    ComeToMarkets(1);
    return farm;
}

static u32 GetTycoonPrice(u32 good)
{
    return Allotment_GetStallPrice(good, ALLOTMENT_BUYER_TYCOON, 0);
}

TEST("Allotment: the tycoon comes at the fourth market, once the player's a partner in two stalls")
{
    u32 partners = 0, markets = 0, act = 0;
    struct Allotment *farm;

    PARAMETRIZE { partners = 2; markets = 3; act = ALLOTMENT_ACT_NONE; }
    PARAMETRIZE { partners = 2; markets = 4; act = ALLOTMENT_ACT_OFFER; }
    PARAMETRIZE { partners = 1; markets = 9; act = ALLOTMENT_ACT_NONE; }
    PARAMETRIZE { partners = 4; markets = 4; act = ALLOTMENT_ACT_OFFER; }
    farm = StartFarm();
    memset(farm->stakes, ALLOTMENT_STAKE_NONE, sizeof(farm->stakes));
    memset(farm->stakes, ALLOTMENT_STAKE_PARTNER, partners);
    ComeToMarkets(markets);
    EXPECT_EQ((u32)farm->act, act);
    if (partners == 1) // and then at the next one
    {
        farm->stakes[ALLOTMENT_STALL_KUEH] = ALLOTMENT_STAKE_PARTNER;
        ComeToMarkets(1);
        EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_OFFER);
    }
}

TEST("Allotment: a market counts once, however often the player comes back to town that day")
{
    u32 i;
    struct Allotment *farm = StartFarm();

    memset(farm->stakes, ALLOTMENT_STAKE_CO_OWNER, sizeof(farm->stakes));
    ComeToMarkets(1);
    for (i = 0; i < 10; i++)
        Allotment_ComeToMarket();
    EXPECT_EQ((u32)farm->markets, 1);
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_NONE);
}

TEST("Allotment: an old save with stakes in the stalls meets the tycoon at its first market, with every stake or only two")
{
    u32 stakes = 0, partners = 0;
    struct Allotment *farm;

    PARAMETRIZE { stakes = ALLOTMENT_STAKE_PARTNER; partners = 2; }
    PARAMETRIZE { stakes = ALLOTMENT_STAKE_CO_OWNER; partners = ALLOTMENT_STALL_COUNT; }
    farm = StartFarm();
    memset(&farm->lastMarket, 0, sizeof(*farm) - offsetof(struct Allotment, lastMarket));
    memset(farm->stakes, 0, sizeof(farm->stakes));
    memset(farm->stakes, stakes, partners);
    farm->earned = 50000;
    ComeToMarkets(1);
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_OFFER);
    EXPECT_EQ((u32)farm->contract, ALLOTMENT_CONTRACT_NONE);
    EXPECT_EQ(farm->grip, 0);
    Allotment_SetContract(ALLOTMENT_CONTRACT_REFUSED);
    ComeToMarkets(1);
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_UNDERCUT);
}

TEST("Allotment: the tycoon waits for an answer, then trades from the next market, whatever it was")
{
    u32 contract = 0;
    struct Allotment *farm;

    PARAMETRIZE { contract = ALLOTMENT_CONTRACT_REFUSED; }
    PARAMETRIZE { contract = ALLOTMENT_CONTRACT_SIGNED; }
    farm = StartFarm();
    farm->act = ALLOTMENT_ACT_OFFER;
    ComeToMarkets(5);
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_OFFER);
    EXPECT_EQ(farm->grip, 0);
    Allotment_SetContract(contract);
    ComeToMarkets(1);
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_UNDERCUT);
    EXPECT_EQ(farm->grip, 8);
}

TEST("Allotment: the squeeze starts at the fourth market for a player who refused, and the fifth for one who signed")
{
    u32 contract = 0, markets = 0;
    struct Allotment *farm;

    PARAMETRIZE { contract = ALLOTMENT_CONTRACT_REFUSED; markets = 4; }
    PARAMETRIZE { contract = ALLOTMENT_CONTRACT_SIGNED; markets = 5; }
    farm = MeetTycoon(contract);
    ComeToMarkets(markets - 2);
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_UNDERCUT);
    EXPECT(Allotment_IsPaidWell());
    ComeToMarkets(1);
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_SQUEEZE);
    EXPECT_EQ(Allotment_IsPaidWell(), contract != ALLOTMENT_CONTRACT_SIGNED);
    ComeToMarkets(20); // and he doesn't go away by himself, or forget how long it's been
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_SQUEEZE);
    EXPECT_EQ(Allotment_IsPaidWell(), contract != ALLOTMENT_CONTRACT_SIGNED);
}

TEST("Allotment: the contract pays a quarter above full price, and a fifth under it after four markets")
{
    u32 good;
    struct Allotment *farm = MeetTycoon(ALLOTMENT_CONTRACT_SIGNED);

    EXPECT_EQ(GetTycoonPrice(ALLOTMENT_GOOD_PUMPKINS), 300);
    EXPECT_EQ(GetTycoonPrice(ALLOTMENT_GOOD_CARROTS), 50);
    ComeToMarkets(3);
    EXPECT_EQ(GetTycoonPrice(ALLOTMENT_GOOD_PUMPKINS), 300);
    ComeToMarkets(1);
    EXPECT_EQ(GetTycoonPrice(ALLOTMENT_GOOD_PUMPKINS), 192);
    EXPECT_EQ(GetTycoonPrice(ALLOTMENT_GOOD_CARROTS), 32);
    for (good = 1; good < ALLOTMENT_CROP_COUNT; good++) // whatever's in demand
    {
        u32 day;

        for (day = 0; day < 30; day++)
            EXPECT_EQ(Allotment_GetStallPrice(good, ALLOTMENT_BUYER_TYCOON, day), GetTycoonPrice(good));
    }
    EXPECT_EQ((u32)farm->contract, ALLOTMENT_CONTRACT_SIGNED);
}

TEST("Allotment: the tycoon takes 30 of each crop a market at one price, nothing else, and only with a contract")
{
    u32 price;
    struct Allotment *farm = MeetTycoon(ALLOTMENT_CONTRACT_SIGNED);

    price = GetTycoonPrice(ALLOTMENT_GOOD_CARROTS);
    farm->goods[ALLOTMENT_GOOD_CARROTS] = 48;
    farm->goods[ALLOTMENT_GOOD_WHEAT] = 48;
    farm->goods[ALLOTMENT_GOOD_BREAD] = 10;
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_TYCOON, 20), 20 * price);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_TYCOON, 20), 10 * price);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_TYCOON, 1), 0);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS], 18);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_WHEAT, ALLOTMENT_BUYER_TYCOON, 30), 30 * GetTycoonPrice(ALLOTMENT_GOOD_WHEAT));
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_BREAD, ALLOTMENT_BUYER_TYCOON, 10), 0);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_BREAD], 10);

    ComeToMarkets(1);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_TYCOON, 5), 5 * price);
    Allotment_SetContract(ALLOTMENT_CONTRACT_ENDED);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_TYCOON, 5), 0);
    Allotment_SetContract(ALLOTMENT_CONTRACT_REFUSED);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_TYCOON, 5), 0);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS], 13);
}

TEST("Allotment: what the tycoon buys doesn't fill up the stalls, and the other way round")
{
    u32 before;
    struct Allotment *farm = MeetTycoon(ALLOTMENT_CONTRACT_SIGNED);

    farm->goods[ALLOTMENT_GOOD_EGGANT_BERRIES] = 48;
    before = Allotment_GetSalePrice(ALLOTMENT_GOOD_EGGANT_BERRIES, ALLOTMENT_BUYER_GREENGROCER, 10);
    Allotment_Sell(ALLOTMENT_GOOD_EGGANT_BERRIES, ALLOTMENT_BUYER_TYCOON, 30);
    farm->grip = 0;
    EXPECT_EQ(Allotment_GetSalePrice(ALLOTMENT_GOOD_EGGANT_BERRIES, ALLOTMENT_BUYER_GREENGROCER, 10), before);

    farm = MeetTycoon(ALLOTMENT_CONTRACT_SIGNED);
    farm->goods[ALLOTMENT_GOOD_EGGANT_BERRIES] = 48;
    Allotment_Sell(ALLOTMENT_GOOD_EGGANT_BERRIES, ALLOTMENT_BUYER_GREENGROCER, 18);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_EGGANT_BERRIES, ALLOTMENT_BUYER_TYCOON, 30), 30 * GetTycoonPrice(ALLOTMENT_GOOD_EGGANT_BERRIES));
}

TEST("Allotment: a player who's refused gets a tenth more from every stall until the tycoon's gone, and nobody else does")
{
    u32 contract = 0, price = 0;
    struct Allotment *farm;

    PARAMETRIZE { contract = ALLOTMENT_CONTRACT_REFUSED; price = 517; }
    PARAMETRIZE { contract = ALLOTMENT_CONTRACT_SIGNED; price = 470; }
    PARAMETRIZE { contract = ALLOTMENT_CONTRACT_ENDED; price = 470; }
    farm = StartFarm();
    farm->act = ALLOTMENT_ACT_OFFER;
    Allotment_SetContract(contract);
    EXPECT_EQ(Allotment_GetStallPrice(ALLOTMENT_GOOD_VEG_BOX, ALLOTMENT_BUYER_GREENGROCER, 0), 470); // not until he's trading
    ComeToMarkets(1);
    EXPECT_EQ(Allotment_GetStallPrice(ALLOTMENT_GOOD_VEG_BOX, ALLOTMENT_BUYER_GREENGROCER, 0), price);
    EXPECT_EQ(Allotment_GetStallPrice(ALLOTMENT_GOOD_VEG_BOX, ALLOTMENT_BUYER_MERCHANT, 0), 235);
    Allotment_BeatTycoon();
    EXPECT_EQ(Allotment_GetStallPrice(ALLOTMENT_GOOD_VEG_BOX, ALLOTMENT_BUYER_GREENGROCER, 0), 470);
}

TEST("Allotment: chats and gifts count for half while the player's signed, and hearts never drop")
{
    u32 i, before, whole, half;
    struct Allotment *farm = MeetTycoon(ALLOTMENT_CONTRACT_REFUSED);

    farm->goods[ALLOTMENT_GOOD_PAK_CHOI] = 48;
    before = farm->friendship[ALLOTMENT_RESIDENT_SENG];
    gSpecialVar_0x8004 = ALLOTMENT_RESIDENT_SENG;
    for (i = 0; i < 4; i++)
    {
        Allotment_Chat();
        Allotment_Give(ALLOTMENT_RESIDENT_SENG, ALLOTMENT_GOOD_PAK_CHOI);
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
        DoTimeBasedEvents();
    }
    whole = farm->friendship[ALLOTMENT_RESIDENT_SENG] - before;
    before += whole;
    Allotment_SetContract(ALLOTMENT_CONTRACT_SIGNED);
    EXPECT_EQ(farm->friendship[ALLOTMENT_RESIDENT_SENG], before);
    for (i = 0; i < 4; i++)
    {
        Allotment_Chat();
        Allotment_Give(ALLOTMENT_RESIDENT_SENG, ALLOTMENT_GOOD_PAK_CHOI);
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
        DoTimeBasedEvents();
    }
    half = farm->friendship[ALLOTMENT_RESIDENT_SENG] - before;
    EXPECT_EQ(half * 2, whole);
    Allotment_SetContract(ALLOTMENT_CONTRACT_ENDED); // and back to whole ones
    before += half;
    Allotment_Chat();
    EXPECT_GT(farm->friendship[ALLOTMENT_RESIDENT_SENG], before);
}

TEST("Allotment: his grip goes up with markets and what he's sold, and down with sales, orders and co-owners")
{
    struct Allotment *farm = MeetTycoon(ALLOTMENT_CONTRACT_SIGNED);

    farm->goods[ALLOTMENT_GOOD_CARROTS] = 48;
    farm->goods[ALLOTMENT_GOOD_CABBAGES] = 48;
    SetMoney(&gSaveBlock1Ptr->money, 50000);
    EXPECT_EQ(farm->grip, 8);
    ComeToMarkets(1);
    EXPECT_EQ(farm->grip, 16);
    Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_TYCOON, 2);
    EXPECT_EQ(farm->grip, 16);
    Allotment_Sell(ALLOTMENT_GOOD_CABBAGES, ALLOTMENT_BUYER_TYCOON, 1); // three of anything
    EXPECT_EQ(farm->grip, 17);
    Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_TYCOON, 10);
    EXPECT_EQ(farm->grip, 20);
    Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_GREENGROCER, 8);
    EXPECT_EQ(farm->grip, 18);
    Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_GREENGROCER, 1);
    EXPECT_EQ(farm->grip, 17);
    Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_MERCHANT, 9); // not a stall on the green
    EXPECT_EQ(farm->grip, 17);
    farm->orders[0] = (struct AllotmentOrder){.resident = ALLOTMENT_RESIDENT_CARVER, .good = ALLOTMENT_GOOD_CABBAGES, .count = 4, .daysLeft = 3};
    Allotment_FillOrder(ALLOTMENT_RESIDENT_CARVER);
    EXPECT_EQ(farm->grip, 12);
    memset(farm->stakes, ALLOTMENT_STAKE_NONE, sizeof(farm->stakes));
    Allotment_BuyInto(ALLOTMENT_STALL_BAKERY);
    EXPECT_EQ(farm->grip, 12);
    Allotment_BuyInto(ALLOTMENT_STALL_BAKERY);
    EXPECT_EQ(farm->grip, 2);
    Allotment_BuyInto(ALLOTMENT_STALL_HONEY);
    Allotment_BuyInto(ALLOTMENT_STALL_HONEY);
    EXPECT_EQ(farm->grip, 0);
    ComeToMarkets(30);
    EXPECT_EQ(farm->grip, ALLOTMENT_GRIP_MAX);
}

TEST("Allotment: sales to the stalls take at most 3 a day off his grip, in one go or in many, and orders still count in full")
{
    u32 i, j, each = 0;
    struct Allotment saved, *farm;

    PARAMETRIZE { each = 48; }
    PARAMETRIZE { each = 4; }
    PARAMETRIZE { each = 1; }
    farm = MeetTycoon(ALLOTMENT_CONTRACT_REFUSED);
    for (i = 0; i < 2; i++) // the next market starts again
    {
        farm->grip = 60;
        farm->goods[ALLOTMENT_GOOD_CARROTS] = farm->goods[ALLOTMENT_GOOD_WHEAT] = farm->goods[ALLOTMENT_GOOD_STRAWBERRIES] = 48;
        farm->goods[ALLOTMENT_GOOD_CABBAGES] = 8;
        for (j = 0; j < 48; j += each)
            Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_GREENGROCER, each);
        EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS], 0);
        EXPECT_EQ(farm->grip, 57);

        // Another stall, after saving, coming back, and all of it again
        saved = *farm;
        memset(farm, 0, sizeof(*farm));
        *farm = saved;
        Allotment_ComeToMarket();
        DoTimeBasedEvents();
        Allotment_Sell(ALLOTMENT_GOOD_WHEAT, ALLOTMENT_BUYER_BAKER, 48);
        EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_WHEAT], 0);
        EXPECT_EQ(farm->grip, 57);

        farm->orders[0] = (struct AllotmentOrder){.resident = ALLOTMENT_RESIDENT_CARVER, .good = ALLOTMENT_GOOD_CABBAGES, .count = 4, .daysLeft = 3};
        Allotment_FillOrder(ALLOTMENT_RESIDENT_CARVER);
        EXPECT_EQ(farm->grip, 52);
        Allotment_Sell(ALLOTMENT_GOOD_STRAWBERRIES, ALLOTMENT_BUYER_GREENGROCER, 48);
        EXPECT_EQ(farm->grip, 52);
        ComeToMarkets(1);
        EXPECT_EQ(farm->grip, 60);
    }
}

TEST("Allotment: what he's sold still counts in full on a day the stalls have bought all that matters")
{
    struct Allotment *farm = MeetTycoon(ALLOTMENT_CONTRACT_SIGNED);

    farm->grip = 40;
    farm->goods[ALLOTMENT_GOOD_CARROTS] = farm->goods[ALLOTMENT_GOOD_WHEAT] = 48;
    Allotment_Sell(ALLOTMENT_GOOD_WHEAT, ALLOTMENT_BUYER_BAKER, 30);
    EXPECT_EQ(farm->grip, 37);
    Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_TYCOON, 30);
    EXPECT_EQ(farm->grip, 47);
    Allotment_Sell(ALLOTMENT_GOOD_WHEAT, ALLOTMENT_BUYER_BAKER, 18);
    EXPECT_EQ(farm->grip, 47);
}

TEST("Allotment: a player who refuses and sells plenty feels the first band at the fifth market, and orders bring it down")
{
    u32 i;
    struct Allotment *farm = MeetTycoon(ALLOTMENT_CONTRACT_REFUSED);

    for (i = 1; i <= 5; i++)
    {
        EXPECT_EQ(Allotment_GetGripBand(), i < 5 ? ALLOTMENT_GRIP_NONE : ALLOTMENT_GRIP_FEWER);
        farm->goods[ALLOTMENT_GOOD_CARROTS] = 48;
        Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_GREENGROCER, 48);
        if (i < 5)
            ComeToMarkets(1);
    }
    farm->goods[ALLOTMENT_GOOD_CABBAGES] = 4;
    farm->orders[0] = (struct AllotmentOrder){.resident = ALLOTMENT_RESIDENT_CARVER, .good = ALLOTMENT_GOOD_CABBAGES, .count = 4, .daysLeft = 3};
    Allotment_FillOrder(ALLOTMENT_RESIDENT_CARVER);
    EXPECT_EQ(Allotment_GetGripBand(), ALLOTMENT_GRIP_NONE);
}

TEST("Allotment: his grip doesn't move while the player's away, or when he isn't trading")
{
    u32 act = 0;
    struct Allotment *farm;

    PARAMETRIZE { act = ALLOTMENT_ACT_SQUEEZE; }
    PARAMETRIZE { act = ALLOTMENT_ACT_NONE; }
    PARAMETRIZE { act = ALLOTMENT_ACT_OFFER; }
    PARAMETRIZE { act = ALLOTMENT_ACT_OVER; }
    farm = MeetTycoon(ALLOTMENT_CONTRACT_REFUSED);
    farm->act = act;
    farm->grip = 40;
    FakeRtc_AdvanceTimeBy(60, 0, 0, 0);
    DoTimeBasedEvents();
    EXPECT_EQ(farm->grip, 40);
    EXPECT_EQ((u32)farm->act, act);
    if (act == ALLOTMENT_ACT_SQUEEZE)
        return;
    farm->goods[ALLOTMENT_GOOD_CARROTS] = 48;
    Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_GREENGROCER, 30);
    EXPECT_EQ(farm->grip, 40);
    EXPECT_EQ(Allotment_GetGripBand(), ALLOTMENT_GRIP_NONE);
}

TEST("Allotment: each band of his grip, and what it does to the stalls and to a co-owner's cut")
{
    static const struct { u8 grip, band, fullPrice, cut, kuehCut; } sBands[] =
    {
        {0, ALLOTMENT_GRIP_NONE, 15, 100, 100}, {24, ALLOTMENT_GRIP_NONE, 15, 100, 100},
        {25, ALLOTMENT_GRIP_FEWER, 10, 100, 100}, {49, ALLOTMENT_GRIP_FEWER, 10, 100, 100},
        {50, ALLOTMENT_GRIP_SHUT, 10, 50, 0}, {74, ALLOTMENT_GRIP_SHUT, 10, 50, 0},
        {75, ALLOTMENT_GRIP_DIRE, 10, 50, 0}, {100, ALLOTMENT_GRIP_DIRE, 10, 50, 0},
    };
    u32 i, j = 0, whole, kueh;
    struct Allotment *farm;

    for (i = 0; i < ARRAY_COUNT(sBands); i++)
        PARAMETRIZE { j = i; }
    farm = MeetTycoon(ALLOTMENT_CONTRACT_REFUSED);
    farm->grip = 0;
    whole = Allotment_GetCut(ALLOTMENT_STALL_BAKERY, 10);
    kueh = Allotment_GetCut(ALLOTMENT_STALL_KUEH, 10);
    farm->grip = sBands[j].grip;
    EXPECT_EQ(Allotment_GetGripBand(), sBands[j].band);
    EXPECT_EQ(Allotment_GetFullPriceCount(ALLOTMENT_BUYER_GREENGROCER), sBands[j].fullPrice);
    EXPECT_EQ(Allotment_GetFullPriceCount(ALLOTMENT_BUYER_TYCOON), 30);
    EXPECT_EQ(Allotment_GetCut(ALLOTMENT_STALL_BAKERY, 10), whole * sBands[j].cut / 100);
    EXPECT_EQ(Allotment_GetCut(ALLOTMENT_STALL_KUEH, 10), kueh * sBands[j].kuehCut / 100);
    Allotment_BeatTycoon(); // it all comes back
    EXPECT_EQ(Allotment_GetGripBand(), ALLOTMENT_GRIP_NONE);
    EXPECT_EQ(Allotment_GetFullPriceCount(ALLOTMENT_BUYER_GREENGROCER), 15);
    EXPECT_EQ(Allotment_GetCut(ALLOTMENT_STALL_KUEH, 10), kueh);
}

TEST("Allotment: co-owners are still paid for markets they sleep through, by his grip when they left")
{
    u32 grip = 0, least = 0, most = 0;
    struct Allotment *farm;

    PARAMETRIZE { grip = 0;  least = 1600; most = 2400; }
    PARAMETRIZE { grip = 60; least = 800;  most = 1200; }
    farm = MeetTycoon(ALLOTMENT_CONTRACT_REFUSED);
    farm->stakes[ALLOTMENT_STALL_BAKERY] = ALLOTMENT_STAKE_CO_OWNER;
    farm->stakes[ALLOTMENT_STALL_KUEH] = ALLOTMENT_STAKE_CO_OWNER;
    farm->grip = grip;
    farm->takings[ALLOTMENT_STALL_BAKERY] = farm->takings[ALLOTMENT_STALL_KUEH] = 0;
    FakeRtc_AdvanceTimeBy(7, 0, 0, 0);
    DoTimeBasedEvents();
    EXPECT(farm->takings[ALLOTMENT_STALL_BAKERY] >= least && farm->takings[ALLOTMENT_STALL_BAKERY] <= most);
    EXPECT_EQ(farm->takings[ALLOTMENT_STALL_KUEH] == 0, grip != 0);
    EXPECT_EQ(farm->grip, grip);
}

TEST("Allotment: everybody has one thing to say about him, and another when it's dire, the contract changes or he's gone")
{
    u32 i;
    struct Allotment *farm = StartFarm();

    EXPECT_EQ(Allotment_TakeOpinion(ALLOTMENT_RESIDENT_SENG), ALLOTMENT_OPINION_NONE);
    farm = MeetTycoon(ALLOTMENT_CONTRACT_SIGNED);
    for (i = 0; i < ALLOTMENT_RESIDENT_COUNT; i++)
    {
        EXPECT_EQ(Allotment_TakeOpinion(i), ALLOTMENT_OPINION_FIRST);
        EXPECT_EQ(Allotment_TakeOpinion(i), ALLOTMENT_OPINION_NONE);
    }
    Allotment_SetContract(ALLOTMENT_CONTRACT_ENDED);
    EXPECT_EQ(Allotment_TakeOpinion(ALLOTMENT_RESIDENT_BAKER), ALLOTMENT_OPINION_FIRST);
    farm->grip = 75;
    for (i = 0; i < ALLOTMENT_RESIDENT_COUNT; i++)
        EXPECT_EQ(Allotment_TakeOpinion(i), ALLOTMENT_OPINION_DIRE);
    farm->grip = 10;
    EXPECT_EQ(Allotment_TakeOpinion(ALLOTMENT_RESIDENT_BAKER), ALLOTMENT_OPINION_NONE);
    Allotment_BeatTycoon();
    for (i = 0; i < ALLOTMENT_RESIDENT_COUNT; i++)
    {
        EXPECT_EQ(Allotment_TakeOpinion(i), ALLOTMENT_OPINION_AFTER);
        EXPECT_EQ(Allotment_TakeOpinion(i), ALLOTMENT_OPINION_NONE);
    }
}

TEST("Allotment: both routes lead to the Co-op: the evidence, and three favours from a player who signed")
{
    static const struct { u8 resident, good, count; u16 pays; } sWanted[] =
    {
        {ALLOTMENT_RESIDENT_BAKER, ALLOTMENT_GOOD_WHEAT, 24, 24 * 35},
        {ALLOTMENT_RESIDENT_BEEKEEPER, ALLOTMENT_GOOD_STRAWBERRIES, 16, 16 * 65},
        {ALLOTMENT_RESIDENT_FAMILY, ALLOTMENT_GOOD_CARROTS, 20, 20 * 40},
    };
    u32 i, contract = 0;
    struct Allotment *farm;

    PARAMETRIZE { contract = ALLOTMENT_CONTRACT_REFUSED; }
    PARAMETRIZE { contract = ALLOTMENT_CONTRACT_SIGNED; }
    farm = MeetTycoon(contract);
    EXPECT_EQ(Allotment_GetNextStep(), ALLOTMENT_STEP_NONE);
    ComeToMarkets(4);
    EXPECT_EQ(Allotment_GetNextStep(), ALLOTMENT_STEP_FIND_OUT);
    Allotment_AgreeCoOp(); // not yet
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_SQUEEZE);
    gSpecialVar_0x8005 = ALLOTMENT_EVIDENCE_TOLD;
    Allotment_FindEvidence();
    EXPECT_EQ(Allotment_GetNextStep(), ALLOTMENT_STEP_AIRPORT);
    gSpecialVar_0x8005 = ALLOTMENT_EVIDENCE_SEEN;
    Allotment_FindEvidence();
    gSpecialVar_0x8005 = ALLOTMENT_EVIDENCE_TOLD;
    Allotment_FindEvidence();
    EXPECT_EQ((u32)farm->evidence, ALLOTMENT_EVIDENCE_SEEN);
    if (contract == ALLOTMENT_CONTRACT_SIGNED)
    {
        EXPECT_EQ(Allotment_GetNextStep(), ALLOTMENT_STEP_CONTRACT);
        for (i = 0; i < ARRAY_COUNT(sWanted); i++) // nobody wants anything while they're still signed
            EXPECT(!Allotment_DoFavour(sWanted[i].resident));
        Allotment_SetContract(ALLOTMENT_CONTRACT_ENDED);
        EXPECT(!Allotment_DoFavour(ALLOTMENT_RESIDENT_SENG));
        for (i = 0; i < ARRAY_COUNT(sWanted); i++)
        {
            EXPECT_EQ(Allotment_GetNextStep(), ALLOTMENT_STEP_FAVOURS);
            farm->grip = 50;
            farm->goods[sWanted[i].good] = sWanted[i].count - 1;
            EXPECT(!Allotment_DoFavour(sWanted[i].resident));
            farm->goods[sWanted[i].good] = sWanted[i].count + 1;
            SetMoney(&gSaveBlock1Ptr->money, 0);
            EXPECT(Allotment_DoFavour(sWanted[i].resident));
            EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), sWanted[i].pays);
            EXPECT_EQ(farm->goods[sWanted[i].good], 1);
            EXPECT_EQ(farm->grip, 45);
            EXPECT(!Allotment_DoFavour(sWanted[i].resident));
        }
    }
    EXPECT_EQ(Allotment_GetNextStep(), ALLOTMENT_STEP_READY);
    Allotment_AgreeCoOp();
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_CO_OP);
    EXPECT_EQ(Allotment_GetNextStep(), ALLOTMENT_STEP_CO_OP);
}

TEST("Allotment: every favour fits a store with no barn")
{
    u32 i;
    struct Allotment *farm = MeetTycoon(ALLOTMENT_CONTRACT_ENDED);

    EXPECT_EQ((u32)farm->upgrades, 0);
    for (i = 1; i < ALLOTMENT_CROP_COUNT; i++)
        Allotment_AddGoods(i, 99);
    EXPECT(Allotment_DoFavour(ALLOTMENT_RESIDENT_BAKER));
    EXPECT(Allotment_DoFavour(ALLOTMENT_RESIDENT_BEEKEEPER));
    EXPECT(Allotment_DoFavour(ALLOTMENT_RESIDENT_FAMILY));
}

TEST("Allotment: the Co-op outsells him with 20 goods in a day, from any of the stalls, and he'll fight from then on")
{
    struct Allotment *farm = MeetTycoon(ALLOTMENT_CONTRACT_REFUSED);

    Allotment_DebugFillStore();
    farm->act = ALLOTMENT_ACT_SQUEEZE;
    farm->evidence = ALLOTMENT_EVIDENCE_SEEN;
    Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_GREENGROCER, 12); // before the Co-op's day
    Allotment_AgreeCoOp();
    EXPECT(!Allotment_IsCoOpDay());
    ComeToMarkets(1);
    EXPECT(Allotment_IsCoOpDay());
    Allotment_Sell(ALLOTMENT_GOOD_WHEAT, ALLOTMENT_BUYER_BAKER, 10);
    Allotment_Sell(ALLOTMENT_GOOD_STRAWBERRIES, ALLOTMENT_BUYER_HONEY, 9);
    EXPECT(!Allotment_TryOutsell());
    Allotment_Sell(ALLOTMENT_GOOD_PAK_CHOI, ALLOTMENT_BUYER_MERCHANT, 9); // not one of them
    EXPECT(!Allotment_TryOutsell());
    Allotment_Sell(ALLOTMENT_GOOD_CABBAGES, ALLOTMENT_BUYER_GREENGROCER, 1);
    EXPECT(Allotment_TryOutsell());
    EXPECT(!Allotment_TryOutsell());
    ComeToMarkets(1); // he's beaten the player, say
    EXPECT_EQ((u32)farm->outsold, TRUE);
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_CO_OP);
}

TEST("Allotment: beating the tycoon puts the market right, and he doesn't come back")
{
    struct Allotment *farm = MeetTycoon(ALLOTMENT_CONTRACT_REFUSED);

    memset(farm->stakes, ALLOTMENT_STAKE_CO_OWNER, sizeof(farm->stakes));
    farm->act = ALLOTMENT_ACT_CO_OP;
    farm->grip = 90;
    Allotment_BeatTycoon();
    EXPECT_EQ(farm->grip, 0);
    ComeToMarkets(10);
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_OVER);
    EXPECT_EQ(farm->grip, 0);
    EXPECT_EQ(Allotment_GetNextStep(), ALLOTMENT_STEP_NONE);
    EXPECT_EQ(farm->stakes[ALLOTMENT_STALL_KUEH], ALLOTMENT_STAKE_CO_OWNER);
}

TEST("Allotment: the tycoon brings fewer, weaker Pokémon the lower his grip, and stronger ones with each badge")
{
    static const u8 sCounts[ALLOTMENT_GRIP_COUNT] = {3, 3, 4, 5};
    static const u8 sGripAt[ALLOTMENT_GRIP_COUNT] = {0, 25, 50, 75};
    static const u8 sAces[NUM_BADGES + 1] = {22, 22, 22, 27, 31, 36, 42, 47, 51};
    u32 i, band = 0, badges = 0, count, down;
    struct TrainerMon team[PARTY_SIZE];
    // Levels as in src/data/trainers.party, which isn't in the tests' ROM
    static const struct TrainerMon sParty[] =
    {
        {.species = SPECIES_SKWOVET, .lvl = 19}, {.species = SPECIES_MURKROW, .lvl = 19}, {.species = SPECIES_GIMMIGHOUL, .lvl = 20},
        {.species = SPECIES_GULPIN, .lvl = 20}, {.species = SPECIES_MEOWTH, .lvl = 22},
    };
    struct Trainer trainer = {.party = sParty, .partySize = ARRAY_COUNT(sParty)};
    struct Allotment *farm;

    for (i = 0; i < ALLOTMENT_GRIP_COUNT; i++)
        PARAMETRIZE { band = i; badges = 2; }
    for (i = 0; i <= NUM_BADGES; i++)
        PARAMETRIZE { band = ALLOTMENT_GRIP_DIRE; badges = i; }
    PARAMETRIZE { band = ALLOTMENT_GRIP_NONE; badges = NUM_BADGES; }
    farm = MeetTycoon(ALLOTMENT_CONTRACT_REFUSED);
    for (i = 0; i < NUM_BADGES; i++)
    {
        if (i < badges)
            FlagSet(FLAG_BADGE01_GET + i);
        else
            FlagClear(FLAG_BADGE01_GET + i);
    }
    farm->grip = sGripAt[band];
    count = Allotment_GetTycoonTeam(&trainer, team);
    down = (band == ALLOTMENT_GRIP_NONE) ? 2 : (band == ALLOTMENT_GRIP_FEWER);
    EXPECT_EQ(count, sCounts[band]);
    EXPECT_EQ(team[count - 1].lvl, sAces[badges] - down);
    EXPECT_EQ(team[count - 1].species, badges >= 4 ? SPECIES_PERSIAN : SPECIES_MEOWTH);
    for (i = 0; i < count; i++)
        EXPECT(team[i].lvl <= team[count - 1].lvl && team[i].lvl + 4 > team[count - 1].lvl);
    for (i = 0; i < NUM_BADGES; i++)
        FlagClear(FLAG_BADGE01_GET + i);
}

// ---------------------------------------------------------------- the cottage

// 'd' the door, 'b' the bed, 't' the table, 'f' firewood, '#' in the way, '.' open. Anything past the end of a row is in the way
static void ReadCells(u8 *cells, const char *const *rows, u32 count)
{
    u32 x, y;

    memset(cells, COTTAGE_CELL_BLOCKED, COTTAGE_CELLS);
    for (y = 0; y < count; y++)
    {
        for (x = 0; rows[y][x] != '\0'; x++)
        {
            switch (rows[y][x])
            {
            case 'd': cells[x + y * COTTAGE_WIDTH] = COTTAGE_CELL_DOOR; break;
            case '.': cells[x + y * COTTAGE_WIDTH] = COTTAGE_CELL_OPEN; break;
            case 'b': cells[x + y * COTTAGE_WIDTH] = COTTAGE_CELL_FIXTURES + COTTAGE_FIXTURE_BED; break;
            case 't': cells[x + y * COTTAGE_WIDTH] = COTTAGE_CELL_FIXTURES + COTTAGE_FIXTURE_TABLE; break;
            case 'f': cells[x + y * COTTAGE_WIDTH] = COTTAGE_CELL_FIXTURES + COTTAGE_FIXTURE_FIREWOOD; break;
            }
        }
    }
}

// The cottage as it is when the player walks in
static struct SecretBase *EnterCottage(u32 upgrades)
{
    gSaveBlock3Ptr->allotment.upgrades = upgrades;
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_PINESTAMP_COTTAGE);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_PINESTAMP_COTTAGE);
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_PINESTAMP_COTTAGE), MAP_NUM(MAP_PINESTAMP_COTTAGE));
    InitMap();
    Cottage_SetUpRoom();
    return &gSaveBlock1Ptr->secretBases[0];
}

static struct SecretBase *EmptyCottage(u32 upgrades)
{
    StartFarm();
    ClearDecorationInventories();
    memset(&gSaveBlock1Ptr->secretBases[0], 0, sizeof(gSaveBlock1Ptr->secretBases[0]));
    return EnterCottage(upgrades);
}

static void SetOut(struct SecretBase *base, u32 slot, u32 decor, u32 x, u32 y)
{
    base->decorations[slot] = decor;
    base->decorationPositions[slot] = x << 4 | y;
}

#define BOTH_PARTS ((1 << ALLOTMENT_UPGRADE_KITCHEN) | (1 << ALLOTMENT_UPGRADE_EXTENSION))

TEST("Allotment: in the cottage, the way's clear if the door leads to everything that's built in, and to the player")
{
    static const char *const sClear[]  = {"#bb#", ".##t", "....", "#d.f"};
    static const char *const sNoBed[]  = {"#bb#", "###t", "....", "#d.f"};
    static const char *const sNoTable[] = {"bb#t", "..##", "....", "#d.f"};
    static const char *const sCorner[] = {"bb#.", "..#t", "...#", "#d.t"};
    u8 cells[COTTAGE_CELLS];

    ReadCells(cells, sClear, ARRAY_COUNT(sClear));
    EXPECT(!Cottage_IsWayClear(cells, -1, -1)); // (0, 1) is under a wall and not the bed
    cells[0] = cells[1];
    EXPECT(Cottage_IsWayClear(cells, -1, -1));
    EXPECT(Cottage_IsWayClear(cells, 0, 1));
    ReadCells(cells, sNoBed, ARRAY_COUNT(sNoBed));
    EXPECT(!Cottage_IsWayClear(cells, -1, -1));
    ReadCells(cells, sNoTable, ARRAY_COUNT(sNoTable));
    EXPECT(!Cottage_IsWayClear(cells, -1, -1));
    ReadCells(cells, sCorner, ARRAY_COUNT(sCorner)); // one side of the table's enough, but the player can't be left behind
    EXPECT(Cottage_IsWayClear(cells, -1, -1));
    EXPECT(!Cottage_IsWayClear(cells, 3, 0));
}

TEST("Allotment: the empty cottage has a clear way to everything, whatever's been built")
{
    u32 upgrades, x, y, fixture, seen = 0, floor = 0;

    PARAMETRIZE { upgrades = 0; }
    PARAMETRIZE { upgrades = 1 << ALLOTMENT_UPGRADE_KITCHEN; }
    PARAMETRIZE { upgrades = 1 << ALLOTMENT_UPGRADE_EXTENSION; }
    PARAMETRIZE { upgrades = BOTH_PARTS; }

    EmptyCottage(upgrades);
    for (y = 0; y < COTTAGE_HEIGHT; y++)
    {
        for (x = 0; x < COTTAGE_WIDTH; x++)
        {
            fixture = Cottage_GetFixtureAt(x + MAP_OFFSET, y + MAP_OFFSET);
            seen |= 1 << fixture;
            // the smallest thing there is fits exactly where the floor is, and never shuts the player in
            floor += (Cottage_CheckPlacement(DECOR_GLITTER_MAT, x, y, -1, -1) == COTTAGE_PLACE_FITS);
            if (fixture != COTTAGE_FIXTURE_NONE)
                EXPECT_EQ(Cottage_CheckPlacement(DECOR_GLITTER_MAT, x, y, -1, -1), COTTAGE_PLACE_CANT);
        }
    }
    EXPECT_EQ((seen >> COTTAGE_FIXTURE_KITCHEN) & 1, (upgrades >> ALLOTMENT_UPGRADE_KITCHEN) & 1);
    EXPECT_EQ((seen >> COTTAGE_FIXTURE_FIREWOOD) & 1, !((upgrades >> ALLOTMENT_UPGRADE_KITCHEN) & 1));
    EXPECT((seen >> COTTAGE_FIXTURE_CATALOGUE) & (seen >> COTTAGE_FIXTURE_BED) & (seen >> COTTAGE_FIXTURE_TABLE) & 1);
    if (upgrades & (1 << ALLOTMENT_UPGRADE_EXTENSION))
        EXPECT_GT(floor, 110);
    else
        EXPECT_LT(floor, 62);
}

TEST("Allotment: the bed moves into the wing when the cottage is extended, and there's never more than the one")
{
    u32 x, y, upgrades, beds = 0, bedX = 0;

    PARAMETRIZE { upgrades = 0; bedX = 14; }
    PARAMETRIZE { upgrades = 1 << ALLOTMENT_UPGRADE_KITCHEN; bedX = 14; }
    PARAMETRIZE { upgrades = 1 << ALLOTMENT_UPGRADE_EXTENSION; bedX = 0; }
    PARAMETRIZE { upgrades = BOTH_PARTS; bedX = 0; }

    EmptyCottage(upgrades);
    for (y = 0; y < COTTAGE_HEIGHT; y++)
    {
        for (x = 0; x < COTTAGE_WIDTH; x++)
            beds += (Cottage_GetFixtureAt(x + MAP_OFFSET, y + MAP_OFFSET) == COTTAGE_FIXTURE_BED);
    }
    EXPECT_EQ(beds, 4);
    EXPECT_EQ(Cottage_GetFixtureAt(bedX + MAP_OFFSET, 2 + MAP_OFFSET), COTTAGE_FIXTURE_BED);
    EXPECT_EQ(Cottage_GetFixtureAt(bedX + 1 + MAP_OFFSET, 3 + MAP_OFFSET), COTTAGE_FIXTURE_BED);
}

TEST("Allotment: nothing can shut the player out of the bedroom")
{
    u32 i;
    struct SecretBase *base = EmptyCottage(BOTH_PARTS);

    for (i = 0; i < 4; i++) // the gap under the log wall, all of it
        SetOut(base, i, DECOR_FENCE_WIDTH, 5, 5 + i);
    EnterCottage(BOTH_PARTS);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 5, 4, 10, 6), COTTAGE_PLACE_CANT); // that's the wall
    EXPECT_EQ(Cottage_CountPlaced(), 3); // the wing only meets the room as far down as row 8, so that one stays clear
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 5, 8, 10, 6), COTTAGE_PLACE_IN_WAY);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 3, 8, 10, 6), COTTAGE_PLACE_FITS);
}

TEST("Allotment: no one piece of furniture, anywhere in the cottage, leaves the player shut in")
{
    u32 decor, i, x, y, upgrades;
    u16 *before = Alloc(MAX_MAP_DATA_SIZE * sizeof(u16));
    struct SecretBase *base;

    PARAMETRIZE { upgrades = 0; }
    PARAMETRIZE { upgrades = BOTH_PARTS; }

    base = EmptyCottage(upgrades);
    memcpy(before, gBackupMapLayout.map, gBackupMapLayout.width * gBackupMapLayout.height * sizeof(u16));
    for (decor = 1; decor <= NUM_DECORATIONS; decor += 3)
    {
        for (y = 0; y < COTTAGE_HEIGHT; y++)
        {
            for (x = 0; x < COTTAGE_WIDTH; x++)
                Cottage_CheckPlacement(decor, x, y, 10, 7);
        }
    }
    for (i = 0; i < gBackupMapLayout.width * gBackupMapLayout.height; i++) // and asking changes nothing
        EXPECT_EQ(gBackupMapLayout.map[i], before[i]);
    EXPECT_EQ(Cottage_CountPlaced(), 0);
    EXPECT_EQ(base->decorations[0], DECOR_NONE);
    Free(before);
}

TEST("Allotment: furniture can't go across the door, in front of the bed, or round the player")
{
    u32 i;
    struct SecretBase *base = EmptyCottage(0);

    // the last gap in a row of fences across the room, above the door
    for (i = 0; i < 9; i++)
        SetOut(base, i, DECOR_FENCE_WIDTH, 15 - i, 7);
    EnterCottage(0);
    EXPECT_EQ(Cottage_CountPlaced(), 9);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 6, 7, 10, 5), COTTAGE_PLACE_IN_WAY);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_SMALL_CHAIR, 6, 7, 10, 5), COTTAGE_PLACE_FITS); // they can walk over that
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 14, 7, 10, 5), COTTAGE_PLACE_CANT);

    // the bed and the table, shut in the corner together
    EmptyCottage(0);
    SetOut(base, 0, DECOR_FENCE_WIDTH, 13, 3);
    EnterCottage(0);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 14, 4, 10, 5), COTTAGE_PLACE_IN_WAY);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 13, 2, 10, 5), COTTAGE_PLACE_FITS); // still reached from below
    // three round the player and the wall, and then a fourth
    EmptyCottage(0);
    SetOut(base, 0, DECOR_FENCE_WIDTH, 6, 4);
    EnterCottage(0);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 7, 5, 10, 5), COTTAGE_PLACE_FITS);
    SetOut(base, 1, DECOR_FENCE_WIDTH, 7, 5);
    EnterCottage(0);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 6, 6, 6, 5), COTTAGE_PLACE_IN_WAY);
    EXPECT_EQ(Cottage_CheckPlacement(DECOR_FENCE_WIDTH, 6, 6, 10, 5), COTTAGE_PLACE_FITS); // when they aren't in there
}

TEST("Allotment: a save with furniture across the cottage's door gets it back in the catalogue, and keeps the rest")
{
    u32 i;
    struct SecretBase *base = EmptyCottage(0);

    for (i = 0; i < 10; i++)
    {
        DecorationAdd(DECOR_FENCE_WIDTH);
        SetOut(base, i, DECOR_FENCE_WIDTH, 15 - i, 7);
    }
    SetOut(base, 10, DECOR_FENCE_WIDTH, 2, 5);    // in the wing that isn't there
    SetOut(base, 11, DECOR_FENCE_WIDTH, 14, 2);   // on the bed
    SetOut(base, 12, DECOR_PIKACHU_DOLL, 9, 4); // on nothing
    SetOut(base, 13, DECOR_SKY_POSTER, 13, 1);
    EnterCottage(0);
    EXPECT_EQ(Cottage_CountPlaced(), 10);
    EXPECT_EQ(base->decorations[9], DECOR_NONE);
    EXPECT_EQ(base->decorations[10], DECOR_NONE);
    EXPECT_EQ(base->decorations[11], DECOR_NONE);
    EXPECT_EQ(base->decorations[12], DECOR_NONE);
    EXPECT_EQ(base->decorations[13], DECOR_SKY_POSTER);
    EnterCottage(0); // and it's the same the next time
    EXPECT_EQ(Cottage_CountPlaced(), 10);
    EXPECT(CheckHasDecoration(DECOR_FENCE_WIDTH));
}

TEST("Allotment: a doll needs something to sit on, even when it was put out first")
{
    struct SecretBase *base = EmptyCottage(0);

    SetOut(base, 0, DECOR_PIKACHU_DOLL, 9, 4);
    SetOut(base, 1, DECOR_RAGGED_DESK, 8, 5);
    EnterCottage(0);
    EXPECT_EQ(base->decorations[0], DECOR_PIKACHU_DOLL);
    EXPECT_EQ(base->decorations[1], DECOR_RAGGED_DESK);
    base->decorations[1] = DECOR_NONE;
    EnterCottage(0);
    EXPECT_EQ(base->decorations[0], DECOR_NONE);
}

TEST("Allotment: an old save's secret base is cleared for the cottage, and the player still has none")
{
    u32 id;
    struct SecretBase *base = EmptyCottage(0);

    PARAMETRIZE { id = 0; }
    PARAMETRIZE { id = 11; }

    base->secretBaseId = id;
    base->numSecretBasesReceived = 7;
    SetOut(base, 0, DECOR_FENCE_WIDTH, 9, 5);
    EnterCottage(0);
    EXPECT_EQ(base->secretBaseId, 0);
    EXPECT_EQ(base->numSecretBasesReceived, 7);
    EXPECT_EQ(Cottage_CountPlaced(), id == 0);
}

TEST("Allotment: the cottage's kitchen and extension cost ¥6,000 and ¥15,000, and need no land")
{
    u32 upgrade, price;

    PARAMETRIZE { upgrade = ALLOTMENT_UPGRADE_KITCHEN; price = 6000; }
    PARAMETRIZE { upgrade = ALLOTMENT_UPGRADE_EXTENSION; price = 15000; }

    StartFarm();
    gSaveBlock3Ptr->allotment.land = 0;
    gSaveBlock3Ptr->allotment.upgrades = 0;
    EXPECT(Allotment_CanBuild(upgrade));
    SetMoney(&gSaveBlock1Ptr->money, price - 1);
    gSpecialVar_0x8004 = upgrade;
    Allotment_PayForUpgrade();
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), price - 1);
    SetMoney(&gSaveBlock1Ptr->money, price);
    gSpecialVar_0x8004 = upgrade;
    Allotment_PayForUpgrade();
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
    Allotment_Build(upgrade);
    EXPECT(!Allotment_CanBuild(upgrade));
}

TEST("Allotment: extending the cottage packs the furniture away and loses none of it, even with the most there can be")
{
    u32 i;
    struct SecretBase *base = EmptyCottage(0);

    for (i = 0; i < 10; i++)
        EXPECT(DecorationAdd(DECOR_SMALL_DESK));
    EXPECT(!DecorationCheckSpace(DECOR_SMALL_DESK));
    SetOut(base, 0, DECOR_SMALL_DESK, 9, 5);
    Allotment_Build(ALLOTMENT_UPGRADE_KITCHEN); // which needs nothing moved
    EXPECT_EQ(Cottage_CountPlaced(), 1);
    Allotment_Build(ALLOTMENT_UPGRADE_EXTENSION);
    EXPECT_EQ(Cottage_CountPlaced(), 0);
    EXPECT_EQ(GetNumOwnedDecorationsInCategory(DECORCAT_DESK), 10);
    SetOut(base, 0, DECOR_SMALL_DESK, 2, 5);
    Allotment_Build(ALLOTMENT_UPGRADE_EXTENSION); // twice does nothing more
    EXPECT_EQ(Cottage_CountPlaced(), 1);
}

TEST("Allotment: the cottage's kitchen cooks without a share in any stall")
{
    StartFarm();
    gSaveBlock3Ptr->allotment.upgrades = 0;
    gSpecialVar_0x8006 = ALLOTMENT_MAKER_KITCHEN;
    Allotment_CanUseKitchen();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    Allotment_CountRecipes();
    EXPECT_EQ(gSpecialVar_Result, 0);
    Allotment_Build(ALLOTMENT_UPGRADE_KITCHEN);
    Allotment_CanUseKitchen();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    Allotment_DebugRecipes();
    gSpecialVar_0x8006 = ALLOTMENT_MAKER_KITCHEN;
    Allotment_CountRecipes();
    EXPECT_GT(gSpecialVar_Result, 0);
}

TEST("Allotment: the pine carver sells more to a friend, and the florist sells plants to anybody")
{
    u32 hearts, i, carver = 0, florist = 0;

    PARAMETRIZE { hearts = 0; }
    PARAMETRIZE { hearts = 1; }
    PARAMETRIZE { hearts = 2; }
    PARAMETRIZE { hearts = 3; }

    StartFarm();
    while (Allotment_GetHearts(ALLOTMENT_RESIDENT_CARVER) < hearts)
        gSaveBlock3Ptr->allotment.friendship[ALLOTMENT_RESIDENT_CARVER]++;
    for (i = 0; i < 40; i++)
    {
        carver += Allotment_IsFurnitureSold(i, ALLOTMENT_SHOP_CARVER);
        florist += Allotment_IsFurnitureSold(i, ALLOTMENT_SHOP_FLORIST);
    }
    EXPECT_EQ(carver, 4 + 2 * hearts);
    EXPECT_EQ(florist, 6);
}

TEST("Allotment: buying furniture needs the money and room for it, and takes nothing otherwise")
{
    u32 desk = Allotment_FindFurniture(DECOR_SMALL_DESK), i;

    StartFarm();
    ClearDecorationInventories();
    SetMoney(&gSaveBlock1Ptr->money, 1499);
    EXPECT_EQ(Allotment_BuyDecor(desk), ALLOTMENT_BUY_NO_MONEY);
    EXPECT(!CheckHasDecoration(DECOR_SMALL_DESK));
    SetMoney(&gSaveBlock1Ptr->money, 20000);
    for (i = 0; i < 10; i++)
        EXPECT_EQ(Allotment_BuyDecor(desk), ALLOTMENT_BUY_DONE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 5000);
    EXPECT_EQ(Allotment_BuyDecor(desk), ALLOTMENT_BUY_NO_ROOM);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 5000);
}

TEST("Allotment: each neighbour gives one thing for an order and one to a good friend, and waits if there's no room")
{
    u32 i, who = 0, resident, first, second;

    for (resident = 0; resident < ALLOTMENT_RESIDENT_COUNT; resident++)
        PARAMETRIZE { who = resident; }
    resident = who;

    StartFarm();
    ClearDecorationInventories();
    for (i = 0; i < 10; i++)
        DecorationAdd(DECOR_BLUE_POSTER);
    EXPECT_EQ(Allotment_TakeFurniture(resident, TRUE), DECOR_NONE); // no room for another poster
    EXPECT_EQ(gSaveBlock3Ptr->allotment.furnitureGiven, 0);
    DecorationRemove(DECOR_BLUE_POSTER);
    first = Allotment_TakeFurniture(resident, TRUE);
    EXPECT_NE(first, DECOR_NONE);
    EXPECT(CheckHasDecoration(first));
    DecorationRemove(first);
    EXPECT_EQ(Allotment_TakeFurniture(resident, TRUE), DECOR_NONE);
    EXPECT_EQ(Allotment_TakeFurniture(resident, FALSE), DECOR_NONE);
    gSaveBlock3Ptr->allotment.friendship[resident] = ALLOTMENT_FRIENDSHIP_MAX;
    second = Allotment_TakeFurniture(resident, FALSE);
    EXPECT_NE(second, DECOR_NONE);
    EXPECT_NE(second, first);
    EXPECT(CheckHasDecoration(second));
    EXPECT_EQ(Allotment_TakeFurniture(resident, FALSE), DECOR_NONE);
}

// ---- The casino's back rooms, and the kitchen that comes after

static struct Allotment *ReopenCasino(void)
{
    struct Allotment *farm = StartFarm();

    Allotment_BeatTycoon();
    farm->casino = JURAN_CASINO_REOPENED;
    return farm;
}

// ---------------------------------------------------------------- the rice terraces

static struct Allotment *OpenTerraces(u32 terraces)
{
    struct Allotment *farm = StartFarm();

    Allotment_ClearLand(ALLOTMENT_LAND_BRUSH);
    Allotment_ClearLand(ALLOTMENT_LAND_ROCKFALL);
    farm->terraces = terraces;
    return farm;
}

TEST("Allotment: the north path opens when the eighth person reaches four hearts, and the road's clear to stand on")
{
    u32 resident;
    struct Allotment *farm = StartFarm();

    for (resident = 0; resident < ALLOTMENT_RESIDENT_COUNT; resident++)
    {
        EXPECT_EQ(Allotment_GetNorthPath(), ALLOTMENT_PATH_SHUT);
        farm->friendship[resident] = ALLOTMENT_FRIENDSHIP_MAX * 4 / ALLOTMENT_HEART_COUNT - 1;
        EXPECT_EQ(Allotment_GetNorthPath(), ALLOTMENT_PATH_SHUT);
        farm->friendship[resident]++;
    }
    EXPECT_EQ(Allotment_GetNorthPath(), ALLOTMENT_PATH_SHUT);
    Allotment_ClearLand(ALLOTMENT_LAND_BRUSH);
    EXPECT_EQ(Allotment_GetNorthPath(), ALLOTMENT_PATH_READY);
    EXPECT_EQ(Allotment_RebuildTerrace(), ALLOTMENT_BUY_NO_ROOM);
    Allotment_ClearLand(ALLOTMENT_LAND_ROCKFALL);
    EXPECT_EQ(Allotment_GetNorthPath(), ALLOTMENT_PATH_OPEN);
    farm->friendship[0] = 0; // and it stays open
    EXPECT_EQ(Allotment_GetNorthPath(), ALLOTMENT_PATH_OPEN);
}

TEST("Allotment: the next piece of land is the rockfall after the rest, and then nothing")
{
    u32 land;

    StartFarm();
    for (land = 1; land < ALLOTMENT_LAND_COUNT; land++)
    {
        Allotment_GetNextLand();
        EXPECT_EQ(gSpecialVar_Result, land);
        Allotment_ClearLand(land);
    }
    Allotment_GetNextLand();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_LAND_COUNT);
}

TEST("Allotment: the first terrace is free and the other three cost ¥4,000 each")
{
    struct Allotment *farm = OpenTerraces(0);

    SetMoney(&gSaveBlock1Ptr->money, 0);
    EXPECT_EQ(Allotment_GetTerracePrice(), 0);
    EXPECT(!Allotment_HasPaddy(0));
    EXPECT(!Allotment_PlantPaddy(0));
    EXPECT_EQ(Allotment_RebuildTerrace(), ALLOTMENT_BUY_DONE);
    EXPECT(Allotment_HasPaddy(0) && Allotment_HasPaddy(1) && !Allotment_HasPaddy(2));
    EXPECT_EQ(Allotment_RebuildTerrace(), ALLOTMENT_BUY_NO_MONEY);
    SetMoney(&gSaveBlock1Ptr->money, 12500);
    EXPECT_EQ(Allotment_RebuildTerrace(), ALLOTMENT_BUY_DONE);
    EXPECT_EQ(Allotment_RebuildTerrace(), ALLOTMENT_BUY_DONE);
    EXPECT_EQ(Allotment_RebuildTerrace(), ALLOTMENT_BUY_DONE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 500);
    EXPECT_EQ(farm->terraces, ALLOTMENT_TERRACE_COUNT);
    SetMoney(&gSaveBlock1Ptr->money, 50000);
    EXPECT_EQ(Allotment_RebuildTerrace(), ALLOTMENT_BUY_NO_ROOM);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 50000);
}

TEST("Allotment: a strip of rice takes 16 hours, however they go by, and gives 16")
{
    u32 step = 0, total = 16 * 60;
    struct Allotment *farm;

    PARAMETRIZE { step = 1; }
    PARAMETRIZE { step = 7; }
    PARAMETRIZE { step = 959; }
    farm = OpenTerraces(1);
    EXPECT(Allotment_PlantPaddy(1));
    EXPECT(!Allotment_PlantPaddy(1));
    EXPECT_EQ(Allotment_GetPaddyStage(0), ALLOTMENT_PADDY_BARE);
    EXPECT_EQ(Allotment_GetPaddyStage(1), ALLOTMENT_PADDY_SEEDLINGS);
    for (; total > 1; total -= min(step, total - 1))
    {
        EXPECT_EQ(Allotment_GetPaddyStage(1), total > 8 * 60 ? ALLOTMENT_PADDY_SEEDLINGS : ALLOTMENT_PADDY_YOUNG);
        EXPECT_EQ(Allotment_CutPaddy(1), 0);
        Allotment_TimeUpdate(min(step, total - 1));
    }
    EXPECT_EQ(Allotment_GetPaddyStage(1), ALLOTMENT_PADDY_YOUNG);
    Allotment_TimeUpdate(1);
    EXPECT_EQ(Allotment_GetPaddyStage(1), ALLOTMENT_PADDY_RIPE);
    Allotment_TimeUpdate(365 * 24 * 60);
    EXPECT_EQ(Allotment_GetPaddyStage(1), ALLOTMENT_PADDY_RIPE);
    EXPECT_EQ(Allotment_CutPaddy(1), 16);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE], 16);
    EXPECT_EQ(Allotment_GetPaddyStage(1), ALLOTMENT_PADDY_BARE);
    EXPECT_EQ(Allotment_CutPaddy(1), 0);
    EXPECT(Allotment_PlantPaddy(1));
}

TEST("Allotment: rice that won't fit in the store stays in the paddy, and the barn holds all eight strips but two")
{
    u32 paddy, cut = 0;
    struct Allotment *farm = OpenTerraces(ALLOTMENT_TERRACE_COUNT);

    for (paddy = 0; paddy < ALLOTMENT_PADDY_COUNT; paddy++)
        EXPECT(Allotment_PlantPaddy(paddy));
    Allotment_TimeUpdate(16 * 60);
    EXPECT_EQ(Allotment_CutPaddy(0), 16);
    EXPECT_EQ(Allotment_CutPaddy(1), 0); // 32 is over the 30 there's room for
    EXPECT_EQ(Allotment_GetPaddyStage(1), ALLOTMENT_PADDY_RIPE);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE], 16);
    Allotment_Build(ALLOTMENT_UPGRADE_BARN);
    for (paddy = 1; paddy < ALLOTMENT_PADDY_COUNT; paddy++)
        cut += (Allotment_CutPaddy(paddy) != 0);
    EXPECT_EQ(cut, 5);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE], 96);
}

TEST("Allotment: every rice block on the terraces belongs to a strip that's been rebuilt, and each strip has some")
{
    u32 built = 0, strips = 0, paddy, metatile;
    s32 x, y;
    const struct MapLayout *layout;

    for (x = 0; x <= ALLOTMENT_TERRACE_COUNT; x++)
        PARAMETRIZE { built = x; }
    OpenTerraces(built);
    layout = GetMapLayout(LAYOUT_PINESTAMP_TERRACES + built);
    for (y = 0; y < layout->height; y++)
    {
        for (x = 0; x < layout->width; x++)
        {
            metatile = layout->map[x + y * layout->width] & MAPGRID_METATILE_ID_MASK;
            paddy = Allotment_GetPaddyAt(x + MAP_OFFSET, y + MAP_OFFSET);
            if (metatile < METATILE_PinestampTerraces_Paddies || metatile >= METATILE_PinestampTerraces_PaddiesEnd)
                continue;
            EXPECT_EQ((metatile - METATILE_PinestampTerraces_Paddies) % 4, 0); // all bare in the layout
            EXPECT(Allotment_HasPaddy(paddy));
            EXPECT_EQ(paddy % 2, x > 25);
            strips |= 1 << paddy;
        }
    }
    EXPECT_EQ(strips, (1 << (built * 2)) - 1);
}

TEST("Allotment: the path at the top of the farm meets the one at the bottom of the terraces")
{
    const struct MapLayout *farm = GetMapLayout(LAYOUT_PINESTAMP_ALLOTMENTS_CLEARED), *terraces = GetMapLayout(LAYOUT_PINESTAMP_TERRACES);
    s32 x;
    u32 i;

    for (x = 10; x < 40; x++)
        EXPECT_EQ((farm->map[x] & MAPGRID_COLLISION_MASK) == 0, (terraces->map[x + (terraces->height - 1) * terraces->width] & MAPGRID_COLLISION_MASK) == 0);
    for (i = 1; i <= ALLOTMENT_TERRACE_COUNT; i++) // and the farm only ever shows the first layout's
    {
        const struct MapLayout *other = GetMapLayout(LAYOUT_PINESTAMP_TERRACES + i);

        EXPECT_EQ(memcmp(&terraces->map[(terraces->height - MAP_OFFSET) * terraces->width], &other->map[(other->height - MAP_OFFSET) * other->width], MAP_OFFSET * other->width * 2), 0);
    }
}

TEST("Allotment: rice has no part in the market's whims, the seeds or the tycoon's contract")
{
    u32 day, wanted, glut;
    struct Allotment *farm = OpenTerraces(1);

    for (day = 0; day < 200; day++)
    {
        Allotment_GetDemand(day, &wanted, &glut);
        EXPECT(wanted < ALLOTMENT_CROP_COUNT && glut < ALLOTMENT_CROP_COUNT);
    }
    farm->goods[ALLOTMENT_GOOD_RICE] = 20;
    farm->act = ALLOTMENT_ACT_UNDERCUT;
    farm->contract = ALLOTMENT_CONTRACT_SIGNED;
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_RICE, ALLOTMENT_BUYER_TYCOON, 20), 0);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE], 20);
    farm->contract = ALLOTMENT_CONTRACT_REFUSED;
    farm->grip = 20;
    EXPECT(Allotment_Sell(ALLOTMENT_GOOD_RICE, ALLOTMENT_BUYER_GREENGROCER, 9) != 0); // but sales to the stalls hurt him like any other
    EXPECT_EQ(farm->grip, 17);
}

TEST("Allotment: who buys rice and what's made of it, and at what price")
{
    static const struct { u8 good, buyer; u16 price; } sCases[] =
    {
        {ALLOTMENT_GOOD_RICE,           ALLOTMENT_BUYER_GREENGROCER, 40},
        {ALLOTMENT_GOOD_RICE,           ALLOTMENT_BUYER_KUEH,        44},
        {ALLOTMENT_GOOD_RICE,           ALLOTMENT_BUYER_MERCHANT,    20},
        {ALLOTMENT_GOOD_RICE,           ALLOTMENT_BUYER_KITCHEN,     50},
        {ALLOTMENT_GOOD_RICE,           ALLOTMENT_BUYER_FLORIST,     0},
        {ALLOTMENT_GOOD_RICE_FLOUR,     ALLOTMENT_BUYER_KUEH,        77},
        {ALLOTMENT_GOOD_RICE_FLOUR,     ALLOTMENT_BUYER_BAKER,       0},
        {ALLOTMENT_GOOD_RICE_DUMPLINGS, ALLOTMENT_BUYER_GREENGROCER, 200},
        {ALLOTMENT_GOOD_RICE_DUMPLINGS, ALLOTMENT_BUYER_KITCHEN,     250},
        {ALLOTMENT_GOOD_PUMPKIN_KUEH,   ALLOTMENT_BUYER_KUEH,        616},
        {ALLOTMENT_GOOD_PUMPKIN_KUEH,   ALLOTMENT_BUYER_KITCHEN,     700},
    };
    u32 i;
    struct Allotment *farm = OpenTerraces(1);

    farm->casino = JURAN_CASINO_REOPENED;
    for (i = 0; i < ARRAY_COUNT(sCases); i++)
    {
        farm->goods[sCases[i].good] = 1;
        farm->kitchenSold = 0;
        EXPECT_EQ(Allotment_Sell(sCases[i].good, sCases[i].buyer, 1), sCases[i].price);
    }
}

TEST("Allotment: nobody orders rice, or anything made of it, before there's a terrace to grow it on")
{
    u32 i, terraces = 0, seen = 0;
    struct Allotment *farm;

    PARAMETRIZE { terraces = 0; }
    PARAMETRIZE { terraces = 1; }
    farm = OpenTerraces(terraces);
    farm->lessonsDone = 0xFF;
    for (i = 0; i < 400; i++)
    {
        farm->orders[0] = (struct AllotmentOrder){0};
        Allotment_PostOrder();
        EXPECT(farm->orders[0].good != ALLOTMENT_GOOD_RICE_FLOUR && farm->orders[0].good != ALLOTMENT_GOOD_PUMPKIN_KUEH);
        seen += (farm->orders[0].good == ALLOTMENT_GOOD_RICE);
        if (farm->orders[0].good == ALLOTMENT_GOOD_RICE)
            EXPECT(farm->orders[0].count >= 4 && farm->orders[0].count <= 8);
    }
    EXPECT_EQ(seen != 0, terraces != 0);
}

TEST("Allotment: rice counts as a crop when it's a gift or compost, and what's made of it as something made")
{
    struct Allotment *farm = OpenTerraces(1);

    farm->goods[ALLOTMENT_GOOD_RICE] = 5;
    farm->goods[ALLOTMENT_GOOD_RICE_DUMPLINGS] = 5;
    EXPECT_EQ(Allotment_Give(ALLOTMENT_RESIDENT_SENG, ALLOTMENT_GOOD_RICE), ALLOTMENT_GIFT_CROP);
    EXPECT_EQ(farm->friendship[ALLOTMENT_RESIDENT_SENG], 3);
    EXPECT_EQ(Allotment_Give(ALLOTMENT_RESIDENT_BAKER, ALLOTMENT_GOOD_RICE_DUMPLINGS), ALLOTMENT_GIFT_MADE);
    EXPECT_EQ(farm->friendship[ALLOTMENT_RESIDENT_BAKER], 5);
    EXPECT_EQ(Allotment_MakeCompost(ALLOTMENT_GOOD_RICE, 4), 2);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE], 0);
}

TEST("Allotment: rice is ground in the hand mill, then cooked with a pumpkin, and worth more each time")
{
    struct Allotment *farm = OpenTerraces(0);

    Allotment_Build(ALLOTMENT_UPGRADE_BARN);
    farm->stakes[ALLOTMENT_STALL_KUEH] = ALLOTMENT_STAKE_CO_OWNER;
    farm->goods[ALLOTMENT_GOOD_RICE] = 4;
    farm->goods[ALLOTMENT_GOOD_PUMPKINS] = 1;
    farm->goods[ALLOTMENT_GOOD_PAK_CHOI] = 1;
    EXPECT(!Allotment_KnowsRecipe(ALLOTMENT_RECIPE_RICE_FLOUR));
    farm->terraces = 1;
    EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_RICE_FLOUR, 2));
    Allotment_TimeUpdate(30);
    CollectJobs();
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE_FLOUR], 2);
    EXPECT(!Allotment_StartJob(ALLOTMENT_RECIPE_PUMPKIN_KUEH, 1));
    EXPECT_EQ(Allotment_LearnFrom(ALLOTMENT_STALL_KUEH), ALLOTMENT_RECIPE_CORN_KUEH);
    EXPECT_EQ(Allotment_LearnFrom(ALLOTMENT_STALL_KUEH), ALLOTMENT_RECIPE_PUMPKIN_KUEH);
    EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_PUMPKIN_KUEH, 1));
    Allotment_LearnRecipe(ALLOTMENT_RECIPE_RICE_DUMPLINGS);
    EXPECT(Allotment_StartJob(ALLOTMENT_RECIPE_RICE_DUMPLINGS, 1));
    Allotment_TimeUpdate(60);
    CollectJobs();
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_PUMPKIN_KUEH], 1);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE_DUMPLINGS], 1);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_RICE], 0);
}

TEST("Allotment: co-owners from before there was rice are taught its recipes on their next visit")
{
    struct Allotment *farm = StartFarm();

    farm->stakes[ALLOTMENT_STALL_KUEH] = farm->stakes[ALLOTMENT_STALL_GREENGROCER] = ALLOTMENT_STAKE_CO_OWNER;
    farm->recipesKnown = (1 << ALLOTMENT_RECIPE_CORN_KUEH) | (1 << ALLOTMENT_RECIPE_SAMBAL);
    EXPECT_EQ(Allotment_LearnFrom(ALLOTMENT_STALL_KUEH), ALLOTMENT_RECIPE_PUMPKIN_KUEH);
    EXPECT_EQ(Allotment_LearnFrom(ALLOTMENT_STALL_GREENGROCER), ALLOTMENT_RECIPE_RICE_DUMPLINGS);
    EXPECT_EQ(Allotment_LearnFrom(ALLOTMENT_STALL_KUEH), ALLOTMENT_RECIPE_NONE);
    EXPECT_EQ(Allotment_LearnFrom(ALLOTMENT_STALL_GREENGROCER), ALLOTMENT_RECIPE_NONE);
}

TEST("Allotment: Uncle Seng mentions ripe rice, but ripe crops and a player with nothing to sow come first")
{
    struct Allotment *farm = OpenTerraces(1);

    Allotment_PlantPaddy(0);
    Allotment_TimeUpdate(16 * 60);
    Allotment_GetReport();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_REPORT_RICE);
    Allotment_Plant(0, ALLOTMENT_GOOD_PAK_CHOI);
    Allotment_GetReport();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_REPORT_RICE);
    Allotment_TimeUpdate(2 * 60);
    Allotment_GetReport();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_REPORT_RIPE);
    Allotment_Harvest(0);
    memset(farm->seeds, 0, sizeof(farm->seeds));
    Allotment_GetReport();
    EXPECT_EQ(gSpecialVar_Result, ALLOTMENT_REPORT_NO_SEEDS);
}

TEST("Juran casino: the side door's guarded until the tycoon's beaten in Pinestamp and Archie in the tower")
{
    struct Allotment *farm = StartFarm();

    FlagClear(FLAG_CHANGU_TOWER_ARCHIE_DEFEATED);
    EXPECT(!JuranCasino_IsTorrentGone());
    farm->act = ALLOTMENT_ACT_CO_OP;
    FlagSet(FLAG_CHANGU_TOWER_ARCHIE_DEFEATED);
    EXPECT(!JuranCasino_IsTorrentGone());
    FlagClear(FLAG_CHANGU_TOWER_ARCHIE_DEFEATED);
    Allotment_BeatTycoon();
    EXPECT(!JuranCasino_IsTorrentGone());
    FlagSet(FLAG_CHANGU_TOWER_ARCHIE_DEFEATED);
    EXPECT(JuranCasino_IsTorrentGone());
    FlagClear(FLAG_CHANGU_TOWER_ARCHIE_DEFEATED);
}

TEST("Juran casino: the story only goes forwards")
{
    struct Allotment *farm = StartFarm();
    u32 step;

    for (step = JURAN_CASINO_OPENED; step <= JURAN_CASINO_REOPENED; step++)
    {
        JuranCasino_MoveTo(step);
        EXPECT_EQ((u32)farm->casino, step);
        JuranCasino_MoveTo(step - 1);
        EXPECT_EQ((u32)farm->casino, step);
    }
    JuranCasino_MoveTo(JURAN_CASINO_REOPENED + 1);
    EXPECT_EQ((u32)farm->casino, JURAN_CASINO_REOPENED);
}

TEST("Juran casino: it reopens the day after the tycoon's flown out, and not before")
{
    u32 step = 0, i;
    struct Allotment *farm = StartFarm();

    for (i = JURAN_CASINO_SHUT; i <= JURAN_CASINO_REOPENED; i++)
        PARAMETRIZE { step = i; }
    farm->casino = step;
    Allotment_NewDay(1);
    EXPECT_EQ((u32)farm->casino, step == JURAN_CASINO_GONE ? JURAN_CASINO_REOPENED : step);
}

TEST("Juran casino: four spins in a row always give the wired machine away, and fewer leave others in it")
{
    u32 wired = 0, seed, spin, machine, i, wins, short3 = 0;

    for (i = 0; i < CASINO_MACHINE_COUNT; i++)
    {
        if (!JuranCasino_IsMachineOff(i))
            PARAMETRIZE { wired = i; }
    }
    for (seed = 0; seed < 256; seed += 5)
    {
        for (spin = 0; spin < 12; spin++)
        {
            u32 left3 = 0;

            for (machine = 0; machine < CASINO_MACHINE_COUNT; machine++)
            {
                for (wins = 0, i = 0; i < CASINO_TELLTALE_SPINS; i++)
                {
                    wins += JuranCasino_DoesMachineWin(machine, spin + i, wired, seed);
                    if (i == 1 && wins == 2 && machine != wired)
                        left3++;
                }
                EXPECT_EQ(wins == CASINO_TELLTALE_SPINS, machine == wired);
                if (JuranCasino_IsMachineOff(machine))
                    EXPECT_EQ(wins, 0);
            }
            short3 += (left3 != 0);
        }
    }
    EXPECT_GT(short3, 400); // out of 624: two spins are hardly ever enough
}

TEST("Juran casino: any machine that's on can be the wired one, and it's a different one after a wrong guess")
{
    u32 i, seen = 0, was;

    for (i = 0; i < CASINO_MACHINE_COUNT - 2; i++)
        seen |= 1 << JuranCasino_PickMachine(i);
    EXPECT_EQ(seen, ((1 << CASINO_MACHINE_COUNT) - 1) & ~((1 << CASINO_MACHINE_OFF_1) | (1 << CASINO_MACHINE_OFF_2)));
    for (i = 0; i < 50; i++)
    {
        was = VarGet(VAR_TEMP_1);
        JuranCasino_RigMachines();
        EXPECT_NE(VarGet(VAR_TEMP_1), was);
        EXPECT(!JuranCasino_IsMachineOff(VarGet(VAR_TEMP_1)));
    }
}

TEST("Juran casino: the kitchen only buys once the casino's reopened")
{
    struct Allotment *farm = ReopenCasino();

    farm->goods[ALLOTMENT_GOOD_CARROTS] = 20;
    farm->casino = JURAN_CASINO_GONE;
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_KITCHEN, 1), 0);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_CARROTS], 20);
    farm->casino = JURAN_CASINO_REOPENED;
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_KITCHEN, 1), 50); // a quarter above the market's 40
}

TEST("Juran casino: the kitchen takes six goods in all, whatever they are, and more after the next market day")
{
    struct Allotment *farm = ReopenCasino();

    farm->goods[ALLOTMENT_GOOD_CARROTS] = 20;
    farm->goods[ALLOTMENT_GOOD_PUMPKINS] = 20;
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_KITCHEN, 4), 200);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_PUMPKINS, ALLOTMENT_BUYER_KITCHEN, 20), 600);
    EXPECT_EQ(farm->goods[ALLOTMENT_GOOD_PUMPKINS], 18);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_KITCHEN, 1), 0);
    EXPECT_EQ(farm->earned, 800);
    EXPECT_EQ(farm->sold[ALLOTMENT_GOOD_CARROTS], 0); // the stalls want as many as ever
    Allotment_NewDay(7);                              // there's a market in any week
    EXPECT_EQ((u32)farm->kitchenSold, 0);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_KITCHEN, 20), 300);
}

TEST("Juran casino: the kitchen's order book turns over on market days and no others")
{
    u32 i;
    struct Allotment *farm = ReopenCasino();

    for (i = 0; i < 2 * WEEKDAY_COUNT; i++)
    {
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
        RtcCalcLocalTime();
        farm->kitchenSold = 6;
        Allotment_NewDay(1);
        EXPECT_EQ((u32)farm->kitchenSold, (GetDayOfWeek() == WEEKDAY_WED || GetDayOfWeek() == WEEKDAY_SAT) ? 0 : 6);
    }
    FakeRtc_Reset();
}

TEST("Juran casino: the kitchen buys everything that can be eaten, and no straw, baskets, wool, cushions or feed")
{
    u32 good;
    struct Allotment *farm = ReopenCasino();

    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        farm->goods[good] = 1;
        farm->kitchenSold = 0;
        EXPECT_EQ(Allotment_Sell(good, ALLOTMENT_BUYER_KITCHEN, 1) != 0, good != ALLOTMENT_GOOD_STRAW && good != ALLOTMENT_GOOD_BASKET
                                                                        && good != ALLOTMENT_GOOD_WOOL && good != ALLOTMENT_GOOD_CUSHION && good != ALLOTMENT_GOOD_FEED);
    }
}

TEST("Juran casino: none of it changes the size of the save, and a save from before it starts at the side door")
{
    struct Allotment *farm = StartFarm();

    EXPECT_EQ((u32)farm->casino, JURAN_CASINO_SHUT);
    EXPECT_EQ((u32)farm->kitchenSold, 0);
    farm->festivalHeld = TRUE;
    farm->casino = 7;
    farm->kitchenSold = 7;
    EXPECT_EQ((u32)farm->gripSoldOff, 0);
    EXPECT_EQ((u32)farm->act, ALLOTMENT_ACT_NONE);
}

// ---- The player's pitch, and the harvest festival

static struct Allotment *StartPitch(void)
{
    u32 stall;
    struct Allotment *farm = StartFarm();

    farm->act = ALLOTMENT_ACT_OVER;
    farm->casino = JURAN_CASINO_GONE;
    for (stall = 0; stall < ALLOTMENT_STALL_COUNT; stall++)
        farm->stakes[stall] = ALLOTMENT_STAKE_CO_OWNER;
    Allotment_DebugNextMarket();
    return farm;
}

TEST("Allotment: the pitch is the player's once the tycoon's been flown out")
{
    struct Allotment *farm = StartPitch();

    EXPECT(Allotment_HasPitch());
    farm->casino = JURAN_CASINO_REOPENED;
    EXPECT(Allotment_HasPitch());
    farm->casino = JURAN_CASINO_SHELLY;
    EXPECT(!Allotment_HasPitch());
}

TEST("Allotment: the pitch never pays less than the best of the stalls that'd take it, for everything there is")
{
    u32 good, buyer, best, day;

    StartPitch();
    day = gLocalTime.days;
    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        best = 0;
        for (buyer = 0; buyer < ALLOTMENT_BUYER_MERCHANT; buyer++)
        {
            Allotment_DebugEmptyStore();
            gSaveBlock3Ptr->allotment.goods[good] = 1;
            if (Allotment_Sell(good, buyer, 1) != 0)
                best = max(best, Allotment_GetStallPrice(good, buyer, day));
        }
        EXPECT(best != 0);
        EXPECT_EQ(Allotment_GetStallPrice(good, ALLOTMENT_BUYER_PITCH, day), best);
        EXPECT_EQ(Allotment_GetPitchPrice(good, ALLOTMENT_PRICE_LOW), best);
        EXPECT(Allotment_GetPitchPrice(good, ALLOTMENT_PRICE_FAIR) > best);
        EXPECT(Allotment_GetPitchPrice(good, ALLOTMENT_PRICE_HIGH) > Allotment_GetPitchPrice(good, ALLOTMENT_PRICE_FAIR));
    }
}

TEST("Allotment: ten shoppers come to the pitch on a market day, and they can't buy more than there is")
{
    u32 i, result, good, before, money, paid;
    struct AllotmentPitch pitch = {{ALLOTMENT_GOOD_CARROTS, ALLOTMENT_GOOD_PUMPKIN_TART, ALLOTMENT_GOOD_STRAW}, {ALLOTMENT_PRICE_FAIR, ALLOTMENT_PRICE_HIGH, ALLOTMENT_PRICE_LOW}};
    struct AllotmentShopper shopper, again;
    struct Allotment *farm = StartPitch();

    Allotment_DebugEmptyStore();
    EXPECT_EQ(Allotment_NextShopper(&pitch, &shopper), ALLOTMENT_SHOPPER_NONE);
    farm->goods[ALLOTMENT_GOOD_CARROTS] = 40;
    farm->goods[ALLOTMENT_GOOD_PUMPKIN_TART] = 3;
    farm->goods[ALLOTMENT_GOOD_STRAW] = 5;
    SetMoney(&gSaveBlock1Ptr->money, 1000);
    for (i = 0; i < 10; i++)
    {
        EXPECT_EQ(Allotment_CountShoppers(), 10 - i);
        result = Allotment_NextShopper(&pitch, &shopper);
        EXPECT_NE(result, ALLOTMENT_SHOPPER_NONE);
        EXPECT_EQ(Allotment_NextShopper(&pitch, &again), result); // the same one, until they've been served
        EXPECT_EQ(again.good, shopper.good);
        good = shopper.good;
        before = farm->goods[good];
        EXPECT(shopper.count >= 1 && shopper.count <= before);
        money = GetMoney(&gSaveBlock1Ptr->money);
        paid = Allotment_ServeShopper(&shopper, result != ALLOTMENT_SHOPPER_LEAVES);
        EXPECT_EQ(paid, result != ALLOTMENT_SHOPPER_LEAVES ? shopper.count * shopper.price : 0);
        EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), money + paid);
        EXPECT_EQ(farm->goods[good], before - (paid != 0 ? shopper.count : 0));
    }
    EXPECT_EQ(Allotment_NextShopper(&pitch, &shopper), ALLOTMENT_SHOPPER_NONE);
    Allotment_NewDay(1);
    EXPECT_EQ(Allotment_CountShoppers(), 10);
}

TEST("Allotment: a lower price sells to more people, and somebody who haggles offers the next price down")
{
    u32 day, i, price, result, sales[ALLOTMENT_PRICE_COUNT] = {0};
    struct AllotmentPitch pitch = {{ALLOTMENT_GOOD_BREAD}};
    struct AllotmentShopper shopper;
    struct Allotment *farm = StartPitch();

    for (day = 0; day < 20; day++)
    {
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
        RtcCalcLocalTime();
        for (i = 0; i < 10; i++)
        {
            farm->goods[ALLOTMENT_GOOD_BREAD] = 30;
            farm->shoppersServed = i;
            farm->festivalDay = gLocalTime.days + 1; // not today
            for (price = 0; price < ALLOTMENT_PRICE_COUNT; price++)
            {
                pitch.prices[0] = price;
                result = Allotment_NextShopper(&pitch, &shopper);
                sales[price] += (result == ALLOTMENT_SHOPPER_BUYS);
                if (result == ALLOTMENT_SHOPPER_HAGGLES)
                {
                    EXPECT_NE(price, ALLOTMENT_PRICE_LOW);
                    EXPECT_EQ(shopper.price, Allotment_GetPitchPrice(ALLOTMENT_GOOD_BREAD, price - 1));
                }
            }
        }
    }
    EXPECT(sales[ALLOTMENT_PRICE_LOW] > sales[ALLOTMENT_PRICE_FAIR]);
    EXPECT(sales[ALLOTMENT_PRICE_FAIR] > sales[ALLOTMENT_PRICE_HIGH]);
    EXPECT(sales[ALLOTMENT_PRICE_HIGH] > 60);
}

TEST("Allotment: the festival needs the tycoon gone and a share of every stall, and is the next market after that")
{
    u32 day, first;
    struct Allotment *farm = StartPitch();

    farm->festivalDay = 0;
    farm->casino = JURAN_CASINO_SHELLY;
    EXPECT_EQ(Allotment_GetFestival(), ALLOTMENT_FESTIVAL_NONE);
    farm->casino = JURAN_CASINO_GONE;
    farm->stakes[ALLOTMENT_STALL_KUEH] = ALLOTMENT_STAKE_PARTNER;
    EXPECT_EQ(Allotment_GetFestival(), ALLOTMENT_FESTIVAL_STAKES);
    farm->stakes[ALLOTMENT_STALL_KUEH] = ALLOTMENT_STAKE_CO_OWNER;
    EXPECT_EQ(Allotment_GetFestival(), ALLOTMENT_FESTIVAL_PLANNED); // it's a market day today
    day = gLocalTime.days;
    first = farm->festivalDay;
    EXPECT(first == day + 3 || first == day + 4);

    // the player misses it. They wait, and it's the one after
    FakeRtc_AdvanceTimeBy(first - day + 1, 0, 0, 0);
    EXPECT_EQ(Allotment_GetFestival(), ALLOTMENT_FESTIVAL_PLANNED);
    EXPECT(farm->festivalDay == first + 3 || farm->festivalDay == first + 4);
    first = farm->festivalDay;
    RtcCalcLocalTime();
    FakeRtc_AdvanceTimeBy(first - gLocalTime.days, 0, 0, 0);
    EXPECT_EQ(Allotment_GetFestival(), ALLOTMENT_FESTIVAL_TODAY);
    EXPECT_EQ(Allotment_CountShoppers(), 15);

    // once there's been one, they come round every fortnight
    farm->festivalHeld = TRUE;
    FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
    EXPECT_EQ(Allotment_GetFestival(), ALLOTMENT_FESTIVAL_PLANNED);
    EXPECT_EQ(farm->festivalDay, first + 14);
    FakeRtc_AdvanceTimeBy(13, 0, 0, 0);
    EXPECT_EQ(Allotment_GetFestival(), ALLOTMENT_FESTIVAL_TODAY);
    EXPECT(GetDayOfWeek() == WEEKDAY_WED || GetDayOfWeek() == WEEKDAY_SAT);
}

TEST("Allotment: the Harvest Show has a class for nearly everything, takes the entry and always pays something")
{
    u32 good, class, classes, rosette, money, seen = 0;
    static const u16 sPrizes[ALLOTMENT_ROSETTE_COUNT] = {3000, 1500, 500};
    struct Allotment *farm = StartPitch();

    for (class = 0; class < ALLOTMENT_SHOW_COUNT; class++)
    {
        farm->festivalDay = 14 * class;
        EXPECT_EQ(Allotment_GetShowClass(), class);
        for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
        {
            if (!Allotment_IsForShow(good, class))
                continue;
            farm->festivalDay = 14 * class;
            farm->goods[good] = 2;
            farm->shownToday = FALSE;
            money = GetMoney(&gSaveBlock1Ptr->money);
            rosette = Allotment_EnterShow(good);
            EXPECT(rosette < ALLOTMENT_ROSETTE_COUNT);
            EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), money + sPrizes[rosette]);
            EXPECT_EQ(farm->goods[good], 1);
            EXPECT(farm->shownToday);
            seen |= 1 << rosette;
        }
    }
    EXPECT_EQ(seen, 7);
    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        for (class = classes = 0; class < ALLOTMENT_SHOW_COUNT; class++)
            classes += Allotment_IsForShow(good, class);
        EXPECT_EQ(classes, good != ALLOTMENT_GOOD_STRAW && good != ALLOTMENT_GOOD_BASKET && good != ALLOTMENT_GOOD_FLOUR && good != ALLOTMENT_GOOD_RICE_FLOUR
                           && good != ALLOTMENT_GOOD_WOOL && good != ALLOTMENT_GOOD_MILK && good != ALLOTMENT_GOOD_EGGS && good != ALLOTMENT_GOOD_FEED && good != ALLOTMENT_GOOD_CUSHION);
    }
}

TEST("Allotment: a Goldeen net gets likelier to tear, and five is the best prize")
{
    u32 i, early = 0, late = 0;

    for (i = 0; i < 300; i++)
    {
        early += Allotment_ScoopGoldeen(0);
        late += Allotment_ScoopGoldeen(5);
    }
    EXPECT(early > late);
    EXPECT_EQ(Allotment_GetScoopPrize(0), ALLOTMENT_SCOOP_NOTHING);
    EXPECT_EQ(Allotment_GetScoopPrize(2), ALLOTMENT_SCOOP_SMALL);
    EXPECT_EQ(Allotment_GetScoopPrize(4), ALLOTMENT_SCOOP_GOOD);
    EXPECT_EQ(Allotment_GetScoopPrize(9), ALLOTMENT_SCOOP_BEST);
}
