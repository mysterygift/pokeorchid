#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "faraway_forest.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "fieldmap.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "string_util.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/map_event_ids.h"
#include "constants/map_groups.h"
#include "constants/species.h"
#include "constants/vars.h"

// Orchid G18: Mew in the Faraway Forest (dev_scripts/g18_mew). Seven of the forest's Pokemon sit round the big rock with Mew. Mew
// turns into one of them, and that one runs off, so the seven left are all different and one of them is Mew. They scatter to seven
// of nine glades. Press A at the real one: Mew. A wrong pick reshuffles them and sends you back to the way in.
//
// Which glade each is in, and which one Mew copied, are only in this visit's object templates and VAR_TEMP_3, so every visit starts
// at the gathering. VAR_FARAWAY_FOREST_STATE carries a wrong pick across the warp back to the way in. The glades and the gathering
// are ff_map.py's SPOTS and GATHER, whose every placement was proved reachable (ff_map.py check).

#define NUM_GROUP   7
#define NUM_GLADES  9
#define MEW_LOCALID LOCALID_FARAWAY_MEW
#define MEW_FLAG    FLAG_TEMP_8
#define ARRIVE_X    22
#define ARRIVE_Y    38
#define GATHER_X    22      // Mew, in front of the rock

struct ForestMon
{
    u16 species;
    u8 localId;
    u16 flag;
};

static const struct ForestMon sGroup[NUM_GROUP] =
{
    {SPECIES_TROPIUS,          LOCALID_FARAWAY_TROPIUS,    FLAG_TEMP_1},
    {SPECIES_EXEGGUTOR,        LOCALID_FARAWAY_EXEGGUTOR,  FLAG_TEMP_2},
    {SPECIES_TREECKO_DELTA,    LOCALID_FARAWAY_TREECKO,    FLAG_TEMP_3},
    {SPECIES_TOTODILE_DELTA,   LOCALID_FARAWAY_TOTODILE,   FLAG_TEMP_4},
    {SPECIES_CHARMANDER_DELTA, LOCALID_FARAWAY_CHARMANDER, FLAG_TEMP_5},
    {SPECIES_TRAPINCH,         LOCALID_FARAWAY_TRAPINCH,   FLAG_TEMP_6},
    {SPECIES_SWABLU_DELTA,     LOCALID_FARAWAY_SWABLU,     FLAG_TEMP_7},
};

static const s8 sGlades[NUM_GLADES][2] =
{
    {5, 33}, {7, 16}, {13, 6}, {22, 11}, {27, 4}, {39, 23}, {37, 9}, {36, 35}, {12, 36},
};

static bool32 IsHere(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_HOLON_FARAWAY_FOREST)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_HOLON_FARAWAY_FOREST);
}

static void Respawn(u8 localId, u16 flag)
{
    u8 id;
    u8 mapNum = gSaveBlock1Ptr->location.mapNum, mapGroup = gSaveBlock1Ptr->location.mapGroup;

    if (!TryGetObjectEventIdByLocalIdAndMap(localId, mapNum, mapGroup, &id))
        RemoveObjectEvent(&gObjectEvents[id]);
    if (!FlagGet(flag))
        TrySpawnObjectEvent(localId, mapNum, mapGroup);
}

// Mew takes the shape of group member i, which leaves (its flag set: the scripts make it run first when you can see it)
static void Copy(u32 i)
{
    VarSet(VAR_OBJ_GFX_ID_0, OBJ_EVENT_MON + sGroup[i].species);
    VarSet(VAR_TEMP_3, i + 1);
}

// the six left and Mew, each to its own glade; only the templates, so call Respawn for objects already on the map
static void Place(void)
{
    u8 order[NUM_GLADES];
    u32 i, j, copied = VarGet(VAR_TEMP_3) - 1, n = 0;

    for (i = 0; i < NUM_GLADES; i++)
        order[i] = i;
    for (i = NUM_GLADES - 1; i > 0; i--)
    {
        u8 t;
        j = Random() % (i + 1);
        t = order[i]; order[i] = order[j]; order[j] = t;
    }
    for (i = 0; i < NUM_GROUP; i++)
    {
        if (i == copied)
            continue;
        SetObjEventTemplateCoords(sGroup[i].localId, sGlades[order[n]][0], sGlades[order[n]][1]);
        SetObjEventTemplateMovementType(sGroup[i].localId, MOVEMENT_TYPE_LOOK_AROUND);
        n++;
    }
    // the tell: Mew's copy can't keep still, and shuffles a step now and then
    SetObjEventTemplateCoords(MEW_LOCALID, sGlades[order[n]][0], sGlades[order[n]][1]);
    SetObjEventTemplateMovementType(MEW_LOCALID, MOVEMENT_TYPE_WANDER_AROUND);
}

// map script ON_TRANSITION
void FarawayForest_OnTransition(void)
{
    u32 i;

    VarSet(VAR_OBJ_GFX_ID_0, OBJ_EVENT_MON + SPECIES_MEW);
    if (FlagGet(FLAG_CAUGHT_MEW))
    {
        // the seven still sit round the rock; Mew has gone with you
        FlagSet(MEW_FLAG);
        VarSet(VAR_TEMP_1, 1);
        for (i = 0; i < NUM_GROUP; i++)
            SetObjEventTemplateMovementType(sGroup[i].localId, MOVEMENT_TYPE_LOOK_AROUND);
        VarSet(VAR_FARAWAY_FOREST_STATE, 0);
        return;
    }
    if (VarGet(VAR_FARAWAY_FOREST_STATE) == 1)
    {
        // back at the way in after a wrong pick: they have all changed places, and Mew may copy another
        VarSet(VAR_FARAWAY_FOREST_STATE, 0);
        i = Random() % NUM_GROUP;
        Copy(i);
        FlagSet(sGroup[i].flag);
        Place();
        VarSet(VAR_TEMP_1, 1);
    }
}

// special, in the gathering, with the screen white: Mew becomes one of them. VAR_0x8004 = the copied one's local id, VAR_0x8005 = 0
// if it should run off left, 1 right
void FarawayForest_Transform(void)
{
    u32 i = Random() % NUM_GROUP;
    const struct ObjectEventTemplate *t;

    Copy(i);
    Respawn(MEW_LOCALID, MEW_FLAG);
    gSpecialVar_0x8004 = sGroup[i].localId;
    t = GetObjectEventTemplateByLocalIdAndMap(sGroup[i].localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    gSpecialVar_0x8005 = (t != NULL && t->x > GATHER_X);
}

// special, with the screen black: everyone to a glade
void FarawayForest_Scatter(void)
{
    u32 i;

    Place();
    for (i = 0; i < NUM_GROUP; i++)
        Respawn(sGroup[i].localId, sGroup[i].flag);
    Respawn(MEW_LOCALID, MEW_FLAG);
}

// special: gStringVar1 = the name of the Pokemon you spoke to, VAR_0x8004 = its species (for its cry)
void FarawayForest_BufferTalked(void)
{
    u32 i;

    gSpecialVar_0x8004 = SPECIES_MEW;
    for (i = 0; i < NUM_GROUP; i++)
    {
        if (sGroup[i].localId == gSpecialVar_LastTalked)
            gSpecialVar_0x8004 = sGroup[i].species;
    }
    StringCopy(gStringVar1, GetSpeciesName(gSpecialVar_0x8004));
}

// special, with the screen white: the real one turns back into Mew, where it stands
void FarawayForest_RevealMew(void)
{
    u8 id;

    if (!TryGetObjectEventIdByLocalIdAndMap(MEW_LOCALID, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &id))
        SetObjEventTemplateCoords(MEW_LOCALID, gObjectEvents[id].currentCoords.x - MAP_OFFSET, gObjectEvents[id].currentCoords.y - MAP_OFFSET);
    SetObjEventTemplateMovementType(MEW_LOCALID, MOVEMENT_TYPE_FACE_DOWN);
    VarSet(VAR_OBJ_GFX_ID_0, OBJ_EVENT_MON + SPECIES_MEW);
    Respawn(MEW_LOCALID, MEW_FLAG);
}

// special, with the screen black after the battle (Mew already removed): the one Mew copied comes back, where Mew stood
void FarawayForest_AfterBattle(void)
{
    u32 i = VarGet(VAR_TEMP_3);
    const struct ObjectEventTemplate *t;

    if (i == 0 || i > NUM_GROUP)
        return;
    i--;
    t = GetObjectEventTemplateByLocalIdAndMap(MEW_LOCALID, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    if (t != NULL)
        SetObjEventTemplateCoords(sGroup[i].localId, t->x, t->y);
    SetObjEventTemplateMovementType(sGroup[i].localId, MOVEMENT_TYPE_LOOK_AROUND);
    FlagClear(sGroup[i].flag);
    Respawn(sGroup[i].localId, sGroup[i].flag);
    VarSet(VAR_TEMP_3, 0);
}

// special: a wrong pick. Back to the way in, facing north, and they reshuffle (FarawayForest_OnTransition)
void FarawayForest_WarpBack(void)
{
    if (!IsHere())
        return;
    VarSet(VAR_FARAWAY_FOREST_STATE, 1);
    SetWarpDestination(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, WARP_ID_NONE, ARRIVE_X, ARRIVE_Y);
    DoDiveWarp();
    ObjectEventTurn(&gObjectEvents[gPlayerAvatar.objectEventId], DIR_NORTH);
    StoreInitialPlayerAvatarState();
}
