// The Pinestamp Show: everything worth tuning is here (Part 2 of docs/orchid/pinestamp_allotments.md).

#define SHOW_DAYS          14   // every fourth market day, like the harvest festival, and always a week away from it
#define SHOW_OPENS         6    // o'clock
#define SHOW_CLOSES        20
#define SHOW_WEEKDAY       WEEKDAY_SAT // until there's a festival to keep out of the way of

// Marks, out of 100
#define STAR_MARKS         14   // each
#define FRIENDSHIP_MARKS   20   // for one that couldn't know the player any better
#define BRUSHED_MARKS      5    // today
#define BORN_MARKS         5    // a Tauros, which does nothing else for its keep

// The others do better the more shows the player's won
#define RIVAL_MARKS        40
#define RIVAL_PER_WIN      8
#define RIVAL_WINS         5    // and no better after that
#define RIVAL_LUCK         13   // 0 to 12 more

#define PROUD_FRIENDSHIP   3    // for anybody who's been in the ring
#define ORDERS_PERCENT     125  // what breeding orders pay once there's a ring for people to have seen the ranch at

static const struct { u16 pays; u16 points; } sPrizes[RANCH_SHOW_ENTRIES] = {{8000, 200}, {4000, 100}, {2000, 50}, {500, 25}};

// Who else might be there, and where they've come from
static const struct { u16 species; const u8 *from; } sRivals[] =
{
    {SPECIES_MILTANK,   COMPOUND_STRING("Timah City")},
    {SPECIES_TAUROS,    COMPOUND_STRING("Corral City")},
    {SPECIES_MUDBRAY,   COMPOUND_STRING("Changu City")},
    {SPECIES_PONYTA,    COMPOUND_STRING("Moongrove City")},
    {SPECIES_SKIDDO,    COMPOUND_STRING("Telok Town")},
    {SPECIES_MAREEP,    COMPOUND_STRING("Juran City")},
    {SPECIES_GROWLITHE, COMPOUND_STRING("Inka City")},
    {SPECIES_LECHONK,   COMPOUND_STRING("Bura City")},
    {SPECIES_CHANSEY,   COMPOUND_STRING("Senoko City")},
};
