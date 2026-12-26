// The Sevii League's Gyms (docs/orchid/sevii.md): locked doors, and each Gym's puzzle.
//
// A Gym with its Leader away has a notice on its door: walking into the door reads it instead of going in (sLockedDoors).
// One Island, the Switchboard: a cord joins two of the board's eight sockets, and the two warp pads with their shapes.
// Two Island, the Mirror Hall: a reflection copies the player left for right; both have to stand on their pads at once.
// Three Island, the Bramble Garden: five look-alikes (all in the map's scripts), and thorns that poison the team.
// Four Island, the Cold Count: so many steps away from a lit stove, and then the cold sends the player back to the last one.
// Five Island, the Vault: wisps follow the player about in the dark, but not while they're being looked at, and light the lanterns they float into.
// Six Island, the Silk Curtains: three sets of three curtains, and something different behind each. (Lucy's quest has its helpers here too.)
// Seven Island, the Boulder Floors: boulders go down holes and have to rest on two switches on the floor below.
// The rooms are drawn and laid by dev_scripts/sevii (switchboard.py, mirror_hall.py, bramble_garden.py, cold_count.py, vault.py, silk_curtains.py, boulder_floors.py), and the numbers below come from them.
#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "field_weather.h"
#include "gpu_regs.h"
#include "item.h"
#include "main.h"
#include "pokemon.h"
#include "overworld.h"
#include "party_menu.h"
#include "random.h"
#include "script.h"
#include "sevii_gyms.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "constants/battle.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/map_groups.h"
#include "constants/region_map_sections.h"
#include "constants/weather.h"
#include "constants/opponents.h"
#include "constants/rtc.h"
#include "constants/sevii.h"
#include "constants/songs.h"
#include "constants/map_event_ids.h"
#include "constants/vars.h"

// ---------------------------------------------------------------- locked doors
struct LockedDoor
{
    u16 map;
    u16 var;    // open once this variable is at least...
    u16 value;
    const u8 *notice;
};

extern const u8 OneIsland_EventScript_GymNotice[];
extern const u8 TwoIsland_EventScript_GymNotice[];
extern const u8 ThreeIsland_EventScript_GymNotice[];
extern const u8 FourIsland_EventScript_GymNotice[];
extern const u8 FourIsland_Gym_EventScript_TooCold[];
extern const u8 FiveIsland_EventScript_GymNotice[];
extern const u8 FiveIsland_Gym_B1F_EventScript_Lit[];
extern const u8 SixIsland_EventScript_GymNotice[];
extern const u8 SevenIsland_EventScript_GymNotice[];
extern const u8 NineIsland_EventScript_GymNotice[];

static const struct LockedDoor sLockedDoors[] =
{
    {MAP_ONE_ISLAND_GYM, VAR_SEVII_ONE, SEVII_ONE_GYM_OPEN, OneIsland_EventScript_GymNotice},
    {MAP_TWO_ISLAND_GYM, VAR_SEVII_TWO, SEVII_TWO_GYM_OPEN, TwoIsland_EventScript_GymNotice},
    {MAP_THREE_ISLAND_GYM, VAR_SEVII_THREE, SEVII_THREE_GYM_OPEN, ThreeIsland_EventScript_GymNotice},
    {MAP_FOUR_ISLAND_GYM, VAR_SEVII_FOUR, SEVII_FOUR_GYM_OPEN, FourIsland_EventScript_GymNotice},
    {MAP_FIVE_ISLAND_GYM_1F, VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN, FiveIsland_EventScript_GymNotice},
    {MAP_SIX_ISLAND_GYM, VAR_SEVII_SIX, SEVII_SIX_GYM_OPEN, SixIsland_EventScript_GymNotice},
    {MAP_SEVEN_ISLAND_GYM_1F, VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN, SevenIsland_EventScript_GymNotice},
    {MAP_NINE_ISLAND_GYM, VAR_SEVII_NINE, SEVII_NINE_GYM_OPEN, NineIsland_EventScript_GymNotice},
};

bool32 TrySeviiLockedDoor(u32 mapGroup, u32 mapNum)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sLockedDoors); i++)
    {
        if (sLockedDoors[i].map == (mapGroup << 8 | mapNum) && VarGet(sLockedDoors[i].var) < sLockedDoors[i].value)
        {
            ScriptContext_SetupScript(sLockedDoors[i].notice);
            return TRUE;
        }
    }
    return FALSE;
}

static bool32 IsMap(u32 map)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum) == map;
}

// A step on a trigger counts for as long as the player stands there, unless the script locks them: without this, a pad that does nothing
// would start its script again every frame, and nobody could walk off it.
static void EndPlayerStep(void)
{
    ObjectEventClearHeldMovementIfFinished(&gObjectEvents[gPlayerAvatar.objectEventId]);
}

// ---------------------------------------------------------------- One Island: the Switchboard
#define SOCKETS         8
#define BOARD_X         10
#define BOARD_Y         24      // the cords; the sockets are in the row above
#define MAX_CORDS       3
#define CORD_REACH      2
#define CORD_BITS       5
#define CORD_MASK       ((1 << CORD_BITS) - 1)
#define FIRST_TILE      0x275

enum // the board's lower squares, in dev_scripts/sevii/switchboard.py's order
{
    CELL_EMPTY,
    CELL_LOOSE,
    CELL_SHORT_LEFT,
    CELL_SHORT_RIGHT,
    CELL_LONG_LEFT,
    CELL_LONG_RIGHT,
    CELL_PASSING,
    CELL_PASSING_LOOSE,
    CELL_PASSING_LEFT,
    CELL_PASSING_RIGHT,
    CELL_COUNT,
};

#define TILE_CORDS      (FIRST_TILE + SOCKETS)
#define TILE_PAD_OFF    (TILE_CORDS + 3 * CELL_COUNT)
#define TILE_PAD_ON     (TILE_PAD_OFF + SOCKETS)

#define VAR_CORDS       (VAR_SEVII_GYM_PUZZLES + 0)     // MAX_CORDS cords: 0, or 1 + left socket + 8 * (reach - 1)
#define VAR_LOOSE_END   VAR_TEMP_1                      // 1 + the socket one end of a cord hangs from

static const struct Coords8 sPads[SOCKETS] = {{14, 27}, {2, 14}, {6, 14}, {12, 14}, {22, 14}, {16, 14}, {26, 14}, {14, 9}};

enum { SOCKET_FIRST_END, SOCKET_JOINED, SOCKET_UNPLUGGED, SOCKET_TOO_FAR, SOCKET_NO_CORDS, SOCKET_PUT_BACK }; // as in the map's scripts.pory

static bool32 GetCord(u32 i, u32 *left, u32 *right)
{
    u32 cord = VarGet(VAR_CORDS) >> (i * CORD_BITS) & CORD_MASK;

    if (cord == 0)
        return FALSE;
    cord--;
    *left = cord % SOCKETS;
    *right = *left + 1 + cord / SOCKETS;
    return TRUE;
}

static void SetCord(u32 i, u32 value)
{
    VarSet(VAR_CORDS, (VarGet(VAR_CORDS) & ~(CORD_MASK << (i * CORD_BITS))) | value << (i * CORD_BITS));
}

static u32 CountCords(void)
{
    return FlagGet(FLAG_SEVII_SWITCHBOARD_CORD) ? MAX_CORDS : MAX_CORDS - 1;
}

// The cord in a socket, or MAX_CORDS
static u32 FindCord(u32 socket, u32 *other)
{
    u32 i, left, right;

    for (i = 0; i < MAX_CORDS; i++)
    {
        if (GetCord(i, &left, &right) && (left == socket || right == socket))
        {
            *other = left == socket ? right : left;
            return i;
        }
    }
    return MAX_CORDS;
}

void SeviiSwitchboard_Draw(void)
{
    u32 i, cell, other, left, right, side, loose = VarGet(VAR_LOOSE_END);
    bool32 passing[SOCKETS] = {FALSE};

    for (i = 0; i < MAX_CORDS; i++)
    {
        if (GetCord(i, &left, &right) && right - left == 2)
            passing[left + 1] = TRUE;
    }
    for (i = 0; i < SOCKETS; i++)
    {
        bool32 joined = FindCord(i, &other) != MAX_CORDS;

        if (joined && other == i + 1)
            cell = CELL_SHORT_LEFT;
        else if (joined && i == other + 1)
            cell = CELL_SHORT_RIGHT;
        else if (joined && other > i)
            cell = passing[i] ? CELL_PASSING_LEFT : CELL_LONG_LEFT;
        else if (joined)
            cell = passing[i] ? CELL_PASSING_RIGHT : CELL_LONG_RIGHT;
        else if (loose == i + 1)
            cell = passing[i] ? CELL_PASSING_LOOSE : CELL_LOOSE;
        else
            cell = passing[i] ? CELL_PASSING : CELL_EMPTY;
        side = i == 0 ? 1 : i == SOCKETS - 1 ? 2 : 0;
        MapGridSetMetatileIdAt(BOARD_X + i + MAP_OFFSET, BOARD_Y + MAP_OFFSET, (TILE_CORDS + side * CELL_COUNT + cell) | MAPGRID_COLLISION_MASK);
        MapGridSetMetatileIdAt(sPads[i].x + MAP_OFFSET, sPads[i].y + MAP_OFFSET, (joined ? TILE_PAD_ON : TILE_PAD_OFF) + i);
    }
}

// The player presses A at a socket. VAR_0x8004: how many cords are left over; VAR_RESULT: what happened
void SeviiSwitchboard_Socket(void)
{
    u32 i, other, used = 0, left, right, loose = VarGet(VAR_LOOSE_END);
    s32 socket = gSaveBlock1Ptr->pos.x - BOARD_X;

    if (socket < 0 || socket >= SOCKETS)
        return;
    i = FindCord(socket, &other);
    if (i != MAX_CORDS)
    {
        SetCord(i, 0);
        gSpecialVar_Result = SOCKET_UNPLUGGED;
    }
    else if (loose == socket + 1)
    {
        VarSet(VAR_LOOSE_END, 0);
        gSpecialVar_Result = SOCKET_PUT_BACK;
    }
    else if (loose != 0)
    {
        left = min(loose - 1, socket);
        right = max(loose - 1, socket);
        if (right - left > CORD_REACH)
        {
            gSpecialVar_Result = SOCKET_TOO_FAR;
        }
        else
        {
            for (i = 0; VarGet(VAR_CORDS) >> (i * CORD_BITS) & CORD_MASK; i++)
                ;
            SetCord(i, 1 + left + SOCKETS * (right - left - 1));
            VarSet(VAR_LOOSE_END, 0);
            gSpecialVar_Result = SOCKET_JOINED;
        }
    }
    else
    {
        for (i = 0; i < MAX_CORDS; i++)
            used += GetCord(i, &left, &right);
        if (used >= CountCords())
        {
            gSpecialVar_Result = SOCKET_NO_CORDS;
        }
        else
        {
            VarSet(VAR_LOOSE_END, socket + 1);
            gSpecialVar_Result = SOCKET_FIRST_END;
        }
    }
    SeviiSwitchboard_Draw();
    DrawWholeMapView();
}

// The player steps on a pad. VAR_RESULT: whether it's joined to another, which is then at VAR_0x8004, VAR_0x8005
void SeviiSwitchboard_Pad(void)
{
    u32 i, other;

    EndPlayerStep();
    gSpecialVar_Result = FALSE;
    for (i = 0; i < SOCKETS; i++)
    {
        if (sPads[i].x == gSaveBlock1Ptr->pos.x && sPads[i].y == gSaveBlock1Ptr->pos.y && FindCord(i, &other) != MAX_CORDS)
        {
            gSpecialVar_0x8004 = sPads[other].x;
            gSpecialVar_0x8005 = sPads[other].y;
            gSpecialVar_Result = TRUE;
        }
    }
}

// ---------------------------------------------------------------- Two Island: the Mirror Hall
#define GLASS_X         5
#define OPEN_DOOR_TILE  0x282

struct MirrorRoom
{
    u16 flag;       // its door has opened
    u8 top, bottom; // its first and last rows
    struct Coords8 pad;
};

static const struct MirrorRoom sMirrorRooms[] =
{
    {FLAG_SEVII_MIRROR_DOOR1, 18, 24, {8, 19}},
    {FLAG_SEVII_MIRROR_DOOR2, 8, 14, {7, 9}},
};

static const struct MirrorRoom *GetMirrorRoom(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMirrorRooms); i++)
    {
        if (gSaveBlock1Ptr->pos.y >= sMirrorRooms[i].top && gSaveBlock1Ptr->pos.y <= sMirrorRooms[i].bottom)
            return &sMirrorRooms[i];
    }
    return NULL;
}

// Opens the doors that have been opened before
void SeviiMirrorHall_Draw(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sMirrorRooms); i++)
    {
        if (FlagGet(sMirrorRooms[i].flag))
        {
            MapGridSetMetatileIdAt(GLASS_X - 1 + MAP_OFFSET, sMirrorRooms[i].top - 1 + MAP_OFFSET, OPEN_DOOR_TILE);
        }
    }
}

// Where the reflection steps out when the player comes into a room: beside the glass, on the other side.
void SeviiMirrorHall_Enter(void)
{
    const struct MirrorRoom *room = GetMirrorRoom();

    gSpecialVar_Result = FALSE;
    if (room == NULL || GetObjectEventIdByLocalIdAndMap(LOCALID_MIRROR_REFLECTION, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup) != OBJECT_EVENTS_COUNT)
        return;
    gSpecialVar_0x8004 = GLASS_X + 1;
    gSpecialVar_0x8005 = room->bottom;
    gSpecialVar_Result = TRUE;
}

// The player is on a pad. VAR_RESULT: whether the reflection is on the other, and the door was shut until now
void SeviiMirrorHall_Pad(void)
{
    const struct MirrorRoom *room = GetMirrorRoom();
    u32 id = GetObjectEventIdByLocalIdAndMap(LOCALID_MIRROR_REFLECTION, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);

    EndPlayerStep();
    gSpecialVar_Result = FALSE;
    if (room != NULL && id != OBJECT_EVENTS_COUNT && !FlagGet(room->flag)
     && gObjectEvents[id].currentCoords.x == room->pad.x + MAP_OFFSET && gObjectEvents[id].currentCoords.y == room->pad.y + MAP_OFFSET)
    {
        FlagSet(room->flag);
        gSpecialVar_Result = TRUE;
    }
}

// ---------------------------------------------------------------- Three Island: the Bramble Garden
// The player pushes into the thorns. VAR_RESULT: whether that poisoned anybody
void SeviiBrambleGarden_Thorns(void)
{
    u32 i, status = STATUS1_POISON;

    EndPlayerStep();
    gSpecialVar_Result = FALSE;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        enum Ability ability = GetMonAbility(mon);

        if (species == SPECIES_NONE || species == SPECIES_EGG || GetMonData(mon, MON_DATA_HP) == 0 || GetMonData(mon, MON_DATA_STATUS) != STATUS1_NONE)
            continue;
        if (GetSpeciesType(species, 0) == TYPE_POISON || GetSpeciesType(species, 1) == TYPE_POISON
         || GetSpeciesType(species, 0) == TYPE_STEEL || GetSpeciesType(species, 1) == TYPE_STEEL
         || ability == ABILITY_IMMUNITY || ability == ABILITY_PASTEL_VEIL)
            continue;
        SetMonData(mon, MON_DATA_STATUS, &status);
        gSpecialVar_Result = TRUE;
    }
}

// ---------------------------------------------------------------- Four Island: the Cold Count
#define WARMTH          13      // stoves.py: steps away from a lit stove, the last of which is too many
#define COAL            3
#define HALL_TOP        9       // the cold part of the map
#define HALL_BOTTOM     24
#define FIRST_PAIR      0x27A   // the hall's metatiles from here on are in pairs (cold_count.py)
#define COAL_TAKEN      0x8000  // the player has been to the bucket

#define VAR_STOVES      VAR_SEVII_GYM_PUZZLE_STOVES     // a bit for each stove that burns the player's coal, and COAL_TAKEN
#define VAR_COLD_STEPS  VAR_TEMP_1
#define VAR_WARM_PLACE  VAR_TEMP_2                      // the last warm square: x | y << 8

enum { STOVE_ALWAYS, STOVE_TRAINER, STOVE_COAL };

static const struct
{
    u8 x;
    u8 y;
    u8 kind;
    u16 trainer;
} sStoves[] =
{
    {11, 23, STOVE_ALWAYS},
    {5, 5, STOVE_ALWAYS},
    {15, 5, STOVE_ALWAYS},
    {10, 14, STOVE_TRAINER, TRAINER_SIGNE},
    {13, 14, STOVE_TRAINER, TRAINER_BRAM},
    {14, 21, STOVE_TRAINER, TRAINER_MAREN},
    {2, 10, STOVE_COAL},
    {2, 13, STOVE_COAL},
    {7, 21, STOVE_COAL},
    {8, 10, STOVE_COAL},
    {9, 18, STOVE_COAL},
    {15, 17, STOVE_COAL},
    {18, 18, STOVE_COAL},
};

enum { STOVE_IS_LIT, STOVE_NOT_THEIRS_TO_LIGHT, STOVE_NO_COAL, STOVE_CAN_LIGHT }; // as in the map's scripts.pory

static const u32 sColdGauge_Gfx[] = INCGFX_U32("graphics/misc/sevii_cold_gauge.png", ".4bpp", "-mwidth 2 -mheight 4");
static const u16 sColdGauge_Pal[] = INCGFX_U16("graphics/misc/sevii_cold_gauge.png", ".gbapal");

#define TAG_COLD_GAUGE      0x5E71
#define GAUGE_FRAME(n)      {(const u8 *)sColdGauge_Gfx + (n) * (2 * 4 * TILE_SIZE_4BPP), 2 * 4 * TILE_SIZE_4BPP}

static const struct SpriteFrameImage sColdGauge_Images[WARMTH + 1] =
{
    GAUGE_FRAME(0), GAUGE_FRAME(1), GAUGE_FRAME(2), GAUGE_FRAME(3), GAUGE_FRAME(4), GAUGE_FRAME(5), GAUGE_FRAME(6),
    GAUGE_FRAME(7), GAUGE_FRAME(8), GAUGE_FRAME(9), GAUGE_FRAME(10), GAUGE_FRAME(11), GAUGE_FRAME(12), GAUGE_FRAME(13),
};

static const struct OamData sColdGauge_Oam = {.shape = SPRITE_SHAPE(16x32), .size = SPRITE_SIZE(16x32), .priority = 1};
static const struct SpritePalette sColdGauge_Palette = {sColdGauge_Pal, TAG_COLD_GAUGE};

static bool32 IsStoveLit(u32 stove)
{
    switch (sStoves[stove].kind)
    {
    case STOVE_ALWAYS:
        return TRUE;
    case STOVE_TRAINER:
        return HasTrainerBeenFought(sStoves[stove].trainer);
    default:
        return VarGet(VAR_STOVES) >> stove & 1;
    }
}

static u32 CountCoal(void)
{
    u32 i, used = 0;

    if (!(VarGet(VAR_STOVES) & COAL_TAKEN))
        return 0;
    for (i = 0; i < ARRAY_COUNT(sStoves); i++)
        used += VarGet(VAR_STOVES) >> i & 1;
    return COAL - used;
}

static bool32 IsWarmAt(s32 x, s32 y)
{
    u32 i;

    if (y < HALL_TOP || y > HALL_BOTTOM)
        return TRUE;
    for (i = 0; i < ARRAY_COUNT(sStoves); i++)
    {
        if (abs(x - sStoves[i].x) <= 1 && abs(y - sStoves[i].y) <= 1 && IsStoveLit(i))
            return TRUE;
    }
    return FALSE;
}

// The thermometer. It empties a step at a time, and is only there where the cold is
static void SpriteCB_ColdGauge(struct Sprite *sprite)
{
    u32 steps = min(VarGet(VAR_COLD_STEPS), WARMTH);

    sprite->invisible = gSaveBlock1Ptr->pos.y < HALL_TOP || gSaveBlock1Ptr->pos.y > HALL_BOTTOM;
    if (sprite->data[0] != steps)
    {
        sprite->data[0] = steps;
        RequestSpriteFrameImageCopy(WARMTH - steps, sprite->oam.tileNum, sprite->images);
    }
}

void SeviiColdCount_ShowGauge(void)
{
    static const struct SpriteTemplate template =
    {
        .tileTag = TAG_NONE,
        .paletteTag = TAG_COLD_GAUGE,
        .oam = &sColdGauge_Oam,
        .images = sColdGauge_Images,
        .anims = gDummySpriteAnimTable,
        .callback = SpriteCB_ColdGauge,
    };
    u32 id;

    LoadSpritePalette(&sColdGauge_Palette);
    // At the end of the list: as a saved game is continued, the player's picture is put in the first sprite before the player has one
    id = CreateSpriteAtEnd(&template, 16, 22, 0);
    if (id != MAX_SPRITES)
    {
        gSprites[id].data[0] = -1;
        gSprites[id].invisible = TRUE;
    }
}

// Every square round a stove is one of a pair of metatiles: even in the cold, and the next one when the stove is lit
void SeviiColdCount_Draw(void)
{
    u32 i;
    s32 x, y;

    for (i = 0; i < ARRAY_COUNT(sStoves); i++)
    {
        u32 lit = IsStoveLit(i);

        for (y = sStoves[i].y - 1; y <= sStoves[i].y + 1; y++)
        {
            for (x = sStoves[i].x - 1; x <= sStoves[i].x + 1; x++)
            {
                u32 metatile = MapGridGetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET);
                u32 collision = MapGridGetCollisionAt(x + MAP_OFFSET, y + MAP_OFFSET) << MAPGRID_COLLISION_SHIFT;

                if (metatile >= FIRST_PAIR)
                    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, (metatile & ~1) | lit | collision);
            }
        }
    }
    if (IsWarmAt(gSaveBlock1Ptr->pos.x, gSaveBlock1Ptr->pos.y))
    {
        VarSet(VAR_COLD_STEPS, 0);
        VarSet(VAR_WARM_PLACE, gSaveBlock1Ptr->pos.x | gSaveBlock1Ptr->pos.y << 8);
    }
}

void SeviiColdCount_Redraw(void)
{
    SeviiColdCount_Draw();
    DrawWholeMapView();
}

// After each of the player's steps. TRUE if that was one too many
bool32 SeviiColdCount_Step(void)
{
    u32 steps, place;

    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_FOUR_ISLAND_GYM) || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_FOUR_ISLAND_GYM))
        return FALSE;
    if (IsWarmAt(gSaveBlock1Ptr->pos.x, gSaveBlock1Ptr->pos.y))
    {
        VarSet(VAR_COLD_STEPS, 0);
        VarSet(VAR_WARM_PLACE, gSaveBlock1Ptr->pos.x | gSaveBlock1Ptr->pos.y << 8);
        return FALSE;
    }
    steps = VarGet(VAR_COLD_STEPS) + 1;
    VarSet(VAR_COLD_STEPS, steps);
    if (steps < WARMTH)
    {
        if (steps >= WARMTH - 4)
            PlaySE(SE_BALL_TRAY_BALL);
        return FALSE;
    }
    place = VarGet(VAR_WARM_PLACE);
    gSpecialVar_0x8004 = place & 0xFF;
    gSpecialVar_0x8005 = place >> 8;
    ScriptContext_SetupScript(FourIsland_Gym_EventScript_TooCold);
    return TRUE;
}

static u32 GetFacedStove(void)
{
    u32 i;
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    for (i = 0; i < ARRAY_COUNT(sStoves); i++)
    {
        if (sStoves[i].x == x - MAP_OFFSET && sStoves[i].y == y - MAP_OFFSET)
            break;
    }
    return i;
}

// The player looks at a stove. VAR_RESULT: how it is; VAR_0x8004: how many lumps of coal they have
void SeviiColdCount_Stove(void)
{
    u32 stove = GetFacedStove();

    gSpecialVar_0x8004 = CountCoal();
    if (stove == ARRAY_COUNT(sStoves) || IsStoveLit(stove))
        gSpecialVar_Result = STOVE_IS_LIT;
    else if (sStoves[stove].kind == STOVE_TRAINER)
        gSpecialVar_Result = STOVE_NOT_THEIRS_TO_LIGHT;
    else
        gSpecialVar_Result = gSpecialVar_0x8004 == 0 ? STOVE_NO_COAL : STOVE_CAN_LIGHT;
}

// VAR_0x8004: how many lumps are left
void SeviiColdCount_Light(void)
{
    u32 stove = GetFacedStove();

    if (stove != ARRAY_COUNT(sStoves) && sStoves[stove].kind == STOVE_COAL && CountCoal() != 0)
        VarSet(VAR_STOVES, VarGet(VAR_STOVES) | 1 << stove);
    gSpecialVar_0x8004 = CountCoal();
    SeviiColdCount_Redraw();
}

// VAR_RESULT: FALSE if the player already has all the coal there is to carry
void SeviiColdCount_CheckBucket(void)
{
    gSpecialVar_0x8004 = CountCoal();
    gSpecialVar_Result = gSpecialVar_0x8004 != COAL;
}

// Fills the player's pockets, and lets the stoves they lit go out
void SeviiColdCount_TakeCoal(void)
{
    VarSet(VAR_STOVES, COAL_TAKEN);
    SeviiColdCount_Redraw();
}

// ---------------------------------------------------------------- Five Island: the Vault
// Three rooms in the dark. After each of the player's steps every wisp in the room comes one square nearer, unless it's on the side the player
// is facing: then it stops still. One that floats into a lantern lights it, and a room's door opens once its lanterns are all lit.
// dev_scripts/sevii/wisps.py proves that each room can be done and that nobody can be stuck for good. Its rules must match these.
#define VAR_LANTERNS        VAR_SEVII_GYM_PUZZLE_LANTERNS   // a bit for each lantern that's lit, then one for each wisp that's in a lantern
#define WISPS               4
#define WISP_HIDDEN(i)      (FLAG_TEMP_11 + (i))
#define ROOM_LEFT           1
#define ROOM_WIDTH          9
#define ROOM_HEIGHT         7
#define DOOR_X              5
#define TAG_WISP_GLOW       0x5E72

struct VaultRoom
{
    u8 top;     // its first row. The door is in the two above
    u8 first;   // its first wisp and lantern. It has as many of one as of the other
    u8 count;
};

static const struct VaultRoom sVaultRooms[] = {{31, 0, 1}, {20, 1, 1}, {9, 2, 2}};

// Both in the order of wisps.py's parse(): down the room, then across
static const struct Coords8 sLanterns[WISPS] = {{1, 32}, {1, 21}, {9, 12}, {1, 13}};
static const struct Coords8 sWispHomes[WISPS] = {{1, 34}, {8, 25}, {8, 11}, {6, 14}};

static const u32 sWispGlow_Gfx[] = INCGFX_U32("graphics/misc/sevii_wisp_glow.png", ".4bpp");
static const struct OamData sWispGlow_Oam = {.objMode = ST_OAM_OBJ_WINDOW, .shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 1};
static const struct SpriteSheet sWispGlow_Sheet = {sWispGlow_Gfx, sizeof(sWispGlow_Gfx), TAG_WISP_GLOW};

static bool32 IsLanternLit(u32 i)
{
    return VarGet(VAR_LANTERNS) >> i & 1;
}

static bool32 IsWispInLantern(u32 i)
{
    return VarGet(VAR_LANTERNS) >> (WISPS + i) & 1;
}

static struct ObjectEvent *GetWisp(u32 i)
{
    u32 id = GetObjectEventIdByLocalIdAndMap(LOCALID_VAULT_WISP_1 + i, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);

    return id == OBJECT_EVENTS_COUNT ? NULL : &gObjectEvents[id];
}

static bool32 IsRoomDone(const struct VaultRoom *room)
{
    u32 i;

    for (i = room->first; i < room->first + room->count; i++)
    {
        if (!IsLanternLit(i))
            return FALSE;
    }
    return TRUE;
}

// The dark, which is a little thinner for each room that's done
static u32 GetVaultDarkness(void)
{
    u32 i, level = ARRAY_COUNT(sVaultRooms);

    for (i = 0; i < ARRAY_COUNT(sVaultRooms); i++)
        level -= IsRoomDone(&sVaultRooms[i]);
    return level;
}

// Lanterns and doors are two squares high, each one of a pair of metatiles: even when it's dark or shut, and the next one when it's lit or open
static void SetVaultPair(s32 x, s32 y, bool32 on, u32 collision)
{
    s32 i;

    for (i = y + MAP_OFFSET - 1; i <= y + MAP_OFFSET; i++)
    {
        u32 metatile = MapGridGetMetatileIdAt(x + MAP_OFFSET, i);

        // the square behind a lantern can be walked on
        MapGridSetMetatileIdAt(x + MAP_OFFSET, i, (metatile & ~1) | on | (i == y + MAP_OFFSET ? collision : 0));
    }
}

void SeviiVault_Draw(void)
{
    u32 i;

    for (i = 0; i < WISPS; i++)
        SetVaultPair(sLanterns[i].x, sLanterns[i].y, IsLanternLit(i), MAPGRID_COLLISION_MASK);
    for (i = 0; i < ARRAY_COUNT(sVaultRooms); i++)
    {
        if (IsRoomDone(&sVaultRooms[i]))
            SetVaultPair(DOOR_X, sVaultRooms[i].top - 1, TRUE, 0);
    }
}

// As the map loads. VAR_RESULT: how dark it is
void SeviiVault_Enter(void)
{
    u32 i;

    for (i = 0; i < WISPS; i++)
    {
        if (IsWispInLantern(i))
            FlagSet(WISP_HIDDEN(i));
    }
    gSpecialVar_Result = GetVaultDarkness();
}

// A hole in the dark round each wisp, and round each lantern that's lit
static void SpriteCB_WispGlow(struct Sprite *sprite)
{
    u32 i = sprite->data[0];
    s32 x, y;

    if (i < WISPS)
    {
        struct ObjectEvent *wisp = GetWisp(i);

        sprite->invisible = wisp == NULL || wisp->invisible;
        if (wisp == NULL)
            return;
        gSprites[wisp->spriteId].animPaused = FALSE;
        sprite->x = gSprites[wisp->spriteId].x + gSprites[wisp->spriteId].x2;
        sprite->y = gSprites[wisp->spriteId].y + gSprites[wisp->spriteId].y2;
        if (gSprites[wisp->spriteId].invisible)
            sprite->invisible = TRUE;
    }
    else
    {
        sprite->invisible = !IsLanternLit(i - WISPS);
    }
    x = sprite->x + gSpriteCoordOffsetX;
    y = sprite->y + gSpriteCoordOffsetY;
    if (x < -16 || x > DISPLAY_WIDTH + 16 || y < -16 || y > DISPLAY_HEIGHT + 16)
        sprite->invisible = TRUE;
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_OBJWIN_ON);
    SetGpuRegBits(REG_OFFSET_WINOUT, WINOUT_WINOBJ_BG_ALL | WINOUT_WINOBJ_OBJ);
}

void SeviiVault_ShowGlows(void)
{
    static const struct SpriteTemplate template =
    {
        .tileTag = TAG_WISP_GLOW,
        .paletteTag = TAG_NONE,
        .oam = &sWispGlow_Oam,
        .anims = gDummySpriteAnimTable,
        .callback = SpriteCB_WispGlow,
    };
    u32 i, id;
    s16 x, y;

    LoadSpriteSheet(&sWispGlow_Sheet);
    for (i = 0; i < 2 * WISPS; i++)
    {
        const struct Coords8 *at = i < WISPS ? &sWispHomes[i] : &sLanterns[i - WISPS];

        x = at->x + MAP_OFFSET;
        y = at->y + MAP_OFFSET;
        SetSpritePosToOffsetMapCoords(&x, &y, 8, 0);
        id = CreateSpriteAtEnd(&template, x, y, 0);
        if (id != MAX_SPRITES)
        {
            gSprites[id].coordOffsetEnabled = TRUE;
            gSprites[id].data[0] = i;
            gSprites[id].invisible = TRUE;
        }
    }
}

static const struct VaultRoom *GetVaultRoom(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sVaultRooms); i++)
    {
        if (gSaveBlock1Ptr->pos.y >= sVaultRooms[i].top && gSaveBlock1Ptr->pos.y < sVaultRooms[i].top + ROOM_HEIGHT)
            return &sVaultRooms[i];
    }
    return NULL;
}

// The lantern on a square, or WISPS
static u32 GetLanternAt(s32 x, s32 y)
{
    u32 i;

    for (i = 0; i < WISPS; i++)
    {
        if (sLanterns[i].x == x && sLanterns[i].y == y)
            break;
    }
    return i;
}

// where: the square each wisp is on, or is about to be on
static bool32 CanWispEnter(const struct VaultRoom *room, const struct Coords8 *where, s32 x, s32 y)
{
    u32 i, lantern = GetLanternAt(x, y);

    if (x < ROOM_LEFT || x >= ROOM_LEFT + ROOM_WIDTH || y < room->top || y >= room->top + ROOM_HEIGHT)
        return FALSE;
    if (x == gSaveBlock1Ptr->pos.x && y == gSaveBlock1Ptr->pos.y)
        return FALSE;
    if (lantern != WISPS)
    {
        if (IsLanternLit(lantern))
            return FALSE;
    }
    else if (MapGridGetCollisionAt(x + MAP_OFFSET, y + MAP_OFFSET))
    {
        return FALSE;
    }
    for (i = room->first; i < room->first + room->count; i++)
    {
        if (where[i].x == x && where[i].y == y)
            return FALSE;
    }
    return TRUE;
}

// Which way a wisp goes: along the longer way first, up or down if they're the same, and the other way if that's blocked
static enum Direction GetWispStep(const struct VaultRoom *room, const struct Coords8 *where, struct ObjectEvent *wisp)
{
    s32 x = wisp->currentCoords.x - MAP_OFFSET, y = wisp->currentCoords.y - MAP_OFFSET;
    s32 dx = gSaveBlock1Ptr->pos.x - x, dy = gSaveBlock1Ptr->pos.y - y;
    enum Direction across = dx > 0 ? DIR_EAST : dx < 0 ? DIR_WEST : DIR_NONE;
    enum Direction along = dy > 0 ? DIR_SOUTH : dy < 0 ? DIR_NORTH : DIR_NONE;
    enum Direction facing = gObjectEvents[gPlayerAvatar.objectEventId].facingDirection;
    u32 i;

    if (abs(dx) + abs(dy) <= 1 || facing == GetOppositeDirection(across) || facing == GetOppositeDirection(along))
        return DIR_NONE;
    for (i = 0; i < 2; i++)
    {
        enum Direction direction = (i == 0) == (abs(dy) >= abs(dx)) ? along : across;

        if (direction != DIR_NONE && CanWispEnter(room, where, x + gDirectionToVectors[direction].x, y + gDirectionToVectors[direction].y))
            return direction;
    }
    return DIR_NONE;
}

// After each of the player's steps. TRUE if that has lit a lantern
bool32 SeviiVault_Step(void)
{
    const struct VaultRoom *room;
    struct Coords8 where[WISPS];
    bool32 lit = FALSE;
    u32 i;

    if (!IsMap(MAP_FIVE_ISLAND_GYM_B1F) || (room = GetVaultRoom()) == NULL)
        return FALSE;
    for (i = 0; i < WISPS; i++)
    {
        struct ObjectEvent *wisp = GetWisp(i);

        where[i].x = wisp == NULL || IsWispInLantern(i) ? -1 : wisp->currentCoords.x - MAP_OFFSET;
        where[i].y = wisp == NULL || IsWispInLantern(i) ? -1 : wisp->currentCoords.y - MAP_OFFSET;
    }
    for (i = room->first; i < room->first + room->count; i++)
    {
        struct ObjectEvent *wisp = GetWisp(i);
        enum Direction direction;
        u32 lantern;

        if (wisp == NULL || IsWispInLantern(i) || (direction = GetWispStep(room, where, wisp)) == DIR_NONE)
            continue;
        if (wisp->heldMovementActive && !wisp->heldMovementFinished)
            MoveObjectEventToMapCoords(wisp, wisp->currentCoords.x, wisp->currentCoords.y);
        ObjectEventClearHeldMovementIfActive(wisp);
        ObjectEventSetHeldMovement(wisp, GetWalkFastMovementAction(direction));
        where[i].x += gDirectionToVectors[direction].x;
        where[i].y += gDirectionToVectors[direction].y;
        lantern = GetLanternAt(where[i].x, where[i].y);
        if (lantern != WISPS)
        {
            where[i].x = where[i].y = -1;
            VarSet(VAR_LANTERNS, VarGet(VAR_LANTERNS) | 1 << lantern | 1 << (WISPS + i));
            lit = TRUE;
        }
    }
    if (lit)
        ScriptContext_SetupScript(FiveIsland_Gym_B1F_EventScript_Lit);
    return lit;
}

// The wisps that have reached a lantern go into it. VAR_RESULT: how dark it is now; VAR_0x8004: whether that has opened a door
void SeviiVault_Light(void)
{
    const struct VaultRoom *room = GetVaultRoom();
    u32 i;

    for (i = 0; i < WISPS; i++)
    {
        if (IsWispInLantern(i) && !FlagGet(WISP_HIDDEN(i)))
        {
            FlagSet(WISP_HIDDEN(i));
            RemoveObjectEventByLocalIdAndMap(LOCALID_VAULT_WISP_1 + i, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        }
    }
    SeviiVault_Draw();
    DrawWholeMapView();
    gSpecialVar_0x8004 = room != NULL && IsRoomDone(room);
    gSpecialVar_Result = GetVaultDarkness();
}

// The player has touched a wisp: all the room's wisps go home
void SeviiVault_Touch(void)
{
    const struct VaultRoom *room = GetVaultRoom();
    u32 i;

    if (room == NULL)
        return;
    for (i = room->first; i < room->first + room->count; i++)
    {
        struct ObjectEvent *wisp = GetWisp(i);

        if (wisp != NULL && (sWispHomes[i].x != gSaveBlock1Ptr->pos.x || sWispHomes[i].y != gSaveBlock1Ptr->pos.y))
            MoveObjectEventToMapCoords(wisp, sWispHomes[i].x + MAP_OFFSET, sWispHomes[i].y + MAP_OFFSET);
    }
}

// Puts every wisp back for another go, once Morty has been beaten
void SeviiVault_Reset(void)
{
    VarSet(VAR_LANTERNS, 0);
}

// ---------------------------------------------------------------- Six Island: the Silk Curtains
#define SILK_ROUNDS         3
#define SILK_DOORS          3
#define SILK_KIND_BITS      3
#define SILK_DOOR_SQUARES   0x201   // a doorway is 3 x 4 squares, drawn back, half way and shut, 0x20 apart (dev_scripts/sevii/silk_curtains.py)

union SilkCurtains // VAR_SEVII_GYM_PUZZLE_SILK. Walking into the Gym sets it up afresh
{
    u16 value;
    struct
    {
        u16 round:2;        // sets of curtains the player's come through
        u16 kind0:3;        // SILK_CURTAIN_*, what's behind each
        u16 kind1:3;
        u16 kind2:3;
        u16 hint:2;         // the one the Yanma hovers by
        u16 door:2;         // the one the player went through
        u16 done:1;         // and what was behind it is over with
    };
};

static const u16 sSilkTrainers[SILK_ROUNDS] = {TRAINER_HOLLIS, TRAINER_CICELY, TRAINER_THADDEUS};

static u32 GetSilkKind(union SilkCurtains silk, u32 door)
{
    return door == 0 ? silk.kind0 : door == 1 ? silk.kind1 : silk.kind2;
}

// Three different things, and a Trainer is always one of them while there's somebody left to battle
static void DrawSilkLots(u32 round)
{
    union SilkCurtains silk = {0};
    u8 kinds[SILK_CURTAIN_KINDS];
    u32 count = 0, first = 0;

    if (!HasTrainerBeenFought(sSilkTrainers[round]))
    {
        kinds[count++] = SILK_CURTAIN_BATTLE;
        first = 1; // this one stays put in the first shuffle, so it's always among the three
    }
    if (!HasTrainerBeenFought(TRAINER_UNA_AND_KIT))
        kinds[count++] = SILK_CURTAIN_PAIR;
    kinds[count++] = SILK_CURTAIN_POWDER;
    kinds[count++] = SILK_CURTAIN_REST;
    kinds[count++] = SILK_CURTAIN_NOTHING;

    Shuffle(&kinds[first], count - first, sizeof(kinds[0]));
    Shuffle(kinds, SILK_DOORS, sizeof(kinds[0]));
    silk.round = round;
    silk.kind0 = kinds[0];
    silk.kind1 = kinds[1];
    silk.kind2 = kinds[2];
    silk.hint = Random() % SILK_DOORS;
    VarSet(VAR_SEVII_GYM_PUZZLE_SILK, silk.value);
}

void SeviiSilkCurtains_Enter(void)
{
    DrawSilkLots(0);
}

// VAR_RESULT: what's behind the curtain the Yanma's at. VAR_0x8004: which curtain that is
void SeviiSilkCurtains_GetHint(void)
{
    union SilkCurtains silk = {VarGet(VAR_SEVII_GYM_PUZZLE_SILK)};

    gSpecialVar_Result = GetSilkKind(silk, silk.hint);
    gSpecialVar_0x8004 = silk.hint;
}

// VAR_0x8004: the curtain the player's going through
void SeviiSilkCurtains_Choose(void)
{
    union SilkCurtains silk = {VarGet(VAR_SEVII_GYM_PUZZLE_SILK)};

    silk.door = gSpecialVar_0x8004;
    silk.done = FALSE;
    VarSet(VAR_SEVII_GYM_PUZZLE_SILK, silk.value);
}

// VAR_RESULT: SILK_CURTAIN_*. VAR_0x8004: the round, from 0. VAR_0x8005: it's over with
void SeviiSilkCurtains_GetRoom(void)
{
    union SilkCurtains silk = {VarGet(VAR_SEVII_GYM_PUZZLE_SILK)};

    gSpecialVar_Result = GetSilkKind(silk, silk.door);
    gSpecialVar_0x8004 = silk.round;
    gSpecialVar_0x8005 = silk.done;
}

void SeviiSilkCurtains_Done(void)
{
    union SilkCurtains silk = {VarGet(VAR_SEVII_GYM_PUZZLE_SILK)};

    silk.done = TRUE;
    VarSet(VAR_SEVII_GYM_PUZZLE_SILK, silk.value);
}

// On to the next set. VAR_RESULT: TRUE if there isn't one, and it's Lucy next
void SeviiSilkCurtains_Next(void)
{
    union SilkCurtains silk = {VarGet(VAR_SEVII_GYM_PUZZLE_SILK)};

    gSpecialVar_Result = silk.round + 1 >= SILK_ROUNDS;
    if (!gSpecialVar_Result)
        DrawSilkLots(silk.round + 1);
}

// VAR_0x8005: the middle of a doorway. VAR_0x8006: 0 drawn back, 1 half way, 2 shut. DrawWholeMapView shows it
void SeviiSilkCurtains_Draw(void)
{
    s32 x, y;

    for (y = 0; y < 4; y++)
    {
        for (x = 0; x < 3; x++)
        {
            u32 metatile = SILK_DOOR_SQUARES + gSpecialVar_0x8006 * 0x20 + y * 8 + x;
            bool32 isWay = x == 1 && y == 3 && gSpecialVar_0x8006 == 0;

            MapGridSetMetatileEntryAt(gSpecialVar_0x8005 - 1 + x + MAP_OFFSET, y + MAP_OFFSET, metatile | (isWay ? 3 << MAPGRID_ELEVATION_SHIFT : MAPGRID_IMPASSABLE));
        }
    }
}

static bool32 PowderAffects(struct Pokemon *mon, u32 status)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 type1 = GetSpeciesType(species, 0), type2 = GetSpeciesType(species, 1);
    enum Ability ability = GetMonAbility(mon);

    if (GetMonData(mon, MON_DATA_HP) == 0 || GetMonData(mon, MON_DATA_STATUS) != 0)
        return FALSE;
    if (type1 == TYPE_GRASS || type2 == TYPE_GRASS || ability == ABILITY_OVERCOAT || GetItemHoldEffect(GetMonData(mon, MON_DATA_HELD_ITEM)) == HOLD_EFFECT_SAFETY_GOGGLES)
        return FALSE;
    if (status == STATUS1_PARALYSIS)
        return type1 != TYPE_ELECTRIC && type2 != TYPE_ELECTRIC && ability != ABILITY_LIMBER;
    if (status == STATUS1_POISON)
        return type1 != TYPE_POISON && type2 != TYPE_POISON && type1 != TYPE_STEEL && type2 != TYPE_STEEL && ability != ABILITY_IMMUNITY;
    return ability != ABILITY_INSOMNIA && ability != ABILITY_VITAL_SPIRIT;
}

// A cloud of powder: one Pokemon in the first set, two in the second, three in the third. VAR_RESULT: how many it got. VAR_0x8004: which powder (0 stun, 1 poison, 2 sleep)
void SeviiSilkCurtains_Powder(void)
{
    static const u32 sPowders[] = {STATUS1_PARALYSIS, STATUS1_POISON, STATUS1_SLEEP_TURN(3)};
    union SilkCurtains silk = {VarGet(VAR_SEVII_GYM_PUZZLE_SILK)};
    u8 order[PARTY_SIZE];
    u32 i, which = Random() % ARRAY_COUNT(sPowders), status = sPowders[which];

    for (i = 0; i < PARTY_SIZE; i++)
        order[i] = i;
    Shuffle(order, gPartiesCount[B_TRAINER_PLAYER], sizeof(order[0]));
    gSpecialVar_Result = 0;
    gSpecialVar_0x8004 = which;
    for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER] && gSpecialVar_Result <= silk.round; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][order[i]];

        if (!GetMonData(mon, MON_DATA_SPECIES) || GetMonData(mon, MON_DATA_IS_EGG) || !PowderAffects(mon, status))
            continue;
        SetMonData(mon, MON_DATA_STATUS, &status);
        if (gSpecialVar_Result++ == 0)
            GetMonNickname(mon, gStringVar1);
    }
}

// ---------------------------------------------------------------- Lucy's quest
#define QUIET_FRAMES    270

static EWRAM_DATA u16 sQuietTimer = 0;

static bool8 WaitQuietly(void)
{
    if (JOY_NEW(KEYS_MASK))
    {
        gSpecialVar_Result = FALSE;
        return TRUE;
    }
    return --sQuietTimer == 0;
}

// The quiet game: VAR_RESULT is FALSE if any button's pressed before it's over
void SeviiSix_QuietGame(struct ScriptContext *ctx)
{
    sQuietTimer = QUIET_FRAMES;
    gSpecialVar_Result = TRUE;
    SetupNativeScript(ctx, WaitQuietly);
    ctx->waitAfterCallNative = TRUE;
}

// Ten at night, until the next warp. Both scripts that a map runs as it loads call this, so that a save made in the dark opens in the dark
void SeviiSix_MakeNight(void)
{
    SetTimeOfDay(NIGHT_HOUR_BEGIN + 2);
    UpdateTimeOfDay(TRUE);
}

// ---------------------------------------------------------------- Seven Island: the Boulder Floors, and Tanoby Key
// Upstairs a boulder goes down a hole as in any cave (HandleBoulderFallThroughHole), and downstairs one lies under each hole that has had one.
// A hole with a boulder in it is shut to everybody, so nothing can land on top of it. dev_scripts/sevii/boulder_floors.py proves that the way
// through exists and that nobody can be shut in. Its rules must match these.
#define PUZZLE_TOP      9       // the rooms' rows on both maps. The paving below them is too smooth for a boulder to bite on
#define PUZZLE_BOTTOM   16
#define TILE_HOLE_SHUT  0x3A0
#define TILE_DOORWAY    0x3A5
#define TILE_SILL       0x3A3

extern const u8 SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled[];

static const struct Coords8 sHoles[] = {{9, 11}, {8, 12}, {4, 13}};
static const struct Coords8 sSwitches[] = {{4, 10}, {5, 11}};
static const struct Coords8 sStoneDoor = {6, 8};
static const struct Coords8 sKeyHollows[] = {{7, 2}, {4, 4}, {10, 4}, {5, 6}, {9, 6}, {5, 8}, {9, 8}};

static bool32 IsBoulderOn(const struct Coords8 *at)
{
    u32 id = GetObjectEventIdByXY(at->x + MAP_OFFSET, at->y + MAP_OFFSET);

    return id != OBJECT_EVENTS_COUNT && gObjectEvents[id].graphicsId == OBJ_EVENT_GFX_PUSHABLE_BOULDER;
}

static u32 CountBoulders(const struct Coords8 *at, u32 count)
{
    u32 i, boulders = 0;

    for (i = 0; i < count; i++)
        boulders += IsBoulderOn(&at[i]);
    return boulders;
}

// Upstairs, as the player comes in. From the town everything's put back, unless the door downstairs is already open
void SeviiBoulderFloors_Enter(void)
{
    if (FlagGet(FLAG_SEVII_BOULDER_DOOR) || (gLastUsedWarp.mapGroup << 8 | gLastUsedWarp.mapNum) == MAP_SEVEN_ISLAND_GYM_B1F)
        return;
    FlagClear(FLAG_SEVII_BOULDER1_FELL);
    FlagClear(FLAG_SEVII_BOULDER2_FELL);
    FlagSet(FLAG_SEVII_HIDE_BOULDER_HOLE1);
    FlagSet(FLAG_SEVII_HIDE_BOULDER_HOLE2);
    FlagSet(FLAG_SEVII_HIDE_BOULDER_HOLE3);
}

// Either floor, as it loads
void SeviiBoulderFloors_Draw(void)
{
    u32 i;

    if (IsMap(MAP_SEVEN_ISLAND_GYM_1F))
    {
        for (i = 0; i < ARRAY_COUNT(sHoles); i++)
        {
            if (!FlagGet(FLAG_SEVII_HIDE_BOULDER_HOLE1 + i))
                MapGridSetMetatileIdAt(sHoles[i].x + MAP_OFFSET, sHoles[i].y + MAP_OFFSET, TILE_HOLE_SHUT | MAPGRID_COLLISION_MASK);
        }
    }
    else if (FlagGet(FLAG_SEVII_BOULDER_DOOR))
    {
        MapGridSetMetatileIdAt(sStoneDoor.x + MAP_OFFSET, sStoneDoor.y - 1 + MAP_OFFSET, TILE_DOORWAY);
        MapGridSetMetatileIdAt(sStoneDoor.x + MAP_OFFSET, sStoneDoor.y + MAP_OFFSET, TILE_SILL);
    }
}

// A boulder's on a switch. VAR_RESULT: whether that's both of them, and the door was shut until now
void SeviiBoulderFloors_Switch(void)
{
    gSpecialVar_Result = FALSE;
    if (!FlagGet(FLAG_SEVII_BOULDER_DOOR) && CountBoulders(sSwitches, ARRAY_COUNT(sSwitches)) == ARRAY_COUNT(sSwitches))
    {
        FlagSet(FLAG_SEVII_BOULDER_DOOR);
        gSpecialVar_Result = TRUE;
    }
}

bool32 SeviiGyms_StopsBoulder(s32 x, s32 y)
{
    if (!IsMap(MAP_SEVEN_ISLAND_GYM_1F) && !IsMap(MAP_SEVEN_ISLAND_GYM_B1F))
        return FALSE;
    return y < PUZZLE_TOP + MAP_OFFSET || y > PUZZLE_BOTTOM + MAP_OFFSET;
}

// After every push. The boulder's template keeps its place, so it doesn't go home when it's off the screen
void SeviiGyms_BoulderPushed(struct ObjectEvent *boulder)
{
    u32 i;
    s32 x = boulder->currentCoords.x - MAP_OFFSET, y = boulder->currentCoords.y - MAP_OFFSET;

    if (IsMap(MAP_SEVEN_ISLAND_SEVAULT_CANYON_TANOBY_KEY))
    {
        SetObjEventTemplateCoords(boulder->localId, x, y);
        if (CountBoulders(sKeyHollows, ARRAY_COUNT(sKeyHollows)) == ARRAY_COUNT(sKeyHollows))
        {
            LockPlayerFieldControls();
            ScriptContext_SetupScript(SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled);
        }
    }
    else if (IsMap(MAP_SEVEN_ISLAND_GYM_1F) || IsMap(MAP_SEVEN_ISLAND_GYM_B1F))
    {
        SetObjEventTemplateCoords(boulder->localId, x, y);
        for (i = 0; IsMap(MAP_SEVEN_ISLAND_GYM_1F) && i < ARRAY_COUNT(sHoles); i++)
        {
            if (sHoles[i].x == x && sHoles[i].y == y)
            {
                FlagClear(FLAG_SEVII_HIDE_BOULDER_HOLE1 + i);
                MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, TILE_HOLE_SHUT | MAPGRID_COLLISION_MASK);
                CurrentMapDrawMetatileAt(x + MAP_OFFSET, y + MAP_OFFSET);
            }
        }
    }
}

// ---------------------------------------------------------------- Nine Island: the Quiet Walk
// Dragons sleep in the hall. Some wake, look one way and then another, and go back to sleep. One that's awake sees along its row or column as far
// as the first wall, column or Pokémon, and walks the player back to the bottom of that stretch. A bubble shows who's asleep, and it goes a beat
// before they wake. The clock stops whenever the player can't move, so a battle or a message never costs anyone their place.
// dev_scripts/sevii/dragons.py has the same rules and proves the way through; it writes the table below. Lance's Badge stops the catching.
#include "data/sevii_quiet_walk.h"

#define TAG_SLEEP_BUBBLE    0x5A51
#define BEAT                16      // frames: one step
#define STIR_BEATS          2       // the bubble goes this long before a dragon wakes
#define QUIET_WALK_SIGHT    16

extern const u8 NineIsland_Gym_EventScript_Seen[];

static EWRAM_DATA u16 sQuietWalkFrames = 0;
static const u32 sSleepBubble_Gfx[] = INCGFX_U32("graphics/misc/sevii_sleep_bubble.png", ".4bpp");
static const u16 sSleepBubble_Pal[] = INCGFX_U16("graphics/misc/emotes.pal", ".gbapal");
static const struct SpriteSheet sSleepBubble_Sheet = {sSleepBubble_Gfx, sizeof(sSleepBubble_Gfx), TAG_SLEEP_BUBBLE};
static const struct SpritePalette sSleepBubble_Palette = {sSleepBubble_Pal, TAG_SLEEP_BUBBLE};
static const struct OamData sSleepBubble_Oam = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 1};

// DIR_NONE asleep, DIR_SOUTH as it stirs (it hasn't opened its eyes yet), or the way it's looking
static u32 GetDragonLook(const struct QuietWalkDragon *dragon, bool32 *awake)
{
    u32 i, t = (sQuietWalkFrames / BEAT + QUIET_WALK_PERIOD - dragon->start) % QUIET_WALK_PERIOD, rest = QUIET_WALK_PERIOD;

    *awake = FALSE;
    for (i = 0; i < dragon->count; i++)
    {
        if (t < dragon->looks[i].beats)
        {
            *awake = TRUE;
            return dragon->looks[i].dir;
        }
        t -= dragon->looks[i].beats;
        rest -= dragon->looks[i].beats;
    }
    return t + STIR_BEATS >= rest && dragon->count ? DIR_SOUTH : DIR_NONE;
}

static bool32 IsSightBlocked(s16 x, s16 y)
{
    u32 id = GetObjectEventIdByXY(x, y);

    if (MapGridGetCollisionAt(x, y))
        return TRUE;
    return id < OBJECT_EVENTS_COUNT && id != gPlayerAvatar.objectEventId && gObjectEvents[id].localId != OBJ_EVENT_ID_FOLLOWER;
}

static bool32 DragonSeesPlayer(const struct QuietWalkDragon *dragon, u32 dir)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s16 x = dragon->x + MAP_OFFSET, y = dragon->y + MAP_OFFSET;
    u32 i;

    for (i = 0; i < QUIET_WALK_SIGHT; i++)
    {
        MoveCoords(dir, &x, &y);
        if ((x == player->currentCoords.x && y == player->currentCoords.y) || (x == player->previousCoords.x && y == player->previousCoords.y))
            return TRUE;
        if (IsSightBlocked(x, y))
            return FALSE;
    }
    return FALSE;
}

static void Caught(const struct QuietWalkDragon *dragon)
{
    u32 i;
    s32 y = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.y - MAP_OFFSET;

    for (i = 0; i < ARRAY_COUNT(sQuietWalkStretches) - 1 && y > sQuietWalkStretches[i].bottom; i++)
        ;
    gSpecialVar_LastTalked = dragon->localId;
    gSpecialVar_0x8004 = sQuietWalkStretches[i].x;
    gSpecialVar_0x8005 = sQuietWalkStretches[i].bottom;
    gSpecialVar_0x8006 = dragon->species;
    LockPlayerFieldControls();
    ScriptContext_SetupScript(NineIsland_Gym_EventScript_Seen);
}

// data[0]: which dragon or sleeper the bubble belongs to. Bubble 0 keeps the clock and does the looking for everyone
static void SpriteCB_SleepBubble(struct Sprite *sprite)
{
    u32 i = sprite->data[0], objectId;
    bool32 awake = FALSE, locked = ArePlayerFieldControlsLocked() || ScriptContext_IsEnabled();
    u32 look = DIR_NONE, localId;

    if (i == 0)
    {
        if (!locked)
            sQuietWalkFrames++;
        for (objectId = 0; objectId < ARRAY_COUNT(sQuietWalkDragons); objectId++)
        {
            const struct QuietWalkDragon *dragon = &sQuietWalkDragons[objectId];
            u32 id = GetObjectEventIdByLocalId(dragon->localId), way = GetDragonLook(dragon, &awake);
            struct ObjectEvent *object = id < OBJECT_EVENTS_COUNT ? &gObjectEvents[id] : NULL;

            if (object == NULL || object->heldMovementActive)
                continue;
            if (way == DIR_NONE)
                way = DIR_SOUTH;
            if (object->facingDirection != way)
                ObjectEventTurn(object, way);
            if (awake && !locked && !FlagGet(FLAG_SEVII_BADGE08_GET) && DragonSeesPlayer(dragon, way))
            {
                Caught(dragon);
                locked = TRUE;
            }
        }
    }
    if (i < ARRAY_COUNT(sQuietWalkDragons))
    {
        localId = sQuietWalkDragons[i].localId;
        look = GetDragonLook(&sQuietWalkDragons[i], &awake);
    }
    else
    {
        localId = sQuietWalkSleepers[i - ARRAY_COUNT(sQuietWalkDragons)];
    }
    objectId = GetObjectEventIdByLocalId(localId);
    sprite->invisible = objectId >= OBJECT_EVENTS_COUNT || look != DIR_NONE || gSprites[gObjectEvents[objectId].spriteId].invisible;
    if (objectId < OBJECT_EVENTS_COUNT)
    {
        struct Sprite *mon = &gSprites[gObjectEvents[objectId].spriteId];
        sprite->x = mon->x + mon->x2 + 8;
        sprite->y = mon->y + mon->y2 - 22;
    }
    sprite->oam.tileNum = sprite->sheetTileStart + ((sQuietWalkFrames / 40 + i) % 2) * 4;
}

// The clock starts again on entering the hall, so every visit begins the same way
void SeviiQuietWalk_Reset(void)
{
    sQuietWalkFrames = 0;
}

void SeviiQuietWalk_ShowBubbles(void)
{
    static const struct SpriteTemplate template =
    {
        .tileTag = TAG_SLEEP_BUBBLE,
        .paletteTag = TAG_SLEEP_BUBBLE,
        .oam = &sSleepBubble_Oam,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_SleepBubble,
    };
    u32 i, id;

    LoadSpriteSheet(&sSleepBubble_Sheet);
    LoadSpritePalette(&sSleepBubble_Palette);
    for (i = 0; i < ARRAY_COUNT(sQuietWalkDragons) + ARRAY_COUNT(sQuietWalkSleepers); i++)
    {
        id = CreateSpriteAtEnd(&template, 0, 0, 0);
        if (id != MAX_SPRITES)
        {
            gSprites[id].data[0] = i;
            gSprites[id].invisible = TRUE;
        }
    }
}

// ---------------------------------------------------------------- the story: chapter 7, hot and wet
// Once Holon's done and Lee's left Tosa, Celio rings, the first time the player is outdoors on the islands. From then until Faba's machine is
// off there's harsh sun over One to Three, where Groudon sleeps, and rain over the rest, where Kyogre does. Only outdoors: the map's own weather
// comes back once it's over, so nothing has to be put back.
extern const u8 OneIsland_PokemonCenter_1F_EventScript_CelioCall[];

static const u16 sSunnyMapsecs[] = {
    MAPSEC_ONE_ISLAND, MAPSEC_TWO_ISLAND, MAPSEC_THREE_ISLAND, MAPSEC_KINDLE_ROAD, MAPSEC_TREASURE_BEACH, MAPSEC_CAPE_BRINK, MAPSEC_BOND_BRIDGE,
    MAPSEC_THREE_ISLE_PORT, MAPSEC_MT_EMBER, MAPSEC_BERRY_FOREST, MAPSEC_THREE_ISLE_PATH, MAPSEC_EMBER_SPA, MAPSEC_ONE_TWO_STRAIT, MAPSEC_TWO_THREE_STRAIT,
};
static const u16 sRainyMapsecs[] = {
    MAPSEC_FOUR_ISLAND, MAPSEC_FIVE_ISLAND, MAPSEC_FIVE_RESORT_GORGEOUS, MAPSEC_FIVE_WATER_LABYRINTH, MAPSEC_RESORT_GORGEOUS, MAPSEC_WATER_LABYRINTH,
    MAPSEC_FIVE_ISLE_MEADOW, MAPSEC_MEMORIAL_PILLAR, MAPSEC_SEVEN_ISLAND, MAPSEC_SIX_ISLAND, MAPSEC_NINE_ISLAND, MAPSEC_EIGHT_ISLAND, MAPSEC_OUTCAST_ISLAND, MAPSEC_GREEN_PATH,
    MAPSEC_WATER_PATH, MAPSEC_RUIN_VALLEY, MAPSEC_SIX_GREEN_PATH, MAPSEC_SIX_OUTCAST_ISLAND, MAPSEC_TRAINER_TOWER, MAPSEC_CANYON_ENTRANCE,
    MAPSEC_SEVAULT_CANYON, MAPSEC_TANOBY_RUINS, MAPSEC_FOUR_FIVE_STRAIT, MAPSEC_SIX_SEVEN_STRAIT,
};

static bool32 InMapsecs(const u16 *list, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++)
    {
        if (gMapHeader.regionMapSectionId == list[i])
            return TRUE;
    }
    return FALSE;
}

u32 SeviiStory_Weather(u32 weather)
{
    u32 story = VarGet(VAR_SEVII_STORY);

    if (story < SEVII_STORY_WEATHER || story >= SEVII_STORY_FINISHED || VarGet(VAR_SEVII_LAB) >= SEVII_LAB_OFF || !IsMapTypeOutdoors(gMapHeader.mapType))
        return weather;
    if (InMapsecs(sSunnyMapsecs, ARRAY_COUNT(sSunnyMapsecs)))
        return WEATHER_DROUGHT;
    if (InMapsecs(sRainyMapsecs, ARRAY_COUNT(sRainyMapsecs)))
        return WEATHER_RAIN;
    return weather;
}

bool32 SeviiStory_TryCall(void)
{
    if (VarGet(VAR_SEVII_STORY) != SEVII_STORY_QUAKE || !FlagGet(FLAG_SEVII_CELIO_QUAKE) || !FlagGet(FLAG_HOLON_FABA_DEFEATED)
     || !FlagGet(TRAINER_FLAGS_START + TRAINER_JURAN_CASINO_LEE) || !IsMapTypeOutdoors(gMapHeader.mapType)
     || !(InMapsecs(sSunnyMapsecs, ARRAY_COUNT(sSunnyMapsecs)) || InMapsecs(sRainyMapsecs, ARRAY_COUNT(sRainyMapsecs))))
        return FALSE;
    ScriptContext_SetupScript(OneIsland_PokemonCenter_1F_EventScript_CelioCall);
    return TRUE;
}

// After Celio's call, on the map the player's standing on
void SeviiStory_StartWeather(void)
{
    SetSavedWeather(SeviiStory_Weather(GetSavedWeather()));
}

// Orchid: Mt. Ember's steam is drawn with the fog weather, but it isn't fog in battle (S11, docs/orchid/sevii.md)
bool32 SeviiSteam_IsHere(void)
{
    switch (gMapHeader.regionMapSectionId)
    {
    case MAPSEC_MT_EMBER:
    case MAPSEC_TIN_SHRINE:
    case MAPSEC_MAGMA_PASS:
        return TRUE;
    }
    return FALSE;
}

// ------------------------------------------------------------------ S12: the Navel Cup
// Four of the first seven Leaders, in VAR_SEVII_CUP three bits each, never the same four as last time. Lance is always fifth
static const u16 sSeviiCupGfx[7] = {
    OBJ_EVENT_GFX_CELIO, OBJ_EVENT_GFX_LOSTELLE, OBJ_EVENT_GFX_JANINE, OBJ_EVENT_GFX_LORELEI,
    OBJ_EVENT_GFX_MORTY, OBJ_EVENT_GFX_LUCY, OBJ_EVENT_GFX_CRAG,
};

static u32 SeviiCup_Set(u32 order)
{
    u32 i, set = 0;
    for (i = 0; i < 4; i++)
        set |= 1 << ((order >> (3 * i)) & 7);
    return set;
}

void SeviiCup_Draw(void)
{
    u32 last = SeviiCup_Set(VarGet(VAR_SEVII_CUP)), order, tries;
    for (tries = 0; tries < 50; tries++)
    {
        u32 used = 0, i, k;
        order = 0;
        for (i = 0; i < 4; i++)
        {
            do { k = Random() % 7; } while (used & (1 << k));
            used |= 1 << k;
            order |= k << (3 * i);
        }
        if (used != last)
            break;
    }
    VarSet(VAR_SEVII_CUP, order);
}

// VAR_0x8004: which of the four. Gives the Leader in VAR_RESULT (0 Celio .. 6 Crag) and their sprite in VAR_OBJ_GFX_ID_0
void SeviiCup_Get(void)
{
    u32 k = (VarGet(VAR_SEVII_CUP) >> (3 * (gSpecialVar_0x8004 & 3))) & 7;
    if (k > 6)
        k = 0;
    gSpecialVar_Result = k;
    VarSet(VAR_OBJ_GFX_ID_0, sSeviiCupGfx[k]);
}
