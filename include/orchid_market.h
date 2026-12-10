#ifndef GUARD_ORCHID_MARKET_H
#define GUARD_ORCHID_MARKET_H

#define ORCHID_MARKET_STALLS            8
#define ORCHID_MARKET_STALL_BATTLES     6  // challenge 6 of the 8 stalls, then cook and serve
#define ORCHID_MARKET_BATTLES_PER_SET   7  // 6 stalls + the serving battle
#define ORCHID_MARKET_SILVER_BATTLE     21 // the Head Chef is the diner on set 3...
#define ORCHID_MARKET_GOLD_BATTLE       49 // ...and set 7
#define ORCHID_MARKET_BASKET_SIZE       6
#define ORCHID_MARKET_POT_SIZE          5  // ingredients in one curry
#define ORCHID_MARKET_RUSH_HOUR         3  // after the 3rd stall battle, two stalls sell out
#define ORCHID_MARKET_FRESH_TURNS       5  // win within this many turns for a Fresh ingredient

enum OrchidMarketStall
{
    STALL_FISHMONGER,
    STALL_SPICES,
    STALL_GREENGROCER,
    STALL_DAIRY,
    STALL_NOODLES,
    STALL_FRUIT,
    STALL_BUTCHER,
    STALL_TEA,
};

enum OrchidMarketCategory
{
    ING_CAT_BASE,
    ING_CAT_MAIN,
    ING_CAT_SPICE,
    ING_CAT_EXTRA,
};

enum OrchidMarketFlavor
{
    MKT_FLAVOR_SPICY,
    MKT_FLAVOR_DRY,
    MKT_FLAVOR_SWEET,
    MKT_FLAVOR_BITTER,
    MKT_FLAVOR_SOUR,
    MKT_FLAVOR_COUNT,
};

enum OrchidMarketIngredient
{
    ING_NONE,
    ING_RICE,
    ING_ROTI,
    ING_NOODLES,
    ING_FISH_HEAD,
    ING_PRAWNS,
    ING_CRAB,
    ING_CHICKEN,
    ING_MUTTON,
    ING_BEEF,
    ING_TOFU,
    ING_EGG,
    ING_CHERI,
    ING_TAMATO,
    ING_CHILLI,
    ING_CHESTO,
    ING_PECHA,
    ING_RAWST,
    ING_ASPEAR,
    ING_COCONUT,
    ING_CURRY_LEAF,
    ING_LIME,
    ING_ONION,
    ING_OKRA,
    ING_GHEE,
    ING_COUNT,
};

enum OrchidMarketGrade
{
    GRADE_NONE,
    GRADE_FAILED, // no base or no main from the order
    GRADE_C,
    GRADE_B,
    GRADE_A,
    GRADE_S,
};

// OrchidMarket_GetStallStatus
#define STALL_OPEN       0
#define STALL_VISITED    1
#define STALL_SOLD_OUT   2
#define STALL_CLOSED     3 // this set's 6 stall battles are done

// OrchidMarket_WinBattle (VAR_RESULT)
#define ORCHID_MARKET_NEXT_STALL    0
#define ORCHID_MARKET_BASKET_FULL   1
#define ORCHID_MARKET_GO_COOK       2
#define ORCHID_MARKET_SET_OVER      3
#define ORCHID_MARKET_GIVE_SYMBOL   4

struct OrchidMarketOrder
{
    u8 base;
    u8 main;
    u8 flavor;
    u8 heatMin;
    u8 heatMax;
};

bool32 OrchidMarket_IsActive(void);
u32 OrchidMarket_GetSet(void);
u32 OrchidMarket_GetStallOffer(u32 set, u32 stall);
bool32 OrchidMarket_IsStallTough(u32 set, u32 stall);
u32 OrchidMarket_GetStallStatus(u32 stall);
void OrchidMarket_GetOrder(u32 set, struct OrchidMarketOrder *order);
u32 OrchidMarket_GetCallStall(void);
u32 OrchidMarket_GetFlavorStat(u32 flavor);
u32 OrchidMarket_TakeSnackFlavor(void);
u32 OrchidMarket_GetDishFlavor(void);
u32 OrchidMarket_GetCategory(u32 ingredient);
u32 OrchidMarket_GetFlavorValue(u32 ingredient, u32 flavor);
u32 OrchidMarket_GetBasketItem(u32 slot);   // ingredient id, 0 = empty
u32 OrchidMarket_GetBasketStars(u32 slot);
bool32 OrchidMarket_IsBasketFresh(u32 slot);
bool32 OrchidMarket_AddToBasket(u32 ingredient, u32 stars, bool32 fresh);
u32 OrchidMarket_ScorePot(u32 potMask, u32 *score);  // returns the grade
u16 OrchidMarket_GetOpponent(u32 battle);
void OrchidMarket_FillOpponentParty(u32 monCount);
bool32 OrchidMarket_HasRecipe(u32 main, u32 flavor);

// callnatives
void OrchidMarket_StartRun(void);
void OrchidMarket_StartSet(void);
void OrchidMarket_BufferOrder(void);
void OrchidMarket_BufferStall(void);
void OrchidMarket_PrepareStallBattle(void);
void OrchidMarket_WinBattle(void);
void OrchidMarket_BufferPending(void);
void OrchidMarket_SwapPending(void);
void OrchidMarket_BufferBasketSlot(void);
void OrchidMarket_Snack(void);
void OrchidMarket_PotToggle(void);
void OrchidMarket_Cook(void);
void OrchidMarket_PrepareServing(void);
void OrchidMarket_GetProgress(void);
void OrchidMarket_EndRun(void);

void OrchidMarket_DebugSetupBrain(bool32 gold);

#endif // GUARD_ORCHID_MARKET_H
