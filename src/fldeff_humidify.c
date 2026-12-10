// Orchid: Humidify as a field move. Toggles fog on the current outdoor map, like the
// Defog field move in reverse. The weather is saved, so it lasts until the player leaves the map.
#include "global.h"
#include "event_scripts.h"
#include "field_effect.h"
#include "field_weather.h"
#include "fldeff.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "script.h"
#include "sound.h"
#include "task.h"
#include "constants/field_effects.h"
#include "constants/songs.h"
#include "constants/weather.h"

static void FieldCallback_Humidify(void);
static void FieldMove_Humidify(void);
static void Task_EndHumidify(u8 taskId);

static bool32 IsFoggy(u32 weather)
{
    return weather == WEATHER_FOG_HORIZONTAL || weather == WEATHER_FOG_DIAGONAL;
}

bool32 SetUpFieldMove_Humidify(void)
{
    if (!IsMapTypeOutdoors(gMapHeader.mapType))
        return FALSE;

    switch (gWeatherPtr->currWeather)
    {
    case WEATHER_UNDERWATER:
    case WEATHER_UNDERWATER_BUBBLES:
    case WEATHER_ABNORMAL:
    case WEATHER_ROUTE119_CYCLE:
    case WEATHER_ROUTE123_CYCLE:
        return FALSE;
    default:
        break;
    }

    gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
    gPostMenuFieldCallback = FieldCallback_Humidify;
    return TRUE;
}

static void FieldCallback_Humidify(void)
{
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
    ScriptContext_SetupScript(EventScript_UseHumidify);
}

bool8 FldEff_Humidify(void)
{
    u8 taskId = CreateFieldMoveTask();

    gTasks[taskId].data[8] = (uintptr_t)FieldMove_Humidify >> 16;
    gTasks[taskId].data[9] = (uintptr_t)FieldMove_Humidify;
    return FALSE;
}

#define tFrameCount data[0]

static void FieldMove_Humidify(void)
{
    u32 weather;

    if (!IsFoggy(gWeatherPtr->currWeather))
        weather = WEATHER_FOG_HORIZONTAL;          // fog rolls in
    else if (!IsFoggy(gMapHeader.weather))
        weather = gMapHeader.weather;              // the map's own weather returns
    else
        weather = WEATHER_NONE;                    // a foggy map clears

    PlaySE12WithPanning(SE_M_MIST, 0);
    FieldEffectActiveListRemove(FLDEFF_HUMIDIFY);
    SetWeather(weather);
    gTasks[CreateTask(Task_EndHumidify, 0)].tFrameCount = 0;
}

static void Task_EndHumidify(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (++gTasks[taskId].tFrameCount != 90)
        return;

    DestroyTask(taskId);
    ScriptContext_Enable();
}

#undef tFrameCount
