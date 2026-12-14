#include "global.h"
#include "field_snow.h"
#include "fieldmap.h"
#include "sprite.h"
#include "tilesets.h"
#include "constants/field_effects.h"

// Orchid snow: on maps whose primary is gTileset_General_Snow (or that carry its terrain in gTileset_KantuPeak), grass rustles, long grass, footprints, etc. load
// snowy copies of the two general field-effect OBJ palettes (dev_scripts/snow_tileset/general_snow.py writes
// them). Same tags, so everything that looks a palette up by tag keeps working.
static const u16 sFieldEffectPal_Snow0[] = INCGFX_U16("graphics/field_effects/palettes/general_0_snow.pal", ".gbapal");
static const u16 sFieldEffectPal_Snow1[] = INCGFX_U16("graphics/field_effects/palettes/general_1_snow.pal", ".gbapal");
static const struct SpritePalette sSpritePalette_SnowFieldEffect0 = {sFieldEffectPal_Snow0, FLDEFF_PAL_TAG_GENERAL_0};
static const struct SpritePalette sSpritePalette_SnowFieldEffect1 = {sFieldEffectPal_Snow1, FLDEFF_PAL_TAG_GENERAL_1};

bool32 IsSnowOverworld(void)
{
    return gMapHeader.mapLayout != NULL
        && (gMapHeader.mapLayout->primaryTileset == &gTileset_General_Snow
         || gMapHeader.mapLayout->secondaryTileset == &gTileset_KantuPeak);
}

const struct SpritePalette *Snow_GetFieldEffectPalette(const struct SpritePalette *palette)
{
    if (!IsSnowOverworld())
        return palette;
    if (palette->tag == FLDEFF_PAL_TAG_GENERAL_0)
        return &sSpritePalette_SnowFieldEffect0;
    if (palette->tag == FLDEFF_PAL_TAG_GENERAL_1)
        return &sSpritePalette_SnowFieldEffect1;
    return palette;
}
