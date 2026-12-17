// Orchid: Senoko City Gym (Mo). The floor is a model of Tosa: twelve districts share a few MW, and you can only walk where the lights are on.
// The board (who feeds whom, every metatile lit and dark) is src/data/senoko_gym.h, written by dev_scripts/senoko_gym/install.py.
// VAR_TEMP_0 holds the districts with power, VAR_TEMP_1 the turbines you have started: saved with the game, kept through battles and
// cleared when you leave the map. FLAG_TEMP_11-16 hide the people of the dark districts (object events 1-6).
// Nothing here can trap you: no switch cuts the district it stands in, and whatever a switch does, pressing it again undoes.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "script.h"
#include "string_util.h"
#include "constants/power_plant.h"
#include "constants/event_object_movement.h"
#include "constants/flags.h"
#include "constants/vars.h"

#define DISTRICTS 12
#define TOSA_PORT 8
#define ALL_LIT ((1 << DISTRICTS) - 1)

enum { CELL_GATE, CELL_GATE_TOP, CELL_SWITCH, CELL_TURBINE };

#include "data/senoko_gym.h"

#define BLOCKED MAPGRID_COLLISION_MASK

// SenokoGym_ReadSwitch and SenokoGym_ReadBoard, in VAR_RESULT; the same numbers are at the top of the map's scripts.pory
enum { SWITCH_NO_POWER, SWITCH_LIGHT, SWITCH_CUT, SWITCH_ALL_LIT };
enum { BOARD_AT_START, BOARD_CHANGED, BOARD_ALL_LIT };

#define sLit        VarGet(VAR_TEMP_0)
#define sTurning    VarGet(VAR_TEMP_1)

// the camera's way to a district and back, for applymovement
EWRAM_DATA u8 gSenokoGym_CameraThere[BOARD_WIDTH + BOARD_HEIGHT + 1] = {0};
EWRAM_DATA u8 gSenokoGym_CameraBack[BOARD_WIDTH + BOARD_HEIGHT + 1] = {0};

static bool32 IsLit(u32 lit, u32 district)
{
    return district == NOWHERE || (lit >> district & 1);
}

static u32 GetLoad(u32 lit)
{
    u32 i, load = 0;

    for (i = 0; i < DISTRICTS; i++)
    {
        if (IsLit(lit, i))
            load += sDemand[i];
    }
    return load;
}

static u32 GetSupply(void)
{
    u32 i, supply = SUPPLY_AT_SEA;

    for (i = 0; i < ARRAY_COUNT(sTurbines); i++)
        supply += sTurning >> i & 1;
    return supply;
}

// The whole map as it looks with these districts lit, gates and all. map.bin is the map with everything lit.
static void Paint(u32 lit)
{
    const u16 *map = gMapHeader.mapLayout->map;
    u32 x, y, i;

    for (y = 0; y < BOARD_HEIGHT; y++)
    {
        for (x = 0; x < BOARD_WIDTH; x++)
        {
            u32 block = map[x + y * BOARD_WIDTH];
            u32 metatile = block & MAPGRID_METATILE_ID_MASK;

            if (!IsLit(lit, sOwner[y][x]) && sDark[metatile - NUM_METATILES_IN_PRIMARY])
                metatile = sDark[metatile - NUM_METATILES_IN_PRIMARY];
            MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, metatile | (block & BLOCKED));
        }
    }
    for (i = 0; i < ARRAY_COUNT(sSpecial); i++)
    {
        u32 on, collision;

        x = sSpecial[i].x;
        y = sSpecial[i].y;
        collision = map[x + y * BOARD_WIDTH] & BLOCKED;
        switch (sSpecial[i].kind)
        {
        case CELL_GATE:
            on = IsLit(lit, sSpecial[i].a) && IsLit(lit, sSpecial[i].b);
            collision = on ? 0 : BLOCKED;
            break;
        case CELL_GATE_TOP:
            on = IsLit(lit, sSpecial[i].a) && IsLit(lit, sSpecial[i].b);
            break;
        case CELL_SWITCH:
            on = IsLit(lit, sSpecial[i].a);
            break;
        default: // CELL_TURBINE
            on = sTurning >> sSpecial[i].a & 1;
            break;
        }
        MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, sSpecial[i].metatiles[IsLit(lit, sOwner[y][x]) + 2 * on] | collision);
    }
}

#define PERSON_MO 5

// From the bang until the plant is saved Mo is down there, not here
static bool32 IsPowerPlantDark(void)
{
    u32 story = VarGet(VAR_POWER_PLANT_STORY);

    return story >= POWER_PLANT_BANG && story < POWER_PLANT_SAVED;
}

// You can't see anybody in the dark, and they can't see you. Those who come back appear with SenokoGym_ShowPeople.
static void HidePeople(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sPeople); i++)
    {
        if (IsLit(sLit, sPeople[i]) && !(i == PERSON_MO && IsPowerPlantDark()))
        {
            FlagClear(FLAG_TEMP_11 + i);
        }
        else
        {
            FlagSet(FLAG_TEMP_11 + i);
            RemoveObjectEventByLocalIdAndMap(i + 1, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        }
    }
}

static void SetBoard(u32 lit, u32 turning)
{
    gSpecialVar_0x8006 = sLit;                             // as it was, for SenokoGym_Flicker
    VarSet(VAR_TEMP_0, lit);
    VarSet(VAR_TEMP_1, turning);
    HidePeople();
}

// On the way in: only Tosa Port has power, until you have beaten Mo.
void SenokoGym_Init(void)
{
    if (FlagGet(FLAG_BADGE05_GET))
        SetBoard(ALL_LIT, (1 << ARRAY_COUNT(sTurbines)) - 1);
    else
        SetBoard(1 << TOSA_PORT, 0);
}

void SenokoGym_Paint(void)
{
    Paint(sLit);
}

// The guide puts the board back as it was at the start.
void SenokoGym_Reset(void)
{
    SetBoard(1 << TOSA_PORT, 0);
    Paint(sLit);
    DrawWholeMapView();
}

// Mo brings every generator online. The picture is left to SenokoGym_Flicker.
void SenokoGym_LightAll(void)
{
    SetBoard(ALL_LIT, (1 << ARRAY_COUNT(sTurbines)) - 1);
}

void SenokoGym_ReadBoard(void)
{
    if (sLit == ALL_LIT)
        gSpecialVar_Result = BOARD_ALL_LIT;
    else if (sLit == 1 << TOSA_PORT && sTurning == 0)
        gSpecialVar_Result = BOARD_AT_START;
    else
        gSpecialVar_Result = BOARD_CHANGED;
}

static void PlanCamera(u32 district)
{
    const struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s32 dx = sPlazas[district].x + MAP_OFFSET - player->currentCoords.x;
    s32 dy = sPlazas[district].y + MAP_OFFSET - player->currentCoords.y;
    u32 i, n = 0;

    for (i = 0; i < abs(dx); i++, n++)
    {
        gSenokoGym_CameraThere[n] = dx > 0 ? MOVEMENT_ACTION_WALK_FASTER_RIGHT : MOVEMENT_ACTION_WALK_FASTER_LEFT;
        gSenokoGym_CameraBack[n] = dx > 0 ? MOVEMENT_ACTION_WALK_FASTER_LEFT : MOVEMENT_ACTION_WALK_FASTER_RIGHT;
    }
    for (i = 0; i < abs(dy); i++, n++)
    {
        gSenokoGym_CameraThere[n] = dy > 0 ? MOVEMENT_ACTION_WALK_FASTER_DOWN : MOVEMENT_ACTION_WALK_FASTER_UP;
        gSenokoGym_CameraBack[n] = dy > 0 ? MOVEMENT_ACTION_WALK_FASTER_UP : MOVEMENT_ACTION_WALK_FASTER_DOWN;
    }
    gSenokoGym_CameraThere[n] = gSenokoGym_CameraBack[n] = MOVEMENT_ACTION_STEP_END;
}

// The switch in front of you. VAR_0x8004: its district; STR_VAR_1-3: that district, the MW it uses and the MW to spare.
void SenokoGym_ReadSwitch(void)
{
    s16 x, y;
    u32 i, district;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    for (i = 0; i < ARRAY_COUNT(sSwitches) - 1; i++)
    {
        if (sSwitches[i].x + MAP_OFFSET == x && sSwitches[i].y + MAP_OFFSET == y)
            break;
    }
    district = gSpecialVar_0x8004 = sSwitches[i].district;
    StringCopy(gStringVar1, sNames[district]);
    if (sLit == ALL_LIT)
    {
        gSpecialVar_Result = SWITCH_ALL_LIT;
        return;
    }
    ConvertIntToDecimalStringN(gStringVar2, sDemand[district], STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, GetSupply() - GetLoad(sLit), STR_CONV_MODE_LEFT_ALIGN, 2);
    if (IsLit(sLit, district))
        gSpecialVar_Result = SWITCH_CUT;
    else if (GetLoad(sLit | 1 << district) > GetSupply())
        gSpecialVar_Result = SWITCH_NO_POWER;
    else
        gSpecialVar_Result = SWITCH_LIGHT;
    PlanCamera(district);
}

void SenokoGym_Flip(void)
{
    SetBoard(sLit ^ 1 << gSpecialVar_0x8004, sTurning);
}

// VAR_0x8005: TRUE shows the board as it is, FALSE as it was before the last change
void SenokoGym_Flicker(void)
{
    Paint(gSpecialVar_0x8005 ? sLit : gSpecialVar_0x8006);
    DrawWholeMapView();
}

void SenokoGym_ShowPeople(void)
{
    TrySpawnObjectEvents(0, 0);
}

// The turbine in front of you: starts it. VAR_RESULT: FALSE if it was turning already.
void SenokoGym_StartTurbine(void)
{
    s16 x, y;
    u32 i;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    for (i = 0; i < ARRAY_COUNT(sTurbines) - 1; i++)
    {
        if (sTurbines[i].x + MAP_OFFSET == x && sTurbines[i].y + MAP_OFFSET == y)
            break;
    }
    gSpecialVar_Result = !(sTurning >> i & 1);
    VarSet(VAR_TEMP_1, sTurning | 1 << i);
    Paint(sLit);
    DrawWholeMapView();
}
