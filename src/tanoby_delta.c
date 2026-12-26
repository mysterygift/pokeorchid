#include "global.h"
#include "event_data.h"
#include "event_scripts.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "script.h"
#include "string_util.h"
#include "tanoby_delta.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/tanoby_unown.h"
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

// A bit for each letter (0 A .. 25 Z, 26 !, 27 ?) the player has with them or in the PC
static u32 OwnedLetters(void)
{
    u32 i, j, seen = 0;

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
    return seen;
}

// VAR_RESULT = how many different letters the player has with them and in the PC
void Tanoby_CountLetters(void)
{
    u32 i, seen = OwnedLetters(), count = 0;

    for (i = 0; i < NUM_UNOWN_FORMS; i++)
        count += (seen >> i) & 1;
    gSpecialVar_Result = count;
}

// ---------------------------------------------------------------- G13: Seven Island's chambers wake
// docs/orchid/g13_unown.md. Once Cynthia has come, each chamber lights a niche for its letters the player owns (party
// and PC), and wakes when they own them all: every niche lit, a tablet for each letter in the maze. All seven awake
// and Viapois's middle eye slab sinks to the Heart. The art is METATILE_TANOBY_* (0 = not installed yet, left out).

#define SEVII_FIRST_CHAMBER 5          // sChambers[5..11]: Monean .. Viapois, east to west
#define NUM_SEVII_CHAMBERS  7
#define VIAPOIS             6

static const u16 sAwakeFlags[NUM_SEVII_CHAMBERS] =
{
    FLAG_UNOWN_MONEAN_AWAKE, FLAG_UNOWN_LIPTOO_AWAKE, FLAG_UNOWN_WEEPTH_AWAKE, FLAG_UNOWN_DILFORD_AWAKE,
    FLAG_UNOWN_SCUFIB_AWAKE, FLAG_UNOWN_RIXY_AWAKE, FLAG_UNOWN_VIAPOIS_AWAKE,
};

// the six niches in every chamber's back wall (rows 0 and 1), in the order they light: from the middle out
static const u8 sNicheX[] = {9, 13, 6, 16, 3, 19};

// where each letter's tablet goes, in the order of the chamber's letters (dev_scripts/g13_unown/heart.py tablet_cells)
static const u8 sTabletCells[NUM_SEVII_CHAMBERS][5][2] =
{
    {{6, 7}, {13, 7}},                                          // Monean   A ?
    {{13, 4}, {7, 7}, {14, 7}, {16, 7}, {12, 10}},              // Liptoo   C D H O U
    {{14, 4}, {7, 7}, {9, 7}, {16, 7}},                         // Weepth   N S E I
    {{8, 4}, {6, 7}, {13, 7}, {15, 7}, {8, 10}},                // Dilford  P L J R Q
    {{12, 4}, {7, 7}, {9, 7}, {16, 7}, {14, 10}},               // Scufib   Y T G F K
    {{9, 4}, {13, 4}, {6, 7}, {16, 7}, {11, 10}},               // Rixy     V W X M B
    {{9, 7}, {13, 7}},                                          // Viapois  Z !
};

static s32 SeviiChamber(void)
{
    const struct TanobyChamber *chamber = GetChamber();
    s32 i;

    if (chamber == NULL)
        return -1;
    i = (chamber - sChambers) - SEVII_FIRST_CHAMBER;
    return (i >= 0 && i < NUM_SEVII_CHAMBERS) ? i : -1;
}

static u32 LetterIndex(u8 c)
{
    if (c == CHAR_EXCL_MARK)
        return 26;
    if (c == CHAR_QUESTION_MARK)
        return 27;
    return c - CHAR_A;
}

static u32 OwnedOfChamber(s32 i, u32 *total)
{
    const u8 *c = sChambers[SEVII_FIRST_CHAMBER + i].letters;
    u32 owned = OwnedLetters(), n = 0;

    *total = 0;
    for (; *c != EOS; c++)
    {
        (*total)++;
        n += (owned >> LetterIndex(*c)) & 1;
    }
    return n;
}

static u32 CountAwake(void)
{
    u32 i, n = 0;

    for (i = 0; i < NUM_SEVII_CHAMBERS; i++)
        n += FlagGet(sAwakeFlags[i]);
    return n;
}

static bool32 StoryOn(void)
{
    return FlagGet(FLAG_UNOWN_CYNTHIA_JOINED) && !FlagGet(FLAG_RECEIVED_ALPH_KEY);
}

// VAR_RESULT = this chamber's letters the player owns, VAR_0x8005 = how many letters it has
void Tanoby_ChamberLetters(void)
{
    s32 i = SeviiChamber();
    u32 total = 0;

    gSpecialVar_Result = (i < 0) ? 0 : OwnedOfChamber(i, &total);
    gSpecialVar_0x8005 = total;
}

// VAR_RESULT = TRUE if this chamber should wake now: Cynthia's here, it's asleep and every one of its letters is owned
void Tanoby_CheckWake(void)
{
    s32 i = SeviiChamber();
    u32 total;

    gSpecialVar_Result = FALSE;
    if (i < 0 || !StoryOn() || FlagGet(sAwakeFlags[i]))
        return;
    gSpecialVar_Result = (OwnedOfChamber(i, &total) == total);
}

void Tanoby_SetAwake(void)
{
    s32 i = SeviiChamber();

    if (i >= 0)
        FlagSet(sAwakeFlags[i]);
}

// VAR_RESULT = chambers awake; VAR_0x8005 = TRUE if this one is
void Tanoby_CountAwake(void)
{
    s32 i = SeviiChamber();

    gSpecialVar_Result = CountAwake();
    gSpecialVar_0x8005 = (i >= 0) ? FlagGet(sAwakeFlags[i]) : FALSE;
}

static void SetCell(u32 x, u32 y, u32 metatile, bool32 impassable)
{
    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, metatile | (impassable ? MAPGRID_COLLISION_MASK : 0));
}

// From a chamber's ON_LOAD (and again when it wakes, before DrawWholeMapView)
void Tanoby_DrawChamber(void)
{
    s32 i = SeviiChamber();
    u32 lit, owned, total, j;
    bool32 awake;

    if (i < 0)
        return;
    awake = FlagGet(sAwakeFlags[i]);
    if (!awake && !StoryOn())
        return;
    owned = OwnedOfChamber(i, &total);
    lit = awake ? ARRAY_COUNT(sNicheX) : (owned * ARRAY_COUNT(sNicheX) + total / 2) / total;
    if (METATILE_TANOBY_NICHE_LIT_FIRST != 0)
    {
        for (j = 0; j < lit; j++)
        {
            SetCell(sNicheX[j], 0, METATILE_TANOBY_NICHE_LIT_TOP, TRUE);
            SetCell(sNicheX[j], 1, METATILE_TANOBY_NICHE_LIT_FIRST + i, TRUE);
        }
    }
    if (awake && METATILE_TANOBY_TABLET_FIRST != 0)
    {
        const u8 *c = sChambers[SEVII_FIRST_CHAMBER + i].letters;

        for (j = 0; c[j] != EOS; j++)
            SetCell(sTabletCells[i][j][0], sTabletCells[i][j][1], METATILE_TANOBY_TABLET_FIRST + LetterIndex(c[j]), TRUE);
    }
    if (i == VIAPOIS && CountAwake() == NUM_SEVII_CHAMBERS)
        SetCell(11, 7, METATILE_TANOBY_WAY_DOWN, FALSE);
}

// The Heart (SevenIsland_TanobyRuins_Heart): the light shines until the ring has given up the Key
void Tanoby_DrawHeartLight(void)
{
    u32 j;

    if (METATILE_TANOBY_LIGHT_FIRST == 0 || FlagGet(FLAG_RECEIVED_ALPH_KEY))
        return;
    for (j = 0; j < 9; j++)
        SetCell(7 + j % 3, 5 + j / 3, METATILE_TANOBY_LIGHT_FIRST + j, j == 4);
}

// ---------------------------------------------------------------- G13: the call from Seven Island
// From the overworld frame, beside Research_Update. Once Faba is beaten in Holon (G16 sets FLAG_HOLON_FABA_DEFEATED),
// Cynthia is resting at the Battle Cafe (after Holon Lake) and Seven Island's chambers are open, the research team at
// Tanoby Ruins rings the next time the player is free out of doors. Once.
void UnownStory_Update(void)
{
    if ((gMain.vblankCounter1 & 0xFF) != 0x80)
        return;
    if (FlagGet(FLAG_UNOWN_CALL) || !FlagGet(FLAG_HOLON_FABA_DEFEATED) || !FlagGet(FLAG_CYNTHIA_BEATEN_AT_LAKE)
     || !FlagGet(FLAG_SEVII_TANOBY_OPEN))
        return;
    if (ArePlayerFieldControlsLocked() || ScriptContext_IsEnabled() || gPaletteFade.active
     || !IsMapTypeOutdoors(gMapHeader.mapType))
        return;
    ScriptContext_SetupScript(UnownStory_EventScript_Call);
}
