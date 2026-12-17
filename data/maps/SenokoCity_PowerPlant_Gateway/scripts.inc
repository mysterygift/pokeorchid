SenokoCity_PowerPlant_Gateway_MapScripts::
	.byte 0


SenokoCity_PowerPlant_Gateway_EventScript_Attendant::
# 4 "data/maps/SenokoCity_PowerPlant_Gateway/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_PowerPlant_Gateway_EventScript_Attendant_5
SenokoCity_PowerPlant_Gateway_EventScript_Attendant_4:
# 6 "data/maps/SenokoCity_PowerPlant_Gateway/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge SenokoCity_PowerPlant_Gateway_EventScript_Attendant_2
# 9 "data/maps/SenokoCity_PowerPlant_Gateway/scripts.pory"
	msgbox SenokoCity_PowerPlant_Gateway_EventScript_Attendant_Text_2, MSGBOX_NPC
	return

SenokoCity_PowerPlant_Gateway_EventScript_Attendant_1:
# 5 "data/maps/SenokoCity_PowerPlant_Gateway/scripts.pory"
	msgbox SenokoCity_PowerPlant_Gateway_EventScript_Attendant_Text_0, MSGBOX_NPC
	return

SenokoCity_PowerPlant_Gateway_EventScript_Attendant_2:
# 7 "data/maps/SenokoCity_PowerPlant_Gateway/scripts.pory"
	msgbox SenokoCity_PowerPlant_Gateway_EventScript_Attendant_Text_1, MSGBOX_NPC
	return

SenokoCity_PowerPlant_Gateway_EventScript_Attendant_5:
# 4 "data/maps/SenokoCity_PowerPlant_Gateway/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_PowerPlant_Gateway_EventScript_Attendant_1
	goto SenokoCity_PowerPlant_Gateway_EventScript_Attendant_4


SenokoCity_PowerPlant_Gateway_EventScript_Attendant_Text_0:
# 5 "data/maps/SenokoCity_PowerPlant_Gateway/scripts.pory"
	.string "Mo ran straight past me! He said to let\n"
	.string "you in, and nobody else.$"

SenokoCity_PowerPlant_Gateway_EventScript_Attendant_Text_1:
# 7 "data/maps/SenokoCity_PowerPlant_Gateway/scripts.pory"
	.string "They've got the lights back on! Go on\n"
	.string "through. You don't need a pass any more,\l"
	.string "not you.$"

SenokoCity_PowerPlant_Gateway_EventScript_Attendant_Text_2:
# 9 "data/maps/SenokoCity_PowerPlant_Gateway/scripts.pory"
	.string "The Power Plant's through here.\n"
	.string "Visitors can look round outside, as long\l"
	.string "as they keep off the beams.$"
