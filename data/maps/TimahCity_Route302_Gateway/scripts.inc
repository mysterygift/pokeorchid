TimahCity_Route302_Gateway_MapScripts::
# 2 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TimahCity_Route302_Gateway_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

TimahCity_Route302_Gateway_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	call TimahCity_Route302_Gateway_EventScript_GatePlace
	return


TimahCity_Route302_Gateway_EventScript_GatePlace::
# 9 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	getplayerxy VAR_TEMP_7, VAR_TEMP_8
# 10 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, TimahCity_Route302_Gateway_EventScript_GatePlace_2
# 10 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, TimahCity_Route302_Gateway_EventScript_GatePlace_2
# 10 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, TimahCity_Route302_Gateway_EventScript_GatePlace_2
# 10 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, TimahCity_Route302_Gateway_EventScript_GatePlace_2
# 10 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, TimahCity_Route302_Gateway_EventScript_GatePlace_2
# 10 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, TimahCity_Route302_Gateway_EventScript_GatePlace_2
# 10 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, TimahCity_Route302_Gateway_EventScript_GatePlace_2
# 10 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, TimahCity_Route302_Gateway_EventScript_GatePlace_2
# 12 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	compare VAR_TEMP_7, 8
	goto_if_ge TimahCity_Route302_Gateway_EventScript_GatePlace_3
TimahCity_Route302_Gateway_EventScript_GatePlace_1:
	return

TimahCity_Route302_Gateway_EventScript_GatePlace_2:
# 11 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	setflag FLAG_TEMP_9
	goto TimahCity_Route302_Gateway_EventScript_GatePlace_1

TimahCity_Route302_Gateway_EventScript_GatePlace_3:
# 13 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	setflag FLAG_TEMP_9
	goto TimahCity_Route302_Gateway_EventScript_GatePlace_1


TimahCity_Route302_Gateway_EventScript_GatePerson::
# 19 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	msgbox TimahCity_Route302_Gateway_EventScript_GatePerson_Text_0, MSGBOX_NPC
	return


TimahCity_Route302_Gateway_EventScript_GatePerson_Text_0:
# 19 "data/maps/TimahCity_Route302_Gateway/scripts.pory"
	.string "Off to Mt. Batok? Hana likes to see\n"
	.string "every Trainer in her Gym first.\p"
	.string "Come back with her Badge, and I'll be\n"
	.string "out of your way.$"
