#include "global.h"
#include "event_data.h"
#include "kitakami.h"
#include "overworld.h"
#include "ow_abilities.h"
#include "pokemon.h"
#include "random.h"
#include "roamer.h"

// Despite having a variable to track it, the roamer is
// hard-coded to only ever be in map group 0
#define ROAMER_MAP_GROUP 0

enum
{
    MAP_GRP, // map group
    MAP_NUM, // map number
};

// Orchid: Tosa's routes, where Okidogi, Munkidori and Fezandipiti roam, are all in this one
#define TOSA_MAP_GROUP MAP_GROUP(MAP_ROUTE302)

#define ROAMER(index) (GetRoamer(index))
EWRAM_DATA static u8 sLocationHistory[ALL_ROAMER_COUNT][3][2] = {0};
EWRAM_DATA static u8 sRoamerLocation[ALL_ROAMER_COUNT][2] = {0};
EWRAM_DATA u8 gEncounteredRoamerIndex = 0;

#define ___ MAP_NUM(MAP_UNDEFINED) // For empty spots in the location table

// Note: There are two potential softlocks that can occur with this table if its maps are
//       changed in particular ways. They can be avoided by ensuring the following:
//       - There must be at least 2 location sets that start with a different map,
//         i.e. every location set cannot start with the same map. This is because of
//         the while loop in RoamerMoveToOtherLocationSet.
//       - Each location set must have at least 3 unique maps. This is because of
//         the while loop in RoamerMove. In this loop the first map in the set is
//         ignored, and an additional map is ignored if the roamer was there recently.
//       - Additionally, while not a softlock, it's worth noting that if for any
//         map in the location table there is not a location set that starts with
//         that map then the roamer will be significantly less likely to move away
//         from that map when it lands there.
static const u8 sRoamerLocations[][6] =
{
    { MAP_NUM(MAP_ROUTE110), MAP_NUM(MAP_ROUTE111), MAP_NUM(MAP_ROUTE117), MAP_NUM(MAP_ROUTE118), MAP_NUM(MAP_ROUTE134), ___ },
    { MAP_NUM(MAP_ROUTE111), MAP_NUM(MAP_ROUTE110), MAP_NUM(MAP_ROUTE117), MAP_NUM(MAP_ROUTE118), ___, ___ },
    { MAP_NUM(MAP_ROUTE117), MAP_NUM(MAP_ROUTE111), MAP_NUM(MAP_ROUTE110), MAP_NUM(MAP_ROUTE118), ___, ___ },
    { MAP_NUM(MAP_ROUTE118), MAP_NUM(MAP_ROUTE117), MAP_NUM(MAP_ROUTE110), MAP_NUM(MAP_ROUTE111), MAP_NUM(MAP_ROUTE119), MAP_NUM(MAP_ROUTE123) },
    { MAP_NUM(MAP_ROUTE119), MAP_NUM(MAP_ROUTE118), MAP_NUM(MAP_ROUTE120), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE120), MAP_NUM(MAP_ROUTE119), MAP_NUM(MAP_ROUTE121), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE121), MAP_NUM(MAP_ROUTE120), MAP_NUM(MAP_ROUTE122), MAP_NUM(MAP_ROUTE123), ___, ___ },
    { MAP_NUM(MAP_ROUTE122), MAP_NUM(MAP_ROUTE121), MAP_NUM(MAP_ROUTE123), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE123), MAP_NUM(MAP_ROUTE122), MAP_NUM(MAP_ROUTE118), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE124), MAP_NUM(MAP_ROUTE121), MAP_NUM(MAP_ROUTE125), MAP_NUM(MAP_ROUTE126), ___, ___ },
    { MAP_NUM(MAP_ROUTE125), MAP_NUM(MAP_ROUTE124), MAP_NUM(MAP_ROUTE127), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE126), MAP_NUM(MAP_ROUTE124), MAP_NUM(MAP_ROUTE127), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE127), MAP_NUM(MAP_ROUTE125), MAP_NUM(MAP_ROUTE126), MAP_NUM(MAP_ROUTE128), ___, ___ },
    { MAP_NUM(MAP_ROUTE128), MAP_NUM(MAP_ROUTE127), MAP_NUM(MAP_ROUTE129), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE129), MAP_NUM(MAP_ROUTE128), MAP_NUM(MAP_ROUTE130), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE130), MAP_NUM(MAP_ROUTE129), MAP_NUM(MAP_ROUTE131), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE131), MAP_NUM(MAP_ROUTE130), MAP_NUM(MAP_ROUTE132), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE132), MAP_NUM(MAP_ROUTE131), MAP_NUM(MAP_ROUTE133), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE133), MAP_NUM(MAP_ROUTE132), MAP_NUM(MAP_ROUTE134), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE134), MAP_NUM(MAP_ROUTE133), MAP_NUM(MAP_ROUTE110), ___, ___, ___ },
    { ___, ___, ___, ___, ___, ___ },
};

// Orchid: Tosa, along the real roads (docs/orchid/kitakami_mochi.md). Every map has wild Pokémon in grass, and the two rules above hold
static const u8 sTosaLocations[][6] =
{
    { MAP_NUM(MAP_ROUTE302), MAP_NUM(MAP_ROUTE303), MAP_NUM(MAP_ROUTE307), MAP_NUM(MAP_NORTH_TOSA_RESERVE), ___, ___ },
    { MAP_NUM(MAP_ROUTE303), MAP_NUM(MAP_ROUTE302), MAP_NUM(MAP_ROUTE304), MAP_NUM(MAP_ROUTE307), ___, ___ },
    { MAP_NUM(MAP_ROUTE304), MAP_NUM(MAP_ROUTE303), MAP_NUM(MAP_ROUTE305), MAP_NUM(MAP_GALANGAL_FOREST), ___, ___ },
    { MAP_NUM(MAP_ROUTE305), MAP_NUM(MAP_ROUTE304), MAP_NUM(MAP_GALANGAL_FOREST), MAP_NUM(MAP_EAST_TOSA_RESERVE), ___, ___ },
    { MAP_NUM(MAP_ROUTE307), MAP_NUM(MAP_ROUTE302), MAP_NUM(MAP_ROUTE303), MAP_NUM(MAP_ROUTE308), ___, ___ },
    { MAP_NUM(MAP_ROUTE308), MAP_NUM(MAP_ROUTE307), MAP_NUM(MAP_ROUTE309), MAP_NUM(MAP_ROUTE310), ___, ___ },
    { MAP_NUM(MAP_ROUTE309), MAP_NUM(MAP_ROUTE308), MAP_NUM(MAP_EAST_TOSA_RESERVE), MAP_NUM(MAP_EAST_TOSA_RESERVE2), ___, ___ },
    { MAP_NUM(MAP_ROUTE310), MAP_NUM(MAP_ROUTE309), MAP_NUM(MAP_EAST_TOSA_RESERVE2), MAP_NUM(MAP_EAST_TOSA_RESERVE3), ___, ___ },
    { MAP_NUM(MAP_GALANGAL_FOREST), MAP_NUM(MAP_ROUTE303), MAP_NUM(MAP_ROUTE304), MAP_NUM(MAP_ROUTE305), ___, ___ },
    { MAP_NUM(MAP_MOONGROVE_MARSH), MAP_NUM(MAP_SOUTH_TOSA_RESERVE3), MAP_NUM(MAP_SOUTH_TOSA_RESERVE4), ___, ___, ___ },
    { MAP_NUM(MAP_NORTH_TOSA_RESERVE), MAP_NUM(MAP_ROUTE302), MAP_NUM(MAP_SOUTH_TOSA_RESERVE2), MAP_NUM(MAP_SOUTH_TOSA_RESERVE3), ___, ___ },
    { MAP_NUM(MAP_SOUTH_TOSA_RESERVE2), MAP_NUM(MAP_NORTH_TOSA_RESERVE), MAP_NUM(MAP_SOUTH_TOSA_RESERVE3), ___, ___, ___ },
    { MAP_NUM(MAP_SOUTH_TOSA_RESERVE3), MAP_NUM(MAP_NORTH_TOSA_RESERVE), MAP_NUM(MAP_SOUTH_TOSA_RESERVE2), MAP_NUM(MAP_SOUTH_TOSA_RESERVE4), ___, ___ },
    { MAP_NUM(MAP_SOUTH_TOSA_RESERVE4), MAP_NUM(MAP_NORTH_TOSA_RESERVE), MAP_NUM(MAP_SOUTH_TOSA_RESERVE3), MAP_NUM(MAP_MOONGROVE_MARSH), ___, ___ },
    { MAP_NUM(MAP_EAST_TOSA_RESERVE), MAP_NUM(MAP_ROUTE305), MAP_NUM(MAP_ROUTE309), MAP_NUM(MAP_EAST_TOSA_RESERVE2), ___, ___ },
    { MAP_NUM(MAP_EAST_TOSA_RESERVE2), MAP_NUM(MAP_ROUTE309), MAP_NUM(MAP_ROUTE310), MAP_NUM(MAP_EAST_TOSA_RESERVE), MAP_NUM(MAP_EAST_TOSA_RESERVE3), ___ },
    { MAP_NUM(MAP_EAST_TOSA_RESERVE3), MAP_NUM(MAP_ROUTE310), MAP_NUM(MAP_EAST_TOSA_RESERVE2), ___, ___, ___ },
};

#undef ___
#define NUM_LOCATION_SETS (ARRAY_COUNT(sRoamerLocations) - 1)
#define NUM_LOCATIONS_PER_SET (ARRAY_COUNT(sRoamerLocations[0]))

STATIC_ASSERT(ARRAY_COUNT(sTosaLocations[0]) == NUM_LOCATIONS_PER_SET, TosaLocationsAreTheSameWidth);

struct Roamer *GetRoamer(u32 roamerIndex)
{
    if (roamerIndex < ROAMER_COUNT)
        return &gSaveBlock1Ptr->roamer[roamerIndex];
    return &gSaveBlock3Ptr->kitakami.roamers[roamerIndex - ROAMER_COUNT];
}

// Where it roams: the sets, how many there are and the one map group they're all in
static const u8 (*GetLocationSets(u32 roamerIndex))[NUM_LOCATIONS_PER_SET]
{
    return roamerIndex < ROAMER_COUNT ? sRoamerLocations : sTosaLocations;
}

static u32 GetNumLocationSets(u32 roamerIndex)
{
    return roamerIndex < ROAMER_COUNT ? NUM_LOCATION_SETS : ARRAY_COUNT(sTosaLocations);
}

static u32 GetRoamerMapGroup(u32 roamerIndex)
{
    return roamerIndex < ROAMER_COUNT ? ROAMER_MAP_GROUP : TOSA_MAP_GROUP;
}

void DeactivateAllRoamers(void)
{
    u32 i;

    for (i = 0; i < ALL_ROAMER_COUNT; i++)
        SetRoamerInactive(i);
}

static void ClearRoamerLocationHistory(u32 roamerIndex)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sLocationHistory[roamerIndex]); i++)
    {
        sLocationHistory[roamerIndex][i][MAP_GRP] = 0;
        sLocationHistory[roamerIndex][i][MAP_NUM] = 0;
    }
}

void MoveAllRoamersToOtherLocationSets(void)
{
    u32 i;

    for (i = 0; i < ALL_ROAMER_COUNT; i++)
        RoamerMoveToOtherLocationSet(i);
}

void MoveAllRoamers(void)
{
    u32 i;

    for (i = 0; i < ALL_ROAMER_COUNT; i++)
        RoamerMove(i);
}

static void CreateInitialRoamerMon(u8 index, enum Species species, u8 level)
{
    ClearRoamerLocationHistory(index);
    u32 personality = GetMonPersonality(species,
        GetSynchronizedGender(ROAMER_ORIGIN, species),
        GetSynchronizedNature(ROAMER_ORIGIN, species),
        RANDOM_UNOWN_LETTER);
    CreateMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][0], species, level, personality, OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&gParties[B_TRAINER_OPPONENT_A][0]);
    ROAMER(index)->ivs = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_IVS);
    ROAMER(index)->personality = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_PERSONALITY);
    ROAMER(index)->species = species;
    ROAMER(index)->level = level;
    ROAMER(index)->statusA = 0;
    ROAMER(index)->statusB = 0;
    ROAMER(index)->hp = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_MAX_HP);
    ROAMER(index)->cool = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_COOL);
    ROAMER(index)->beauty = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_BEAUTY);
    ROAMER(index)->cute = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_CUTE);
    ROAMER(index)->smart = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SMART);
    ROAMER(index)->tough = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_TOUGH);
    ROAMER(index)->shiny = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_IS_SHINY);
    ROAMER(index)->active = TRUE;
    sRoamerLocation[index][MAP_GRP] = GetRoamerMapGroup(index);
    sRoamerLocation[index][MAP_NUM] = GetLocationSets(index)[Random() % GetNumLocationSets(index)][0];
}

static u8 GetFirstInactiveRoamerIndex(void)
{
    u32 i;

    for (i = 0; i < ROAMER_COUNT; i++)
    {
        if (!ROAMER(i)->active)
            return i;
    }
    return ROAMER_COUNT;
}

bool8 TryAddRoamer(enum Species species, u8 level)
{
    u8 index = GetFirstInactiveRoamerIndex();

    if (index < ROAMER_COUNT)
    {
        // Create the roamer and stop searching
        CreateInitialRoamerMon(index, species, level);
        return TRUE;
    }

    // Maximum active roamers found: do nothing and let the calling function know
    return FALSE;
}

// Orchid: into a place of its own, whoever was there
void AddRoamerAt(u32 roamerIndex, enum Species species, u8 level)
{
    CreateInitialRoamerMon(roamerIndex, species, level);
}

// Orchid: somewhere new, with all its HP back
void SetRoamerActive(u32 roamerIndex)
{
    ROAMER(roamerIndex)->active = TRUE;
    ROAMER(roamerIndex)->hp = 0;
    ROAMER(roamerIndex)->statusA = 0;
    ROAMER(roamerIndex)->statusB = 0;
    RoamerMoveToOtherLocationSet(roamerIndex);
}

// gSpecialVar_0x8004 here corresponds to the options in the multichoice MULTI_TV_LATI (0 for 'Red', 1 for 'Blue')
void InitRoamer(void)
{
    if (gSpecialVar_0x8004 == 0) // Red
        TryAddRoamer(SPECIES_LATIAS, 40);
    else
        TryAddRoamer(SPECIES_LATIOS, 40);
}

void UpdateLocationHistoryForRoamer(void)
{
    u32 i;

    for (i = 0; i < ALL_ROAMER_COUNT; i++)
    {
        sLocationHistory[i][2][MAP_GRP] = sLocationHistory[i][1][MAP_GRP];
        sLocationHistory[i][2][MAP_NUM] = sLocationHistory[i][1][MAP_NUM];

        sLocationHistory[i][1][MAP_GRP] = sLocationHistory[i][0][MAP_GRP];
        sLocationHistory[i][1][MAP_NUM] = sLocationHistory[i][0][MAP_NUM];

        sLocationHistory[i][0][MAP_GRP] = gSaveBlock1Ptr->location.mapGroup;
        sLocationHistory[i][0][MAP_NUM] = gSaveBlock1Ptr->location.mapNum;
    }
}

void RoamerMoveToOtherLocationSet(u32 roamerIndex)
{
    u8 mapNum = 0;

    if (!ROAMER(roamerIndex)->active)
        return;

    sRoamerLocation[roamerIndex][MAP_GRP] = GetRoamerMapGroup(roamerIndex);

    // Choose a location set that starts with a map
    // different from the roamer's current map
    do
    {
        mapNum = GetLocationSets(roamerIndex)[Random() % GetNumLocationSets(roamerIndex)][0];
        if (sRoamerLocation[roamerIndex][MAP_NUM] != mapNum)
        {
            sRoamerLocation[roamerIndex][MAP_NUM] = mapNum;
            return;
        }
    } while (sRoamerLocation[roamerIndex][MAP_NUM] == mapNum);
    sRoamerLocation[roamerIndex][MAP_NUM] = mapNum;
}

void RoamerMove(u32 roamerIndex)
{
    u8 locSet = 0;

    if ((Random() % 16) == 0)
    {
        RoamerMoveToOtherLocationSet(roamerIndex);
    }
    else
    {
        if (!ROAMER(roamerIndex)->active)
            return;

        while (locSet < GetNumLocationSets(roamerIndex))
        {
            // Find the location set that starts with the roamer's current map
            if (sRoamerLocation[roamerIndex][MAP_NUM] == GetLocationSets(roamerIndex)[locSet][0])
            {
                u8 mapNum;
                // Choose a new map (excluding the first) within this set
                // Also exclude a map if the roamer was there 2 moves ago
                do
                {
                    mapNum = GetLocationSets(roamerIndex)[locSet][(Random() % (NUM_LOCATIONS_PER_SET - 1)) + 1];
                } while ((sLocationHistory[roamerIndex][2][MAP_GRP] == GetRoamerMapGroup(roamerIndex)
                        && sLocationHistory[roamerIndex][2][MAP_NUM] == mapNum)
                        || mapNum == MAP_NUM(MAP_UNDEFINED));
                sRoamerLocation[roamerIndex][MAP_NUM] = mapNum;
                return;
            }
            locSet++;
        }
    }
}

bool8 IsRoamerAt(u32 roamerIndex, u8 mapGroup, u8 mapNum)
{
    if (ROAMER(roamerIndex)->active && mapGroup == sRoamerLocation[roamerIndex][MAP_GRP] && mapNum == sRoamerLocation[roamerIndex][MAP_NUM])
        return TRUE;
    else
        return FALSE;
}

void CreateRoamerMonInstance(u32 roamerIndex)
{
    u32 status = ROAMER(roamerIndex)->statusA + (ROAMER(roamerIndex)->statusB << 8);
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    ZeroEnemyPartyMons();
    CreateMonWithIVsPersonality(mon, ROAMER(roamerIndex)->species, ROAMER(roamerIndex)->level, ROAMER(roamerIndex)->ivs, ROAMER(roamerIndex)->personality);
    SetMonData(mon, MON_DATA_STATUS, &status);
    if (ROAMER(roamerIndex)->hp != 0) // Orchid: 0 is one that was knocked out and has come back, so it has the lot
        SetMonData(mon, MON_DATA_HP, &ROAMER(roamerIndex)->hp);
    SetMonData(mon, MON_DATA_COOL, &ROAMER(roamerIndex)->cool);
    SetMonData(mon, MON_DATA_BEAUTY, &ROAMER(roamerIndex)->beauty);
    SetMonData(mon, MON_DATA_CUTE, &ROAMER(roamerIndex)->cute);
    SetMonData(mon, MON_DATA_SMART, &ROAMER(roamerIndex)->smart);
    SetMonData(mon, MON_DATA_TOUGH, &ROAMER(roamerIndex)->tough);
    SetMonData(mon, MON_DATA_IS_SHINY, &ROAMER(roamerIndex)->shiny);
    if (roamerIndex >= ROAMER_COUNT)
        Kitakami_TeachRoamer(roamerIndex - ROAMER_COUNT, mon);
}

bool8 TryStartRoamerEncounter(void)
{
    u32 i;

    for (i = 0; i < ALL_ROAMER_COUNT; i++)
    {
        if (IsRoamerAt(i, gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum) == TRUE && (Random() % (i < ROAMER_COUNT ? 4 : 2)) == 0) // Orchid: the three from Kitakami are easier to meet
        {
            CreateRoamerMonInstance(i);
            gEncounteredRoamerIndex = i;
            return TRUE;
        }
    }
    return FALSE;
}

void UpdateRoamerHPStatus(struct Pokemon *mon)
{
    u32 status = GetMonData(mon, MON_DATA_STATUS);

    ROAMER(gEncounteredRoamerIndex)->hp = GetMonData(mon, MON_DATA_HP);
    ROAMER(gEncounteredRoamerIndex)->statusA = status;
    ROAMER(gEncounteredRoamerIndex)->statusB = status >> 8;

    RoamerMoveToOtherLocationSet(gEncounteredRoamerIndex);
}

void SetRoamerInactive(u32 roamerIndex)
{
    ROAMER(roamerIndex)->active = FALSE;
}

void GetRoamerLocation(u32 roamerIndex, u8 *mapGroup, u8 *mapNum)
{
    *mapGroup = sRoamerLocation[roamerIndex][MAP_GRP];
    *mapNum = sRoamerLocation[roamerIndex][MAP_NUM];
}

// Orchid: for the Pokédex. MAPSEC_NONE if there isn't one on the run
mapsec_u16_t GetRoamingMapSec(enum Species species)
{
    u32 i;

    for (i = 0; i < ALL_ROAMER_COUNT; i++)
    {
        if (ROAMER(i)->active && ROAMER(i)->species == species)
            return Overworld_GetMapHeaderByGroupAndId(sRoamerLocation[i][MAP_GRP], sRoamerLocation[i][MAP_NUM])->regionMapSectionId;
    }
    return MAPSEC_NONE;
}

// Orchid: for the debug menu. It moves on as soon as the player does
void SetRoamerLocation(u32 roamerIndex, u8 mapGroup, u8 mapNum)
{
    sRoamerLocation[roamerIndex][MAP_GRP] = mapGroup;
    sRoamerLocation[roamerIndex][MAP_NUM] = mapNum;
}
