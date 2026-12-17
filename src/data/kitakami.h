// Carmine's numbers: everything worth tuning is here (docs/orchid/kitakami_mochi.md).
// The Fresh-Start Mochi's price is the item's own, in src/data/items.h

#define RICE_FOR_MOCHI      4  // bundles, for one
#define MOCHI_PER_TERRACE   3  // at each market
#define MARKET_OPENS        6  // o'clock: the same hours as the rest of the market (PinestampTown_EventScript_CheckMarket)
#define MARKET_SHUTS        20 // but the harvest festival goes on until midnight

#define PECHARUNT_LEVEL     70 // as the voyages' legendaries are. It knows Shadow Ball, Malignant Chain, Toxic and Nasty Plot by then

// The three on the run. Their catch rates are their own
static const struct { u16 species; u8 level; u16 moves[MAX_MON_MOVES]; } sRoamers[KITAKAMI_ROAMER_COUNT] =
{
    {SPECIES_OKIDOGI,     60, {MOVE_COUNTER, MOVE_POISON_JAB, MOVE_BRUTAL_SWING, MOVE_CRUNCH}},
    {SPECIES_MUNKIDORI,   60, {MOVE_POISON_JAB, MOVE_PSYCHIC, MOVE_SLUDGE_WAVE, MOVE_NASTY_PLOT}},
    {SPECIES_FEZANDIPITI, 60, {MOVE_TAIL_SLAP, MOVE_BEAT_UP, MOVE_CROSS_POISON, MOVE_FLATTER}}, // with one of its own, for Swagger
};

static const struct { u16 item; const u8 *label; } sMochi[KITAKAMI_MOCHI_COUNT] =
{
    {ITEM_HEALTH_MOCHI, COMPOUND_STRING("Health: HP")},
    {ITEM_MUSCLE_MOCHI, COMPOUND_STRING("Muscle: Attack")},
    {ITEM_RESIST_MOCHI, COMPOUND_STRING("Resist: Defence")},
    {ITEM_GENIUS_MOCHI, COMPOUND_STRING("Genius: Sp. Atk")},
    {ITEM_CLEVER_MOCHI, COMPOUND_STRING("Clever: Sp. Def")},
    {ITEM_SWIFT_MOCHI,  COMPOUND_STRING("Swift: Speed")},
};
