// The Sevii League's Gyms (docs/orchid/sevii.md): locked doors, and each Gym's puzzle.
//
// A Gym with its Leader away has a notice on its door: walking into the door reads it instead of going in (sLockedDoors).
// One Island, the Switchboard: a cord joins two of the board's eight sockets, and the two warp pads with their shapes.
// Two Island, the Mirror Hall: a reflection copies the player left for right; both have to stand on their pads at once.
// Seven Island, the Boulder Floors: boulders go down holes and have to rest on two switches on the floor below.
// The rooms are drawn and laid by dev_scripts/sevii (switchboard.py, mirror_hall.py, boulder_floors.py), and the numbers below come from them.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "overworld.h"
#include "script.h"
#include "sevii_gyms.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/map_groups.h"
#include "constants/sevii.h"
#include "constants/vars.h"

// ---------------------------------------------------------------- locked doors
struct LockedDoor
{
    u16 map;
    u16 var;    // open once this variable is at least...
    u16 value;
    const u8 *notice;
};

extern const u8 OneIsland_EventScript_GymNotice[];
extern const u8 TwoIsland_EventScript_GymNotice[];
extern const u8 SevenIsland_EventScript_GymNotice[];

static const struct LockedDoor sLockedDoors[] =
{
    {MAP_ONE_ISLAND_GYM, VAR_SEVII_ONE, SEVII_ONE_GYM_OPEN, OneIsland_EventScript_GymNotice},
    {MAP_TWO_ISLAND_GYM, VAR_SEVII_TWO, SEVII_TWO_GYM_OPEN, TwoIsland_EventScript_GymNotice},
    {MAP_SEVEN_ISLAND_GYM_1F, VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN, SevenIsland_EventScript_GymNotice},
};

bool32 TrySeviiLockedDoor(u32 mapGroup, u32 mapNum)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sLockedDoors); i++)
    {
        if (sLockedDoors[i].map == (mapGroup << 8 | mapNum) && VarGet(sLockedDoors[i].var) < sLockedDoors[i].value)
        {
            ScriptContext_SetupScript(sLockedDoors[i].notice);
            return TRUE;
        }
    }
    return FALSE;
}

// A step on a trigger counts for as long as the player stands there, unless the script locks them: without this, a pad that does nothing
// would start its script again every frame, and nobody could walk off it.
static void EndPlayerStep(void)
{
    ObjectEventClearHeldMovementIfFinished(&gObjectEvents[gPlayerAvatar.objectEventId]);
}

// ---------------------------------------------------------------- One Island: the Switchboard
#define SOCKETS         8
#define BOARD_X         10
#define BOARD_Y         24      // the cords; the sockets are in the row above
#define MAX_CORDS       3
#define CORD_REACH      2
#define CORD_BITS       5
#define CORD_MASK       ((1 << CORD_BITS) - 1)
#define FIRST_TILE      0x275

enum // the board's lower squares, in dev_scripts/sevii/switchboard.py's order
{
    CELL_EMPTY,
    CELL_LOOSE,
    CELL_SHORT_LEFT,
    CELL_SHORT_RIGHT,
    CELL_LONG_LEFT,
    CELL_LONG_RIGHT,
    CELL_PASSING,
    CELL_PASSING_LOOSE,
    CELL_PASSING_LEFT,
    CELL_PASSING_RIGHT,
    CELL_COUNT,
};

#define TILE_CORDS      (FIRST_TILE + SOCKETS)
#define TILE_PAD_OFF    (TILE_CORDS + 3 * CELL_COUNT)
#define TILE_PAD_ON     (TILE_PAD_OFF + SOCKETS)

#define VAR_CORDS       (VAR_SEVII_GYM_PUZZLES + 0)     // MAX_CORDS cords: 0, or 1 + left socket + 8 * (reach - 1)
#define VAR_LOOSE_END   VAR_TEMP_1                      // 1 + the socket one end of a cord hangs from

static const struct Coords8 sPads[SOCKETS] = {{14, 27}, {2, 14}, {6, 14}, {12, 14}, {22, 14}, {16, 14}, {26, 14}, {14, 9}};

enum { SOCKET_FIRST_END, SOCKET_JOINED, SOCKET_UNPLUGGED, SOCKET_TOO_FAR, SOCKET_NO_CORDS, SOCKET_PUT_BACK }; // as in the map's scripts.pory

static bool32 GetCord(u32 i, u32 *left, u32 *right)
{
    u32 cord = VarGet(VAR_CORDS) >> (i * CORD_BITS) & CORD_MASK;

    if (cord == 0)
        return FALSE;
    cord--;
    *left = cord % SOCKETS;
    *right = *left + 1 + cord / SOCKETS;
    return TRUE;
}

static void SetCord(u32 i, u32 value)
{
    VarSet(VAR_CORDS, (VarGet(VAR_CORDS) & ~(CORD_MASK << (i * CORD_BITS))) | value << (i * CORD_BITS));
}

static u32 CountCords(void)
{
    return FlagGet(FLAG_SEVII_SWITCHBOARD_CORD) ? MAX_CORDS : MAX_CORDS - 1;
}

// The cord in a socket, or MAX_CORDS
static u32 FindCord(u32 socket, u32 *other)
{
    u32 i, left, right;

    for (i = 0; i < MAX_CORDS; i++)
    {
        if (GetCord(i, &left, &right) && (left == socket || right == socket))
        {
            *other = left == socket ? right : left;
            return i;
        }
    }
    return MAX_CORDS;
}

void SeviiSwitchboard_Draw(void)
{
    u32 i, cell, other, left, right, side, loose = VarGet(VAR_LOOSE_END);
    bool32 passing[SOCKETS] = {FALSE};

    for (i = 0; i < MAX_CORDS; i++)
    {
        if (GetCord(i, &left, &right) && right - left == 2)
            passing[left + 1] = TRUE;
    }
    for (i = 0; i < SOCKETS; i++)
    {
        bool32 joined = FindCord(i, &other) != MAX_CORDS;

        if (joined && other == i + 1)
            cell = CELL_SHORT_LEFT;
        else if (joined && i == other + 1)
            cell = CELL_SHORT_RIGHT;
        else if (joined && other > i)
            cell = passing[i] ? CELL_PASSING_LEFT : CELL_LONG_LEFT;
        else if (joined)
            cell = passing[i] ? CELL_PASSING_RIGHT : CELL_LONG_RIGHT;
        else if (loose == i + 1)
            cell = passing[i] ? CELL_PASSING_LOOSE : CELL_LOOSE;
        else
            cell = passing[i] ? CELL_PASSING : CELL_EMPTY;
        side = i == 0 ? 1 : i == SOCKETS - 1 ? 2 : 0;
        MapGridSetMetatileIdAt(BOARD_X + i + MAP_OFFSET, BOARD_Y + MAP_OFFSET, (TILE_CORDS + side * CELL_COUNT + cell) | MAPGRID_COLLISION_MASK);
        MapGridSetMetatileIdAt(sPads[i].x + MAP_OFFSET, sPads[i].y + MAP_OFFSET, (joined ? TILE_PAD_ON : TILE_PAD_OFF) + i);
    }
}

// The player presses A at a socket. VAR_0x8004: how many cords are left over; VAR_RESULT: what happened
void SeviiSwitchboard_Socket(void)
{
    u32 i, other, used = 0, left, right, loose = VarGet(VAR_LOOSE_END);
    s32 socket = gSaveBlock1Ptr->pos.x - BOARD_X;

    if (socket < 0 || socket >= SOCKETS)
        return;
    i = FindCord(socket, &other);
    if (i != MAX_CORDS)
    {
        SetCord(i, 0);
        gSpecialVar_Result = SOCKET_UNPLUGGED;
    }
    else if (loose == socket + 1)
    {
        VarSet(VAR_LOOSE_END, 0);
        gSpecialVar_Result = SOCKET_PUT_BACK;
    }
    else if (loose != 0)
    {
        left = min(loose - 1, socket);
        right = max(loose - 1, socket);
        if (right - left > CORD_REACH)
        {
            gSpecialVar_Result = SOCKET_TOO_FAR;
        }
        else
        {
            for (i = 0; VarGet(VAR_CORDS) >> (i * CORD_BITS) & CORD_MASK; i++)
                ;
            SetCord(i, 1 + left + SOCKETS * (right - left - 1));
            VarSet(VAR_LOOSE_END, 0);
            gSpecialVar_Result = SOCKET_JOINED;
        }
    }
    else
    {
        for (i = 0; i < MAX_CORDS; i++)
            used += GetCord(i, &left, &right);
        if (used >= CountCords())
        {
            gSpecialVar_Result = SOCKET_NO_CORDS;
        }
        else
        {
            VarSet(VAR_LOOSE_END, socket + 1);
            gSpecialVar_Result = SOCKET_FIRST_END;
        }
    }
    SeviiSwitchboard_Draw();
    DrawWholeMapView();
}

// The player steps on a pad. VAR_RESULT: whether it's joined to another, which is then at VAR_0x8004, VAR_0x8005
void SeviiSwitchboard_Pad(void)
{
    u32 i, other;

    EndPlayerStep();
    gSpecialVar_Result = FALSE;
    for (i = 0; i < SOCKETS; i++)
    {
        if (sPads[i].x == gSaveBlock1Ptr->pos.x && sPads[i].y == gSaveBlock1Ptr->pos.y && FindCord(i, &other) != MAX_CORDS)
        {
            gSpecialVar_0x8004 = sPads[other].x;
            gSpecialVar_0x8005 = sPads[other].y;
            gSpecialVar_Result = TRUE;
        }
    }
}

// ---------------------------------------------------------------- Two Island: the Mirror Hall
#define GLASS_X         5
#define OPEN_DOOR_TILE  0x282

struct MirrorRoom
{
    u16 flag;       // its door has opened
    u8 top, bottom; // its first and last rows
    struct Coords8 pad;
};

static const struct MirrorRoom sMirrorRooms[] =
{
    {FLAG_SEVII_MIRROR_DOOR1, 18, 24, {8, 19}},
    {FLAG_SEVII_MIRROR_DOOR2, 8, 14, {7, 9}},
};

static const struct MirrorRoom *GetMirrorRoom(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMirrorRooms); i++)
    {
        if (gSaveBlock1Ptr->pos.y >= sMirrorRooms[i].top && gSaveBlock1Ptr->pos.y <= sMirrorRooms[i].bottom)
            return &sMirrorRooms[i];
    }
    return NULL;
}

// Opens the doors that have been opened before
void SeviiMirrorHall_Draw(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMirrorRooms); i++)
    {
        if (FlagGet(sMirrorRooms[i].flag))
        {
            MapGridSetMetatileIdAt(GLASS_X - 1 + MAP_OFFSET, sMirrorRooms[i].top - 1 + MAP_OFFSET, OPEN_DOOR_TILE);
        }
    }
}

// Where the reflection steps out when the player comes into a room: beside the glass, on the other side.
void SeviiMirrorHall_Enter(void)
{
    const struct MirrorRoom *room = GetMirrorRoom();

    gSpecialVar_Result = FALSE;
    if (room == NULL || GetObjectEventIdByLocalIdAndMap(LOCALID_MIRROR_REFLECTION, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup) != OBJECT_EVENTS_COUNT)
        return;
    gSpecialVar_0x8004 = GLASS_X + 1;
    gSpecialVar_0x8005 = room->bottom;
    gSpecialVar_Result = TRUE;
}

// The player is on a pad. VAR_RESULT: whether the reflection is on the other, and the door was shut until now
void SeviiMirrorHall_Pad(void)
{
    const struct MirrorRoom *room = GetMirrorRoom();
    u32 id = GetObjectEventIdByLocalIdAndMap(LOCALID_MIRROR_REFLECTION, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);

    EndPlayerStep();
    gSpecialVar_Result = FALSE;
    if (room != NULL && id != OBJECT_EVENTS_COUNT && !FlagGet(room->flag)
     && gObjectEvents[id].currentCoords.x == room->pad.x + MAP_OFFSET && gObjectEvents[id].currentCoords.y == room->pad.y + MAP_OFFSET)
    {
        FlagSet(room->flag);
        gSpecialVar_Result = TRUE;
    }
}

// ---------------------------------------------------------------- Seven Island: the Boulder Floors, and Tanoby Key
// Upstairs a boulder goes down a hole as in any cave (HandleBoulderFallThroughHole), and downstairs one lies under each hole that has had one.
// A hole with a boulder in it is shut to everybody, so nothing can land on top of it. dev_scripts/sevii/boulder_floors.py proves that the way
// through exists and that nobody can be shut in. Its rules must match these.
#define PUZZLE_TOP      9       // the rooms' rows on both maps. The paving below them is too smooth for a boulder to bite on
#define PUZZLE_BOTTOM   16
#define TILE_HOLE_SHUT  0x3A0
#define TILE_DOORWAY    0x3A5
#define TILE_SILL       0x3A3

extern const u8 SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled[];

static const struct Coords8 sHoles[] = {{9, 11}, {8, 12}, {4, 13}};
static const struct Coords8 sSwitches[] = {{4, 10}, {5, 11}};
static const struct Coords8 sStoneDoor = {6, 8};
static const struct Coords8 sKeyHollows[] = {{7, 2}, {4, 4}, {10, 4}, {5, 6}, {9, 6}, {5, 8}, {9, 8}};

static bool32 IsMap(u32 map)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum) == map;
}

static bool32 IsBoulderOn(const struct Coords8 *at)
{
    u32 id = GetObjectEventIdByXY(at->x + MAP_OFFSET, at->y + MAP_OFFSET);

    return id != OBJECT_EVENTS_COUNT && gObjectEvents[id].graphicsId == OBJ_EVENT_GFX_PUSHABLE_BOULDER;
}

static u32 CountBoulders(const struct Coords8 *at, u32 count)
{
    u32 i, boulders = 0;

    for (i = 0; i < count; i++)
        boulders += IsBoulderOn(&at[i]);
    return boulders;
}

// Upstairs, as the player comes in. From the town everything's put back, unless the door downstairs is already open
void SeviiBoulderFloors_Enter(void)
{
    if (FlagGet(FLAG_SEVII_BOULDER_DOOR) || (gLastUsedWarp.mapGroup << 8 | gLastUsedWarp.mapNum) == MAP_SEVEN_ISLAND_GYM_B1F)
        return;
    FlagClear(FLAG_SEVII_BOULDER1_FELL);
    FlagClear(FLAG_SEVII_BOULDER2_FELL);
    FlagSet(FLAG_SEVII_HIDE_BOULDER_HOLE1);
    FlagSet(FLAG_SEVII_HIDE_BOULDER_HOLE2);
    FlagSet(FLAG_SEVII_HIDE_BOULDER_HOLE3);
}

// Either floor, as it loads
void SeviiBoulderFloors_Draw(void)
{
    u32 i;

    if (IsMap(MAP_SEVEN_ISLAND_GYM_1F))
    {
        for (i = 0; i < ARRAY_COUNT(sHoles); i++)
        {
            if (!FlagGet(FLAG_SEVII_HIDE_BOULDER_HOLE1 + i))
                MapGridSetMetatileIdAt(sHoles[i].x + MAP_OFFSET, sHoles[i].y + MAP_OFFSET, TILE_HOLE_SHUT | MAPGRID_COLLISION_MASK);
        }
    }
    else if (FlagGet(FLAG_SEVII_BOULDER_DOOR))
    {
        MapGridSetMetatileIdAt(sStoneDoor.x + MAP_OFFSET, sStoneDoor.y - 1 + MAP_OFFSET, TILE_DOORWAY);
        MapGridSetMetatileIdAt(sStoneDoor.x + MAP_OFFSET, sStoneDoor.y + MAP_OFFSET, TILE_SILL);
    }
}

// A boulder's on a switch. VAR_RESULT: whether that's both of them, and the door was shut until now
void SeviiBoulderFloors_Switch(void)
{
    gSpecialVar_Result = FALSE;
    if (!FlagGet(FLAG_SEVII_BOULDER_DOOR) && CountBoulders(sSwitches, ARRAY_COUNT(sSwitches)) == ARRAY_COUNT(sSwitches))
    {
        FlagSet(FLAG_SEVII_BOULDER_DOOR);
        gSpecialVar_Result = TRUE;
    }
}

bool32 SeviiGyms_StopsBoulder(s32 x, s32 y)
{
    if (!IsMap(MAP_SEVEN_ISLAND_GYM_1F) && !IsMap(MAP_SEVEN_ISLAND_GYM_B1F))
        return FALSE;
    return y < PUZZLE_TOP + MAP_OFFSET || y > PUZZLE_BOTTOM + MAP_OFFSET;
}

// After every push. The boulder's template keeps its place, so it doesn't go home when it's off the screen
void SeviiGyms_BoulderPushed(struct ObjectEvent *boulder)
{
    u32 i;
    s32 x = boulder->currentCoords.x - MAP_OFFSET, y = boulder->currentCoords.y - MAP_OFFSET;

    if (IsMap(MAP_SEVEN_ISLAND_SEVAULT_CANYON_TANOBY_KEY))
    {
        SetObjEventTemplateCoords(boulder->localId, x, y);
        if (CountBoulders(sKeyHollows, ARRAY_COUNT(sKeyHollows)) == ARRAY_COUNT(sKeyHollows))
        {
            LockPlayerFieldControls();
            ScriptContext_SetupScript(SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled);
        }
    }
    else if (IsMap(MAP_SEVEN_ISLAND_GYM_1F) || IsMap(MAP_SEVEN_ISLAND_GYM_B1F))
    {
        SetObjEventTemplateCoords(boulder->localId, x, y);
        for (i = 0; IsMap(MAP_SEVEN_ISLAND_GYM_1F) && i < ARRAY_COUNT(sHoles); i++)
        {
            if (sHoles[i].x == x && sHoles[i].y == y)
            {
                FlagClear(FLAG_SEVII_HIDE_BOULDER_HOLE1 + i);
                MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, TILE_HOLE_SHUT | MAPGRID_COLLISION_MASK);
                CurrentMapDrawMetatileAt(x + MAP_OFFSET, y + MAP_OFFSET);
            }
        }
    }
}
