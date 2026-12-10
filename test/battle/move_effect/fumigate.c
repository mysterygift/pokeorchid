#include "global.h"
#include "test/battle.h"

// Orchid: Fumigate starts Thick Smog for 5 turns, poisons the target and lowers its accuracy by 1.
// Poison-type users keep the end-of-turn smog poisoning out of the way.

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_FUMIGATE) == EFFECT_FUMIGATE);
    ASSUME(GetMoveType(MOVE_FUMIGATE) == TYPE_POISON);
}

SINGLE_BATTLE_TEST("Fumigate starts Thick Smog, poisons the target and lowers its accuracy by 1")
{
    GIVEN {
        PLAYER(SPECIES_GRIMER);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_FUMIGATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FUMIGATE, player);
        MESSAGE("A thick, toxic smog rolled in!");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponent);
        MESSAGE("The opposing Wobbuffet's accuracy fell!");
        MESSAGE("The opposing Wobbuffet was poisoned!");
        MESSAGE("The toxic smog lingers…");
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_THICK_SMOG);
        EXPECT_EQ(opponent->statStages[STAT_ACC], DEFAULT_STAT_STAGE - 1);
        EXPECT(opponent->status1 & STATUS1_POISON);
    }
}

SINGLE_BATTLE_TEST("Fumigate's Thick Smog lasts 5 turns")
{
    GIVEN {
        PLAYER(SPECIES_GRIMER);
        OPPONENT(SPECIES_SKARMORY);
    } WHEN {
        TURN { MOVE(player, MOVE_FUMIGATE); }
        TURN { }
        TURN { }
        TURN { }
        TURN { }
    } SCENE {
        MESSAGE("A thick, toxic smog rolled in!");
        MESSAGE("The toxic smog lingers…");
        MESSAGE("The toxic smog lingers…");
        MESSAGE("The toxic smog lingers…");
        MESSAGE("The toxic smog lingers…");
        MESSAGE("The smog cleared.");
    } THEN {
        EXPECT(!(gBattleWeather & B_WEATHER_THICK_SMOG));
    }
}

SINGLE_BATTLE_TEST("Fumigate still lowers accuracy when the target cannot be poisoned")
{
    GIVEN {
        PLAYER(SPECIES_GRIMER);
        OPPONENT(SPECIES_MAGNEMITE);
    } WHEN {
        TURN { MOVE(player, MOVE_FUMIGATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FUMIGATE, player);
        MESSAGE("A thick, toxic smog rolled in!");
        MESSAGE("The opposing Magnemite's accuracy fell!");
        NOT STATUS_ICON(opponent, poison: TRUE);
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ACC], DEFAULT_STAT_STAGE - 1);
    }
}

SINGLE_BATTLE_TEST("Fumigate still poisons and lowers accuracy while Thick Smog is already up")
{
    GIVEN {
        PLAYER(SPECIES_GRIMER);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_FUMIGATE); }
        TURN { MOVE(player, MOVE_FUMIGATE); SWITCH(opponent, 1); }
    } SCENE {
        MESSAGE("A thick, toxic smog rolled in!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FUMIGATE, player);
        NOT MESSAGE("A thick, toxic smog rolled in!");
        MESSAGE("The opposing Wynaut's accuracy fell!");
        MESSAGE("The opposing Wynaut was poisoned!");
    }
}

SINGLE_BATTLE_TEST("Fumigate's Thick Smog is replaced by other weather")
{
    GIVEN {
        PLAYER(SPECIES_GRIMER);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_FUMIGATE); MOVE(opponent, MOVE_RAIN_DANCE); }
    } SCENE {
        MESSAGE("A thick, toxic smog rolled in!");
        MESSAGE("It started to rain!");
        NOT MESSAGE("The toxic smog lingers…");
    } THEN {
        EXPECT(gBattleWeather & B_WEATHER_RAIN);
        EXPECT(!(gBattleWeather & B_WEATHER_THICK_SMOG));
    }
}

SINGLE_BATTLE_TEST("Fumigate's Thick Smog does not poison anyone while Air Lock is out")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_RAYQUAZA) { Ability(ABILITY_AIR_LOCK); }
    } WHEN {
        TURN { MOVE(player, MOVE_FUMIGATE); }
    } SCENE {
        MESSAGE("A thick, toxic smog rolled in!");
        NONE_OF {
            MESSAGE("Wobbuffet was poisoned by the smog!");
        }
    } THEN {
        EXPECT(!(player->status1 & STATUS1_POISON));
    }
}

SINGLE_BATTLE_TEST("Fumigate's Thick Smog is blown away by Tailwind")
{
    GIVEN {
        PLAYER(SPECIES_GRIMER);
        OPPONENT(SPECIES_PIDGEOT);
    } WHEN {
        TURN { MOVE(player, MOVE_FUMIGATE); MOVE(opponent, MOVE_TAILWIND); }
    } SCENE {
        MESSAGE("A thick, toxic smog rolled in!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TAILWIND, opponent);
        MESSAGE("The smog cleared.");
    } THEN {
        EXPECT(!(gBattleWeather & B_WEATHER_THICK_SMOG));
    }
}

SINGLE_BATTLE_TEST("Fumigate's Thick Smog is cleared by Defog")
{
    GIVEN {
        PLAYER(SPECIES_GRIMER);
        OPPONENT(SPECIES_PIDGEOT);
    } WHEN {
        TURN { MOVE(player, MOVE_FUMIGATE); MOVE(opponent, MOVE_DEFOG); }
    } SCENE {
        MESSAGE("A thick, toxic smog rolled in!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DEFOG, opponent);
        MESSAGE("The smog cleared.");
    } THEN {
        EXPECT(!(gBattleWeather & B_WEATHER_THICK_SMOG));
    }
}
