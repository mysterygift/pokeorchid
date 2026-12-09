#ifndef GUARD_ORCHID_SPIRE_H
#define GUARD_ORCHID_SPIRE_H

#define ORCHID_SPIRE_TOP_FLOOR   100
#define ORCHID_SPIRE_REST_EVERY  10

u16 OrchidSpire_GetFloorMap(u32 floor);
u16 OrchidSpire_GetFloorTrainer(u32 floor);
bool32 OrchidSpire_InSpire(void);

void OrchidSpire_StartRun(void);
void OrchidSpire_WarpToCurrentFloor(void);
void OrchidSpire_EnterFloor(void);
void OrchidSpire_PrepareFloorBattle(void);
void OrchidSpire_ClearFloor(void);
void OrchidSpire_EnterRestFloor(void);
void OrchidSpire_GetFloorsCleared(void);
void OrchidSpire_EndRun(void);

#endif // GUARD_ORCHID_SPIRE_H
