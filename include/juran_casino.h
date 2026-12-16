#ifndef GUARD_JURAN_CASINO_H
#define GUARD_JURAN_CASINO_H

#include "constants/juran_casino.h"

// Rules
bool32 JuranCasino_IsTorrentGone(void);
void JuranCasino_MoveTo(u32 step);
void JuranCasino_NewDay(u32 days);
bool32 JuranCasino_IsMachineOff(u32 machine);
u32 JuranCasino_PickMachine(u32 random);
bool32 JuranCasino_DoesMachineWin(u32 machine, u32 spin, u32 wired, u32 seed);

// Scripts
void JuranCasino_GetState(void);
void JuranCasino_SetState(void);
void JuranCasino_SetCityDoors(void);
void JuranCasino_JetTakesOff(void);
void JuranCasino_RigMachines(void);
void JuranCasino_GetMachine(void);

// Every frame, from Task_RunPerStepCallback
void RiggedMachinesPerStepCallback(u8 taskId);
void CasinoCagesPerStepCallback(u8 taskId);

// Debug menu
void JuranCasino_DebugState(void);

#endif // GUARD_JURAN_CASINO_H
