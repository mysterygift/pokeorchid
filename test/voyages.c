#include "global.h"
#include "event_data.h"
#include "string_util.h"
#include "voyages.h"
#include "test/test.h"
#include "constants/characters.h"
#include "constants/flags.h"

void Voyage_BufferCode(void);
void Voyage_CheckCode(void);

TEST("Voyages: the password somebody gives away is the one the sailor wants")
{
    u32 i, dest = 0;

    for (i = 0; i < VOYAGE_DEST_COUNT; i++)
    {
        if (i != VOYAGE_DEST_WAVEBREAK)
            PARAMETRIZE { dest = i; }
    }
    gSpecialVar_0x8006 = dest;
    Voyage_BufferCode();
    StringCopy(gStringVar2, gStringVar1);
    Voyage_CheckCode();
    EXPECT_EQ(gSpecialVar_Result, dest);
    EXPECT(gSpecialVar_0x8005);
    Voyage_CheckCode();
    EXPECT(!gSpecialVar_0x8005);
}

TEST("Voyages: there's no password for home")
{
    gSpecialVar_0x8006 = VOYAGE_DEST_WAVEBREAK;
    Voyage_BufferCode();
    EXPECT_EQ(gStringVar1[0], EOS);
}

TEST("Voyages: DELTA opens nothing, since Captain Stern sails to Holon himself (G14)")
{
    FlagClear(FLAG_VOYAGE_HOLON);
    StringCopy(gStringVar2, COMPOUND_STRING("DELTA"));
    Voyage_CheckCode();
    EXPECT_EQ(gSpecialVar_Result, VOYAGE_DEST_NONE);
    EXPECT(!FlagGet(FLAG_VOYAGE_HOLON));
}
