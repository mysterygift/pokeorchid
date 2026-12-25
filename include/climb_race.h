#ifndef GUARD_CLIMB_RACE_H
#define GUARD_CLIMB_RACE_H

// Orchid G11: Drake Base Camp's climbing race (src/climb_race.c)
void ClimbRace_Start(void);
void ClimbRace_Cancel(void);
void ClimbRace_Resume(void);
bool8 ClimbRace_IsRunning(void);
u16 ClimbRace_IsOn(void);
u16 ClimbRace_Result(void);
void ClimbRace_OnClimbEnd(void);

#endif // GUARD_CLIMB_RACE_H
