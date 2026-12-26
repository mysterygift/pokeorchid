#ifndef GUARD_TOWN_MAP_PREVIEW_H
#define GUARD_TOWN_MAP_PREVIEW_H

// Orchid: the Town Map remembers every map section the player has been in, and shows a visited place's
// picture and description once the cursor rests on it (as in FRLG, but on hover, for every place).

struct RegionMap;

void TownMap_RecordCurrentVisit(void);
bool32 TownMap_HasVisitBit(u32 mapsec);

void TownMapPanel_Reset(void);
void TownMapPanel_Update(u32 input, const struct RegionMap *regionMap);
void TownMapPanel_Close(void);

#endif // GUARD_TOWN_MAP_PREVIEW_H
