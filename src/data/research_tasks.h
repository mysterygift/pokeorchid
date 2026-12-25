// Orchid G7: Professor Palm's six quests (docs/orchid/story_plan.md section 1). The order is the order in the QUESTS
// Research tab, PALM_QUEST_* in include/research.h, and the bit in SaveBlock3.researchClaimed / researchNotified.
// When each opens is in src/research.c (IsOpen); what Palm says and gives is in data/scripts/palm_quests.pory.
//   CATCH_ALL  catch every species listed (one catch registers a species)
//   EVOLVE     register the evolution in species[0] (Politoed)
//   FARM       finish Uncle Seng's harvest lesson, or hatch a Pokémon at the ranch

static const struct ResearchTask sResearchTasks[PALM_QUEST_COUNT] =
{
    [PALM_QUEST_TUNNELS] = {
        .name = COMPOUND_STRING("Under the city"),
        .desc = COMPOUND_STRING("Palm wonders what lives down\nin the Railway Tunnels."),
        .finding = COMPOUND_STRING("Stowaways from ships, and\nvisitors' Pokémon gone wild."),
        .type = RESEARCH_CATCH_ALL,
        .mapsec = MAPSEC_RAILWAY_TUNNELS,
        .species = {SPECIES_KOFFING, SPECIES_RATTATA_ALOLA, SPECIES_TOXEL, SPECIES_WEEZING_GALAR},
        .sprite = SPECIES_KOFFING, .spriteType = PKMN,
    },
    [PALM_QUEST_POND] = {
        .name = COMPOUND_STRING("The quiet pond"),
        .desc = COMPOUND_STRING("Palm would like to see a\nPolitoed. Try the King's Rock."),
        .finding = COMPOUND_STRING("Pokémon react to a strange\nenergy in some items."),
        .type = RESEARCH_EVOLVE,
        .mapsec = MAPSEC_NORTH_TOSA_RESERVE,
        .species = {SPECIES_POLITOED},
        .sprite = SPECIES_POLITOED, .spriteType = PKMN,
    },
    [PALM_QUEST_WARNING] = {
        .name = COMPOUND_STRING("The warning"),
        .desc = COMPOUND_STRING("An Absol has been seen on\nRoute 309 after dark."),
        .finding = COMPOUND_STRING("Absol, an omen, all the way\nfrom Hoenn. Palm is worried."),
        .type = RESEARCH_CATCH_ALL,
        .mapsec = MAPSEC_ROUTE_309,
        .species = {SPECIES_ABSOL},
        .sprite = SPECIES_ABSOL, .spriteType = PKMN,
    },
    [PALM_QUEST_FARM] = {
        .name = COMPOUND_STRING("The farm"),
        .desc = COMPOUND_STRING("Palm wants to hear about your\nfirst harvest, or a ranch egg."),
        .finding = COMPOUND_STRING("Pokémon that work with people\nfind the wild harder."),
        .type = RESEARCH_FARM,
        .mapsec = MAPSEC_PINESTAMP_TOWN,
        .sprite = ITEM_MIRACLE_SEED, .spriteType = ITEM,
    },
    [PALM_QUEST_SEA] = {
        .name = COMPOUND_STRING("Out at sea"),
        .desc = COMPOUND_STRING("Catch what you meet surfing\non Route 312, day and night."),
        .finding = COMPOUND_STRING("Far fewer Corsola than five\nyears ago. Palm is worried."),
        .type = RESEARCH_CATCH_ALL,
        .mapsec = MAPSEC_ROUTE_312,
        .species = {SPECIES_TENTACOOL, SPECIES_WINGULL, SPECIES_FINIZEN, SPECIES_PELIPPER, SPECIES_TORPESQUID,
                    SPECIES_CHINCHOU, SPECIES_LANTURN},
        .sprite = SPECIES_CORSOLA, .spriteType = PKMN,
    },
    [PALM_QUEST_LOOSE] = {
        .name = COMPOUND_STRING("Let loose"),
        .desc = COMPOUND_STRING("Somebody saw an odd flat\nfish on the Damp Path."),
        .finding = COMPOUND_STRING("A banned species. Somebody\nbrought it in on purpose."),
        .type = RESEARCH_CATCH_ALL,
        .mapsec = MAPSEC_DAMP_PATH,
        .species = {SPECIES_STUNFISK_GALAR},
        .sprite = SPECIES_STUNFISK_GALAR, .spriteType = PKMN,
    },
};
