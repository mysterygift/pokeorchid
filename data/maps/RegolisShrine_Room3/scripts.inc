RegolisShrine_Room3_MapScripts::
# 2 "data/maps/RegolisShrine_Room3/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, RegolisShrine_Room3_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/RegolisShrine_Room3/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, RegolisShrine_Room3_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

RegolisShrine_Room3_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/RegolisShrine_Room3/scripts.pory"
	call RegolisShrine_EventScript_OnTransition
	end

RegolisShrine_Room3_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/RegolisShrine_Room3/scripts.pory"
	call RegolisShrine_EventScript_OnLoad
	end


RegolisShrine_Room3_EventScript_Hedda::
# 13 "data/maps/RegolisShrine_Room3/scripts.pory"
	trainerbattle_single TRAINER_HEDDA, RegolisShrine_Room3_Text_HeddaIntro, RegolisShrine_Room3_Text_HeddaDefeat
# 14 "data/maps/RegolisShrine_Room3/scripts.pory"
	msgbox RegolisShrine_Room3_Text_HeddaPost, MSGBOX_AUTOCLOSE
	return


RegolisShrine_Room3_Text_HeddaIntro::
# 17 "data/maps/RegolisShrine_Room3/scripts.pory"
	.string "My grandmother fought her way to this\n"
	.string "door, Outsider, and so did hers. The\l"
	.string "giant is behind it. I'm in front!$"

RegolisShrine_Room3_Text_HeddaDefeat::
# 21 "data/maps/RegolisShrine_Room3/scripts.pory"
	.string "Grandmother would have liked you.$"

RegolisShrine_Room3_Text_HeddaPost::
# 25 "data/maps/RegolisShrine_Room3/scripts.pory"
	.string "Nobody built this. Nobody could. Go on\n"
	.string "in, Outsider, and be polite to it.$"
