#ifndef GUARD_ORCHID_DUNGEON_H
#define GUARD_ORCHID_DUNGEON_H

#define ORCHID_DUNGEON_FLOORS          30 // floor 30 is the top: the Dungeon Master
#define ORCHID_DUNGEON_MINIBOSS_EVERY  7  // a guardian on the stairs of floors 7, 14, 21 and 28
#define ORCHID_DUNGEON_RELIC_CHOICES   3
#define ORCHID_DUNGEON_SHOP_SLOTS      4  // three items and a relic
#define ORCHID_DUNGEON_RELIC_PRICE     12
#define ORCHID_DUNGEON_LIGHT_BONUS     16 // Lantern: added to the floor's starting light radius

enum OrchidDungeonRelic
{
    RELIC_MENDER,   // party heals 15% HP after each trainer battle
    RELIC_ETHER,    // every move gets 2 PP back after each trainer battle
    RELIC_CLEANSE,  // status conditions are cured after each trainer battle
    RELIC_SWIFT,    // lead +1 Speed at the start of every battle
    RELIC_POWER,    // lead +1 Attack
    RELIC_GUARD,    // lead +1 Defense
    RELIC_SAGE,     // lead +1 Sp. Atk
    RELIC_WARD,     // lead +1 Sp. Def
    RELIC_HAWK,     // lead +1 accuracy
    RELIC_PURSE,    // trainers pay double coins
    RELIC_LANTERN,  // a wider light on every floor
    RELIC_CLOVER,   // half as many cursed Poké Balls
    RELIC_AMULET,   // curses can't inflict status conditions
    RELIC_PHOENIX,  // fainted Pokémon get up with 25% HP on each new floor
    RELIC_VIGOR,    // the party heals 10% HP on each new floor
    RELIC_SCOPE,    // battle: your Pokémon start with Focus Energy
    RELIC_SHELL,    // battle: heal 1/8 of the damage your Pokémon deal
    RELIC_BRAVE,    // battle: once a floor, a Pokémon survives a KO with 1 HP
    RELIC_COUNT,
};

enum OrchidDungeonCurse
{
    CURSE_POISON,
    CURSE_PARALYSIS,
    CURSE_STAT_DROP,  // -1 to a stat in the next battle
    CURSE_BURN,
    CURSE_HP_DOWN,    // lose 25% of max HP
    CURSE_SLEEP,
    CURSE_PP_DRAIN,   // one move loses all its PP
    CURSE_COUNT,
};

// Results of OrchidDungeon_BuyShopOffer (VAR_RESULT)
#define ORCHID_DUNGEON_BOUGHT     0
#define ORCHID_DUNGEON_NO_COINS   1
#define ORCHID_DUNGEON_BAG_FULL   2
#define ORCHID_DUNGEON_SOLD_OUT   3

bool32 OrchidDungeon_IsActive(void);
u32 OrchidDungeon_GetFloor(void);
bool32 OrchidDungeon_IsMinibossFloor(u32 floor);
bool32 OrchidDungeon_IsNurseFloor(u32 floor);
bool32 OrchidDungeon_IsShopFloor(u32 floor);
bool32 OrchidDungeon_HasRelic(u32 relic);
bool32 OrchidDungeon_UseBraveCharm(void);
u32 OrchidDungeon_GetCoins(void);
u32 OrchidDungeon_GetRelicChoices(u32 floor, u8 *choices);
u32 OrchidDungeon_GetCursePercent(u32 floor);
s32 OrchidDungeon_GetCurse(u32 floor, u32 localId); // -1 = not cursed
u32 OrchidDungeon_ApplyCurse(u32 curse, u32 floor, u32 localId);
u32 OrchidDungeon_GetCoinsPerTrainer(u32 floor);
u16 OrchidDungeon_GetShopItem(u32 floor, u32 slot);
u32 OrchidDungeon_GetShopPrice(u32 floor, u32 slot);
u16 OrchidDungeon_GetMinibossSet(u32 floor);
const u8 *OrchidDungeon_GetObjectScript(u16 graphicsId);

// Hooks
void OrchidDungeon_DecorateFloor(void);         // LoadBattlePyramidObjectEventTemplates
void OrchidDungeon_QueueBattleBoosts(void);     // every battle start in the Dungeon
u32 OrchidDungeon_AdjustLightRadius(u32 radius);
void OrchidDungeon_BufferFloorName(u8 *dst);    // map popup + start menu chip
u8 OrchidDungeon_GetBrainStatus(void);

// callnatives
void OrchidDungeon_StartRun(void);
void OrchidDungeon_EndRun(void);
void OrchidDungeon_IsActiveScript(void);
void OrchidDungeon_IsGuardedStairs(void);
void OrchidDungeon_SetupMiniboss(void);
void OrchidDungeon_CheckMiniboss(void);
void OrchidDungeon_BufferRelicChoice(void);
void OrchidDungeon_TakeRelic(void);
void OrchidDungeon_NextFloor(void);
void OrchidDungeon_AfterTrainerBattle(void);
void OrchidDungeon_TryCurse(void);
void OrchidDungeon_Nurse(void);
void OrchidDungeon_BufferCoins(void);
void OrchidDungeon_BufferShopOffer(void);
void OrchidDungeon_BuyShopOffer(void);

void OrchidDungeon_DebugSetupBrain(void);

#endif // GUARD_ORCHID_DUNGEON_H
