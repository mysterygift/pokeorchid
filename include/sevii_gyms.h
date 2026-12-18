#ifndef GUARD_SEVII_GYMS_H
#define GUARD_SEVII_GYMS_H

bool32 TrySeviiLockedDoor(u32 mapGroup, u32 mapNum);
bool32 SeviiColdCount_Step(void);
bool32 SeviiVault_Step(void);
bool32 SeviiGyms_StopsBoulder(s32 x, s32 y);
void SeviiGyms_BoulderPushed(struct ObjectEvent *boulder);

u32 SeviiStory_Weather(u32 weather);
bool32 SeviiStory_TryCall(void);
bool32 SeviiSteam_IsHere(void);

void SeviiCup_Draw(void);
void SeviiCup_Get(void);

#endif // GUARD_SEVII_GYMS_H
