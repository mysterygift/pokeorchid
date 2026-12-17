#ifndef GUARD_RIBBON_SYNDICATE_H
#define GUARD_RIBBON_SYNDICATE_H

#include "constants/ribbon_syndicate.h"

u32 Ribbons_CountKinds(u32 held);
void Ribbons_AddTo(u32 *held, u32 more);
u8 *Ribbons_WriteList(u8 *dest, u32 held);

// callnative
void Syndicate_LookAtMon(void);
void Syndicate_HasRibbon(void);
void Syndicate_GiveRibbon(void);
void Syndicate_ReadRibbons(void);
void Syndicate_Treat(void);
void Syndicate_CountCollection(void);

#endif // GUARD_RIBBON_SYNDICATE_H
