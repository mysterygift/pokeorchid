SeviiBronzeShrine_MapScripts::
# 3 "data/maps/SeviiBronzeShrine/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SeviiBronzeShrine_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SeviiBronzeShrine_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/SeviiBronzeShrine/scripts.pory"
	goto_if_unset FLAG_SEVII_ARC_FINISHED, SeviiBronzeShrine_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 4 "data/maps/SeviiBronzeShrine/scripts.pory"
	goto_if_set FLAG_SEVII_CAUGHT_LUGIA, SeviiBronzeShrine_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

SeviiBronzeShrine_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/SeviiBronzeShrine/scripts.pory"
	setflag FLAG_TEMP_11
	return


SeviiBronzeShrine_EventScript_SageStops::
# 15 "data/maps/SeviiBronzeShrine/scripts.pory"
	goto_if_set FLAG_SEVII_BRONZE_SAGE, SeviiBronzeShrine_EventScript_SageStops_2
# 15 "data/maps/SeviiBronzeShrine/scripts.pory"
	goto_if_set FLAG_TEMP_11, SeviiBronzeShrine_EventScript_SageStops_2
# 18 "data/maps/SeviiBronzeShrine/scripts.pory"
	lockall
# 19 "data/maps/SeviiBronzeShrine/scripts.pory"
	playse SE_PIN
# 20 "data/maps/SeviiBronzeShrine/scripts.pory"
	applymovement LOCALID_BRONZE_SAGE, Common_Movement_ExclamationMark
# 21 "data/maps/SeviiBronzeShrine/scripts.pory"
	waitmovement 0
# 22 "data/maps/SeviiBronzeShrine/scripts.pory"
	msgbox SeviiBronzeShrine_EventScript_SageStops_Text_0
# 23 "data/maps/SeviiBronzeShrine/scripts.pory"
	msgbox Sevii_Text_ShrineSage
# 24 "data/maps/SeviiBronzeShrine/scripts.pory"
	setflag FLAG_SEVII_BRONZE_SAGE
# 25 "data/maps/SeviiBronzeShrine/scripts.pory"
	releaseall
	return

SeviiBronzeShrine_EventScript_SageStops_2:
	end


SeviiBronzeShrine_EventScript_Sage::
# 29 "data/maps/SeviiBronzeShrine/scripts.pory"
	lock
# 30 "data/maps/SeviiBronzeShrine/scripts.pory"
	faceplayer
# 31 "data/maps/SeviiBronzeShrine/scripts.pory"
	goto_if_set FLAG_SEVII_CAUGHT_LUGIA, SeviiBronzeShrine_EventScript_Sage_2
# 33 "data/maps/SeviiBronzeShrine/scripts.pory"
	goto_if_unset FLAG_SEVII_ARC_FINISHED, SeviiBronzeShrine_EventScript_Sage_3
# 36 "data/maps/SeviiBronzeShrine/scripts.pory"
	msgbox Sevii_Text_ShrineSage
# 37 "data/maps/SeviiBronzeShrine/scripts.pory"
	setflag FLAG_SEVII_BRONZE_SAGE
SeviiBronzeShrine_EventScript_Sage_1:
# 39 "data/maps/SeviiBronzeShrine/scripts.pory"
	release
	return

SeviiBronzeShrine_EventScript_Sage_2:
# 32 "data/maps/SeviiBronzeShrine/scripts.pory"
	msgbox SeviiBronzeShrine_EventScript_Sage_Text_0
	goto SeviiBronzeShrine_EventScript_Sage_1

SeviiBronzeShrine_EventScript_Sage_3:
# 34 "data/maps/SeviiBronzeShrine/scripts.pory"
	msgbox SeviiBronzeShrine_EventScript_Sage_Text_1
	goto SeviiBronzeShrine_EventScript_Sage_1


SeviiBronzeShrine_EventScript_Lugia::
# 43 "data/maps/SeviiBronzeShrine/scripts.pory"
	lock
# 44 "data/maps/SeviiBronzeShrine/scripts.pory"
	goto_if_unset FLAG_SEVII_BRONZE_SAGE, SeviiBronzeShrine_EventScript_Lugia_2
SeviiBronzeShrine_EventScript_Lugia_1:
# 48 "data/maps/SeviiBronzeShrine/scripts.pory"
	msgbox SeviiBronzeShrine_EventScript_Lugia_Text_0
# 49 "data/maps/SeviiBronzeShrine/scripts.pory"
	closemessage
# 50 "data/maps/SeviiBronzeShrine/scripts.pory"
	playmoncry SPECIES_LUGIA, CRY_MODE_ENCOUNTER
# 51 "data/maps/SeviiBronzeShrine/scripts.pory"
	delay 40
# 52 "data/maps/SeviiBronzeShrine/scripts.pory"
	waitmoncry
# 53 "data/maps/SeviiBronzeShrine/scripts.pory"
	setwildbattle SPECIES_LUGIA, 75
# 54 "data/maps/SeviiBronzeShrine/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 55 "data/maps/SeviiBronzeShrine/scripts.pory"
	waitstate
# 56 "data/maps/SeviiBronzeShrine/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 57 "data/maps/SeviiBronzeShrine/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq SeviiBronzeShrine_EventScript_Lugia_5
SeviiBronzeShrine_EventScript_Lugia_4:
# 60 "data/maps/SeviiBronzeShrine/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 61 "data/maps/SeviiBronzeShrine/scripts.pory"
	removeobject LOCALID_BRONZE_LUGIA
# 62 "data/maps/SeviiBronzeShrine/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 63 "data/maps/SeviiBronzeShrine/scripts.pory"
	goto_if_set FLAG_SEVII_CAUGHT_LUGIA, SeviiBronzeShrine_EventScript_Lugia_8
# 66 "data/maps/SeviiBronzeShrine/scripts.pory"
	msgbox SeviiBronzeShrine_EventScript_Lugia_Text_1
SeviiBronzeShrine_EventScript_Lugia_7:
# 68 "data/maps/SeviiBronzeShrine/scripts.pory"
	release
	return

SeviiBronzeShrine_EventScript_Lugia_2:
# 45 "data/maps/SeviiBronzeShrine/scripts.pory"
	msgbox Sevii_Text_ShrineSage
# 46 "data/maps/SeviiBronzeShrine/scripts.pory"
	setflag FLAG_SEVII_BRONZE_SAGE
	goto SeviiBronzeShrine_EventScript_Lugia_1

SeviiBronzeShrine_EventScript_Lugia_5:
# 58 "data/maps/SeviiBronzeShrine/scripts.pory"
	setflag FLAG_SEVII_CAUGHT_LUGIA
	goto SeviiBronzeShrine_EventScript_Lugia_4

SeviiBronzeShrine_EventScript_Lugia_8:
# 64 "data/maps/SeviiBronzeShrine/scripts.pory"
	call Sevii_EventScript_BothBirds
	goto SeviiBronzeShrine_EventScript_Lugia_7


Sevii_EventScript_BothBirds::
# 73 "data/maps/SeviiBronzeShrine/scripts.pory"
	goto_if_set FLAG_SEVII_CAUGHT_LUGIA, Sevii_EventScript_BothBirds_4
Sevii_EventScript_BothBirds_1:
	return

Sevii_EventScript_BothBirds_2:
# 74 "data/maps/SeviiBronzeShrine/scripts.pory"
	setflag FLAG_SEVII_TRENCH_OPEN
# 75 "data/maps/SeviiBronzeShrine/scripts.pory"
	setvar VAR_0x8004, 2
# 76 "data/maps/SeviiBronzeShrine/scripts.pory"
	setvar VAR_0x8005, 2
# 77 "data/maps/SeviiBronzeShrine/scripts.pory"
	setvar VAR_0x8006, 16
# 78 "data/maps/SeviiBronzeShrine/scripts.pory"
	setvar VAR_0x8007, 3
# 79 "data/maps/SeviiBronzeShrine/scripts.pory"
	special ShakeCamera
# 80 "data/maps/SeviiBronzeShrine/scripts.pory"
	waitstate
# 81 "data/maps/SeviiBronzeShrine/scripts.pory"
	msgbox Sevii_EventScript_BothBirds_Text_0
	goto Sevii_EventScript_BothBirds_1

Sevii_EventScript_BothBirds_3:
# 73 "data/maps/SeviiBronzeShrine/scripts.pory"
	goto_if_unset FLAG_SEVII_TRENCH_OPEN, Sevii_EventScript_BothBirds_2
	goto Sevii_EventScript_BothBirds_1

Sevii_EventScript_BothBirds_4:
# 73 "data/maps/SeviiBronzeShrine/scripts.pory"
	goto_if_set FLAG_SEVII_CAUGHT_HO_OH, Sevii_EventScript_BothBirds_3
	goto Sevii_EventScript_BothBirds_1


SeviiBronzeShrine_EventScript_SageStops_Text_0:
# 22 "data/maps/SeviiBronzeShrine/scripts.pory"
	.string "Through the whirlpools, and all the way\n"
	.string "in here. Then you'd better hear what\l"
	.string "I've been keeping.$"

SeviiBronzeShrine_EventScript_Sage_Text_0:
# 32 "data/maps/SeviiBronzeShrine/scripts.pory"
	.string "It went with you. Then it saw something\n"
	.string "in you worth the trouble.\p"
	.string "The shrine will keep. It's kept this\n"
	.string "long.$"

SeviiBronzeShrine_EventScript_Sage_Text_1:
# 34 "data/maps/SeviiBronzeShrine/scripts.pory"
	.string "Nobody's come in through the whirlpools\n"
	.string "in my lifetime. The bronze bell hasn't\l"
	.string "rung in longer than that.$"

SeviiBronzeShrine_EventScript_Lugia_Text_0:
# 48 "data/maps/SeviiBronzeShrine/scripts.pory"
	.string "Lugia is resting with its wings folded.\n"
	.string "The air round it is very still.$"

SeviiBronzeShrine_EventScript_Lugia_Text_1:
# 66 "data/maps/SeviiBronzeShrine/scripts.pory"
	.string "Lugia has gone out over the sea. It'll\n"
	.string "come back here to rest.$"

Sevii_EventScript_BothBirds_Text_0:
# 81 "data/maps/SeviiBronzeShrine/scripts.pory"
	.string "The ground shook, far off and deep\n"
	.string "down. Something under the sea, and\l"
	.string "under the mountain, has turned over in\l"
	.string "its sleep.$"

Sevii_Text_ShrineSage::
# 10 "data/maps/SeviiBronzeShrine/scripts.pory"
	.string "A great power has awoken in the world,\n"
	.string "and these two Pokémon have returned to\l"
	.string "these sacred shrines to rest in wait of\l"
	.string "the battle to come.$"
