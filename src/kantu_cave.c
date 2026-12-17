// Orchid: Kantu Cave's heaters (docs/orchid/water_plant.md, W5). Bit n of VAR_KANTU_CAVE_HEATERS is 1 when heater n is off:
// 0 to 3 in the Melt Hall, 4 in the Galleries, 5 in the Spring. dev_scripts/water_plant/install_cave.py writes what each one changes.
#include "global.h"
#include "event_data.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "script.h"
#include "constants/layouts.h"
#include "constants/vars.h"
#include "data/kantu_cave.h"

#define MELT_HALL_HEATERS 0xF

static const struct KantuCaveSquare *GetSquares(u32 *count)
{
    switch (gMapHeader.mapLayoutId)
    {
    case LAYOUT_KANTU_CAVE_GALLERIES:
        *count = ARRAY_COUNT(sKantuCaveGalleries);
        return sKantuCaveGalleries;
    case LAYOUT_KANTU_CAVE_MELT_HALL:
        *count = ARRAY_COUNT(sKantuCaveMeltHall);
        return sKantuCaveMeltHall;
    case LAYOUT_KANTU_CAVE_SPRING:
        *count = ARRAY_COUNT(sKantuCaveSpring);
        return sKantuCaveSpring;
    }
    *count = 0;
    return NULL;
}

static bool32 IsOff(u32 bit)
{
    u32 heaters = VarGet(VAR_KANTU_CAVE_HEATERS);

    if (bit == KANTU_CAVE_ALL_OFF)
        return (heaters & MELT_HALL_HEATERS) == MELT_HALL_HEATERS;
    return (heaters >> bit) & 1;
}

static void SetSquares(void)
{
    u32 count;
    const struct KantuCaveSquare *squares = GetSquares(&count);

    for (u32 i = 0; i < count; i++)
        MapGridSetMetatileEntryAt(squares[i].x + MAP_OFFSET, squares[i].y + MAP_OFFSET, IsOff(squares[i].bit) ? squares[i].off : squares[i].on);
}

// ON_LOAD: the room as its heaters left it
void KantuCave_DrawHeaters(struct ScriptContext *ctx)
{
    SetSquares();
}

// VAR_0x8004: the heater. VAR_RESULT: TRUE if it's off
void KantuCave_IsHeaterOff(struct ScriptContext *ctx)
{
    gSpecialVar_Result = IsOff(gSpecialVar_0x8004);
}

// VAR_0x8004: the heater, which is turned off if it's on and on if it's off
void KantuCave_SwitchHeater(struct ScriptContext *ctx)
{
    VarSet(VAR_KANTU_CAVE_HEATERS, VarGet(VAR_KANTU_CAVE_HEATERS) ^ (1 << gSpecialVar_0x8004));
    SetSquares();
    DrawWholeMapView();
}
