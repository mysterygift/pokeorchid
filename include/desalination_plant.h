#ifndef GUARD_DESALINATION_PLANT_H
#define GUARD_DESALINATION_PLANT_H

#define POWER_PLANT_STORY_BANG 2 // VAR_POWER_PLANT_STORY from the explosion in Senoko, when every town goes dark

bool32 InkaCity_IsDark(void);
struct TimeBlendSettings;
bool32 BoilerHall_HasOwnLight(void);
void BoilerHall_GetLight(struct TimeBlendSettings *blend);
u32 BoilerHall_GetGlowingPalettes(void);
void DesalinationPlant_LoadPalettes(const struct MapLayout *mapLayout, bool8 skipFaded);

extern u8 gValveHall_CameraThere[];
extern u8 gValveHall_CameraBack[];

#endif // GUARD_DESALINATION_PLANT_H
