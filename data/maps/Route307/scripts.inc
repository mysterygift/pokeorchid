Route307_MapScripts::
# 2 "data/maps/Route307/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, Route307_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

Route307_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/Route307/scripts.pory"
	callnative RanchTown_DrawEdge
	return


Route307_EventScript_PlaceholderSign::
# 8 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_PlaceholderSign_Text_0, MSGBOX_SIGN
	return


Route307_EventScript_Route1::
# 14 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route307_EventScript_PlaceholderSign_Text_0:
# 8 "data/maps/Route307/scripts.pory"
	.string "Route 307 Placeholder map.$"

Route307_EventScript_Route1_Text_0:
# 14 "data/maps/Route307/scripts.pory"
	.string "The east side of Mt. Batok comes out\n"
	.string "just north of here. Took me all day.$"
