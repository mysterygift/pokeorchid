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
#include "overworld.h"
#include "ranch.h"
#include "ranch_hands.h"
#include "ranch_shows.h"
#include "ranch_town.h"
#include "rtc.h"
#include "string_util.h"
#include "test/test.h"
#include "constants/allotment.h"
#include "constants/ranch.h"
#include "constants/region_map_sections.h"
#include "constants/siirtc.h"
#include "constants/species.h"
#include "../src/data/ranch_shows.h"

#define RANCH (&gSaveBlock3Ptr->ranch)
#define FARM (&gSaveBlock3Ptr->allotment)

// A ranch with everything built, at noon on a Tuesday
static void StartShows(void)
{
    Allotment_DebugReset();
    Ranch_DebugReset();
    Ranch_DebugOpen();
    ZeroPlayerPartyMons();
    FARM->land = 0xFF;
    FARM->state = ALLOTMENT_STATE_STARTED;
    RANCH->buildings = (1 << RANCH_BUILDING_COUNT) - 1;
    RANCH->quest = RANCH_QUEST_COUNT;
    RANCH->seed = 1234;
    SetMoney(&gSaveBlock1Ptr->money, 0);
    FakeRtc_ForwardTimeTo(12, 0, 0);
    DoTimeBasedEvents();
    while (GetDayOfWeek() != WEEKDAY_TUE)
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
    DoTimeBasedEvents();
}

static void AddAnimal(u32 animal, u32 species, u32 ivs, u32 friendship)
{
    struct Pokemon *mon = Alloc(sizeof(*mon));
    u8 value = friendship;

    CreateRandomMonWithIVs(mon, species, 20, ivs);
    SetMonData(mon, MON_DATA_FRIENDSHIP, &value);
    *Ranch_GetMon(animal) = mon->box;
    RANCH->animals[animal] = (struct RanchAnimal){0};
    Free(mon);
}

static void GoToShow(void)
{
    FakeRtc_AdvanceTimeBy(RanchShow_GetDaysLeft(), 0, 0, 0);
    DoTimeBasedEvents();
}

TEST("Ranch shows: there's one every fourth market day, and never without a ring")
{
    u32 day, weekday, shows = 0, last = 0;

    StartShows();
    for (day = 0; day < 70; day++)
    {
        weekday = GetDayOfWeek();
        if (RanchShow_GetDaysLeft() == 0)
        {
            EXPECT(weekday == WEEKDAY_SAT);
            EXPECT(RanchShow_IsOn());
            if (shows++ != 0)
                EXPECT_EQ(day - last, SHOW_DAYS);
            last = day;
        }
        else
        {
            EXPECT(!RanchShow_IsOn());
        }
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
    }
    EXPECT_EQ(shows, 5);
    RANCH->buildings &= ~(1 << RANCH_BUILDING_SHOW_RING);
    EXPECT_EQ(RanchShow_GetDaysLeft(), RANCH_NONE);
    EXPECT(!RanchShow_IsOn());
}

TEST("Ranch shows: they're a week away from the harvest festival, whichever day that's on")
{
    u32 day, shows = 0, festivals = 0, weekday = 0;

    PARAMETRIZE { weekday = WEEKDAY_WED; }
    PARAMETRIZE { weekday = WEEKDAY_SAT; }
    StartShows();
    Allotment_DebugFestival();
    while (GetDayOfWeek() != weekday)
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
    FARM->festivalHeld = TRUE;
    FARM->festivalDay = gLocalTime.days;
    for (day = 0; day < 56; day++)
    {
        bool32 festival = Allotment_GetFestival() == ALLOTMENT_FESTIVAL_TODAY, show = RanchShow_GetDaysLeft() == 0;

        EXPECT_EQ(festival, day % 14 == 0);
        EXPECT_EQ(show, day % 14 == 7);
        shows += show, festivals += festival;
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
    }
    EXPECT_EQ(shows, 4);
    EXPECT_EQ(festivals, 4);
}

TEST("Ranch shows: the judge is there from 6 AM to 8 PM, and takes one entry")
{
    StartShows();
    AddAnimal(0, SPECIES_TAUROS, 31, 255);
    FakeRtc_AdvanceTimeBy(RanchShow_GetDaysLeft(), 0, 0, 0);
    FakeRtc_ForwardTimeTo(SHOW_OPENS, 0, 0); // tomorrow morning: the day after the show
    EXPECT(!RanchShow_IsOn());
    EXPECT_EQ(RanchShow_Enter(0), RANCH_NONE);
    GoToShow();
    RANCH->animals[0].hungry = FALSE; // the bin's been empty for two weeks
    EXPECT(RanchShow_IsOn());
    EXPECT_NE(RanchShow_Enter(0), RANCH_NONE);
    EXPECT(RanchShow_IsOn());
    EXPECT_EQ(RanchShow_GetDaysLeft(), SHOW_DAYS);
    EXPECT_EQ(RanchShow_Enter(0), RANCH_NONE);
    FakeRtc_ForwardTimeTo(SHOW_CLOSES, 0, 0);
    EXPECT(!RanchShow_IsOn());
    FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
    DoTimeBasedEvents();
    EXPECT(!RANCH->showToday);
    EXPECT_EQ(RanchShow_GetDaysLeft(), SHOW_DAYS - 1);
}

TEST("Ranch shows: who can be entered")
{
    StartShows();
    GoToShow();
    AddAnimal(0, SPECIES_WOOLOO, 15, 100);
    EXPECT_EQ(RanchShow_Check(0), RANCH_SHOW_NOT_BRUSHED);
    RANCH->animals[0].brushed = TRUE;
    EXPECT_EQ(RanchShow_Check(0), RANCH_SHOW_READY);
    RANCH->animals[0].hungry = TRUE;
    EXPECT_EQ(RanchShow_Check(0), RANCH_SHOW_HUNGRY);
    RANCH->animals[0].daysToWork = 1;
    EXPECT_EQ(RanchShow_Check(0), RANCH_SHOW_YOUNG);
    RANCH->animals[0].dengs = TRUE;
    EXPECT_EQ(RanchShow_Check(0), RANCH_SHOW_DENGS);
    EXPECT_EQ(RanchShow_Enter(0), RANCH_NONE);
    EXPECT_EQ(RanchShow_Check(1), RANCH_SHOW_NOBODY);
    EXPECT_EQ(RanchShow_Check(RANCH_NONE), RANCH_SHOW_NOBODY);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 0);
}

TEST("Ranch shows: marks are for stars, knowing the player, a brush and being a Tauros")
{
    StartShows();
    AddAnimal(0, SPECIES_TAUROS, 31, 255);
    RANCH->animals[0].brushed = TRUE;
    EXPECT_EQ(RanchShow_GetMarks(0), 100);
    RANCH->animals[0].brushed = FALSE;
    EXPECT_EQ(RanchShow_GetMarks(0), 100 - BRUSHED_MARKS);
    AddAnimal(1, SPECIES_MILTANK, 31, 255);
    EXPECT_EQ(RanchShow_GetMarks(1), 100 - BRUSHED_MARKS - BORN_MARKS);
    AddAnimal(2, SPECIES_MILTANK, 0, 0);
    EXPECT_EQ(RanchShow_GetMarks(2), STAR_MARKS);
}

TEST("Ranch shows: they're in order, the prize matches, and it's the same if the player loads and tries again")
{
    struct RanchShow show, again;
    u32 i, j, place, money, wins, points;

    StartShows();
    for (i = 0; i < 60; i++)
    {
        GoToShow();
        AddAnimal(0, i % 2 ? SPECIES_TAUROS : SPECIES_WOOLOO, (i * 7) % 32, (i * 53) % 256);
        wins = RANCH->showWins = i % 8;
        RanchShow_Judge(0, &show);
        RanchShow_Judge(0, &again);
        for (j = 0; j < RANCH_SHOW_ENTRIES; j++)
        {
            EXPECT_EQ(show.marks[j], again.marks[j]);
            EXPECT_EQ(show.species[j], again.species[j]);
            EXPECT_EQ(show.places[j], again.places[j]);
            EXPECT(show.species[j] != SPECIES_NONE);
            EXPECT(show.marks[j] <= 100);
        }
        EXPECT_EQ(1 << show.places[0] | 1 << show.places[1] | 1 << show.places[2] | 1 << show.places[3], 0xF);
        EXPECT(show.rivals[0] != show.rivals[2] && show.rivals[0] != show.rivals[3] && show.rivals[2] != show.rivals[3]);
        for (j = 1; j < RANCH_SHOW_ENTRIES; j++)
        {
            EXPECT(show.marks[show.places[j - 1]] >= show.marks[show.places[j]]);
            if (show.marks[show.places[j - 1]] == show.marks[show.places[j]])
                EXPECT(show.places[j] != RANCH_SHOW_PLAYER);
        }
        money = GetMoney(&gSaveBlock1Ptr->money);
        points = RANCH->prosperity;
        place = RanchShow_Enter(0);
        EXPECT_EQ(show.places[place], RANCH_SHOW_PLAYER);
        EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), money + sPrizes[place].pays);
        EXPECT_EQ(RANCH->prosperity, points + sPrizes[place].points);
        EXPECT_EQ(RANCH->showWins, wins + (place == 0));
        SetMoney(&gSaveBlock1Ptr->money, 0);
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
        DoTimeBasedEvents();
    }
}

TEST("Ranch shows: anybody well looked after can win the first few, and only five stars can win them all")
{
    u32 i, stars, wins[RANCH_STARS_MAX + 1] = {0}, early[RANCH_STARS_MAX + 1] = {0};
    static const u8 sIvs[RANCH_STARS_MAX + 1] = {0, 0, 9, 16, 24, 31};
    static const u8 sFriendship[RANCH_STARS_MAX + 1] = {0, 0, 120, 160, 200, 255};
    struct RanchShow show;

    StartShows();
    for (stars = 2; stars <= RANCH_STARS_MAX; stars++)
        AddAnimal(stars, SPECIES_MILTANK, sIvs[stars], sFriendship[stars]);
    for (stars = 2; stars <= RANCH_STARS_MAX; stars++)
    {
        EXPECT_EQ(Ranch_GetStars(stars), stars);
        RANCH->animals[stars].brushed = TRUE;
    }
    for (i = 0; i < 40; i++)
    {
        RANCH->seed = i * 977;
        for (stars = 2; stars <= RANCH_STARS_MAX; stars++)
        {
            RANCH->showWins = 0;
            RanchShow_Judge(stars, &show);
            early[stars] += show.places[0] == RANCH_SHOW_PLAYER;
            RANCH->showWins = RIVAL_WINS + i;
            RanchShow_Judge(stars, &show);
            wins[stars] += show.places[0] == RANCH_SHOW_PLAYER;
        }
    }
    EXPECT(early[2] < 20);
    EXPECT(early[3] > 30);
    EXPECT_EQ(early[4], 40);
    EXPECT_EQ(wins[3], 0);
    EXPECT_EQ(wins[4], 0);
    EXPECT_EQ(wins[5], 40);
}

TEST("Ranch shows: what Deng will build, when, and what it costs")
{
    static const u8 sNew[] = {RANCH_BUILDING_MILKING_SHED, RANCH_BUILDING_BIG_BARN, RANCH_BUILDING_SHOW_RING};
    static const u16 sPrices[] = {8000, 15000, 15000};
    u32 i;

    StartShows();
    RANCH->buildings = 1 << RANCH_BUILDING_PADDOCK;
    RANCH->quest = RANCH_QUEST_BREED;
    for (i = 0; i < ARRAY_COUNT(sNew); i++)
        EXPECT(!Ranch_CanBuild(sNew[i]));
    RANCH->quest = RANCH_QUEST_HANDS;
    EXPECT(Ranch_CanBuild(RANCH_BUILDING_MILKING_SHED));
    EXPECT(!Ranch_CanBuild(RANCH_BUILDING_BIG_BARN)); // it wants the second paddock first
    RANCH->buildings |= 1 << RANCH_BUILDING_PADDOCK2;
    EXPECT(Ranch_CanBuild(RANCH_BUILDING_BIG_BARN));
    EXPECT(!Ranch_CanBuild(RANCH_BUILDING_SHOW_RING));
    RANCH->quest = RANCH_QUEST_COUNT;
    EXPECT(Ranch_CanBuild(RANCH_BUILDING_SHOW_RING));
    EXPECT_EQ(Ranch_GetCapacity(), 12);
    for (i = 0; i < ARRAY_COUNT(sNew); i++)
    {
        SetMoney(&gSaveBlock1Ptr->money, sPrices[i] - 1);
        EXPECT_EQ(Ranch_Build(sNew[i]), RANCH_BUY_NO_MONEY);
        EXPECT(!Ranch_HasBuilding(sNew[i]));
        SetMoney(&gSaveBlock1Ptr->money, sPrices[i] + 1);
        EXPECT_EQ(Ranch_Build(sNew[i]), RANCH_BUY_DONE);
        EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 1);
        EXPECT(!Ranch_CanBuild(sNew[i]));
    }
    EXPECT_EQ(Ranch_GetCapacity(), RANCH_HERD_COUNT);
}

TEST("Ranch shows: breeding orders pay a quarter more with a ring")
{
    u32 plain;

    StartShows();
    RANCH->order = (struct RanchOrder){.species = SPECIES_WOOLOO, .stars = 4, .daysLeft = 5};
    RANCH->buildings &= ~(1 << RANCH_BUILDING_SHOW_RING);
    plain = Ranch_GetOrderPays();
    RANCH->buildings |= 1 << RANCH_BUILDING_SHOW_RING;
    EXPECT_EQ(Ranch_GetOrderPays(), plain * 125 / 100);
}

// ---------------------------------------------------------------- all of it, in order

static void Sell(u32 good, u32 buyer)
{
    if (FARM->goods[good] != 0)
        Allotment_Sell(good, buyer, FARM->goods[good]);
}

static bool32 BuildIfPossible(u32 building)
{
    return Ranch_CanBuild(building) && GetMoney(&gSaveBlock1Ptr->money) >= Ranch_GetBuildingPrice(building) && Ranch_Build(building) == RANCH_BUY_DONE;
}

// The farm's crops are put in the store, at about ¥8,000 a market. Everything else is done as the player would do it, a day at a time
TEST("Ranch shows: it can be played from Deng's first lesson to Harvest Town and the show, with nothing but an ordinary farm's takings")
{
    static const u16 sSpecies[] = {SPECIES_MILTANK, SPECIES_CHANSEY, SPECIES_COMBEE, SPECIES_LILLIPUP, SPECIES_TAUROS, SPECIES_MAREEP};
    u32 i, day, weekday, markets = 0, found = 0, shows = 0, last = 0, quest = 0, level = 1, built = 0, lesson = 0;
    bool32 hired = FALSE;

    StartShows();
    RANCH->buildings = 0;
    RANCH->quest = RANCH_QUEST_PADDOCK;
    RANCH->questsDone = 0;
    RANCH->prosperity = 0;
    RANCH->townLevel = 1;
    gMapHeader.regionMapSectionId = MAPSEC_TIMAH_CITY; // where the player is when they ring Deng
    EXPECT_EQ(Ranch_BuyPaddock(TRUE), RANCH_BUY_DONE); // on the loan

    for (day = 0; day < 400 && (RanchTown_GetLevel() < RANCH_TOWN_LEVELS || RANCH->showWins == 0); day++)
    {
        FakeRtc_AdvanceTimeBy(1, 0, 0, 0);
        DoTimeBasedEvents();
        weekday = GetDayOfWeek();

        // Deng's lessons
        if (RANCH->quest == RANCH_QUEST_CARE)
            Ranch_BringPair();
        if (Ranch_GetQuestState() == RANCH_QUEST_DONE && RANCH->quest < RANCH_QUEST_COUNT)
        {
            if (RANCH->quest == RANCH_QUEST_FEED)
                Ranch_LearnHay();
            Ranch_StartNextQuest();
            quest = day;
        }
        EXPECT(RANCH->quest == RANCH_QUEST_COUNT || day - quest < 60); // never stuck on one
        if (RANCH->quest == RANCH_QUEST_PHONE)
            Ranch_GetPhoneReport(gStringVar4);
        if (RANCH->quest == RANCH_QUEST_FEED)
        {
            FARM->goods[ALLOTMENT_GOOD_WHEAT] += 2;
            Allotment_StartJob(ALLOTMENT_RECIPE_FEED, 2);
            Allotment_DebugFinishJobs();
            for (i = 0; i < ALLOTMENT_JOB_COUNT; i++)
                Allotment_CollectJob(i);
        }
        if (RANCH->quest == RANCH_QUEST_BREED && Ranch_GetParent(0, 0) == RANCH_NONE)
            Ranch_SetPair(0, 0, 1);
        if (RANCH->quest >= RANCH_QUEST_HANDS && !hired)
        {
            if (GetMoney(&gSaveBlock1Ptr->money) >= 4000)
                RanchBooks_Move(4000);
            hired = RanchHands_Hire(RANCH_PERSON_BOON) == RANCH_HIRE_DONE;
        }

        // the herd
        if (RANCH->feed < Ranch_CountHerd() * 2)
            Ranch_BuyFeed(min(24, GetMoney(&gSaveBlock1Ptr->money) / 25));
        if (RANCH->feed == 0)
            Ranch_CheckSpareFeed();
        if (day % 4 == 0 && Ranch_CountHerd() < Ranch_GetCapacity())
        {
            CreateRandomMonWithIVs(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 20, USE_RANDOM_IVS);
            CreateRandomMonWithIVs(&gParties[B_TRAINER_PLAYER][1], sSpecies[found++ % ARRAY_COUNT(sSpecies)], 20, USE_RANDOM_IVS);
            CalculatePlayerPartyCount();
            EXPECT_NE(Ranch_LeaveMon(1), RANCH_NONE);
        }
        for (i = 0; i < RANCH_HERD_COUNT; i++)
        {
            if (Ranch_IsEgg(i) && Ranch_IsEggReady(i))
                EXPECT(Ranch_HatchEgg(i));
            else if (Ranch_IsHere(i) && !Ranch_IsEgg(i))
            {
                Ranch_CareFor(i, RANCH_CARE_FEED);
                Ranch_CareFor(i, RANCH_CARE_BRUSH);
                Ranch_Collect(i);
            }
        }
        EXPECT_LE(Ranch_CountHerd(), Ranch_GetCapacity());

        // the market
        if (weekday == WEEKDAY_WED || weekday == WEEKDAY_SAT)
        {
            markets++;
            FARM->goods[ALLOTMENT_GOOD_VEG_BOX] = 10;
            FARM->goods[ALLOTMENT_GOOD_PICKLES] = 10;
            Sell(ALLOTMENT_GOOD_VEG_BOX, ALLOTMENT_BUYER_GREENGROCER);
            Sell(ALLOTMENT_GOOD_PICKLES, ALLOTMENT_BUYER_HONEY);
            if (RANCH->quest == RANCH_QUEST_BOOKS && hired)
                continue; // Boon sells the rest, for the books
            Sell(ALLOTMENT_GOOD_WOOL, ALLOTMENT_BUYER_FLORIST);
            Sell(ALLOTMENT_GOOD_MILK, ALLOTMENT_BUYER_BAKER);
            Sell(ALLOTMENT_GOOD_EGGS, ALLOTMENT_BUYER_BAKER);
            if (RANCH->account < 4000 && GetMoney(&gSaveBlock1Ptr->money) >= 6000)
                RanchBooks_Move(3000);
        }

        // what it's all spent on
        for (i = 0; i < RANCH_BUILDING_COUNT; i++)
            BuildIfPossible(i);
        if ((RANCH->buildings & ((1 << RANCH_BUILDING_COUNT) - 1)) == (1 << RANCH_BUILDING_COUNT) - 1)
        {
            for (i = RANCH_PROJECT_FIRST; i < RANCH_PROJECT_FIRST + RANCH_PROJECT_COUNT; i++)
                RanchTown_PayForProject(i);
        }
        if (RanchTown_GetLevel() != level || RANCH->buildings != built || RANCH->quest != lesson)
            Test_MgbaPrintf("market %d: lesson %d, buildings %d, town level %d, purse %d", markets, RANCH->quest, RANCH->buildings, RanchTown_GetLevel(), GetMoney(&gSaveBlock1Ptr->money));
        level = RanchTown_GetLevel(), built = RANCH->buildings, lesson = RANCH->quest;
        if (RanchShow_IsOn())
        {
            u32 best = RANCH_NONE;

            for (i = 0; i < RANCH_HERD_COUNT; i++)
            {
                if (RanchShow_Check(i) == RANCH_SHOW_READY && (best == RANCH_NONE || RanchShow_GetMarks(i) > RanchShow_GetMarks(best)))
                    best = i;
            }
            EXPECT_NE(best, RANCH_NONE);
            EXPECT_NE(RanchShow_Enter(best), RANCH_NONE);
            if (shows++ != 0)
                EXPECT_EQ(day - last, SHOW_DAYS);
            last = day;
        }
    }
    Test_MgbaPrintf("played to Harvest Town in %d markets and %d shows, with %d yen to spare", markets, shows, GetMoney(&gSaveBlock1Ptr->money));
    EXPECT_EQ(RANCH->quest, RANCH_QUEST_COUNT);
    EXPECT_EQ(RANCH->buildings & ((1 << RANCH_BUILDING_COUNT) - 1), (1 << RANCH_BUILDING_COUNT) - 1);
    EXPECT_EQ(RanchTown_GetLevel(), RANCH_TOWN_LEVELS);
    EXPECT(RANCH->showWins != 0);
    EXPECT(markets < 80);
}
