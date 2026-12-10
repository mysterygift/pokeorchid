#ifndef GUARD_ORCHID_FACILITIES_H
#define GUARD_ORCHID_FACILITIES_H

#include "data.h"

#include "constants/orchid_facilities.h"

// Run state (gSaveBlock3Ptr->facilityRun). A run keeps a 32-bit seed and regenerates everything else
// (floor order, encounter tables, Club vibes, Market orders) from it, so no lists are saved.
void OrchidFacility_StartRun(u32 facility, u32 lvlMode);
void OrchidFacility_EndRun(void);
bool32 OrchidFacility_IsRunActive(u32 facility);
u8 *OrchidFacility_GetRunData(void);

// Seeded random: the same (run, key) always gives the same number.
u32 OrchidFacility_Hash(u32 key);
u32 OrchidFacility_RandRange(u32 key, u32 n);
void OrchidFacility_Shuffle(u8 *list, u32 count, u32 key);
u32 OrchidFacility_PermutedIndex(u32 index, u32 poolSize, u32 key);

// Flat levels
u32 OrchidFacility_GetFlatLevel(u32 lvlMode);
void OrchidFacility_SetMonLevel(struct Pokemon *mon, u32 level);
void OrchidFacility_FlattenPlayerParty(void);
void OrchidFacility_ClearFlatParty(void);
bool32 OrchidFacility_IsFlatPartyActive(void);
struct Pokemon *OrchidFacility_UnflattenForSave(struct Pokemon *mon, struct Pokemon *scratch);

// Stamps (facility symbols): STR_VAR_1 = "silver Bloom Stamp" / "gold ...". callnative before frontier_givesymbol.
void OrchidFacility_BufferStamp(void);

// Difficulty
enum OrchidFacilityBand OrchidFacility_GetBand(void);
u64 OrchidFacility_GetAiFlags(void);

// Battle Factory set pool, generated from dev_scripts/battle_facilities/factory_sets.txt
extern const struct TrainerMon gOrchidFactoryMons[];
// Battle Club set pool, generated from club_sets.txt (factory_sets.py --pool club)
extern const struct TrainerMon gOrchidClubMons[];

// Debug menu Frontier Brain battles. gOrchidDebugBrain is FRONTIER_BRAIN_SILVER or _GOLD while one is
// set up (it picks the Brain's team and lets the Spire and Dungeon mechanics run off their maps), else 0.
extern u8 gOrchidDebugBrain;
void OrchidFacility_DebugSetupBrain(void);
void OrchidFacility_DebugEndBrain(void);

void NightSafari_RememberEntrance(void);

#endif // GUARD_ORCHID_FACILITIES_H
