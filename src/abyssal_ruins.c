// The Abyssal Ruins under Eight Island (docs/orchid/eight_island.md, section 3): the air you have, the Walk's current, the Still
// Room's wait, the guardians, the light in the Dark Gallery, the Oldest Door, and the day's scatter of things lying about.
#include "global.h"
#include "abyssal_ruins.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "fieldmap.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "task.h"
#include "constants/abyssal_ruins.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/map_event_ids.h"
#include "constants/map_groups.h"
#include "constants/region_map_sections.h"
#include "constants/sevii.h"
#include "constants/species.h"

extern const u8 AbyssalRuins_EventScript_Tug[];
extern const u8 AbyssalRuins_EventScript_OutOfAir[];
extern const u8 AbyssalRuins_Walk_EventScript_Current[];
extern const u8 AbyssalRuins_StillRoom_EventScript_Wake[];
extern const u8 AbyssalRuins_GuardiansHall_EventScript_Open[];

#define STILL_FRAMES (60 * 60)                                         // a minute without moving

static const u8 sWalkPath[][2] = RUINS_WALK_PATH;
static const u8 sStones[][2] = RUINS_STONES;
static const struct { u16 map; u8 localId; u8 spot; u8 squares[3][2]; } sSpots[] = RUINS_SPOTS;

// what lies about, out of 1,000 (the plan's table); ITEM_NONE stands for one of the fossils
static const struct { u16 item; u16 weight; } sScatter[] = {
    {ITEM_RELIC_COPPER, 300}, {ITEM_PEARL, 150}, {ITEM_STARDUST, 100}, {ITEM_HEART_SCALE, 100},
    {ITEM_RELIC_SILVER, 120}, {ITEM_BIG_PEARL, 60}, {ITEM_STAR_PIECE, 40}, {ITEM_RARE_BONE, 30},
    {ITEM_NONE, 60}, {ITEM_RELIC_VASE, 20},
    {ITEM_RELIC_BAND, 10}, {ITEM_RELIC_GOLD, 6}, {ITEM_RELIC_STATUE, 3}, {ITEM_RELIC_CROWN, 1},
};
static const u16 sScatterFossils[] = {
    ITEM_HELIX_FOSSIL, ITEM_DOME_FOSSIL, ITEM_OLD_AMBER, ITEM_FOSSILIZED_FISH, ITEM_FOSSILIZED_DRAKE, ITEM_FOSSILIZED_DINO,
};

// Pokémon woken from a fossil, for the Oldest Door
static const u16 sFossilMons[] = {
    SPECIES_OMANYTE, SPECIES_OMASTAR, SPECIES_KABUTO, SPECIES_KABUTOPS, SPECIES_AERODACTYL,
    SPECIES_LILEEP, SPECIES_CRADILY, SPECIES_ANORITH, SPECIES_ARMALDO, SPECIES_CRANIDOS, SPECIES_RAMPARDOS,
    SPECIES_SHIELDON, SPECIES_BASTIODON, SPECIES_TIRTOUGA, SPECIES_CARRACOSTA, SPECIES_ARCHEN, SPECIES_ARCHEOPS,
    SPECIES_TYRUNT, SPECIES_TYRANTRUM, SPECIES_AMAURA, SPECIES_AURORUS,
    SPECIES_DRACOZOLT, SPECIES_ARCTOZOLT, SPECIES_DRACOVISH, SPECIES_ARCTOVISH,
};

static bool32 IsMap(u32 map)
{
    return gSaveBlock1Ptr->location.mapGroup == (map >> 8) && gSaveBlock1Ptr->location.mapNum == (map & 0xFF);
}

static bool32 InRuins(void)
{
    return gMapHeader.regionMapSectionId == MAPSEC_ABYSSAL_RUINS;
}

static bool32 OnWalkPath(s32 x, s32 y)
{
    u32 i;
    if (y >= RUINS_WALK_START_Y || y <= 2)                             // the way in, and the door out
        return TRUE;
    for (i = 0; i < ARRAY_COUNT(sWalkPath); i++)
        if (sWalkPath[i][0] == x && sWalkPath[i][1] == y)
            return TRUE;
    return FALSE;
}

static bool32 OnRing(s32 x, s32 y)
{
    return x >= RUINS_RING_X && x < RUINS_RING_X + 3 && y >= RUINS_RING_Y && y < RUINS_RING_Y + 3;
}

// ---------------------------------------------------------------- the Still Room: a minute on the ring without moving
#define tFrames data[0]
#define tX      data[1]
#define tY      data[2]

static void Task_StillRoom(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!IsMap(MAP_ABYSSAL_RUINS_STILL_ROOM) || FlagGet(FLAG_RUINS_LAMP_STILL)
     || gSaveBlock1Ptr->pos.x != tX || gSaveBlock1Ptr->pos.y != tY)
    {
        DestroyTask(taskId);
        return;
    }
    if (ArePlayerFieldControlsLocked() || !IsPlayerStandingStill())
        return;
    if (++tFrames >= STILL_FRAMES)
    {
        LockPlayerFieldControls();
        ScriptContext_SetupScript(AbyssalRuins_StillRoom_EventScript_Wake);
        DestroyTask(taskId);
    }
}

static void StartStillRoomWait(void)
{
    u8 taskId;

    if (FuncIsActiveTask(Task_StillRoom))
        DestroyTask(FindTaskIdByFunc(Task_StillRoom));
    taskId = CreateTask(Task_StillRoom, 80);
    gTasks[taskId].tFrames = 0;
    gTasks[taskId].tX = gSaveBlock1Ptr->pos.x;
    gTasks[taskId].tY = gSaveBlock1Ptr->pos.y;
}

#undef tFrames
#undef tX
#undef tY

// ---------------------------------------------------------------- every step
// Beside SafariZoneTakeStep: the air, counted only in the chambers (standing still and turning cost nothing), the Walk's current,
// and the Still Room's ring
bool32 AbyssalRuins_TakeStep(void)
{
    u16 air;
    s32 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;

    if (!InRuins())
        return FALSE;

    if (IsMap(MAP_ABYSSAL_RUINS_STILL_ROOM) && OnRing(x, y) && !FlagGet(FLAG_RUINS_LAMP_STILL))
        StartStillRoomWait();

    air = VarGet(VAR_SEVII_AIR);
    if (air != 0 && air <= RUINS_AIR)
    {
        VarSet(VAR_SEVII_AIR, --air);
        if (air == 0)
        {
            ScriptContext_SetupScript(AbyssalRuins_EventScript_OutOfAir);
            return TRUE;
        }
    }

    if (IsMap(MAP_ABYSSAL_RUINS_WALK) && !OnWalkPath(x, y))
    {
        ScriptContext_SetupScript(AbyssalRuins_Walk_EventScript_Current);
        return TRUE;
    }

    if (air == 100 || air == 30)
    {
        ScriptContext_SetupScript(AbyssalRuins_EventScript_Tug);
        return TRUE;
    }
    return FALSE;
}

// ---------------------------------------------------------------- the Dark Gallery
static u32 LightMonSlot(void)
{
    u32 i;
    for (i = 0; i < CalculatePlayerPartyCount(); i++)
    {
        u32 species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES);
        if (!GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG) && (species == SPECIES_CHINCHOU || species == SPECIES_LANTURN))
            return i;
    }
    return PARTY_SIZE;
}

// SetDefaultFlashLevel: lit as if by Flash, with a Chinchou or a Lanturn along (Flash is never given in Orchid)
bool32 AbyssalRuins_HasLight(void)
{
    return InRuins() && LightMonSlot() != PARTY_SIZE;
}

void AbyssalRuins_LightMon(void)
{
    gSpecialVar_Result = LightMonSlot();
}

// ---------------------------------------------------------------- the Oldest Door
void AbyssalRuins_FossilMon(void)
{
    u32 i, j;
    for (i = 0; i < CalculatePlayerPartyCount(); i++)
    {
        u32 species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES);
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
            continue;
        for (j = 0; j < ARRAY_COUNT(sFossilMons); j++)
        {
            if (sFossilMons[j] == species)
            {
                gSpecialVar_Result = i;
                return;
            }
        }
    }
    gSpecialVar_Result = PARTY_SIZE;
}

// ---------------------------------------------------------------- the Guardians' Hall
bool32 AbyssalRuins_IsGuardian(struct ObjectEvent *object)
{
    return IsMap(MAP_ABYSSAL_RUINS_GUARDIANS_HALL) && !FlagGet(FLAG_RUINS_GUARDIANS)
        && (object->localId == LOCALID_RUINS_GUARDIAN_1 || object->localId == LOCALID_RUINS_GUARDIAN_2);
}

static bool32 GuardianHome(u32 localId)
{
    u32 i, id = GetObjectEventIdByLocalIdAndMap(localId, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    if (id == OBJECT_EVENTS_COUNT)
        return FALSE;
    for (i = 0; i < ARRAY_COUNT(sStones); i++)
        if (gObjectEvents[id].currentCoords.x - MAP_OFFSET == sStones[i][0] && gObjectEvents[id].currentCoords.y - MAP_OFFSET == sStones[i][1])
            return TRUE;
    return FALSE;
}

void AbyssalRuins_BoulderPushed(struct ObjectEvent *boulder)
{
    if (!AbyssalRuins_IsGuardian(boulder))
        return;
    // the hall is wider than the screen: a statue left behind is unloaded, and comes back from its template
    SetObjEventTemplateCoords(boulder->localId, boulder->currentCoords.x - MAP_OFFSET, boulder->currentCoords.y - MAP_OFFSET);
    if (GuardianHome(LOCALID_RUINS_GUARDIAN_1) && GuardianHome(LOCALID_RUINS_GUARDIAN_2))
    {
        LockPlayerFieldControls();
        ScriptContext_SetupScript(AbyssalRuins_GuardiansHall_EventScript_Open);
    }
}

// ---------------------------------------------------------------- the day's scatter
// The seed is cleared with the daily flags and rolled the first time you go down that day, so leaving and coming back changes nothing
void AbyssalRuins_RollSeed(void)
{
    VarSet(VAR_SEVII_RUINS_SEED, 0);
}

static u32 SpotHash(u32 spot)
{
    u32 h = VarGet(VAR_SEVII_RUINS_SEED) * 2654435761u + spot * 40503u;
    h ^= h >> 15;
    h *= 2246822519u;
    h ^= h >> 13;
    return h;
}

// each chamber's ON_TRANSITION: its spots go to one of their three squares
void AbyssalRuins_Scatter(void)
{
    u32 i;
    if (VarGet(VAR_SEVII_RUINS_SEED) == 0)
        VarSet(VAR_SEVII_RUINS_SEED, (Random() % 0xFFFE) + 1);
    for (i = 0; i < ARRAY_COUNT(sSpots); i++)
    {
        if (IsMap(sSpots[i].map))
        {
            u32 sq = (SpotHash(sSpots[i].spot) >> 20) % 3;
            SetObjEventTemplateCoords(sSpots[i].localId, sSpots[i].squares[sq][0], sSpots[i].squares[sq][1]);
        }
    }
}

// VAR_0x8004: the spot. VAR_0x8005: what lies there today
void AbyssalRuins_SpotItem(void)
{
    u32 i, h = SpotHash(gSpecialVar_0x8004), roll = h % 1000;
    for (i = 0; i < ARRAY_COUNT(sScatter) - 1 && roll >= sScatter[i].weight; i++)
        roll -= sScatter[i].weight;
    gSpecialVar_0x8005 = sScatter[i].item;
    if (gSpecialVar_0x8005 == ITEM_NONE)
        gSpecialVar_0x8005 = sScatterFossils[(h >> 10) % ARRAY_COUNT(sScatterFossils)];
}
