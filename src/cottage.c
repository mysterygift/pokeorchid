// Inside the cottage on the Pinestamp allotments (docs/orchid/pinestamp_allotments.md). It's the player's secret base:
// the furniture is in slot 0 of gSaveBlock1Ptr->secretBases, and src/decoration.c has the menus that move it.
// Slot 0's secretBaseId stays 0, so to everything else, record mixing included, the player has no secret base.
// LAYOUT_PINESTAMP_COTTAGE is the room with everything built, and _START is the same room before any of it.
// Owning furniture is separate from placing it (src/decoration_inventory.c), so taking something out of slot 0 never loses it.
#include "global.h"
#include "allotment.h"
#include "cottage.h"
#include "decoration.h"
#include "decoration_inventory.h"
#include "event_data.h"
#include "event_scripts.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "global.fieldmap.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "secret_base.h"
#include "string_util.h"
#include "constants/allotment.h"
#include "constants/decorations.h"
#include "constants/layouts.h"
#include "constants/map_groups.h"
#include "constants/metatile_behaviors.h"
#include "constants/metatile_labels.h"

#define NOBODY -1

STATIC_ASSERT(COTTAGE_CELLS <= 255, CottageCellsFitAByte);

struct CottagePart { u8 upgrade, x0, y0, x1, y1; };

// What changes when it's built
static const struct CottagePart sParts[] =
{
    {ALLOTMENT_UPGRADE_KITCHEN,   10, 0, 12, 2},
    {ALLOTMENT_UPGRADE_EXTENSION,  0, 0,  6, 11},  // the wing, and the main room's corner post
    {ALLOTMENT_UPGRADE_EXTENSION, 14, 2, 15,  3},  // where the bed was before it moved into the wing
};

// The blocks each of them is drawn with (dev_scripts/pinestamp_allotments/cottage_install.py)
static const struct { u16 first, last; } sFixtureBlocks[] =
{
    [COTTAGE_FIXTURE_CATALOGUE] = {METATILE_PinestampCottage_Catalogue_First, METATILE_PinestampCottage_Catalogue_Last},
    [COTTAGE_FIXTURE_BED]       = {METATILE_PinestampCottage_Bed_First, METATILE_PinestampCottage_Bed_Last},
    [COTTAGE_FIXTURE_TABLE]     = {METATILE_PinestampCottage_WorkTable_First, METATILE_PinestampCottage_WorkTable_Last},
    [COTTAGE_FIXTURE_KITCHEN]   = {METATILE_PinestampCottage_Kitchen_First, METATILE_PinestampCottage_Kitchen_Last},
    [COTTAGE_FIXTURE_FIREWOOD]  = {METATILE_PinestampCottage_Firewood_First, METATILE_PinestampCottage_Firewood_Last},
};

static struct SecretBase *GetBase(void)
{
    return &gSaveBlock1Ptr->secretBases[0];
}

bool32 CurMapIsCottage(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_PINESTAMP_COTTAGE)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_PINESTAMP_COTTAGE);
}

// ---------------------------------------------------------------- the way through

// `cells` is COTTAGE_CELLS of enum CottageCell. Whether somebody who comes in at the door can get to everything that's built
// in, and to where the player is, if they're in the room
bool32 Cottage_IsWayClear(const u8 *cells, s32 playerX, s32 playerY)
{
    static const s8 sSteps[][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    u8 reached[COTTAGE_CELLS] = {0}, queue[COTTAGE_CELLS];
    u32 i, cell, head = 0, tail = 0, wanted = 0, found = 0;
    s32 x, y;

    for (cell = 0; cell < COTTAGE_CELLS; cell++)
    {
        if (cells[cell] >= COTTAGE_CELL_FIXTURES && cells[cell] < COTTAGE_CELL_FIXTURES + COTTAGE_FIXTURE_COUNT)
            wanted |= 1 << cells[cell];
        if (cells[cell] == COTTAGE_CELL_DOOR && tail == 0)
        {
            queue[tail++] = cell;
            reached[cell] = TRUE;
        }
    }
    while (head < tail)
    {
        cell = queue[head++];
        for (i = 0; i < ARRAY_COUNT(sSteps); i++)
        {
            u32 next;

            x = cell % COTTAGE_WIDTH + sSteps[i][0];
            y = cell / COTTAGE_WIDTH + sSteps[i][1];
            if (x < 0 || y < 0 || x >= COTTAGE_WIDTH || y >= COTTAGE_HEIGHT)
                continue;
            next = x + y * COTTAGE_WIDTH;
            if (cells[next] >= COTTAGE_CELL_FIXTURES)
                found |= 1 << cells[next];
            if (reached[next] || (cells[next] != COTTAGE_CELL_OPEN && cells[next] != COTTAGE_CELL_DOOR))
                continue;
            reached[next] = TRUE;
            queue[tail++] = next;
        }
    }
    if (playerX != NOBODY && !reached[playerX + playerY * COTTAGE_WIDTH])
        return FALSE;
    return (found & wanted) == wanted;
}

// Only what's certain to let the player by. Anything clever, like the slide, counts as in the way
static bool32 IsOpen(s32 mapX, s32 mapY)
{
    u32 behavior = MapGridGetMetatileBehaviorAt(mapX, mapY), elevation = MapGridGetElevationAt(mapX, mapY);

    if (MapGridGetCollisionAt(mapX, mapY) || (elevation != 3 && elevation != 0))
        return FALSE;
    switch (behavior)
    {
    case MB_NORMAL:
    case MB_SECRET_BASE_DECORATION:
    case MB_SECRET_BASE_BALLOON:
    case MB_SECRET_BASE_GLITTER_MAT:
    case MB_SECRET_BASE_JUMP_MAT:
    case MB_SECRET_BASE_SPIN_MAT:
    case MB_SECRET_BASE_SOUND_MAT:
    case MB_HOLDS_SMALL_DECORATION:
    case MB_HOLDS_LARGE_DECORATION:
        return TRUE;
    }
    return FALSE;
}

enum CottageFixture Cottage_GetFixtureAt(s32 mapX, s32 mapY)
{
    u32 fixture, metatile = MapGridGetMetatileIdAt(mapX, mapY);

    for (fixture = 0; fixture < ARRAY_COUNT(sFixtureBlocks); fixture++)
    {
        if (metatile >= sFixtureBlocks[fixture].first && metatile <= sFixtureBlocks[fixture].last)
            return fixture;
    }
    return COTTAGE_FIXTURE_NONE;
}

// The room as it is on the map now. The dolls aren't on the map, so they come from the save
static void ReadRoom(u8 *cells)
{
    u32 i, x, y, fixture;
    const struct SecretBase *base = GetBase();

    for (i = 0; i < COTTAGE_CELLS; i++)
    {
        x = i % COTTAGE_WIDTH + MAP_OFFSET;
        y = i / COTTAGE_WIDTH + MAP_OFFSET;
        fixture = Cottage_GetFixtureAt(x, y);
        if (fixture != COTTAGE_FIXTURE_NONE)
            cells[i] = COTTAGE_CELL_FIXTURES + fixture;
        else if (MetatileBehavior_IsSouthArrowWarp(MapGridGetMetatileBehaviorAt(x, y)))
            cells[i] = COTTAGE_CELL_DOOR;
        else
            cells[i] = IsOpen(x, y) ? COTTAGE_CELL_OPEN : COTTAGE_CELL_BLOCKED;
    }
    for (i = 0; i < DECOR_MAX_SECRET_BASE; i++)
    {
        x = base->decorationPositions[i] >> 4;
        y = base->decorationPositions[i] & 0xF;
        if (base->decorations[i] != DECOR_NONE && gDecorations[base->decorations[i]].permission == DECORPERM_SPRITE && y < COTTAGE_HEIGHT)
            cells[x + y * COTTAGE_WIDTH] = COTTAGE_CELL_BLOCKED;
    }
}

// ---------------------------------------------------------------- putting things down

// Whether it goes there: the same rules as CanPlaceDecoration, which knows about the player and the cursor as well.
// (x, y) is its bottom left cell
static bool32 DoesItFit(u32 decor, s32 x, s32 y)
{
    s32 i, j, width, height;
    const struct Decoration *decoration = &gDecorations[decor];

    GetDecorationSize(decor, &width, &height);
    if (decoration->permission == DECORPERM_SPRITE)
        height = 1; // a big doll leans over the cell behind
    if (x < 0 || y >= COTTAGE_HEIGHT || x + width > COTTAGE_WIDTH || y - height + 1 < 0)
        return FALSE;
    for (j = 0; j < height; j++)
    {
        for (i = 0; i < width; i++)
        {
            u32 behavior = MapGridGetMetatileBehaviorAt(x + i + MAP_OFFSET, y - j + MAP_OFFSET);

            switch (decoration->permission)
            {
            case DECORPERM_SPRITE:
                if (behavior != MB_HOLDS_LARGE_DECORATION && (behavior != MB_HOLDS_SMALL_DECORATION || decoration->shape == DECORSHAPE_1x2))
                    return FALSE;
                break;
            case DECORPERM_NA_WALL:
                if (behavior != MB_SECRET_BASE_NORTH_WALL)
                    return FALSE;
                break;
            case DECORPERM_BEHIND_FLOOR:
                if (behavior != MB_NORMAL && (j != height - 1 || behavior != MB_SECRET_BASE_NORTH_WALL))
                    return FALSE;
                break;
            default:
                if (behavior != MB_NORMAL)
                    return FALSE;
                break;
            }
        }
    }
    return TRUE;
}

// The cells a decoration can cover are never more than 16 altogether. FALSE if there's no getting past it, and then the
// room's as it was before
static bool32 TryDraw(u32 decor, s32 x, s32 y, bool32 keep, s32 playerX, s32 playerY)
{
    u8 cells[COTTAGE_CELLS];
    u16 before[16];
    s32 i, width, height;
    bool32 clear, isDoll = (gDecorations[decor].permission == DECORPERM_SPRITE);

    GetDecorationSize(decor, &width, &height);
    for (i = 0; i < width * height && !isDoll; i++)
        before[i] = gBackupMapLayout.map[x + i % width + MAP_OFFSET + gBackupMapLayout.width * (y - i / width + MAP_OFFSET)];
    if (!isDoll)
        ShowDecorationOnMap(x + MAP_OFFSET, y + MAP_OFFSET, decor);
    ReadRoom(cells);
    if (isDoll)
        cells[x + y * COTTAGE_WIDTH] = COTTAGE_CELL_BLOCKED;
    clear = Cottage_IsWayClear(cells, playerX, playerY);
    for (i = 0; i < width * height && !isDoll && !(clear && keep); i++)
        gBackupMapLayout.map[x + i % width + MAP_OFFSET + gBackupMapLayout.width * (y - i / width + MAP_OFFSET)] = before[i];
    return clear;
}

// enum CottagePlacement. Pass -1 for the player's position if they aren't in the room
u32 Cottage_CheckPlacement(u32 decor, s32 x, s32 y, s32 playerX, s32 playerY)
{
    if (!DoesItFit(decor, x, y))
        return COTTAGE_PLACE_CANT;
    return TryDraw(decor, x, y, FALSE, playerX, playerY) ? COTTAGE_PLACE_FITS : COTTAGE_PLACE_IN_WAY;
}

// ---------------------------------------------------------------- the room

// An old save may have a real secret base in slot 0. The cottage takes it over, empty
void Cottage_ClaimBase(void)
{
    struct SecretBase *base = GetBase();
    u32 received = base->numSecretBasesReceived;

    if (base->secretBaseId == 0)
        return;
    memset(base, 0, sizeof(*base));
    base->numSecretBasesReceived = received;
}

void Cottage_PackAway(void)
{
    memset(GetBase()->decorations, DECOR_NONE, sizeof(GetBase()->decorations));
    memset(GetBase()->decorationPositions, 0, sizeof(GetBase()->decorationPositions));
}

u32 Cottage_CountPlaced(void)
{
    u32 i, count = 0;

    for (i = 0; i < DECOR_MAX_SECRET_BASE; i++)
        count += (GetBase()->decorations[i] != DECOR_NONE);
    return count;
}

static void CopyFromStart(const struct CottagePart *part)
{
    const struct MapLayout *start = GetMapLayout(LAYOUT_PINESTAMP_COTTAGE_START);
    u32 x, y;

    for (y = part->y0; y <= part->y1; y++)
    {
        for (x = part->x0; x <= part->x1; x++)
            MapGridSetMetatileEntryAt(x + MAP_OFFSET, y + MAP_OFFSET, start->map[x + y * start->width]);
    }
}

// From InitSecretBaseAppearance, once the map's loaded and before anybody sees it. Anything that no longer fits goes back to
// the catalogue, so the room can be changed without leaving a save with a wardrobe across the door
void Cottage_SetUpRoom(void)
{
    u32 i, dolls;
    struct SecretBase *base = GetBase();
    u8 decorations[DECOR_MAX_SECRET_BASE], positions[DECOR_MAX_SECRET_BASE];

    Cottage_ClaimBase();
    for (i = 0; i < ARRAY_COUNT(sParts); i++)
    {
        if (!Allotment_HasUpgrade(sParts[i].upgrade))
            CopyFromStart(&sParts[i]);
    }

    memcpy(decorations, base->decorations, sizeof(decorations));
    memcpy(positions, base->decorationPositions, sizeof(positions));
    Cottage_PackAway();
    for (dolls = FALSE; dolls <= TRUE; dolls++) // after what they sit on
    {
        for (i = 0; i < DECOR_MAX_SECRET_BASE; i++)
        {
            s32 x = positions[i] >> 4, y = positions[i] & 0xF;

            if (decorations[i] == DECOR_NONE || decorations[i] > NUM_DECORATIONS
             || (gDecorations[decorations[i]].permission == DECORPERM_SPRITE) != dolls)
                continue;
            if (!DoesItFit(decorations[i], x, y) || !TryDraw(decorations[i], x, y, TRUE, NOBODY, NOBODY))
                continue;
            base->decorations[i] = decorations[i];
            base->decorationPositions[i] = positions[i];
        }
    }
}

const u8 *Cottage_GetInteractedScript(s32 mapX, s32 mapY)
{
    if (!CurMapIsCottage())
        return NULL;
    switch (Cottage_GetFixtureAt(mapX, mapY))
    {
    case COTTAGE_FIXTURE_CATALOGUE:
        return PinestampCottage_EventScript_Catalogue;
    case COTTAGE_FIXTURE_BED:
        return PinestampCottage_EventScript_Bed;
    case COTTAGE_FIXTURE_TABLE:
        return PinestampCottage_EventScript_WorkTable;
    case COTTAGE_FIXTURE_KITCHEN:
        return PinestampCottage_EventScript_Kitchen;
    case COTTAGE_FIXTURE_FIREWOOD:
        return PinestampCottage_EventScript_Firewood;
    default:
        return NULL;
    }
}

// ---------------------------------------------------------------- scripts

// ON_TRANSITION. This is the player's own secret base
void Cottage_EnterRoom(void)
{
    VarSet(VAR_CURRENT_SECRET_BASE, 0);
    InitSecretBaseVars();
}

// VAR_RESULT = how many are out, STR_VAR_1 = the same, VAR_0x8004 = how many the player has altogether
void Cottage_CountFurniture(void)
{
    gSpecialVar_Result = Cottage_CountPlaced();
    gSpecialVar_0x8004 = GetNumOwnedDecorations();
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// While the screen's dark
void Cottage_PackEverything(void)
{
    u32 x, y;
    const struct MapLayout *layout = gMapHeader.mapLayout;

    Cottage_PackAway();
    if (!CurMapIsCottage())
        return;
    HideSecretBaseDecorationSprites();
    for (y = 0; y < COTTAGE_HEIGHT; y++)
    {
        for (x = 0; x < COTTAGE_WIDTH; x++)
            MapGridSetMetatileEntryAt(x + MAP_OFFSET, y + MAP_OFFSET, layout->map[x + y * layout->width]);
    }
    Cottage_SetUpRoom();
    DrawWholeMapView();
}

// VAR_0x8005 = its flag. setflag can't take one from a variable
void Cottage_HideDoll(void)
{
    FlagSet(gSpecialVar_0x8005);
}

// Two of most things the farm gives, and the biggest there are
void Cottage_DebugFurniture(void)
{
    static const u8 sDecorations[] =
    {
        DECOR_SMALL_DESK, DECOR_RAGGED_DESK, DECOR_CAMP_DESK, DECOR_SMALL_CHAIR, DECOR_SMALL_CHAIR, DECOR_RAGGED_CHAIR, DECOR_CAMP_CHAIR,
        DECOR_RED_PLANT, DECOR_COLORFUL_PLANT, DECOR_BIG_PLANT, DECOR_FENCE_WIDTH, DECOR_FENCE_WIDTH, DECOR_FENCE_LENGTH, DECOR_FENCE_LENGTH,
        DECOR_ROUND_TV, DECOR_SURF_MAT, DECOR_SPIN_MAT, DECOR_SKY_POSTER, DECOR_BALL_POSTER, DECOR_SKITTY_DOLL, DECOR_SNORLAX_DOLL,
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sDecorations); i++)
        DecorationAdd(sDecorations[i]);
}
