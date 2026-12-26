// Orchid W7: Marlin Co.'s warehouses at the Industrial Park and Matt's ship (docs/orchid/water_plant_w7.md).
// The puzzles are proved by dev_scripts/water_plant/w7_proofs.py on the same squares the maps have: change a rule here and run it again.
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "event_data.h"
#include "fieldmap.h"
#include "marlin_co.h"
#include "overworld.h"
#include "script.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/water_plant.h"

struct MarlinSquare
{
    u8 x, y;
    u16 block;        // with its collision bit; the square's height stays the map's, unless the state gives one (the deck's)
};

#include "data/marlin_co_unit4.h"
#include "data/marlin_co_unit1.h"
#include "data/marlin_co_deck.h"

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
    STATE(MAP_MATT_SHIP_DECK, sDeck_C1_lo),                   // crane 1's box low in its aisle (VAR_TEMP_1 1)
    STATE(MAP_MATT_SHIP_DECK, sDeck_C1_hi),                   // ... high (2)
    STATE(MAP_MATT_SHIP_DECK, sDeck_C2_lo),                   // crane 2's box low in its aisle (VAR_TEMP_2 1)
    STATE(MAP_MATT_SHIP_DECK, sDeck_C2_hi),                   // ... high (2)
    STATE(MAP_MATT_SHIP_DECK, sDeck_GateOpen),                // the gate across the near walkway, powered
    STATE(MAP_MATT_SHIP_DECK, sDeck_DoorOpen),                // the tower's door, powered
};

struct PalletArea
{
    u16 map;          // MAP_GROUP << 8 | MAP_NUM
    u8 x0, y0, x1, y1; // the bay's floor, inclusive, without MAP_OFFSET
};

static const struct PalletArea sPalletAreas[] =
{
    {MAP_INDUSTRIAL_PARK_UNIT2, 12, 4, 22, 10},
    {MAP_MATT_SHIP_HOLD, 4, 9, 9, 10},          // the crates by the cartons; the one by the cages is outside it, so it never moves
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

// The other way: the square at (VAR_0x8004, VAR_0x8005) becomes solid again, its block as it is (a shutter losing its power)
void MarlinCo_CloseSquare(struct ScriptContext *ctx)
{
    s32 x = gSpecialVar_0x8004 + MAP_OFFSET, y = gSpecialVar_0x8005 + MAP_OFFSET;

    MapGridSetMetatileIdAt(x, y, MapGridGetMetatileIdAt(x, y) | 1 << MAPGRID_COLLISION_SHIFT);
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
            {
                if (sq[j].block & MAPGRID_ELEVATION_MASK)                // the deck's states carry the square's height too
                    MapGridSetMetatileEntryAt(sq[j].x + MAP_OFFSET, sq[j].y + MAP_OFFSET, sq[j].block);
                else
                    MapGridSetMetatileIdAt(sq[j].x + MAP_OFFSET, sq[j].y + MAP_OFFSET, sq[j].block);
            }
            return;
        }
    }
}

// ---- Matt's ship: the pump room, the valve hall's water (src/data/matt_ship_pumproom.h, made by w7_install.py) ----
#include "data/matt_ship_pumproom.h"

static const u16 sValveFlags[] =
{
    FLAG_MATT_SHIP_VALVE_0, FLAG_MATT_SHIP_VALVE_1, FLAG_MATT_SHIP_VALVE_2,
    FLAG_MATT_SHIP_VALVE_3, FLAG_MATT_SHIP_VALVE_4, FLAG_MATT_SHIP_VALVE_5,
};

static u32 GetPumpSetting(void)
{
    u32 i, bits = MATT_SHIP_PUMP_START;

    for (i = 0; i < ARRAY_COUNT(sValveFlags); i++)
        if (FlagGet(sValveFlags[i]))
            bits ^= 1 << i;
    return bits;
}

static void PaintPumpRoom(void)
{
    u32 i, bits = GetPumpSetting();

    for (i = 0; i < ARRAY_COUNT(sPumpSquares); i++)
        MapGridSetMetatileIdAt(sPumpSquares[i].x + MAP_OFFSET, sPumpSquares[i].y + MAP_OFFSET, sPumpSquares[i].blocks[bits]);
}

void MattShip_PumpPaint(struct ScriptContext *ctx)
{
    PaintPumpRoom();
}

// Turns valve VAR_0x8004 (0 to 5) and repaints. VAR_RESULT: PUMP_TO_*, where the water now ends
void MattShip_PumpTurn(struct ScriptContext *ctx)
{
    u32 flag = sValveFlags[gSpecialVar_0x8004 % ARRAY_COUNT(sValveFlags)];

    if (FlagGet(flag))
        FlagClear(flag);
    else
        FlagSet(flag);
    PaintPumpRoom();
    DrawWholeMapView();
    gSpecialVar_Result = sPumpEnds[GetPumpSetting()];
}

// VAR_RESULT: PUMP_TO_*, where the water ends as the valves stand
void MattShip_PumpEnd(struct ScriptContext *ctx)
{
    gSpecialVar_Result = sPumpEnds[GetPumpSetting()];
}

// ---- Matt's ship: the engine room's switchboard ----
static const u16 sBreakerFlags[] = {FLAG_MATT_SHIP_POWER_SHUTTER, FLAG_MATT_SHIP_POWER_DOOR, FLAG_MATT_SHIP_POWER_GATE, FLAG_MATT_SHIP_POWER_LIGHTS};
static const u8 sBreakerCosts[] = {MATT_SHIP_COST_SHUTTER, MATT_SHIP_COST_DOOR, MATT_SHIP_COST_GATE, MATT_SHIP_COST_LIGHTS};

static u32 PowerMade(void)
{
    return FlagGet(FLAG_MATT_SHIP_GEN_1) + FlagGet(FLAG_MATT_SHIP_GEN_2) + FlagGet(FLAG_MATT_SHIP_GEN_3);
}

static u32 PowerTaken(void)
{
    u32 i, n = 0;

    for (i = 0; i < ARRAY_COUNT(sBreakerFlags); i++)
        if (FlagGet(sBreakerFlags[i]))
            n += sBreakerCosts[i];
    return n;
}

// VAR_RESULT: the power the generators make; VAR_0x8006: what the breakers that are on take
void MattShip_Power(struct ScriptContext *ctx)
{
    gSpecialVar_Result = PowerMade();
    gSpecialVar_0x8006 = PowerTaken();
}

// Breaker VAR_0x8004 (MATT_SHIP_BREAKER_*): VAR_RESULT TRUE if there's the power to put it on as well
void MattShip_BreakerFits(struct ScriptContext *ctx)
{
    u32 i = gSpecialVar_0x8004 % ARRAY_COUNT(sBreakerFlags);

    gSpecialVar_Result = FlagGet(sBreakerFlags[i]) || PowerTaken() + sBreakerCosts[i] <= PowerMade();
}

// VAR_RESULT TRUE if one generator can stop without leaving the breakers that are on short
void MattShip_GeneratorCanStop(struct ScriptContext *ctx)
{
    gSpecialVar_Result = PowerTaken() + 1 <= PowerMade();
}

// The flag numbered VAR_0x8007 (the script commands only take a fixed one): VAR_RESULT whether it's set
void MarlinCo_FlagGet(struct ScriptContext *ctx)
{
    gSpecialVar_Result = FlagGet(gSpecialVar_0x8007);
}

// ... and turned the other way. VAR_RESULT: whether it's now set
void MarlinCo_FlagToggle(struct ScriptContext *ctx)
{
    if (FlagGet(gSpecialVar_0x8007))
        FlagClear(gSpecialVar_0x8007);
    else
        FlagSet(gSpecialVar_0x8007);
    gSpecialVar_Result = FlagGet(gSpecialVar_0x8007);
}
