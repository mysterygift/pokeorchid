#ifndef GUARD_ROAMER_H
#define GUARD_ROAMER_H

#include "constants/kitakami.h"

// Orchid: the game's own roamer comes first, then Okidogi, Munkidori and Fezandipiti, who are kept with the rest of Carmine's story (src/kitakami.c)
#define ALL_ROAMER_COUNT        (ROAMER_COUNT + KITAKAMI_ROAMER_COUNT)
#define KITAKAMI_ROAMER(i)      (ROAMER_COUNT + (i))

struct Roamer *GetRoamer(u32 roamerIndex);
void DeactivateAllRoamers(void);
void InitRoamer(void);
void UpdateLocationHistoryForRoamer(void);
void RoamerMoveToOtherLocationSet(u32 roamerIndex);
void RoamerMove(u32 roamerIndex);
bool8 IsRoamerAt(u32 roamerIndex, u8 mapGroup, u8 mapNum);
void CreateRoamerMonInstance(u32 roamerIndex);
bool8 TryStartRoamerEncounter(void);
void UpdateRoamerHPStatus(struct Pokemon *mon);
void SetRoamerInactive(u32 roamerIndex);
void GetRoamerLocation(u32 roamerIndex, u8 *mapGroup, u8 *mapNum);
bool8 TryAddRoamer(enum Species species, u8 level);
void AddRoamerAt(u32 roamerIndex, enum Species species, u8 level);
void SetRoamerActive(u32 roamerIndex);
mapsec_u16_t GetRoamingMapSec(enum Species species);
void SetRoamerLocation(u32 roamerIndex, u8 mapGroup, u8 mapNum);
void MoveAllRoamersToOtherLocationSets(void);
void MoveAllRoamers(void);

extern u8 gEncounteredRoamerIndex;

#endif // GUARD_ROAMER_H
