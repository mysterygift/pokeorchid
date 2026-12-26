NightSafari_RiverbankTrail_MapScripts::
# 2 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NightSafari_RiverbankTrail_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 5 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, NightSafari_RiverbankTrail_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

NightSafari_RiverbankTrail_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	call NightSafari_EventScript_DayNightObjects
	return

NightSafari_RiverbankTrail_MapScripts_MAP_SCRIPT_ON_LOAD:
# 6 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	special NightSafari_DrawFeeders
	return


NightSafari_RiverbankTrail_EventScript_Person1::
# 11 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	lock
# 12 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	faceplayer
# 13 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	gettimeofday
# 14 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_eq NightSafari_RiverbankTrail_EventScript_Person1_2
# 17 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	msgbox NightSafari_RiverbankTrail_EventScript_Person1_Text_1
NightSafari_RiverbankTrail_EventScript_Person1_1:
# 19 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	release
	return

NightSafari_RiverbankTrail_EventScript_Person1_2:
# 15 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	msgbox NightSafari_RiverbankTrail_EventScript_Person1_Text_0
	goto NightSafari_RiverbankTrail_EventScript_Person1_1


NightSafari_RiverbankTrail_EventScript_Person2::
# 23 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	msgbox NightSafari_RiverbankTrail_EventScript_Person2_Text_0, MSGBOX_NPC
	return


NightSafari_RiverbankTrail_EventScript_Person3::
# 27 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	msgbox NightSafari_RiverbankTrail_EventScript_Person3_Text_0, MSGBOX_NPC
	return


NightSafari_RiverbankTrail_EventScript_Sign::
# 31 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	msgbox NightSafari_RiverbankTrail_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


NightSafari_RiverbankTrail_EventScript_Person1_Text_0:
# 15 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	.string "See that glow under the water? That's a\n"
	.string "Bellibolt. You'll need a Super Rod for\l"
	.string "that one!$"

NightSafari_RiverbankTrail_EventScript_Person1_Text_1:
# 17 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	.string "The fish here only bite after dark. I\n"
	.string "come early to get the best spot.$"

NightSafari_RiverbankTrail_EventScript_Person2_Text_0:
# 23 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	.string "I saw a Wimpod carry off a whole\n"
	.string "sandwich once. It was faster than me!$"

NightSafari_RiverbankTrail_EventScript_Person3_Text_0:
# 27 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	.string "Pokémon here have favourite berries.$"

NightSafari_RiverbankTrail_EventScript_Sign_Text_0:
# 31 "data/maps/NightSafari_RiverbankTrail/scripts.pory"
	.string "Riverbank Trail\n"
	.string "Tadbulb light up the water on clear\l"
	.string "nights.$"
