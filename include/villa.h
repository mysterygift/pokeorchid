#ifndef GUARD_VILLA_H
#define GUARD_VILLA_H

#include "constants/villa.h"

// src/cottage.c
enum VillaRoom Villa_GetRoom(void);
u32 Villa_CountPlaced(enum VillaRoom room);

bool32 Villa_IsFurnished(enum VillaRoom room);
u32 Villa_CountFurnished(void);
void Villa_HideGuard(void);

// callnative
void Villa_EnterTown(void);
void Villa_OpenDoors(void);
void Villa_CanHaveParty(void);
void Villa_GetRoomState(void);
void Villa_TakeOffSheets(void);
void Villa_GetBestRoom(void);
void Villa_UncoverGuard(void);
void Villa_DebugKeys(void);
void Villa_DebugNextStep(void);

#endif // GUARD_VILLA_H
