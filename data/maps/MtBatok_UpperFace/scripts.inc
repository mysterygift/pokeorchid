MtBatok_UpperFace_MapScripts::
# 4 "data/maps/MtBatok_UpperFace/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtBatok_UpperFace_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtBatok_UpperFace_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/MtBatok_UpperFace/scripts.pory"
	setflag FLAG_BATOK_RELAID_SEEN
# 6 "data/maps/MtBatok_UpperFace/scripts.pory"
	setflag FLAG_TEMP_11
	return


MtBatok_UpperFace_EventScript_Faridah::
# 13 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_FARIDAH, MtBatok_UpperFace_Text_FaridahIntro, MtBatok_UpperFace_Text_FaridahDefeat
# 14 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Faridah_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_Shanti::
# 27 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_SHANTI, MtBatok_UpperFace_Text_ShantiIntro, MtBatok_UpperFace_Text_ShantiDefeat
# 28 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Shanti_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_Goh::
# 41 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_GOH_BATOK, MtBatok_UpperFace_Text_GohIntro, MtBatok_UpperFace_Text_GohDefeat
# 42 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Goh_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_Zainal::
# 55 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_ZAINAL, MtBatok_UpperFace_Text_ZainalIntro, MtBatok_UpperFace_Text_ZainalDefeat
# 56 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Zainal_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_Rajan::
# 69 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_RAJAN_BATOK, MtBatok_UpperFace_Text_RajanIntro, MtBatok_UpperFace_Text_RajanDefeat
# 70 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Rajan_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_WhiteRock::
# 85 "data/maps/MtBatok_UpperFace/scripts.pory"
	lockall
# 86 "data/maps/MtBatok_UpperFace/scripts.pory"
	goto_if_set FLAG_CAUGHT_JIRACHI, MtBatok_UpperFace_EventScript_WhiteRock_2
	checkitem ITEM_WISH_TAG
# 0 "data/maps/MtBatok_UpperFace/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq MtBatok_UpperFace_EventScript_WhiteRock_2
# 91 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_WhiteRock_Text_1, MSGBOX_YESNO
# 92 "data/maps/MtBatok_UpperFace/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq MtBatok_UpperFace_EventScript_WhiteRock_7
# 96 "data/maps/MtBatok_UpperFace/scripts.pory"
	closemessage
# 97 "data/maps/MtBatok_UpperFace/scripts.pory"
	playse SE_M_HEAL_BELL
# 98 "data/maps/MtBatok_UpperFace/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 99 "data/maps/MtBatok_UpperFace/scripts.pory"
	delay 30
# 100 "data/maps/MtBatok_UpperFace/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 101 "data/maps/MtBatok_UpperFace/scripts.pory"
	waitse
# 102 "data/maps/MtBatok_UpperFace/scripts.pory"
	delay 20
# 103 "data/maps/MtBatok_UpperFace/scripts.pory"
	addobject LOCALID_BATOK_JIRACHI
# 104 "data/maps/MtBatok_UpperFace/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 105 "data/maps/MtBatok_UpperFace/scripts.pory"
	compare VAR_0x8005, 14
	goto_if_eq MtBatok_UpperFace_EventScript_WhiteRock_10
# 109 "data/maps/MtBatok_UpperFace/scripts.pory"
	applymovement LOCALID_BATOK_JIRACHI, MtBatok_UpperFace_Movement_JirachiDown6
MtBatok_UpperFace_EventScript_WhiteRock_9:
# 111 "data/maps/MtBatok_UpperFace/scripts.pory"
	waitmovement 0
# 112 "data/maps/MtBatok_UpperFace/scripts.pory"
	delay 20
# 113 "data/maps/MtBatok_UpperFace/scripts.pory"
	playmoncry SPECIES_JIRACHI, CRY_MODE_ENCOUNTER
# 114 "data/maps/MtBatok_UpperFace/scripts.pory"
	delay 40
# 115 "data/maps/MtBatok_UpperFace/scripts.pory"
	waitmoncry
# 116 "data/maps/MtBatok_UpperFace/scripts.pory"
	setwildbattle SPECIES_JIRACHI, 70
# 117 "data/maps/MtBatok_UpperFace/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 118 "data/maps/MtBatok_UpperFace/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 119 "data/maps/MtBatok_UpperFace/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq MtBatok_UpperFace_EventScript_WhiteRock_14
MtBatok_UpperFace_EventScript_WhiteRock_13:
# 122 "data/maps/MtBatok_UpperFace/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 123 "data/maps/MtBatok_UpperFace/scripts.pory"
	removeobject LOCALID_BATOK_JIRACHI
# 124 "data/maps/MtBatok_UpperFace/scripts.pory"
	setflag FLAG_TEMP_11
# 125 "data/maps/MtBatok_UpperFace/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 126 "data/maps/MtBatok_UpperFace/scripts.pory"
	goto_if_unset FLAG_CAUGHT_JIRACHI, MtBatok_UpperFace_EventScript_WhiteRock_17
MtBatok_UpperFace_EventScript_WhiteRock_16:
# 129 "data/maps/MtBatok_UpperFace/scripts.pory"
	releaseall
	return

MtBatok_UpperFace_EventScript_WhiteRock_2:
# 87 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_WhiteRock_Text_0
# 88 "data/maps/MtBatok_UpperFace/scripts.pory"
	releaseall
	end

MtBatok_UpperFace_EventScript_WhiteRock_7:
# 93 "data/maps/MtBatok_UpperFace/scripts.pory"
	releaseall
	end

MtBatok_UpperFace_EventScript_WhiteRock_10:
# 107 "data/maps/MtBatok_UpperFace/scripts.pory"
	applymovement LOCALID_BATOK_JIRACHI, MtBatok_UpperFace_Movement_JirachiDown5
	goto MtBatok_UpperFace_EventScript_WhiteRock_9

MtBatok_UpperFace_EventScript_WhiteRock_14:
# 120 "data/maps/MtBatok_UpperFace/scripts.pory"
	setflag FLAG_CAUGHT_JIRACHI
	goto MtBatok_UpperFace_EventScript_WhiteRock_13

MtBatok_UpperFace_EventScript_WhiteRock_17:
# 127 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_WhiteRock_Text_2
	goto MtBatok_UpperFace_EventScript_WhiteRock_16


# 132 "data/maps/MtBatok_UpperFace/scripts.pory"
MtBatok_UpperFace_Movement_JirachiDown6:
# 133 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 133 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 133 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 133 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 133 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 133 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
	step_end

# 136 "data/maps/MtBatok_UpperFace/scripts.pory"
MtBatok_UpperFace_Movement_JirachiDown5:
# 137 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 137 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 137 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 137 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
# 137 "data/maps/MtBatok_UpperFace/scripts.pory"
	walk_slow_down
	step_end

MtBatok_UpperFace_EventScript_Faridah_Text_0:
# 14 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Go on, the summit's just ahead.$"

MtBatok_UpperFace_EventScript_Shanti_Text_0:
# 28 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Have you seen the white rock? People\n"
	.string "make wishes there.$"

MtBatok_UpperFace_EventScript_Goh_Text_0:
# 42 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "The summit is just past the last stairs.$"

MtBatok_UpperFace_EventScript_Zainal_Text_0:
# 56 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "There's a quiet spot over the bridge, at\n"
	.string "the east end of the top shelf.$"

MtBatok_UpperFace_EventScript_Rajan_Text_0:
# 70 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "The path ducks into the rock twice\n"
	.string "more.$"

MtBatok_UpperFace_EventScript_WhiteRock_Text_0:
# 87 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "A small white rock, smooth and oddly\n"
	.string "warm to the touch.$"

MtBatok_UpperFace_EventScript_WhiteRock_Text_1:
# 91 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "A small white rock, smooth and oddly\n"
	.string "warm to the touch.\p"
	.string "The Wish Tag is fluttering, though\n"
	.string "there's no wind. Tie it to the rock?$"

MtBatok_UpperFace_EventScript_WhiteRock_Text_2:
# 127 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Jirachi floated up into the sky. The\n"
	.string "Wish Tag blew loose and fluttered back\l"
	.string "to you.$"

MtBatok_UpperFace_Text_FaridahIntro::
# 18 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "The top of Batok! Almost. One more\n"
	.string "battle.$"

MtBatok_UpperFace_Text_FaridahDefeat::
# 22 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "You've earned the view.$"

MtBatok_UpperFace_Text_ShantiIntro::
# 32 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Last shelf before the top. Last chance\n"
	.string "to stop you!$"

MtBatok_UpperFace_Text_ShantiDefeat::
# 36 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "No stopping you, then.$"

MtBatok_UpperFace_Text_GohIntro::
# 46 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Few people make it this high. Show me\n"
	.string "why you did.$"

MtBatok_UpperFace_Text_GohDefeat::
# 50 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Now I know why.$"

MtBatok_UpperFace_Text_ZainalIntro::
# 60 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Rangers patrol all the way to the\n"
	.string "summit. Ready?$"

MtBatok_UpperFace_Text_ZainalDefeat::
# 64 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Ready, and then some.$"

MtBatok_UpperFace_Text_RajanIntro::
# 74 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Thin air up here! Breathe deep and\n"
	.string "battle!$"

MtBatok_UpperFace_Text_RajanDefeat::
# 78 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Out of breath. You?$"
