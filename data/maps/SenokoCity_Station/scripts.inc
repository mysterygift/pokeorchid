SenokoCity_Station_MapScripts::
	.byte 0


SenokoCity_Station_EventScript_Receptionist::
# 5 "data/maps/SenokoCity_Station/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_Station_EventScript_Receptionist_3
SenokoCity_Station_EventScript_Receptionist_1:
# 10 "data/maps/SenokoCity_Station/scripts.pory"
	goto TosaRail_EventScript_Receptionist
	return

SenokoCity_Station_EventScript_Receptionist_2:
# 6 "data/maps/SenokoCity_Station/scripts.pory"
	lock
# 7 "data/maps/SenokoCity_Station/scripts.pory"
	faceplayer
# 8 "data/maps/SenokoCity_Station/scripts.pory"
	msgbox SenokoCity_Station_EventScript_Receptionist_Text_0
	goto SenokoCity_Station_EventScript_Receptionist_1

SenokoCity_Station_EventScript_Receptionist_3:
# 5 "data/maps/SenokoCity_Station/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_Station_EventScript_Receptionist_2
	goto SenokoCity_Station_EventScript_Receptionist_1


SenokoCity_Station_EventScript_Receptionist_Text_0:
# 8 "data/maps/SenokoCity_Station/scripts.pory"
	.string "The trains are on the spare line. Expect\n"
	.string "a wait, and hold on to something.$"
