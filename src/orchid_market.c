// Battle Market: the curry cook-off. Runs in the Battle Palace's slot
// (ORCHID_FACILITY_MARKET == FRONTIER_FACILITY_PALACE). Your own Pokémon, all six, in double battles at
// the flat level.
// A set ("service"): the order ticket names a base, a main, a flavour and a heat band. Beat 6 of the 8
// stall-holders on BattleMarket_Floor for their ingredients (stars from the stall's toughness and a win
// with no faints, Fresh for a quick win), cook up to 5 of them, and serve the dish to the diner: a Food
// Critic, or the Head Chef (the Palace's Brain slot) on battles 21 and 49. The dish's grade decides how
// much your team heals and how the diner starts the battle.
//   run.progress = battles won this run (7 per set)
//   run.data: see the enum below. The order, the stalls' ingredients and toughness and the rush-hour
//   sell-outs all come from the run seed.
// HP and PP carry through a set's stall battles; the team is healed at the start of every set.
#include "global.h"
#include "battle.h"
#include "battle_frontier.h"
#include "battle_setup.h"
#include "event_data.h"
#include "frontier_util.h"
#include "orchid_facilities.h"
#include "orchid_battle.h"
#include "orchid_market.h"
#include "pokemon.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "constants/battle_frontier.h"
#include "constants/characters.h"
#include "constants/orchid_factory.h"
#include "constants/trainers.h"

enum
{
    MKT_STALL_WINS,    // stall battles won this set
    MKT_VISITED,       // stalls beaten this set (bit per stall)
    MKT_BASKET,        // 6 bytes: ingredient | (stars - 1) << 5 | fresh << 7
    MKT_SNACK = MKT_BASKET + ORCHID_MARKET_BASKET_SIZE, // (stat + 1) | stages << 4, for the next battle
    MKT_GRADE,         // the dish cooked this set
    MKT_ALIVE_BEFORE,  // Pokémon standing before the stall battle
    MKT_STALL,         // stall being battled + 1
    MKT_PENDING,       // an ingredient waiting for room in a full basket
    MKT_POT,           // basket slots in the pot (bit per slot)
};

#define MARKET_KEY_OFFER   0x4D4F // 'MO'
#define MARKET_KEY_TOUGH   0x4D54 // 'MT'
#define MARKET_KEY_ORDER   0x4D52 // 'MR'
#define MARKET_KEY_RUSH    0x4D48 // 'MH'
#define MARKET_KEY_TRAINER 0x4D43 // 'MC'
#define MARKET_KEY_MON     0x4D4D // 'MM'

#define BASKET_ID(b)     ((b) & 0x1F)
#define BASKET_STARS(b)  ((((b) >> 5) & 3) + 1)
#define BASKET_FRESH(b)  (((b) >> 7) & 1)
#define BASKET_BYTE(id, stars, fresh) ((id) | (((stars) - 1) << 5) | ((fresh) ? 0x80 : 0))

struct MarketIngredient
{
    const u8 *name;
    u8 category;
    u8 flavor[MKT_FLAVOR_COUNT]; // spicy (= heat), dry, sweet, bitter, sour
};

static const struct MarketIngredient sIngredients[ING_COUNT] =
{
    [ING_NONE]       = {COMPOUND_STRING("-"),          ING_CAT_EXTRA, {0, 0, 0, 0, 0}},
    [ING_RICE]       = {COMPOUND_STRING("Rice"),       ING_CAT_BASE,  {0, 0, 1, 0, 0}},
    [ING_ROTI]       = {COMPOUND_STRING("Roti"),       ING_CAT_BASE,  {0, 1, 0, 0, 0}},
    [ING_NOODLES]    = {COMPOUND_STRING("Noodles"),    ING_CAT_BASE,  {0, 0, 0, 0, 0}},
    [ING_FISH_HEAD]  = {COMPOUND_STRING("Fish Head"),  ING_CAT_MAIN,  {0, 0, 0, 1, 0}},
    [ING_PRAWNS]     = {COMPOUND_STRING("Prawns"),     ING_CAT_MAIN,  {0, 0, 1, 0, 0}},
    [ING_CRAB]       = {COMPOUND_STRING("Crab"),       ING_CAT_MAIN,  {0, 0, 1, 0, 0}},
    [ING_CHICKEN]    = {COMPOUND_STRING("Chicken"),    ING_CAT_MAIN,  {0, 0, 0, 0, 0}},
    [ING_MUTTON]     = {COMPOUND_STRING("Mutton"),     ING_CAT_MAIN,  {1, 0, 0, 0, 0}},
    [ING_BEEF]       = {COMPOUND_STRING("Beef"),       ING_CAT_MAIN,  {0, 1, 0, 0, 0}},
    [ING_TOFU]       = {COMPOUND_STRING("Tofu"),       ING_CAT_MAIN,  {0, 0, 0, 0, 0}},
    [ING_EGG]        = {COMPOUND_STRING("Egg"),        ING_CAT_MAIN,  {0, 0, 1, 0, 0}},
    [ING_CHERI]      = {COMPOUND_STRING("Cheri Berry"), ING_CAT_SPICE, {2, 0, 0, 0, 0}},
    [ING_TAMATO]     = {COMPOUND_STRING("Tamato Berry"), ING_CAT_SPICE, {3, 1, 0, 0, 0}},
    [ING_CHILLI]     = {COMPOUND_STRING("Chilli"),     ING_CAT_SPICE, {4, 0, 0, 0, 0}},
    [ING_CHESTO]     = {COMPOUND_STRING("Chesto Berry"), ING_CAT_SPICE, {0, 3, 0, 0, 0}},
    [ING_PECHA]      = {COMPOUND_STRING("Pecha Berry"), ING_CAT_SPICE, {0, 0, 3, 0, 0}},
    [ING_RAWST]      = {COMPOUND_STRING("Rawst Berry"), ING_CAT_SPICE, {0, 0, 0, 3, 0}},
    [ING_ASPEAR]     = {COMPOUND_STRING("Aspear Berry"), ING_CAT_SPICE, {0, 0, 0, 0, 3}},
    [ING_COCONUT]    = {COMPOUND_STRING("Coconut Milk"), ING_CAT_EXTRA, {0, 0, 2, 0, 0}},
    [ING_CURRY_LEAF] = {COMPOUND_STRING("Curry Leaf"), ING_CAT_EXTRA, {1, 0, 0, 2, 0}},
    [ING_LIME]       = {COMPOUND_STRING("Lime"),       ING_CAT_EXTRA, {0, 0, 0, 0, 2}},
    [ING_ONION]      = {COMPOUND_STRING("Onion"),      ING_CAT_EXTRA, {1, 0, 1, 0, 0}},
    [ING_OKRA]       = {COMPOUND_STRING("Okra"),       ING_CAT_EXTRA, {0, 1, 0, 1, 0}},
    [ING_GHEE]       = {COMPOUND_STRING("Ghee"),       ING_CAT_EXTRA, {0, 0, 1, 0, 0}},
};

struct MarketStall
{
    const u8 *name;
    u8 types[2];
    u8 sells[3];
};

static const struct MarketStall sStalls[ORCHID_MARKET_STALLS] =
{
    [STALL_FISHMONGER]  = {COMPOUND_STRING("fishmonger"),    {TYPE_WATER, TYPE_WATER},     {ING_FISH_HEAD, ING_PRAWNS, ING_CRAB}},
    [STALL_SPICES]      = {COMPOUND_STRING("spice merchant"), {TYPE_FIRE, TYPE_FIRE},      {ING_CHERI, ING_TAMATO, ING_CHILLI}},
    [STALL_GREENGROCER] = {COMPOUND_STRING("greengrocer"),   {TYPE_GRASS, TYPE_GRASS},     {ING_ONION, ING_OKRA, ING_CURRY_LEAF}},
    [STALL_DAIRY]       = {COMPOUND_STRING("dairy stall"),   {TYPE_NORMAL, TYPE_NORMAL},   {ING_COCONUT, ING_GHEE, ING_EGG}},
    [STALL_NOODLES]     = {COMPOUND_STRING("noodle stall"),  {TYPE_FIGHTING, TYPE_FIGHTING}, {ING_RICE, ING_ROTI, ING_NOODLES}},
    [STALL_FRUIT]       = {COMPOUND_STRING("fruit stall"),   {TYPE_BUG, TYPE_GRASS},       {ING_PECHA, ING_ASPEAR, ING_LIME}},
    [STALL_BUTCHER]     = {COMPOUND_STRING("butcher"),       {TYPE_DARK, TYPE_DARK},       {ING_CHICKEN, ING_MUTTON, ING_BEEF}},
    [STALL_TEA]         = {COMPOUND_STRING("tea stall"),     {TYPE_PSYCHIC, TYPE_PSYCHIC}, {ING_TOFU, ING_RAWST, ING_CHESTO}},
};

static const u8 *const sFlavorNames[MKT_FLAVOR_COUNT] =
{
    COMPOUND_STRING("spicy"), COMPOUND_STRING("dry"), COMPOUND_STRING("sweet"), COMPOUND_STRING("bitter"), COMPOUND_STRING("sour"),
};

// Snacks: the flavour picks the stat, as with natures
static const u8 sFlavorStats[MKT_FLAVOR_COUNT] = {STAT_ATK, STAT_SPATK, STAT_SPEED, STAT_SPDEF, STAT_DEF};

static const u8 *const sStatNames[] =
{
    [STAT_ATK] = COMPOUND_STRING("Attack"), [STAT_DEF] = COMPOUND_STRING("Defense"), [STAT_SPEED] = COMPOUND_STRING("Speed"),
    [STAT_SPATK] = COMPOUND_STRING("Sp. Atk"), [STAT_SPDEF] = COMPOUND_STRING("Sp. Def"),
};

static const u8 sHeatBands[3][2] = {{0, 2}, {3, 5}, {6, 9}};

static const u8 sCombos[][2] =
{
    {ING_COCONUT,    ING_PRAWNS},
    {ING_ASPEAR,     ING_FISH_HEAD},
    {ING_LIME,       ING_FISH_HEAD},
    {ING_CURRY_LEAF, ING_CHICKEN},
    {ING_CHILLI,     ING_CRAB},
    {ING_ONION,      ING_MUTTON},
    {ING_GHEE,       ING_ROTI},
};

#define SCORE_BASE     20
#define SCORE_MAIN     30
#define SCORE_FLAVOR   25
#define SCORE_HEAT     15
#define SCORE_STAR     3
#define SCORE_FRESH    3
#define SCORE_COMBO    10
static const u8 sGradeThresholds[] = {[GRADE_B] = 70, [GRADE_A] = 95, [GRADE_S] = 120};

static const u8 *const sGradeNames[] =
{
    [GRADE_NONE] = COMPOUND_STRING("-"), [GRADE_FAILED] = COMPOUND_STRING("failed"),
    [GRADE_C] = COMPOUND_STRING("C"), [GRADE_B] = COMPOUND_STRING("B"), [GRADE_A] = COMPOUND_STRING("A"), [GRADE_S] = COMPOUND_STRING("S"),
};

static u8 *Data(void)
{
    return gSaveBlock3Ptr->facilityRun.data;
}

static u32 Progress(void)
{
    return gSaveBlock3Ptr->facilityRun.progress;
}

bool32 OrchidMarket_IsActive(void)
{
    return OrchidFacility_IsRunActive(ORCHID_FACILITY_MARKET);
}

u32 OrchidMarket_GetSet(void)
{
    return Progress() / ORCHID_MARKET_BATTLES_PER_SET;
}

u32 OrchidMarket_GetStallOffer(u32 set, u32 stall)
{
    return sStalls[stall].sells[OrchidFacility_RandRange(MARKET_KEY_OFFER + set * 8 + stall, 3)];
}

bool32 OrchidMarket_IsStallTough(u32 set, u32 stall)
{
    return OrchidFacility_RandRange(MARKET_KEY_TOUGH + set * 8 + stall, 3) == 0;
}

u32 OrchidMarket_GetCategory(u32 ingredient)
{
    return sIngredients[ingredient].category;
}

u32 OrchidMarket_GetFlavorValue(u32 ingredient, u32 flavor)
{
    return sIngredients[ingredient].flavor[flavor];
}

static bool32 IsRushHourSellOut(u32 set, u32 stall)
{
    return OrchidFacility_PermutedIndex(0, ORCHID_MARKET_STALLS, MARKET_KEY_RUSH + set) == stall
        || OrchidFacility_PermutedIndex(1, ORCHID_MARKET_STALLS, MARKET_KEY_RUSH + set) == stall;
}

u32 OrchidMarket_GetStallStatus(u32 stall)
{
    if (Data()[MKT_VISITED] & (1 << stall))
        return STALL_VISITED;
    if (Data()[MKT_STALL_WINS] >= ORCHID_MARKET_STALL_BATTLES)
        return STALL_CLOSED;
    if (Data()[MKT_STALL_WINS] >= ORCHID_MARKET_RUSH_HOUR && IsRushHourSellOut(OrchidMarket_GetSet(), stall))
        return STALL_SOLD_OUT;
    return STALL_OPEN;
}

// The base is whatever the noodle stall has; the main is one the market has today
void OrchidMarket_GetOrder(u32 set, struct OrchidMarketOrder *order)
{
    static const u8 mainStalls[] = {STALL_FISHMONGER, STALL_BUTCHER, STALL_DAIRY, STALL_TEA};
    u8 mains[ARRAY_COUNT(mainStalls)];
    u32 i, n = 0, band;

    order->base = OrchidMarket_GetStallOffer(set, STALL_NOODLES);
    for (i = 0; i < ARRAY_COUNT(mainStalls); i++)
    {
        u32 offer = OrchidMarket_GetStallOffer(set, mainStalls[i]);
        if (OrchidMarket_GetCategory(offer) == ING_CAT_MAIN)
            mains[n++] = offer;
    }
    order->main = mains[OrchidFacility_RandRange(MARKET_KEY_ORDER + set * 4, n)];
    order->flavor = OrchidFacility_RandRange(MARKET_KEY_ORDER + set * 4 + 1, MKT_FLAVOR_COUNT);
    band = OrchidFacility_RandRange(MARKET_KEY_ORDER + set * 4 + 2, ARRAY_COUNT(sHeatBands));
    order->heatMin = sHeatBands[band][0];
    order->heatMax = sHeatBands[band][1];
}

u32 OrchidMarket_GetBasketItem(u32 slot)
{
    return BASKET_ID(Data()[MKT_BASKET + slot]);
}

u32 OrchidMarket_GetBasketStars(u32 slot)
{
    return BASKET_STARS(Data()[MKT_BASKET + slot]);
}

bool32 OrchidMarket_IsBasketFresh(u32 slot)
{
    return BASKET_FRESH(Data()[MKT_BASKET + slot]);
}

bool32 OrchidMarket_AddToBasket(u32 ingredient, u32 stars, bool32 fresh)
{
    u32 slot;

    for (slot = 0; slot < ORCHID_MARKET_BASKET_SIZE; slot++)
    {
        if (OrchidMarket_GetBasketItem(slot) == ING_NONE)
        {
            Data()[MKT_BASKET + slot] = BASKET_BYTE(ingredient, stars, fresh);
            return TRUE;
        }
    }
    Data()[MKT_PENDING] = BASKET_BYTE(ingredient, stars, fresh);
    return FALSE;
}

static void RemoveFromBasket(u32 slot)
{
    Data()[MKT_BASKET + slot] = 0;
}

// Grades the basket slots in potMask against this set's order
u32 OrchidMarket_ScorePot(u32 potMask, u32 *score)
{
    struct OrchidMarketOrder order;
    u32 totals[MKT_FLAVOR_COUNT] = {0};
    bool32 hasBase = FALSE, hasMain = FALSE, rightBase = FALSE, rightMain = FALSE;
    u32 points = 0, slot, i, f, best = 0, grade;
    u8 inPot[ING_COUNT] = {0};

    OrchidMarket_GetOrder(OrchidMarket_GetSet(), &order);
    for (slot = 0; slot < ORCHID_MARKET_BASKET_SIZE; slot++)
    {
        u32 ing = OrchidMarket_GetBasketItem(slot);
        if (!(potMask & (1 << slot)) || ing == ING_NONE)
            continue;
        inPot[ing] = TRUE;
        if (OrchidMarket_GetCategory(ing) == ING_CAT_BASE)
            hasBase = TRUE;
        if (OrchidMarket_GetCategory(ing) == ING_CAT_MAIN)
            hasMain = TRUE;
        rightBase |= (ing == order.base);
        rightMain |= (ing == order.main);
        for (f = 0; f < MKT_FLAVOR_COUNT; f++)
            totals[f] += sIngredients[ing].flavor[f];
        points += OrchidMarket_GetBasketStars(slot) * SCORE_STAR;
        if (OrchidMarket_IsBasketFresh(slot))
            points += SCORE_FRESH;
    }
    if (rightBase)
        points += SCORE_BASE;
    if (rightMain)
        points += SCORE_MAIN;
    for (f = 1; f < MKT_FLAVOR_COUNT; f++)
    {
        if (totals[f] > totals[best])
            best = f;
    }
    if (totals[best] > 0 && best == order.flavor)
        points += SCORE_FLAVOR;
    if (totals[MKT_FLAVOR_SPICY] >= order.heatMin && totals[MKT_FLAVOR_SPICY] <= order.heatMax)
        points += SCORE_HEAT;
    for (i = 0; i < ARRAY_COUNT(sCombos); i++)
    {
        if (inPot[sCombos[i][0]] && inPot[sCombos[i][1]])
            points += SCORE_COMBO;
    }
    if (score != NULL)
        *score = points;
    if (!hasBase || !hasMain)
        return GRADE_FAILED;
    for (grade = GRADE_S; grade > GRADE_C; grade--)
    {
        if (points >= sGradeThresholds[grade])
            return grade;
    }
    return GRADE_C;
}

static u32 RecipeIndex(u32 main, u32 flavor)
{
    return (main - ING_FISH_HEAD) * MKT_FLAVOR_COUNT + flavor;
}

bool32 OrchidMarket_HasRecipe(u32 main, u32 flavor)
{
    u32 i = RecipeIndex(main, flavor);
    return (gSaveBlock3Ptr->marketRecipeBook[i / 8] >> (i % 8)) & 1;
}

static bool32 IsServingBattle(void)
{
    return Data()[MKT_GRADE] != GRADE_NONE;
}

u16 OrchidMarket_GetOpponent(u32 battle)
{
    bool32 serving = (battle % ORCHID_MARKET_BATTLES_PER_SET) == 0;
    u32 set = (battle - 1) / ORCHID_MARKET_BATTLES_PER_SET;
    bool32 hard = serving;

    if (battle == ORCHID_MARKET_SILVER_BATTLE || battle == ORCHID_MARKET_GOLD_BATTLE)
        return TRAINER_FRONTIER_BRAIN;
    if (!serving && Data()[MKT_STALL] != 0)
        hard = OrchidMarket_IsStallTough(set, Data()[MKT_STALL] - 1);
    if (gSaveBlock3Ptr->facilityRun.lvlMode != FRONTIER_LVL_50)
        set++;
    return GetScaledFrontierTrainerIdFromRoll(min(set, 7), hard, OrchidFacility_Hash(MARKET_KEY_TRAINER + battle));
}

static void GetTierRange(bool32 serving, bool32 tough, u32 *first, u32 *last)
{
    static const u16 tierFirst[] = {ORCHID_FACTORY_TIER1_FIRST, ORCHID_FACTORY_TIER2_FIRST, ORCHID_FACTORY_TIER3_FIRST, ORCHID_FACTORY_TIER4_FIRST};
    static const u16 tierLast[] = {ORCHID_FACTORY_TIER1_LAST, ORCHID_FACTORY_TIER2_LAST, ORCHID_FACTORY_TIER3_LAST, ORCHID_FACTORY_TIER4_LAST};
    u32 low = min(OrchidMarket_GetSet(), 2);

    if (gSaveBlock3Ptr->facilityRun.lvlMode != FRONTIER_LVL_50)
        low++;
    if (serving)
        low = 2;
    low = min(low, 2);
    *first = tierFirst[low + (tough ? 1 : 0)];
    *last = tierLast[low + 1];
}

static bool32 MatchesStall(u16 species, u32 stall)
{
    u32 i, j;

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            if (GetSpeciesType(species, i) == sStalls[stall].types[j])
                return TRUE;
        }
    }
    return FALSE;
}

// FillFrontierTrainerParty hook: stall-holders bring Pokémon of their stall's type, the diner tier 3-4 sets
void OrchidMarket_FillOpponentParty(u32 monCount)
{
    bool32 serving = IsServingBattle();
    u32 stall = Data()[MKT_STALL];
    u32 battle = Progress() + 1;
    u32 first, last, size, start, pass, i, j, n = 0;
    u32 level = SetFacilityPtrsGetLevel();
    u32 otId = Random32();
    u16 chosen[MAX_FRONTIER_PARTY_SIZE];

    GetTierRange(serving, !serving && stall != 0 && OrchidMarket_IsStallTough(OrchidMarket_GetSet(), stall - 1), &first, &last);
    size = last - first + 1;
    start = OrchidFacility_RandRange(MARKET_KEY_MON + battle, size);
    // First pass: the stall's types only. Second pass: anything in the tier range.
    for (pass = (serving || stall == 0) ? 1 : 0; pass < 2 && n < monCount; pass++)
    {
        for (i = 0; i < size && n < monCount; i++)
        {
            const struct TrainerMon *mon = &gOrchidFactoryMons[first + (start + i * 7) % size];
            if (pass == 0 && !MatchesStall(mon->species, stall - 1))
                continue;
            for (j = 0; j < n; j++)
            {
                const struct TrainerMon *other = &gOrchidFactoryMons[chosen[j]];
                if (other->species == mon->species || (mon->heldItem != ITEM_NONE && other->heldItem == mon->heldItem))
                    break;
            }
            if (j != n)
                continue;
            chosen[n] = mon - gOrchidFactoryMons;
            CreateFacilityMon(mon, level, MAX_PER_STAT_IVS, otId, 0, &gParties[B_TRAINER_OPPONENT_A][n]);
            n++;
        }
    }
}

static u32 CountStanding(void)
{
    u32 i, n = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG) && GetMonData(mon, MON_DATA_HP) != 0)
            n++;
    }
    return n;
}

static EWRAM_DATA u8 sSnackFlavor = 0; // the snack eaten for the coming battle + 1, for taste (0 = none)

static void QueueSnack(void)
{
    u32 snack = Data()[MKT_SNACK];
    u32 battler, f;

    memset(gQueuedStatBoosts, 0, sizeof(gQueuedStatBoosts));
    sSnackFlavor = 0;
    if (snack == 0)
        return;
    for (f = 0; f < MKT_FLAVOR_COUNT; f++)
    {
        if (sFlavorStats[f] == (snack & 0xF) - 1)
            sSnackFlavor = f + 1;
    }
    for (battler = B_POSITION_PLAYER_LEFT; battler <= B_POSITION_PLAYER_RIGHT; battler += 2)
    {
        gQueuedStatBoosts[battler].stats |= 1 << ((snack & 0xF) - 1);
        gQueuedStatBoosts[battler].statChanges[(snack & 0xF) - 1] = snack >> 4;
    }
    Data()[MKT_SNACK] = 0;
}

static void QueueFoeBoost(u32 stat, s32 stages)
{
    u32 battler;

    for (battler = B_POSITION_OPPONENT_LEFT; battler <= B_POSITION_OPPONENT_RIGHT; battler += 2)
    {
        gQueuedStatBoosts[battler].stats |= 1 << stat;
        gQueuedStatBoosts[battler].statChanges[stat] = stages;
    }
}

static void BufferIngredient(u8 *dst, u32 basketByte)
{
    u32 i;

    dst = StringCopy(dst, sIngredients[BASKET_ID(basketByte)].name);
    *dst++ = CHAR_SPACE;
    for (i = 0; i < BASKET_STARS(basketByte); i++)
        dst = StringCopy(dst, COMPOUND_STRING("{STAR}"));
    if (BASKET_FRESH(basketByte))
        dst = StringCopy(dst, COMPOUND_STRING(" fresh"));
    *dst = EOS;
}

// ---- callnatives ----

void OrchidMarket_StartRun(void)
{
    OrchidFacility_StartRun(ORCHID_FACILITY_MARKET, gSaveBlock2Ptr->frontier.lvlMode);
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_PALACE);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_DOUBLES);
    gSaveBlock2Ptr->frontier.curChallengeBattleNum = 0;
    OrchidFacility_FlattenPlayerParty();
    OrchidMarket_StartSet();
}

void OrchidMarket_StartSet(void)
{
    u8 *d = Data();

    memset(d, 0, MKT_POT + 1);
    HealPlayerParty();
}

// STR_VAR_1 = "Rice with Prawns", STR_VAR_2 = flavour, STR_VAR_3 = heat band. VAR_RESULT = TRUE on a Head Chef set.
void OrchidMarket_BufferOrder(void)
{
    struct OrchidMarketOrder order;
    u32 battle = (OrchidMarket_GetSet() + 1) * ORCHID_MARKET_BATTLES_PER_SET;
    u8 *end;

    OrchidMarket_GetOrder(OrchidMarket_GetSet(), &order);
    end = StringCopy(gStringVar1, sIngredients[order.base].name);
    end = StringCopy(end, COMPOUND_STRING(" with "));
    StringCopy(end, sIngredients[order.main].name);
    StringCopy(gStringVar2, sFlavorNames[order.flavor]);
    end = ConvertIntToDecimalStringN(gStringVar3, order.heatMin, STR_CONV_MODE_LEFT_ALIGN, 1);
    end = StringCopy(end, COMPOUND_STRING("-"));
    ConvertIntToDecimalStringN(end, order.heatMax, STR_CONV_MODE_LEFT_ALIGN, 1);
    gSpecialVar_Result = (battle == ORCHID_MARKET_SILVER_BATTLE || battle == ORCHID_MARKET_GOLD_BATTLE);
}

// VAR_0x8004 = stall. VAR_RESULT = STALL_*; STR_VAR_1 = what it sells, STR_VAR_2 = "a tough" / "an easy",
// STR_VAR_3 = the stall's name.
void OrchidMarket_BufferStall(void)
{
    u32 stall = gSpecialVar_0x8004;
    u32 set = OrchidMarket_GetSet();

    gSpecialVar_Result = OrchidMarket_GetStallStatus(stall);
    StringCopy(gStringVar1, sIngredients[OrchidMarket_GetStallOffer(set, stall)].name);
    StringCopy(gStringVar2, OrchidMarket_IsStallTough(set, stall) ? COMPOUND_STRING("a tough") : COMPOUND_STRING("an easy"));
    StringCopy(gStringVar3, sStalls[stall].name);
}

// ---- battle-side helpers (src/orchid_battle.c) ----

// The stall being battled, or ORCHID_MARKET_STALLS at the serving
u32 OrchidMarket_GetCallStall(void)
{
    if (IsServingBattle() || Data()[MKT_STALL] == 0)
        return ORCHID_MARKET_STALLS;
    return Data()[MKT_STALL] - 1;
}

u32 OrchidMarket_GetFlavorStat(u32 flavor)
{
    return sFlavorStats[flavor < MKT_FLAVOR_COUNT ? flavor : 0];
}

u32 OrchidMarket_TakeSnackFlavor(void)
{
    u32 flavor = sSnackFlavor ? sSnackFlavor - 1 : MKT_FLAVOR_COUNT;
    sSnackFlavor = 0;
    return flavor;
}

// The served dish tastes of the order's flavour; MKT_FLAVOR_COUNT if it isn't the serving
u32 OrchidMarket_GetDishFlavor(void)
{
    struct OrchidMarketOrder order;

    if (!IsServingBattle())
        return MKT_FLAVOR_COUNT;
    OrchidMarket_GetOrder(OrchidMarket_GetSet(), &order);
    return order.flavor;
}

// VAR_0x8004 = stall. STR_VAR_2 = the first customer's call.
void OrchidMarket_PrepareStallBattle(void)
{
    Data()[MKT_STALL] = gSpecialVar_0x8004 + 1;
    Data()[MKT_ALIVE_BEFORE] = CountStanding();
    TRAINER_BATTLE_PARAM.opponentA = OrchidMarket_GetOpponent(Progress() + 1);
    SetBattleFacilityTrainerGfxId(TRAINER_BATTLE_PARAM.opponentA, 0);
    QueueSnack();
    StringCopy(gStringVar2, OrchidBattle_GetCallName(OrchidBattle_GetCall(Progress() + 1, gSpecialVar_0x8004, 0)));
}

// After a won battle. Stall battles: the ingredient goes in the basket (STR_VAR_1 = it).
void OrchidMarket_WinBattle(void)
{
    u32 lvlMode = gSaveBlock3Ptr->facilityRun.lvlMode;
    u32 battle;

    gSaveBlock3Ptr->facilityRun.progress++;
    battle = Progress();
    if (gSaveBlock2Ptr->frontier.palaceRecordWinStreaks[FRONTIER_MODE_DOUBLES][lvlMode] < battle)
        gSaveBlock2Ptr->frontier.palaceRecordWinStreaks[FRONTIER_MODE_DOUBLES][lvlMode] = battle;
    if (IsServingBattle())
    {
        gSpecialVar_Result = (battle == ORCHID_MARKET_SILVER_BATTLE || battle == ORCHID_MARKET_GOLD_BATTLE)
                           ? ORCHID_MARKET_GIVE_SYMBOL : ORCHID_MARKET_SET_OVER;
    }
    else
    {
        u32 stall = Data()[MKT_STALL] - 1;
        u32 set = (battle - 1) / ORCHID_MARKET_BATTLES_PER_SET;
        u32 stars = (OrchidMarket_IsStallTough(set, stall) ? 2 : 1) + (CountStanding() >= Data()[MKT_ALIVE_BEFORE] ? 1 : 0);
        bool32 fresh = gBattleResults.battleTurnCounter < ORCHID_MARKET_FRESH_TURNS
                    || gOrchidBattleResult.callsFilled >= ORCHID_CALLS_FOR_FRESH;

        if (gOrchidBattleResult.callsFilled >= ORCHID_CALLS_FOR_STAR)
            stars = min(stars + 1, 3); // the customers loved it
        u32 ingredient = OrchidMarket_GetStallOffer(set, stall);

        Data()[MKT_VISITED] |= 1 << stall;
        Data()[MKT_STALL_WINS]++;
        Data()[MKT_STALL] = 0;
        BufferIngredient(gStringVar1, BASKET_BYTE(ingredient, stars, fresh));
        if (!OrchidMarket_AddToBasket(ingredient, stars, fresh))
            gSpecialVar_Result = ORCHID_MARKET_BASKET_FULL;
        else if (Data()[MKT_STALL_WINS] >= ORCHID_MARKET_STALL_BATTLES)
            gSpecialVar_Result = ORCHID_MARKET_GO_COOK;
        else
            gSpecialVar_Result = ORCHID_MARKET_NEXT_STALL;
    }
}

void OrchidMarket_BufferPending(void)
{
    BufferIngredient(gStringVar1, Data()[MKT_PENDING]);
}

// VAR_RESULT = basket slot to drop for the pending ingredient (anything else keeps the basket).
// Then VAR_RESULT = TRUE if it's time to cook.
void OrchidMarket_SwapPending(void)
{
    if (gSpecialVar_Result < ORCHID_MARKET_BASKET_SIZE)
        Data()[MKT_BASKET + gSpecialVar_Result] = Data()[MKT_PENDING];
    Data()[MKT_PENDING] = 0;
    gSpecialVar_Result = Data()[MKT_STALL_WINS] >= ORCHID_MARKET_STALL_BATTLES;
}

// VAR_0x8004 = slot. VAR_RESULT = its ingredient (0 = empty), STR_VAR_1 = its label ("+ " if in the pot)
void OrchidMarket_BufferBasketSlot(void)
{
    u32 slot = gSpecialVar_0x8004;
    u8 *dst = gStringVar1;

    gSpecialVar_Result = OrchidMarket_GetBasketItem(slot);
    if (Data()[MKT_POT] & (1 << slot))
        dst = StringCopy(dst, COMPOUND_STRING("+ "));
    BufferIngredient(dst, Data()[MKT_BASKET + slot]);
}

// VAR_RESULT = slot to eat. STR_VAR_1 = what, STR_VAR_2 = the stat it raises next battle.
void OrchidMarket_Snack(void)
{
    u32 slot = gSpecialVar_Result;
    u32 ing, f, best = 0, stat, stages;

    if (slot >= ORCHID_MARKET_BASKET_SIZE || (ing = OrchidMarket_GetBasketItem(slot)) == ING_NONE)
        return;
    for (f = 1; f < MKT_FLAVOR_COUNT; f++)
    {
        if (sIngredients[ing].flavor[f] > sIngredients[ing].flavor[best])
            best = f;
    }
    stat = sIngredients[ing].flavor[best] ? sFlavorStats[best] : STAT_DEF;
    stages = OrchidMarket_GetBasketStars(slot) >= 3 ? 2 : 1;
    Data()[MKT_SNACK] = (stat + 1) | (stages << 4);
    StringCopy(gStringVar1, sIngredients[ing].name);
    StringCopy(gStringVar2, sStatNames[stat]);
    RemoveFromBasket(slot);
}

// VAR_RESULT = slot. Adds it to the pot or takes it out. VAR_RESULT = FALSE if the pot is full;
// VAR_0x8006 = the slot's place in the menu, so the menu reopens on it.
void OrchidMarket_PotToggle(void)
{
    u32 slot = gSpecialVar_Result, pot = Data()[MKT_POT], n = 0, i;

    gSpecialVar_Result = TRUE;
    if (slot >= ORCHID_MARKET_BASKET_SIZE)
        return;
    gSpecialVar_0x8006 = 0;
    for (i = 0; i < slot; i++)
        gSpecialVar_0x8006 += (OrchidMarket_GetBasketItem(i) != ING_NONE);
    for (i = 0; i < ORCHID_MARKET_BASKET_SIZE; i++)
        n += (pot >> i) & 1;
    if (!(pot & (1 << slot)) && n >= ORCHID_MARKET_POT_SIZE)
    {
        gSpecialVar_Result = FALSE;
        return;
    }
    Data()[MKT_POT] = pot ^ (1 << slot);
}

// Cooks the pot. VAR_RESULT = grade, STR_VAR_1 = grade name, STR_VAR_2 = score.
void OrchidMarket_Cook(void)
{
    struct OrchidMarketOrder order;
    u32 score, slot;
    u32 grade = OrchidMarket_ScorePot(Data()[MKT_POT], &score);

    OrchidMarket_GetOrder(OrchidMarket_GetSet(), &order);
    if (grade >= GRADE_A)
    {
        u32 i = RecipeIndex(order.main, order.flavor);
        gSaveBlock3Ptr->marketRecipeBook[i / 8] |= 1 << (i % 8);
    }
    for (slot = 0; slot < ORCHID_MARKET_BASKET_SIZE; slot++)
    {
        if (Data()[MKT_POT] & (1 << slot))
            RemoveFromBasket(slot);
    }
    Data()[MKT_POT] = 0;
    Data()[MKT_GRADE] = grade;
    gSpecialVar_Result = grade;
    StringCopy(gStringVar1, sGradeNames[grade]);
    ConvertIntToDecimalStringN(gStringVar2, score, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// Serves the dish: heals by grade and sets the diner's mood. VAR_RESULT = TRUE if the diner is the Head Chef.
void OrchidMarket_PrepareServing(void)
{
    u32 grade = Data()[MKT_GRADE];
    u32 stat, i;

    TRAINER_BATTLE_PARAM.opponentA = OrchidMarket_GetOpponent(Progress() + 1);
    SetBattleFacilityTrainerGfxId(TRAINER_BATTLE_PARAM.opponentA, 0);
    QueueSnack();
    StringCopy(gStringVar2, OrchidBattle_GetCallName(OrchidBattle_GetCall(Progress() + 1, ORCHID_MARKET_STALLS, 0)));
    switch (grade)
    {
    case GRADE_S:
        HealPlayerParty();
        gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].stats |= 1 << STAT_SPEED; // too full to move fast
        gQueuedStatBoosts[B_POSITION_OPPONENT_LEFT].statChanges[STAT_SPEED] = -1;
        break;
    case GRADE_A:
        HealPlayerParty();
        break;
    case GRADE_B:
        for (i = 0; i < PARTY_SIZE; i++)
        {
            struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
            u32 hp = GetMonData(mon, MON_DATA_HP);
            if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || hp == 0)
                continue;
            hp = min(hp + GetMonData(mon, MON_DATA_MAX_HP) / 2, GetMonData(mon, MON_DATA_MAX_HP));
            SetMonData(mon, MON_DATA_HP, &hp);
        }
        break;
    case GRADE_C:
        QueueFoeBoost(STAT_SPEED, 1); // hangry
        break;
    default: // failed order
        for (stat = STAT_ATK; stat <= STAT_SPDEF; stat++)
            QueueFoeBoost(stat, 1);
        break;
    }
    gSpecialVar_Result = (TRAINER_BATTLE_PARAM.opponentA == TRAINER_FRONTIER_BRAIN);
}

// STR_VAR_1 = sets cleared, STR_VAR_2 = stall battles left this set. VAR_RESULT = stall battles left.
void OrchidMarket_GetProgress(void)
{
    u32 left = ORCHID_MARKET_STALL_BATTLES - min(Data()[MKT_STALL_WINS], ORCHID_MARKET_STALL_BATTLES);

    ConvertIntToDecimalStringN(gStringVar1, OrchidMarket_GetSet(), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, left, STR_CONV_MODE_LEFT_ALIGN, 1);
    gSpecialVar_Result = left;
}

void OrchidMarket_EndRun(void)
{
    if (OrchidMarket_IsActive())
        OrchidFacility_EndRun();
}

// Debug menu: the Head Chef's silver (battle 21) or gold (battle 49) serving, after an A-grade dish.
void OrchidMarket_DebugSetupBrain(bool32 gold)
{
    OrchidFacility_StartRun(ORCHID_FACILITY_MARKET, FRONTIER_LVL_50);
    gSaveBlock3Ptr->facilityRun.progress = (gold ? ORCHID_MARKET_GOLD_BATTLE : ORCHID_MARKET_SILVER_BATTLE) - 1;
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_PALACE);
    VarSet(VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES);
    SetFacilityPtrsGetLevel();
    Data()[MKT_GRADE] = GRADE_A;
    OrchidMarket_PrepareServing();
}
