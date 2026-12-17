#ifndef GUARD_RANCH_SHOWS_H
#define GUARD_RANCH_SHOWS_H

#include "constants/ranch.h"

struct RanchShow
{
    u16 species[RANCH_SHOW_ENTRIES]; // as they're lined up. The player's is RANCH_SHOW_PLAYER
    u8 rivals[RANCH_SHOW_ENTRIES];   // where the others are from
    u8 marks[RANCH_SHOW_ENTRIES];
    u8 places[RANCH_SHOW_ENTRIES];   // who came first, second, third and last
};

u32 RanchShow_GetDaysLeft(void);
bool32 RanchShow_IsOn(void);
u32 RanchShow_Check(u32 animal);
u32 RanchShow_GetMarks(u32 animal);
void RanchShow_Judge(u32 animal, struct RanchShow *show);
u32 RanchShow_Enter(u32 animal);
u32 RanchShow_GetOrdersPercent(void);
void RanchShow_NewDay(void);

// callnative, from data/scripts/ranch_shows.pory
void RanchShow_GetHere(void);
void RanchShow_GetNextHere(void);
void RanchShow_LineUpHere(void);
void RanchShow_EnterHere(void);
void RanchShow_GoHomeHere(void);
void RanchShow_GaveShield(void);
void RanchShow_DebugNext(void);

#endif // GUARD_RANCH_SHOWS_H
