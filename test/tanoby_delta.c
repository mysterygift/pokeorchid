#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "tanoby_delta.h"
#include "test/test.h"
#include "constants/map_groups.h"
#include "constants/species.h"

// GET_UNOWN_LETTER reads the lowest two bits of each byte of the personality, so a number under 28 spread over them is that letter
static u32 PersonalityForLetter(u32 letter)
{
    return (letter & 3) | ((letter >> 2) & 3) << 8 | ((letter >> 4) & 3) << 16;
}

TEST("Oriel counts each Unown letter once, from the party and the PC")
{
    u32 i;
    struct Pokemon mon;

    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    Tanoby_CountLetters();
    EXPECT_EQ(gSpecialVar_Result, 0);

    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_UNOWN, 50, PersonalityForLetter(0), OTID_STRUCT_PLAYER_ID);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_UNOWN, 50, PersonalityForLetter(0), OTID_STRUCT_PLAYER_ID);
    CreateMon(&gParties[B_TRAINER_PLAYER][2], SPECIES_WOBBUFFET, 50, PersonalityForLetter(5), OTID_STRUCT_PLAYER_ID);
    Tanoby_CountLetters();
    EXPECT_EQ(gSpecialVar_Result, 1);

    for (i = 0; i < NUM_UNOWN_FORMS; i++)
    {
        CreateMon(&mon, SPECIES_UNOWN, 50, PersonalityForLetter(i), OTID_STRUCT_PLAYER_ID);
        SetBoxMonAt(i / 20, i % 20, &mon.box);
    }
    Tanoby_CountLetters();
    EXPECT_EQ(gSpecialVar_Result, NUM_UNOWN_FORMS);
}

TEST("Each Tanoby chamber opens to its own word, in capitals or not")
{
    u32 map;
    const u8 *word, *other;

    PARAMETRIZE { map = MAP_TANOBY_DELTA_TIME_CHAMBER;   word = COMPOUND_STRING("TIME");   other = COMPOUND_STRING("SPACE"); }
    PARAMETRIZE { map = MAP_TANOBY_DELTA_SPACE_CHAMBER;  word = COMPOUND_STRING("space");  other = COMPOUND_STRING("SPACES"); }
    PARAMETRIZE { map = MAP_TANOBY_DELTA_VOID_CHAMBER;   word = COMPOUND_STRING("Void");   other = COMPOUND_STRING("VOI"); }
    PARAMETRIZE { map = MAP_TANOBY_DELTA_HEART_CHAMBER;  word = COMPOUND_STRING("HEART");  other = COMPOUND_STRING(""); }
    PARAMETRIZE { map = MAP_TANOBY_DELTA_MIDDLE_CHAMBER; word = COMPOUND_STRING("ORIGIN"); other = COMPOUND_STRING("TIME"); }

    gSaveBlock1Ptr->location.mapGroup = map >> 8;
    gSaveBlock1Ptr->location.mapNum = map & 0xFF;
    StringCopy(gStringVar2, word);
    Tanoby_CheckWord();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    StringCopy(gStringVar2, other);
    Tanoby_CheckWord();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
}
