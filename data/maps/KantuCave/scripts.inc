KantuCave_MapScripts::
	.byte 0


KantuCave_EventScript_Heater::
# 5 "data/maps/KantuCave/scripts.pory"
	lockall
# 6 "data/maps/KantuCave/scripts.pory"
	callnative KantuCave_IsHeaterOff
# 7 "data/maps/KantuCave/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 8 "data/maps/KantuCave/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_ne KantuCave_EventScript_Heater_2
# 11 "data/maps/KantuCave/scripts.pory"
	msgbox KantuCave_EventScript_Heater_Text_1, MSGBOX_YESNO
KantuCave_EventScript_Heater_1:
# 13 "data/maps/KantuCave/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq KantuCave_EventScript_Heater_6
KantuCave_EventScript_Heater_5:
# 22 "data/maps/KantuCave/scripts.pory"
	releaseall
	return

KantuCave_EventScript_Heater_2:
# 9 "data/maps/KantuCave/scripts.pory"
	msgbox KantuCave_EventScript_Heater_Text_0, MSGBOX_YESNO
	goto KantuCave_EventScript_Heater_1

KantuCave_EventScript_Heater_6:
# 14 "data/maps/KantuCave/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_ne KantuCave_EventScript_Heater_9
# 17 "data/maps/KantuCave/scripts.pory"
	playse SE_M_ICY_WIND
KantuCave_EventScript_Heater_8:
# 19 "data/maps/KantuCave/scripts.pory"
	callnative KantuCave_SwitchHeater
# 20 "data/maps/KantuCave/scripts.pory"
	waitse
	goto KantuCave_EventScript_Heater_5

KantuCave_EventScript_Heater_9:
# 15 "data/maps/KantuCave/scripts.pory"
	playse SE_M_FLAME_WHEEL2
	goto KantuCave_EventScript_Heater_8


KantuCave_EventScript_Heater_Text_0:
# 9 "data/maps/KantuCave/scripts.pory"
	.string "The heater is cold. Light it?$"

KantuCave_EventScript_Heater_Text_1:
# 11 "data/maps/KantuCave/scripts.pory"
	.string "The heater is roaring. Turn it off?$"
