#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "field_tiksi.h"
#include "fieldmap.h"
#include "overworld.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "tilesets.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
#include "constants/layouts.h"
#include "constants/maps.h"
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
    if ((gMapHeader.mapLayout->secondaryTileset == &gTileset_Tiksi || gMapHeader.mapLayout->secondaryTileset == &gTileset_TiksiDesert || gMapHeader.mapLayout->secondaryTileset == &gTileset_TiksiNorth || gMapHeader.mapLayout->secondaryTileset == &gTileset_DrakeCamp || gMapHeader.mapLayout->secondaryTileset == &gTileset_TiksiSnow)
     && MapGridGetMetatileIdAt(x, y) >= NUM_METATILES_IN_PRIMARY)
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

// Ferrum Shrine's iron boulders. A push sends one sliding until rock or another boulder stops it, a seam of lodestone catches it, or it drops
// into a chasm and fills that square. Dropped boulders are remembered in VAR_TEMP_1 up (one for each boulder, by local id), so leaving a room
// puts them back. Once somebody has walked across, VAR_FERRUM_BRIDGES keeps the column they crossed by, five bits for each room.
// dev_scripts/tiksi/ferrum.py checks that the rooms can be solved and that nobody can be trapped. Its rules must match GetBoulderStep.
#define FERRUM_ROOMS     3
#define FERRUM_BOULDERS  3
#define FERRUM_FILLED    3 // a filled square's metatile comes this many after the empty one's

enum
{
    BOULDER_STUCK,
    BOULDER_MOVED,
    BOULDER_DROPPED,
};

enum
{
    STEP_BLOCKED,
    STEP_FREE,
    STEP_SEAM,
    STEP_CHASM,
};

#define tObjectEventId data[0]
#define tDirection     data[1]
#define tSteps         data[2]
#define tStep          data[3]

static bool32 IsChasm(u32 metatile)
{
    return metatile >= METATILE_FerrumShrine_Chasm && metatile < METATILE_FerrumShrine_Chasm + FERRUM_FILLED;
}

static void FillChasm(s32 x, s32 y)
{
    u32 metatile = MapGridGetMetatileIdAt(x, y);

    if (IsChasm(metatile))
        MapGridSetMetatileIdAt(x, y, metatile + FERRUM_FILLED);
}

static u32 GetBoulderStep(s32 x, s32 y)
{
    u32 metatile = MapGridGetMetatileIdAt(x, y);

    if (GetObjectEventIdByXY(x, y) != OBJECT_EVENTS_COUNT || metatile == METATILE_FerrumShrine_BouldersStop)
        return STEP_BLOCKED;
    if (IsChasm(metatile))
        return STEP_CHASM;
    if (MapGridGetCollisionAt(x, y) != 0)
        return STEP_BLOCKED;
    return (metatile == METATILE_FerrumShrine_Seam) ? STEP_SEAM : STEP_FREE;
}

static void EndPush(u8 taskId, u32 result)
{
    gSpecialVar_Result = result;
    DestroyTask(taskId);
    ScriptContext_Enable();
}

static void Task_PushBoulder(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    struct ObjectEvent *boulder = &gObjectEvents[task->tObjectEventId];
    s16 x, y;

    if (task->tSteps != 0 && !ObjectEventClearHeldMovementIfFinished(boulder))
        return;

    x = boulder->currentCoords.x;
    y = boulder->currentCoords.y;
    if (task->tStep == STEP_CHASM)
    {
        FillChasm(x, y);
        CurrentMapDrawMetatileAt(x, y);
        VarSet(VAR_TEMP_1 + boulder->localId - 1, (x - MAP_OFFSET) | (y - MAP_OFFSET) << 8);
        EndPush(taskId, BOULDER_DROPPED);
        return;
    }

    if (task->tStep != STEP_SEAM)
    {
        MoveCoords(task->tDirection, &x, &y);
        task->tStep = GetBoulderStep(x, y);
        if (task->tStep != STEP_BLOCKED)
        {
            ObjectEventSetHeldMovement(boulder, task->tSteps == 0 ? GetWalkNormalMovementAction(task->tDirection) : GetWalkFastMovementAction(task->tDirection));
            if (task->tSteps++ == 0)
                PlaySE(SE_M_STRENGTH);
            return;
        }
        x = boulder->currentCoords.x;
        y = boulder->currentCoords.y;
    }

    if (task->tSteps != 0)
    {
        PlaySE(SE_M_ROCK_THROW);
        SetObjEventTemplateCoords(boulder->localId, x - MAP_OFFSET, y - MAP_OFFSET);
    }
    EndPush(taskId, task->tSteps != 0 ? BOULDER_MOVED : BOULDER_STUCK);
}

// The boulder just spoken to rolls away from the player. Needs a waitstate. VAR_RESULT: 0 it wouldn't move, 1 it moved, 2 it fell in and the
// script has to remove it
void FerrumShrine_PushBoulder(void)
{
    u8 taskId = CreateTask(Task_PushBoulder, 9);

    gTasks[taskId].tObjectEventId = gSelectedObjectEvent;
    gTasks[taskId].tDirection = gObjectEvents[gPlayerAvatar.objectEventId].facingDirection;
    gTasks[taskId].tSteps = 0;
    gTasks[taskId].tStep = STEP_FREE;
}

#undef tObjectEventId
#undef tDirection
#undef tSteps
#undef tStep

static u32 GetFerrumRoomShift(void)
{
    return (gSaveBlock1Ptr->location.mapNum - MAP_NUM(MAP_FERRUM_SHRINE_ROOM1)) * 5;
}

// The column that was filled when this room was solved, or 0
u16 FerrumShrine_GetBridge(void)
{
    return (VarGet(VAR_FERRUM_BRIDGES) >> GetFerrumRoomShift()) & 31;
}

// When a room loads
void FerrumShrine_FillChasms(void)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 column = FerrumShrine_GetBridge();

    for (s32 i = 0; i < FERRUM_BOULDERS; i++)
    {
        u32 dropped = VarGet(VAR_TEMP_1 + i);

        if (dropped != 0)
            FillChasm((dropped & 0xFF) + MAP_OFFSET, (dropped >> 8) + MAP_OFFSET);
    }
    for (s32 y = 0; column != 0 && y < layout->height; y++)
        FillChasm(column + MAP_OFFSET, y + MAP_OFFSET);
}

// The player is across. Keeps the column that is filled from edge to edge
void FerrumShrine_KeepBridge(void)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;

    if (FerrumShrine_GetBridge() != 0)
        return;
    for (s32 x = 0; x < layout->width; x++)
    {
        u32 empty = 0, filled = 0;

        for (s32 y = 0; y < layout->height; y++)
        {
            u32 metatile = MapGridGetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET);

            if (IsChasm(metatile))
                empty++;
            else if (IsChasm(metatile - FERRUM_FILLED))
                filled++;
        }
        if (filled != 0 && empty == 0)
        {
            VarSet(VAR_FERRUM_BRIDGES, VarGet(VAR_FERRUM_BRIDGES) | x << GetFerrumRoomShift());
            return;
        }
    }
}

// Regolis Shrine's sand. Each sandfall drains into a crack at the foot of its wall and wells up as dunes that bury some of the ways through the
// room. A boulder on the crack shuts it: that fall dries up, its dunes sink, and the ways marked the other way round fill with sand instead.
// Boulders are pushed as with Strength, which the rooms switch on. They don't roll through soft sand. The map's own metatiles say which sand
// belongs to which fall, and leaving a room puts it all back. Once somebody has reached the door at the far end, that room's sand has run out
// for good (VAR_REGOLIS_SAND, a bit for each room). dev_scripts/tiksi/regolis.py checks that the rooms can be solved and that nobody can be
// trapped. Its rules must match these.
#define REGOLIS_DUNE_CELLS 6  // 3 x 2
#define REGOLIS_SAND_FRAMES 28
#define REGOLIS_NO_SAND    (u32)-1

#define tTimer      data[0]
#define tFromScript data[1]

static bool32 IsRegolisRoom(void)
{
    return gMapHeader.mapLayout->secondaryTileset == &gTileset_RegolisShrine && gMapHeader.mapLayoutId != LAYOUT_REGOLIS_SHRINE;
}

static u32 GetRegolisRoomBit(void)
{
    return 1 << (gSaveBlock1Ptr->location.mapNum - MAP_NUM(MAP_REGOLIS_SHRINE_ROOM1));
}

bool8 RegolisShrine_HasSandRunOut(void)
{
    return (VarGet(VAR_REGOLIS_SAND) & GetRegolisRoomBit()) != 0;
}

static bool32 IsBoulderAt(s32 x, s32 y)
{
    for (u32 i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        const struct ObjectEventTemplate *template = &gSaveBlock1Ptr->objectEventTemplates[i];

        if (template->graphicsId == OBJ_EVENT_GFX_PUSHABLE_BOULDER && template->x == x && template->y == y)
            return TRUE;
    }
    return FALSE;
}

// The falls that have dried up, a bit for each
static u32 GetShutCracks(void)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 shut = 0;

    if (RegolisShrine_HasSandRunOut())
        return REGOLIS_NO_SAND;
    for (s32 y = 0; y < layout->height; y++)
    {
        for (s32 x = 0; x < layout->width; x++)
        {
            u32 crack = (layout->map[y * layout->width + x] & MAPGRID_METATILE_ID_MASK) - METATILE_RegolisShrine_Cracks;

            if (crack < METATILE_RegolisShrine_Falls - METATILE_RegolisShrine_Cracks && IsBoulderAt(x, y))
                shut |= 1 << crack;
        }
    }
    return shut;
}

static bool32 IsBuried(u32 dune, u32 shut)
{
    u32 channel = dune / (REGOLIS_DUNE_CELLS * 2);
    bool32 whileShut = (dune / REGOLIS_DUNE_CELLS) & 1;

    return shut != REGOLIS_NO_SAND && ((shut >> channel) & 1) == whileShut;
}

// before: the cracks that were shut until now. The same as `shut` draws everything where it belongs
static void PaintSand(u32 before, u32 shut)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;

    for (s32 y = 0; y < layout->height; y++)
    {
        for (s32 x = 0; x < layout->width; x++)
        {
            u32 metatile = layout->map[y * layout->width + x] & MAPGRID_METATILE_ID_MASK;
            u32 collision = 0;

            if (metatile < METATILE_RegolisShrine_Dunes || metatile >= METATILE_RegolisShrine_Settled)
                continue;
            if (metatile < METATILE_RegolisShrine_Cracks)
            {
                u32 dune = metatile - METATILE_RegolisShrine_Dunes;
                bool32 buried = IsBuried(dune, shut);

                if (IsBuried(dune, before) != buried)
                    metatile = METATILE_RegolisShrine_HalfSunk + dune % REGOLIS_DUNE_CELLS;
                else if (!buried)
                    metatile = METATILE_RegolisShrine_Settled + dune % REGOLIS_DUNE_CELLS;
                collision = buried ? MAPGRID_IMPASSABLE : 0;
            }
            else if (metatile < METATILE_RegolisShrine_Falls)
            {
                if ((shut >> (metatile - METATILE_RegolisShrine_Cracks)) & 1)
                    metatile = METATILE_RegolisShrine_DryCrack;
            }
            else
            {
                collision = MAPGRID_IMPASSABLE;
                if ((shut >> ((metatile - METATILE_RegolisShrine_Falls) / 2)) & 1)
                    metatile = METATILE_RegolisShrine_Wall;
            }
            MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, metatile | collision);
        }
    }
}

static void Task_MoveSand(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    if (++task->tTimer < REGOLIS_SAND_FRAMES)
    {
        SetCameraPanning(0, (task->tTimer & 4) ? 1 : 0);
        return;
    }
    RegolisShrine_SetSand();
    DrawWholeMapView();
    SetCameraPanning(0, 0);
    InstallCameraPanAheadCallback();
    if (task->tFromScript)
    {
        ScriptContext_Enable();
    }
    else
    {
        gPlayerAvatar.preventStep = FALSE;
        UnlockPlayerFieldControls();
    }
    DestroyTask(taskId);
}

static void MoveSand(u32 before, u32 shut, bool32 fromScript)
{
    PaintSand(before, shut);
    DrawWholeMapView();
    PlaySE(SE_M_SAND_TOMB);
    SetCameraPanningCallback(NULL);
    gTasks[CreateTask(Task_MoveSand, 9)].tFromScript = fromScript;
}

#undef tTimer
#undef tFromScript

// When a room loads
void RegolisShrine_SetSand(void)
{
    u32 shut = GetShutCracks();

    PaintSand(shut, shut);
}

// Somebody has reached the far door. Needs a waitstate
void RegolisShrine_LetSandRunOut(void)
{
    u32 before = GetShutCracks();

    VarSet(VAR_REGOLIS_SAND, VarGet(VAR_REGOLIS_SAND) | GetRegolisRoomBit());
    MoveSand(before, REGOLIS_NO_SAND, TRUE);
}

// Boulders don't roll through soft sand, which lies wherever a dune can be and on both sides of a crack
bool32 RegolisShrine_StopsBoulder(s32 x, s32 y)
{
    u32 metatile;

    if (!IsRegolisRoom())
        return FALSE;
    metatile = MapGridGetMetatileIdAt(x, y);
    return (metatile >= METATILE_RegolisShrine_Dunes && metatile < METATILE_RegolisShrine_Cracks)
        || (metatile >= METATILE_RegolisShrine_Settled && metatile < METATILE_RegolisShrine_DryCrack)
        || metatile == METATILE_RegolisShrine_SoftSand;
}

// After every push, in the rooms whose puzzles count on it: Regolis Shrine's, and Mt. Drake 3F's two chambers. The boulder's template keeps its
// place, so it stays there when it's off the screen. Otherwise it would go home behind the player's back and could shut them in.
void Tiksi_BoulderPushed(struct ObjectEvent *boulder)
{
    u32 before, shut;

    if (gMapHeader.mapLayoutId == LAYOUT_MT_DRAKE_3F)
        SetObjEventTemplateCoords(boulder->localId, boulder->currentCoords.x - MAP_OFFSET, boulder->currentCoords.y - MAP_OFFSET);
    if (!IsRegolisRoom())
        return;
    before = GetShutCracks();
    SetObjEventTemplateCoords(boulder->localId, boulder->currentCoords.x - MAP_OFFSET, boulder->currentCoords.y - MAP_OFFSET);
    shut = GetShutCracks();
    if (before == shut)
        return;
    gPlayerAvatar.preventStep = TRUE;
    LockPlayerFieldControls();
    MoveSand(before, shut, FALSE);
}

// Frigo Cave's thin ice. The first step on a square cracks it and the second goes through, into the cave below. Once a pool has cracked all
// over, it sets hard and the icicles beyond it come down, for good (VAR_FRIGO_ICE, a bit for each pool). Until then, leaving the room makes its
// ice whole again. dev_scripts/tiksi/frigo.py proves that the rooms can be solved and that nobody can be trapped. Its rules must match these.
#define FRIGO_POOLS       3
#define FRIGO_CRACK_DELAY 4
#define FRIGO_SHAKE_TIME  24

enum
{
    ICE_START,
    ICE_WAIT,
    ICE_CRACK,
    ICE_BREAK,
    ICE_SHAKE,
};

#define tState data[1] // data[0] is the callback's number
#define tPrevX data[2]
#define tPrevY data[3]
#define tIceX  data[4]
#define tIceY  data[5]
#define tTimer data[6]

static bool32 IsFrigoPoolLeft(u32 pool)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;

    for (s32 y = 0; y < layout->height; y++)
    {
        for (s32 x = 0; x < layout->width; x++)
        {
            if (MapGridGetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET) == METATILE_FrigoCave_ThinIce + pool)
                return TRUE;
        }
    }
    return FALSE;
}

// When a room loads, and when a pool sets
void FrigoCave_SetIce(void)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u32 set = VarGet(VAR_FRIGO_ICE);

    for (s32 y = 0; y < layout->height; y++)
    {
        for (s32 x = 0; x < layout->width; x++)
        {
            u32 metatile = layout->map[y * layout->width + x] & MAPGRID_METATILE_ID_MASK;

            if (metatile >= METATILE_FrigoCave_ThinIce && metatile < METATILE_FrigoCave_ThinIce + FRIGO_POOLS)
            {
                if ((set >> (metatile - METATILE_FrigoCave_ThinIce)) & 1)
                    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, METATILE_FrigoCave_FirmIce);
            }
            else if (metatile >= METATILE_FrigoCave_Icicles && metatile < METATILE_FrigoCave_Shards)
            {
                u32 icicle = metatile - METATILE_FrigoCave_Icicles;

                if ((set >> (icicle / 2)) & 1)
                    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, (icicle & 1) ? METATILE_FrigoCave_Shards : METATILE_FrigoCave_Floor);
            }
        }
    }
}

void FrigoCaveIcePerStepCallback(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s16 x, y;
    u32 metatile;

    switch (tState)
    {
    case ICE_START:
        PlayerGetDestCoords(&tPrevX, &tPrevY);
        tState = ICE_WAIT;
        break;
    case ICE_WAIT:
        PlayerGetDestCoords(&x, &y);
        if (x == tPrevX && y == tPrevY)
            break;
        tPrevX = tIceX = x;
        tPrevY = tIceY = y;
        tTimer = FRIGO_CRACK_DELAY;
        metatile = MapGridGetMetatileIdAt(x, y);
        if (metatile >= METATILE_FrigoCave_ThinIce && metatile < METATILE_FrigoCave_ThinIce + FRIGO_POOLS)
            tState = ICE_CRACK;
        else if (metatile == METATILE_FrigoCave_CrackedIce)
            tState = ICE_BREAK;
        break;
    case ICE_CRACK:
        if (tTimer-- > 0)
            break;
        metatile = MapGridGetMetatileIdAt(tIceX, tIceY);
        MapGridSetMetatileIdAt(tIceX, tIceY, METATILE_FrigoCave_CrackedIce);
        tState = ICE_WAIT;
        if (IsFrigoPoolLeft(metatile - METATILE_FrigoCave_ThinIce))
        {
            PlaySE(SE_ICE_CRACK);
            CurrentMapDrawMetatileAt(tIceX, tIceY);
            break;
        }
        VarSet(VAR_FRIGO_ICE, VarGet(VAR_FRIGO_ICE) | 1 << (metatile - METATILE_FrigoCave_ThinIce));
        FrigoCave_SetIce();
        DrawWholeMapView();
        PlaySE(SE_ICE_STAIRS);
        SetCameraPanningCallback(NULL);
        tTimer = FRIGO_SHAKE_TIME;
        tState = ICE_SHAKE;
        break;
    case ICE_BREAK:
        if (tTimer-- > 0)
            break;
        PlaySE(SE_ICE_BREAK);
        MapGridSetMetatileIdAt(tIceX, tIceY, METATILE_FrigoCave_Hole);
        CurrentMapDrawMetatileAt(tIceX, tIceY);
        VarSet(VAR_ICE_STEP_COUNT, 0); // the room's script takes it from here
        tState = ICE_WAIT;
        break;
    case ICE_SHAKE:
        SetCameraPanning(0, (tTimer & 2) ? 1 : -1);
        if (tTimer-- > 0)
            break;
        SetCameraPanning(0, 0);
        InstallCameraPanAheadCallback();
        tState = ICE_WAIT;
        break;
    }
}

#undef tState
#undef tPrevX
#undef tPrevY
#undef tIceX
#undef tIceY
#undef tTimer
