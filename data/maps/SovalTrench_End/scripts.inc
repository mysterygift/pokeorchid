SovalTrench_End_MapScripts::
# 2 "data/maps/SovalTrench_End/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SovalTrench_End_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SovalTrench_End_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/SovalTrench_End/scripts.pory"
	goto_if_set FLAG_SEVII_CAUGHT_KYOGRE, SovalTrench_End_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

SovalTrench_End_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/SovalTrench_End/scripts.pory"
	setflag FLAG_TEMP_11
	return


SovalTrench_End_EventScript_Kyogre::
# 10 "data/maps/SovalTrench_End/scripts.pory"
	goto_if_set FLAG_TEMP_11, SovalTrench_End_EventScript_Kyogre_2
# 13 "data/maps/SovalTrench_End/scripts.pory"
	lockall
# 14 "data/maps/SovalTrench_End/scripts.pory"
	msgbox SovalTrench_End_EventScript_Kyogre_Text_0
# 15 "data/maps/SovalTrench_End/scripts.pory"
	closemessage
# 16 "data/maps/SovalTrench_End/scripts.pory"
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
# 17 "data/maps/SovalTrench_End/scripts.pory"
	delay 40
# 18 "data/maps/SovalTrench_End/scripts.pory"
	waitmoncry
# 19 "data/maps/SovalTrench_End/scripts.pory"
	setwildbattle SPECIES_KYOGRE, 80
# 20 "data/maps/SovalTrench_End/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 21 "data/maps/SovalTrench_End/scripts.pory"
	waitstate
# 22 "data/maps/SovalTrench_End/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 23 "data/maps/SovalTrench_End/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq SovalTrench_End_EventScript_Kyogre_5
SovalTrench_End_EventScript_Kyogre_4:
# 26 "data/maps/SovalTrench_End/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 27 "data/maps/SovalTrench_End/scripts.pory"
	removeobject LOCALID_TRENCH_KYOGRE
# 28 "data/maps/SovalTrench_End/scripts.pory"
	setflag FLAG_TEMP_11
# 29 "data/maps/SovalTrench_End/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 30 "data/maps/SovalTrench_End/scripts.pory"
	goto_if_unset FLAG_SEVII_CAUGHT_KYOGRE, SovalTrench_End_EventScript_Kyogre_8
SovalTrench_End_EventScript_Kyogre_7:
# 33 "data/maps/SovalTrench_End/scripts.pory"
	releaseall
	return

SovalTrench_End_EventScript_Kyogre_2:
	end

SovalTrench_End_EventScript_Kyogre_5:
# 24 "data/maps/SovalTrench_End/scripts.pory"
	setflag FLAG_SEVII_CAUGHT_KYOGRE
	goto SovalTrench_End_EventScript_Kyogre_4

SovalTrench_End_EventScript_Kyogre_8:
# 31 "data/maps/SovalTrench_End/scripts.pory"
	msgbox SovalTrench_End_EventScript_Kyogre_Text_1
	goto SovalTrench_End_EventScript_Kyogre_7


SovalTrench_End_EventScript_Kyogre_Text_0:
# 14 "data/maps/SovalTrench_End/scripts.pory"
	.string "Kyogre is lying in the dark water. It\n"
	.string "breathes out, and the whole cave seems\l"
	.string "to breathe with it.$"

SovalTrench_End_EventScript_Kyogre_Text_1:
# 31 "data/maps/SovalTrench_End/scripts.pory"
	.string "Kyogre has slipped away under the\n"
	.string "water. The sea in here is still rocking.$"
