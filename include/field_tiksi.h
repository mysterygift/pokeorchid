#ifndef GUARD_FIELD_TIKSI_H
#define GUARD_FIELD_TIKSI_H

// Tiksi: maps on gTileset_General_Tiksi
bool32 IsTiksiOverworld(void);
const struct SpritePalette *Tiksi_GetFieldEffectPalette(const struct SpritePalette *palette);

// Gavani Path's crystal walls (specials)
void GavaniPath_SetCrystals(void);
void GavaniPath_TouchCrystal(void);

// Ferrum Shrine's iron boulders (specials)
void FerrumShrine_PushBoulder(void);
void FerrumShrine_FillChasms(void);
void FerrumShrine_KeepBridge(void);
u16 FerrumShrine_GetBridge(void);

// Regolis Shrine's sand. The first three are specials
void RegolisShrine_SetSand(void);
void RegolisShrine_LetSandRunOut(void);
bool8 RegolisShrine_HasSandRunOut(void);
bool32 RegolisShrine_StopsBoulder(s32 x, s32 y);
void RegolisShrine_BoulderPushed(struct ObjectEvent *boulder);

// Frigo Cave's thin ice
void FrigoCave_SetIce(void); // a special
void FrigoCaveIcePerStepCallback(u8 taskId);

#endif // GUARD_FIELD_TIKSI_H
