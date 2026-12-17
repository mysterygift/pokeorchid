InkaCity_House2_MapScripts::
# 2 "data/maps/InkaCity_House2/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, InkaCity_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

InkaCity_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/InkaCity_House2/scripts.pory"
	callnative InkaCity_DimIndoors
	return


InkaCity_House2_EventScript_Npc1::
# 8 "data/maps/InkaCity_House2/scripts.pory"
	callnative InkaCity_CheckDark
# 9 "data/maps/InkaCity_House2/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_House2_EventScript_Npc1_1
# 11 "data/maps/InkaCity_House2/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_House2_EventScript_Npc1_2
# 14 "data/maps/InkaCity_House2/scripts.pory"
	msgbox InkaCity_House2_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

InkaCity_House2_EventScript_Npc1_1:
# 10 "data/maps/InkaCity_House2/scripts.pory"
	msgbox InkaCity_House2_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

InkaCity_House2_EventScript_Npc1_2:
# 12 "data/maps/InkaCity_House2/scripts.pory"
	msgbox InkaCity_House2_EventScript_Npc1_Text_1, MSGBOX_NPC
	return


InkaCity_House2_EventScript_Npc1_Text_0:
# 10 "data/maps/InkaCity_House2/scripts.pory"
	.string "No lorries all day. It sounds like it did\n"
	.string "when this was all fields.$"

InkaCity_House2_EventScript_Npc1_Text_1:
# 12 "data/maps/InkaCity_House2/scripts.pory"
	.string "The well still works. We've had half the\n"
	.string "street round with buckets.$"

InkaCity_House2_EventScript_Npc1_Text_2:
# 14 "data/maps/InkaCity_House2/scripts.pory"
	.string "Inka used to be all farmland. Now it's\n"
	.string "lorries as far as the eye can see.$"
