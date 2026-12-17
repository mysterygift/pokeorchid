// The Ribbon Syndicate at Battle Resort (docs/orchid/battle_resort.md). Nothing else in the game shows a Pokémon's ribbons,
// so its registrar reads them out, and the villa's ribbon case counts them.
#include "global.h"
#include "event_data.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "ribbon_syndicate.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/game_stat.h"

// What MON_DATA_RIBBONS puts where: the five contests' ranks are three bits each, and the rest are one
#define CONTEST_SHIFT(i) (1 + (i) * 3)
#define CONTEST_MASK     7

static const u8 *const sContestNames[] =
{
    COMPOUND_STRING("Cool"), COMPOUND_STRING("Beauty"), COMPOUND_STRING("Cute"), COMPOUND_STRING("Smart"), COMPOUND_STRING("Tough"),
};

static const u8 *const sRankNames[] =
{
    COMPOUND_STRING("Normal"), COMPOUND_STRING("Super"), COMPOUND_STRING("Hyper"), COMPOUND_STRING("Master"),
};

static const struct { u8 bit; const u8 *name; } sOtherNames[] =
{
    { 0, COMPOUND_STRING("Champion Ribbon")},
    {16, COMPOUND_STRING("Winning Ribbon")},
    {17, COMPOUND_STRING("Victory Ribbon")},
    {18, COMPOUND_STRING("Artist Ribbon")},
    {19, COMPOUND_STRING("Effort Ribbon")},
    {20, COMPOUND_STRING("Gorgeous Ribbon")},
    {21, COMPOUND_STRING("Royal Ribbon")},
    {22, COMPOUND_STRING("Gorgeous Royal Ribbon")},
    {23, COMPOUND_STRING("Footprint Ribbon")},
    {24, COMPOUND_STRING("National Ribbon")},
    {25, COMPOUND_STRING("Earth Ribbon")},
    {26, COMPOUND_STRING("Syndicate Ribbon")},
};

static const struct { u8 data; const u8 *name; } sSyndicateRibbons[SYNDICATE_RIBBON_COUNT] =
{
    [SYNDICATE_RIBBON_GORGEOUS]       = {MON_DATA_MARINE_RIBBON,  COMPOUND_STRING("Gorgeous Ribbon")},
    [SYNDICATE_RIBBON_ROYAL]          = {MON_DATA_LAND_RIBBON,    COMPOUND_STRING("Royal Ribbon")},
    [SYNDICATE_RIBBON_GORGEOUS_ROYAL] = {MON_DATA_SKY_RIBBON,     COMPOUND_STRING("Gorgeous Royal Ribbon")},
    [SYNDICATE_RIBBON_FOOTPRINT]      = {MON_DATA_COUNTRY_RIBBON, COMPOUND_STRING("Footprint Ribbon")},
    [SYNDICATE_RIBBON_SYNDICATE]      = {MON_DATA_WORLD_RIBBON,   COMPOUND_STRING("Syndicate Ribbon")},
};

// A contest's four ranks are four ribbons
u32 Ribbons_CountKinds(u32 held)
{
    u32 i, count = 0;

    for (i = 0; i < ARRAY_COUNT(sContestNames); i++)
        count += (held >> CONTEST_SHIFT(i)) & CONTEST_MASK;
    for (i = 0; i < ARRAY_COUNT(sOtherNames); i++)
        count += (held >> sOtherNames[i].bit) & 1;
    return count;
}

void Ribbons_AddTo(u32 *held, u32 more)
{
    u32 i, shift, rank;

    for (i = 0; i < ARRAY_COUNT(sContestNames); i++)
    {
        shift = CONTEST_SHIFT(i);
        rank = (more >> shift) & CONTEST_MASK;
        if (rank > ((*held >> shift) & CONTEST_MASK))
            *held = (*held & ~(CONTEST_MASK << shift)) | (rank << shift);
    }
    for (i = 0; i < ARRAY_COUNT(sOtherNames); i++)
        *held |= more & (1u << sOtherNames[i].bit);
}

static u8 *NextLine(u8 *dest, u32 *line)
{
    if (*line != 0)
        *dest++ = (*line & 1) ? CHAR_NEWLINE : CHAR_PROMPT_CLEAR;
    (*line)++;
    return dest;
}

// Two to a box. A contest only says its best rank
u8 *Ribbons_WriteList(u8 *dest, u32 held)
{
    u32 i, rank, line = 0;

    for (i = 0; i < ARRAY_COUNT(sOtherNames); i++)
    {
        if ((held >> sOtherNames[i].bit) & 1)
            dest = StringCopy(NextLine(dest, &line), sOtherNames[i].name);
    }
    for (i = 0; i < ARRAY_COUNT(sContestNames); i++)
    {
        rank = min((held >> CONTEST_SHIFT(i)) & CONTEST_MASK, ARRAY_COUNT(sRankNames));
        if (rank == 0)
            continue;
        dest = StringCopy(NextLine(dest, &line), sContestNames[i]);
        dest = StringCopy(dest, COMPOUND_STRING(" Ribbon, "));
        dest = StringCopy(dest, sRankNames[rank - 1]);
        dest = StringCopy(dest, COMPOUND_STRING(" Rank"));
    }
    *dest = EOS;
    return dest;
}

static struct Pokemon *ChosenMon(void)
{
    return &gParties[B_TRAINER_PLAYER][min(gSpecialVar_0x8004, PARTY_SIZE - 1)];
}

// VAR_0x8004 = place in the party. VAR_RESULT = FALSE for an Egg, VAR_0x8006 = how many ribbons, STR_VAR_1 = its name,
// VAR_0x8007 = its friendship
void Syndicate_LookAtMon(void)
{
    struct Pokemon *mon = ChosenMon();

    gSpecialVar_Result = (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && !GetMonData(mon, MON_DATA_IS_EGG));
    gSpecialVar_0x8006 = gSpecialVar_Result ? GetMonData(mon, MON_DATA_RIBBON_COUNT) : 0;
    gSpecialVar_0x8007 = GetMonData(mon, MON_DATA_FRIENDSHIP);
    GetMonNickname(mon, gStringVar1);
    ConvertIntToDecimalStringN(gStringVar3, gSpecialVar_0x8006, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// VAR_0x8005 = enum SyndicateRibbon. STR_VAR_2 = its name
void Syndicate_HasRibbon(void)
{
    StringCopy(gStringVar2, sSyndicateRibbons[gSpecialVar_0x8005].name);
    gSpecialVar_Result = GetMonData(ChosenMon(), sSyndicateRibbons[gSpecialVar_0x8005].data);
}

void Syndicate_GiveRibbon(void)
{
    u8 set = TRUE;

    SetMonData(ChosenMon(), sSyndicateRibbons[gSpecialVar_0x8005].data, &set);
    IncrementGameStat(GAME_STAT_RECEIVED_RIBBONS);
    FlagSet(FLAG_SYS_RIBBON_GET);
}

// Into gStringVar4
void Syndicate_ReadRibbons(void)
{
    Ribbons_WriteList(gStringVar4, GetMonData(ChosenMon(), MON_DATA_RIBBONS));
}

// VAR_RESULT = FALSE if it couldn't be any fonder of the player
void Syndicate_Treat(void)
{
    u32 friendship = GetMonData(ChosenMon(), MON_DATA_FRIENDSHIP);
    u8 after = min(friendship + SYNDICATE_TREATMENT_FRIENDSHIP, MAX_FRIENDSHIP);

    gSpecialVar_Result = (friendship < MAX_FRIENDSHIP);
    SetMonData(ChosenMon(), MON_DATA_FRIENDSHIP, &after);
}

// Every kind of ribbon on anything the player has with them or in the PC. VAR_RESULT and STR_VAR_1 = how many
void Syndicate_CountCollection(void)
{
    u32 i, box, held = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE)
            Ribbons_AddTo(&held, GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_RIBBONS));
    }
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (i = 0; i < IN_BOX_COUNT; i++)
        {
            if (GetBoxMonDataAt(box, i, MON_DATA_SPECIES) != SPECIES_NONE)
                Ribbons_AddTo(&held, GetBoxMonDataAt(box, i, MON_DATA_RIBBONS));
        }
    }
    gSpecialVar_Result = Ribbons_CountKinds(held);
    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEFT_ALIGN, 2);
}
