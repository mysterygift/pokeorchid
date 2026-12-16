#include "global.h"
#include "field_player_avatar.h"
#include "field_tiksi.h"
#include "fieldmap.h"
#include "sprite.h"
#include "tilesets.h"
#include "constants/field_effects.h"

// Tiksi's grass is dry (gTileset_General_Tiksi), so on its maps the grass rustle, long grass, etc. load a dry copy of the second general
// field-effect OBJ palette: gold, or brown when the player stands on gTileset_Tiksi's northern sand. The first palette holds no greens. Same
// tag, so everything that looks a palette up by tag keeps working.
static const u16 sFieldEffectPal_Tiksi1[] = INCGFX_U16("graphics/field_effects/palettes/general_1_tiksi.pal", ".gbapal");
static const u16 sFieldEffectPal_TiksiSand1[] = INCGFX_U16("graphics/field_effects/palettes/general_1_tiksi_sand.pal", ".gbapal");
static const struct SpritePalette sSpritePalette_TiksiFieldEffect1 = {sFieldEffectPal_Tiksi1, FLDEFF_PAL_TAG_GENERAL_1};
static const struct SpritePalette sSpritePalette_TiksiSandFieldEffect1 = {sFieldEffectPal_TiksiSand1, FLDEFF_PAL_TAG_GENERAL_1};

bool32 IsTiksiOverworld(void)
{
    return gMapHeader.mapLayout != NULL && gMapHeader.mapLayout->primaryTileset == &gTileset_General_Tiksi;
}

const struct SpritePalette *Tiksi_GetFieldEffectPalette(const struct SpritePalette *palette)
{
    s16 x, y;

    if (palette->tag != FLDEFF_PAL_TAG_GENERAL_1 || !IsTiksiOverworld())
        return palette;
    PlayerGetDestCoords(&x, &y);
    if (gMapHeader.mapLayout->secondaryTileset == &gTileset_Tiksi && MapGridGetMetatileIdAt(x, y) >= NUM_METATILES_IN_PRIMARY)
        return &sSpritePalette_TiksiSandFieldEffect1;
    return &sSpritePalette_TiksiFieldEffect1;
}
