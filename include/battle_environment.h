#ifndef GUARD_BATTLE_ENVIRONMENT_H
#define GUARD_BATTLE_ENVIRONMENT_H

#include "constants/battle.h"
#include "battle_bg.h"
#include "task.h"

struct BattleEnvironment
{
    u8 name[26];
    u16 naturePower;
    const void *secretPowerAnimation;
    u16 secretPowerEffect;
    enum Type camouflageType;
    u16 camouflageBlend;
    struct BattleBackgroundEntry entry;
    struct BattleBackground background;
    const void *palette;
    const void *paletteNight; // Orchid: used at night when set (same tiles, night colours)
    TaskFunc battleIntroSlide;
};

extern const struct BattleEnvironment gBattleEnvironmentInfo[BATTLE_ENVIRONMENT_COUNT];

// Orchid: a place's own battle background (src/data/battle_backdrops.h). Graphics only.
struct BattleBackdrop
{
    const u32 *tileset;
    const u32 *tilemap;
    const u16 *palette;
    const u16 *paletteNight; // same tiles, night colours
};

#endif // GUARD_BATTLE_ENVIRONMENT_H
