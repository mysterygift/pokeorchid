#ifndef GUARD_CONSTANTS_TANOBY_UNOWN_H
#define GUARD_CONSTANTS_TANOBY_UNOWN_H

// Orchid G13: the Unown, Cynthia and the Alph Key (docs/orchid/g13_unown.md). The new art's metatiles in
// gTileset_TanobyChamber, drawn by dev_scripts/g13_unown/art.py and packed by install_art.py (the owner's picks,
// 26 Dec 2026: V2 pieces, the Heart's light from V1). 0 would mean not installed: src/tanoby_delta.c leaves it out.
#define METATILE_TANOBY_NICHE_LIT_TOP      0x200       // the cap over a lit niche (row 0)
#define METATILE_TANOBY_NICHE_LIT_FIRST    0x202       // lit niches, one per chamber east to west (row 1): FIRST + chamber
#define METATILE_TANOBY_TABLET_FIRST       0x21A       // letter tablets A..Z, !, ?: FIRST + letter
#define METATILE_TANOBY_LIGHT              0x209       // the Heart's light, one cell in the middle of the floor (8, 6)
// Viapois's eye slab once it has sunk: steps going down (V2)
#define METATILE_TANOBY_WAY_DOWN           0x20A

#endif // GUARD_CONSTANTS_TANOBY_UNOWN_H
