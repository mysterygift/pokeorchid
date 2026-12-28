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

// Orchid G18: Hidden Grottos (dev_scripts/g18_mew). A grotto is drawn as a slightly darker seam between two trees: its squares use a
// metatile with behaviour MB_HIDDEN_GROTTO and stay solid. Pressing A while facing one runs EventScript_HiddenGrotto
// (data/scripts/hidden_grotto.inc), which shows the row's text, asks YES / NO, and on YES warps to the row's map and square.
// To add a grotto: give its squares a MB_HIDDEN_GROTTO metatile and add a row here.

struct HiddenGrotto
{
    u16 map;                // MAP_* of the grotto
    s8 x0, y0, x1, y1;      // the squares that open it (a span; a single square has x0 == x1, y0 == y1)
    u16 destMap;            // MAP_* you arrive on
    s8 destX, destY;        // where you arrive (facing south, as after any warp, unless the map's ON_WARP_INTO_MAP turns you)
    u16 flag;               // must be set before the grotto opens (0: always open); until then A does nothing, as at any tree
    const u8 *text;         // NULL: the default question
};

static const u8 sText_HiddenGrotto_Default[] = _("There's a pathway between the two trees…\nshould you press through it?");

static const struct HiddenGrotto sHiddenGrottos[] =
{
    // Mirage Forest, behind the Power Tree: the Faraway Forest, where Mew lives. Opens once Faba is beaten (G16).
    {MAP_HOLON_MIRAGE_FOREST_EAST, 22, 0, 23, 0, MAP_HOLON_FARAWAY_FOREST, 22, 38, FLAG_HOLON_FABA_DEFEATED, NULL},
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
