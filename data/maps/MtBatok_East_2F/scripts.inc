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


MtBatok_East_2F_EventScript_Route1::
# 14 "data/maps/MtBatok_East_2F/scripts.pory"
	msgbox MtBatok_East_2F_EventScript_Route1_Text_0, MSGBOX_NPC
	return


MtBatok_East_2F_EventScript_Teo::
# 21 "data/maps/MtBatok_East_2F/scripts.pory"
	trainerbattle_single TRAINER_TEO, MtBatok_East_2F_Text_TeoIntro, MtBatok_East_2F_Text_TeoDefeat
# 22 "data/maps/MtBatok_East_2F/scripts.pory"
	msgbox MtBatok_East_2F_EventScript_Teo_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_2F_EventScript_Ismail::
# 35 "data/maps/MtBatok_East_2F/scripts.pory"
	trainerbattle_single TRAINER_ISMAIL, MtBatok_East_2F_Text_IsmailIntro, MtBatok_East_2F_Text_IsmailDefeat
# 36 "data/maps/MtBatok_East_2F/scripts.pory"
	msgbox MtBatok_East_2F_EventScript_Ismail_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_2F_EventScript_Vijay::
# 49 "data/maps/MtBatok_East_2F/scripts.pory"
	trainerbattle_single TRAINER_VIJAY, MtBatok_East_2F_Text_VijayIntro, MtBatok_East_2F_Text_VijayDefeat
# 50 "data/maps/MtBatok_East_2F/scripts.pory"
	msgbox MtBatok_East_2F_EventScript_Vijay_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_2F_EventScript_Route1_Text_0:
# 14 "data/maps/MtBatok_East_2F/scripts.pory"
	.string "I'm training on the mountain like Meru\n"
	.string "does. Ow, my toes.$"

MtBatok_East_2F_EventScript_Teo_Text_0:
# 22 "data/maps/MtBatok_East_2F/scripts.pory"
	.string "Behind the boulders up there, the cave\n"
	.string "keeps climbing.$"

MtBatok_East_2F_EventScript_Ismail_Text_0:
# 36 "data/maps/MtBatok_East_2F/scripts.pory"
	.string "Meru says the summit has the best air in\n"
	.string "Tosa.$"

MtBatok_East_2F_EventScript_Vijay_Text_0:
# 50 "data/maps/MtBatok_East_2F/scripts.pory"
	.string "Ever seen a Torkoal sneeze? Smoke\n"
	.string "everywhere.$"

MtBatok_East_2F_Text_TeoIntro::
# 26 "data/maps/MtBatok_East_2F/scripts.pory"
	.string "These tunnels are ancient! Let's see if\n"
	.string "you are too!$"

MtBatok_East_2F_Text_TeoDefeat::
# 30 "data/maps/MtBatok_East_2F/scripts.pory"
	.string "Not ancient. Just good.$"

MtBatok_East_2F_Text_IsmailIntro::
# 40 "data/maps/MtBatok_East_2F/scripts.pory"
	.string "I came from Faber Town to train. Face\n"
	.string "me!$"

MtBatok_East_2F_Text_IsmailDefeat::
# 44 "data/maps/MtBatok_East_2F/scripts.pory"
	.string "Back to Meru for more lessons...$"

MtBatok_East_2F_Text_VijayIntro::
# 54 "data/maps/MtBatok_East_2F/scripts.pory"
	.string "Hot rocks, hot Pokémon! You'll feel the\n"
	.string "heat!$"

MtBatok_East_2F_Text_VijayDefeat::
# 58 "data/maps/MtBatok_East_2F/scripts.pory"
	.string "Cooled right down.$"
