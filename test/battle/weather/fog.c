#include "global.h"
#include "field_weather.h"
#include "test/battle.h"
#include "constants/weather.h"

// Orchid: overworld fog starts Fog in battle, which stops other Pokémon lowering stats, like Mist.

SINGLE_BATTLE_TEST("Fog starts from the overworld fog")
{
    gWeatherPtr->currWeather = WEATHER_FOG_HORIZONTAL;
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        MESSAGE("The fog is deep…");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FOG_CONTINUES);
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_FOG);
        gWeatherPtr->currWeather = WEATHER_NONE;
    }
}

SINGLE_BATTLE_TEST("Fog stops other Pokémon lowering stats")
{
    gWeatherPtr->currWeather = WEATHER_FOG_HORIZONTAL;
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_GROWL) == EFFECT_STAT_CHANGE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_GROWL); }
    } SCENE {
        MESSAGE("Wobbuffet is shielded by the fog!");
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        gWeatherPtr->currWeather = WEATHER_NONE;
    }
}

SINGLE_BATTLE_TEST("Fog does not stop a Pokémon lowering its own stats")
{
    gWeatherPtr->currWeather = WEATHER_FOG_HORIZONTAL;
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SUPERPOWER); }
    } SCENE {
        NOT MESSAGE("Wobbuffet is shielded by the fog!");
    } THEN {
        EXPECT_LT(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        gWeatherPtr->currWeather = WEATHER_NONE;
    }
}

SINGLE_BATTLE_TEST("Fog does not stop stats being lowered while Air Lock is out")
{
    gWeatherPtr->currWeather = WEATHER_FOG_HORIZONTAL;
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_RAYQUAZA) { Ability(ABILITY_AIR_LOCK); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_GROWL); }
    } SCENE {
        NOT MESSAGE("Wobbuffet is shielded by the fog!");
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 1);
        gWeatherPtr->currWeather = WEATHER_NONE;
    }
}

SINGLE_BATTLE_TEST("Fog is blown away by Tailwind")
{
    gWeatherPtr->currWeather = WEATHER_FOG_HORIZONTAL;
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_PIDGEOT);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TAILWIND); }
        TURN { MOVE(opponent, MOVE_GROWL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TAILWIND, opponent);
        MESSAGE("The fog lifted.");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_GROWL, opponent);
        MESSAGE("Wobbuffet's Attack fell!");
    } THEN {
        EXPECT(!(gBattleWeather & B_WEATHER_FOG));
        gWeatherPtr->currWeather = WEATHER_NONE;
    }
}

SINGLE_BATTLE_TEST("Humidify starts Fog for 5 turns")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_HUMIDIFY) == EFFECT_WEATHER);
        ASSUME(GetMoveWeatherType(MOVE_HUMIDIFY) == BATTLE_WEATHER_FOG);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_HUMIDIFY); }
        TURN { }
        TURN { }
        TURN { }
        TURN { }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HUMIDIFY, player);
        MESSAGE("Fog crept up as thick as soup!");
        MESSAGE("The fog is deep…");
        MESSAGE("The fog is deep…");
        MESSAGE("The fog is deep…");
        MESSAGE("The fog is deep…");
        MESSAGE("The fog lifted.");
    } THEN {
        EXPECT(!(gBattleWeather & B_WEATHER_FOG));
    }
}

SINGLE_BATTLE_TEST("Humidify's Fog stops other Pokémon lowering stats")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(5); }
    } WHEN {
        TURN { MOVE(player, MOVE_HUMIDIFY); MOVE(opponent, MOVE_GROWL); }
    } SCENE {
        MESSAGE("Fog crept up as thick as soup!");
        MESSAGE("Wobbuffet is shielded by the fog!");
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Humidify's Fog is replaced by other weather")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(5); }
    } WHEN {
        TURN { MOVE(player, MOVE_HUMIDIFY); MOVE(opponent, MOVE_SUNNY_DAY); }
    } SCENE {
        MESSAGE("Fog crept up as thick as soup!");
        MESSAGE("The sunlight turned harsh!");
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_SUN);
        EXPECT(!(gBattleWeather & B_WEATHER_FOG));
    }
}
