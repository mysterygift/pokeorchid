#include "global.h"
#include "event_data.h"
#include "overworld.h"
#include "trainer_card.h"
#include "test/test.h"
#include "constants/game_stat.h"
#include "constants/orchid_facilities.h"

// Orchid trainer card stars: Hall of Fame, Tosa Pokédex, Tiksi subplot, all Battle Park gold stamps.
// (The Pokédex star is vanilla's HasAllRegionalMons and isn't set up here.)

static void ClearStarProgress(void)
{
    u32 i;

    SetGameStat(GAME_STAT_ENTERED_HOF, 0);
    FlagClear(FLAG_SYS_TIKSI_STORY_CLEAR);
    for (i = 0; i < NUM_FRONTIER_FACILITIES; i++)
    {
        FlagClear(FLAG_SYS_TOWER_SILVER + 2 * i);
        FlagClear(FLAG_SYS_TOWER_GOLD + 2 * i);
    }
}

static void SetParkGolds(void)
{
    FlagSet(FLAG_SYS_SPIRE_GOLD);
    FlagSet(FLAG_SYS_MARKET_GOLD);
    FlagSet(FLAG_SYS_CLUB_GOLD);
    FlagSet(FLAG_SYS_FACTORY_GOLD);
    FlagSet(FLAG_SYS_GARDEN_GOLD);
    FlagSet(FLAG_SYS_DUNGEON_GOLD);
}

TEST("Orchid trainer card: Hall of Fame and the Tiksi subplot each give a star")
{
    ClearStarProgress();
    EXPECT_EQ(CountPlayerTrainerStars(), 0);
    SetGameStat(GAME_STAT_ENTERED_HOF, 1);
    EXPECT_EQ(CountPlayerTrainerStars(), 1);
    FlagSet(FLAG_SYS_TIKSI_STORY_CLEAR);
    EXPECT_EQ(CountPlayerTrainerStars(), 2);
}

TEST("Orchid trainer card: the six Battle Park gold stamps give a star without the spare Dome slot")
{
    ClearStarProgress();
    SetParkGolds();
    EXPECT_EQ(CountPlayerTrainerStars(), 1);
}

TEST("Orchid trainer card: silver stamps or five golds give no Battle Park star")
{
    u32 i;

    ClearStarProgress();
    for (i = 0; i < NUM_FRONTIER_FACILITIES; i++)
        FlagSet(FLAG_SYS_TOWER_SILVER + 2 * i);
    EXPECT_EQ(CountPlayerTrainerStars(), 0);
    SetParkGolds();
    FlagClear(FLAG_SYS_GARDEN_GOLD);
    EXPECT_EQ(CountPlayerTrainerStars(), 0);
}
