#ifndef GUARD_CONSTANTS_RIBBON_SYNDICATE_H
#define GUARD_CONSTANTS_RIBBON_SYNDICATE_H

// The Ribbon Syndicate's own (docs/orchid/battle_resort.md). Each is kept in one of the gift ribbons this game never gives out,
// so the save's the same size. National and Earth are still spare
enum SyndicateRibbon
{
    SYNDICATE_RIBBON_GORGEOUS,          // Marine
    SYNDICATE_RIBBON_ROYAL,             // Land
    SYNDICATE_RIBBON_GORGEOUS_ROYAL,    // Sky
    SYNDICATE_RIBBON_FOOTPRINT,         // Country
    SYNDICATE_RIBBON_SYNDICATE,         // World
    SYNDICATE_RIBBON_COUNT,
};

#define SYNDICATE_PRICE_GORGEOUS        10000
#define SYNDICATE_PRICE_ROYAL           100000
#define SYNDICATE_PRICE_GORGEOUS_ROYAL  999999
#define SYNDICATE_PRICE_TREATMENT       8000
#define SYNDICATE_TREATMENT_FRIENDSHIP  40
#define SYNDICATE_RIBBONS_TO_JOIN       1
#define SYNDICATE_RIBBONS_FOR_TOP       10

#endif // GUARD_CONSTANTS_RIBBON_SYNDICATE_H
