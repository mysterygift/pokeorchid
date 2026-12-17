#include "global.h"
#include "desalination_plant.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "overworld.h"
#include "palette.h"
#include "script.h"
#include "tilesets.h"
#include "constants/desalination_plant.h"
#include "constants/event_object_movement.h"
#include "constants/flags.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/vars.h"
#include "constants/weather.h"

struct BoilerHallSquare
{
    u8 x;
    u8 y;
    u16 block;
};

#include "data/desalination_plant.h"

// The Desalination Plant and Inka City's blackout: docs/orchid/desalination_plant.md. The scenes are in the maps' scripts

// ---- Inka City in the dark ----

// Every town loses its power with the bang in Senoko, and all but Inka City get it back when the Power Plant is saved. Inka's line runs
// through the Desalination Plant, so it stays dark until that's settled and the player has seen the lights come on
bool32 InkaCity_IsDark(void)
{
    if (FlagGet(FLAG_INKA_CITY_LIGHTS_BACK))
        return FALSE;
    return FlagGet(FLAG_POWER_PLANT_SAVED) || VarGet(VAR_POWER_PLANT_STORY) >= POWER_PLANT_STORY_BANG;
}

void InkaCity_CheckDark(struct ScriptContext *ctx)
{
    gSpecialVar_Result = InkaCity_IsDark();
}

// ON_TRANSITION, for everywhere indoors but the station: the railway has a supply of its own
void InkaCity_DimIndoors(struct ScriptContext *ctx)
{
    if (InkaCity_IsDark())
        SetSavedWeather(WEATHER_SHADE);
}

// The colours a tileset's .pla files light up at night have their top bit set. Without it they follow the time of day like any other
// colour, and here they lose their shine as well
static void PutOutWindows(u16 *palettes, u32 count)
{
    for (u32 i = 0; i < count; i++)
    {
        u32 color = palettes[i];

        if (!(color & RGB_ALPHA))
            continue;
        if (i % 16 == 0) // the lamp's own colour, for the rest of the palette
            palettes[i] = color & ~RGB_ALPHA;
        else
            palettes[i] = RGB2(GET_R(color) * 9 / 16, GET_G(color) * 9 / 16, GET_B(color) * 5 / 8);
    }
}

static bool32 IsInkaCityLayout(const struct MapLayout *mapLayout)
{
    return mapLayout != NULL && mapLayout->secondaryTileset == &gTileset_TosaPort && gMapHeader.regionMapSectionId == MAPSEC_INKA_CITY;
}

// After a map's palettes are loaded. skipFaded: only into the unfaded buffer, when walking in from next door
void InkaCity_LoadWindowPalettes(const struct MapLayout *mapLayout, bool8 skipFaded)
{
    u32 first = BG_PLTT_ID(GetNumPalsInPrimary(mapLayout)), count = PLTT_ID(NUM_PALS_TOTAL) - first;

    if (!IsInkaCityLayout(mapLayout) || !InkaCity_IsDark())
        return;
    PutOutWindows(&gPlttBufferUnfaded[first], count);
    if (!skipFaded)
        PutOutWindows(&gPlttBufferFaded[first], count);
}

// VAR_0x8004: are the windows lit? For the moment the power comes back
void InkaCity_SetWindows(struct ScriptContext *ctx)
{
    const struct MapLayout *mapLayout = gMapHeader.mapLayout;
    u32 first = GetNumPalsInPrimary(mapLayout);

    if (!IsInkaCityLayout(mapLayout))
        return;
    CpuCopy16(mapLayout->secondaryTileset->palettes[first], &gPlttBufferUnfaded[BG_PLTT_ID(first)], (NUM_PALS_TOTAL - first) * PLTT_SIZE_4BPP);
    if (gSpecialVar_0x8004 == FALSE)
        PutOutWindows(&gPlttBufferUnfaded[BG_PLTT_ID(first)], PLTT_ID(NUM_PALS_TOTAL - first));
    UpdatePalettesWithTime(PALETTES_BG);
}

// ---- The valve hall ----

// the camera's way to the grille and the shutter and back, for applymovement
EWRAM_DATA u8 gValveHall_CameraThere[VALVE_HALL_WIDTH + VALVE_HALL_HEIGHT + 1] = {0};
EWRAM_DATA u8 gValveHall_CameraBack[VALVE_HALL_WIDTH + VALVE_HALL_HEIGHT + 1] = {0};

#define SHUTTER_X 12
#define SHUTTER_Y 1

static u32 GetValves(void)
{
    return (VALVES_AT_START ^ VarGet(VAR_DESALINATION_VALVES)) % ARRAY_COUNT(sWaterEnds);
}

static void PaintValveHall(bool32 keepShutter)
{
    u32 valves = GetValves();

    for (u32 i = 0; i < ARRAY_COUNT(sValveHallSquares); i++)
    {
        u32 x = sValveHallSquares[i].x, y = sValveHallSquares[i].y;

        if (!keepShutter || y > SHUTTER_Y + 1 || x < SHUTTER_X - 1)
            MapGridSetMetatileEntryAt(x + MAP_OFFSET, y + MAP_OFFSET, sValveHallSquares[i].blocks[valves]);
    }
}

void ValveHall_Paint(struct ScriptContext *ctx)
{
    PaintValveHall(FALSE);
}

void ValveHall_IsBoilerFed(struct ScriptContext *ctx)
{
    gSpecialVar_Result = sWaterEnds[GetValves()].kind == WATER_TO_BOILER;
}

static void PlanCamera(s32 x, s32 y)
{
    const struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s32 dx = x + MAP_OFFSET - player->currentCoords.x;
    s32 dy = y + MAP_OFFSET - player->currentCoords.y;
    u32 n = 0;

    for (u32 i = 0; i < abs(dx); i++, n++)
    {
        gValveHall_CameraThere[n] = dx > 0 ? MOVEMENT_ACTION_WALK_FASTER_RIGHT : MOVEMENT_ACTION_WALK_FASTER_LEFT;
        gValveHall_CameraBack[n] = dx > 0 ? MOVEMENT_ACTION_WALK_FASTER_LEFT : MOVEMENT_ACTION_WALK_FASTER_RIGHT;
    }
    for (u32 i = 0; i < abs(dy); i++, n++)
    {
        gValveHall_CameraThere[n] = dy > 0 ? MOVEMENT_ACTION_WALK_FASTER_DOWN : MOVEMENT_ACTION_WALK_FASTER_UP;
        gValveHall_CameraBack[n] = dy > 0 ? MOVEMENT_ACTION_WALK_FASTER_UP : MOVEMENT_ACTION_WALK_FASTER_DOWN;
    }
    gValveHall_CameraThere[n] = gValveHall_CameraBack[n] = MOVEMENT_ACTION_STEP_END;
}

// The handwheel in front of you. VAR_RESULT: VALVE_HALL_*. The shutter is left to ValveHall_OpenShutter, once the camera is on it
void ValveHall_Turn(struct ScriptContext *ctx)
{
    s16 x, y;

    gSpecialVar_Result = VALVE_HALL_NOTHING;
    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    for (u32 i = 0; i < ARRAY_COUNT(sWheels); i++)
    {
        if (sWheels[i].x + MAP_OFFSET != x || sWheels[i].y + MAP_OFFSET != y)
            continue;
        VarSet(VAR_DESALINATION_VALVES, VarGet(VAR_DESALINATION_VALVES) ^ (1 << i));
        PaintValveHall(TRUE);
        DrawWholeMapView();
        switch (sWaterEnds[GetValves()].kind)
        {
        case WATER_TO_SALT:
            gSpecialVar_Result = VALVE_HALL_SALT_TRAP;
            break;
        case WATER_TO_BOILER:
            gSpecialVar_Result = VALVE_HALL_BOILER_FED;
            break;
        }
        PlanCamera(SHUTTER_X - 1, SHUTTER_Y + 3);
        return;
    }
}

void ValveHall_OpenShutter(struct ScriptContext *ctx)
{
    PaintValveHall(FALSE);
    DrawWholeMapView();
}
