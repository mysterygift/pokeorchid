MtBatok_East_2F_MapScripts::
# 3 "data/maps/MtBatok_East_2F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtBatok_East_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtBatok_East_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MtBatok_East_2F/scripts.pory"
	setvar VAR_0x8004, 6
# 5 "data/maps/MtBatok_East_2F/scripts.pory"
	setvar VAR_0x8005, 28
# 6 "data/maps/MtBatok_East_2F/scripts.pory"
	call MtBatok_East_EventScript_PlaceRockPokemon
	return


MtBatok_East_2F_EventScript_PlaceholderSign::
# 11 "data/maps/MtBatok_East_2F/scripts.pory"
	msgbox MtBatok_East_2F_EventScript_PlaceholderSign_Text_0, MSGBOX_SIGN
	return


MtBatok_East_2F_EventScript_Route1::
# 17 "data/maps/MtBatok_East_2F/scripts.pory"
	msgbox MtBatok_East_2F_EventScript_Route1_Text_0, MSGBOX_NPC
	return


MtBatok_East_2F_EventScript_PlaceholderSign_Text_0:
# 11 "data/maps/MtBatok_East_2F/scripts.pory"
	.string "Mt. Batok east 2F (from Faber Town).\n"
	.string "Placeholder map.$"

MtBatok_East_2F_EventScript_Route1_Text_0:
# 17 "data/maps/MtBatok_East_2F/scripts.pory"
	.string "I'm training on the mountain like Meru\n"
	.string "does. Ow, my toes.$"
