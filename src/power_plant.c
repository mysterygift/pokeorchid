// Orchid: the Senoko Power Plant (docs/orchid/power_plant.md). From the bang until it's saved the plant is dark: outdoors you start the
// turbines, and share out what they make between the gates and doors. A gate is open only while its board has power. The Switching Station
// and the Generating Hall are circuits of their own, with the same rule and a supply that's already there.
// Where everything is, and what it looks like without power: src/data/power_plant.h and power_plant_inside.h, written by install_power.py and
// install_inside.py in dev_scripts/power_plant. VAR_POWER_PLANT_BOARD keeps the five turbines (bits 0-4) and the six gates (bits 5-10) in
// the save, VAR_POWER_PLANT_INSIDE the loads indoors, so the plant stays as you left it.
// The basement turns the rule round: the generator makes 15 MW with nowhere to go. Each breaker sends some of it to a town, arcs die when
// there's little enough to spare, and blast doors drop when there's too little. VAR_POWER_PLANT_LINES keeps the lines; its tables are in
// src/data/power_plant_basement.h, written by install_basement.py.
// power.py (outdoors), board.py (indoors) and basement_board.py with basement_reentry.py prove that nothing here can trap you, wherever you leave and come back.
#include "global.h"
#include "event_data.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "gpu_regs.h"
#include "main.h"
#include "overworld.h"
#include "power_plant.h"
#include "sound.h"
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
// the lines out of the basement, in the order of their bits in VAR_POWER_PLANT_LINES. Inka's has been cut through
enum { LINE_TIMAH_FABER, LINE_TOSA_PORT_MOONGROVE, LINE_PINESTAMP, LINE_TELOK_JURAN_CORRAL, LINE_CHANGU_BURA, LINE_SENOKO, LINES };
#define TOWN_LINES       ((1 << LINE_SENOKO) - 1) // the five that Shelly hasn't got her back to
#define DOORS_WEDGED     (1 << LINES)
#define STATION_LOADS 3
#define HALL_DOOR     2 // in sDoors

#include "data/power_plant.h"
#include "data/power_plant_inside.h"
#include "data/power_plant_basement.h"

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
    [LOAD_CRANE_BRIDGE]     = {COMPOUND_STRING("Gantry platform"), 2},
    [LOAD_NORTH_BRIDGE]     = {COMPOUND_STRING("North platform"), 2},
    [LOAD_LIFT]             = {COMPOUND_STRING("Lift"), 3},
};

static const struct { const u8 *name; u8 megawatts; } sLines[LINES] =
{
    [LINE_TIMAH_FABER]         = {COMPOUND_STRING("Timah and Faber"), 3},
    [LINE_TOSA_PORT_MOONGROVE] = {COMPOUND_STRING("Tosa Port and Moongrove"), 3},
    [LINE_PINESTAMP]           = {COMPOUND_STRING("Pinestamp"), 3},
    [LINE_TELOK_JURAN_CORRAL]  = {COMPOUND_STRING("Telok, Juran and Corral"), 3},
    [LINE_CHANGU_BURA]         = {COMPOUND_STRING("Changu and Bura"), 2},
    [LINE_SENOKO]              = {COMPOUND_STRING("Senoko"), 1},
};

#define GENERATOR_MEGAWATTS 15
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

static bool32 IsInBasement(void)
{
    return gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_POWER_PLANT_BASEMENT) && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_POWER_PLANT_BASEMENT);
}

static bool32 IsConnected(u32 line)
{
    return VarGet(VAR_POWER_PLANT_LINES) >> line & 1;
}

// What the generator makes that isn't going to a town yet
static u32 GetSpare(void)
{
    u32 i, spare = GENERATOR_MEGAWATTS;

    for (i = 0; i < LINES; i++)
    {
        if (IsConnected(i))
            spare -= sLines[i].megawatts;
    }
    return spare;
}

// Every gate drops when Shelly is beaten
static bool32 IsBlocked(u32 block, u32 spare)
{
    if (VarGet(VAR_POWER_PLANT_STORY) >= POWER_PLANT_SHELLY)
        return FALSE;
    if (sBlocks[block].isDoor)
        return spare < sBlocks[block].megawatts && !(VarGet(VAR_POWER_PLANT_LINES) & DOORS_WEDGED);
    return spare >= sBlocks[block].megawatts;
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

// In the basement map.bin has no town connected, so every arc is jumping and every door is up
static void PaintBasement(void)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 i, spare = GetSpare();

    if (VarGet(VAR_POWER_PLANT_STORY) >= POWER_PLANT_SAVED)
    {
        for (i = 0; i < ARRAY_COUNT(sBasement_Changes); i++)
            SetCell(sBasement_Changes[i].x, sBasement_Changes[i].y, layout->map[sBasement_Changes[i].x + sBasement_Changes[i].y * layout->width]);
        for (i = 0; i < ARRAY_COUNT(sBasement_Afterwards); i++)
            SetCell(sBasement_Afterwards[i].x, sBasement_Afterwards[i].y, sBasement_Afterwards[i].block);
        return;
    }
    for (i = 0; i < ARRAY_COUNT(sBasement_Changes); i++)
    {
        const struct PlantCell *cell = &sBasement_Changes[i];
        bool32 changed = cell->gate < LINES ? IsConnected(cell->gate) : IsBlocked(cell->gate - LINES, spare) == sBlocks[cell->gate - LINES].isDoor;

        SetCell(cell->x, cell->y, changed ? cell->block : layout->map[cell->x + cell->y * layout->width]);
    }
}

// map.bin is the plant on an ordinary day: lights on, gates open, doors locked
void PowerPlant_Paint(void)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    bool32 saved = VarGet(VAR_POWER_PLANT_STORY) >= POWER_PLANT_SAVED;
    u32 i;

    if (IsInBasement())
    {
        PaintBasement();
        return;
    }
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

// By the lift, with the lines as you left them. With all five on you've been as far as Shelly, and somebody has wedged the blast doors open
// for you. With Pinestamp and Changu on and the others not, every way on would be shut, so Changu's breaker trips.
static void InitBasement(void)
{
    u32 lines = VarGet(VAR_POWER_PLANT_LINES);

    if ((lines & TOWN_LINES) == TOWN_LINES)
        lines |= DOORS_WEDGED;
    else if (!(lines & DOORS_WEDGED) && lines >> LINE_PINESTAMP & 1)
        lines &= ~(1 << LINE_CHANGU_BURA);
    VarSet(VAR_POWER_PLANT_LINES, lines);
    FlagSet(FLAG_TEMP_13);
    if (VarGet(VAR_POWER_PLANT_STORY) >= POWER_PLANT_SHELLY)
        FlagSet(FLAG_TEMP_12);
}

// On the way in. FLAG_TEMP_11 hides the people of an ordinary day, FLAG_TEMP_12 those who are here while it's dark, FLAG_TEMP_13 Mo.
void PowerPlant_Init(void)
{
    FlagSet(IsDark() ? FLAG_TEMP_11 : FLAG_TEMP_12);
    if (IsInBasement())
    {
        InitBasement();
        return;
    }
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

// the wind in the blades, while they get up to speed
void PowerPlant_PlayTurbineWind(void)
{
    PlayGustSE(SPIN_UP_FRAMES / 2, 6);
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

// The breaker in front of you. VAR_0x8004: its line, STR_VAR_1: the line, STR_VAR_2: the MW it takes, STR_VAR_3: what's spare
void PowerPlant_ReadBreaker(void)
{
    u32 i, story = VarGet(VAR_POWER_PLANT_STORY);
    s16 x, y;
    u8 *str;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    for (i = 0; i < ARRAY_COUNT(sBreakers) - 1; i++)
    {
        if (sBreakers[i].x + MAP_OFFSET == x && sBreakers[i].y + MAP_OFFSET == y)
            break;
    }
    i = sBreakers[i].line;
    gSpecialVar_0x8004 = i;
    StringCopy(gStringVar1, sLines[i].name);
    ConvertIntToDecimalStringN(gStringVar2, sLines[i].megawatts, STR_CONV_MODE_LEFT_ALIGN, 1);
    str = StringCopy(gStringVar3, COMPOUND_STRING("SPARE "));
    str = ConvertIntToDecimalStringN(str, GetSpare(), STR_CONV_MODE_LEFT_ALIGN, 2);
    StringCopy(str, COMPOUND_STRING(" MW"));

    if (story >= POWER_PLANT_SAVED || (story >= POWER_PLANT_SHELLY && IsConnected(i)))
        gSpecialVar_Result = PLANT_BREAKER_LEAVE;
    else if (IsConnected(i))
        gSpecialVar_Result = PLANT_BREAKER_CUT;
    else
        gSpecialVar_Result = PLANT_BREAKER_CONNECT;
}

// While the screen is white: people's shadows are blended in, so a fade doesn't reach them
void PowerPlant_HideSprites(void)
{
    ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON);
}

void PowerPlant_ShowSprites(void)
{
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON);
}

// After the story has moved on
void PowerPlant_Repaint(void)
{
    PowerPlant_Paint();
    DrawWholeMapView();
}

// The line in VAR_0x8004. VAR_0x8005: how many arcs that lit or put out, VAR_0x8006: how many blast doors that moved
void PowerPlant_ThrowBreaker(void)
{
    u32 i, before = GetSpare(), after;

    VarSet(VAR_POWER_PLANT_LINES, VarGet(VAR_POWER_PLANT_LINES) ^ 1 << gSpecialVar_0x8004);
    after = GetSpare();
    gSpecialVar_0x8005 = gSpecialVar_0x8006 = 0;
    for (i = 0; i < BLOCKS; i++)
    {
        if (IsBlocked(i, before) == IsBlocked(i, after))
            continue;
        if (sBlocks[i].isDoor)
            gSpecialVar_0x8006++;
        else
            gSpecialVar_0x8005++;
    }
    PowerPlant_Paint();
    DrawWholeMapView();
}

// The arc or the blast door in front of you. STR_VAR_1: its number, STR_VAR_3: what's spare
void PowerPlant_ReadBlock(void)
{
    s16 x, y;
    u32 i;
    u8 *str;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    for (i = 0; i < BLOCKS - 1; i++)
    {
        if (x >= sBlocks[i].x[0] && x <= sBlocks[i].x[1] && y >= sBlocks[i].y[0] && y <= sBlocks[i].y[1])
            break;
    }
    ConvertIntToDecimalStringN(gStringVar1, sBlocks[i].megawatts, STR_CONV_MODE_LEFT_ALIGN, 2);
    str = StringCopy(gStringVar3, COMPOUND_STRING("SPARE "));
    str = ConvertIntToDecimalStringN(str, GetSpare(), STR_CONV_MODE_LEFT_ALIGN, 2);
    StringCopy(str, COMPOUND_STRING(" MW"));
    if (VarGet(VAR_POWER_PLANT_STORY) >= POWER_PLANT_SHELLY)
        gSpecialVar_Result = PLANT_BLOCK_DEAD;
    else if (sBlocks[i].isDoor)
        gSpecialVar_Result = VarGet(VAR_POWER_PLANT_LINES) & DOORS_WEDGED ? PLANT_BLOCK_WEDGED : IsBlocked(i, GetSpare()) ? PLANT_BLOCK_DOOR_DOWN : PLANT_BLOCK_DOOR_UP;
    else
        gSpecialVar_Result = IsBlocked(i, GetSpare()) ? PLANT_BLOCK_ARC : PLANT_BLOCK_ARC_OUT;
}

// TRUE if the scientist has been round with the chairs
void PowerPlant_AreDoorsWedged(void)
{
    gSpecialVar_Result = (VarGet(VAR_POWER_PLANT_LINES) & DOORS_WEDGED) != 0;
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

// VAR_0x8004: PLANT_DOOR_OF_STATION, _OF_HALL or _OF_LIFT
void PowerPlant_ReadDoor(void)
{
    if (gSpecialVar_0x8004 == PLANT_DOOR_OF_LIFT)
        gSpecialVar_Result = IsLive(LOAD_LIFT) ? PLANT_DOOR_OPEN : PLANT_DOOR_NO_POWER;
    else if (VarGet(VAR_POWER_PLANT_STORY) >= POWER_PLANT_SAVED)
        gSpecialVar_Result = PLANT_DOOR_OPEN;
    else if (!IsDark())
        gSpecialVar_Result = PLANT_DOOR_LOCKED;
    else if (HasPower(gSpecialVar_0x8004 == PLANT_DOOR_OF_HALL ? GATE_HALL : GATE_STATION))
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
