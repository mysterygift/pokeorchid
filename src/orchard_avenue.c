// Orchard Avenue: the shopping strip in the Changu Airport terminal that the player runs for Lee Commerce
// (docs/orchid/orchard_avenue.md). State is gSaveBlock3Ptr->orchard; level 0 means Lee's offer hasn't been accepted.
// So far: the hall, its shops and Lee's scene. Shoppers, money and stock come in later phases.
#include "global.h"
#include "event_data.h"
#include "fieldmap.h"
#include "orchard_avenue.h"
#include "random.h"
#include "string_util.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/map_event_ids.h"
#include "constants/metatile_labels.h"
#include "constants/vars.h"

#define ORCHARD_FLAG_MET_LEE (1 << 0)

// The hall: plots are 4 blocks apart, 3 wide and 4 high, along the top of the map
#define PLOT_X(plot)      (2 + (plot) * 4)
#define PLOT_Y            0
#define STALL_WIDTH       3
#define STALL_HEIGHT      4
#define STALL_COUNTER_ROW 3

// Each plot's owner is hidden by FLAG_TEMP_11 + plot while it is empty and drawn from OBJ_EVENT_GFX_VAR_0 + plot.
#define PLOT_FLAG(plot)   (FLAG_TEMP_11 + (plot))
#define PLOT_VAR(plot)    (VAR_OBJ_GFX_ID_0 + (plot))

// Plots open from the middle outwards, so the first shops are the ones by the entrance.
static const u8 sPlotOrder[ORCHARD_PLOT_COUNT] = {3, 4, 2, 5, 1, 6, 0, 7};

// The avenue level at which each further plot becomes available
static const u8 sPlotLevels[ORCHARD_PLOT_COUNT] = {1, 1, 3, 5, 8, 12, 16, 20};

// Only sprites on the shared NPC palettes
static const u16 sOwnerGraphicsIds[ORCHARD_SHOP_TYPE_COUNT][2] =
{
    [ORCHARD_SHOP_NONE]     = {OBJ_EVENT_GFX_MART_EMPLOYEE,      OBJ_EVENT_GFX_MART_EMPLOYEE},
    [ORCHARD_SHOP_RAFFLE]   = {OBJ_EVENT_GFX_ROOFTOP_SALE_WOMAN, OBJ_EVENT_GFX_MAN_2},
    [ORCHARD_SHOP_SALON]    = {OBJ_EVENT_GFX_BEAUTY,             OBJ_EVENT_GFX_WOMAN_2},
    [ORCHARD_SHOP_DOJO]     = {OBJ_EVENT_GFX_BLACK_BELT,         OBJ_EVENT_GFX_EXPERT_M},
    [ORCHARD_SHOP_MARKET]   = {OBJ_EVENT_GFX_MART_EMPLOYEE,      OBJ_EVENT_GFX_MAN_3},
    [ORCHARD_SHOP_FLORIST]  = {OBJ_EVENT_GFX_EXPERT_F,           OBJ_EVENT_GFX_WOMAN_1},
    [ORCHARD_SHOP_ANTIQUES] = {OBJ_EVENT_GFX_OLD_MAN,            OBJ_EVENT_GFX_MANIAC},
    [ORCHARD_SHOP_CAFE]     = {OBJ_EVENT_GFX_COOK,               OBJ_EVENT_GFX_POKEFAN_F},
    [ORCHARD_SHOP_NURSERY]  = {OBJ_EVENT_GFX_OLD_WOMAN,          OBJ_EVENT_GFX_WOMAN_4},
};

static const u8 sDefaultName[] = _("Orchard Avenue");

STATIC_ASSERT(sizeof(sDefaultName) <= ORCHARD_NAME_LENGTH + 1, OrchardAvenueDefaultNameFits);

u32 OrchardAvenue_GetPlotCount(u32 level)
{
    u32 count = 0;

    while (count < ORCHARD_PLOT_COUNT && level >= sPlotLevels[count])
        count++;
    return count;
}

// The next plot to open at the avenue's level, or ORCHARD_PLOT_COUNT if they're all taken.
u32 OrchardAvenue_GetFreePlot(void)
{
    u32 i, count = OrchardAvenue_GetPlotCount(gSaveBlock3Ptr->orchard.level);

    for (i = 0; i < count; i++)
    {
        if (gSaveBlock3Ptr->orchard.shops[sPlotOrder[i]].type == ORCHARD_SHOP_NONE)
            return sPlotOrder[i];
    }
    return ORCHARD_PLOT_COUNT;
}

u16 OrchardAvenue_GetOwnerGraphicsId(u32 type, u32 owner)
{
    if (type >= ORCHARD_SHOP_TYPE_COUNT)
        type = ORCHARD_SHOP_NONE;
    return sOwnerGraphicsIds[type][owner % ARRAY_COUNT(sOwnerGraphicsIds[0])];
}

// The tileset keeps two 4x4 stalls side by side (dev_scripts/orchard_avenue/build.py).
u32 OrchardAvenue_GetStallMetatile(u32 type, u32 row, u32 column)
{
    if (type >= ORCHARD_SHOP_TYPE_COUNT)
        type = ORCHARD_SHOP_NONE;
    return METATILE_OrchardAvenue_Stalls + type / 2 * 32 + type % 2 * 4 + row * 8 + column;
}

bool32 OrchardAvenue_OpenShopOnPlot(u32 plot, u32 type)
{
    struct OrchardShop *shop;

    if (plot >= ORCHARD_PLOT_COUNT || type == ORCHARD_SHOP_NONE || type >= ORCHARD_SHOP_TYPE_COUNT)
        return FALSE;

    shop = &gSaveBlock3Ptr->orchard.shops[plot];
    memset(shop, 0, sizeof(*shop));
    shop->type = type;
    shop->rank = 1;
    shop->owner = Random() % ARRAY_COUNT(sOwnerGraphicsIds[0]);
    return TRUE;
}

static void SetUpOwner(u32 plot)
{
    struct OrchardShop *shop = &gSaveBlock3Ptr->orchard.shops[plot];

    VarSet(PLOT_VAR(plot), OrchardAvenue_GetOwnerGraphicsId(shop->type, shop->owner));
    if (shop->type == ORCHARD_SHOP_NONE)
        FlagSet(PLOT_FLAG(plot));
    else
        FlagClear(PLOT_FLAG(plot));
}

// ---------------------------------------------------------------- scripts

// VAR_RESULT = ORCHARD_STATE_*
void OrchardAvenue_GetState(void)
{
    if (gSaveBlock3Ptr->orchard.level != 0)
        gSpecialVar_Result = ORCHARD_STATE_OPEN;
    else if (gSaveBlock3Ptr->orchard.flags & ORCHARD_FLAG_MET_LEE)
        gSpecialVar_Result = ORCHARD_STATE_OFFERED;
    else
        gSpecialVar_Result = ORCHARD_STATE_NEW;
}

// ON_TRANSITION, before the map's objects spawn
void OrchardAvenue_SetUpOwners(void)
{
    u32 plot;

    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
        SetUpOwner(plot);
}

// ON_LOAD, and after a shop changes (followed by DrawWholeMapView)
void OrchardAvenue_DrawShops(void)
{
    u32 plot, row, column;

    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
    {
        for (row = 0; row < STALL_HEIGHT; row++)
        {
            for (column = 0; column < STALL_WIDTH; column++)
                MapGridSetMetatileIdAt(PLOT_X(plot) + column + MAP_OFFSET, PLOT_Y + row + MAP_OFFSET,
                    OrchardAvenue_GetStallMetatile(gSaveBlock3Ptr->orchard.shops[plot].type, row, column) | MAPGRID_IMPASSABLE);
        }
    }
}

void OrchardAvenue_MeetLee(void)
{
    gSaveBlock3Ptr->orchard.flags |= ORCHARD_FLAG_MET_LEE;
}

void OrchardAvenue_AcceptOffer(void)
{
    if (gSaveBlock3Ptr->orchard.level == 0)
    {
        gSaveBlock3Ptr->orchard.level = 1;
        StringCopy(gSaveBlock3Ptr->orchard.name, sDefaultName);
    }
}

// VAR_0x8004 = ORCHARD_SHOP_*. Opens it on the next free plot and sets up its owner.
// VAR_RESULT = TRUE if there was a plot; VAR_0x8005 = the owner's local id, for addobject.
void OrchardAvenue_OpenShop(void)
{
    u32 plot = OrchardAvenue_GetFreePlot();

    gSpecialVar_Result = OrchardAvenue_OpenShopOnPlot(plot, gSpecialVar_0x8004);
    if (gSpecialVar_Result)
    {
        SetUpOwner(plot);
        gSpecialVar_0x8005 = LOCALID_ORCHARD_OWNER_0 + plot;
    }
}

// VAR_RESULT = the ORCHARD_SHOP_* of the owner being talked to
void OrchardAvenue_GetTalkedToShop(void)
{
    u32 plot = gSpecialVar_LastTalked - LOCALID_ORCHARD_OWNER_0;

    gSpecialVar_Result = plot < ORCHARD_PLOT_COUNT ? gSaveBlock3Ptr->orchard.shops[plot].type : ORCHARD_SHOP_NONE;
}

// ---------------------------------------------------------------- debug menu

void OrchardAvenue_DebugReset(void)
{
    memset(&gSaveBlock3Ptr->orchard, 0, sizeof(gSaveBlock3Ptr->orchard));
}

// One of each shop, at the top level
void OrchardAvenue_DebugOpenAll(void)
{
    u32 plot;

    OrchardAvenue_DebugReset();
    OrchardAvenue_MeetLee();
    OrchardAvenue_AcceptOffer();
    gSaveBlock3Ptr->orchard.level = ORCHARD_MAX_LEVEL;
    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
        OrchardAvenue_OpenShopOnPlot(plot, ORCHARD_SHOP_RAFFLE + plot);
}
