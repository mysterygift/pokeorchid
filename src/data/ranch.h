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
};

// ---------------------------------------------------------------- the map (dev_scripts/pinestamp_allotments/install_ranch.py checks these)

struct RanchPlace { u8 x0, y0, x1, y1; u8 building, built; };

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
};
