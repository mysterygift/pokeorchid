// Lance's Gym, the Quiet Walk: written by dev_scripts/sevii/phase9.py from dragons.py, which proves the way through. Don't edit by hand.
#define QUIET_WALK_PERIOD 24

struct QuietWalkLook { u8 dir; u8 beats; };
struct QuietWalkDragon { u8 localId; u8 x, y; u8 start; u8 count; u16 species; struct QuietWalkLook looks[2]; };
struct QuietWalkStretch { u8 bottom; u8 x; };

static const struct QuietWalkDragon sQuietWalkDragons[] =
{
    {LOCALID_QUIET_WALK_F, 1, 12, 0, 2, SPECIES_ALTARIA, {{DIR_EAST, 7}, {DIR_SOUTH, 3}}},
    {LOCALID_QUIET_WALK_G, 13, 12, 10, 2, SPECIES_FLYGON, {{DIR_WEST, 7}, {DIR_SOUTH, 3}}},
    {LOCALID_QUIET_WALK_E, 7, 16, 4, 2, SPECIES_FLYGON, {{DIR_WEST, 5}, {DIR_EAST, 5}}},
    {LOCALID_QUIET_WALK_D, 1, 20, 8, 2, SPECIES_ALTARIA, {{DIR_EAST, 8}, {DIR_SOUTH, 4}}},
    {LOCALID_QUIET_WALK_H, 13, 23, 0, 1, SPECIES_DRAGONAIR, {{DIR_WEST, 9}}},
    {LOCALID_QUIET_WALK_B, 13, 32, 12, 2, SPECIES_FLYGON, {{DIR_WEST, 7}, {DIR_SOUTH, 4}}},
    {LOCALID_QUIET_WALK_A, 1, 35, 0, 2, SPECIES_DRAGONAIR, {{DIR_EAST, 7}, {DIR_SOUTH, 4}}},
};

static const u8 sQuietWalkSleepers[] = {LOCALID_QUIET_WALK_Z0, LOCALID_QUIET_WALK_Z1, LOCALID_QUIET_WALK_Z2, LOCALID_QUIET_WALK_Z3, LOCALID_QUIET_WALK_Z4, LOCALID_QUIET_WALK_Z5, LOCALID_QUIET_WALK_Z6, LOCALID_QUIET_WALK_Z7};

// where each stretch puts the player back: its bottom row, below the middle of the stairs they came up
static const struct QuietWalkStretch sQuietWalkStretches[] =
{
    {17, 11},
    {27, 3},
    {37, 7},
};
