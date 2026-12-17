InkaCity_House3_MapScripts::
# 2 "data/maps/InkaCity_House3/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, InkaCity_House3_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

InkaCity_House3_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/InkaCity_House3/scripts.pory"
	callnative InkaCity_DimIndoors
	return


InkaCity_House3_EventScript_Npc1::
# 8 "data/maps/InkaCity_House3/scripts.pory"
	callnative InkaCity_CheckDark
# 9 "data/maps/InkaCity_House3/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_House3_EventScript_Npc1_1
# 11 "data/maps/InkaCity_House3/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_House3_EventScript_Npc1_2
# 14 "data/maps/InkaCity_House3/scripts.pory"
	msgbox InkaCity_House3_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

InkaCity_House3_EventScript_Npc1_1:
# 10 "data/maps/InkaCity_House3/scripts.pory"
	msgbox InkaCity_House3_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

InkaCity_House3_EventScript_Npc1_2:
# 12 "data/maps/InkaCity_House3/scripts.pory"
	msgbox InkaCity_House3_EventScript_Npc1_Text_1, MSGBOX_NPC
	return


InkaCity_House3_EventScript_Npc1_Text_0:
# 10 "data/maps/InkaCity_House3/scripts.pory"
	.string "Marlin Co. has a generator running in\n"
	.string "there. Who keeps one of those ready?$"

InkaCity_House3_EventScript_Npc1_Text_1:
# 12 "data/maps/InkaCity_House3/scripts.pory"
	.string "They've asked me again about that job.\n"
	.string "The answer's still no.$"

InkaCity_House3_EventScript_Npc1_Text_2:
# 14 "data/maps/InkaCity_House3/scripts.pory"
	.string "Marlin Co. offered me a job. Good pay, no\n"
	.string "questions asked.\p"
	.string "That's exactly what worried me.$"
