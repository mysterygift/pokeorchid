#ifndef GUARD_CONSTANTS_KITAKAMI_H
#define GUARD_CONSTANTS_KITAKAMI_H

// Carmine's mochi, and Pecharunt (docs/orchid/kitakami_mochi.md). The numbers to tune are in src/data/kitakami.h.

// gSaveBlock3Ptr->kitakami.story. These are saved
#define KITAKAMI_STORY_NONE         0
#define KITAKAMI_STORY_RICE_CUT     1 // Carmine's on the terraces, looking at it
#define KITAKAMI_STORY_MET          2 // and sells mochi in Pinestamp on market days
#define KITAKAMI_STORY_TOLD         3 // what's really going on
#define KITAKAMI_STORY_SEEN         4 // Pecharunt and the other three, at the Aquifer
#define KITAKAMI_STORY_CAUGHT       5

#define KITAKAMI_ROAMER_COUNT       3 // Okidogi, Munkidori and Fezandipiti, in that order
#define KITAKAMI_MOCHI_COUNT        6 // one for each stat
#define KITAKAMI_TALE_COUNT         5
#define KITAKAMI_TALE_NONE          KITAKAMI_TALE_COUNT // there's one a market

// Kitakami_CheckMochi
#define KITAKAMI_MOCHI_READY        0
#define KITAKAMI_MOCHI_NO_RICE      1
#define KITAKAMI_MOCHI_GONE         2 // that's all for this market

// Kitakami_GetTip: how the player could have had more
#define KITAKAMI_TIP_NONE           0
#define KITAKAMI_TIP_TERRACES       1 // there's one left to rebuild
#define KITAKAMI_TIP_BARN           2 // the farm store doesn't hold enough rice for a whole batch

// Kitakami_GetHunt: what Carmine has to say about them
#define KITAKAMI_HUNT_RUMOUR        0 // one's on the loose
#define KITAKAMI_HUNT_RESTING       1 // one was knocked out, and the rest are caught
#define KITAKAMI_HUNT_LET_GO        2 // one that had been caught isn't the player's any more, so it's off again
#define KITAKAMI_HUNT_OVER          3 // they're all the player's

// Kitakami_CheckTalk: what comes before anything else Carmine has to say
#define KITAKAMI_TALK_NONE          0
#define KITAKAMI_TALK_TRUTH         1 // there's a purple mochi beside her
#define KITAKAMI_TALK_GO_UP         2 // the player hasn't been up to the water
#define KITAKAMI_TALK_HUNT_BEGUN    3
#define KITAKAMI_TALK_HUNT          4
#define KITAKAMI_TALK_THANKS        5

// Kitakami_CheckAquifer: what's behind the water
#define KITAKAMI_AQUIFER_NOTHING    0
#define KITAKAMI_AQUIFER_OVER       1 // it's the player's
#define KITAKAMI_AQUIFER_TOMORROW   2 // it's been fought today
#define KITAKAMI_AQUIFER_MISSING    3 // not all three are in the party
#define KITAKAMI_AQUIFER_READY      4

#endif // GUARD_CONSTANTS_KITAKAMI_H
