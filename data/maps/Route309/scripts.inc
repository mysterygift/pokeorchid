Route309_MapScripts::
# 3 "data/maps/Route309/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Route309_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route309_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/Route309/scripts.pory"
	call PalmQuests_EventScript_PlaceAbsol
	return


Route309_EventScript_PlaceholderSign::
# 9 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_PlaceholderSign_Text_0, MSGBOX_SIGN
	return


Route309_EventScript_Route1::
# 15 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route309_EventScript_PlaceholderSign_Text_0:
# 9 "data/maps/Route309/scripts.pory"
	.string "Route 309 Placeholder map.$"

Route309_EventScript_Route1_Text_0:
# 15 "data/maps/Route309/scripts.pory"
	.string "Such a long route! I keep stopping to\n"
	.string "look at the flowers.$"
