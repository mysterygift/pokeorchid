// Orchid G11: Drake Base Camp's climbing race. The player climbs the practice wall against Bram's old Sneasler.
//
// The clock is the frame counter, kept in EWRAM, so a race never survives a reset or a reload: after Continue there is
// simply no race on. The Sneasler climbs her own lane by a fixed timetable (src/data/climb_race.h, written by
// dev_scripts/tiksi_race/wall.py), driven from a task rather than applymovement, because the player's climbs freeze
// every other object and any release stops scripted movement. The task unfreezes her each frame, and if a menu resets
// the tasks, ON_RESUME puts her back where the timetable says she is. The result comes from the clock alone.
#include "global.h"
#include "climb_race.h"
#include "fieldmap.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "main.h"
#include "script.h"
#include "string_util.h"
#include "sprite.h"
#include "task.h"
#include "constants/characters.h"
#include "constants/event_object_movement.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"

#include "data/climb_race.h"

extern const u8 DrakeBaseCamp_PracticeWall_EventScript_Finish[];

#define RACER LOCALID_PRACTICE_WALL_SNEASLER

struct ClimbRace
{
    bool8 on;
    bool8 finished;     // the player has topped out; the clock is stopped at `time`
    bool8 pending;      // put her at `pendingCell` once her sprite is back
    u8 tier;
    u8 step;
    u8 pendingCell;
    u8 pendingFacing;
    u32 start;
    u32 time;
};

static EWRAM_DATA struct ClimbRace sRace = {0};

static void Task_ClimbRaceRacer(u8 taskId);

static bool32 OnWall(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_DRAKE_BASE_CAMP_PRACTICE_WALL)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_DRAKE_BASE_CAMP_PRACTICE_WALL);
}

static struct ObjectEvent *GetRacer(void)
{
    u8 objId;
    if (TryGetObjectEventIdByLocalIdAndMap(RACER, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &objId))
        return NULL;
    return &gObjectEvents[objId];
}

static u32 Elapsed(void)
{
    return gMain.vblankCounter2 - sRace.start;
}

static void PutRacer(u32 cell, enum Direction facing)
{
    struct ObjectEvent *racer = GetRacer();
    if (racer == NULL)
        return;
    ObjectEventClearHeldMovementIfActive(racer);
    UnfreezeObjectEvent(racer);
    MoveObjectEventToMapCoords(racer, sRacerPath[cell][0] + MAP_OFFSET, sRacerPath[cell][1] + MAP_OFFSET);
    ObjectEventTurn(racer, facing);
}

static void StartRacerTask(void)
{
    if (!FuncIsActiveTask(Task_ClimbRaceRacer))
        CreateTask(Task_ClimbRaceRacer, 80);
}

// gSpecialVar_0x8004: 0 for Bram's time, 1 for her best
void ClimbRace_Start(void)
{
    sRace.on = TRUE;
    sRace.finished = FALSE;
    sRace.tier = gSpecialVar_0x8004 ? 1 : 0;
    sRace.step = 0;
    sRace.time = 0;
    sRace.start = gMain.vblankCounter2;
    sRace.pending = FALSE;
    PutRacer(0, DIR_NORTH);
    StartRacerTask();
}

void ClimbRace_Cancel(void)
{
    sRace.on = FALSE;
    sRace.finished = FALSE;
}

bool8 ClimbRace_IsRunning(void)
{
    return sRace.on && !sRace.finished && OnWall();
}

u16 ClimbRace_IsOn(void)
{
    return ClimbRace_IsRunning();
}

// Where the timetable says she is now: the task puts her there as soon as her sprite is there to move.
static void CatchUp(void)
{
    u32 i, climbed, elapsed = Elapsed();

    for (i = 0, climbed = 0; i < CLIMB_RACE_ACTIONS && sRacerActions[sRace.tier][i].time <= elapsed; i++)
    {
        if (sRacerActions[sRace.tier][i].action == MOVEMENT_ACTION_WALK_NORMAL_UP)
            climbed++;
    }
    sRace.step = i;
    sRace.pendingCell = climbed;
    sRace.pendingFacing = climbed == CLIMB_RACE_STEPS ? DIR_SOUTH : DIR_NORTH;
    sRace.pending = TRUE;
}

// ON_RESUME: menus and reloads reset the tasks, so start hers again, from where the timetable has got to. Her sprite
// isn't made again until after ON_RESUME, so the task puts her there on its first frame. With no race on (after
// Continue, say), she goes back to the foot of her lane.
void ClimbRace_Resume(void)
{
    if (!OnWall())
    {
        sRace.on = FALSE;
        return;
    }
    if (!sRace.on || sRace.finished)
    {
        sRace.on = FALSE;
        sRace.pendingCell = 0;
        sRace.pendingFacing = DIR_NORTH;
        sRace.pending = TRUE;
    }
    else
    {
        CatchUp();
    }
    StartRacerTask();
}

// From the end of every climb (field_effect.c). Topping out on the last pitch stops the clock.
void ClimbRace_OnClimbEnd(void)
{
    if (!ClimbRace_IsRunning())
        return;
    if (gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.y - MAP_OFFSET != CLIMB_RACE_TOP_ROW)
        return;
    sRace.time = Elapsed();
    sRace.finished = TRUE;
    ScriptContext_SetupScript(DrakeBaseCamp_PracticeWall_EventScript_Finish);
}

static void BufferSeconds(u8 *dest, u32 frames)
{
    // the GBA draws 59.7275 frames a second
    u32 tenths = frames * 10000 / 59727;
    if (tenths > 9999)
        tenths = 9999;
    dest = ConvertIntToDecimalStringN(dest, tenths / 10, STR_CONV_MODE_LEFT_ALIGN, 3);
    *dest++ = CHAR_PERIOD;
    ConvertIntToDecimalStringN(dest, tenths % 10, STR_CONV_MODE_LEFT_ALIGN, 1);
}

// After the finish: TRUE if the player beat her. STR_VAR_1 is the player's time and STR_VAR_2 hers, in seconds.
u16 ClimbRace_Result(void)
{
    u32 hers = sRacerFinish[sRace.tier];
    bool32 won = sRace.finished && sRace.time < hers;

    BufferSeconds(gStringVar1, sRace.time);
    BufferSeconds(gStringVar2, hers);
    sRace.on = FALSE;
    sRace.finished = FALSE;
    return won;
}

static void Task_ClimbRaceRacer(u8 taskId)
{
    struct ObjectEvent *racer;
    u8 action;

    if (!OnWall())
    {
        sRace.on = FALSE;
        sRace.pending = FALSE;
        DestroyTask(taskId);
        return;
    }
    racer = GetRacer();
    if (racer == NULL)
    {
        // too far off to be drawn: the game drops her, and brings her back at the foot of her lane when you come near
        if (sRace.on && !sRace.finished)
        {
            CatchUp();
            return;
        }
        sRace.pending = FALSE;
        DestroyTask(taskId);
        return;
    }
    if (sRace.pending)
    {
        if (!gSprites[racer->spriteId].inUse)
            return;
        sRace.pending = FALSE;
        PutRacer(sRace.pendingCell, sRace.pendingFacing);
    }
    if (!sRace.on || sRace.finished)
    {
        DestroyTask(taskId);
        return;
    }
    // the player's climbs (and any script) freeze everybody else; she doesn't stop for them
    UnfreezeObjectEvent(racer);
    if (sRace.step >= CLIMB_RACE_ACTIONS || Elapsed() < sRacerActions[sRace.tier][sRace.step].time)
        return;
    if (racer->heldMovementActive && !ObjectEventClearHeldMovementIfFinished(racer))
        return;
    racer->singleMovementActive = FALSE;
    action = sRacerActions[sRace.tier][sRace.step].action;
    if (!ObjectEventSetHeldMovement(racer, action))
        sRace.step++;
}
