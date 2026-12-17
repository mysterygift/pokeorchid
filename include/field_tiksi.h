#ifndef GUARD_FIELD_TIKSI_H
#define GUARD_FIELD_TIKSI_H

// Tiksi: maps on gTileset_General_Tiksi
bool32 IsTiksiOverworld(void);
const struct SpritePalette *Tiksi_GetFieldEffectPalette(const struct SpritePalette *palette);

// Gavani Path's crystal walls (specials)
void GavaniPath_SetCrystals(void);
void GavaniPath_TouchCrystal(void);

#endif // GUARD_FIELD_TIKSI_H
