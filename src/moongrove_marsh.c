#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "moongrove_marsh.h"
#include "overworld.h"
#include "rtc.h"
#include "constants/event_object_movement.h"
#include "constants/flags.h"
#include "constants/map_event_ids.h"
#include "constants/map_groups.h"
#include "constants/metatile_behaviors.h"
#include "constants/metatile_labels.h"

// Orchid: Moongrove Marsh, the mangrove labyrinth (dev_scripts/moongrove_marsh). It's crossed in the rowboat of Tork's Gym (IsRowboatMap)
// and has tides. The map's drawn at low tide, with its mudflats dry. At high tide they're flooded as the map's loaded: a flat becomes
// water, and a race becomes a strong current. The tide's read once, on the way in, and holds until the player leaves, so it can't strand
// anybody. marsh_maze.py proves that there's always a way home, at both tides.

struct MarshRace
{
    u8 x, y;
    u16 metatile;
};

struct MarshBerth
{
    u16 grove;  // coming out of this map...
    u8 x, y;    // ...the boat's waiting here
};

#include "data/moongrove_marsh.h"

#define TIDE_HOURS 6

// High water from 9 to 3 and low water from 3 to 9, twice a day, as in Shoal Cave (UpdateShoalTideFlag)
static bool32 IsLowTide(void)
{
    RtcCalcLocalTime();
    return (gLocalTime.hours + 24 - 3) / TIDE_HOURS % 2 == 0;
}

// special, on the way in
void MoongroveMarsh_ReadTide(void)
{
    u32 i;
    u16 from = (gLastUsedWarp.mapGroup << 8) | gLastUsedWarp.mapNum;

    if (IsLowTide())
        FlagSet(FLAG_TEMP_MARSH_LOW_TIDE);
    else
        FlagClear(FLAG_TEMP_MARSH_LOW_TIDE);

    for (i = 0; i < ARRAY_COUNT(sMarshBerths); i++)
    {
        if (sMarshBerths[i].grove == from)
            SetObjEventTemplateCoords(LOCALID_MOONGROVE_MARSH_BOAT, sMarshBerths[i].x, sMarshBerths[i].y);
    }
}

// special, as the map's loaded
void MoongroveMarsh_Flood(void)
{
    s32 x, y;
    u32 i;

    if (FlagGet(FLAG_TEMP_MARSH_LOW_TIDE))
        return;

    for (y = 0; y < gMapHeader.mapLayout->height; y++)
    {
        for (x = 0; x < gMapHeader.mapLayout->width; x++)
        {
            if (MapGridGetMetatileBehaviorAt(x + MAP_OFFSET, y + MAP_OFFSET) == MB_MARSH_MUD)
                MapGridSetMetatileEntryAt(x + MAP_OFFSET, y + MAP_OFFSET, METATILE_MoongroveMarsh_Shoal | (1 << MAPGRID_ELEVATION_SHIFT));
        }
    }
    for (i = 0; i < ARRAY_COUNT(sMarshRaces); i++)
        MapGridSetMetatileEntryAt(sMarshRaces[i].x + MAP_OFFSET, sMarshRaces[i].y + MAP_OFFSET, sMarshRaces[i].metatile | (1 << MAPGRID_ELEVATION_SHIFT));
}
