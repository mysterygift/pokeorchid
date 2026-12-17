PinestampTerraces_MapScripts::
# 7 "data/maps/PinestampTerraces/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampTerraces_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 11 "data/maps/PinestampTerraces/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampTerraces_MapScripts_MAP_SCRIPT_ON_LOAD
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


PinestampTerraces_EventScript_Seng::
# 19 "data/maps/PinestampTerraces/scripts.pory"
	lock
# 20 "data/maps/PinestampTerraces/scripts.pory"
	faceplayer
# 21 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_GetTerraces
# 22 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TERRACE_COUNT
	goto_if_eq PinestampTerraces_EventScript_Seng_2
# 27 "data/maps/PinestampTerraces/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 28 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampTerraces_EventScript_Seng_5
# 32 "data/maps/PinestampTerraces/scripts.pory"
	showmoneybox 17, 0
# 33 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 1
	goto_if_eq PinestampTerraces_EventScript_Seng_11
# 35 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 2
	goto_if_eq PinestampTerraces_EventScript_Seng_12
# 38 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_5, MSGBOX_YESNO
PinestampTerraces_EventScript_Seng_4:
# 41 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTerraces_EventScript_Seng_9
# 49 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_BuyTerrace
# 50 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_BUY_NO_MONEY
	goto_if_eq PinestampTerraces_EventScript_Seng_17
# 56 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_ne PinestampTerraces_EventScript_Seng_23
PinestampTerraces_EventScript_Seng_22:
# 60 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_8
# 61 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 62 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_ne PinestampTerraces_EventScript_Seng_26
PinestampTerraces_EventScript_Seng_25:
# 65 "data/maps/PinestampTerraces/scripts.pory"
	fadescreen FADE_TO_BLACK
# 66 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_M_VITAL_THROW2
# 67 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_RedrawFarm
# 68 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampTerraces_EventScript_Seng_29
PinestampTerraces_EventScript_Seng_28:
# 73 "data/maps/PinestampTerraces/scripts.pory"
	delay 40
# 74 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_M_WATERFALL
# 75 "data/maps/PinestampTerraces/scripts.pory"
	delay 40
# 76 "data/maps/PinestampTerraces/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 77 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_GetTerraces
# 78 "data/maps/PinestampTerraces/scripts.pory"
	switch VAR_RESULT
# 79 "data/maps/PinestampTerraces/scripts.pory"
	case 1, PinestampTerraces_EventScript_Seng_33
# 82 "data/maps/PinestampTerraces/scripts.pory"
	case 2, PinestampTerraces_EventScript_Seng_34
# 84 "data/maps/PinestampTerraces/scripts.pory"
	case 3, PinestampTerraces_EventScript_Seng_35
# 87 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_12
# 88 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_13
PinestampTerraces_EventScript_Seng_31:
# 90 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Seng_2:
# 23 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_0
# 24 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Seng_5:
# 29 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_1
# 30 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_2, MSGBOX_YESNO
	goto PinestampTerraces_EventScript_Seng_4

PinestampTerraces_EventScript_Seng_9:
# 42 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_ne PinestampTerraces_EventScript_Seng_20
PinestampTerraces_EventScript_Seng_19:
# 45 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_6
# 46 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Seng_11:
# 34 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_3, MSGBOX_YESNO
	goto PinestampTerraces_EventScript_Seng_4

PinestampTerraces_EventScript_Seng_12:
# 36 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_4, MSGBOX_YESNO
	goto PinestampTerraces_EventScript_Seng_4

PinestampTerraces_EventScript_Seng_17:
# 51 "data/maps/PinestampTerraces/scripts.pory"
	hidemoneybox
# 52 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_7
# 53 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Seng_20:
# 43 "data/maps/PinestampTerraces/scripts.pory"
	hidemoneybox
	goto PinestampTerraces_EventScript_Seng_19

PinestampTerraces_EventScript_Seng_23:
# 57 "data/maps/PinestampTerraces/scripts.pory"
	updatemoneybox
# 58 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_SHOP
	goto PinestampTerraces_EventScript_Seng_22

PinestampTerraces_EventScript_Seng_26:
# 63 "data/maps/PinestampTerraces/scripts.pory"
	hidemoneybox
	goto PinestampTerraces_EventScript_Seng_25

PinestampTerraces_EventScript_Seng_29:
# 69 "data/maps/PinestampTerraces/scripts.pory"
	clearflag FLAG_TEMP_12
# 70 "data/maps/PinestampTerraces/scripts.pory"
	addobject LOCALID_PINESTAMP_FARMER_M
# 71 "data/maps/PinestampTerraces/scripts.pory"
	addobject LOCALID_PINESTAMP_FARMER_F
	goto PinestampTerraces_EventScript_Seng_28

PinestampTerraces_EventScript_Seng_33:
# 80 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_9
# 81 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_HowRiceWorks
	goto PinestampTerraces_EventScript_Seng_31

PinestampTerraces_EventScript_Seng_34:
# 83 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_10
	goto PinestampTerraces_EventScript_Seng_31

PinestampTerraces_EventScript_Seng_35:
# 85 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_11
	goto PinestampTerraces_EventScript_Seng_31


PinestampTerraces_EventScript_HowRiceWorks::
# 95 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_HowRiceWorks_Text_0
# 96 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_HowRiceWorks_Text_1
# 97 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_HowRiceWorks_Text_2
	return


PinestampTerraces_EventScript_CarmineLooksUp::
# 105 "data/maps/PinestampTerraces/scripts.pory"
	lockall
# 106 "data/maps/PinestampTerraces/scripts.pory"
	setvar VAR_TEMP_1, 0
# 107 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_CarmineLooksUp_Text_0
# 108 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 109 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
# 110 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_PIN
# 111 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement 0
# 112 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_CARMINE, PinestampTerraces_Movement_CarmineComesDown
# 113 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement 0
# 114 "data/maps/PinestampTerraces/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 115 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8004, 24
	goto_if_eq PinestampTerraces_EventScript_CarmineLooksUp_2
PinestampTerraces_EventScript_CarmineLooksUp_1:
# 119 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_CARMINE, Common_Movement_WalkInPlaceFasterLeft
# 120 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
# 121 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement 0
# 122 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_MeetCarmine
# 123 "data/maps/PinestampTerraces/scripts.pory"
	releaseall
	end

PinestampTerraces_EventScript_CarmineLooksUp_2:
# 116 "data/maps/PinestampTerraces/scripts.pory"
	applymovement LOCALID_TERRACES_CARMINE, PinestampTerraces_Movement_CarmineStepsLeft
# 117 "data/maps/PinestampTerraces/scripts.pory"
	waitmovement 0
	goto PinestampTerraces_EventScript_CarmineLooksUp_1


# 127 "data/maps/PinestampTerraces/scripts.pory"
PinestampTerraces_Movement_CarmineComesDown:
# 128 "data/maps/PinestampTerraces/scripts.pory"
	delay_16
# 129 "data/maps/PinestampTerraces/scripts.pory"
	walk_down
# 129 "data/maps/PinestampTerraces/scripts.pory"
	walk_down
# 129 "data/maps/PinestampTerraces/scripts.pory"
	walk_down
	step_end

# 132 "data/maps/PinestampTerraces/scripts.pory"
PinestampTerraces_Movement_CarmineStepsLeft:
# 133 "data/maps/PinestampTerraces/scripts.pory"
	walk_left
	step_end

PinestampTerraces_EventScript_MeetCarmine:
# 137 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_MeetCarmine_Text_0
# 138 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_MeetCarmine_Text_1
# 139 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_MeetCarmine_Text_2
# 140 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_MeetCarmine_Text_3
# 141 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_MeetCarmine_Text_4
# 142 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_MeetCarmine_Text_5
# 143 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 144 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_Meet
	return


PinestampTerraces_EventScript_Carmine::
# 150 "data/maps/PinestampTerraces/scripts.pory"
	lock
# 151 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_GetStory
# 152 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, KITAKAMI_STORY_RICE_CUT
	goto_if_eq PinestampTerraces_EventScript_Carmine_2
# 160 "data/maps/PinestampTerraces/scripts.pory"
	faceplayer
# 161 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, KITAKAMI_STORY_SEEN
	goto_if_eq PinestampTerraces_EventScript_Carmine_5
# 166 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_CheckMetToday
# 167 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTerraces_EventScript_Carmine_8
# 172 "data/maps/PinestampTerraces/scripts.pory"
	callnative Kitakami_CheckFreeMochi
# 173 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTerraces_EventScript_Carmine_11
# 178 "data/maps/PinestampTerraces/scripts.pory"
	random 4
# 179 "data/maps/PinestampTerraces/scripts.pory"
	switch VAR_RESULT
# 180 "data/maps/PinestampTerraces/scripts.pory"
	case 0, PinestampTerraces_EventScript_Carmine_15
# 181 "data/maps/PinestampTerraces/scripts.pory"
	case 1, PinestampTerraces_EventScript_Carmine_16
# 182 "data/maps/PinestampTerraces/scripts.pory"
	case 2, PinestampTerraces_EventScript_Carmine_17
# 184 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_GetTerraces
# 185 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TERRACE_COUNT
	goto_if_eq PinestampTerraces_EventScript_Carmine_19
# 188 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_6
PinestampTerraces_EventScript_Carmine_13:
# 191 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Carmine_2:
# 153 "data/maps/PinestampTerraces/scripts.pory"
	setvar VAR_TEMP_1, 0
# 154 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_CarmineLooksUp_Text_0
# 155 "data/maps/PinestampTerraces/scripts.pory"
	faceplayer
# 156 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_MeetCarmine
# 157 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Carmine_5:
# 162 "data/maps/PinestampTerraces/scripts.pory"
	call Kitakami_EventScript_Hunt
# 163 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Carmine_8:
# 168 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_0
# 169 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Carmine_11:
# 174 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_1
# 175 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Carmine_15:
# 180 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_2
	goto PinestampTerraces_EventScript_Carmine_13

PinestampTerraces_EventScript_Carmine_16:
# 181 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_3
	goto PinestampTerraces_EventScript_Carmine_13

PinestampTerraces_EventScript_Carmine_17:
# 182 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_4
	goto PinestampTerraces_EventScript_Carmine_13

PinestampTerraces_EventScript_Carmine_19:
# 186 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Carmine_Text_5
	goto PinestampTerraces_EventScript_Carmine_13


PinestampTerraces_EventScript_Samad::
# 198 "data/maps/PinestampTerraces/scripts.pory"
	trainerbattle_single TRAINER_SAMAD, PinestampTerraces_Text_SamadIntro, PinestampTerraces_Text_SamadDefeat
# 199 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Samad_Text_0, MSGBOX_AUTOCLOSE
	end


PinestampTerraces_EventScript_BeeLian::
# 212 "data/maps/PinestampTerraces/scripts.pory"
	trainerbattle_single TRAINER_BEE_LIAN, PinestampTerraces_Text_BeeLianIntro, PinestampTerraces_Text_BeeLianDefeat
# 213 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_BeeLian_Text_0, MSGBOX_AUTOCLOSE
	end


PinestampTerraces_EventScript_Paddy::
# 228 "data/maps/PinestampTerraces/scripts.pory"
	lockall
# 229 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_CheckPaddy
# 230 "data/maps/PinestampTerraces/scripts.pory"
	switch VAR_RESULT
# 231 "data/maps/PinestampTerraces/scripts.pory"
	case ALLOTMENT_PADDY_BARE, PinestampTerraces_EventScript_Paddy_3
# 234 "data/maps/PinestampTerraces/scripts.pory"
	case ALLOTMENT_PADDY_SEEDLINGS, PinestampTerraces_EventScript_Paddy_4
# 236 "data/maps/PinestampTerraces/scripts.pory"
	case ALLOTMENT_PADDY_YOUNG, PinestampTerraces_EventScript_Paddy_5
# 242 "data/maps/PinestampTerraces/scripts.pory"
	case ALLOTMENT_PADDY_RIPE, PinestampTerraces_EventScript_Paddy_6
# 249 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_6
PinestampTerraces_EventScript_Paddy_1:
# 251 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 252 "data/maps/PinestampTerraces/scripts.pory"
	releaseall
	end

PinestampTerraces_EventScript_Paddy_3:
# 232 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_0, MSGBOX_YESNO
# 233 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_Plant
	goto PinestampTerraces_EventScript_Paddy_1

PinestampTerraces_EventScript_Paddy_4:
# 235 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_1
	goto PinestampTerraces_EventScript_Paddy_1

PinestampTerraces_EventScript_Paddy_5:
# 237 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8005, 1
	goto_if_le PinestampTerraces_EventScript_Paddy_8
# 240 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_3
	goto PinestampTerraces_EventScript_Paddy_1

PinestampTerraces_EventScript_Paddy_6:
# 243 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_CutPaddyHere
# 244 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_SUCCESS
# 245 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_4
# 246 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_5, MSGBOX_YESNO
# 247 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_Plant
	goto PinestampTerraces_EventScript_Paddy_1

PinestampTerraces_EventScript_Paddy_8:
# 238 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_2
	goto PinestampTerraces_EventScript_Paddy_1


PinestampTerraces_EventScript_Plant:
# 258 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTerraces_EventScript_Plant_2
# 261 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_PlantPaddyHere
# 262 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_M_WATERFALL
# 263 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Plant_Text_0
	return

PinestampTerraces_EventScript_Plant_2:
	return


PinestampTerraces_EventScript_Ruins::
# 270 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Ruins_Text_0, MSGBOX_SIGN
	return


PinestampTerraces_EventScript_Aquifer::
# 274 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Aquifer_Text_0, MSGBOX_SIGN
	return


PinestampTerraces_EventScript_Marker::
# 278 "data/maps/PinestampTerraces/scripts.pory"
	lockall
# 279 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_GetTerraces
# 280 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTerraces_EventScript_Marker_2
# 283 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Marker_Text_1
PinestampTerraces_EventScript_Marker_1:
# 285 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 286 "data/maps/PinestampTerraces/scripts.pory"
	releaseall
	end

PinestampTerraces_EventScript_Marker_2:
# 281 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Marker_Text_0
	goto PinestampTerraces_EventScript_Marker_1


PinestampTerraces_EventScript_Scarecrow::
# 291 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Scarecrow_Text_0, MSGBOX_SIGN
	return


PinestampTerraces_EventScript_Seng_Text_0:
# 23 "data/maps/PinestampTerraces/scripts.pory"
	.string "Listen to that. Water, all the way down.\p"
	.string "I might sit here a while.$"

PinestampTerraces_EventScript_Seng_Text_1:
# 29 "data/maps/PinestampTerraces/scripts.pory"
	.string "Well. Here they are. It's worse than I\n"
	.string "thought, and better than I feared.\p"
	.string "The walls are down and the weeds are up.\n"
	.string "But the spring's still running, see?\l"
	.string "Right along under the cliff.$"

PinestampTerraces_EventScript_Seng_Text_2:
# 30 "data/maps/PinestampTerraces/scripts.pory"
	.string "We'd start at the bottom and work up,\n"
	.string "one terrace at a time.\p"
	.string "The first one's on me. My mother's was\n"
	.string "the bottom one. Shall we?$"

PinestampTerraces_EventScript_Seng_Text_3:
# 34 "data/maps/PinestampTerraces/scripts.pory"
	.string "One terrace up, three to go. Rebuild the\n"
	.string "next one for ¥{STR_VAR_3}?$"

PinestampTerraces_EventScript_Seng_Text_4:
# 36 "data/maps/PinestampTerraces/scripts.pory"
	.string "Halfway up the hill! Rebuild the third\n"
	.string "one for ¥{STR_VAR_3}?$"

PinestampTerraces_EventScript_Seng_Text_5:
# 38 "data/maps/PinestampTerraces/scripts.pory"
	.string "Just the top one left, right under the\n"
	.string "spring. Rebuild it for ¥{STR_VAR_3}?$"

PinestampTerraces_EventScript_Seng_Text_6:
# 45 "data/maps/PinestampTerraces/scripts.pory"
	.string "No hurry. They've waited this long.$"

PinestampTerraces_EventScript_Seng_Text_7:
# 52 "data/maps/PinestampTerraces/scripts.pory"
	.string "Ah, you're a bit short. Clay's cheap, but\n"
	.string "a digger isn't.$"

PinestampTerraces_EventScript_Seng_Text_8:
# 60 "data/maps/PinestampTerraces/scripts.pory"
	.string "Right! Mind your feet.$"

PinestampTerraces_EventScript_Seng_Text_9:
# 80 "data/maps/PinestampTerraces/scripts.pory"
	.string "Would you look at that! It's holding\n"
	.string "water.\p"
	.string "My mother would've had it planted by\n"
	.string "now.$"

PinestampTerraces_EventScript_Seng_Text_10:
# 83 "data/maps/PinestampTerraces/scripts.pory"
	.string "Two! It's starting to look like a\n"
	.string "hillside again.$"

PinestampTerraces_EventScript_Seng_Text_11:
# 85 "data/maps/PinestampTerraces/scripts.pory"
	.string "Three! You can hardly see where the\n"
	.string "walls came down.$"

PinestampTerraces_EventScript_Seng_Text_12:
# 87 "data/maps/PinestampTerraces/scripts.pory"
	.string "That's it. That's all four, and the\n"
	.string "spring running down every one of them.\p"
	.string "I was seven the last time I saw that.$"

PinestampTerraces_EventScript_Seng_Text_13:
# 88 "data/maps/PinestampTerraces/scripts.pory"
	.string "Go up to the top step and have a look at\n"
	.string "where the water comes from.\p"
	.string "I'll be down at the allotments if you\n"
	.string "want me. With my tea.$"

PinestampTerraces_EventScript_HowRiceWorks_Text_0:
# 95 "data/maps/PinestampTerraces/scripts.pory"
	.string "Rice is easy, once there's a wall to keep\n"
	.string "the water in. Step off the stair and\l"
	.string "wade along the middle.\p"
	.string "You plant a whole strip at once, and you\n"
	.string "cut it all at once. There's one each side\l"
	.string "of the stair.$"

PinestampTerraces_EventScript_HowRiceWorks_Text_1:
# 96 "data/maps/PinestampTerraces/scripts.pory"
	.string "It takes about sixteen hours, and you\n"
	.string "never have to water it. It's standing in\l"
	.string "the stuff!\p"
	.string "I've seed rice enough for the whole hill,\n"
	.string "so don't go buying any.$"

PinestampTerraces_EventScript_HowRiceWorks_Text_2:
# 97 "data/maps/PinestampTerraces/scripts.pory"
	.string "The kueh seller's always after rice, and\n"
	.string "so is the greengrocer.\p"
	.string "Put it through the hand mill in the barn\n"
	.string "and you've got rice flour, too.$"

PinestampTerraces_EventScript_CarmineLooksUp_Text_0:
# 107 "data/maps/PinestampTerraces/scripts.pory"
	.string "Who built this wall?$"

PinestampTerraces_EventScript_MeetCarmine_Text_0:
# 137 "data/maps/PinestampTerraces/scripts.pory"
	.string "…You did? Well. It's crooked.$"

PinestampTerraces_EventScript_MeetCarmine_Text_1:
# 138 "data/maps/PinestampTerraces/scripts.pory"
	.string "It looks just like home. Don't you dare\n"
	.string "tell anybody I said that.$"

PinestampTerraces_EventScript_MeetCarmine_Text_2:
# 139 "data/maps/PinestampTerraces/scripts.pory"
	.string "I'm Carmine, from Kitakami. I'm a tourist,\n"
	.string "so I'm allowed to stare.$"

PinestampTerraces_EventScript_MeetCarmine_Text_3:
# 140 "data/maps/PinestampTerraces/scripts.pory"
	.string "So who sells the mochi? What do you\n"
	.string "mean, nobody does?\p"
	.string "You've got all this rice, and you're\n"
	.string "putting it in soup?$"

PinestampTerraces_EventScript_MeetCarmine_Text_4:
# 141 "data/maps/PinestampTerraces/scripts.pory"
	.string "Right. Fine. I'll do it myself. How hard\n"
	.string "can it be?$"

PinestampTerraces_EventScript_MeetCarmine_Text_5:
# 142 "data/maps/PinestampTerraces/scripts.pory"
	.string "I'll have a stall in Pinestamp by the\n"
	.string "next market day, just above the Mart.\l"
	.string "Bring me some rice!$"

PinestampTerraces_EventScript_Carmine_Text_0:
# 168 "data/maps/PinestampTerraces/scripts.pory"
	.string "What are you standing there for? I've\n"
	.string "got a stall to find, and you've got rice\l"
	.string "to grow.$"

PinestampTerraces_EventScript_Carmine_Text_1:
# 174 "data/maps/PinestampTerraces/scripts.pory"
	.string "My stall's in Pinestamp on Wednesdays\n"
	.string "and Saturdays, just above the Mart. You\l"
	.string "bring the rice, and I make the mochi.\p"
	.string "You are coming, aren't you? I've bought\n"
	.string "a mortar now.$"

PinestampTerraces_EventScript_Carmine_Text_2:
# 180 "data/maps/PinestampTerraces/scripts.pory"
	.string "The water comes down over every wall,\n"
	.string "and it never once goes cloudy.\p"
	.string "…I just like looking at it. Is that a\n"
	.string "crime?$"

PinestampTerraces_EventScript_Carmine_Text_3:
# 181 "data/maps/PinestampTerraces/scripts.pory"
	.string "My little brother would have counted\n"
	.string "every step on that hill by now.\p"
	.string "…Not that I was thinking about Kieran.$"

PinestampTerraces_EventScript_Carmine_Text_4:
# 182 "data/maps/PinestampTerraces/scripts.pory"
	.string "I'm in town on Wednesdays and\n"
	.string "Saturdays. The rest of the week I'm on\l"
	.string "holiday, so don't ask me to pound\l"
	.string "anything.$"

PinestampTerraces_EventScript_Carmine_Text_5:
# 186 "data/maps/PinestampTerraces/scripts.pory"
	.string "All four of them, with water down every\n"
	.string "wall. It isn't as good as the ones at\l"
	.string "home.\p"
	.string "…It's nearly as good.$"

PinestampTerraces_EventScript_Carmine_Text_6:
# 188 "data/maps/PinestampTerraces/scripts.pory"
	.string "Those walls don't look as crooked as\n"
	.string "they did. I expect I've got used to\l"
	.string "them.$"

PinestampTerraces_EventScript_Samad_Text_0:
# 199 "data/maps/PinestampTerraces/scripts.pory"
	.string "My grandfather cut rice on this hill. I\n"
	.string "only came up to look at the wall.\p"
	.string "I brought my hoe, though. Just in case.$"

PinestampTerraces_EventScript_BeeLian_Text_0:
# 213 "data/maps/PinestampTerraces/scripts.pory"
	.string "Keep the rows straight and the water up\n"
	.string "to your ankles. The rice does the rest.$"

PinestampTerraces_EventScript_Paddy_Text_0:
# 232 "data/maps/PinestampTerraces/scripts.pory"
	.string "The paddy's full of water. Plant the\n"
	.string "whole strip?$"

PinestampTerraces_EventScript_Paddy_Text_1:
# 235 "data/maps/PinestampTerraces/scripts.pory"
	.string "Rice seedlings, in neat rows.\nReady to cut in about {STR_VAR_1} hours.$"

PinestampTerraces_EventScript_Paddy_Text_2:
# 238 "data/maps/PinestampTerraces/scripts.pory"
	.string "The rice is nearly up to your waist.\nReady to cut within the hour.$"

PinestampTerraces_EventScript_Paddy_Text_3:
# 240 "data/maps/PinestampTerraces/scripts.pory"
	.string "The rice is coming up thick and green.\nReady to cut in about {STR_VAR_1} hours.$"

PinestampTerraces_EventScript_Paddy_Text_4:
# 245 "data/maps/PinestampTerraces/scripts.pory"
	.string "{PLAYER} cut {STR_VAR_1} bundles of rice!\nThey went into the farm store.$"

PinestampTerraces_EventScript_Paddy_Text_5:
# 246 "data/maps/PinestampTerraces/scripts.pory"
	.string "Plant the strip again?$"

PinestampTerraces_EventScript_Paddy_Text_6:
# 249 "data/maps/PinestampTerraces/scripts.pory"
	.string "The rice is ready to cut. But the farm\nstore hasn't room for a whole strip.$"

PinestampTerraces_EventScript_Plant_Text_0:
# 263 "data/maps/PinestampTerraces/scripts.pory"
	.string "{PLAYER} planted a strip of rice!\nIt'll be ready in about 16 hours.$"

PinestampTerraces_EventScript_Ruins_Text_0:
# 270 "data/maps/PinestampTerraces/scripts.pory"
	.string "The wall's come down, and the weeds\n"
	.string "have had it ever since.\p"
	.string "It used to be a rice terrace.$"

PinestampTerraces_EventScript_Aquifer_Text_0:
# 274 "data/maps/PinestampTerraces/scripts.pory"
	.string "There's a dark band in the rock, and\nwater runs out of it all the way along.\pIt's cold, and it never stops.$"

PinestampTerraces_EventScript_Marker_Text_0:
# 281 "data/maps/PinestampTerraces/scripts.pory"
	.string "“Pinestamp Rice Terraces”\p"
	.string "Somebody has added “(1 to 4, from the\n"
	.string "bottom)” in pencil.$"

PinestampTerraces_EventScript_Marker_Text_1:
# 283 "data/maps/PinestampTerraces/scripts.pory"
	.string "“Pinestamp Rice Terraces: {PLAYER}”$"

PinestampTerraces_EventScript_Scarecrow_Text_0:
# 291 "data/maps/PinestampTerraces/scripts.pory"
	.string "A scarecrow. It's looking at the rice,\n"
	.string "and the rice is fine.$"

PinestampTerraces_Text_SamadIntro::
# 203 "data/maps/PinestampTerraces/scripts.pory"
	.string "You're the one who got the water back?\n"
	.string "Let's see if you work as hard as you dig!$"

PinestampTerraces_Text_SamadDefeat::
# 207 "data/maps/PinestampTerraces/scripts.pory"
	.string "Flat as a paddy!$"

PinestampTerraces_Text_BeeLianIntro::
# 217 "data/maps/PinestampTerraces/scripts.pory"
	.string "Careful, I've got seedlings here! My\n"
	.string "Pokémon like wet feet. Do yours?$"

PinestampTerraces_Text_BeeLianDefeat::
# 221 "data/maps/PinestampTerraces/scripts.pory"
	.string "Oh! Knee-deep in trouble!$"
