// The hired hands' and the books' numbers: everything worth tuning is here (Part 2 of docs/orchid/pinestamp_allotments.md).

#define RUNNING_COSTS      500  // each market, once Deng's lessons are over
#define HANDS_AT_FIRST     1    // before there's a bunkhouse
#define SKILL_STEP         6    // points to a star
#define FAVOURITE_STARS    1    // better at what they like doing
#define HANDS_PERCENT      90   // of what the player would have got: at the market, and out of the beds
#define HAND_BRUSH_FRIENDSHIP 2 // the player's brushing is worth 3
#define KEEP_BACK          10   // of each good, if the stall keeper's been asked to

// How much of the farm and the ranch one hand can see to, by their stars
static const u8 sStarWork[RANCH_STARS_MAX + 1] = {0, 50, 60, 70, 85, 100};
#define ALL_PLOTS          ALLOTMENT_PLOT_COUNT // in a night
#define ALL_ANIMALS        RANCH_HERD_COUNT     // in a day
#define ALL_SALES          120                  // goods at a market
#define ALL_CARGO          40                   // and on a cart to the airport, at a quarter more
#define WAGES_WORTH        200                  // percent of a wage that counts for the town, if it's a local's

// Every market day. points = what it adds to their skill
static const struct { u16 pay; u8 points; } sWages[RANCH_WAGE_COUNT] =
{
    [RANCH_WAGE_LOW]      = {800, 1},
    [RANCH_WAGE_FAIR]     = {1200, 2},
    [RANCH_WAGE_GENEROUS] = {1600, 3},
};

struct RanchPerson
{
    const u8 *name;
    const u8 *says;
    u16 graphics;
    u8 likes;       // RANCH_JOB_*
    u8 stars;       // to begin with
    u8 townId;      // in PinestampTown, where they aren't while they're at work
};

// All from Pinestamp, and already in the game
static const struct RanchPerson sPeople[RANCH_PERSON_COUNT + 1] =
{
    [RANCH_PERSON_HANA]    = {COMPOUND_STRING("Hana"), COMPOUND_STRING("“I like pine trees because they're quiet.\nSo are vegetables.”"), OBJ_EVENT_GFX_WOMAN_1, RANCH_JOB_FIELD, 1, LOCALID_PINESTAMP_HANA},
    [RANCH_PERSON_IKHWAN]  = {COMPOUND_STRING("Ikhwan"), COMPOUND_STRING("“I'm out with the Pokémon all day as\nit is. You may as well pay me!”"), OBJ_EVENT_GFX_CAMPER, RANCH_JOB_STOCK, 1, LOCALID_PINESTAMP_IKHWAN},
    [RANCH_PERSON_BOON]    = {COMPOUND_STRING("Boon"), COMPOUND_STRING("“I'll talk to anybody who stops. They\nusually leave with something.”"), OBJ_EVENT_GFX_HIKER, RANCH_JOB_STALL, 1, LOCALID_PINESTAMP_BOON},
    [RANCH_PERSON_WEI_JIE] = {COMPOUND_STRING("Wei Jie"), COMPOUND_STRING("“I'm saving up for satay. Rather a lot\nof satay.”"), OBJ_EVENT_GFX_BOY_1, RANCH_JOB_STOCK, 1, LOCALID_PINESTAMP_SHOPPER_1},
    [RANCH_PERSON_SU_LING] = {COMPOUND_STRING("Su Ling"), COMPOUND_STRING("“Those poor flowers are looking better.\nI could do with something bigger.”"), OBJ_EVENT_GFX_WOMAN_2, RANCH_JOB_FIELD, 1, LOCALID_PINESTAMP_SU_LING},
    [RANCH_PERSON_TAN]     = {COMPOUND_STRING("Mr Tan"), COMPOUND_STRING("“I haven't missed a market in years. I\ncould stand behind a stall for once.”"), OBJ_EVENT_GFX_GENTLEMAN, RANCH_JOB_STALL, 2, LOCALID_PINESTAMP_SHOPPER_3},
};

static const u8 sDefaultTicks[RANCH_JOB_COUNT] =
{
    [RANCH_JOB_FIELD] = 1 << 0,
    [RANCH_JOB_STOCK] = 1 << RANCH_STOCK_FEED | 1 << RANCH_STOCK_BRUSH | 1 << RANCH_STOCK_COLLECT,
    [RANCH_JOB_STALL] = 1 << RANCH_STALL_MADE | 1 << RANCH_STALL_PRODUCE | 1 << RANCH_STALL_KEEP_TEN,
    [RANCH_JOB_DRIVER] = 1 << RANCH_STALL_CROPS | 1 << RANCH_STALL_MADE | 1 << RANCH_STALL_PRODUCE | 1 << RANCH_STALL_KEEP_TEN,
};
