// Orchid: narrow beams (the Senoko Power Plant, docs/orchid/power_plant.md).
// Also the Night Safari's rope bridges (dev_scripts/night_safari), outdoors over water or dry ground.
// On a beam (MB_BEAM_*) you walk slowly with your arms out. Stand still and after a second you lean, one way and then the other, further each
// time; a step along the beam, or a press against the lean, steadies you. Two seconds of leaning and you fall in: washed away, and back on the
// shore at the end you stepped on from. Indoors you land on the floor below instead. On a windy beam a gust also comes, half a second after you see and hear it, and you press against it.
// The player's movement code (field_player_avatar.c) asks here at each of its steps, so nothing runs while a menu or a script has the controls.
#include "global.h"
#include "beams.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "gpu_regs.h"
#include "main.h"
#include "metatile_behavior.h"
#include "palette.h"
#include "power_plant.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
#include "constants/metatile_behaviors.h"
#include "constants/songs.h"

// which way you lean or fall, as a sign: up the screen or left, down the screen or right
#define AWAY_OR_LEFT  (-1)
#define NEAR_OR_RIGHT 1

// what you do when you stand still. The sign is the side, the size how far. It ends in a fall the way of the last one
static const struct { u8 frames; s8 lean; } sWobble[] =
{
    {60,  0},
    {24, -1},
    {12,  0},
    {24,  1},
    {10,  0},
    {20, -2},
    { 6,  0},
    {26,  3},
};

#define GUST_WARNING     30     // you see and hear it
#define GUST_PUSH        60     // long enough to finish a step (32) and still press against it
#define GUST_CALM_MIN    180
#define GUST_CALM_RANGE  90
#define GUST_FIRST_MIN   50     // crossing takes six steps of 32, so the first always finds you on the way
#define GUST_FIRST_RANGE 50

enum { WIND_CALM, WIND_WARNING, WIND_PUSHING, WIND_BRACED };

static EWRAM_DATA struct
{
    u16 standing;       // frames since you last moved or steadied yourself
    s8 side;            // turns sWobble round, so that a beam up the screen doesn't always start the same way
    u8 shore;           // the way back to the end you stepped on from
    u8 wind;            // WIND_*
    u16 windTimer;
} sBeam = {0};

static const u32 sGustStreak_Gfx[] = INCGFX_U32("graphics/field_effects/pics/gust_streak.png", ".4bpp", "-mwidth 2 -mheight 4");

static const struct SpriteFrameImage sPicTable_GustStreak[] =
{
    overworld_ascending_frames(sGustStreak_Gfx, 2, 4),
};

static const union AnimCmd sAnim_GustStreak[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_FRAME(1, 14),
    ANIMCMD_FRAME(2, 7),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnimTable_GustStreak[] =
{
    sAnim_GustStreak,
};

static void SpriteCB_GustStreak(struct Sprite *sprite);

static const struct SpriteTemplate sSpriteTemplate_GustStreak =
{
    .tileTag = TAG_NONE,
    .paletteTag = FLDEFF_PAL_TAG_GENERAL_0,
    .oam = &gObjectEventBaseOam_16x32,
    .anims = sAnimTable_GustStreak,
    .images = sPicTable_GustStreak,
    .callback = SpriteCB_GustStreak,
};

static void Task_FallOffBeam(u8 taskId);

#define sPlayer (&gObjectEvents[gPlayerAvatar.objectEventId])

// A beam cell at elevation 15 is a bridge over a path (the Night Safari's): a beam only to someone up on the deck, who
// is at BEAM_DECK_ELEVATION (the deck's other cells; its landings are 0). Anyone on the path walks on underneath
bool32 Beams_IsPassingUnder(const struct ObjectEvent *objectEvent, s16 x, s16 y)
{
    return MapGridGetElevationAt(x, y) == 15 && objectEvent->currentElevation != BEAM_DECK_ELEVATION
        && MetatileBehavior_IsBeam(MapGridGetMetatileBehaviorAt(x, y));
}

static u32 GetBeamAt(s16 x, s16 y)
{
    u32 behavior = MapGridGetMetatileBehaviorAt(x, y);

    if (Beams_IsPassingUnder(sPlayer, x, y))
        return MB_NORMAL;

    return MetatileBehavior_IsBeam(behavior) ? behavior : MB_NORMAL;
}

static u32 GetPlayersBeam(void)
{
    return GetBeamAt(sPlayer->currentCoords.x, sPlayer->currentCoords.y);
}

bool32 IsPlayerOnBeam(void)
{
    return GetPlayersBeam() != MB_NORMAL;
}

static bool32 IsAlongBeam(u32 beam, enum Direction direction)
{
    if (direction == DIR_NORTH || direction == DIR_SOUTH)
        return beam == MB_BEAM_UP_DOWN;
    else
        return beam != MB_BEAM_UP_DOWN;
}

static void SetPlayerSprite(u32 state)
{
    u32 graphicsId = GetPlayerAvatarGraphicsIdByStateId(state);

    if (sPlayer->graphicsId != graphicsId)
        ObjectEventSetGraphicsId(sPlayer, graphicsId);
}

static void SetSway(u32 beam, s32 lean)
{
    struct Sprite *sprite = &gSprites[gPlayerAvatar.spriteId];
    s32 sway = (lean > 1) ? lean - 1 : (lean < -1) ? lean + 1 : 0;

    sprite->x2 = (beam == MB_BEAM_UP_DOWN) ? sway : 0;
    sprite->y2 = (beam == MB_BEAM_UP_DOWN) ? 0 : sway;
}

// the frames are in pairs, one for each way you can face: left or away, then right or near
static void Lean(u32 beam, s32 lean)
{
    struct Sprite *sprite = &gSprites[gPlayerAvatar.spriteId];

    SetSway(beam, lean);
    if (lean == 0)
    {
        PlayerFaceDirection(sPlayer->facingDirection);
        return;
    }
    StartSpriteAnimIfDifferent(sprite, ANIM_BALANCE_LEAN_SOUTH_LEFT + (sPlayer->facingDirection - DIR_SOUTH) * 2 + (lean > 0));
    sprite->animPaused = FALSE;
}

static void SteadyYourself(void)
{
    sBeam.standing = 0;
    sBeam.side = (Random() % 2) ? 1 : -1;
}

// -1, 1, or 0 for neither: the keys that lean you across the beam
static s32 GetPressAcross(u32 beam, u16 heldKeys)
{
    u32 away = (beam == MB_BEAM_UP_DOWN) ? DPAD_LEFT : DPAD_UP;
    u32 near = (beam == MB_BEAM_UP_DOWN) ? DPAD_RIGHT : DPAD_DOWN;

    if (heldKeys & away)
        return AWAY_OR_LEFT;
    if (heldKeys & near)
        return NEAR_OR_RIGHT;
    return 0;
}

#define tState data[0]
#define tTimer data[1]
#define tSide  data[2]
#define tDrop  data[3]
#define tBeam  data[4]
#define tBelow data[5] // there is a floor down there, not water

static void FallOffBeam(u32 beam, s32 side)
{
    u32 taskId = CreateTask(Task_FallOffBeam, 10);

    LockPlayerFieldControls();
    gTasks[taskId].tSide = side;
    gTasks[taskId].tBeam = beam;
}

// ---- the wind

static void SpriteCB_GustStreak(struct Sprite *sprite)
{
    sprite->x += 1;
    sprite->y += 5;
    if (sprite->animEnded)
        FieldEffectFreeGraphicsResources(sprite);
}

static void CreateGustStreak(void)
{
    u32 spriteId;

    FieldEffect_LoadFadedPalette((struct SpritePalette *)&gSpritePalette_GeneralFieldEffect0, COLOR_MAP_DARK_CONTRAST);
    spriteId = CreateSprite(&sSpriteTemplate_GustStreak, Random() % (DISPLAY_WIDTH + 16) - 16, Random() % 100 - 20, 0);
    if (spriteId != MAX_SPRITES)
        gSprites[spriteId].oam.priority = 1;
}

static void SetWind(u32 wind, u32 timer)
{
    sBeam.wind = wind;
    sBeam.windTimer = timer;
}

// every frame you have the controls, in the middle of a step too. TRUE if it has just blown you off
bool32 Beams_UpdateWind(void)
{
    if (GetPlayersBeam() != MB_BEAM_ACROSS_WINDY)
        return FALSE;

    if (sBeam.wind != WIND_CALM && sBeam.windTimer % 4 == 0)
        CreateGustStreak();

    if (sBeam.windTimer != 0)
    {
        sBeam.windTimer--;
        return FALSE;
    }

    switch (sBeam.wind)
    {
    case WIND_CALM:
        PlayGustSE(GUST_WARNING + GUST_PUSH, 3);
        SetWind(WIND_WARNING, GUST_WARNING);
        break;
    case WIND_WARNING:
        SteadyYourself();
        SetWind(WIND_PUSHING, GUST_PUSH);
        break;
    case WIND_PUSHING:
        SetWind(WIND_CALM, GUST_CALM_MIN);
        FallOffBeam(MB_BEAM_ACROSS_WINDY, NEAR_OR_RIGHT);
        return TRUE;
    case WIND_BRACED:
        SteadyYourself();
        SetWind(WIND_CALM, GUST_CALM_MIN + Random() % GUST_CALM_RANGE);
        break;
    }
    return FALSE;
}

// the gust comes from the top of the screen. You can't walk until you've pressed against it and it has passed
static bool32 TryStandInWind(u32 beam, u16 heldKeys)
{
    if (beam != MB_BEAM_ACROSS_WINDY || sBeam.wind < WIND_PUSHING)
        return FALSE;

    if (GetPressAcross(beam, heldKeys) == AWAY_OR_LEFT)
        sBeam.wind = WIND_BRACED;

    if (sBeam.wind == WIND_BRACED)
        Lean(beam, AWAY_OR_LEFT);
    else
        Lean(beam, NEAR_OR_RIGHT * (1 + (GUST_PUSH - sBeam.windTimer) / 15));
    return TRUE;
}

// ---- standing and walking

// Called whenever the player stands between two steps. TRUE if the press, or the lack of one, has been dealt with here;
// FALSE to walk or turn along the beam as usual
bool32 Beams_TryStandOnBeam(enum Direction direction, u16 heldKeys)
{
    u32 i, beam = GetPlayersBeam();
    s32 press, lean, frames;

    if (beam == MB_NORMAL)
    {
        if (sPlayer->graphicsId == GetPlayerAvatarGraphicsIdByStateId(PLAYER_AVATAR_STATE_BALANCING))
            SetPlayerSprite(PLAYER_AVATAR_STATE_NORMAL);
        return FALSE;
    }

    SetPlayerSprite(PLAYER_AVATAR_STATE_BALANCING);
    if (TryStandInWind(beam, heldKeys))
    {
        gPlayerAvatar.runningState = NOT_MOVING;
        return TRUE;
    }
    if (direction != DIR_NONE && IsAlongBeam(beam, direction))
    {
        SteadyYourself();
        SetSway(beam, 0);
        return FALSE;
    }

    gPlayerAvatar.runningState = NOT_MOVING;
    frames = sBeam.standing++;
    for (i = 0; i < ARRAY_COUNT(sWobble) && frames >= sWobble[i].frames; i++)
        frames -= sWobble[i].frames;

    // on a beam across the screen the last lean is always towards the camera, where there's room to see the fall
    lean = sWobble[min(i, ARRAY_COUNT(sWobble) - 1)].lean;
    if (beam == MB_BEAM_UP_DOWN && sBeam.side < 0)
        lean = -lean;

    if (i == ARRAY_COUNT(sWobble))
    {
        FallOffBeam(beam, lean < 0 ? AWAY_OR_LEFT : NEAR_OR_RIGHT);
        return TRUE;
    }

    press = GetPressAcross(beam, heldKeys);
    if (press != 0 && press * lean <= 0)
    {
        SteadyYourself();
        lean = 0;
    }
    Lean(beam, lean);
    return TRUE;
}

// A step on to, along or off a beam, at the slow walk and never a run. The way is already known to be clear
bool32 Beams_TryWalkOnBeam(enum Direction direction)
{
    s16 x = sPlayer->currentCoords.x;
    s16 y = sPlayer->currentCoords.y;
    u32 from = GetBeamAt(x, y), to;

    MoveCoords(direction, &x, &y);
    to = GetBeamAt(x, y);
    if (from == MB_NORMAL && to == MB_NORMAL)
        return FALSE;

    if (from == MB_NORMAL)
    {
        sBeam.shore = GetOppositeDirection(direction);
        SteadyYourself();
        SetWind(WIND_CALM, GUST_FIRST_MIN + Random() % GUST_FIRST_RANGE);
    }
    SetPlayerSprite(to == MB_NORMAL ? PLAYER_AVATAR_STATE_NORMAL : PLAYER_AVATAR_STATE_BALANCING);
    PlayerSetAnimId(GetWalkSlowMovementAction(direction), COPY_MOVE_WALK);
    return TRUE;
}

// ---- falling in

#define FALL_FRAMES 22
#define BELOW_DROP  20 // pixels further, when there is a floor to land on
#define RIPPLE_FRAME 24

enum { FALL_START, FALL_DROP, FALL_SPLASH, FALL_FADE_OUT, FALL_TO_SHORE, FALL_WAIT, FALL_FADE_IN };

static void StartSplash(s16 x, s16 y)
{
    gFieldEffectArguments[0] = x;
    gFieldEffectArguments[1] = y;
    gFieldEffectArguments[2] = sPlayer->previousElevation;
    gFieldEffectArguments[3] = gSprites[gPlayerAvatar.spriteId].oam.priority;
    FieldEffectStart(FLDEFF_JUMP_BIG_SPLASH);
}

// unlike the splash, this one wants the place on the screen
static void StartRipple(struct Sprite *sprite)
{
    gFieldEffectArguments[0] = sprite->x + sprite->x2;
    gFieldEffectArguments[1] = sprite->y + sprite->y2 + 10;
    gFieldEffectArguments[2] = 151;
    gFieldEffectArguments[3] = 3;
    FieldEffectStart(FLDEFF_RIPPLE);
}

static void Task_FallOffBeam(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    struct ObjectEvent *player = sPlayer;
    struct Sprite *sprite = &gSprites[gPlayerAvatar.spriteId];
    bool32 upDown = (task->tBeam == MB_BEAM_UP_DOWN);
    s16 x = player->currentCoords.x;
    s16 y = player->currentCoords.y;

    // where you come down: beside the beam, or a square lower if that's the foot of a quay
    if (upDown)
    {
        x += task->tSide;
        if (!MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(x, y)))
            y++;
    }
    else
    {
        y += task->tSide;
    }

    switch (task->tState)
    {
    case FALL_START:
        ObjectEventClearHeldMovementIfActive(player);
        SetPlayerSprite(PLAYER_AVATAR_STATE_BALANCING);
        StartSpriteAnim(sprite, ANIM_BALANCE_FALL);
        sprite->animPaused = FALSE;
        PlaySE(SE_LEDGE);
        task->tBelow = PowerPlant_SetFloorBelow(x - MAP_OFFSET, y - MAP_OFFSET);
        task->tDrop = (y - player->currentCoords.y) * 16 + (upDown ? 4 : 0) + (task->tBelow ? BELOW_DROP : 0);
        task->tTimer = 0;
        task->tState++;
        break;
    case FALL_DROP:
        task->tTimer++;
        sprite->x2 = upDown ? task->tSide * 16 * task->tTimer / FALL_FRAMES : 0;
        // a straight line down, with the hop of a jump on top of it
        sprite->y2 = task->tDrop * task->tTimer / FALL_FRAMES - task->tTimer * (FALL_FRAMES - task->tTimer) / 9;
        if (task->tTimer == FALL_FRAMES)
        {
            player->invisible = TRUE;
            if (task->tBelow)
            {
                DoFallWarp();
                DestroyTask(taskId);
                return;
            }
            // outdoors over dry ground (the Night Safari's rope bridges) you land with a thud, and nothing ripples
            if (MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(x, y)))
            {
                PlaySE(SE_M_DIVE);
                StartSplash(x, y);
                task->tTimer = 0;
            }
            else
            {
                PlaySE(SE_M_STRENGTH);
                task->tTimer = RIPPLE_FRAME;
            }
            task->tState++;
        }
        break;
    case FALL_SPLASH:
        if (++task->tTimer == RIPPLE_FRAME)
        {
            StartRipple(sprite);
        }
        else if (task->tTimer == 50)
        {
            // the hardware fade, because a palette fade on the same map darkens it at night
            FadeScreenHardware(FADE_TO_BLACK, 0);
            task->tState++;
        }
        break;
    case FALL_FADE_OUT:
        if (gPaletteFade.active)
            break;
        sprite->x2 = 0;
        sprite->y2 = 0;
        // a game loaded on a beam has forgotten which end you came from
        if (sBeam.shore == DIR_NONE || !IsAlongBeam(task->tBeam, sBeam.shore))
            sBeam.shore = GetOppositeDirection(player->facingDirection);
        task->tState++;
        // fall through
    case FALL_TO_SHORE:
        // the sea carries you along the beam in the dark, so the camera and everyone else on the map keep up by themselves
        if (ObjectEventIsMovementOverridden(player) && !ObjectEventClearHeldMovementIfFinished(player))
            break;
        if (IsPlayerOnBeam())
        {
            ObjectEventSetHeldMovement(player, GetWalkFasterMovementAction(sBeam.shore));
            break;
        }
        SetPlayerSprite(PLAYER_AVATAR_STATE_NORMAL);
        ObjectEventSetHeldMovement(player, GetFaceDirectionMovementAction(GetOppositeDirection(sBeam.shore)));
        task->tTimer = 0;
        task->tState++;
        break;
    case FALL_WAIT:
        if (++task->tTimer < 30 || !ObjectEventClearHeldMovementIfFinished(player))
            break;
        player->invisible = FALSE;
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(0, 0));
        FadeScreenHardware(FADE_FROM_BLACK, 0);
        task->tState++;
        break;
    case FALL_FADE_IN:
        if (gPaletteFade.active)
            break;
        SteadyYourself();
        UnlockPlayerFieldControls();
        DestroyTask(taskId);
        break;
    }
}
