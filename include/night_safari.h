#ifndef GUARD_NIGHT_SAFARI_H
#define GUARD_NIGHT_SAFARI_H

// Orchid: the Night Safari's berry feeders (src/night_safari.c)
#define NIGHT_SAFARI_FEEDER_COUNT 8

struct WildPokemon;

void NightSafari_ClearFeeders(void);
void NightSafari_DrawFeeders(void);
void NightSafari_GetFeederInFront(void);
void NightSafari_StockFeeder(void);
u32 NightSafari_EncounterRate(u32 rate);
bool32 NightSafari_ChooseMon(const struct WildPokemon *mons, u32 count, u16 *species, u8 *level);

#endif // GUARD_NIGHT_SAFARI_H
