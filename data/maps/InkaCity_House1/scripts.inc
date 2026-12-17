InkaCity_House1_MapScripts::
# 2 "data/maps/InkaCity_House1/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, InkaCity_House1_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

InkaCity_House1_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/InkaCity_House1/scripts.pory"
	callnative InkaCity_DimIndoors
	return


InkaCity_House1_EventScript_Npc1::
# 8 "data/maps/InkaCity_House1/scripts.pory"
	callnative InkaCity_CheckDark
# 9 "data/maps/InkaCity_House1/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_House1_EventScript_Npc1_1
# 11 "data/maps/InkaCity_House1/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_House1_EventScript_Npc1_2
# 14 "data/maps/InkaCity_House1/scripts.pory"
	msgbox InkaCity_House1_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

InkaCity_House1_EventScript_Npc1_1:
# 10 "data/maps/InkaCity_House1/scripts.pory"
	msgbox InkaCity_House1_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

InkaCity_House1_EventScript_Npc1_2:
# 12 "data/maps/InkaCity_House1/scripts.pory"
	msgbox InkaCity_House1_EventScript_Npc1_Text_1, MSGBOX_NPC
	return


InkaCity_House1_EventScript_Npc1_Text_0:
# 10 "data/maps/InkaCity_House1/scripts.pory"
	.string "My Snorunt's been at the cold store\n"
	.string "since the lights went. It's never had so\l"
	.string "much overtime.$"

InkaCity_House1_EventScript_Npc1_Text_1:
# 12 "data/maps/InkaCity_House1/scripts.pory"
	.string "My Snorunt got a whole tray of ice\n"
	.string "cubes. And a certificate.$"

InkaCity_House1_EventScript_Npc1_Text_2:
# 14 "data/maps/InkaCity_House1/scripts.pory"
	.string "My Snorunt works night shifts at the\n"
	.string "cold store. It gets paid in ice cubes.$"
