LakeRasa_Cave_MapScripts::
# 3 "data/maps/LakeRasa_Cave/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, LakeRasa_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

LakeRasa_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/LakeRasa_Cave/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, LakeRasa_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 4 "data/maps/LakeRasa_Cave/scripts.pory"
	goto_if_set FLAG_CAUGHT_MESPRIT, LakeRasa_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

LakeRasa_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/LakeRasa_Cave/scripts.pory"
	setflag FLAG_TEMP_11
	return


LakeRasa_Cave_EventScript_Mesprit::
# 11 "data/maps/LakeRasa_Cave/scripts.pory"
	lock
# 12 "data/maps/LakeRasa_Cave/scripts.pory"
	faceplayer
# 13 "data/maps/LakeRasa_Cave/scripts.pory"
	msgbox LakeRasa_Cave_EventScript_Mesprit_Text_0
# 14 "data/maps/LakeRasa_Cave/scripts.pory"
	closemessage
# 15 "data/maps/LakeRasa_Cave/scripts.pory"
	playmoncry SPECIES_MESPRIT, CRY_MODE_ENCOUNTER
# 16 "data/maps/LakeRasa_Cave/scripts.pory"
	delay 40
# 17 "data/maps/LakeRasa_Cave/scripts.pory"
	waitmoncry
# 18 "data/maps/LakeRasa_Cave/scripts.pory"
	setwildbattle SPECIES_MESPRIT, 70
# 19 "data/maps/LakeRasa_Cave/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 20 "data/maps/LakeRasa_Cave/scripts.pory"
	waitstate
# 21 "data/maps/LakeRasa_Cave/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 22 "data/maps/LakeRasa_Cave/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq LakeRasa_Cave_EventScript_Mesprit_2
LakeRasa_Cave_EventScript_Mesprit_1:
# 25 "data/maps/LakeRasa_Cave/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 26 "data/maps/LakeRasa_Cave/scripts.pory"
	removeobject LOCALID_LAKE_RASA_MESPRIT
# 27 "data/maps/LakeRasa_Cave/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 28 "data/maps/LakeRasa_Cave/scripts.pory"
	goto_if_unset FLAG_CAUGHT_MESPRIT, LakeRasa_Cave_EventScript_Mesprit_5
LakeRasa_Cave_EventScript_Mesprit_4:
# 31 "data/maps/LakeRasa_Cave/scripts.pory"
	release
	return

LakeRasa_Cave_EventScript_Mesprit_2:
# 23 "data/maps/LakeRasa_Cave/scripts.pory"
	setflag FLAG_CAUGHT_MESPRIT
	goto LakeRasa_Cave_EventScript_Mesprit_1

LakeRasa_Cave_EventScript_Mesprit_5:
# 29 "data/maps/LakeRasa_Cave/scripts.pory"
	msgbox LakeRasa_Cave_EventScript_Mesprit_Text_1
	goto LakeRasa_Cave_EventScript_Mesprit_4


LakeRasa_Cave_EventScript_Mesprit_Text_0:
# 13 "data/maps/LakeRasa_Cave/scripts.pory"
	.string "The air in here is warm, and there's a\n"
	.string "feeling in it that isn't yours.$"

LakeRasa_Cave_EventScript_Mesprit_Text_1:
# 29 "data/maps/LakeRasa_Cave/scripts.pory"
	.string "It's gone, and it took the feeling with\n"
	.string "it. Your face is wet.$"
