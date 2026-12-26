#ifndef GUARD_HOLON_PLACES_H
#define GUARD_HOLON_PLACES_H

// Orchid G15: Holon's places (src/holon_places.c)
void HolonForest_SetWeather(void);
void HolonForest_LayWeather(void);
void HolonForest_ChangeWeather(void);
void HolonLake_Lay(void);
void HolonLake_Tune(void);
void HolonLake_OpenWestDome(void);
void HolonLake_OpenEastDome(void);
void HolonCrystal_Lay(void);
void HolonCrystal_Turn(void);
void HolonHollow_Lay(void);
void HolonHollow_Flip(void);
void Ashfall_Arrive(void);
void Ashfall_LayStones(void);
bool32 Ashfall_BoulderCanSink(s32 x, s32 y);
void Ashfall_BoulderPushed(struct ObjectEvent *boulder);

#endif // GUARD_HOLON_PLACES_H
