#ifndef GUARD_ORCHARD_AVENUE_H
#define GUARD_ORCHARD_AVENUE_H

#include "constants/orchard_avenue.h"

u32 OrchardAvenue_GetPlotCount(u32 level);
u32 OrchardAvenue_GetFreePlot(void);
bool32 OrchardAvenue_OpenShopOnPlot(u32 plot, u32 type);
u16 OrchardAvenue_GetOwnerGraphicsId(u32 type, u32 owner);
u32 OrchardAvenue_GetStallMetatile(u32 type, u32 row, u32 column);

// callnative, from data/maps/ChanguAirport_OrchardAvenue/scripts.pory
void OrchardAvenue_GetState(void);
void OrchardAvenue_SetUpOwners(void);
void OrchardAvenue_DrawShops(void);
void OrchardAvenue_MeetLee(void);
void OrchardAvenue_AcceptOffer(void);
void OrchardAvenue_OpenShop(void);
void OrchardAvenue_GetTalkedToShop(void);
void OrchardAvenue_DebugReset(void);
void OrchardAvenue_DebugOpenAll(void);

#endif // GUARD_ORCHARD_AVENUE_H
