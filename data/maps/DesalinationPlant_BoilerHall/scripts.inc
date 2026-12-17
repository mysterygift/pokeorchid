DesalinationPlant_BoilerHall_MapScripts::
# 3 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, DesalinationPlant_BoilerHall_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 11 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, DesalinationPlant_BoilerHall_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

DesalinationPlant_BoilerHall_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setvar VAR_0x8004, BOILER_HALL_LOW
# 5 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	callnative BoilerHall_SetLight
# 6 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_CROWD
# 7 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	compare VAR_DESALINATION_STORY, DESALINATION_IN_HALL
	goto_if_lt DesalinationPlant_BoilerHall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

DesalinationPlant_BoilerHall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 8 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_HARU
	return

DesalinationPlant_BoilerHall_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 12 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	map_script_2 VAR_DESALINATION_STORY, DESALINATION_AT_GATE, DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp
	.2byte 0


DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp::
# 17 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	lockall
# 18 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 19 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	compare VAR_0x8004, 11
	goto_if_eq DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_2
# 22 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_1
DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_1:
# 24 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 25 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	delay 20
# 26 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setobjectxyperm LOCALID_BOILER_HALL_HARU, 11, 24
# 27 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	clearflag FLAG_TEMP_DESALINATION_HIDE_HARU
# 28 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playse SE_EXIT
# 29 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	addobject LOCALID_BOILER_HALL_HARU
# 30 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_HARU, DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_2
# 31 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 32 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_3
# 33 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 34 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Text_0
# 35 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	closemessage
# 36 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 37 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	special HealPlayerParty
# 38 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playfanfare MUS_HEAL
# 39 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitfanfare
# 40 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 41 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_HARU, DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_4
# 42 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 43 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Text_1
# 44 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	closemessage
# 45 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_HARU, DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_5
# 46 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 47 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Text_2
# 48 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setobjectxyperm LOCALID_BOILER_HALL_HARU, 11, 22
# 49 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setvar VAR_DESALINATION_STORY, DESALINATION_IN_HALL
# 50 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	releaseall
	return

DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_2:
# 20 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_0
	goto DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_1


DesalinationPlant_BoilerHall_EventScript_Haru::
# 54 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_Haru_Text_0, MSGBOX_NPC
	return


DesalinationPlant_BoilerHall_EventScript_UpTheSteps9::
# 59 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	lockall
# 60 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_BoilerHall_EventScript_UpTheSteps9_Movement_0
# 61 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 62 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	goto DesalinationPlant_BoilerHall_EventScript_Confrontation
	return


DesalinationPlant_BoilerHall_EventScript_UpTheSteps10::
# 66 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	lockall
# 67 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	goto DesalinationPlant_BoilerHall_EventScript_Confrontation
	return


DesalinationPlant_BoilerHall_EventScript_UpTheSteps11::
# 71 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	lockall
# 72 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_BoilerHall_EventScript_UpTheSteps11_Movement_0
# 73 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 74 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	goto DesalinationPlant_BoilerHall_EventScript_Confrontation
	return


DesalinationPlant_BoilerHall_EventScript_UpTheSteps12::
# 78 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	lockall
# 79 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_BoilerHall_EventScript_UpTheSteps12_Movement_0
# 80 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 81 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	goto DesalinationPlant_BoilerHall_EventScript_Confrontation
	return


DesalinationPlant_BoilerHall_EventScript_Confrontation::
# 85 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_HARU, DesalinationPlant_BoilerHall_EventScript_Confrontation_Movement_0
# 86 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 87 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_HARU, DesalinationPlant_BoilerHall_EventScript_Confrontation_Movement_1
# 88 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_BoilerHall_EventScript_Confrontation_Movement_1
# 89 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 90 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	delay 20
# 91 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playbgm MUS_ENCOUNTER_AQUA, FALSE
# 92 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_MATT, DesalinationPlant_BoilerHall_EventScript_Confrontation_Movement_2
# 93 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 94 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_Confrontation_Text_0
# 95 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	closemessage
# 96 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_COURTNEY, DesalinationPlant_BoilerHall_EventScript_Confrontation_Movement_2
# 97 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 98 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_Confrontation_Text_1
# 99 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	closemessage
# 100 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_HARU, DesalinationPlant_BoilerHall_EventScript_Confrontation_Movement_3
# 101 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 102 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_Confrontation_Text_2
# 103 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	goto DesalinationPlant_BoilerHall_EventScript_ChooseThree
	return


# 106 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"

# 107 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_ChooseThree::
# 108 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	closemessage
# 109 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	special SavePlayerParty
# 110 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 111 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	special ChooseHalfPartyForBattle
# 112 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	goto_if_ne VAR_RESULT, 0, DesalinationPlant_BoilerHall_EventScript_Battle
# 113 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	special LoadPlayerParty
# 114 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_Text_NoGoingBack, MSGBOX_DEFAULT
# 115 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	goto DesalinationPlant_BoilerHall_EventScript_ChooseThree
# 116 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"

# 117 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_Battle::
# 118 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	multi_2_vs_2 TRAINER_MATT_DESALINATION, DesalinationPlant_BoilerHall_Text_MattDefeat, TRAINER_COURTNEY_DESALINATION, DesalinationPlant_BoilerHall_Text_CourtneyDefeat, PARTNER_HARU_DESALINATION
# 119 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	goto_if_eq VAR_RESULT, 1, DesalinationPlant_BoilerHall_EventScript_Won
# 120 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 121 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	special SetCB2WhiteOut
# 122 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitstate
# 123 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	end

DesalinationPlant_BoilerHall_EventScript_Won::
# 139 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_Won_Text_0
# 140 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	closemessage
# 141 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_MATT, DesalinationPlant_BoilerHall_EventScript_Won_Movement_0
# 142 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 143 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playse SE_EXIT
# 144 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	removeobject LOCALID_BOILER_HALL_MATT
# 145 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	delay 30
# 146 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_Won_Text_1
# 147 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	closemessage
# 148 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_COURTNEY, DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_3
# 149 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	special SpawnCameraObject
# 150 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_BoilerHall_EventScript_Won_Movement_1
# 151 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 152 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_Won_Text_2
# 153 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	closemessage
# 154 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	delay 20
# 155 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_BoilerHall_EventScript_Won_Movement_2
# 156 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 157 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	fadeoutbgm 1
# 158 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	delay 70
# 160 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playse SE_M_FLAME_WHEEL2
# 161 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setvar VAR_0x8004, BOILER_HALL_RED
# 162 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	callnative BoilerHall_SetLight
# 163 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playbgm MUS_WEATHER_GROUDON, FALSE
# 164 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	delay 70
# 165 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	call DesalinationPlant_BoilerHall_EventScript_Shake
# 166 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_BoilerHall_EventScript_Won_Movement_3
# 167 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 168 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	special RemoveCameraObject
# 169 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_COURTNEY, DesalinationPlant_BoilerHall_EventScript_Confrontation_Movement_2
# 170 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 171 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_Won_Text_3
# 172 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	closemessage
# 173 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_COURTNEY, DesalinationPlant_BoilerHall_EventScript_Won_Movement_0
# 174 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 175 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playse SE_EXIT
# 176 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	removeobject LOCALID_BOILER_HALL_COURTNEY
# 177 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	callnative BoilerHall_StartSteam
# 178 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	call DesalinationPlant_BoilerHall_EventScript_Shake
# 179 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_HARU, DesalinationPlant_BoilerHall_EventScript_Won_Movement_4
# 180 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 181 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playse SE_M_ROCK_THROW
# 182 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	callnative BoilerHall_DropRubble
# 183 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	call DesalinationPlant_BoilerHall_EventScript_Shake
# 184 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	call DesalinationPlant_BoilerHall_EventScript_Shake
# 185 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement LOCALID_BOILER_HALL_HARU, DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_5
# 186 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_3
# 187 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitmovement 0
# 188 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_Won_Text_4
# 189 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	closemessage
# 190 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playse SE_BALL_OPEN
# 191 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	addobject LOCALID_BOILER_HALL_XATU
# 192 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playmoncry SPECIES_XATU, CRY_MODE_NORMAL
# 193 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	delay 40
# 194 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	msgbox DesalinationPlant_BoilerHall_EventScript_Won_Text_5
# 195 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	closemessage
# 196 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	fadeoutbgm 0
# 197 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playse SE_M_TELEPORT
# 198 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setvar VAR_0x8004, 1
# 199 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setvar VAR_0x8005, 2
# 200 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setvar VAR_0x8006, 60
# 201 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setvar VAR_0x8007, 3
# 202 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	special ShakeCamera
# 203 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	fadescreenspeed FADE_TO_WHITE, 4
# 204 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitstate
# 205 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playse SE_M_EXPLOSION
# 206 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	delay 40
# 207 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playse SE_M_SELF_DESTRUCT
# 208 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	delay 60
# 209 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	playse SE_M_EXPLOSION
# 210 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	delay 120
# 211 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setflag FLAG_DESALINATION_PLANT_DESTROYED
# 212 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setvar VAR_DESALINATION_STORY, DESALINATION_GONE
# 213 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	callnative BoilerHall_LeaveInWhite
# 214 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitstate
	end


DesalinationPlant_BoilerHall_EventScript_Shake:
# 219 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setvar VAR_0x8004, 1
# 220 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setvar VAR_0x8005, 2
# 221 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setvar VAR_0x8006, 14
# 222 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	setvar VAR_0x8007, 4
# 223 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	special ShakeCamera
# 224 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	waitstate
	return


# 20 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_0:
# 20 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 20 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_left
# 20 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
	step_end

# 22 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_1:
# 22 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 22 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
	step_end

# 30 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_2:
# 30 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_up
# 30 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_up
# 30 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	face_left
	step_end

# 32 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_3:
# 32 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	face_right
	step_end

# 41 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_4:
# 41 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	face_up
# 41 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	delay_16
# 41 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	delay_16
	step_end

# 45 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Movement_5:
# 45 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	face_left
	step_end

# 60 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_UpTheSteps9_Movement_0:
# 60 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_right
# 60 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	face_up
	step_end

# 72 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_UpTheSteps11_Movement_0:
# 72 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_left
# 72 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	face_up
	step_end

# 79 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_UpTheSteps12_Movement_0:
# 79 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_left
# 79 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_left
# 79 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	face_up
	step_end

# 85 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_Confrontation_Movement_0:
# 85 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_up
# 85 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_up
# 85 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_up
# 85 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_up
# 85 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_up
# 85 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_up
# 85 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_up
# 85 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_up
	step_end

# 87 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_Confrontation_Movement_1:
# 87 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 87 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 87 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 87 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 87 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 87 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
	step_end

# 92 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_Confrontation_Movement_2:
# 92 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	face_down
	step_end

# 100 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_Confrontation_Movement_3:
# 100 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_in_place_faster_up
	step_end

# 141 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_Won_Movement_0:
# 141 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 141 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 141 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 141 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
	step_end

# 150 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_Won_Movement_1:
# 150 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 150 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 150 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 150 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_up
# 150 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_right
# 150 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_right
# 150 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_right
	step_end

# 155 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_Won_Movement_2:
# 155 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_right
# 155 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_right
# 155 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_right
# 155 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_down
# 155 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_down
	step_end

# 166 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_Won_Movement_3:
# 166 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_left
# 166 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_left
# 166 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_left
# 166 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_left
# 166 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_left
# 166 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_left
# 166 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_down
# 166 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_fast_down
	step_end

# 179 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
DesalinationPlant_BoilerHall_EventScript_Won_Movement_4:
# 179 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_in_place_faster_right
# 179 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_in_place_faster_left
# 179 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	walk_in_place_faster_up
	step_end

DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Text_0:
# 34 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Haru: {PLAYER}! Everybody's out. I\n"
	.string "counted.\p"
	.string "Hold still a moment. Your Pokémon look\n"
	.string "worn out.$"

DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Text_1:
# 43 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Haru: You've done it. There's water in\n"
	.string "Number 1. It's stone cold.\p"
	.string "So why are Inka's lights still off?$"

DesalinationPlant_BoilerHall_EventScript_HaruCatchesUp_Text_2:
# 47 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Haru: There's somebody up there. Let's\n"
	.string "go and ask.$"

DesalinationPlant_BoilerHall_EventScript_Haru_Text_0:
# 54 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Haru: Up the steps. I'm right behind\n"
	.string "you.$"

DesalinationPlant_BoilerHall_EventScript_Confrontation_Text_0:
# 94 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Matt: So you're the one Shelly lost to.\p"
	.string "Thank you for draining the outfall. I\n"
	.string "was wondering how we'd get out dry.$"

DesalinationPlant_BoilerHall_EventScript_Confrontation_Text_1:
# 98 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Courtney: They have done everything we\n"
	.string "needed. How thorough.$"

DesalinationPlant_BoilerHall_EventScript_Confrontation_Text_2:
# 102 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Haru: Two of them, two of us. Ready,\n"
	.string "{PLAYER}?$"

DesalinationPlant_BoilerHall_EventScript_Won_Text_0:
# 139 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Matt: Archie will want to hear about\n"
	.string "you. I'll tell him some of it.$"

DesalinationPlant_BoilerHall_EventScript_Won_Text_1:
# 146 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Courtney: You cooled Number 1. Very\n"
	.string "good.\p"
	.string "Did nobody read you the board?$"

DesalinationPlant_BoilerHall_EventScript_Won_Text_2:
# 152 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "BOILER 1: FULL.\n"
	.string "BOILER 2: OUT OF SERVICE.$"

DesalinationPlant_BoilerHall_EventScript_Won_Text_3:
# 171 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Courtney: Number 2 has been lit since\n"
	.string "noon. The valve is welded. The gauge is\l"
	.string "in my pocket.\p"
	.string "We're too late. All of us.$"

DesalinationPlant_BoilerHall_EventScript_Won_Text_4:
# 188 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Haru: {PLAYER}, hold on to me!$"

DesalinationPlant_BoilerHall_EventScript_Won_Text_5:
# 194 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Haru: Xatu, Teleport!$"

DesalinationPlant_BoilerHall_Text_NoGoingBack::
# 126 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Haru: We can't turn round now! Pick\n"
	.string "three, quick!$"

DesalinationPlant_BoilerHall_Text_MattDefeat::
# 130 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Hm. Good.$"

DesalinationPlant_BoilerHall_Text_CourtneyDefeat::
# 134 "data/maps/DesalinationPlant_BoilerHall/scripts.pory"
	.string "Yes. That will do.$"
