#ifndef GUARD_POWER_PLANT_H
#define GUARD_POWER_PLANT_H

void PowerPlant_Init(void);
void PowerPlant_Paint(void);
void PowerPlant_ReadBoard(void);
void PowerPlant_ListUsers(void);
void PowerPlant_Flip(void);
void PowerPlant_StartTurbine(void);
void PowerPlant_ReadDoor(void);
u32 PowerPlant_GetBladeFrame(bool32 big, u32 frame);

#endif // GUARD_POWER_PLANT_H
