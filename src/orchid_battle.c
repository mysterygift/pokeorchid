// Battle-side rules for the Orchid facilities' signature mechanics (PLAN.md §13). The facility files
// set up runs and read the results; everything that happens inside a battle lives here, behind a few
// hooks in the engine:
//   damage    GetOtherModifiers              OrchidBattle_DamageModifier
//   accuracy  GetTotalAccuracy               OrchidBattle_AccuracyPercent
//   priority  GetBattleMovePriority          OrchidBattle_PriorityBonus
//   moves     MoveEndClearBits               OrchidBattle_OnMoveEnd
//   turns     HandleEndTurnArenaTurnEnd      OrchidBattle_EndTurn
//   start     FIRST_TURN_EVENTS_TOTEM_BOOST  OrchidBattle_QueueStartEffects + first-turn effects
//   gimmicks  CanTerastallize etc.           OrchidBattle_GimmickRule
//   endure    GetAdjustedDamage              OrchidBattle_TryBraveCharm
//
// Club     the beat: each track is a 4-turn bar of LOUD, quiet and DROP turns. Loud moves (sound moves
//          and anything with 100+ power) hit hard on the beat and fall flat in a quiet bar; status
//          moves slip in first in a quiet bar. Playing on the beat scores groove.
// Garden   seasons: the court turns every 2 turns, Spring > Summer > Autumn > Winter; each season boosts
//          three types and withers one. KOs earn petals, double for an in-season KO.
// Dungeon  the torch: battles start lit and the torch burns out after a few turns (fewer deeper down,
//          more with the Lantern). In the dark every move is less accurate and Ghost/Dark moves hit
//          harder. Ambush first strikes; Scope Charm, Shell Chime and Brave Charm relics.
// Market   customer calls: each turn the customer asks for a kind of move. Filling calls raises the
//          ingredient's grade; at the serving a filled call refreshes the cook's Pokémon. Natures like
//          and dislike flavours (snacks and the served dish).
// Factory  overclock: each set sanctions one gimmick. A Pokémon charges by landing and taking hits,
//          and only an overclocked Pokémon may use the gimmick. Every other gimmick is off.
// Spire    floor trials: each guard sets a condition (win fast, no switching...). Clearing it earns a
//          Summit Token for the Rest floor's boons.
// Tarot    Cassia's table at the Juran City casino: a card turned before the battle, and again every three
//          turns, sets a rule for both sides (include/tarot.h). The cards themselves are src/tarot.c.
#include "global.h"
#include "battle.h"
#include "battle_message.h"
#include "battle_scripts.h"
#include "battle_pyramid.h"
#include "battle_util.h"
#include "event_data.h"
#include "frontier_util.h"
#include "move.h"
#include "orchid_battle.h"
#include "orchid_club_fx.h"
#include "orchid_club.h"
#include "orchid_dungeon.h"
#include "orchid_facilities.h"
#include "orchid_garden.h"
#include "orchid_market.h"
#include "orchid_spire.h"
#include "pokemon.h"
#include "random.h"
#include "string_util.h"
#include "tarot.h"
#include "trainer_see.h"
#include "constants/battle.h"
#include "constants/battle_frontier.h"
#include "constants/battle_string_ids.h"

#define KEY_BEAT    0x42454154 // 'BEAT'
#define KEY_SEASON  0x5345534E // 'SESN'
#define KEY_CALL    0x43414C4C // 'CALL'
#define KEY_GIMMICK 0x47494D4B // 'GIMK'

#define OVERCLOCK_FULL 4

EWRAM_DATA u8 gOrchidQueuedVolatiles[MAX_BATTLERS_COUNT] = {0};
EWRAM_DATA struct OrchidBattleResult gOrchidBattleResult = {0};

enum OrchidBattleKind
{
    KIND_NONE,
    KIND_CLUB,
    KIND_GARDEN,
    KIND_DUNGEON,
    KIND_MARKET,
    KIND_FACTORY,
    KIND_SPIRE,
    KIND_TAROT,
};

// Messages for BattleScript_OrchidAnnounce (printfromtable gOrchidAnnounceStringIds)
enum
{
    MSG_CLUB_NEXT_LOUD,
    MSG_CLUB_NEXT_QUIET,
    MSG_CLUB_NEXT_DROP,
    MSG_CLUB_CHEER,
    MSG_CLUB_DROP_HIT,
    MSG_SEASON_SPRING,
    MSG_SEASON_SUMMER,
    MSG_SEASON_AUTUMN,
    MSG_SEASON_WINTER,
    MSG_TORCH_OUT,
    MSG_CALL_FILLED,
    MSG_TAROT_WIPE,
    MSG_CALL_FIRST,
};

#define MSG_CALL(c) (MSG_CALL_FIRST + (c))

const u16 gOrchidAnnounceStringIds[] =
{
    [MSG_CLUB_NEXT_LOUD]  = STRINGID_ORCHID_CLUB_NEXT_LOUD,
    [MSG_CLUB_NEXT_QUIET] = STRINGID_ORCHID_CLUB_NEXT_QUIET,
    [MSG_CLUB_NEXT_DROP]  = STRINGID_ORCHID_CLUB_NEXT_DROP,
    [MSG_CLUB_CHEER]      = STRINGID_ORCHID_CLUB_CHEER,
    [MSG_CLUB_DROP_HIT]   = STRINGID_ORCHID_CLUB_DROP_HIT,
    [MSG_SEASON_SPRING]   = STRINGID_ORCHID_SEASON_SPRING,
    [MSG_SEASON_SUMMER]   = STRINGID_ORCHID_SEASON_SUMMER,
    [MSG_SEASON_AUTUMN]   = STRINGID_ORCHID_SEASON_AUTUMN,
    [MSG_SEASON_WINTER]   = STRINGID_ORCHID_SEASON_WINTER,
    [MSG_TORCH_OUT]       = STRINGID_ORCHID_TORCH_OUT,
    [MSG_CALL_FILLED]     = STRINGID_ORCHID_CALL_FILLED,
    [MSG_TAROT_WIPE]      = STRINGID_ORCHID_TAROT_WIPE,
    [MSG_CALL(ORCHID_CALL_SPICY)]  = STRINGID_ORCHID_CALL_SPICY,
    [MSG_CALL(ORCHID_CALL_COLD)]   = STRINGID_ORCHID_CALL_COLD,
    [MSG_CALL(ORCHID_CALL_SWEET)]  = STRINGID_ORCHID_CALL_SWEET,
    [MSG_CALL(ORCHID_CALL_FRESH)]  = STRINGID_ORCHID_CALL_FRESH,
    [MSG_CALL(ORCHID_CALL_SEA)]    = STRINGID_ORCHID_CALL_SEA,
    [MSG_CALL(ORCHID_CALL_ZING)]   = STRINGID_ORCHID_CALL_ZING,
    [MSG_CALL(ORCHID_CALL_EARTHY)] = STRINGID_ORCHID_CALL_EARTHY,
    [MSG_CALL(ORCHID_CALL_HEARTY)] = STRINGID_ORCHID_CALL_HEARTY,
    [MSG_CALL(ORCHID_CALL_LIGHT)]  = STRINGID_ORCHID_CALL_LIGHT,
};

const u16 gOrchidOverclockStringIds[] = {STRINGID_ORCHID_OVERCLOCK_TERA, STRINGID_ORCHID_OVERCLOCK_DYNAMAX};
const u16 gOrchidHealStringIds[] = {STRINGID_ORCHID_SHELL_CHIME, STRINGID_ORCHID_TASTE_OF_HOME, STRINGID_ORCHID_TAROT_HEAL};

// Cassia's table: what each card does, said once as it's put in (BattleScript_TarotStart). The Wheel and The World turn others
const u16 gTarotRuleStringIds[TAROT_CARD_COUNT] =
{
    [TAROT_FOOL]           = STRINGID_TAROT_FOOL,
    [TAROT_MAGICIAN]       = STRINGID_TAROT_MAGICIAN,
    [TAROT_HIGH_PRIESTESS] = STRINGID_TAROT_HIGH_PRIESTESS,
    [TAROT_EMPRESS]        = STRINGID_TAROT_EMPRESS,
    [TAROT_EMPEROR]        = STRINGID_TAROT_EMPEROR,
    [TAROT_HIEROPHANT]     = STRINGID_TAROT_HIEROPHANT,
    [TAROT_LOVERS]         = STRINGID_TAROT_LOVERS,
    [TAROT_CHARIOT]        = STRINGID_TAROT_CHARIOT,
    [TAROT_STRENGTH]       = STRINGID_TAROT_STRENGTH,
    [TAROT_HERMIT]         = STRINGID_TAROT_HERMIT,
    [TAROT_WHEEL]          = STRINGID_TAROT_HERMIT,
    [TAROT_DEATH]          = STRINGID_TAROT_DEATH,
    [TAROT_TOWER]          = STRINGID_TAROT_TOWER,
    [TAROT_STAR]           = STRINGID_TAROT_STAR,
    [TAROT_MOON]           = STRINGID_TAROT_MOON,
    [TAROT_SUN]            = STRINGID_TAROT_SUN,
    [TAROT_JUDGEMENT]      = STRINGID_TAROT_JUDGEMENT,
    [TAROT_WORLD]          = STRINGID_TAROT_HERMIT,
};

// Per-battle state, reset by OrchidBattle_Init when a battle starts.
struct OrchidBattleState
{
    u8 kind;
    u8 started:1;          // start effects queued
    u8 torchOut:1;
    u8 trialBroken:1;      // Spire: the trial failed this battle (message shown)
    u8 announcedTurn;      // end-of-turn messages begun for this turn (turn + 1)
    u8 announceStep;       // next end-of-turn step to consider this turn
    u8 cheeredTurn;        // Club: the player scored groove this turn (turn + 1)
    u8 calledTurn;         // Market: the player filled this turn's call (turn + 1)
    u8 lastPartyIndex[2];  // Spire: party slot on the field, player left/right
    u16 lastMove[2];       // Spire: last move used, player left/right
    u8 charge[NUM_BATTLE_SIDES][PARTY_SIZE]; // Factory: overclock charge, per Pokémon (not per slot)
    u8 overclockShown[NUM_BATTLE_SIDES];     // Factory: party slots announced as overclocked
    u8 healBattler;        // pending heal (Shell Chime / a filled call at the serving), 0xFF = none
    u16 healAmount;
    u8 tarotSeed;          // Tarot: The Chariot's coin, per battle
};

static EWRAM_DATA struct OrchidBattleState sState = {0};

// ---------------------------------------------------------------- shared helpers

// During a turn: the turn being played, from 0. At the end of a turn the engine has already
// counted it (ENDTURN_ORDER), so there Turn() is the turn about to start.
static u32 Turn(void)
{
    return gBattleTurnCounter;
}

static u32 RunBattle(void)
{
    return gSaveBlock3Ptr->facilityRun.progress + 1;
}

static bool32 IsLoudMove(u32 move)
{
    if (move == MOVE_NONE || move == MOVE_STRUGGLE)
        return FALSE;
    return IsSoundMove(move) || (!IsBattleMoveStatus(move) && GetMovePower(move) >= 100);
}

static bool32 IsQuietMove(u32 move)
{
    return move != MOVE_NONE && IsBattleMoveStatus(move) && !IsSoundMove(move);
}

static bool32 DealtDamageTo(u32 def)
{
    return gBattleStruct->moveDamage[def] > 0
        && !(gBattleStruct->moveResultFlags[def] & (MOVE_RESULT_MISSED | MOVE_RESULT_NO_EFFECT | MOVE_RESULT_FAILED));
}

static bool32 HitAFoe(u32 attacker)
{
    u32 def;

    for (def = 0; def < gBattlersCount; def++)
    {
        if (IsOnPlayerSide(def) != IsOnPlayerSide(attacker) && DealtDamageTo(def))
            return TRUE;
    }
    return FALSE;
}

// ---------------------------------------------------------------- Club: the beat

static const u8 sBeatPatterns[][ORCHID_BEATS_PER_BAR] =
{
    {ORCHID_BEAT_LOUD,  ORCHID_BEAT_QUIET, ORCHID_BEAT_LOUD,  ORCHID_BEAT_QUIET}, // four on the floor
    {ORCHID_BEAT_QUIET, ORCHID_BEAT_LOUD,  ORCHID_BEAT_QUIET, ORCHID_BEAT_LOUD},  // offbeat
    {ORCHID_BEAT_LOUD,  ORCHID_BEAT_LOUD,  ORCHID_BEAT_QUIET, ORCHID_BEAT_QUIET}, // call and response
    {ORCHID_BEAT_QUIET, ORCHID_BEAT_QUIET, ORCHID_BEAT_LOUD,  ORCHID_BEAT_DROP},  // slow build (peak)
    {ORCHID_BEAT_LOUD,  ORCHID_BEAT_QUIET, ORCHID_BEAT_QUIET, ORCHID_BEAT_DROP},  // breakdown (peak)
    {ORCHID_BEAT_QUIET, ORCHID_BEAT_DROP,  ORCHID_BEAT_QUIET, ORCHID_BEAT_DROP},  // double drop (last call)
    {ORCHID_BEAT_LOUD,  ORCHID_BEAT_DROP,  ORCHID_BEAT_LOUD,  ORCHID_BEAT_QUIET}, // anthem (last call)
};
static const u8 sBeatPatternsPerTier[] = {3, 5, 7}; // warm-up, peak, last call

u32 OrchidBattle_GetBeat(u32 battle, u32 turn)
{
    u32 pattern = OrchidFacility_RandRange(KEY_BEAT + battle, sBeatPatternsPerTier[OrchidClub_GetTier(battle)]);
    return sBeatPatterns[pattern][turn % ORCHID_BEATS_PER_BAR];
}

static u32 CurrentBeat(void)
{
    return OrchidBattle_GetBeat(RunBattle(), Turn());
}

uq4_12_t OrchidBattle_GetClubModifier(u32 beat, u32 move)
{
    if (IsLoudMove(move))
    {
        if (beat == ORCHID_BEAT_DROP)
            return UQ_4_12(2.0);
        if (beat == ORCHID_BEAT_LOUD)
            return UQ_4_12(1.5);
        return UQ_4_12(0.5); // the crowd shushes you
    }
    if (beat == ORCHID_BEAT_DROP && !IsBattleMoveStatus(move))
        return UQ_4_12(1.2);
    return UQ_4_12(1.0);
}

s32 OrchidBattle_GetGroovePoints(u32 beat, u32 move)
{
    if (IsLoudMove(move))
        return (beat == ORCHID_BEAT_QUIET) ? -1 : (beat == ORCHID_BEAT_DROP ? 3 : 2);
    if (IsQuietMove(move))
        return (beat == ORCHID_BEAT_QUIET) ? 2 : 0;
    return 0;
}

static void ClubMoveEnd(u32 attacker, u32 move)
{
    s32 points;

    if (!IsOnPlayerSide(attacker))
        return;
    points = OrchidBattle_GetGroovePoints(CurrentBeat(), move);
    if (points > 0)
        sState.cheeredTurn = Turn() + 1;
    if ((s32)gOrchidBattleResult.groove + points < 0)
        gOrchidBattleResult.groove = 0;
    else
        gOrchidBattleResult.groove = min(gOrchidBattleResult.groove + points, 99);
}

// ---------------------------------------------------------------- Garden: seasons

static const u8 sSeasonTypes[ORCHID_SEASON_COUNT][4] =
{
    // three in season, one withered
    [ORCHID_SEASON_SPRING] = {TYPE_GRASS, TYPE_BUG,    TYPE_FAIRY,    TYPE_ICE},
    [ORCHID_SEASON_SUMMER] = {TYPE_FIRE,  TYPE_GROUND, TYPE_ELECTRIC, TYPE_WATER},
    [ORCHID_SEASON_AUTUMN] = {TYPE_GHOST, TYPE_DARK,   TYPE_POISON,   TYPE_GRASS},
    [ORCHID_SEASON_WINTER] = {TYPE_ICE,   TYPE_WATER,  TYPE_STEEL,    TYPE_FIRE},
};

u32 OrchidBattle_GetSeason(u32 battle, u32 turn)
{
    u32 start = OrchidFacility_RandRange(KEY_SEASON + battle, ORCHID_SEASON_COUNT);
    return (start + turn / ORCHID_SEASON_TURNS) % ORCHID_SEASON_COUNT;
}

uq4_12_t OrchidBattle_GetSeasonModifier(u32 season, u32 moveType)
{
    const u8 *types = sSeasonTypes[season];

    if (moveType == types[0] || moveType == types[1] || moveType == types[2])
        return UQ_4_12(1.3);
    if (moveType == types[3])
        return UQ_4_12(0.7);
    return UQ_4_12(1.0);
}

static u32 CurrentSeason(void)
{
    return OrchidBattle_GetSeason(RunBattle(), Turn());
}

static void GardenMoveEnd(u32 attacker, u32 move)
{
    u32 def, slot = gBattlerPartyIndexes[attacker];
    bool32 inSeason = OrchidBattle_GetSeasonModifier(CurrentSeason(), GetBattleMoveType(move)) > UQ_4_12(1.0);

    if (!IsOnPlayerSide(attacker) || slot >= PARTY_SIZE)
        return;
    for (def = 0; def < gBattlersCount; def++)
    {
        if (!IsOnPlayerSide(def) && DealtDamageTo(def) && gBattleMons[def].hp == 0)
            gOrchidBattleResult.petals[slot] = min(gOrchidBattleResult.petals[slot] + (inSeason ? 2 : 1), 15);
    }
}

// ---------------------------------------------------------------- Dungeon: torch, ambush, relics

u32 OrchidBattle_GetTorchTurns(u32 floor, bool32 lantern)
{
    u32 turns = floor <= 10 ? 5 : (floor <= 20 ? 4 : 3);
    return lantern ? turns + 3 : turns;
}

static bool32 IsDark(void)
{
    return Turn() >= OrchidBattle_GetTorchTurns(OrchidDungeon_GetFloor(), OrchidDungeon_HasRelic(RELIC_LANTERN));
}

static void DungeonMoveEnd(u32 attacker, u32 move)
{
    u32 def, dealt = 0;

    if (!IsOnPlayerSide(attacker) || !OrchidDungeon_HasRelic(RELIC_SHELL) || gBattleMons[attacker].hp == 0)
        return;
    for (def = 0; def < gBattlersCount; def++)
    {
        if (!IsOnPlayerSide(def) && DealtDamageTo(def))
            dealt += gBattleStruct->moveDamage[def];
    }
    if (dealt >= 8 && gBattleMons[attacker].hp < gBattleMons[attacker].maxHP)
    {
        sState.healBattler = attacker;
        sState.healAmount = dealt / 8;
    }
}

bool32 OrchidBattle_TryBraveCharm(u32 battler)
{
    if (sState.kind != KIND_DUNGEON || !IsOnPlayerSide(battler) || !OrchidDungeon_HasRelic(RELIC_BRAVE))
        return FALSE;
    return OrchidDungeon_UseBraveCharm();
}

// ---------------------------------------------------------------- Market: customer calls

// Each stall's customers lean to two calls; the serving's critic asks for anything.
static const u8 sStallCalls[ORCHID_MARKET_STALLS][2] =
{
    [STALL_FISHMONGER]  = {ORCHID_CALL_SEA,    ORCHID_CALL_COLD},
    [STALL_SPICES]      = {ORCHID_CALL_SPICY,  ORCHID_CALL_ZING},
    [STALL_GREENGROCER] = {ORCHID_CALL_FRESH,  ORCHID_CALL_EARTHY},
    [STALL_DAIRY]       = {ORCHID_CALL_SWEET,  ORCHID_CALL_LIGHT},
    [STALL_NOODLES]     = {ORCHID_CALL_HEARTY, ORCHID_CALL_SPICY},
    [STALL_FRUIT]       = {ORCHID_CALL_SWEET,  ORCHID_CALL_FRESH},
    [STALL_BUTCHER]     = {ORCHID_CALL_HEARTY, ORCHID_CALL_EARTHY},
    [STALL_TEA]         = {ORCHID_CALL_LIGHT,  ORCHID_CALL_COLD},
};

// stall = ORCHID_MARKET_STALLS for the serving
u32 OrchidBattle_GetCall(u32 battle, u32 stall, u32 turn)
{
    u32 roll = OrchidFacility_Hash(KEY_CALL + battle * 16 + turn);

    if (stall < ORCHID_MARKET_STALLS && roll % 10 < 6)
        return sStallCalls[stall][(roll >> 8) & 1];
    return (roll >> 12) % ORCHID_CALL_COUNT;
}

static u32 CurrentCall(void)
{
    return OrchidBattle_GetCall(RunBattle(), OrchidMarket_GetCallStall(), Turn());
}

bool32 OrchidBattle_MoveFillsCall(u32 move, u32 call)
{
    u32 type = GetMoveType(move);

    switch (call)
    {
    case ORCHID_CALL_SPICY:  return type == TYPE_FIRE;
    case ORCHID_CALL_COLD:   return type == TYPE_ICE;
    case ORCHID_CALL_SWEET:  return type == TYPE_FAIRY;
    case ORCHID_CALL_FRESH:  return type == TYPE_GRASS;
    case ORCHID_CALL_SEA:    return type == TYPE_WATER;
    case ORCHID_CALL_ZING:   return type == TYPE_ELECTRIC;
    case ORCHID_CALL_EARTHY: return type == TYPE_GROUND || type == TYPE_ROCK;
    case ORCHID_CALL_HEARTY: return GetMoveCategory(move) == DAMAGE_CATEGORY_PHYSICAL && GetMovePower(move) >= 80;
    case ORCHID_CALL_LIGHT:  return IsBattleMoveStatus(move);
    }
    return FALSE;
}

static void MarketMoveEnd(u32 attacker, u32 move)
{
    if (!IsOnPlayerSide(attacker) || sState.calledTurn == Turn() + 1 || !OrchidBattle_MoveFillsCall(move, CurrentCall()))
        return;
    if (!IsBattleMoveStatus(move) && !HitAFoe(attacker))
        return;
    sState.calledTurn = Turn() + 1;
    gOrchidBattleResult.callsFilled++;
    if (OrchidMarket_GetCallStall() == ORCHID_MARKET_STALLS && gBattleMons[attacker].hp != 0
     && gBattleMons[attacker].hp < gBattleMons[attacker].maxHP)
    {
        sState.healBattler = attacker; // the critic is impressed: a taste of home
        sState.healAmount = max(gBattleMons[attacker].maxHP / 8, 1);
    }
}

// Natures like and dislike flavours, as with Pokéblocks. Liked: one more stage; disliked: confused
// instead of the boost.
static void ApplyTaste(u32 battler, u32 flavor)
{
    u32 stat = OrchidMarket_GetFlavorStat(flavor);
    s8 relation = GetFlavorRelationByPersonality(GetMonData(GetBattlerMon(battler), MON_DATA_PERSONALITY), flavor);

    if (relation > 0)
    {
        if (!(gQueuedStatBoosts[battler].stats & (1 << stat)))
            gQueuedStatBoosts[battler].statChanges[stat] = 0;
        gQueuedStatBoosts[battler].stats |= 1 << stat;
        gQueuedStatBoosts[battler].statChanges[stat] += 1;
        gOrchidQueuedVolatiles[battler] |= ORCHID_NOTE_LIKED;
    }
    else if (relation < 0)
    {
        gQueuedStatBoosts[battler].stats &= ~(1 << stat);
        gQueuedStatBoosts[battler].statChanges[stat] = 0;
        gOrchidQueuedVolatiles[battler] |= ORCHID_VOLATILE_CONFUSE;
    }
}

static void MarketStartEffects(void)
{
    u32 battler, snack = OrchidMarket_TakeSnackFlavor(), dish = OrchidMarket_GetDishFlavor();

    for (battler = 0; battler < gBattlersCount; battler++)
    {
        if (!IsBattlerAlive(battler))
            continue;
        if (IsOnPlayerSide(battler) && snack < MKT_FLAVOR_COUNT)
            ApplyTaste(battler, snack);
        else if (!IsOnPlayerSide(battler) && OrchidMarket_GetCallStall() == ORCHID_MARKET_STALLS && dish < MKT_FLAVOR_COUNT)
            ApplyTaste(battler, dish);
    }
}

// ---------------------------------------------------------------- Factory: overclock

static u32 FactorySet(void)
{
    return GetCurrentFacilityWinStreak() / FRONTIER_STAGES_PER_CHALLENGE;
}

u32 OrchidBattle_GetSanctionedGimmick(u32 set)
{
    u32 roll = (set + 1) * 0x9E3779B1u + gSaveBlock2Ptr->frontier.lvlMode * 0x85EBCA6Bu;
    return ((roll >> 16) & 1) ? GIMMICK_DYNAMAX : GIMMICK_TERA;
}

static u8 *ChargeOf(u32 battler)
{
    return &sState.charge[GetBattlerSide(battler)][gBattlerPartyIndexes[battler] % PARTY_SIZE];
}

static void Charge(u32 battler, u32 amount)
{
    *ChargeOf(battler) = min(*ChargeOf(battler) + amount, OVERCLOCK_FULL);
}

static void FactoryMoveEnd(u32 attacker, u32 move)
{
    u32 def;

    for (def = 0; def < gBattlersCount; def++)
    {
        if (def == attacker || !DealtDamageTo(def))
            continue;
        Charge(attacker, (gBattleStruct->moveResultFlags[def] & MOVE_RESULT_SUPER_EFFECTIVE) ? 2 : 1);
        Charge(def, 1);
    }
}

// Tera sets: each Pokémon's Tera type is the type of its strongest attack.
static void FactoryStartEffects(void)
{
    u32 side, i, j;

    if (OrchidBattle_GetSanctionedGimmick(FactorySet()) != GIMMICK_TERA)
        return;
    for (side = 0; side < 2; side++)
    {
        struct Pokemon *party = side ? gParties[B_TRAINER_OPPONENT_A] : gParties[B_TRAINER_PLAYER];
        for (i = 0; i < PARTY_SIZE; i++)
        {
            u32 species = GetMonData(&party[i], MON_DATA_SPECIES), bestPower = 0, teraType;
            if (species == SPECIES_NONE)
                continue;
            teraType = GetSpeciesType(species, 0);
            for (j = 0; j < MAX_MON_MOVES; j++)
            {
                u32 move = GetMonData(&party[i], MON_DATA_MOVE1 + j);
                if (move != MOVE_NONE && !IsBattleMoveStatus(move) && GetMovePower(move) > bestPower)
                {
                    bestPower = GetMovePower(move);
                    teraType = GetMoveType(move);
                }
            }
            SetMonData(&party[i], MON_DATA_TERA_TYPE, &teraType);
        }
    }
}

s32 OrchidBattle_GimmickRule(u32 battler, u32 gimmick)
{
    if (sState.kind != KIND_FACTORY)
        return ORCHID_GIMMICK_DEFAULT;
    if (gimmick != OrchidBattle_GetSanctionedGimmick(FactorySet()) || *ChargeOf(battler) < OVERCLOCK_FULL)
        return ORCHID_GIMMICK_DENY;
    return ORCHID_GIMMICK_ALLOW;
}

// ---------------------------------------------------------------- Spire: floor trials

static void SpireMoveEnd(u32 attacker, u32 move)
{
    u32 side = GetBattlerPosition(attacker) == B_POSITION_PLAYER_LEFT ? 0 : 1;
    u32 def;

    if (!IsOnPlayerSide(attacker))
        return;
    switch (OrchidSpire_GetFloorTrial(RunBattle()))
    {
    case ORCHID_TRIAL_VARIETY:
        if (sState.lastMove[side] == move)
            gOrchidBattleResult.trialFailed = TRUE;
        break;
    case ORCHID_TRIAL_BOLD:
        if (IsBattleMoveStatus(move))
            gOrchidBattleResult.trialFailed = TRUE;
        break;
    case ORCHID_TRIAL_FAIR:
        for (def = 0; def < gBattlersCount; def++)
        {
            if (!IsOnPlayerSide(def) && DealtDamageTo(def) && (gBattleStruct->moveResultFlags[def] & MOVE_RESULT_SUPER_EFFECTIVE))
                gOrchidBattleResult.trialFailed = TRUE;
        }
        break;
    }
    sState.lastMove[side] = move;
}

static void SpireEndTurnChecks(void)
{
    u32 i, battler;

    switch (OrchidSpire_GetFloorTrial(RunBattle()))
    {
    case ORCHID_TRIAL_SWIFT:
        if (Turn() >= ORCHID_TRIAL_SWIFT_TURNS) // the battle goes on past the last turn
            gOrchidBattleResult.trialFailed = TRUE;
        break;
    case ORCHID_TRIAL_STEADY:
        for (i = 0; i < 2; i++)
        {
            battler = GetBattlerAtPosition(i == 0 ? B_POSITION_PLAYER_LEFT : B_POSITION_PLAYER_RIGHT);
            if (battler >= gBattlersCount)
                continue;
            if (sState.lastPartyIndex[i] < PARTY_SIZE && sState.lastPartyIndex[i] != gBattlerPartyIndexes[battler]
             && GetMonData(&gParties[B_TRAINER_PLAYER][sState.lastPartyIndex[i]], MON_DATA_HP) != 0)
                gOrchidBattleResult.trialFailed = TRUE;
            sState.lastPartyIndex[i] = gBattlerPartyIndexes[battler];
        }
        break;
    case ORCHID_TRIAL_UNSCATHED:
        for (i = 0; i < PARTY_SIZE; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
            if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(mon, MON_DATA_HP) == 0)
                gOrchidBattleResult.trialFailed = TRUE;
        }
        break;
    }
}

// ---------------------------------------------------------------- engine hooks

static u32 GetKind(void)
{
    if (gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED))
        return KIND_NONE;
    if (gBattleTypeFlags & BATTLE_TYPE_FACTORY)
        return KIND_FACTORY;
    if (OrchidDungeon_IsActive() && (InBattlePyramid() || gOrchidDebugBrain))
        return KIND_DUNGEON; // trainers and the wild guardians alike
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER))
        return KIND_NONE;
    if (Tarot_IsActive())
        return KIND_TAROT;
    if (OrchidClub_IsActive())
        return KIND_CLUB;
    if (OrchidGarden_IsBattlePhase())
        return KIND_GARDEN;
    if (OrchidMarket_IsActive())
        return KIND_MARKET;
    if (OrchidSpire_InSpire() || (gOrchidDebugBrain && OrchidFacility_IsRunActive(ORCHID_FACILITY_SPIRE)))
        return KIND_SPIRE;
    return KIND_NONE;
}

// BattleStartClearSetData
void OrchidBattle_Init(void)
{
    memset(&sState, 0, sizeof(sState));
    memset(&gOrchidBattleResult, 0, sizeof(gOrchidBattleResult));
    sState.healBattler = 0xFF;
    sState.lastPartyIndex[0] = sState.lastPartyIndex[1] = PARTY_SIZE;
    sState.kind = GetKind();
    sState.tarotSeed = Random();
    if (sState.kind == KIND_TAROT)
        Tarot_BattleStart();
    OrchidClubFx_Init(sState.kind == KIND_CLUB);
}

u32 OrchidBattle_GetRunBattle(void)
{
    return RunBattle();
}

u32 OrchidBattle_GetClubBeat(u32 turn)
{
    return OrchidBattle_GetBeat(RunBattle(), turn);
}

// Start of FIRST_TURN_EVENTS_TOTEM_BOOST, once: effects that need the Pokémon on the field.
void OrchidBattle_QueueStartEffects(void)
{
    u32 battler, stat;

    if (sState.started)
        return;
    sState.started = TRUE;
    switch (sState.kind)
    {
    case KIND_MARKET:
        MarketStartEffects();
        break;
    case KIND_FACTORY:
        FactoryStartEffects();
        break;
    case KIND_GARDEN:
        for (battler = 0; battler < gBattlersCount; battler++)
        {
            if (!IsOnPlayerSide(battler) || !IsBattlerAlive(battler) || !OrchidGarden_IsBloomed(gBattlerPartyIndexes[battler], &stat))
                continue;
            gQueuedStatBoosts[battler].stats |= 1 << stat;
            gQueuedStatBoosts[battler].statChanges[stat] = 1;
        }
        break;
    case KIND_DUNGEON:
        for (battler = 0; battler < gBattlersCount; battler++)
        {
            if (!IsBattlerAlive(battler))
                continue;
            if (IsOnPlayerSide(battler) && OrchidDungeon_HasRelic(RELIC_SCOPE))
                gOrchidQueuedVolatiles[battler] |= ORCHID_VOLATILE_FOCUS_ENERGY;
            // Ambush: a trainer who walked up to you got the jump; walking up to them gets you it.
            // A guardian rising from the stairs is nobody's ambush.
            if ((gBattleTypeFlags & BATTLE_TYPE_TRAINER) && GetBattlerPosition(battler) == (gTrainerApproachedPlayer ? B_POSITION_OPPONENT_LEFT : B_POSITION_PLAYER_LEFT))
            {
                if (!(gQueuedStatBoosts[battler].stats & (1 << STAT_SPEED)))
                    gQueuedStatBoosts[battler].statChanges[STAT_SPEED] = 0;
                gQueuedStatBoosts[battler].stats |= 1 << STAT_SPEED;
                gQueuedStatBoosts[battler].statChanges[STAT_SPEED] += 1;
                gOrchidQueuedVolatiles[battler] |= ORCHID_NOTE_AMBUSH;
            }
        }
        break;
    case KIND_TAROT:
        // the cards are dealt (or the ones turned before the battle put in) as the player's first Pokémon comes out
        battler = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        if (battler < gBattlersCount)
            gOrchidQueuedVolatiles[battler] |= ORCHID_NOTE_TAROT;
        break;
    case KIND_SPIRE:
        for (stat = 0; stat < 2; stat++)
        {
            battler = GetBattlerAtPosition(stat == 0 ? B_POSITION_PLAYER_LEFT : B_POSITION_PLAYER_RIGHT);
            if (battler < gBattlersCount)
                sState.lastPartyIndex[stat] = gBattlerPartyIndexes[battler];
        }
        break;
    }
}

uq4_12_t OrchidBattle_DamageModifier(u32 battlerAtk, u32 battlerDef, u32 move, u32 moveType)
{
    switch (sState.kind)
    {
    case KIND_CLUB:
        return OrchidBattle_GetClubModifier(CurrentBeat(), move);
    case KIND_GARDEN:
        return OrchidBattle_GetSeasonModifier(CurrentSeason(), moveType);
    case KIND_DUNGEON:
        if (IsDark() && (moveType == TYPE_GHOST || moveType == TYPE_DARK))
            return UQ_4_12(1.3);
        break;
    }
    return UQ_4_12(1.0);
}

u32 OrchidBattle_AccuracyPercent(u32 battlerAtk, u32 move)
{
    if (sState.kind == KIND_DUNGEON && IsDark())
        return 80;
    if (sState.kind == KIND_TAROT && Tarot_HasRule(TAROT_MOON))
        return 80;
    return 100;
}

s32 OrchidBattle_PriorityBonus(u32 battler, u32 move)
{
    if (sState.kind == KIND_CLUB && IsQuietMove(move) && CurrentBeat() == ORCHID_BEAT_QUIET)
        return 1;
    // The Chariot: one Pokémon in five dashes ahead this turn. The same every time it's asked within a turn
    if (sState.kind == KIND_TAROT && Tarot_HasRule(TAROT_CHARIOT) && ((Turn() * 7 + battler * 13 + sState.tarotSeed) * 2654435761u >> 24) % 5 == 0)
        return 1;
    return 0;
}

s32 OrchidBattle_CritBonus(u32 battler)
{
    return (sState.kind == KIND_TAROT && Tarot_HasRule(TAROT_STRENGTH)) ? 1 : 0;
}

bool32 OrchidBattle_NobodyEscapes(void)
{
    return sState.kind == KIND_TAROT && Tarot_HasRule(TAROT_HERMIT);
}

// MoveEndClearBits, once per move
void OrchidBattle_OnMoveEnd(u32 attacker, u32 move)
{
    if (sState.kind == KIND_NONE || gBattleStruct->unableToUseMove || move == MOVE_NONE)
        return;
    switch (sState.kind)
    {
    case KIND_CLUB:    ClubMoveEnd(attacker, move); break;
    case KIND_GARDEN:  GardenMoveEnd(attacker, move); break;
    case KIND_DUNGEON: DungeonMoveEnd(attacker, move); break;
    case KIND_MARKET:  MarketMoveEnd(attacker, move); break;
    case KIND_FACTORY: FactoryMoveEnd(attacker, move); break;
    case KIND_SPIRE:   SpireMoveEnd(attacker, move); break;
    }
}

static bool32 Announce(u32 msg)
{
    gBattleCommunication[MULTISTRING_CHOOSER] = msg;
    BattleScriptCall(BattleScript_OrchidAnnounce);
    return TRUE;
}

// MOVEEND_ORCHID, once per move after its last hit: TRUE if a message script was called
bool32 OrchidBattle_MoveEndMessage(u32 attacker, u32 move)
{
    if (sState.kind == KIND_CLUB && !gBattleStruct->unableToUseMove && IsLoudMove(move)
     && CurrentBeat() == ORCHID_BEAT_DROP && HitAFoe(attacker))
    {
        OrchidClubFx_RequestFlash();
        return Announce(MSG_CLUB_DROP_HIT);
    }
    return FALSE;
}

// End-of-turn messages, one per call; each step shows at most once a turn.
enum
{
    STEP_HEAL,
    STEP_LOVERS,   // Tarot: one step for each battler
    STEP_LOVERS_LAST = STEP_LOVERS + MAX_BATTLERS_COUNT - 1,
    STEP_RESULT,   // groove cheer / call filled / trial broken / overclock
    STEP_NEXT,     // what the next turn brings
    STEP_DONE,
};

static bool32 EndTurnStep(u32 step)
{
    u32 next = Turn(), battler; // already counted: see Turn()

    switch (step)
    {
    case STEP_HEAL:
        battler = sState.healBattler;
        sState.healBattler = 0xFF;
        if (battler < gBattlersCount && IsBattlerAlive(battler) && gBattleMons[battler].hp < gBattleMons[battler].maxHP)
        {
            gBattlerAttacker = battler;
            SetHealAmount(battler, sState.healAmount);
            gBattleCommunication[MULTISTRING_CHOOSER] = (sState.kind == KIND_DUNGEON) ? 0 : 1;
            BattleScriptCall(BattleScript_OrchidHeal);
            return TRUE;
        }
        return FALSE;
    case STEP_LOVERS ... STEP_LOVERS_LAST:
        battler = step - STEP_LOVERS;
        if (sState.kind == KIND_TAROT && Tarot_HasRule(TAROT_LOVERS) && battler < gBattlersCount && IsBattlerAlive(battler)
         && gBattleMons[battler].hp < gBattleMons[battler].maxHP && !gBattleMons[battler].volatiles.healBlockTimer)
        {
            gBattlerAttacker = battler;
            SetHealAmount(battler, max(gBattleMons[battler].maxHP / 16, 1));
            gBattleCommunication[MULTISTRING_CHOOSER] = 2;
            BattleScriptCall(BattleScript_OrchidHeal);
            return TRUE;
        }
        return FALSE;
    case STEP_RESULT:
        switch (sState.kind)
        {
        case KIND_TAROT:
            if (Tarot_HasRule(TAROT_JUDGEMENT))
            {
                bool32 any = FALSE;
                u32 stat;
                for (battler = 0; battler < gBattlersCount; battler++)
                {
                    for (stat = 0; stat < NUM_BATTLE_STATS; stat++)
                    {
                        if (gBattleMons[battler].statStages[stat] != DEFAULT_STAT_STAGE)
                            any = TRUE;
                        gBattleMons[battler].statStages[stat] = DEFAULT_STAT_STAGE;
                    }
                }
                if (any)
                    return Announce(MSG_TAROT_WIPE);
            }
            break;
        case KIND_CLUB:
            if (sState.cheeredTurn == Turn()) // set during the turn that just ended
            {
                PREPARE_BYTE_NUMBER_BUFFER(gBattleTextBuff1, 2, gOrchidBattleResult.groove);
                OrchidClubFx_Cheer();
                return Announce(MSG_CLUB_CHEER);
            }
            break;
        case KIND_MARKET:
            if (sState.calledTurn == Turn())
                return Announce(MSG_CALL_FILLED);
            break;
        case KIND_SPIRE:
            SpireEndTurnChecks();
            if (gOrchidBattleResult.trialFailed && !sState.trialBroken)
            {
                sState.trialBroken = TRUE;
                BattleScriptCall(BattleScript_OrchidTrialBroken);
                return TRUE;
            }
            break;
        case KIND_FACTORY:
            for (battler = 0; battler < gBattlersCount; battler++)
            {
                u32 side = GetBattlerSide(battler), slot = gBattlerPartyIndexes[battler] % PARTY_SIZE;
                if (*ChargeOf(battler) >= OVERCLOCK_FULL && !(sState.overclockShown[side] & (1 << slot)) && IsBattlerAlive(battler))
                {
                    sState.overclockShown[side] |= 1 << slot;
                    gBattlerAttacker = battler;
                    gBattleCommunication[MULTISTRING_CHOOSER] = OrchidBattle_GetSanctionedGimmick(FactorySet()) == GIMMICK_TERA ? 0 : 1;
                    BattleScriptCall(BattleScript_OrchidOverclock);
                    return TRUE;
                }
            }
            break;
        }
        return FALSE;
    case STEP_NEXT:
        switch (sState.kind)
        {
        case KIND_CLUB:
            battler = OrchidBattle_GetBeat(RunBattle(), next); // the next beat
            return Announce(battler == ORCHID_BEAT_DROP ? MSG_CLUB_NEXT_DROP : (battler == ORCHID_BEAT_LOUD ? MSG_CLUB_NEXT_LOUD : MSG_CLUB_NEXT_QUIET));
        case KIND_GARDEN:
            battler = OrchidBattle_GetSeason(RunBattle(), next); // the next season
            if (next > 0 && battler != OrchidBattle_GetSeason(RunBattle(), next - 1))
                return Announce(MSG_SEASON_SPRING + battler);
            break;
        case KIND_DUNGEON:
            if (!sState.torchOut && next >= OrchidBattle_GetTorchTurns(OrchidDungeon_GetFloor(), OrchidDungeon_HasRelic(RELIC_LANTERN)))
            {
                sState.torchOut = TRUE;
                return Announce(MSG_TORCH_OUT);
            }
            break;
        case KIND_MARKET:
            return Announce(MSG_CALL(OrchidBattle_GetCall(RunBattle(), OrchidMarket_GetCallStall(), next)));
        case KIND_TAROT:
            // every three turns, a new card: the old one's effects come off as it's dealt
            if (next > 0 && next % TAROT_DRAW_TURNS == 0)
            {
                BattleScriptCall(BattleScript_TarotDraw);
                return TRUE;
            }
            break;
        }
        return FALSE;
    }
    return FALSE;
}

// HandleEndTurnArenaTurnEnd: TRUE while a message is running (it is called again until FALSE)
bool32 OrchidBattle_EndTurn(void)
{
    if (sState.kind == KIND_NONE)
        return FALSE;
    if (sState.announcedTurn != Turn() + 1)
    {
        sState.announcedTurn = Turn() + 1;
        sState.announceStep = STEP_HEAL;
    }
    while (sState.announceStep < STEP_DONE)
    {
        if (EndTurnStep(sState.announceStep++))
            return TRUE;
    }
    return FALSE;
}

// ---------------------------------------------------------------- first turn

bool32 OrchidBattle_HasFirstTurnEffect(u32 battler)
{
    return gQueuedStatBoosts[battler].stats != 0 || gOrchidQueuedVolatiles[battler] != 0;
}

// The stat stages are already applied by the caller. Applies the volatiles and picks the message.
const u8 *OrchidBattle_ApplyFirstTurnEffect(u32 battler)
{
    u32 volatiles = gOrchidQueuedVolatiles[battler];

    gOrchidQueuedVolatiles[battler] = 0;
    if (volatiles & ORCHID_VOLATILE_CONFUSE)
        gBattleMons[battler].volatiles.confusionTimer = 2 + Random() % 4;
    if (volatiles & ORCHID_VOLATILE_FOCUS_ENERGY)
        gBattleMons[battler].volatiles.focusEnergy = TRUE;

    switch (sState.kind)
    {
    case KIND_CLUB:
        return BattleScript_ClubVibe;
    case KIND_MARKET:
        if (volatiles & ORCHID_VOLATILE_CONFUSE)
            return BattleScript_MarketYuck;
        if (volatiles & ORCHID_NOTE_LIKED)
            return BattleScript_MarketYum;
        return BattleScript_MarketMeal;
    case KIND_DUNGEON:
        if (volatiles & ORCHID_NOTE_AMBUSH)
            return IsOnPlayerSide(battler) ? BattleScript_DungeonAmbush : BattleScript_DungeonAmbushed;
        if (IsOnPlayerSide(battler))
            return BattleScript_DungeonRelic;
        break;
    case KIND_GARDEN:
        if (IsOnPlayerSide(battler))
            return BattleScript_GardenBloom;
        break;
    case KIND_SPIRE:
        return BattleScript_SpireAltitude;
    case KIND_TAROT:
        if (volatiles & ORCHID_NOTE_TAROT)
            return Tarot_NeedsFirstDraw() ? BattleScript_TarotFirstDraw : BattleScript_TarotStart;
        break;
    }
    return BattleScript_TotemBoost;
}

void OrchidBattle_ClearFirstTurnEffects(void)
{
    memset(gOrchidQueuedVolatiles, 0, sizeof(gOrchidQueuedVolatiles));
}

// ---------------------------------------------------------------- names for the overworld scripts

static const u8 *const sCallNames[ORCHID_CALL_COUNT] =
{
    [ORCHID_CALL_SPICY]  = COMPOUND_STRING("something spicy (a Fire move)"),
    [ORCHID_CALL_COLD]   = COMPOUND_STRING("something cold (an Ice move)"),
    [ORCHID_CALL_SWEET]  = COMPOUND_STRING("something sweet (a Fairy move)"),
    [ORCHID_CALL_FRESH]  = COMPOUND_STRING("something fresh (a Grass move)"),
    [ORCHID_CALL_SEA]    = COMPOUND_STRING("something from the sea (Water)"),
    [ORCHID_CALL_ZING]   = COMPOUND_STRING("something zingy (Electric)"),
    [ORCHID_CALL_EARTHY] = COMPOUND_STRING("something earthy (Ground or Rock)"),
    [ORCHID_CALL_HEARTY] = COMPOUND_STRING("something hearty (a strong physical move)"),
    [ORCHID_CALL_LIGHT]  = COMPOUND_STRING("something light (a status move)"),
};

static const u8 *const sSeasonNames[ORCHID_SEASON_COUNT] =
{
    COMPOUND_STRING("spring"), COMPOUND_STRING("summer"), COMPOUND_STRING("autumn"), COMPOUND_STRING("winter"),
};

const u8 *OrchidBattle_GetCallName(u32 call)
{
    return sCallNames[call < ORCHID_CALL_COUNT ? call : 0];
}

const u8 *OrchidBattle_GetSeasonName(u32 season)
{
    return sSeasonNames[season % ORCHID_SEASON_COUNT];
}

// "LOUD - quiet - LOUD - DROP"
void OrchidBattle_BufferBeats(u8 *dst, u32 battle)
{
    static const u8 *const sBeatNames[] = {COMPOUND_STRING("quiet"), COMPOUND_STRING("LOUD"), COMPOUND_STRING("DROP")};
    u32 i;

    for (i = 0; i < ORCHID_BEATS_PER_BAR; i++)
    {
        if (i != 0)
            dst = StringCopy(dst, COMPOUND_STRING(" - "));
        dst = StringCopy(dst, sBeatNames[OrchidBattle_GetBeat(battle, i)]);
    }
}
