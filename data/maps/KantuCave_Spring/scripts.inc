KantuCave_Spring_MapScripts::
# 2 "data/maps/KantuCave_Spring/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, KantuCave_Spring_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

KantuCave_Spring_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/KantuCave_Spring/scripts.pory"
	callnative KantuCave_DrawHeaters
	return


KantuCave_Spring_EventScript_Heater5::
# 9 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Heater5_Text_0, MSGBOX_SIGN
	return


KantuCave_Spring_EventScript_Heater5_Text_0:
# 9 "data/maps/KantuCave_Spring/scripts.pory"
	.string "The heater is roaring, and the ice above\n"
	.string "it drips without a pause.$"
