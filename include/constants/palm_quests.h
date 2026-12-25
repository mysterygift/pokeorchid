#ifndef GUARD_CONSTANTS_PALM_QUESTS_H
#define GUARD_CONSTANTS_PALM_QUESTS_H

// Orchid G7: Professor Palm's six quests (include/research.h, data/scripts/palm_quests.pory). The number is the
// quest's bit in SaveBlock3.researchClaimed / researchNotified, so append new quests at the end.
#define PALM_QUEST_TUNNELS  0   // Under the city
#define PALM_QUEST_POND     1   // The quiet pond
#define PALM_QUEST_WARNING  2   // The warning
#define PALM_QUEST_FARM     3   // The farm
#define PALM_QUEST_SEA      4   // Out at sea
#define PALM_QUEST_LOOSE    5   // Let loose
#define PALM_QUEST_COUNT    6

#define PALM_QUESTS_TO_SIGN 4   // findings Palm needs before he signs for the League

// researchNotified bits past the quests'
#define RESEARCH_BIT_SENG_CALL   8      // Palm has suggested Uncle Seng (no farm by the seventh Badge)
// researchClaimed: set once the bits mean G7's six quests (older saves held the 20 old tasks' bits)
#define RESEARCH_BIT_LAYOUT_G7   31

#endif // GUARD_CONSTANTS_PALM_QUESTS_H
