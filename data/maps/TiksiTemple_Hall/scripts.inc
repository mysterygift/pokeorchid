TiksiTemple_Hall_MapScripts::
# 7 "data/maps/TiksiTemple_Hall/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 17 "data/maps/TiksiTemple_Hall/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 8 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_11
# 9 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_12
# 10 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_set FLAG_SYS_TIKSI_STORY_CLEAR, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 11 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_TEMP_1, 1
# 12 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_unset FLAG_CAUGHT_MERAPURA, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_3
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 13 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_13
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_LOAD:
# 18 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_set FLAG_SYS_TIKSI_STORY_CLEAR, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 19 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_EmptyPool
	return


TiksiTemple_Hall_EventScript_Trigger11::
# 25 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 26 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Trigger11_Movement_0
# 27 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 28 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Trigger12::
# 32 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 33 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Trigger13::
# 37 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 38 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Trigger13_Movement_0
# 39 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 40 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Trigger14::
# 44 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 45 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Trigger14_Movement_0
# 46 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 47 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Matt::
# 51 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 52 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_MattScene::
# 57 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_TEMP_1, 1
# 58 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_MattScene_Movement_0
# 59 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 60 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_0
# 61 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 62 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 20
# 63 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_MattScene_Movement_1
# 64 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 65 "data/maps/TiksiTemple_Hall/scripts.pory"
	playbgm MUS_ENCOUNTER_AQUA, FALSE
# 66 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_1
# 67 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_2
# 68 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 69 "data/maps/TiksiTemple_Hall/scripts.pory"
	trainerbattle_no_intro TRAINER_MATT_TEMPLE, TiksiTemple_Hall_Text_MattDefeat
# 70 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEAM_TORRENT_FINISHED
# 71 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_SYS_TIKSI_STORY_CLEAR
# 72 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_3
# 73 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 74 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_ROCK_THROW
# 75 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 76 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_MattScene_Movement_2
# 77 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 78 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_DIVE
# 79 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 80 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_EmptyPool
# 81 "data/maps/TiksiTemple_Hall/scripts.pory"
	special DrawWholeMapView
# 82 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 40
# 83 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_4
# 84 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_5
# 85 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 86 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Arrest
# 87 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Haru2
# 88 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	return


TiksiTemple_Hall_EventScript_PoolNudge::
# 93 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_TEMP_2, 1
# 94 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_set FLAG_TEMP_13, TiksiTemple_Hall_EventScript_PoolNudge_1
	return

TiksiTemple_Hall_EventScript_PoolNudge_1:
# 95 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 96 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_PUDDLE
# 97 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_PoolNudge_Text_0
# 98 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 99 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	return


TiksiTemple_Hall_EventScript_Pool::
# 105 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 106 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_unset FLAG_TEMP_13, TiksiTemple_Hall_EventScript_Pool_2
# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Pool_Text_1
# 113 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 114 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_DIVE
# 115 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 116 "data/maps/TiksiTemple_Hall/scripts.pory"
	playmoncry SPECIES_MERAPURA, CRY_MODE_ENCOUNTER
# 117 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 40
# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmoncry
# 119 "data/maps/TiksiTemple_Hall/scripts.pory"
	setwildbattle SPECIES_MERAPURA, 75
# 120 "data/maps/TiksiTemple_Hall/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 121 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitstate
# 122 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_13
# 123 "data/maps/TiksiTemple_Hall/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 124 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq TiksiTemple_Hall_EventScript_Pool_5
# 129 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Pool_Text_2
# 130 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 131 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	return

TiksiTemple_Hall_EventScript_Pool_2:
# 107 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Pool_Text_0
# 108 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	end

TiksiTemple_Hall_EventScript_Pool_5:
# 125 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_CAUGHT_MERAPURA
# 126 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	end


TiksiTemple_Hall_EventScript_Shake::
# 139 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8004, 2
# 140 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8005, 1
# 141 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8006, 10
# 142 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8007, 5
# 143 "data/maps/TiksiTemple_Hall/scripts.pory"
	special ShakeCamera
# 144 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitstate
	return


TiksiTemple_Hall_EventScript_Arrest::
# 149 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_11
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_12
# 151 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_HARU
# 152 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_OFFICER_1
# 153 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_OFFICER_2
# 154 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_PIN
# 155 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Arrest_Movement_0
# 156 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_HARU, TiksiTemple_Hall_EventScript_Arrest_Movement_1
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_1, TiksiTemple_Hall_EventScript_Arrest_Movement_2
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_2, TiksiTemple_Hall_EventScript_Arrest_Movement_3
# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_Arrest_Movement_4
# 161 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement LOCALID_TEMPLE_OFFICER_2
# 162 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_0
# 163 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_1
# 164 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_2
# 165 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_2, TiksiTemple_Hall_EventScript_Arrest_Movement_5
# 167 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_1, TiksiTemple_Hall_EventScript_Arrest_Movement_5
# 168 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_Arrest_Movement_5
# 169 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement LOCALID_TEMPLE_MATT
# 170 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_OFFICER_1
# 171 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_OFFICER_2
# 172 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_MATT
	return


TiksiTemple_Hall_EventScript_Haru2::
# 176 "data/maps/TiksiTemple_Hall/scripts.pory"
	fadedefaultbgm
# 177 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_HARU, TiksiTemple_Hall_EventScript_Haru2_Movement_0
# 178 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 179 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Haru2_Movement_1
# 180 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 181 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_0
# 182 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 183 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_HARU, TiksiTemple_Hall_EventScript_Haru2_Movement_2
# 184 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 185 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_1
# 186 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_2, MSGBOX_YESNO
# 187 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq TiksiTemple_Hall_EventScript_Haru2_2
# 196 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_4
# 197 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_HARU, TiksiTemple_Hall_EventScript_Haru2_Movement_3
# 199 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 200 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_HARU
	return

TiksiTemple_Hall_EventScript_Haru2_2:
# 188 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_3
# 189 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 190 "data/maps/TiksiTemple_Hall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 191 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 60
# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
	warpsilent MAP_FURONG_VILLAGE, 22, 11
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitstate
	end


# 204 "data/maps/TiksiTemple_Hall/scripts.pory"

# 205 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_EmptyPool::
# 206 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 7, 0x3C6, TRUE
# 207 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 7, 0x3C7, TRUE
# 208 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 7, 0x3C7, TRUE
# 209 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 7, 0x3C7, TRUE
# 210 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 7, 0x3C7, TRUE
# 211 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 7, 0x3C7, TRUE
# 212 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 7, 0x3C7, TRUE
# 213 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 7, 0x3C8, TRUE
# 214 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 8, 0x3C9, TRUE
# 215 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 8, 0x3CA, TRUE
# 216 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 8, 0x3CA, TRUE
# 217 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 8, 0x3CA, TRUE
# 218 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 8, 0x3CA, TRUE
# 219 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 8, 0x3CA, TRUE
# 220 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 8, 0x3CA, TRUE
# 221 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 8, 0x3CB, TRUE
# 222 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 9, 0x3C9, TRUE
# 223 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 9, 0x3CA, TRUE
# 224 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 9, 0x3CA, TRUE
# 225 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 9, 0x3CA, TRUE
# 226 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 9, 0x3CA, TRUE
# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 9, 0x3CA, TRUE
# 228 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 9, 0x3CA, TRUE
# 229 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 9, 0x3CB, TRUE
# 230 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 10, 0x3C9, TRUE
# 231 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 10, 0x3CA, TRUE
# 232 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 10, 0x3CA, TRUE
# 233 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 10, 0x3CA, TRUE
# 234 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 10, 0x3CA, TRUE
# 235 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 10, 0x3CA, TRUE
# 236 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 10, 0x3CA, TRUE
# 237 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 10, 0x3CB, TRUE
# 238 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 11, 0x3CC, TRUE
# 239 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 11, 0x3CD, TRUE
# 240 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 11, 0x3CD, TRUE
# 241 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 11, 0x3CD, TRUE
# 242 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 11, 0x3CD, TRUE
# 243 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 11, 0x3CD, TRUE
# 244 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 11, 0x3CD, TRUE
# 245 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 11, 0x3CE, TRUE
# 246 "data/maps/TiksiTemple_Hall/scripts.pory"
	return

# 26 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Trigger11_Movement_0:
# 26 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
	step_end

# 38 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Trigger13_Movement_0:
# 38 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
	step_end

# 45 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Trigger14_Movement_0:
# 45 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 45 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
	step_end

# 58 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_MattScene_Movement_0:
# 58 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
	step_end

# 63 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_MattScene_Movement_1:
# 63 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
# 63 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
	step_end

# 76 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_MattScene_Movement_2:
# 76 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_up
# 76 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 76 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
	step_end

# 155 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_0:
# 155 "data/maps/TiksiTemple_Hall/scripts.pory"
	emote_exclamation_mark
# 155 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
# 155 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 155 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 155 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 155 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
	step_end

# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_1:
# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_left
	step_end

# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_2:
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
	step_end

# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_3:
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_up
	step_end

# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_4:
# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
	step_end

# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_5:
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
	step_end

# 177 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Haru2_Movement_0:
# 177 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 177 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 177 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 177 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
	step_end

# 179 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Haru2_Movement_1:
# 179 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_right
	step_end

# 183 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Haru2_Movement_2:
# 183 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 183 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_left
	step_end

# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Haru2_Movement_3:
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
	step_end

TiksiTemple_Hall_EventScript_MattScene_Text_0:
# 60 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Look at it. It doesn't fight. It\n"
	.string "just waits.$"

TiksiTemple_Hall_EventScript_MattScene_Text_1:
# 66 "data/maps/TiksiTemple_Hall/scripts.pory"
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
# 67 "data/maps/TiksiTemple_Hall/scripts.pory"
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
# 72 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: It makes no difference! That net\n"
	.string "is steel. Nobody can cut it. Nobody can\l"
	.string "even lift…$"

TiksiTemple_Hall_EventScript_MattScene_Text_4:
# 83 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "The net tore from one end to the other.\p"
	.string "Something huge turned over, once, and\n"
	.string "went down through the mountain to the\l"
	.string "sea.$"

TiksiTemple_Hall_EventScript_MattScene_Text_5:
# 84 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: …No. No, no, no. Come BACK!$"

TiksiTemple_Hall_EventScript_PoolNudge_Text_0:
# 97 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Something is moving in the pool.$"

TiksiTemple_Hall_EventScript_Pool_Text_0:
# 107 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "The torn net lies on the bottom of the\n"
	.string "pool.$"

TiksiTemple_Hall_EventScript_Pool_Text_1:
# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Something huge is rising through the\n"
	.string "water…$"

TiksiTemple_Hall_EventScript_Pool_Text_2:
# 129 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "It sank back down through the mountain\n"
	.string "to the sea.$"

TiksiTemple_Hall_EventScript_Arrest_Text_0:
# 162 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: {PLAYER}! That stair! Half of it\n"
	.string "isn't even THERE!\p"
	.string "It's all right. I brought some people.$"

TiksiTemple_Hall_EventScript_Arrest_Text_1:
# 163 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Officer: Matt, of Team Torrent? Tosa\n"
	.string "and Tiksi have both signed this one. We\l"
	.string "don't believe that's ever happened\l"
	.string "before.\p"
	.string "You're under arrest. Mind the step.$"

TiksiTemple_Hall_EventScript_Arrest_Text_2:
# 164 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Take me, then. It won't stop. The\n"
	.string "ships are paid for, and there's a man\l"
	.string "who pays for them.\p"
	.string "Somebody always takes over the books.$"

TiksiTemple_Hall_EventScript_Haru2_Text_0:
# 181 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: …Was that it, just now? The lion\n"
	.string "of the sea?\p"
	.string "I ran all the way up here to see it. I\n"
	.string "thought I'd want to catch it. And I\l"
	.string "don't. It's gone home. That's better.$"

TiksiTemple_Hall_EventScript_Haru2_Text_1:
# 185 "data/maps/TiksiTemple_Hall/scripts.pory"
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
# 186 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: You needn't rush home, though.\n"
	.string "Stern's keeping the ship at Furong\l"
	.string "Village, and it can sail in daylight now.\l"
	.string "There must be plenty of Tiksi you\l"
	.string "haven't seen.\p"
	.string "I'm going back down to the boat. Do you\n"
	.string "want to walk with me?$"

TiksiTemple_Hall_EventScript_Haru2_Text_3:
# 188 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: Race you to the clouds!$"

TiksiTemple_Hall_EventScript_Haru2_Text_4:
# 196 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: Then I'll see you at the Battle\n"
	.string "Park, {PLAYER}. Bring your best!$"

TiksiTemple_Hall_Text_MattDefeat::
# 134 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Tosa. It's always somebody from\n"
	.string "Tosa.$"
