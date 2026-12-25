#ifndef GUARD_ORCHID_BATTLE_H
#define GUARD_ORCHID_BATTLE_H

// Battle-side rules for the Orchid facilities' signature mechanics (PLAN.md §13, src/orchid_battle.c).

// Club: the beat
#define ORCHID_BEATS_PER_BAR 4
enum OrchidBeat
{
    ORCHID_BEAT_QUIET,
    ORCHID_BEAT_LOUD,
    ORCHID_BEAT_DROP,
};

// Garden: seasons, turning every ORCHID_SEASON_TURNS turns
#define ORCHID_SEASON_TURNS 2
enum OrchidSeason
{
    ORCHID_SEASON_SPRING,
    ORCHID_SEASON_SUMMER,
    ORCHID_SEASON_AUTUMN,
    ORCHID_SEASON_WINTER,
    ORCHID_SEASON_COUNT,
};

// Market: customer calls
enum OrchidCall
{
    ORCHID_CALL_SPICY,  // a Fire move
    ORCHID_CALL_COLD,   // Ice
    ORCHID_CALL_SWEET,  // Fairy
    ORCHID_CALL_FRESH,  // Grass
    ORCHID_CALL_SEA,    // Water
    ORCHID_CALL_ZING,   // Electric
    ORCHID_CALL_EARTHY, // Ground or Rock
    ORCHID_CALL_HEARTY, // a physical move with 80+ power
    ORCHID_CALL_LIGHT,  // a status move
    ORCHID_CALL_COUNT,
};
#define ORCHID_CALLS_FOR_STAR  2 // calls filled in a stall battle for +1 star
#define ORCHID_CALLS_FOR_FRESH 4 // ... and for Fresh, however long it took

// Spire: floor trials
#define ORCHID_TRIAL_SWIFT_TURNS 5
enum OrchidTrial
{
    ORCHID_TRIAL_NONE,
    ORCHID_TRIAL_SWIFT,     // win within 5 turns
    ORCHID_TRIAL_STEADY,    // no switching out
    ORCHID_TRIAL_UNSCATHED, // none of your Pokémon faint
    ORCHID_TRIAL_VARIETY,   // never the same move twice in a row
    ORCHID_TRIAL_FAIR,      // no super-effective hits
    ORCHID_TRIAL_BOLD,      // no status moves
    ORCHID_TRIAL_COUNT,
};

// Factory: OrchidBattle_GimmickRule
#define ORCHID_GIMMICK_DEFAULT (-1) // not a facility battle: the usual rules
#define ORCHID_GIMMICK_DENY    0
#define ORCHID_GIMMICK_ALLOW   1

// First-turn effects, applied with the totem-boost queue (gQueuedStatBoosts) at the start of a battle.
enum OrchidQueuedVolatile
{
    ORCHID_VOLATILE_CONFUSE      = 1 << 0, // Market: hates the taste
    ORCHID_VOLATILE_FOCUS_ENERGY = 1 << 1, // Dungeon: Scope Charm
    ORCHID_NOTE_LIKED            = 1 << 2, // Market: loves the taste (message)
    ORCHID_NOTE_AMBUSH           = 1 << 3, // Dungeon: got the jump (message)
    ORCHID_NOTE_TAROT            = 1 << 4, // Cassia's table: the cards (include/tarot.h)
};

// What a battle left for the facility scripts to read afterwards
struct OrchidBattleResult
{
    u8 groove;          // Club
    u8 callsFilled;     // Market
    u8 trialFailed;     // Spire
    u8 petals[PARTY_SIZE]; // Garden, by party slot
};

extern u8 gOrchidQueuedVolatiles[MAX_BATTLERS_COUNT];
extern struct OrchidBattleResult gOrchidBattleResult;
extern const u16 gOrchidAnnounceStringIds[];
extern const u16 gOrchidOverclockStringIds[];
extern const u16 gOrchidHealStringIds[];
extern const u16 gTarotRuleStringIds[];

// Rules, also used by the facility scripts and tests
u32 OrchidBattle_GetBeat(u32 battle, u32 turn);
uq4_12_t OrchidBattle_GetClubModifier(u32 beat, u32 move);
s32 OrchidBattle_GetGroovePoints(u32 beat, u32 move);
u32 OrchidBattle_GetSeason(u32 battle, u32 turn);
uq4_12_t OrchidBattle_GetSeasonModifier(u32 season, u32 moveType);
u32 OrchidBattle_GetTorchTurns(u32 floor, bool32 lantern);
u32 OrchidBattle_GetCall(u32 battle, u32 stall, u32 turn);
bool32 OrchidBattle_MoveFillsCall(u32 move, u32 call);
u32 OrchidBattle_GetSanctionedGimmick(u32 set);
const u8 *OrchidBattle_GetCallName(u32 call);
const u8 *OrchidBattle_GetSeasonName(u32 season);
void OrchidBattle_BufferBeats(u8 *dst, u32 battle);

// Engine hooks
void OrchidBattle_Init(void);
void OrchidBattle_QueueStartEffects(void);
uq4_12_t OrchidBattle_DamageModifier(u32 battlerAtk, u32 battlerDef, u32 move, u32 moveType);
u32 OrchidBattle_AccuracyPercent(u32 battlerAtk, u32 move);
s32 OrchidBattle_PriorityBonus(u32 battler, u32 move);
void OrchidBattle_OnMoveEnd(u32 attacker, u32 move);
bool32 OrchidBattle_EndTurn(void);
s32 OrchidBattle_GimmickRule(u32 battler, u32 gimmick);
bool32 OrchidBattle_TryBraveCharm(u32 battler);
bool32 OrchidBattle_HasFirstTurnEffect(u32 battler);
const u8 *OrchidBattle_ApplyFirstTurnEffect(u32 battler); // returns the battle script to run
void OrchidBattle_ClearFirstTurnEffects(void);

u32 OrchidBattle_GetRunBattle(void);
u32 OrchidBattle_GetClubBeat(u32 turn);
bool32 OrchidBattle_MoveEndMessage(u32 attacker, u32 move);

s32 OrchidBattle_CritBonus(u32 battler);     // Cassia's table: Strength
bool32 OrchidBattle_NobodyEscapes(void);    // Cassia's table: The Hermit

#endif // GUARD_ORCHID_BATTLE_H
