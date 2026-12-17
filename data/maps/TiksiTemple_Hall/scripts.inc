TiksiTemple_Hall_MapScripts::
# 5 "data/maps/TiksiTemple_Hall/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 12 "data/maps/TiksiTemple_Hall/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_11
# 7 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_12
# 8 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_set FLAG_SYS_TIKSI_STORY_CLEAR, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 9 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_LOAD:
# 13 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_set FLAG_SYS_TIKSI_STORY_CLEAR, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 14 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_EmptyPool
	return


TiksiTemple_Hall_EventScript_Trigger11::
# 20 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 21 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Trigger11_Movement_0
# 22 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 23 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Trigger12::
# 27 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 28 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Trigger13::
# 32 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 33 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Trigger13_Movement_0
# 34 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 35 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Trigger14::
# 39 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 40 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Trigger14_Movement_0
# 41 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 42 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Matt::
# 46 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 47 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_MattScene::
# 52 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_TEMP_1, 1
# 53 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_MattScene_Movement_0
# 54 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 55 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_0
# 56 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 57 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 20
# 58 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_MattScene_Movement_1
# 59 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 60 "data/maps/TiksiTemple_Hall/scripts.pory"
	playbgm MUS_ENCOUNTER_AQUA, FALSE
# 61 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_1
# 62 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_2
# 63 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 64 "data/maps/TiksiTemple_Hall/scripts.pory"
	trainerbattle_no_intro TRAINER_MATT_TEMPLE, TiksiTemple_Hall_Text_MattDefeat
# 65 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEAM_TORRENT_FINISHED
# 66 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_SYS_TIKSI_STORY_CLEAR
# 67 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_3
# 68 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 69 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_ROCK_THROW
# 70 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 71 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_MattScene_Movement_2
# 72 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 73 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_DIVE
# 74 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 75 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_EmptyPool
# 76 "data/maps/TiksiTemple_Hall/scripts.pory"
	special DrawWholeMapView
# 77 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 40
# 78 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_4
# 79 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_5
# 80 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 81 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Arrest
# 82 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Haru2
# 83 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	return


TiksiTemple_Hall_EventScript_Shake::
# 91 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8004, 2
# 92 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8005, 1
# 93 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8006, 10
# 94 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8007, 5
# 95 "data/maps/TiksiTemple_Hall/scripts.pory"
	special ShakeCamera
# 96 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitstate
	return


TiksiTemple_Hall_EventScript_Arrest::
# 101 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_11
# 102 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_12
# 103 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_HARU
# 104 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_OFFICER_1
# 105 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_OFFICER_2
# 106 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_PIN
# 107 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Arrest_Movement_0
# 108 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_HARU, TiksiTemple_Hall_EventScript_Arrest_Movement_1
# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_1, TiksiTemple_Hall_EventScript_Arrest_Movement_2
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_2, TiksiTemple_Hall_EventScript_Arrest_Movement_3
# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_Arrest_Movement_4
# 113 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement LOCALID_TEMPLE_OFFICER_2
# 114 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_0
# 115 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_1
# 116 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_2
# 117 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_2, TiksiTemple_Hall_EventScript_Arrest_Movement_5
# 119 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_1, TiksiTemple_Hall_EventScript_Arrest_Movement_5
# 120 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_Arrest_Movement_5
# 121 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement LOCALID_TEMPLE_MATT
# 122 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_OFFICER_1
# 123 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_OFFICER_2
# 124 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_MATT
	return


TiksiTemple_Hall_EventScript_Haru2::
# 128 "data/maps/TiksiTemple_Hall/scripts.pory"
	fadedefaultbgm
# 129 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_HARU, TiksiTemple_Hall_EventScript_Haru2_Movement_0
# 130 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 131 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Haru2_Movement_1
# 132 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 133 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_0
# 134 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 135 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_HARU, TiksiTemple_Hall_EventScript_Haru2_Movement_2
# 136 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 137 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_1
# 138 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_2, MSGBOX_YESNO
# 139 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq TiksiTemple_Hall_EventScript_Haru2_2
# 148 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_4
# 149 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_HARU, TiksiTemple_Hall_EventScript_Haru2_Movement_3
# 151 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 152 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_HARU
	return

TiksiTemple_Hall_EventScript_Haru2_2:
# 140 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_3
# 141 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 142 "data/maps/TiksiTemple_Hall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 143 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 60
# 144 "data/maps/TiksiTemple_Hall/scripts.pory"
	warpsilent MAP_FURONG_VILLAGE, 22, 11
# 145 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitstate
	end


# 156 "data/maps/TiksiTemple_Hall/scripts.pory"

# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_EmptyPool::
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 7, 0x3C6, TRUE
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 7, 0x3C7, TRUE
# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 7, 0x3C7, TRUE
# 161 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 7, 0x3C7, TRUE
# 162 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 7, 0x3C7, TRUE
# 163 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 7, 0x3C7, TRUE
# 164 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 7, 0x3C7, TRUE
# 165 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 7, 0x3C8, TRUE
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 8, 0x3C9, TRUE
# 167 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 8, 0x3CA, TRUE
# 168 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 8, 0x3CA, TRUE
# 169 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 8, 0x3CA, TRUE
# 170 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 8, 0x3CA, TRUE
# 171 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 8, 0x3CA, TRUE
# 172 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 8, 0x3CA, TRUE
# 173 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 8, 0x3CB, TRUE
# 174 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 9, 0x3C9, TRUE
# 175 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 9, 0x3CA, TRUE
# 176 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 9, 0x3CA, TRUE
# 177 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 9, 0x3CA, TRUE
# 178 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 9, 0x3CA, TRUE
# 179 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 9, 0x3CA, TRUE
# 180 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 9, 0x3CA, TRUE
# 181 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 9, 0x3CB, TRUE
# 182 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 10, 0x3C9, TRUE
# 183 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 10, 0x3CA, TRUE
# 184 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 10, 0x3CA, TRUE
# 185 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 10, 0x3CA, TRUE
# 186 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 10, 0x3CA, TRUE
# 187 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 10, 0x3CA, TRUE
# 188 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 10, 0x3CA, TRUE
# 189 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 10, 0x3CB, TRUE
# 190 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 11, 0x3CC, TRUE
# 191 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 11, 0x3CD, TRUE
# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 11, 0x3CD, TRUE
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 11, 0x3CD, TRUE
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 11, 0x3CD, TRUE
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 11, 0x3CD, TRUE
# 196 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 11, 0x3CD, TRUE
# 197 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 11, 0x3CE, TRUE
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	return

# 21 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Trigger11_Movement_0:
# 21 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
	step_end

# 33 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Trigger13_Movement_0:
# 33 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
	step_end

# 40 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Trigger14_Movement_0:
# 40 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 40 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
	step_end

# 53 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_MattScene_Movement_0:
# 53 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
	step_end

# 58 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_MattScene_Movement_1:
# 58 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
# 58 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
	step_end

# 71 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_MattScene_Movement_2:
# 71 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_up
# 71 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 71 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
	step_end

# 107 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_0:
# 107 "data/maps/TiksiTemple_Hall/scripts.pory"
	emote_exclamation_mark
# 107 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
# 107 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 107 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 107 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 107 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
	step_end

# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_1:
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_left
	step_end

# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_2:
# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
	step_end

# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_3:
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_up
	step_end

# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_4:
# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
	step_end

# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_5:
# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
	step_end

# 129 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Haru2_Movement_0:
# 129 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 129 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 129 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 129 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
	step_end

# 131 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Haru2_Movement_1:
# 131 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_right
	step_end

# 135 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Haru2_Movement_2:
# 135 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 135 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_left
	step_end

# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Haru2_Movement_3:
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
	step_end

TiksiTemple_Hall_EventScript_MattScene_Text_0:
# 55 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Look at it. It doesn't fight. It\n"
	.string "just waits.$"

TiksiTemple_Hall_EventScript_MattScene_Text_1:
# 61 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: So. {PLAYER}. All the way from\n"
	.string "Tosa to the top of the world.\p"
	.string "Five giants, and a Guardian at every\n"
	.string "door. They'd never have opened for me.\l"
	.string "For you, they did.\p"
	.string "So I let you get on with it. Every giant\n"
	.string "you woke shook the sea. And every time\l"
	.string "it shook, THIS came a little closer, to\l"
	.string "see why.$"

TiksiTemple_Hall_EventScript_MattScene_Text_2:
# 62 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: It was lying in the mouth of\n"
	.string "Tosa's harbour before there was a\l"
	.string "harbour. The lion of the sea. And now\l"
	.string "it's in my net.\p"
	.string "Whoever keeps it keeps the harbour.\n"
	.string "Every ship, every crate, every cage. I'll\l"
	.string "never have to smuggle anything again.\l"
	.string "They'll ask ME.\p"
	.string "Archie wanted to save the sea. I only\n"
	.string "want to own it. Out of my way,\l"
	.string "{PLAYER}.$"

TiksiTemple_Hall_EventScript_MattScene_Text_3:
# 67 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: It makes no difference! That net\n"
	.string "is steel. Nobody can cut it. Nobody can\l"
	.string "even lift…$"

TiksiTemple_Hall_EventScript_MattScene_Text_4:
# 78 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "The net tore from one end to the other.\p"
	.string "Something huge turned over, once, and\n"
	.string "went down through the mountain to the\l"
	.string "sea.$"

TiksiTemple_Hall_EventScript_MattScene_Text_5:
# 79 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: …No. No, no, no. Come BACK!$"

TiksiTemple_Hall_EventScript_Arrest_Text_0:
# 114 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: {PLAYER}! That stair! Half of it\n"
	.string "isn't even THERE!\p"
	.string "It's all right. I brought some people.$"

TiksiTemple_Hall_EventScript_Arrest_Text_1:
# 115 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Officer: Matt, of Team Torrent? Tosa\n"
	.string "and Tiksi have both signed this one. We\l"
	.string "don't believe that's ever happened\l"
	.string "before.\p"
	.string "You're under arrest. Mind the step.$"

TiksiTemple_Hall_EventScript_Arrest_Text_2:
# 116 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Take me, then. It won't stop. The\n"
	.string "ships are paid for, and there's a man\l"
	.string "who pays for them.\p"
	.string "Somebody always takes over the books.$"

TiksiTemple_Hall_EventScript_Haru2_Text_0:
# 133 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: …Was that it, just now? The lion\n"
	.string "of the sea?\p"
	.string "I ran all the way up here to see it. I\n"
	.string "thought I'd want to catch it. And I\l"
	.string "don't. It's gone home. That's better.$"

TiksiTemple_Hall_EventScript_Haru2_Text_1:
# 137 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: I've caught so many Pokémon,\n"
	.string "{PLAYER}. Do you know what I want\l"
	.string "now? Somebody to battle. Somebody\l"
	.string "really good. The best there is!\p"
	.string "And I can't be the only one. So I'm going\n"
	.string "to open the Battle Park, on Pokétopia.\l"
	.string "It's built. It's been sitting there with\l"
	.string "its doors shut, because nobody could\l"
	.string "say who it was for.\p"
	.string "Well, it's for US. The strongest Trainers\n"
	.string "anywhere, every single day. You'd\l"
	.string "better come!$"

TiksiTemple_Hall_EventScript_Haru2_Text_2:
# 138 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: You needn't rush home, though.\n"
	.string "Stern's keeping the ship at Furong\l"
	.string "Village, and it can sail in daylight now.\l"
	.string "There must be plenty of Tiksi you\l"
	.string "haven't seen.\p"
	.string "I'm going back down to the boat. Do you\n"
	.string "want to walk with me?$"

TiksiTemple_Hall_EventScript_Haru2_Text_3:
# 140 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: Race you to the clouds!$"

TiksiTemple_Hall_EventScript_Haru2_Text_4:
# 148 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: Then I'll see you at the Battle\n"
	.string "Park, {PLAYER}. Bring your best!$"

TiksiTemple_Hall_Text_MattDefeat::
# 86 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Tosa. It's always somebody from\n"
	.string "Tosa.$"
