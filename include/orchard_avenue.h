#ifndef GUARD_ORCHARD_AVENUE_H
#define GUARD_ORCHARD_AVENUE_H

#include "constants/items.h"
#include "constants/orchard_avenue.h"

struct OrchardShopper
{
    u16 graphicsId;
    u8 chat;        // ORCHARD_CHAT_*
    u8 type;        // the shop type they want or are talking about. For ORCHARD_CHAT_FACE, which Gym Leader
    u8 plot;        // the shop they're talking about
    u8 variant;     // which way they put it
};

enum OrchardDemand
{
    ORCHARD_DEMAND_NORMAL,
    ORCHARD_DEMAND_HIGH,
    ORCHARD_DEMAND_QUIET,
};

// Rules
u32 OrchardAvenue_GetPlotCount(u32 level);
u32 OrchardAvenue_GetFreePlot(void);
bool32 OrchardAvenue_OpenShopOnPlot(u32 plot, u32 type);
void OrchardAvenue_ChangeShopOnPlot(u32 plot, u32 type);
u16 OrchardAvenue_GetOwnerGraphicsId(u32 type, u32 owner);
u32 OrchardAvenue_GetStallMetatile(u32 type, u32 row, u32 column);
enum OrchardDemand OrchardAvenue_GetDemand(u32 type);
u32 OrchardAvenue_GetOpinions(u32 plot);
void OrchardAvenue_GetShopper(u32 slot, struct OrchardShopper *shopper);
void OrchardAvenue_AddPoints(u32 points);
bool32 OrchardAvenue_AddVisit(u32 plot);
u32 OrchardAvenue_GetShopIncome(u32 plot);
u32 OrchardAvenue_GetDailyIncome(void);
void OrchardAvenue_PauseTakings(bool32 paused);
void OrchardAvenue_NewDay(u32 days);
u32 OrchardAvenue_GetPlayerPrice(u32 price, u32 percent);
u32 OrchardAvenue_ApplyService(struct Pokemon *mon, u32 type, u32 rank, u32 service);
u32 OrchardAvenue_GetBoxValue(u32 box, u32 *price);
u32 OrchardAvenue_RollRafflePrize(u32 rank, u32 roll);

// src/shop.c, while one of the avenue's shops is selling from its stock
bool32 OrchardAvenue_IsSelling(void);
u32 OrchardAvenue_GetItemPrice(enum Item item, u32 basePrice);
u32 OrchardAvenue_GetItemLimit(enum Item item);
bool32 OrchardAvenue_IsItemSoldOut(enum Item item);
void OrchardAvenue_SetItemSoldOut(enum Item item);

// callnative, from data/maps/ChanguAirport_OrchardAvenue/scripts.pory
void OrchardAvenue_GetState(void);
void OrchardAvenue_SetUpOwners(void);
void OrchardAvenue_DrawShops(void);
void OrchardAvenue_MeetLee(void);
void OrchardAvenue_AcceptOffer(void);
void OrchardAvenue_OpenShop(void);
void OrchardAvenue_ChangeShop(void);
void OrchardAvenue_SetPrices(void);
void OrchardAvenue_GetShopInfo(void);
void OrchardAvenue_GetTalkedToShop(void);
void OrchardAvenue_NewCrowd(void);
void OrchardAvenue_GetShopperChat(void);
void OrchardAvenue_PushOpenTypes(void);
void OrchardAvenue_Recommend(void);
void OrchardAvenue_EndChat(void);
void OrchardAvenue_GetTrend(void);
void OrchardAvenue_HearArrivals(void);
void OrchardAvenue_GetStatus(void);
void OrchardAvenue_CollectTakings(void);
void OrchardAvenue_GetReward(void);
void OrchardAvenue_TakeReward(void);
void OrchardAvenue_PushLeeMenu(void);
void OrchardAvenue_PushShops(void);
void OrchardAvenue_PushShopTypes(void);
void OrchardAvenue_PushGreetings(void);
void OrchardAvenue_SetGreeting(void);
void OrchardAvenue_EnterName(void);
void OrchardAvenue_BufferName(void);
void OrchardAvenue_BufferTypeName(void);
void OrchardAvenue_StartSelling(void);
void OrchardAvenue_StopSelling(void);
void OrchardAvenue_PushServices(void);
void OrchardAvenue_PickService(void);
void OrchardAvenue_UseService(void);
void OrchardAvenue_OpenBox(void);
void OrchardAvenue_PayForBox(void);
void OrchardAvenue_DrawRaffle(void);
void OrchardAvenue_FinishRaffle(void);
void OrchardAvenue_DebugReset(void);
void OrchardAvenue_DebugOpenAll(void);
void OrchardAvenue_DebugNextDay(void);
void OrchardAvenue_DebugLevelUp(void);

#endif // GUARD_ORCHARD_AVENUE_H
