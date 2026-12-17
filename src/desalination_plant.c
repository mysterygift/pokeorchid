#include "global.h"
#include "desalination_plant.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "script.h"
#include "sprite.h"
#include "task.h"
#include "tilesets.h"
#include "constants/power_plant.h"
#include "constants/desalination_plant.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/map_groups.h"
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
    return FlagGet(FLAG_POWER_PLANT_SAVED) || VarGet(VAR_POWER_PLANT_STORY) >= POWER_PLANT_BANG;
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

static void InkaCity_LoadWindowPalettes(const struct MapLayout *mapLayout, bool8 skipFaded)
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

// ---- The boiler hall ----

// Its light is a tint over everything, like the time of day outside, so the hall counts as a map with natural light (MapHasNaturalLight)
// and UpdateTimeOfDay takes the tint from here. Once Boiler 2 is lit, its own palette is left out of the tint (TimeMixPalettes)
#define BOILER_2_PAL 11
#define TAG_STEAM (0x116E | BLEND_IMMUNE_FLAG)

static EWRAM_DATA u8 sBoilerHallLight = BOILER_HALL_LOW;

static const struct BlendSettings sBoilerHallTints[] =
{
    [BOILER_HALL_LOW] = {.blendColor = 0xE1B8A9, .isTint = TRUE, .coeff = 10}, // blue, green, red
    [BOILER_HALL_RED] = {.blendColor = 0x7180EB, .isTint = TRUE, .coeff = 10},
};

bool32 BoilerHall_HasOwnLight(void)
{
    return gMapHeader.mapLayout != NULL && gMapHeader.mapLayout->secondaryTileset == &gTileset_DesalinationBoiler;
}

void BoilerHall_GetLight(struct TimeBlendSettings *blend)
{
    if (!BoilerHall_HasOwnLight())
        return;
    blend->startBlend = blend->endBlend = sBoilerHallTints[sBoilerHallLight];
    blend->weight = blend->altWeight = 256;
}

// The palettes that light the room instead of being lit by it
u32 BoilerHall_GetGlowingPalettes(void)
{
    return (sBoilerHallLight == BOILER_HALL_RED && BoilerHall_HasOwnLight()) ? 1 << BOILER_2_PAL : 0;
}

static void LoadBoiler2Palette(void)
{
    if (BoilerHall_GetGlowingPalettes())
        CpuCopy16(sBoiler2Hot, &gPlttBufferUnfaded[BG_PLTT_ID(BOILER_2_PAL)], PLTT_SIZE_4BPP);
}

static void ChangeSquares(const struct BoilerHallSquare *squares, u32 count)
{
    for (u32 i = 0; i < count; i++)
        MapGridSetMetatileEntryAt(squares[i].x + MAP_OFFSET, squares[i].y + MAP_OFFSET, squares[i].block);
    DrawWholeMapView();
}

// VAR_0x8004: BOILER_HALL_*. Red is for the scene after the battle only, and is never saved
void BoilerHall_SetLight(struct ScriptContext *ctx)
{
    sBoilerHallLight = gSpecialVar_0x8004;
    if (sBoilerHallLight != BOILER_HALL_RED)
        return;
    LoadBoiler2Palette();
    ChangeSquares(sBoiler2Lit, ARRAY_COUNT(sBoiler2Lit));
    UpdateTimeOfDay(TRUE);
    UpdatePalettesWithTime(PALETTES_ALL);
}

void BoilerHall_DropRubble(struct ScriptContext *ctx)
{
    ChangeSquares(sBoilerHallRubble, ARRAY_COUNT(sBoilerHallRubble));
}

// A cloud from the battle moves, in whites
static const u32 sSteamGfx[] = INCGFX_U32("graphics/battle_anims/sprites/pink_cloud.png", ".4bpp");

static const u16 sSteamPal[16] =
{
    0, RGB_WHITE, RGB2(29, 29, 31), RGB2(27, 28, 30), RGB2(25, 26, 29), RGB2(23, 24, 28), RGB2(21, 22, 27),
    RGB2(19, 20, 26), RGB2(18, 19, 25), RGB2(16, 17, 24),
};

static const struct SpritePalette sSpritePalette_Steam = {sSteamPal, TAG_STEAM};

static const struct OamData sOam_Steam =
{
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 1,
};

static const struct SpriteFrameImage sPicTable_Steam[] = {obj_frame_tiles(sSteamGfx)};

static const union AnimCmd sAnim_Steam[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_Steam[] = {sAnim_Steam};

// it comes out small, swells, and is gone
static const union AffineAnimCmd sAffineAnim_Steam[] =
{
    AFFINEANIMCMD_FRAME(64, 64, 0, 0),
    AFFINEANIMCMD_FRAME(12, 12, 0, 16),
    AFFINEANIMCMD_FRAME(3, 3, 0, 24),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sAffineAnims_Steam[] = {sAffineAnim_Steam};

static void SpriteCB_Steam(struct Sprite *sprite);

static const struct SpriteTemplate sSpriteTemplate_Steam =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_STEAM,
    .oam = &sOam_Steam,
    .anims = sAnims_Steam,
    .images = sPicTable_Steam,
    .affineAnims = sAffineAnims_Steam,
    .callback = SpriteCB_Steam,
};

static const struct Coords8 sSteamVents[] = {{14, 9}, {6, 9}, {16, 13}, {19, 9}, {2, 10}, {14, 2}, {13, 11}, {5, 13}, {18, 12}, {7, 12}};

static void SpriteCB_Steam(struct Sprite *sprite)
{
    u32 age = sprite->data[0]++;

    if (age % 2 == 0)
        sprite->y2--;
    if (age >= 26) // thinning out
        sprite->invisible = age & 1;
    if (age >= 40)
    {
        FreeOamMatrix(sprite->oam.matrixNum);
        DestroySprite(sprite);
    }
}

#define tTimer data[0]
#define tNext  data[1]

static void Task_Steam(u8 taskId)
{
    s16 x, y, *data = gTasks[taskId].data;
    u32 spriteId;

    if (tTimer++ % 9 != 0)
        return;
    x = sSteamVents[tNext].x + MAP_OFFSET;
    y = sSteamVents[tNext].y + MAP_OFFSET;
    tNext = (tNext + 3) % ARRAY_COUNT(sSteamVents);
    SetSpritePosToOffsetMapCoords(&x, &y, 8, 4);
    spriteId = CreateSpriteAtEnd(&sSpriteTemplate_Steam, x, y, 0);
    if (spriteId != MAX_SPRITES)
        gSprites[spriteId].coordOffsetEnabled = TRUE;
}

#undef tTimer
#undef tNext

// It goes on until the map is left
void BoilerHall_StartSteam(struct ScriptContext *ctx)
{
    LoadSpritePalette(&sSpritePalette_Steam);
    CreateTask(Task_Steam, 80);
}

// The screen is white already, and stays white until the forecourt is there
void BoilerHall_LeaveInWhite(struct ScriptContext *ctx)
{
    SetWarpDestination(MAP_GROUP(MAP_DESALINATION_PLANT), MAP_NUM(MAP_DESALINATION_PLANT), WARP_ID_NONE, 22, 34);
    WarpIntoMap();
    gFieldCallback = FieldCB_WarpExitFadeFromWhite;
    SetMainCallback2(CB2_LoadMap);
}

void DesalinationPlant_SendEverybodyHome(struct ScriptContext *ctx)
{
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && gObjectEvents[i].localId < OBJ_EVENT_ID_NPC_FOLLOWER)
            RemoveObjectEvent(&gObjectEvents[i]);
    }
}

// After a map's palettes are loaded. skipFaded: only into the unfaded buffer, when walking in from next door
void DesalinationPlant_LoadPalettes(const struct MapLayout *mapLayout, bool8 skipFaded)
{
    InkaCity_LoadWindowPalettes(mapLayout, skipFaded);
    LoadBoiler2Palette();
}
