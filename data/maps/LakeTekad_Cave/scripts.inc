LakeTekad_Cave_MapScripts::
# 3 "data/maps/LakeTekad_Cave/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, LakeTekad_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

LakeTekad_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/LakeTekad_Cave/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, LakeTekad_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 4 "data/maps/LakeTekad_Cave/scripts.pory"
	goto_if_set FLAG_CAUGHT_AZELF, LakeTekad_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

LakeTekad_Cave_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/LakeTekad_Cave/scripts.pory"
	setflag FLAG_TEMP_11
	return


LakeTekad_Cave_EventScript_Azelf::
# 11 "data/maps/LakeTekad_Cave/scripts.pory"
	lock
# 12 "data/maps/LakeTekad_Cave/scripts.pory"
	faceplayer
# 13 "data/maps/LakeTekad_Cave/scripts.pory"
	msgbox LakeTekad_Cave_EventScript_Azelf_Text_0
# 14 "data/maps/LakeTekad_Cave/scripts.pory"
	closemessage
# 15 "data/maps/LakeTekad_Cave/scripts.pory"
	playmoncry SPECIES_AZELF, CRY_MODE_ENCOUNTER
# 16 "data/maps/LakeTekad_Cave/scripts.pory"
	delay 40
# 17 "data/maps/LakeTekad_Cave/scripts.pory"
	waitmoncry
# 18 "data/maps/LakeTekad_Cave/scripts.pory"
	setwildbattle SPECIES_AZELF, 70
# 19 "data/maps/LakeTekad_Cave/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 20 "data/maps/LakeTekad_Cave/scripts.pory"
	waitstate
# 21 "data/maps/LakeTekad_Cave/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 22 "data/maps/LakeTekad_Cave/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq LakeTekad_Cave_EventScript_Azelf_2
LakeTekad_Cave_EventScript_Azelf_1:
# 25 "data/maps/LakeTekad_Cave/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 26 "data/maps/LakeTekad_Cave/scripts.pory"
	removeobject LOCALID_LAKE_TEKAD_AZELF
# 27 "data/maps/LakeTekad_Cave/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 28 "data/maps/LakeTekad_Cave/scripts.pory"
	goto_if_unset FLAG_CAUGHT_AZELF, LakeTekad_Cave_EventScript_Azelf_5
LakeTekad_Cave_EventScript_Azelf_4:
# 31 "data/maps/LakeTekad_Cave/scripts.pory"
	release
	return

LakeTekad_Cave_EventScript_Azelf_2:
# 23 "data/maps/LakeTekad_Cave/scripts.pory"
	setflag FLAG_CAUGHT_AZELF
	goto LakeTekad_Cave_EventScript_Azelf_1

LakeTekad_Cave_EventScript_Azelf_5:
# 29 "data/maps/LakeTekad_Cave/scripts.pory"
	msgbox LakeTekad_Cave_EventScript_Azelf_Text_1
	goto LakeTekad_Cave_EventScript_Azelf_4


LakeTekad_Cave_EventScript_Azelf_Text_0:
# 13 "data/maps/LakeTekad_Cave/scripts.pory"
	.string "It's hanging in the air with its arms\n"
	.string "folded. It looks as though it's been\l"
	.string "waiting for somebody to make up their\l"
	.string "mind.$"

LakeTekad_Cave_EventScript_Azelf_Text_1:
# 29 "data/maps/LakeTekad_Cave/scripts.pory"
	.string "It's gone. You've never felt less like\n"
	.string "giving up.$"
