KantuCave_MeltHall_MapScripts::
# 2 "data/maps/KantuCave_MeltHall/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, KantuCave_MeltHall_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

KantuCave_MeltHall_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/KantuCave_MeltHall/scripts.pory"
	callnative KantuCave_DrawHeaters
	return


KantuCave_MeltHall_EventScript_Heater0::
# 8 "data/maps/KantuCave_MeltHall/scripts.pory"
	setvar VAR_0x8004, 0
# 9 "data/maps/KantuCave_MeltHall/scripts.pory"
	goto KantuCave_EventScript_Heater
	return


KantuCave_MeltHall_EventScript_Heater1::
# 13 "data/maps/KantuCave_MeltHall/scripts.pory"
	setvar VAR_0x8004, 1
# 14 "data/maps/KantuCave_MeltHall/scripts.pory"
	goto KantuCave_EventScript_Heater
	return


KantuCave_MeltHall_EventScript_Heater2::
# 18 "data/maps/KantuCave_MeltHall/scripts.pory"
	setvar VAR_0x8004, 2
# 19 "data/maps/KantuCave_MeltHall/scripts.pory"
	goto KantuCave_EventScript_Heater
	return


KantuCave_MeltHall_EventScript_Heater3::
# 23 "data/maps/KantuCave_MeltHall/scripts.pory"
	setvar VAR_0x8004, 3
# 24 "data/maps/KantuCave_MeltHall/scripts.pory"
	goto KantuCave_EventScript_Heater
	return


KantuCave_MeltHall_EventScript_Grunt3::
# 28 "data/maps/KantuCave_MeltHall/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_KANTU_CAVE_3, KantuCave_MeltHall_EventScript_Grunt3_Text_0, KantuCave_MeltHall_EventScript_Grunt3_Text_1
# 29 "data/maps/KantuCave_MeltHall/scripts.pory"
	msgbox KantuCave_MeltHall_EventScript_Grunt3_Text_2, MSGBOX_AUTOCLOSE
	return


KantuCave_MeltHall_EventScript_Grunt4::
# 33 "data/maps/KantuCave_MeltHall/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_KANTU_CAVE_4, KantuCave_MeltHall_EventScript_Grunt4_Text_0, KantuCave_MeltHall_EventScript_Grunt4_Text_1
# 34 "data/maps/KantuCave_MeltHall/scripts.pory"
	msgbox KantuCave_MeltHall_EventScript_Grunt4_Text_2, MSGBOX_AUTOCLOSE
	return


KantuCave_MeltHall_EventScript_Grunt3_Text_0:
# 28 "data/maps/KantuCave_MeltHall/scripts.pory"
	.string "Leave those heaters alone! It took us\n"
	.string "all week to get them going.$"

KantuCave_MeltHall_EventScript_Grunt3_Text_1:
# 28 "data/maps/KantuCave_MeltHall/scripts.pory"
	.string "All week, and now this.$"

KantuCave_MeltHall_EventScript_Grunt3_Text_2:
# 29 "data/maps/KantuCave_MeltHall/scripts.pory"
	.string "Go on, then. Whatever you do in here,\n"
	.string "you can always undo it.$"

KantuCave_MeltHall_EventScript_Grunt4_Text_0:
# 33 "data/maps/KantuCave_MeltHall/scripts.pory"
	.string "Courtney is just through there, and she\n"
	.string "doesn't want company.$"

KantuCave_MeltHall_EventScript_Grunt4_Text_1:
# 33 "data/maps/KantuCave_MeltHall/scripts.pory"
	.string "She isn't going to like this.$"

KantuCave_MeltHall_EventScript_Grunt4_Text_2:
# 34 "data/maps/KantuCave_MeltHall/scripts.pory"
	.string "She told me that Shelly would be proud\n"
	.string "of her. I hope she's right.$"
