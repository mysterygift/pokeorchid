#include "global.h"
#include "allotment.h"
#include "clock.h"
#include "event_data.h"
#include "fake_rtc.h"
#include "malloc.h"
#include "money.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "ranch.h"
#include "ranch_hands.h"
#include "rtc.h"
#include "string_util.h"
#include "test/test.h"
#include "constants/allotment.h"
#include "constants/items.h"
#include "constants/ranch.h"
#include "constants/species.h"
#include "constants/siirtc.h"
#include "constants/vars.h"

#define RANCH (&gSaveBlock3Ptr->ranch)
#define FARM (&gSaveBlock3Ptr->allotment)

// A ranch with its paddocks and bunkhouse, at noon the day before a market unless it's asked for another. Nobody in it and nothing in the account
static void StartHands(u32 weekday)
{
    Allotment_DebugReset();
    Ranch_DebugReset();
    Ranch_DebugOpen();
    ZeroPlayerPartyMons();
    FARM->land = 0xFF;
    FARM->state = ALLOTMENT_STATE_STARTED;
    FARM->upgrades = 1 << ALLOTMENT_UPGRADE_SCARECROW | 1 << ALLOTMENT_UPGRADE_BARN; // nothing's nibbled, which is down to chance
    RANCH->buildings = 1 << RANCH_BUILDING_PADDOCK | 1 << RANCH_BUILDING_PADDOCK2 | 1 << RANCH_BUILDING_BIG_BARN | 1 << RANCH_BUILDING_BUNKHOUSE;
    RANCH->quest = RANCH_QUEST_BOOKS;
    SetMoney(&gSaveBlock1Ptr->money, 0);
    FakeRtc_ForwardTimeTo(12, 0, 0);
    DoTimeBasedEvents();
    while (GetDayOfWeek() != weekday)
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
    DoTimeBasedEvents();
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

static void Fund(u32 amount)
{
    SetMoney(&gSaveBlock1Ptr->money, amount);
    RanchBooks_Move(amount);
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

#define STOCK_ALL (1 << RANCH_STOCK_FEED | 1 << RANCH_STOCK_BRUSH | 1 << RANCH_STOCK_COLLECT)
#define STALL_ALL (1 << RANCH_STALL_CROPS | 1 << RANCH_STALL_MADE | 1 << RANCH_STALL_PRODUCE)

// ---------------------------------------------------------------- many days at once, and one at a time

struct Snapshot
{
    struct SaveBlock3 block3;
    struct BoxPokemon herd[RANCH_HERD_COUNT];
    struct Time lastUpdate;
    u32 money;
    u16 days;
};

static void Keep(struct Snapshot *shot)
{
    shot->block3 = *gSaveBlock3Ptr;
    memcpy(shot->herd, gPokemonStoragePtr->herd, sizeof(shot->herd));
    shot->lastUpdate = gSaveBlock2Ptr->lastBerryTreeUpdate;
    shot->money = GetMoney(&gSaveBlock1Ptr->money);
    shot->days = VarGet(VAR_DAYS);
}

static void PutBack(const struct Snapshot *shot)
{
    *gSaveBlock3Ptr = shot->block3;
    memcpy(gPokemonStoragePtr->herd, shot->herd, sizeof(shot->herd));
    gSaveBlock2Ptr->lastBerryTreeUpdate = shot->lastUpdate;
    SetMoney(&gSaveBlock1Ptr->money, shot->money);
    VarSet(VAR_DAYS, shot->days);
}

// Everything the hands could have touched
static void ExpectSame(const struct Snapshot *a, const struct Snapshot *b)
{
    u32 i;

    EXPECT_EQ(a->days, b->days);
    EXPECT_EQ(a->money, b->money);
    EXPECT_EQ(a->block3.ranch.account, b->block3.ranch.account);
    for (i = 0; i < RANCH_BOOK_COUNT; i++)
    {
        EXPECT_EQ(a->block3.ranch.books[0][i], b->block3.ranch.books[0][i]);
        EXPECT_EQ(a->block3.ranch.books[1][i], b->block3.ranch.books[1][i]);
    }
    for (i = 0; i < ALLOTMENT_GOOD_CAPACITY; i++)
    {
        EXPECT_EQ(a->block3.allotment.goods[i], b->block3.allotment.goods[i]);
        EXPECT_EQ(a->block3.allotment.sold[i], b->block3.allotment.sold[i]);
    }
    EXPECT_EQ(memcmp(a->block3.allotment.seeds, b->block3.allotment.seeds, sizeof(a->block3.allotment.seeds)), 0);
    EXPECT_EQ(memcmp(a->block3.allotment.plots, b->block3.allotment.plots, sizeof(a->block3.allotment.plots)), 0);
    EXPECT_EQ(a->block3.allotment.soldDay, b->block3.allotment.soldDay);
    EXPECT_EQ(memcmp(&a->block3.ranch, &b->block3.ranch, sizeof(a->block3.ranch)), 0);
    EXPECT_EQ(memcmp(a->herd, b->herd, sizeof(a->herd)), 0);
}

#define ROLL(n) (LocalRandom(&rng) % (n))

TEST("Ranch hands: any number of days at once come to the same as one at a time, whoever's working and whatever's run out")
{
    static const u16 sSpecies[] = {SPECIES_WOOLOO, SPECIES_MILTANK, SPECIES_CHANSEY, SPECIES_MAREEP, SPECIES_GROWLITHE, SPECIES_PONYTA, SPECIES_TAUROS, SPECIES_COMBEE};
    struct Snapshot *start = Alloc(sizeof(*start)), *atOnce = Alloc(sizeof(*atOnce)), *oneByOne = Alloc(sizeof(*oneByOne));
    u32 i, run, days, worked = 0, seed = 0;
    s32 total;
    rng_value_t rng;

    for (i = 0; i < 24; i++)
        PARAMETRIZE { seed = i + 1; }
    ASSUME(start != NULL && atOnce != NULL && oneByOne != NULL);
    rng = LocalRandomSeed(seed * 104729);
    for (run = 0; run < 6; run++)
    {
        StartHands(ROLL(WEEKDAY_COUNT));
        FakeRtc_ForwardTimeTo(ROLL(24), ROLL(60), 0);
        DoTimeBasedEvents();
        for (i = 0; i < RANCH_HERD_COUNT; i++)
        {
            if (ROLL(4) == 0)
                continue;
            AddAnimal(i, sSpecies[ROLL(ARRAY_COUNT(sSpecies))]);
            RANCH->animals[i].produce = ROLL(7);
            RANCH->animals[i].progress = ROLL(100);
            RANCH->animals[i].fed = ROLL(2);
            RANCH->animals[i].brushed = ROLL(2);
            RANCH->animals[i].daysToWork = ROLL(3);
        }
        RANCH->feed = ROLL(3) == 0 ? 0 : ROLL(100);
        RANCH->quest = RANCH_QUEST_HANDS + ROLL(3);
        RANCH->loanPaymentsLeft = ROLL(2) ? ROLL(21) : 0;
        RANCH->account = RANCH->opening = ROLL(3) == 0 ? 0 : ROLL(12000);
        for (i = 0; i < RANCH_HAND_COUNT; i++)
        {
            RANCH->hands[i] = (struct RanchHand){0};
            if (ROLL(5) == 0)
                continue;
            RANCH->hands[i] = (struct RanchHand){.who = 1 + i * 2 + ROLL(2), .skill = ROLL(25), .job = ROLL(RANCH_JOB_COUNT), .ticks = ROLL(16), .away = ROLL(4) == 0, .wage = ROLL(3), .paid = ROLL(6) == 0};
        }
        if (ROLL(2))
            FARM->upgrades |= 1 << ALLOTMENT_UPGRADE_SPRINKLERS;
        if (ROLL(2))
            FARM->upgrades |= 1 << ALLOTMENT_UPGRADE_GREENHOUSE;
        if (ROLL(3) == 0)
            FARM->upgrades &= ~(1 << ALLOTMENT_UPGRADE_BARN);
        for (i = 1; i < ALLOTMENT_GOOD_COUNT; i++)
            FARM->goods[i] = ROLL(4) == 0 ? Allotment_GetStoreLimit() : ROLL(2) * ROLL(Allotment_GetStoreLimit());
        for (i = 1; i < ALLOTMENT_CROP_COUNT; i++)
            FARM->seeds[i] = ROLL(40);
        for (i = 0; i < ALLOTMENT_PLOT_COUNT; i++)
        {
            if (ROLL(3) != 0 && Allotment_Plant(i, 1 + ROLL(ALLOTMENT_CROP_COUNT - 1)) && ROLL(2))
                Allotment_Water(i);
        }
        if (run == 0) // at least one of these sells something
        {
            RANCH->hands[0] = (struct RanchHand){.who = RANCH_PERSON_BOON, .job = RANCH_JOB_STALL, .ticks = STALL_ALL};
            RANCH->account = RANCH->opening = 5000;
            FARM->goods[ALLOTMENT_GOOD_CUSHION] = 20;
        }
        days = run == 5 ? 60 : run == 0 ? 10 : 1 + ROLL(20);
        Keep(start);

        PassDays(days);
        Keep(atOnce);
        EXPECT(RanchBooks_AddUp());

        PutBack(start);
        for (i = 0; i < days; i++)
        {
            PassDays(1);
            EXPECT(RanchBooks_AddUp());
            EXPECT_GE(RANCH->account, 0);
        }
        Keep(oneByOne);
        ExpectSame(atOnce, oneByOne);

        // and by the hour, as it is for somebody who's playing
        if (days <= 10)
        {
            PutBack(start);
            for (i = 0; i < days * 4; i++)
            {
                FakeRtc_AdvanceTimeBy(0, 6, 0, 0);
                DoTimeBasedEvents();
            }
            Keep(oneByOne);
            ExpectSame(atOnce, oneByOne);
        }
        total = atOnce->block3.ranch.books[0][RANCH_BOOK_GOODS] + atOnce->block3.ranch.books[0][RANCH_BOOK_PRODUCE];
        worked += total != 0;
    }
    EXPECT_GT(worked, 0); // or it didn't prove anything
    Free(oneByOne);
    Free(atOnce);
    Free(start);
}

TEST("Ranch hands: the days are settled once, however often the clock's looked at or the game's saved")
{
    struct Snapshot *shot = Alloc(sizeof(*shot)), *again = Alloc(sizeof(*again));

    StartHands(WEEKDAY_MON);
    AddAnimal(0, SPECIES_WOOLOO);
    RANCH->feed = 50;
    Fund(20000);
    Hire(RANCH_PERSON_IKHWAN, RANCH_JOB_STOCK, STOCK_ALL);
    Hire(RANCH_PERSON_BOON, RANCH_JOB_STALL, STALL_ALL);
    Hire(RANCH_PERSON_HANA, RANCH_JOB_FIELD, 1);
    FARM->goods[ALLOTMENT_GOOD_BREAD] = 40;
    FARM->seeds[ALLOTMENT_GOOD_CARROTS] = 20;
    Allotment_Plant(0, ALLOTMENT_GOOD_CARROTS);
    PassDays(3);
    Keep(shot);
    DoTimeBasedEvents();
    Keep(again);
    ExpectSame(shot, again);
    PutBack(shot); // what loading does
    DoTimeBasedEvents();
    DoTimeBasedEvents();
    Keep(again);
    ExpectSame(shot, again);
    EXPECT_EQ(FARM->goods[ALLOTMENT_GOOD_BREAD], 25);
    Free(again);
    Free(shot);
}

// ---------------------------------------------------------------- the account

TEST("Ranch books: money's only ever moved, and the account can't go below nothing")
{
    StartHands(WEEKDAY_MON);
    SetMoney(&gSaveBlock1Ptr->money, 5000);
    EXPECT(!RanchBooks_Move(5001));
    EXPECT(RanchBooks_Move(5000));
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
    EXPECT_EQ(RANCH->account, 5000);
    EXPECT(!RanchBooks_Move(-5001));
    EXPECT(RanchBooks_Move(-2000));
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 2000);
    EXPECT_EQ(RANCH->account, 3000);
    EXPECT_EQ(RANCH->paidIn, 3000);
    EXPECT_EQ(RanchBooks_GetProfit(0), 0); // it isn't earnings
    EXPECT(RanchBooks_AddUp());
    SetMoney(&gSaveBlock1Ptr->money, MAX_MONEY - 10);
    EXPECT(!RanchBooks_Move(-11)); // some of it would have been lost
    EXPECT(RanchBooks_Move(-10));
    EXPECT_EQ(RANCH->account, 2990);
    RanchBooks_Add(RANCH_BOOK_ORDERS, 99999999);
    EXPECT_EQ(RANCH->account, 9999999);
    EXPECT(RanchBooks_AddUp());
    RanchBooks_Add(RANCH_BOOK_WAGES, -99999999);
    EXPECT_EQ(RANCH->account, 0);
    EXPECT(RanchBooks_AddUp());
}

TEST("Ranch books: each market starts a new page")
{
    StartHands(WEEKDAY_MON);
    Fund(10000);
    Hire(RANCH_PERSON_BOON, RANCH_JOB_STALL, 1 << RANCH_STALL_PRODUCE);
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_WAGES], -800);
    FARM->goods[ALLOTMENT_GOOD_WOOL] = 20;
    PassDays(2); // Monday and Tuesday
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_PRODUCE], 0);
    PassDays(1); // the market on Wednesday
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_PRODUCE], 15 * 200 * 90 / 100);
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_WAGES], -800);
    EXPECT_EQ(RANCH->books[1][RANCH_BOOK_WAGES], -800);
    EXPECT_EQ(RANCH->books[1][RANCH_BOOK_PRODUCE], 0);
    EXPECT_EQ(RANCH->opening, 9200);
    EXPECT_EQ(RANCH->account, 9200 + 2700 - 800);
    EXPECT((RANCH->questsDone >> RANCH_QUEST_BOOKS) & 1);
    PassDays(2);
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_PRODUCE], 2700); // and it stays until the next
    PassDays(1);
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_PRODUCE], 5 * 200 * 90 / 100);
    EXPECT_EQ(RANCH->books[1][RANCH_BOOK_PRODUCE], 2700);
    EXPECT_EQ(FARM->goods[ALLOTMENT_GOOD_WOOL], 0);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
    EXPECT(RanchBooks_AddUp());
}

TEST("Ranch books: what costs are charged, and when")
{
    StartHands(WEEKDAY_WED);
    RANCH->loanPaymentsLeft = 2;
    Fund(1999);
    PassDays(1);
    EXPECT_EQ(RANCH->account, 899); // the loan, but no running costs while Deng's still teaching
    RANCH->quest = RANCH_QUEST_COUNT;
    PassDays(3);
    EXPECT_EQ(RANCH->account, 399);
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_UPKEEP], -500);
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_LOAN], 0); // missed
    EXPECT_EQ(RANCH->loanPaymentsLeft, 1);
    PassDays(21);
    EXPECT_EQ(RANCH->account, 399);
    EXPECT_EQ(RANCH->loanPaymentsLeft, 1); // it's never more than it was
    EXPECT(RanchBooks_AddUp());
}

// ---------------------------------------------------------------- hiring

TEST("Ranch hands: one to begin with, and three with a bunkhouse")
{
    StartHands(WEEKDAY_MON);
    RANCH->buildings &= ~(1 << RANCH_BUILDING_BUNKHOUSE);
    EXPECT_EQ(RanchHands_Hire(RANCH_PERSON_HANA), RANCH_HIRE_NO_MONEY);
    EXPECT_EQ(RanchHands_Count(), 0);
    Fund(10000);
    EXPECT_EQ(RanchHands_Hire(RANCH_PERSON_HANA), RANCH_HIRE_DONE);
    EXPECT_EQ(RanchHands_Hire(RANCH_PERSON_HANA), RANCH_HIRE_ALREADY);
    EXPECT_EQ(RanchHands_Hire(RANCH_PERSON_BOON), RANCH_HIRE_NO_ROOM);
    EXPECT_EQ(RANCH->account, 9200);
    SetMoney(&gSaveBlock1Ptr->money, 8000);
    EXPECT(Ranch_CanBuild(RANCH_BUILDING_BUNKHOUSE));
    EXPECT_EQ(Ranch_Build(RANCH_BUILDING_BUNKHOUSE), RANCH_BUY_DONE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
    EXPECT_EQ(RANCH->account, 9200);
    EXPECT(!Ranch_CanBuild(RANCH_BUILDING_BUNKHOUSE));
    EXPECT_EQ(RanchHands_Hire(RANCH_PERSON_BOON), RANCH_HIRE_DONE);
    EXPECT_EQ(RanchHands_Hire(RANCH_PERSON_TAN), RANCH_HIRE_DONE);
    EXPECT_EQ(RanchHands_Hire(RANCH_PERSON_IKHWAN), RANCH_HIRE_NO_ROOM);
    EXPECT_EQ(RANCH->account, 7600);
}

TEST("Ranch hands: hiring somebody on a market day doesn't cost two wages")
{
    StartHands(WEEKDAY_WED);
    Fund(10000);
    Hire(RANCH_PERSON_HANA, RANCH_JOB_FIELD, 0);
    EXPECT_EQ(RANCH->account, 9200);
    PassDays(1);
    EXPECT_EQ(RANCH->account, 9200);
    PassDays(3);
    EXPECT_EQ(RANCH->account, 8400);
}

TEST("Ranch hands: better pay teaches faster, and nobody forgets")
{
    u32 wage = 0, markets = 0, hand, i;

    PARAMETRIZE { wage = RANCH_WAGE_LOW; markets = 6; }
    PARAMETRIZE { wage = RANCH_WAGE_FAIR; markets = 3; }
    PARAMETRIZE { wage = RANCH_WAGE_GENEROUS; markets = 2; }
    StartHands(WEEKDAY_MON);
    Fund(200000);
    hand = Hire(RANCH_PERSON_HANA, RANCH_JOB_STOCK, 0);
    RanchHands_SetWage(hand, wage);
    EXPECT_EQ(RanchHands_GetStars(RANCH_PERSON_HANA, RANCH_JOB_STOCK), 1);
    EXPECT_EQ(RanchHands_GetStars(RANCH_PERSON_HANA, RANCH_JOB_FIELD), 2); // what she likes doing
    for (i = 0; i < markets; i++)
    {
        EXPECT_EQ(RanchHands_GetStars(RANCH_PERSON_HANA, RANCH_JOB_STOCK), 1);
        do
            PassDays(1);
        while (GetDayOfWeek() != WEEKDAY_THU && GetDayOfWeek() != WEEKDAY_SUN);
    }
    EXPECT_EQ(RanchHands_GetStars(RANCH_PERSON_HANA, RANCH_JOB_STOCK), 2);
    RanchHands_LetGo(hand);
    EXPECT_EQ(RanchHands_Count(), 0);
    EXPECT_EQ(RanchHands_GetStars(RANCH_PERSON_HANA, RANCH_JOB_STOCK), 2);
    Hire(RANCH_PERSON_TAN, RANCH_JOB_STALL, 0);
    hand = Hire(RANCH_PERSON_HANA, RANCH_JOB_STOCK, 0);
    EXPECT_EQ(RanchHands_GetStars(RANCH_PERSON_HANA, RANCH_JOB_STOCK), 2);
    RanchHands_SetWage(hand, wage);
    for (i = 0; i < 10; i++)
        PassDays(28);
    EXPECT_EQ(RanchHands_GetStars(RANCH_PERSON_HANA, RANCH_JOB_STOCK), 5);
    EXPECT_EQ(RanchHands_GetStars(RANCH_PERSON_HANA, RANCH_JOB_FIELD), 5);
    EXPECT_EQ(RanchHands_GetProgress(RANCH_PERSON_HANA), 100);
}

TEST("Ranch hands: anybody who can't be paid stays at home, and is back as soon as they can be")
{
    u32 hand;

    StartHands(WEEKDAY_WED);
    AddAnimal(10, SPECIES_WOOLOO); // not one Deng feeds
    AddAnimal(0, SPECIES_WOOLOO);
    while (RANCH->feed < 50)
        Ranch_AddFeed(1);
    Fund(1000);
    hand = Hire(RANCH_PERSON_IKHWAN, RANCH_JOB_STOCK, STOCK_ALL);
    EXPECT_EQ(RANCH->account, 200);
    PassDays(3); // it was paid for Wednesday's market
    EXPECT(!RANCH->hands[hand].away);
    EXPECT(!RANCH->animals[10].hungry);
    PassDays(1); // Saturday's
    EXPECT(RANCH->hands[hand].away);
    EXPECT_EQ(RanchHands_CountAway(), 1);
    EXPECT_EQ(RANCH->account, 200); // and nothing's owed
    PassDays(20);
    EXPECT(RANCH->hands[hand].away);
    EXPECT_EQ(RANCH->hands[hand].who, RANCH_PERSON_IKHWAN);
    EXPECT_EQ(RANCH->account, 200);
    EXPECT_EQ(Ranch_GetNews(), RANCH_NEWS_SHORT);
    SetMoney(&gSaveBlock1Ptr->money, 1000);
    EXPECT(RanchBooks_Move(599));
    EXPECT(RANCH->hands[hand].away);
    EXPECT(RanchBooks_Move(1));
    EXPECT(!RANCH->hands[hand].away);
    EXPECT_EQ(RANCH->account, 0);
    EXPECT(RanchBooks_AddUp());
}

// ---------------------------------------------------------------- their work

TEST("Ranch hands: a new one does about half the work, and an expert all of it")
{
    u32 stars = 0, animals = 0, plots = 0, i, tended = 0, fed = 0;

    PARAMETRIZE { stars = 1; animals = 9;  plots = 24; }
    PARAMETRIZE { stars = 3; animals = 13; plots = 34; }
    PARAMETRIZE { stars = 5; animals = 18; plots = 48; }
    StartHands(WEEKDAY_SUN);
    Fund(50000);
    for (i = 0; i < RANCH_HERD_COUNT; i++)
        AddAnimal(i, SPECIES_TAUROS);
    RANCH->feed = 99;
    FARM->seeds[ALLOTMENT_GOOD_PUMPKINS] = 99;
    for (i = 0; i < ALLOTMENT_PLOT_COUNT; i++)
        EXPECT(Allotment_Plant(i, ALLOTMENT_GOOD_PUMPKINS));
    RANCH->hands[Hire(RANCH_PERSON_BOON, RANCH_JOB_STOCK, STOCK_ALL)].skill = (stars - 1) * 6;
    RANCH->hands[Hire(RANCH_PERSON_TAN, RANCH_JOB_FIELD, 0xF)].skill = (stars - 1) * 6;
    FakeRtc_ForwardTimeTo(23, 59, 0);
    DoTimeBasedEvents();
    for (i = 0; i < ALLOTMENT_PLOT_COUNT; i++)
        FARM->plots[i].minutesLeft = 240, FARM->plots[i].stage = 0;
    FakeRtc_AdvanceTimeBy(0, 0, 1, 0);
    DoTimeBasedEvents();
    for (i = 0; i < ALLOTMENT_PLOT_COUNT; i++)
        tended += Allotment_IsWatered(i);
    for (i = 0; i < RANCH_HERD_COUNT; i++)
        fed += !RANCH->animals[i].hungry;
    EXPECT_EQ(tended, plots);
    EXPECT_EQ(fed, min(animals + 6, 18)); // Deng's six as well
    EXPECT_EQ(RANCH->feed, 99 - min(animals + 6, 18));
}

TEST("Ranch hands: a field hand keeps to the chosen beds, sows what was there and picks nothing that won't fit")
{
    u32 i;

    StartHands(WEEKDAY_SUN);
    Fund(50000);
    FARM->seeds[ALLOTMENT_GOOD_CARROTS] = 40;
    for (i = 0; i < 2 * ALLOTMENT_PLOTS_PER_BED; i++)
        EXPECT(Allotment_Plant(i, ALLOTMENT_GOOD_CARROTS));
    EXPECT_EQ(FARM->seeds[ALLOTMENT_GOOD_CARROTS], 16);
    RANCH->hands[Hire(RANCH_PERSON_HANA, RANCH_JOB_FIELD, 1 << 1)].skill = 24;
    PassDays(1);
    for (i = 0; i < ALLOTMENT_PLOTS_PER_BED; i++)
        EXPECT_EQ((u32)FARM->plots[i].stage, ALLOTMENT_STAGE_RIPE); // nobody's touched them
    EXPECT_EQ(FARM->goods[ALLOTMENT_GOOD_CARROTS], 12 * 2 * 90 / 100); // dry until then
    EXPECT_EQ(FARM->seeds[ALLOTMENT_GOOD_CARROTS], 4);
    PassDays(1);
    EXPECT_EQ(FARM->goods[ALLOTMENT_GOOD_CARROTS], 21 + 12 * 4 * 90 / 100); // and well watered since
    EXPECT_EQ(FARM->seeds[ALLOTMENT_GOOD_CARROTS], 0);
    for (i = ALLOTMENT_PLOTS_PER_BED; i < 2 * ALLOTMENT_PLOTS_PER_BED; i++)
        EXPECT_EQ((u32)FARM->plots[i].crop, i < ALLOTMENT_PLOTS_PER_BED + 4 ? ALLOTMENT_GOOD_CARROTS : ALLOTMENT_GOOD_NONE);
    FARM->goods[ALLOTMENT_GOOD_CARROTS] = 99;
    PassDays(5);
    EXPECT_EQ(FARM->goods[ALLOTMENT_GOOD_CARROTS], 99);
    for (i = ALLOTMENT_PLOTS_PER_BED; i < ALLOTMENT_PLOTS_PER_BED + 4; i++)
        EXPECT_EQ((u32)FARM->plots[i].stage, ALLOTMENT_STAGE_RIPE); // they're still there
}

TEST("Ranch hands: what a stock hand collects goes in the store, and what doesn't fit stays where it is")
{
    u32 i, waiting = 0;

    StartHands(WEEKDAY_SUN);
    Fund(50000);
    for (i = 0; i < 6; i++)
    {
        AddAnimal(i, SPECIES_WOOLOO);
        RANCH->animals[i].produce = 5;
    }
    FARM->goods[ALLOTMENT_GOOD_WOOL] = 89;
    Hire(RANCH_PERSON_IKHWAN, RANCH_JOB_STOCK, 1 << RANCH_STOCK_COLLECT);
    PassDays(1); // there's no feed, so nothing new
    for (i = 0; i < 6; i++)
        waiting += RANCH->animals[i].produce;
    EXPECT_EQ(FARM->goods[ALLOTMENT_GOOD_WOOL], 99);
    EXPECT_EQ(waiting, 20);
    EXPECT_EQ(Ranch_CountHerd(), 6);
}

TEST("Ranch hands: a stall keeper sells what was asked for, at nine tenths, and only while the price is good")
{
    u32 wanted, glut, day, crop;

    StartHands(WEEKDAY_WED);
    Fund(50000);
    RANCH->hands[Hire(RANCH_PERSON_BOON, RANCH_JOB_STALL, STALL_ALL | 1 << RANCH_STALL_KEEP_TEN)].skill = 24;
    RtcCalcLocalTime();
    day = gLocalTime.days;
    Allotment_GetDemand(day, &wanted, &glut);
    for (crop = 1; crop == wanted || crop == glut; crop++)
        ;
    FARM->goods[ALLOTMENT_GOOD_BREAD] = 12;
    FARM->goods[ALLOTMENT_GOOD_EGGS] = 40;
    FARM->goods[ALLOTMENT_GOOD_FEED] = 40;
    FARM->goods[glut] = 40;
    FARM->goods[crop] = 10;
    EXPECT_EQ(Allotment_Sell(ALLOTMENT_GOOD_EGGS, ALLOTMENT_BUYER_BAKER, 5), 5 * 121); // the player's been first
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 605);
    PassDays(1);
    EXPECT_EQ(FARM->goods[ALLOTMENT_GOOD_BREAD], 10);
    EXPECT_EQ(FARM->goods[ALLOTMENT_GOOD_EGGS], 25); // ten more, and they'd had enough
    EXPECT_EQ(FARM->goods[ALLOTMENT_GOOD_FEED], 40); // that's the animals'
    EXPECT_EQ(FARM->goods[glut], 40);
    EXPECT_EQ(FARM->goods[crop], 10);
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_PRODUCE], 10 * Allotment_GetStallPrice(ALLOTMENT_GOOD_EGGS, Allotment_GetBestStall(ALLOTMENT_GOOD_EGGS, day), day) * 90 / 100);
    EXPECT_EQ(RANCH->books[0][RANCH_BOOK_GOODS], 2 * Allotment_GetStallPrice(ALLOTMENT_GOOD_BREAD, ALLOTMENT_BUYER_BAKER, day) * 90 / 100);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 605);
}

TEST("Ranch hands: doing it in person always earns a bit more")
{
    u32 good, count, day, byHand;

    StartHands(WEEKDAY_WED);
    RtcCalcLocalTime();
    day = gLocalTime.days;
    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        for (count = 1; count <= 15; count += 7)
        {
            u32 inPerson, stall = Allotment_GetBestStall(good, day);

            if (stall == ALLOTMENT_BUYER_MERCHANT)
                continue;
            StartHands(WEEKDAY_WED);
            RtcCalcLocalTime();
            Fund(800);
            Hire(RANCH_PERSON_BOON, RANCH_JOB_STALL, STALL_ALL);
            FARM->goods[good] = count;
            inPerson = Allotment_GetSalePrice(good, Allotment_GetBestStall(good, gLocalTime.days), count);
            PassDays(1);
            byHand = RANCH->books[0][RANCH_BOOK_GOODS] + RANCH->books[0][RANCH_BOOK_PRODUCE];
            EXPECT_LT(byHand, inPerson);
        }
    }

    // and in the beds: the same crop, sown and watered twice either way
    for (good = 1; good < ALLOTMENT_CROP_COUNT; good++)
    {
        u32 i, picked = 0;

        StartHands(WEEKDAY_SUN);
        Fund(800);
        FARM->seeds[good] = 99;
        for (i = 0; i < ALLOTMENT_PLOTS_PER_BED; i++)
        {
            Allotment_Plant(i, good);
            FARM->plots[i].stage = ALLOTMENT_STAGE_RIPE;
            FARM->plots[i].watered = 3;
            picked += Allotment_GetYield(i);
        }
        Hire(RANCH_PERSON_HANA, RANCH_JOB_FIELD, 1);
        PassDays(1);
        EXPECT_LT(FARM->goods[good], picked);
        EXPECT_GE(FARM->goods[good], picked * 85 / 100);
    }
}
