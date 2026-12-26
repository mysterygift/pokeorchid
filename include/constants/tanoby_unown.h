#ifndef GUARD_CONSTANTS_TANOBY_UNOWN_H
#define GUARD_CONSTANTS_TANOBY_UNOWN_H

// Orchid G13: the Unown, Cynthia and the Alph Key (docs/orchid/g13_unown.md). The new art's metatiles in
// gTileset_TanobyChamber, drawn by dev_scripts/g13_unown/art.py. 0 means not installed yet: src/tanoby_delta.c then
// leaves that piece out, and the story still runs. The owner picks V1 or V2 first (dev_scripts/g13_unown/mockups/).
#define METATILE_TANOBY_NICHE_LIT_TOP      0       // the cap over a lit niche (row 0)
#define METATILE_TANOBY_NICHE_LIT_FIRST    0       // lit niches, one per chamber east to west (row 1): FIRST + chamber
#define METATILE_TANOBY_TABLET_FIRST       0       // letter tablets A..Z, !, ?: FIRST + letter
#define METATILE_TANOBY_LIGHT_FIRST        0       // the Heart's light, 3 x 3, row by row
// Viapois's eye slab once it has sunk. Until V2 is picked, the Tanoby Delta's open door (V1, existing art)
#define METATILE_TANOBY_WAY_DOWN           0x3A6

#endif // GUARD_CONSTANTS_TANOBY_UNOWN_H
