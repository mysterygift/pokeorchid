#ifndef GUARD_ALLOTMENT_SCREENS_H
#define GUARD_ALLOTMENT_SCREENS_H

// callnative, then waitstate
void Allotment_OpenScreen(void);

u32 Allotment_CreateGoodIcon(u32 good, u16 tag, s16 x, s16 y);
const u8 *Allotment_GetGoodLine(u32 good);

#endif // GUARD_ALLOTMENT_SCREENS_H
