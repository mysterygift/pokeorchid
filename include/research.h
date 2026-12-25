#ifndef GUARD_RESEARCH_H
#define GUARD_RESEARCH_H

// Orchid G7: Professor Palm's six quests (src/research.c, data in src/data/research_tasks.h; plan in
// docs/orchid/story_plan.md section 1). Progress is worked out from the Pokédex, quest states and flags, so the quests
// track themselves. The save keeps two words in SaveBlock3: researchClaimed (bit per quest: Palm has heard the
// finding) and researchNotified (bit per quest: Palm has rung to start it; RESEARCH_BIT_SENG_CALL). Palm rings from
// Research_Update when the player is free outdoors. Shown in the Rotom Phone QUESTS app's Research tab once Palm has
// called after the first Badge (VAR_ORCHID_RESEARCH = RESEARCH_UNLOCKED). Four findings and the evening in the lab
// give FLAG_PALM_SIGNED, which the League's door guard asks for.

#define RESEARCH_LOCKED        0
#define RESEARCH_CALL_PENDING  1   // first badge won: Palm calls next time the player is outside in Timah City
#define RESEARCH_UNLOCKED      2

#include "constants/palm_quests.h"

enum ResearchType { RESEARCH_CATCH_ALL, RESEARCH_EVOLVE, RESEARCH_FARM };
// same values as the QUESTS app's tag states
enum { RESEARCH_ST_NEW, RESEARCH_ST_ACTIVE, RESEARCH_ST_REWARD, RESEARCH_ST_DONE, RESEARCH_ST_LOCKED };

#define RESEARCH_MAX_SPECIES 8

struct ResearchTask
{
    const u8 *name;
    const u8 *desc;         // the hint while it's open
    const u8 *finding;      // shown once Palm has heard about it
    u8 type;
    mapsec_u16_t mapsec;    // where to look
    u16 species[RESEARCH_MAX_SPECIES];  // catch all (SPECIES_NONE ends the list); evolve: [0] is the evolution
    u16 sprite;
    u8 spriteType;          // quests.h OBJECT / ITEM / PKMN
};

#define RESEARCH_MAX_STEPS RESEARCH_MAX_SPECIES

bool32 Research_IsUnlocked(void);
u32 Research_Count(void);
const struct ResearchTask *Research_GetTask(u32 id);
bool32 Research_IsVisible(u32 id);
u32 Research_GetState(u32 id);
void Research_GetProgress(u32 id, u16 *done, u16 *total);
u32 Research_GetSteps(u32 id, u16 *species);                // catch-all quests: one step per species
const u8 *Research_GetLocationName(u32 id, u8 *buffer);
u32 Research_CountHeard(void);                              // findings Palm has heard (signs at PALM_QUESTS_TO_SIGN)
bool32 Research_IsSpeciesRequested(u16 species, mapsec_u16_t mapsec);
bool32 Research_IsSectionRequested(mapsec_u16_t mapsec);
void Research_MarkDirty(void);
bool32 PalmQuests_InCorner(void);                         // standing in a Ranger corner: its own wild table (wild_encounter.c)
void Research_Update(void);                                 // overworld frame: Palm rings to start a quest or hear a finding

#endif // GUARD_RESEARCH_H
