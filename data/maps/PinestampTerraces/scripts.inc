PinestampTerraces_MapScripts::
# 7 "data/maps/PinestampTerraces/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampTerraces_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 11 "data/maps/PinestampTerraces/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampTerraces_MapScripts_MAP_SCRIPT_ON_LOAD
# 14 "data/maps/PinestampTerraces/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, PinestampTerraces_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

PinestampTerraces_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 8 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_PlaceTerraceObjects
# 9 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_PlaceOnTerraces
	return

PinestampTerraces_MapScripts_MAP_SCRIPT_ON_LOAD:
# 12 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_DrawTerraces
	return

PinestampTerraces_MapScripts_MAP_SCRIPT_ON_RESUME:
# 15 "data/maps/PinestampTerraces/scripts.pory"
	goto_if_set FLAG_SYS_CTRL_OBJ_DELETE, PinestampTerraces_MapScripts_MAP_SCRIPT_ON_RESUME_1
	return

PinestampTerraces_MapScripts_MAP_SCRIPT_ON_RESUME_1:
# 16 "data/maps/PinestampTerraces/scripts.pory"
	removeobject LOCALID_TERRACES_PECHARUNT
# 17 "data/maps/PinestampTerraces/scripts.pory"
	removeobject LOCALID_TERRACES_OKIDOGI
# 18 "data/maps/PinestampTerraces/scripts.pory"
	removeobject LOCALID_TERRACES_MUNKIDORI
# 19 "data/maps/PinestampTerraces/scripts.pory"
	removeobject LOCALID_TERRACES_FEZANDIPITI
	return


PinestampTerraces_EventScript_Seng::
# 27 "data/maps/PinestampTerraces/scripts.pory"
	lock
# 28 "data/maps/PinestampTerraces/scripts.pory"
	faceplayer
# 29 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_GetTerraces
# 30 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TERRACE_COUNT
	goto_if_eq PinestampTerraces_EventScript_Seng_2
# 35 "data/maps/PinestampTerraces/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 36 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampTerraces_EventScript_Seng_5
# 40 "data/maps/PinestampTerraces/scripts.pory"
	showmoneybox 17, 0
# 41 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 1
	goto_if_eq PinestampTerraces_EventScript_Seng_11
# 43 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 2
	goto_if_eq PinestampTerraces_EventScript_Seng_12
# 46 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_5, MSGBOX_NO_FIRST
PinestampTerraces_EventScript_Seng_4:
# 49 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTerraces_EventScript_Seng_9
# 57 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_BuyTerrace
# 58 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_BUY_NO_MONEY
	goto_if_eq PinestampTerraces_EventScript_Seng_17
# 64 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_ne PinestampTerraces_EventScript_Seng_23
PinestampTerraces_EventScript_Seng_22:
# 68 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_8
# 69 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 70 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_ne PinestampTerraces_EventScript_Seng_26
PinestampTerraces_EventScript_Seng_25:
# 73 "data/maps/PinestampTerraces/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 74 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_M_VITAL_THROW2
# 75 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_RedrawFarm
# 76 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampTerraces_EventScript_Seng_29
PinestampTerraces_EventScript_Seng_28:
# 81 "data/maps/PinestampTerraces/scripts.pory"
	delay 40
# 82 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_M_WATERFALL
# 83 "data/maps/PinestampTerraces/scripts.pory"
	delay 40
# 84 "data/maps/PinestampTerraces/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 85 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_GetTerraces
# 86 "data/maps/PinestampTerraces/scripts.pory"
	switch VAR_RESULT
# 87 "data/maps/PinestampTerraces/scripts.pory"
	case 1, PinestampTerraces_EventScript_Seng_33
# 90 "data/maps/PinestampTerraces/scripts.pory"
	case 2, PinestampTerraces_EventScript_Seng_34
# 92 "data/maps/PinestampTerraces/scripts.pory"
	case 3, PinestampTerraces_EventScript_Seng_35
# 95 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_12
# 96 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_13
PinestampTerraces_EventScript_Seng_31:
# 98 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Seng_2:
# 31 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_0
# 32 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Seng_5:
# 37 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_1
# 38 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_2, MSGBOX_YESNO
	goto PinestampTerraces_EventScript_Seng_4

PinestampTerraces_EventScript_Seng_9:
# 50 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_ne PinestampTerraces_EventScript_Seng_20
PinestampTerraces_EventScript_Seng_19:
# 53 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_6
# 54 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Seng_11:
# 42 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_3, MSGBOX_NO_FIRST
	goto PinestampTerraces_EventScript_Seng_4

PinestampTerraces_EventScript_Seng_12:
# 44 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_4, MSGBOX_NO_FIRST
	goto PinestampTerraces_EventScript_Seng_4

PinestampTerraces_EventScript_Seng_17:
# 59 "data/maps/PinestampTerraces/scripts.pory"
	hidemoneybox
# 60 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_7
# 61 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Seng_20:
# 51 "data/maps/PinestampTerraces/scripts.pory"
	hidemoneybox
	goto PinestampTerraces_EventScript_Seng_19

PinestampTerraces_EventScript_Seng_23:
# 65 "data/maps/PinestampTerraces/scripts.pory"
	updatemoneybox
# 66 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_SHOP
	goto PinestampTerraces_EventScript_Seng_22

PinestampTerraces_EventScript_Seng_26:
# 71 "data/maps/PinestampTerraces/scripts.pory"
	hidemoneybox
	goto PinestampTerraces_EventScript_Seng_25

PinestampTerraces_EventScript_Seng_29:
# 77 "data/maps/PinestampTerraces/scripts.pory"
	clearflag FLAG_TEMP_12
# 78 "data/maps/PinestampTerraces/scripts.pory"
	addobject LOCALID_PINESTAMP_FARMER_M
# 79 "data/maps/PinestampTerraces/scripts.pory"
	addobject LOCALID_PINESTAMP_FARMER_F
	goto PinestampTerraces_EventScript_Seng_28

PinestampTerraces_EventScript_Seng_33:
# 88 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_9
# 89 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_HowRiceWorks
	goto PinestampTerraces_EventScript_Seng_31

PinestampTerraces_EventScript_Seng_34:
# 91 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_10
	goto PinestampTerraces_EventScript_Seng_31

PinestampTerraces_EventScript_Seng_35:
# 93 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_11
	goto PinestampTerraces_EventScript_Seng_31


PinestampTerraces_EventScript_HowRiceWorks::
# 103 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_HowRiceWorks_Text_0
# 104 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_HowRiceWorks_Text_1
# 105 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_HowRiceWorks_Text_2
	return


PinestampTerraces_EventScript_CarmineLooksUp::
# 113 "data/maps/PinestampTerraces/scripts.pory"
	lockall
# 114 "data/maps/PinestampTerraces/scripts.pory"
	setvar VAR_TEMP_1, 0
# 115 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_CarmineLooksUp_Text_0
# 116 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 117 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
# 118 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_PIN
# 119 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement 0
# 120 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_CARMINE, PinestampTerraces_Movement_CarmineComesDown
# 121 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement 0
# 122 "data/maps/PinestampTerraces/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 123 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8004, 24
	goto_if_eq PinestampTerraces_EventScript_CarmineLooksUp_2
PinestampTerraces_EventScript_CarmineLooksUp_1:
# 127 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_CARMINE, Common_Movement_WalkInPlaceFasterLeft
# 128 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
# 129 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement 0
# 130 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_MeetCarmine
# 131 "data/maps/PinestampTerraces/scripts.pory"
	releaseall
	end

PinestampTerraces_EventScript_CarmineLooksUp_2:
# 124 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_CARMINE, PinestampTerraces_Movement_CarmineStepsLeft
# 125 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement 0
	goto PinestampTerraces_EventScript_CarmineLooksUp_1


# 135 "data/maps/PinestampTerraces/scripts.pory"
PinestampTerraces_Movement_CarmineComesDown:
# 136 "data/maps/PinestampTerraces/scripts.pory"
	delay_16
# 137 "data/maps/PinestampTerraces/scripts.pory"
	walk_down
# 137 "data/maps/PinestampTerraces/scripts.pory"
	walk_down
# 137 "data/maps/PinestampTerraces/scripts.pory"
	walk_down
	step_end

# 140 "data/maps/PinestampTerraces/scripts.pory"
PinestampTerraces_Movement_CarmineStepsLeft:
# 141 "data/maps/PinestampTerraces/scripts.pory"
	walk_left
	step_end

PinestampTerraces_EventScript_MeetCarmine:
# 145 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_MeetCarmine_Text_0
# 146 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_MeetCarmine_Text_1
# 147 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_MeetCarmine_Text_2
# 148 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_MeetCarmine_Text_3
# 149 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_MeetCarmine_Text_4
# 150 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_MeetCarmine_Text_5
# 151 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 152 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_Meet
	return


PinestampTerraces_EventScript_Carmine::
# 158 "data/maps/PinestampTerraces/scripts.pory"
	lock
# 159 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_GetStory
# 160 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, KITAKAMI_STORY_RICE_CUT
	goto_if_eq PinestampTerraces_EventScript_Carmine_2
# 168 "data/maps/PinestampTerraces/scripts.pory"
	faceplayer
# 169 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_CheckFreeMochi
# 170 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTerraces_EventScript_Carmine_5
PinestampTerraces_EventScript_Carmine_4:
# 178 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_CheckMetToday
# 179 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTerraces_EventScript_Carmine_8
# 184 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_CheckFreeMochi
# 185 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTerraces_EventScript_Carmine_13
# 190 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_GetStory
# 191 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, KITAKAMI_STORY_CAUGHT
	goto_if_eq PinestampTerraces_EventScript_Carmine_16
PinestampTerraces_EventScript_Carmine_15:
# 199 "data/maps/PinestampTerraces/scripts.pory"
	random 4
# 200 "data/maps/PinestampTerraces/scripts.pory"
	switch VAR_RESULT
# 201 "data/maps/PinestampTerraces/scripts.pory"
	case 0, PinestampTerraces_EventScript_Carmine_20
# 202 "data/maps/PinestampTerraces/scripts.pory"
	case 1, PinestampTerraces_EventScript_Carmine_21
# 203 "data/maps/PinestampTerraces/scripts.pory"
	case 2, PinestampTerraces_EventScript_Carmine_22
# 205 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_GetTerraces
# 206 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TERRACE_COUNT
	goto_if_eq PinestampTerraces_EventScript_Carmine_26
# 209 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_7
PinestampTerraces_EventScript_Carmine_18:
# 212 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Carmine_2:
# 161 "data/maps/PinestampTerraces/scripts.pory"
	setvar VAR_TEMP_1, 0
# 162 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_CarmineLooksUp_Text_0
# 163 "data/maps/PinestampTerraces/scripts.pory"
	faceplayer
# 164 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_MeetCarmine
# 165 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Carmine_5:
# 171 "data/maps/PinestampTerraces/scripts.pory"
	setvar VAR_0x8007, LOCALID_TERRACES_PURPLE_MOCHI
# 172 "data/maps/PinestampTerraces/scripts.pory"
	call Kitakami_EventScript_Talk
# 173 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTerraces_EventScript_Carmine_10
	goto PinestampTerraces_EventScript_Carmine_4

PinestampTerraces_EventScript_Carmine_8:
# 180 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_0
# 181 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Carmine_10:
# 174 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Carmine_13:
# 186 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_1
# 187 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Carmine_16:
# 192 "data/maps/PinestampTerraces/scripts.pory"
	random 2
# 193 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTerraces_EventScript_Carmine_24
	goto PinestampTerraces_EventScript_Carmine_15

PinestampTerraces_EventScript_Carmine_20:
# 201 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_3
	goto PinestampTerraces_EventScript_Carmine_18

PinestampTerraces_EventScript_Carmine_21:
# 202 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_4
	goto PinestampTerraces_EventScript_Carmine_18

PinestampTerraces_EventScript_Carmine_22:
# 203 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_5
	goto PinestampTerraces_EventScript_Carmine_18

PinestampTerraces_EventScript_Carmine_24:
# 194 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_2
# 195 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Carmine_26:
# 207 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_6
	goto PinestampTerraces_EventScript_Carmine_18


PinestampTerraces_EventScript_Samad::
# 219 "data/maps/PinestampTerraces/scripts.pory"
	trainerbattle_single TRAINER_SAMAD, PinestampTerraces_Text_SamadIntro, PinestampTerraces_Text_SamadDefeat
# 220 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Samad_Text_0, MSGBOX_AUTOCLOSE
	end


PinestampTerraces_EventScript_BeeLian::
# 233 "data/maps/PinestampTerraces/scripts.pory"
	trainerbattle_single TRAINER_BEE_LIAN, PinestampTerraces_Text_BeeLianIntro, PinestampTerraces_Text_BeeLianDefeat
# 234 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_BeeLian_Text_0, MSGBOX_AUTOCLOSE
	end


PinestampTerraces_EventScript_Paddy::
# 249 "data/maps/PinestampTerraces/scripts.pory"
	lockall
# 250 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_CheckPaddy
# 251 "data/maps/PinestampTerraces/scripts.pory"
	switch VAR_RESULT
# 252 "data/maps/PinestampTerraces/scripts.pory"
	case ALLOTMENT_PADDY_BARE, PinestampTerraces_EventScript_Paddy_3
# 255 "data/maps/PinestampTerraces/scripts.pory"
	case ALLOTMENT_PADDY_SEEDLINGS, PinestampTerraces_EventScript_Paddy_4
# 257 "data/maps/PinestampTerraces/scripts.pory"
	case ALLOTMENT_PADDY_YOUNG, PinestampTerraces_EventScript_Paddy_5
# 263 "data/maps/PinestampTerraces/scripts.pory"
	case ALLOTMENT_PADDY_RIPE, PinestampTerraces_EventScript_Paddy_6
# 270 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_6
PinestampTerraces_EventScript_Paddy_1:
# 272 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 273 "data/maps/PinestampTerraces/scripts.pory"
	releaseall
	end

PinestampTerraces_EventScript_Paddy_3:
# 253 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_0, MSGBOX_YESNO
# 254 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_Plant
	goto PinestampTerraces_EventScript_Paddy_1

PinestampTerraces_EventScript_Paddy_4:
# 256 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_1
	goto PinestampTerraces_EventScript_Paddy_1

PinestampTerraces_EventScript_Paddy_5:
# 258 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8005, 1
	goto_if_le PinestampTerraces_EventScript_Paddy_8
# 261 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_3
	goto PinestampTerraces_EventScript_Paddy_1

PinestampTerraces_EventScript_Paddy_6:
# 264 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_CutPaddyHere
# 265 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_SUCCESS
# 266 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_4
# 267 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_5, MSGBOX_YESNO
# 268 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_Plant
	goto PinestampTerraces_EventScript_Paddy_1

PinestampTerraces_EventScript_Paddy_8:
# 259 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_2
	goto PinestampTerraces_EventScript_Paddy_1


PinestampTerraces_EventScript_Plant:
# 279 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTerraces_EventScript_Plant_2
# 282 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_PlantPaddyHere
# 283 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_M_WATERFALL
# 284 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Plant_Text_0
	return

PinestampTerraces_EventScript_Plant_2:
	return


PinestampTerraces_EventScript_Ruins::
# 291 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Ruins_Text_0, MSGBOX_SIGN
	return


PinestampTerraces_EventScript_PurpleMochi::
# 295 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_PurpleMochi_Text_0, MSGBOX_SIGN
	return


PinestampTerraces_EventScript_AtTheAquifer::
# 302 "data/maps/PinestampTerraces/scripts.pory"
	lockall
# 303 "data/maps/PinestampTerraces/scripts.pory"
	setvar VAR_TEMP_4, 0
# 304 "data/maps/PinestampTerraces/scripts.pory"
	hidefollower
# 305 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_AtTheAquifer_Text_0
# 306 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 307 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_PIN
# 308 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_OKIDOGI, PinestampTerraces_Movement_LookDown
# 309 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_MUNKIDORI, PinestampTerraces_Movement_LookDown
# 310 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_FEZANDIPITI, PinestampTerraces_Movement_LookDown
# 311 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_PECHARUNT, PinestampTerraces_Movement_LookDown
# 312 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement 0
# 313 "data/maps/PinestampTerraces/scripts.pory"
	playmoncry SPECIES_PECHARUNT, CRY_MODE_ENCOUNTER
# 314 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_AtTheAquifer_Text_1
# 315 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 316 "data/maps/PinestampTerraces/scripts.pory"
	waitmoncry
# 317 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_FLEE
# 318 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_OKIDOGI, PinestampTerraces_Movement_OkidogiGoes
# 319 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_MUNKIDORI, PinestampTerraces_Movement_MunkidoriGoes
# 320 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_FEZANDIPITI, PinestampTerraces_Movement_FezandipitiGoes
# 321 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement LOCALID_TERRACES_OKIDOGI
# 322 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement LOCALID_TERRACES_MUNKIDORI
# 323 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement LOCALID_TERRACES_FEZANDIPITI
# 324 "data/maps/PinestampTerraces/scripts.pory"
	removeobject LOCALID_TERRACES_OKIDOGI
# 325 "data/maps/PinestampTerraces/scripts.pory"
	removeobject LOCALID_TERRACES_MUNKIDORI
# 326 "data/maps/PinestampTerraces/scripts.pory"
	removeobject LOCALID_TERRACES_FEZANDIPITI
# 327 "data/maps/PinestampTerraces/scripts.pory"
	delay 30
# 328 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_M_WATERFALL
# 329 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_PECHARUNT, PinestampTerraces_Movement_PecharuntGoes
# 330 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement 0
# 331 "data/maps/PinestampTerraces/scripts.pory"
	removeobject LOCALID_TERRACES_PECHARUNT
# 332 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_StartHunt
# 333 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_AtTheAquifer_Text_2
# 334 "data/maps/PinestampTerraces/scripts.pory"
	releaseall
	end


# 338 "data/maps/PinestampTerraces/scripts.pory"
PinestampTerraces_Movement_LookDown:
# 339 "data/maps/PinestampTerraces/scripts.pory"
	face_down
# 340 "data/maps/PinestampTerraces/scripts.pory"
	emote_exclamation_mark
# 341 "data/maps/PinestampTerraces/scripts.pory"
	delay_16
# 341 "data/maps/PinestampTerraces/scripts.pory"
	delay_16
	step_end

# 344 "data/maps/PinestampTerraces/scripts.pory"
PinestampTerraces_Movement_OkidogiGoes:
# 345 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_left
# 345 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_left
# 345 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_left
# 345 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_left
# 345 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_left
# 345 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_left
# 345 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_left
# 345 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_left
# 345 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_left
# 346 "data/maps/PinestampTerraces/scripts.pory"
	set_invisible
	step_end

# 349 "data/maps/PinestampTerraces/scripts.pory"
PinestampTerraces_Movement_MunkidoriGoes:
# 350 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_right
# 350 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_right
# 350 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_right
# 350 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_right
# 350 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_right
# 350 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_right
# 350 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_right
# 350 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_right
# 351 "data/maps/PinestampTerraces/scripts.pory"
	set_invisible
	step_end

# 354 "data/maps/PinestampTerraces/scripts.pory"
PinestampTerraces_Movement_FezandipitiGoes:
# 355 "data/maps/PinestampTerraces/scripts.pory"
	jump_in_place_up
# 356 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_up
# 356 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_up
# 356 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_up
# 356 "data/maps/PinestampTerraces/scripts.pory"
	walk_fast_up
# 357 "data/maps/PinestampTerraces/scripts.pory"
	set_invisible
	step_end

# 360 "data/maps/PinestampTerraces/scripts.pory"
PinestampTerraces_Movement_PecharuntGoes:
# 361 "data/maps/PinestampTerraces/scripts.pory"
	lock_facing_direction
# 362 "data/maps/PinestampTerraces/scripts.pory"
	walk_slow_up
# 363 "data/maps/PinestampTerraces/scripts.pory"
	set_invisible
# 364 "data/maps/PinestampTerraces/scripts.pory"
	unlock_facing_direction
	step_end

PinestampTerraces_EventScript_Aquifer::
# 369 "data/maps/PinestampTerraces/scripts.pory"
	lockall
# 370 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_CheckAquifer
# 371 "data/maps/PinestampTerraces/scripts.pory"
	switch VAR_RESULT
# 372 "data/maps/PinestampTerraces/scripts.pory"
	case KITAKAMI_AQUIFER_READY, PinestampTerraces_EventScript_Aquifer_3
# 374 "data/maps/PinestampTerraces/scripts.pory"
	case KITAKAMI_AQUIFER_MISSING, PinestampTerraces_EventScript_Aquifer_4
# 377 "data/maps/PinestampTerraces/scripts.pory"
	case KITAKAMI_AQUIFER_TOMORROW, PinestampTerraces_EventScript_Aquifer_5
# 380 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Aquifer_Text_2
PinestampTerraces_EventScript_Aquifer_1:
# 382 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 383 "data/maps/PinestampTerraces/scripts.pory"
	releaseall
	end

PinestampTerraces_EventScript_Aquifer_3:
# 373 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_Pecharunt
	goto PinestampTerraces_EventScript_Aquifer_1

PinestampTerraces_EventScript_Aquifer_4:
# 375 "data/maps/PinestampTerraces/scripts.pory"
	playmoncry SPECIES_PECHARUNT, CRY_MODE_WEAK
# 376 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Aquifer_Text_0
	goto PinestampTerraces_EventScript_Aquifer_1

PinestampTerraces_EventScript_Aquifer_5:
# 378 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Aquifer_Text_1
	goto PinestampTerraces_EventScript_Aquifer_1


PinestampTerraces_EventScript_Pecharunt:
# 388 "data/maps/PinestampTerraces/scripts.pory"
	hidefollower
# 389 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Pecharunt_Text_0
# 390 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 391 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_BALL_OPEN
# 392 "data/maps/PinestampTerraces/scripts.pory"
	addobject LOCALID_TERRACES_OKIDOGI
# 393 "data/maps/PinestampTerraces/scripts.pory"
	addobject LOCALID_TERRACES_MUNKIDORI
# 394 "data/maps/PinestampTerraces/scripts.pory"
	addobject LOCALID_TERRACES_FEZANDIPITI
# 395 "data/maps/PinestampTerraces/scripts.pory"
	playmoncry SPECIES_OKIDOGI, CRY_MODE_NORMAL
# 396 "data/maps/PinestampTerraces/scripts.pory"
	waitmoncry
# 397 "data/maps/PinestampTerraces/scripts.pory"
	playmoncry SPECIES_MUNKIDORI, CRY_MODE_NORMAL
# 398 "data/maps/PinestampTerraces/scripts.pory"
	waitmoncry
# 399 "data/maps/PinestampTerraces/scripts.pory"
	playmoncry SPECIES_FEZANDIPITI, CRY_MODE_NORMAL
# 400 "data/maps/PinestampTerraces/scripts.pory"
	waitmoncry
# 401 "data/maps/PinestampTerraces/scripts.pory"
	delay 30
# 402 "data/maps/PinestampTerraces/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 404 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8004, 24
	goto_if_eq PinestampTerraces_EventScript_Pecharunt_2
# 407 "data/maps/PinestampTerraces/scripts.pory"
	setobjectxyperm LOCALID_TERRACES_PECHARUNT, 24, 5
PinestampTerraces_EventScript_Pecharunt_1:
# 409 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_M_WATERFALL
# 410 "data/maps/PinestampTerraces/scripts.pory"
	addobject LOCALID_TERRACES_PECHARUNT
# 411 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_PECHARUNT, PinestampTerraces_Movement_PecharuntComes
# 412 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement 0
# 413 "data/maps/PinestampTerraces/scripts.pory"
	playmoncry SPECIES_PECHARUNT, CRY_MODE_ENCOUNTER
# 414 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Pecharunt_Text_1
# 415 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 416 "data/maps/PinestampTerraces/scripts.pory"
	waitmoncry
# 417 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_StartPecharunt
# 418 "data/maps/PinestampTerraces/scripts.pory"
	setflag FLAG_SYS_CTRL_OBJ_DELETE
# 419 "data/maps/PinestampTerraces/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 420 "data/maps/PinestampTerraces/scripts.pory"
	waitstate
# 421 "data/maps/PinestampTerraces/scripts.pory"
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
# 422 "data/maps/PinestampTerraces/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 423 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq PinestampTerraces_EventScript_Pecharunt_6
# 428 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Pecharunt_Text_3
	return

PinestampTerraces_EventScript_Pecharunt_2:
# 405 "data/maps/PinestampTerraces/scripts.pory"
	setobjectxyperm LOCALID_TERRACES_PECHARUNT, 25, 5
	goto PinestampTerraces_EventScript_Pecharunt_1

PinestampTerraces_EventScript_Pecharunt_6:
# 424 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_CatchPecharunt
# 425 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Pecharunt_Text_2
	return


# 432 "data/maps/PinestampTerraces/scripts.pory"
PinestampTerraces_Movement_PecharuntComes:
# 433 "data/maps/PinestampTerraces/scripts.pory"
	face_down
# 434 "data/maps/PinestampTerraces/scripts.pory"
	jump_in_place_down
# 435 "data/maps/PinestampTerraces/scripts.pory"
	jump_in_place_down
	step_end

PinestampTerraces_EventScript_Marker::
# 439 "data/maps/PinestampTerraces/scripts.pory"
	lockall
# 440 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_GetTerraces
# 441 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTerraces_EventScript_Marker_2
# 444 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Marker_Text_1
PinestampTerraces_EventScript_Marker_1:
# 446 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 447 "data/maps/PinestampTerraces/scripts.pory"
	releaseall
	end

PinestampTerraces_EventScript_Marker_2:
# 442 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Marker_Text_0
	goto PinestampTerraces_EventScript_Marker_1


PinestampTerraces_EventScript_Scarecrow::
# 452 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Scarecrow_Text_0, MSGBOX_SIGN
	return


PinestampTerraces_EventScript_Seng_Text_0:
# 31 "data/maps/PinestampTerraces/scripts.pory"
	.string "Listen to that. Water, all the way down.\p"
	.string "I might sit here a while.$"

PinestampTerraces_EventScript_Seng_Text_1:
# 37 "data/maps/PinestampTerraces/scripts.pory"
	.string "Well. Here they are. It's worse than I\n"
	.string "thought, and better than I feared.\p"
	.string "The walls are down and the weeds are up.\n"
	.string "But the spring's still running, see?\l"
	.string "Right along under the cliff.$"

PinestampTerraces_EventScript_Seng_Text_2:
# 38 "data/maps/PinestampTerraces/scripts.pory"
	.string "We'd start at the bottom and work up,\n"
	.string "one terrace at a time.\p"
	.string "The first one's on me. My mother's was\n"
	.string "the bottom one. Shall we?$"

PinestampTerraces_EventScript_Seng_Text_3:
# 42 "data/maps/PinestampTerraces/scripts.pory"
	.string "One terrace up, three to go. Rebuild the\n"
	.string "next one for ¥{STR_VAR_3}?$"

PinestampTerraces_EventScript_Seng_Text_4:
# 44 "data/maps/PinestampTerraces/scripts.pory"
	.string "Halfway up the hill! Rebuild the third\n"
	.string "one for ¥{STR_VAR_3}?$"

PinestampTerraces_EventScript_Seng_Text_5:
# 46 "data/maps/PinestampTerraces/scripts.pory"
	.string "Just the top one left, right under the\n"
	.string "spring. Rebuild it for ¥{STR_VAR_3}?$"

PinestampTerraces_EventScript_Seng_Text_6:
# 53 "data/maps/PinestampTerraces/scripts.pory"
	.string "No hurry. They've waited this long.$"

PinestampTerraces_EventScript_Seng_Text_7:
# 60 "data/maps/PinestampTerraces/scripts.pory"
	.string "Ah, you're a bit short. Clay's cheap, but\n"
	.string "a digger isn't.$"

PinestampTerraces_EventScript_Seng_Text_8:
# 68 "data/maps/PinestampTerraces/scripts.pory"
	.string "Right! Mind your feet.$"

PinestampTerraces_EventScript_Seng_Text_9:
# 88 "data/maps/PinestampTerraces/scripts.pory"
	.string "Would you look at that! It's holding\n"
	.string "water.\p"
	.string "My mother would've had it planted by\n"
	.string "now.$"

PinestampTerraces_EventScript_Seng_Text_10:
# 91 "data/maps/PinestampTerraces/scripts.pory"
	.string "Two! It's starting to look like a\n"
	.string "hillside again.$"

PinestampTerraces_EventScript_Seng_Text_11:
# 93 "data/maps/PinestampTerraces/scripts.pory"
	.string "Three! You can hardly see where the\n"
	.string "walls came down.$"

PinestampTerraces_EventScript_Seng_Text_12:
# 95 "data/maps/PinestampTerraces/scripts.pory"
	.string "That's it. That's all four, and the\n"
	.string "spring running down every one of them.\p"
	.string "I was seven the last time I saw that.$"

PinestampTerraces_EventScript_Seng_Text_13:
# 96 "data/maps/PinestampTerraces/scripts.pory"
	.string "Go up to the top step and have a look at\n"
	.string "where the water comes from.\p"
	.string "I'll be down at the allotments if you\n"
	.string "want me. With my tea.$"

PinestampTerraces_EventScript_HowRiceWorks_Text_0:
# 103 "data/maps/PinestampTerraces/scripts.pory"
	.string "Rice is easy, once there's a wall to keep\n"
	.string "the water in. Step off the stair and\l"
	.string "wade along the middle.\p"
	.string "You plant a whole strip at once, and you\n"
	.string "cut it all at once. There's one each side\l"
	.string "of the stair.$"

PinestampTerraces_EventScript_HowRiceWorks_Text_1:
# 104 "data/maps/PinestampTerraces/scripts.pory"
	.string "It takes about sixteen hours, and you\n"
	.string "never have to water it. It's standing in\l"
	.string "the stuff!\p"
	.string "I've seed rice enough for the whole hill,\n"
	.string "so don't go buying any.$"

PinestampTerraces_EventScript_HowRiceWorks_Text_2:
# 105 "data/maps/PinestampTerraces/scripts.pory"
	.string "The kueh seller's always after rice, and\n"
	.string "so is the greengrocer.\p"
	.string "Put it through the hand mill in the barn\n"
	.string "and you've got rice flour, too.$"

PinestampTerraces_EventScript_CarmineLooksUp_Text_0:
# 115 "data/maps/PinestampTerraces/scripts.pory"
	.string "Who built this wall?$"

PinestampTerraces_EventScript_MeetCarmine_Text_0:
# 145 "data/maps/PinestampTerraces/scripts.pory"
	.string "…You did? Well. It's crooked.$"

PinestampTerraces_EventScript_MeetCarmine_Text_1:
# 146 "data/maps/PinestampTerraces/scripts.pory"
	.string "It looks just like home. Don't you dare\n"
	.string "tell anybody I said that.$"

PinestampTerraces_EventScript_MeetCarmine_Text_2:
# 147 "data/maps/PinestampTerraces/scripts.pory"
	.string "I'm Carmine, from Kitakami. I'm a tourist,\n"
	.string "so I'm allowed to stare.$"

PinestampTerraces_EventScript_MeetCarmine_Text_3:
# 148 "data/maps/PinestampTerraces/scripts.pory"
	.string "So who sells the mochi? What do you\n"
	.string "mean, nobody does?\p"
	.string "You've got all this rice, and you're\n"
	.string "putting it in soup?$"

PinestampTerraces_EventScript_MeetCarmine_Text_4:
# 149 "data/maps/PinestampTerraces/scripts.pory"
	.string "Right. Fine. I'll do it myself. How hard\n"
	.string "can it be?$"

PinestampTerraces_EventScript_MeetCarmine_Text_5:
# 150 "data/maps/PinestampTerraces/scripts.pory"
	.string "I'll have a stall in Pinestamp by the\n"
	.string "next market day, just above the Mart.\l"
	.string "Bring me some rice!$"

PinestampTerraces_EventScript_Carmine_Text_0:
# 180 "data/maps/PinestampTerraces/scripts.pory"
	.string "What are you standing there for? I've\n"
	.string "got a stall to find, and you've got rice\l"
	.string "to grow.$"

PinestampTerraces_EventScript_Carmine_Text_1:
# 186 "data/maps/PinestampTerraces/scripts.pory"
	.string "My stall's in Pinestamp on Wednesdays\n"
	.string "and Saturdays, just above the Mart. You\l"
	.string "bring the rice, and I make the mochi.\p"
	.string "You are coming, aren't you? I've bought\n"
	.string "a mortar now.$"

PinestampTerraces_EventScript_Carmine_Text_2:
# 194 "data/maps/PinestampTerraces/scripts.pory"
	.string "I'm on holiday. I really am, this time.\n"
	.string "It's very strange.\p"
	.string "What do people do all day?$"

PinestampTerraces_EventScript_Carmine_Text_3:
# 201 "data/maps/PinestampTerraces/scripts.pory"
	.string "The water comes down over every wall,\n"
	.string "and it never once goes cloudy.\p"
	.string "…I just like looking at it. Is that a\n"
	.string "crime?$"

PinestampTerraces_EventScript_Carmine_Text_4:
# 202 "data/maps/PinestampTerraces/scripts.pory"
	.string "My little brother would have counted\n"
	.string "every step on that hill by now.\p"
	.string "…Not that I was thinking about Kieran.$"

PinestampTerraces_EventScript_Carmine_Text_5:
# 203 "data/maps/PinestampTerraces/scripts.pory"
	.string "I'm in town on Wednesdays and\n"
	.string "Saturdays. The rest of the week I'm on\l"
	.string "holiday, so don't ask me to pound\l"
	.string "anything.$"

PinestampTerraces_EventScript_Carmine_Text_6:
# 207 "data/maps/PinestampTerraces/scripts.pory"
	.string "All four of them, with water down every\n"
	.string "wall. It isn't as good as the ones at\l"
	.string "home.\p"
	.string "…It's nearly as good.$"

PinestampTerraces_EventScript_Carmine_Text_7:
# 209 "data/maps/PinestampTerraces/scripts.pory"
	.string "Those walls don't look as crooked as\n"
	.string "they did. I expect I've got used to\l"
	.string "them.$"

PinestampTerraces_EventScript_Samad_Text_0:
# 220 "data/maps/PinestampTerraces/scripts.pory"
	.string "My grandfather cut rice on this hill. I\n"
	.string "only came up to look at the wall.\p"
	.string "I brought my hoe, though. Just in case.$"

PinestampTerraces_EventScript_BeeLian_Text_0:
# 234 "data/maps/PinestampTerraces/scripts.pory"
	.string "Keep the rows straight and the water up\n"
	.string "to your ankles. The rice does the rest.$"

PinestampTerraces_EventScript_Paddy_Text_0:
# 253 "data/maps/PinestampTerraces/scripts.pory"
	.string "The paddy's full of water. Plant the\n"
	.string "whole strip?$"

PinestampTerraces_EventScript_Paddy_Text_1:
# 256 "data/maps/PinestampTerraces/scripts.pory"
	.string "Rice seedlings, in neat rows.\nReady to cut in about {STR_VAR_1} hours.$"

PinestampTerraces_EventScript_Paddy_Text_2:
# 259 "data/maps/PinestampTerraces/scripts.pory"
	.string "The rice is nearly up to your waist.\nReady to cut within the hour.$"

PinestampTerraces_EventScript_Paddy_Text_3:
# 261 "data/maps/PinestampTerraces/scripts.pory"
	.string "The rice is coming up thick and green.\nReady to cut in about {STR_VAR_1} hours.$"

PinestampTerraces_EventScript_Paddy_Text_4:
# 266 "data/maps/PinestampTerraces/scripts.pory"
	.string "{PLAYER} cut {STR_VAR_1} bundles of rice!\nThey went into the farm store.$"

PinestampTerraces_EventScript_Paddy_Text_5:
# 267 "data/maps/PinestampTerraces/scripts.pory"
	.string "Plant the strip again?$"

PinestampTerraces_EventScript_Paddy_Text_6:
# 270 "data/maps/PinestampTerraces/scripts.pory"
	.string "The rice is ready to cut. But the farm\nstore hasn't room for a whole strip.$"

PinestampTerraces_EventScript_Plant_Text_0:
# 284 "data/maps/PinestampTerraces/scripts.pory"
	.string "{PLAYER} planted a strip of rice!\nIt'll be ready in about 16 hours.$"

PinestampTerraces_EventScript_Ruins_Text_0:
# 291 "data/maps/PinestampTerraces/scripts.pory"
	.string "The wall's come down, and the weeds\n"
	.string "have had it ever since.\p"
	.string "It used to be a rice terrace.$"

PinestampTerraces_EventScript_PurpleMochi_Text_0:
# 295 "data/maps/PinestampTerraces/scripts.pory"
	.string "It's a purple mochi. It smells wonderful.\p"
	.string "…It smells a bit too wonderful.$"

PinestampTerraces_EventScript_AtTheAquifer_Text_0:
# 305 "data/maps/PinestampTerraces/scripts.pory"
	.string "There are four Pokémon up at the water.\n"
	.string "They're eating mochi.$"

PinestampTerraces_EventScript_AtTheAquifer_Text_1:
# 314 "data/maps/PinestampTerraces/scripts.pory"
	.string "They've stopped.$"

PinestampTerraces_EventScript_AtTheAquifer_Text_2:
# 333 "data/maps/PinestampTerraces/scripts.pory"
	.string "The smallest one went backwards\n"
	.string "through the water, and it didn't take\l"
	.string "its eyes off you.\p"
	.string "The other three are loose in Tosa! Their\n"
	.string "pages in the Pokédex show where they\l"
	.string "are.$"

PinestampTerraces_EventScript_Aquifer_Text_0:
# 376 "data/maps/PinestampTerraces/scripts.pory"
	.string "Something behind the water looks past\n"
	.string "you, at your team. It stays where it is.\p"
	.string "It's looking for\n"
	.string "{STR_VAR_1}.$"

PinestampTerraces_EventScript_Aquifer_Text_1:
# 378 "data/maps/PinestampTerraces/scripts.pory"
	.string "The water's running, and nothing looks\n"
	.string "back at you through it.\p"
	.string "Pecharunt's gone somewhere to sulk.\n"
	.string "It'll be back tomorrow.$"

PinestampTerraces_EventScript_Aquifer_Text_2:
# 380 "data/maps/PinestampTerraces/scripts.pory"
	.string "There's a dark band in the rock, and\nwater runs out of it all the way along.\pIt's cold, and it never stops.$"

PinestampTerraces_EventScript_Pecharunt_Text_0:
# 389 "data/maps/PinestampTerraces/scripts.pory"
	.string "Okidogi, Munkidori and Fezandipiti step\n"
	.string "up to the water.$"

PinestampTerraces_EventScript_Pecharunt_Text_1:
# 414 "data/maps/PinestampTerraces/scripts.pory"
	.string "Something small and round, and very\n"
	.string "cross, comes out to meet them!$"

PinestampTerraces_EventScript_Pecharunt_Text_2:
# 425 "data/maps/PinestampTerraces/scripts.pory"
	.string "The other three look at the water, and\n"
	.string "then at you. Nobody's telling them what\l"
	.string "to do any more.\p"
	.string "They seem to like it.$"

PinestampTerraces_EventScript_Pecharunt_Text_3:
# 428 "data/maps/PinestampTerraces/scripts.pory"
	.string "Pecharunt went back through the water!\n"
	.string "It'll be there again tomorrow.$"

PinestampTerraces_EventScript_Marker_Text_0:
# 442 "data/maps/PinestampTerraces/scripts.pory"
	.string "“Pinestamp Rice Terraces”\p"
	.string "Somebody has added “(1 to 4, from the\n"
	.string "bottom)” in pencil.$"

PinestampTerraces_EventScript_Marker_Text_1:
# 444 "data/maps/PinestampTerraces/scripts.pory"
	.string "“Pinestamp Rice Terraces: {PLAYER}”$"

PinestampTerraces_EventScript_Scarecrow_Text_0:
# 452 "data/maps/PinestampTerraces/scripts.pory"
	.string "A scarecrow. It's looking at the rice,\n"
	.string "and the rice is fine.$"

PinestampTerraces_Text_SamadIntro::
# 224 "data/maps/PinestampTerraces/scripts.pory"
	.string "You're the one who got the water back?\n"
	.string "Let's see if you work as hard as you dig!$"

PinestampTerraces_Text_SamadDefeat::
# 228 "data/maps/PinestampTerraces/scripts.pory"
	.string "Flat as a paddy!$"

PinestampTerraces_Text_BeeLianIntro::
# 238 "data/maps/PinestampTerraces/scripts.pory"
	.string "Careful, I've got seedlings here! My\n"
	.string "Pokémon like wet feet. Do yours?$"

PinestampTerraces_Text_BeeLianDefeat::
# 242 "data/maps/PinestampTerraces/scripts.pory"
	.string "Oh! Knee-deep in trouble!$"
