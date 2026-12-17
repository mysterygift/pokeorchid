#include "global.h"
#include "desalination_plant.h"
#include "event_data.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "overworld.h"
#include "palette.h"
#include "script.h"
#include "tilesets.h"
#include "constants/flags.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/vars.h"
#include "constants/weather.h"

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
