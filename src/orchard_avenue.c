// Orchard Avenue: the shopping strip at Changu Airport that the player runs for Lee Commerce
// (docs/orchid/orchard_avenue.md). State is gSaveBlock3Ptr->orchard; level 0 means Lee's offer hasn't been accepted.
// The numbers are in src/data/orchard_avenue.h, the words in data/maps/ChanguAirport_OrchardAvenue/scripts.pory.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "item.h"
#include "list_menu.h"
#include "malloc.h"
#include "money.h"
#include "naming_screen.h"
#include "new_game.h"
#include "orchard_avenue.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokemon.h"
#include "random.h"
#include "script_menu.h"
#include "shop.h"
#include "string_util.h"
#include "strings.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/layouts.h"
#include "constants/map_event_ids.h"
#include "constants/metatile_labels.h"
#include "constants/pokemon.h"
#include "constants/script_menu.h"
#include "constants/vars.h"
#include "data/orchard_avenue.h"

#define ORCHARD_FLAG_MET_LEE     (1 << 0)
#define ORCHARD_FLAG_MASTER_BALL (1 << 1) // won from the Raffle
#define ORCHARD_FLAG_RAFFLE      (1 << 2) // drawn today
#define ORCHARD_FLAG_FACE        (1 << 3) // met a Gym Leader today
#define ORCHARD_FLAGS_DAILY      (ORCHARD_FLAG_RAFFLE | ORCHARD_FLAG_FACE)

// The hall: plots are 4 blocks apart, 3 wide and 4 high, along the top of the map
#define PLOT_X(plot)      (2 + (plot) * 4)
#define PLOT_Y            0
#define STALL_WIDTH       3
#define STALL_HEIGHT      4

// Each plot's owner is hidden by FLAG_TEMP_11 + plot while it is empty and drawn from OBJ_EVENT_GFX_VAR_0 + plot.
// Shoppers are the same, after them.
#define PLOT_FLAG(plot)    (FLAG_TEMP_11 + (plot))
#define PLOT_VAR(plot)     (VAR_OBJ_GFX_ID_0 + (plot))
#define SHOPPER_FLAG(slot) (FLAG_TEMP_19 + (slot))
#define SHOPPER_VAR(slot)  (VAR_OBJ_GFX_ID_8 + (slot))

// VAR_TEMP_2 = 1 starts the scene where the next flight's shoppers come in
#define VAR_NEW_FLIGHT     VAR_TEMP_2

#define NO_SHOP ORCHARD_PLOT_COUNT

// Plots open from the middle outwards, so the first shops are the ones by the entrance.
static const u8 sPlotOrder[ORCHARD_PLOT_COUNT] = {3, 4, 2, 5, 1, 6, 0, 7};

static const u8 sDefaultName[] = _("Orchard Avenue");

STATIC_ASSERT(sizeof(sDefaultName) <= ORCHARD_NAME_LENGTH + 1, OrchardAvenueDefaultNameFits);

static EWRAM_DATA u8 sShop = 0;             // plot of the shopkeeper being talked to
static EWRAM_DATA bool8 sSelling = FALSE;   // the shop screen is open on its stock
static EWRAM_DATA u16 sItems[17] = {0};     // ... which is this
static EWRAM_DATA bool8 sTakingsPaused = FALSE; // the player is asleep
static EWRAM_DATA u8 sShopperSlot = 0;      // shopper being talked to
static EWRAM_DATA struct OrchardShopper sShopper = {0};

// Anything that shouldn't change when the player tries again (shoppers, prizes) comes from a seed
static u32 Mix(u32 seed, u32 salt)
{
    u32 x = seed ^ (salt * 0x9E3779B9);

    x ^= x >> 16;
    x *= 0x45D9F3B;
    x ^= x >> 16;
    x *= 0x45D9F3B;
    x ^= x >> 16;
    return x;
}

// The same all day, whatever the player saves and reloads
static u32 TodaysLuck(u32 salt)
{
    return Mix(GetTrainerId(gSaveBlock2Ptr->playerTrainerId) + VarGet(VAR_DAYS) * 0x1003F, salt);
}

static const struct OrchardTrend *GetTrend(void)
{
    u32 trend = gSaveBlock3Ptr->orchard.trend;
    return &sTrends[trend < ARRAY_COUNT(sTrends) ? trend : 0];
}

// ---------------------------------------------------------------- shops

u32 OrchardAvenue_GetPlotCount(u32 level)
{
    u32 count = 0;

    while (count < ORCHARD_PLOT_COUNT && level >= sPlotLevels[count])
        count++;
    return count;
}

// The next plot to open at the avenue's level, or ORCHARD_PLOT_COUNT if they're all taken.
u32 OrchardAvenue_GetFreePlot(void)
{
    u32 i, count = OrchardAvenue_GetPlotCount(gSaveBlock3Ptr->orchard.level);

    for (i = 0; i < count; i++)
    {
        if (gSaveBlock3Ptr->orchard.shops[sPlotOrder[i]].type == ORCHARD_SHOP_NONE)
            return sPlotOrder[i];
    }
    return ORCHARD_PLOT_COUNT;
}

u16 OrchardAvenue_GetOwnerGraphicsId(u32 type, u32 owner)
{
    if (type >= ORCHARD_SHOP_TYPE_COUNT)
        type = ORCHARD_SHOP_NONE;
    return sOwnerGraphicsIds[type][owner % ARRAY_COUNT(sOwnerGraphicsIds[0])];
}

// The tileset keeps two 4x4 stalls side by side (dev_scripts/orchard_avenue/build.py).
u32 OrchardAvenue_GetStallMetatile(u32 type, u32 row, u32 column)
{
    if (type >= ORCHARD_SHOP_TYPE_COUNT)
        type = ORCHARD_SHOP_NONE;
    return METATILE_OrchardAvenue_Stalls + type / 2 * 32 + type % 2 * 4 + row * 8 + column;
}

bool32 OrchardAvenue_OpenShopOnPlot(u32 plot, u32 type)
{
    struct OrchardShop *shop;

    if (plot >= ORCHARD_PLOT_COUNT || type == ORCHARD_SHOP_NONE || type >= ORCHARD_SHOP_TYPE_COUNT)
        return FALSE;

    shop = &gSaveBlock3Ptr->orchard.shops[plot];
    memset(shop, 0, sizeof(*shop));
    shop->type = type;
    shop->rank = 1;
    shop->owner = Random() % ARRAY_COUNT(sOwnerGraphicsIds[0]);
    return TRUE;
}

// A different shop on the same plot keeps half the rank, rounded up
void OrchardAvenue_ChangeShopOnPlot(u32 plot, u32 type)
{
    u32 rank = (gSaveBlock3Ptr->orchard.shops[plot].rank + 1) / 2;

    if (OrchardAvenue_OpenShopOnPlot(plot, type))
        gSaveBlock3Ptr->orchard.shops[plot].rank = rank;
}

static bool32 IsTypeAvailable(u32 type)
{
    return type != ORCHARD_SHOP_NURSERY
        || (gSaveBlock3Ptr->orchard.level >= ORCHARD_NURSERY_LEVEL && FlagGet(FLAG_SYS_GAME_CLEAR));
}

static u32 CountShops(u32 type)
{
    u32 plot, count = 0;

    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
        count += (gSaveBlock3Ptr->orchard.shops[plot].type == type);
    return count;
}

// Of two shops of the same kind, visits go to the lower rank
static u32 FindShop(u32 type)
{
    u32 plot, best = NO_SHOP;
    const struct OrchardShop *shops = gSaveBlock3Ptr->orchard.shops;

    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
    {
        if (shops[plot].type == type && (best == NO_SHOP || shops[plot].rank < shops[best].rank))
            best = plot;
    }
    return best;
}

enum OrchardDemand OrchardAvenue_GetDemand(u32 type)
{
    const struct OrchardTrend *trend = GetTrend();

    if (type == trend->demand[0] || type == trend->demand[1])
        return ORCHARD_DEMAND_HIGH;
    if (type == trend->quiet)
        return ORCHARD_DEMAND_QUIET;
    return ORCHARD_DEMAND_NORMAL;
}

// TRUE if the shop went up a rank
bool32 OrchardAvenue_AddVisit(u32 plot)
{
    u32 i;
    struct OrchardAvenue *avenue = &gSaveBlock3Ptr->orchard;
    struct OrchardShop *shop = &avenue->shops[plot];

    if (shop->type == ORCHARD_SHOP_NONE || shop->rank >= ORCHARD_MAX_SHOP_RANK)
        return FALSE;
    if (++shop->visits < VISITS_FOR_RANK(shop->rank))
        return FALSE;

    shop->visits = 0;
    shop->rank++;
    for (i = 0; i < ORCHARD_PLOT_COUNT && avenue->shops[i].rank == ORCHARD_MAX_SHOP_RANK; i++)
        ;
    if (i == ORCHARD_PLOT_COUNT)
        avenue->saleDays = SALE_DAYS;
    return TRUE;
}

void OrchardAvenue_AddPoints(u32 points)
{
    struct OrchardAvenue *avenue = &gSaveBlock3Ptr->orchard;

    points += avenue->points;
    while (avenue->level < ORCHARD_MAX_LEVEL && points >= POINTS_FOR_LEVEL(avenue->level))
    {
        points -= POINTS_FOR_LEVEL(avenue->level);
        avenue->level++;
    }
    avenue->points = (avenue->level < ORCHARD_MAX_LEVEL) ? points : 0;
}

// ---------------------------------------------------------------- days and money

u32 OrchardAvenue_GetShopIncome(u32 plot)
{
    static const u8 sPricePercent[] = {[ORCHARD_PRICES_NORMAL] = 100, [ORCHARD_PRICES_LOW] = 80, [ORCHARD_PRICES_HIGH] = 130};
    static const u8 sDemandPercent[] = {[ORCHARD_DEMAND_NORMAL] = 100, [ORCHARD_DEMAND_HIGH] = 150, [ORCHARD_DEMAND_QUIET] = 50};
    const struct OrchardShop *shop = &gSaveBlock3Ptr->orchard.shops[plot];

    if (shop->type == ORCHARD_SHOP_NONE)
        return 0;
    return 500 * (shop->rank + 1) * sPricePercent[shop->prices] / 100 * sDemandPercent[OrchardAvenue_GetDemand(shop->type)] / 100;
}

u32 OrchardAvenue_GetDailyIncome(void)
{
    u32 plot, total = 0;

    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
        total += OrchardAvenue_GetShopIncome(plot);
    return total;
}

static void NewTrend(void)
{
    struct OrchardAvenue *avenue = &gSaveBlock3Ptr->orchard;
    u32 count = ARRAY_COUNT(sTrends);

    if (CountShops(ORCHARD_SHOP_NURSERY) == 0)
        count -= NURSERY_TREND_COUNT;
    // never the same place twice running
    avenue->trend = (avenue->trend % count + 1 + Random() % (count - 1)) % count;
    avenue->trendDays = TREND_DAYS;
    avenue->heard = 0;
}

// For a night slept in the Pinestamp cottage: otherwise the bed would be the quickest way to make money in the game
void OrchardAvenue_PauseTakings(bool32 paused)
{
    sTakingsPaused = paused;
}

// From DoDailyEvents, at midnight or when the game is next switched on
void OrchardAvenue_NewDay(u32 days)
{
    u32 plot, cap, income;
    struct OrchardAvenue *avenue = &gSaveBlock3Ptr->orchard;

    if (avenue->level == 0 || days == 0)
        return;

    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
    {
        avenue->shops[plot].soldOut = 0;
        avenue->shops[plot].pricesSet = FALSE;
    }
    avenue->chatsToday = 0;
    avenue->flags &= ~ORCHARD_FLAGS_DAILY;
    avenue->saleDays = (avenue->saleDays > days) ? avenue->saleDays - days : 0;

    // After this many, takings are full and the trend has changed more than once
    if (days > TAKINGS_DAYS * 3)
        days = TAKINGS_DAYS * 3;
    for (; days != 0; days--)
    {
        income = sTakingsPaused ? 0 : OrchardAvenue_GetDailyIncome();
        cap = income * TAKINGS_DAYS;
        if (avenue->takings < cap)
            avenue->takings = min(avenue->takings + income, cap);
        if (avenue->trendDays <= 1)
            NewTrend();
        else
            avenue->trendDays--;
    }

    if (gMapHeader.mapLayoutId == LAYOUT_CHANGU_AIRPORT_ORCHARD_AVENUE)
        VarSet(VAR_NEW_FLIGHT, 1);
}

// What the player pays: `percent` of the usual price, less the avenue's discounts. Never under half, because items
// sell for a quarter.
u32 OrchardAvenue_GetPlayerPrice(u32 price, u32 percent)
{
    if (gSaveBlock3Ptr->orchard.level >= ORCHARD_DISCOUNT_LEVEL)
        percent = percent * 90 / 100;
    if (gSaveBlock3Ptr->orchard.saleDays != 0)
        percent /= 2;
    return (price * max(percent, 50) + 99) / 100;
}

// ---------------------------------------------------------------- shoppers

// A bit per ORCHARD_CHAT_* that is true of this shop right now. Shoppers only ever say one of these.
u32 OrchardAvenue_GetOpinions(u32 plot)
{
    const struct OrchardShop *shop = &gSaveBlock3Ptr->orchard.shops[plot];
    enum OrchardDemand demand = OrchardAvenue_GetDemand(shop->type);
    u32 opinions = 0;

    if (demand == ORCHARD_DEMAND_HIGH)
        opinions |= 1 << (shop->prices == ORCHARD_PRICES_HIGH ? ORCHARD_CHAT_WORTH_IT : ORCHARD_CHAT_LOVED);
    else if (shop->prices == ORCHARD_PRICES_LOW)
        opinions |= 1 << ORCHARD_CHAT_BARGAIN;
    else if (shop->prices == ORCHARD_PRICES_HIGH)
        opinions |= 1 << ORCHARD_CHAT_TOO_DEAR;

    if (demand == ORCHARD_DEMAND_QUIET && shop->prices != ORCHARD_PRICES_LOW)
        opinions |= 1 << ORCHARD_CHAT_QUIET;
    if (shop->rank < EXPECTED_RANK(gSaveBlock3Ptr->orchard.level))
        opinions |= 1 << ORCHARD_CHAT_EMPTY;
    if (demand != ORCHARD_DEMAND_HIGH && CountShops(shop->type) > 1)
        opinions |= 1 << ORCHARD_CHAT_DUPLICATE;
    if (opinions == 0)
        opinions = 1 << ORCHARD_CHAT_NICE;
    return opinions;
}

static u32 PickBit(u32 bits, u32 roll)
{
    u32 i, count = 0;

    for (i = 0; i < 32; i++)
        count += (bits >> i) & 1;
    roll %= count;
    for (i = 0; ; i++)
    {
        if (((bits >> i) & 1) && roll-- == 0)
            return i;
    }
}

// Shops that can still go up a rank come first, or the last few would take for ever
static u32 PickOpenPlot(u32 roll)
{
    u32 plot, open = 0, growing = 0;

    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
    {
        if (gSaveBlock3Ptr->orchard.shops[plot].type == ORCHARD_SHOP_NONE)
            continue;
        open |= 1 << plot;
        if (gSaveBlock3Ptr->orchard.shops[plot].rank < ORCHARD_MAX_SHOP_RANK)
            growing |= 1 << plot;
    }
    if (growing != 0)
        open = growing;
    return open == 0 ? NO_SHOP : PickBit(open, roll);
}

// Half want one of the shops that are open. The rest could want anything, more likely what's in demand.
static u32 PickWantedType(u32 seed)
{
    u32 type, count = 0;
    u8 types[ORCHARD_SHOP_TYPE_COUNT * 3];

    if (Mix(seed, 1) % 2 == 0)
        return gSaveBlock3Ptr->orchard.shops[PickOpenPlot(Mix(seed, 2))].type;

    for (type = ORCHARD_SHOP_NONE + 1; type < ORCHARD_SHOP_TYPE_COUNT; type++)
    {
        enum OrchardDemand demand = OrchardAvenue_GetDemand(type);

        if (!IsTypeAvailable(type) || demand == ORCHARD_DEMAND_QUIET)
            continue;
        types[count++] = type;
        if (demand == ORCHARD_DEMAND_HIGH)
        {
            types[count++] = type;
            types[count++] = type;
        }
    }
    return types[Mix(seed, 2) % count];
}

static u32 GetShopperCount(void)
{
    if (gSaveBlock3Ptr->orchard.level == 0)
        return 0;
    return gSaveBlock3Ptr->orchard.level >= ORCHARD_PERKS_LEVEL ? ORCHARD_SHOPPER_COUNT : ORCHARD_SHOPPER_COUNT / 2;
}

// Who is in this place in the crowd, and what they have to say about the avenue as it is now
void OrchardAvenue_GetShopper(u32 slot, struct OrchardShopper *shopper)
{
    const struct OrchardAvenue *avenue = &gSaveBlock3Ptr->orchard;
    u32 seed = Mix(avenue->crowdSeed, slot + 1);
    bool32 spokenTo = (avenue->spokenTo >> slot) & 1;

    memset(shopper, 0, sizeof(*shopper));
    shopper->plot = NO_SHOP;
    shopper->variant = Mix(seed, 3) % 2;
    shopper->graphicsId = sShopperGraphicsIds[(avenue->crowdSeed + slot * SHOPPER_STEP) % ARRAY_COUNT(sShopperGraphicsIds)];

    if (slot == 0 && avenue->level >= ORCHARD_FACES_LEVEL && Mix(seed, 4) % FACE_CHANCE == 0
     && (spokenTo || !(avenue->flags & ORCHARD_FLAG_FACE)))
    {
        shopper->chat = ORCHARD_CHAT_FACE;
        shopper->type = Mix(seed, 5) % NUM_BADGES;
        shopper->graphicsId = sFaceGraphicsIds[shopper->type];
    }
    else if (PickOpenPlot(0) == NO_SHOP)
    {
        shopper->chat = ORCHARD_CHAT_DONE;
    }
    else if (Mix(seed, 6) % 2 == 0)
    {
        shopper->chat = ORCHARD_CHAT_WANTS;
        shopper->type = PickWantedType(seed);
    }
    else
    {
        shopper->plot = PickOpenPlot(Mix(seed, 2));
        shopper->type = avenue->shops[shopper->plot].type;
        shopper->chat = PickBit(OrchardAvenue_GetOpinions(shopper->plot), Mix(seed, 7));
    }

    if (spokenTo)
        shopper->chat = ORCHARD_CHAT_DONE;
}

static void SetUpShoppers(void)
{
    u32 slot, spot, count = GetShopperCount();
    u32 first = gSaveBlock3Ptr->orchard.crowdSeed >> 8;
    struct OrchardShopper shopper;

    for (slot = 0; slot < ORCHARD_SHOPPER_COUNT; slot++)
    {
        if (slot >= count)
        {
            FlagSet(SHOPPER_FLAG(slot));
            continue;
        }
        spot = (first + slot * SPOT_STEP) % ARRAY_COUNT(sSpots);
        // not on top of the player, or of the Pokémon behind them
        if (abs(sSpots[spot][0] - gSaveBlock1Ptr->pos.x) <= 1 && abs(sSpots[spot][1] - gSaveBlock1Ptr->pos.y) <= 1)
            spot = (first + ORCHARD_SHOPPER_COUNT * SPOT_STEP) % ARRAY_COUNT(sSpots);
        OrchardAvenue_GetShopper(slot, &shopper);
        VarSet(SHOPPER_VAR(slot), shopper.graphicsId);
        SetObjEventTemplateCoords(LOCALID_ORCHARD_SHOPPER_0 + slot, sSpots[spot][0], sSpots[spot][1]);
        FlagClear(SHOPPER_FLAG(slot));
    }
}

// ---------------------------------------------------------------- stock

static u32 CountServices(u32 type)
{
    u32 count = 0;

    if (sServices[type] != NULL)
    {
        while (sServices[type][count].name != NULL)
            count++;
    }
    return count;
}

static struct OrchardShop *GetShop(void)
{
    return &gSaveBlock3Ptr->orchard.shops[sShop % ORCHARD_PLOT_COUNT];
}

bool32 OrchardAvenue_IsSelling(void)
{
    return sSelling;
}

// Which line of the shop's stock an item is. Every item on the shop screen is one of them.
static u32 GetStockLine(enum Item item)
{
    u32 line;
    const struct OrchardStock *stock = sStock[GetShop()->type];

    for (line = 0; stock[line].item != ITEM_NONE; line++)
    {
        if (stock[line].item == item)
            break;
    }
    return line;
}

u32 OrchardAvenue_GetItemPrice(enum Item item, u32 basePrice)
{
    const struct OrchardShop *shop = GetShop();
    return OrchardAvenue_GetPlayerPrice(basePrice, shop->type == ORCHARD_SHOP_MARKET ? 100 - MARKET_DISCOUNT_PER_RANK * shop->rank : 100);
}

u32 OrchardAvenue_GetItemLimit(enum Item item)
{
    return sStock[GetShop()->type][GetStockLine(item)].limit;
}

bool32 OrchardAvenue_IsItemSoldOut(enum Item item)
{
    return (GetShop()->soldOut >> (CountServices(GetShop()->type) + GetStockLine(item))) & 1;
}

void OrchardAvenue_SetItemSoldOut(enum Item item)
{
    GetShop()->soldOut |= 1 << (CountServices(GetShop()->type) + GetStockLine(item));
}

// Followed by waitstate
void OrchardAvenue_StartSelling(void)
{
    u32 line, count = 0;
    const struct OrchardShop *shop = GetShop();
    const struct OrchardStock *stock = sStock[shop->type];

    for (line = 0; stock[line].item != ITEM_NONE && count < ARRAY_COUNT(sItems) - 1; line++)
    {
        if (shop->rank >= stock[line].rank)
            sItems[count++] = stock[line].item;
    }
    sItems[count] = ITEM_NONE;
    sSelling = TRUE;
    CreatePokemartMenu(sItems);
}

void OrchardAvenue_StopSelling(void)
{
    sSelling = FALSE;
}

// ---------------------------------------------------------------- services

static u32 GetServicePrice(u32 type, u32 rank, u32 service)
{
    u32 price = sServices[type][service].price;

    if (sServices[type][service].effect == ORCHARD_EFFECT_EV_UP)
        price = sEvGains[rank - 1] * PRICE_PER_EV;
    return OrchardAvenue_GetPlayerPrice(price, 100);
}

static bool32 ChangeEv(struct Pokemon *mon, u32 stat, s32 change)
{
    s32 old = GetMonData(mon, MON_DATA_HP_EV + stat);
    s32 ev = old + change;
    u8 value;

    if (change > 0)
        ev = min(ev, old + MAX_TOTAL_EVS - GetMonEVCount(mon));
    value = max(0, min(ev, MAX_PER_STAT_EVS));
    SetMonData(mon, MON_DATA_HP_EV + stat, &value);
    return value != old;
}

static bool32 RaiseFriendship(struct Pokemon *mon, u32 amount)
{
    u32 old = GetMonData(mon, MON_DATA_FRIENDSHIP);
    u8 value = min(old + amount, MAX_FRIENDSHIP);

    SetMonData(mon, MON_DATA_FRIENDSHIP, &value);
    return value != old;
}

static bool32 RestorePp(struct Pokemon *mon)
{
    u32 i, before = 0, after = 0;

    for (i = 0; i < MAX_MON_MOVES; i++)
        before += GetMonData(mon, MON_DATA_PP1 + i);
    MonRestorePP(mon);
    for (i = 0; i < MAX_MON_MOVES; i++)
        after += GetMonData(mon, MON_DATA_PP1 + i);
    return before != after;
}

static bool32 RestoreHp(struct Pokemon *mon)
{
    u32 maxHp = GetMonData(mon, MON_DATA_MAX_HP);
    bool32 hurt = GetMonData(mon, MON_DATA_HP) != maxHp;

    SetMonData(mon, MON_DATA_HP, &maxHp);
    return hurt;
}

// ORCHARD_SERVICE_*
u32 OrchardAvenue_ApplyService(struct Pokemon *mon, u32 type, u32 rank, u32 service)
{
    const struct OrchardService *info = &sServices[type][service];
    bool32 isEgg = GetMonData(mon, MON_DATA_IS_EGG), changed = FALSE;
    u32 stat, cycles;
    u8 value;

    if (info->effect == ORCHARD_EFFECT_EGG)
    {
        if (!isEgg)
            return ORCHARD_SERVICE_NOT_EGG;
        cycles = GetMonData(mon, MON_DATA_FRIENDSHIP);  // an Egg's friendship is how many cycles it has left
        if (cycles <= 1)
            return ORCHARD_SERVICE_NO_EFFECT;
        value = max(1, (s32)cycles - info->amount);
        SetMonData(mon, MON_DATA_FRIENDSHIP, &value);
        return ORCHARD_SERVICE_DONE;
    }
    if (isEgg)
        return ORCHARD_SERVICE_IS_EGG;

    switch (info->effect)
    {
    case ORCHARD_EFFECT_FRIENDSHIP:
        changed = RaiseFriendship(mon, info->amount);
        break;
    case ORCHARD_EFFECT_EV_UP:
        changed = ChangeEv(mon, info->stat, sEvGains[rank - 1]);
        break;
    case ORCHARD_EFFECT_EV_DOWN:
        changed = ChangeEv(mon, info->stat, -sEvLosses[rank - 1]);
        break;
    case ORCHARD_EFFECT_EV_CLEAR:
        for (stat = 0; stat < NUM_STATS; stat++)
            changed |= ChangeEv(mon, stat, -MAX_PER_STAT_EVS);
        break;
    case ORCHARD_EFFECT_MEAL:
        changed = ChangeEv(mon, info->stat, info->amount);
        changed |= RaiseFriendship(mon, MEAL_FRIENDSHIP);
        CalculateMonStats(mon);
        changed |= RestoreHp(mon);
        break;
    case ORCHARD_EFFECT_FEAST:
        changed = RaiseFriendship(mon, info->amount);
        changed |= RestoreHp(mon);
        changed |= GetMonData(mon, MON_DATA_STATUS) != STATUS1_NONE;
        cycles = STATUS1_NONE;
        SetMonData(mon, MON_DATA_STATUS, &cycles);
        changed |= RestorePp(mon);
        break;
    }
    if (!changed)
        return ORCHARD_SERVICE_NO_EFFECT;
    CalculateMonStats(mon);
    return ORCHARD_SERVICE_DONE;
}

static const struct OrchardPrize *PickPrize(const struct OrchardPrize *prizes, u32 roll)
{
    u32 i, total = 0;

    for (i = 0; prizes[i].item != ITEM_NONE; i++)
        total += prizes[i].weight;
    roll %= total;
    for (i = 0; roll >= prizes[i].weight; i++)
        roll -= prizes[i].weight;
    return &prizes[i];
}

// What a box's contents sell for on average, for the tests
u32 OrchardAvenue_GetBoxValue(u32 box, u32 *price)
{
    u32 i, value = 0, total = 0;

    for (i = 0; sBoxes[box][i].item != ITEM_NONE; i++)
    {
        value += GetItemSellPrice(sBoxes[box][i].item) * sBoxes[box][i].count * sBoxes[box][i].weight;
        total += sBoxes[box][i].weight;
    }
    for (i = 0; sAntiquesServices[i].amount != box; i++)
        ;
    *price = sAntiquesServices[i].price;
    return value / total;
}

// 0 is first prize
u32 OrchardAvenue_RollRafflePrize(u32 rank, u32 roll)
{
    u32 prize;

    roll %= 1000;
    for (prize = 0; prize < RAFFLE_PRIZE_COUNT - 1 && roll >= sRaffleOdds[rank - 1][prize]; prize++)
        roll -= sRaffleOdds[rank - 1][prize];
    return prize;
}

// ---------------------------------------------------------------- scripts: the map

// VAR_RESULT = ORCHARD_STATE_*
void OrchardAvenue_GetState(void)
{
    if (gSaveBlock3Ptr->orchard.level != 0)
        gSpecialVar_Result = ORCHARD_STATE_OPEN;
    else if (gSaveBlock3Ptr->orchard.flags & ORCHARD_FLAG_MET_LEE)
        gSpecialVar_Result = ORCHARD_STATE_OFFERED;
    else
        gSpecialVar_Result = ORCHARD_STATE_NEW;
}

static void SetUpOwner(u32 plot)
{
    struct OrchardShop *shop = &gSaveBlock3Ptr->orchard.shops[plot];

    VarSet(PLOT_VAR(plot), OrchardAvenue_GetOwnerGraphicsId(shop->type, shop->owner));
    if (shop->type == ORCHARD_SHOP_NONE)
        FlagSet(PLOT_FLAG(plot));
    else
        FlagClear(PLOT_FLAG(plot));
}

// ON_TRANSITION, before the map's objects spawn
void OrchardAvenue_SetUpOwners(void)
{
    u32 plot;

    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
        SetUpOwner(plot);
    sSelling = FALSE;
}

// ON_TRANSITION and when a day passes inside: different people, wanting different things. Shows the first two or four;
// the others' FLAG_TEMP_19 + n are set.
void OrchardAvenue_NewCrowd(void)
{
    gSaveBlock3Ptr->orchard.crowdSeed = Random32();
    gSaveBlock3Ptr->orchard.spokenTo = 0;
    SetUpShoppers();
}

// ON_LOAD, and after a shop changes (followed by DrawWholeMapView)
void OrchardAvenue_DrawShops(void)
{
    u32 plot, row, column;

    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
    {
        for (row = 0; row < STALL_HEIGHT; row++)
        {
            for (column = 0; column < STALL_WIDTH; column++)
                MapGridSetMetatileIdAt(PLOT_X(plot) + column + MAP_OFFSET, PLOT_Y + row + MAP_OFFSET,
                    OrchardAvenue_GetStallMetatile(gSaveBlock3Ptr->orchard.shops[plot].type, row, column) | MAPGRID_IMPASSABLE);
        }
    }
}

// STR_VAR_1 = the avenue's name, STR_VAR_2 = its greeting. For the sign outside too, so it works before Lee's offer.
void OrchardAvenue_BufferName(void)
{
    const struct OrchardAvenue *avenue = &gSaveBlock3Ptr->orchard;

    if (avenue->level == 0)
        StringCopy(gStringVar1, sDefaultName);
    else
        StringCopy(gStringVar1, avenue->name);
    StringCopy(gStringVar2, sGreetings[avenue->greeting % ORCHARD_GREETING_COUNT]);
}

// STR_VAR_1 = the name of shop type VAR_0x8004
void OrchardAvenue_BufferTypeName(void)
{
    StringCopy(gStringVar1, sShopNames[gSpecialVar_0x8004 % ORCHARD_SHOP_TYPE_COUNT]);
}

// ---------------------------------------------------------------- scripts: menus

static void PushMenuItem(const u8 *name, u32 id)
{
    struct ListMenuItem item;
    u8 *buffer = Alloc(100); // freed by the menu

    StringCopy(buffer, name);
    item.name = buffer;
    item.id = id;
    MultichoiceDynamic_PushElement(item);
}

static void PushCancel(void)
{
    PushMenuItem(gText_Cancel2, MULTI_B_PRESSED);
}

// For sending a shopper to one: each kind of shop that's open, then ORCHARD_RECOMMEND_NONE
void OrchardAvenue_PushOpenTypes(void)
{
    u32 type;

    for (type = ORCHARD_SHOP_NONE + 1; type < ORCHARD_SHOP_TYPE_COUNT; type++)
    {
        if (CountShops(type) != 0)
            PushMenuItem(sShopNames[type], type);
    }
    PushMenuItem(COMPOUND_STRING("We haven't got one"), ORCHARD_RECOMMEND_NONE);
}

// Every kind that can open, except the one on plot VAR_0x8005 (ORCHARD_PLOT_COUNT: no exception)
void OrchardAvenue_PushShopTypes(void)
{
    u32 type;

    for (type = ORCHARD_SHOP_NONE + 1; type < ORCHARD_SHOP_TYPE_COUNT; type++)
    {
        if (IsTypeAvailable(type)
         && (gSpecialVar_0x8005 >= ORCHARD_PLOT_COUNT || gSaveBlock3Ptr->orchard.shops[gSpecialVar_0x8005].type != type))
            PushMenuItem(sShopNames[type], type);
    }
    PushCancel();
}

// The shops as they stand, left to right, then "Open a new shop" if there's a plot for one
void OrchardAvenue_PushShops(void)
{
    u32 plot;

    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
    {
        const struct OrchardShop *shop = &gSaveBlock3Ptr->orchard.shops[plot];

        if (shop->type == ORCHARD_SHOP_NONE)
            continue;
        ConvertIntToDecimalStringN(gStringVar1, shop->rank, STR_CONV_MODE_LEFT_ALIGN, 1);
        StringCopy(gStringVar2, sShopNames[shop->type]);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_2}, rank {STR_VAR_1}"));
        PushMenuItem(gStringVar4, plot);
    }
    if (OrchardAvenue_GetFreePlot() != ORCHARD_PLOT_COUNT)
        PushMenuItem(COMPOUND_STRING("Open a new shop"), ORCHARD_MENU_OPEN_SHOP);
    PushCancel();
}

void OrchardAvenue_PushLeeMenu(void)
{
    PushMenuItem(COMPOUND_STRING("Collect takings"), 0);
    PushMenuItem(COMPOUND_STRING("Shops"), 1);
    PushMenuItem(COMPOUND_STRING("What's the word?"), 2);
    if (gSaveBlock3Ptr->orchard.level >= ORCHARD_PERKS_LEVEL)
    {
        PushMenuItem(COMPOUND_STRING("Heal my Pokémon"), 3);
        PushMenuItem(COMPOUND_STRING("Name and greeting"), 4);
    }
    PushCancel();
}

void OrchardAvenue_PushGreetings(void)
{
    u32 i;

    for (i = 0; i < ORCHARD_GREETING_COUNT; i++)
        PushMenuItem(sGreetings[i], i);
    PushCancel();
}

// ---------------------------------------------------------------- scripts: shoppers

// VAR_RESULT = ORCHARD_CHAT_*, VAR_0x8004 = the kind of shop or which Gym Leader, VAR_0x8005 = which way to put it,
// STR_VAR_1 = the shop's name. For ORCHARD_CHAT_NICE, STR_VAR_2 = a kind that's in demand.
void OrchardAvenue_GetShopperChat(void)
{
    struct OrchardAvenue *avenue = &gSaveBlock3Ptr->orchard;

    sShopperSlot = gSpecialVar_LastTalked - LOCALID_ORCHARD_SHOPPER_0;
    if (sShopperSlot >= ORCHARD_SHOPPER_COUNT)
        sShopperSlot = 0;
    OrchardAvenue_GetShopper(sShopperSlot, &sShopper);
    StringCopy(gStringVar1, sShopNames[sShopper.chat == ORCHARD_CHAT_FACE ? ORCHARD_SHOP_NONE : sShopper.type]);

    switch (sShopper.chat)
    {
    case ORCHARD_CHAT_LOVED:
    case ORCHARD_CHAT_WORTH_IT:
        avenue->heard |= (GetTrend()->demand[0] == sShopper.type) ? ORCHARD_HEARD_DEMAND_1 : ORCHARD_HEARD_DEMAND_2;
        break;
    case ORCHARD_CHAT_NICE:
        StringCopy(gStringVar2, sShopNames[GetTrend()->demand[sShopper.variant]]);
        avenue->heard |= ORCHARD_HEARD_DEMAND_1 << sShopper.variant;
        break;
    case ORCHARD_CHAT_QUIET:
        avenue->heard |= ORCHARD_HEARD_QUIET;
        break;
    }
    gSpecialVar_Result = sShopper.chat;
    gSpecialVar_0x8004 = sShopper.type;
    gSpecialVar_0x8005 = sShopper.variant;
}

// VAR_RESULT = what the player picked from OrchardAvenue_PushOpenTypes. VAR_RESULT = ORCHARD_ADVICE_*,
// STR_VAR_1 = the shop picked
void OrchardAvenue_Recommend(void)
{
    u32 pick = gSpecialVar_Result;

    if (pick >= ORCHARD_SHOP_TYPE_COUNT)
        pick = ORCHARD_RECOMMEND_NONE;
    StringCopy(gStringVar1, sShopNames[pick]);
    if (pick == ORCHARD_RECOMMEND_NONE)
        gSpecialVar_Result = CountShops(sShopper.type) == 0 ? ORCHARD_ADVICE_NONE_TRUE : ORCHARD_ADVICE_NONE_FALSE;
    else
        gSpecialVar_Result = (pick == sShopper.type) ? ORCHARD_ADVICE_RIGHT : ORCHARD_ADVICE_WRONG;
    sShopper.variant = gSpecialVar_Result;
}

// After the shopper has had their say. Counts the chat, if it's one of the day's first ten.
// VAR_0x8004 = the new rank of the shop it helped or 0, STR_VAR_1 = that shop's name;
// VAR_0x8005 = the avenue's new level or 0, STR_VAR_2 = the level; VAR_0x8006 = whether that opens a plot;
// VAR_0x8007 = whether Lee has a reward; VAR_RESULT = whether the half-price week has just begun.
void OrchardAvenue_EndChat(void)
{
    struct OrchardAvenue *avenue = &gSaveBlock3Ptr->orchard;
    const struct OrchardChat *chat;
    u32 plot, level = avenue->level;
    bool32 rankedUp = FALSE;

    gSpecialVar_0x8004 = gSpecialVar_0x8005 = gSpecialVar_0x8006 = gSpecialVar_0x8007 = 0;
    gSpecialVar_Result = FALSE;
    if (sShopper.chat == ORCHARD_CHAT_DONE || (avenue->spokenTo >> sShopperSlot) & 1)
        return;
    avenue->spokenTo |= 1 << sShopperSlot;

    if (sShopper.chat == ORCHARD_CHAT_FACE)
    {
        avenue->flags |= ORCHARD_FLAG_FACE;
        OrchardAvenue_AddPoints(FACE_POINTS);
    }
    else
    {
        chat = (sShopper.chat == ORCHARD_CHAT_WANTS) ? &sAdvice[sShopper.variant] : &sChats[sShopper.chat];
        if (chat->points == 0 || avenue->chatsToday >= CHATS_PER_DAY)
            return;
        avenue->chatsToday++;
        OrchardAvenue_AddPoints(chat->points);
        plot = (sShopper.chat == ORCHARD_CHAT_WANTS) ? FindShop(sShopper.type) : sShopper.plot;
        if (chat->visit && plot < ORCHARD_PLOT_COUNT)
            rankedUp = OrchardAvenue_AddVisit(plot);
        if (rankedUp)
        {
            gSpecialVar_0x8004 = avenue->shops[plot].rank;
            StringCopy(gStringVar1, sShopNames[avenue->shops[plot].type]);
            gSpecialVar_Result = (avenue->saleDays == SALE_DAYS && avenue->shops[plot].rank == ORCHARD_MAX_SHOP_RANK);
        }
    }
    if (avenue->level != level)
    {
        gSpecialVar_0x8005 = avenue->level;
        gSpecialVar_0x8006 = OrchardAvenue_GetPlotCount(avenue->level) != OrchardAvenue_GetPlotCount(level);
        gSpecialVar_0x8007 = avenue->level / 5 != level / 5;
        ConvertIntToDecimalStringN(gStringVar2, avenue->level, STR_CONV_MODE_LEFT_ALIGN, 2);
    }
}

// STR_VAR_1, 2 = the kinds in demand, STR_VAR_3 = the quiet one, VAR_RESULT = which of those the player has heard
void OrchardAvenue_GetTrend(void)
{
    const struct OrchardTrend *trend = GetTrend();

    StringCopy(gStringVar1, sShopNames[trend->demand[0]]);
    StringCopy(gStringVar2, sShopNames[trend->demand[1]]);
    StringCopy(gStringVar3, sShopNames[trend->quiet]);
    gSpecialVar_Result = gSaveBlock3Ptr->orchard.heard;
}

// The arrivals board: STR_VAR_3 = where this week's flights come from, STR_VAR_1, 2 = what people from there like
void OrchardAvenue_HearArrivals(void)
{
    gSaveBlock3Ptr->orchard.heard |= ORCHARD_HEARD_DEMAND_1 | ORCHARD_HEARD_DEMAND_2;
    OrchardAvenue_GetTrend();
    StringCopy(gStringVar3, GetTrend()->place);
}

// ---------------------------------------------------------------- scripts: Lee Commerce

void OrchardAvenue_MeetLee(void)
{
    gSaveBlock3Ptr->orchard.flags |= ORCHARD_FLAG_MET_LEE;
}

void OrchardAvenue_AcceptOffer(void)
{
    if (gSaveBlock3Ptr->orchard.level == 0)
    {
        gSaveBlock3Ptr->orchard.level = 1;
        StringCopy(gSaveBlock3Ptr->orchard.name, sDefaultName);
        NewTrend();
    }
}

// VAR_0x8004 = ORCHARD_SHOP_*. Opens it on the next free plot and sets up its owner.
// VAR_RESULT = TRUE if there was a plot; VAR_0x8005 = the owner's local id, for addobject.
void OrchardAvenue_OpenShop(void)
{
    u32 plot = OrchardAvenue_GetFreePlot();

    gSpecialVar_Result = OrchardAvenue_OpenShopOnPlot(plot, gSpecialVar_0x8004);
    if (gSpecialVar_Result)
    {
        SetUpOwner(plot);
        gSpecialVar_0x8005 = LOCALID_ORCHARD_OWNER_0 + plot;
    }
}

// VAR_0x8005 = plot, VAR_0x8004 = its new ORCHARD_SHOP_*. Then VAR_0x8005 = the owner's local id, for addobject.
void OrchardAvenue_ChangeShop(void)
{
    OrchardAvenue_ChangeShopOnPlot(gSpecialVar_0x8005, gSpecialVar_0x8004);
    SetUpOwner(gSpecialVar_0x8005);
    gSpecialVar_0x8005 += LOCALID_ORCHARD_OWNER_0;
}

// VAR_0x8005 = plot, VAR_RESULT = ORCHARD_PRICES_*
void OrchardAvenue_SetPrices(void)
{
    struct OrchardShop *shop = &gSaveBlock3Ptr->orchard.shops[gSpecialVar_0x8005];

    if (gSpecialVar_Result <= ORCHARD_PRICES_HIGH && shop->prices != gSpecialVar_Result)
    {
        shop->prices = gSpecialVar_Result;
        shop->pricesSet = TRUE;
    }
}

// VAR_0x8005 = plot. STR_VAR_1 = its name, STR_VAR_2 = what it earns a day, STR_VAR_3 = visits to the next rank;
// VAR_0x8006 = its rank, VAR_0x8007 = its ORCHARD_PRICES_*, VAR_RESULT = whether they've been changed today
void OrchardAvenue_GetShopInfo(void)
{
    const struct OrchardShop *shop = &gSaveBlock3Ptr->orchard.shops[gSpecialVar_0x8005];

    StringCopy(gStringVar1, sShopNames[shop->type]);
    ConvertIntToDecimalStringN(gStringVar2, OrchardAvenue_GetShopIncome(gSpecialVar_0x8005), STR_CONV_MODE_LEFT_ALIGN, 5);
    ConvertIntToDecimalStringN(gStringVar3, VISITS_FOR_RANK(shop->rank) - shop->visits, STR_CONV_MODE_LEFT_ALIGN, 2);
    gSpecialVar_0x8006 = shop->rank;
    gSpecialVar_0x8007 = shop->prices;
    gSpecialVar_Result = shop->pricesSet;
}

// STR_VAR_1 = level, STR_VAR_2 = points to the next, STR_VAR_3 = chats that counted today,
// VAR_0x8004 = level, VAR_0x8005 = whether the day's chats are used up, VAR_0x8006 = half-price days left
void OrchardAvenue_GetStatus(void)
{
    const struct OrchardAvenue *avenue = &gSaveBlock3Ptr->orchard;

    ConvertIntToDecimalStringN(gStringVar1, avenue->level, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, POINTS_FOR_LEVEL(avenue->level) - avenue->points, STR_CONV_MODE_LEFT_ALIGN, 4);
    ConvertIntToDecimalStringN(gStringVar3, avenue->chatsToday, STR_CONV_MODE_LEFT_ALIGN, 2);
    gSpecialVar_0x8004 = avenue->level;
    gSpecialVar_0x8005 = avenue->chatsToday >= CHATS_PER_DAY;
    gSpecialVar_0x8006 = avenue->saleDays;
}

// VAR_RESULT = whether there was anything to collect and room for it, STR_VAR_1 = how much,
// VAR_0x8004 = whether some had to stay behind because the player can't carry more
void OrchardAvenue_CollectTakings(void)
{
    struct OrchardAvenue *avenue = &gSaveBlock3Ptr->orchard;
    u32 amount = min(avenue->takings, MAX_MONEY - GetMoney(&gSaveBlock1Ptr->money));

    AddMoney(&gSaveBlock1Ptr->money, amount);
    avenue->takings -= amount;
    ConvertIntToDecimalStringN(gStringVar1, amount, STR_CONV_MODE_LEFT_ALIGN, 6);
    gSpecialVar_Result = amount != 0;
    gSpecialVar_0x8004 = avenue->takings != 0;
}

static u32 GetNextRewardLevel(void)
{
    return (gSaveBlock3Ptr->orchard.rewarded / 5 + 1) * 5;
}

// VAR_RESULT = a level whose reward is due, or 0; VAR_0x8005 = the item; STR_VAR_1 = the bonus, or VAR_0x8006 = 0
void OrchardAvenue_GetReward(void)
{
    u32 level = GetNextRewardLevel();

    if (level > gSaveBlock3Ptr->orchard.level)
    {
        gSpecialVar_Result = 0;
        return;
    }
    gSpecialVar_Result = level;
    gSpecialVar_0x8005 = (level == ORCHARD_MAX_LEVEL) ? ITEM_COMET_SHARD : ITEM_RARE_CANDY;
    gSpecialVar_0x8006 = level % 10 == 0;
    ConvertIntToDecimalStringN(gStringVar1, level / 10 * BONUS_PER_TEN_LEVELS, STR_CONV_MODE_LEFT_ALIGN, 6);
}

// Once the item is in the bag. The bonus goes in with the takings, so none of it is lost if the player can't carry it.
void OrchardAvenue_TakeReward(void)
{
    u32 level = GetNextRewardLevel();

    gSaveBlock3Ptr->orchard.rewarded = level;
    if (level % 10 == 0)
        gSaveBlock3Ptr->orchard.takings += level / 10 * BONUS_PER_TEN_LEVELS;
}

// VAR_RESULT = which
void OrchardAvenue_SetGreeting(void)
{
    if (gSpecialVar_Result < ORCHARD_GREETING_COUNT)
        gSaveBlock3Ptr->orchard.greeting = gSpecialVar_Result;
}

// Followed by waitstate. Left as it was if the player enters nothing.
void OrchardAvenue_EnterName(void)
{
    DoNamingScreen(NAMING_SCREEN_ORCHARD_AVENUE, gSaveBlock3Ptr->orchard.name, 0, 0, 0, CB2_ReturnToFieldContinueScript);
}

// ---------------------------------------------------------------- scripts: shopkeepers

// VAR_RESULT = the ORCHARD_SHOP_* of the owner being talked to
void OrchardAvenue_GetTalkedToShop(void)
{
    u32 plot = gSpecialVar_LastTalked - LOCALID_ORCHARD_OWNER_0;

    sShop = min(plot, NO_SHOP);
    gSpecialVar_Result = plot < ORCHARD_PLOT_COUNT ? gSaveBlock3Ptr->orchard.shops[plot].type : ORCHARD_SHOP_NONE;
}

// The services the shop's rank offers that haven't been used today. VAR_RESULT = how many
void OrchardAvenue_PushServices(void)
{
    u32 i, count = 0;
    const struct OrchardShop *shop = GetShop();
    const struct OrchardService *services = sServices[shop->type];

    for (i = 0; services[i].name != NULL; i++)
    {
        if (shop->rank < services[i].rank || (shop->soldOut >> i) & 1)
            continue;
        ConvertIntToDecimalStringN(gStringVar1, GetServicePrice(shop->type, shop->rank, i), STR_CONV_MODE_LEFT_ALIGN, 6);
        StringCopy(gStringVar2, services[i].name);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_2}  ¥{STR_VAR_1}"));
        PushMenuItem(gStringVar4, i);
        count++;
    }
    if (count != 0)
        PushCancel();
    gSpecialVar_Result = count;
}

// VAR_0x8006 = the service. VAR_RESULT = whether the player can pay, STR_VAR_1 = its name, STR_VAR_2 = its price
void OrchardAvenue_PickService(void)
{
    const struct OrchardShop *shop = GetShop();
    u32 price = GetServicePrice(shop->type, shop->rank, gSpecialVar_0x8006);

    StringCopy(gStringVar1, sServices[shop->type][gSpecialVar_0x8006].name);
    ConvertIntToDecimalStringN(gStringVar2, price, STR_CONV_MODE_LEFT_ALIGN, 6);
    gSpecialVar_Result = IsEnoughMoney(&gSaveBlock1Ptr->money, price);
}

static void PayForService(u32 service)
{
    struct OrchardShop *shop = GetShop();

    RemoveMoney(&gSaveBlock1Ptr->money, GetServicePrice(shop->type, shop->rank, service));
    shop->soldOut |= 1 << service;
}

// VAR_0x8006 = the service, VAR_0x8004 = the party slot. VAR_RESULT = ORCHARD_SERVICE_*, and it's only paid for
// if it did something. STR_VAR_3 = the Pokémon's name
void OrchardAvenue_UseService(void)
{
    const struct OrchardShop *shop = GetShop();
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];

    GetMonNickname(mon, gStringVar3);
    gSpecialVar_Result = OrchardAvenue_ApplyService(mon, shop->type, shop->rank, gSpecialVar_0x8006);
    if (gSpecialVar_Result == ORCHARD_SERVICE_DONE)
        PayForService(gSpecialVar_0x8006);
}

// VAR_0x8006 = which box. VAR_0x8004 = the item in it, VAR_0x8005 = how many. Nothing is paid until it's in the bag,
// and trying again the same day finds the same thing.
void OrchardAvenue_OpenBox(void)
{
    const struct OrchardPrize *prize = PickPrize(sBoxes[sServices[GetShop()->type][gSpecialVar_0x8006].amount],
                                                 TodaysLuck(100 + sShop * 8 + gSpecialVar_0x8006));

    gSpecialVar_0x8004 = prize->item;
    gSpecialVar_0x8005 = prize->count;
}

void OrchardAvenue_PayForBox(void)
{
    PayForService(gSpecialVar_0x8006);
}

// VAR_RESULT = the prize, 1 (first) to 5, or 0 if today's draw has been made; VAR_0x8004 = the item, VAR_0x8005 = how many
void OrchardAvenue_DrawRaffle(void)
{
    u32 prize;
    const struct OrchardPrize *won;

    if (gSaveBlock3Ptr->orchard.flags & ORCHARD_FLAG_RAFFLE)
    {
        gSpecialVar_Result = 0;
        return;
    }
    prize = OrchardAvenue_RollRafflePrize(GetShop()->rank, TodaysLuck(1));
    won = PickPrize(sRafflePrizes[prize], TodaysLuck(2));
    gSpecialVar_0x8004 = won->item;
    gSpecialVar_0x8005 = won->count;
    if (won->item == ITEM_MASTER_BALL && gSaveBlock3Ptr->orchard.flags & ORCHARD_FLAG_MASTER_BALL)
        gSpecialVar_0x8004 = ITEM_RARE_CANDY;
    gSpecialVar_Result = prize + 1;
}

// VAR_0x8004 = the item, now that it's in the bag
void OrchardAvenue_FinishRaffle(void)
{
    gSaveBlock3Ptr->orchard.flags |= ORCHARD_FLAG_RAFFLE;
    if (gSpecialVar_0x8004 == ITEM_MASTER_BALL)
        gSaveBlock3Ptr->orchard.flags |= ORCHARD_FLAG_MASTER_BALL;
}

// ---------------------------------------------------------------- debug menu

void OrchardAvenue_DebugReset(void)
{
    memset(&gSaveBlock3Ptr->orchard, 0, sizeof(gSaveBlock3Ptr->orchard));
}

// One of each shop, at the top level
void OrchardAvenue_DebugOpenAll(void)
{
    u32 plot;

    OrchardAvenue_DebugReset();
    OrchardAvenue_MeetLee();
    OrchardAvenue_AcceptOffer();
    gSaveBlock3Ptr->orchard.level = ORCHARD_MAX_LEVEL;
    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
    {
        OrchardAvenue_OpenShopOnPlot(plot, ORCHARD_SHOP_RAFFLE + plot);
        gSaveBlock3Ptr->orchard.shops[plot].rank = ORCHARD_MAX_SHOP_RANK;
    }
}

void OrchardAvenue_DebugNextDay(void)
{
    OrchardAvenue_NewDay(1);
}

void OrchardAvenue_DebugLevelUp(void)
{
    if (gSaveBlock3Ptr->orchard.level != 0)
        OrchardAvenue_AddPoints(POINTS_FOR_LEVEL(gSaveBlock3Ptr->orchard.level));
}
