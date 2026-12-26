#include "global.h"
#include "allotment.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "juran_casino.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/map_groups.h"
#include "constants/metatile_labels.h"
#include "constants/opponents.h"
#include "constants/songs.h"
#include "data/juran_casino.h" // written by dev_scripts/juran_casino/install.py

STATIC_ASSERT(CASINO_MACHINE_OFF_1 < CASINO_MACHINE_OFF_2, CasinoMachinesOffAreInOrder);

// The casino's back rooms in Juran City, where Tycoon Lee is seen off for good: docs/orchid/pinestamp_tycoon.md. How far the
// player has got is gSaveBlock3Ptr->allotment.casino. The goons keep their own trainer flags, and the scenes are in the maps' scripts

// Once he's been beaten in Pinestamp (or the player has the card a guest dropped at Changu City Hall, the way in that
// doesn't need the farm) and Matt in the control tower, nobody guards the side door
bool32 JuranCasino_IsTorrentGone(void)
{
    return (gSaveBlock3Ptr->allotment.act == ALLOTMENT_ACT_OVER || FlagGet(FLAG_CITY_HALL_KEY_CARD))
        && FlagGet(FLAG_CHANGU_TOWER_MATT_DEFEATED);
}

void JuranCasino_MoveTo(u32 step)
{
    if (step > gSaveBlock3Ptr->allotment.casino && step <= JURAN_CASINO_REOPENED)
        gSaveBlock3Ptr->allotment.casino = step;
}

// It reopens the day after he's put on the plane
void JuranCasino_NewDay(u32 days)
{
    if (days != 0 && gSaveBlock3Ptr->allotment.casino == JURAN_CASINO_GONE)
        JuranCasino_MoveTo(JURAN_CASINO_REOPENED);
}

// ---------------------------------------------------------------- the rigged machines
// One of them pays out on every spin. The others do now and then, but any four spins in a row are enough to rule them all out

#define WIN_PERCENT 55

#define SPIN_FRAMES   40
#define RESULT_FRAMES 104

bool32 JuranCasino_IsMachineOff(u32 machine)
{
    return machine == CASINO_MACHINE_OFF_1 || machine == CASINO_MACHINE_OFF_2;
}

u32 JuranCasino_PickMachine(u32 random)
{
    u32 machine = random % (CASINO_MACHINE_COUNT - 2);

    machine += (machine >= CASINO_MACHINE_OFF_1);
    machine += (machine >= CASINO_MACHINE_OFF_2);
    return machine;
}

// Follows from the spin, so nothing has to be kept
bool32 JuranCasino_DoesMachineWin(u32 machine, u32 spin, u32 wired, u32 seed)
{
    rng_value_t rng;

    if (JuranCasino_IsMachineOff(machine))
        return FALSE;
    if (machine == wired)
        return TRUE;
    if (spin % CASINO_TELLTALE_SPINS == (machine * 3 + machine / CASINO_TELLTALE_SPINS + seed) % CASINO_TELLTALE_SPINS)
        return FALSE;
    rng = LocalRandomSeed((seed << 8) ^ (spin * 7919) ^ (machine * 104729));
    return LocalRandom(&rng) % 100 < WIN_PERCENT;
}

// VAR_TEMP_1 = the one that's wired, VAR_TEMP_2 = what the rest do
void JuranCasino_RigMachines(void)
{
    u32 wired, was = VarGet(VAR_TEMP_1);

    do
    {
        wired = JuranCasino_PickMachine(Random());
    } while (wired == was);
    VarSet(VAR_TEMP_1, wired);
    VarSet(VAR_TEMP_2, Random() & 0xFF);
}

static void ShowMachine(u32 machine, bool32 win)
{
    u32 i, x = sCasinoMachines[machine].x + MAP_OFFSET, y = sCasinoMachines[machine].y + MAP_OFFSET;
    const u16 *blocks = win ? sCasinoMachines[machine].win : sCasinoMachines[machine].idle;

    for (i = 0; i < 2; i++)
    {
        if (MapGridGetMetatileIdAt(x, y + i) == blocks[i])
            continue;
        MapGridSetMetatileIdAt(x, y + i, blocks[i] | MAPGRID_IMPASSABLE);
        CurrentMapDrawMetatileAt(x, y + i);
    }
}

#define tTimer   data[1]
#define tSpin    data[2]
#define tShowing data[3]

void RiggedMachinesPerStepCallback(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 i;

    if (tTimer++ < (tShowing ? RESULT_FRAMES : SPIN_FRAMES))
        return;
    tTimer = 0;
    tShowing ^= 1;
    if (tShowing)
        tSpin = (tSpin + 1) & 0xFF; // a multiple of CASINO_TELLTALE_SPINS, so there's no seam
    for (i = 0; i < CASINO_MACHINE_COUNT; i++)
    {
        // Once the lock's open they've nothing to say
        bool32 win = tShowing && gSaveBlock3Ptr->allotment.casino < JURAN_CASINO_MACHINES
                  && JuranCasino_DoesMachineWin(i, tSpin, VarGet(VAR_TEMP_1), VarGet(VAR_TEMP_2));

        if (!JuranCasino_IsMachineOff(i))
            ShowMachine(i, win);
    }
}

#undef tTimer
#undef tSpin
#undef tShowing

// VAR_RESULT = the machine in front of the player, or CASINO_MACHINE_COUNT
void JuranCasino_GetMachine(void)
{
    s16 x, y;
    u32 i;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    for (i = 0; i < CASINO_MACHINE_COUNT; i++)
    {
        if (x == sCasinoMachines[i].x + MAP_OFFSET && y == sCasinoMachines[i].y + 1 + MAP_OFFSET)
            break;
    }
    gSpecialVar_Result = i;
}

// ---------------------------------------------------------------- the stores
// The bars are in the middle layer, so that somebody standing in front of a cage is in front of them too. The Pokémon inside
// have to be behind that layer, which nothing on the map is by itself

void CasinoCagesPerStepCallback(u8 taskId)
{
    u32 i;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *objectEvent = &gObjectEvents[i];

        if (!objectEvent->active || objectEvent->mapNum != gSaveBlock1Ptr->location.mapNum || objectEvent->mapGroup != gSaveBlock1Ptr->location.mapGroup
         || objectEvent->localId < CASINO_CAGED_FIRST || objectEvent->localId > CASINO_CAGED_LAST)
            continue;
        objectEvent->fixedPriority = TRUE;
        gSprites[objectEvent->spriteId].oam.priority = 3;
    }
}

static const u16 sCagedFlags[] =
{
    FLAG_JURAN_CASINO_FREED_GLIMMET, FLAG_JURAN_CASINO_FREED_KOMALA, FLAG_JURAN_CASINO_FREED_SINISTEA, FLAG_JURAN_CASINO_FREED_TADBULB,
};

// The police let out any the player didn't
static void FreeCagedPokemon(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sCagedFlags); i++)
        FlagSet(sCagedFlags[i]);
}

// ---------------------------------------------------------------- the jet
// It's an object on the runway at Changu Airport. The sprite moves and the object stays where it is, so the script can take it away

#define DOOR_FRAMES  48
#define ROLL         110 // the bigger, the slower it gets going
#define LIFT_OFF     72  // how far along the runway it is, in pixels
#define OUT_OF_SIGHT 240

#define tObjectEvent data[0]
#define tState       data[1]
#define tFrames      data[2]
#define tLiftFrames  data[3]

static void Task_JetTakesOff(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *sprite = &gSprites[gObjectEvents[tObjectEvent].spriteId];

    tFrames++;
    switch (tState)
    {
    case 0: // the stairs go up
        StartSpriteAnim(sprite, ANIM_STD_FACE_NORTH);
        PlaySE(SE_DOOR);
        tState++;
        break;
    case 1:
        if (tFrames < DOOR_FRAMES)
            break;
        tFrames = 0;
        PlaySE(SE_M_SKY_UPPERCUT);
        tState++;
        break;
    case 2: // faster and faster
        sprite->x2 = tFrames * tFrames / ROLL;
        if (sprite->x2 < LIFT_OFF)
            break;
        StartSpriteAnim(sprite, ANIM_STD_FACE_EAST);
        PlaySE(SE_M_FLY);
        tState++;
        break;
    case 3:
        tLiftFrames++;
        sprite->x2 = tFrames * tFrames / ROLL;
        sprite->y2 = -(tLiftFrames * tLiftFrames / 80);
        if (sprite->x2 < OUT_OF_SIGHT)
            break;
        gObjectEvents[tObjectEvent].invisible = TRUE;
        sprite->invisible = TRUE;
        DestroyTask(taskId);
        ScriptContext_Enable();
        break;
    }
}

// For waitstate. VAR_0x8004 = the jet's local id
void JuranCasino_JetTakesOff(void)
{
    u8 objectEvent, taskId;

    if (TryGetObjectEventIdByLocalIdAndMap(gSpecialVar_0x8004, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &objectEvent))
    {
        ScriptContext_Enable();
        return;
    }
    taskId = CreateTask(Task_JetTakesOff, 80);
    gTasks[taskId].tObjectEvent = objectEvent;
}

#undef tObjectEvent
#undef tState
#undef tFrames
#undef tLiftFrames

// ---------------------------------------------------------------- scripts

// For the maps, as they're set up. VAR_RESULT = JURAN_CASINO_*, VAR_0x8005 = ALLOTMENT_CONTRACT_*, VAR_0x8006 = whether the side
// door's still guarded
void JuranCasino_GetState(void)
{
    gSpecialVar_0x8005 = gSaveBlock3Ptr->allotment.contract;
    gSpecialVar_0x8006 = !JuranCasino_IsTorrentGone();
    gSpecialVar_Result = gSaveBlock3Ptr->allotment.casino;
}

// VAR_0x8004 = JURAN_CASINO_*
void JuranCasino_SetState(void)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    JuranCasino_MoveTo(gSpecialVar_0x8004);
    if (gSpecialVar_0x8004 == JURAN_CASINO_GONE)
    {
        FreeCagedPokemon();
        // G8: a player who came in with the card from City Hall may have left him halfway through his business in Pinestamp.
        // He's gone from Tosa for good, so he takes it with him. One who never met him there never will (Allotment_ComeToMarket)
        if (farm->act != ALLOTMENT_ACT_NONE && farm->act != ALLOTMENT_ACT_OVER)
            Allotment_BeatTycoon();
    }
}

// The casino's doors in the city, wherever they are: the front one opens once it's an honest place, and the side one with the key card.
// Both are shut in the map, and have a block each that opens as the player walks in. Anywhere else a warp to the casino lands is left alone
void JuranCasino_SetCityDoors(void)
{
    const struct MapEvents *events = gMapHeader.events;
    u32 i, x, y, casino = gSaveBlock3Ptr->allotment.casino;

    for (i = 0; i < events->warpCount; i++)
    {
        const struct WarpEvent *warp = &events->warps[i];

        if (warp->mapGroup != MAP_GROUP(MAP_JURAN_CASINO) || warp->mapNum != MAP_NUM(MAP_JURAN_CASINO))
            continue;
        if (casino < (warp->warpId == 0 ? JURAN_CASINO_REOPENED : JURAN_CASINO_OPENED))
            continue;
        x = warp->x + MAP_OFFSET;
        y = warp->y + MAP_OFFSET;
        if (MetatileBehavior_IsNonAnimDoor(MapGridGetMetatileBehaviorAt(x, y)))
            MapGridSetMetatileIdAt(x, y, (warp->warpId == 0 ? METATILE_JuranCity_Door_CasinoFront : METATILE_JuranCity_Door_CasinoSide) | MAPGRID_IMPASSABLE);
    }
}

// ---------------------------------------------------------------- debug

static const u16 sCasinoTrainers[] =
{
    TRAINER_JURAN_CASINO_FLOOR_GRUNT, TRAINER_JURAN_CASINO_FLOOR_SUIT, TRAINER_JURAN_CASINO_MACHINES_GRUNT_1, TRAINER_JURAN_CASINO_MACHINES_SUIT,
    TRAINER_JURAN_CASINO_MACHINES_GRUNT_2, TRAINER_JURAN_CASINO_STORES_GRUNT_1, TRAINER_JURAN_CASINO_STORES_GRUNT_2,
    TRAINER_JURAN_CASINO_STORES_SUIT, TRAINER_TYCOON_PAK, TRAINER_JURAN_CASINO_SHELLY, TRAINER_JURAN_CASINO_LEE,
};

// The next step, then none of it. VAR_RESULT = JURAN_CASINO_*. Go into the city or the casino afterwards
void JuranCasino_DebugState(void)
{
    struct Allotment *farm = &gSaveBlock3Ptr->allotment;

    u32 i;

    if (farm->act != ALLOTMENT_ACT_OVER)
        Allotment_BeatTycoon();
    FlagSet(FLAG_CHANGU_TOWER_MATT_DEFEATED);
    farm->casino = (farm->casino + 1) % (JURAN_CASINO_REOPENED + 1);
    if (farm->casino == JURAN_CASINO_GONE)
        FreeCagedPokemon();
    if (farm->casino == JURAN_CASINO_SHUT)
    {
        for (i = 0; i < ARRAY_COUNT(sCagedFlags); i++)
            FlagClear(sCagedFlags[i]);
        for (i = 0; i < ARRAY_COUNT(sCasinoTrainers); i++)
            ClearTrainerFlag(sCasinoTrainers[i]);
        FlagClear(FLAG_JURAN_CASINO_CHOI_LEFT);
        FlagClear(FLAG_JURAN_CITY_STALLHOLDER_GIFT);
    }
    farm->kitchenSold = 0;
    gSpecialVar_Result = farm->casino;
}
