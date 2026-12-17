#ifndef GUARD_BEAMS_H
#define GUARD_BEAMS_H

#include "constants/global.h"

bool32 IsPlayerOnBeam(void);
bool32 Beams_UpdateWind(void);
bool32 Beams_TryStandOnBeam(enum Direction direction, u16 heldKeys);
bool32 Beams_TryWalkOnBeam(enum Direction direction);

#endif // GUARD_BEAMS_H
