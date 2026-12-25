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
// Paints this room's state VAR_0x8004 on (VAR_0x8005 TRUE) or back off. A native: callnative(MarlinCo_PaintState)
void MarlinCo_PaintState(struct ScriptContext *ctx);

#endif // GUARD_MARLIN_CO_H
