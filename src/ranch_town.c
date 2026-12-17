// How Pinestamp grows with the player's farm and ranch (Part 2 of docs/orchid/pinestamp_allotments.md): its prosperity, what they can pay
// for, contracts with the stalls and the school, and the cargo hall at Changu Airport, which pays more and does nothing for the town.
// Everything's in gSaveBlock3Ptr->ranch with the rest of the ranch. The numbers to tune are in src/data/ranch_town.h, Deng's page about it
// in src/ranch_books.c, and what each level looks like in src/data/ranch_town_map.h.
//
// The town has no layouts of its own for any of this: the pieces are drawn on whichever one it's using, the festival's as well. Nothing
// here goes down, so there's nothing to lose by staying away.
#include "global.h"
#include "allotment.h"
#include "clock.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "money.h"
#include "overworld.h"
#include "random.h"
#include "ranch.h"
#include "ranch_hands.h"
#include "ranch_town.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/allotment.h"
#include "constants/characters.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"
#include "data/ranch_town.h"

#define RANCH (&gSaveBlock3Ptr->ranch)
#define OUT_OF_TOWN -100

STATIC_ASSERT(RANCH_PROJECT_FIRST >= RANCH_BUILDING_COUNT && RANCH_PROJECT_FIRST + RANCH_PROJECT_COUNT <= 16, RanchProjectsFitTheSave);
STATIC_ASSERT(CARGO_ROOM <= 255 && SHOPPERS_BUSY <= 15, RanchTownFitsTheSave);
STATIC_ASSERT(RANCH_CONTRACT_SCHOOL == ALLOTMENT_BUYER_MERCHANT + 1, RanchContractsHaveEveryStall);

// ---------------------------------------------------------------- how it's doing

static u32 GetLevelAt(u32 points)
{
    u32 level = RANCH_TOWN_LEVELS;

    while (level > 1 && points < sLevels[level].points)
        level--;
    return level;
}

// From when the ranch opens. What the player's done for the town before that counts as far as level 2, and no further, so that there's
// something left to see
void RanchTown_Begin(void)
{
    u32 stall, points = gSaveBlock3Ptr->allotment.earned / YEN_PER_POINT;

    if (RANCH->townLevel != 0 || !Ranch_IsRoadOpen())
        return;
    for (stall = 0; stall < ALLOTMENT_STALL_COUNT; stall++)
        points += Allotment_GetStakePaid(stall) / YEN_PER_POINT;
    RANCH->prosperity = min(points, sLevels[2].points);
    RANCH->townLevel = GetLevelAt(RANCH->prosperity);
    Ranch_Changed();
}

void RanchTown_AddPoints(u32 points)
{
    if (!Ranch_IsRoadOpen())
        return;
    RanchTown_Begin();
    RANCH->prosperity = min(RANCH->prosperity + points, POINTS_MOST);
    Ranch_Changed();
}

// A lot of small sales come to the same as one big one
void RanchTown_AddSale(u32 yen, u32 percent)
{
    if (!Ranch_IsRoadOpen())
        return;
    yen = yen * percent / 100 + RANCH->townChange;
    RANCH->townChange = yen % YEN_PER_POINT;
    RanchTown_AddPoints(yen / YEN_PER_POINT);
}

void RanchTown_FilledOrder(void)
{
    RanchTown_AddPoints(ORDER_POINTS);
}

u32 RanchTown_GetLevel(void)
{
    if (!Ranch_IsRoadOpen())
        return 1;
    RanchTown_Begin();
    return GetLevelAt(RANCH->prosperity);
}

// Percent of the way to the next
u32 RanchTown_GetProgress(void)
{
    u32 level = RanchTown_GetLevel();

    if (level == RANCH_TOWN_LEVELS)
        return 100;
    return (RANCH->prosperity - sLevels[level].points) * 100 / (sLevels[level + 1].points - sLevels[level].points);
}

// Whether it's gone up since Deng last said so
bool32 RanchTown_IsLevelNews(void)
{
    return RanchTown_GetLevel() > max(RANCH->townLevel, 1);
}

void RanchTown_HeardLevel(void)
{
    u32 level = RanchTown_GetLevel();

    if (!Ranch_IsRoadOpen() || RANCH->townLevel == level)
        return;
    RANCH->townLevel = level;
    Ranch_Changed();
}

const u8 *RanchTown_GetLevelName(u32 level)
{
    return sLevels[level].name;
}

const u8 *RanchTown_GetLevelLine(u32 level)
{
    return sLevels[level].line;
}

// ---------------------------------------------------------------- what that changes

u32 RanchTown_GetFullPriceCount(void)
{
    u32 level = RanchTown_GetLevel();

    if (level >= RANCH_TOWN_HARVEST)
        return FULL_PRICE_HARVEST;
    return level >= RANCH_TOWN_BUYS_MORE ? FULL_PRICE_BUSY : FULL_PRICE_COUNT;
}

u32 RanchTown_GetShoppers(void)
{
    return RanchTown_GetLevel() >= RANCH_TOWN_DAY_TRIPPERS ? SHOPPERS_BUSY : SHOPPERS;
}

// How many go up on the notice board, if there's room. Twice as many once there are day trippers
u32 RanchTown_GetOrders(u32 days)
{
    return RanchTown_GetLevel() >= RANCH_TOWN_DAY_TRIPPERS ? days * 2 : days;
}

u32 RanchTown_GetOrderSize(u32 most)
{
    return RanchTown_GetLevel() >= RANCH_TOWN_DAY_TRIPPERS ? most * BIG_ORDER_PERCENT / 100 : most;
}

u32 RanchTown_GetClosingTime(void)
{
    return Ranch_HasBuilding(RANCH_PROJECT_LAMPS) ? CLOSING_TIME_LAMPS : CLOSING_TIME;
}

// ---------------------------------------------------------------- what the player can pay for

u32 RanchTown_GetProjectPrice(u32 project)
{
    return sProjects[project - RANCH_PROJECT_FIRST].price;
}

const u8 *RanchTown_GetProjectName(u32 project)
{
    return sProjects[project - RANCH_PROJECT_FIRST].name;
}

// Out of the player's purse. Returns RANCH_BUY_*
u32 RanchTown_PayForProject(u32 project)
{
    u32 price = RanchTown_GetProjectPrice(project);

    if (Ranch_HasBuilding(project) || !Ranch_IsRoadOpen())
        return RANCH_BUY_DONE;
    if (!IsEnoughMoney(&gSaveBlock1Ptr->money, price))
        return RANCH_BUY_NO_MONEY;
    RemoveMoney(&gSaveBlock1Ptr->money, price);
    RANCH->buildings |= 1 << project;
    RanchTown_AddSale(price, PROJECT_WORTH);
    return RANCH_BUY_DONE;
}

// What the school's garden has for the player today, the same all day. Returns RANCH_GARDEN_*
u32 RanchTown_TakeCrops(u32 *good)
{
    rng_value_t rng;

    *good = ALLOTMENT_GOOD_NONE;
    if (!Ranch_HasBuilding(RANCH_PROJECT_GARDEN) || RANCH->gardenToday)
        return RANCH_GARDEN_NONE;
    RtcCalcLocalTime();
    rng = LocalRandomSeed((RANCH->seed ^ 0x5C001) + gLocalTime.days * 7919);
    *good = 1 + LocalRandom(&rng) % (ALLOTMENT_CROP_COUNT - 1);
    if (Allotment_AddGoods(*good, GARDEN_CROPS) == GARDEN_CROPS) // none of them fitted
        return RANCH_GARDEN_STORE_FULL;
    RANCH->gardenToday = TRUE;
    Ranch_Changed();
    return RANCH_GARDEN_CROPS;
}

// ---------------------------------------------------------------- contracts
// Somebody local wants the same thing at every market for a while. Deng takes it out of the farm's store at the end of the day, before
// anybody else can sell it, and the money goes in the ranch's account. If there isn't enough that day, they go without and nobody's cross

// What they'd pay for one, whatever the market's doing. 0 if they've no use for it
static u32 GetUnitPrice(u32 good, u32 buyer)
{
    u32 stall, price;

    if (buyer != RANCH_CONTRACT_SCHOOL)
        return Allotment_GetPlainPrice(good, buyer - 1);
    for (stall = 0; stall < ALLOTMENT_BUYER_MERCHANT; stall++) // it's for school dinners, so not just the florist's
    {
        if (stall == ALLOTMENT_BUYER_FLORIST || Allotment_GetPlainPrice(good, stall) == 0)
            continue;
        price = Allotment_GetPlainPrice(good, ALLOTMENT_BUYER_PITCH);
        return price <= SCHOOL_PAYS_MOST ? price : 0;
    }
    return 0;
}

u32 RanchTown_GetContractPays(const struct RanchContract *contract)
{
    return contract->buyer == 0 ? 0 : contract->count * GetUnitPrice(contract->good, contract->buyer);
}

const u8 *RanchTown_GetContractBuyer(const struct RanchContract *contract)
{
    return sBuyers[contract->buyer];
}

// The day of the next market, counting today
static u32 GetMarketDay(void)
{
    u32 weekday = GetDayOfWeek(); // and it sets gLocalTime

    return Allotment_GetNextMarketDay(gLocalTime.days, weekday);
}

// What's on offer until the next market's over, for a place that hasn't got a contract. It follows from the date, and only ever asks for
// something the player could make. The two places never ask for the same
bool32 RanchTown_GetOffer(u32 place, struct RanchContract *offer)
{
    rng_value_t rng = LocalRandomSeed((RANCH->seed ^ 0xC0217AC7) + GetMarketDay() * 7919 + place * 31);
    u32 i, j, good, buyer, first, other = ALLOTMENT_GOOD_NONE;
    const struct RanchContract *neighbour = &RANCH->contracts[place ^ 1];
    struct RanchContract theirs;

    *offer = (struct RanchContract){0};
    if (!Ranch_IsRoadOpen() || RANCH->contracts[place].buyer != 0)
        return FALSE;
    if (neighbour->buyer != 0)
        other = neighbour->good;
    else if (place != 0 && RanchTown_GetOffer(0, &theirs))
        other = theirs.good;
    buyer = LocalRandom(&rng) % RANCH_CONTRACT_SCHOOL;
    first = LocalRandom(&rng) % (ALLOTMENT_GOOD_COUNT - 1);
    for (i = 0; i < RANCH_CONTRACT_SCHOOL; i++, buyer = (buyer + 1) % RANCH_CONTRACT_SCHOOL)
    {
        for (j = 0; j < ALLOTMENT_GOOD_COUNT - 1; j++)
        {
            good = 1 + (first + j) % (ALLOTMENT_GOOD_COUNT - 1);
            if (good == other || !Allotment_CanBeOrdered(good) || GetUnitPrice(good, buyer + 1) == 0)
                continue;
            *offer = (struct RanchContract)
            {
                .buyer = buyer + 1,
                .good = good,
                .count = Allotment_GetOrderSize(good) * CONTRACT_PERCENT / 100,
                .marketsLeft = CONTRACT_MARKETS,
            };
            return TRUE;
        }
    }
    return FALSE;
}

bool32 RanchTown_Sign(u32 place)
{
    struct RanchContract offer;

    if (!RanchTown_GetOffer(place, &offer))
        return FALSE;
    RANCH->contracts[place] = offer;
    Ranch_Changed();
    return TRUE;
}

// How many of a good are spoken for at the next market, so that nobody who works here sells them first
u32 RanchTown_GetPromised(u32 good)
{
    u32 i, count = 0;

    for (i = 0; i < RANCH_CONTRACT_COUNT; i++)
    {
        if (RANCH->contracts[i].buyer != 0 && RANCH->contracts[i].good == good)
            count += RANCH->contracts[i].count;
    }
    return count;
}

// At the end of a market, before anything else is sold
void RanchTown_DeliverContracts(void)
{
    u32 i, pays;

    for (i = 0; i < RANCH_CONTRACT_COUNT; i++)
    {
        struct RanchContract *contract = &RANCH->contracts[i];

        if (contract->buyer == 0)
            continue;
        if (gSaveBlock3Ptr->allotment.goods[contract->good] >= contract->count)
        {
            gSaveBlock3Ptr->allotment.goods[contract->good] -= contract->count;
            pays = RanchTown_GetContractPays(contract);
            RanchBooks_Add(RANCH_BOOK_ORDERS, pays);
            RanchTown_AddSale(pays, CONTRACT_WORTH);
        }
        if (--contract->marketsLeft == 0)
            *contract = (struct RanchContract){0};
    }
    Ranch_Changed();
}

// ---------------------------------------------------------------- far away

// How many more goods they'll load before the next market
u32 RanchTown_GetCargoRoom(void)
{
    return Ranch_IsRoadOpen() ? CARGO_ROOM - min(RANCH->cargoSold, CARGO_ROOM) : 0;
}

void RanchTown_LoadCargo(u32 count)
{
    RANCH->cargoSold = min(RANCH->cargoSold + count, CARGO_ROOM);
    Ranch_Changed();
}

// The plane's gone
void RanchTown_EndMarket(void)
{
    RANCH->cargoSold = 0;
}

void RanchTown_NewDay(void)
{
    RanchTown_Begin();
    RANCH->gardenToday = FALSE;
}

// ---------------------------------------------------------------- the map

#define LEVEL(n)     (n)
#define PROJECT(p)   (0x10 | RANCH_PROJECT_ ## p)
#define OTHER_DAYS   (1 << 0)
#define MARKET_DAY   (1 << 1)
#define FESTIVAL_DAY (1 << 2)
#define NOT_FESTIVAL (OTHER_DAYS | MARKET_DAY)
#define ANY_DAY      (OTHER_DAYS | MARKET_DAY | FESTIVAL_DAY)

struct RanchTownPiece
{
    u8 x, y;
    u16 metatile;
    u8 solid;
    u8 needs;   // LEVEL or PROJECT
    u8 days;
};

#include "data/ranch_town_map.h"

static bool32 IsThere(const struct RanchTownPiece *piece, u32 days)
{
    if ((piece->days & days) != days)
        return FALSE;
    return piece->needs & 0x10 ? Ranch_HasBuilding(piece->needs & 0xF) : RanchTown_GetLevel() >= piece->needs;
}

// (x, y) is where the town's first metatile is, MAP_OFFSET and all
static void DrawPieces(s32 x, s32 y, u32 days)
{
    u32 i;

    if (!Ranch_IsRoadOpen())
        return;
    for (i = 0; i < ARRAY_COUNT(sPieces); i++)
    {
        s32 cellX = x + sPieces[i].x, cellY = y + sPieces[i].y;

        if (cellX >= 0 && cellY >= 0 && IsThere(&sPieces[i], days))
            MapGridSetMetatileIdAt(cellX, cellY, sPieces[i].metatile | (sPieces[i].solid ? MAPGRID_IMPASSABLE : 0));
    }
}

// PinestampTown's ON_LOAD, after the market's been set up
void RanchTown_DrawTown(void)
{
    u32 day = OTHER_DAYS;

    if (FlagGet(FLAG_TEMP_PINESTAMP_FESTIVAL))
        day = FESTIVAL_DAY;
    else if (FlagGet(FLAG_TEMP_PINESTAMP_MARKET_OPEN))
        day = MARKET_DAY;
    DrawPieces(MAP_OFFSET, MAP_OFFSET, day);
}

// What can be seen of the town from the next map along. From there it's always an ordinary day, so it's only what's there on all of them
void RanchTown_DrawEdge(void)
{
    const struct MapConnections *connections = gMapHeader.connections;
    s32 i;

    for (i = 0; connections != NULL && i < connections->count; i++)
    {
        const struct MapConnection *next = &connections->connections[i];
        const struct MapLayout *here = gMapHeader.mapLayout, *town;

        if (next->mapGroup != MAP_GROUP(MAP_PINESTAMP_TOWN) || next->mapNum != MAP_NUM(MAP_PINESTAMP_TOWN))
            continue;
        town = Overworld_GetMapHeaderByGroupAndId(next->mapGroup, next->mapNum)->mapLayout;
        switch (next->direction)
        {
        case CONNECTION_NORTH:
            DrawPieces(next->offset + MAP_OFFSET, MAP_OFFSET - town->height, ANY_DAY);
            break;
        case CONNECTION_SOUTH:
            DrawPieces(next->offset + MAP_OFFSET, here->height + MAP_OFFSET, ANY_DAY);
            break;
        case CONNECTION_EAST:
            DrawPieces(here->width + MAP_OFFSET, next->offset + MAP_OFFSET, ANY_DAY);
            break;
        case CONNECTION_WEST:
            DrawPieces(MAP_OFFSET - town->width, next->offset + MAP_OFFSET, ANY_DAY);
            break;
        }
    }
}

static void KeepAway(u32 localId, bool32 here)
{
    if (!here)
        SetObjEventTemplateCoords(localId, OUT_OF_TOWN, OUT_OF_TOWN);
}

// PinestampTown's ON_TRANSITION. The day trippers come for the market, and leave the festival to the people who are in it: there's only
// room for so many on the green. They stand well away from it for the same reason
void RanchTown_PlacePeople(void)
{
    bool32 trippers = RanchTown_GetLevel() >= RANCH_TOWN_DAY_TRIPPERS && FlagGet(FLAG_TEMP_PINESTAMP_MARKET_OPEN) && !FlagGet(FLAG_TEMP_PINESTAMP_FESTIVAL);

    KeepAway(LOCALID_PINESTAMP_GARDEN_CHILD, Ranch_HasBuilding(RANCH_PROJECT_GARDEN));
    KeepAway(LOCALID_PINESTAMP_NIECE, Ranch_HasBuilding(RANCH_PROJECT_DAY_CARE));
    KeepAway(LOCALID_PINESTAMP_TRIPPER_1, trippers);
    KeepAway(LOCALID_PINESTAMP_TRIPPER_2, trippers);
    KeepAway(LOCALID_PINESTAMP_TRIPPER_3, trippers);
}

// ---------------------------------------------------------------- scripts

// VAR_RESULT = whether the market's shut for the night, VAR_0x8004 = the hour it shuts
void RanchTown_CheckClosing(void)
{
    RtcCalcLocalTime();
    gSpecialVar_0x8004 = RanchTown_GetClosingTime();
    gSpecialVar_Result = gLocalTime.hours >= gSpecialVar_0x8004;
}

// VAR_RESULT = the level, and the rest are whether each thing's been built
void RanchTown_GetState(void)
{
    gSpecialVar_Result = RanchTown_GetLevel();
    gSpecialVar_0x8004 = Ranch_HasBuilding(RANCH_PROJECT_LAMPS);
    gSpecialVar_0x8005 = Ranch_HasBuilding(RANCH_PROJECT_GARDEN);
    gSpecialVar_0x8006 = Ranch_HasBuilding(RANCH_PROJECT_DAY_CARE);
}

// VAR_0x8004 = RANCH_PROJECT_*. STR_VAR_2 = what it costs, as showmoneybox uses STR_VAR_1. VAR_0x8005 = whether the player has that much
void RanchTown_GetProjectHere(void)
{
    u32 price = RanchTown_GetProjectPrice(gSpecialVar_0x8004);

    ConvertIntToDecimalStringN(gStringVar2, price, STR_CONV_MODE_LEFT_ALIGN, 5);
    gSpecialVar_0x8005 = IsEnoughMoney(&gSaveBlock1Ptr->money, price);
    gSpecialVar_Result = Ranch_HasBuilding(gSpecialVar_0x8004);
}

void RanchTown_PayHere(void)
{
    gSpecialVar_Result = RanchTown_PayForProject(gSpecialVar_0x8004);
}

// VAR_0x8004 = which place. STR_VAR_1 = how many of what, STR_VAR_2 = who for, STR_VAR_3 = what they pay each market
void RanchTown_GetOfferHere(void)
{
    struct RanchContract offer;
    u8 *end;

    gSpecialVar_Result = RanchTown_GetOffer(gSpecialVar_0x8004, &offer);
    if (!gSpecialVar_Result)
        return;
    end = ConvertIntToDecimalStringN(gStringVar1, offer.count, STR_CONV_MODE_LEFT_ALIGN, 2);
    *end++ = CHAR_SPACE;
    StringCopy(end, Allotment_GetGoodName(offer.good));
    StringCopy(gStringVar2, RanchTown_GetContractBuyer(&offer));
    ConvertIntToDecimalStringN(gStringVar3, RanchTown_GetContractPays(&offer), STR_CONV_MODE_LEFT_ALIGN, 5);
}

void RanchTown_SignHere(void)
{
    gSpecialVar_Result = RanchTown_Sign(gSpecialVar_0x8004);
}

// VAR_RESULT = whether the town's gone up a level since Deng last said so, VAR_0x8005 = which it is. This counts as saying so
void RanchTown_TellLevelHere(void)
{
    gSpecialVar_Result = Ranch_AreLessonsOver() && RanchTown_IsLevelNews();
    gSpecialVar_0x8005 = RanchTown_GetLevel();
    if (gSpecialVar_Result)
        RanchTown_HeardLevel();
}

// VAR_RESULT = RANCH_CARGO_*, STR_VAR_1 = how many more goods they'll take
void RanchTown_GetCargoHere(void)
{
    u32 room;

    DoTimeBasedEvents();
    room = RanchTown_GetCargoRoom();
    gSpecialVar_Result = !Ranch_IsRoadOpen() ? RANCH_CARGO_CLOSED : room == 0 ? RANCH_CARGO_FULL : RANCH_CARGO_ROOM;
    ConvertIntToDecimalStringN(gStringVar1, room, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// VAR_RESULT = RANCH_GARDEN_*, STR_VAR_1 = what they've grown, STR_VAR_2 = how many the player gets
void RanchTown_TakeCropsHere(void)
{
    u32 good;

    DoTimeBasedEvents();
    gSpecialVar_Result = RanchTown_TakeCrops(&good);
    StringCopy(gStringVar1, Allotment_GetGoodName(good));
    ConvertIntToDecimalStringN(gStringVar2, GARDEN_CROPS, STR_CONV_MODE_LEFT_ALIGN, 1);
}

// ---------------------------------------------------------------- the debug menu

// Round again after the last
void RanchTown_DebugLevelUp(void)
{
    u32 level = RanchTown_GetLevel() % RANCH_TOWN_LEVELS + 1;

    Ranch_DebugOpen();
    RANCH->prosperity = sLevels[level].points;
    RANCH->townLevel = max(level - 1, 1);
    ConvertIntToDecimalStringN(gStringVar1, level, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringCopy(gStringVar2, sLevels[level].name);
    Ranch_Changed();
}

void RanchTown_DebugProjects(void)
{
    u32 project;

    Ranch_DebugOpen();
    for (project = RANCH_PROJECT_FIRST; project < RANCH_PROJECT_FIRST + RANCH_PROJECT_COUNT; project++)
        RANCH->buildings |= 1 << project;
    Ranch_Changed();
}
