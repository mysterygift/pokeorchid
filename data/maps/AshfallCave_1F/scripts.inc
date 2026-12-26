AshfallCave_1F_MapScripts::
	.byte 0


AshfallCave_EventScript_Hiker::
# 5 "data/maps/AshfallCave_1F/scripts.pory"
	msgbox AshfallCave_EventScript_Hiker_Text_0, MSGBOX_NPC
	return


AshfallCave_EventScript_Dax::
# 9 "data/maps/AshfallCave_1F/scripts.pory"
	trainerbattle_single TRAINER_ASHFALL_DAX, AshfallCave_Text_DaxIntro, AshfallCave_Text_DaxDefeat
# 10 "data/maps/AshfallCave_1F/scripts.pory"
	msgbox AshfallCave_Text_DaxPost, MSGBOX_AUTOCLOSE
	return


AshfallCave_EventScript_Tobin::
# 26 "data/maps/AshfallCave_1F/scripts.pory"
	trainerbattle_single TRAINER_ASHFALL_TOBIN, AshfallCave_Text_TobinIntro, AshfallCave_Text_TobinDefeat
# 27 "data/maps/AshfallCave_1F/scripts.pory"
	msgbox AshfallCave_Text_TobinPost, MSGBOX_AUTOCLOSE
	return


AshfallCave_EventScript_Hiker_Text_0:
# 5 "data/maps/AshfallCave_1F/scripts.pory"
	.string "Boulders all the way down, and lava\n"
	.string "under all of them. Every boulder has one\l"
	.string "place it belongs.$"

AshfallCave_Text_DaxIntro::
# 13 "data/maps/AshfallCave_1F/scripts.pory"
	.string "The heat in here is the best training\n"
	.string "there is! Sweat it out with me!$"

AshfallCave_Text_DaxDefeat::
# 17 "data/maps/AshfallCave_1F/scripts.pory"
	.string "I'm boiled.$"

AshfallCave_Text_DaxPost::
# 21 "data/maps/AshfallCave_1F/scripts.pory"
	.string "Drink water before you go any deeper.\n"
	.string "Trust me.$"

AshfallCave_Text_TobinIntro::
# 30 "data/maps/AshfallCave_1F/scripts.pory"
	.string "I'm camping here till I see what's at the\n"
	.string "bottom. Want to see my Fire types\l"
	.string "first?$"

AshfallCave_Text_TobinDefeat::
# 34 "data/maps/AshfallCave_1F/scripts.pory"
	.string "Burnt out!$"

AshfallCave_Text_TobinPost::
# 38 "data/maps/AshfallCave_1F/scripts.pory"
	.string "Something down there has huge feet.\n"
	.string "I've seen the marks it left on the walls.$"
