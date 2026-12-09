#ifndef GUARD_CONSTANTS_ORCHID_FACILITIES_H
#define GUARD_CONSTANTS_ORCHID_FACILITIES_H

#include "constants/battle_frontier.h"
#include "constants/flags.h"

// Orchid battle facilities (dev_scripts/battle_facilities/PLAN.md). Each one takes over a vanilla
// Battle Frontier slot, so streak records, symbols, BP, the Frontier Pass and the Ranking Hall carry over
// without new save data.
#define ORCHID_FACILITY_SPIRE      FRONTIER_FACILITY_TOWER
#define ORCHID_FACILITY_SPARE      FRONTIER_FACILITY_DOME     // unassigned
#define ORCHID_FACILITY_MARKET     FRONTIER_FACILITY_PALACE
#define ORCHID_FACILITY_CLUB       FRONTIER_FACILITY_ARENA
#define ORCHID_FACILITY_FACTORY    FRONTIER_FACILITY_FACTORY
#define ORCHID_FACILITY_GARDEN     FRONTIER_FACILITY_PIKE
#define ORCHID_FACILITY_DUNGEON    FRONTIER_FACILITY_PYRAMID
#define ORCHID_FACILITY_NONE       0xFF

// Symbols: first Brain win = silver, a later win = gold (vanilla flags, Orchid names)
#define FLAG_SYS_SPIRE_SILVER      FLAG_SYS_TOWER_SILVER
#define FLAG_SYS_SPIRE_GOLD        FLAG_SYS_TOWER_GOLD
#define FLAG_SYS_MARKET_SILVER     FLAG_SYS_PALACE_SILVER
#define FLAG_SYS_MARKET_GOLD       FLAG_SYS_PALACE_GOLD
#define FLAG_SYS_CLUB_SILVER       FLAG_SYS_ARENA_SILVER
#define FLAG_SYS_CLUB_GOLD         FLAG_SYS_ARENA_GOLD
// FLAG_SYS_FACTORY_SILVER / FLAG_SYS_FACTORY_GOLD keep their names
#define FLAG_SYS_GARDEN_SILVER     FLAG_SYS_PIKE_SILVER
#define FLAG_SYS_GARDEN_GOLD       FLAG_SYS_PIKE_GOLD
#define FLAG_SYS_DUNGEON_SILVER    FLAG_SYS_PYRAMID_SILVER
#define FLAG_SYS_DUNGEON_GOLD      FLAG_SYS_PYRAMID_GOLD

// Flat levels: FRONTIER_LVL_50 = everyone at 50, FRONTIER_LVL_OPEN = everyone at 100 (both sides,
// your own Pokémon scaled up or down for the challenge only).
#define ORCHID_FLAT_LEVEL_50       FRONTIER_MAX_LEVEL_50
#define ORCHID_FLAT_LEVEL_100      MAX_LEVEL

// Difficulty bands shared by every facility: AI flags (and later the trainer pools) climb with the band.
enum OrchidFacilityBand
{
    ORCHID_BAND_ROOKIE,
    ORCHID_BAND_ACE,
    ORCHID_BAND_VETERAN,
    ORCHID_BAND_ELITE,
    ORCHID_BAND_BRAIN,
    ORCHID_BAND_COUNT,
};

#endif // GUARD_CONSTANTS_ORCHID_FACILITIES_H
