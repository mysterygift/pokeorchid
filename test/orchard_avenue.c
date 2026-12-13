#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "item.h"
#include "money.h"
#include "orchard_avenue.h"
#include "pokemon.h"
#include "random.h"
#include "test/test.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/map_event_ids.h"
#include "constants/metatile_labels.h"
#include "constants/pokemon.h"
#include "constants/species.h"

TEST("Orchard Avenue: the save data is the planned size")
{
    EXPECT_EQ(sizeof(struct OrchardShop), 8);
    EXPECT_EQ(sizeof(struct OrchardAvenue), 104);
}

TEST("Orchard Avenue: Lee's offer goes from new to made to accepted")
{
    OrchardAvenue_DebugReset();
    OrchardAvenue_GetState();
    EXPECT_EQ(gSpecialVar_Result, ORCHARD_STATE_NEW);
    OrchardAvenue_MeetLee();
    OrchardAvenue_GetState();
    EXPECT_EQ(gSpecialVar_Result, ORCHARD_STATE_OFFERED);
    OrchardAvenue_AcceptOffer();
    OrchardAvenue_GetState();
    EXPECT_EQ(gSpecialVar_Result, ORCHARD_STATE_OPEN);
}

TEST("Orchard Avenue: plots open with the avenue's level, two at first and eight by level 20")
{
    u32 level, count, last = 0;

    EXPECT_EQ(OrchardAvenue_GetPlotCount(0), 0);
    EXPECT_EQ(OrchardAvenue_GetPlotCount(1), 2);
    EXPECT_EQ(OrchardAvenue_GetPlotCount(19), 7);
    EXPECT_EQ(OrchardAvenue_GetPlotCount(20), 8);
    for (level = 0; level <= ORCHARD_MAX_LEVEL; level++)
    {
        count = OrchardAvenue_GetPlotCount(level);
        EXPECT_GE(count, last);
        EXPECT_LE(count, ORCHARD_PLOT_COUNT);
        last = count;
    }
}

TEST("Orchard Avenue: the first two shops take the plots by the entrance and there's no third")
{
    u32 plot, open = 0;

    OrchardAvenue_DebugReset();
    OrchardAvenue_AcceptOffer();
    gSpecialVar_0x8004 = ORCHARD_SHOP_CAFE;
    OrchardAvenue_OpenShop();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    gSpecialVar_0x8004 = ORCHARD_SHOP_DOJO;
    OrchardAvenue_OpenShop();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    gSpecialVar_0x8004 = ORCHARD_SHOP_MARKET;
    OrchardAvenue_OpenShop();
    EXPECT_EQ(gSpecialVar_Result, FALSE);

    EXPECT_EQ(gSaveBlock3Ptr->orchard.shops[3].type, ORCHARD_SHOP_CAFE);
    EXPECT_EQ(gSaveBlock3Ptr->orchard.shops[4].type, ORCHARD_SHOP_DOJO);
    EXPECT_EQ(gSaveBlock3Ptr->orchard.shops[3].rank, 1);
    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
        open += (gSaveBlock3Ptr->orchard.shops[plot].type != ORCHARD_SHOP_NONE);
    EXPECT_EQ(open, 2);
}

TEST("Orchard Avenue: empty plots hide their owner and open ones show them")
{
    u32 plot;

    OrchardAvenue_DebugReset();
    OrchardAvenue_AcceptOffer();
    gSpecialVar_0x8004 = ORCHARD_SHOP_FLORIST;
    OrchardAvenue_OpenShop();
    OrchardAvenue_SetUpOwners();
    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
        EXPECT_EQ(FlagGet(FLAG_TEMP_11 + plot), gSaveBlock3Ptr->orchard.shops[plot].type == ORCHARD_SHOP_NONE);
}

TEST("Orchard Avenue: a shop that doesn't exist can't open")
{
    OrchardAvenue_DebugReset();
    EXPECT_EQ(OrchardAvenue_OpenShopOnPlot(0, ORCHARD_SHOP_NONE), FALSE);
    EXPECT_EQ(OrchardAvenue_OpenShopOnPlot(0, ORCHARD_SHOP_TYPE_COUNT), FALSE);
    EXPECT_EQ(OrchardAvenue_OpenShopOnPlot(ORCHARD_PLOT_COUNT, ORCHARD_SHOP_CAFE), FALSE);
    EXPECT_EQ(gSaveBlock3Ptr->orchard.shops[0].type, ORCHARD_SHOP_NONE);
}

TEST("Orchard Avenue: every owner's sprite is in the build and on a shared palette")
{
    u32 type, owner;
    const struct ObjectEventGraphicsInfo *info;

    for (type = 0; type < ORCHARD_SHOP_TYPE_COUNT; type++)
    {
        for (owner = 0; owner < 2; owner++)
        {
            info = GetObjectEventGraphicsInfo(OrchardAvenue_GetOwnerGraphicsId(type, owner));
            EXPECT(info != NULL);
            EXPECT(info->paletteTag >= OBJ_EVENT_PAL_TAG_NPC_1 && info->paletteTag <= OBJ_EVENT_PAL_TAG_NPC_4);
        }
    }
}

TEST("Orchard Avenue: stall metatiles match the tileset's labels")
{
    EXPECT_EQ(OrchardAvenue_GetStallMetatile(ORCHARD_SHOP_NONE, 0, 0), METATILE_OrchardAvenue_Stalls);
    EXPECT_EQ(OrchardAvenue_GetStallMetatile(ORCHARD_SHOP_RAFFLE, 0, 0), METATILE_OrchardAvenue_Stall_Raffle);
    EXPECT_EQ(OrchardAvenue_GetStallMetatile(ORCHARD_SHOP_MARKET, 0, 0), METATILE_OrchardAvenue_Stall_Market);
    EXPECT_EQ(OrchardAvenue_GetStallMetatile(ORCHARD_SHOP_CAFE, 3, 2), METATILE_OrchardAvenue_Stall_Cafe + 3 * 8 + 2);
    EXPECT_EQ(OrchardAvenue_GetStallMetatile(ORCHARD_SHOP_NURSERY, 0, 0), METATILE_OrchardAvenue_Stall_Nursery);
}

// An avenue at `level` with nothing in demand or quiet but what its trend says
static struct OrchardAvenue *StartAvenue(u32 level, u32 trend)
{
    OrchardAvenue_DebugReset();
    OrchardAvenue_AcceptOffer();
    gSaveBlock3Ptr->orchard.level = level;
    gSaveBlock3Ptr->orchard.trend = trend;
    gSaveBlock3Ptr->orchard.trendDays = 3;
    return &gSaveBlock3Ptr->orchard;
}

// Trend 0: the Salon and Café are in demand, the Dojo is quiet
#define TREND_KALOS 0

TEST("Orchard Avenue: points carry over, levels stop at 60 and cost 28,910 in all")
{
    u32 level, total = 0;
    struct OrchardAvenue *avenue = StartAvenue(1, TREND_KALOS);

    OrchardAvenue_AddPoints(199);
    EXPECT_EQ(avenue->level, 1);
    OrchardAvenue_AddPoints(1);
    EXPECT_EQ(avenue->level, 2);
    EXPECT_EQ(avenue->points, 0);
    OrchardAvenue_AddPoints(210 + 220 + 5);
    EXPECT_EQ(avenue->level, 4);
    EXPECT_EQ(avenue->points, 5);

    avenue->level = 1;
    avenue->points = 0;
    for (level = 1; level < ORCHARD_MAX_LEVEL; level++)
        total += 200 + 10 * (level - 1);
    EXPECT_EQ(total, 28910);
    OrchardAvenue_AddPoints(total - 1);
    EXPECT_EQ(avenue->level, ORCHARD_MAX_LEVEL - 1);
    OrchardAvenue_AddPoints(1000);
    EXPECT_EQ(avenue->level, ORCHARD_MAX_LEVEL);
    EXPECT_EQ(avenue->points, 0);
}

TEST("Orchard Avenue: a shop needs 35 visits to reach rank 8, and all eight there starts the half-price week")
{
    u32 plot, visits = 0;
    struct OrchardAvenue *avenue = StartAvenue(20, TREND_KALOS);

    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
    {
        OrchardAvenue_OpenShopOnPlot(plot, ORCHARD_SHOP_MARKET);
        if (plot != 0)
            avenue->shops[plot].rank = ORCHARD_MAX_SHOP_RANK;
    }
    while (avenue->shops[0].rank < ORCHARD_MAX_SHOP_RANK)
    {
        EXPECT_EQ(avenue->saleDays, 0);
        OrchardAvenue_AddVisit(0);
        visits++;
    }
    EXPECT_EQ(visits, 35);
    EXPECT_EQ(avenue->saleDays, 7);
    EXPECT_EQ(OrchardAvenue_AddVisit(0), FALSE);
    OrchardAvenue_NewDay(6);
    EXPECT_EQ(avenue->saleDays, 1);
    OrchardAvenue_NewDay(1);
    EXPECT_EQ(avenue->saleDays, 0);
}

TEST("Orchard Avenue: changing a shop keeps half its rank, rounded up")
{
    struct OrchardAvenue *avenue = StartAvenue(20, TREND_KALOS);

    OrchardAvenue_OpenShopOnPlot(0, ORCHARD_SHOP_MARKET);
    avenue->shops[0].rank = 5;
    avenue->shops[0].soldOut = 0xFFFF;
    OrchardAvenue_ChangeShopOnPlot(0, ORCHARD_SHOP_CAFE);
    EXPECT_EQ(avenue->shops[0].type, ORCHARD_SHOP_CAFE);
    EXPECT_EQ(avenue->shops[0].rank, 3);
    EXPECT_EQ(avenue->shops[0].soldOut, 0);
}

TEST("Orchard Avenue: takings follow rank, prices and demand, and stop at three days")
{
    struct OrchardAvenue *avenue = StartAvenue(20, TREND_KALOS);

    OrchardAvenue_OpenShopOnPlot(0, ORCHARD_SHOP_MARKET);
    EXPECT_EQ(OrchardAvenue_GetDailyIncome(), 1000);
    avenue->shops[0].rank = 8;
    EXPECT_EQ(OrchardAvenue_GetDailyIncome(), 4500);
    avenue->shops[0].prices = ORCHARD_PRICES_HIGH;
    EXPECT_EQ(OrchardAvenue_GetDailyIncome(), 5850);
    avenue->shops[0].prices = ORCHARD_PRICES_LOW;
    EXPECT_EQ(OrchardAvenue_GetDailyIncome(), 3600);
    avenue->shops[0].prices = ORCHARD_PRICES_NORMAL;
    avenue->shops[0].type = ORCHARD_SHOP_CAFE;
    EXPECT_EQ(OrchardAvenue_GetDailyIncome(), 6750);
    avenue->shops[0].type = ORCHARD_SHOP_DOJO;
    EXPECT_EQ(OrchardAvenue_GetDailyIncome(), 2250);

    OrchardAvenue_NewDay(1);
    EXPECT_EQ(avenue->takings, 2250);
    OrchardAvenue_NewDay(1);
    EXPECT_EQ(avenue->takings, 4500);
    avenue->trendDays = 200;
    OrchardAvenue_NewDay(60000);
    EXPECT_EQ(avenue->takings, 6750);
    // a bonus waiting on top isn't cut down
    avenue->takings = 50000;
    OrchardAvenue_NewDay(1);
    EXPECT_EQ(avenue->takings, 50000);
}

TEST("Orchard Avenue: takings wait if the player can't carry them")
{
    struct OrchardAvenue *avenue = StartAvenue(5, TREND_KALOS);

    avenue->takings = 5000;
    SetMoney(&gSaveBlock1Ptr->money, MAX_MONEY - 1000);
    OrchardAvenue_CollectTakings();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_EQ(gSpecialVar_0x8004, TRUE);
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), MAX_MONEY);
    EXPECT_EQ(avenue->takings, 4000);
    OrchardAvenue_CollectTakings();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    EXPECT_EQ(avenue->takings, 4000);
    SetMoney(&gSaveBlock1Ptr->money, 0);
    OrchardAvenue_CollectTakings();
    EXPECT_EQ(GetMoney(&gSaveBlock1Ptr->money), 4000);
    EXPECT_EQ(avenue->takings, 0);
}

TEST("Orchard Avenue: a new day resets the daily limits and moves the trend on every third")
{
    u32 i, last;
    struct OrchardAvenue *avenue = StartAvenue(20, TREND_KALOS);

    OrchardAvenue_OpenShopOnPlot(0, ORCHARD_SHOP_MARKET);
    avenue->shops[0].soldOut = 0xFFFF;
    avenue->shops[0].pricesSet = TRUE;
    avenue->chatsToday = 10;
    avenue->heard = ORCHARD_HEARD_QUIET;
    OrchardAvenue_NewDay(1);
    EXPECT_EQ(avenue->shops[0].soldOut, 0);
    EXPECT_EQ(avenue->shops[0].pricesSet, FALSE);
    EXPECT_EQ(avenue->chatsToday, 0);
    EXPECT_EQ(avenue->trend, TREND_KALOS);
    EXPECT_EQ(avenue->heard, ORCHARD_HEARD_QUIET);
    OrchardAvenue_NewDay(2);
    EXPECT_NE(avenue->trend, TREND_KALOS);
    EXPECT_EQ(avenue->heard, 0);
    for (i = 0; i < 100; i++)
    {
        last = avenue->trend;
        OrchardAvenue_NewDay(3);
        EXPECT_NE(avenue->trend, last);
        EXPECT_NE(OrchardAvenue_GetDemand(ORCHARD_SHOP_NURSERY), ORCHARD_DEMAND_HIGH); // there isn't one
    }
}

TEST("Orchard Avenue: nothing happens at midnight before Lee's offer is accepted")
{
    OrchardAvenue_DebugReset();
    OrchardAvenue_NewDay(3);
    EXPECT_EQ(gSaveBlock3Ptr->orchard.takings, 0);
    EXPECT_EQ(gSaveBlock3Ptr->orchard.trendDays, 0);
}

TEST("Orchard Avenue: shoppers' opinions are true, and adjusting the shop changes them")
{
    struct OrchardAvenue *avenue = StartAvenue(1, TREND_KALOS);

    OrchardAvenue_OpenShopOnPlot(0, ORCHARD_SHOP_CAFE);     // in demand
    OrchardAvenue_OpenShopOnPlot(1, ORCHARD_SHOP_DOJO);     // quiet
    OrchardAvenue_OpenShopOnPlot(2, ORCHARD_SHOP_MARKET);   // neither
    EXPECT_EQ(OrchardAvenue_GetOpinions(0), 1 << ORCHARD_CHAT_LOVED);
    EXPECT_EQ(OrchardAvenue_GetOpinions(1), 1 << ORCHARD_CHAT_QUIET);
    EXPECT_EQ(OrchardAvenue_GetOpinions(2), 1 << ORCHARD_CHAT_NICE);

    avenue->shops[0].prices = avenue->shops[1].prices = avenue->shops[2].prices = ORCHARD_PRICES_HIGH;
    EXPECT_EQ(OrchardAvenue_GetOpinions(0), 1 << ORCHARD_CHAT_WORTH_IT);
    EXPECT_EQ(OrchardAvenue_GetOpinions(1), (1 << ORCHARD_CHAT_TOO_DEAR) | (1 << ORCHARD_CHAT_QUIET));
    EXPECT_EQ(OrchardAvenue_GetOpinions(2), 1 << ORCHARD_CHAT_TOO_DEAR);

    avenue->shops[0].prices = avenue->shops[1].prices = avenue->shops[2].prices = ORCHARD_PRICES_LOW;
    EXPECT_EQ(OrchardAvenue_GetOpinions(0), 1 << ORCHARD_CHAT_LOVED);
    EXPECT_EQ(OrchardAvenue_GetOpinions(1), 1 << ORCHARD_CHAT_BARGAIN);
    EXPECT_EQ(OrchardAvenue_GetOpinions(2), 1 << ORCHARD_CHAT_BARGAIN);

    avenue->shops[2].prices = ORCHARD_PRICES_NORMAL;
    OrchardAvenue_OpenShopOnPlot(3, ORCHARD_SHOP_MARKET);
    EXPECT_EQ(OrchardAvenue_GetOpinions(2), 1 << ORCHARD_CHAT_DUPLICATE);
    avenue->shops[3].type = ORCHARD_SHOP_NONE;
    avenue->level = 30;
    EXPECT_EQ(OrchardAvenue_GetOpinions(2), 1 << ORCHARD_CHAT_EMPTY);
    avenue->shops[2].rank = 5;
    EXPECT_EQ(OrchardAvenue_GetOpinions(2), 1 << ORCHARD_CHAT_NICE);
}

TEST("Orchard Avenue: a crowd is four different people who only want what can be had")
{
    u32 i, slot, other, faces = 0, wants = 0;
    struct OrchardShopper shoppers[ORCHARD_SHOPPER_COUNT];
    struct OrchardAvenue *avenue = StartAvenue(15, TREND_KALOS);
    const struct ObjectEventGraphicsInfo *info;

    OrchardAvenue_OpenShopOnPlot(3, ORCHARD_SHOP_CAFE);
    OrchardAvenue_OpenShopOnPlot(4, ORCHARD_SHOP_DOJO);
    for (i = 0; i < 300; i++)
    {
        avenue->crowdSeed = Random32();
        for (slot = 0; slot < ORCHARD_SHOPPER_COUNT; slot++)
        {
            OrchardAvenue_GetShopper(slot, &shoppers[slot]);
            info = GetObjectEventGraphicsInfo(shoppers[slot].graphicsId);
            EXPECT(info != NULL);
            EXPECT(info->width == 16 && info->height == 32);
            EXPECT_NE(shoppers[slot].chat, ORCHARD_CHAT_DONE);
            if (shoppers[slot].chat == ORCHARD_CHAT_FACE)
            {
                EXPECT_EQ(slot, 0);
                EXPECT_LT(shoppers[slot].type, NUM_BADGES);
                faces++;
                continue;
            }
            EXPECT_NE(shoppers[slot].type, ORCHARD_SHOP_NONE);
            EXPECT_NE(shoppers[slot].type, ORCHARD_SHOP_NURSERY);
            if (shoppers[slot].chat == ORCHARD_CHAT_WANTS)
                wants++;
            else
                EXPECT((OrchardAvenue_GetOpinions(shoppers[slot].plot) >> shoppers[slot].chat) & 1);
            for (other = 0; other < slot; other++)
            {
                if (shoppers[other].chat != ORCHARD_CHAT_FACE)
                    EXPECT_NE(shoppers[slot].graphicsId, shoppers[other].graphicsId);
            }
        }
    }
    EXPECT(faces > 40 && faces < 110);      // one crowd in four
    EXPECT(wants > 450 && wants < 750);     // half of everyone
}

TEST("Orchard Avenue: only ten chats a day count, and nobody counts twice")
{
    u32 i, points;
    struct OrchardAvenue *avenue = StartAvenue(59, TREND_KALOS);

    OrchardAvenue_OpenShopOnPlot(3, ORCHARD_SHOP_CAFE);
    for (i = 0; i < 40; i++)
    {
        avenue->crowdSeed = Random32();
        avenue->spokenTo = 0;
        avenue->flags |= 1 << 3;            // no Gym Leaders
        avenue->points = 0;
        gSpecialVar_LastTalked = LOCALID_ORCHARD_SHOPPER_1;
        OrchardAvenue_GetShopperChat();
        if (gSpecialVar_Result == ORCHARD_CHAT_WANTS)
        {
            gSpecialVar_Result = ORCHARD_SHOP_CAFE;
            OrchardAvenue_Recommend();
        }
        OrchardAvenue_EndChat();
        points = avenue->points;
        EXPECT_EQ(points != 0, i < 10);
        OrchardAvenue_EndChat();
        EXPECT_EQ(avenue->points, points);
        OrchardAvenue_GetShopperChat();
        EXPECT_EQ(gSpecialVar_Result, ORCHARD_CHAT_DONE);
    }
    EXPECT_EQ(avenue->chatsToday, 10);
}

TEST("Orchard Avenue: prices never drop so low that reselling makes money")
{
    u32 item, price, level, sale;
    struct OrchardAvenue *avenue = StartAvenue(1, TREND_KALOS);

    for (level = 1; level <= ORCHARD_MAX_LEVEL; level += ORCHARD_MAX_LEVEL - 1)
    {
        for (sale = 0; sale <= 1; sale++)
        {
            avenue->level = level;
            avenue->saleDays = sale;
            for (item = ITEM_POTION; item < ITEM_KOPI; item++)
            {
                price = OrchardAvenue_GetPlayerPrice(GetItemPrice(item), 76);
                EXPECT_GE(price, (GetItemPrice(item) + 1) / 2);
                EXPECT_GE(price, GetItemSellPrice(item));
            }
        }
    }
    EXPECT_EQ(OrchardAvenue_GetPlayerPrice(1000, 100), 500);
    avenue->saleDays = 0;
    EXPECT_EQ(OrchardAvenue_GetPlayerPrice(1000, 100), 900);
    avenue->level = 1;
    EXPECT_EQ(OrchardAvenue_GetPlayerPrice(1000, 100), 1000);
}

TEST("Orchard Avenue: a mystery box sells for less than its lowest price, on average")
{
    u32 box, price, value;

    for (box = 0; box < 4; box++)
    {
        value = OrchardAvenue_GetBoxValue(box, &price);
        EXPECT_GT(value, price / 8);
        EXPECT_LT(value, price / 2);
    }
}

TEST("Orchard Avenue: each line of stock sells out on its own")
{
    u32 type;
    static const u8 sTypes[] = {ORCHARD_SHOP_MARKET, ORCHARD_SHOP_CAFE};
    static const u16 sFirst[] = {ITEM_POTION, ITEM_KOPI}, sLast[] = {ITEM_MAX_ELIXIR, ITEM_MOOMOO_MILK};
    struct OrchardAvenue *avenue = StartAvenue(20, TREND_KALOS);

    for (type = 0; type < ARRAY_COUNT(sTypes); type++)
    {
        OrchardAvenue_OpenShopOnPlot(2, sTypes[type]);
        gSpecialVar_LastTalked = LOCALID_ORCHARD_OWNER_0 + 2;
        OrchardAvenue_GetTalkedToShop();
        EXPECT_EQ(gSpecialVar_Result, sTypes[type]);
        EXPECT_EQ(OrchardAvenue_IsItemSoldOut(sLast[type]), FALSE);
        OrchardAvenue_SetItemSoldOut(sLast[type]);
        EXPECT_EQ(OrchardAvenue_IsItemSoldOut(sLast[type]), TRUE);
        EXPECT_EQ(OrchardAvenue_IsItemSoldOut(sFirst[type]), FALSE);
        OrchardAvenue_NewDay(1);
        EXPECT_EQ(OrchardAvenue_IsItemSoldOut(sLast[type]), FALSE);
    }
    EXPECT_EQ(avenue->shops[2].type, ORCHARD_SHOP_CAFE);
}

TEST("Orchard Avenue: services work, cap, refuse Eggs and say when they'd do nothing")
{
    u32 value, i;
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_WOBBUFFET, 30, 0, OTID_STRUCT_PLAYER_ID);
    // Salon
    value = 100;
    SetMonData(&mon, MON_DATA_FRIENDSHIP, &value);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_SALON, 1, 0), ORCHARD_SERVICE_DONE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_FRIENDSHIP), 110);
    value = 250;
    SetMonData(&mon, MON_DATA_FRIENDSHIP, &value);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_SALON, 1, 0), ORCHARD_SERVICE_DONE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_FRIENDSHIP), 255);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_SALON, 1, 0), ORCHARD_SERVICE_NO_EFFECT);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_SALON, 3, 4), ORCHARD_SERVICE_NO_EFFECT);
    // Dojo, up to both caps
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_DOJO, 1, 0), ORCHARD_SERVICE_DONE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_EV), 8);
    for (i = 0; i < 4; i++)
        OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_DOJO, 8, 0);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_EV), 8 + 4 * 52);
    OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_DOJO, 8, 0);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_EV), MAX_PER_STAT_EVS);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_DOJO, 8, 0), ORCHARD_SERVICE_NO_EFFECT);
    for (i = 0; i < 6; i++)
        OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_DOJO, 8, 5);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPEED_EV), MAX_PER_STAT_EVS);
    OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_DOJO, 8, 1);
    EXPECT_EQ(GetMonEVCount(&mon), MAX_TOTAL_EVS);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK_EV), 6);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_DOJO, 8, 2), ORCHARD_SERVICE_NO_EFFECT);
    // Salon again: one stat, then all of them
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_SALON, 3, 4), ORCHARD_SERVICE_DONE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_EV), MAX_PER_STAT_EVS - 20);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_SALON, 8, 10), ORCHARD_SERVICE_DONE);
    EXPECT_EQ(GetMonEVCount(&mon), 0);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_SALON, 8, 10), ORCHARD_SERVICE_NO_EFFECT);
    // Café: gives its HP back
    value = 1;
    SetMonData(&mon, MON_DATA_HP, &value);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_CAFE, 1, 0), ORCHARD_SERVICE_DONE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), GetMonData(&mon, MON_DATA_MAX_HP));
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_EV), 4);
    // Nursery
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_NURSERY, 1, 0), ORCHARD_SERVICE_NOT_EGG);
    value = TRUE;
    SetMonData(&mon, MON_DATA_IS_EGG, &value);
    value = 6;
    SetMonData(&mon, MON_DATA_FRIENDSHIP, &value);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_NURSERY, 1, 0), ORCHARD_SERVICE_DONE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_FRIENDSHIP), 2);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_NURSERY, 7, 3), ORCHARD_SERVICE_DONE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_FRIENDSHIP), 1);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_NURSERY, 7, 3), ORCHARD_SERVICE_NO_EFFECT);
    for (i = ORCHARD_SHOP_SALON; i <= ORCHARD_SHOP_DOJO; i++)
        EXPECT_EQ(OrchardAvenue_ApplyService(&mon, i, 1, 0), ORCHARD_SERVICE_IS_EGG);
    EXPECT_EQ(OrchardAvenue_ApplyService(&mon, ORCHARD_SHOP_CAFE, 1, 0), ORCHARD_SERVICE_IS_EGG);
}

TEST("Orchard Avenue: the Raffle's odds get better with rank, and the draw is the same all day")
{
    u32 roll, rank, prize, first, better = 0, last = 0;

    for (rank = 1; rank <= ORCHARD_MAX_SHOP_RANK; rank++)
    {
        better = 0;
        for (roll = 0; roll < 1000; roll++)
        {
            prize = OrchardAvenue_RollRafflePrize(rank, roll);
            EXPECT_LT(prize, 5);
            better += (prize < 3);
        }
        EXPECT_GT(better, last);
        last = better;
    }
    EXPECT_EQ(last, 400);

    StartAvenue(20, TREND_KALOS);
    OrchardAvenue_OpenShopOnPlot(0, ORCHARD_SHOP_RAFFLE);
    gSpecialVar_LastTalked = LOCALID_ORCHARD_OWNER_0;
    OrchardAvenue_GetTalkedToShop();
    OrchardAvenue_DrawRaffle();
    first = gSpecialVar_0x8004;
    EXPECT_NE(gSpecialVar_Result, 0);
    OrchardAvenue_DrawRaffle();
    EXPECT_EQ(gSpecialVar_0x8004, first);
    OrchardAvenue_FinishRaffle();
    OrchardAvenue_DrawRaffle();
    EXPECT_EQ(gSpecialVar_Result, 0);
    OrchardAvenue_NewDay(1);
    OrchardAvenue_DrawRaffle();
    EXPECT_NE(gSpecialVar_Result, 0);
}

TEST("Orchard Avenue: Lee pays up for every fifth level, once each")
{
    u32 count = 0;
    struct OrchardAvenue *avenue = StartAvenue(4, TREND_KALOS);

    OrchardAvenue_GetReward();
    EXPECT_EQ(gSpecialVar_Result, 0);
    avenue->level = ORCHARD_MAX_LEVEL;
    for (OrchardAvenue_GetReward(); gSpecialVar_Result != 0; OrchardAvenue_GetReward())
    {
        count++;
        EXPECT_EQ(gSpecialVar_Result, count * 5);
        EXPECT_EQ(gSpecialVar_0x8005, count == 12 ? ITEM_COMET_SHARD : ITEM_RARE_CANDY);
        OrchardAvenue_TakeReward();
    }
    EXPECT_EQ(count, 12);
    EXPECT_EQ(avenue->takings, 20000 * (1 + 2 + 3 + 4 + 5 + 6));
}

TEST("Orchard Avenue: shoppers talk about shops that can still go up a rank, or any once they're all at the top")
{
    u32 i, plots;
    struct OrchardShopper shopper;
    struct OrchardAvenue *avenue = StartAvenue(10, TREND_KALOS);

    OrchardAvenue_OpenShopOnPlot(0, ORCHARD_SHOP_MARKET);
    OrchardAvenue_OpenShopOnPlot(1, ORCHARD_SHOP_CAFE);
    avenue->shops[0].rank = ORCHARD_MAX_SHOP_RANK;
    for (i = 0; i < 100; i++)
    {
        avenue->crowdSeed = Random32();
        OrchardAvenue_GetShopper(1, &shopper);
        if (shopper.chat != ORCHARD_CHAT_WANTS)
            EXPECT_EQ(shopper.plot, 1);
    }
    avenue->shops[1].rank = ORCHARD_MAX_SHOP_RANK;
    for (i = 0, plots = 0; i < 100; i++)
    {
        avenue->crowdSeed = Random32();
        OrchardAvenue_GetShopper(1, &shopper);
        if (shopper.chat != ORCHARD_CHAT_WANTS)
            plots |= 1 << shopper.plot;
    }
    EXPECT_EQ(plots, 3);
}
