// Pinestamp's prosperity, its projects, the contracts and the cargo hall: everything worth tuning is here (Part 2 of
// docs/orchid/pinestamp_allotments.md). What each level and project looks like is in src/data/ranch_town_map.h.

#define YEN_PER_POINT      100  // sold in Pinestamp. The hotel's kitchen counts for half, and contracts for double
#define ORDER_POINTS       25   // for anybody's, a breeding order too
#define POINTS_MOST        60000

#define FULL_PRICE_COUNT   15   // of each good, before the stalls have had enough
#define FULL_PRICE_BUSY    20   // from level 3
#define FULL_PRICE_HARVEST 30   // at level 5
#define SHOPPERS           10   // at the player's pitch, on a market day
#define SHOPPERS_BUSY      14   // from level 4. struct Allotment's shoppersServed has to hold it
#define BIG_ORDER_PERCENT  150  // a day tripper's, against anybody else's
#define CLOSING_TIME       20   // the market's, o'clock
#define CLOSING_TIME_LAMPS 24   // with the street lamps

#define CONTRACT_PERCENT   150  // of the most anybody orders at once
#define CONTRACT_MARKETS   4
#define CONTRACT_WORTH     200  // what it does for the town, in percent
#define PROJECT_WORTH      200  // and so is this
#define SCHOOL_PAYS_MOST   250  // for one of anything
#define GARDEN_CROPS       4    // a day
#define CARGO_ROOM         40   // goods of all kinds, from one market to the next. struct Ranch's cargoSold has to hold it

// What each takes. The level names are on Deng's page
static const struct { u16 points; const u8 *name, *line; } sLevels[RANCH_TOWN_LEVELS + 1] =
{
    [1] = {0,    COMPOUND_STRING("A quiet town"),  COMPOUND_STRING("Eight stalls, and a lot of trees.")},
    [2] = {500,  COMPOUND_STRING("A tidy town"),   COMPOUND_STRING("There are flowers round the green.")},
    [3] = {1500, COMPOUND_STRING("A busy town"),   COMPOUND_STRING("The stalls want 20 of everything now.")},
    [4] = {3500, COMPOUND_STRING("A day out"),     COMPOUND_STRING("People come from all over Tosa.")},
    [5] = {7000, COMPOUND_STRING("Harvest Town"),  COMPOUND_STRING("The stalls want 30 of everything now.")},
};

static const struct { const u8 *name; u16 price; } sProjects[RANCH_PROJECT_COUNT] =
{
    [RANCH_PROJECT_LAMPS - RANCH_PROJECT_FIRST]    = {COMPOUND_STRING("Street lamps"),    10000},
    [RANCH_PROJECT_GARDEN - RANCH_PROJECT_FIRST]   = {COMPOUND_STRING("School garden"),   15000},
    [RANCH_PROJECT_DAY_CARE - RANCH_PROJECT_FIRST] = {COMPOUND_STRING("Public day care"), 25000},
};

static const u8 *const sBuyers[RANCH_CONTRACT_SCHOOL + 1] =
{
    [ALLOTMENT_BUYER_GREENGROCER + 1] = COMPOUND_STRING("the greengrocer"),
    [ALLOTMENT_BUYER_BAKER + 1]       = COMPOUND_STRING("the baker"),
    [ALLOTMENT_BUYER_HONEY + 1]       = COMPOUND_STRING("the honey stall"),
    [ALLOTMENT_BUYER_FLORIST + 1]     = COMPOUND_STRING("the florist"),
    [ALLOTMENT_BUYER_KUEH + 1]        = COMPOUND_STRING("the kueh cart"),
    [RANCH_CONTRACT_SCHOOL]           = COMPOUND_STRING("the school"),
};
