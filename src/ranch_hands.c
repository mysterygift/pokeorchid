// The Pinestamp ranch's account, its books, and the locals who can be hired to help (Part 2 of docs/orchid/pinestamp_allotments.md).
// Everything's in gSaveBlock3Ptr->ranch, with the rest of the ranch (src/ranch.c). The numbers to tune are in src/data/ranch_hands.h and
// the screens in src/ranch_books.c.
//
// Money only ever goes in and out of the account through RanchBooks_Add, which writes it down under a heading, and RanchBooks_Move, which
// is the player's own paying in and taking out. So the account is always what it was before this market, plus what's been paid in, plus
// what's in the books (RanchBooks_AddUp).
//
// The hands' work is settled for one day at a time, in the same order each day, and nothing in it is down to chance but what's down to chance
// for the player too. So ten days away come to the same as ten days at home.
#include "global.h"
#include "allotment.h"
#include "money.h"
#include "ranch.h"
#include "ranch_hands.h"
#include "ranch_town.h"
#include "rtc.h"
#include "constants/allotment.h"
#include "constants/event_objects.h"
#include "constants/siirtc.h"
#include "data/ranch_hands.h"

#define RANCH (&gSaveBlock3Ptr->ranch)
#define THIS_MARKET 0
#define LAST_MARKET 1
#define SKILL_MOST ((RANCH_STARS_MAX - 1) * SKILL_STEP)

STATIC_ASSERT(sizeof(struct RanchHand) == 4, RanchHandIsFourBytes);
STATIC_ASSERT(sizeof(struct Ranch) == 216, RanchIsTheSizeItWas);
STATIC_ASSERT(RANCH_JOB_COUNT <= 8 && RANCH_TICK_COUNT <= 4 && RANCH_WAGE_COUNT <= 4, RanchHandsFitTheSave);
STATIC_ASSERT(ALLOTMENT_BED_COUNT <= RANCH_TICK_COUNT, RanchBedsHaveATickEach);

// ---------------------------------------------------------------- the books

// Under one of RANCH_BOOK_*. Whatever doesn't fit in the account isn't written down either
void RanchBooks_Add(u32 heading, s32 amount)
{
    s32 was = RANCH->account;

    RANCH->account = min(max(was + amount, 0), RANCH_ACCOUNT_LIMIT);
    RANCH->books[THIS_MARKET][heading] += RANCH->account - was;
    Ranch_Changed();
}

s32 RanchBooks_GetProfit(u32 market)
{
    u32 heading;
    s32 profit = 0;

    for (heading = 0; heading < RANCH_BOOK_COUNT; heading++)
        profit += RANCH->books[market][heading];
    return profit;
}

bool32 RanchBooks_AddUp(void)
{
    return RANCH->account == RANCH->opening + RANCH->paidIn + RanchBooks_GetProfit(THIS_MARKET);
}

// At the start of each market
static void TurnPage(void)
{
    memcpy(RANCH->books[LAST_MARKET], RANCH->books[THIS_MARKET], sizeof(RANCH->books[0]));
    memset(RANCH->books[THIS_MARKET], 0, sizeof(RANCH->books[0]));
    RANCH->opening = RANCH->account;
    RANCH->paidIn = 0;
}

// TRUE if it could be paid. Nobody's ever paid in part
static bool32 Pay(u32 heading, u32 amount)
{
    if (RANCH->account < (s32)amount)
        return FALSE;
    RanchBooks_Add(heading, -(s32)amount);
    return TRUE;
}

static bool32 IsMarketDay(u32 weekday)
{
    return weekday == WEEKDAY_WED || weekday == WEEKDAY_SAT;
}

// Anybody who's been waiting at home for their money
static void PayThoseAway(void)
{
    u32 i;

    for (i = 0; i < RANCH_HAND_COUNT; i++)
    {
        struct RanchHand *hand = &RANCH->hands[i];

        if (hand->who != RANCH_PERSON_NONE && hand->away && Pay(RANCH_BOOK_WAGES, sWages[hand->wage].pay))
        {
            hand->away = FALSE;
            hand->paid = IsMarketDay(GetDayOfWeek()); // and not again tonight
        }
    }
}

// From the player's purse to the account, or back if it's less than 0. All of it or nothing
bool32 RanchBooks_Move(s32 amount)
{
    u32 *purse = &gSaveBlock1Ptr->money;

    if (amount >= 0)
    {
        if (!IsEnoughMoney(purse, amount) || RANCH->account + amount > RANCH_ACCOUNT_LIMIT)
            return FALSE;
        RemoveMoney(purse, amount);
    }
    else
    {
        if (RANCH->account < -amount || GetMoney(purse) + -amount > MAX_MONEY)
            return FALSE;
        AddMoney(purse, -amount);
    }
    RANCH->account += amount;
    RANCH->paidIn += amount;
    PayThoseAway();
    Ranch_Changed();
    return TRUE;
}

// ---------------------------------------------------------------- who works here

u32 RanchHands_GetMost(void)
{
    return Ranch_HasBuilding(RANCH_BUILDING_BUNKHOUSE) ? RANCH_HAND_COUNT : HANDS_AT_FIRST;
}

u32 RanchHands_Count(void)
{
    u32 i, count = 0;

    for (i = 0; i < RANCH_HAND_COUNT; i++)
        count += RANCH->hands[i].who != RANCH_PERSON_NONE;
    return count;
}

u32 RanchHands_CountAway(void)
{
    u32 i, count = 0;

    for (i = 0; i < RANCH_HAND_COUNT; i++)
        count += RANCH->hands[i].who != RANCH_PERSON_NONE && RANCH->hands[i].away;
    return count;
}

// Their place in hands[], or RANCH_NONE if they don't work here
u32 RanchHands_Find(u32 who)
{
    u32 i;

    for (i = 0; i < RANCH_HAND_COUNT; i++)
    {
        if (who != RANCH_PERSON_NONE && RANCH->hands[i].who == who)
            return i;
    }
    return RANCH_NONE;
}

bool32 RanchHands_IsWorking(u32 hand, u32 job)
{
    return RANCH->hands[hand].who != RANCH_PERSON_NONE && !RANCH->hands[hand].away && RANCH->hands[hand].job == job;
}

// Whether anybody does
bool32 RanchHands_Do(u32 job, u32 tick)
{
    u32 i;

    for (i = 0; i < RANCH_HAND_COUNT; i++)
    {
        if (RanchHands_IsWorking(i, job) && (RANCH->hands[i].ticks >> tick) & 1)
            return TRUE;
    }
    return FALSE;
}

static u32 GetSkill(u32 who)
{
    u32 hand = RanchHands_Find(who);

    return hand != RANCH_NONE ? RANCH->hands[hand].skill : max(RANCH->skills[who - 1], (sPeople[who].stars - 1) * SKILL_STEP);
}

// At a job, or at any they've no liking for
u32 RanchHands_GetStars(u32 who, u32 job)
{
    u32 stars = 1 + GetSkill(who) / SKILL_STEP;

    if (job == sPeople[who].likes)
        stars += FAVOURITE_STARS;
    return min(stars, RANCH_STARS_MAX);
}

// Percent of the way to the next star
u32 RanchHands_GetProgress(u32 who)
{
    u32 skill = GetSkill(who);

    return skill >= SKILL_MOST ? 100 : skill % SKILL_STEP * 100 / SKILL_STEP;
}

u32 RanchHands_GetWage(u32 wage)
{
    return sWages[wage].pay;
}

const u8 *RanchHands_GetName(u32 who)
{
    return sPeople[who].name;
}

const u8 *RanchHands_GetSaying(u32 who)
{
    return sPeople[who].says;
}

u32 RanchHands_GetFavourite(u32 who)
{
    return sPeople[who].likes;
}

u32 RanchHands_GetGraphics(u32 who)
{
    return sPeople[who].graphics;
}

u32 RanchHands_GetTownId(u32 who)
{
    return sPeople[who].townId;
}

const u8 *RanchHands_GetJobName(u32 job)
{
    static const u8 *const sNames[RANCH_JOB_COUNT] =
    {
        [RANCH_JOB_NONE]  = COMPOUND_STRING("Nothing yet"),
        [RANCH_JOB_FIELD] = COMPOUND_STRING("Field hand"),
        [RANCH_JOB_STOCK] = COMPOUND_STRING("Stock hand"),
        [RANCH_JOB_STALL] = COMPOUND_STRING("Stall keeper"),
        [RANCH_JOB_DRIVER] = COMPOUND_STRING("Driver"),
    };

    return sNames[job];
}

// On low pay and at what they like doing, to begin with. The first wage is paid there and then, and the next at the next market: on a
// market day that's the one after. Returns RANCH_HIRE_*
u32 RanchHands_Hire(u32 who)
{
    u32 i;

    if (RanchHands_Find(who) != RANCH_NONE)
        return RANCH_HIRE_ALREADY;
    if (RanchHands_Count() >= RanchHands_GetMost())
        return RANCH_HIRE_NO_ROOM;
    if (!Pay(RANCH_BOOK_WAGES, sWages[RANCH_WAGE_LOW].pay))
        return RANCH_HIRE_NO_MONEY;
    for (i = 0; RANCH->hands[i].who != RANCH_PERSON_NONE; i++)
        ;
    RANCH->hands[i] = (struct RanchHand)
    {
        .who = who,
        .skill = GetSkill(who),
        .wage = RANCH_WAGE_LOW,
        .paid = IsMarketDay(GetDayOfWeek()),
    };
    RanchHands_SetJob(i, sPeople[who].likes);
    Ranch_DidQuest(RANCH_QUEST_HANDS);
    return RANCH_HIRE_DONE;
}

// They'd come back, and as good at it as they were
void RanchHands_LetGo(u32 hand)
{
    if (RANCH->hands[hand].who == RANCH_PERSON_NONE)
        return;
    RANCH->skills[RANCH->hands[hand].who - 1] = RANCH->hands[hand].skill;
    RANCH->hands[hand] = (struct RanchHand){0};
    Ranch_Changed();
}

void RanchHands_SetJob(u32 hand, u32 job)
{
    RANCH->hands[hand].job = job;
    RANCH->hands[hand].ticks = sDefaultTicks[job];
    Ranch_Changed();
}

void RanchHands_SetTick(u32 hand, u32 tick, bool32 on)
{
    if (on)
        RANCH->hands[hand].ticks |= 1 << tick;
    else
        RANCH->hands[hand].ticks &= ~(1 << tick);
    Ranch_Changed();
}

// From the next market
void RanchHands_SetWage(u32 hand, u32 wage)
{
    RANCH->hands[hand].wage = wage;
    Ranch_Changed();
}

// ---------------------------------------------------------------- a day's work

// How much of `all` a hand gets round to
static u32 GetShare(const struct RanchHand *hand, u32 all)
{
    return (all * sStarWork[RanchHands_GetStars(hand->who, hand->job)] + 99) / 100;
}

// Before the animals' day is settled. Deng sees to the first few alone, so a hand starts with the others
void RanchHands_FeedAndBrush(u32 day)
{
    u32 i, j, left, animal;

    for (i = 0; i < RANCH_HAND_COUNT; i++)
    {
        const struct RanchHand *hand = &RANCH->hands[i];

        if (!RanchHands_IsWorking(i, RANCH_JOB_STOCK))
            continue;
        left = GetShare(hand, ALL_ANIMALS);
        for (j = 0; j < RANCH_HERD_COUNT && left != 0 && (hand->ticks >> RANCH_STOCK_FEED) & 1; j++)
            left -= Ranch_HandFeeds((j + RANCH_PADDOCK_SIZE) % RANCH_HERD_COUNT);
        left = GetShare(hand, ALL_ANIMALS);
        for (j = 0; j < RANCH_HERD_COUNT && left != 0 && (hand->ticks >> RANCH_STOCK_BRUSH) & 1; j++)
        {
            animal = (day * RANCH_PADDOCK_SIZE + j) % RANCH_HERD_COUNT; // so that everybody has a turn
            left -= Ranch_HandBrushes(animal, HAND_BRUSH_FRIENDSHIP);
        }
    }
}

// What they find goes in the store or the Bag, and anything there's no room for stays with the animal
static void Collect(const struct RanchHand *hand, u32 day)
{
    u32 i, left = Ranch_HasHerder() ? RANCH_HERD_COUNT : GetShare(hand, ALL_ANIMALS);

    for (i = 0; i < RANCH_HERD_COUNT && left != 0; i++)
        left -= Ranch_Collect((day * RANCH_PADDOCK_SIZE + i) % RANCH_HERD_COUNT) != 0;
}

// Which of a stall keeper's ticks a good goes with. RANCH_TICK_COUNT for feed, which is the animals'
static u32 GetTickFor(u32 good)
{
    switch (good)
    {
    case ALLOTMENT_GOOD_NONE:
    case ALLOTMENT_GOOD_FEED:
        return RANCH_TICK_COUNT;
    case ALLOTMENT_GOOD_STRAW:
    case ALLOTMENT_GOOD_RICE:
        return RANCH_STALL_CROPS;
    case ALLOTMENT_GOOD_WOOL:
    case ALLOTMENT_GOOD_MILK:
    case ALLOTMENT_GOOD_EGGS:
        return RANCH_STALL_PRODUCE;
    default:
        return good < ALLOTMENT_CROP_COUNT ? RANCH_STALL_CROPS : RANCH_STALL_MADE;
    }
}

// For a stall keeper or a driver: the dearest first, at the best price there was that day. The stalls have had enough sooner or later,
// and there's only so much room on the plane. What's promised to somebody stays in the store
static void Sell(const struct RanchHand *hand, u32 day)
{
    bool32 driver = hand->job == RANCH_JOB_DRIVER;
    u32 good, best, count, yen, keep, left = GetShare(hand, driver ? ALL_CARGO : ALL_SALES);
    u16 prices[ALLOTMENT_GOOD_COUNT] = {0};

    for (good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
    {
        u32 tick = GetTickFor(good);

        if (tick != RANCH_TICK_COUNT && (hand->ticks >> tick) & 1)
            prices[good] = Allotment_GetStallPrice(good, driver ? ALLOTMENT_BUYER_CARGO : Allotment_GetBestStall(good, day), day);
    }
    while (left != 0)
    {
        for (best = 0, good = 1; good < ALLOTMENT_GOOD_COUNT; good++)
        {
            if (prices[good] > prices[best])
                best = good;
        }
        if (prices[best] == 0)
            return;
        keep = RanchTown_GetPromised(best) + ((hand->ticks >> RANCH_STALL_KEEP_TEN) & 1 ? KEEP_BACK : 0);
        count = driver ? Allotment_HandLoads(best, left, keep) : Allotment_HandSells(best, day, left, keep);
        if (count != 0)
        {
            yen = count * prices[best] * HANDS_PERCENT / 100;
            RanchBooks_Add(GetTickFor(best) == RANCH_STALL_PRODUCE ? RANCH_BOOK_PRODUCE : RANCH_BOOK_GOODS, yen);
            if (!driver)
                RanchTown_AddSale(yen, 100);
        }
        left -= count;
        prices[best] = 0;
    }
}

// A driver's no use without something to pull the cart
bool32 RanchHands_CanDrive(void)
{
    return Ranch_HasWorker(RANCH_WORK_HAULAGE);
}

// Deng's last lesson is to make a profit with somebody to pay
static void CheckProfit(void)
{
    if (RanchBooks_GetProfit(THIS_MARKET) > 0 && RANCH->books[THIS_MARKET][RANCH_BOOK_WAGES] != 0)
        Ranch_DidQuest(RANCH_QUEST_BOOKS);
}

// What was promised to somebody, what the hands sold, then the wages, what it costs to keep the place up, and the loan. Whatever can't be paid waits
static void SettleMarket(u32 day)
{
    u32 i;

    CheckProfit(); // with whatever orders there've been since the last one
    TurnPage();
    RanchTown_DeliverContracts();
    for (i = 0; i < RANCH_HAND_COUNT; i++)
    {
        if (RanchHands_IsWorking(i, RANCH_JOB_STALL) || (RanchHands_IsWorking(i, RANCH_JOB_DRIVER) && RanchHands_CanDrive()))
            Sell(&RANCH->hands[i], day);
    }
    RanchTown_EndMarket();
    for (i = 0; i < RANCH_HAND_COUNT; i++)
    {
        struct RanchHand *hand = &RANCH->hands[i];

        if (hand->who == RANCH_PERSON_NONE)
            continue;
        if (hand->paid && !hand->away)
        {
            hand->paid = FALSE;
            continue;
        }
        hand->paid = FALSE;
        if (!hand->away)
            hand->skill = min(hand->skill + sWages[hand->wage].points, SKILL_MOST);
        hand->away = !Pay(RANCH_BOOK_WAGES, sWages[hand->wage].pay);
        if (!hand->away) // it's spent in Pinestamp
            RanchTown_AddSale(sWages[hand->wage].pay, WAGES_WORTH);
    }
    if (RANCH->quest == RANCH_QUEST_COUNT) // not while they're still learning
        Pay(RANCH_BOOK_UPKEEP, RUNNING_COSTS);
    Ranch_PayLoan();
    CheckProfit();
}

// The market, then whatever's been made and grown since. `day` is the one that's just gone, as gLocalTime counts them
void RanchHands_EndDay(u32 day, u32 weekday)
{
    u32 i;

    if (IsMarketDay(weekday))
        SettleMarket(day);
    for (i = 0; i < RANCH_HAND_COUNT; i++)
    {
        if (RanchHands_IsWorking(i, RANCH_JOB_STOCK) && (RANCH->hands[i].ticks >> RANCH_STOCK_COLLECT) & 1)
            Collect(&RANCH->hands[i], day);
        if (RanchHands_IsWorking(i, RANCH_JOB_FIELD))
            Allotment_HandTends(RANCH->hands[i].ticks, GetShare(&RANCH->hands[i], ALL_PLOTS), HANDS_PERCENT);
    }
}
