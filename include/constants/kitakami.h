#ifndef GUARD_CONSTANTS_KITAKAMI_H
#define GUARD_CONSTANTS_KITAKAMI_H

// Carmine's mochi, and Pecharunt (docs/orchid/kitakami_mochi.md). The numbers to tune are in src/data/kitakami.h.

// gSaveBlock3Ptr->kitakami.story. These are saved
#define KITAKAMI_STORY_NONE         0
#define KITAKAMI_STORY_RICE_CUT     1 // Carmine's on the terraces, looking at it
#define KITAKAMI_STORY_MET          2 // and sells mochi in Pinestamp on market days
#define KITAKAMI_STORY_TOLD         3 // phase K4, and so are the next two: what's really going on
#define KITAKAMI_STORY_SEEN         4 // Pecharunt and the other three, at the Aquifer
#define KITAKAMI_STORY_CAUGHT       5

#define KITAKAMI_ROAMER_COUNT       3 // Okidogi, Munkidori and Fezandipiti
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

#endif // GUARD_CONSTANTS_KITAKAMI_H
