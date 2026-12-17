FrigoCave_Room1_MapScripts::
	.byte 0


FrigoCave_Room1_EventScript_Vidar::
# 6 "data/maps/FrigoCave_Room1/scripts.pory"
	trainerbattle_single TRAINER_VIDAR, FrigoCave_Room1_Text_VidarIntro, FrigoCave_Room1_Text_VidarDefeat
# 7 "data/maps/FrigoCave_Room1/scripts.pory"
	msgbox FrigoCave_Room1_Text_VidarPost, MSGBOX_AUTOCLOSE
	return


FrigoCave_Room1_EventScript_Siv::
# 23 "data/maps/FrigoCave_Room1/scripts.pory"
	trainerbattle_single TRAINER_SIV, FrigoCave_Room1_Text_SivIntro, FrigoCave_Room1_Text_SivDefeat
# 24 "data/maps/FrigoCave_Room1/scripts.pory"
	msgbox FrigoCave_Room1_Text_SivPost, MSGBOX_AUTOCLOSE
	return


FrigoCave_Room1_Text_VidarIntro::
# 10 "data/maps/FrigoCave_Room1/scripts.pory"
	.string "Don't fight the ice, Outsider. Fight me.\n"
	.string "The ice you only wait for.$"

FrigoCave_Room1_Text_VidarDefeat::
# 14 "data/maps/FrigoCave_Room1/scripts.pory"
	.string "I slipped.$"

FrigoCave_Room1_Text_VidarPost::
# 18 "data/maps/FrigoCave_Room1/scripts.pory"
	.string "You can't stop on it. So look where you'd\n"
	.string "stop before you start.$"

FrigoCave_Room1_Text_SivIntro::
# 27 "data/maps/FrigoCave_Room1/scripts.pory"
	.string "It knew you were coming before I did,\n"
	.string "Outsider. The giant. It's awake, and it's\l"
	.string "bored.$"

FrigoCave_Room1_Text_SivDefeat::
# 31 "data/maps/FrigoCave_Room1/scripts.pory"
	.string "It's less bored now.$"

FrigoCave_Room1_Text_SivPost::
# 35 "data/maps/FrigoCave_Room1/scripts.pory"
	.string "The next room's floor doesn't like to be\n"
	.string "stepped on twice.$"
