TiksiTemple_Hall_MapScripts::
# 11 "data/maps/TiksiTemple_Hall/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 24 "data/maps/TiksiTemple_Hall/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 12 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_11
# 13 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_12
# 14 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_14
# 15 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_set FLAG_SYS_TIKSI_STORY_CLEAR, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 21 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_15
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 16 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_TEMP_1, 1
# 17 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_unset FLAG_CAUGHT_MERAPURA, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 18 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_13
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_LOAD:
# 25 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_EmptyPool
	return


TiksiTemple_Hall_EventScript_Trigger11::
# 30 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 31 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Trigger11_Movement_0
# 32 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 33 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Trigger12::
# 37 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 38 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Trigger13::
# 42 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 43 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Trigger13_Movement_0
# 44 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 45 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Trigger14::
# 49 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 50 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Trigger14_Movement_0
# 51 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 52 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Matt::
# 56 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 57 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Machine::
# 62 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Machine_Text_0, MSGBOX_SIGN
	return


TiksiTemple_Hall_EventScript_MachineDead::
# 66 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MachineDead_Text_0, MSGBOX_SIGN
	return


TiksiTemple_Hall_EventScript_MattScene::
# 71 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_TEMP_1, 1
# 72 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_MattScene_Movement_0
# 73 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 74 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_0
# 75 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_1
# 76 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 77 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 20
# 78 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_MattScene_Movement_1
# 79 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 80 "data/maps/TiksiTemple_Hall/scripts.pory"
	playbgm MUS_ENCOUNTER_AQUA, FALSE
# 81 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_2
# 82 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_3
# 83 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 84 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_EARTHQUAKE
# 85 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 86 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_4
# 87 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_5
# 88 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_6
# 89 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 90 "data/maps/TiksiTemple_Hall/scripts.pory"
	trainerbattle_no_intro TRAINER_MATT_TEMPLE, TiksiTemple_Hall_Text_MattDefeat
# 91 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEAM_TORRENT_FINISHED
# 92 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_SYS_TIKSI_STORY_CLEAR
# 93 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_7
# 94 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 95 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_PullCable
# 96 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Arrest
# 97 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shelly
# 98 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Haru2
# 99 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	return


TiksiTemple_Hall_EventScript_PullCable::
# 104 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_PullCable_Movement_0
# 105 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 106 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_PullCable_Text_0
# 107 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 108 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_SELF_DESTRUCT
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_MACHINE
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_15
# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_MACHINE_DEAD
# 113 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 40
# 114 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_PullCable_Text_1
# 115 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_SURF
# 116 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 30
# 117 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_PullCable_Text_2
# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_PullCable_Movement_1
# 119 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 120 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_PullCable_Text_3
# 121 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
	return


TiksiTemple_Hall_EventScript_PoolNudge::
# 130 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_TEMP_2, 1
# 131 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_set FLAG_TEMP_13, TiksiTemple_Hall_EventScript_PoolNudge_1
	return

TiksiTemple_Hall_EventScript_PoolNudge_1:
# 132 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 133 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_PUDDLE
# 134 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_PoolNudge_Text_0
# 135 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 136 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	return


TiksiTemple_Hall_EventScript_Pool::
# 142 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 143 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_unset FLAG_TEMP_13, TiksiTemple_Hall_EventScript_Pool_2
# 149 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Pool_Text_1
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 151 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_DIVE
# 152 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 153 "data/maps/TiksiTemple_Hall/scripts.pory"
	playmoncry SPECIES_MERAPURA, CRY_MODE_ENCOUNTER
# 154 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 40
# 155 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmoncry
# 156 "data/maps/TiksiTemple_Hall/scripts.pory"
	setwildbattle SPECIES_MERAPURA, 75
# 157 "data/maps/TiksiTemple_Hall/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitstate
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_13
# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 161 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq TiksiTemple_Hall_EventScript_Pool_5
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Pool_Text_2
# 167 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 168 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	return

TiksiTemple_Hall_EventScript_Pool_2:
# 144 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Pool_Text_0
# 145 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 146 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	end

TiksiTemple_Hall_EventScript_Pool_5:
# 162 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_CAUGHT_MERAPURA
# 163 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	end


TiksiTemple_Hall_EventScript_Shake::
# 172 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8004, 2
# 173 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8005, 1
# 174 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8006, 10
# 175 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8007, 5
# 176 "data/maps/TiksiTemple_Hall/scripts.pory"
	special ShakeCamera
# 177 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitstate
	return


TiksiTemple_Hall_EventScript_Arrest::
# 182 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_11
# 183 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_12
# 184 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_14
# 185 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_HARU
# 186 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_OFFICER_1
# 187 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_OFFICER_2
# 188 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_SHELLY
# 189 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_PIN
# 190 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Arrest_Movement_0
# 191 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_HARU, TiksiTemple_Hall_EventScript_Arrest_Movement_1
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_1, TiksiTemple_Hall_EventScript_Arrest_Movement_2
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_2, TiksiTemple_Hall_EventScript_Arrest_Movement_3
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_SHELLY, TiksiTemple_Hall_EventScript_Arrest_Movement_4
# 196 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_Arrest_Movement_5
# 197 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement LOCALID_TEMPLE_SHELLY
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Arrest_Movement_6
# 199 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 200 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_0
# 201 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_1
# 202 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_2
# 203 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 204 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_Arrest_Movement_6
# 205 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 206 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_3
# 207 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_4
# 208 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 209 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_Arrest_Movement_7
# 210 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_2, TiksiTemple_Hall_EventScript_Arrest_Movement_8
# 211 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_1, TiksiTemple_Hall_EventScript_Arrest_Movement_8
# 212 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_Arrest_Movement_8
# 213 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement LOCALID_TEMPLE_MATT
# 214 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_OFFICER_1
# 215 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_OFFICER_2
# 216 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_MATT
	return


TiksiTemple_Hall_EventScript_Shelly::
# 221 "data/maps/TiksiTemple_Hall/scripts.pory"
	fadedefaultbgm
# 222 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_SHELLY, TiksiTemple_Hall_EventScript_Trigger11_Movement_0
# 223 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 224 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Shelly_Text_0
# 225 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Shelly_Text_1
# 226 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_SHELLY, TiksiTemple_Hall_EventScript_Shelly_Movement_0
# 228 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 229 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_SHELLY
	return


TiksiTemple_Hall_EventScript_Haru2::
# 233 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Arrest_Movement_6
# 234 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 235 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_0
# 236 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_1
# 237 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_2, MSGBOX_YESNO
# 238 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq TiksiTemple_Hall_EventScript_Haru2_2
# 247 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_4
# 248 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 249 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_HARU, TiksiTemple_Hall_EventScript_Haru2_Movement_0
# 250 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 251 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_HARU
	return

TiksiTemple_Hall_EventScript_Haru2_2:
# 239 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_3
# 240 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 241 "data/maps/TiksiTemple_Hall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 242 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 60
# 243 "data/maps/TiksiTemple_Hall/scripts.pory"
	warpsilent MAP_FURONG_VILLAGE, 22, 11
# 244 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitstate
	end


# 255 "data/maps/TiksiTemple_Hall/scripts.pory"

# 256 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_EmptyPool::
# 257 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 7, 0x3C6, TRUE
# 258 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 7, 0x3C7, TRUE
# 259 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 7, 0x3C7, TRUE
# 260 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 7, 0x3C7, TRUE
# 261 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 7, 0x3C7, TRUE
# 262 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 7, 0x3C7, TRUE
# 263 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 7, 0x3C7, TRUE
# 264 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 7, 0x3C8, TRUE
# 265 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 8, 0x3C9, TRUE
# 266 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 8, 0x3CA, TRUE
# 267 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 8, 0x3CA, TRUE
# 268 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 8, 0x3CA, TRUE
# 269 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 8, 0x3CA, TRUE
# 270 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 8, 0x3CA, TRUE
# 271 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 8, 0x3CA, TRUE
# 272 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 8, 0x3CB, TRUE
# 273 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 9, 0x3C9, TRUE
# 274 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 9, 0x3CA, TRUE
# 275 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 9, 0x3CA, TRUE
# 276 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 9, 0x3CA, TRUE
# 277 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 9, 0x3CA, TRUE
# 278 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 9, 0x3CA, TRUE
# 279 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 9, 0x3CA, TRUE
# 280 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 9, 0x3CB, TRUE
# 281 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 10, 0x3C9, TRUE
# 282 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 10, 0x3CA, TRUE
# 283 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 10, 0x3CA, TRUE
# 284 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 10, 0x3CA, TRUE
# 285 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 10, 0x3CA, TRUE
# 286 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 10, 0x3CA, TRUE
# 287 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 10, 0x3CA, TRUE
# 288 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 10, 0x3CB, TRUE
# 289 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 11, 0x3CC, TRUE
# 290 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 11, 0x3CD, TRUE
# 291 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 11, 0x3CD, TRUE
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 11, 0x3CD, TRUE
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 11, 0x3CD, TRUE
# 294 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 11, 0x3CD, TRUE
# 295 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 11, 0x3CD, TRUE
# 296 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 11, 0x3CE, TRUE
# 297 "data/maps/TiksiTemple_Hall/scripts.pory"
	return

# 31 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Trigger11_Movement_0:
# 31 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
	step_end

# 43 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Trigger13_Movement_0:
# 43 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
	step_end

# 50 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Trigger14_Movement_0:
# 50 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 50 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
	step_end

# 72 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_MattScene_Movement_0:
# 72 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
	step_end

# 78 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_MattScene_Movement_1:
# 78 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
# 78 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
	step_end

# 104 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_PullCable_Movement_0:
# 104 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
# 104 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
# 104 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_up
	step_end

# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_PullCable_Movement_1:
# 118 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_right
	step_end

# 190 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_0:
# 190 "data/maps/TiksiTemple_Hall/scripts.pory"
	emote_exclamation_mark
# 190 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
	step_end

# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_1:
# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 192 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_right
	step_end

# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_2:
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
	step_end

# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_3:
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_up
	step_end

# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_4:
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 195 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_right
	step_end

# 196 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_5:
# 196 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 196 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 196 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 196 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 196 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 196 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 196 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
	step_end

# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_6:
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_left
	step_end

# 209 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_7:
# 209 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
	step_end

# 210 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_8:
# 210 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 210 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 210 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 210 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 210 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 210 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 210 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 210 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
	step_end

# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Shelly_Movement_0:
# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 227 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
	step_end

# 249 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Haru2_Movement_0:
# 249 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 249 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 249 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 249 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 249 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 249 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 249 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 249 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 249 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
	step_end

TiksiTemple_Hall_EventScript_Machine_Text_0:
# 62 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "A Silph machine, humming. Its cable runs\n"
	.string "over the edge and down into the water.$"

TiksiTemple_Hall_EventScript_MachineDead_Text_0:
# 66 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Silph's machine, cold and quiet. Its\n"
	.string "cable lies in a heap where you pulled it\l"
	.string "out.$"

TiksiTemple_Hall_EventScript_MattScene_Text_0:
# 74 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "A low hum comes from the machine. Five\n"
	.string "notes, the same five, over and over.$"

TiksiTemple_Hall_EventScript_MattScene_Text_1:
# 75 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Hear that? They've been\n"
	.string "answering since you woke the last one.$"

TiksiTemple_Hall_EventScript_MattScene_Text_2:
# 81 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: So. {PLAYER}. All the way from\n"
	.string "Tosa to the top of the world.\p"
	.string "Five giants, and a Guardian at every\n"
	.string "door. They'd never have opened for me.\l"
	.string "They opened for you. So I let you wake\l"
	.string "them, one after another, and I counted.$"

TiksiTemple_Hall_EventScript_MattScene_Text_3:
# 82 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Do you know what lies under\n"
	.string "Tiksi? Under Tosa, under all of it?\p"
	.string "The one who made the giants. The king,\n"
	.string "who dragged the land together with\l"
	.string "ropes of stone before there was a\l"
	.string "single person to stand on it.\p"
	.string "When all five call, the king wakes. And\n"
	.string "what it pulled together, it can pull\l"
	.string "apart.$"

TiksiTemple_Hall_EventScript_MattScene_Text_4:
# 86 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "The whole mountain shook. Far below,\n"
	.string "the sea was drawing back from the\l"
	.string "shore.$"

TiksiTemple_Hall_EventScript_MattScene_Text_5:
# 87 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: I've read every page Hisui left\n"
	.string "behind. It was better then. The land\l"
	.string "belonged to the Pokémon, and people\l"
	.string "kept to the edges of it, and were\l"
	.string "afraid, and were right to be.\p"
	.string "Look what we've done since. Every coast\n"
	.string "is a harbour. Every forest is a timber\l"
	.string "yard. Every Pokémon is a price on a\l"
	.string "crate. I should know. I sold half of\l"
	.string "them.$"

TiksiTemple_Hall_EventScript_MattScene_Text_6:
# 88 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: People are a sickness on the\n"
	.string "Pokémon's world, {PLAYER}. Me as well.\l"
	.string "I'm not asking to be spared.\p"
	.string "Let the land go under. Let something\n"
	.string "new come up out of the sea, with no\l"
	.string "roads on it, no boats, no us. Only them.\p"
	.string "Archie wanted to give the sea back to\n"
	.string "the Pokémon. I'm giving them\l"
	.string "everything. Out of my way.$"

TiksiTemple_Hall_EventScript_MattScene_Text_7:
# 93 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: It makes no difference. Beat me\n"
	.string "all you like. The machine doesn't need\l"
	.string "me any more. It'll call until the king\l"
	.string "answers.$"

TiksiTemple_Hall_EventScript_PullCable_Text_0:
# 106 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "{PLAYER} took hold of the cable where\n"
	.string "it went into the box, as Shelly said, and\l"
	.string "pulled.$"

TiksiTemple_Hall_EventScript_PullCable_Text_1:
# 114 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "The machine gave a crack and went\n"
	.string "quiet.\p"
	.string "The five notes stopped. The mountain\n"
	.string "gave one long shudder, and was still.$"

TiksiTemple_Hall_EventScript_PullCable_Text_2:
# 117 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Far below, the sea came rushing back.\p"
	.string "Something in the pool turned over once,\n"
	.string "huge and slow, and sank away again.$"

TiksiTemple_Hall_EventScript_PullCable_Text_3:
# 120 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: …It was so close. I could feel it\n"
	.string "breathing.$"

TiksiTemple_Hall_EventScript_PoolNudge_Text_0:
# 134 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Something is moving in the pool.$"

TiksiTemple_Hall_EventScript_Pool_Text_0:
# 144 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "The water is dark and very deep.\n"
	.string "Somewhere far below, you can hear the\l"
	.string "sea.$"

TiksiTemple_Hall_EventScript_Pool_Text_1:
# 149 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Something huge is rising through the\n"
	.string "water…$"

TiksiTemple_Hall_EventScript_Pool_Text_2:
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "It sank back down through the mountain\n"
	.string "to the sea.$"

TiksiTemple_Hall_EventScript_Arrest_Text_0:
# 200 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: {PLAYER}! That stair! Half of it\n"
	.string "isn't even THERE!\p"
	.string "We came up round the north side, and\n"
	.string "found Shelly on the Peak. It's all right.\l"
	.string "I brought some people.$"

TiksiTemple_Hall_EventScript_Arrest_Text_1:
# 201 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Officer: Matt, of Team Torrent? Tosa\n"
	.string "and Tiksi have both signed this one. We\l"
	.string "don't believe that's ever happened\l"
	.string "before.\p"
	.string "You're under arrest. Mind the step.$"

TiksiTemple_Hall_EventScript_Arrest_Text_2:
# 202 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Take me, then. It's still down\n"
	.string "there, asleep. Somebody else will come\l"
	.string "looking for it, one day.\p"
	.string "And ask who paid for the boats. They\n"
	.string "were never mine.$"

TiksiTemple_Hall_EventScript_Arrest_Text_3:
# 206 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Shelly.$"

TiksiTemple_Hall_EventScript_Arrest_Text_4:
# 207 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Shelly: Don't. You don't get to say my\n"
	.string "name like that any more.$"

TiksiTemple_Hall_EventScript_Shelly_Text_0:
# 224 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Shelly: The officers have my statement.\n"
	.string "All of it. The boats, the crates, the\l"
	.string "cable, the President in the lodge. They\l"
	.string "wrote down every word.\p"
	.string "They asked if I was coming down with\n"
	.string "the rest of Torrent. I said no. I'm not\l"
	.string "going down this mountain as one of his.\p"
	.string "The ones who walked out with me are\n"
	.string "waiting at the bottom. There are\l"
	.string "Pokémon in crates all over Tiksi that\l"
	.string "nobody came back for. Somebody has to\l"
	.string "look after them.\p"
	.string "It's going to be us. We're not Team\n"
	.string "Torrent any more. I don't know what we\l"
	.string "are yet.$"

TiksiTemple_Hall_EventScript_Shelly_Text_1:
# 225 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Shelly: Oh, and the officers found\n"
	.string "these on the two at the foot of the\l"
	.string "stair. My Pokémon. All of them.\p"
	.string "You'd have brought them down for me. I\n"
	.string "know you would. Don't tell anyone I said\l"
	.string "thank you, {PLAYER}.$"

TiksiTemple_Hall_EventScript_Haru2_Text_0:
# 235 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: The whole mountain was shaking,\n"
	.string "all the way up. Then it just stopped,\l"
	.string "and the sea came back in. Was that you?\p"
	.string "The king of the giants. Imagine meeting\n"
	.string "it. I'd have wanted to catch it, once.\l"
	.string "Now I'd like it to sleep.$"

TiksiTemple_Hall_EventScript_Haru2_Text_1:
# 236 "data/maps/TiksiTemple_Hall/scripts.pory"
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
# 237 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: You needn't rush home, though.\n"
	.string "Stern's keeping the ship at Furong\l"
	.string "Village, and it can sail in daylight now.\l"
	.string "There must be plenty of Tiksi you\l"
	.string "haven't seen.\p"
	.string "I'm going back down to the boat. Do you\n"
	.string "want to walk with me?$"

TiksiTemple_Hall_EventScript_Haru2_Text_3:
# 239 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: Race you to the clouds!$"

TiksiTemple_Hall_EventScript_Haru2_Text_4:
# 247 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: Then I'll see you at the Battle\n"
	.string "Park, {PLAYER}. Bring your best!$"

TiksiTemple_Hall_Text_MattDefeat::
# 124 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Tosa. It's always somebody from\n"
	.string "Tosa.$"
