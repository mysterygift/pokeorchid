NightSafari_RestHouse_MapScripts::
# 2 "data/maps/NightSafari_RestHouse/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NightSafari_RestHouse_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

NightSafari_RestHouse_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/NightSafari_RestHouse/scripts.pory"
	call NightSafari_EventScript_DayNightObjects
	return


NightSafari_RestHouse_EventScript_Person1::
# 8 "data/maps/NightSafari_RestHouse/scripts.pory"
	msgbox NightSafari_RestHouse_EventScript_Person1_Text_0, MSGBOX_NPC
	return


NightSafari_RestHouse_EventScript_Person2::
# 12 "data/maps/NightSafari_RestHouse/scripts.pory"
	lock
# 13 "data/maps/NightSafari_RestHouse/scripts.pory"
	faceplayer
# 14 "data/maps/NightSafari_RestHouse/scripts.pory"
	gettimeofday
# 15 "data/maps/NightSafari_RestHouse/scripts.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_eq NightSafari_RestHouse_EventScript_Person2_2
# 18 "data/maps/NightSafari_RestHouse/scripts.pory"
	msgbox NightSafari_RestHouse_EventScript_Person2_Text_1
NightSafari_RestHouse_EventScript_Person2_1:
# 20 "data/maps/NightSafari_RestHouse/scripts.pory"
	release
	return

NightSafari_RestHouse_EventScript_Person2_2:
# 16 "data/maps/NightSafari_RestHouse/scripts.pory"
	msgbox NightSafari_RestHouse_EventScript_Person2_Text_0
	goto NightSafari_RestHouse_EventScript_Person2_1


NightSafari_RestHouse_EventScript_Person1_Text_0:
# 8 "data/maps/NightSafari_RestHouse/scripts.pory"
	.string "I study nocturnal Pokémon. Their eyes\n"
	.string "catch the light, so look for two little\l"
	.string "lamps.$"

NightSafari_RestHouse_EventScript_Person2_Text_0:
# 16 "data/maps/NightSafari_RestHouse/scripts.pory"
	.string "Break time! The trails are busy tonight.\n"
	.string "Remember, a Safari Ball can't miss twice.$"

NightSafari_RestHouse_EventScript_Person2_Text_1:
# 18 "data/maps/NightSafari_RestHouse/scripts.pory"
	.string "Night shift starts at eight. I sleep\n"
	.string "here all day, so please don't tell my\l"
	.string "boss.$"
