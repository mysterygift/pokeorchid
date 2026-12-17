// The ranch's numbers: everything worth tuning is here (Part 2 of docs/orchid/pinestamp_allotments.md).

#define OPEN_HEARTS        2    // with Uncle Seng, before his cousin Deng comes
#define PADDOCK_PRICE      20000
#define LOAN_PAYMENT       1100 // each market day
#define LOAN_PAYMENTS      20
#define FEED_LIMIT         99   // in the bin
#define FEED_PRICE         25   // a day's, for one animal. Straight into the bin, so it can't be sold on
#define SPARE_FEED         6    // once a day, for a player with nothing at all
#define WEEKS_FEED         14   // Deng's thanks for the call: at least this much, or a week's for the whole herd
#define DENGS_ANIMALS      6    // how many Deng feeds, out of the bin
#define CAPACITY_FIRST     6
#define CAPACITY_SECOND    12   // with the second paddock
#define CAPACITY_BARN      18   // with the big barn
#define DAYS_SETTLED       60   // the most that's worked out after a long time away
#define UNITS_WAITING      6    // days' worth that one animal carries before it's collected
#define PAIR_LEVEL         10   // Deng's Wooloo
#define HATCHERY_PRICE     12000
#define BUNKHOUSE_PRICE    8000
#define PADDOCK2_PRICE     12000
#define MILKING_SHED_PRICE 8000
#define BIG_BARN_PRICE     15000
#define SHOW_RING_PRICE    15000
#define PADDOCK2_REWARD    6000 // for a player who's done Deng's last lesson
#define DAYS_TO_HATCH      1    // the chance of an egg is the day care's own (src/daycare.c)
#define DAYS_TO_WORK       2    // after hatching
#define ORDER_DAYS         14   // before they ask somebody else
#define ORDER_CHANCE       35   // percent, each day there isn't one

#define FED_FRIENDSHIP     1    // a day
#define BRUSHED_FRIENDSHIP 3
#define HUNGRY_FRIENDSHIP  3    // lost
#define HUNGRY_FLOOR       70   // but never below this: nobody's Pokémon forgets them

#define BIG_MUSHROOMS      20   // one in this many

// Stars, out of 100: how good its IVs are, with the ones its work needs counting for more, and how well it knows the player
#define STARS_FROM_IVS     70
#define STARS_FROM_FRIENDSHIP 30
#define KEY_STAT_WEIGHT    3
static const u8 sStarScores[RANCH_STARS_MAX + 1] = {0, 0, 30, 50, 70, 85};
static const u8 sStarPercents[RANCH_STARS_MAX + 1] = {0, 80, 100, 125, 150, 180}; // of what it makes in a day

// Breeding orders: how many stars they want, how often out of 100, and what they pay
static const struct { u8 chance; u16 pays; } sOrders[RANCH_STARS_MAX + 1] = {[2] = {30, 3000}, [3] = {35, 6000}, [4] = {25, 9000}, [5] = {10, 15000}};

struct RanchWork
{
    const u8 *one;          // of what it makes
    const u8 *many;
    u8 good;                // in the farm store...
    u16 item;               // ...or the Bag
    u8 perDay;              // percent of one
    u8 stats;               // bit per STAT_* that matters most
};

#define TOUGH (1 << STAT_HP | 1 << STAT_DEF)

static const struct RanchWork sWork[RANCH_WORK_COUNT] =
{
    [RANCH_WORK_WOOL]      = {COMPOUND_STRING("fleece"),      COMPOUND_STRING("fleeces"),       .good = ALLOTMENT_GOOD_WOOL, .perDay = 100, .stats = TOUGH},
    [RANCH_WORK_MILK]      = {COMPOUND_STRING("pail of milk"), COMPOUND_STRING("pails of milk"), .good = ALLOTMENT_GOOD_MILK, .perDay = 100, .stats = TOUGH},
    [RANCH_WORK_EGGS]      = {COMPOUND_STRING("egg"),         COMPOUND_STRING("eggs"),          .good = ALLOTMENT_GOOD_EGGS, .perDay = 200, .stats = TOUGH},
    [RANCH_WORK_HONEY]     = {COMPOUND_STRING("jar of Honey"), COMPOUND_STRING("jars of Honey"), .item = ITEM_HONEY, .perDay = 100},
    [RANCH_WORK_MUSHROOMS] = {COMPOUND_STRING("mushroom"),    COMPOUND_STRING("mushrooms"),     .item = ITEM_TINY_MUSHROOM, .perDay = 75},
    [RANCH_WORK_HAULAGE]   = {.stats = 1 << STAT_SPEED},
    [RANCH_WORK_HERDING]   = {.stats = 1 << STAT_SPEED},
};

// The only Pokémon that can be left here, and what they do for their keep
static const struct { u16 species; u8 work; } sLines[] =
{
    {SPECIES_WOOLOO,          RANCH_WORK_WOOL},
    {SPECIES_DUBWOOL,         RANCH_WORK_WOOL},
    {SPECIES_MAREEP,          RANCH_WORK_WOOL},
    {SPECIES_FLAAFFY,         RANCH_WORK_WOOL},
    {SPECIES_AMPHAROS,        RANCH_WORK_WOOL},
    {SPECIES_MAREEP_DELTA,    RANCH_WORK_WOOL},
    {SPECIES_FLAAFFY_DELTA,   RANCH_WORK_WOOL},
    {SPECIES_AMPHAROS_DELTA,  RANCH_WORK_WOOL},
    {SPECIES_MILTANK,         RANCH_WORK_MILK},
    {SPECIES_SKIDDO,          RANCH_WORK_MILK},
    {SPECIES_GOGOAT,          RANCH_WORK_MILK},
    {SPECIES_HAPPINY,         RANCH_WORK_EGGS},
    {SPECIES_CHANSEY,         RANCH_WORK_EGGS},
    {SPECIES_BLISSEY,         RANCH_WORK_EGGS},
    {SPECIES_COMBEE,          RANCH_WORK_HONEY},
    {SPECIES_VESPIQUEN,       RANCH_WORK_HONEY},
    {SPECIES_LECHONK,         RANCH_WORK_MUSHROOMS},
    {SPECIES_OINKOLOGNE_M,    RANCH_WORK_MUSHROOMS},
    {SPECIES_OINKOLOGNE_F,    RANCH_WORK_MUSHROOMS},
    {SPECIES_PONYTA,          RANCH_WORK_HAULAGE},
    {SPECIES_RAPIDASH,        RANCH_WORK_HAULAGE},
    {SPECIES_PONYTA_GALAR,    RANCH_WORK_HAULAGE},
    {SPECIES_RAPIDASH_GALAR,  RANCH_WORK_HAULAGE},
    {SPECIES_MUDBRAY,         RANCH_WORK_HAULAGE},
    {SPECIES_MUDSDALE,        RANCH_WORK_HAULAGE},
    {SPECIES_LILLIPUP,        RANCH_WORK_HERDING},
    {SPECIES_HERDIER,         RANCH_WORK_HERDING},
    {SPECIES_STOUTLAND,       RANCH_WORK_HERDING},
    {SPECIES_GROWLITHE,       RANCH_WORK_HERDING},
    {SPECIES_ARCANINE,        RANCH_WORK_HERDING},
    {SPECIES_GROWLITHE_HISUI, RANCH_WORK_HERDING},
    {SPECIES_ARCANINE_HISUI,  RANCH_WORK_HERDING},
    {SPECIES_TAUROS,          RANCH_WORK_SHOWS},
    {SPECIES_TAUROS_PALDEA_COMBAT, RANCH_WORK_SHOWS},
    {SPECIES_TAUROS_PALDEA_BLAZE,  RANCH_WORK_SHOWS},
    {SPECIES_TAUROS_PALDEA_AQUA,   RANCH_WORK_SHOWS},
    {SPECIES_DITTO,           RANCH_WORK_COMPANY},
};

// ---------------------------------------------------------------- the map (dev_scripts/pinestamp_allotments/install_ranch.py checks these, and
// install_hatchery.py the hatchery's)

// The part of LAYOUT_PINESTAMP_RANCH_HATCHERY that's copied over the paddock's map once it's built
#define HATCHERY_X0        11
#define HATCHERY_Y0        7
#define HATCHERY_X1        25
#define HATCHERY_Y1        18
#define NEST_X             16
#define NEST_Y             10
#define NEST_EMPTY         0x2b2 // blocks in gTileset_PinestampRanch
#define NEST_ONE_EGG       0x2b3
#define NEST_TWO_EGGS      0x295

// The parts of each layout that are copied over whatever's there once each of them is built, in this order (install_hands.py: HANDS_PARTS, and
// install_shows.py)
static const struct { u8 building; u16 layout; u8 x0, y0, x1, y1; } sParts[] =
{
    {RANCH_BUILDING_BUNKHOUSE,    LAYOUT_PINESTAMP_RANCH_HANDS, 34,  7, 39, 15},
    {RANCH_BUILDING_PADDOCK2,     LAYOUT_PINESTAMP_RANCH_HANDS,  4, 17, 19, 33}, // the field
    {RANCH_BUILDING_PADDOCK2,     LAYOUT_PINESTAMP_RANCH_HANDS, 12, 13, 13, 18}, // the way in
    {RANCH_BUILDING_PADDOCK2,     LAYOUT_PINESTAMP_RANCH_HANDS, 14, 15, 25, 18}, // and the road to it
    {RANCH_BUILDING_MILKING_SHED, LAYOUT_PINESTAMP_RANCH_SHOWS, 16,  1, 27, 13},
    {RANCH_BUILDING_BIG_BARN,     LAYOUT_PINESTAMP_RANCH_SHOWS,  2,  8, 11, 17}, // this and the ring are off the second paddock's road
    {RANCH_BUILDING_BIG_BARN,     LAYOUT_PINESTAMP_RANCH_SHOWS, 12, 15, 12, 16},
    {RANCH_BUILDING_SHOW_RING,    LAYOUT_PINESTAMP_RANCH_SHOWS, 14, 31, 32, 39},
    {RANCH_BUILDING_SHOW_RING,    LAYOUT_PINESTAMP_RANCH_SHOWS, 22, 16, 23, 32}, // the way to it
};
#define JOIN_X             14 // where the hatchery's path meets that road, two blocks wide
#define JOIN_Y             15
#define PLAIN_X            16 // and the road without it

// Where the six who are out start the day, with a paddock and with two. Half of them have the new one
static const struct { u8 x, y; } sAnimalSpots[2][RANCH_OUTSIDE_COUNT] =
{
    {{32, 23}, {34, 26}, {38, 24}, {31, 28}, {37, 28}, {29, 24}},
    {{32, 23}, {34, 26}, {38, 24}, {10, 23}, {16, 24}, {14, 28}},
};

// And where the hands are: by job, and then by how many are there already. Off the road, and out of the doorways. A field hand's
// done in the beds before anybody else is up
static const struct { u8 x, y; } sHandSpots[RANCH_JOB_COUNT][RANCH_HAND_COUNT] =
{
    [RANCH_JOB_NONE]  = {{38, 17}, {40, 14}, {32, 13}},
    [RANCH_JOB_FIELD] = {{38, 17}, {40, 14}, {32, 13}},
    [RANCH_JOB_STOCK] = {{33, 20}, {36, 20}, {28, 21}},
    [RANCH_JOB_STALL] = {{31, 11}, {28, 11}, {30, 13}},
    [RANCH_JOB_DRIVER] = {{25, 13}, {25, 17}, {23, 14}}, // by the road
};

struct RanchPlace { u8 x0, y0, x1, y1; u8 building, built; };

// Where they're lined up in the ring, looking at the judge
static const struct { u8 x, y; } sRingSpots[RANCH_SHOW_ENTRIES] = {{18, 34}, {20, 34}, {25, 34}, {27, 34}};

static const struct RanchPlace sPlaces[RANCH_PLACE_NONE] =
{
    [RANCH_PLACE_BARN]      = {27,  5, 31,  9, RANCH_BUILDING_PADDOCK, TRUE},
    [RANCH_PLACE_BIN]       = {26,  8, 26,  9, RANCH_BUILDING_PADDOCK, TRUE},
    [RANCH_PLACE_TROUGH]    = {37, 21, 38, 22, RANCH_BUILDING_PADDOCK, TRUE},
    [RANCH_PLACE_HAY]       = {27, 25, 28, 26, RANCH_BUILDING_PADDOCK, TRUE},
    [RANCH_PLACE_RAIN_BUTT] = {40, 28, 40, 29, RANCH_BUILDING_PADDOCK, TRUE},
    [RANCH_PLACE_MARKER]    = {31, 19, 31, 19, RANCH_BUILDING_PADDOCK, FALSE},
    [RANCH_PLACE_SHUT_BARN] = {27,  5, 31,  9, RANCH_BUILDING_PADDOCK, FALSE},
    [RANCH_PLACE_BALE]      = {32,  8, 33,  9, RANCH_BUILDING_PADDOCK, TRUE},
    [RANCH_PLACE_SIGN]      = {33, 18, 33, 18, RANCH_BUILDING_PADDOCK, TRUE},
    [RANCH_PLACE_HATCHERY]  = {13,  7, 15, 10, RANCH_BUILDING_HATCHERY, TRUE},
    [RANCH_PLACE_NEST]      = {NEST_X, NEST_Y, NEST_X, NEST_Y, RANCH_BUILDING_HATCHERY, TRUE},
    [RANCH_PLACE_HATCHERY_SIGN] = {12, 10, 12, 10, RANCH_BUILDING_HATCHERY, TRUE},
    [RANCH_PLACE_BUNKHOUSE] = {35,  8, 39, 11, RANCH_BUILDING_BUNKHOUSE, TRUE},
    [RANCH_PLACE_BUNKHOUSE_SIGN] = {34, 11, 34, 11, RANCH_BUILDING_BUNKHOUSE, TRUE},
    [RANCH_PLACE_TROUGH2]   = {15, 21, 16, 22, RANCH_BUILDING_PADDOCK2, TRUE},
    [RANCH_PLACE_HAY2]      = { 5, 20,  6, 21, RANCH_BUILDING_PADDOCK2, TRUE},
    [RANCH_PLACE_SIGN2]     = {15, 18, 15, 18, RANCH_BUILDING_PADDOCK2, TRUE},
    [RANCH_PLACE_POND]      = { 5, 27,  9, 29, RANCH_BUILDING_PADDOCK2, TRUE},
    [RANCH_PLACE_BIG_BARN]  = { 4,  9, 10, 13, RANCH_BUILDING_BIG_BARN, TRUE},
    [RANCH_PLACE_BALES]     = { 2, 12,  3, 13, RANCH_BUILDING_BIG_BARN, TRUE},
    [RANCH_PLACE_MILKING_SHED] = {18,  3, 22,  7, RANCH_BUILDING_MILKING_SHED, TRUE},
    [RANCH_PLACE_CHURN]     = {17,  6, 17,  7, RANCH_BUILDING_MILKING_SHED, TRUE},
    [RANCH_PLACE_CHURN2]    = {23,  6, 23,  7, RANCH_BUILDING_MILKING_SHED, TRUE},
    [RANCH_PLACE_RING_SIGN] = {20, 32, 20, 32, RANCH_BUILDING_SHOW_RING, TRUE},
};
