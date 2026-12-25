// Orchid W7: Marlin Co.'s warehouses at the Industrial Park and Matt's ship (docs/orchid/water_plant_w7.md).
// The puzzles are proved by dev_scripts/water_plant/w7_proofs.py on the same squares the maps have: change a rule here and run it again.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "marlin_co.h"
#include "overworld.h"
#include "script.h"
#include "constants/event_objects.h"
#include "constants/maps.h"

struct MarlinSquare
{
    u8 x, y;
    u16 block;        // with its collision bit; the square's height stays the map's
};

#include "data/marlin_co_unit4.h"
#include "data/marlin_co_unit1.h"

// each room's puzzle states, in the order its scripts number them (VAR_0x8004)
struct MarlinState
{
    u16 map;
    const struct MarlinSquare *on, *off;
    u16 count;
};

#define STATE(m, s) {m, s, s##_Undo, ARRAY_COUNT(s)}
static const struct MarlinState sStates[] =
{
    STATE(MAP_INDUSTRIAL_PARK_UNIT4, sUnit4_Turned),          // the belts turned round
    STATE(MAP_INDUSTRIAL_PARK_UNIT1, sUnit1_P),               // the crane's container on the stairs' landing
    STATE(MAP_INDUSTRIAL_PARK_UNIT1, sUnit1_Q),               // ... in the passage from Unit 3's door
};

struct PalletArea
{
    u16 map;          // MAP_GROUP << 8 | MAP_NUM
    u8 x0, y0, x1, y1; // the bay's floor, inclusive, without MAP_OFFSET
};

static const struct PalletArea sPalletAreas[] =
{
    {MAP_INDUSTRIAL_PARK_UNIT2, 12, 4, 22, 10},
};

static const struct PalletArea *GetPalletArea(void)
{
    u32 i, here = gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum;

    for (i = 0; i < ARRAY_COUNT(sPalletAreas); i++)
        if (sPalletAreas[i].map == here)
            return &sPalletAreas[i];
    return NULL;
}

bool32 MarlinCo_IsPallet(u32 graphicsId)
{
    return graphicsId == OBJ_EVENT_GFX_MARLIN_PALLET;
}

// A pallet stops at the edge of its bay, so it can never block the way in or out
bool32 MarlinCo_StopsPallet(s32 x, s32 y)
{
    const struct PalletArea *a = GetPalletArea();

    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    return a != NULL && (x < a->x0 || x > a->x1 || y < a->y0 || y > a->y1);
}

// A pushed pallet's template keeps its place, so it stays put when it goes off the screen and comes back. Leaving the map puts them all back
void MarlinCo_PalletPushed(struct ObjectEvent *pallet)
{
    if (MarlinCo_IsPallet(pallet->graphicsId))
        SetObjEventTemplateCoords(pallet->localId, pallet->currentCoords.x - MAP_OFFSET, pallet->currentCoords.y - MAP_OFFSET);
}

// A locked door once its code is keyed in, a shutter once its power is on: the block stays as it is, and the square can be walked into
void MarlinCo_OpenSquare(struct ScriptContext *ctx)
{
    s32 x = gSpecialVar_0x8004 + MAP_OFFSET, y = gSpecialVar_0x8005 + MAP_OFFSET;

    MapGridSetMetatileIdAt(x, y, MapGridGetMetatileIdAt(x, y));     // the id alone: collision clear, elevation kept by the map
}

// Paints one of this room's states (VAR_0x8004, numbered from 0) on (VAR_0x8005 TRUE) or off: its squares as w7_install.py packed them
void MarlinCo_PaintState(struct ScriptContext *ctx)
{
    u32 i, n = 0, here = gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum;

    for (i = 0; i < ARRAY_COUNT(sStates); i++)
    {
        if (sStates[i].map != here)
            continue;
        if (n++ == gSpecialVar_0x8004)
        {
            const struct MarlinSquare *sq = gSpecialVar_0x8005 ? sStates[i].on : sStates[i].off;
            u32 j;

            for (j = 0; j < sStates[i].count; j++)
                MapGridSetMetatileIdAt(sq[j].x + MAP_OFFSET, sq[j].y + MAP_OFFSET, sq[j].block);
            return;
        }
    }
}
