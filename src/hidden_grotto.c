#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "fieldmap.h"
#include "hidden_grotto.h"
#include "overworld.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/map_groups.h"
#include "constants/species.h"

// Orchid G18: Hidden Grottos (dev_scripts/g18_mew). A grotto is drawn as a slightly darker seam between two trees: its squares use a
// metatile with behaviour MB_HIDDEN_GROTTO and stay solid. Pressing A while facing one runs EventScript_HiddenGrotto
// (data/scripts/hidden_grotto.inc), which shows the row's text, asks YES / NO, and on YES warps to the row's map and square.
// To add a grotto: give its squares a MB_HIDDEN_GROTTO metatile and add a row here; for a static encounter fill in the last three fields.

struct HiddenGrotto
{
    u16 map;                // MAP_* of the grotto
    s8 x0, y0, x1, y1;      // the squares that open it (a span; a single square has x0 == x1, y0 == y1)
    u16 destMap;            // MAP_* you arrive on
    s8 destX, destY;        // where you arrive (facing south, as after any warp, unless the map's ON_WARP_INTO_MAP turns you)
    u16 flag;               // must be set before the grotto opens (0: always open); until then A does nothing, as at any tree
    const u8 *text;         // NULL: the default question
    // a glade with one Pokemon in it, met with its Hidden Ability until it's caught (its map uses the HiddenGrotto_ scripts in
    // data/scripts/hidden_grotto.inc for ON_TRANSITION, the Pokemon and the way out). SPECIES_NONE: the map has scripts of its own
    u16 species;
    u8 level;
    u16 caughtFlag;
};

static const u8 sText_HiddenGrotto_Default[] = _("There's a pathway between the two trees…\nshould you press through it?");

static const struct HiddenGrotto sHiddenGrottos[] =
{
    // Mirage Forest, behind the Power Tree: the Faraway Forest, where Mew lives. Opens once Faba is beaten (G16).
    {MAP_HOLON_MIRAGE_FOREST_EAST, 22, 0, 23, 0, MAP_HOLON_FARAWAY_FOREST, 22, 38, FLAG_HOLON_FABA_DEFEATED, NULL},
    // The Tosa Reserve's glades (dev_scripts/tosa_routes/grottos.py), most of them in the woods behind a field move
    {MAP_SOUTH_TOSA_RESERVE2, 79, 3, 80, 3, MAP_SOUTH_TOSA_RESERVE2_GROTTO, 10, 19, 0, NULL, SPECIES_EEVEE, 20, FLAG_CAUGHT_GROTTO_EEVEE},
    {MAP_NORTH_TOSA_RESERVE, 30, 61, 31, 61, MAP_NORTH_TOSA_RESERVE_GROTTO, 10, 19, 0, NULL, SPECIES_RIOLU, 28, FLAG_CAUGHT_GROTTO_RIOLU},
    {MAP_SOUTH_TOSA_RESERVE3, 57, 55, 58, 55, MAP_SOUTH_TOSA_RESERVE3_GROTTO, 10, 19, 0, NULL, SPECIES_ABSOL, 32, FLAG_CAUGHT_GROTTO_ABSOL},
    {MAP_EAST_TOSA_RESERVE, 83, 3, 84, 3, MAP_EAST_TOSA_RESERVE_GROTTO, 10, 19, 0, NULL, SPECIES_LARVITAR, 32, FLAG_CAUGHT_GROTTO_LARVITAR},
    {MAP_EAST_TOSA_RESERVE2, 55, 29, 56, 29, MAP_EAST_TOSA_RESERVE2_GROTTO, 10, 19, 0, NULL, SPECIES_HAWLUCHA, 30, FLAG_CAUGHT_GROTTO_HAWLUCHA},
    {MAP_EAST_TOSA_RESERVE3, 39, 31, 40, 31, MAP_EAST_TOSA_RESERVE3_GROTTO, 10, 19, 0, NULL, SPECIES_SLIGGOO, 40, FLAG_CAUGHT_GROTTO_SLIGGOO},
    // Moongrove Marsh: three groves in the willows (dev_scripts/moongrove_marsh), always open
    {MAP_MOONGROVE_MARSH, 40, 29, 41, 29, MAP_MOONGROVE_MARSH_SPRING_GROVE, 9, 13, 0, NULL},
    {MAP_MOONGROVE_MARSH, 20, 54, 21, 54, MAP_MOONGROVE_MARSH_WRECK_GROVE, 9, 13, 0, NULL},
    {MAP_MOONGROVE_MARSH, 52, 9, 53, 9, MAP_MOONGROVE_MARSH_HOLLOW_GROVE, 9, 13, 0, NULL},
};

static EWRAM_DATA u8 sCurrentGrotto = 0;

static const struct HiddenGrotto *FindGrotto(s32 x, s32 y)
{
    u32 i;
    u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    for (i = 0; i < ARRAY_COUNT(sHiddenGrottos); i++)
    {
        const struct HiddenGrotto *g = &sHiddenGrottos[i];
        if (g->map == here && x >= g->x0 && x <= g->x1 && y >= g->y0 && y <= g->y1)
        {
            sCurrentGrotto = i;
            return g;
        }
    }
    return NULL;
}

// field_control_avatar.c, for a MB_HIDDEN_GROTTO square in front of the player (map coordinates, with MAP_OFFSET)
const u8 *HiddenGrotto_GetInteractedScript(s32 x, s32 y)
{
    const struct HiddenGrotto *g = FindGrotto(x, y);

    if (g == NULL || (g->flag != 0 && !FlagGet(g->flag)))
        return NULL;
    return EventScript_HiddenGrotto;
}

// special: the grotto's question into gStringVar4
void HiddenGrotto_BufferText(void)
{
    const struct HiddenGrotto *g = &sHiddenGrottos[sCurrentGrotto];
    StringExpandPlaceholders(gStringVar4, g->text != NULL ? g->text : sText_HiddenGrotto_Default);
}

// special: through the grotto (on foot or on a bike, as you were)
void HiddenGrotto_Warp(void)
{
    const struct HiddenGrotto *g = &sHiddenGrottos[sCurrentGrotto];
    SetWarpDestination(g->destMap >> 8, g->destMap & 0xFF, WARP_ID_NONE, g->destX, g->destY);
    DoDiveWarp();
    StoreInitialPlayerAvatarState();
}

// The grotto whose glade the player is standing in
static const struct HiddenGrotto *FindGlade(void)
{
    u32 i;
    u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;

    for (i = 0; i < ARRAY_COUNT(sHiddenGrottos); i++)
        if (sHiddenGrottos[i].destMap == here)
            return &sHiddenGrottos[i];
    return NULL;
}

// special: the glade's Pokemon into VAR_0x8004 (species) and VAR_0x8005 (level); VAR_RESULT is TRUE once it has been caught
void HiddenGrotto_BufferPokemon(void)
{
    const struct HiddenGrotto *g = FindGlade();

    gSpecialVar_Result = TRUE;
    if (g == NULL || g->species == SPECIES_NONE)
        return;
    gSpecialVar_0x8004 = g->species;
    gSpecialVar_0x8005 = g->level;
    gSpecialVar_Result = FlagGet(g->caughtFlag);
}

// special: it has been caught
void HiddenGrotto_SetCaught(void)
{
    const struct HiddenGrotto *g = FindGlade();

    if (g != NULL && g->caughtFlag != 0)
        FlagSet(g->caughtFlag);
}

// special: back out in front of the two trees
void HiddenGrotto_WarpOut(void)
{
    const struct HiddenGrotto *g = FindGlade();

    if (g == NULL)
        return;
    SetWarpDestination(g->map >> 8, g->map & 0xFF, WARP_ID_NONE, g->x0, g->y1 + 1);
    DoDiveWarp();
    StoreInitialPlayerAvatarState();
}
