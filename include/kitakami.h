#ifndef GUARD_KITAKAMI_H
#define GUARD_KITAKAMI_H

#include "constants/kitakami.h"

// Rules
void Kitakami_CutRice(void);
void Kitakami_NewDay(void);
bool32 Kitakami_IsStallOpen(void);
u32 Kitakami_GetBatch(void);
u32 Kitakami_CountLeft(void);
u32 Kitakami_CountCanMake(void);
u32 Kitakami_GetMochi(u32 i);
bool32 Kitakami_MakeMochi(u32 item, u32 count);
bool32 Kitakami_GiveFreeMochi(u32 item);
u32 Kitakami_NextTale(void);
enum Species Kitakami_GetRoamerSpecies(u32 i);
bool32 Kitakami_HasSpecies(enum Species species);
void Kitakami_StartHunt(void);
void Kitakami_TeachRoamer(u32 i, struct Pokemon *mon);

// callnative, from data/maps/PinestampTerraces/scripts.pory and PinestampTown's
void Kitakami_PlaceOnTerraces(void);
void Kitakami_PlaceInTown(void);
void Kitakami_GetStory(void);
void Kitakami_Meet(void);
void Kitakami_CheckMetToday(void);
void Kitakami_CheckFreeMochi(void);
void Kitakami_TakeFreeMochi(void);
void Kitakami_GetTale(void);
void Kitakami_CheckMochi(void);
void Kitakami_PushMochi(void);
void Kitakami_PushAmounts(void);
void Kitakami_SwapRice(void);
void Kitakami_GetTip(void);
void Kitakami_CheckTalk(void);
void Kitakami_Tell(void);
void Kitakami_GetHunt(void);
void Kitakami_CheckAquifer(void);
void Kitakami_StartPecharunt(void);
void Kitakami_CatchPecharunt(void);
void Kitakami_DebugNextStep(void);
void Kitakami_DebugNextBatch(void);
void Kitakami_DebugBringRoamer(void);
void Kitakami_DebugPecharunt(void);

#endif // GUARD_KITAKAMI_H
