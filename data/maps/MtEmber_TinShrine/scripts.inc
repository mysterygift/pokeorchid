MtEmber_TinShrine_MapScripts::
# 2 "data/maps/MtEmber_TinShrine/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtEmber_TinShrine_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtEmber_TinShrine_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/MtEmber_TinShrine/scripts.pory"
	goto_if_unset FLAG_SEVII_ARC_FINISHED, MtEmber_TinShrine_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 3 "data/maps/MtEmber_TinShrine/scripts.pory"
	goto_if_set FLAG_SEVII_CAUGHT_HO_OH, MtEmber_TinShrine_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

MtEmber_TinShrine_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/MtEmber_TinShrine/scripts.pory"
	setflag FLAG_TEMP_11
	return


MtEmber_TinShrine_EventScript_SageStops::
# 10 "data/maps/MtEmber_TinShrine/scripts.pory"
	goto_if_set FLAG_SEVII_TIN_SAGE, MtEmber_TinShrine_EventScript_SageStops_2
# 10 "data/maps/MtEmber_TinShrine/scripts.pory"
	goto_if_set FLAG_TEMP_11, MtEmber_TinShrine_EventScript_SageStops_2
# 13 "data/maps/MtEmber_TinShrine/scripts.pory"
	lockall
# 14 "data/maps/MtEmber_TinShrine/scripts.pory"
	turnobject LOCALID_TIN_SAGE, DIR_NORTH
# 15 "data/maps/MtEmber_TinShrine/scripts.pory"
	playse SE_PIN
# 16 "data/maps/MtEmber_TinShrine/scripts.pory"
	applymovement LOCALID_TIN_SAGE, Common_Movement_ExclamationMark
# 17 "data/maps/MtEmber_TinShrine/scripts.pory"
	waitmovement 0
# 18 "data/maps/MtEmber_TinShrine/scripts.pory"
	msgbox MtEmber_TinShrine_EventScript_SageStops_Text_0
# 19 "data/maps/MtEmber_TinShrine/scripts.pory"
	msgbox Sevii_Text_ShrineSage
# 20 "data/maps/MtEmber_TinShrine/scripts.pory"
	setflag FLAG_SEVII_TIN_SAGE
# 21 "data/maps/MtEmber_TinShrine/scripts.pory"
	releaseall
	return

MtEmber_TinShrine_EventScript_SageStops_2:
	end


MtEmber_TinShrine_EventScript_Sage::
# 25 "data/maps/MtEmber_TinShrine/scripts.pory"
	lock
# 26 "data/maps/MtEmber_TinShrine/scripts.pory"
	faceplayer
# 27 "data/maps/MtEmber_TinShrine/scripts.pory"
	goto_if_set FLAG_SEVII_CAUGHT_HO_OH, MtEmber_TinShrine_EventScript_Sage_2
# 30 "data/maps/MtEmber_TinShrine/scripts.pory"
	msgbox Sevii_Text_ShrineSage
# 31 "data/maps/MtEmber_TinShrine/scripts.pory"
	setflag FLAG_SEVII_TIN_SAGE
MtEmber_TinShrine_EventScript_Sage_1:
# 33 "data/maps/MtEmber_TinShrine/scripts.pory"
	release
	return

MtEmber_TinShrine_EventScript_Sage_2:
# 28 "data/maps/MtEmber_TinShrine/scripts.pory"
	msgbox MtEmber_TinShrine_EventScript_Sage_Text_0
	goto MtEmber_TinShrine_EventScript_Sage_1


MtEmber_TinShrine_EventScript_HoOh::
# 37 "data/maps/MtEmber_TinShrine/scripts.pory"
	lock
# 38 "data/maps/MtEmber_TinShrine/scripts.pory"
	goto_if_unset FLAG_SEVII_TIN_SAGE, MtEmber_TinShrine_EventScript_HoOh_2
MtEmber_TinShrine_EventScript_HoOh_1:
# 42 "data/maps/MtEmber_TinShrine/scripts.pory"
	msgbox MtEmber_TinShrine_EventScript_HoOh_Text_0
# 43 "data/maps/MtEmber_TinShrine/scripts.pory"
	closemessage
# 44 "data/maps/MtEmber_TinShrine/scripts.pory"
	playmoncry SPECIES_HO_OH, CRY_MODE_ENCOUNTER
# 45 "data/maps/MtEmber_TinShrine/scripts.pory"
	delay 40
# 46 "data/maps/MtEmber_TinShrine/scripts.pory"
	waitmoncry
# 47 "data/maps/MtEmber_TinShrine/scripts.pory"
	setwildbattle SPECIES_HO_OH, 75
# 48 "data/maps/MtEmber_TinShrine/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 49 "data/maps/MtEmber_TinShrine/scripts.pory"
	waitstate
# 50 "data/maps/MtEmber_TinShrine/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 51 "data/maps/MtEmber_TinShrine/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq MtEmber_TinShrine_EventScript_HoOh_5
MtEmber_TinShrine_EventScript_HoOh_4:
# 54 "data/maps/MtEmber_TinShrine/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 55 "data/maps/MtEmber_TinShrine/scripts.pory"
	removeobject LOCALID_TIN_HO_OH
# 56 "data/maps/MtEmber_TinShrine/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 57 "data/maps/MtEmber_TinShrine/scripts.pory"
	goto_if_set FLAG_SEVII_CAUGHT_HO_OH, MtEmber_TinShrine_EventScript_HoOh_8
# 60 "data/maps/MtEmber_TinShrine/scripts.pory"
	msgbox MtEmber_TinShrine_EventScript_HoOh_Text_1
MtEmber_TinShrine_EventScript_HoOh_7:
# 62 "data/maps/MtEmber_TinShrine/scripts.pory"
	release
	return

MtEmber_TinShrine_EventScript_HoOh_2:
# 39 "data/maps/MtEmber_TinShrine/scripts.pory"
	msgbox Sevii_Text_ShrineSage
# 40 "data/maps/MtEmber_TinShrine/scripts.pory"
	setflag FLAG_SEVII_TIN_SAGE
	goto MtEmber_TinShrine_EventScript_HoOh_1

MtEmber_TinShrine_EventScript_HoOh_5:
# 52 "data/maps/MtEmber_TinShrine/scripts.pory"
	setflag FLAG_SEVII_CAUGHT_HO_OH
	goto MtEmber_TinShrine_EventScript_HoOh_4

MtEmber_TinShrine_EventScript_HoOh_8:
# 58 "data/maps/MtEmber_TinShrine/scripts.pory"
	call Sevii_EventScript_BothBirds
	goto MtEmber_TinShrine_EventScript_HoOh_7


MtEmber_TinShrine_EventScript_SageStops_Text_0:
# 18 "data/maps/MtEmber_TinShrine/scripts.pory"
	.string "Mind the steam. It comes up hottest\n"
	.string "just where you think it won't.\p"
	.string "You've come a long way up to hear an old\n"
	.string "man say this, so here it is.$"

MtEmber_TinShrine_EventScript_Sage_Text_0:
# 28 "data/maps/MtEmber_TinShrine/scripts.pory"
	.string "It flew down off its perch and went\n"
	.string "with you. I'll ring the tin bell for it\l"
	.string "tonight.$"

MtEmber_TinShrine_EventScript_HoOh_Text_0:
# 42 "data/maps/MtEmber_TinShrine/scripts.pory"
	.string "Ho-Oh is resting in the steam. Its\n"
	.string "feathers shine every colour at once.$"

MtEmber_TinShrine_EventScript_HoOh_Text_1:
# 60 "data/maps/MtEmber_TinShrine/scripts.pory"
	.string "Ho-Oh has flown up out of the crater.\n"
	.string "It'll come back here to rest.$"
