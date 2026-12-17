InkaCity_House4_MapScripts::
# 2 "data/maps/InkaCity_House4/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, InkaCity_House4_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

InkaCity_House4_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/InkaCity_House4/scripts.pory"
	callnative InkaCity_DimIndoors
	return


InkaCity_House4_EventScript_Npc1::
# 8 "data/maps/InkaCity_House4/scripts.pory"
	callnative InkaCity_CheckDark
# 9 "data/maps/InkaCity_House4/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_House4_EventScript_Npc1_1
# 11 "data/maps/InkaCity_House4/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_House4_EventScript_Npc1_2
# 14 "data/maps/InkaCity_House4/scripts.pory"
	msgbox InkaCity_House4_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

InkaCity_House4_EventScript_Npc1_1:
# 10 "data/maps/InkaCity_House4/scripts.pory"
	msgbox InkaCity_House4_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

InkaCity_House4_EventScript_Npc1_2:
# 12 "data/maps/InkaCity_House4/scripts.pory"
	msgbox InkaCity_House4_EventScript_Npc1_Text_1, MSGBOX_NPC
	return


InkaCity_House4_EventScript_Npc1_Text_0:
# 10 "data/maps/InkaCity_House4/scripts.pory"
	.string "Frea came for all her Ice types, even\n"
	.string "Spheal. It looked very proud.$"

InkaCity_House4_EventScript_Npc1_Text_1:
# 12 "data/maps/InkaCity_House4/scripts.pory"
	.string "Spheal's back! It slept for a whole day.$"

InkaCity_House4_EventScript_Npc1_Text_2:
# 14 "data/maps/InkaCity_House4/scripts.pory"
	.string "Frea let me hold her Spheal! It was cold!$"
