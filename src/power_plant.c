// Orchid: the Senoko Power Plant, outdoors (docs/orchid/power_plant.md). From the bang until it's saved the plant is dark: you start the
// turbines, and share out what they make between the gates and doors. A gate is open only while its board has power.
// Where everything is, and what it looks like without power: src/data/power_plant.h, written by dev_scripts/power_plant/install_power.py.
// VAR_POWER_PLANT_BOARD keeps the five turbines (bits 0-4) and the six gates (bits 5-10) in the save, so the plant stays as you left it.
// dev_scripts/power_plant/power.py proves that nothing here can trap you, wherever you leave and come back.
#include "global.h"
#include "event_data.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "main.h"
#include "power_plant.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/power_plant.h"
#include "constants/vars.h"

enum { TURBINE_FORECOURT, TURBINE_BASIN, TURBINE_WEST, TURBINE_SEA, TURBINE_EAST, TURBINES };
enum { GATE_SOUTH, GATE_HEADLAND, GATE_HALL_ROAD, GATE_YARD, GATE_STATION, GATE_HALL, GATES };
#define SCENERY GATES

#include "data/power_plant.h"

static const u8 *const sGateNames[GATES] =
{
    [GATE_SOUTH]     = COMPOUND_STRING("South gate"),
    [GATE_HEADLAND]  = COMPOUND_STRING("Headland gate"),
    [GATE_HALL_ROAD] = COMPOUND_STRING("Hall road gate"),
    [GATE_YARD]      = COMPOUND_STRING("Yard gate"),
    [GATE_STATION]   = COMPOUND_STRING("Station door"),
    [GATE_HALL]      = COMPOUND_STRING("Hall door"),
};

#define SPIN_UP_FRAMES 128
#define GATEHOUSE_WARP 0 // in map.json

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

static u32 GetSupply(void)
{
    u32 i, supply = 0;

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

// map.bin is the plant on an ordinary day: lights on, gates open, doors locked
void PowerPlant_Paint(void)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 i;

    if (VarGet(VAR_POWER_PLANT_STORY) >= POWER_PLANT_SAVED)
    {
        for (i = 0; i < ARRAY_COUNT(sAfterwards); i++)
            SetCell(sAfterwards[i].x, sAfterwards[i].y, sAfterwards[i].block);
    }
    if (!IsDark())
        return;

    for (i = 0; i < ARRAY_COUNT(sWithoutPower); i++)
    {
        u32 x = sWithoutPower[i].x, y = sWithoutPower[i].y, gate = sWithoutPower[i].gate;

        if (gate != SCENERY && HasPower(gate))
            SetCell(x, y, layout->map[x + y * layout->width]);
        else
            SetCell(x, y, sWithoutPower[i].block);
    }
    for (i = 0; i < ARRAY_COUNT(sStationDoors); i++)
    {
        u32 x = sStationDoors[i].x, y = sStationDoors[i].y;

        SetCell(x, y, (layout->map[x + y * layout->width] & MAPGRID_METATILE_ID_MASK) | (HasPower(GATE_STATION) ? 0 : MAPGRID_COLLISION_MASK));
    }
}

// On the way in. FLAG_TEMP_11 hides the people of an ordinary day, FLAG_TEMP_12 those who are here while it's dark, FLAG_TEMP_13 Mo.
void PowerPlant_Init(void)
{
    FlagSet(IsDark() ? FLAG_TEMP_11 : FLAG_TEMP_12);
    if (VarGet(VAR_POWER_PLANT_STORY) != POWER_PLANT_BANG)
        FlagSet(FLAG_TEMP_13);

    // Somebody who blacked out or flew off with every megawatt beyond the South gate couldn't open it again: the Station door lets go of its share
    if (IsDark() && gSaveBlock1Ptr->location.warpId == GATEHOUSE_WARP && !HasPower(GATE_SOUTH) && GetSupply() - GetLoad() < sGateMegawatts[GATE_SOUTH])
        VarSet(VAR_POWER_PLANT_BOARD, VarGet(VAR_POWER_PLANT_BOARD) & ~(1 << (TURBINES + GATE_STATION)));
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

// The board in front of you. VAR_0x8004: its gate; STR_VAR_1: the gate, STR_VAR_2: the MW it uses, STR_VAR_3: supply and load
void PowerPlant_ReadBoard(void)
{
    u32 gate = GetThingInFront(sBoards, ARRAY_COUNT(sBoards));
    u32 supply = GetSupply(), load = GetLoad();
    u8 *str;

    gSpecialVar_0x8004 = gate;
    StringCopy(gStringVar1, sGateNames[gate]);
    ConvertIntToDecimalStringN(gStringVar2, sGateMegawatts[gate], STR_CONV_MODE_LEFT_ALIGN, 1);
    str = StringCopy(gStringVar3, COMPOUND_STRING("SUPPLY "));
    str = ConvertIntToDecimalStringN(str, supply, STR_CONV_MODE_LEFT_ALIGN, 1);
    str = StringCopy(str, COMPOUND_STRING(" MW   USED "));
    str = ConvertIntToDecimalStringN(str, load, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringCopy(str, COMPOUND_STRING(" MW"));

    if (!IsDark())
        gSpecialVar_Result = PLANT_BOARD_NOT_NEEDED;
    else if (HasPower(gate))
        gSpecialVar_Result = PLANT_BOARD_CUT;
    else if (load + sGateMegawatts[gate] > supply)
        gSpecialVar_Result = PLANT_BOARD_NO_POWER;
    else
        gSpecialVar_Result = PLANT_BOARD_SWITCH_ON;
}

// What's using power now, in STR_VAR_1: never more than four things, two to a line. VAR_RESULT: how many
void PowerPlant_ListUsers(void)
{
    u32 i, n = 0;
    u8 *str = gStringVar1;

    *str = EOS;
    for (i = 0; i < GATES; i++)
    {
        if (!HasPower(i))
            continue;
        if (n)
            str = StringCopy(str, n == 2 ? COMPOUND_STRING(",\l") : COMPOUND_STRING(", "));
        str = StringCopy(str, sGateNames[i]);
        n++;
    }
    gSpecialVar_Result = n;
}

void PowerPlant_Flip(void)
{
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

// The Generating Hall's door, or the Station's, in VAR_0x8004 (TRUE: the Hall's). 
void PowerPlant_ReadDoor(void)
{
    if (!IsDark())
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
