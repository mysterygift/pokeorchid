AshfallCave_B4F_MapScripts::
# 3 "data/maps/AshfallCave_B4F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AshfallCave_B4F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

AshfallCave_B4F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/AshfallCave_B4F/scripts.pory"
	setflag FLAG_TEMP_11
	return


AshfallCave_EventScript_Footprints::
# 9 "data/maps/AshfallCave_B4F/scripts.pory"
	lock
# 10 "data/maps/AshfallCave_B4F/scripts.pory"
	goto_if_set FLAG_CAUGHT_HEATRAN, AshfallCave_EventScript_Footprints_2
	checkitem ITEM_MAGMA_STONE
# 0 "data/maps/AshfallCave_B4F/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq AshfallCave_EventScript_Footprints_5
# 20 "data/maps/AshfallCave_B4F/scripts.pory"
	msgbox AshfallCave_EventScript_Footprints_Text_2, MSGBOX_DEFAULT
# 21 "data/maps/AshfallCave_B4F/scripts.pory"
	closemessage
# 22 "data/maps/AshfallCave_B4F/scripts.pory"
	playse SE_M_FLAME_WHEEL
# 23 "data/maps/AshfallCave_B4F/scripts.pory"
	waitse
# 24 "data/maps/AshfallCave_B4F/scripts.pory"
	clearflag FLAG_TEMP_11
# 25 "data/maps/AshfallCave_B4F/scripts.pory"
	addobject LOCALID_ASHFALL_HEATRAN
# 26 "data/maps/AshfallCave_B4F/scripts.pory"
	playmoncry SPECIES_HEATRAN, CRY_MODE_ENCOUNTER
# 27 "data/maps/AshfallCave_B4F/scripts.pory"
	delay 40
# 28 "data/maps/AshfallCave_B4F/scripts.pory"
	waitmoncry
# 29 "data/maps/AshfallCave_B4F/scripts.pory"
	setwildbattle SPECIES_HEATRAN, 75
# 30 "data/maps/AshfallCave_B4F/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 31 "data/maps/AshfallCave_B4F/scripts.pory"
	waitstate
# 32 "data/maps/AshfallCave_B4F/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 33 "data/maps/AshfallCave_B4F/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq AshfallCave_EventScript_Footprints_8
AshfallCave_EventScript_Footprints_7:
# 36 "data/maps/AshfallCave_B4F/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 37 "data/maps/AshfallCave_B4F/scripts.pory"
	removeobject LOCALID_ASHFALL_HEATRAN
# 38 "data/maps/AshfallCave_B4F/scripts.pory"
	setflag FLAG_TEMP_11
# 39 "data/maps/AshfallCave_B4F/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 40 "data/maps/AshfallCave_B4F/scripts.pory"
	goto_if_unset FLAG_CAUGHT_HEATRAN, AshfallCave_EventScript_Footprints_11
AshfallCave_EventScript_Footprints_10:
# 43 "data/maps/AshfallCave_B4F/scripts.pory"
	release
	return

AshfallCave_EventScript_Footprints_2:
# 11 "data/maps/AshfallCave_B4F/scripts.pory"
	msgbox AshfallCave_EventScript_Footprints_Text_0, MSGBOX_DEFAULT
# 12 "data/maps/AshfallCave_B4F/scripts.pory"
	release
	end

AshfallCave_EventScript_Footprints_5:
# 16 "data/maps/AshfallCave_B4F/scripts.pory"
	msgbox AshfallCave_EventScript_Footprints_Text_1, MSGBOX_DEFAULT
# 17 "data/maps/AshfallCave_B4F/scripts.pory"
	release
	end

AshfallCave_EventScript_Footprints_8:
# 34 "data/maps/AshfallCave_B4F/scripts.pory"
	setflag FLAG_CAUGHT_HEATRAN
	goto AshfallCave_EventScript_Footprints_7

AshfallCave_EventScript_Footprints_11:
# 41 "data/maps/AshfallCave_B4F/scripts.pory"
	msgbox AshfallCave_EventScript_Footprints_Text_3, MSGBOX_DEFAULT
	goto AshfallCave_EventScript_Footprints_10


AshfallCave_EventScript_Footprints_Text_0:
# 11 "data/maps/AshfallCave_B4F/scripts.pory"
	.string "Two huge footprints, sunk deep in the\n"
	.string "rock. They're still warm.$"

AshfallCave_EventScript_Footprints_Text_1:
# 16 "data/maps/AshfallCave_B4F/scripts.pory"
	.string "Two huge footprints, sunk deep in the\n"
	.string "rock. They're cold, as if they were\l"
	.string "waiting for something hot.$"

AshfallCave_EventScript_Footprints_Text_2:
# 20 "data/maps/AshfallCave_B4F/scripts.pory"
	.string "The Magma Stone is burning in your Bag!\n"
	.string "The footprints start to glow...$"

AshfallCave_EventScript_Footprints_Text_3:
# 41 "data/maps/AshfallCave_B4F/scripts.pory"
	.string "It sank back into the rock. The\n"
	.string "footprints are still glowing.$"
