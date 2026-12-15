// Orchard Avenue's numbers: everything worth tuning is here (docs/orchid/orchard_avenue.md).

#define CHATS_PER_DAY        10     // shoppers whose chat counts each day
#define VISITS_FOR_RANK(r)   ((r) + 1)                      // from rank r to r + 1
#define POINTS_FOR_LEVEL(l)  (200 + 10 * ((l) - 1))         // from level l to l + 1
#define EXPECTED_RANK(level) (1 + (level) * 7 / ORCHARD_MAX_LEVEL)  // below this, shoppers find the shelves empty
#define TREND_DAYS           3
#define SALE_DAYS            7
#define TAKINGS_DAYS         3      // takings stop building up after this many days' worth
#define OPEN_COST            5000
#define CHANGE_COST          10000
#define BONUS_PER_TEN_LEVELS 20000  // Lee's bonus at level 10, 40000 at 20...
#define FACE_POINTS          500
#define FACE_CHANCE          4      // one new crowd in this many has a Gym Leader in it, until one has been met that day

// The avenue level at which each further plot becomes available
static const u8 sPlotLevels[ORCHARD_PLOT_COUNT] = {1, 1, 3, 5, 8, 12, 16, 20};

static const u8 *const sShopNames[ORCHARD_SHOP_TYPE_COUNT] =
{
    [ORCHARD_SHOP_NONE]     = COMPOUND_STRING("empty shop"),
    [ORCHARD_SHOP_RAFFLE]   = COMPOUND_STRING("Raffle"),
    [ORCHARD_SHOP_SALON]    = COMPOUND_STRING("Beauty Salon"),
    [ORCHARD_SHOP_DOJO]     = COMPOUND_STRING("Dojo"),
    [ORCHARD_SHOP_MARKET]   = COMPOUND_STRING("Market"),
    [ORCHARD_SHOP_FLORIST]  = COMPOUND_STRING("Florist"),
    [ORCHARD_SHOP_ANTIQUES] = COMPOUND_STRING("Antiques shop"),
    [ORCHARD_SHOP_CAFE]     = COMPOUND_STRING("Café"),
    [ORCHARD_SHOP_NURSERY]  = COMPOUND_STRING("Nursery"),
};

static const u8 *const sGreetings[ORCHARD_GREETING_COUNT] =
{
    COMPOUND_STRING("Welcome to the avenue!"),
    COMPOUND_STRING("Selamat datang!"),
    COMPOUND_STRING("Everything must fly!"),
    COMPOUND_STRING("Plenty of time before your flight!"),
};

struct OrchardChat
{
    u16 points;
    bool8 visit;
};

static const struct OrchardChat sChats[ORCHARD_CHAT_COUNT] =
{
    [ORCHARD_CHAT_LOVED]     = {100, TRUE},
    [ORCHARD_CHAT_WORTH_IT]  = {50,  FALSE},
    [ORCHARD_CHAT_BARGAIN]   = {60,  TRUE},
    [ORCHARD_CHAT_NICE]      = {20,  FALSE},
    [ORCHARD_CHAT_TOO_DEAR]  = {20,  FALSE},
    [ORCHARD_CHAT_QUIET]     = {20,  FALSE},
    [ORCHARD_CHAT_EMPTY]     = {20,  FALSE},
    [ORCHARD_CHAT_DUPLICATE] = {20,  FALSE},
};

static const struct OrchardChat sAdvice[] =
{
    [ORCHARD_ADVICE_RIGHT]      = {100, TRUE},
    [ORCHARD_ADVICE_WRONG]      = {20,  FALSE},
    [ORCHARD_ADVICE_NONE_TRUE]  = {20,  FALSE},
    [ORCHARD_ADVICE_NONE_FALSE] = {0,   FALSE},
};

// Where this week's flights come from. The last two need a Nursery on the avenue.
struct OrchardTrend
{
    const u8 *place;
    u8 demand[2];
    u8 quiet;
};

static const struct OrchardTrend sTrends[] =
{
    {COMPOUND_STRING("Kalos"),             {ORCHARD_SHOP_SALON,    ORCHARD_SHOP_CAFE},     ORCHARD_SHOP_DOJO},
    {COMPOUND_STRING("Paldea"),            {ORCHARD_SHOP_CAFE,     ORCHARD_SHOP_MARKET},   ORCHARD_SHOP_ANTIQUES},
    {COMPOUND_STRING("Hoenn"),             {ORCHARD_SHOP_FLORIST,  ORCHARD_SHOP_RAFFLE},   ORCHARD_SHOP_SALON},
    {COMPOUND_STRING("Johto"),             {ORCHARD_SHOP_ANTIQUES, ORCHARD_SHOP_FLORIST},  ORCHARD_SHOP_RAFFLE},
    {COMPOUND_STRING("Kanto"),             {ORCHARD_SHOP_MARKET,   ORCHARD_SHOP_DOJO},     ORCHARD_SHOP_FLORIST},
    {COMPOUND_STRING("Sinnoh"),            {ORCHARD_SHOP_DOJO,     ORCHARD_SHOP_ANTIQUES}, ORCHARD_SHOP_CAFE},
    {COMPOUND_STRING("Unova"),             {ORCHARD_SHOP_RAFFLE,   ORCHARD_SHOP_SALON},    ORCHARD_SHOP_MARKET},
    {COMPOUND_STRING("Alola"),             {ORCHARD_SHOP_NURSERY,  ORCHARD_SHOP_FLORIST},  ORCHARD_SHOP_ANTIQUES},
    {COMPOUND_STRING("the Sevii Islands"), {ORCHARD_SHOP_NURSERY,  ORCHARD_SHOP_MARKET},   ORCHARD_SHOP_RAFFLE},
};
#define NURSERY_TREND_COUNT 2

// ---------------------------------------------------------------- people

// Everyone here is on the shared NPC palettes: a screen only has 16 sprite palettes

static const u16 sOwnerGraphicsIds[ORCHARD_SHOP_TYPE_COUNT][2] =
{
    [ORCHARD_SHOP_NONE]     = {OBJ_EVENT_GFX_MART_EMPLOYEE,      OBJ_EVENT_GFX_MART_EMPLOYEE},
    [ORCHARD_SHOP_RAFFLE]   = {OBJ_EVENT_GFX_ROOFTOP_SALE_WOMAN, OBJ_EVENT_GFX_MAN_2},
    [ORCHARD_SHOP_SALON]    = {OBJ_EVENT_GFX_BEAUTY,             OBJ_EVENT_GFX_WOMAN_2},
    [ORCHARD_SHOP_DOJO]     = {OBJ_EVENT_GFX_BLACK_BELT,         OBJ_EVENT_GFX_EXPERT_M},
    [ORCHARD_SHOP_MARKET]   = {OBJ_EVENT_GFX_MART_EMPLOYEE,      OBJ_EVENT_GFX_MAN_3},
    [ORCHARD_SHOP_FLORIST]  = {OBJ_EVENT_GFX_EXPERT_F,           OBJ_EVENT_GFX_WOMAN_1},
    [ORCHARD_SHOP_ANTIQUES] = {OBJ_EVENT_GFX_OLD_MAN,            OBJ_EVENT_GFX_MANIAC},
    [ORCHARD_SHOP_CAFE]     = {OBJ_EVENT_GFX_COOK,               OBJ_EVENT_GFX_POKEFAN_F},
    [ORCHARD_SHOP_NURSERY]  = {OBJ_EVENT_GFX_OLD_WOMAN,          OBJ_EVENT_GFX_WOMAN_4},
};

// Shoppers stand this many apart in the list, so it mustn't share a factor with the count
#define SHOPPER_STEP 7

static const u16 sShopperGraphicsIds[] =
{
    OBJ_EVENT_GFX_TOURIST_M,    OBJ_EVENT_GFX_TOURIST_F,   OBJ_EVENT_GFX_GENTLEMAN,  OBJ_EVENT_GFX_SAILOR,
    OBJ_EVENT_GFX_HIKER,        OBJ_EVENT_GFX_LASS,        OBJ_EVENT_GFX_YOUNGSTER,  OBJ_EVENT_GFX_PSYCHIC_M,
    OBJ_EVENT_GFX_HEX_MANIAC,   OBJ_EVENT_GFX_FAT_MAN,     OBJ_EVENT_GFX_POKEFAN_M,  OBJ_EVENT_GFX_CAMPER,
    OBJ_EVENT_GFX_PICNICKER,    OBJ_EVENT_GFX_MAN_1,       OBJ_EVENT_GFX_WOMAN_3,    OBJ_EVENT_GFX_MAN_4,
    OBJ_EVENT_GFX_WOMAN_5,      OBJ_EVENT_GFX_FISHERMAN,   OBJ_EVENT_GFX_ARTIST,     OBJ_EVENT_GFX_SCIENTIST_1,
    OBJ_EVENT_GFX_REPORTER_F,   OBJ_EVENT_GFX_CAMERAMAN,   OBJ_EVENT_GFX_RICH_BOY,   OBJ_EVENT_GFX_BUG_CATCHER,
};

STATIC_ASSERT(ARRAY_COUNT(sShopperGraphicsIds) % SHOPPER_STEP != 0, OrchardShoppersAreAllDifferent);

// Gym Leaders, in badge order, as they look in their Gyms
static const u16 sFaceGraphicsIds[NUM_BADGES] =
{
    OBJ_EVENT_GFX_HANA,         // Hana
    OBJ_EVENT_GFX_MERU,         // Meru
    OBJ_EVENT_GFX_MARIA,        // Maria
    OBJ_EVENT_GFX_TORK,         // Tork
    OBJ_EVENT_GFX_MO,           // Mo
    OBJ_EVENT_GFX_MARINA,       // Marina
    OBJ_EVENT_GFX_LARRY,        // Larry
    OBJ_EVENT_GFX_FREA,         // Frea
};

// Where shoppers stand: clear of the doorway, the counters, the seats and the arrivals board
static const u8 sSpots[][2] =
{
    {14, 6}, {20, 6}, {12, 10}, {23, 10}, {10, 5}, {25, 5}, {6, 6}, {29, 6}, {15, 9}, {25, 8}, {4, 9}, {31, 9},
};
#define SPOT_STEP 5

STATIC_ASSERT(ARRAY_COUNT(sSpots) % SPOT_STEP != 0, OrchardSpotsAreAllDifferent);

// ---------------------------------------------------------------- stock

// Sold through the usual shop screen. Each line can be bought once a day, up to `limit` of them.
// A line's place in its list is its bit in OrchardShop.soldOut, after the shop's services.
struct OrchardStock
{
    u16 item;
    u8 rank;        // of the shop, for it to be on sale
    u8 limit;
};

static const struct OrchardStock sDojoStock[] =
{
    {ITEM_EXP_CANDY_XS, 1, 20},
    {ITEM_EXP_CANDY_S,  2, 15},
    {ITEM_EXP_CANDY_M,  4, 10},
    {ITEM_EXP_CANDY_L,  6, 5},
    {ITEM_EXP_CANDY_XL, 8, 2},
    {}
};

static const struct OrchardStock sMarketStock[] =
{
    {ITEM_POTION,       1, 10},
    {ITEM_REPEL,        1, 10},
    {ITEM_SUPER_POTION, 1, 10},
    {ITEM_FULL_HEAL,    2, 10},
    {ITEM_SUPER_REPEL,  2, 10},
    {ITEM_HYPER_POTION, 3, 10},
    {ITEM_REVIVE,       3, 5},
    {ITEM_X_ATTACK,     4, 5},
    {ITEM_X_SP_ATK,     4, 5},
    {ITEM_X_SPEED,      4, 5},
    {ITEM_MAX_REPEL,    5, 10},
    {ITEM_MAX_POTION,   5, 10},
    {ITEM_ETHER,        6, 3},
    {ITEM_FULL_RESTORE, 7, 10},
    {ITEM_MAX_REVIVE,   8, 3},
    {ITEM_MAX_ELIXIR,   8, 2},
    {}
};

static const struct OrchardStock sFloristStock[] =
{
    {ITEM_ORAN_BERRY,     1, 10},
    {ITEM_PERSIM_BERRY,   1, 10},
    {ITEM_GROWTH_MULCH,   1, 5},
    {ITEM_LEPPA_BERRY,    2, 5},
    {ITEM_DAMP_MULCH,     2, 5},
    {ITEM_SITRUS_BERRY,   3, 10},
    {ITEM_STABLE_MULCH,   3, 5},
    {ITEM_LUM_BERRY,      4, 5},
    {ITEM_RICH_MULCH,     4, 5},
    {ITEM_POMEG_BERRY,    5, 5},
    {ITEM_KELPSY_BERRY,   5, 5},
    {ITEM_QUALOT_BERRY,   5, 5},
    {ITEM_HONDEW_BERRY,   6, 5},
    {ITEM_GREPA_BERRY,    6, 5},
    {ITEM_TAMATO_BERRY,   6, 5},
    {ITEM_AMAZE_MULCH,    8, 5},
    {}
};

static const struct OrchardStock sCafeStock[] =
{
    {ITEM_KOPI,        1, 5},
    {ITEM_KAYA_TOAST,  2, 5},
    {ITEM_STEAMED_BAO, 3, 5},
    {ITEM_MOOMOO_MILK, 5, 10},
    {}
};

static const struct OrchardStock *const sStock[ORCHARD_SHOP_TYPE_COUNT] =
{
    [ORCHARD_SHOP_DOJO]    = sDojoStock,
    [ORCHARD_SHOP_MARKET]  = sMarketStock,
    [ORCHARD_SHOP_FLORIST] = sFloristStock,
    [ORCHARD_SHOP_CAFE]    = sCafeStock,
};

// The Market undercuts the Mart by this many percent per rank
#define MARKET_DISCOUNT_PER_RANK 3

// ---------------------------------------------------------------- services

enum OrchardEffect
{
    ORCHARD_EFFECT_FRIENDSHIP,  // amount = friendship
    ORCHARD_EFFECT_EV_UP,       // amount = EVs, or 0 for sEvGains by rank, which also sets the price
    ORCHARD_EFFECT_EV_DOWN,     // sEvLosses by rank
    ORCHARD_EFFECT_EV_CLEAR,    // all of them
    ORCHARD_EFFECT_MEAL,        // amount = EVs of that stat; also MEAL_FRIENDSHIP, and all its HP back
    ORCHARD_EFFECT_FEAST,       // amount = friendship; also HP, PP and status
    ORCHARD_EFFECT_EGG,         // amount = Egg cycles taken off
    ORCHARD_EFFECT_BOX,         // a mystery box: amount = index into sBoxes
};

// Each can be had once a day. Its place in its list is its bit in OrchardShop.soldOut.
struct OrchardService
{
    const u8 *name;
    u8 rank;
    u8 effect;
    u8 stat;
    u8 amount;
    u16 price;
};

static const u8 sEvGains[ORCHARD_MAX_SHOP_RANK]  = {8, 12, 16, 20, 24, 32, 40, 52};
static const u8 sEvLosses[ORCHARD_MAX_SHOP_RANK] = {10, 10, 20, 30, 50, 80, 120, 252};
#define PRICE_PER_EV    100
#define MEAL_FRIENDSHIP 10

static const struct OrchardService sSalonServices[] =
{
    {COMPOUND_STRING("Brushing"),        1, ORCHARD_EFFECT_FRIENDSHIP, 0, 10, 500},
    {COMPOUND_STRING("Shampoo and set"), 2, ORCHARD_EFFECT_FRIENDSHIP, 0, 20, 900},
    {COMPOUND_STRING("Massage"),         4, ORCHARD_EFFECT_FRIENDSHIP, 0, 40, 1800},
    {COMPOUND_STRING("The works"),       6, ORCHARD_EFFECT_FRIENDSHIP, 0, 80, 3500},
    {COMPOUND_STRING("HP wrap"),         3, ORCHARD_EFFECT_EV_DOWN, STAT_HP,    0, 1000},
    {COMPOUND_STRING("Attack wrap"),     3, ORCHARD_EFFECT_EV_DOWN, STAT_ATK,   0, 1000},
    {COMPOUND_STRING("Defense wrap"),    3, ORCHARD_EFFECT_EV_DOWN, STAT_DEF,   0, 1000},
    {COMPOUND_STRING("Sp. Atk wrap"),    3, ORCHARD_EFFECT_EV_DOWN, STAT_SPATK, 0, 1000},
    {COMPOUND_STRING("Sp. Def wrap"),    3, ORCHARD_EFFECT_EV_DOWN, STAT_SPDEF, 0, 1000},
    {COMPOUND_STRING("Speed wrap"),      3, ORCHARD_EFFECT_EV_DOWN, STAT_SPEED, 0, 1000},
    {COMPOUND_STRING("Fresh start"),     8, ORCHARD_EFFECT_EV_CLEAR, 0, 0, 10000},
    {}
};

static const struct OrchardService sDojoServices[] =
{
    {COMPOUND_STRING("HP training"),      1, ORCHARD_EFFECT_EV_UP, STAT_HP},
    {COMPOUND_STRING("Attack training"),  1, ORCHARD_EFFECT_EV_UP, STAT_ATK},
    {COMPOUND_STRING("Defense training"), 1, ORCHARD_EFFECT_EV_UP, STAT_DEF},
    {COMPOUND_STRING("Sp. Atk training"), 1, ORCHARD_EFFECT_EV_UP, STAT_SPATK},
    {COMPOUND_STRING("Sp. Def training"), 1, ORCHARD_EFFECT_EV_UP, STAT_SPDEF},
    {COMPOUND_STRING("Speed training"),   1, ORCHARD_EFFECT_EV_UP, STAT_SPEED},
    {}
};

static const struct OrchardService sCafeServices[] =
{
    {COMPOUND_STRING("Chicken rice"), 1, ORCHARD_EFFECT_MEAL, STAT_HP,    4, 600},
    {COMPOUND_STRING("Satay"),        1, ORCHARD_EFFECT_MEAL, STAT_ATK,   4, 600},
    {COMPOUND_STRING("Roti prata"),   2, ORCHARD_EFFECT_MEAL, STAT_SPEED, 4, 600},
    {COMPOUND_STRING("Laksa"),        3, ORCHARD_EFFECT_MEAL, STAT_SPATK, 4, 600},
    {COMPOUND_STRING("Claypot tofu"), 4, ORCHARD_EFFECT_MEAL, STAT_DEF,   4, 600},
    {COMPOUND_STRING("Rojak"),        5, ORCHARD_EFFECT_MEAL, STAT_SPDEF, 4, 600},
    {COMPOUND_STRING("Nasi padang"),  7, ORCHARD_EFFECT_FEAST, 0, 50, 2500},
    {}
};

static const struct OrchardService sNurseryServices[] =
{
    {COMPOUND_STRING("Warm blanket"),  1, ORCHARD_EFFECT_EGG, 0, 4,  1000},
    {COMPOUND_STRING("Heat lamp"),     3, ORCHARD_EFFECT_EGG, 0, 8,  2500},
    {COMPOUND_STRING("Slugma cuddle"), 5, ORCHARD_EFFECT_EGG, 0, 15, 6000},
    {COMPOUND_STRING("Night nurse"),   7, ORCHARD_EFFECT_EGG, 0, 30, 15000},
    {}
};

static const struct OrchardService sAntiquesServices[] =
{
    {COMPOUND_STRING("Dusty box"),    1, ORCHARD_EFFECT_BOX, 0, 0, 1000},
    {COMPOUND_STRING("Old crate"),    3, ORCHARD_EFFECT_BOX, 0, 1, 4000},
    {COMPOUND_STRING("Sealed chest"), 5, ORCHARD_EFFECT_BOX, 0, 2, 10000},
    {COMPOUND_STRING("Royal coffer"), 7, ORCHARD_EFFECT_BOX, 0, 3, 25000},
    {}
};

static const struct OrchardService *const sServices[ORCHARD_SHOP_TYPE_COUNT] =
{
    [ORCHARD_SHOP_SALON]    = sSalonServices,
    [ORCHARD_SHOP_DOJO]     = sDojoServices,
    [ORCHARD_SHOP_ANTIQUES] = sAntiquesServices,
    [ORCHARD_SHOP_CAFE]     = sCafeServices,
    [ORCHARD_SHOP_NURSERY]  = sNurseryServices,
};

// ---------------------------------------------------------------- prizes

struct OrchardPrize
{
    u16 item;
    u8 count;
    u8 weight;
};

// Mystery boxes. On average what's inside must sell for less than half the box's price, the lowest it can drop to.
static const struct OrchardPrize sDustyBox[] =
{
    {ITEM_HEART_SCALE,   1, 20}, {ITEM_TINY_MUSHROOM, 1, 20}, {ITEM_HARD_STONE,   1, 15}, {ITEM_RELIC_COPPER,  1, 15},
    {ITEM_EVERSTONE,     1, 10}, {ITEM_OVAL_STONE,    1, 10}, {ITEM_PEARL,        1, 8},  {ITEM_STARDUST,      1, 2},
    {}
};

static const struct OrchardPrize sOldCrate[] =
{
    {ITEM_FIRE_STONE,    1, 12}, {ITEM_WATER_STONE,   1, 12}, {ITEM_THUNDER_STONE, 1, 12}, {ITEM_LEAF_STONE,   1, 12},
    {ITEM_ICE_STONE,     1, 10}, {ITEM_SUN_STONE,     1, 10}, {ITEM_MOON_STONE,    1, 10}, {ITEM_RELIC_SILVER, 1, 10},
    {ITEM_STARDUST,      1, 8},  {ITEM_BIG_PEARL,     1, 4},
    {}
};

static const struct OrchardPrize sSealedChest[] =
{
    {ITEM_SHINY_STONE,   1, 10}, {ITEM_DUSK_STONE,    1, 10}, {ITEM_DAWN_STONE,    1, 10}, {ITEM_HELIX_FOSSIL, 1, 7},
    {ITEM_DOME_FOSSIL,   1, 7},  {ITEM_OLD_AMBER,     1, 7},  {ITEM_ROOT_FOSSIL,   1, 7},  {ITEM_CLAW_FOSSIL,  1, 7},
    {ITEM_ARMOR_FOSSIL,  1, 7},  {ITEM_SKULL_FOSSIL,  1, 7},  {ITEM_RELIC_VASE,    1, 7},  {ITEM_RELIC_BAND,   1, 6},
    {ITEM_STAR_PIECE,    1, 8},
    {}
};

static const struct OrchardPrize sRoyalCoffer[] =
{
    {ITEM_NUGGET,        1, 22}, {ITEM_STAR_PIECE,    1, 18}, {ITEM_RELIC_STATUE,  1, 12}, {ITEM_RELIC_CROWN,  1, 8},
    {ITEM_RELIC_GOLD,    1, 10}, {ITEM_BOTTLE_CAP,    1, 14}, {ITEM_COVER_FOSSIL,  1, 4},  {ITEM_PLUME_FOSSIL, 1, 4},
    {ITEM_JAW_FOSSIL,    1, 4},  {ITEM_SAIL_FOSSIL,   1, 4},
    {}
};

static const struct OrchardPrize *const sBoxes[] = {sDustyBox, sOldCrate, sSealedChest, sRoyalCoffer};

// The Raffle: chances in 1000 of each prize by the shop's rank, then what it can be. The rest win the last prize.
#define RAFFLE_PRIZE_COUNT 5

static const u16 sRaffleOdds[ORCHARD_MAX_SHOP_RANK][RAFFLE_PRIZE_COUNT - 1] =
{
    { 2,  20, 100, 300},
    { 3,  30, 120, 320},
    { 4,  40, 140, 340},
    { 6,  55, 160, 360},
    { 8,  70, 180, 380},
    {10,  85, 200, 400},
    {15, 100, 230, 400},
    {20, 120, 260, 400},
};

static const struct OrchardPrize sRaffleFirst[]  = {{ITEM_MASTER_BALL, 1, 1}, {}}; // once per save, then a Rare Candy
static const struct OrchardPrize sRaffleSecond[] = {{ITEM_RARE_CANDY, 1, 3}, {ITEM_PP_UP, 1, 3}, {ITEM_BOTTLE_CAP, 1, 1}, {}};
static const struct OrchardPrize sRaffleThird[]  = {{ITEM_ULTRA_BALL, 3, 3}, {ITEM_MAX_REVIVE, 1, 2}, {ITEM_LUXURY_BALL, 1, 2}, {ITEM_EXP_CANDY_M, 1, 2}, {}};
static const struct OrchardPrize sRaffleFourth[] = {{ITEM_GREAT_BALL, 2, 3}, {ITEM_SUPER_POTION, 2, 3}, {ITEM_REPEL, 2, 2}, {ITEM_EXP_CANDY_S, 1, 2}, {}};
static const struct OrchardPrize sRaffleLast[]   = {{ITEM_POKE_BALL, 1, 3}, {ITEM_ORAN_BERRY, 2, 3}, {ITEM_PRETTY_FEATHER, 1, 1}, {}};

static const struct OrchardPrize *const sRafflePrizes[RAFFLE_PRIZE_COUNT] =
{
    sRaffleFirst, sRaffleSecond, sRaffleThird, sRaffleFourth, sRaffleLast,
};
