#ifndef GUARD_ORCHID_SPIRE_H
#define GUARD_ORCHID_SPIRE_H

#define ORCHID_SPIRE_TOP_FLOOR   100
#define ORCHID_SPIRE_REST_EVERY  10
#define ORCHID_SPIRE_ALTITUDE_BAND 25 // thin air adds one more hazard every 25 floors

// Altitude (PLAN.md §13): the floor's puzzle sets the battle field
enum SpireField
{
    SPIRE_FIELD_NONE,
    SPIRE_FIELD_PSYCHIC,    // Psychic Terrain
    SPIRE_FIELD_TAILWIND,   // the guard's Tailwind
    SPIRE_FIELD_TRICK_ROOM, // Trick Room
    SPIRE_FIELD_SNOW,       // ice floors (needs the Spire tileset)
    SPIRE_FIELD_MIXED,      // one of psychic / tailwind / trick room, seeded per floor
};

enum SpireField OrchidSpire_GetFloorField(u32 floor);

// Floor trials (PLAN.md §13): clearing a guard's trial earns a Summit Token; tokens buy boons at the
// Rest floor that last until the next one.
enum SpireBoon
{
    SPIRE_BOON_AIR,     // mountain air: heal 25% HP after every guard battle
    SPIRE_BOON_FOOTING, // sure footing: no altitude hazards
    SPIRE_BOON_FOCUS,   // summit focus: your lead starts every battle with +1 Speed
    SPIRE_BOON_COUNT,
};
u32 OrchidSpire_GetFloorTrial(u32 floor);
u32 OrchidSpire_GetTokens(void);
bool32 OrchidSpire_HasBoon(u32 boon);
void OrchidSpire_ScoreTrial(void);
void OrchidSpire_BufferBoons(void);
void OrchidSpire_BuyBoon(void);
u32 OrchidSpire_GetAltitudeBand(u32 floor);

u16 OrchidSpire_GetFloorMap(u32 floor);
u16 OrchidSpire_GetFloorTrainer(u32 floor);
bool32 OrchidSpire_InSpire(void);

void OrchidSpire_StartRun(void);
void OrchidSpire_WarpToCurrentFloor(void);
void OrchidSpire_EnterFloor(void);
void OrchidSpire_PrepareFloorBattle(void);
void OrchidSpire_BufferFloorConditions(void);
void OrchidSpire_PrepareClimberBattle(void);
void OrchidSpire_ClimberBeaten(void);
bool32 OrchidSpire_IsClimberBattle(void);
u32 OrchidSpire_GetClimberMonCount(u32 monsCount);
void OrchidSpire_ApplyAltitude(u32 floor);
void OrchidSpire_ClearFloor(void);
void OrchidSpire_EnterRestFloor(void);
void OrchidSpire_GetFloorsCleared(void);
void OrchidSpire_EndRun(void);

void OrchidSpire_DebugSetupBrain(void);

#endif // GUARD_ORCHID_SPIRE_H
