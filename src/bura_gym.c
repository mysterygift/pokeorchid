// Bura City Gym (Maria): her six Poké Fans pay a Purrchi-coin each, the gachapon gives one borrowed cat per coin, and the six
// cats are your party against Maria.
//
// Only the draws are stored, as pool numbers (4 bits each, the count on top). Coins in hand = Poké Fans beaten - draws made, so
// they can't be lost or doubled. Your own party leaves gParties only inside one script (SwapIn ... SwapOut): a normal save
// writes gParties over the saved party, so the cats must never be there while the player can open the menu.
#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "bura_gym.h"
#include "event_data.h"
#include "item.h"
#include "load_save.h"
#include "main.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "string_util.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/opponents.h"

#define RENTAL_LEVEL 25

struct RentalCat
{
    u16 species;
    u16 item;
    u16 ability;
    u8 nature;
    u8 gender;
    u8 evs[NUM_STATS]; // HP, Attack, Defense, Speed, Sp. Atk, Sp. Def
    u16 moves[MAX_MON_MOVES];
};

#include "data/bura_gym_pool.h" // sRentalCats: written by dev_scripts/bura_gym/pool.py

STATIC_ASSERT(ARRAY_COUNT(sRentalCats) == 16, BuraGymPoolFitsFourBits);

static const u16 sCoinTrainers[PARTY_SIZE] =
{
    TRAINER_SIEW_LING,
    TRAINER_ROHANI,
    TRAINER_DEVI,
    TRAINER_GEOK_LAN,
    TRAINER_FARAH,
    TRAINER_MEENA,
};

static EWRAM_DATA bool8 sChoosingOrder = FALSE;

// ---------------------------------------------------------------- the draws: VAR_BURA_GYM_DRAWS_1 holds cats 0-3, _2 holds 4-5 and the count

static u32 GetDraws(u8 *cats)
{
    u32 packed = VarGet(VAR_BURA_GYM_DRAWS_1) | (VarGet(VAR_BURA_GYM_DRAWS_2) << 16);

    for (u32 i = 0; i < PARTY_SIZE; i++)
        cats[i] = (packed >> (i * 4)) & 0xF;
    return min(packed >> 24, PARTY_SIZE);
}

static void SetDraws(const u8 *cats, u32 count)
{
    u32 packed = count << 24;

    for (u32 i = 0; i < count; i++)
        packed |= cats[i] << (i * 4);
    VarSet(VAR_BURA_GYM_DRAWS_1, packed & 0xFFFF);
    VarSet(VAR_BURA_GYM_DRAWS_2, packed >> 16);
}

// VAR_0x8004: coins in hand, VAR_0x8005: cats drawn. STR_VAR_1: the coins as text.
void BuraGym_Count(void)
{
    u8 cats[PARTY_SIZE];
    u32 beaten = 0;
    u32 drawn = GetDraws(cats);

    for (u32 i = 0; i < ARRAY_COUNT(sCoinTrainers); i++)
    {
        if (HasTrainerBeenFought(sCoinTrainers[i]))
            beaten++;
    }
    gSpecialVar_0x8004 = beaten > drawn ? beaten - drawn : 0;
    gSpecialVar_0x8005 = drawn;
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_0x8004, STR_CONV_MODE_LEFT_ALIGN, 1);
}

// One coin, one cat, never the same one twice. VAR_0x8006: its species; STR_VAR_1 and 2: its name and what it holds.
void BuraGym_Draw(void)
{
    u8 cats[PARTY_SIZE], left[ARRAY_COUNT(sRentalCats)];
    u32 drawn = GetDraws(cats);
    u32 n = 0;

    if (drawn >= PARTY_SIZE)
        return;
    for (u32 i = 0; i < ARRAY_COUNT(sRentalCats); i++)
    {
        u32 j;

        for (j = 0; j < drawn && cats[j] != i; j++)
            ;
        if (j == drawn)
            left[n++] = i;
    }
    cats[drawn] = left[Random() % n];
    SetDraws(cats, drawn + 1);
    gSpecialVar_0x8006 = sRentalCats[cats[drawn]].species;
    StringCopy(gStringVar1, GetSpeciesName(gSpecialVar_0x8006));
    CopyItemName(sRentalCats[cats[drawn]].item, gStringVar2);
}

// All six back in the machine: the coins are yours again.
void BuraGym_ReturnCats(void)
{
    VarSet(VAR_BURA_GYM_DRAWS_1, 0);
    VarSet(VAR_BURA_GYM_DRAWS_2, 0);
}

// ---------------------------------------------------------------- the party swap

static void CreateRentalCat(struct Pokemon *mon, const struct RentalCat *cat)
{
    struct PokemonTemplate template = {0};

    template.species = cat->species;
    template.level = RENTAL_LEVEL;
    template.heldItem = cat->item;
    template.nature = cat->nature;
    template.gender = cat->gender;
    template.origin = GIFTMON_ORIGIN;
    template.isShiny = FALSE;
    template.doNotUseDefaultShinyness = TRUE;
    template.doNotUseDefaultAbility = TRUE;
    for (u32 i = 0; i < NUM_ABILITY_SLOTS; i++)
    {
        if (GetSpeciesAbility(cat->species, i) == cat->ability)
        {
            template.abilityNum = i;
            break;
        }
    }
    for (u32 i = 0; i < NUM_STATS; i++)
    {
        template.evs[i] = cat->evs[i];
        template.ivs[i] = MAX_PER_STAT_IVS;
    }
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        template.moves[i] = cat->moves[i];
    CreateMonFromTemplate(mon, &template);
}

// Your party goes to the save's copy, the six cats take its place.
void BuraGym_SwapIn(void)
{
    u8 cats[PARTY_SIZE];
    u32 drawn = GetDraws(cats);

    SavePlayerParty();
    ZeroPlayerPartyMons();
    for (u32 i = 0; i < drawn; i++)
        CreateRentalCat(&gParties[B_TRAINER_PLAYER][i], &sRentalCats[cats[i]]);
    CalculatePlayerPartyCount();
}

void BuraGym_SwapOut(void)
{
    LoadPlayerParty();
}

// The party menu with SUMMARY and SWITCH only (party_menu.c asks BuraGym_IsChoosingOrder).
static void CB2_ReturnFromChoosingOrder(void)
{
    u8 order[PARTY_SIZE];
    u8 cats[PARTY_SIZE];
    u32 drawn = GetDraws(cats);

    sChoosingOrder = FALSE;
    for (u32 i = 0; i < drawn; i++)
    {
        u32 species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES);

        for (u32 j = 0; j < ARRAY_COUNT(sRentalCats); j++)
        {
            if (sRentalCats[j].species == species)
                order[i] = j;
        }
    }
    SetDraws(order, drawn);
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

void BuraGym_ChooseOrder(void)
{
    sChoosingOrder = TRUE;
    OpenPartyMenuFromScript(CB2_ReturnFromChoosingOrder);
}

bool32 BuraGym_IsChoosingOrder(void)
{
    return sChoosingOrder;
}

// Borrowed cats obey whatever badges you have, and earn no Exp. Points: they go back afterwards.
bool32 BuraGym_IsRentalBattle(void)
{
    return (gBattleTypeFlags & BATTLE_TYPE_TRAINER) && TRAINER_BATTLE_PARAM.opponentA == TRAINER_LEADER_MARIA;
}
