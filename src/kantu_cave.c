// Orchid: Kantu Cave's heaters (docs/orchid/water_plant.md, W5). Bit n of VAR_KANTU_CAVE_HEATERS is 1 when heater n is off:
// 0 to 3 in the Melt Hall, 4 in the Galleries, 5 in the Spring. dev_scripts/water_plant/install_cave.py writes what each one changes.
#include "global.h"
#include "event_data.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "kantu_cave.h"
#include "overworld.h"
#include "palette.h"
#include "script.h"
#include "constants/layouts.h"
#include "constants/rgb.h"
#include "constants/vars.h"
#include "data/kantu_cave.h"

#define MELT_HALL_HEATERS 0xF
#define SPRING_HEATER     5
#define HEATER_PAL        12 // the heaters have a palette of their own, which the red light leaves as it is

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

// ---- The Spring's light (W6) ----

// While its heater is on, the Spring is lit red: every colour goes by its brightness to a ramp from plum through crimson to orange, as sheet 9
// draws it (cave.py's red()). People take less of it. The room counts as a map with natural light (MapHasNaturalLight), so the
// game's own time-of-day mixing (TimeMixPalettes) calls KantuCave_MixLight instead of tinting. Once the heater is off, the room is its own blue
static const u16 sRedLight[32] =
{
    RGB(2, 1, 4), RGB(3, 1, 4), RGB(3, 1, 4), RGB(4, 1, 4),
    RGB(4, 2, 5), RGB(5, 2, 5), RGB(5, 2, 5), RGB(6, 2, 5),
    RGB(6, 2, 6), RGB(7, 2, 6), RGB(7, 2, 6), RGB(8, 3, 7),
    RGB(8, 3, 7), RGB(9, 3, 7), RGB(10, 3, 7), RGB(11, 3, 7),
    RGB(12, 4, 7), RGB(13, 4, 7), RGB(14, 5, 7), RGB(15, 5, 7),
    RGB(15, 5, 7), RGB(16, 6, 7), RGB(17, 6, 7), RGB(19, 7, 8),
    RGB(21, 9, 8), RGB(23, 10, 8), RGB(25, 12, 8), RGB(27, 13, 8),
    RGB(28, 16, 10), RGB(29, 19, 13), RGB(30, 22, 15), RGB(31, 26, 18),
};

#define PEOPLE_RED 7 // of 16

bool32 KantuCave_HasOwnLight(void)
{
    return gMapHeader.mapLayoutId == LAYOUT_KANTU_CAVE_SPRING && !IsOff(SPRING_HEATER);
}

static u16 Red(u16 color, bool32 person)
{
    s32 r = GET_R(color), g = GET_G(color), b = GET_B(color);
    u16 lit = sRedLight[(r * 3 + g * 4 + b) / 8];

    if (!person)
        return lit;
    r += ((GET_R(lit) - r) * PEOPLE_RED) / 16;
    g += ((GET_G(lit) - g) * PEOPLE_RED) / 16;
    b += ((GET_B(lit) - b) * PEOPLE_RED) / 16;
    return RGB(r, g, b);
}

// Called by TimeMixPalettes with what it was given: TRUE if it has lit them, so they aren't tinted as well
bool32 KantuCave_MixLight(u32 palettes, const u16 *src, u16 *dst)
{
    if (!KantuCave_HasOwnLight())
        return FALSE;
    for (; palettes; palettes >>= 1, src += 16, dst += 16)
    {
        bool32 person = src >= &gPlttBufferUnfaded[OBJ_PLTT_OFFSET];

        if (!(palettes & 1))
            continue;
        if (src == &gPlttBufferUnfaded[BG_PLTT_ID(HEATER_PAL)])
        {
            CpuCopy16(src, dst, PLTT_SIZE_4BPP);
            continue;
        }
        dst[0] = src[0];
        for (u32 i = 1; i < 16; i++)
            dst[i] = Red(src[i] & 0x7FFF, person);
    }
    return TRUE;
}

// The Spring's heater goes off for good, and the room is blue again. Its own colours, with no light over them
void KantuCave_PutOutLight(struct ScriptContext *ctx)
{
    VarSet(VAR_KANTU_CAVE_HEATERS, VarGet(VAR_KANTU_CAVE_HEATERS) | (1 << SPRING_HEATER));
    SetSquares();
    DrawWholeMapView();
    CpuCopy16(gPlttBufferUnfaded, gPlttBufferFaded, PLTT_SIZE);
}

// VAR_RESULT: how many of the five heaters before the Spring are off, for Courtney
void KantuCave_CountHeatersOff(struct ScriptContext *ctx)
{
    u32 heaters = VarGet(VAR_KANTU_CAVE_HEATERS), count = 0;

    for (u32 i = 0; i < SPRING_HEATER; i++)
        count += (heaters >> i) & 1;
    gSpecialVar_Result = count;
}
