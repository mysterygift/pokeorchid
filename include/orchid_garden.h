#ifndef GUARD_ORCHID_GARDEN_H
#define GUARD_ORCHID_GARDEN_H

#define ORCHID_GARDEN_PARK_BALLS       15
// Catching: every Pokémon starts at the same catch rate (factor 10 = rate 127, Safari max 20),
// Park Balls are x4 and there is no missing-badge penalty. With the engine's four shake checks that
// is about 78% a throw at full HP, and a sure catch after one Go Near. Pokémon start calm (5% a turn
// to run, not 15%); each Go Near adds 20%.
#define ORCHID_GARDEN_CATCH_FACTOR     10
#define ORCHID_GARDEN_PARK_BALL_MULT   400
#define ORCHID_GARDEN_ESCAPE_FACTOR    1
#define ORCHID_GARDEN_STEPS            400
#define ORCHID_GARDEN_BATTLES_PER_SET  7
#define ORCHID_GARDEN_SILVER_BATTLE    21 // the Head Gardener ends set 3...
#define ORCHID_GARDEN_GOLD_BATTLE      49 // ...and set 7
#define ORCHID_GARDEN_DEPTHS          3  // inner beds: none in the Meadow, 1 in 3 in the Lotus pond, 2 in 3 in the Rainforest, all in the Orchid garden
#define ORCHID_GARDEN_OUTER_SLOTS      8  // species in each run's outer beds...
#define ORCHID_GARDEN_INNER_SLOTS      5  // ...and inner beds

// Results of OrchidGarden_WinBattle (VAR_RESULT)
#define ORCHID_GARDEN_NEXT_BATTLE  0
#define ORCHID_GARDEN_SET_OVER     1
#define ORCHID_GARDEN_GIVE_SYMBOL  2

bool32 OrchidGarden_IsCatchPhase(void);
bool32 OrchidGarden_IsBattlePhase(void);
bool32 OrchidGarden_IsBloomed(u32 slot, u32 *stat);
u16 OrchidGarden_GetBedSet(bool32 inner, u32 slot);
void OrchidGarden_CreateWildMon(void);
u16 OrchidGarden_GetOpponent(u32 battle);
void OrchidGarden_FillOpponentParty(u32 monCount);
const u8 *OrchidGarden_GetSafariEndScript(bool32 retire);
bool32 OrchidGarden_IsCatchOver(void);

// callnatives
void OrchidGarden_StartRun(void);
void OrchidGarden_StartCatchPhase(void);
void OrchidGarden_GetCatchStatus(void);
void OrchidGarden_EndCatchPhase(void);
void OrchidGarden_PrepareBattle(void);
void OrchidGarden_WinBattle(void);
void OrchidGarden_GetBattleInSet(void);
void OrchidGarden_GetSets(void);
void OrchidGarden_EndRun(void);

void OrchidGarden_DebugSetupBrain(bool32 gold);

#endif // GUARD_ORCHID_GARDEN_H
