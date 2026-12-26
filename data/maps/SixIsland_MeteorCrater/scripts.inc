SixIsland_MeteorCrater_MapScripts::
# 8 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_MeteorCrater_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 21 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	map_script MAP_SCRIPT_ON_RETURN_TO_FIELD, SixIsland_MeteorCrater_MapScripts_MAP_SCRIPT_ON_RETURN_TO_FIELD
	.byte 0

SixIsland_MeteorCrater_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	clearflag FLAG_WILD_NO_CATCHING
# 10 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setvar VAR_DEOXYS_ROCK_STEP_COUNT, 0
# 11 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setvar VAR_DEOXYS_ROCK_LEVEL, 0
# 12 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_TEMP_12
# 13 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_TEMP_13
# 14 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_TEMP_14
# 15 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_TEMP_15
# 16 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto_if_set FLAG_DEOXYS_ROCK_COMPLETE, SixIsland_MeteorCrater_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

SixIsland_MeteorCrater_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 17 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_TEMP_11
# 18 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	call SixIsland_MeteorCrater_EventScript_ShowForm
	return

SixIsland_MeteorCrater_MapScripts_MAP_SCRIPT_ON_RETURN_TO_FIELD:
# 22 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	special SetDeoxysRockPalette
	return


SixIsland_MeteorCrater_EventScript_ShowForm::
# 28 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto_if_set FLAG_CAUGHT_DEOXYS, SixIsland_MeteorCrater_EventScript_ShowForm_1
# 30 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto_if_set FLAG_DEOXYS_BEAT_SPEED, SixIsland_MeteorCrater_EventScript_ShowForm_2
# 32 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto_if_set FLAG_DEOXYS_BEAT_DEFENSE, SixIsland_MeteorCrater_EventScript_ShowForm_3
# 34 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto_if_set FLAG_DEOXYS_BEAT_ATTACK, SixIsland_MeteorCrater_EventScript_ShowForm_4
# 37 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	clearflag FLAG_TEMP_12
	return

SixIsland_MeteorCrater_EventScript_ShowForm_1:
	return

SixIsland_MeteorCrater_EventScript_ShowForm_2:
# 31 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	clearflag FLAG_TEMP_15
	return

SixIsland_MeteorCrater_EventScript_ShowForm_3:
# 33 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	clearflag FLAG_TEMP_14
	return

SixIsland_MeteorCrater_EventScript_ShowForm_4:
# 35 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	clearflag FLAG_TEMP_13
	return


SixIsland_MeteorCrater_EventScript_Triangle::
# 42 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	lock
# 43 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	faceplayer
# 44 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	special DoDeoxysRockInteraction
# 45 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	switch VAR_RESULT
# 46 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	case DEOXYS_ROCK_SOLVED, SixIsland_MeteorCrater_EventScript_Triangle_3
SixIsland_MeteorCrater_EventScript_Triangle_1:
# 49 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	release
	return

SixIsland_MeteorCrater_EventScript_Triangle_3:
# 47 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto SixIsland_MeteorCrater_EventScript_Breaks
	goto SixIsland_MeteorCrater_EventScript_Triangle_1


SixIsland_MeteorCrater_EventScript_Breaks::
# 54 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	waitse
# 55 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setfieldeffectargument 0, LOCALID_CRATER_TRIANGLE
# 56 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setfieldeffectargument 1, MAP_NUM ( MAP_SIX_ISLAND_METEOR_CRATER )
# 57 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setfieldeffectargument 2, MAP_GROUP ( MAP_SIX_ISLAND_METEOR_CRATER )
# 58 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	dofieldeffect FLDEFF_DESTROY_DEOXYS_ROCK
# 59 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	playbgm MUS_RG_ENCOUNTER_DEOXYS, FALSE
# 60 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	waitfieldeffect FLDEFF_DESTROY_DEOXYS_ROCK
# 61 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_TEMP_11
# 62 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setobjectxyperm LOCALID_CRATER_DEOXYS_ATTACK, 13, 5
# 63 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	addobject LOCALID_CRATER_DEOXYS_ATTACK
# 64 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	applymovement LOCALID_CRATER_DEOXYS_ATTACK, SixIsland_MeteorCrater_Movement_ComeDown
# 65 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	waitmovement 0
# 66 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setobjectxyperm LOCALID_CRATER_DEOXYS_ATTACK, 13, 10
# 67 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	clearflag FLAG_TEMP_12
# 68 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto SixIsland_MeteorCrater_EventScript_Battle
	return


# 71 "data/maps/SixIsland_MeteorCrater/scripts.pory"
SixIsland_MeteorCrater_Movement_ComeDown:
# 72 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	walk_slow_down
# 72 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	walk_slow_down
# 72 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	walk_slow_down
# 72 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	walk_slow_down
# 72 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	walk_slow_down
	step_end

SixIsland_MeteorCrater_EventScript_Deoxys::
# 76 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	lock
# 77 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	faceplayer
# 78 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto SixIsland_MeteorCrater_EventScript_Battle
	return


SixIsland_MeteorCrater_EventScript_Battle::
# 83 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto_if_set FLAG_DEOXYS_BEAT_SPEED, SixIsland_MeteorCrater_EventScript_Battle_2
# 85 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto_if_set FLAG_DEOXYS_BEAT_DEFENSE, SixIsland_MeteorCrater_EventScript_Battle_3
# 87 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto_if_set FLAG_DEOXYS_BEAT_ATTACK, SixIsland_MeteorCrater_EventScript_Battle_4
# 90 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setvar VAR_0x8004, SPECIES_DEOXYS_ATTACK
SixIsland_MeteorCrater_EventScript_Battle_1:
# 92 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	playmoncry VAR_0x8004, CRY_MODE_ENCOUNTER
# 93 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	delay 40
# 94 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	waitmoncry
# 95 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	compare VAR_0x8004, SPECIES_DEOXYS_NORMAL
	goto_if_eq SixIsland_MeteorCrater_EventScript_Battle_10
# 97 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	compare VAR_0x8004, SPECIES_DEOXYS_SPEED
	goto_if_eq SixIsland_MeteorCrater_EventScript_Battle_11
# 100 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	compare VAR_0x8004, SPECIES_DEOXYS_DEFENSE
	goto_if_eq SixIsland_MeteorCrater_EventScript_Battle_12
# 104 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setwildbattle SPECIES_DEOXYS_ATTACK, 72
# 105 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_WILD_NO_CATCHING
SixIsland_MeteorCrater_EventScript_Battle_9:
# 107 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 108 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	clearflag FLAG_WILD_NO_CATCHING
# 109 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 110 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto_if_set FLAG_DEOXYS_BEAT_SPEED, SixIsland_MeteorCrater_EventScript_Battle_18
SixIsland_MeteorCrater_EventScript_Battle_17:
# 113 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne SixIsland_MeteorCrater_EventScript_Battle_21
# 120 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	delay 20
# 121 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	playse SE_RG_DEOXYS_MOVE
# 122 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 123 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto_if_set FLAG_DEOXYS_BEAT_DEFENSE, SixIsland_MeteorCrater_EventScript_Battle_24
# 128 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto_if_set FLAG_DEOXYS_BEAT_ATTACK, SixIsland_MeteorCrater_EventScript_Battle_25
# 134 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_DEOXYS_BEAT_ATTACK
# 135 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	removeobject LOCALID_CRATER_DEOXYS_ATTACK
# 136 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	addobject LOCALID_CRATER_DEOXYS_DEFENSE
# 137 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	clearflag FLAG_TEMP_13
SixIsland_MeteorCrater_EventScript_Battle_23:
# 139 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 140 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	msgbox SixIsland_MeteorCrater_EventScript_Battle_Text_1
# 141 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	release
	return

SixIsland_MeteorCrater_EventScript_Battle_2:
# 84 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setvar VAR_0x8004, SPECIES_DEOXYS_NORMAL
	goto SixIsland_MeteorCrater_EventScript_Battle_1

SixIsland_MeteorCrater_EventScript_Battle_3:
# 86 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setvar VAR_0x8004, SPECIES_DEOXYS_SPEED
	goto SixIsland_MeteorCrater_EventScript_Battle_1

SixIsland_MeteorCrater_EventScript_Battle_4:
# 88 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setvar VAR_0x8004, SPECIES_DEOXYS_DEFENSE
	goto SixIsland_MeteorCrater_EventScript_Battle_1

SixIsland_MeteorCrater_EventScript_Battle_10:
# 96 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setwildbattle SPECIES_DEOXYS_NORMAL, 75
	goto SixIsland_MeteorCrater_EventScript_Battle_9

SixIsland_MeteorCrater_EventScript_Battle_11:
# 98 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setwildbattle SPECIES_DEOXYS_SPEED, 72
# 99 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_WILD_NO_CATCHING
	goto SixIsland_MeteorCrater_EventScript_Battle_9

SixIsland_MeteorCrater_EventScript_Battle_12:
# 101 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setwildbattle SPECIES_DEOXYS_DEFENSE, 72
# 102 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_WILD_NO_CATCHING
	goto SixIsland_MeteorCrater_EventScript_Battle_9

SixIsland_MeteorCrater_EventScript_Battle_18:
# 111 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto SixIsland_MeteorCrater_EventScript_AfterNormal
	goto SixIsland_MeteorCrater_EventScript_Battle_17

SixIsland_MeteorCrater_EventScript_Battle_21:
# 115 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	msgbox SixIsland_MeteorCrater_EventScript_Battle_Text_0
# 116 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	release
	end

SixIsland_MeteorCrater_EventScript_Battle_24:
# 124 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_DEOXYS_BEAT_SPEED
# 125 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	removeobject LOCALID_CRATER_DEOXYS_SPEED
# 126 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	addobject LOCALID_CRATER_DEOXYS_NORMAL
# 127 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	clearflag FLAG_TEMP_15
	goto SixIsland_MeteorCrater_EventScript_Battle_23

SixIsland_MeteorCrater_EventScript_Battle_25:
# 129 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_DEOXYS_BEAT_DEFENSE
# 130 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	removeobject LOCALID_CRATER_DEOXYS_DEFENSE
# 131 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	addobject LOCALID_CRATER_DEOXYS_SPEED
# 132 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	clearflag FLAG_TEMP_14
	goto SixIsland_MeteorCrater_EventScript_Battle_23


SixIsland_MeteorCrater_EventScript_AfterNormal::
# 145 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq SixIsland_MeteorCrater_EventScript_AfterNormal_2
SixIsland_MeteorCrater_EventScript_AfterNormal_1:
# 148 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 149 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	removeobject LOCALID_CRATER_DEOXYS_NORMAL
# 150 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 151 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	goto_if_unset FLAG_CAUGHT_DEOXYS, SixIsland_MeteorCrater_EventScript_AfterNormal_5
SixIsland_MeteorCrater_EventScript_AfterNormal_4:
# 154 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	release
	return

SixIsland_MeteorCrater_EventScript_AfterNormal_2:
# 146 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	setflag FLAG_CAUGHT_DEOXYS
	goto SixIsland_MeteorCrater_EventScript_AfterNormal_1

SixIsland_MeteorCrater_EventScript_AfterNormal_5:
# 152 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	msgbox SixIsland_MeteorCrater_EventScript_AfterNormal_Text_0
	goto SixIsland_MeteorCrater_EventScript_AfterNormal_4


SixIsland_MeteorCrater_EventScript_Battle_Text_0:
# 115 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	.string "Deoxys is still floating over the\n"
	.string "crater, watching you.$"

SixIsland_MeteorCrater_EventScript_Battle_Text_1:
# 140 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	.string "Deoxys changed its shape!$"

SixIsland_MeteorCrater_EventScript_AfterNormal_Text_0:
# 152 "data/maps/SixIsland_MeteorCrater/scripts.pory"
	.string "Deoxys shot up out of the crater. The\n"
	.string "meteorite is still humming. It'll be back.$"
