KantuCave_Galleries_MapScripts::
# 2 "data/maps/KantuCave_Galleries/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, KantuCave_Galleries_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

KantuCave_Galleries_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/KantuCave_Galleries/scripts.pory"
	callnative KantuCave_DrawHeaters
	return


KantuCave_Galleries_EventScript_Heater4::
# 8 "data/maps/KantuCave_Galleries/scripts.pory"
	setvar VAR_0x8004, 4
# 9 "data/maps/KantuCave_Galleries/scripts.pory"
	goto KantuCave_EventScript_Heater
	return


KantuCave_Galleries_EventScript_Grunt1::
# 13 "data/maps/KantuCave_Galleries/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_KANTU_CAVE_1, KantuCave_Galleries_EventScript_Grunt1_Text_0, KantuCave_Galleries_EventScript_Grunt1_Text_1
# 14 "data/maps/KantuCave_Galleries/scripts.pory"
	msgbox KantuCave_Galleries_EventScript_Grunt1_Text_2, MSGBOX_AUTOCLOSE
	return


KantuCave_Galleries_EventScript_Grunt2::
# 18 "data/maps/KantuCave_Galleries/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_KANTU_CAVE_2, KantuCave_Galleries_EventScript_Grunt2_Text_0, KantuCave_Galleries_EventScript_Grunt2_Text_1
# 19 "data/maps/KantuCave_Galleries/scripts.pory"
	msgbox KantuCave_Galleries_EventScript_Grunt2_Text_2, MSGBOX_AUTOCLOSE
	return


KantuCave_Galleries_EventScript_Grunt1_Text_0:
# 13 "data/maps/KantuCave_Galleries/scripts.pory"
	.string "Mind your feet. Nothing in here stays\n"
	.string "where you put it.$"

KantuCave_Galleries_EventScript_Grunt1_Text_1:
# 13 "data/maps/KantuCave_Galleries/scripts.pory"
	.string "I didn't stay where I put me, either.$"

KantuCave_Galleries_EventScript_Grunt1_Text_2:
# 14 "data/maps/KantuCave_Galleries/scripts.pory"
	.string "That heater keeps the water warm.\n"
	.string "Nobody is crossing it while it's going.$"

KantuCave_Galleries_EventScript_Grunt2_Text_0:
# 18 "data/maps/KantuCave_Galleries/scripts.pory"
	.string "Courtney is further in, and she said\n"
	.string "nobody gets through. That includes\l"
	.string "you!$"

KantuCave_Galleries_EventScript_Grunt2_Text_1:
# 18 "data/maps/KantuCave_Galleries/scripts.pory"
	.string "Well, that includes me now.$"

KantuCave_Galleries_EventScript_Grunt2_Text_2:
# 19 "data/maps/KantuCave_Galleries/scripts.pory"
	.string "She wanted a heater in every room. I\n"
	.string "didn't ask why, but I can hear the ice\l"
	.string "dripping.$"
