#ifndef GUARD_HIDDEN_GROTTO_H
#define GUARD_HIDDEN_GROTTO_H

// Orchid G18: Hidden Grottos. A darker seam between two trees (metatile behaviour MB_HIDDEN_GROTTO); press A facing it and you're asked
// whether to press through, and YES takes you to another map. Each grotto is one row of sHiddenGrottos (src/hidden_grotto.c).
const u8 *HiddenGrotto_GetInteractedScript(s32 x, s32 y);
void HiddenGrotto_BufferText(void);
void HiddenGrotto_Warp(void);
void HiddenGrotto_BufferPokemon(void);
void HiddenGrotto_SetCaught(void);
void HiddenGrotto_WarpOut(void);

#endif // GUARD_HIDDEN_GROTTO_H
