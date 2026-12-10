#include "global.h"
#include "field_weather.h"
#include "test/battle.h"
#include "constants/weather.h"

// Orchid: overworld snow (light or heavy) starts Gen 9 Snow in battle (Ice types get 1.5x Defense, nobody takes chip damage).

ASSUMPTIONS
{
    ASSUME(B_OVERWORLD_SNOW >= GEN_9);
    ASSUME(GetSpeciesType(SPECIES_WOBBUFFET, 0) != TYPE_ICE && GetSpeciesType(SPECIES_WOBBUFFET, 1) != TYPE_ICE);
    ASSUME(GetSpeciesType(SPECIES_GLALIE, 0) == TYPE_ICE || GetSpeciesType(SPECIES_GLALIE, 1) == TYPE_ICE);
    ASSUME(GetMoveCategory(MOVE_SCRATCH) == DAMAGE_CATEGORY_PHYSICAL);
}

SINGLE_BATTLE_TEST("Snow starts from the overworld snow")
{
    gWeatherPtr->currWeather = WEATHER_SNOW;
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        MESSAGE("It's snowing!");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_SNOW_CONTINUES);
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_SNOW);
        EXPECT(!(gBattleWeather & B_WEATHER_HAIL));
        gWeatherPtr->currWeather = WEATHER_NONE;
    }
}

SINGLE_BATTLE_TEST("Snow starts from the heavy overworld snow too")
{
    gWeatherPtr->currWeather = WEATHER_SNOW_HEAVY;
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        MESSAGE("It's snowing!");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_SNOW_CONTINUES);
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_SNOW);
        gWeatherPtr->currWeather = WEATHER_NONE;
    }
}

SINGLE_BATTLE_TEST("Overworld snow does not damage Pokémon at the end of the turn")
{
    gWeatherPtr->currWeather = WEATHER_SNOW;
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
        TURN { }
    } SCENE {
        NONE_OF {
            HP_BAR(player);
            HP_BAR(opponent);
        }
    } THEN {
        EXPECT_EQ(player->hp, player->maxHP);
        EXPECT_EQ(opponent->hp, opponent->maxHP);
        gWeatherPtr->currWeather = WEATHER_NONE;
    }
}

SINGLE_BATTLE_TEST("Overworld snow multiplies the defense of Ice-types by 1.5x", s16 damage)
{
    u32 weather;
    PARAMETRIZE { weather = WEATHER_SNOW; }
    PARAMETRIZE { weather = WEATHER_NONE; }
    gWeatherPtr->currWeather = weather;
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_GLALIE);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } THEN {
        gWeatherPtr->currWeather = WEATHER_NONE;
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Overworld snow does not run out after five turns")
{
    gWeatherPtr->currWeather = WEATHER_SNOW;
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
        TURN { }
        TURN { }
        TURN { }
        TURN { }
        TURN { }
    } SCENE {
        NOT MESSAGE("The snow stopped.");
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_SNOW);
        gWeatherPtr->currWeather = WEATHER_NONE;
    }
}

SINGLE_BATTLE_TEST("Blizzard can't miss in overworld snow")
{
    PASSES_RANDOMLY(100, 100, RNG_ACCURACY);
    gWeatherPtr->currWeather = WEATHER_SNOW;
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_BLIZZARD) == 70);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_BLIZZARD); }
    } SCENE {
        NOT MESSAGE("The opposing Wobbuffet avoided the attack!");
    } THEN {
        gWeatherPtr->currWeather = WEATHER_NONE;
    }
}
