DampPath_MapScripts::
# 3 "data/maps/DampPath/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, DampPath_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

DampPath_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/DampPath/scripts.pory"
	call PalmQuests_EventScript_PlaceStunfisk
	return


DampPath_EventScript_PlaceholderSign::
# 9 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_PlaceholderSign_Text_0, MSGBOX_SIGN
	return


DampPath_EventScript_Route1::
# 15 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Route1_Text_0, MSGBOX_NPC
	return


DampPath_EventScript_PlaceholderSign_Text_0:
# 9 "data/maps/DampPath/scripts.pory"
	.string "Damp Path: a wet, abandoned path\n"
	.string "through the hills of West Tosa. Filled\l"
	.string "with rowdy thugs and ne'er-do-wells\l"
	.string "now. And Zubat. Placeholder map.$"

DampPath_EventScript_Route1_Text_0:
# 15 "data/maps/DampPath/scripts.pory"
	.string "Oi, this is our path! Pay the toll or turn\n"
	.string "back!\p"
	.string "…Just kidding. The Zubat are the real\n"
	.string "problem down here.$"
