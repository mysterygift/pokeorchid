FiveIsland_ResortGorgeous_Cellar_MapScripts::
# 6 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FiveIsland_ResortGorgeous_Cellar_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 12 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, FiveIsland_ResortGorgeous_Cellar_MapScripts_MAP_SCRIPT_ON_LOAD
# 22 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FiveIsland_ResortGorgeous_Cellar_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

FiveIsland_ResortGorgeous_Cellar_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 7 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_CAVE
	goto_if_ne FiveIsland_ResortGorgeous_Cellar_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

FiveIsland_ResortGorgeous_Cellar_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 8 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	setflag FLAG_TEMP_11
# 9 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	setflag FLAG_TEMP_12
	return

FiveIsland_ResortGorgeous_Cellar_MapScripts_MAP_SCRIPT_ON_LOAD:
# 13 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_CAVE
	goto_if_ne FiveIsland_ResortGorgeous_Cellar_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

FiveIsland_ResortGorgeous_Cellar_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 14 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	setmetatile 6, 3, 0x220, FALSE
# 15 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	setmetatile 7, 3, 0x220, FALSE
# 16 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	setmetatile 8, 3, 0x220, FALSE
# 17 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	setmetatile 6, 4, 0x220, FALSE
# 18 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	setmetatile 7, 4, 0x220, FALSE
# 19 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	setmetatile 8, 4, 0x220, FALSE
	return

FiveIsland_ResortGorgeous_Cellar_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 23 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	map_script_2 VAR_TEMP_0, 0, FiveIsland_ResortGorgeous_Cellar_EventScript_Enter
	.2byte 0


FiveIsland_ResortGorgeous_Cellar_EventScript_Enter::
# 28 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	setvar VAR_TEMP_0, 1
# 29 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_CAVE
	goto_if_ne FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_2
# 32 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	checktrainerflag TRAINER_LINDT
	goto_if 1, FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_5
# 35 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	lockall
# 36 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_PLAYER, FiveIsland_ResortGorgeous_Cellar_Movement_WalkIn
# 37 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_CELLAR_MORTY, FiveIsland_ResortGorgeous_Cellar_Movement_WalkIn
# 38 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	waitmovement 0
# 39 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_Text_0
# 40 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_Text_1
# 41 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_CELLAR_MORTY, FiveIsland_ResortGorgeous_Cellar_Movement_Forward
# 42 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	waitmovement 0
# 43 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_Text_2
# 44 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	playse SE_PIN
# 45 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_CELLAR_VOSS, FiveIsland_ResortGorgeous_Cellar_Movement_Startled
# 46 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_CELLAR_LINDT, FiveIsland_ResortGorgeous_Cellar_Movement_Startled
# 47 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	waitmovement 0
# 48 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	checktrainerflag TRAINER_VOSS
	goto_if 0, FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_8
FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_7:
# 56 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_Text_4
# 57 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	closemessage
# 58 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_CELLAR_LINDT, FiveIsland_ResortGorgeous_Cellar_Movement_LindtComes
# 59 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	waitmovement 0
# 60 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	trainerbattle_no_intro TRAINER_LINDT, FiveIsland_ResortGorgeous_Cellar_Text_LindtDefeat
# 61 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	settrainerflag TRAINER_LINDT
# 62 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_CELLAR_LINDT, FiveIsland_ResortGorgeous_Cellar_Movement_LindtBacksOff
# 63 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	waitmovement 0
# 64 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_Text_5
# 65 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	releaseall
	end

FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_2:
	end

FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_5:
	end

FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_8:
# 49 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_Text_3
# 50 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	closemessage
# 51 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_CELLAR_VOSS, FiveIsland_ResortGorgeous_Cellar_Movement_VossComes
# 52 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	waitmovement 0
# 53 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	trainerbattle_no_intro TRAINER_VOSS, FiveIsland_ResortGorgeous_Cellar_Text_VossDefeat
# 54 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	settrainerflag TRAINER_VOSS
	goto FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_7


# 69 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
FiveIsland_ResortGorgeous_Cellar_Movement_WalkIn:
# 69 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_up
# 69 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_up
	step_end

# 70 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
FiveIsland_ResortGorgeous_Cellar_Movement_Forward:
# 70 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_up
	step_end

# 71 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
FiveIsland_ResortGorgeous_Cellar_Movement_Startled:
# 71 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	face_down
# 71 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	emote_exclamation_mark
# 71 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	delay_16
	step_end

# 72 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
FiveIsland_ResortGorgeous_Cellar_Movement_VossComes:
# 72 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_down
# 72 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_down
# 72 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_right
# 72 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_right
# 72 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	face_down
	step_end

# 73 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
FiveIsland_ResortGorgeous_Cellar_Movement_LindtComes:
# 73 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_down
# 73 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	face_left
	step_end

# 74 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
FiveIsland_ResortGorgeous_Cellar_Movement_LindtBacksOff:
# 74 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_right
# 74 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	face_left
	step_end

FiveIsland_ResortGorgeous_Cellar_EventScript_Voss::
# 85 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	lockall
# 86 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	checktrainerflag TRAINER_LINDT
	goto_if 0, FiveIsland_ResortGorgeous_Cellar_EventScript_Voss_2
# 89 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Voss_Text_1
FiveIsland_ResortGorgeous_Cellar_EventScript_Voss_1:
# 91 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	releaseall
	end

FiveIsland_ResortGorgeous_Cellar_EventScript_Voss_2:
# 87 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Voss_Text_0
	goto FiveIsland_ResortGorgeous_Cellar_EventScript_Voss_1


FiveIsland_ResortGorgeous_Cellar_EventScript_Lindt::
# 96 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	lockall
# 97 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	checktrainerflag TRAINER_LINDT
	goto_if 0, FiveIsland_ResortGorgeous_Cellar_EventScript_Lindt_2
# 100 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Lindt_Text_0
FiveIsland_ResortGorgeous_Cellar_EventScript_Lindt_1:
# 102 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	releaseall
	end

FiveIsland_ResortGorgeous_Cellar_EventScript_Lindt_2:
# 98 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Voss_Text_0
	goto FiveIsland_ResortGorgeous_Cellar_EventScript_Lindt_1


FiveIsland_ResortGorgeous_Cellar_EventScript_Morty::
# 107 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	lock
# 108 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	faceplayer
# 109 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Morty_Text_0
# 110 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	release
	end


FiveIsland_ResortGorgeous_Cellar_EventScript_Wisp::
# 115 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	lockall
# 116 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	playse SE_M_CONFUSE_RAY
# 117 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Wisp_Text_0
# 118 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	releaseall
	end


FiveIsland_ResortGorgeous_Cellar_EventScript_Counter::
# 123 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	lockall
# 124 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	checktrainerflag TRAINER_LINDT
	goto_if 0, FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_2
# 128 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_Text_0, MSGBOX_YESNO
# 129 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_5
# 133 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	closemessage
# 134 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	playse SE_PIN
# 135 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_CELLAR_COUNTER, FiveIsland_ResortGorgeous_Cellar_Movement_SwitchOff
# 136 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	waitmovement 0
# 137 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	playse SE_M_CONFUSE_RAY
# 138 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	delay 30
# 139 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_CELLAR_WISP_1, FiveIsland_ResortGorgeous_Cellar_Movement_FreeLeft
# 140 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_CELLAR_WISP_2, FiveIsland_ResortGorgeous_Cellar_Movement_FreeRight
# 141 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_CELLAR_WISP_3, FiveIsland_ResortGorgeous_Cellar_Movement_FreeUp
# 142 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	applymovement LOCALID_CELLAR_WISP_4, FiveIsland_ResortGorgeous_Cellar_Movement_FreeUp
# 143 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	waitmovement 0
# 144 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	setflag FLAG_TEMP_12
# 145 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	removeobject LOCALID_CELLAR_WISP_1
# 146 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	removeobject LOCALID_CELLAR_WISP_2
# 147 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	removeobject LOCALID_CELLAR_WISP_3
# 148 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	removeobject LOCALID_CELLAR_WISP_4
# 149 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_Text_1
# 150 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_Text_2
# 151 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	goto_if_set FLAG_SEVII_HOLON_CRATE, FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_8
# 154 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_Text_4
FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_7:
# 156 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_Text_5
# 157 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	setvar VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN
# 158 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	closemessage
# 159 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	playse SE_EXIT
# 160 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	warp MAP_FIVE_ISLAND_RESORT_GORGEOUS_LOBBY, 2, 2
# 161 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	waitstate
	end

FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_2:
# 125 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	releaseall
	end

FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_5:
# 130 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	releaseall
	end

FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_8:
# 152 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_Text_3
	goto FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_7


# 165 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
FiveIsland_ResortGorgeous_Cellar_Movement_SwitchOff:
# 165 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_in_place_up
	step_end

# 166 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
FiveIsland_ResortGorgeous_Cellar_Movement_FreeLeft:
# 166 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_down
# 166 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_down
# 166 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_right
# 166 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_fast_down
# 166 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_fast_down
# 166 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_fast_down
# 166 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_fast_right
	step_end

# 167 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
FiveIsland_ResortGorgeous_Cellar_Movement_FreeRight:
# 167 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_down
# 167 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_down
# 167 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_left
# 167 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_fast_down
# 167 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_fast_down
# 167 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_fast_down
# 167 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	walk_fast_left
	step_end

# 168 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
FiveIsland_ResortGorgeous_Cellar_Movement_FreeUp:
# 168 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	slide_up
# 168 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	slide_up
# 168 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	slide_up
# 168 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	slide_up
	step_end

FiveIsland_ResortGorgeous_Cellar_EventScript_Crates::
# 171 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	lockall
# 172 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_CAVE
	goto_if_eq FiveIsland_ResortGorgeous_Cellar_EventScript_Crates_2
# 175 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Crates_Text_1
FiveIsland_ResortGorgeous_Cellar_EventScript_Crates_1:
# 177 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	releaseall
	end

FiveIsland_ResortGorgeous_Cellar_EventScript_Crates_2:
# 173 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Cellar_EventScript_Crates_Text_0
	goto FiveIsland_ResortGorgeous_Cellar_EventScript_Crates_1


FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_Text_0:
# 39 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "Voss: Thirty-one more since Tuesday.\n"
	.string "Where are they all coming from?$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_Text_1:
# 40 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "Lindt: Does it matter? It's the best\n"
	.string "reading we've had since the tower. Turn\l"
	.string "it up.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_Text_2:
# 43 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "Morty: Please don't.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_Text_3:
# 49 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "Voss: This is a private cellar! The man\n"
	.string "upstairs said there'd be no guests!$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_Text_4:
# 56 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "Lindt: Never mind the readings! Get\n"
	.string "them out, before he hears about it!$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Enter_Text_5:
# 64 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "Morty: It's that machine. They can't\n"
	.string "leave it alone, and it won't leave them\l"
	.string "alone.\p"
	.string "Would you turn it off? I think they'd\n"
	.string "like it to be you.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Voss_Text_0:
# 87 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "They're both watching the dials.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Voss_Text_1:
# 89 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "He's cut the name out of his white coat,\n"
	.string "and put the threads in his pocket.\p"
	.string "Voss: I don't work for anybody. I was\n"
	.string "told to say that.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Lindt_Text_0:
# 100 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "Lindt: It's only heat! It goes into the\n"
	.string "pipes. The man upstairs gets his spa,\l"
	.string "and we get the readings. Nobody's hurt!\p"
	.string "They aren't anybody. They're a number\n"
	.string "on a dial.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Morty_Text_0:
# 109 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "Can you hear them? They aren't\n"
	.string "frightened. They're tired. It's like\l"
	.string "being shouted at for a week.\p"
	.string "The switch is on the front, I think.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Wisp_Text_0:
# 117 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "It's straining to get away from the\n"
	.string "glass jar, and it can't.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_Text_0:
# 128 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "It's a Grand Table counter, as big as a\n"
	.string "van. The needle's as far over as it'll go,\l"
	.string "and the jars are full of lights.\p"
	.string "There's a switch under the dial. Turn it\n"
	.string "off?$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_Text_1:
# 149 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "The needle drops, and the hum stops. All\n"
	.string "at once the cellar's cold, and very\l"
	.string "quiet.\p"
	.string "The lights went round Morty twice, and\n"
	.string "then up, straight through the ceiling.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_Text_2:
# 150 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "Morty: There. Home's south. You know\n"
	.string "the way.\p"
	.string "…\p"
	.string "They're gone. I don't think they'll stop\n"
	.string "until they get to the pillar.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_Text_3:
# 152 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "Morty: Look at these crates. They've\n"
	.string "cut the name off their coats, and they\l"
	.string "forgot about the boxes. “Holon.”\p"
	.string "It's the label that's on the punks'\n"
	.string "crate, in the warehouse.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_Text_4:
# 154 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "Morty: Look at these crates. They've\n"
	.string "cut the name off their coats, and they\l"
	.string "forgot about the boxes. “Holon.”\p"
	.string "I don't know the name. Remember it for\n"
	.string "me, would you?$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Counter_Text_5:
# 156 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "Morty: Somebody upstairs lent them\n"
	.string "this cellar. I'd go and be angry with him,\l"
	.string "but I'm no good at it. You might have\l"
	.string "better luck. He's behind the big doors.\p"
	.string "Then come and see me. I'll have the\n"
	.string "lanterns out, I'm afraid. It's that sort\l"
	.string "of Gym.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Crates_Text_0:
# 173 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "It's a heavy crate with a strip of\n"
	.string "packing tape over the label.$"

FiveIsland_ResortGorgeous_Cellar_EventScript_Crates_Text_1:
# 175 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "They're empty, and somebody has swept\n"
	.string "the floor. Where the counter stood,\l"
	.string "there are four deep dents.\p"
	.string "There's one label left, stuck to the\n"
	.string "side of a crate. “Holon. This way up.”$"

FiveIsland_ResortGorgeous_Cellar_Text_VossDefeat::
# 76 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "I only read the dials!$"

FiveIsland_ResortGorgeous_Cellar_Text_LindtDefeat::
# 80 "data/maps/FiveIsland_ResortGorgeous_Cellar/scripts.pory"
	.string "We're going to be in such trouble.$"
