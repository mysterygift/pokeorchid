#include "global.h"
#include "allotment.h"
#include "clock.h"
#include "event_data.h"
#include "fake_rtc.h"
#include "malloc.h"
#include "money.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "ranch.h"
#include "ranch_hands.h"
#include "ranch_town.h"
#include "rtc.h"
#include "text.h"
#include "test/test.h"
#include "constants/allotment.h"
#include "constants/ranch.h"
#include "constants/siirtc.h"
#include "constants/species.h"
#include "../src/data/ranch_town.h"

#define RANCH (&gSaveBlock3Ptr->ranch)
#define FARM (&gSaveBlock3Ptr->allotment)
#define ALL_TICKS (1 << RANCH_STALL_CROPS | 1 << RANCH_STALL_MADE | 1 << RANCH_STALL_PRODUCE)

// A ranch with its lessons over, at noon on a Tuesday, the day before a market
static void StartTown(void)
{
    Allotment_DebugReset();
    Ranch_DebugReset();
    Ranch_DebugOpen();
    ZeroPlayerPartyMons();
    FARM->land = 0xFF;
    FARM->state = ALLOTMENT_STATE_STARTED;
    RANCH->buildings = 1 << RANCH_BUILDING_PADDOCK | 1 << RANCH_BUILDING_PADDOCK2 | 1 << RANCH_BUILDING_BUNKHOUSE;
    RANCH->quest = RANCH_QUEST_COUNT;
    RANCH->prosperity = 0;
    RANCH->townLevel = 1;
    SetMoney(&gSaveBlock1Ptr->money, 0);
    FakeRtc_ForwardTimeTo(12, 0, 0);
    DoTimeBasedEvents();
    while (GetDayOfWeek() != WEEKDAY_TUE)
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
    DoTimeBasedEvents();
    memset(FARM->goods, 0, sizeof(FARM->goods));
    memset(FARM->sold, 0, sizeof(FARM->sold));
}

static void PassDays(u32 days)
{
    FakeRtc_AdvanceTimeBy(days, 0, 0, 0);
    DoTimeBasedEvents();
}

static void AddAnimal(u32 animal, u32 species)
{
    struct Pokemon *mon = Alloc(sizeof(*mon));

    CreateRandomMonWithIVs(mon, species, 20, USE_RANDOM_IVS);
    *Ranch_GetMon(animal) = mon->box;
    RANCH->animals[animal] = (struct RanchAnimal){0};
    Free(mon);
}

static u32 Hire(u32 who, u32 job, u32 ticks)
{
    u32 hand;

    EXPECT_EQ(RanchHands_Hire(who), RANCH_HIRE_DONE);
    hand = RanchHands_Find(who);
    RanchHands_SetJob(hand, job);
    RANCH->hands[hand].ticks = ticks;
    return hand;
}

TEST("Ranch town: the levels come in order, and a small sale's never wasted")
{
    u32 i, level;

    StartTown();
    for (level = 1; level <= RANCH_TOWN_LEVELS; level++)
    {
        RANCH->prosperity = sLevels[level].points;
        EXPECT_EQ(RanchTown_GetLevel(), level);
        EXPECT_EQ(RanchTown_GetProgress(), level == RANCH_TOWN_LEVELS ? 100 : 0);
        if (level > 1)
        {
            RANCH->prosperity--;
            EXPECT_EQ(RanchTown_GetLevel(), level - 1);
            EXPECT_EQ(RanchTown_GetProgress(), 99);
        }
    }
    RANCH->prosperity = 0;
    for (i = 0; i < 100; i++)
        RanchTown_AddSale(30, 100);
    EXPECT_EQ(RANCH->prosperity, 100 * 30 / YEN_PER_POINT);
    RANCH->prosperity = POINTS_MOST - 1;
    RanchTown_AddPoints(1000);
    EXPECT_EQ(RANCH->prosperity, POINTS_MOST);
}

TEST("Ranch town: it isn't counted before the ranch is open, and a save that's done a lot already starts at level 2")
{
    StartTown();
    Ranch_DebugReset();
    FARM->earned = 5000000;
    RanchTown_AddSale(100000, 100);
    EXPECT_EQ(RANCH->prosperity, 0);
    EXPECT_EQ(RanchTown_GetLevel(), 1);
    EXPECT_EQ(RanchTown_GetCargoRoom(), 0);
    Ranch_DebugOpen();
    EXPECT_EQ(RanchTown_GetLevel(), 2);
    EXPECT(!RanchTown_IsLevelNews());
    RANCH->prosperity = sLevels[3].points;
    EXPECT(RanchTown_IsLevelNews());
    RanchTown_HeardLevel();
    EXPECT(!RanchTown_IsLevelNews());
}

TEST("Ranch town: what's sold in town counts, and what's flown away doesn't")
{
    u32 price;

    StartTown();
    FARM->goods[ALLOTMENT_GOOD_CARROTS] = 30;
    price = Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_GREENGROCER, 10);
    EXPECT_EQ(RANCH->prosperity, price / YEN_PER_POINT);
    EXPECT_EQ(RANCH->townChange, price % YEN_PER_POINT);
    price = RANCH->prosperity;
    EXPECT_GT(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_CARGO, 10), 0);
    EXPECT_EQ(RANCH->prosperity, price);
    EXPECT_EQ(RANCH->cargoSold, 10);
    Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_MERCHANT, 10);
    EXPECT_EQ(RANCH->prosperity, price);
}

TEST("Ranch town: the cargo hall pays more than any stall, has room for so many, and loads again after a market")
{
    u32 good;

    StartTown();
    RtcCalcLocalTime();
    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        u32 best = Allotment_GetStallPrice(good, ALLOTMENT_BUYER_PITCH, gLocalTime.days);

        EXPECT_GE(Allotment_GetStallPrice(good, ALLOTMENT_BUYER_CARGO, gLocalTime.days), best);
    }
    FARM->goods[ALLOTMENT_GOOD_CARROTS] = 50;
    FARM->goods[ALLOTMENT_GOOD_FEED] = 10;
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_FEED, ALLOTMENT_BUYER_CARGO, 10), 0);
    EXPECT_EQ(FARM->goods[ALLOTMENT_GOOD_FEED], 10);
    Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_CARGO, 50);
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_CARROTS, ALLOTMENT_BUYER_CARGO, 10), 0);
    EXPECT_EQ(FARM->goods[ALLOTMENT_GOOD_CARROTS], 50 - CARGO_ROOM);
    PassDays(1); // Wednesday
    EXPECT_EQ(RanchTown_GetCargoRoom(), 0);
    PassDays(1);
    EXPECT_EQ(RanchTown_GetCargoRoom(), CARGO_ROOM);
}

TEST("Ranch town: an offer is something the player could make and the buyer wants, and it stays put until the market's over")
{
    struct RanchContract offers[RANCH_CONTRACT_COUNT], again;
    u32 day, i;

    StartTown();
    for (day = 0; day < 60; day++, PassDays(1))
    {
        for (i = 0; i < RANCH_CONTRACT_COUNT; i++)
        {
            EXPECT(RanchTown_GetOffer(i, &offers[i]));
            EXPECT(RanchTown_GetOffer(i, &again));
            EXPECT_EQ(memcmp(&offers[i], &again, sizeof(again)), 0);
            EXPECT(Allotment_CanBeOrdered(offers[i].good));
            EXPECT_GT(offers[i].count, 0);
            EXPECT_LE(offers[i].count, Allotment_GetStoreLimit());
            EXPECT_GT(RanchTown_GetContractPays(&offers[i]), 0);
        }
        EXPECT_NE(offers[0].good, offers[1].good);
    }
}

TEST("Ranch town: a contract's delivered before anybody else sells it, four times, and a market without enough isn't paid")
{
    struct RanchContract offer;
    u32 pays, good, count, market;

    StartTown();
    EXPECT(RanchTown_GetOffer(0, &offer));
    pays = RanchTown_GetContractPays(&offer), good = offer.good, count = offer.count;
    EXPECT(RanchTown_Sign(0));
    EXPECT(!RanchTown_Sign(0));
    EXPECT_EQ(RanchTown_GetPromised(good), count);
    RANCH->account = 20000;
    Hire(1, RANCH_JOB_STALL, ALL_TICKS);
    RANCH->hands[0].skill = 40;
    for (market = 0; market < CONTRACT_MARKETS; market++)
    {
        bool32 enough = market != 1;

        EXPECT_EQ(RANCH->contracts[0].marketsLeft, CONTRACT_MARKETS - market);
        memset(FARM->goods, 0, sizeof(FARM->goods));
        FARM->goods[good] = enough ? count : count - 1;
        PassDays(market % 2 == 0 ? 2 : 3); // Tuesday to Thursday, then Thursday to Sunday, then Sunday to Wednesday
        if (market % 2 != 0)
            PassDays(2); // to Tuesday, with no market in between
        EXPECT_EQ(RANCH->books[0][RANCH_BOOK_ORDERS], enough ? pays : 0);
        if (enough)
            EXPECT_EQ(FARM->goods[good], 0);
        else if (RANCH->contracts[0].marketsLeft > 1)
            EXPECT_EQ(FARM->goods[good], count - 1); // it's kept for the next one
    }
    EXPECT_EQ(RANCH->contracts[0].buyer, 0);
    EXPECT_EQ(RanchTown_GetPromised(good), 0);
}

TEST("Ranch town: projects are paid for once, out of the purse, and not without the money")
{
    u32 i, project, good;

    StartTown();
    for (i = 0; i < RANCH_PROJECT_COUNT; i++)
    {
        u32 points = RANCH->prosperity, price;

        project = RANCH_PROJECT_FIRST + i;
        price = RanchTown_GetProjectPrice(project);
        SetMoney(&gSaveBlock1Ptr->money, price - 1);
        EXPECT_EQ(RanchTown_PayForProject(project), RANCH_BUY_NO_MONEY);
        EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), price - 1);
        EXPECT(!Ranch_HasBuilding(project));
        SetMoney(&gSaveBlock1Ptr->money, price * 2);
        EXPECT_EQ(RanchTown_PayForProject(project), RANCH_BUY_DONE);
        EXPECT_EQ(RanchTown_PayForProject(project), RANCH_BUY_DONE);
        EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), price);
        EXPECT(Ranch_HasBuilding(project));
        EXPECT_EQ(RANCH->prosperity, points + price * PROJECT_WORTH / 100 / YEN_PER_POINT);
    }
    EXPECT_EQ(RanchTown_GetClosingTime(), CLOSING_TIME_LAMPS);
    EXPECT_EQ(RanchTown_TakeCrops(&good), RANCH_GARDEN_CROPS);
    EXPECT_EQ(FARM->goods[good], GARDEN_CROPS);
    EXPECT_EQ(RanchTown_TakeCrops(&good), RANCH_GARDEN_NONE);
    PassDays(1);
    for (i = 1; i < ALLOTMENT_CROP_COUNT; i++)
        FARM->goods[i] = Allotment_GetStoreLimit();
    EXPECT_EQ(RanchTown_TakeCrops(&good), RANCH_GARDEN_STORE_FULL);
    FARM->goods[good] = 0;
    EXPECT_EQ(RanchTown_TakeCrops(&good), RANCH_GARDEN_CROPS); // it waited
}

TEST("Ranch town: a driver needs something to pull the cart, and does nothing for the town")
{
    u32 hand, sold;

    StartTown();
    RANCH->account = 20000;
    hand = Hire(1, RANCH_JOB_DRIVER, ALL_TICKS);
    RANCH->hands[hand].skill = 40;
    FARM->goods[ALLOTMENT_GOOD_CARROTS] = 50;
    PassDays(2);
    EXPECT_EQ(FARM->goods[ALLOTMENT_GOOD_CARROTS], 50);
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_GOODS], 0);
    AddAnimal(0, SPECIES_PONYTA);
    EXPECT(RanchHands_CanDrive());
    RANCH->prosperity = 0;
    RANCH->townChange = 0;
    PassDays(3);
    sold = 50 - FARM->goods[ALLOTMENT_GOOD_CARROTS];
    EXPECT_GT(sold, 0);
    EXPECT_LE(sold, CARGO_ROOM);
    EXPECT_GT(RANCH->books[0][RANCH_BOOK_GOODS], 0);
    EXPECT_LT(RANCH->prosperity, 25); // only the wage
    EXPECT_EQ(RanchTown_GetCargoRoom(), CARGO_ROOM);
}

TEST("Ranch town: the stalls pay in full for more, and the pitch is busier, as it grows")
{
    u32 level, full = 0, shoppers = 0;

    StartTown();
    for (level = 1; level <= RANCH_TOWN_LEVELS; level++)
    {
        RANCH->prosperity = sLevels[level].points;
        EXPECT_GE(RanchTown_GetFullPriceCount(), full);
        EXPECT_GE(RanchTown_GetShoppers(), shoppers);
        full = RanchTown_GetFullPriceCount();
        shoppers = RanchTown_GetShoppers();
    }
    EXPECT_EQ(full, FULL_PRICE_HARVEST);
    EXPECT_EQ(shoppers, SHOPPERS_BUSY);
}

TEST("Ranch town: everything on Deng's page fits")
{
    u32 i;

    for (i = 1; i <= RANCH_TOWN_LEVELS; i++)
        EXPECT_LE(GetStringWidth(FONT_NARROW, RanchTown_GetLevelName(i), 0), 88);
    for (i = 0; i < RANCH_PROJECT_COUNT; i++)
        EXPECT_LE(GetStringWidth(FONT_NARROW, RanchTown_GetProjectName(RANCH_PROJECT_FIRST + i), 0), 150);
}
