// Carmine's numbers: everything worth tuning is here (docs/orchid/kitakami_mochi.md).
// The Fresh-Start Mochi's price is the item's own, in src/data/items.h

#define RICE_FOR_MOCHI      4  // bundles, for one
#define MOCHI_PER_TERRACE   3  // at each market
#define MARKET_OPENS        6  // o'clock: the same hours as the rest of the market (PinestampTown_EventScript_CheckMarket)
#define MARKET_SHUTS        20 // but the harvest festival goes on until midnight

static const struct { u16 item; const u8 *label; } sMochi[KITAKAMI_MOCHI_COUNT] =
{
    {ITEM_HEALTH_MOCHI, COMPOUND_STRING("Health: HP")},
    {ITEM_MUSCLE_MOCHI, COMPOUND_STRING("Muscle: Attack")},
    {ITEM_RESIST_MOCHI, COMPOUND_STRING("Resist: Defence")},
    {ITEM_GENIUS_MOCHI, COMPOUND_STRING("Genius: Sp. Atk")},
    {ITEM_CLEVER_MOCHI, COMPOUND_STRING("Clever: Sp. Def")},
    {ITEM_SWIFT_MOCHI,  COMPOUND_STRING("Swift: Speed")},
};
