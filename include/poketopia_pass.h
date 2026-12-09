#ifndef GUARD_POKETOPIA_PASS_H
#define GUARD_POKETOPIA_PASS_H

#include "constants/vars.h"

// Stamps seen on the STAMPS page (bit f = silver, bit 8 + f = gold, f = facility in the pass order): an earned
// stamp you haven't seen lands on the page the next time you open it. Reuses an unused vanilla var.
#define VAR_PASS_STAMPS_SEEN VAR_EVER_GRANDE_CITY_STATE

// Pokétopia Pass: the passport book that replaces the Frontier Pass (shown while FLAG_SYS_FRONTIER_PASS is set).
void ShowPoketopiaPass(void (*exitCallback)(void));
void CB2_ReturnToPoketopiaPass(void);

#endif // GUARD_POKETOPIA_PASS_H
