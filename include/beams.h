#ifndef GUARD_BEAMS_H
#define GUARD_BEAMS_H

#include "constants/global.h"

struct ObjectEvent;

// where a bridge crosses a path, its deck cells are at this elevation and the cells over the path at 15 (src/beams.c)
#define BEAM_DECK_ELEVATION 4

bool32 IsPlayerOnBeam(void);
bool32 Beams_UpdateWind(void);
bool32 Beams_TryStandOnBeam(enum Direction direction, u16 heldKeys);
bool32 Beams_TryWalkOnBeam(enum Direction direction);
bool32 Beams_IsPassingUnder(const struct ObjectEvent *objectEvent, s16 x, s16 y);

#endif // GUARD_BEAMS_H
