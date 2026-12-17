#include "global.h"
#include "event_data.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "field_tiksi.h"
#include "fieldmap.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "tilesets.h"
#include "constants/field_effects.h"
#include "constants/metatile_labels.h"
#include "constants/songs.h"

// Tiksi's grass is dry (gTileset_General_Tiksi), so on its maps the grass rustle, long grass, etc. load a dry copy of the second general
// field-effect OBJ palette: gold, or brown when the player stands on gTileset_Tiksi's northern sand. The first palette holds no greens. Same
// tag, so everything that looks a palette up by tag keeps working.
static const u16 sFieldEffectPal_Tiksi1[] = INCGFX_U16("graphics/field_effects/palettes/general_1_tiksi.pal", ".gbapal");
static const u16 sFieldEffectPal_TiksiSand1[] = INCGFX_U16("graphics/field_effects/palettes/general_1_tiksi_sand.pal", ".gbapal");
static const struct SpritePalette sSpritePalette_TiksiFieldEffect1 = {sFieldEffectPal_Tiksi1, FLDEFF_PAL_TAG_GENERAL_1};
static const struct SpritePalette sSpritePalette_TiksiSandFieldEffect1 = {sFieldEffectPal_TiksiSand1, FLDEFF_PAL_TAG_GENERAL_1};

bool32 IsTiksiOverworld(void)
{
    return gMapHeader.mapLayout != NULL && gMapHeader.mapLayout->primaryTileset == &gTileset_General_Tiksi;
}

const struct SpritePalette *Tiksi_GetFieldEffectPalette(const struct SpritePalette *palette)
{
    s16 x, y;

    if (palette->tag != FLDEFF_PAL_TAG_GENERAL_1 || !IsTiksiOverworld())
        return palette;
    PlayerGetDestCoords(&x, &y);
    if (gMapHeader.mapLayout->secondaryTileset == &gTileset_Tiksi && MapGridGetMetatileIdAt(x, y) >= NUM_METATILES_IN_PRIMARY)
        return &sSpritePalette_TiksiSandFieldEffect1;
    return &sSpritePalette_TiksiFieldEffect1;
}

// Gavani Path's crystals. Red and blue walls take turns: while one colour is down, the other stands. VAR_GAVANI_CRYSTALS says which, and it
// carries on from room to room. dev_scripts/tiksi/gavani.py checks that nobody can be trapped, so run it after changing a room.
enum
{
    CRYSTALS_RED_DOWN,
    CRYSTALS_MOVING,
    CRYSTALS_BLUE_DOWN,
};

#define CRYSTAL_MOVE_FRAMES 14

#define tTimer data[0]

static void PaintCrystals(u32 state)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;

    for (s32 y = 0; y < layout->height; y++)
    {
        for (s32 x = 0; x < layout->width; x++)
        {
            u32 entry = layout->map[y * layout->width + x];
            u32 metatile = entry & MAPGRID_METATILE_ID_MASK;
            u32 collision = entry & MAPGRID_COLLISION_MASK;

            if (metatile < METATILE_GavaniPath_RedWalls || metatile >= METATILE_GavaniPath_CrystalsEnd)
                continue;
            if (metatile < METATILE_GavaniPath_BlueWalls)
                collision = (state == CRYSTALS_RED_DOWN) ? 0 : MAPGRID_IMPASSABLE;
            else if (metatile < METATILE_GavaniPath_OnlySeen)
                collision = (state == CRYSTALS_BLUE_DOWN) ? 0 : MAPGRID_IMPASSABLE;
            metatile -= (metatile - METATILE_GavaniPath_RedWalls) % 3;
            MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, (metatile + state) | collision);
        }
    }
}

static void Task_MoveCrystals(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    if (++task->tTimer < CRYSTAL_MOVE_FRAMES)
    {
        SetCameraPanning(0, (task->tTimer & 2) ? 1 : -1);
        return;
    }
    PaintCrystals(VarGet(VAR_GAVANI_CRYSTALS) ? CRYSTALS_BLUE_DOWN : CRYSTALS_RED_DOWN);
    DrawWholeMapView();
    SetCameraPanning(0, 0);
    InstallCameraPanAheadCallback();
    DestroyTask(taskId);
    ScriptContext_Enable();
}

#undef tTimer

// When a room loads
void GavaniPath_SetCrystals(void)
{
    PaintCrystals(VarGet(VAR_GAVANI_CRYSTALS) ? CRYSTALS_BLUE_DOWN : CRYSTALS_RED_DOWN);
}

// After VAR_GAVANI_CRYSTALS has changed. Needs a waitstate
void GavaniPath_TouchCrystal(void)
{
    PaintCrystals(CRYSTALS_MOVING);
    DrawWholeMapView();
    PlaySE(SE_M_STRENGTH);
    SetCameraPanningCallback(NULL);
    CreateTask(Task_MoveCrystals, 9);
}
