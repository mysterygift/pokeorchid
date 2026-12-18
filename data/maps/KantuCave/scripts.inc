KantuCave_MapScripts::
# 4 "data/maps/KantuCave/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, KantuCave_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

KantuCave_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/KantuCave/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_ge KantuCave_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

KantuCave_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/KantuCave/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_CAVE_OPENED
	return


KantuCave_EventScript_Heater::
# 13 "data/maps/KantuCave/scripts.pory"
	lockall
# 14 "data/maps/KantuCave/scripts.pory"
	callnative KantuCave_IsHeaterOff
# 15 "data/maps/KantuCave/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 16 "data/maps/KantuCave/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_ne KantuCave_EventScript_Heater_2
# 19 "data/maps/KantuCave/scripts.pory"
	msgbox KantuCave_EventScript_Heater_Text_1, MSGBOX_YESNO
KantuCave_EventScript_Heater_1:
# 21 "data/maps/KantuCave/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq KantuCave_EventScript_Heater_6
KantuCave_EventScript_Heater_5:
# 30 "data/maps/KantuCave/scripts.pory"
	releaseall
	return

KantuCave_EventScript_Heater_2:
# 17 "data/maps/KantuCave/scripts.pory"
	msgbox KantuCave_EventScript_Heater_Text_0, MSGBOX_YESNO
	goto KantuCave_EventScript_Heater_1

KantuCave_EventScript_Heater_6:
# 22 "data/maps/KantuCave/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_ne KantuCave_EventScript_Heater_9
# 25 "data/maps/KantuCave/scripts.pory"
	playse SE_M_ICY_WIND
KantuCave_EventScript_Heater_8:
# 27 "data/maps/KantuCave/scripts.pory"
	callnative KantuCave_SwitchHeater
# 28 "data/maps/KantuCave/scripts.pory"
	waitse
	goto KantuCave_EventScript_Heater_5

KantuCave_EventScript_Heater_9:
# 23 "data/maps/KantuCave/scripts.pory"
	playse SE_M_FLAME_WHEEL2
	goto KantuCave_EventScript_Heater_8


KantuCave_EventScript_Heater_Text_0:
# 17 "data/maps/KantuCave/scripts.pory"
	.string "The heater is cold. Light it?$"

KantuCave_EventScript_Heater_Text_1:
# 19 "data/maps/KantuCave/scripts.pory"
	.string "The heater is roaring. Turn it off?$"
