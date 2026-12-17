RegolisShrine_Room2_MapScripts::
# 2 "data/maps/RegolisShrine_Room2/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, RegolisShrine_Room2_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/RegolisShrine_Room2/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, RegolisShrine_Room2_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

RegolisShrine_Room2_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/RegolisShrine_Room2/scripts.pory"
	call RegolisShrine_EventScript_OnTransition
	end

RegolisShrine_Room2_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/RegolisShrine_Room2/scripts.pory"
	call RegolisShrine_EventScript_OnLoad
	end


RegolisShrine_Room2_EventScript_Vadim::
# 13 "data/maps/RegolisShrine_Room2/scripts.pory"
	trainerbattle_single TRAINER_VADIM, RegolisShrine_Room2_Text_VadimIntro, RegolisShrine_Room2_Text_VadimDefeat
# 14 "data/maps/RegolisShrine_Room2/scripts.pory"
	msgbox RegolisShrine_Room2_Text_VadimPost, MSGBOX_AUTOCLOSE
	return


RegolisShrine_Room2_Text_VadimIntro::
# 17 "data/maps/RegolisShrine_Room2/scripts.pory"
	.string "I knew you were coming, Outsider. Well. I\n"
	.string "heard the boulders.$"

RegolisShrine_Room2_Text_VadimDefeat::
# 21 "data/maps/RegolisShrine_Room2/scripts.pory"
	.string "I didn't see that coming.$"

RegolisShrine_Room2_Text_VadimPost::
# 25 "data/maps/RegolisShrine_Room2/scripts.pory"
	.string "Two falls, two boulders. I sat here a\n"
	.string "whole day to see which fall fills which\l"
	.string "passage. Roll one off its crack again if\l"
	.string "you have to.$"
