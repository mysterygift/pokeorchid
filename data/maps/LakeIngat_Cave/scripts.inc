LakeIngat_Cave_MapScripts::
# 3 "data/maps/LakeIngat_Cave/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, LakeIngat_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

LakeIngat_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/LakeIngat_Cave/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, LakeIngat_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 4 "data/maps/LakeIngat_Cave/scripts.pory"
	goto_if_set FLAG_CAUGHT_UXIE, LakeIngat_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

LakeIngat_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/LakeIngat_Cave/scripts.pory"
	setflag FLAG_TEMP_11
	return


LakeIngat_Cave_EventScript_Uxie::
# 11 "data/maps/LakeIngat_Cave/scripts.pory"
	lock
# 12 "data/maps/LakeIngat_Cave/scripts.pory"
	faceplayer
# 13 "data/maps/LakeIngat_Cave/scripts.pory"
	msgbox LakeIngat_Cave_EventScript_Uxie_Text_0
# 14 "data/maps/LakeIngat_Cave/scripts.pory"
	closemessage
# 15 "data/maps/LakeIngat_Cave/scripts.pory"
	playmoncry SPECIES_UXIE, CRY_MODE_ENCOUNTER
# 16 "data/maps/LakeIngat_Cave/scripts.pory"
	delay 40
# 17 "data/maps/LakeIngat_Cave/scripts.pory"
	waitmoncry
# 18 "data/maps/LakeIngat_Cave/scripts.pory"
	setwildbattle SPECIES_UXIE, 70
# 19 "data/maps/LakeIngat_Cave/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 20 "data/maps/LakeIngat_Cave/scripts.pory"
	waitstate
# 21 "data/maps/LakeIngat_Cave/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 22 "data/maps/LakeIngat_Cave/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq LakeIngat_Cave_EventScript_Uxie_2
LakeIngat_Cave_EventScript_Uxie_1:
# 25 "data/maps/LakeIngat_Cave/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 26 "data/maps/LakeIngat_Cave/scripts.pory"
	removeobject LOCALID_LAKE_INGAT_UXIE
# 27 "data/maps/LakeIngat_Cave/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 28 "data/maps/LakeIngat_Cave/scripts.pory"
	goto_if_unset FLAG_CAUGHT_UXIE, LakeIngat_Cave_EventScript_Uxie_5
LakeIngat_Cave_EventScript_Uxie_4:
# 31 "data/maps/LakeIngat_Cave/scripts.pory"
	release
	return

LakeIngat_Cave_EventScript_Uxie_2:
# 23 "data/maps/LakeIngat_Cave/scripts.pory"
	setflag FLAG_CAUGHT_UXIE
	goto LakeIngat_Cave_EventScript_Uxie_1

LakeIngat_Cave_EventScript_Uxie_5:
# 29 "data/maps/LakeIngat_Cave/scripts.pory"
	msgbox LakeIngat_Cave_EventScript_Uxie_Text_1
	goto LakeIngat_Cave_EventScript_Uxie_4


LakeIngat_Cave_EventScript_Uxie_Text_0:
# 13 "data/maps/LakeIngat_Cave/scripts.pory"
	.string "Its eyes are shut. You have the feeling\n"
	.string "that it knows your name, and the name\l"
	.string "of everyone you've ever met.$"

LakeIngat_Cave_EventScript_Uxie_Text_1:
# 29 "data/maps/LakeIngat_Cave/scripts.pory"
	.string "It's gone. For a moment you can\n"
	.string "remember the whole day, every step of\l"
	.string "it.$"
