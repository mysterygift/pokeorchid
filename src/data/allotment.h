// The allotments' numbers: everything worth tuning is here (docs/orchid/pinestamp_allotments.md).

#define STORE_LIMIT        30   // of each good, until the barn is built
#define BARN_LIMIT         99   // and after
#define SEED_LIMIT         99
#define SEED_PACK          6    // how many there are in a packet
#define SPARE_SEEDS        4    // pak choi, for a player with nothing left to sow
#define STAGES_TO_WATER    2    // a ripe crop doesn't need any
#define WANTED_PERCENT     150  // what one crop fetches at each market
#define GLUT_PERCENT       60   // and another
#define ENOUGH_PERCENT     60   // once a stall's had enough of a good. How many that takes is in src/data/ranch_town.h, with the market's closing time
#define WAKE_HOUR          6
#define NIBBLE_CHANCE      6    // one crop in this many loses one to wild Pokémon, without a scarecrow
#define SURPRISE_CHANCE    2    // one crop in this many has something else come up with it, with the right mulch
#define SURPRISE_COUNT     2    // and how many of it there are
#define COMPOST_PERCENT    75   // how long a crop takes with compost dug in
#define GOODS_PER_COMPOST  2
#define COMPOST_LIMIT      99
#define SCIZOR_LEVEL       50   // for the old trees
#define RICE_MINUTES       (16 * 60) // in-game, from planting to cutting
#define RICE_YIELD         16   // from a whole strip
#define TERRACE_PRICE      4000 // to rebuild one. The first is free
#define PATH_HEARTS        4    // with everybody, before they'll clear the north path
#define TERRACES_TOP       8    // the highest one's first row on the map, at the stair
#define TERRACES_STAIR     24   // two columns wide
#define FARM_ROAD          15   // its first row
#define AWAKE_MINUTES      (4 * 60) // before the player can sleep again

#define POINTS_PER_HEART   (ALLOTMENT_FRIENDSHIP_MAX / ALLOTMENT_HEART_COUNT)
#define CHAT_POINTS        1    // once a day with each person
#define CROP_GIFT_POINTS   3    // one gift a day each
#define MADE_GIFT_POINTS   5
#define FAVOURITE_POINTS   10
#define ORDER_POINTS       8
#define LESSON_POINTS      4    // with Uncle Seng, so all five lessons make a heart
#define ORDER_PERCENT      150  // of the full price
#define ORDER_DAYS_MIN     3    // an order's deadline
#define ORDER_DAYS_MAX     6
#define STAMPS_PER_PRIZE   5
#define TABLE_PERCENT      50   // how long a job takes at the pine carver's table
#define CHEAP_PERCENT      80   // the seed merchant's price for a good friend
#define GOOD_SWAP_PERCENT  150  // what a friendly supplier gives
#define MILLER_BATCH       3    // how much wheat it takes to be worth grinding
#define MILLER_SIXTHS      2    // of the flour that the miller keeps
#define MILLER_SIXTHS_FRIEND 1
#define PARTNER_PERCENT    110  // what a stall pays somebody who's bought into it
#define PARTNER_SEED_PERCENT 90 // and what it charges them
#define CUT_PERCENT        10   // a co-owner's share of the takings
#define TAKINGS_VARY       20   // how much those go up and down from one market to the next, in percent
#define MARKETS_HELD       4    // how many markets' worth a stall holds on to

static const struct AllotmentCrop sCrops[ALLOTMENT_CROP_COUNT] =
{
    [ALLOTMENT_GOOD_NONE]         = {NULL, 0, 0, 0, 0, METATILE_PinestampAllotments_Plot_Dry},
    [ALLOTMENT_GOOD_CARROTS]      = {COMPOUND_STRING("carrot"),      3 * 60,  20, 2, 4, METATILE_PinestampAllotments_Carrots_Dry},
    [ALLOTMENT_GOOD_PAK_CHOI]     = {COMPOUND_STRING("pak choi"),    2 * 60,  15, 2, 4, METATILE_PinestampAllotments_PakChoi_Dry},
    [ALLOTMENT_GOOD_CABBAGES]     = {COMPOUND_STRING("cabbage"),     6 * 60,  40, 1, 3, METATILE_PinestampAllotments_Cabbage_Dry},
    [ALLOTMENT_GOOD_PUMPKINS]     = {COMPOUND_STRING("pumpkin"),    12 * 60,  90, 1, 3, METATILE_PinestampAllotments_Pumpkin_Dry},
    [ALLOTMENT_GOOD_STRAWBERRIES] = {COMPOUND_STRING("strawberry"),  4 * 60,  40, 2, 4, METATILE_PinestampAllotments_Strawberries_Dry},
    [ALLOTMENT_GOOD_WHEAT]        = {COMPOUND_STRING("wheat"),       6 * 60,  20, 3, 6, METATILE_PinestampAllotments_Wheat_Dry},
    [ALLOTMENT_GOOD_SWEETCORN]    = {COMPOUND_STRING("sweetcorn"),   8 * 60,  60, 2, 4, METATILE_PinestampAllotments_Sweetcorn_Dry, METATILE_PinestampAllotments_Sweetcorn_CellBehind},
    [ALLOTMENT_GOOD_TOMATOES]     = {COMPOUND_STRING("tomato"),      5 * 60,  40, 2, 4, METATILE_PinestampAllotments_Tomatoes_Dry, METATILE_PinestampAllotments_Tomatoes_CellBehind},
    [ALLOTMENT_GOOD_EGGANT_BERRIES]   = {COMPOUND_STRING("Eggant Berry"),   8 * 60,  60, 2, 4, METATILE_PinestampAllotments_EggantBerries_Dry, METATILE_PinestampAllotments_EggantBerries_CellBehind,
                                     METATILE_PinestampAllotments_EggantFlowers_Dry, METATILE_PinestampAllotments_EggantFlowers_CellBehind},
};

// What each mulch does for a row of crops. Orchard Avenue's Florist sells them (sFloristStock in src/data/orchard_avenue.h)
struct AllotmentMulch
{
    const u8 *effect;       // what the player's told before spreading it
    u8 timePercent;         // how long the crop takes
    u8 picks;               // extra ones from every plot
    u8 picksPerWatering;    // and more for each time it's been watered
    u8 staysWet:1;          // one watering is enough
    u8 noNibbling:1;
    u8 savesSeeds:1;        // one from every plot
    u8 growsAgain:1;        // picked once, it comes up a second time. Then the mulch is used up
    u8 surprises:1;
};

static const struct AllotmentMulch sMulches[] =
{
    [0]                                  = {NULL, 100},
    [ITEM_TO_MULCH(ITEM_GROWTH_MULCH)]   = {COMPOUND_STRING("Crops will be ready in two thirds\nof the time."), .timePercent = 67},
    [ITEM_TO_MULCH(ITEM_DAMP_MULCH)]     = {COMPOUND_STRING("The soil will stay damp. Water the\ncrops once and that's enough."), .timePercent = 100, .staysWet = TRUE},
    [ITEM_TO_MULCH(ITEM_STABLE_MULCH)]   = {COMPOUND_STRING("Nothing will nibble the crops, and\neach one will leave you a seed."), .timePercent = 100, .noNibbling = TRUE, .savesSeeds = TRUE},
    [ITEM_TO_MULCH(ITEM_GOOEY_MULCH)]    = {COMPOUND_STRING("After they're picked, the crops will\ncome up once more by themselves."), .timePercent = 100, .growsAgain = TRUE},
    [ITEM_TO_MULCH(ITEM_RICH_MULCH)]     = {COMPOUND_STRING("There'll be one more to pick from\nevery crop."), .timePercent = 100, .picks = 1},
    [ITEM_TO_MULCH(ITEM_SURPRISE_MULCH)] = {COMPOUND_STRING("Something else may come up in\namong the crops."), .timePercent = 100, .surprises = TRUE},
    [ITEM_TO_MULCH(ITEM_BOOST_MULCH)]    = {COMPOUND_STRING("Every watering will add one more to\npick from a crop."), .timePercent = 100, .picksPerWatering = 1},
    [ITEM_TO_MULCH(ITEM_AMAZE_MULCH)]    = {COMPOUND_STRING("It does everything that Rich, Boost\nand Surprise Mulch do."), .timePercent = 100, .picks = 1, .picksPerWatering = 1, .surprises = TRUE},
};

struct AllotmentGood
{
    const u8 *title;        // in menus
    const u8 *name;         // in a sentence
    u16 price;              // in full, at the market
    u8 buyers;              // bit per ALLOTMENT_BUYER_*. The seed merchant takes everything, so isn't listed
    u8 order;               // the most anyone orders at once. 0 = nobody wants it as a gift either
    u16 item;               // what one of them is in the Bag, if it can go there
};

#define BUYER(who) (1 << ALLOTMENT_BUYER_ ## who)

// Everything the store can hold
static const struct AllotmentGood sGoods[ALLOTMENT_GOOD_COUNT] =
{
    [ALLOTMENT_GOOD_NONE]         = {COMPOUND_STRING("None"),         COMPOUND_STRING("nothing"),        0, 0},
    [ALLOTMENT_GOOD_CARROTS]      = {COMPOUND_STRING("Carrots"),      COMPOUND_STRING("carrots"),       40, BUYER(GREENGROCER), 8},
    [ALLOTMENT_GOOD_PAK_CHOI]     = {COMPOUND_STRING("Pak choi"),     COMPOUND_STRING("pak choi"),      30, BUYER(GREENGROCER), 8},
    [ALLOTMENT_GOOD_CABBAGES]     = {COMPOUND_STRING("Cabbages"),     COMPOUND_STRING("cabbages"),     110, BUYER(GREENGROCER), 4},
    [ALLOTMENT_GOOD_PUMPKINS]     = {COMPOUND_STRING("Pumpkins"),     COMPOUND_STRING("pumpkins"),     240, BUYER(GREENGROCER) | BUYER(BAKER) | BUYER(KUEH), 3},
    [ALLOTMENT_GOOD_STRAWBERRIES] = {COMPOUND_STRING("Strawberries"), COMPOUND_STRING("strawberries"),  65, BUYER(GREENGROCER) | BUYER(HONEY), 6},
    [ALLOTMENT_GOOD_WHEAT]        = {COMPOUND_STRING("Wheat"),        COMPOUND_STRING("wheat"),         35, BUYER(BAKER), 10},
    [ALLOTMENT_GOOD_SWEETCORN]    = {COMPOUND_STRING("Sweetcorn"),    COMPOUND_STRING("sweetcorn"),    110, BUYER(GREENGROCER) | BUYER(KUEH), 6},
    [ALLOTMENT_GOOD_TOMATOES]     = {COMPOUND_STRING("Tomatoes"),     COMPOUND_STRING("tomatoes"),      70, BUYER(GREENGROCER), 6},
    [ALLOTMENT_GOOD_EGGANT_BERRIES]   = {COMPOUND_STRING("Eggant Berries"), COMPOUND_STRING("Eggant Berries"),   110, BUYER(GREENGROCER), 6, ITEM_EGGANT_BERRY},
    [ALLOTMENT_GOOD_STRAW]        = {COMPOUND_STRING("Straw"),        COMPOUND_STRING("straw"),         20, BUYER(FLORIST)},
    [ALLOTMENT_GOOD_VEG_BOX]      = {COMPOUND_STRING("Veg boxes"),    COMPOUND_STRING("veg boxes"),    470, BUYER(GREENGROCER), 2},
    [ALLOTMENT_GOOD_PICKLES]      = {COMPOUND_STRING("Pickles"),      COMPOUND_STRING("pickles"),      340, BUYER(HONEY), 3},
    [ALLOTMENT_GOOD_BASKET]       = {COMPOUND_STRING("Baskets"),      COMPOUND_STRING("baskets"),      150, BUYER(FLORIST), 3},
    [ALLOTMENT_GOOD_FLOUR]        = {COMPOUND_STRING("Flour"),        COMPOUND_STRING("flour"),         60, BUYER(BAKER) | BUYER(KUEH)},
    [ALLOTMENT_GOOD_BREAD]        = {COMPOUND_STRING("Bread"),        COMPOUND_STRING("loaves of bread"), 215, BUYER(BAKER), 3, ITEM_FARM_LOAF},
    [ALLOTMENT_GOOD_PUMPKIN_TART] = {COMPOUND_STRING("Pumpkin tarts"), COMPOUND_STRING("pumpkin tarts"), 540, BUYER(BAKER) | BUYER(KUEH), 2},
    [ALLOTMENT_GOOD_STRAWBERRY_JAM] = {COMPOUND_STRING("Strawberry jam"), COMPOUND_STRING("jars of strawberry jam"), 350, BUYER(HONEY), 3, ITEM_FARM_JAM},
    [ALLOTMENT_GOOD_BERRY_JAM]    = {COMPOUND_STRING("Blukberry jam"), COMPOUND_STRING("jars of Blukberry jam"), 180, BUYER(HONEY), 3, ITEM_FARM_JAM},
    [ALLOTMENT_GOOD_CORN_KUEH]    = {COMPOUND_STRING("Corn kueh"),    COMPOUND_STRING("corn kueh"),    500, BUYER(KUEH), 2},
    [ALLOTMENT_GOOD_SAMBAL]       = {COMPOUND_STRING("Sambal Eggant"), COMPOUND_STRING("Sambal Eggant"), 520, BUYER(GREENGROCER), 2},
    [ALLOTMENT_GOOD_RICE]         = {COMPOUND_STRING("Rice"),         COMPOUND_STRING("bundles of rice"), 40, BUYER(GREENGROCER) | BUYER(KUEH), 8},
    [ALLOTMENT_GOOD_RICE_FLOUR]   = {COMPOUND_STRING("Rice flour"),   COMPOUND_STRING("rice flour"),    70, BUYER(KUEH)},
    [ALLOTMENT_GOOD_RICE_DUMPLINGS] = {COMPOUND_STRING("Rice dumplings"), COMPOUND_STRING("rice dumplings"), 200, BUYER(GREENGROCER) | BUYER(KUEH), 3},
    [ALLOTMENT_GOOD_PUMPKIN_KUEH] = {COMPOUND_STRING("Pumpkin kueh"), COMPOUND_STRING("pumpkin kueh"), 560, BUYER(KUEH), 2},
    // From the ranch
    [ALLOTMENT_GOOD_WOOL]         = {COMPOUND_STRING("Wool"),         COMPOUND_STRING("wool"),         200, BUYER(FLORIST), 4},
    [ALLOTMENT_GOOD_MILK]         = {COMPOUND_STRING("Milk"),         COMPOUND_STRING("milk"),         220, BUYER(GREENGROCER) | BUYER(BAKER), 4, ITEM_MOOMOO_MILK},
    [ALLOTMENT_GOOD_EGGS]         = {COMPOUND_STRING("Eggs"),         COMPOUND_STRING("eggs"),         110, BUYER(GREENGROCER) | BUYER(BAKER) | BUYER(KUEH), 6},
    [ALLOTMENT_GOOD_FEED]         = {COMPOUND_STRING("Feed"),         COMPOUND_STRING("feed"),          25, BUYER(FLORIST)},
    [ALLOTMENT_GOOD_CHEESE]       = {COMPOUND_STRING("Cheese"),       COMPOUND_STRING("cheese"),       790, BUYER(BAKER) | BUYER(HONEY), 2},
    [ALLOTMENT_GOOD_CUSHION]      = {COMPOUND_STRING("Wool cushions"), COMPOUND_STRING("wool cushions"), 1080, BUYER(FLORIST), 2},
    [ALLOTMENT_GOOD_NASI_LEMAK]   = {COMPOUND_STRING("Nasi lemak"),   COMPOUND_STRING("nasi lemak"),   900, BUYER(GREENGROCER) | BUYER(KUEH), 2},
};

// What each pays, against the full price. The specialists pay a bit more than the greengrocer
static const u8 sBuyerPercents[ALLOTMENT_BUYER_COUNT] =
{
    [ALLOTMENT_BUYER_GREENGROCER] = 100,
    [ALLOTMENT_BUYER_BAKER]       = 110,
    [ALLOTMENT_BUYER_HONEY]       = 110,
    [ALLOTMENT_BUYER_FLORIST]     = 100,
    [ALLOTMENT_BUYER_KUEH]        = 110,
    [ALLOTMENT_BUYER_MERCHANT]    = 50,
    [ALLOTMENT_BUYER_TYCOON]      = 125, // to begin with
    [ALLOTMENT_BUYER_KITCHEN]     = 125,
    [ALLOTMENT_BUYER_PITCH]       = 100, // of the best of the stalls' (Allotment_GetStallPrice)
    [ALLOTMENT_BUYER_CARGO]       = 125, // and of those
};

// The seed merchant always has these, and more for a friend. The greengrocer has them all
static const u8 sMerchantSells[ALLOTMENT_CROP_COUNT] =
{
    [ALLOTMENT_GOOD_PAK_CHOI]     = ALLOTMENT_PERK_NONE,
    [ALLOTMENT_GOOD_CARROTS]      = ALLOTMENT_PERK_NONE,
    [ALLOTMENT_GOOD_WHEAT]        = ALLOTMENT_PERK_NONE,
    [ALLOTMENT_GOOD_CABBAGES]     = ALLOTMENT_PERK_SEEDS,
    [ALLOTMENT_GOOD_STRAWBERRIES] = ALLOTMENT_PERK_SEEDS,
    [ALLOTMENT_GOOD_TOMATOES]     = ALLOTMENT_PERK_SEEDS,
    [ALLOTMENT_GOOD_PUMPKINS]     = ALLOTMENT_PERK_SEEDS_ALL,
    [ALLOTMENT_GOOD_SWEETCORN]    = ALLOTMENT_PERK_SEEDS_ALL,
    [ALLOTMENT_GOOD_EGGANT_BERRIES]   = ALLOTMENT_PERK_SEEDS_ALL,
};

struct AllotmentUpgrade
{
    const u8 *title;        // in menus
    u16 price;
    u8 land;                // the piece it stands on, which has to be clear
};

// In the order a farm usually needs them
static const struct AllotmentUpgrade sUpgrades[ALLOTMENT_UPGRADE_COUNT] =
{
    [ALLOTMENT_UPGRADE_SCARECROW]  = {COMPOUND_STRING("Scarecrow"),   1000, ALLOTMENT_LAND_BRUSH},
    [ALLOTMENT_UPGRADE_SHED]       = {COMPOUND_STRING("Tool shed"),   2000, ALLOTMENT_LAND_YARD},
    [ALLOTMENT_UPGRADE_COMPOST]    = {COMPOUND_STRING("Compost bay"), 2000, ALLOTMENT_LAND_YARD},
    [ALLOTMENT_UPGRADE_BARN]       = {COMPOUND_STRING("Barn"),        8000, ALLOTMENT_LAND_YARD},
    [ALLOTMENT_UPGRADE_SPRINKLERS] = {COMPOUND_STRING("Sprinklers"),  8000, ALLOTMENT_LAND_YARD},
    [ALLOTMENT_UPGRADE_GREENHOUSE] = {COMPOUND_STRING("Greenhouse"),  8000, ALLOTMENT_LAND_TREES},
    [ALLOTMENT_UPGRADE_TRACTOR]    = {COMPOUND_STRING("Tractor"),    15000, ALLOTMENT_LAND_YARD}, // and the barn to keep it in
    [ALLOTMENT_UPGRADE_KITCHEN]    = {COMPOUND_STRING("Cottage kitchen"), 6000, ALLOTMENT_LAND_NONE},
    [ALLOTMENT_UPGRADE_EXTENSION]  = {COMPOUND_STRING("Bigger cottage"), 15000, ALLOTMENT_LAND_NONE},
};

// Anything with no more than ALLOTMENT_MIX_MAX goods in it can be found by mixing
static const struct AllotmentRecipe sRecipes[ALLOTMENT_RECIPE_COUNT] =
{
    [ALLOTMENT_RECIPE_VEG_BOX]        = {ALLOTMENT_GOOD_VEG_BOX, 60, {{ALLOTMENT_GOOD_CARROTS, 2}, {ALLOTMENT_GOOD_CABBAGES, 1}, {ALLOTMENT_GOOD_TOMATOES, 1}}, .known = TRUE},
    [ALLOTMENT_RECIPE_PICKLES]        = {ALLOTMENT_GOOD_PICKLES, 30, {{ALLOTMENT_GOOD_CARROTS, 2}, {ALLOTMENT_GOOD_CABBAGES, 1}}, .known = TRUE},
    [ALLOTMENT_RECIPE_BASKET]         = {ALLOTMENT_GOOD_BASKET, 60, {{ALLOTMENT_GOOD_STRAW, 4}}, .known = TRUE},
    [ALLOTMENT_RECIPE_FLOUR]          = {ALLOTMENT_GOOD_FLOUR, 15, {{ALLOTMENT_GOOD_WHEAT, 1}}, ALLOTMENT_MAKER_MILL, .known = TRUE},
    [ALLOTMENT_RECIPE_BREAD]          = {ALLOTMENT_GOOD_BREAD, 30, {{ALLOTMENT_GOOD_FLOUR, 2}}, ALLOTMENT_MAKER_KITCHEN},
    [ALLOTMENT_RECIPE_PUMPKIN_TART]   = {ALLOTMENT_GOOD_PUMPKIN_TART, 60, {{ALLOTMENT_GOOD_PUMPKINS, 1}, {ALLOTMENT_GOOD_FLOUR, 1}}, ALLOTMENT_MAKER_KITCHEN},
    [ALLOTMENT_RECIPE_STRAWBERRY_JAM] = {ALLOTMENT_GOOD_STRAWBERRY_JAM, 60, {{ALLOTMENT_GOOD_STRAWBERRIES, 3}}, ALLOTMENT_MAKER_KITCHEN},
    [ALLOTMENT_RECIPE_CORN_KUEH]      = {ALLOTMENT_GOOD_CORN_KUEH, 60, {{ALLOTMENT_GOOD_SWEETCORN, 2}, {ALLOTMENT_GOOD_FLOUR, 1}}, ALLOTMENT_MAKER_KITCHEN},
    [ALLOTMENT_RECIPE_SAMBAL]         = {ALLOTMENT_GOOD_SAMBAL, 60, {{ALLOTMENT_GOOD_EGGANT_BERRIES, 2}, {ALLOTMENT_GOOD_TOMATOES, 1}}, ALLOTMENT_MAKER_KITCHEN},
    [ALLOTMENT_RECIPE_BERRY_JAM]      = {ALLOTMENT_GOOD_BERRY_JAM, 60, {{0}}, ALLOTMENT_MAKER_KITCHEN, .berries = 5},
    [ALLOTMENT_RECIPE_KAYA_TOAST]     = {ALLOTMENT_GOOD_NONE, 20, {{ALLOTMENT_GOOD_BREAD, 1}}, ALLOTMENT_MAKER_KITCHEN, .item = ITEM_KAYA_TOAST},
    [ALLOTMENT_RECIPE_RICE_FLOUR]     = {ALLOTMENT_GOOD_RICE_FLOUR, 15, {{ALLOTMENT_GOOD_RICE, 1}}, ALLOTMENT_MAKER_MILL, .known = TRUE}, // once there's rice to grind: Allotment_KnowsRecipe
    [ALLOTMENT_RECIPE_RICE_DUMPLINGS] = {ALLOTMENT_GOOD_RICE_DUMPLINGS, 30, {{ALLOTMENT_GOOD_RICE, 2}, {ALLOTMENT_GOOD_PAK_CHOI, 1}}, ALLOTMENT_MAKER_KITCHEN},
    [ALLOTMENT_RECIPE_PUMPKIN_KUEH]   = {ALLOTMENT_GOOD_PUMPKIN_KUEH, 60, {{ALLOTMENT_GOOD_PUMPKINS, 1}, {ALLOTMENT_GOOD_RICE_FLOUR, 1}}, ALLOTMENT_MAKER_KITCHEN},
    // With the ranch
    [ALLOTMENT_RECIPE_FEED]           = {ALLOTMENT_GOOD_FEED, 15, {{ALLOTMENT_GOOD_WHEAT, 1}}, .known = TRUE, .makes = 2}, // once there's somebody to eat it: Allotment_KnowsRecipe
    [ALLOTMENT_RECIPE_HAY]            = {ALLOTMENT_GOOD_FEED, 15, {{ALLOTMENT_GOOD_WHEAT, 1}, {ALLOTMENT_GOOD_CARROTS, 1}}, .makes = 5, .title = COMPOUND_STRING("Better hay")},
    [ALLOTMENT_RECIPE_CHEESE]         = {ALLOTMENT_GOOD_CHEESE, 60, {{ALLOTMENT_GOOD_MILK, 2}}, ALLOTMENT_MAKER_KITCHEN},
    [ALLOTMENT_RECIPE_CUSHION]        = {ALLOTMENT_GOOD_CUSHION, 60, {{ALLOTMENT_GOOD_WOOL, 3}}},
    [ALLOTMENT_RECIPE_NASI_LEMAK]     = {ALLOTMENT_GOOD_NASI_LEMAK, 60, {{ALLOTMENT_GOOD_RICE, 2}, {ALLOTMENT_GOOD_EGGS, 1}, {ALLOTMENT_GOOD_SAMBAL, 1}}, ALLOTMENT_MAKER_KITCHEN},
};

// ---------------------------------------------------------------- stakes

struct AllotmentStall
{
    u8 buyer;               // ALLOTMENT_BUYER_*
    u16 takings;            // on an ordinary market day
    u8 partnerRecipes[2];   // what a partner's taught...
    u8 bestRecipe;          // ...and a co-owner
};

static const struct AllotmentStall sStalls[ALLOTMENT_STALL_COUNT] =
{
    [ALLOTMENT_STALL_BAKERY]      = {ALLOTMENT_BUYER_BAKER, 10000, {ALLOTMENT_RECIPE_BREAD, ALLOTMENT_RECIPE_KAYA_TOAST}, ALLOTMENT_RECIPE_PUMPKIN_TART},
    [ALLOTMENT_STALL_HONEY]       = {ALLOTMENT_BUYER_HONEY, 8000, {ALLOTMENT_RECIPE_BERRY_JAM}, ALLOTMENT_RECIPE_STRAWBERRY_JAM},
    [ALLOTMENT_STALL_KUEH]        = {ALLOTMENT_BUYER_KUEH, 7000, {ALLOTMENT_RECIPE_CORN_KUEH}, ALLOTMENT_RECIPE_PUMPKIN_KUEH},
    [ALLOTMENT_STALL_GREENGROCER] = {ALLOTMENT_BUYER_GREENGROCER, 9000, {ALLOTMENT_RECIPE_SAMBAL}, ALLOTMENT_RECIPE_RICE_DUMPLINGS},
};

// What it costs to go from the one before
static const u16 sStakePrices[ALLOTMENT_STAKE_COUNT] =
{
    [ALLOTMENT_STAKE_PARTNER]  = 2000,
    [ALLOTMENT_STAKE_CO_OWNER] = 8000,
};

// ---------------------------------------------------------------- people

struct AllotmentResident
{
    const u8 *title;        // over their hearts
    const u8 *name;         // on the notice board
    u8 favourite;
    u16 menu;               // bit per ALLOTMENT_TALK_*, besides gifts and orders
};

#define TALK(what) (1 << ALLOTMENT_TALK_ ## what)

static const struct AllotmentResident sResidents[ALLOTMENT_RESIDENT_COUNT] =
{
    [ALLOTMENT_RESIDENT_SENG]      = {COMPOUND_STRING("Uncle Seng"),      COMPOUND_STRING("Uncle Seng"),          ALLOTMENT_GOOD_PUMPKINS,     TALK(IMPROVE) | TALK(LAND) | TALK(HELP)},
    [ALLOTMENT_RESIDENT_COLLECTOR] = {COMPOUND_STRING("Stamp collector"), COMPOUND_STRING("the stamp collector"), ALLOTMENT_GOOD_STRAWBERRIES, TALK(STAMPS)},
    [ALLOTMENT_RESIDENT_FAMILY]    = {COMPOUND_STRING("Old neighbour"),   COMPOUND_STRING("the old neighbour"),   ALLOTMENT_GOOD_VEG_BOX},
    [ALLOTMENT_RESIDENT_CARVER]    = {COMPOUND_STRING("Pine carver"),     COMPOUND_STRING("the pine carver"),     ALLOTMENT_GOOD_SWEETCORN,    TALK(FURNITURE)},
    [ALLOTMENT_RESIDENT_BAKER]     = {COMPOUND_STRING("Baker"),           COMPOUND_STRING("the baker"),           ALLOTMENT_GOOD_BASKET,       TALK(BUY) | TALK(SELL) | TALK(KITCHEN) | TALK(STAKE)}, // selling on market days only
    [ALLOTMENT_RESIDENT_BEEKEEPER] = {COMPOUND_STRING("Beekeeper"),       COMPOUND_STRING("the beekeeper"),       ALLOTMENT_GOOD_PICKLES,      TALK(BUY) | TALK(SELL) | TALK(KITCHEN) | TALK(STAKE)}, // and buying, too
    [ALLOTMENT_RESIDENT_MILLER]    = {COMPOUND_STRING("Miller"),          COMPOUND_STRING("the miller"),          ALLOTMENT_GOOD_EGGANT_BERRIES,   TALK(SWAP) | TALK(GRIND)},
    [ALLOTMENT_RESIDENT_MERCHANT]  = {COMPOUND_STRING("Seed merchant"),   COMPOUND_STRING("the seed merchant"),   ALLOTMENT_GOOD_TOMATOES,     TALK(BUY) | TALK(SELL) | TALK(SWAP)},
};

// Who does what for the player, and how many hearts it takes
static const struct { u8 resident, hearts; } sPerks[ALLOTMENT_PERK_COUNT] =
{
    [ALLOTMENT_PERK_PHONE]         = {ALLOTMENT_RESIDENT_SENG, 1},
    [ALLOTMENT_PERK_STAMPS]        = {ALLOTMENT_RESIDENT_COLLECTOR, 1},
    [ALLOTMENT_PERK_STAMPS_DOUBLE] = {ALLOTMENT_RESIDENT_COLLECTOR, 3},
    [ALLOTMENT_PERK_HEIRLOOM]      = {ALLOTMENT_RESIDENT_FAMILY, 2},
    [ALLOTMENT_PERK_HEIRLOOM_ALL]  = {ALLOTMENT_RESIDENT_FAMILY, 4},
    [ALLOTMENT_PERK_TABLE]         = {ALLOTMENT_RESIDENT_CARVER, 2},
    [ALLOTMENT_PERK_TOAST]         = {ALLOTMENT_RESIDENT_BAKER, 1},
    [ALLOTMENT_PERK_HONEY]         = {ALLOTMENT_RESIDENT_BEEKEEPER, 2},
    [ALLOTMENT_PERK_MILLER_SWAPS]  = {ALLOTMENT_RESIDENT_MILLER, 2},
    [ALLOTMENT_PERK_MILLER_FLOUR]  = {ALLOTMENT_RESIDENT_MILLER, 3},
    [ALLOTMENT_PERK_SEEDS]         = {ALLOTMENT_RESIDENT_MERCHANT, 1},
    [ALLOTMENT_PERK_SEEDS_ALL]     = {ALLOTMENT_RESIDENT_MERCHANT, 2},
    [ALLOTMENT_PERK_SEEDS_CHEAP]   = {ALLOTMENT_RESIDENT_MERCHANT, 3},
};

// ---------------------------------------------------------------- furniture

struct AllotmentFurniture
{
    u8 decor;
    u8 shop;                // ALLOTMENT_SHOP_*
    u8 hearts;              // with the carver. The florist sells to anybody, on market days
    u16 price;
};

// In the order they're listed
static const struct AllotmentFurniture sFurniture[] =
{
    {DECOR_SMALL_CHAIR,     ALLOTMENT_SHOP_CARVER,  0,  800},
    {DECOR_SMALL_DESK,      ALLOTMENT_SHOP_CARVER,  0, 1500},
    {DECOR_FENCE_WIDTH,     ALLOTMENT_SHOP_CARVER,  0,  300},
    {DECOR_FENCE_LENGTH,    ALLOTMENT_SHOP_CARVER,  0,  300},
    {DECOR_RAGGED_CHAIR,    ALLOTMENT_SHOP_CARVER,  1, 1200},
    {DECOR_RAGGED_DESK,     ALLOTMENT_SHOP_CARVER,  1, 3500},
    {DECOR_CAMP_CHAIR,      ALLOTMENT_SHOP_CARVER,  2, 1500},
    {DECOR_CAMP_DESK,       ALLOTMENT_SHOP_CARVER,  2, 5000},
    {DECOR_POKEMON_CHAIR,   ALLOTMENT_SHOP_CARVER,  3, 2000},
    {DECOR_POKEMON_DESK,    ALLOTMENT_SHOP_CARVER,  3, 3000},

    {DECOR_RED_PLANT,       ALLOTMENT_SHOP_FLORIST, 0, 1500},
    {DECOR_TROPICAL_PLANT,  ALLOTMENT_SHOP_FLORIST, 0, 1500},
    {DECOR_PRETTY_FLOWERS,  ALLOTMENT_SHOP_FLORIST, 0, 1500},
    {DECOR_COLORFUL_PLANT,  ALLOTMENT_SHOP_FLORIST, 0, 3000},
    {DECOR_BIG_PLANT,       ALLOTMENT_SHOP_FLORIST, 0, 3000},
    {DECOR_GORGEOUS_PLANT,  ALLOTMENT_SHOP_FLORIST, 0, 4000},
};

// What each of them gives the player, once each: the first with an order, and the second to a good friend. If there's no room
// for one, it waits for the next time
static const struct { u8 forOrder, forFriend, hearts; } sFurnitureGifts[ALLOTMENT_RESIDENT_COUNT] =
{
    [ALLOTMENT_RESIDENT_SENG]      = {DECOR_GREEN_POSTER, DECOR_SEEDOT_DOLL,     3},
    [ALLOTMENT_RESIDENT_COLLECTOR] = {DECOR_BALL_POSTER,  DECOR_PIKACHU_DOLL,    3},
    [ALLOTMENT_RESIDENT_FAMILY]    = {DECOR_LONG_POSTER,  DECOR_ROUND_TV,        3},
    [ALLOTMENT_RESIDENT_CARVER]    = {DECOR_RED_POSTER,   DECOR_TREECKO_DOLL,    3},
    [ALLOTMENT_RESIDENT_BAKER]     = {DECOR_CUTE_POSTER,  DECOR_JIGGLYPUFF_DOLL, 3},
    [ALLOTMENT_RESIDENT_BEEKEEPER] = {DECOR_PIKA_POSTER,  DECOR_TOGEPI_DOLL,     3},
    [ALLOTMENT_RESIDENT_MILLER]    = {DECOR_SKY_POSTER,   DECOR_SWABLU_DOLL,     3},
    [ALLOTMENT_RESIDENT_MERCHANT]  = {DECOR_SEA_POSTER,   DECOR_SNORLAX_DOLL,    4},
};

// ---------------------------------------------------------------- Grand Table (docs/orchid/pinestamp_tycoon.md)

#define OFFER_MARKETS      4    // the player has been to this many before he turns up
#define OFFER_STALLS       2    // and is a partner in this many
#define UNDERCUT_MARKETS   3    // how many he trades at before he gets greedy
#define SIGNED_MARKETS     4    // how many his contract pays well for. Then that's when he does
#define TYCOON_BUYS        30   // of each crop, at each market, with nothing off for the last of them
#define TYCOON_LOW_PERCENT 80   // of the full price, once the small print cuts in
#define GRATITUDE_PERCENT  110  // what the stalls pay somebody who's turned him down
#define HURT_PERCENT       50   // of the friendship in a chat or a gift, for somebody who's signed

// What moves his grip on the market
#define GRIP_PER_MARKET    8    // each one he trades at with the player there
#define GRIP_SOLD_OFF_A_DAY 3   // the most that sales to the stalls take off it in a day. struct Allotment's gripSoldOff has to hold it
#define GOODS_PER_GRIP     3    // sold to him, for one more, or to the stalls, for one less
#define GRIP_PER_ORDER     5
#define GRIP_PER_STAKE     10   // for a co-owner

#define TIGHT_PRICE_COUNT  10   // instead of what's in src/data/ranch_town.h
#define SQUEEZED_CUT       50   // percent of a co-owner's usual share
#define KITCHEN_WORTH      50   // percent of what it pays that counts for the town
#define KITCHEN_BUYS       6    // goods in all, between one market day and the next. struct Allotment's kitchenSold has to hold it
#define CO_OP_GOODS        20   // sold to any of the stalls in a day, to outsell him

// Where each ALLOTMENT_GRIP_* starts
static const u8 sGrips[ALLOTMENT_GRIP_COUNT] =
{
    [ALLOTMENT_GRIP_FEWER] = 25,
    [ALLOTMENT_GRIP_SHUT]  = 50,
    [ALLOTMENT_GRIP_DIRE]  = 75,
};

// What somebody who's signed with him has to do for three of the neighbours. They pay the full price for it, and it fits a store
// with no barn
static const struct { u8 resident, good, count; } sFavours[ALLOTMENT_FAVOUR_COUNT] =
{
    {ALLOTMENT_RESIDENT_BAKER,     ALLOTMENT_GOOD_WHEAT,        24},
    {ALLOTMENT_RESIDENT_BEEKEEPER, ALLOTMENT_GOOD_STRAWBERRIES, 16},
    {ALLOTMENT_RESIDENT_FAMILY,    ALLOTMENT_GOOD_CARROTS,      20},
};

// His team is in src/data/trainers.party, at the levels it has with two badges or fewer. This is how much higher the rest go,
// by badges: just under the next Gym Leader's
static const u8 sTycoonLevels[NUM_BADGES + 1] = {0, 0, 0, 5, 9, 14, 20, 25, 29};

// How many Pokémon he brings, and how many levels they're down, by ALLOTMENT_GRIP_*. The last ones in the list are his best
static const struct { u8 count, levelsDown; } sTycoonTeams[ALLOTMENT_GRIP_COUNT] =
{
    [ALLOTMENT_GRIP_NONE]  = {3, 2},
    [ALLOTMENT_GRIP_FEWER] = {3, 1},
    [ALLOTMENT_GRIP_SHUT]  = {4, 0},
    [ALLOTMENT_GRIP_DIRE]  = {5, 0},
};

// ---------------------------------------------------------------- the pitch and the harvest festival

#define FESTIVAL_SHOPPERS  15   // struct Allotment's shoppersServed has to hold it
#define WANTED_CHANCE      15   // more likely to buy the crop everybody wants, and less likely for the one there's too much of
#define HAGGLE_CHANCE      50   // of those who won't pay it. They'll take the next price down

// For each ALLOTMENT_PRICE_*: percent of the best stall's price, and of shoppers who'll pay it
static const struct { u8 percent, chance; } sPitchPrices[ALLOTMENT_PRICE_COUNT] =
{
    [ALLOTMENT_PRICE_LOW]  = {100, 95},
    [ALLOTMENT_PRICE_FAIR] = {125, 80},
    [ALLOTMENT_PRICE_HIGH] = {150, 50},
};

#define FESTIVAL_DAYS      14   // from one to the next: every fourth market

// Out of 100, from what the entry's worth against the best thing in its class, and the judges' mood
#define SHOW_WORTH         60
#define SHOW_MOOD          40
static const struct { u8 score; u16 prize; } sRosettes[ALLOTMENT_ROSETTE_COUNT] =
{
    [ALLOTMENT_ROSETTE_FIRST]  = {75, 3000},
    [ALLOTMENT_ROSETTE_SECOND] = {50, 1500},
    [ALLOTMENT_ROSETTE_THIRD]  = {0, 500},
};

// The paper net's chance of tearing, a Goldeen at a time, and how many make each prize
static const u8 sTearChances[] = {5, 15, 30, 45, 60, 75, 90};
#define SCOOP_GOOD         3
#define SCOOP_BEST         5

// Crops the heirloom seeds help from the start. The rest follow later
static const bool8 sEasyHeirlooms[ALLOTMENT_CROP_COUNT] =
{
    [ALLOTMENT_GOOD_PAK_CHOI] = TRUE,
    [ALLOTMENT_GOOD_CARROTS]  = TRUE,
    [ALLOTMENT_GOOD_CABBAGES] = TRUE,
};

// Every STAMPS_PER_PRIZE stamps. After the last one the collector starts a new book
static const u16 sStampPrizes[] = {ITEM_PP_UP, ITEM_ABILITY_CAPSULE, ITEM_BOTTLE_CAP}; // Gold Bottle Caps come only from Billy, on Eight Island

enum { SWAP_GOODS, SWAP_SEEDS, SWAP_COMPOST };

struct AllotmentSwap
{
    u8 resident;
    u8 give, giveCount;     // ALLOTMENT_GOOD_NONE is any kind of Berry
    u8 kind;                // SWAP_*
    u8 get, getCount;
};

static const struct AllotmentSwap sSwaps[] =
{
    {ALLOTMENT_RESIDENT_MILLER,   ALLOTMENT_GOOD_NONE,     5,  SWAP_COMPOST, 0, 4},
    {ALLOTMENT_RESIDENT_MILLER,   ALLOTMENT_GOOD_STRAW,    6,  SWAP_COMPOST, 0, 4},
    {ALLOTMENT_RESIDENT_MILLER,   ALLOTMENT_GOOD_BASKET,   2,  SWAP_GOODS, ALLOTMENT_GOOD_WHEAT, 8},
    {ALLOTMENT_RESIDENT_MERCHANT, ALLOTMENT_GOOD_WHEAT,    10, SWAP_SEEDS, ALLOTMENT_GOOD_PUMPKINS, 4},
    {ALLOTMENT_RESIDENT_MERCHANT, ALLOTMENT_GOOD_PAK_CHOI, 10, SWAP_SEEDS, ALLOTMENT_GOOD_STRAWBERRIES, 6},
    {ALLOTMENT_RESIDENT_MERCHANT, ALLOTMENT_GOOD_CARROTS,  10, SWAP_SEEDS, ALLOTMENT_GOOD_TOMATOES, 8},
};

// What Uncle Seng starts the player off with: one bed's worth
static const u8 sStarterSeeds[ALLOTMENT_CROP_COUNT] =
{
    [ALLOTMENT_GOOD_PAK_CHOI] = 6,
    [ALLOTMENT_GOOD_CARROTS]  = 6,
};
