#include "global.h"
#include "main.h"
#include "overworld.h"
#include "poketopia_pass.h"
#include "trainer_card.h"

// Orchid: the Permit desk at Changu City Hall looks over the player's Permit or Pass (data/maps/ChanguCity_CityHall_1F).
// The script fades to black, calls one of these and waits; the field comes back where it left off.
void CityHall_ShowPermit(void)
{
    ShowPlayerTrainerCard(CB2_ReturnToFieldContinueScript);
}

void CityHall_ShowPass(void)
{
    ShowPoketopiaPass(CB2_ReturnToFieldContinueScript);
}
