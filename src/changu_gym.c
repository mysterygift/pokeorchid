// Changu City Gym (Larry): an office block where you wear one pass at a time.
//
// A pass desk swaps the pass lying on it for the one you wear. A door stands open if you wear its colour, or if a pass of its
// colour lies on a desk of the same floor. The lift stops where your pass allows, the stairs are free.
// The whole puzzle is one var: which pass lies on each of the five desks, 3 bits each. The sixth pass is the one you wear.
// Layout, its search and its checks: dev_scripts/changu_gym (search_a2.c, plan_a2.py, install.py).
#include "global.h"
#include "event_data.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "string_util.h"
#include "constants/maps.h"

enum ChanguPass
{
    PASS_NONE, // you haven't been to Reception yet
    PASS_VISITOR,
    PASS_BLUE,
    PASS_YELLOW,
    PASS_RED,
    PASS_GREEN,
    PASS_DIRECTOR,
    PASS_COUNT,
};

#define DESK_COUNT  5
#define DESK_BITS   3
#define MAX_DOORS   5

struct ChanguFloor
{
    u16 map;
    struct { u8 x, y; } lift;
    struct { u8 x, y, pass; } doors[MAX_DOORS];
};

struct ChanguDesk
{
    u16 map;
    u8 x, y;
    u8 pass;
};

#include "data/changu_gym.h"

// Floors each pass may ride to, bit 0 = 1F. The same table as RIGHTS in plan_a2.py.
#define FLOOR(n) (1 << ((n) - 1))
static const u8 sLiftStops[PASS_COUNT] =
{
    [PASS_VISITOR]  = FLOOR(1) | FLOOR(2),
    [PASS_BLUE]     = FLOOR(1) | FLOOR(4),
    [PASS_YELLOW]   = FLOOR(1) | FLOOR(4) | FLOOR(5),
    [PASS_RED]      = FLOOR(1) | FLOOR(3) | FLOOR(5),
    [PASS_GREEN]    = FLOOR(1) | FLOOR(2) | FLOOR(4),
    [PASS_DIRECTOR] = FLOOR(1) | FLOOR(6),
};

static const u8 *const sPassNames[PASS_COUNT] =
{
    [PASS_NONE]     = COMPOUND_STRING("no"),
    [PASS_VISITOR]  = COMPOUND_STRING("Visitor"),
    [PASS_BLUE]     = COMPOUND_STRING("Blue"),
    [PASS_YELLOW]   = COMPOUND_STRING("Yellow"),
    [PASS_RED]      = COMPOUND_STRING("Red"),
    [PASS_GREEN]    = COMPOUND_STRING("Green"),
    [PASS_DIRECTOR] = COMPOUND_STRING("Director's"),
};

static const u8 *const sDoorNames[PASS_COUNT] =
{
    [PASS_BLUE]   = COMPOUND_STRING("blue"),
    [PASS_YELLOW] = COMPOUND_STRING("yellow"),
    [PASS_RED]    = COMPOUND_STRING("red"),
    [PASS_GREEN]  = COMPOUND_STRING("green"),
};

static u32 GetDeskPass(u32 desk)
{
    u32 pass = (VarGet(VAR_CHANGU_GYM_PASSES) >> (desk * DESK_BITS)) & ((1 << DESK_BITS) - 1);

    return pass < PASS_COUNT ? pass : PASS_NONE;
}

static void SetDeskPass(u32 desk, u32 pass)
{
    u32 passes = VarGet(VAR_CHANGU_GYM_PASSES);

    passes &= ~(((1 << DESK_BITS) - 1) << (desk * DESK_BITS));
    VarSet(VAR_CHANGU_GYM_PASSES, passes | (pass << (desk * DESK_BITS)));
}

static u32 GetWornPass(void)
{
    u32 left = 0;

    if (VarGet(VAR_CHANGU_GYM_PASSES) == 0)
        return PASS_NONE;
    for (u32 pass = PASS_VISITOR; pass < PASS_COUNT; pass++)
        left += pass;
    for (u32 desk = 0; desk < DESK_COUNT; desk++)
        left -= GetDeskPass(desk);
    return left < PASS_COUNT ? left : PASS_NONE;
}

static u32 GetCurrentMap(void)
{
    return gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8);
}

static const struct ChanguFloor *GetFloor(void)
{
    for (u32 i = 0; i < ARRAY_COUNT(sFloors); i++)
    {
        if (sFloors[i].map == GetCurrentMap())
            return &sFloors[i];
    }
    return &sFloors[0];
}

static bool32 IsDoorOpen(u32 pass)
{
    if (FlagGet(FLAG_BADGE07_GET) || GetWornPass() == pass)
        return TRUE;
    for (u32 desk = 0; desk < DESK_COUNT; desk++)
    {
        if (sDesks[desk].map == GetCurrentMap() && GetDeskPass(desk) == pass)
            return TRUE;
    }
    return FALSE;
}

// The doors and the passes on this floor's desks, as they stand now. Runs as the map loads, so nothing is drawn to the screen yet.
void ChanguGym_DrawFloor(void)
{
    const struct ChanguFloor *floor = GetFloor();

    for (u32 i = 0; i < MAX_DOORS && floor->doors[i].pass != PASS_NONE; i++)
    {
        bool32 open = IsDoorOpen(floor->doors[i].pass);

        for (u32 row = 0; row < 2; row++)
            MapGridSetMetatileIdAt(floor->doors[i].x + MAP_OFFSET, floor->doors[i].y + row + MAP_OFFSET,
                                   sDoorMetatiles[floor->doors[i].pass][open][row] | (open ? 0 : MAPGRID_IMPASSABLE));
    }
    for (u32 desk = 0; desk < DESK_COUNT; desk++)
    {
        u32 pass = GetDeskPass(desk);

        if (pass == PASS_NONE)
            pass = sDesks[desk].pass;
        if (sDesks[desk].map == GetCurrentMap())
        {
            for (u32 i = 0; i < 2; i++)
                MapGridSetMetatileIdAt(sDesks[desk].x + i + MAP_OFFSET, sDesks[desk].y + MAP_OFFSET, sTrayMetatiles[pass][i] | MAPGRID_IMPASSABLE);
        }
    }
}

// Reception: the Visitor Pass for you, every other pass back on its own desk.
void ChanguGym_Reset(void)
{
    for (u32 desk = 0; desk < DESK_COUNT; desk++)
        SetDeskPass(desk, sDesks[desk].pass);
}

// VAR_0x8005: the pass you wear, STR_VAR_1 its name. VAR_0x8006 and STR_VAR_2: the same for the pass on desk VAR_0x8004.
void ChanguGym_ReadPasses(void)
{
    gSpecialVar_0x8005 = GetWornPass();
    gSpecialVar_0x8006 = gSpecialVar_0x8004 < DESK_COUNT ? GetDeskPass(gSpecialVar_0x8004) : PASS_NONE;
    StringCopy(gStringVar1, sPassNames[gSpecialVar_0x8005]);
    StringCopy(gStringVar2, sPassNames[gSpecialVar_0x8006]);
}

// Swaps the pass on desk VAR_0x8004 for yours and works the doors. STR_VAR_1 and 2: the pass you now wear, the one you left.
// VAR_RESULT: TRUE if the one you left holds doors open on this floor, STR_VAR_3 their colour.
void ChanguGym_SwapPass(void)
{
    const struct ChanguFloor *floor = GetFloor();
    u32 left = GetWornPass();

    SetDeskPass(gSpecialVar_0x8004, left);
    ChanguGym_ReadPasses();
    ChanguGym_DrawFloor();
    DrawWholeMapView();
    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < MAX_DOORS; i++)
    {
        if (left != PASS_NONE && floor->doors[i].pass == left)
        {
            gSpecialVar_Result = TRUE;
            StringCopy(gStringVar3, sDoorNames[left]);
        }
    }
}

// VAR_RESULT: whether the lift goes to floor VAR_0x8004 (1 to 6) from here. With the Badge it goes everywhere.
void ChanguGym_LiftGoesTo(void)
{
    u32 floor = gSpecialVar_0x8004;

    gSpecialVar_Result = &sFloors[floor - 1] != GetFloor()
                      && (FlagGet(FLAG_BADGE07_GET) || (sLiftStops[GetWornPass()] & FLOOR(floor)));
}

// VAR_0x8004 is what the door is (enum ChanguPass). VAR_RESULT: whether it stands open, STR_VAR_1 the pass it wants, STR_VAR_3 its colour.
void ChanguGym_ReadDoor(void)
{
    gSpecialVar_Result = IsDoorOpen(gSpecialVar_0x8004);
    StringCopy(gStringVar1, sPassNames[gSpecialVar_0x8004]);
    StringCopy(gStringVar3, sDoorNames[gSpecialVar_0x8004]);
}

// The lift's doors slide open, and VAR_RESULT says whether they did. The next map draws its own shut ones. Larry's floor has a narrower lift and only fades.
void ChanguGym_OpenLift(void)
{
    const struct ChanguFloor *floor = GetFloor();

    gSpecialVar_Result = floor->map != MAP_CHANGU_CITY_GYM_6F;
    if (!gSpecialVar_Result)
        return;
    for (u32 y = 0; y < 2; y++)
    {
        for (u32 x = 0; x < 3; x++)
            MapGridSetMetatileIdAt(floor->lift.x + x - 1 + MAP_OFFSET, floor->lift.y + y - 1 + MAP_OFFSET,
                                   sLiftOpenMetatiles[y][x] | (x == 1 && y == 1 ? 0 : MAPGRID_IMPASSABLE));
    }
    DrawWholeMapView();
}

// The pass register by every lift: which pass is where, into gStringVar4.
void ChanguGym_WriteRegister(void)
{
    static const struct { const u8 *text; u8 desk; } sLines[] =
    {
        {COMPOUND_STRING("PASS REGISTER\n2F, front desk: "), 3},
        {COMPOUND_STRING("\p2F, Director's desk: "), 4},
        {COMPOUND_STRING("\n3F: "), 2},
        {COMPOUND_STRING("\p4F: "), 1},
        {COMPOUND_STRING("\n5F: "), 0},
    };
    u8 *end = gStringVar4;

    for (u32 i = 0; i < ARRAY_COUNT(sLines); i++)
    {
        end = StringCopy(end, sLines[i].text);
        end = StringCopy(end, sPassNames[GetDeskPass(sLines[i].desk)]);
    }
    end = StringCopy(end, COMPOUND_STRING("\pWorn by you: "));
    StringCopy(end, sPassNames[GetWornPass()]);
}
