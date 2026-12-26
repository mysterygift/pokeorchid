TiksiTemple_Hall_MapScripts::
# 15 "data/maps/TiksiTemple_Hall/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 29 "data/maps/TiksiTemple_Hall/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_RESUME
# 40 "data/maps/TiksiTemple_Hall/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_LOAD
# 37 "data/maps/TiksiTemple_Hall/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 16 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_11
# 17 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_12
# 18 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_14
# 19 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_set FLAG_SYS_TIKSI_STORY_CLEAR, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 25 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_15
TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 27 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_KingCheck
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 20 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_TEMP_1, 1
# 21 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_unset FLAG_CAUGHT_MERAPURA, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
	goto TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 22 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_13
	goto TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_RESUME:
# 30 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_set FLAG_SYS_CTRL_OBJ_DELETE, TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_RESUME_1
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_RESUME_1:
# 31 "data/maps/TiksiTemple_Hall/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 32 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_RESUME_3
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_RESUME_3:
# 33 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_REGIGIGAS
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_LOAD:
# 41 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_EmptyPool
	return

TiksiTemple_Hall_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 38 "data/maps/TiksiTemple_Hall/scripts.pory"
	map_script_2 VAR_TEMP_3, 0, TiksiTemple_Hall_EventScript_KingNudge
	.2byte 0


TiksiTemple_Hall_EventScript_Trigger11::
# 46 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 47 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Trigger11_Movement_0
# 48 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 49 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Trigger12::
# 53 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 54 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Trigger13::
# 58 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 59 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Trigger13_Movement_0
# 60 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 61 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Trigger14::
# 65 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 66 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Trigger14_Movement_0
# 67 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 68 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Matt::
# 72 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 73 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto TiksiTemple_Hall_EventScript_MattScene
	return


TiksiTemple_Hall_EventScript_Machine::
# 78 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Machine_Text_0, MSGBOX_SIGN
	return


TiksiTemple_Hall_EventScript_MachineDead::
# 82 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MachineDead_Text_0, MSGBOX_SIGN
	return


TiksiTemple_Hall_EventScript_MattScene::
# 87 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_TEMP_1, 1
# 88 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_MattScene_Movement_0
# 89 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 90 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_0
# 91 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_1
# 92 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 93 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 20
# 94 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_MattScene_Movement_1
# 95 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 96 "data/maps/TiksiTemple_Hall/scripts.pory"
	playbgm MUS_ENCOUNTER_AQUA, FALSE
# 97 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_2
# 98 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_3
# 99 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 100 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_EARTHQUAKE
# 101 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 102 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_4
# 103 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_5
# 104 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_6
# 105 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 106 "data/maps/TiksiTemple_Hall/scripts.pory"
	trainerbattle_no_intro TRAINER_MATT_TEMPLE, TiksiTemple_Hall_Text_MattDefeat
# 107 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEAM_TORRENT_FINISHED
# 108 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_SYS_TIKSI_STORY_CLEAR
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_MattScene_Text_7
# 110 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 111 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_PullCable
# 112 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Arrest
# 113 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shelly
# 114 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Haru2
# 115 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	return


TiksiTemple_Hall_EventScript_PullCable::
# 120 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_PullCable_Movement_0
# 121 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 122 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_PullCable_Text_0
# 123 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 124 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_SELF_DESTRUCT
# 125 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 126 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_MACHINE
# 127 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_15
# 128 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_MACHINE_DEAD
# 129 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 40
# 130 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_PullCable_Text_1
# 131 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_SURF
# 132 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 30
# 133 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_PullCable_Text_2
# 134 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_PullCable_Movement_1
# 135 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 136 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_PullCable_Text_3
# 137 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
	return


TiksiTemple_Hall_EventScript_PoolNudge::
# 146 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_TEMP_2, 1
# 147 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_set FLAG_TEMP_13, TiksiTemple_Hall_EventScript_PoolNudge_1
	return

TiksiTemple_Hall_EventScript_PoolNudge_1:
# 148 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 149 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_PUDDLE
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_PoolNudge_Text_0
# 151 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 152 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	return


TiksiTemple_Hall_EventScript_Pool::
# 158 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 159 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_unset FLAG_TEMP_13, TiksiTemple_Hall_EventScript_Pool_2
# 165 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Pool_Text_1
# 166 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 167 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_DIVE
# 168 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 169 "data/maps/TiksiTemple_Hall/scripts.pory"
	playmoncry SPECIES_MERAPURA, CRY_MODE_ENCOUNTER
# 170 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 40
# 171 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmoncry
# 172 "data/maps/TiksiTemple_Hall/scripts.pory"
	setwildbattle SPECIES_MERAPURA, 75
# 173 "data/maps/TiksiTemple_Hall/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 174 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitstate
# 175 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_13
# 176 "data/maps/TiksiTemple_Hall/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 177 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq TiksiTemple_Hall_EventScript_Pool_5
# 182 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Pool_Text_2
# 183 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 184 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	return

TiksiTemple_Hall_EventScript_Pool_2:
# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Pool_Text_0
# 161 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 162 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	end

TiksiTemple_Hall_EventScript_Pool_5:
# 178 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_CAUGHT_MERAPURA
# 179 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	end


TiksiTemple_Hall_EventScript_KingCheck::
# 189 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_TEMP_16
# 190 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_unset FLAG_SYS_TIKSI_STORY_CLEAR, TiksiTemple_Hall_EventScript_KingCheck_2
# 190 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_set FLAG_CAUGHT_REGIGIGAS, TiksiTemple_Hall_EventScript_KingCheck_2
# 193 "data/maps/TiksiTemple_Hall/scripts.pory"
	checkspecies SPECIES_REGIROCK
# 194 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TiksiTemple_Hall_EventScript_KingCheck_7
# 197 "data/maps/TiksiTemple_Hall/scripts.pory"
	checkspecies SPECIES_REGICE
# 198 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TiksiTemple_Hall_EventScript_KingCheck_10
# 201 "data/maps/TiksiTemple_Hall/scripts.pory"
	checkspecies SPECIES_REGISTEEL
# 202 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TiksiTemple_Hall_EventScript_KingCheck_13
# 205 "data/maps/TiksiTemple_Hall/scripts.pory"
	checkspecies SPECIES_REGIELEKI
# 206 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TiksiTemple_Hall_EventScript_KingCheck_16
# 209 "data/maps/TiksiTemple_Hall/scripts.pory"
	checkspecies SPECIES_REGIDRAGO
# 210 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TiksiTemple_Hall_EventScript_KingCheck_19
# 213 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_16
	return

TiksiTemple_Hall_EventScript_KingCheck_2:
	return

TiksiTemple_Hall_EventScript_KingCheck_7:
	return

TiksiTemple_Hall_EventScript_KingCheck_10:
	return

TiksiTemple_Hall_EventScript_KingCheck_13:
	return

TiksiTemple_Hall_EventScript_KingCheck_16:
	return

TiksiTemple_Hall_EventScript_KingCheck_19:
	return


TiksiTemple_Hall_EventScript_KingNudge::
# 219 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_TEMP_3, 1
# 220 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_unset FLAG_TEMP_16, TiksiTemple_Hall_EventScript_KingNudge_1
	return

TiksiTemple_Hall_EventScript_KingNudge_1:
# 221 "data/maps/TiksiTemple_Hall/scripts.pory"
	lockall
# 222 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_EARTHQUAKE
# 223 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 224 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_KingNudge_Text_0
# 225 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 226 "data/maps/TiksiTemple_Hall/scripts.pory"
	releaseall
	return


TiksiTemple_Hall_EventScript_Rings::
# 232 "data/maps/TiksiTemple_Hall/scripts.pory"
	goto_if_set FLAG_CAUGHT_REGIGIGAS, TiksiTemple_Hall_EventScript_Rings_1
# 235 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Rings_Text_1, MSGBOX_SIGN
	return

TiksiTemple_Hall_EventScript_Rings_1:
# 233 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Rings_Text_0, MSGBOX_SIGN
	return


TiksiTemple_Hall_EventScript_Regigigas::
# 240 "data/maps/TiksiTemple_Hall/scripts.pory"
	lock
# 241 "data/maps/TiksiTemple_Hall/scripts.pory"
	faceplayer
# 242 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Regigigas_Text_0
# 243 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 244 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitse
# 245 "data/maps/TiksiTemple_Hall/scripts.pory"
	playmoncry SPECIES_REGIGIGAS, CRY_MODE_ENCOUNTER
# 246 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 40
# 247 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmoncry
# 248 "data/maps/TiksiTemple_Hall/scripts.pory"
	setwildbattle SPECIES_REGIGIGAS, 78
# 249 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_SYS_CTRL_OBJ_DELETE
# 250 "data/maps/TiksiTemple_Hall/scripts.pory"
	special StartRegiBattle
# 251 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitstate
# 252 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
# 253 "data/maps/TiksiTemple_Hall/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 254 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq TiksiTemple_Hall_EventScript_Regigigas_2
# 259 "data/maps/TiksiTemple_Hall/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 260 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_REGIGIGAS
# 261 "data/maps/TiksiTemple_Hall/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 262 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_M_EARTHQUAKE
# 263 "data/maps/TiksiTemple_Hall/scripts.pory"
	call TiksiTemple_Hall_EventScript_Shake
# 264 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Regigigas_Text_1
# 265 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 266 "data/maps/TiksiTemple_Hall/scripts.pory"
	release
	return

TiksiTemple_Hall_EventScript_Regigigas_2:
# 255 "data/maps/TiksiTemple_Hall/scripts.pory"
	setflag FLAG_CAUGHT_REGIGIGAS
# 256 "data/maps/TiksiTemple_Hall/scripts.pory"
	release
	end


TiksiTemple_Hall_EventScript_Shake::
# 270 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8004, 2
# 271 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8005, 1
# 272 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8006, 10
# 273 "data/maps/TiksiTemple_Hall/scripts.pory"
	setvar VAR_0x8007, 5
# 274 "data/maps/TiksiTemple_Hall/scripts.pory"
	special ShakeCamera
# 275 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitstate
	return


TiksiTemple_Hall_EventScript_Arrest::
# 280 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_11
# 281 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_12
# 282 "data/maps/TiksiTemple_Hall/scripts.pory"
	clearflag FLAG_TEMP_14
# 283 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_HARU
# 284 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_OFFICER_1
# 285 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_OFFICER_2
# 286 "data/maps/TiksiTemple_Hall/scripts.pory"
	addobject LOCALID_TEMPLE_SHELLY
# 287 "data/maps/TiksiTemple_Hall/scripts.pory"
	playse SE_PIN
# 288 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Arrest_Movement_0
# 289 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 290 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_HARU, TiksiTemple_Hall_EventScript_Arrest_Movement_1
# 291 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_1, TiksiTemple_Hall_EventScript_Arrest_Movement_2
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_2, TiksiTemple_Hall_EventScript_Arrest_Movement_3
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_SHELLY, TiksiTemple_Hall_EventScript_Arrest_Movement_4
# 294 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_Arrest_Movement_5
# 295 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement LOCALID_TEMPLE_SHELLY
# 296 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Arrest_Movement_6
# 297 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 298 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_0
# 299 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_1
# 300 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_2
# 301 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 302 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_Arrest_Movement_6
# 303 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 304 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_3
# 305 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Arrest_Text_4
# 306 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 307 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_Arrest_Movement_7
# 308 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_2, TiksiTemple_Hall_EventScript_Arrest_Movement_8
# 309 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_OFFICER_1, TiksiTemple_Hall_EventScript_Arrest_Movement_8
# 310 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_MATT, TiksiTemple_Hall_EventScript_Arrest_Movement_8
# 311 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement LOCALID_TEMPLE_MATT
# 312 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_OFFICER_1
# 313 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_OFFICER_2
# 314 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_MATT
	return


TiksiTemple_Hall_EventScript_Shelly::
# 319 "data/maps/TiksiTemple_Hall/scripts.pory"
	fadedefaultbgm
# 320 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_SHELLY, TiksiTemple_Hall_EventScript_Trigger11_Movement_0
# 321 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 322 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Shelly_Text_0
# 323 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Shelly_Text_1
# 324 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 325 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_SHELLY, TiksiTemple_Hall_EventScript_Shelly_Movement_0
# 326 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 327 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_SHELLY
	return


TiksiTemple_Hall_EventScript_Haru2::
# 331 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_PLAYER, TiksiTemple_Hall_EventScript_Arrest_Movement_6
# 332 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 333 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_0
# 334 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_1
# 335 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_2, MSGBOX_YESNO
# 336 "data/maps/TiksiTemple_Hall/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq TiksiTemple_Hall_EventScript_Haru2_2
# 345 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_4
# 346 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 347 "data/maps/TiksiTemple_Hall/scripts.pory"
	applymovement LOCALID_TEMPLE_HARU, TiksiTemple_Hall_EventScript_Haru2_Movement_0
# 348 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitmovement 0
# 349 "data/maps/TiksiTemple_Hall/scripts.pory"
	removeobject LOCALID_TEMPLE_HARU
	return

TiksiTemple_Hall_EventScript_Haru2_2:
# 337 "data/maps/TiksiTemple_Hall/scripts.pory"
	msgbox TiksiTemple_Hall_EventScript_Haru2_Text_3
# 338 "data/maps/TiksiTemple_Hall/scripts.pory"
	closemessage
# 339 "data/maps/TiksiTemple_Hall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 340 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay 60
# 341 "data/maps/TiksiTemple_Hall/scripts.pory"
	warpsilent MAP_FURONG_VILLAGE, 22, 11
# 342 "data/maps/TiksiTemple_Hall/scripts.pory"
	waitstate
	end


# 353 "data/maps/TiksiTemple_Hall/scripts.pory"

# 354 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_EmptyPool::
# 355 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 7, 0x3C6, TRUE
# 356 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 7, 0x3C7, TRUE
# 357 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 7, 0x3C7, TRUE
# 358 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 7, 0x3C7, TRUE
# 359 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 7, 0x3C7, TRUE
# 360 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 7, 0x3C7, TRUE
# 361 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 7, 0x3C7, TRUE
# 362 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 7, 0x3C8, TRUE
# 363 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 8, 0x3C9, TRUE
# 364 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 8, 0x3CA, TRUE
# 365 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 8, 0x3CA, TRUE
# 366 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 8, 0x3CA, TRUE
# 367 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 8, 0x3CA, TRUE
# 368 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 8, 0x3CA, TRUE
# 369 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 8, 0x3CA, TRUE
# 370 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 8, 0x3CB, TRUE
# 371 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 9, 0x3C9, TRUE
# 372 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 9, 0x3CA, TRUE
# 373 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 9, 0x3CA, TRUE
# 374 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 9, 0x3CA, TRUE
# 375 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 9, 0x3CA, TRUE
# 376 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 9, 0x3CA, TRUE
# 377 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 9, 0x3CA, TRUE
# 378 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 9, 0x3CB, TRUE
# 379 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 10, 0x3C9, TRUE
# 380 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 10, 0x3CA, TRUE
# 381 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 10, 0x3CA, TRUE
# 382 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 10, 0x3CA, TRUE
# 383 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 10, 0x3CA, TRUE
# 384 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 10, 0x3CA, TRUE
# 385 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 10, 0x3CA, TRUE
# 386 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 10, 0x3CB, TRUE
# 387 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 9, 11, 0x3CC, TRUE
# 388 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 10, 11, 0x3CD, TRUE
# 389 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 11, 11, 0x3CD, TRUE
# 390 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 12, 11, 0x3CD, TRUE
# 391 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 13, 11, 0x3CD, TRUE
# 392 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 14, 11, 0x3CD, TRUE
# 393 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 15, 11, 0x3CD, TRUE
# 394 "data/maps/TiksiTemple_Hall/scripts.pory"
	setmetatile 16, 11, 0x3CE, TRUE
# 395 "data/maps/TiksiTemple_Hall/scripts.pory"
	return

# 47 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Trigger11_Movement_0:
# 47 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
	step_end

# 59 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Trigger13_Movement_0:
# 59 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
	step_end

# 66 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Trigger14_Movement_0:
# 66 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 66 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
	step_end

# 88 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_MattScene_Movement_0:
# 88 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
	step_end

# 94 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_MattScene_Movement_1:
# 94 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
# 94 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
	step_end

# 120 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_PullCable_Movement_0:
# 120 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
# 120 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
# 120 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_up
	step_end

# 134 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_PullCable_Movement_1:
# 134 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_right
	step_end

# 288 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_0:
# 288 "data/maps/TiksiTemple_Hall/scripts.pory"
	emote_exclamation_mark
# 288 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
	step_end

# 290 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_1:
# 290 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 290 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 290 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 290 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 290 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 290 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 290 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
# 290 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 290 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_right
	step_end

# 291 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_2:
# 291 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 291 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 291 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 291 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 291 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 291 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 291 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 291 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_right
# 291 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
	step_end

# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_3:
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 292 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_up
	step_end

# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_4:
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_up
# 293 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_right
	step_end

# 294 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_5:
# 294 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 294 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 294 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 294 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 294 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 294 "data/maps/TiksiTemple_Hall/scripts.pory"
	delay_16
# 294 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
	step_end

# 296 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_6:
# 296 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_left
	step_end

# 307 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_7:
# 307 "data/maps/TiksiTemple_Hall/scripts.pory"
	face_down
	step_end

# 308 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Arrest_Movement_8:
# 308 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 308 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 308 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 308 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 308 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 308 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 308 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 308 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
	step_end

# 325 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Shelly_Movement_0:
# 325 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 325 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 325 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 325 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 325 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 325 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 325 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 325 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 325 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 325 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
	step_end

# 347 "data/maps/TiksiTemple_Hall/scripts.pory"
TiksiTemple_Hall_EventScript_Haru2_Movement_0:
# 347 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 347 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_left
# 347 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 347 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 347 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 347 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 347 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 347 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
# 347 "data/maps/TiksiTemple_Hall/scripts.pory"
	walk_down
	step_end

TiksiTemple_Hall_EventScript_Machine_Text_0:
# 78 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "A Silph machine, humming. Its cable runs\n"
	.string "over the edge and down into the water.$"

TiksiTemple_Hall_EventScript_MachineDead_Text_0:
# 82 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Silph's machine, cold and quiet. Its\n"
	.string "cable lies in a heap where you pulled it\l"
	.string "out.$"

TiksiTemple_Hall_EventScript_MattScene_Text_0:
# 90 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "A low hum comes from the machine. Five\n"
	.string "notes, the same five, over and over.$"

TiksiTemple_Hall_EventScript_MattScene_Text_1:
# 91 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Hear that? They've been\n"
	.string "answering since you woke the last one.$"

TiksiTemple_Hall_EventScript_MattScene_Text_2:
# 97 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: So. {PLAYER}. All the way from\n"
	.string "Tosa to the top of the world.\p"
	.string "Five giants, and a Guardian at every\n"
	.string "door. They'd never have opened for me.\l"
	.string "They opened for you. So I let you wake\l"
	.string "them, one after another, and I counted.$"

TiksiTemple_Hall_EventScript_MattScene_Text_3:
# 98 "data/maps/TiksiTemple_Hall/scripts.pory"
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
# 102 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "The whole mountain shook. Far below,\n"
	.string "the sea was drawing back from the\l"
	.string "shore.$"

TiksiTemple_Hall_EventScript_MattScene_Text_5:
# 103 "data/maps/TiksiTemple_Hall/scripts.pory"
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
# 104 "data/maps/TiksiTemple_Hall/scripts.pory"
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
# 109 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: It makes no difference. Beat me\n"
	.string "all you like. The machine doesn't need\l"
	.string "me any more. It'll call until the king\l"
	.string "answers.$"

TiksiTemple_Hall_EventScript_PullCable_Text_0:
# 122 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "{PLAYER} took hold of the cable where\n"
	.string "it went into the box, as Shelly said, and\l"
	.string "pulled.$"

TiksiTemple_Hall_EventScript_PullCable_Text_1:
# 130 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "The machine gave a crack and went\n"
	.string "quiet.\p"
	.string "The five notes stopped. The mountain\n"
	.string "gave one long shudder, and was still.$"

TiksiTemple_Hall_EventScript_PullCable_Text_2:
# 133 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Far below, the sea came rushing back.\p"
	.string "Something in the pool turned over once,\n"
	.string "huge and slow, and sank away again.$"

TiksiTemple_Hall_EventScript_PullCable_Text_3:
# 136 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: …It was so close. I could feel it\n"
	.string "breathing.$"

TiksiTemple_Hall_EventScript_PoolNudge_Text_0:
# 150 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Something is moving in the pool.$"

TiksiTemple_Hall_EventScript_Pool_Text_0:
# 160 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "The water is dark and very deep.\n"
	.string "Somewhere far below, you can hear the\l"
	.string "sea.$"

TiksiTemple_Hall_EventScript_Pool_Text_1:
# 165 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Something huge is rising through the\n"
	.string "water…$"

TiksiTemple_Hall_EventScript_Pool_Text_2:
# 182 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "It sank back down through the mountain\n"
	.string "to the sea.$"

TiksiTemple_Hall_EventScript_KingNudge_Text_0:
# 224 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Your Poké Balls began to shake.\n"
	.string "Something beyond the pool is answering.$"

TiksiTemple_Hall_EventScript_Rings_Text_0:
# 233 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Five stone rings, set round a sixth. The\n"
	.string "stone is cold and quiet now.$"

TiksiTemple_Hall_EventScript_Rings_Text_1:
# 235 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Five stone rings, set round a sixth, like\n"
	.string "the five giants round their king on the\l"
	.string "mural.\p"
	.string "If all five wake together, the king\n"
	.string "wakes.$"

TiksiTemple_Hall_EventScript_Regigigas_Text_0:
# 242 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "A huge figure of stone stands against\n"
	.string "the back wall, with moss growing over\l"
	.string "its feet. Your five giants are shaking\l"
	.string "in their Poké Balls.\p"
	.string "Its eyes lit up, one after another.$"

TiksiTemple_Hall_EventScript_Regigigas_Text_1:
# 264 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "The king's eyes went dark. The floor\n"
	.string "shook, and it sank back down under the\l"
	.string "hall to sleep.$"

TiksiTemple_Hall_EventScript_Arrest_Text_0:
# 298 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: {PLAYER}! That stair! Half of it\n"
	.string "isn't even THERE!\p"
	.string "We came up round the north side, and\n"
	.string "found Shelly on the Peak. It's all right.\l"
	.string "I brought some people.$"

TiksiTemple_Hall_EventScript_Arrest_Text_1:
# 299 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Officer: Matt, of Team Torrent? Tosa\n"
	.string "and Tiksi have both signed this one. We\l"
	.string "don't believe that's ever happened\l"
	.string "before.\p"
	.string "You're under arrest. Mind the step.$"

TiksiTemple_Hall_EventScript_Arrest_Text_2:
# 300 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Take me, then. It's still down\n"
	.string "there, asleep. Somebody else will come\l"
	.string "looking for it, one day.\p"
	.string "And ask who paid for the boats. They\n"
	.string "were never mine.$"

TiksiTemple_Hall_EventScript_Arrest_Text_3:
# 304 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Shelly.$"

TiksiTemple_Hall_EventScript_Arrest_Text_4:
# 305 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Shelly: Don't. You don't get to say my\n"
	.string "name like that any more.$"

TiksiTemple_Hall_EventScript_Shelly_Text_0:
# 322 "data/maps/TiksiTemple_Hall/scripts.pory"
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
# 323 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Shelly: Oh, and the officers found\n"
	.string "these on the two at the foot of the\l"
	.string "stair. My Pokémon. All of them.\p"
	.string "You'd have brought them down for me. I\n"
	.string "know you would. Don't tell anyone I said\l"
	.string "thank you, {PLAYER}.$"

TiksiTemple_Hall_EventScript_Haru2_Text_0:
# 333 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: The whole mountain was shaking,\n"
	.string "all the way up. Then it just stopped,\l"
	.string "and the sea came back in. Was that you?\p"
	.string "The king of the giants. Imagine meeting\n"
	.string "it. I'd have wanted to catch it, once.\l"
	.string "Now I'd like it to sleep.$"

TiksiTemple_Hall_EventScript_Haru2_Text_1:
# 334 "data/maps/TiksiTemple_Hall/scripts.pory"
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
# 335 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: You needn't rush home, though.\n"
	.string "Stern's keeping the ship at Furong\l"
	.string "Village, and it can sail in daylight now.\l"
	.string "There must be plenty of Tiksi you\l"
	.string "haven't seen.\p"
	.string "I'm going back down to the boat. Do you\n"
	.string "want to walk with me?$"

TiksiTemple_Hall_EventScript_Haru2_Text_3:
# 337 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: Race you to the clouds!$"

TiksiTemple_Hall_EventScript_Haru2_Text_4:
# 345 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Haru: Then I'll see you at the Battle\n"
	.string "Park, {PLAYER}. Bring your best!$"

TiksiTemple_Hall_Text_MattDefeat::
# 140 "data/maps/TiksiTemple_Hall/scripts.pory"
	.string "Matt: Tosa. It's always somebody from\n"
	.string "Tosa.$"
