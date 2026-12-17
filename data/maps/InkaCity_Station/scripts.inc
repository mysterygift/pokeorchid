InkaCity_Station_MapScripts::
	.byte 0


InkaCity_Station_EventScript_Receptionist::
# 5 "data/maps/InkaCity_Station/scripts.pory"
	callnative InkaCity_CheckDark
# 6 "data/maps/InkaCity_Station/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_Station_EventScript_Receptionist_2
InkaCity_Station_EventScript_Receptionist_1:
# 11 "data/maps/InkaCity_Station/scripts.pory"
	goto TosaRail_EventScript_Receptionist
	return

InkaCity_Station_EventScript_Receptionist_2:
# 7 "data/maps/InkaCity_Station/scripts.pory"
	lock
# 8 "data/maps/InkaCity_Station/scripts.pory"
	faceplayer
# 9 "data/maps/InkaCity_Station/scripts.pory"
	msgbox InkaCity_Station_EventScript_Receptionist_Text_0
	goto InkaCity_Station_EventScript_Receptionist_1


InkaCity_Station_EventScript_Receptionist_Text_0:
# 9 "data/maps/InkaCity_Station/scripts.pory"
	.string "The railway has its own supply. Ours is\n"
	.string "the only light in town!$"
