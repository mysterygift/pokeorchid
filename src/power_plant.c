// Orchid: the Senoko Power Plant (docs/orchid/power_plant.md). From the bang until it's saved the plant is dark: outdoors you start the
// turbines, and share out what they make between the gates and doors. A gate is open only while its board has power. The Switching Station
// and the Generating Hall are circuits of their own, with the same rule and a supply that's already there.
// Where everything is, and what it looks like without power: src/data/power_plant.h and power_plant_inside.h, written by install_power.py and
// install_inside.py in dev_scripts/power_plant. VAR_POWER_PLANT_BOARD keeps the five turbines (bits 0-4) and the six gates (bits 5-10) in
// the save, VAR_POWER_PLANT_INSIDE the loads indoors, so the plant stays as you left it.
// power.py (outdoors) and board.py (indoors) prove that nothing here can trap you, wherever you leave and come back.
#include "global.h"
#include "event_data.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "main.h"
#include "overworld.h"
#include "power_plant.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/map_groups.h"
#include "constants/power_plant.h"
#include "constants/vars.h"

enum { TURBINE_FORECOURT, TURBINE_BASIN, TURBINE_WEST, TURBINE_SEA, TURBINE_EAST, TURBINES };
enum { GATE_SOUTH, GATE_HEADLAND, GATE_HALL_ROAD, GATE_YARD, GATE_STATION, GATE_HALL, GATES };
#define SCENERY GATES
// what uses power indoors, in the order of its bits in VAR_POWER_PLANT_INSIDE
enum
{
    LOAD_FANS, LOAD_GREEN, LOAD_BLUE,
    LOAD_STORE_BARRIER, LOAD_COOLING_BARRIER, LOAD_WORKSHOP_BARRIER, LOAD_CONTROL_BARRIER, LOAD_CRANE_BRIDGE, LOAD_NORTH_BRIDGE, LOAD_LIFT,
    LOADS
};
#define STATION_LOADS 3
#define HALL_DOOR     2 // in sDoors

#include "data/power_plant.h"
#include "data/power_plant_inside.h"

static const u8 *const sGateNames[GATES] =
{
    [GATE_SOUTH]     = COMPOUND_STRING("South gate"),
    [GATE_HEADLAND]  = COMPOUND_STRING("Headland gate"),
    [GATE_HALL_ROAD] = COMPOUND_STRING("Hall road gate"),
    [GATE_YARD]      = COMPOUND_STRING("Yard gate"),
    [GATE_STATION]   = COMPOUND_STRING("Station door"),
    [GATE_HALL]      = COMPOUND_STRING("Hall door"),
};

static const struct { const u8 *name; u8 megawatts; } sLoads[LOADS] =
{
    [LOAD_FANS]             = {COMPOUND_STRING("Fans"), 1},
    [LOAD_GREEN]            = {COMPOUND_STRING("Green barrier"), 1},
    [LOAD_BLUE]             = {COMPOUND_STRING("Blue barrier"), 2},
    [LOAD_STORE_BARRIER]    = {COMPOUND_STRING("Store barrier"), 1},
    [LOAD_COOLING_BARRIER]  = {COMPOUND_STRING("Cooling barrier"), 2},
    [LOAD_WORKSHOP_BARRIER] = {COMPOUND_STRING("Workshop barrier"), 2},
    [LOAD_CONTROL_BARRIER]  = {COMPOUND_STRING("Control barrier"), 1},
    [LOAD_CRANE_BRIDGE]     = {COMPOUND_STRING("Crane bridge"), 2},
    [LOAD_NORTH_BRIDGE]     = {COMPOUND_STRING("North bridge"), 2},
    [LOAD_LIFT]             = {COMPOUND_STRING("Lift"), 3},
};

#define STATION_SUPPLY 2
#define HALL_SUPPLY    5 // and 1 MW for each standby set
#define SPIN_UP_FRAMES 128
// in the maps' map.json
#define GATEHOUSE_WARP    0
#define STATION_WEST_DOOR 0
#define STATION_EAST_DOOR 1

// the turbine that was started last, counted from 1, and when: its blades gather speed
static EWRAM_DATA u32 sStartedAt = 0;
static EWRAM_DATA u8 sStartedTurbine = 0;

static bool32 IsDark(void)
{
    u32 story = VarGet(VAR_POWER_PLANT_STORY);

    return story >= POWER_PLANT_BANG && story < POWER_PLANT_SAVED;
}

static bool32 IsTurning(u32 turbine)
{
    return VarGet(VAR_POWER_PLANT_BOARD) >> turbine & 1;
}

static bool32 HasPower(u32 gate)
{
    return VarGet(VAR_POWER_PLANT_BOARD) >> (TURBINES + gate) & 1;
}

static bool32 IsInside(void)
{
    return gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_POWER_PLANT) || gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_POWER_PLANT);
}

static bool32 IsInStation(void)
{
    return gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_POWER_PLANT_SWITCHING_STATION);
}

// Indoors. With the plant running there's power for everything
static bool32 IsLive(u32 load)
{
    return !IsDark() || VarGet(VAR_POWER_PLANT_INSIDE) >> load & 1;
}

static bool32 IsStandbySetRunning(u32 set)
{
    return VarGet(VAR_POWER_PLANT_INSIDE) >> (LOADS + set) & 1;
}

static u32 GetInsideLoad(void)
{
    u32 i, load = 0, first = IsInStation() ? 0 : STATION_LOADS, last = IsInStation() ? STATION_LOADS : LOADS;

    for (i = first; i < last; i++)
    {
        if (IsLive(i))
            load += sLoads[i].megawatts;
    }
    return load;
}

static u32 GetSupply(void)
{
    u32 i, supply = 0;

    if (IsInside())
        return IsInStation() ? STATION_SUPPLY : HALL_SUPPLY + IsStandbySetRunning(0) + IsStandbySetRunning(1);

    for (i = 0; i < TURBINES; i++)
    {
        if (IsTurning(i))
            supply += sTurbines[i].megawatts;
    }
    return supply;
}

static u32 GetLoad(void)
{
    u32 i, load = 0;

    if (IsInside())
        return GetInsideLoad();

    for (i = 0; i < GATES; i++)
    {
        if (HasPower(i))
            load += sGateMegawatts[i];
    }
    return load;
}

static void SetCell(u32 x, u32 y, u32 block)
{
    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, block & (MAPGRID_METATILE_ID_MASK | MAPGRID_COLLISION_MASK));
}

// Indoors map.bin has the fans on and everything else off, and the tables say how a cell looks when its load is the other way
static void PaintInside(void)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 map = gSaveBlock1Ptr->location.mapNum, i, j;

    for (i = 0; i < ARRAY_COUNT(sInsideMaps); i++)
    {
        if (sInsideMaps[i].map != map)
            continue;
        for (j = 0; j < sInsideMaps[i].count; j++)
        {
            const struct PlantCell *cell = &sInsideMaps[i].changes[j];

            SetCell(cell->x, cell->y, IsLive(cell->gate) != (cell->gate == LOAD_FANS) ? cell->block : layout->map[cell->x + cell->y * layout->width]);
        }
    }
}

// map.bin is the plant on an ordinary day: lights on, gates open, doors locked
void PowerPlant_Paint(void)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    bool32 saved = VarGet(VAR_POWER_PLANT_STORY) >= POWER_PLANT_SAVED;
    u32 i;

    if (IsInside())
    {
        PaintInside();
        return;
    }

    if (saved)
    {
        for (i = 0; i < ARRAY_COUNT(sAfterwards); i++)
            SetCell(sAfterwards[i].x, sAfterwards[i].y, sAfterwards[i].block);
    }
    for (i = 0; i < ARRAY_COUNT(sDoors); i++)       // afterwards they know you, and leave them open
    {
        u32 x = sDoors[i].x, y = sDoors[i].y;

        if (saved || (IsDark() && HasPower(sDoors[i].gate)))
            SetCell(x, y, layout->map[x + y * layout->width] & MAPGRID_METATILE_ID_MASK);
        else if (!IsDark() || sDoors[i].gate != GATE_HALL)
            SetCell(x, y, (layout->map[x + y * layout->width] & MAPGRID_METATILE_ID_MASK) | MAPGRID_COLLISION_MASK);
    }
    if (!IsDark())
        return;

    for (i = 0; i < ARRAY_COUNT(sWithoutPower); i++)
    {
        u32 x = sWithoutPower[i].x, y = sWithoutPower[i].y, gate = sWithoutPower[i].gate;

        if (gate == SCENERY || !HasPower(gate))
            SetCell(x, y, sWithoutPower[i].block);
        else if (x != sDoors[HALL_DOOR].x || y != sDoors[HALL_DOOR].y)
            SetCell(x, y, layout->map[x + y * layout->width]);
    }
}

// The Station starts again whichever door you come in by, and lets you through either way. The Hall stays as you left it.
static void InitInside(void)
{
    u32 state = VarGet(VAR_POWER_PLANT_INSIDE), map = gSaveBlock1Ptr->location.mapNum;

    if (map == MAP_NUM(MAP_POWER_PLANT_SWITCHING_STATION) && gSaveBlock1Ptr->location.warpId <= STATION_EAST_DOOR)
        VarSet(VAR_POWER_PLANT_INSIDE, (state & ~((1 << STATION_LOADS) - 1)) | 1 << (gSaveBlock1Ptr->location.warpId == STATION_WEST_DOOR ? LOAD_FANS : LOAD_BLUE));
    if (map == MAP_NUM(MAP_POWER_PLANT_HALL_1F) && IsDark() && VarGet(VAR_POWER_PLANT_STORY) < POWER_PLANT_HALL)
        VarSet(VAR_POWER_PLANT_STORY, POWER_PLANT_HALL);
}

// On the way in. FLAG_TEMP_11 hides the people of an ordinary day, FLAG_TEMP_12 those who are here while it's dark, FLAG_TEMP_13 Mo.
void PowerPlant_Init(void)
{
    FlagSet(IsDark() ? FLAG_TEMP_11 : FLAG_TEMP_12);
    if (IsInside())
    {
        InitInside();
        return;
    }
    if (VarGet(VAR_POWER_PLANT_STORY) != POWER_PLANT_BANG)
        FlagSet(FLAG_TEMP_13);

    // Somebody who blacked out or flew off with every megawatt beyond the South gate couldn't open it again: the Station door lets go of its share
    if (IsDark() && gSaveBlock1Ptr->location.warpId == GATEHOUSE_WARP && !HasPower(GATE_SOUTH) && GetSupply() - GetLoad() < sGateMegawatts[GATE_SOUTH])
        VarSet(VAR_POWER_PLANT_BOARD, VarGet(VAR_POWER_PLANT_BOARD) & ~(1 << (TURBINES + GATE_STATION)));
}

// The load whose board is in front of you
static u32 GetLoadInFront(void)
{
    s16 x, y;
    u32 i;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    for (i = 0; i < ARRAY_COUNT(sInsideBoards) - 1; i++)
    {
        if (sInsideBoards[i].map == gSaveBlock1Ptr->location.mapNum && sInsideBoards[i].x + MAP_OFFSET == x && sInsideBoards[i].y + MAP_OFFSET == y)
            break;
    }
    return sInsideBoards[i].load;
}

static u32 GetThingInFront(const struct PlantBoard *things, u32 count)
{
    s16 x, y;
    u32 i;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    for (i = 0; i < count - 1; i++)
    {
        if (things[i].x + MAP_OFFSET == x && things[i].y + MAP_OFFSET == y)
            break;
    }
    return things[i].thing;
}

// The board in front of you. VAR_0x8004: its gate, or its load indoors; STR_VAR_1: the gate, STR_VAR_2: the MW it uses, STR_VAR_3: supply and load
void PowerPlant_ReadBoard(void)
{
    bool32 inside = IsInside();
    u32 gate = inside ? GetLoadInFront() : GetThingInFront(sBoards, ARRAY_COUNT(sBoards));
    u32 megawatts = inside ? sLoads[gate].megawatts : sGateMegawatts[gate];
    u32 supply = GetSupply(), load = GetLoad();
    u8 *str;

    gSpecialVar_0x8004 = gate;
    StringCopy(gStringVar1, inside ? sLoads[gate].name : sGateNames[gate]);
    ConvertIntToDecimalStringN(gStringVar2, megawatts, STR_CONV_MODE_LEFT_ALIGN, 1);
    str = StringCopy(gStringVar3, COMPOUND_STRING("SUPPLY "));
    str = ConvertIntToDecimalStringN(str, supply, STR_CONV_MODE_LEFT_ALIGN, 1);
    str = StringCopy(str, COMPOUND_STRING(" MW   USED "));
    str = ConvertIntToDecimalStringN(str, load, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringCopy(str, COMPOUND_STRING(" MW"));

    if (!IsDark())
        gSpecialVar_Result = PLANT_BOARD_NOT_NEEDED;
    else if (inside ? IsLive(gate) : HasPower(gate))
        gSpecialVar_Result = PLANT_BOARD_CUT;
    else if (load + megawatts > supply)
        gSpecialVar_Result = PLANT_BOARD_NO_POWER;
    else
        gSpecialVar_Result = PLANT_BOARD_SWITCH_ON;
}

// What's using power now, in STR_VAR_1: never more than four things, two to a line. VAR_RESULT: how many
void PowerPlant_ListUsers(void)
{
    bool32 inside = IsInside();
    u32 i, n = 0, first = inside && !IsInStation() ? STATION_LOADS : 0, last = !inside ? GATES : IsInStation() ? STATION_LOADS : LOADS;
    u8 *str = gStringVar1;

    *str = EOS;
    for (i = first; i < last; i++)
    {
        if (inside ? !IsLive(i) : !HasPower(i))
            continue;
        if (n)
            str = StringCopy(str, n == 2 ? COMPOUND_STRING(",\l") : COMPOUND_STRING(", "));
        str = StringCopy(str, inside ? sLoads[i].name : sGateNames[i]);
        n++;
    }
    gSpecialVar_Result = n;
}

void PowerPlant_Flip(void)
{
    if (IsInside())
        VarSet(VAR_POWER_PLANT_INSIDE, VarGet(VAR_POWER_PLANT_INSIDE) ^ 1 << gSpecialVar_0x8004);
    else
        VarSet(VAR_POWER_PLANT_BOARD, VarGet(VAR_POWER_PLANT_BOARD) ^ 1 << (TURBINES + gSpecialVar_0x8004));
    PowerPlant_Paint();
    DrawWholeMapView();
}

// The turbine in front of you. STR_VAR_1: the MW it makes
void PowerPlant_StartTurbine(void)
{
    u32 turbine = GetThingInFront(sTurbineFeet, ARRAY_COUNT(sTurbineFeet));

    ConvertIntToDecimalStringN(gStringVar1, sTurbines[turbine].megawatts, STR_CONV_MODE_LEFT_ALIGN, 1);
    if (!IsDark())
    {
        gSpecialVar_Result = PLANT_TURBINE_CALM;
    }
    else if (IsTurning(turbine))
    {
        gSpecialVar_Result = PLANT_TURBINE_TURNING;
    }
    else
    {
        VarSet(VAR_POWER_PLANT_BOARD, VarGet(VAR_POWER_PLANT_BOARD) | 1 << turbine);
        sStartedTurbine = turbine + 1;
        sStartedAt = gMain.vblankCounter1;
        gSpecialVar_Result = PLANT_TURBINE_STARTED;
    }
}

// The Hall's standby set in VAR_0x8004, 0 or 1: it adds its megawatt and stays on
void PowerPlant_StartStandbySet(void)
{
    if (!IsDark())
    {
        gSpecialVar_Result = PLANT_TURBINE_CALM;
    }
    else if (IsStandbySetRunning(gSpecialVar_0x8004))
    {
        gSpecialVar_Result = PLANT_TURBINE_TURNING;
    }
    else
    {
        VarSet(VAR_POWER_PLANT_INSIDE, VarGet(VAR_POWER_PLANT_INSIDE) | 1 << (LOADS + gSpecialVar_0x8004));
        gSpecialVar_Result = PLANT_TURBINE_STARTED;
    }
}

// Off a beam indoors you land on the floor below (src/beams.c). x and y are the square beside the beam, in the map's own numbers. FALSE: no floor below
bool32 PowerPlant_SetFloorBelow(s32 x, s32 y)
{
    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_POWER_PLANT_HALL_2F))
        return FALSE;

    switch (gSaveBlock1Ptr->location.mapNum)
    {
    case MAP_NUM(MAP_POWER_PLANT_HALL_2F):
        SetWarpDestination(MAP_GROUP(MAP_POWER_PLANT_HALL_1F), MAP_NUM(MAP_POWER_PLANT_HALL_1F), WARP_ID_NONE, x, y); // the two floors are drawn one over the other
        return TRUE;
    case MAP_NUM(MAP_POWER_PLANT_SWITCHING_STATION):
        SetWarpDestination(MAP_GROUP(MAP_POWER_PLANT_STATION_CELLAR), MAP_NUM(MAP_POWER_PLANT_STATION_CELLAR), WARP_ID_NONE, x - 18 + 8, 7); // the pit is columns 18 to 21
        return TRUE;
    }
    return FALSE;
}

// The Generating Hall's door, or the Station's, in VAR_0x8004 (TRUE: the Hall's).
void PowerPlant_ReadDoor(void)
{
    if (VarGet(VAR_POWER_PLANT_STORY) >= POWER_PLANT_SAVED)
        gSpecialVar_Result = PLANT_DOOR_OPEN;
    else if (!IsDark())
        gSpecialVar_Result = PLANT_DOOR_LOCKED;
    else if (HasPower(gSpecialVar_0x8004 ? GATE_HALL : GATE_STATION))
        gSpecialVar_Result = PLANT_DOOR_OPEN;
    else
        gSpecialVar_Result = PLANT_DOOR_NO_POWER;
}

// How the blades of the medium or the big turbine nearest the player stand now (src/tileset_anims.c). Turbines of one size share their
// tiles, and no two of them on land are ever on screen together. The small ones out at sea never stop.
u32 PowerPlant_GetBladeFrame(bool32 big, u32 frame)
{
    u32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y, turbine, since;

    if (!IsDark())
        return frame;
    if (big)
        turbine = x < 45 ? TURBINE_WEST : TURBINE_EAST;
    else
        turbine = y >= 41 ? TURBINE_SEA : x >= 24 ? TURBINE_FORECOURT : TURBINE_BASIN;
    if (!IsTurning(turbine))
        return 0;
    since = gMain.vblankCounter1 - sStartedAt;
    if (turbine + 1 == sStartedTurbine && since < SPIN_UP_FRAMES)
        return since * since / (16 * SPIN_UP_FRAMES) % 4; // at the end it's going as fast as the others
    return frame;
}
