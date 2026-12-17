#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "string_util.h"
#include "tanoby_delta.h"
#include "constants/characters.h"
#include "constants/maps.h"
#include "constants/pokemon.h"

// Tiksi, phase 10: the chambers in Tanoby Delta. Unown spell a word in each, and the door at the back opens to whoever says it (special EnterCode
// leaves what was typed in gStringVar2). The wild Unown behind a door are its own letters and a few more, so the five rooms hold all 28 between them.

struct TanobyChamber
{
    u16 map;
    const u8 *word;    // NULL: nothing to say
    const u8 *letters; // the wild Unown behind the door
};

static const struct TanobyChamber sChambers[] =
{
    {MAP_TANOBY_DELTA_TIME_CHAMBER,   COMPOUND_STRING("TIME"),   COMPOUND_STRING("TIMEBK")},
    {MAP_TANOBY_DELTA_SPACE_CHAMBER,  COMPOUND_STRING("SPACE"),  COMPOUND_STRING("SPACFW")},
    {MAP_TANOBY_DELTA_VOID_CHAMBER,   COMPOUND_STRING("VOID"),   COMPOUND_STRING("VODJU")},
    {MAP_TANOBY_DELTA_HEART_CHAMBER,  COMPOUND_STRING("HEART"),  COMPOUND_STRING("HRLYE")},
    {MAP_TANOBY_DELTA_MIDDLE_CHAMBER, COMPOUND_STRING("ORIGIN"), COMPOUND_STRING("GNQXZ!?")},
    // Seven Island's chambers (Sevii, S6). There's no word to say, and each has the letters it had in FireRed
    {MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER,  NULL, COMPOUND_STRING("A?")},
    {MAP_SEVEN_ISLAND_TANOBY_RUINS_LIPTOO_CHAMBER,  NULL, COMPOUND_STRING("CDHOU")},
    {MAP_SEVEN_ISLAND_TANOBY_RUINS_WEEPTH_CHAMBER,  NULL, COMPOUND_STRING("NSEI")},
    {MAP_SEVEN_ISLAND_TANOBY_RUINS_DILFORD_CHAMBER, NULL, COMPOUND_STRING("PLJRQ")},
    {MAP_SEVEN_ISLAND_TANOBY_RUINS_SCUFIB_CHAMBER,  NULL, COMPOUND_STRING("YTGFK")},
    {MAP_SEVEN_ISLAND_TANOBY_RUINS_RIXY_CHAMBER,    NULL, COMPOUND_STRING("VWXMB")},
    {MAP_SEVEN_ISLAND_TANOBY_RUINS_VIAPOIS_CHAMBER, NULL, COMPOUND_STRING("Z!")},
};

static const struct TanobyChamber *GetChamber(void)
{
    u32 i, map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    for (i = 0; i < ARRAY_COUNT(sChambers); i++)
    {
        if (sChambers[i].map == map)
            return &sChambers[i];
    }
    return NULL;
}

static u8 ToUpper(u8 c)
{
    return (c >= CHAR_a && c <= CHAR_z) ? c - CHAR_a + CHAR_A : c;
}

// VAR_RESULT = whether gStringVar2 is this chamber's word, in capitals or not
void Tanoby_CheckWord(void)
{
    const struct TanobyChamber *chamber = GetChamber();
    const u8 *typed = gStringVar2, *word;

    gSpecialVar_Result = FALSE;
    if (chamber == NULL || chamber->word == NULL)
        return;
    for (word = chamber->word; *word != EOS; word++, typed++)
    {
        if (ToUpper(*typed) != *word)
            return;
    }
    gSpecialVar_Result = (*typed == EOS);
}

// The letter of a wild Unown as GetMonPersonality wants it: 1 is A, and 0 leaves it to chance
u32 Tanoby_GetWildUnownLetter(void)
{
    const struct TanobyChamber *chamber = GetChamber();
    u32 c;

    if (chamber == NULL)
        return RANDOM_UNOWN_LETTER;
    c = chamber->letters[Random() % StringLength(chamber->letters)];
    if (c == CHAR_EXCL_MARK)
        return 27;
    if (c == CHAR_QUESTION_MARK)
        return 28;
    return c - CHAR_A + 1;
}

// VAR_RESULT = how many different letters the player has with them and in the PC
void Tanoby_CountLetters(void)
{
    u32 i, j, seen = 0, count = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG) == SPECIES_UNOWN)
            seen |= 1 << GET_UNOWN_LETTER(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_PERSONALITY));
    }
    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
    {
        for (j = 0; j < IN_BOX_COUNT; j++)
        {
            if (GetBoxMonDataAt(i, j, MON_DATA_SPECIES_OR_EGG) == SPECIES_UNOWN)
                seen |= 1 << GET_UNOWN_LETTER(GetBoxMonDataAt(i, j, MON_DATA_PERSONALITY));
        }
    }
    for (i = 0; i < NUM_UNOWN_FORMS; i++)
        count += (seen >> i) & 1;
    gSpecialVar_Result = count;
}
