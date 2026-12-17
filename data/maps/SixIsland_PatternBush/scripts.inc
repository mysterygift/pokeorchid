SixIsland_PatternBush_MapScripts::
# 4 "data/maps/SixIsland_PatternBush/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 32 "data/maps/SixIsland_PatternBush/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_RESUME
# 37 "data/maps/SixIsland_PatternBush/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
# 40 "data/maps/SixIsland_PatternBush/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/SixIsland_PatternBush/scripts.pory"
	setflag FLAG_TEMP_11
# 6 "data/maps/SixIsland_PatternBush/scripts.pory"
	setflag FLAG_TEMP_13
# 7 "data/maps/SixIsland_PatternBush/scripts.pory"
	setflag FLAG_TEMP_14
# 8 "data/maps/SixIsland_PatternBush/scripts.pory"
	goto_if_set FLAG_SEVII_PATTERN_NIGHT, SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 18 "data/maps/SixIsland_PatternBush/scripts.pory"
	gettimeofday
# 19 "data/maps/SixIsland_PatternBush/scripts.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_eq SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 22 "data/maps/SixIsland_PatternBush/scripts.pory"
	compare VAR_SEVII_SIX, SEVII_SIX_HIDING
	goto_if_eq SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_7
# 22 "data/maps/SixIsland_PatternBush/scripts.pory"
	compare VAR_SEVII_SIX, SEVII_SIX_LIGHTS
	goto_if_eq SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_7
	return

SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 9 "data/maps/SixIsland_PatternBush/scripts.pory"
	callnative SeviiSix_MakeNight
# 10 "data/maps/SixIsland_PatternBush/scripts.pory"
	setflag FLAG_TEMP_12
# 11 "data/maps/SixIsland_PatternBush/scripts.pory"
	clearflag FLAG_TEMP_11
# 12 "data/maps/SixIsland_PatternBush/scripts.pory"
	clearflag FLAG_TEMP_13
# 13 "data/maps/SixIsland_PatternBush/scripts.pory"
	clearflag FLAG_TEMP_14
# 14 "data/maps/SixIsland_PatternBush/scripts.pory"
	setobjectxyperm LOCALID_PATTERN_BUSH_LUCY, 5, 22
# 15 "data/maps/SixIsland_PatternBush/scripts.pory"
	setobjectmovementtype LOCALID_PATTERN_BUSH_LUCY, MOVEMENT_TYPE_FACE_LEFT
# 16 "data/maps/SixIsland_PatternBush/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 20 "data/maps/SixIsland_PatternBush/scripts.pory"
	clearflag FLAG_TEMP_13
	goto SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_4

SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_7:
# 23 "data/maps/SixIsland_PatternBush/scripts.pory"
	clearflag FLAG_TEMP_11
# 24 "data/maps/SixIsland_PatternBush/scripts.pory"
	goto_if_set FLAG_SEVII_LUCY_HIDES_WEST, SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_11
# 26 "data/maps/SixIsland_PatternBush/scripts.pory"
	goto_if_set FLAG_SEVII_LUCY_HIDES_EAST, SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_12
	return

SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_11:
# 25 "data/maps/SixIsland_PatternBush/scripts.pory"
	setobjectxyperm LOCALID_PATTERN_BUSH_LUCY, 11, 22
	return

SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_TRANSITION_12:
# 27 "data/maps/SixIsland_PatternBush/scripts.pory"
	setobjectxyperm LOCALID_PATTERN_BUSH_LUCY, 45, 9
	return

SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_RESUME:
# 33 "data/maps/SixIsland_PatternBush/scripts.pory"
	goto_if_set FLAG_SEVII_PATTERN_NIGHT, SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_RESUME_1
	return

SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_RESUME_1:
# 34 "data/maps/SixIsland_PatternBush/scripts.pory"
	callnative SeviiSix_MakeNight
	return

SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 38 "data/maps/SixIsland_PatternBush/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, SixIsland_PatternBush_EventScript_FaceLucy
	.2byte 0

SixIsland_PatternBush_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 41 "data/maps/SixIsland_PatternBush/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, SixIsland_PatternBush_EventScript_NightFalls
	.2byte 0


SixIsland_PatternBush_EventScript_FaceLucy::
# 46 "data/maps/SixIsland_PatternBush/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_EAST
	end


SixIsland_PatternBush_EventScript_NightFalls::
# 51 "data/maps/SixIsland_PatternBush/scripts.pory"
	lockall
# 52 "data/maps/SixIsland_PatternBush/scripts.pory"
	setvar VAR_TEMP_1, 2
# 53 "data/maps/SixIsland_PatternBush/scripts.pory"
	delay 40
# 54 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_NightFalls_Text_0
# 55 "data/maps/SixIsland_PatternBush/scripts.pory"
	closemessage
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	applymovement LOCALID_PATTERN_BUSH_LUCY, SixIsland_PatternBush_EventScript_NightFalls_Movement_0
# 57 "data/maps/SixIsland_PatternBush/scripts.pory"
	waitmovement 0
# 58 "data/maps/SixIsland_PatternBush/scripts.pory"
	removeobject LOCALID_PATTERN_BUSH_LUCY
# 59 "data/maps/SixIsland_PatternBush/scripts.pory"
	setobjectxyperm LOCALID_PATTERN_BUSH_LUCY, 55, 22
# 60 "data/maps/SixIsland_PatternBush/scripts.pory"
	setobjectmovementtype LOCALID_PATTERN_BUSH_LUCY, MOVEMENT_TYPE_FACE_UP
# 61 "data/maps/SixIsland_PatternBush/scripts.pory"
	clearflag FLAG_TEMP_11
# 62 "data/maps/SixIsland_PatternBush/scripts.pory"
	releaseall
	end


SixIsland_PatternBush_EventScript_Lucy::
# 67 "data/maps/SixIsland_PatternBush/scripts.pory"
	lockall
# 68 "data/maps/SixIsland_PatternBush/scripts.pory"
	goto_if_set FLAG_SEVII_PATTERN_NIGHT, SixIsland_PatternBush_EventScript_Lucy_2
SixIsland_PatternBush_EventScript_Lucy_1:
# 71 "data/maps/SixIsland_PatternBush/scripts.pory"
	compare VAR_SEVII_SIX, SEVII_SIX_HIDING
	goto_if_eq SixIsland_PatternBush_EventScript_Lucy_5
# 79 "data/maps/SixIsland_PatternBush/scripts.pory"
	applymovement LOCALID_PATTERN_BUSH_LUCY, Common_Movement_FacePlayer
# 80 "data/maps/SixIsland_PatternBush/scripts.pory"
	waitmovement 0
SixIsland_PatternBush_EventScript_Lucy_4:
# 82 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Lucy_Text_1, MSGBOX_YESNO
# 83 "data/maps/SixIsland_PatternBush/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq SixIsland_PatternBush_EventScript_Lucy_9
# 89 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Lucy_Text_3
# 90 "data/maps/SixIsland_PatternBush/scripts.pory"
	closemessage
# 91 "data/maps/SixIsland_PatternBush/scripts.pory"
	setflag FLAG_SEVII_PATTERN_NIGHT
# 92 "data/maps/SixIsland_PatternBush/scripts.pory"
	warp MAP_SIX_ISLAND_PATTERN_BUSH, 4, 22
# 93 "data/maps/SixIsland_PatternBush/scripts.pory"
	waitstate
# 94 "data/maps/SixIsland_PatternBush/scripts.pory"
	releaseall
	end

SixIsland_PatternBush_EventScript_Lucy_2:
# 69 "data/maps/SixIsland_PatternBush/scripts.pory"
	goto SixIsland_PatternBush_EventScript_HowMany
	goto SixIsland_PatternBush_EventScript_Lucy_1

SixIsland_PatternBush_EventScript_Lucy_5:
# 72 "data/maps/SixIsland_PatternBush/scripts.pory"
	applymovement LOCALID_PATTERN_BUSH_LUCY, SixIsland_PatternBush_EventScript_Lucy_Movement_0
# 73 "data/maps/SixIsland_PatternBush/scripts.pory"
	waitmovement 0
# 74 "data/maps/SixIsland_PatternBush/scripts.pory"
	applymovement LOCALID_PATTERN_BUSH_LUCY, Common_Movement_FacePlayer
# 75 "data/maps/SixIsland_PatternBush/scripts.pory"
	waitmovement 0
# 76 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Lucy_Text_0
# 77 "data/maps/SixIsland_PatternBush/scripts.pory"
	setvar VAR_SEVII_SIX, SEVII_SIX_LIGHTS
	goto SixIsland_PatternBush_EventScript_Lucy_4

SixIsland_PatternBush_EventScript_Lucy_9:
# 84 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Lucy_Text_2
# 85 "data/maps/SixIsland_PatternBush/scripts.pory"
	closemessage
# 86 "data/maps/SixIsland_PatternBush/scripts.pory"
	releaseall
	end


SixIsland_PatternBush_EventScript_HowMany::
# 99 "data/maps/SixIsland_PatternBush/scripts.pory"
	message SixIsland_PatternBush_EventScript_HowMany_Text_0
# 100 "data/maps/SixIsland_PatternBush/scripts.pory"
	waitmessage
# 101 "data/maps/SixIsland_PatternBush/scripts.pory"
	dynmultichoice 0, 0, TRUE, 6, 0, DYN_MULTICHOICE_CB_NONE, SixIsland_PatternBush_EventScript_HowMany_Text_1, SixIsland_PatternBush_EventScript_HowMany_Text_2, SixIsland_PatternBush_EventScript_HowMany_Text_3, SixIsland_PatternBush_EventScript_HowMany_Text_4, SixIsland_PatternBush_EventScript_HowMany_Text_5
# 102 "data/maps/SixIsland_PatternBush/scripts.pory"
	closemessage
# 103 "data/maps/SixIsland_PatternBush/scripts.pory"
	switch VAR_RESULT
# 104 "data/maps/SixIsland_PatternBush/scripts.pory"
	case 0, SixIsland_PatternBush_EventScript_HowMany_3
# 106 "data/maps/SixIsland_PatternBush/scripts.pory"
	case 1, SixIsland_PatternBush_EventScript_HowMany_4
# 108 "data/maps/SixIsland_PatternBush/scripts.pory"
	case 2, SixIsland_PatternBush_EventScript_HowMany_5
# 110 "data/maps/SixIsland_PatternBush/scripts.pory"
	case 3, SixIsland_PatternBush_EventScript_HowMany_6
# 113 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_HowMany_Text_9
SixIsland_PatternBush_EventScript_HowMany_1:
# 115 "data/maps/SixIsland_PatternBush/scripts.pory"
	closemessage
# 116 "data/maps/SixIsland_PatternBush/scripts.pory"
	releaseall
	end

SixIsland_PatternBush_EventScript_HowMany_3:
# 105 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_HowMany_Text_6
	goto SixIsland_PatternBush_EventScript_HowMany_1

SixIsland_PatternBush_EventScript_HowMany_4:
# 107 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_HowMany_Text_7
	goto SixIsland_PatternBush_EventScript_HowMany_1

SixIsland_PatternBush_EventScript_HowMany_5:
# 109 "data/maps/SixIsland_PatternBush/scripts.pory"
	goto SixIsland_PatternBush_EventScript_Seven
	goto SixIsland_PatternBush_EventScript_HowMany_1

SixIsland_PatternBush_EventScript_HowMany_6:
# 111 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_HowMany_Text_8
	goto SixIsland_PatternBush_EventScript_HowMany_1


SixIsland_PatternBush_EventScript_Seven::
# 121 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Seven_Text_0
# 122 "data/maps/SixIsland_PatternBush/scripts.pory"
	closemessage
# 123 "data/maps/SixIsland_PatternBush/scripts.pory"
	applymovement LOCALID_PATTERN_BUSH_LUCY, SixIsland_PatternBush_EventScript_Seven_Movement_0
# 124 "data/maps/SixIsland_PatternBush/scripts.pory"
	waitmovement 0
# 125 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Seven_Text_1
# 126 "data/maps/SixIsland_PatternBush/scripts.pory"
	closemessage
# 127 "data/maps/SixIsland_PatternBush/scripts.pory"
	applymovement LOCALID_PATTERN_BUSH_LUCY, Common_Movement_FacePlayer
# 128 "data/maps/SixIsland_PatternBush/scripts.pory"
	waitmovement 0
# 129 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Seven_Text_2
# 130 "data/maps/SixIsland_PatternBush/scripts.pory"
	closemessage
# 131 "data/maps/SixIsland_PatternBush/scripts.pory"
	clearflag FLAG_SEVII_PATTERN_NIGHT
# 132 "data/maps/SixIsland_PatternBush/scripts.pory"
	setflag FLAG_SEVII_DOTTED_WATCH
# 133 "data/maps/SixIsland_PatternBush/scripts.pory"
	warp MAP_SIX_ISLAND_RUIN_VALLEY, 21, 28
# 134 "data/maps/SixIsland_PatternBush/scripts.pory"
	waitstate
# 135 "data/maps/SixIsland_PatternBush/scripts.pory"
	releaseall
	end


SixIsland_PatternBush_EventScript_Glow::
# 140 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Glow_Text_0, MSGBOX_SIGN
	return


SixIsland_PatternBush_EventScript_SeenLucy::
# 145 "data/maps/SixIsland_PatternBush/scripts.pory"
	compare VAR_SEVII_SIX, SEVII_SIX_HIDING
	goto_if_eq SixIsland_PatternBush_EventScript_SeenLucy_2
	return

SixIsland_PatternBush_EventScript_SeenLucy_2:
# 146 "data/maps/SixIsland_PatternBush/scripts.pory"
	goto_if_set FLAG_SEVII_LUCY_HIDES_WEST, SixIsland_PatternBush_EventScript_SeenLucy_5
# 148 "data/maps/SixIsland_PatternBush/scripts.pory"
	goto_if_set FLAG_SEVII_LUCY_HIDES_EAST, SixIsland_PatternBush_EventScript_SeenLucy_6
# 151 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_SeenLucy_Text_2, MSGBOX_AUTOCLOSE
SixIsland_PatternBush_EventScript_SeenLucy_4:
	end

SixIsland_PatternBush_EventScript_SeenLucy_5:
# 147 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_SeenLucy_Text_0, MSGBOX_AUTOCLOSE
	goto SixIsland_PatternBush_EventScript_SeenLucy_4

SixIsland_PatternBush_EventScript_SeenLucy_6:
# 149 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_SeenLucy_Text_1, MSGBOX_AUTOCLOSE
	goto SixIsland_PatternBush_EventScript_SeenLucy_4


SixIsland_PatternBush_EventScript_Merle::
# 159 "data/maps/SixIsland_PatternBush/scripts.pory"
	trainerbattle_single TRAINER_MERLE, SixIsland_PatternBush_Text_MerleIntro, SixIsland_PatternBush_Text_MerleDefeat
# 160 "data/maps/SixIsland_PatternBush/scripts.pory"
	call SixIsland_PatternBush_EventScript_SeenLucy
# 161 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Merle_Text_0, MSGBOX_AUTOCLOSE
	end


SixIsland_PatternBush_EventScript_Wilf::
# 174 "data/maps/SixIsland_PatternBush/scripts.pory"
	trainerbattle_single TRAINER_WILF, SixIsland_PatternBush_Text_WilfIntro, SixIsland_PatternBush_Text_WilfDefeat
# 175 "data/maps/SixIsland_PatternBush/scripts.pory"
	call SixIsland_PatternBush_EventScript_SeenLucy
# 176 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Wilf_Text_0, MSGBOX_AUTOCLOSE
	end


SixIsland_PatternBush_EventScript_Tansy::
# 189 "data/maps/SixIsland_PatternBush/scripts.pory"
	trainerbattle_single TRAINER_TANSY, SixIsland_PatternBush_Text_TansyIntro, SixIsland_PatternBush_Text_TansyDefeat
# 190 "data/maps/SixIsland_PatternBush/scripts.pory"
	call SixIsland_PatternBush_EventScript_SeenLucy
# 191 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Tansy_Text_0, MSGBOX_AUTOCLOSE
	end


SixIsland_PatternBush_EventScript_Osbert::
# 204 "data/maps/SixIsland_PatternBush/scripts.pory"
	trainerbattle_single TRAINER_OSBERT, SixIsland_PatternBush_Text_OsbertIntro, SixIsland_PatternBush_Text_OsbertDefeat
# 205 "data/maps/SixIsland_PatternBush/scripts.pory"
	call SixIsland_PatternBush_EventScript_SeenLucy
# 206 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Osbert_Text_0, MSGBOX_AUTOCLOSE
	end


SixIsland_PatternBush_EventScript_Dewey::
# 219 "data/maps/SixIsland_PatternBush/scripts.pory"
	trainerbattle_single TRAINER_DEWEY, SixIsland_PatternBush_Text_DeweyIntro, SixIsland_PatternBush_Text_DeweyDefeat
# 220 "data/maps/SixIsland_PatternBush/scripts.pory"
	call SixIsland_PatternBush_EventScript_SeenLucy
# 221 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Dewey_Text_0, MSGBOX_AUTOCLOSE
	end


SixIsland_PatternBush_EventScript_Corin::
# 234 "data/maps/SixIsland_PatternBush/scripts.pory"
	trainerbattle_single TRAINER_CORIN, SixIsland_PatternBush_Text_CorinIntro, SixIsland_PatternBush_Text_CorinDefeat
# 235 "data/maps/SixIsland_PatternBush/scripts.pory"
	call SixIsland_PatternBush_EventScript_SeenLucy
# 236 "data/maps/SixIsland_PatternBush/scripts.pory"
	msgbox SixIsland_PatternBush_EventScript_Corin_Text_0, MSGBOX_AUTOCLOSE
	end


# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
SixIsland_PatternBush_EventScript_NightFalls_Movement_0:
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	walk_fast_right
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	walk_fast_right
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	walk_fast_right
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	walk_fast_right
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	walk_fast_right
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	walk_fast_right
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	walk_fast_right
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	walk_fast_right
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	walk_fast_right
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	walk_fast_right
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	walk_fast_right
# 56 "data/maps/SixIsland_PatternBush/scripts.pory"
	walk_fast_right
	step_end

# 72 "data/maps/SixIsland_PatternBush/scripts.pory"
SixIsland_PatternBush_EventScript_Lucy_Movement_0:
# 72 "data/maps/SixIsland_PatternBush/scripts.pory"
	emote_exclamation_mark
# 72 "data/maps/SixIsland_PatternBush/scripts.pory"
	delay_16
# 72 "data/maps/SixIsland_PatternBush/scripts.pory"
	delay_16
# 72 "data/maps/SixIsland_PatternBush/scripts.pory"
	delay_16
	step_end

# 123 "data/maps/SixIsland_PatternBush/scripts.pory"
SixIsland_PatternBush_EventScript_Seven_Movement_0:
# 123 "data/maps/SixIsland_PatternBush/scripts.pory"
	face_left
# 123 "data/maps/SixIsland_PatternBush/scripts.pory"
	delay_16
# 123 "data/maps/SixIsland_PatternBush/scripts.pory"
	face_right
# 123 "data/maps/SixIsland_PatternBush/scripts.pory"
	delay_16
# 123 "data/maps/SixIsland_PatternBush/scripts.pory"
	face_down
# 123 "data/maps/SixIsland_PatternBush/scripts.pory"
	delay_16
# 123 "data/maps/SixIsland_PatternBush/scripts.pory"
	emote_exclamation_mark
# 123 "data/maps/SixIsland_PatternBush/scripts.pory"
	delay_16
# 123 "data/maps/SixIsland_PatternBush/scripts.pory"
	delay_16
# 123 "data/maps/SixIsland_PatternBush/scripts.pory"
	delay_16
	step_end

SixIsland_PatternBush_EventScript_NightFalls_Text_0:
# 54 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Dark now. Good.\p"
	.string "There are lights in here. Volbeat.\n"
	.string "Illumise. I count them, most nights.\p"
	.string "So. Count them on your way across. I'll\n"
	.string "be at the other gate, on the east side.\l"
	.string "Tell me how many. If it's more than I've\l"
	.string "got, you win.\p"
	.string "They don't bite. Mostly.$"

SixIsland_PatternBush_EventScript_Lucy_Text_0:
# 76 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "…\p"
	.string "Found.\p"
	.string "I wasn't even breathing.\p"
	.string "That's two. One more. It needs the dark.$"

SixIsland_PatternBush_EventScript_Lucy_Text_1:
# 82 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "The last game's after dark. Wait here\n"
	.string "with me until it is? I brought a flask.$"

SixIsland_PatternBush_EventScript_Lucy_Text_2:
# 84 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "…\p"
	.string "I'll wait. I'm good at that as well.$"

SixIsland_PatternBush_EventScript_Lucy_Text_3:
# 89 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Good. You don't have to talk.$"

SixIsland_PatternBush_EventScript_HowMany_Text_0:
# 99 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Well? How many lights?$"

SixIsland_PatternBush_EventScript_HowMany_Text_1:
# 101 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Five$"

SixIsland_PatternBush_EventScript_HowMany_Text_2:
# 101 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Six$"

SixIsland_PatternBush_EventScript_HowMany_Text_3:
# 101 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Seven$"

SixIsland_PatternBush_EventScript_HowMany_Text_4:
# 101 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Eight$"

SixIsland_PatternBush_EventScript_HowMany_Text_5:
# 101 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Still counting$"

SixIsland_PatternBush_EventScript_HowMany_Text_6:
# 105 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Five? I've got six.\p"
	.string "There's one you walked past. Go and look\n"
	.string "again. I'm not going anywhere.$"

SixIsland_PatternBush_EventScript_HowMany_Text_7:
# 107 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Six. So have I. It's always six.\p"
	.string "…\p"
	.string "That's a draw. I don't want a draw. Have\n"
	.string "another look. Look everywhere.$"

SixIsland_PatternBush_EventScript_HowMany_Text_8:
# 111 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Eight? Show me eight.\p"
	.string "…\p"
	.string "You counted one twice. They move about\n"
	.string "a bit. Try again.$"

SixIsland_PatternBush_EventScript_HowMany_Text_9:
# 113 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Take your time. I've plenty.$"

SixIsland_PatternBush_EventScript_Seven_Text_0:
# 121 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Seven? No. It's six. It's been six every\n"
	.string "night for a month.\p"
	.string "Where's the seventh?$"

SixIsland_PatternBush_EventScript_Seven_Text_1:
# 125 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "…\p"
	.string "It's behind me.\p"
	.string "It's been behind me every night, hasn't\n"
	.string "it?$"

SixIsland_PatternBush_EventScript_Seven_Text_2:
# 129 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Seven. You win. That's three.\p"
	.string "…\p"
	.string "Wait. If that one's the seventh, then\n"
	.string "there's an eighth. I've always left it\l"
	.string "out. It's too far off, and it's too slow.\p"
	.string "Down there, in Ruin Valley. By the\n"
	.string "Dotted Hole. See it?\p"
	.string "That isn't a Volbeat. Come on. Quietly.$"

SixIsland_PatternBush_EventScript_Glow_Text_0:
# 140 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Something small and bright is dancing\n"
	.string "on the spot. It's a Volbeat, or an\l"
	.string "Illumise. It glows too much to tell.$"

SixIsland_PatternBush_EventScript_SeenLucy_Text_0:
# 147 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Have I seen a tall person with long\n"
	.string "hair? She went that way, down into the\l"
	.string "south-west corner. She said “Shh”\l"
	.string "before I'd even opened my mouth.$"

SixIsland_PatternBush_EventScript_SeenLucy_Text_1:
# 149 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Have I seen a tall person with long\n"
	.string "hair? She's over in the north-east. She\l"
	.string "said “Shh” before I'd even opened my\l"
	.string "mouth.$"

SixIsland_PatternBush_EventScript_SeenLucy_Text_2:
# 151 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Have I seen a tall person with long\n"
	.string "hair? She's right up at the north end, in\l"
	.string "the middle. She said “Shh” before I'd\l"
	.string "even opened my mouth.$"

SixIsland_PatternBush_EventScript_Merle_Text_0:
# 161 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Have you noticed the bare patches in\n"
	.string "the grass? They make shapes! I've seen\l"
	.string "them from a balloon. Well, from a tree.$"

SixIsland_PatternBush_EventScript_Wilf_Text_0:
# 176 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "My mum says I've to be home before the\n"
	.string "lights come out. The lights are the\l"
	.string "whole point!$"

SixIsland_PatternBush_EventScript_Tansy_Text_0:
# 191 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "I came for a picnic, and the ants came\n"
	.string "too. It's only polite to lay them a\l"
	.string "place.$"

SixIsland_PatternBush_EventScript_Osbert_Text_0:
# 206 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Heracross or Pinsir? People fall out\n"
	.string "over it. I say, carry both, and eat your\l"
	.string "lunch in peace.$"

SixIsland_PatternBush_EventScript_Dewey_Text_0:
# 221 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "I pitched my tent on a Sudowoodo.\n"
	.string "Neither of us said anything until\l"
	.string "morning. We're best friends now.$"

SixIsland_PatternBush_EventScript_Corin_Text_0:
# 236 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "At night you can see a light from here,\n"
	.string "down in Ruin Valley. It goes in and out.\l"
	.string "I thought it was a thought of mine.$"

SixIsland_PatternBush_Text_MerleIntro::
# 165 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Pattern Bush is the best place for bugs\n"
	.string "in all of Sevii! Want to see why?$"

SixIsland_PatternBush_Text_MerleDefeat::
# 169 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "They flew off without me!$"

SixIsland_PatternBush_Text_WilfIntro::
# 180 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Shh! You'll frighten my Kricketune. No,\n"
	.string "hang on. You'll frighten it with a\l"
	.string "battle! Come on!$"

SixIsland_PatternBush_Text_WilfDefeat::
# 184 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Now everything's frightened.$"

SixIsland_PatternBush_Text_TansyIntro::
# 195 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "You're just in time! I've laid the rug,\n"
	.string "I've cut the cake, and I've nobody to\l"
	.string "battle.$"

SixIsland_PatternBush_Text_TansyDefeat::
# 199 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "That takes the cake.$"

SixIsland_PatternBush_Text_OsbertIntro::
# 210 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "I've measured four hundred and twelve\n"
	.string "horns in this bush. Yours would be a\l"
	.string "first, but have you got a moment?$"

SixIsland_PatternBush_Text_OsbertDefeat::
# 214 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "You've taken the measure of me.$"

SixIsland_PatternBush_Text_DeweyIntro::
# 225 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Mind the guy ropes! Too late? Never\n"
	.string "mind. Battle?$"

SixIsland_PatternBush_Text_DeweyDefeat::
# 229 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Folded like a tent.$"

SixIsland_PatternBush_Text_CorinIntro::
# 240 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Every bug in here is thinking the same\n"
	.string "thing. It's “leaf”. It's very restful. Do\l"
	.string "you mind if I think at you for a bit?$"

SixIsland_PatternBush_Text_CorinDefeat::
# 244 "data/maps/SixIsland_PatternBush/scripts.pory"
	.string "Leaf.$"
