MtBatok_UpperFace_MapScripts::
# 4 "data/maps/MtBatok_UpperFace/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtBatok_UpperFace_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtBatok_UpperFace_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/MtBatok_UpperFace/scripts.pory"
	setflag FLAG_TEMP_11
	return


MtBatok_UpperFace_EventScript_Faridah::
# 12 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_FARIDAH, MtBatok_UpperFace_Text_FaridahIntro, MtBatok_UpperFace_Text_FaridahDefeat
# 13 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Faridah_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_Shanti::
# 26 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_SHANTI, MtBatok_UpperFace_Text_ShantiIntro, MtBatok_UpperFace_Text_ShantiDefeat
# 27 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Shanti_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_Goh::
# 40 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_GOH_BATOK, MtBatok_UpperFace_Text_GohIntro, MtBatok_UpperFace_Text_GohDefeat
# 41 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Goh_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_Zainal::
# 54 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_ZAINAL, MtBatok_UpperFace_Text_ZainalIntro, MtBatok_UpperFace_Text_ZainalDefeat
# 55 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Zainal_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_Rajan::
# 68 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_RAJAN_BATOK, MtBatok_UpperFace_Text_RajanIntro, MtBatok_UpperFace_Text_RajanDefeat
# 69 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Rajan_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_WhiteRock::
# 84 "data/maps/MtBatok_UpperFace/scripts.pory"
	lockall
# 85 "data/maps/MtBatok_UpperFace/scripts.pory"
	goto_if_set FLAG_CAUGHT_JIRACHI, MtBatok_UpperFace_EventScript_WhiteRock_2
	checkitem ITEM_WISH_TAG
# 0 "data/maps/MtBatok_UpperFace/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq MtBatok_UpperFace_EventScript_WhiteRock_2
# 90 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_WhiteRock_Text_1, MSGBOX_YESNO
# 91 "data/maps/MtBatok_UpperFace/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq MtBatok_UpperFace_EventScript_WhiteRock_7
# 95 "data/maps/MtBatok_UpperFace/scripts.pory"
	closemessage
# 96 "data/maps/MtBatok_UpperFace/scripts.pory"
	playse SE_M_HEAL_BELL
# 97 "data/maps/MtBatok_UpperFace/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 98 "data/maps/MtBatok_UpperFace/scripts.pory"
	delay 30
# 99 "data/maps/MtBatok_UpperFace/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 100 "data/maps/MtBatok_UpperFace/scripts.pory"
	waitse
# 101 "data/maps/MtBatok_UpperFace/scripts.pory"
	delay 20
# 102 "data/maps/MtBatok_UpperFace/scripts.pory"
	addobject LOCALID_BATOK_JIRACHI
# 103 "data/maps/MtBatok_UpperFace/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 104 "data/maps/MtBatok_UpperFace/scripts.pory"
	compare VAR_0x8005, 9
	goto_if_eq MtBatok_UpperFace_EventScript_WhiteRock_10
# 108 "data/maps/MtBatok_UpperFace/scripts.pory"
	applymovement LOCALID_BATOK_JIRACHI, MtBatok_UpperFace_Movement_JirachiDown6
MtBatok_UpperFace_EventScript_WhiteRock_9:
# 110 "data/maps/MtBatok_UpperFace/scripts.pory"
	waitmovement 0
# 111 "data/maps/MtBatok_UpperFace/scripts.pory"
	delay 20
# 112 "data/maps/MtBatok_UpperFace/scripts.pory"
	playmoncry SPECIES_JIRACHI, CRY_MODE_ENCOUNTER
# 113 "data/maps/MtBatok_UpperFace/scripts.pory"
	delay 40
# 114 "data/maps/MtBatok_UpperFace/scripts.pory"
	waitmoncry
# 115 "data/maps/MtBatok_UpperFace/scripts.pory"
	setwildbattle SPECIES_JIRACHI, 70
# 116 "data/maps/MtBatok_UpperFace/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 117 "data/maps/MtBatok_UpperFace/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 118 "data/maps/MtBatok_UpperFace/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq MtBatok_UpperFace_EventScript_WhiteRock_14
MtBatok_UpperFace_EventScript_WhiteRock_13:
# 121 "data/maps/MtBatok_UpperFace/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 122 "data/maps/MtBatok_UpperFace/scripts.pory"
	removeobject LOCALID_BATOK_JIRACHI
# 123 "data/maps/MtBatok_UpperFace/scripts.pory"
	setflag FLAG_TEMP_11
# 124 "data/maps/MtBatok_UpperFace/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 125 "data/maps/MtBatok_UpperFace/scripts.pory"
	goto_if_unset FLAG_CAUGHT_JIRACHI, MtBatok_UpperFace_EventScript_WhiteRock_17
MtBatok_UpperFace_EventScript_WhiteRock_16:
# 128 "data/maps/MtBatok_UpperFace/scripts.pory"
	releaseall
	return

MtBatok_UpperFace_EventScript_WhiteRock_2:
# 86 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_WhiteRock_Text_0
# 87 "data/maps/MtBatok_UpperFace/scripts.pory"
	releaseall
	end

MtBatok_UpperFace_EventScript_WhiteRock_7:
# 92 "data/maps/MtBatok_UpperFace/scripts.pory"
	releaseall
	end

MtBatok_UpperFace_EventScript_WhiteRock_10:
# 106 "data/maps/MtBatok_UpperFace/scripts.pory"
	applymovement LOCALID_BATOK_JIRACHI, MtBatok_UpperFace_Movement_JirachiDown5
	goto MtBatok_UpperFace_EventScript_WhiteRock_9

MtBatok_UpperFace_EventScript_WhiteRock_14:
# 119 "data/maps/MtBatok_UpperFace/scripts.pory"
	setflag FLAG_CAUGHT_JIRACHI
	goto MtBatok_UpperFace_EventScript_WhiteRock_13

MtBatok_UpperFace_EventScript_WhiteRock_17:
# 126 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_WhiteRock_Text_2
	goto MtBatok_UpperFace_EventScript_WhiteRock_16


# 131 "data/maps/MtBatok_UpperFace/scripts.pory"
MtBatok_UpperFace_Movement_JirachiDown6:
# 132 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 132 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 132 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 132 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 132 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 132 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
	step_end

# 135 "data/maps/MtBatok_UpperFace/scripts.pory"
MtBatok_UpperFace_Movement_JirachiDown5:
# 136 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 136 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 136 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 136 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 136 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
	step_end

MtBatok_UpperFace_EventScript_Faridah_Text_0:
# 13 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Go on, the summit's just ahead.$"

MtBatok_UpperFace_EventScript_Shanti_Text_0:
# 27 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Have you seen the white rock? People\n"
	.string "make wishes there.$"

MtBatok_UpperFace_EventScript_Goh_Text_0:
# 41 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "The summit is just past the last stairs.$"

MtBatok_UpperFace_EventScript_Zainal_Text_0:
# 55 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "There's a quiet spot at the east end of\n"
	.string "the top shelf.$"

MtBatok_UpperFace_EventScript_Rajan_Text_0:
# 69 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "The path ducks into the rock twice\n"
	.string "more.$"

MtBatok_UpperFace_EventScript_WhiteRock_Text_0:
# 86 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "A small white rock, smooth and oddly\n"
	.string "warm to the touch.$"

MtBatok_UpperFace_EventScript_WhiteRock_Text_1:
# 90 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "A small white rock, smooth and oddly\n"
	.string "warm to the touch.\p"
	.string "The Wish Tag is fluttering, though\n"
	.string "there's no wind. Tie it to the rock?$"

MtBatok_UpperFace_EventScript_WhiteRock_Text_2:
# 126 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Jirachi floated up into the sky. The\n"
	.string "Wish Tag blew loose and fluttered back\l"
	.string "to you.$"

MtBatok_UpperFace_Text_FaridahIntro::
# 17 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "The top of Batok! Almost. One more\n"
	.string "battle.$"

MtBatok_UpperFace_Text_FaridahDefeat::
# 21 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "You've earned the view.$"

MtBatok_UpperFace_Text_ShantiIntro::
# 31 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Last shelf before the top. Last chance\n"
	.string "to stop you!$"

MtBatok_UpperFace_Text_ShantiDefeat::
# 35 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "No stopping you, then.$"

MtBatok_UpperFace_Text_GohIntro::
# 45 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Few people make it this high. Show me\n"
	.string "why you did.$"

MtBatok_UpperFace_Text_GohDefeat::
# 49 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Now I know why.$"

MtBatok_UpperFace_Text_ZainalIntro::
# 59 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Rangers patrol all the way to the\n"
	.string "summit. Ready?$"

MtBatok_UpperFace_Text_ZainalDefeat::
# 63 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Ready, and then some.$"

MtBatok_UpperFace_Text_RajanIntro::
# 73 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Thin air up here! Breathe deep and\n"
	.string "battle!$"

MtBatok_UpperFace_Text_RajanDefeat::
# 77 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Out of breath. You?$"
