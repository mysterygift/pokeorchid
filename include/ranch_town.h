#ifndef GUARD_RANCH_TOWN_H
#define GUARD_RANCH_TOWN_H

#include "constants/ranch.h"

// How Pinestamp's doing. `percent` is how much of a sale counts
void RanchTown_Begin(void);
void RanchTown_AddPoints(u32 points);
void RanchTown_AddSale(u32 yen, u32 percent);
void RanchTown_FilledOrder(void);
u32 RanchTown_GetLevel(void);
u32 RanchTown_GetProgress(void);
bool32 RanchTown_IsLevelNews(void);
void RanchTown_HeardLevel(void);
const u8 *RanchTown_GetLevelName(u32 level);
const u8 *RanchTown_GetLevelLine(u32 level);

// What that changes
u32 RanchTown_GetFullPriceCount(void);
u32 RanchTown_GetShoppers(void);
u32 RanchTown_GetOrders(u32 days);
u32 RanchTown_GetOrderSize(u32 most);
u32 RanchTown_GetClosingTime(void);

// The projects
u32 RanchTown_GetProjectPrice(u32 project);
const u8 *RanchTown_GetProjectName(u32 project);
u32 RanchTown_PayForProject(u32 project);
u32 RanchTown_TakeCrops(u32 *good);

// Contracts. `place` is one of RANCH_CONTRACT_COUNT
bool32 RanchTown_GetOffer(u32 place, struct RanchContract *offer);
bool32 RanchTown_Sign(u32 place);
u32 RanchTown_GetContractPays(const struct RanchContract *contract);
const u8 *RanchTown_GetContractBuyer(const struct RanchContract *contract);
u32 RanchTown_GetPromised(u32 good);
void RanchTown_DeliverContracts(void);

// Changu Airport's cargo hall
u32 RanchTown_GetCargoRoom(void);
void RanchTown_LoadCargo(u32 count);
void RanchTown_EndMarket(void);
void RanchTown_NewDay(void);

// The map
void RanchTown_DrawEdge(void);

// callnative, from data/maps/PinestampTown, PinestampRanch, ChanguAirport_Cargo, Route307 and Route308
void RanchTown_DrawTown(void);
void RanchTown_PlacePeople(void);
void RanchTown_CheckClosing(void);
void RanchTown_GetState(void);
void RanchTown_GetProjectHere(void);
void RanchTown_PayHere(void);
void RanchTown_GetOfferHere(void);
void RanchTown_SignHere(void);
void RanchTown_TellLevelHere(void);
void RanchTown_GetCargoHere(void);
void RanchTown_TakeCropsHere(void);
void RanchTown_DebugLevelUp(void);
void RanchTown_DebugProjects(void);

#endif // GUARD_RANCH_TOWN_H
