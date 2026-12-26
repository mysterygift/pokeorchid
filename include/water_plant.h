#ifndef GUARD_WATER_PLANT_H
#define GUARD_WATER_PLANT_H

void WaterPlant_OnEnterMap(void);
void WaterPlant_OnLoadMap(void);
bool32 WaterPlant_TryCall(void);
void WaterPlant_DebugSetStage(u32 stage);
void WaterPetition_GetResult(void);
void WaterPetition_GetTown(void);
bool32 WaterPlant_NoWildMonsYet(void);

#endif // GUARD_WATER_PLANT_H
