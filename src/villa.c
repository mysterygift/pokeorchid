// Villa de Pula, and how Battle Resort grows round it (docs/orchid/battle_resort.md, "How it grows"). The rooms' furniture is
// src/cottage.c's, like the farm cottage's. Everything here is kept in flags.
#include "global.h"
#include "cottage.h"
#include "decoration_inventory.h"
#include "event_data.h"
#include "fieldmap.h"
#include "overworld.h"
#include "string_util.h"
#include "villa.h"
#include "constants/decorations.h"
#include "constants/flags.h"
#include "constants/layouts.h"
#include "constants/map_groups.h"

STATIC_ASSERT(VILLA_FIRST_SLOT + VILLA_ROOM_COUNT <= SECRET_BASES_COUNT, VillaRoomsHaveSlots);

static const struct
{
    const u8 *name;
    u16 sheetsFlag;     // set once they're off
    u8 under[4];        // what they were keeping clean
} sRooms[VILLA_ROOM_COUNT] =
{
    [VILLA_HALL]        = {COMPOUND_STRING("hall"),        FLAG_VILLA_SHEETS_OFF_HALL,        {DECOR_COMFORT_CHAIR, DECOR_COMFORT_CHAIR}},
    [VILLA_LOUNGE]      = {COMPOUND_STRING("lounge"),      FLAG_VILLA_SHEETS_OFF_LOUNGE,      {DECOR_COMFORT_DESK, DECOR_PRETTY_CHAIR, DECOR_PRETTY_CHAIR, DECOR_ROUND_TV}},
    [VILLA_BEDROOM]     = {COMPOUND_STRING("bedroom"),     FLAG_VILLA_SHEETS_OFF_BEDROOM,     {DECOR_CUTE_TV}},
    [VILLA_TROPHY_ROOM] = {COMPOUND_STRING("trophy room"), FLAG_VILLA_SHEETS_OFF_TROPHY_ROOM, {DECOR_HEAVY_CHAIR, DECOR_HEAVY_CHAIR}},
};

// Doors in the town that aren't locked any more, once their flag's set. The map has them all locked
static const struct { u16 flag; u8 x, y; } sDoors[] =
{
    {FLAG_VILLA_KEYS,          13, 11},
    {FLAG_VILLA_HAS_VISITORS,  37, 33},     // the furniture dealer's
};

bool32 Villa_IsFurnished(enum VillaRoom room)
{
    return Villa_CountPlaced(room) >= VILLA_FURNISHED_PIECES;
}

// ---------------------------------------------------------------- the town

// The town changes when the player comes back to it from somewhere else, and not when they step out of a door
static bool32 HasBeenAway(void)
{
    return gLastUsedWarp.mapGroup != MAP_GROUP(MAP_BATTLE_RESORT) || gLastUsedWarp.mapNum == MAP_NUM(MAP_RESORT_BOARDWALK);
}

// ON_TRANSITION
void Villa_EnterTown(void)
{
    u32 room;

    if (FlagGet(FLAG_VILLA_KEYS) && HasBeenAway())
    {
        for (room = 0; room < VILLA_ROOM_COUNT; room++)
        {
            if (Villa_IsFurnished(room))
                FlagSet(FLAG_VILLA_HAS_VISITORS);
        }
    }
    if (FlagGet(FLAG_VILLA_HAS_VISITORS))
        FlagClear(FLAG_HIDE_VILLA_VISITORS);
    else
        FlagSet(FLAG_HIDE_VILLA_VISITORS);
}

// ON_LOAD
void Villa_OpenDoors(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sDoors); i++)
    {
        if (FlagGet(sDoors[i].flag))
            MapGridSetMetatileImpassabilityAt(sDoors[i].x + MAP_OFFSET, sDoors[i].y + MAP_OFFSET, FALSE);
    }
}

// VAR_RESULT = whether any room has anything in it, STR_VAR_1 = the one with the most
void Villa_GetBestRoom(void)
{
    u32 room, best = VILLA_HALL;

    for (room = 0; room < VILLA_ROOM_COUNT; room++)
    {
        if (Villa_CountPlaced(room) > Villa_CountPlaced(best))
            best = room;
    }
    StringCopy(gStringVar1, sRooms[best].name);
    gSpecialVar_Result = (Villa_CountPlaced(best) != 0);
}

// ---------------------------------------------------------------- the rooms

// VAR_RESULT = whether the dust sheets are off, VAR_0x8004 = enum VillaRoom, STR_VAR_2 = its name
void Villa_GetRoomState(void)
{
    u32 room = Villa_GetRoom();

    gSpecialVar_0x8004 = room;
    gSpecialVar_Result = TRUE;
    if (room == VILLA_ROOM_COUNT)
        return;
    gSpecialVar_Result = FlagGet(sRooms[room].sheetsFlag);
    StringCopy(gStringVar2, sRooms[room].name);
}

// While the screen's dark. VAR_0x8005 = how many pieces went into the catalogue, VAR_0x8006 = how many it had no room for
void Villa_TakeOffSheets(void)
{
    u32 i, room = Villa_GetRoom();

    gSpecialVar_0x8005 = gSpecialVar_0x8006 = 0;
    if (room == VILLA_ROOM_COUNT || FlagGet(sRooms[room].sheetsFlag))
        return;
    FlagSet(sRooms[room].sheetsFlag);
    for (i = 0; i < ARRAY_COUNT(sRooms[room].under) && sRooms[room].under[i] != DECOR_NONE; i++)
    {
        if (DecorationAdd(sRooms[room].under[i]))
            gSpecialVar_0x8005++;
        else
            gSpecialVar_0x8006++;
    }
    Cottage_PackEverything(); // nothing's out yet, so this only draws the room again
}

// ---------------------------------------------------------------- debug

// The keys, until Pak's there to be beaten for them. With them already, everything's as it was before
void Villa_DebugKeys(void)
{
    u32 room;

    if (!FlagGet(FLAG_VILLA_KEYS))
    {
        FlagSet(FLAG_VILLA_KEYS);
        return;
    }
    FlagClear(FLAG_VILLA_KEYS);
    FlagClear(FLAG_VILLA_HAS_VISITORS);
    for (room = 0; room < VILLA_ROOM_COUNT; room++)
    {
        FlagClear(sRooms[room].sheetsFlag);
        memset(&gSaveBlock1Ptr->secretBases[VILLA_FIRST_SLOT + room], 0, sizeof(struct SecretBase));
    }
}

// As if a room had been furnished. The town changes the next time the player comes to it
void Villa_DebugNextStep(void)
{
    FlagSet(FLAG_VILLA_KEYS);
    FlagSet(FLAG_VILLA_HAS_VISITORS);
}
