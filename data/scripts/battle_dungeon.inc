BattleDungeon_EventScript_Stairs::
# 8 "data/scripts/battle_dungeon.pory"
	lockall
# 9 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_IsGuardedStairs
# 10 "data/scripts/battle_dungeon.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleDungeon_EventScript_Stairs_2
BattleDungeon_EventScript_Stairs_1:
# 17 "data/scripts/battle_dungeon.pory"
	call BattleDungeon_EventScript_PickRelic
# 18 "data/scripts/battle_dungeon.pory"
	closemessage
# 19 "data/scripts/battle_dungeon.pory"
	call BattleFrontier_EventScript_IncrementWinStreak
# 20 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_NextFloor
# 21 "data/scripts/battle_dungeon.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleDungeon_EventScript_Stairs_5
# 26 "data/scripts/battle_dungeon.pory"
	pyramid_seedfloor
# 27 "data/scripts/battle_dungeon.pory"
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, 0
# 28 "data/scripts/battle_dungeon.pory"
	setvar VAR_RESULT, 0
# 29 "data/scripts/battle_dungeon.pory"
	warp MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR, 1, 1
# 30 "data/scripts/battle_dungeon.pory"
	waitstate
	end

BattleDungeon_EventScript_Stairs_2:
# 11 "data/scripts/battle_dungeon.pory"
	call BattleDungeon_EventScript_Guardian
# 12 "data/scripts/battle_dungeon.pory"
	compare VAR_RESULT, TRUE
	goto_if_ne BattleDungeon_EventScript_Stairs_7
	goto BattleDungeon_EventScript_Stairs_1

BattleDungeon_EventScript_Stairs_5:
# 22 "data/scripts/battle_dungeon.pory"
	warp MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_TOP, 17, 17
# 23 "data/scripts/battle_dungeon.pory"
	waitstate
	end

BattleDungeon_EventScript_Stairs_7:
# 13 "data/scripts/battle_dungeon.pory"
	releaseall
	end


BattleDungeon_EventScript_Guardian::
# 36 "data/scripts/battle_dungeon.pory"
	setwildbattle SPECIES_KECLEON, 50
# 37 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_SetupMiniboss
# 38 "data/scripts/battle_dungeon.pory"
	playse SE_M_NIGHTMARE
# 39 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_Guardian_Text_0
# 40 "data/scripts/battle_dungeon.pory"
	closemessage
# 41 "data/scripts/battle_dungeon.pory"
	dowildbattle
# 42 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_CheckMiniboss
# 43 "data/scripts/battle_dungeon.pory"
	compare VAR_RESULT, TRUE
	goto_if_ne BattleDungeon_EventScript_Guardian_2
# 47 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_Guardian_Text_2
# 48 "data/scripts/battle_dungeon.pory"
	setvar VAR_RESULT, TRUE
	return

BattleDungeon_EventScript_Guardian_2:
# 44 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_Guardian_Text_1
	return


BattleDungeon_EventScript_PickRelic::
# 53 "data/scripts/battle_dungeon.pory"
	setvar VAR_0x8004, 0
# 54 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_BufferRelicChoice
# 55 "data/scripts/battle_dungeon.pory"
	compare VAR_RESULT, 0
	goto_if_eq BattleDungeon_EventScript_PickRelic_2
# 58 "data/scripts/battle_dungeon.pory"
	message BattleDungeon_EventScript_PickRelic_Text_0
# 59 "data/scripts/battle_dungeon.pory"
	waitmessage
# 60 "data/scripts/battle_dungeon.pory"
	dynmultipush BattleDungeon_EventScript_PickRelic_Text_1, VAR_0x8005
# 61 "data/scripts/battle_dungeon.pory"
	setvar VAR_0x8004, 1
# 62 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_BufferRelicChoice
# 63 "data/scripts/battle_dungeon.pory"
	compare VAR_RESULT, 1
	goto_if_gt BattleDungeon_EventScript_PickRelic_5
BattleDungeon_EventScript_PickRelic_4:
# 66 "data/scripts/battle_dungeon.pory"
	setvar VAR_0x8004, 2
# 67 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_BufferRelicChoice
# 68 "data/scripts/battle_dungeon.pory"
	compare VAR_RESULT, 2
	goto_if_gt BattleDungeon_EventScript_PickRelic_8
BattleDungeon_EventScript_PickRelic_7:
# 71 "data/scripts/battle_dungeon.pory"
	dynmultistack 0, 0, TRUE, 3, FALSE, 0, NULL
# 72 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_TakeRelic
# 73 "data/scripts/battle_dungeon.pory"
	playfanfare MUS_OBTAIN_ITEM
# 74 "data/scripts/battle_dungeon.pory"
	message BattleDungeon_EventScript_PickRelic_Text_2
# 75 "data/scripts/battle_dungeon.pory"
	waitmessage
# 76 "data/scripts/battle_dungeon.pory"
	waitfanfare
# 77 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_PickRelic_Text_3
	return

BattleDungeon_EventScript_PickRelic_2:
	return

BattleDungeon_EventScript_PickRelic_5:
# 64 "data/scripts/battle_dungeon.pory"
	dynmultipush BattleDungeon_EventScript_PickRelic_Text_1, VAR_0x8005
	goto BattleDungeon_EventScript_PickRelic_4

BattleDungeon_EventScript_PickRelic_8:
# 69 "data/scripts/battle_dungeon.pory"
	dynmultipush BattleDungeon_EventScript_PickRelic_Text_1, VAR_0x8005
	goto BattleDungeon_EventScript_PickRelic_7


BattleDungeon_EventScript_AfterTrainerBattle::
# 85 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_AfterTrainerBattle
# 86 "data/scripts/battle_dungeon.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleDungeon_EventScript_AfterTrainerBattle_2
BattleDungeon_EventScript_AfterTrainerBattle_1:
	return

BattleDungeon_EventScript_AfterTrainerBattle_2:
# 87 "data/scripts/battle_dungeon.pory"
	playse SE_SHOP
# 88 "data/scripts/battle_dungeon.pory"
	message BattleDungeon_EventScript_AfterTrainerBattle_Text_0
# 89 "data/scripts/battle_dungeon.pory"
	waitmessage
# 90 "data/scripts/battle_dungeon.pory"
	waitbuttonpress
	goto BattleDungeon_EventScript_AfterTrainerBattle_1


BattleDungeon_EventScript_CursedBall::
# 97 "data/scripts/battle_dungeon.pory"
	playse SE_M_CONFUSE_RAY
# 98 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_CursedBall_Text_0
# 99 "data/scripts/battle_dungeon.pory"
	msgbox gStringVar4
# 100 "data/scripts/battle_dungeon.pory"
	pyramid_hideitem
# 101 "data/scripts/battle_dungeon.pory"
	removeobject VAR_LAST_TALKED
# 102 "data/scripts/battle_dungeon.pory"
	release
	end


BattleDungeon_EventScript_Nurse::
# 107 "data/scripts/battle_dungeon.pory"
	lock
# 108 "data/scripts/battle_dungeon.pory"
	faceplayer
# 109 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_Nurse
# 110 "data/scripts/battle_dungeon.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleDungeon_EventScript_Nurse_2
# 115 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_Nurse_Text_1
# 116 "data/scripts/battle_dungeon.pory"
	closemessage
# 117 "data/scripts/battle_dungeon.pory"
	playfanfare MUS_HEAL
# 118 "data/scripts/battle_dungeon.pory"
	waitfanfare
# 119 "data/scripts/battle_dungeon.pory"
	special HealPlayerParty
# 120 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_Nurse_Text_2
# 121 "data/scripts/battle_dungeon.pory"
	release
	end

BattleDungeon_EventScript_Nurse_2:
# 111 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_Nurse_Text_0
# 112 "data/scripts/battle_dungeon.pory"
	release
	end


BattleDungeon_EventScript_Kecleon::
# 128 "data/scripts/battle_dungeon.pory"
	lock
# 129 "data/scripts/battle_dungeon.pory"
	faceplayer
# 130 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_Kecleon_Text_0
# 131 "data/scripts/battle_dungeon.pory"
	goto BattleDungeon_EventScript_Shop
	return


BattleDungeon_EventScript_Shop::
# 135 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_BufferCoins
# 136 "data/scripts/battle_dungeon.pory"
	message BattleDungeon_EventScript_Shop_Text_0
# 137 "data/scripts/battle_dungeon.pory"
	waitmessage
# 138 "data/scripts/battle_dungeon.pory"
	setvar VAR_0x8004, 0
# 139 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_BufferShopOffer
# 140 "data/scripts/battle_dungeon.pory"
	dynmultipush BattleDungeon_EventScript_PickRelic_Text_1, 0
# 141 "data/scripts/battle_dungeon.pory"
	setvar VAR_0x8004, 1
# 142 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_BufferShopOffer
# 143 "data/scripts/battle_dungeon.pory"
	dynmultipush BattleDungeon_EventScript_PickRelic_Text_1, 1
# 144 "data/scripts/battle_dungeon.pory"
	setvar VAR_0x8004, 2
# 145 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_BufferShopOffer
# 146 "data/scripts/battle_dungeon.pory"
	dynmultipush BattleDungeon_EventScript_PickRelic_Text_1, 2
# 147 "data/scripts/battle_dungeon.pory"
	setvar VAR_0x8004, 3
# 148 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_BufferShopOffer
# 149 "data/scripts/battle_dungeon.pory"
	dynmultipush BattleDungeon_EventScript_PickRelic_Text_1, 3
# 150 "data/scripts/battle_dungeon.pory"
	dynmultipush BattleDungeon_EventScript_Shop_Text_1, 4
# 151 "data/scripts/battle_dungeon.pory"
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, NULL
# 152 "data/scripts/battle_dungeon.pory"
	compare VAR_RESULT, 4
	goto_if_ge BattleDungeon_EventScript_Shop_2
# 157 "data/scripts/battle_dungeon.pory"
	callnative OrchidDungeon_BuyShopOffer
# 158 "data/scripts/battle_dungeon.pory"
	switch VAR_RESULT
# 159 "data/scripts/battle_dungeon.pory"
	case 0, BattleDungeon_EventScript_Shop_6
# 162 "data/scripts/battle_dungeon.pory"
	case 1, BattleDungeon_EventScript_Shop_7
# 164 "data/scripts/battle_dungeon.pory"
	case 2, BattleDungeon_EventScript_Shop_8
# 167 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_Shop_Text_6
BattleDungeon_EventScript_Shop_4:
# 169 "data/scripts/battle_dungeon.pory"
	goto BattleDungeon_EventScript_Shop
	return

BattleDungeon_EventScript_Shop_2:
# 153 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_Shop_Text_2
# 154 "data/scripts/battle_dungeon.pory"
	release
	end

BattleDungeon_EventScript_Shop_6:
# 160 "data/scripts/battle_dungeon.pory"
	playse SE_SHOP
# 161 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_Shop_Text_3
	goto BattleDungeon_EventScript_Shop_4

BattleDungeon_EventScript_Shop_7:
# 163 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_Shop_Text_4
	goto BattleDungeon_EventScript_Shop_4

BattleDungeon_EventScript_Shop_8:
# 165 "data/scripts/battle_dungeon.pory"
	msgbox BattleDungeon_EventScript_Shop_Text_5
	goto BattleDungeon_EventScript_Shop_4


BattleDungeon_EventScript_Guardian_Text_0:
# 39 "data/scripts/battle_dungeon.pory"
	.string "A guardian {STR_VAR_1} rises from\n"
	.string "the stairs, wrapped in a strange aura!$"

BattleDungeon_EventScript_Guardian_Text_1:
# 44 "data/scripts/battle_dungeon.pory"
	.string "The guardian still blocks the way down...$"

BattleDungeon_EventScript_Guardian_Text_2:
# 47 "data/scripts/battle_dungeon.pory"
	.string "The guardian fades away. The way down\n"
	.string "is open!$"

BattleDungeon_EventScript_PickRelic_Text_0:
# 58 "data/scripts/battle_dungeon.pory"
	.string "A relic chest waits by the stairs. Take\n"
	.string "one relic for the rest of the run.$"

BattleDungeon_EventScript_PickRelic_Text_1:
# 60 "data/scripts/battle_dungeon.pory"
	.string "{STR_VAR_1}$"

BattleDungeon_EventScript_PickRelic_Text_2:
# 74 "data/scripts/battle_dungeon.pory"
	.string "{PLAYER} took the {STR_VAR_1}!$"

BattleDungeon_EventScript_PickRelic_Text_3:
# 77 "data/scripts/battle_dungeon.pory"
	.string "{STR_VAR_2}$"

BattleDungeon_EventScript_AfterTrainerBattle_Text_0:
# 88 "data/scripts/battle_dungeon.pory"
	.string "You picked up {STR_VAR_1} Dungeon\n"
	.string "Coins!$"

BattleDungeon_EventScript_CursedBall_Text_0:
# 98 "data/scripts/battle_dungeon.pory"
	.string "The Poké Ball was cursed!$"

BattleDungeon_EventScript_Nurse_Text_0:
# 111 "data/scripts/battle_dungeon.pory"
	.string "Field Nurse: Take care down there. The\n"
	.string "deeper floors are rough!$"

BattleDungeon_EventScript_Nurse_Text_1:
# 115 "data/scripts/battle_dungeon.pory"
	.string "Field Nurse: Oh, you found me! I'll take\n"
	.string "care of your Pokémon.$"

BattleDungeon_EventScript_Nurse_Text_2:
# 120 "data/scripts/battle_dungeon.pory"
	.string "Your Pokémon are fully healed. Good\n"
	.string "luck on the way down!$"

BattleDungeon_EventScript_Kecleon_Text_0:
# 130 "data/scripts/battle_dungeon.pory"
	.string "Kecleon: Welcome, welcome! Coins from\n"
	.string "the trainers down here spend just fine\l"
	.string "at my shop!$"

BattleDungeon_EventScript_Shop_Text_0:
# 136 "data/scripts/battle_dungeon.pory"
	.string "You have {STR_VAR_2} Dungeon Coins.\n"
	.string "What'll it be?$"

BattleDungeon_EventScript_Shop_Text_1:
# 150 "data/scripts/battle_dungeon.pory"
	.string "Leave$"

BattleDungeon_EventScript_Shop_Text_2:
# 153 "data/scripts/battle_dungeon.pory"
	.string "Kecleon: Come back any time!$"

BattleDungeon_EventScript_Shop_Text_3:
# 161 "data/scripts/battle_dungeon.pory"
	.string "Kecleon: The {STR_VAR_1}? A fine\n"
	.string "choice. Thank you!$"

BattleDungeon_EventScript_Shop_Text_4:
# 163 "data/scripts/battle_dungeon.pory"
	.string "Kecleon: You don't have enough coins\n"
	.string "for that one!$"

BattleDungeon_EventScript_Shop_Text_5:
# 165 "data/scripts/battle_dungeon.pory"
	.string "Kecleon: Your bag is full! Make some\n"
	.string "room first.$"

BattleDungeon_EventScript_Shop_Text_6:
# 167 "data/scripts/battle_dungeon.pory"
	.string "Kecleon: Sorry, that's sold out!$"
