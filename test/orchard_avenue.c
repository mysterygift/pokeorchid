#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "orchard_avenue.h"
#include "test/test.h"
#include "constants/event_objects.h"
#include "constants/metatile_labels.h"

TEST("Orchard Avenue: the save data is the planned size")
{
    EXPECT_EQ(sizeof(struct OrchardShop), 8);
    EXPECT_EQ(sizeof(struct OrchardAvenue), 104);
}

TEST("Orchard Avenue: Lee's offer goes from new to made to accepted")
{
    OrchardAvenue_DebugReset();
    OrchardAvenue_GetState();
    EXPECT_EQ(gSpecialVar_Result, ORCHARD_STATE_NEW);
    OrchardAvenue_MeetLee();
    OrchardAvenue_GetState();
    EXPECT_EQ(gSpecialVar_Result, ORCHARD_STATE_OFFERED);
    OrchardAvenue_AcceptOffer();
    OrchardAvenue_GetState();
    EXPECT_EQ(gSpecialVar_Result, ORCHARD_STATE_OPEN);
}

TEST("Orchard Avenue: plots open with the avenue's level, two at first and eight by level 20")
{
    u32 level, count, last = 0;

    EXPECT_EQ(OrchardAvenue_GetPlotCount(0), 0);
    EXPECT_EQ(OrchardAvenue_GetPlotCount(1), 2);
    EXPECT_EQ(OrchardAvenue_GetPlotCount(19), 7);
    EXPECT_EQ(OrchardAvenue_GetPlotCount(20), 8);
    for (level = 0; level <= ORCHARD_MAX_LEVEL; level++)
    {
        count = OrchardAvenue_GetPlotCount(level);
        EXPECT_GE(count, last);
        EXPECT_LE(count, ORCHARD_PLOT_COUNT);
        last = count;
    }
}

TEST("Orchard Avenue: the first two shops take the plots by the entrance and there's no third")
{
    u32 plot, open = 0;

    OrchardAvenue_DebugReset();
    OrchardAvenue_AcceptOffer();
    gSpecialVar_0x8004 = ORCHARD_SHOP_CAFE;
    OrchardAvenue_OpenShop();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    gSpecialVar_0x8004 = ORCHARD_SHOP_DOJO;
    OrchardAvenue_OpenShop();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    gSpecialVar_0x8004 = ORCHARD_SHOP_MARKET;
    OrchardAvenue_OpenShop();
    EXPECT_EQ(gSpecialVar_Result, FALSE);

    EXPECT_EQ(gSaveBlock3Ptr->orchard.shops[3].type, ORCHARD_SHOP_CAFE);
    EXPECT_EQ(gSaveBlock3Ptr->orchard.shops[4].type, ORCHARD_SHOP_DOJO);
    EXPECT_EQ(gSaveBlock3Ptr->orchard.shops[3].rank, 1);
    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
        open += (gSaveBlock3Ptr->orchard.shops[plot].type != ORCHARD_SHOP_NONE);
    EXPECT_EQ(open, 2);
}

TEST("Orchard Avenue: empty plots hide their owner and open ones show them")
{
    u32 plot;

    OrchardAvenue_DebugReset();
    OrchardAvenue_AcceptOffer();
    gSpecialVar_0x8004 = ORCHARD_SHOP_FLORIST;
    OrchardAvenue_OpenShop();
    OrchardAvenue_SetUpOwners();
    for (plot = 0; plot < ORCHARD_PLOT_COUNT; plot++)
        EXPECT_EQ(FlagGet(FLAG_TEMP_11 + plot), gSaveBlock3Ptr->orchard.shops[plot].type == ORCHARD_SHOP_NONE);
}

TEST("Orchard Avenue: a shop that doesn't exist can't open")
{
    OrchardAvenue_DebugReset();
    EXPECT_EQ(OrchardAvenue_OpenShopOnPlot(0, ORCHARD_SHOP_NONE), FALSE);
    EXPECT_EQ(OrchardAvenue_OpenShopOnPlot(0, ORCHARD_SHOP_TYPE_COUNT), FALSE);
    EXPECT_EQ(OrchardAvenue_OpenShopOnPlot(ORCHARD_PLOT_COUNT, ORCHARD_SHOP_CAFE), FALSE);
    EXPECT_EQ(gSaveBlock3Ptr->orchard.shops[0].type, ORCHARD_SHOP_NONE);
}

TEST("Orchard Avenue: every owner's sprite is in the build and on a shared palette")
{
    u32 type, owner;
    const struct ObjectEventGraphicsInfo *info;

    for (type = 0; type < ORCHARD_SHOP_TYPE_COUNT; type++)
    {
        for (owner = 0; owner < 2; owner++)
        {
            info = GetObjectEventGraphicsInfo(OrchardAvenue_GetOwnerGraphicsId(type, owner));
            EXPECT(info != NULL);
            EXPECT(info->paletteTag >= OBJ_EVENT_PAL_TAG_NPC_1 && info->paletteTag <= OBJ_EVENT_PAL_TAG_NPC_4);
        }
    }
}

TEST("Orchard Avenue: stall metatiles match the tileset's labels")
{
    EXPECT_EQ(OrchardAvenue_GetStallMetatile(ORCHARD_SHOP_NONE, 0, 0), METATILE_OrchardAvenue_Stalls);
    EXPECT_EQ(OrchardAvenue_GetStallMetatile(ORCHARD_SHOP_RAFFLE, 0, 0), METATILE_OrchardAvenue_Stall_Raffle);
    EXPECT_EQ(OrchardAvenue_GetStallMetatile(ORCHARD_SHOP_MARKET, 0, 0), METATILE_OrchardAvenue_Stall_Market);
    EXPECT_EQ(OrchardAvenue_GetStallMetatile(ORCHARD_SHOP_CAFE, 3, 2), METATILE_OrchardAvenue_Stall_Cafe + 3 * 8 + 2);
    EXPECT_EQ(OrchardAvenue_GetStallMetatile(ORCHARD_SHOP_NURSERY, 0, 0), METATILE_OrchardAvenue_Stall_Nursery);
}
