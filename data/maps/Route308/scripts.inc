Route308_MapScripts::
# 2 "data/maps/Route308/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, Route308_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

Route308_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/Route308/scripts.pory"
	callnative RanchTown_DrawEdge
	return


Route308_EventScript_PlaceholderSign::
# 8 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_PlaceholderSign_Text_0, MSGBOX_SIGN
	return


Route308_EventScript_Route1::
# 14 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route308_EventScript_PlaceholderSign_Text_0:
# 8 "data/maps/Route308/scripts.pory"
	.string "Route 308 Placeholder map.$"

Route308_EventScript_Route1_Text_0:
# 14 "data/maps/Route308/scripts.pory"
	.string "I'm camping out to watch for rare\n"
	.string "Pokémon. Day three. Nothing yet.$"
