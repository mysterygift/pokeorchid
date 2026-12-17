#ifndef GUARD_RANCH_HANDS_H
#define GUARD_RANCH_HANDS_H

#include "constants/ranch.h"

// The books
void RanchBooks_Add(u32 heading, s32 amount);
bool32 RanchBooks_Move(s32 amount);
s32 RanchBooks_GetProfit(u32 market);
bool32 RanchBooks_AddUp(void);

// The hands. `hand` is a place in gSaveBlock3Ptr->ranch.hands and `who` is RANCH_PERSON_*
u32 RanchHands_GetMost(void);
u32 RanchHands_Count(void);
u32 RanchHands_Find(u32 who);
bool32 RanchHands_IsWorking(u32 hand, u32 job);
bool32 RanchHands_Do(u32 job, u32 tick);
bool32 RanchHands_CanDrive(void);
u32 RanchHands_GetStars(u32 who, u32 job);
u32 RanchHands_GetProgress(u32 who);
u32 RanchHands_GetWage(u32 wage);
u32 RanchHands_CountAway(void);
u32 RanchHands_Hire(u32 who);
void RanchHands_LetGo(u32 hand);
void RanchHands_SetJob(u32 hand, u32 job);
void RanchHands_SetTick(u32 hand, u32 tick, bool32 on);
void RanchHands_SetWage(u32 hand, u32 wage);
const u8 *RanchHands_GetName(u32 who);
const u8 *RanchHands_GetSaying(u32 who);
const u8 *RanchHands_GetJobName(u32 job);
u32 RanchHands_GetFavourite(u32 who);
u32 RanchHands_GetGraphics(u32 who);
u32 RanchHands_GetTownId(u32 who);

// From Ranch_NewDay, for each day that's gone by
void RanchHands_FeedAndBrush(u32 day);
void RanchHands_EndDay(u32 day, u32 weekday);

// src/ranch_books.c
void Ranch_OpenBooksScreen(void);
void Ranch_OpenHandsScreen(void);
void Ranch_OpenTownScreen(void);

#endif // GUARD_RANCH_HANDS_H
