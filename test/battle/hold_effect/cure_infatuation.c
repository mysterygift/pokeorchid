#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(gItemsInfo[ITEM_EGGANT_BERRY].holdEffect == HOLD_EFFECT_CURE_INFATUATION);
    ASSUME(GetItemPocket(ITEM_EGGANT_BERRY) == POCKET_BERRIES);
}

SINGLE_BATTLE_TEST("Eggant Berry cures infatuation and is used up")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_ATTRACT) == EFFECT_ATTRACT);
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_EGGANT_BERRY); Gender(MON_MALE); }
        OPPONENT(SPECIES_WOBBUFFET) { Gender(MON_FEMALE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_ATTRACT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ATTRACT, opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_EFFECT, player);
        MESSAGE("Wobbuffet cured its infatuation status using its Eggant Berry!");
    } THEN {
        EXPECT(player->volatiles.infatuation == 0);
        EXPECT_EQ(player->item, ITEM_NONE);
    }
}

SINGLE_BATTLE_TEST("Eggant Berry doesn't cure Taunt")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_TAUNT) == EFFECT_TAUNT);
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_EGGANT_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TAUNT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TAUNT, opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_EFFECT, player);
    } THEN {
        EXPECT_EQ(player->item, ITEM_EGGANT_BERRY);
    }
}

SINGLE_BATTLE_TEST("Eggant Berry can't be taken by Thief or Covet")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_THIEF) == EFFECT_STEAL_ITEM);
        ASSUME(GetMoveEffect(MOVE_COVET) == EFFECT_STEAL_ITEM);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_EGGANT_BERRY); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        EXPECT_EQ(opponent->item, ITEM_EGGANT_BERRY);
    }
}

SINGLE_BATTLE_TEST("Eggant Berry can't be swapped by Trick, whoever holds it")
{
    enum Item mine, theirs;
    PARAMETRIZE { mine = ITEM_POTION;       theirs = ITEM_EGGANT_BERRY; }
    PARAMETRIZE { mine = ITEM_EGGANT_BERRY; theirs = ITEM_POTION; }
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_TRICK) == EFFECT_TRICK);
        PLAYER(SPECIES_WOBBUFFET) { Item(mine); }
        OPPONENT(SPECIES_WOBBUFFET) { Item(theirs); }
    } WHEN {
        TURN { MOVE(player, MOVE_TRICK); }
    } SCENE {
        MESSAGE("But it failed!");
    } THEN {
        EXPECT_EQ(player->item, mine);
        EXPECT_EQ(opponent->item, theirs);
    }
}

SINGLE_BATTLE_TEST("Eggant Berry can still be knocked off")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_KNOCK_OFF) == EFFECT_KNOCK_OFF);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_EGGANT_BERRY); }
    } WHEN {
        TURN { MOVE(player, MOVE_KNOCK_OFF); }
    } THEN {
        EXPECT_EQ(opponent->item, ITEM_NONE);
    }
}
