// Villa de Pula, and how Battle Resort grows round it (docs/orchid/battle_resort.md, "How it grows"). The rooms' furniture is
// src/cottage.c's, like the farm cottage's. Everything here is kept in flags.
#include "global.h"
#include "battle_setup.h"
#include "cottage.h"
#include "decoration_inventory.h"
#include "event_data.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "overworld.h"
#include "string_util.h"
#include "villa.h"
#include "constants/decorations.h"
#include "constants/flags.h"
#include "constants/layouts.h"
#include "constants/map_groups.h"
#include "constants/opponents.h"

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
    {TRAINER_FLAGS_START + TRAINER_PAK_GUARD_STEPS, 13, 11}, // the guard there has it opened
    {FLAG_VILLA_HAS_VISITORS,  37, 33},     // the furniture dealer's
    {FLAG_RESORT_HAS_SYNDICATE, 55, 24},    // the old palace
    {FLAG_RESORT_HAS_CONTESTS, 54, 9},      // the contest hall
};

// The yachts that come with the contests, by their top left blocks. They're the one at the jetty again
static const struct { u8 x, y; } sYachts[] = {{20, 47}, {27, 50}, {11, 49}, {29, 45}};
static const u16 sYachtBlocks[2][3] = {{0x170, 0x344, 0x345}, {0x346, 0x347, 0x348}};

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

u32 Villa_CountFurnished(void)
{
    u32 room, count = 0;

    for (room = 0; room < VILLA_ROOM_COUNT; room++)
        count += Villa_IsFurnished(room);
    return count;
}

static void HideUnless(u32 flag, bool32 shown)
{
    if (shown)
        FlagClear(flag);
    else
        FlagSet(flag);
}

// ON_TRANSITION
void Villa_EnterTown(void)
{
    bool32 party;

    if (FlagGet(FLAG_VILLA_KEYS) && HasBeenAway())
    {
        if (Villa_CountFurnished() != 0)
            FlagSet(FLAG_VILLA_HAS_VISITORS);
        if (FlagGet(FLAG_VILLA_PARTY))
        {
            FlagClear(FLAG_VILLA_PARTY);
            FlagSet(FLAG_RESORT_HAS_SYNDICATE);
        }
        if (Villa_CountFurnished() == VILLA_ROOM_COUNT)
            FlagSet(FLAG_RESORT_HAS_CONTESTS);
    }
    HideUnless(FLAG_HIDE_VILLA_VISITORS, FlagGet(FLAG_VILLA_HAS_VISITORS));

    // Whoever the player's helped comes to the party
    party = FlagGet(FLAG_VILLA_PARTY);
    HideUnless(FLAG_TEMP_RESORT_HIDE_PARTY, party);
    HideUnless(FLAG_TEMP_RESORT_HIDE_SENG, party && FlagGet(FLAG_PINESTAMP_SENG_PHONE));
    HideUnless(FLAG_TEMP_RESORT_HIDE_DENG, party && FlagGet(FLAG_PINESTAMP_DENG_PHONE));
    HideUnless(FLAG_TEMP_RESORT_HIDE_HARU, party && FlagGet(FLAG_SYS_GAME_CLEAR));
    HideUnless(FLAG_TEMP_RESORT_HIDE_SHELLY, party && HasTrainerBeenFought(TRAINER_JURAN_CASINO_SHELLY));
    HideUnless(FLAG_TEMP_RESORT_HIDE_SYNDICATE, FlagGet(FLAG_RESORT_HAS_SYNDICATE));
    HideUnless(FLAG_TEMP_RESORT_HIDE_CONTESTS, FlagGet(FLAG_RESORT_HAS_CONTESTS));
}

// VAR_RESULT = whether there's a party to be had: two rooms furnished, and there hasn't been one
void Villa_CanHaveParty(void)
{
    gSpecialVar_Result = (FlagGet(FLAG_VILLA_HAS_VISITORS) && !FlagGet(FLAG_VILLA_PARTY) && !FlagGet(FLAG_RESORT_HAS_SYNDICATE)
                       && Villa_CountFurnished() >= VILLA_ROOMS_FOR_PARTY);
}

// ON_LOAD
void Villa_OpenDoors(void)
{
    u32 i, x, y;

    for (i = 0; i < ARRAY_COUNT(sDoors); i++)
    {
        if (FlagGet(sDoors[i].flag))
            MapGridSetMetatileImpassabilityAt(sDoors[i].x + MAP_OFFSET, sDoors[i].y + MAP_OFFSET, FALSE);
    }
    if (!FlagGet(FLAG_RESORT_HAS_CONTESTS))
        return;
    for (i = 0; i < ARRAY_COUNT(sYachts); i++)
    {
        for (y = 0; y < ARRAY_COUNT(sYachtBlocks); y++)
        {
            for (x = 0; x < ARRAY_COUNT(sYachtBlocks[y]); x++)
                MapGridSetMetatileIdAt(sYachts[i].x + x + MAP_OFFSET, sYachts[i].y + y + MAP_OFFSET, sYachtBlocks[y][x] | MAPGRID_IMPASSABLE);
        }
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

// Before the player has the keys, one of the lounge's dust sheets has a guard under it (data/scripts/tycoon_pak_last.pory)
#define GUARD_SHEET_X 6
#define GUARD_SHEET_Y 8
static const u16 sGuardSheet[3][3] = // a sheeted chair's blocks, with its shadow. The first two rows and columns are solid
{
    {0x3AE, 0x3A8, 0x34F},
    {0x3A9, 0x3AD, 0x350},
    {0x351, 0x352, 0x353},
};

// Whenever src/cottage.c draws the room
void Villa_HideGuard(void)
{
    u32 x, y;

    if (FlagGet(FLAG_VILLA_KEYS) || FlagGet(FLAG_VILLA_SHEETS_OFF_LOUNGE) || HasTrainerBeenFought(TRAINER_PAK_GUARD_LOUNGE))
        return;
    for (y = 0; y < ARRAY_COUNT(sGuardSheet); y++)
    {
        for (x = 0; x < ARRAY_COUNT(sGuardSheet[y]); x++)
            MapGridSetMetatileIdAt(GUARD_SHEET_X + x + MAP_OFFSET, GUARD_SHEET_Y + y + MAP_OFFSET, sGuardSheet[y][x] | (x < 2 && y < 2 ? MAPGRID_IMPASSABLE : 0));
    }
}

void Villa_UncoverGuard(void)
{
    u32 x, y;
    const struct MapLayout *layout = gMapHeader.mapLayout;

    for (y = GUARD_SHEET_Y; y < GUARD_SHEET_Y + ARRAY_COUNT(sGuardSheet); y++)
    {
        for (x = GUARD_SHEET_X; x < GUARD_SHEET_X + ARRAY_COUNT(sGuardSheet[0]); x++)
            MapGridSetMetatileEntryAt(x + MAP_OFFSET, y + MAP_OFFSET, layout->map[x + y * layout->width]);
    }
    DrawWholeMapView();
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
    FlagClear(FLAG_VILLA_PARTY);
    FlagClear(FLAG_RESORT_HAS_SYNDICATE);
    FlagClear(FLAG_SYNDICATE_MEMBER);
    FlagClear(FLAG_RESORT_HAS_CONTESTS);
    for (room = 0; room < VILLA_ROOM_COUNT; room++)
    {
        FlagClear(sRooms[room].sheetsFlag);
        memset(&gSaveBlock1Ptr->secretBases[VILLA_FIRST_SLOT + room], 0, sizeof(struct SecretBase));
    }
}

// As if a room had been furnished, then as if there'd been a party, then as if every room was done. The town changes the next
// time the player comes to it
void Villa_DebugNextStep(void)
{
    if (FlagGet(FLAG_RESORT_HAS_SYNDICATE))
        FlagSet(FLAG_RESORT_HAS_CONTESTS);
    if (FlagGet(FLAG_VILLA_HAS_VISITORS))
    {
        FlagClear(FLAG_VILLA_PARTY);
        FlagSet(FLAG_RESORT_HAS_SYNDICATE);
    }
    FlagSet(FLAG_VILLA_KEYS);
    FlagSet(FLAG_VILLA_HAS_VISITORS);
}
