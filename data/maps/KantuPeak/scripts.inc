KantuPeak_MapScripts::
# 4 "data/maps/KantuPeak/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, KantuPeak_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

KantuPeak_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/KantuPeak/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuPeak_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

KantuPeak_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/KantuPeak/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_PEAK_MELTING
# 7 "data/maps/KantuPeak/scripts.pory"
	setweather WEATHER_NONE
	return


KantuPeak_EventScript_Grunt1::
# 13 "data/maps/KantuPeak/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_KANTU_PEAK_1, KantuPeak_EventScript_Grunt1_Text_0, KantuPeak_EventScript_Grunt1_Text_1
# 14 "data/maps/KantuPeak/scripts.pory"
	msgbox KantuPeak_EventScript_Grunt1_Text_2, MSGBOX_AUTOCLOSE
	return


KantuPeak_EventScript_Grunt2::
# 18 "data/maps/KantuPeak/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_KANTU_PEAK_2, KantuPeak_EventScript_Grunt2_Text_0, KantuPeak_EventScript_Grunt2_Text_1
# 19 "data/maps/KantuPeak/scripts.pory"
	msgbox KantuPeak_EventScript_Grunt2_Text_2, MSGBOX_AUTOCLOSE
	return


KantuPeak_EventScript_Grunt1_Text_0:
# 13 "data/maps/KantuPeak/scripts.pory"
	.string "She said to bring a coat. Now she says\n"
	.string "to bring a boat!$"

KantuPeak_EventScript_Grunt1_Text_1:
# 13 "data/maps/KantuPeak/scripts.pory"
	.string "I'd have done better with the boat.$"

KantuPeak_EventScript_Grunt1_Text_2:
# 14 "data/maps/KantuPeak/scripts.pory"
	.string "I asked where WE should stand. She said\n"
	.string "that I should stand higher.$"

KantuPeak_EventScript_Grunt2_Text_0:
# 18 "data/maps/KantuPeak/scripts.pory"
	.string "Nobody goes into the cave! It's wet in\n"
	.string "there, and it's getting wetter.$"

KantuPeak_EventScript_Grunt2_Text_1:
# 18 "data/maps/KantuPeak/scripts.pory"
	.string "Fine. You go and get wet.$"

KantuPeak_EventScript_Grunt2_Text_2:
# 19 "data/maps/KantuPeak/scripts.pory"
	.string "When the ice goes, it all goes. The site,\n"
	.string "the wells and the road.$"
