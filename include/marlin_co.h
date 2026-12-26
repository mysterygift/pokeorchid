#ifndef GUARD_MARLIN_CO_H
#define GUARD_MARLIN_CO_H

// Orchid W7: Marlin Co.'s warehouses at the Industrial Park and Matt's ship (docs/orchid/water_plant_w7.md)

// Unit 2's pallets: pushed like Strength boulders, without Strength, and only on the bay's floor
bool32 MarlinCo_IsPallet(u32 graphicsId);
bool32 MarlinCo_StopsPallet(s32 x, s32 y);
void MarlinCo_PalletPushed(struct ObjectEvent *pallet);

// Opens the square at (VAR_0x8004, VAR_0x8005): its block stays, it stops being solid. A native: callnative(MarlinCo_OpenSquare)
struct ScriptContext;
void MarlinCo_OpenSquare(struct ScriptContext *ctx);
void MarlinCo_CloseSquare(struct ScriptContext *ctx);
// The flag numbered VAR_0x8007: VAR_RESULT whether it's set; toggled
void MarlinCo_FlagGet(struct ScriptContext *ctx);
void MarlinCo_FlagToggle(struct ScriptContext *ctx);
// Paints this room's state VAR_0x8004 on (VAR_0x8005 TRUE) or back off. A native: callnative(MarlinCo_PaintState)
void MarlinCo_PaintState(struct ScriptContext *ctx);

// Matt's ship, as natives: the pump room's valves (VAR_0x8004 the valve) and the engine room's switchboard (VAR_0x8004 the breaker)
void MattShip_PumpPaint(struct ScriptContext *ctx);
void MattShip_PumpTurn(struct ScriptContext *ctx);
void MattShip_PumpEnd(struct ScriptContext *ctx);
void MattShip_Power(struct ScriptContext *ctx);
void MattShip_BreakerFits(struct ScriptContext *ctx);
void MattShip_GeneratorCanStop(struct ScriptContext *ctx);

#endif // GUARD_MARLIN_CO_H
