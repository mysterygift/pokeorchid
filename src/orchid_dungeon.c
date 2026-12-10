// Battle Dungeon: a 30-floor Battle Pyramid run. Runs in the Pyramid's slot
// (ORCHID_FACILITY_DUNGEON == FRONTIER_FACILITY_PYRAMID) and keeps the Pyramid's random floors, light,
// bag, wild Pokémon and trainers. On top of that:
//   - 30 floors. frontier.curChallengeBattleNum cycles 0-6 for the Pyramid's own tables (floor layouts,
//     palettes, pickups, the start menu pips); the real floor is run.data[DUNGEON_FLOOR].
//   - On every staircase you pick 1 of 3 relics: passive perks for the rest of the run (a 32-bit mask).
//   - A guardian (a totem-style Pokémon from the Orchid pool with stat boosts) holds the stairs of
//     floors 7, 14, 21 and 28. The Dungeon Master (the Pyramid's Brain slot) waits on floor 30.
//   - Trainers pay Dungeon Coins, spent at a Kecleon shop that shows up on some floors.
//   - Some Poké Balls on the floor are cursed: a status, a stat drop, lost HP or drained PP for the
//     lead. More of them, and nastier ones, the deeper you go.
//   - A Field Nurse heals the team on about 1 floor in 6: never two floors running, never on a
//     guardian's floor or the floor before one.
// Everything that varies is rolled from the run seed, so nothing but the counters is saved.
#include "global.h"
#include "battle.h"
#include "battle_frontier.h"
#include "battle_pyramid.h"
#include "battle_setup.h"
#include "constants/trainers.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "frontier_util.h"
#include "item.h"
#include "orchid_dungeon.h"
#include "orchid_facilities.h"
#include "party_menu.h"
#include "pokemon.h"
#include "random.h"
#include "string_util.h"
#include "constants/battle_frontier.h"
#include "constants/event_object_movement.h"
#include "constants/frontier_util.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/orchid_factory.h"

enum
{
    DUNGEON_FLOOR,         // 1-30
    DUNGEON_FLOOR_FLAGS,
    DUNGEON_RELICS,        // 4 bytes
    DUNGEON_COINS = DUNGEON_RELICS + 4, // 2 bytes
    DUNGEON_CURSE_STAT = DUNGEON_COINS + 2, // stat + 1 to drop in the next battle, 0 = none
};

// DUNGEON_FLOOR_FLAGS, cleared on every new floor
#define FLOOR_GUARDIAN_BEATEN  (1 << 0)
#define FLOOR_NURSE_USED       (1 << 1)
#define FLOOR_BRAVE_USED       (1 << 6) // after the shop-sold bits
#define FLOOR_SOLD_SHIFT       2   // 4 bits: shop slots sold

#define DUNGEON_KEY_RELIC    0x4452 // 'DR'
#define DUNGEON_KEY_NURSE    0x444E // 'DN'
#define DUNGEON_KEY_SHOP     0x4453 // 'DS'
#define DUNGEON_KEY_CURSE    0x4443 // 'DC'
#define DUNGEON_KEY_GUARDIAN 0x4447 // 'DG'

extern const u8 BattleDungeon_EventScript_Nurse[];
extern const u8 BattleDungeon_EventScript_Kecleon[];

struct DungeonRelic
{
    const u8 *name;
    const u8 *desc;
};

static const struct DungeonRelic sRelics[RELIC_COUNT] =
{
    [RELIC_MENDER]  = {COMPOUND_STRING("Mender's Charm"),  COMPOUND_STRING("Your team heals a little\nafter every trainer battle.")},
    [RELIC_ETHER]   = {COMPOUND_STRING("Ether Pouch"),     COMPOUND_STRING("Every move gets 2 PP back\nafter every trainer battle.")},
    [RELIC_CLEANSE] = {COMPOUND_STRING("Cleansing Bell"),  COMPOUND_STRING("Status conditions are cured\nafter every trainer battle.")},
    [RELIC_SWIFT]   = {COMPOUND_STRING("Swift Anklet"),    COMPOUND_STRING("Your lead starts every battle\nwith +1 Speed.")},
    [RELIC_POWER]   = {COMPOUND_STRING("Power Band"),      COMPOUND_STRING("Your lead starts every battle\nwith +1 Attack.")},
    [RELIC_GUARD]   = {COMPOUND_STRING("Guard Shell"),     COMPOUND_STRING("Your lead starts every battle\nwith +1 Defense.")},
    [RELIC_SAGE]    = {COMPOUND_STRING("Sage Lens"),       COMPOUND_STRING("Your lead starts every battle\nwith +1 Sp. Atk.")},
    [RELIC_WARD]    = {COMPOUND_STRING("Ward Scarf"),      COMPOUND_STRING("Your lead starts every battle\nwith +1 Sp. Def.")},
    [RELIC_HAWK]    = {COMPOUND_STRING("Hawk Eye"),        COMPOUND_STRING("Your lead starts every battle\nwith +1 accuracy.")},
    [RELIC_PURSE]   = {COMPOUND_STRING("Kecleon Purse"),   COMPOUND_STRING("Trainers pay you double\nDungeon Coins.")},
    [RELIC_LANTERN] = {COMPOUND_STRING("Lantern"),         COMPOUND_STRING("You can see further on\nevery floor.")},
    [RELIC_CLOVER]  = {COMPOUND_STRING("Four-Leaf Clover"), COMPOUND_STRING("Half as many Poké Balls\nare cursed.")},
    [RELIC_AMULET]  = {COMPOUND_STRING("Purity Amulet"),   COMPOUND_STRING("Curses can't give your\nPokémon status conditions.")},
    [RELIC_PHOENIX] = {COMPOUND_STRING("Phoenix Plume"),   COMPOUND_STRING("Fainted Pokémon get back up\nwith some HP on each floor.")},
    [RELIC_VIGOR]   = {COMPOUND_STRING("Vigor Root"),      COMPOUND_STRING("Your team heals a little\non every new floor.")},
    [RELIC_SCOPE]   = {COMPOUND_STRING("Scope Charm"),     COMPOUND_STRING("Your Pokémon start every\nbattle focused for crits.")},
    [RELIC_SHELL]   = {COMPOUND_STRING("Shell Chime"),     COMPOUND_STRING("Your Pokémon heal 1/8 of\nthe damage they deal.")},
    [RELIC_BRAVE]   = {COMPOUND_STRING("Brave Charm"),     COMPOUND_STRING("Once a floor, a Pokémon\nhangs on after a KO.")},
};

// Stat relics, in the order of their stats
static const u8 sStatRelics[][2] =
{
    {RELIC_POWER, STAT_ATK},
    {RELIC_GUARD, STAT_DEF},
    {RELIC_SWIFT, STAT_SPEED},
    {RELIC_SAGE,  STAT_SPATK},
    {RELIC_WARD,  STAT_SPDEF},
    {RELIC_HAWK,  STAT_ACC},
};

static const u8 *const sCurseTexts[CURSE_COUNT] =
{
    [CURSE_POISON]    = COMPOUND_STRING("{STR_VAR_1} was poisoned!"),
    [CURSE_PARALYSIS] = COMPOUND_STRING("{STR_VAR_1} was paralyzed!"),
    [CURSE_STAT_DROP] = COMPOUND_STRING("{STR_VAR_1} feels weaker...\nIt will lose {STR_VAR_2} next battle."),
    [CURSE_BURN]      = COMPOUND_STRING("{STR_VAR_1} was burned!"),
    [CURSE_HP_DOWN]   = COMPOUND_STRING("{STR_VAR_1}'s strength was sapped!"),
    [CURSE_SLEEP]     = COMPOUND_STRING("{STR_VAR_1} fell asleep!"),
    [CURSE_PP_DRAIN]  = COMPOUND_STRING("{STR_VAR_1}'s {STR_VAR_2}\nran out of PP!"),
};

static const u8 *const sStatNames[] =
{
    [STAT_ATK]   = COMPOUND_STRING("Attack"),
    [STAT_DEF]   = COMPOUND_STRING("Defense"),
    [STAT_SPEED] = COMPOUND_STRING("Speed"),
    [STAT_SPATK] = COMPOUND_STRING("Sp. Atk"),
    [STAT_SPDEF] = COMPOUND_STRING("Sp. Def"),
};

struct ShopItem
{
    u16 item;
    u8 price;
};

static const struct ShopItem sShopItems[] =
{
    {ITEM_SITRUS_BERRY, 3},
    {ITEM_LUM_BERRY,    4},
    {ITEM_HYPER_POTION, 4},
    {ITEM_FULL_HEAL,    3},
    {ITEM_REVIVE,       6},
    {ITEM_MAX_ETHER,    5},
    {ITEM_X_ATTACK,     2},
    {ITEM_X_SPEED,      2},
    {ITEM_X_SP_ATK,     2},
    {ITEM_ELIXIR,       8},
    {ITEM_FULL_RESTORE, 9},
    {ITEM_MAX_REVIVE,   10},
};

// Guardian stat boosts by guardian (floors 7, 14, 21, 28), indexed by STAT_*
static const s8 sGuardianBoosts[4][NUM_STATS] =
{
    {[STAT_DEF] = 1},
    {[STAT_ATK] = 1, [STAT_SPATK] = 1},
    {[STAT_ATK] = 1, [STAT_DEF] = 1, [STAT_SPEED] = 1},
    {[STAT_ATK] = 1, [STAT_DEF] = 1, [STAT_SPEED] = 1, [STAT_SPATK] = 1, [STAT_SPDEF] = 1},
};

static u8 *Data(void)
{
    return gSaveBlock3Ptr->facilityRun.data;
}

static u32 GetRelicMask(void)
{
    u8 *d = Data();
    return d[DUNGEON_RELICS] | (d[DUNGEON_RELICS + 1] << 8) | (d[DUNGEON_RELICS + 2] << 16) | ((u32)d[DUNGEON_RELICS + 3] << 24);
}

static void SetRelicMask(u32 mask)
{
    u8 *d = Data();
    d[DUNGEON_RELICS] = mask;
    d[DUNGEON_RELICS + 1] = mask >> 8;
    d[DUNGEON_RELICS + 2] = mask >> 16;
    d[DUNGEON_RELICS + 3] = mask >> 24;
}

static void SetCoins(u32 coins)
{
    if (coins > 9999)
        coins = 9999;
    Data()[DUNGEON_COINS] = coins;
    Data()[DUNGEON_COINS + 1] = coins >> 8;
}

bool32 OrchidDungeon_IsActive(void)
{
    return OrchidFacility_IsRunActive(ORCHID_FACILITY_DUNGEON);
}

u32 OrchidDungeon_GetFloor(void)
{
    return Data()[DUNGEON_FLOOR];
}

bool32 OrchidDungeon_HasRelic(u32 relic)
{
    return OrchidDungeon_IsActive() && (GetRelicMask() & (1u << relic));
}

u32 OrchidDungeon_GetCoins(void)
{
    return Data()[DUNGEON_COINS] | (Data()[DUNGEON_COINS + 1] << 8);
}

bool32 OrchidDungeon_IsMinibossFloor(u32 floor)
{
    return floor < ORCHID_DUNGEON_FLOORS && floor % ORCHID_DUNGEON_MINIBOSS_EVERY == 0;
}

bool32 OrchidDungeon_IsNurseFloor(u32 floor)
{
    u32 f;
    bool32 previous = FALSE, nurse = FALSE;

    // Walk up from floor 2 so "never two floors running" can see the floor before
    for (f = 2; f <= floor; f++)
    {
        nurse = !previous
             && !OrchidDungeon_IsMinibossFloor(f)
             && !OrchidDungeon_IsMinibossFloor(f + 1)
             && f < ORCHID_DUNGEON_FLOORS
             && OrchidFacility_RandRange(DUNGEON_KEY_NURSE + f, 6) == 0;
        previous = nurse;
    }
    return nurse;
}

bool32 OrchidDungeon_IsShopFloor(u32 floor)
{
    return floor >= 2 && floor < ORCHID_DUNGEON_FLOORS
        && !OrchidDungeon_IsMinibossFloor(floor)
        && !OrchidDungeon_IsNurseFloor(floor)
        && OrchidFacility_RandRange(DUNGEON_KEY_SHOP + floor, 5) == 0;
}

// Up to three relics you don't have yet, the same three for the same floor of the same run
u32 OrchidDungeon_GetRelicChoices(u32 floor, u8 *choices)
{
    u32 owned = GetRelicMask();
    u32 i, n = 0;

    for (i = 0; i < RELIC_COUNT && n < ORCHID_DUNGEON_RELIC_CHOICES; i++)
    {
        u32 relic = OrchidFacility_PermutedIndex(i, RELIC_COUNT, DUNGEON_KEY_RELIC + floor);
        if (!(owned & (1u << relic)))
            choices[n++] = relic;
    }
    return n;
}

u32 OrchidDungeon_GetCursePercent(u32 floor)
{
    u32 percent = (floor <= 10) ? 10 : (floor <= 20) ? 18 : 25;

    if (OrchidDungeon_HasRelic(RELIC_CLOVER))
        percent /= 2;
    return percent;
}

s32 OrchidDungeon_GetCurse(u32 floor, u32 localId)
{
    u32 key = DUNGEON_KEY_CURSE + floor * 64 + localId;
    u32 kinds = (floor <= 10) ? CURSE_BURN : (floor <= 20) ? CURSE_SLEEP : CURSE_COUNT;

    if (OrchidFacility_RandRange(key, 100) >= OrchidDungeon_GetCursePercent(floor))
        return -1;
    return OrchidFacility_RandRange(key + 0x8000, kinds);
}

static struct Pokemon *GetLead(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG)
         && GetMonData(mon, MON_DATA_HP) != 0)
            return mon;
    }
    return &gParties[B_TRAINER_PLAYER][0];
}

static void HealPercent(struct Pokemon *mon, u32 percent, bool32 revive)
{
    u32 hp = GetMonData(mon, MON_DATA_HP);
    u32 maxHP = GetMonData(mon, MON_DATA_MAX_HP);

    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || (hp == 0 && !revive) || (hp != 0 && revive))
        return;
    hp += max(1, maxHP * percent / 100);
    if (hp > maxHP)
        hp = maxHP;
    SetMonData(mon, MON_DATA_HP, &hp);
}

static void RestorePP(struct Pokemon *mon, u32 amount)
{
    u32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u32 move = GetMonData(mon, MON_DATA_MOVE1 + i);
        u32 pp = GetMonData(mon, MON_DATA_PP1 + i);
        u32 maxPP = CalculatePPWithBonus(move, GetMonData(mon, MON_DATA_PP_BONUSES), i);
        if (move == MOVE_NONE)
            continue;
        pp = min(pp + amount, maxPP);
        SetMonData(mon, MON_DATA_PP1 + i, &pp);
    }
}

// Applies a curse to the lead and buffers its message in gStringVar4. Returns the curse's effect:
// FALSE if the Purity Amulet blocked it.
u32 OrchidDungeon_ApplyCurse(u32 curse, u32 floor, u32 localId)
{
    struct Pokemon *lead = GetLead();
    u32 roll = OrchidFacility_Hash(DUNGEON_KEY_CURSE + floor * 64 + localId + 0x4000);
    u32 status = 0;
    u32 value;

    GetMonNickname(lead, gStringVar1);
    switch (curse)
    {
    case CURSE_POISON:    status = STATUS1_POISON; break;
    case CURSE_PARALYSIS: status = STATUS1_PARALYSIS; break;
    case CURSE_BURN:      status = STATUS1_BURN; break;
    case CURSE_SLEEP:     status = STATUS1_SLEEP_TURN(2 + roll % 3); break;
    case CURSE_STAT_DROP:
        value = STAT_ATK + roll % (STAT_SPDEF - STAT_ATK + 1);
        Data()[DUNGEON_CURSE_STAT] = value + 1;
        StringCopy(gStringVar2, sStatNames[value]);
        break;
    case CURSE_HP_DOWN:
        value = GetMonData(lead, MON_DATA_HP);
        if (value > 1)
            value -= min(value - 1, max(1, GetMonData(lead, MON_DATA_MAX_HP) / 4));
        SetMonData(lead, MON_DATA_HP, &value);
        break;
    case CURSE_PP_DRAIN:
    {
        u32 moves = 0, slot;
        while (moves < MAX_MON_MOVES && GetMonData(lead, MON_DATA_MOVE1 + moves) != MOVE_NONE)
            moves++;
        slot = roll % max(1, moves);
        value = 0;
        SetMonData(lead, MON_DATA_PP1 + slot, &value);
        StringCopy(gStringVar2, GetMoveName(GetMonData(lead, MON_DATA_MOVE1 + slot)));
        break;
    }
    }
    if (status != 0)
    {
        if (OrchidDungeon_HasRelic(RELIC_AMULET) || GetMonData(lead, MON_DATA_STATUS) != 0)
        {
            StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("A dark aura washed over {STR_VAR_1}...\nbut nothing happened!"));
            return FALSE;
        }
        SetMonData(lead, MON_DATA_STATUS, &status);
    }
    StringExpandPlaceholders(gStringVar4, sCurseTexts[curse]);
    return TRUE;
}

u32 OrchidDungeon_GetCoinsPerTrainer(u32 floor)
{
    u32 coins = 2 + floor / 10;

    if (OrchidDungeon_HasRelic(RELIC_PURSE))
        coins *= 2;
    return coins;
}

static bool32 IsShopRelicSlot(u32 slot)
{
    return slot == ORCHID_DUNGEON_SHOP_SLOTS - 1;
}

static u32 GetShopRelic(u32 floor)
{
    u8 choices[ORCHID_DUNGEON_RELIC_CHOICES];

    // The relic you'd be offered on the next staircase's last slot: a different one from the stairs' first two
    if (OrchidDungeon_GetRelicChoices(floor + 0x40, choices) == 0)
        return RELIC_COUNT;
    return choices[0];
}

u16 OrchidDungeon_GetShopItem(u32 floor, u32 slot)
{
    return sShopItems[OrchidFacility_PermutedIndex(slot, ARRAY_COUNT(sShopItems), DUNGEON_KEY_SHOP + floor * 8)].item;
}

u32 OrchidDungeon_GetShopPrice(u32 floor, u32 slot)
{
    if (IsShopRelicSlot(slot))
        return ORCHID_DUNGEON_RELIC_PRICE;
    return sShopItems[OrchidFacility_PermutedIndex(slot, ARRAY_COUNT(sShopItems), DUNGEON_KEY_SHOP + floor * 8)].price;
}

// Guardians are tier 3-4 sets from the Factory pool
u16 OrchidDungeon_GetMinibossSet(u32 floor)
{
    u32 first = ORCHID_FACTORY_TIER3_FIRST, size = ORCHID_FACTORY_TIER4_LAST - first + 1;
    return first + OrchidFacility_RandRange(DUNGEON_KEY_GUARDIAN + floor, size);
}

const u8 *OrchidDungeon_GetObjectScript(u16 graphicsId)
{
    if (!OrchidDungeon_IsActive())
        return NULL;
    if (graphicsId == OBJ_EVENT_GFX_NURSE)
        return BattleDungeon_EventScript_Nurse;
    if (graphicsId == OBJ_EVENT_GFX_KECLEON)
        return BattleDungeon_EventScript_Kecleon;
    return NULL;
}

// ---- Hooks ----

// Turns the floor's last Poké Ball into the Field Nurse and the one before it into the Kecleon shop
void OrchidDungeon_DecorateFloor(void)
{
    struct ObjectEventTemplate *events = gSaveBlock1Ptr->objectEventTemplates;
    u32 floor = OrchidDungeon_GetFloor();
    s32 i;
    bool32 nurse, shop;

    if (!OrchidDungeon_IsActive())
        return;
    nurse = OrchidDungeon_IsNurseFloor(floor);
    shop = OrchidDungeon_IsShopFloor(floor);
    for (i = OBJECT_EVENT_TEMPLATES_COUNT - 1; i >= 0 && (nurse || shop); i--)
    {
        if (events[i].localId == LOCALID_NONE || events[i].graphicsId != OBJ_EVENT_GFX_ITEM_BALL)
            continue;
        events[i].graphicsId = nurse ? OBJ_EVENT_GFX_NURSE : OBJ_EVENT_GFX_KECLEON;
        events[i].movementType = MOVEMENT_TYPE_FACE_DOWN;
        if (nurse)
            nurse = FALSE;
        else
            shop = FALSE;
    }
}

// Relics boost the lead; a pending stat-drop curse weakens it once
void OrchidDungeon_QueueBattleBoosts(void)
{
    struct QueuedStatBoost *boost = &gQueuedStatBoosts[B_POSITION_PLAYER_LEFT];
    u32 i, curse;

    if (!OrchidDungeon_IsActive())
        return;
    memset(boost, 0, sizeof(*boost));
    for (i = 0; i < ARRAY_COUNT(sStatRelics); i++)
    {
        if (OrchidDungeon_HasRelic(sStatRelics[i][0]))
        {
            boost->stats |= 1 << sStatRelics[i][1];
            boost->statChanges[sStatRelics[i][1]] = 1;
        }
    }
    curse = Data()[DUNGEON_CURSE_STAT];
    if (curse != 0)
    {
        boost->stats |= 1 << (curse - 1);
        boost->statChanges[curse - 1] -= 1;
        if (boost->statChanges[curse - 1] == 0)
            boost->stats &= ~(1 << (curse - 1));
        Data()[DUNGEON_CURSE_STAT] = 0;
    }
}

u32 OrchidDungeon_AdjustLightRadius(u32 radius)
{
    if (OrchidDungeon_HasRelic(RELIC_LANTERN))
        radius += ORCHID_DUNGEON_LIGHT_BONUS;
    return radius;
}

void OrchidDungeon_BufferFloorName(u8 *dst)
{
    u32 floor = OrchidDungeon_GetFloor();

    if (floor >= ORCHID_DUNGEON_FLOORS)
    {
        StringCopy(dst, COMPOUND_STRING("Dungeon Depths"));
        return;
    }
    dst = StringCopy(dst, COMPOUND_STRING("Floor "));
    ConvertIntToDecimalStringN(dst, floor, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// The Dungeon Master always waits on floor 30: silver first, then gold, then rematches
u8 OrchidDungeon_GetBrainStatus(void)
{
    switch (GetPlayerSymbolCountForFacility(FRONTIER_FACILITY_PYRAMID))
    {
    case 0:  return FRONTIER_BRAIN_SILVER;
    case 1:  return FRONTIER_BRAIN_GOLD;
    default: return FRONTIER_BRAIN_STREAK_LONG;
    }
}

// ---- callnatives ----

void OrchidDungeon_StartRun(void)
{
    OrchidFacility_StartRun(ORCHID_FACILITY_DUNGEON, gSaveBlock2Ptr->frontier.lvlMode);
    Data()[DUNGEON_FLOOR] = 1;
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = 0;
}

void OrchidDungeon_EndRun(void)
{
    if (OrchidDungeon_IsActive())
        OrchidFacility_EndRun();
}

void OrchidDungeon_IsActiveScript(void)
{
    gSpecialVar_Result = OrchidDungeon_IsActive();
}

void OrchidDungeon_IsGuardedStairs(void)
{
    gSpecialVar_Result = OrchidDungeon_IsMinibossFloor(OrchidDungeon_GetFloor())
                      && !(Data()[DUNGEON_FLOOR_FLAGS] & FLOOR_GUARDIAN_BEATEN);
}

// After setwildbattle: swaps in the guardian's set and its aura
void OrchidDungeon_SetupMiniboss(void)
{
    u32 floor = OrchidDungeon_GetFloor();
    u32 guardian = min(floor / ORCHID_DUNGEON_MINIBOSS_EVERY, 4) - 1;
    u32 level = OrchidFacility_GetFlatLevel(gSaveBlock3Ptr->facilityRun.lvlMode);
    struct QueuedStatBoost *boost = &gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT];
    u32 stat;

    CreateFacilityMon(&gOrchidFactoryMons[OrchidDungeon_GetMinibossSet(floor)], level, MAX_PER_STAT_IVS,
                      Random32(), 0, &gParties[B_TRAINER_OPPONENT_A][0]);
    GetMonNickname(&gParties[B_TRAINER_OPPONENT_A][0], gStringVar1);
    memset(boost, 0, sizeof(*boost));
    for (stat = STAT_ATK; stat < NUM_STATS; stat++)
    {
        if (sGuardianBoosts[guardian][stat] != 0)
        {
            boost->stats |= 1 << stat;
            boost->statChanges[stat] = sGuardianBoosts[guardian][stat];
        }
    }
}

// After dowildbattle. The Pyramid's ON_RESUME has already read (and cleared) the battle outcome, so a
// fainted guardian is the sign of a win. VAR_RESULT = TRUE if it's beaten.
void OrchidDungeon_CheckMiniboss(void)
{
    gSpecialVar_Result = (GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_HP) == 0);
    if (gSpecialVar_Result)
        Data()[DUNGEON_FLOOR_FLAGS] |= FLOOR_GUARDIAN_BEATEN;
}

// VAR_0x8004 = slot. VAR_RESULT = how many relics are on offer, STR_VAR_1 = this slot's name,
// VAR_0x8005 = its relic id.
void OrchidDungeon_BufferRelicChoice(void)
{
    u8 choices[ORCHID_DUNGEON_RELIC_CHOICES];
    u32 n = OrchidDungeon_GetRelicChoices(OrchidDungeon_GetFloor(), choices);

    gSpecialVar_Result = n;
    if (gSpecialVar_0x8004 < n)
    {
        gSpecialVar_0x8005 = choices[gSpecialVar_0x8004];
        StringCopy(gStringVar1, sRelics[gSpecialVar_0x8005].name);
    }
}

// VAR_RESULT = relic id from the menu
void OrchidDungeon_TakeRelic(void)
{
    u32 relic = gSpecialVar_Result;

    if (relic >= RELIC_COUNT)
        return;
    SetRelicMask(GetRelicMask() | (1u << relic));
    StringCopy(gStringVar1, sRelics[relic].name);
    StringCopy(gStringVar2, sRelics[relic].desc);
}

// Climbs a floor. VAR_RESULT = TRUE when that's the top.
void OrchidDungeon_NextFloor(void)
{
    u32 floor = OrchidDungeon_GetFloor() + 1;
    u32 i;

    Data()[DUNGEON_FLOOR] = floor;
    Data()[DUNGEON_FLOOR_FLAGS] = 0;
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = (floor - 1) % FRONTIER_STAGES_PER_CHALLENGE;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (OrchidDungeon_HasRelic(RELIC_PHOENIX))
            HealPercent(&gParties[B_TRAINER_PLAYER][i], 25, TRUE);
        if (OrchidDungeon_HasRelic(RELIC_VIGOR))
            HealPercent(&gParties[B_TRAINER_PLAYER][i], 10, FALSE);
    }
    gSpecialVar_Result = (floor >= ORCHID_DUNGEON_FLOORS);
}

// After a won trainer battle: coins (buffered in STR_VAR_1, VAR_RESULT = how many) and relic effects
void OrchidDungeon_AfterTrainerBattle(void)
{
    u32 coins = OrchidDungeon_GetCoinsPerTrainer(OrchidDungeon_GetFloor());
    u32 i, none = 0;

    gSpecialVar_Result = 0;
    if (!OrchidDungeon_IsActive())
        return;
    SetCoins(OrchidDungeon_GetCoins() + coins);
    gSpecialVar_Result = coins;
    ConvertIntToDecimalStringN(gStringVar1, coins, STR_CONV_MODE_LEFT_ALIGN, 2);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_HP) == 0)
            continue;
        if (OrchidDungeon_HasRelic(RELIC_MENDER))
            HealPercent(mon, 15, FALSE);
        if (OrchidDungeon_HasRelic(RELIC_ETHER))
            RestorePP(mon, 2);
        if (OrchidDungeon_HasRelic(RELIC_CLEANSE))
            SetMonData(mon, MON_DATA_STATUS, &none);
    }
}

// Before an item ball opens. VAR_RESULT = TRUE if it was cursed (message in gStringVar4).
void OrchidDungeon_TryCurse(void)
{
    u32 floor = OrchidDungeon_GetFloor();
    s32 curse;

    gSpecialVar_Result = FALSE;
    if (!OrchidDungeon_IsActive())
        return;
    curse = OrchidDungeon_GetCurse(floor, gSpecialVar_LastTalked);
    if (curse < 0)
        return;
    OrchidDungeon_ApplyCurse(curse, floor, gSpecialVar_LastTalked);
    gSpecialVar_Result = TRUE;
}

// VAR_RESULT = FALSE if this floor's nurse has already healed you
void OrchidDungeon_Nurse(void)
{
    if (Data()[DUNGEON_FLOOR_FLAGS] & FLOOR_NURSE_USED)
    {
        gSpecialVar_Result = FALSE;
        return;
    }
    Data()[DUNGEON_FLOOR_FLAGS] |= FLOOR_NURSE_USED;
    gSpecialVar_Result = TRUE;
}

void OrchidDungeon_BufferCoins(void)
{
    ConvertIntToDecimalStringN(gStringVar2, OrchidDungeon_GetCoins(), STR_CONV_MODE_LEFT_ALIGN, 4);
}

// VAR_0x8004 = slot -> STR_VAR_1 = "Item  3c" (or "SOLD OUT")
void OrchidDungeon_BufferShopOffer(void)
{
    u32 floor = OrchidDungeon_GetFloor();
    u32 slot = gSpecialVar_0x8004;
    u8 *end;

    if (Data()[DUNGEON_FLOOR_FLAGS] & (1 << (FLOOR_SOLD_SHIFT + slot))
     || (IsShopRelicSlot(slot) && GetShopRelic(floor) >= RELIC_COUNT))
    {
        StringCopy(gStringVar1, COMPOUND_STRING("- sold out -"));
        return;
    }
    if (IsShopRelicSlot(slot))
        end = StringCopy(gStringVar1, sRelics[GetShopRelic(floor)].name);
    else
        end = StringCopy(gStringVar1, GetItemName(OrchidDungeon_GetShopItem(floor, slot)));
    end = StringCopy(end, COMPOUND_STRING(" ("));
    end = ConvertIntToDecimalStringN(end, OrchidDungeon_GetShopPrice(floor, slot), STR_CONV_MODE_LEFT_ALIGN, 2);
    StringCopy(end, COMPOUND_STRING("c)"));
}

// VAR_RESULT = slot in, ORCHID_DUNGEON_* result out. STR_VAR_1 = what was bought.
void OrchidDungeon_BuyShopOffer(void)
{
    u32 floor = OrchidDungeon_GetFloor();
    u32 slot = gSpecialVar_Result;
    u32 price = OrchidDungeon_GetShopPrice(floor, slot);
    u32 relic = GetShopRelic(floor);

    if (slot >= ORCHID_DUNGEON_SHOP_SLOTS || (Data()[DUNGEON_FLOOR_FLAGS] & (1 << (FLOOR_SOLD_SHIFT + slot)))
     || (IsShopRelicSlot(slot) && relic >= RELIC_COUNT))
    {
        gSpecialVar_Result = ORCHID_DUNGEON_SOLD_OUT;
        return;
    }
    if (OrchidDungeon_GetCoins() < price)
    {
        gSpecialVar_Result = ORCHID_DUNGEON_NO_COINS;
        return;
    }
    if (IsShopRelicSlot(slot))
    {
        SetRelicMask(GetRelicMask() | (1u << relic));
        StringCopy(gStringVar1, sRelics[relic].name);
    }
    else
    {
        u32 item = OrchidDungeon_GetShopItem(floor, slot);
        if (!AddBagItem(item, 1))
        {
            gSpecialVar_Result = ORCHID_DUNGEON_BAG_FULL;
            return;
        }
        StringCopy(gStringVar1, GetItemName(item));
    }
    SetCoins(OrchidDungeon_GetCoins() - price);
    Data()[DUNGEON_FLOOR_FLAGS] |= 1 << (FLOOR_SOLD_SHIFT + slot);
    gSpecialVar_Result = ORCHID_DUNGEON_BOUGHT;
}

// Brave Charm: TRUE the first time a Pokémon would faint on this floor (it hangs on with 1 HP)
bool32 OrchidDungeon_UseBraveCharm(void)
{
    if (!OrchidDungeon_HasRelic(RELIC_BRAVE) || (Data()[DUNGEON_FLOOR_FLAGS] & FLOOR_BRAVE_USED))
        return FALSE;
    Data()[DUNGEON_FLOOR_FLAGS] |= FLOOR_BRAVE_USED;
    return TRUE;
}

// Debug menu: the Dungeon Master on floor 30 (silver or gold is picked by the debug Brain override).
void OrchidDungeon_DebugSetupBrain(void)
{
    OrchidFacility_StartRun(ORCHID_FACILITY_DUNGEON, FRONTIER_LVL_50);
    Data()[DUNGEON_FLOOR] = ORCHID_DUNGEON_FLOORS;
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_PYRAMID);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    SetFacilityPtrsGetLevel();
    TRAINER_BATTLE_PARAM.opponentA = TRAINER_FRONTIER_BRAIN;
}
