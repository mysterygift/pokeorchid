# 1 "data/maps/DrakeBaseCamp/scripts.pory"

# 2 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_MapScripts::
# 3 "data/maps/DrakeBaseCamp/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, DrakeBaseCamp_OnTransition
# 4 "data/maps/DrakeBaseCamp/scripts.pory"
	.byte 0
# 5 "data/maps/DrakeBaseCamp/scripts.pory"

# 6 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_OnTransition:
# 7 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_VISITED_DRAKE_BASE_CAMP
# 8 "data/maps/DrakeBaseCamp/scripts.pory"
	end
# 9 "data/maps/DrakeBaseCamp/scripts.pory"

# 10 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_EventScript_Sign0::
# 11 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_Text_Sign0, MSGBOX_SIGN
# 12 "data/maps/DrakeBaseCamp/scripts.pory"
	end
# 13 "data/maps/DrakeBaseCamp/scripts.pory"

# 14 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_Text_Sign0:
# 15 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "DRAKE BASE CAMP\n"
# 16 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "The last stop before MT. DRAKE.$"

DrakeBaseCamp_EventScript_TiksiNpc1::
# 23 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_TiksiNpc1_Text_0, MSGBOX_NPC
	return


DrakeBaseCamp_EventScript_TiksiNpc2::
# 27 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_TiksiNpc2_Text_0, MSGBOX_NPC
	return


DrakeBaseCamp_EventScript_TiksiNpc3::
# 31 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_TiksiNpc3_Text_0, MSGBOX_NPC
	return


DrakeBaseCamp_EventScript_Supplies::
# 36 "data/maps/DrakeBaseCamp/scripts.pory"
	lock
# 37 "data/maps/DrakeBaseCamp/scripts.pory"
	faceplayer
# 38 "data/maps/DrakeBaseCamp/scripts.pory"
	message DrakeBaseCamp_EventScript_Supplies_Text_0
# 39 "data/maps/DrakeBaseCamp/scripts.pory"
	waitmessage
# 40 "data/maps/DrakeBaseCamp/scripts.pory"
	pokemart DrakeBaseCamp_Mart_Supplies
# 41 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Supplies_Text_1
# 42 "data/maps/DrakeBaseCamp/scripts.pory"
	release
	return


	.align 2
# 45 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_Mart_Supplies:
# 46 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_OLD_GATEAU
# 47 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_RAGE_CANDY_BAR
# 48 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_LAVA_COOKIE
# 49 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_MOOMOO_MILK
# 50 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_ENERGY_ROOT
# 51 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_REVIVAL_HERB
# 52 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_MAX_REPEL
# 53 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_NONE

DrakeBaseCamp_EventScript_Board::
# 58 "data/maps/DrakeBaseCamp/scripts.pory"
	lockall
# 59 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_1, DrakeBaseCamp_Text_Standing
# 60 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_GAVANI
	goto_if 1, DrakeBaseCamp_EventScript_Board_2
DrakeBaseCamp_EventScript_Board_1:
# 63 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_2, DrakeBaseCamp_Text_Standing
# 64 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_FERRUM
	goto_if 1, DrakeBaseCamp_EventScript_Board_5
DrakeBaseCamp_EventScript_Board_4:
# 67 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_3, DrakeBaseCamp_Text_Standing
# 68 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_REGOLIS
	goto_if 1, DrakeBaseCamp_EventScript_Board_8
DrakeBaseCamp_EventScript_Board_7:
# 71 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_0
# 72 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_1, DrakeBaseCamp_Text_Standing
# 73 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_FRIGO
	goto_if 1, DrakeBaseCamp_EventScript_Board_11
DrakeBaseCamp_EventScript_Board_10:
# 76 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_2, DrakeBaseCamp_Text_Standing
# 77 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_DRAKE
	goto_if 1, DrakeBaseCamp_EventScript_Board_14
DrakeBaseCamp_EventScript_Board_13:
# 80 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_1
# 81 "data/maps/DrakeBaseCamp/scripts.pory"
	releaseall
	return

DrakeBaseCamp_EventScript_Board_2:
# 61 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_1, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_1

DrakeBaseCamp_EventScript_Board_5:
# 65 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_2, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_4

DrakeBaseCamp_EventScript_Board_8:
# 69 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_3, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_7

DrakeBaseCamp_EventScript_Board_11:
# 74 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_1, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_10

DrakeBaseCamp_EventScript_Board_14:
# 78 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_2, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_13


DrakeBaseCamp_EventScript_TiksiNpc1_Text_0:
# 23 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "The peak of Mt. Drake is said to be home\n"
	.string "to an ancient dragon Pokémon. Nobody's\l"
	.string "climbed high enough to check. Will you,\l"
	.string "Outsider?$"

DrakeBaseCamp_EventScript_TiksiNpc2_Text_0:
# 27 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Do you know the old stories, Outsider?\n"
	.string "They say this mountain was carved by\l"
	.string "beams of light from the maw of an\l"
	.string "ancient Pokémon.$"

DrakeBaseCamp_EventScript_TiksiNpc3_Text_0:
# 31 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Some others from over the water came\n"
	.string "through last week, all in blue, heading\l"
	.string "up the mountain. You've better manners\l"
	.string "than they had, Outsider.$"

DrakeBaseCamp_EventScript_Supplies_Text_0:
# 38 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Going up, Outsider? Then eat first. All\n"
	.string "of this came over the mountain on\l"
	.string "somebody's back.$"

DrakeBaseCamp_EventScript_Supplies_Text_1:
# 41 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Eat the gateau last. It doesn't go off.\n"
	.string "Nobody knows why.$"

DrakeBaseCamp_EventScript_Board_Text_0:
# 71 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "The Guardians, in chalk:\p"
	.string "Ines, Gavani Path:\n"
	.string "{STR_VAR_1}\p"
	.string "Bram, Ferrum Shrine:\n"
	.string "{STR_VAR_2}\p"
	.string "Tomas, Regolis Shrine:\n"
	.string "{STR_VAR_3}$"

DrakeBaseCamp_EventScript_Board_Text_1:
# 80 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Signe, Frigo Cave:\n"
	.string "{STR_VAR_1}\p"
	.string "Alric, Mt. Drake:\n"
	.string "{STR_VAR_2}$"

DrakeBaseCamp_Text_Standing::
# 84 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "still standing$"

DrakeBaseCamp_Text_Beaten::
# 88 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "beaten by the Outsider$"
