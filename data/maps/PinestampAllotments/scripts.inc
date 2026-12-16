PinestampAllotments_MapScripts::
# 9 "data/maps/PinestampAllotments/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 16 "data/maps/PinestampAllotments/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampAllotments_MapScripts_MAP_SCRIPT_ON_LOAD
# 19 "data/maps/PinestampAllotments/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PinestampAllotments_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 10 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 11 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_NEW
	goto_if_eq PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 14 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PlaceObjects
	return

PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 12 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

PinestampAllotments_MapScripts_MAP_SCRIPT_ON_LOAD:
# 17 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_DrawFarm
	return

PinestampAllotments_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 20 "data/maps/PinestampAllotments/scripts.pory"
	map_script_2 VAR_TEMP_2, 1, PinestampAllotments_EventScript_AllTogether
	.2byte 0


# 27 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengNotices:
# 28 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 29 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 32 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengTo14:
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
	step_end

# 33 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengTo15:
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
	step_end

# 34 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengTo16:
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
	step_end

# 35 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengTo17:
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
	step_end

# 36 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengFrom14:
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 36 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 37 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengFrom15:
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 38 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengFrom16:
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 39 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengFrom17:
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

PinestampAllotments_EventScript_MeetSeng::
# 42 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 43 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_TEMP_1, 0
# 44 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_PIN
# 45 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampAllotments_EventScript_MeetSeng_Movement_0
# 46 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengNotices
# 47 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 48 "data/maps/PinestampAllotments/scripts.pory"
	getplayerxy VAR_0x8008, VAR_0x8009
# 49 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8009
# 50 "data/maps/PinestampAllotments/scripts.pory"
	case 14, PinestampAllotments_EventScript_MeetSeng_3
# 51 "data/maps/PinestampAllotments/scripts.pory"
	case 15, PinestampAllotments_EventScript_MeetSeng_4
# 52 "data/maps/PinestampAllotments/scripts.pory"
	case 16, PinestampAllotments_EventScript_MeetSeng_5
# 53 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengTo17
PinestampAllotments_EventScript_MeetSeng_1:
# 55 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement LOCALID_PINESTAMP_SENG
# 56 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Offer
# 57 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MeetSeng_Text_0
# 58 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MeetSeng_Text_1
# 59 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferBed
# 60 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 61 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8009
# 62 "data/maps/PinestampAllotments/scripts.pory"
	case 14, PinestampAllotments_EventScript_MeetSeng_9
# 63 "data/maps/PinestampAllotments/scripts.pory"
	case 15, PinestampAllotments_EventScript_MeetSeng_10
# 64 "data/maps/PinestampAllotments/scripts.pory"
	case 16, PinestampAllotments_EventScript_MeetSeng_11
# 65 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengFrom17
PinestampAllotments_EventScript_MeetSeng_7:
# 67 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement LOCALID_PINESTAMP_SENG
# 68 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_MeetSeng_3:
# 50 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengTo14
	goto PinestampAllotments_EventScript_MeetSeng_1

PinestampAllotments_EventScript_MeetSeng_4:
# 51 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengTo15
	goto PinestampAllotments_EventScript_MeetSeng_1

PinestampAllotments_EventScript_MeetSeng_5:
# 52 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengTo16
	goto PinestampAllotments_EventScript_MeetSeng_1

PinestampAllotments_EventScript_MeetSeng_9:
# 62 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengFrom14
	goto PinestampAllotments_EventScript_MeetSeng_7

PinestampAllotments_EventScript_MeetSeng_10:
# 63 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengFrom15
	goto PinestampAllotments_EventScript_MeetSeng_7

PinestampAllotments_EventScript_MeetSeng_11:
# 64 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengFrom16
	goto PinestampAllotments_EventScript_MeetSeng_7


PinestampAllotments_EventScript_OfferBed:
# 73 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_0, MSGBOX_YESNO
# 74 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_OfferBed_2
# 78 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Start
	checkitem ITEM_WAILMER_PAIL
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_OfferBed_5
# 83 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_3
PinestampAllotments_EventScript_OfferBed_4:
# 85 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_4
# 86 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 87 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_OfferBed_Text_5
# 88 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 89 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 90 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_HowItWorks
# 91 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_6
# 92 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_NextLesson
	return

PinestampAllotments_EventScript_OfferBed_2:
# 75 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_1
	return

PinestampAllotments_EventScript_OfferBed_5:
# 80 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_2
# 81 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_WAILMER_PAIL
	goto PinestampAllotments_EventScript_OfferBed_4


PinestampAllotments_EventScript_HowItWorks:
# 97 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_0
# 98 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_1
# 99 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_2
# 100 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_3
# 101 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_4
# 102 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_5
# 103 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_6
# 104 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetTerraces
# 105 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampAllotments_EventScript_HowItWorks_2
PinestampAllotments_EventScript_HowItWorks_1:
	return

PinestampAllotments_EventScript_HowItWorks_2:
# 106 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampTerraces_EventScript_HowRiceWorks
	goto PinestampAllotments_EventScript_HowItWorks_1


PinestampAllotments_EventScript_Seng::
# 112 "data/maps/PinestampAllotments/scripts.pory"
	lock
# 113 "data/maps/PinestampAllotments/scripts.pory"
	faceplayer
# 114 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 115 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Seng_2
# 121 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Lessons
# 122 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HasMetalCoat
# 123 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Seng_5
PinestampAllotments_EventScript_Seng_4:
# 126 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_SENG
# 127 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Chat
# 128 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 129 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 130 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_LeftBehind
# 131 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SengsAdvice
# 132 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 133 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 134 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_IMPROVE, PinestampAllotments_EventScript_Seng_9
# 136 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_LAND, PinestampAllotments_EventScript_Seng_10
# 138 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_HELP, PinestampAllotments_EventScript_Seng_11
# 141 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Seng_Text_1
PinestampAllotments_EventScript_Seng_7:
# 143 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Seng_2:
# 116 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Seng_Text_0
# 117 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferBed
# 118 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Seng_5:
# 124 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_MetalCoat
	goto PinestampAllotments_EventScript_Seng_4

PinestampAllotments_EventScript_Seng_9:
# 135 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Improve
	goto PinestampAllotments_EventScript_Seng_7

PinestampAllotments_EventScript_Seng_10:
# 137 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_LandHint
	goto PinestampAllotments_EventScript_Seng_7

PinestampAllotments_EventScript_Seng_11:
# 139 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_HowItWorks
	goto PinestampAllotments_EventScript_Seng_7


PinestampAllotments_EventScript_Lessons:
# 149 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLesson
# 150 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_LESSON_NOT_SET
	goto_if_eq PinestampAllotments_EventScript_Lessons_2
PinestampAllotments_EventScript_Lessons_1:
PinestampAllotments_EventScript_Lessons_5:
# 155 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_LESSON_DONE
	goto_if_eq PinestampAllotments_EventScript_Lessons_6
# 187 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetReport
# 188 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_REPORT_NO_SEEDS
	goto_if_eq PinestampAllotments_EventScript_Lessons_9
# 197 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 198 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLesson
# 199 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_LESSON_TO_DO
	goto_if_eq PinestampAllotments_EventScript_Lessons_19
# 203 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8006
# 204 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_REPORT_RIPE, PinestampAllotments_EventScript_Lessons_26
# 206 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_REPORT_DRY, PinestampAllotments_EventScript_Lessons_27
# 208 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_REPORT_RICE, PinestampAllotments_EventScript_Lessons_28
# 210 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_REPORT_EMPTY, PinestampAllotments_EventScript_Lessons_29
# 213 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_15
PinestampAllotments_EventScript_Lessons_24:
	return

PinestampAllotments_EventScript_Lessons_2:
# 151 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_0
# 152 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_NextLesson
# 153 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLesson
	goto PinestampAllotments_EventScript_Lessons_1

PinestampAllotments_EventScript_Lessons_6:
# 156 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 157 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_SOW, PinestampAllotments_EventScript_Lessons_13
# 160 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_WATER, PinestampAllotments_EventScript_Lessons_14
# 168 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_HARVEST, PinestampAllotments_EventScript_Lessons_15
# 171 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_MAKE, PinestampAllotments_EventScript_Lessons_16
# 176 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_6
	checkitem ITEM_HM01
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Lessons_22
PinestampAllotments_EventScript_Lessons_21:
# 181 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_SELL
# 182 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_8
PinestampAllotments_EventScript_Lessons_11:
# 184 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_NextLesson
# 185 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLesson
	goto PinestampAllotments_EventScript_Lessons_5

PinestampAllotments_EventScript_Lessons_9:
# 189 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_9
# 190 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GiveSpareSeeds
# 191 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 192 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Lessons_Text_10
# 193 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 194 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
	return

PinestampAllotments_EventScript_Lessons_13:
# 158 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_1
# 159 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_SOW
	goto PinestampAllotments_EventScript_Lessons_11

PinestampAllotments_EventScript_Lessons_14:
# 161 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_2
# 162 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GiveCabbageSeeds
# 163 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 164 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Lessons_Text_3
# 165 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 166 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 167 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_WATER
	goto PinestampAllotments_EventScript_Lessons_11

PinestampAllotments_EventScript_Lessons_15:
# 169 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_4
# 170 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_HARVEST
	goto PinestampAllotments_EventScript_Lessons_11

PinestampAllotments_EventScript_Lessons_16:
# 172 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_5
# 173 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_MIRACLE_SEED
# 174 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_MAKE
	goto PinestampAllotments_EventScript_Lessons_11

PinestampAllotments_EventScript_Lessons_19:
# 200 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_LessonHint
	return

PinestampAllotments_EventScript_Lessons_22:
# 178 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_7
# 179 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_HM01
	goto PinestampAllotments_EventScript_Lessons_21

PinestampAllotments_EventScript_Lessons_26:
# 205 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_11
	goto PinestampAllotments_EventScript_Lessons_24

PinestampAllotments_EventScript_Lessons_27:
# 207 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_12
	goto PinestampAllotments_EventScript_Lessons_24

PinestampAllotments_EventScript_Lessons_28:
# 209 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_13
	goto PinestampAllotments_EventScript_Lessons_24

PinestampAllotments_EventScript_Lessons_29:
# 211 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_14
	goto PinestampAllotments_EventScript_Lessons_24


PinestampAllotments_EventScript_NextLesson:
# 219 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_NextLesson
# 220 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 221 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_SOW, PinestampAllotments_EventScript_NextLesson_3
# 222 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_WATER, PinestampAllotments_EventScript_NextLesson_4
# 223 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_HARVEST, PinestampAllotments_EventScript_NextLesson_5
# 224 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_MAKE, PinestampAllotments_EventScript_NextLesson_6
# 225 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_SELL, PinestampAllotments_EventScript_NextLesson_7
PinestampAllotments_EventScript_NextLesson_1:
	return

PinestampAllotments_EventScript_NextLesson_3:
# 221 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_SOW
	goto PinestampAllotments_EventScript_NextLesson_1

PinestampAllotments_EventScript_NextLesson_4:
# 222 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_WATER
	goto PinestampAllotments_EventScript_NextLesson_1

PinestampAllotments_EventScript_NextLesson_5:
# 223 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_HARVEST
	goto PinestampAllotments_EventScript_NextLesson_1

PinestampAllotments_EventScript_NextLesson_6:
# 224 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_MAKE
	goto PinestampAllotments_EventScript_NextLesson_1

PinestampAllotments_EventScript_NextLesson_7:
# 225 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_SELL
	goto PinestampAllotments_EventScript_NextLesson_1


PinestampAllotments_EventScript_LessonHint:
# 232 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 233 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_SOW, PinestampAllotments_EventScript_LessonHint_3
# 235 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_WATER, PinestampAllotments_EventScript_LessonHint_4
# 237 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_HARVEST, PinestampAllotments_EventScript_LessonHint_5
# 239 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_MAKE, PinestampAllotments_EventScript_LessonHint_6
# 242 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_4
PinestampAllotments_EventScript_LessonHint_1:
	return

PinestampAllotments_EventScript_LessonHint_3:
# 234 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_0
	goto PinestampAllotments_EventScript_LessonHint_1

PinestampAllotments_EventScript_LessonHint_4:
# 236 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_1
	goto PinestampAllotments_EventScript_LessonHint_1

PinestampAllotments_EventScript_LessonHint_5:
# 238 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_2
	goto PinestampAllotments_EventScript_LessonHint_1

PinestampAllotments_EventScript_LessonHint_6:
# 240 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_3
	goto PinestampAllotments_EventScript_LessonHint_1


PinestampAllotments_EventScript_MetalCoat:
# 248 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MetalCoat_Text_0
# 249 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_METAL_COAT
# 250 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_MetalCoat_2
# 254 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_TookMetalCoat
# 255 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MetalCoat_Text_2
	return

PinestampAllotments_EventScript_MetalCoat_2:
# 251 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MetalCoat_Text_1
	return


PinestampAllotments_EventScript_AnotherMetalCoat:
# 261 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 17, 0
# 262 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AnotherMetalCoat_Text_0, MSGBOX_YESNO
# 263 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_AnotherMetalCoat_2
# 267 "data/maps/PinestampAllotments/scripts.pory"
	checkmoney 3000
# 268 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_AnotherMetalCoat_5
# 273 "data/maps/PinestampAllotments/scripts.pory"
	checkitemspace ITEM_METAL_COAT
# 274 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_AnotherMetalCoat_8
# 279 "data/maps/PinestampAllotments/scripts.pory"
	removemoney 3000
# 280 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 281 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 282 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AnotherMetalCoat_Text_3
# 283 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 284 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_METAL_COAT
	return

PinestampAllotments_EventScript_AnotherMetalCoat_2:
# 264 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_AnotherMetalCoat_5:
# 269 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 270 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AnotherMetalCoat_Text_1
	return

PinestampAllotments_EventScript_AnotherMetalCoat_8:
# 275 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 276 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AnotherMetalCoat_Text_2
	return


PinestampAllotments_EventScript_Improve:
# 291 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushUpgrades
# 292 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 293 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADES_NO_LAND, PinestampAllotments_EventScript_Improve_3
# 296 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADES_ALL_DONE, PinestampAllotments_EventScript_Improve_4
# 300 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 17, 0
# 301 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Improve_Text_2
# 302 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 303 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 304 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Improve_6
# 308 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 309 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 310 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SCARECROW, PinestampAllotments_EventScript_Improve_10
# 312 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SHED, PinestampAllotments_EventScript_Improve_11
# 314 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_COMPOST, PinestampAllotments_EventScript_Improve_12
# 316 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_BARN, PinestampAllotments_EventScript_Improve_13
# 318 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SPRINKLERS, PinestampAllotments_EventScript_Improve_14
# 320 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_GREENHOUSE, PinestampAllotments_EventScript_Improve_15
# 322 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_KITCHEN, PinestampAllotments_EventScript_Improve_16
# 324 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_EXTENSION, PinestampAllotments_EventScript_Improve_17
# 327 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_11, MSGBOX_YESNO
PinestampAllotments_EventScript_Improve_8:
# 329 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_Improve_20
# 334 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PayForUpgrade
# 335 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_BUY_NO_MONEY
	goto_if_eq PinestampAllotments_EventScript_Improve_23
# 340 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 341 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 342 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_14
# 343 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 344 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 345 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 346 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BuildUpgrade
# 347 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8004, ALLOTMENT_UPGRADE_TRACTOR
	goto_if_eq PinestampAllotments_EventScript_Improve_26
# 352 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_VITAL_THROW2
PinestampAllotments_EventScript_Improve_25:
# 354 "data/maps/PinestampAllotments/scripts.pory"
	delay 40
# 355 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 356 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 357 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SCARECROW, PinestampAllotments_EventScript_Improve_31
# 359 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SHED, PinestampAllotments_EventScript_Improve_32
# 361 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_COMPOST, PinestampAllotments_EventScript_Improve_33
# 363 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_BARN, PinestampAllotments_EventScript_Improve_34
# 365 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SPRINKLERS, PinestampAllotments_EventScript_Improve_35
# 367 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_GREENHOUSE, PinestampAllotments_EventScript_Improve_36
# 369 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_KITCHEN, PinestampAllotments_EventScript_Improve_37
# 371 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_EXTENSION, PinestampAllotments_EventScript_Improve_38
# 374 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_23
PinestampAllotments_EventScript_Improve_29:
	return

PinestampAllotments_EventScript_Improve_3:
# 294 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_0
	return

PinestampAllotments_EventScript_Improve_4:
# 297 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_1
	return

PinestampAllotments_EventScript_Improve_6:
# 305 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_Improve_10:
# 311 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_3, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_11:
# 313 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_4, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_12:
# 315 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_5, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_13:
# 317 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_6, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_14:
# 319 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_7, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_15:
# 321 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_8, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_16:
# 323 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_9, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_17:
# 325 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_10, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_20:
# 330 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 331 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_12
	return

PinestampAllotments_EventScript_Improve_23:
# 336 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 337 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_13
	return

PinestampAllotments_EventScript_Improve_26:
# 348 "data/maps/PinestampAllotments/scripts.pory"
	clearflag FLAG_TEMP_11
# 349 "data/maps/PinestampAllotments/scripts.pory"
	addobject LOCALID_PINESTAMP_TRACTOR
# 350 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_STRENGTH
	goto PinestampAllotments_EventScript_Improve_25

PinestampAllotments_EventScript_Improve_31:
# 358 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_15
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_32:
# 360 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_16
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_33:
# 362 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_17
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_34:
# 364 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_18
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_35:
# 366 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_19
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_36:
# 368 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_20
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_37:
# 370 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_21
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_38:
# 372 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_22
	goto PinestampAllotments_EventScript_Improve_29


PinestampAllotments_EventScript_LandHint:
# 380 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckNorthPath
# 381 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PATH_READY
	goto_if_eq PinestampAllotments_EventScript_LandHint_2
PinestampAllotments_EventScript_LandHint_1:
# 388 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetNextLand
# 389 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 390 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_BRUSH, PinestampAllotments_EventScript_LandHint_6
# 392 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_YARD, PinestampAllotments_EventScript_LandHint_7
# 394 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_LandHint_8
# 400 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_TREES, PinestampAllotments_EventScript_LandHint_9
# 402 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKFALL, PinestampAllotments_EventScript_LandHint_10
# 409 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetTerraces
# 410 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TERRACE_COUNT
	goto_if_eq PinestampAllotments_EventScript_LandHint_21
# 413 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_9
PinestampAllotments_EventScript_LandHint_4:
	return

PinestampAllotments_EventScript_LandHint_2:
# 382 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_0, MSGBOX_YESNO
# 383 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_LandHint_13
PinestampAllotments_EventScript_LandHint_12:
# 386 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_1
	goto PinestampAllotments_EventScript_LandHint_1

PinestampAllotments_EventScript_LandHint_6:
# 391 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_2
	goto PinestampAllotments_EventScript_LandHint_4

PinestampAllotments_EventScript_LandHint_7:
# 393 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_3
	goto PinestampAllotments_EventScript_LandHint_4

PinestampAllotments_EventScript_LandHint_8:
# 395 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_4
# 396 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HasMetalCoat
# 397 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_LandHint_16
	goto PinestampAllotments_EventScript_LandHint_4

PinestampAllotments_EventScript_LandHint_9:
# 401 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_5
	goto PinestampAllotments_EventScript_LandHint_4

PinestampAllotments_EventScript_LandHint_10:
# 403 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetFriendCount
# 404 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_RESIDENT_COUNT
	goto_if_ne PinestampAllotments_EventScript_LandHint_19
	goto PinestampAllotments_EventScript_LandHint_4

PinestampAllotments_EventScript_LandHint_13:
# 384 "data/maps/PinestampAllotments/scripts.pory"
	goto PinestampAllotments_EventScript_GatherEverybody
	goto PinestampAllotments_EventScript_LandHint_12

PinestampAllotments_EventScript_LandHint_15:
# 398 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_AnotherMetalCoat
	goto PinestampAllotments_EventScript_LandHint_4

PinestampAllotments_EventScript_LandHint_16:
	checkitem ITEM_METAL_COAT
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_LandHint_15
	goto PinestampAllotments_EventScript_LandHint_4

PinestampAllotments_EventScript_LandHint_19:
# 405 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_6
# 406 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_7
	goto PinestampAllotments_EventScript_LandHint_4

PinestampAllotments_EventScript_LandHint_21:
# 411 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_8
	goto PinestampAllotments_EventScript_LandHint_4


PinestampAllotments_EventScript_Neighbour::
# 425 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 426 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 427 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushNeighbourMenu
# 428 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_Neighbour_2:
# 429 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_GIFT
	goto_if_eq PinestampAllotments_EventScript_Neighbour_3
# 429 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_ORDER
	goto_if_eq PinestampAllotments_EventScript_Neighbour_3
# 429 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_FAVOUR
	goto_if_eq PinestampAllotments_EventScript_Neighbour_3
# 445 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HideHearts
	return

PinestampAllotments_EventScript_Neighbour_3:
# 430 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HideHearts
# 431 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_GIFT
	goto_if_eq PinestampAllotments_EventScript_Neighbour_10
# 433 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_FAVOUR
	goto_if_eq PinestampAllotments_EventScript_Neighbour_11
# 436 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Order
PinestampAllotments_EventScript_Neighbour_9:
# 438 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 439 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Neighbour_Text_0
# 440 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 441 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 442 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushNeighbourMenu
# 443 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_Neighbour_2

PinestampAllotments_EventScript_Neighbour_10:
# 432 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Gift
	goto PinestampAllotments_EventScript_Neighbour_9

PinestampAllotments_EventScript_Neighbour_11:
# 434 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Favour
	goto PinestampAllotments_EventScript_Neighbour_9


# 449 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_Heart:
# 450 "data/maps/PinestampAllotments/scripts.pory"
	emote_heart
	step_end

PinestampAllotments_EventScript_Gift:
# 454 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Gift_Text_0
# 455 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 456 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGifts
# 457 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 458 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Gift_2
# 461 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GiveGift
# 462 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 463 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_GIFT_FAVOURITE
	goto_if_eq PinestampAllotments_EventScript_Gift_5
# 486 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_GIFT_MADE
	goto_if_eq PinestampAllotments_EventScript_Gift_6
# 489 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_10
PinestampAllotments_EventScript_Gift_4:
	return

PinestampAllotments_EventScript_Gift_2:
	return

PinestampAllotments_EventScript_Gift_5:
# 464 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 465 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SUCCESS
# 466 "data/maps/PinestampAllotments/scripts.pory"
	applymovement VAR_LAST_TALKED, PinestampAllotments_Movement_Heart
# 467 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 468 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 469 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_Gift_11
# 471 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_Gift_12
# 473 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_Gift_13
# 475 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_Gift_14
# 477 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_Gift_15
# 479 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_Gift_16
# 481 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_Gift_17
# 484 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_8
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_6:
# 487 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_9
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_11:
# 470 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_1
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_12:
# 472 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_2
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_13:
# 474 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_3
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_14:
# 476 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_4
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_15:
# 478 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_5
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_16:
# 480 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_6
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_17:
# 482 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_7
	goto PinestampAllotments_EventScript_Gift_4


PinestampAllotments_EventScript_Order:
# 495 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckOrder
# 496 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_Order_2
# 500 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_1, MSGBOX_YESNO
# 501 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_Order_5
# 505 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BringOrder
# 506 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 507 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 508 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 509 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_3
# 510 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, 1
	goto_if_eq PinestampAllotments_EventScript_Order_8
# 512 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, 2
	goto_if_eq PinestampAllotments_EventScript_Order_9
PinestampAllotments_EventScript_Order_7:
# 515 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetOrdersFurniture
# 516 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Order_13
PinestampAllotments_EventScript_Order_12:
	return

PinestampAllotments_EventScript_Order_2:
# 497 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_0
	return

PinestampAllotments_EventScript_Order_5:
# 502 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_2
	return

PinestampAllotments_EventScript_Order_8:
# 511 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_4
	goto PinestampAllotments_EventScript_Order_7

PinestampAllotments_EventScript_Order_9:
# 513 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_5
	goto PinestampAllotments_EventScript_Order_7

PinestampAllotments_EventScript_Order_13:
# 517 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_6
# 518 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_GotFurniture
	goto PinestampAllotments_EventScript_Order_12


PinestampAllotments_EventScript_GotFurniture:
# 525 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 526 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_GotFurniture_Text_0
# 527 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 528 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 529 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_GotFurniture_Text_1
	return


PinestampAllotments_EventScript_FriendsFurniture:
# 535 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetFriendsFurniture
# 536 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_FriendsFurniture_2
# 539 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 540 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_FriendsFurniture_6
# 542 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_FriendsFurniture_7
# 544 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_FriendsFurniture_8
# 546 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_FriendsFurniture_9
# 548 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_FriendsFurniture_10
# 550 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_FriendsFurniture_11
# 552 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_FriendsFurniture_12
# 555 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_7
PinestampAllotments_EventScript_FriendsFurniture_4:
# 557 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_GotFurniture
	return

PinestampAllotments_EventScript_FriendsFurniture_2:
	return

PinestampAllotments_EventScript_FriendsFurniture_6:
# 541 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_0
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_7:
# 543 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_1
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_8:
# 545 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_2
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_9:
# 547 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_3
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_10:
# 549 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_4
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_11:
# 551 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_5
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_12:
# 553 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_6
	goto PinestampAllotments_EventScript_FriendsFurniture_4


PinestampAllotments_EventScript_PerkNews::
# 563 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_FriendsFurniture
# 564 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetPerkNews
PinestampAllotments_EventScript_PerkNews_2:
# 565 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PERK_NONE
	goto_if_ne PinestampAllotments_EventScript_PerkNews_3
	return

PinestampAllotments_EventScript_PerkNews_3:
# 566 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 567 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_PHONE, PinestampAllotments_EventScript_PerkNews_7
# 574 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_STAMPS, PinestampAllotments_EventScript_PerkNews_8
# 576 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_STAMPS_DOUBLE, PinestampAllotments_EventScript_PerkNews_9
# 578 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_HEIRLOOM, PinestampAllotments_EventScript_PerkNews_10
# 580 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_HEIRLOOM_ALL, PinestampAllotments_EventScript_PerkNews_11
# 582 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_TABLE, PinestampAllotments_EventScript_PerkNews_12
# 584 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_TOAST, PinestampAllotments_EventScript_PerkNews_13
# 586 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_HONEY, PinestampAllotments_EventScript_PerkNews_14
# 588 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_MILLER_SWAPS, PinestampAllotments_EventScript_PerkNews_15
# 590 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_MILLER_FLOUR, PinestampAllotments_EventScript_PerkNews_16
# 592 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_SEEDS, PinestampAllotments_EventScript_PerkNews_17
# 594 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_SEEDS_ALL, PinestampAllotments_EventScript_PerkNews_18
# 596 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_SEEDS_CHEAP, PinestampAllotments_EventScript_PerkNews_19
PinestampAllotments_EventScript_PerkNews_5:
# 599 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetPerkNews
	goto PinestampAllotments_EventScript_PerkNews_2

PinestampAllotments_EventScript_PerkNews_7:
# 568 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_0
# 569 "data/maps/PinestampAllotments/scripts.pory"
	setflag FLAG_PINESTAMP_SENG_PHONE
# 570 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_REGISTER_MATCH_CALL
# 571 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_PerkNews_Text_1
# 572 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 573 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_8:
# 575 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_2
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_9:
# 577 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_3
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_10:
# 579 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_4
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_11:
# 581 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_5
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_12:
# 583 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_6
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_13:
# 585 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_7
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_14:
# 587 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_8
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_15:
# 589 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_9
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_16:
# 591 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_10
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_17:
# 593 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_11
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_18:
# 595 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_12
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_19:
# 597 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_13
	goto PinestampAllotments_EventScript_PerkNews_5


PinestampAllotments_EventScript_TakeTreat::
# 606 "data/maps/PinestampAllotments/scripts.pory"
	giveitem VAR_0x8005
# 607 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_TakeTreat_2
PinestampAllotments_EventScript_TakeTreat_1:
	return

PinestampAllotments_EventScript_TakeTreat_2:
# 608 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_TookTreat
	goto PinestampAllotments_EventScript_TakeTreat_1


PinestampAllotments_EventScript_Swap:
# 615 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_0
# 616 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 617 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSwaps
# 618 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_Swap_2:
# 619 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_Swap_3
	return

PinestampAllotments_EventScript_Swap_3:
# 620 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 621 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_ITEM_ID, 1
# 622 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_SwapNeedsBerries
# 623 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Swap_6
PinestampAllotments_EventScript_Swap_5:
# 629 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_ITEM_ID, ITEM_NONE
	goto_if_eq PinestampAllotments_EventScript_Swap_9
# 632 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Swap
# 633 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 634 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_SWAP_DONE, PinestampAllotments_EventScript_Swap_13
# 637 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_SWAP_NOT_ENOUGH, PinestampAllotments_EventScript_Swap_14
# 640 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_5
PinestampAllotments_EventScript_Swap_8:
# 643 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 644 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSwaps
# 645 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_Swap_2

PinestampAllotments_EventScript_Swap_6:
# 624 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Swap_Text_1
# 625 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 626 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 627 "data/maps/PinestampAllotments/scripts.pory"
	special Bag_ChooseBerry
	goto PinestampAllotments_EventScript_Swap_5

PinestampAllotments_EventScript_Swap_9:
# 630 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_2
	goto PinestampAllotments_EventScript_Swap_8

PinestampAllotments_EventScript_Swap_13:
# 635 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 636 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_3
	goto PinestampAllotments_EventScript_Swap_8

PinestampAllotments_EventScript_Swap_14:
# 638 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_4
	goto PinestampAllotments_EventScript_Swap_8


PinestampAllotments_EventScript_TycoonTalk::
# 655 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetOpinion
# 656 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 657 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_OPINION_FIRST, PinestampAllotments_EventScript_TycoonTalk_3
# 665 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_OPINION_DIRE, PinestampAllotments_EventScript_TycoonTalk_4
# 667 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_OPINION_AFTER, PinestampAllotments_EventScript_TycoonTalk_5
PinestampAllotments_EventScript_TycoonTalk_1:
	return

PinestampAllotments_EventScript_TycoonTalk_3:
# 658 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampAllotments_EventScript_TycoonTalk_6
# 660 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_ENDED
	goto_if_eq PinestampAllotments_EventScript_TycoonTalk_7
# 663 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonRefused
	goto PinestampAllotments_EventScript_TycoonTalk_1

PinestampAllotments_EventScript_TycoonTalk_4:
# 666 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonDire
	goto PinestampAllotments_EventScript_TycoonTalk_1

PinestampAllotments_EventScript_TycoonTalk_5:
# 668 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonAfter
	goto PinestampAllotments_EventScript_TycoonTalk_1

PinestampAllotments_EventScript_TycoonTalk_6:
# 659 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonHurt
	goto PinestampAllotments_EventScript_TycoonTalk_1

PinestampAllotments_EventScript_TycoonTalk_7:
# 661 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonEnded
	goto PinestampAllotments_EventScript_TycoonTalk_1


PinestampAllotments_EventScript_TycoonRefused:
# 674 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 675 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_TycoonRefused_3
# 677 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_TycoonRefused_4
# 679 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_TycoonRefused_5
# 681 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_TycoonRefused_6
# 683 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_TycoonRefused_7
# 685 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_TycoonRefused_8
# 687 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_TycoonRefused_9
# 690 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_7
PinestampAllotments_EventScript_TycoonRefused_1:
	return

PinestampAllotments_EventScript_TycoonRefused_3:
# 676 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_0
	goto PinestampAllotments_EventScript_TycoonRefused_1

PinestampAllotments_EventScript_TycoonRefused_4:
# 678 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_1
	goto PinestampAllotments_EventScript_TycoonRefused_1

PinestampAllotments_EventScript_TycoonRefused_5:
# 680 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_2
	goto PinestampAllotments_EventScript_TycoonRefused_1

PinestampAllotments_EventScript_TycoonRefused_6:
# 682 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_3
	goto PinestampAllotments_EventScript_TycoonRefused_1

PinestampAllotments_EventScript_TycoonRefused_7:
# 684 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_4
	goto PinestampAllotments_EventScript_TycoonRefused_1

PinestampAllotments_EventScript_TycoonRefused_8:
# 686 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_5
	goto PinestampAllotments_EventScript_TycoonRefused_1

PinestampAllotments_EventScript_TycoonRefused_9:
# 688 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_6
	goto PinestampAllotments_EventScript_TycoonRefused_1


PinestampAllotments_EventScript_TycoonHurt:
# 696 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 697 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_TycoonHurt_3
# 699 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_TycoonHurt_4
# 701 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_TycoonHurt_5
# 703 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_TycoonHurt_6
# 705 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_TycoonHurt_7
# 707 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_TycoonHurt_8
# 709 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_TycoonHurt_9
# 712 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_7
PinestampAllotments_EventScript_TycoonHurt_1:
	return

PinestampAllotments_EventScript_TycoonHurt_3:
# 698 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_0
	goto PinestampAllotments_EventScript_TycoonHurt_1

PinestampAllotments_EventScript_TycoonHurt_4:
# 700 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_1
	goto PinestampAllotments_EventScript_TycoonHurt_1

PinestampAllotments_EventScript_TycoonHurt_5:
# 702 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_2
	goto PinestampAllotments_EventScript_TycoonHurt_1

PinestampAllotments_EventScript_TycoonHurt_6:
# 704 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_3
	goto PinestampAllotments_EventScript_TycoonHurt_1

PinestampAllotments_EventScript_TycoonHurt_7:
# 706 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_4
	goto PinestampAllotments_EventScript_TycoonHurt_1

PinestampAllotments_EventScript_TycoonHurt_8:
# 708 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_5
	goto PinestampAllotments_EventScript_TycoonHurt_1

PinestampAllotments_EventScript_TycoonHurt_9:
# 710 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_6
	goto PinestampAllotments_EventScript_TycoonHurt_1


PinestampAllotments_EventScript_TycoonEnded:
# 719 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckFavour
# 720 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 721 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_TycoonEnded_3
# 723 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_TycoonEnded_4
# 725 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_TycoonEnded_5
# 727 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_TycoonEnded_6
# 729 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_TycoonEnded_7
# 731 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_TycoonEnded_8
# 733 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_TycoonEnded_9
# 736 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_7
PinestampAllotments_EventScript_TycoonEnded_1:
	return

PinestampAllotments_EventScript_TycoonEnded_3:
# 722 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_0
	goto PinestampAllotments_EventScript_TycoonEnded_1

PinestampAllotments_EventScript_TycoonEnded_4:
# 724 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_1
	goto PinestampAllotments_EventScript_TycoonEnded_1

PinestampAllotments_EventScript_TycoonEnded_5:
# 726 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_2
	goto PinestampAllotments_EventScript_TycoonEnded_1

PinestampAllotments_EventScript_TycoonEnded_6:
# 728 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_3
	goto PinestampAllotments_EventScript_TycoonEnded_1

PinestampAllotments_EventScript_TycoonEnded_7:
# 730 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_4
	goto PinestampAllotments_EventScript_TycoonEnded_1

PinestampAllotments_EventScript_TycoonEnded_8:
# 732 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_5
	goto PinestampAllotments_EventScript_TycoonEnded_1

PinestampAllotments_EventScript_TycoonEnded_9:
# 734 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_6
	goto PinestampAllotments_EventScript_TycoonEnded_1


PinestampAllotments_EventScript_TycoonDire:
# 742 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 743 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_TycoonDire_3
# 745 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_TycoonDire_4
# 747 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_TycoonDire_5
# 749 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_TycoonDire_6
# 751 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_TycoonDire_7
# 758 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_TycoonDire_8
# 760 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_TycoonDire_9
# 763 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_8
PinestampAllotments_EventScript_TycoonDire_1:
	return

PinestampAllotments_EventScript_TycoonDire_3:
# 744 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_0
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_4:
# 746 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_1
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_5:
# 748 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_2
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_6:
# 750 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_3
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_7:
# 752 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_4
# 753 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_BAKERY
# 754 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetStake
# 755 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STAKE_CO_OWNER
	goto_if_eq PinestampAllotments_EventScript_TycoonDire_11
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_8:
# 759 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_6
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_9:
# 761 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_7
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_11:
# 756 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_5
	goto PinestampAllotments_EventScript_TycoonDire_1


PinestampAllotments_EventScript_TycoonAfter:
# 769 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 770 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_TycoonAfter_3
# 772 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_TycoonAfter_4
# 774 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_TycoonAfter_5
# 776 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_TycoonAfter_6
# 778 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_TycoonAfter_7
# 780 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_TycoonAfter_8
# 782 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_TycoonAfter_9
# 785 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_7
PinestampAllotments_EventScript_TycoonAfter_1:
	return

PinestampAllotments_EventScript_TycoonAfter_3:
# 771 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_0
	goto PinestampAllotments_EventScript_TycoonAfter_1

PinestampAllotments_EventScript_TycoonAfter_4:
# 773 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_1
	goto PinestampAllotments_EventScript_TycoonAfter_1

PinestampAllotments_EventScript_TycoonAfter_5:
# 775 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_2
	goto PinestampAllotments_EventScript_TycoonAfter_1

PinestampAllotments_EventScript_TycoonAfter_6:
# 777 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_3
	goto PinestampAllotments_EventScript_TycoonAfter_1

PinestampAllotments_EventScript_TycoonAfter_7:
# 779 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_4
	goto PinestampAllotments_EventScript_TycoonAfter_1

PinestampAllotments_EventScript_TycoonAfter_8:
# 781 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_5
	goto PinestampAllotments_EventScript_TycoonAfter_1

PinestampAllotments_EventScript_TycoonAfter_9:
# 783 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_6
	goto PinestampAllotments_EventScript_TycoonAfter_1


PinestampAllotments_EventScript_Favour:
# 792 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckFavour
# 793 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_Favour_2
# 797 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_1, MSGBOX_YESNO
# 798 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_Favour_5
# 802 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BringFavour
# 803 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 804 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 805 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_3
# 806 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 807 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_Favour_9
# 809 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_Favour_10
# 812 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_6
PinestampAllotments_EventScript_Favour_7:
	return

PinestampAllotments_EventScript_Favour_2:
# 794 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_0
	return

PinestampAllotments_EventScript_Favour_5:
# 799 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_2
	return

PinestampAllotments_EventScript_Favour_9:
# 808 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_4
	goto PinestampAllotments_EventScript_Favour_7

PinestampAllotments_EventScript_Favour_10:
# 810 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_5
	goto PinestampAllotments_EventScript_Favour_7


PinestampAllotments_EventScript_SengsAdvice:
# 819 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckNextStep
# 820 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_READY
	goto_if_eq PinestampAllotments_EventScript_SengsAdvice_2
PinestampAllotments_EventScript_SengsAdvice_1:
# 824 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 825 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STEP_FIND_OUT, PinestampAllotments_EventScript_SengsAdvice_6
# 832 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STEP_AIRPORT, PinestampAllotments_EventScript_SengsAdvice_7
# 834 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STEP_CONTRACT, PinestampAllotments_EventScript_SengsAdvice_8
# 836 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STEP_FAVOURS, PinestampAllotments_EventScript_SengsAdvice_9
# 838 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STEP_CO_OP, PinestampAllotments_EventScript_SengsAdvice_10
# 846 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_7
PinestampAllotments_EventScript_SengsAdvice_4:
	return

PinestampAllotments_EventScript_SengsAdvice_2:
# 821 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PlanCoOp
# 822 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckNextStep
	goto PinestampAllotments_EventScript_SengsAdvice_1

PinestampAllotments_EventScript_SengsAdvice_6:
# 826 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetTycoon
# 827 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampAllotments_EventScript_SengsAdvice_12
# 830 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_1
	goto PinestampAllotments_EventScript_SengsAdvice_4

PinestampAllotments_EventScript_SengsAdvice_7:
# 833 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_2
	goto PinestampAllotments_EventScript_SengsAdvice_4

PinestampAllotments_EventScript_SengsAdvice_8:
# 835 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_3
	goto PinestampAllotments_EventScript_SengsAdvice_4

PinestampAllotments_EventScript_SengsAdvice_9:
# 837 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_4
	goto PinestampAllotments_EventScript_SengsAdvice_4

PinestampAllotments_EventScript_SengsAdvice_10:
# 839 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetOutsold
# 840 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_SengsAdvice_15
# 843 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_6
	goto PinestampAllotments_EventScript_SengsAdvice_4

PinestampAllotments_EventScript_SengsAdvice_12:
# 828 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_0
	goto PinestampAllotments_EventScript_SengsAdvice_4

PinestampAllotments_EventScript_SengsAdvice_15:
# 841 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_5
	goto PinestampAllotments_EventScript_SengsAdvice_4


PinestampAllotments_EventScript_PlanCoOp:
# 852 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PlanCoOp_Text_0
# 853 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PlanCoOp_Text_1
# 854 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PlanCoOp_Text_2, MSGBOX_YESNO
# 855 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_PlanCoOp_2
# 859 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_AgreeCoOp
# 860 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckCoOp
# 861 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PlanCoOp_Text_4
	return

PinestampAllotments_EventScript_PlanCoOp_2:
# 856 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PlanCoOp_Text_3
	return


PinestampAllotments_EventScript_LeftBehind:
# 867 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetTycoon
# 868 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_OVER
	goto_if_eq PinestampAllotments_EventScript_LeftBehind_3
PinestampAllotments_EventScript_LeftBehind_1:
	return

PinestampAllotments_EventScript_LeftBehind_2:
# 869 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LeftBehind_Text_0
# 870 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_CARD_KEY
	goto PinestampAllotments_EventScript_LeftBehind_1

PinestampAllotments_EventScript_LeftBehind_3:
	checkitem ITEM_CARD_KEY
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_LeftBehind_2
	goto PinestampAllotments_EventScript_LeftBehind_1


PinestampAllotments_EventScript_MakeThings::
# 880 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CollectJob
PinestampAllotments_EventScript_MakeThings_2:
# 881 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_JOB_COLLECTED
	goto_if_eq PinestampAllotments_EventScript_MakeThings_3
# 890 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_JOB_NO_ROOM
	goto_if_eq PinestampAllotments_EventScript_MakeThings_6
PinestampAllotments_EventScript_MakeThings_5:
# 897 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_MakeThings_Text_4
# 898 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 899 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushRecipes
# 900 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 901 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 902 "data/maps/PinestampAllotments/scripts.pory"
	case MULTI_B_PRESSED, PinestampAllotments_EventScript_MakeThings_14
# 904 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TABLE_JOBS, PinestampAllotments_EventScript_MakeThings_15
# 909 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TABLE_MIX, PinestampAllotments_EventScript_MakeThings_16
# 912 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 913 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_MakeOne
PinestampAllotments_EventScript_MakeThings_12:
# 915 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
	return

PinestampAllotments_EventScript_MakeThings_3:
# 882 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SUCCESS
# 883 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq PinestampAllotments_EventScript_MakeThings_9
# 886 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeThings_Text_1
PinestampAllotments_EventScript_MakeThings_8:
# 888 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CollectJob
	goto PinestampAllotments_EventScript_MakeThings_2

PinestampAllotments_EventScript_MakeThings_6:
# 891 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq PinestampAllotments_EventScript_MakeThings_18
# 894 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeThings_Text_3
	goto PinestampAllotments_EventScript_MakeThings_5

PinestampAllotments_EventScript_MakeThings_9:
# 884 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeThings_Text_0
	goto PinestampAllotments_EventScript_MakeThings_8

PinestampAllotments_EventScript_MakeThings_14:
# 903 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
	goto PinestampAllotments_EventScript_MakeThings_12

PinestampAllotments_EventScript_MakeThings_15:
# 905 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_MakeThings_Text_5
# 906 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 907 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushJobs
# 908 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_MakeThings_12

PinestampAllotments_EventScript_MakeThings_16:
# 910 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Mix
	goto PinestampAllotments_EventScript_MakeThings_12

PinestampAllotments_EventScript_MakeThings_18:
# 892 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeThings_Text_2
	goto PinestampAllotments_EventScript_MakeThings_5


PinestampAllotments_EventScript_MakeOne:
# 921 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckRecipe
# 922 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 923 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MAKE_MISSING, PinestampAllotments_EventScript_MakeOne_3
# 931 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MAKE_BUSY, PinestampAllotments_EventScript_MakeOne_4
# 935 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_RecipeNeedsBerries
# 936 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_MakeOne_6
# 951 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_MakeOne_Text_6
PinestampAllotments_EventScript_MakeOne_5:
# 953 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 954 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushJobAmounts
# 955 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 956 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_MakeOne_14
# 959 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_MakeGoods
# 960 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SUCCESS
# 961 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeOne_Text_7
	return

PinestampAllotments_EventScript_MakeOne_3:
# 924 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_RecipeNeedsBerries
# 925 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_MakeOne_10
# 928 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeOne_Text_1
PinestampAllotments_EventScript_MakeOne_9:
	return

PinestampAllotments_EventScript_MakeOne_4:
# 932 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeOne_Text_2
	return

PinestampAllotments_EventScript_MakeOne_6:
# 937 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeOne_Text_3
# 938 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 939 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 940 "data/maps/PinestampAllotments/scripts.pory"
	special Bag_ChooseBerry
# 941 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_ITEM_ID, ITEM_NONE
	goto_if_eq PinestampAllotments_EventScript_MakeOne_17
# 944 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ChooseBerry
# 945 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_MakeOne_20
# 949 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_MakeOne_Text_5
	goto PinestampAllotments_EventScript_MakeOne_5

PinestampAllotments_EventScript_MakeOne_10:
# 926 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeOne_Text_0
	goto PinestampAllotments_EventScript_MakeOne_9

PinestampAllotments_EventScript_MakeOne_14:
	return

PinestampAllotments_EventScript_MakeOne_17:
	return

PinestampAllotments_EventScript_MakeOne_20:
# 946 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeOne_Text_4
	return


PinestampAllotments_EventScript_Mix:
# 967 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_StartMix
# 968 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_Mix_2
# 972 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Mix_Text_1
# 973 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 974 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushMix
# 975 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 976 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Mix_5
# 979 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_AddToMix
PinestampAllotments_EventScript_Mix_8:
# 980 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Mix_9
# 990 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_3
# 991 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Mix
# 992 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 993 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MIX_LEARNT, PinestampAllotments_EventScript_Mix_13
# 1006 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MIX_KNOWN, PinestampAllotments_EventScript_Mix_14
# 1008 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MIX_CLOSE, PinestampAllotments_EventScript_Mix_15
# 1011 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_10
PinestampAllotments_EventScript_Mix_11:
	return

PinestampAllotments_EventScript_Mix_2:
# 969 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_0
	return

PinestampAllotments_EventScript_Mix_5:
	return

PinestampAllotments_EventScript_Mix_9:
# 981 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Mix_Text_2
# 982 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 983 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushMix
# 984 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 985 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Mix_18
# 988 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_AddToMix
	goto PinestampAllotments_EventScript_Mix_8

PinestampAllotments_EventScript_Mix_13:
# 994 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 995 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_TMHM
# 996 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Mix_Text_4
# 997 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 998 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 999 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, ALLOTMENT_MIX_AT_HOME
	goto_if_eq PinestampAllotments_EventScript_Mix_20
# 1001 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, ALLOTMENT_MIX_AT_A_STALL
	goto_if_eq PinestampAllotments_EventScript_Mix_21
# 1004 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_7
	goto PinestampAllotments_EventScript_Mix_11

PinestampAllotments_EventScript_Mix_14:
# 1007 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_8
	goto PinestampAllotments_EventScript_Mix_11

PinestampAllotments_EventScript_Mix_15:
# 1009 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_9
	goto PinestampAllotments_EventScript_Mix_11

PinestampAllotments_EventScript_Mix_18:
	return

PinestampAllotments_EventScript_Mix_20:
# 1000 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_5
	goto PinestampAllotments_EventScript_Mix_11

PinestampAllotments_EventScript_Mix_21:
# 1002 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_6
	goto PinestampAllotments_EventScript_Mix_11


PinestampAllotments_EventScript_StallNews::
# 1020 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CollectCut
# 1021 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_StallNews_2
PinestampAllotments_EventScript_StallNews_1:
# 1025 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_LearnFromStall
# 1026 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_StallNews_5
PinestampAllotments_EventScript_StallNews_4:
PinestampAllotments_EventScript_StallNews_8:
# 1038 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_StallNews_9
	return

PinestampAllotments_EventScript_StallNews_2:
# 1022 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 1023 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_0
	goto PinestampAllotments_EventScript_StallNews_1

PinestampAllotments_EventScript_StallNews_5:
# 1027 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1028 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_BAKERY, PinestampAllotments_EventScript_StallNews_12
# 1030 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_HONEY, PinestampAllotments_EventScript_StallNews_13
# 1032 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_KUEH, PinestampAllotments_EventScript_StallNews_14
# 1035 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_4
	goto PinestampAllotments_EventScript_StallNews_4

PinestampAllotments_EventScript_StallNews_9:
# 1039 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1040 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_TMHM
# 1041 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_StallNews_Text_5
# 1042 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 1043 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1044 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 1045 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_LearnFromStall
	goto PinestampAllotments_EventScript_StallNews_8

PinestampAllotments_EventScript_StallNews_12:
# 1029 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_1
	goto PinestampAllotments_EventScript_StallNews_4

PinestampAllotments_EventScript_StallNews_13:
# 1031 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_2
	goto PinestampAllotments_EventScript_StallNews_4

PinestampAllotments_EventScript_StallNews_14:
# 1033 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_3
	goto PinestampAllotments_EventScript_StallNews_4


PinestampAllotments_EventScript_Stake::
# 1052 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 17, 0
# 1053 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetStake
# 1054 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1055 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, ALLOTMENT_STAKE_NONE
	goto_if_eq PinestampAllotments_EventScript_Stake_2
# 1072 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1073 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_BAKERY, PinestampAllotments_EventScript_Stake_16
# 1075 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_HONEY, PinestampAllotments_EventScript_Stake_17
# 1077 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_KUEH, PinestampAllotments_EventScript_Stake_18
# 1080 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_10
PinestampAllotments_EventScript_Stake_14:
# 1082 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_11, MSGBOX_YESNO
PinestampAllotments_EventScript_Stake_1:
# 1084 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_Stake_6
# 1089 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BuyStake
# 1090 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_BUY_NO_MONEY
	goto_if_eq PinestampAllotments_EventScript_Stake_21
# 1095 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 1096 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 1097 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1098 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1099 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, ALLOTMENT_STAKE_NONE
	goto_if_eq PinestampAllotments_EventScript_Stake_27
# 1102 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Stake_Text_15
PinestampAllotments_EventScript_Stake_26:
# 1104 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 1105 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1106 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 1107 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 1108 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
	return

PinestampAllotments_EventScript_Stake_2:
# 1056 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1057 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_BAKERY, PinestampAllotments_EventScript_Stake_10
# 1059 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_HONEY, PinestampAllotments_EventScript_Stake_11
# 1061 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_KUEH, PinestampAllotments_EventScript_Stake_12
# 1064 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_3
PinestampAllotments_EventScript_Stake_8:
# 1066 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_4
# 1067 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8004, ALLOTMENT_STALL_GREENGROCER
	goto_if_eq PinestampAllotments_EventScript_Stake_24
PinestampAllotments_EventScript_Stake_23:
# 1070 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_6, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Stake_1

PinestampAllotments_EventScript_Stake_6:
# 1085 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 1086 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_12
	return

PinestampAllotments_EventScript_Stake_10:
# 1058 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_0
	goto PinestampAllotments_EventScript_Stake_8

PinestampAllotments_EventScript_Stake_11:
# 1060 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_1
	goto PinestampAllotments_EventScript_Stake_8

PinestampAllotments_EventScript_Stake_12:
# 1062 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_2
	goto PinestampAllotments_EventScript_Stake_8

PinestampAllotments_EventScript_Stake_16:
# 1074 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_7
	goto PinestampAllotments_EventScript_Stake_14

PinestampAllotments_EventScript_Stake_17:
# 1076 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_8
	goto PinestampAllotments_EventScript_Stake_14

PinestampAllotments_EventScript_Stake_18:
# 1078 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_9
	goto PinestampAllotments_EventScript_Stake_14

PinestampAllotments_EventScript_Stake_21:
# 1091 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 1092 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_13
	return

PinestampAllotments_EventScript_Stake_24:
# 1068 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_5
	goto PinestampAllotments_EventScript_Stake_23

PinestampAllotments_EventScript_Stake_27:
# 1100 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Stake_Text_14
	goto PinestampAllotments_EventScript_Stake_26


PinestampAllotments_EventScript_Stall::
# 1115 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1116 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushStallMenu
# 1117 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1118 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
	return


PinestampAllotments_EventScript_StallBusiness::
# 1124 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1125 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_KITCHEN, PinestampAllotments_EventScript_StallBusiness_3
# 1129 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_STAKE, PinestampAllotments_EventScript_StallBusiness_4
PinestampAllotments_EventScript_StallBusiness_1:
	return

PinestampAllotments_EventScript_StallBusiness_3:
# 1126 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8006, ALLOTMENT_MAKER_KITCHEN
# 1127 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_MakeThings
# 1128 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_RESULT, MULTI_B_PRESSED
	goto PinestampAllotments_EventScript_StallBusiness_1

PinestampAllotments_EventScript_StallBusiness_4:
# 1130 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Stake
# 1131 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_RESULT, MULTI_B_PRESSED
	goto PinestampAllotments_EventScript_StallBusiness_1


PinestampAllotments_EventScript_Grind:
# 1139 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGrindAmounts
# 1140 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Grind_2
# 1144 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Grind_Text_1
# 1145 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1146 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1147 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Grind_5
# 1150 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GrindWheat
# 1151 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_SWAP_NO_ROOM
	goto_if_eq PinestampAllotments_EventScript_Grind_8
# 1155 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_ROCK_THROW
# 1156 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Grind_Text_3
	return

PinestampAllotments_EventScript_Grind_2:
# 1141 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Grind_Text_0
	return

PinestampAllotments_EventScript_Grind_5:
	return

PinestampAllotments_EventScript_Grind_8:
# 1152 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Grind_Text_2
	return


PinestampAllotments_EventScript_Miller::
# 1161 "data/maps/PinestampAllotments/scripts.pory"
	lock
# 1162 "data/maps/PinestampAllotments/scripts.pory"
	faceplayer
# 1163 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1164 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Miller_2
# 1169 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_MILLER
# 1170 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Chat
# 1171 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 1172 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 1173 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 1174 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8009
# 1175 "data/maps/PinestampAllotments/scripts.pory"
	case 0, PinestampAllotments_EventScript_Miller_6
# 1176 "data/maps/PinestampAllotments/scripts.pory"
	case 1, PinestampAllotments_EventScript_Miller_7
# 1177 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Miller_Text_3
PinestampAllotments_EventScript_Miller_4:
# 1179 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 1180 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1181 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_SWAP, PinestampAllotments_EventScript_Miller_11
# 1183 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_GRIND, PinestampAllotments_EventScript_Miller_12
PinestampAllotments_EventScript_Miller_9:
# 1186 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Miller_Text_4
# 1187 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Miller_2:
# 1165 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Miller_Text_0
# 1166 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Miller_6:
# 1175 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Miller_Text_1
	goto PinestampAllotments_EventScript_Miller_4

PinestampAllotments_EventScript_Miller_7:
# 1176 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Miller_Text_2
	goto PinestampAllotments_EventScript_Miller_4

PinestampAllotments_EventScript_Miller_11:
# 1182 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Swap
	goto PinestampAllotments_EventScript_Miller_9

PinestampAllotments_EventScript_Miller_12:
# 1184 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Grind
	goto PinestampAllotments_EventScript_Miller_9


PinestampAllotments_EventScript_SeedMerchant::
# 1192 "data/maps/PinestampAllotments/scripts.pory"
	lock
# 1193 "data/maps/PinestampAllotments/scripts.pory"
	faceplayer
# 1194 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1195 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_SeedMerchant_2
# 1200 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_MERCHANT
# 1201 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Chat
# 1202 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 1203 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 1204 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 1205 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8009
# 1206 "data/maps/PinestampAllotments/scripts.pory"
	case 0, PinestampAllotments_EventScript_SeedMerchant_6
# 1207 "data/maps/PinestampAllotments/scripts.pory"
	case 1, PinestampAllotments_EventScript_SeedMerchant_7
# 1208 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedMerchant_Text_3
PinestampAllotments_EventScript_SeedMerchant_4:
# 1210 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 1211 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1212 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampAllotments_EventScript_SeedMerchant_11
# 1217 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampAllotments_EventScript_SeedMerchant_12
# 1226 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_SWAP, PinestampAllotments_EventScript_SeedMerchant_13
PinestampAllotments_EventScript_SeedMerchant_9:
# 1229 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SeedMerchant_Text_7
# 1230 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_SeedMerchant_2:
# 1196 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SeedMerchant_Text_0
# 1197 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_SeedMerchant_6:
# 1206 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedMerchant_Text_1
	goto PinestampAllotments_EventScript_SeedMerchant_4

PinestampAllotments_EventScript_SeedMerchant_7:
# 1207 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedMerchant_Text_2
	goto PinestampAllotments_EventScript_SeedMerchant_4

PinestampAllotments_EventScript_SeedMerchant_11:
# 1213 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_MERCHANT
# 1214 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 0, 0
# 1215 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedMerchant_Text_4
# 1216 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SeedShop
	goto PinestampAllotments_EventScript_SeedMerchant_9

PinestampAllotments_EventScript_SeedMerchant_12:
# 1218 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_MERCHANT
# 1219 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 1220 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_SeedMerchant_14
# 1223 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SeedMerchant_Text_6
# 1224 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampAllotments_EventScript_SeedMerchant_9

PinestampAllotments_EventScript_SeedMerchant_13:
# 1227 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Swap
	goto PinestampAllotments_EventScript_SeedMerchant_9

PinestampAllotments_EventScript_SeedMerchant_14:
# 1221 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SeedMerchant_Text_5
	goto PinestampAllotments_EventScript_SeedMerchant_9


PinestampAllotments_EventScript_Combee::
# 1236 "data/maps/PinestampAllotments/scripts.pory"
	lock
# 1237 "data/maps/PinestampAllotments/scripts.pory"
	faceplayer
# 1238 "data/maps/PinestampAllotments/scripts.pory"
	waitse
# 1239 "data/maps/PinestampAllotments/scripts.pory"
	playmoncry SPECIES_COMBEE, CRY_MODE_NORMAL
# 1240 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Combee_Text_0
# 1241 "data/maps/PinestampAllotments/scripts.pory"
	waitmoncry
# 1242 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1243 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 1244 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_PERK_HONEY
# 1245 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckTreat
# 1246 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Combee_2
# 1251 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Combee_Text_2
PinestampAllotments_EventScript_Combee_1:
# 1253 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1254 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Combee_2:
# 1247 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Combee_Text_1
# 1248 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8005, ITEM_HONEY
# 1249 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TakeTreat
	goto PinestampAllotments_EventScript_Combee_1


PinestampAllotments_EventScript_SeedShop::
# 1262 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1263 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSeedShop
# 1264 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 14, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_SeedShop_2:
# 1265 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_SeedShop_3
# 1281 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_SeedShop_3:
# 1266 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BuySeeds
# 1267 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1268 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_BUY_DONE, PinestampAllotments_EventScript_SeedShop_7
# 1272 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_BUY_NO_MONEY, PinestampAllotments_EventScript_SeedShop_8
# 1275 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedShop_Text_2
PinestampAllotments_EventScript_SeedShop_5:
# 1277 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1278 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSeedShop
# 1279 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 14, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_SeedShop_2

PinestampAllotments_EventScript_SeedShop_7:
# 1269 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 1270 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 1271 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedShop_Text_0
	goto PinestampAllotments_EventScript_SeedShop_5

PinestampAllotments_EventScript_SeedShop_8:
# 1273 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedShop_Text_1
	goto PinestampAllotments_EventScript_SeedShop_5


PinestampAllotments_EventScript_FurnitureShop::
# 1287 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1288 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushFurniture
# 1289 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 12, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_FurnitureShop_2:
# 1290 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_FurnitureShop_3
# 1306 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_FurnitureShop_3:
# 1291 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BuyFurniture
# 1292 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1293 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_BUY_DONE, PinestampAllotments_EventScript_FurnitureShop_7
# 1297 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_BUY_NO_MONEY, PinestampAllotments_EventScript_FurnitureShop_8
# 1300 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_FurnitureShop_Text_2
PinestampAllotments_EventScript_FurnitureShop_5:
# 1302 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1303 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushFurniture
# 1304 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 12, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_FurnitureShop_2

PinestampAllotments_EventScript_FurnitureShop_7:
# 1294 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 1295 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 1296 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_FurnitureShop_Text_0
	goto PinestampAllotments_EventScript_FurnitureShop_5

PinestampAllotments_EventScript_FurnitureShop_8:
# 1298 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_FurnitureShop_Text_1
	goto PinestampAllotments_EventScript_FurnitureShop_5


PinestampAllotments_EventScript_SellGoods::
# 1313 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 0, 0
PinestampAllotments_EventScript_SellGoods_2:
# 1314 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampAllotments_EventScript_SellGoods_3
PinestampAllotments_EventScript_SellGoods_1:
# 1347 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_SellGoods_3:
# 1315 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SellGoods_Text_0
# 1316 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1317 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGoodsToSell
# 1318 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 12, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1319 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_SellGoods_6
# 1322 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1323 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_SELL_EVERYTHING
	goto_if_eq PinestampAllotments_EventScript_SellGoods_9
# 1326 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_HowMany
PinestampAllotments_EventScript_SellGoods_8:
# 1328 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampAllotments_EventScript_SellGoods_14
PinestampAllotments_EventScript_SellGoods_12:
# 1345 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CountGoodsToSell
	goto PinestampAllotments_EventScript_SellGoods_2

PinestampAllotments_EventScript_SellGoods_6:
	goto PinestampAllotments_EventScript_SellGoods_1

PinestampAllotments_EventScript_SellGoods_9:
# 1324 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SellGoods_Text_1, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_SellGoods_8

PinestampAllotments_EventScript_SellGoods_13:
# 1329 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_SellGoods
# 1330 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 1331 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 1332 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SellGoods_Text_2
# 1333 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8004, ALLOTMENT_BUYER_MERCHANT
	goto_if_ne PinestampAllotments_EventScript_SellGoods_17
	goto PinestampAllotments_EventScript_SellGoods_12

PinestampAllotments_EventScript_SellGoods_14:
# 1328 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_SellGoods_13
	goto PinestampAllotments_EventScript_SellGoods_12

PinestampAllotments_EventScript_SellGoods_17:
# 1334 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckOutsold
# 1335 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_SellGoods_19
	goto PinestampAllotments_EventScript_SellGoods_12

PinestampAllotments_EventScript_SellGoods_19:
# 1336 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1337 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1338 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SellGoods_Text_3
# 1339 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 1340 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1341 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SellGoods_Text_4
	goto PinestampAllotments_EventScript_SellGoods_12


PinestampAllotments_EventScript_HowMany:
# 1352 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetMood
# 1353 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1354 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MOOD_WANTED, PinestampAllotments_EventScript_HowMany_3
# 1356 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MOOD_GLUT, PinestampAllotments_EventScript_HowMany_4
# 1358 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MOOD_ENOUGH, PinestampAllotments_EventScript_HowMany_5
# 1361 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_HowMany_Text_3
PinestampAllotments_EventScript_HowMany_1:
# 1363 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1364 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushAmounts
# 1365 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 16, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	return

PinestampAllotments_EventScript_HowMany_3:
# 1355 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_HowMany_Text_0
	goto PinestampAllotments_EventScript_HowMany_1

PinestampAllotments_EventScript_HowMany_4:
# 1357 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_HowMany_Text_1
	goto PinestampAllotments_EventScript_HowMany_1

PinestampAllotments_EventScript_HowMany_5:
# 1359 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_HowMany_Text_2
	goto PinestampAllotments_EventScript_HowMany_1


PinestampAllotments_EventScript_Plot::
# 1372 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1373 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckPlot
# 1374 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1375 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_NOT_YOURS, PinestampAllotments_EventScript_Plot_3
# 1377 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_NO_SEEDS, PinestampAllotments_EventScript_Plot_4
# 1379 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_BARE, PinestampAllotments_EventScript_Plot_5
# 1381 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_DRY, PinestampAllotments_EventScript_Plot_6
# 1384 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_WET, PinestampAllotments_EventScript_Plot_7
# 1388 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_RIPE, PinestampAllotments_EventScript_Plot_8
# 1410 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_8
PinestampAllotments_EventScript_Plot_1:
# 1412 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1413 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Plot_3:
# 1376 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_0
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_4:
# 1378 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_1
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_5:
# 1380 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Sow
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_6:
# 1382 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TimeLeft
# 1383 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferWater
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_7:
# 1385 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TimeLeft
# 1386 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_2
# 1387 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferMulch
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_8:
# 1389 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8007, FALSE
# 1390 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CanUseTractor
# 1391 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Plot_11
PinestampAllotments_EventScript_Plot_10:
# 1395 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HarvestPlot
# 1396 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SUCCESS
# 1397 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1398 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq PinestampAllotments_EventScript_Plot_14
# 1400 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, TRUE
	goto_if_eq PinestampAllotments_EventScript_Plot_15
# 1403 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_6
PinestampAllotments_EventScript_Plot_13:
# 1405 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampAllotments_EventScript_Plot_20
PinestampAllotments_EventScript_Plot_19:
# 1408 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Extras
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_11:
# 1392 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_3, MSGBOX_YESNO
# 1393 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
	goto PinestampAllotments_EventScript_Plot_10

PinestampAllotments_EventScript_Plot_14:
# 1399 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_4
	goto PinestampAllotments_EventScript_Plot_13

PinestampAllotments_EventScript_Plot_15:
# 1401 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_5
	goto PinestampAllotments_EventScript_Plot_13

PinestampAllotments_EventScript_Plot_20:
# 1406 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_7
	goto PinestampAllotments_EventScript_Plot_19


PinestampAllotments_EventScript_TimeLeft:
# 1418 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, 1
	goto_if_le PinestampAllotments_EventScript_TimeLeft_2
# 1421 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TimeLeft_Text_1
PinestampAllotments_EventScript_TimeLeft_1:
# 1423 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetPlotMulch
# 1424 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_TimeLeft_6
PinestampAllotments_EventScript_TimeLeft_5:
	return

PinestampAllotments_EventScript_TimeLeft_2:
# 1419 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TimeLeft_Text_0
	goto PinestampAllotments_EventScript_TimeLeft_1

PinestampAllotments_EventScript_TimeLeft_6:
# 1425 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TimeLeft_Text_2
	goto PinestampAllotments_EventScript_TimeLeft_5


PinestampAllotments_EventScript_OfferMulch:
# 1432 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckMulch
# 1433 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_OfferMulch_2
# 1436 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferMulch_Text_0, MSGBOX_YESNO
# 1437 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_OfferMulch_5
# 1440 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_OfferMulch_Text_1
# 1441 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1442 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushMulches
# 1443 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1444 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_OfferMulch_8
# 1447 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1448 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SpreadMulch
	return

PinestampAllotments_EventScript_OfferMulch_2:
	return

PinestampAllotments_EventScript_OfferMulch_5:
	return

PinestampAllotments_EventScript_OfferMulch_8:
	return


PinestampAllotments_EventScript_SpreadMulch:
# 1454 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_DescribeMulch
# 1455 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_SpreadMulch_2
# 1458 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SpreadMulch_Text_1, MSGBOX_YESNO
PinestampAllotments_EventScript_SpreadMulch_1:
# 1460 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_SpreadMulch_6
PinestampAllotments_EventScript_SpreadMulch_5:
	return

PinestampAllotments_EventScript_SpreadMulch_2:
# 1456 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SpreadMulch_Text_0, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_SpreadMulch_1

PinestampAllotments_EventScript_SpreadMulch_6:
# 1461 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_MulchRow
# 1462 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_DIG
# 1463 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_DescribeMulch
# 1464 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SpreadMulch_Text_2
	goto PinestampAllotments_EventScript_SpreadMulch_5


PinestampAllotments_EventScript_UseMulch::
# 1471 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1472 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckPlot
# 1473 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_ITEM_ID
# 1474 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SpreadMulch
# 1475 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1476 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end


PinestampAllotments_EventScript_Extras:
# 1482 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetExtra
PinestampAllotments_EventScript_Extras_2:
# 1483 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_EXTRA_NONE
	goto_if_ne PinestampAllotments_EventScript_Extras_3
	return

PinestampAllotments_EventScript_Extras_3:
# 1484 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1485 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_EXTRA_SAVED_SEEDS, PinestampAllotments_EventScript_Extras_7
# 1487 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_EXTRA_SEEDS, PinestampAllotments_EventScript_Extras_8
# 1489 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_EXTRA_CROP, PinestampAllotments_EventScript_Extras_9
# 1491 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_EXTRA_GROWS_AGAIN, PinestampAllotments_EventScript_Extras_10
PinestampAllotments_EventScript_Extras_5:
# 1494 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetExtra
	goto PinestampAllotments_EventScript_Extras_2

PinestampAllotments_EventScript_Extras_7:
# 1486 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Extras_Text_0
	goto PinestampAllotments_EventScript_Extras_5

PinestampAllotments_EventScript_Extras_8:
# 1488 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Extras_Text_1
	goto PinestampAllotments_EventScript_Extras_5

PinestampAllotments_EventScript_Extras_9:
# 1490 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Extras_Text_2
	goto PinestampAllotments_EventScript_Extras_5

PinestampAllotments_EventScript_Extras_10:
# 1492 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Extras_Text_3
	goto PinestampAllotments_EventScript_Extras_5


PinestampAllotments_EventScript_Sow:
# 1500 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Sow_Text_0
# 1501 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1502 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSeeds
# 1503 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1504 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Sow_2
# 1507 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1508 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8007, FALSE
# 1509 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CanUseTractor
# 1510 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Sow_5
PinestampAllotments_EventScript_Sow_4:
# 1514 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PlantPlot
# 1515 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_DIG
# 1516 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_gt PinestampAllotments_EventScript_Sow_8
# 1519 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_3
PinestampAllotments_EventScript_Sow_7:
# 1521 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetCompost
# 1522 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampAllotments_EventScript_Sow_12
PinestampAllotments_EventScript_Sow_11:
# 1530 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckPlot
# 1531 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PLOT_DRY
	goto_if_eq PinestampAllotments_EventScript_Sow_15
PinestampAllotments_EventScript_Sow_14:
	return

PinestampAllotments_EventScript_Sow_2:
	return

PinestampAllotments_EventScript_Sow_5:
# 1511 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_1, MSGBOX_YESNO
# 1512 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
	goto PinestampAllotments_EventScript_Sow_4

PinestampAllotments_EventScript_Sow_8:
# 1517 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_2
	goto PinestampAllotments_EventScript_Sow_7

PinestampAllotments_EventScript_Sow_12:
# 1523 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_4, MSGBOX_YESNO
# 1524 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_Sow_17
	goto PinestampAllotments_EventScript_Sow_11

PinestampAllotments_EventScript_Sow_15:
# 1532 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferWater
	goto PinestampAllotments_EventScript_Sow_14

PinestampAllotments_EventScript_Sow_17:
# 1525 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CompostPlot
# 1526 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_DIG
# 1527 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_5
	goto PinestampAllotments_EventScript_Sow_11


PinestampAllotments_EventScript_OfferWater:
	checkitem ITEM_WAILMER_PAIL
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_OfferWater_2
# 1542 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_UPGRADE_SHED
# 1543 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckUpgrade
# 1544 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_OfferWater_5
# 1547 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferWater_Text_2, MSGBOX_YESNO
PinestampAllotments_EventScript_OfferWater_4:
# 1549 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_OfferWater_9
PinestampAllotments_EventScript_OfferWater_8:
	return

PinestampAllotments_EventScript_OfferWater_2:
# 1539 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferWater_Text_0
	return

PinestampAllotments_EventScript_OfferWater_5:
# 1545 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferWater_Text_1, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_OfferWater_4

PinestampAllotments_EventScript_OfferWater_9:
# 1550 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Water
	goto PinestampAllotments_EventScript_OfferWater_8


PinestampAllotments_EventScript_Water:
# 1556 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1557 "data/maps/PinestampAllotments/scripts.pory"
	special DoWateringBerryTreeAnim
# 1558 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_WaterPlot
	return


PinestampAllotments_EventScript_UsePail::
# 1564 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1565 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckPlot
# 1566 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Water
# 1567 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end


PinestampAllotments_EventScript_Store::
# 1574 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1575 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1576 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Store_2
# 1581 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGoods
# 1582 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Store_5
# 1585 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Store_Text_2
# 1586 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1587 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1588 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_Store_12
PinestampAllotments_EventScript_Store_4:
# 1593 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSeedStore
# 1594 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_Store_9
# 1597 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Store_Text_4
# 1598 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1599 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_Store_8:
# 1601 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1602 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Store_2:
# 1577 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Store_Text_0
# 1578 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Store_5:
# 1583 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Store_Text_1
	goto PinestampAllotments_EventScript_Store_4

PinestampAllotments_EventScript_Store_9:
# 1595 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Store_Text_3
	goto PinestampAllotments_EventScript_Store_8

PinestampAllotments_EventScript_Store_12:
# 1589 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1590 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Pack
	goto PinestampAllotments_EventScript_Store_4


PinestampAllotments_EventScript_Pack:
# 1608 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CanPack
# 1609 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_Pack_2
# 1612 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Pack_Text_0
# 1613 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1614 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushPackAmounts
# 1615 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1616 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Pack_5
# 1619 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PackGoods
# 1620 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Pack_8
# 1624 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Pack_Text_2
PinestampAllotments_EventScript_Pack_7:
	return

PinestampAllotments_EventScript_Pack_2:
	return

PinestampAllotments_EventScript_Pack_5:
	return

PinestampAllotments_EventScript_Pack_8:
# 1621 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SUCCESS
# 1622 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Pack_Text_1
	goto PinestampAllotments_EventScript_Pack_7


PinestampAllotments_EventScript_Barn:
# 1630 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Barn_Text_0
# 1631 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1632 "data/maps/PinestampAllotments/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, PinestampAllotments_EventScript_Barn_Text_1, PinestampAllotments_EventScript_Barn_Text_2, PinestampAllotments_EventScript_Barn_Text_3
# 1633 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1634 "data/maps/PinestampAllotments/scripts.pory"
	case 0, PinestampAllotments_EventScript_Barn_3
# 1636 "data/maps/PinestampAllotments/scripts.pory"
	case 1, PinestampAllotments_EventScript_Barn_4
PinestampAllotments_EventScript_Barn_1:
	return

PinestampAllotments_EventScript_Barn_3:
# 1635 "data/maps/PinestampAllotments/scripts.pory"
	goto PinestampAllotments_EventScript_Store
	goto PinestampAllotments_EventScript_Barn_1

PinestampAllotments_EventScript_Barn_4:
# 1637 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8006, ALLOTMENT_MAKER_MILL
# 1638 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_MakeThings
	goto PinestampAllotments_EventScript_Barn_1


PinestampAllotments_EventScript_Overgrown::
# 1646 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1647 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLand
# 1648 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 1649 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1650 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_BRUSH, PinestampAllotments_EventScript_Overgrown_3
# 1652 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_YARD, PinestampAllotments_EventScript_Overgrown_4
# 1654 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_Overgrown_5
# 1656 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_TREES, PinestampAllotments_EventScript_Overgrown_6
# 1659 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Rockfall
# 1660 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1661 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Overgrown_1:
# 1664 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1665 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Overgrown_9
# 1669 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_FindHelper
# 1670 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1671 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_HELPER_READY, PinestampAllotments_EventScript_Overgrown_13
# 1676 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_HELPER_TOO_LOW, PinestampAllotments_EventScript_Overgrown_14
PinestampAllotments_EventScript_Overgrown_11:
# 1679 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1680 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Overgrown_3:
# 1651 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_0
	goto PinestampAllotments_EventScript_Overgrown_1

PinestampAllotments_EventScript_Overgrown_4:
# 1653 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_1
	goto PinestampAllotments_EventScript_Overgrown_1

PinestampAllotments_EventScript_Overgrown_5:
# 1655 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_2
	goto PinestampAllotments_EventScript_Overgrown_1

PinestampAllotments_EventScript_Overgrown_6:
# 1657 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_3
	goto PinestampAllotments_EventScript_Overgrown_1

PinestampAllotments_EventScript_Overgrown_9:
# 1666 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Overgrown_13:
# 1672 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_4, MSGBOX_YESNO
# 1673 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_Overgrown_15
	goto PinestampAllotments_EventScript_Overgrown_11

PinestampAllotments_EventScript_Overgrown_14:
# 1677 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_5
	goto PinestampAllotments_EventScript_Overgrown_11

PinestampAllotments_EventScript_Overgrown_15:
# 1674 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_ClearLand
	goto PinestampAllotments_EventScript_Overgrown_11


PinestampAllotments_EventScript_Rockfall:
# 1687 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Rockfall_Text_0
# 1688 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1689 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Rockfall_2
# 1692 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckNorthPath
# 1693 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PATH_READY
	goto_if_eq PinestampAllotments_EventScript_Rockfall_5
# 1700 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetFriendCount
# 1701 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_RESIDENT_COUNT
	goto_if_eq PinestampAllotments_EventScript_Rockfall_8
# 1705 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Rockfall_Text_3
# 1706 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowAllHearts
# 1707 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1708 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 1709 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HideHearts
	return

PinestampAllotments_EventScript_Rockfall_2:
	return

PinestampAllotments_EventScript_Rockfall_5:
# 1694 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Rockfall_Text_1, MSGBOX_YESNO
# 1695 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_Rockfall_11
PinestampAllotments_EventScript_Rockfall_10:
	return

PinestampAllotments_EventScript_Rockfall_8:
# 1702 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Rockfall_Text_2
	return

PinestampAllotments_EventScript_Rockfall_11:
# 1696 "data/maps/PinestampAllotments/scripts.pory"
	goto PinestampAllotments_EventScript_GatherEverybody
	goto PinestampAllotments_EventScript_Rockfall_10


PinestampAllotments_EventScript_GatherEverybody:
# 1715 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1716 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GatherEverybody
# 1717 "data/maps/PinestampAllotments/scripts.pory"
	warp MAP_PINESTAMP_ALLOTMENTS, 25, 13
# 1718 "data/maps/PinestampAllotments/scripts.pory"
	waitstate
# 1719 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end


# 1723 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_FaceUp:
# 1723 "data/maps/PinestampAllotments/scripts.pory"
	face_up
	step_end

# 1724 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_TurnToPlayer:
# 1724 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 1725 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_Heave:
# 1726 "data/maps/PinestampAllotments/scripts.pory"
	walk_in_place_fast_up
# 1726 "data/maps/PinestampAllotments/scripts.pory"
	walk_in_place_fast_up
# 1727 "data/maps/PinestampAllotments/scripts.pory"
	delay_8
# 1728 "data/maps/PinestampAllotments/scripts.pory"
	walk_in_place_faster_up
# 1728 "data/maps/PinestampAllotments/scripts.pory"
	walk_in_place_faster_up
# 1728 "data/maps/PinestampAllotments/scripts.pory"
	walk_in_place_faster_up
# 1728 "data/maps/PinestampAllotments/scripts.pory"
	walk_in_place_faster_up
	step_end

# 1730 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_Cheer:
# 1731 "data/maps/PinestampAllotments/scripts.pory"
	jump_in_place_up
# 1732 "data/maps/PinestampAllotments/scripts.pory"
	delay_4
# 1733 "data/maps/PinestampAllotments/scripts.pory"
	jump_in_place_up
	step_end

PinestampAllotments_EventScript_AllTogether::
# 1737 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1738 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_TEMP_2, 0
# 1739 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampAllotments_Movement_FaceUp
# 1740 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 1741 "data/maps/PinestampAllotments/scripts.pory"
	delay 30
# 1742 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_SENG, PinestampAllotments_Movement_TurnToPlayer
# 1743 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 1744 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AllTogether_Text_0
# 1745 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1746 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_SENG, PinestampAllotments_Movement_FaceUp
# 1747 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 1748 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AllTogether_Text_1
# 1749 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1750 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampAllotments_Movement_Heave
# 1751 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_SENG, PinestampAllotments_Movement_Heave
# 1752 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_BAKER, PinestampAllotments_Movement_Heave
# 1753 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_BEEKEEPER, PinestampAllotments_Movement_Heave
# 1754 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_COLLECTOR, PinestampAllotments_Movement_Heave
# 1755 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_FAMILY, PinestampAllotments_Movement_Heave
# 1756 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_CARVER, PinestampAllotments_Movement_Heave
# 1757 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_MILLER, PinestampAllotments_Movement_Heave
# 1758 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_MERCHANT, PinestampAllotments_Movement_Heave
# 1759 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, 1
# 1760 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8005, 1
# 1761 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8006, 8
# 1762 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8007, 5
# 1763 "data/maps/PinestampAllotments/scripts.pory"
	special ShakeCamera
# 1764 "data/maps/PinestampAllotments/scripts.pory"
	waitstate
# 1765 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 1766 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1767 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_ROCK_THROW
# 1768 "data/maps/PinestampAllotments/scripts.pory"
	delay 24
# 1769 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_STRENGTH
# 1770 "data/maps/PinestampAllotments/scripts.pory"
	delay 24
# 1771 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_ROCK_THROW
# 1772 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_LAND_ROCKFALL
# 1773 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ClearLandHere
# 1774 "data/maps/PinestampAllotments/scripts.pory"
	delay 30
# 1775 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 1776 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1777 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_BAKER, PinestampAllotments_Movement_Cheer
# 1778 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_COLLECTOR, PinestampAllotments_Movement_Cheer
# 1779 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_FAMILY, PinestampAllotments_Movement_Cheer
# 1780 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_MERCHANT, PinestampAllotments_Movement_Cheer
# 1781 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_AllTogether_Text_2
# 1782 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 1783 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1784 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 1785 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_SENG, PinestampAllotments_Movement_TurnToPlayer
# 1786 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 1787 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AllTogether_Text_3
# 1788 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AllTogether_Text_4
# 1789 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AllTogether_Text_5
# 1790 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1791 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1792 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_SENG
# 1793 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_BAKER
# 1794 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_BEEKEEPER
# 1795 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_COLLECTOR
# 1796 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_FAMILY
# 1797 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_CARVER
# 1798 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_MILLER
# 1799 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_MERCHANT
# 1800 "data/maps/PinestampAllotments/scripts.pory"
	delay 16
# 1801 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 1802 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end


# 1806 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_Helper:
# 1807 "data/maps/PinestampAllotments/scripts.pory"
	delay_16
# 1808 "data/maps/PinestampAllotments/scripts.pory"
	jump_in_place_down
# 1809 "data/maps/PinestampAllotments/scripts.pory"
	delay_8
# 1810 "data/maps/PinestampAllotments/scripts.pory"
	jump_in_place_down
# 1811 "data/maps/PinestampAllotments/scripts.pory"
	delay_16
	step_end

PinestampAllotments_EventScript_ClearLand:
# 1816 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1817 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PrepareHelper
# 1818 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x800A, VAR_RESULT
# 1819 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x800A, TRUE
	goto_if_eq PinestampAllotments_EventScript_ClearLand_2
PinestampAllotments_EventScript_ClearLand_1:
# 1825 "data/maps/PinestampAllotments/scripts.pory"
	playmoncry VAR_0x8007, CRY_MODE_NORMAL
# 1826 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x800A, TRUE
	goto_if_eq PinestampAllotments_EventScript_ClearLand_5
PinestampAllotments_EventScript_ClearLand_4:
# 1830 "data/maps/PinestampAllotments/scripts.pory"
	waitmoncry
# 1831 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1832 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_BRUSH, PinestampAllotments_EventScript_ClearLand_9
# 1833 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_YARD, PinestampAllotments_EventScript_ClearLand_10
# 1834 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_ClearLand_11
# 1835 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_3
PinestampAllotments_EventScript_ClearLand_7:
# 1837 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1838 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1839 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_ClearingSound
# 1840 "data/maps/PinestampAllotments/scripts.pory"
	delay 24
# 1841 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_ClearingSound
# 1842 "data/maps/PinestampAllotments/scripts.pory"
	delay 24
# 1843 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ClearLandHere
# 1844 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x800A, TRUE
	goto_if_eq PinestampAllotments_EventScript_ClearLand_14
PinestampAllotments_EventScript_ClearLand_13:
# 1847 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 1848 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1849 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_BRUSH, PinestampAllotments_EventScript_ClearLand_18
# 1851 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_YARD, PinestampAllotments_EventScript_ClearLand_19
# 1853 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_ClearLand_20
# 1856 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_7
PinestampAllotments_EventScript_ClearLand_16:
	return

PinestampAllotments_EventScript_ClearLand_2:
# 1820 "data/maps/PinestampAllotments/scripts.pory"
	clearflag FLAG_TEMP_12
# 1821 "data/maps/PinestampAllotments/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_HELPER, VAR_0x8008, VAR_0x8009
# 1822 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_BALL_OPEN
# 1823 "data/maps/PinestampAllotments/scripts.pory"
	addobject LOCALID_PINESTAMP_HELPER
	goto PinestampAllotments_EventScript_ClearLand_1

PinestampAllotments_EventScript_ClearLand_5:
# 1827 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPER, PinestampAllotments_Movement_Helper
# 1828 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement LOCALID_PINESTAMP_HELPER
	goto PinestampAllotments_EventScript_ClearLand_4

PinestampAllotments_EventScript_ClearLand_9:
# 1832 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_0
	goto PinestampAllotments_EventScript_ClearLand_7

PinestampAllotments_EventScript_ClearLand_10:
# 1833 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_1
	goto PinestampAllotments_EventScript_ClearLand_7

PinestampAllotments_EventScript_ClearLand_11:
# 1834 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_2
	goto PinestampAllotments_EventScript_ClearLand_7

PinestampAllotments_EventScript_ClearLand_14:
# 1845 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPER
	goto PinestampAllotments_EventScript_ClearLand_13

PinestampAllotments_EventScript_ClearLand_18:
# 1850 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_4
	goto PinestampAllotments_EventScript_ClearLand_16

PinestampAllotments_EventScript_ClearLand_19:
# 1852 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_5
	goto PinestampAllotments_EventScript_ClearLand_16

PinestampAllotments_EventScript_ClearLand_20:
# 1854 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_6
	goto PinestampAllotments_EventScript_ClearLand_16


PinestampAllotments_EventScript_ClearingSound:
# 1862 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1863 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_ClearingSound_3
# 1864 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_TREES, PinestampAllotments_EventScript_ClearingSound_4
# 1865 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_CUT
PinestampAllotments_EventScript_ClearingSound_1:
	return

PinestampAllotments_EventScript_ClearingSound_3:
# 1863 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_STRENGTH
	goto PinestampAllotments_EventScript_ClearingSound_1

PinestampAllotments_EventScript_ClearingSound_4:
# 1864 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_VITAL_THROW2
	goto PinestampAllotments_EventScript_ClearingSound_1


PinestampAllotments_EventScript_Place::
# 1873 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1874 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetPlace
# 1875 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1876 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_BED2_MARKER, PinestampAllotments_EventScript_Place_3
# 1878 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_BED3_MARKER, PinestampAllotments_EventScript_Place_4
# 1880 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_BARN_SPOT, PinestampAllotments_EventScript_Place_5
# 1882 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_GREENHOUSE_SPOT, PinestampAllotments_EventScript_Place_6
# 1884 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_SHED, PinestampAllotments_EventScript_Place_7
# 1892 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_COMPOST, PinestampAllotments_EventScript_Place_8
# 1894 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_BARN, PinestampAllotments_EventScript_Place_9
# 1896 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_GREENHOUSE, PinestampAllotments_EventScript_Place_10
# 1898 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_PUMP, PinestampAllotments_EventScript_Place_11
# 1900 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_SCARECROW, PinestampAllotments_EventScript_Place_12
# 1902 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_TRACTOR, PinestampAllotments_EventScript_Place_13
# 1905 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_10
PinestampAllotments_EventScript_Place_1:
# 1907 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1908 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Place_3:
# 1877 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_0
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_4:
# 1879 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_1
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_5:
# 1881 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_2
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_6:
# 1883 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_3
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_7:
# 1885 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_UPGRADE_SHED
# 1886 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckUpgrade
# 1887 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Place_15
# 1890 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_5
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_8:
# 1893 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Compost
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_9:
# 1895 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Barn
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_10:
# 1897 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_6
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_11:
# 1899 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_7
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_12:
# 1901 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_8
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_13:
# 1903 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_9
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_15:
# 1888 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_4
	goto PinestampAllotments_EventScript_Place_1


PinestampAllotments_EventScript_Tractor::
# 1913 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_9, MSGBOX_SIGN
	return


PinestampAllotments_EventScript_Compost:
# 1917 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetCompost
# 1918 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Compost_Text_0
# 1919 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGoodsToCompost
# 1920 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Compost_2
# 1924 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Compost_Text_2
# 1925 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1926 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1927 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Compost_5
# 1930 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1931 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushCompostAmounts
# 1932 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1933 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Compost_8
# 1936 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_TurnToCompost
# 1937 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_DIG
# 1938 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Compost_11
# 1941 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Compost_Text_4
PinestampAllotments_EventScript_Compost_10:
	return

PinestampAllotments_EventScript_Compost_2:
# 1921 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Compost_Text_1
	return

PinestampAllotments_EventScript_Compost_5:
	return

PinestampAllotments_EventScript_Compost_8:
	return

PinestampAllotments_EventScript_Compost_11:
# 1939 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Compost_Text_3
	goto PinestampAllotments_EventScript_Compost_10


PinestampAllotments_EventScript_NeighboursPlot::
# 1949 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_NeighboursPlot_Text_0, MSGBOX_SIGN
	return


PinestampAllotments_EventScript_Board::
# 1953 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1954 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Board_Text_0
# 1955 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetTycoon
# 1956 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampAllotments_EventScript_Board_2
# 1956 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampAllotments_EventScript_Board_2
PinestampAllotments_EventScript_Board_1:
# 1959 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1960 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Board_7
# 1966 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Board_Text_2
# 1967 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1968 "data/maps/PinestampAllotments/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampAllotments_EventScript_Board_Text_3, PinestampAllotments_EventScript_Board_Text_4, PinestampAllotments_EventScript_Board_Text_5, PinestampAllotments_EventScript_Barn_Text_3
# 1969 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1970 "data/maps/PinestampAllotments/scripts.pory"
	case 0, PinestampAllotments_EventScript_Board_11
# 1972 "data/maps/PinestampAllotments/scripts.pory"
	case 1, PinestampAllotments_EventScript_Board_12
# 1974 "data/maps/PinestampAllotments/scripts.pory"
	case 2, PinestampAllotments_EventScript_Board_13
PinestampAllotments_EventScript_Board_9:
# 1981 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1982 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Board_2:
# 1957 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Board_Text_1
	goto PinestampAllotments_EventScript_Board_1

PinestampAllotments_EventScript_Board_7:
# 1961 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_BoardMarket
# 1962 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1963 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Board_11:
# 1971 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_BoardMarket
	goto PinestampAllotments_EventScript_Board_9

PinestampAllotments_EventScript_Board_12:
# 1973 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_BoardOrders
	goto PinestampAllotments_EventScript_Board_9

PinestampAllotments_EventScript_Board_13:
# 1975 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Board_Text_6
# 1976 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowAllHearts
# 1977 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1978 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 1979 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HideHearts
	goto PinestampAllotments_EventScript_Board_9


PinestampAllotments_EventScript_BoardMarket:
# 1987 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetMarketNews
# 1988 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1989 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MARKET_TODAY, PinestampAllotments_EventScript_BoardMarket_3
# 1991 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MARKET_TOMORROW, PinestampAllotments_EventScript_BoardMarket_4
# 1994 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_2
PinestampAllotments_EventScript_BoardMarket_1:
# 1996 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetMarketNews
# 1997 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_3
	return

PinestampAllotments_EventScript_BoardMarket_3:
# 1990 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_0
	goto PinestampAllotments_EventScript_BoardMarket_1

PinestampAllotments_EventScript_BoardMarket_4:
# 1992 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_1
	goto PinestampAllotments_EventScript_BoardMarket_1


PinestampAllotments_EventScript_BoardOrders:
# 2002 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8005, 0
# 2003 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8007, 0
PinestampAllotments_EventScript_BoardOrders_2:
# 2004 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_ORDER_COUNT
	goto_if_lt PinestampAllotments_EventScript_BoardOrders_3
# 2014 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, 0
	goto_if_eq PinestampAllotments_EventScript_BoardOrders_6
# 2017 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardOrders_Text_3
PinestampAllotments_EventScript_BoardOrders_5:
	return

PinestampAllotments_EventScript_BoardOrders_3:
# 2005 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetOrder
# 2006 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_BoardOrders_10
PinestampAllotments_EventScript_BoardOrders_9:
# 2012 "data/maps/PinestampAllotments/scripts.pory"
	addvar VAR_0x8005, 1
	goto PinestampAllotments_EventScript_BoardOrders_2

PinestampAllotments_EventScript_BoardOrders_6:
# 2015 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardOrders_Text_2
	goto PinestampAllotments_EventScript_BoardOrders_5

PinestampAllotments_EventScript_BoardOrders_10:
# 2007 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardOrders_Text_0
# 2008 "data/maps/PinestampAllotments/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_0x8006
# 2009 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardOrders_Text_1
# 2010 "data/maps/PinestampAllotments/scripts.pory"
	addvar VAR_0x8007, 1
	goto PinestampAllotments_EventScript_BoardOrders_9


PinestampAllotments_EventScript_Tools::
# 2023 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Tools_Text_0, MSGBOX_SIGN
	return


PinestampAllotments_EventScript_BedMarker::
# 2027 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 2028 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 2029 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampAllotments_EventScript_BedMarker_2
# 2032 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BedMarker_Text_1
PinestampAllotments_EventScript_BedMarker_1:
# 2034 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_BedMarker_2:
# 2030 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BedMarker_Text_0
	goto PinestampAllotments_EventScript_BedMarker_1


# 45 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_EventScript_MeetSeng_Movement_0:
# 45 "data/maps/PinestampAllotments/scripts.pory"
	face_left
	step_end

PinestampAllotments_EventScript_MeetSeng_Text_0:
# 57 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah, a visitor! Don't see many of those\n"
	.string "down here.\p"
	.string "Everyone calls me Uncle Seng. I look\n"
	.string "after the allotments.\n"
	.string "Well, I look after what's left of them.$"

PinestampAllotments_EventScript_MeetSeng_Text_1:
# 58 "data/maps/PinestampAllotments/scripts.pory"
	.string "Half the town used to grow something\n"
	.string "here. Then people got busy, and the\l"
	.string "weeds didn't.\p"
	.string "That bed behind me has been empty for\n"
	.string "years. Good soil, too.$"

PinestampAllotments_EventScript_OfferBed_Text_0:
# 73 "data/maps/PinestampAllotments/scripts.pory"
	.string "How about it? Would you like to grow\n"
	.string "something?$"

PinestampAllotments_EventScript_OfferBed_Text_1:
# 75 "data/maps/PinestampAllotments/scripts.pory"
	.string "No hurry. The soil isn't going anywhere.\p"
	.string "If you change your mind, I'm always\n"
	.string "here.$"

PinestampAllotments_EventScript_OfferBed_Text_2:
# 80 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ha! I knew it. You've got gardener's\n"
	.string "hands.\p"
	.string "You'll need something to water with.$"

PinestampAllotments_EventScript_OfferBed_Text_3:
# 83 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ha! I knew it. You've got gardener's\n"
	.string "hands.\n"
	.string "And you've brought your own pail!$"

PinestampAllotments_EventScript_OfferBed_Text_4:
# 85 "data/maps/PinestampAllotments/scripts.pory"
	.string "And seeds, of course. Pak choi and\n"
	.string "carrots, the easy ones.$"

PinestampAllotments_EventScript_OfferBed_Text_5:
# 87 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} received six pak choi seeds\n"
	.string "and six carrot seeds!$"

PinestampAllotments_EventScript_OfferBed_Text_6:
# 91 "data/maps/PinestampAllotments/scripts.pory"
	.string "The gate's on the far side of the bed.\n"
	.string "Off you go!$"

PinestampAllotments_EventScript_HowItWorks_Text_0:
# 97 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's simple. Face a bare patch of soil\n"
	.string "and choose what to sow.\p"
	.string "Water it once, and again when it's grown\n"
	.string "a bit. The more you water, the more you\l"
	.string "pick.$"

PinestampAllotments_EventScript_HowItWorks_Text_1:
# 98 "data/maps/PinestampAllotments/scripts.pory"
	.string "If you ever come across somebody\n"
	.string "selling mulch, buy a bag. One bag does a\l"
	.string "whole row, and each sort does something\l"
	.string "different.$"

PinestampAllotments_EventScript_HowItWorks_Text_2:
# 99 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nothing dies if you forget. This is a\n"
	.string "garden, not a Gym.\p"
	.string "Whatever you pick goes into the farm\n"
	.string "store, over by the seed sacks.$"

PinestampAllotments_EventScript_HowItWorks_Text_3:
# 100 "data/maps/PinestampAllotments/scripts.pory"
	.string "The berry patch up behind the pond is\n"
	.string "yours as well.\n"
	.string "Ten trees, if you've got the Berries for\l"
	.string "it.$"

PinestampAllotments_EventScript_HowItWorks_Text_4:
# 101 "data/maps/PinestampAllotments/scripts.pory"
	.string "The town has a market on Wednesdays\n"
	.string "and Saturdays. Sell what you grow\l"
	.string "there, and buy better seeds.\p"
	.string "Any other day, try the seed merchant at\n"
	.string "the gate. And the miller likes a swap.\p"
	.string "Check the notice board first. It says\n"
	.string "what people want.$"

PinestampAllotments_EventScript_HowItWorks_Text_5:
# 102 "data/maps/PinestampAllotments/scripts.pory"
	.string "And use the cottage! It comes with the\n"
	.string "bed. The bed in the garden, I mean.\l"
	.string "Though there's one of the other sort\l"
	.string "inside, too.\p"
	.string "There's a work table as well, if you'd\n"
	.string "rather sell something made than\l"
	.string "something muddy.$"

PinestampAllotments_EventScript_HowItWorks_Text_6:
# 103 "data/maps/PinestampAllotments/scripts.pory"
	.string "Grow some wheat and the miller will grind\n"
	.string "it for you. The baker's mad for flour.\p"
	.string "And if you get on well with the market\n"
	.string "people, ask to be a partner. They've all\l"
	.string "got kitchens!$"

PinestampAllotments_EventScript_Seng_Text_0:
# 116 "data/maps/PinestampAllotments/scripts.pory"
	.string "That bed's still empty, you know.$"

PinestampAllotments_EventScript_Seng_Text_1:
# 141 "data/maps/PinestampAllotments/scripts.pory"
	.string "Then I'll get back to my tea.$"

PinestampAllotments_EventScript_Lessons_Text_0:
# 151 "data/maps/PinestampAllotments/scripts.pory"
	.string "Now that you've settled in, let me show\n"
	.string "you how it's all done.\p"
	.string "Just the basics. It won't take long.$"

PinestampAllotments_EventScript_Lessons_Text_1:
# 158 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've got something in the ground!\n"
	.string "That bed's been waiting years for this.$"

PinestampAllotments_EventScript_Lessons_Text_2:
# 161 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nice and damp. You've a light touch with\n"
	.string "that pail.\p"
	.string "Have these. Cabbages take their time,\n"
	.string "so get them in early.$"

PinestampAllotments_EventScript_Lessons_Text_3:
# 164 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} received six cabbage seeds\n"
	.string "and six carrot seeds!$"

PinestampAllotments_EventScript_Lessons_Text_4:
# 169 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your first harvest! Doesn't it look\n"
	.string "better than anything in a shop?$"

PinestampAllotments_EventScript_Lessons_Text_5:
# 172 "data/maps/PinestampAllotments/scripts.pory"
	.string "You made that? At that old table? My\n"
	.string "wife used to do her pickles there.\p"
	.string "Here. She'd want you to have this.$"

PinestampAllotments_EventScript_Lessons_Text_6:
# 176 "data/maps/PinestampAllotments/scripts.pory"
	.string "Sown, grown and sold! That's all there is\n"
	.string "to it. The rest is weather.$"

PinestampAllotments_EventScript_Lessons_Text_7:
# 178 "data/maps/PinestampAllotments/scripts.pory"
	.string "You'd better have this, then. I'm too old\n"
	.string "to use it.$"

PinestampAllotments_EventScript_Lessons_Text_8:
# 182 "data/maps/PinestampAllotments/scripts.pory"
	.string "Teach Cut to one of your Pokémon, then\n"
	.string "walk down the road to where the brush\l"
	.string "starts.\p"
	.string "There's a lot more farm under there. If\n"
	.string "you clear it, it's yours.$"

PinestampAllotments_EventScript_Lessons_Text_9:
# 189 "data/maps/PinestampAllotments/scripts.pory"
	.string "Out of seeds? It happens to all of us.\p"
	.string "Here, have some of my pak choi. I always\n"
	.string "save too many.$"

PinestampAllotments_EventScript_Lessons_Text_10:
# 192 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} received some pak choi\n"
	.string "seeds!$"

PinestampAllotments_EventScript_Lessons_Text_11:
# 205 "data/maps/PinestampAllotments/scripts.pory"
	.string "Have you seen your beds? There's\n"
	.string "something ready to pick!$"

PinestampAllotments_EventScript_Lessons_Text_12:
# 207 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your crops could do with a drink, I'd\n"
	.string "say.$"

PinestampAllotments_EventScript_Lessons_Text_13:
# 209 "data/maps/PinestampAllotments/scripts.pory"
	.string "The rice is ready to cut, up on the\n"
	.string "terraces. You can smell it from here!$"

PinestampAllotments_EventScript_Lessons_Text_14:
# 211 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nothing in the ground and a pocket full\n"
	.string "of seeds! What are you waiting for?$"

PinestampAllotments_EventScript_Lessons_Text_15:
# 213 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's all coming along nicely. Now we wait.\p"
	.string "That's the hard part.$"

PinestampAllotments_EventScript_LessonHint_Text_0:
# 234 "data/maps/PinestampAllotments/scripts.pory"
	.string "First things first. Walk up to your bed,\n"
	.string "face a bare patch and sow something.$"

PinestampAllotments_EventScript_LessonHint_Text_1:
# 236 "data/maps/PinestampAllotments/scripts.pory"
	.string "Next, give something a drink. Face a\n"
	.string "plant and use your Wailmer Pail.$"

PinestampAllotments_EventScript_LessonHint_Text_2:
# 238 "data/maps/PinestampAllotments/scripts.pory"
	.string "Now be patient. When something's ripe,\n"
	.string "go and pick it.\p"
	.string "Pak choi's the quickest. A night in the\n"
	.string "cottage helps, too.$"

PinestampAllotments_EventScript_LessonHint_Text_3:
# 240 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's a work table in the cottage. Try\n"
	.string "making something to sell.\p"
	.string "Two carrots and a cabbage make a jar of\n"
	.string "pickles. And there's wheat seed at the\l"
	.string "gate, if you'd like straw for a basket.$"

PinestampAllotments_EventScript_LessonHint_Text_4:
# 242 "data/maps/PinestampAllotments/scripts.pory"
	.string "The market's in town on Wednesdays and\n"
	.string "Saturdays. Take something along and\l"
	.string "sell it!\p"
	.string "The notice board says when the next\n"
	.string "one is.$"

PinestampAllotments_EventScript_MetalCoat_Text_0:
# 248 "data/maps/PinestampAllotments/scripts.pory"
	.string "I had a look in the old tool shed, now\n"
	.string "that we can get to it.\p"
	.string "Mostly spiders. But this was in a drawer.$"

PinestampAllotments_EventScript_MetalCoat_Text_1:
# 251 "data/maps/PinestampAllotments/scripts.pory"
	.string "No room in your Bag? I'll hang on to it.$"

PinestampAllotments_EventScript_MetalCoat_Text_2:
# 255 "data/maps/PinestampAllotments/scripts.pory"
	.string "Try it on that Scyther of yours. I hear\n"
	.string "they take to it.$"

PinestampAllotments_EventScript_AnotherMetalCoat_Text_0:
# 262 "data/maps/PinestampAllotments/scripts.pory"
	.string "If you've used that Metal Coat up, I\n"
	.string "could send off for another. They want\l"
	.string "¥3,000 for it. Shall I?$"

PinestampAllotments_EventScript_AnotherMetalCoat_Text_1:
# 270 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah, you're a bit short. Ask me again\n"
	.string "after the market.$"

PinestampAllotments_EventScript_AnotherMetalCoat_Text_2:
# 276 "data/maps/PinestampAllotments/scripts.pory"
	.string "Best make some room in your Bag first.$"

PinestampAllotments_EventScript_AnotherMetalCoat_Text_3:
# 282 "data/maps/PinestampAllotments/scripts.pory"
	.string "As luck would have it, the post's just\n"
	.string "been.$"

PinestampAllotments_EventScript_Improve_Text_0:
# 294 "data/maps/PinestampAllotments/scripts.pory"
	.string "I know people who'd build you all sorts.\n"
	.string "But where would we put it?\p"
	.string "Clear some more land first.$"

PinestampAllotments_EventScript_Improve_Text_1:
# 297 "data/maps/PinestampAllotments/scripts.pory"
	.string "Improve it? Look at it! I can't think of\n"
	.string "a single thing it needs.$"

PinestampAllotments_EventScript_Improve_Text_2:
# 301 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like? I know people.\n"
	.string "They'll have it up in no time.$"

PinestampAllotments_EventScript_Improve_Text_3:
# 311 "data/maps/PinestampAllotments/scripts.pory"
	.string "Wild Pokémon pinch a bite now and then.\n"
	.string "A scarecrow would put a stop to that.\l"
	.string "Shall I?$"

PinestampAllotments_EventScript_Improve_Text_4:
# 313 "data/maps/PinestampAllotments/scripts.pory"
	.string "If we fix up the old tool shed, there's a\n"
	.string "hose in there that'll water a whole row\l"
	.string "at once. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_5:
# 315 "data/maps/PinestampAllotments/scripts.pory"
	.string "A compost bay. Put in what you can't\n"
	.string "sell, and dig it in when you sow. Things\l"
	.string "grow a quarter faster! Shall I?$"

PinestampAllotments_EventScript_Improve_Text_6:
# 317 "data/maps/PinestampAllotments/scripts.pory"
	.string "A proper barn! You could keep 99 of\n"
	.string "everything, instead of 30. And there's a\l"
	.string "hand mill for your wheat. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_7:
# 319 "data/maps/PinestampAllotments/scripts.pory"
	.string "A pump, and sprinklers on every bed.\n"
	.string "You'd never carry a pail again. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_8:
# 321 "data/maps/PinestampAllotments/scripts.pory"
	.string "With a greenhouse, whatever you sow is\n"
	.string "a young plant already. Saves you half\l"
	.string "the wait. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_9:
# 323 "data/maps/PinestampAllotments/scripts.pory"
	.string "A kitchen for the cottage! A sink, a\n"
	.string "hob, and the old stove lit at last. You\l"
	.string "could cook anything you know, right at\l"
	.string "home. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_10:
# 325 "data/maps/PinestampAllotments/scripts.pory"
	.string "We'd open up the old wing. You'd have\n"
	.string "twice the room!\p"
	.string "They'll pack your furniture away first.\n"
	.string "Don't worry, it'll all be in the\l"
	.string "catalogue. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_11:
# 327 "data/maps/PinestampAllotments/scripts.pory"
	.string "A tractor! You could sow or harvest a\n"
	.string "whole bed in one go. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_12:
# 331 "data/maps/PinestampAllotments/scripts.pory"
	.string "No hurry. It's not going anywhere, and\n"
	.string "neither am I.$"

PinestampAllotments_EventScript_Improve_Text_13:
# 337 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah, you're a bit short. A good market or\n"
	.string "two should do it.$"

PinestampAllotments_EventScript_Improve_Text_14:
# 342 "data/maps/PinestampAllotments/scripts.pory"
	.string "Leave it to me!$"

PinestampAllotments_EventScript_Improve_Text_15:
# 358 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! It's by the second bed. I gave it\n"
	.string "one of my old hats.$"

PinestampAllotments_EventScript_Improve_Text_16:
# 360 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! The shed's all yours, and the\n"
	.string "hose reaches every row.$"

PinestampAllotments_EventScript_Improve_Text_17:
# 362 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! It's next to the tool shed. You'll\n"
	.string "soon stop noticing the smell.$"

PinestampAllotments_EventScript_Improve_Text_18:
# 364 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! You can see it from the road.\n"
	.string "Everything in the store's been moved\l"
	.string "across, and the hand mill's by the door.$"

PinestampAllotments_EventScript_Improve_Text_19:
# 366 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! The pump's by the barn, and the\n"
	.string "beds will water themselves.$"

PinestampAllotments_EventScript_Improve_Text_20:
# 368 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! It's down by the fourth bed. Mind\n"
	.string "the glass.$"

PinestampAllotments_EventScript_Improve_Text_21:
# 370 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! The stove's lit, and there's a\n"
	.string "kettle on it. I expect to be asked\l"
	.string "round.$"

PinestampAllotments_EventScript_Improve_Text_22:
# 372 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! Go and see. Your furniture's all\n"
	.string "packed away, so you can lay it out\l"
	.string "however you like.$"

PinestampAllotments_EventScript_Improve_Text_23:
# 374 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! It's parked in the yard. Don't\n"
	.string "ask me how it starts.$"

PinestampAllotments_EventScript_LandHint_Text_0:
# 382 "data/maps/PinestampAllotments/scripts.pory"
	.string "Those rocks on the north path. I've had\n"
	.string "a word with everybody, and the whole\l"
	.string "town wants to help!\p"
	.string "Shall I get them all together?$"

PinestampAllotments_EventScript_LandHint_Text_1:
# 386 "data/maps/PinestampAllotments/scripts.pory"
	.string "Say the word when you're ready. They've\n"
	.string "been there this long.$"

PinestampAllotments_EventScript_LandHint_Text_2:
# 391 "data/maps/PinestampAllotments/scripts.pory"
	.string "The brush at the end of the road isn't\n"
	.string "too bad. A Pokémon that knows Cut would\l"
	.string "go right through it.\p"
	.string "I'm fairly sure there's another bed\n"
	.string "under there.$"

PinestampAllotments_EventScript_LandHint_Text_3:
# 393 "data/maps/PinestampAllotments/scripts.pory"
	.string "Up past the hedge there's a yard, with a\n"
	.string "tool shed. But Cut won't get through\l"
	.string "that. It's taller than I am!\p"
	.string "A Scyther, now. That'd do it.$"

PinestampAllotments_EventScript_LandHint_Text_4:
# 395 "data/maps/PinestampAllotments/scripts.pory"
	.string "West of the road it's brambles on top of\n"
	.string "rocks. You'd want something with\l"
	.string "pincers.\p"
	.string "A Scizor! Scyther turn into them, you\n"
	.string "know, if they're given a Metal Coat.$"

PinestampAllotments_EventScript_LandHint_Text_5:
# 401 "data/maps/PinestampAllotments/scripts.pory"
	.string "The old trees at the bottom are the\n"
	.string "last of it. They've been there longer\l"
	.string "than me.\p"
	.string "It'd take a strong Scizor. Level 50, I'd\n"
	.string "say.$"

PinestampAllotments_EventScript_LandHint_Text_6:
# 405 "data/maps/PinestampAllotments/scripts.pory"
	.string "Just the rocks on the north path now.\n"
	.string "That's a job for the whole town.\p"
	.string "Eight of us, if everybody came. The\n"
	.string "number who'd do it for you so far:\l"
	.string "{STR_VAR_1}$"

PinestampAllotments_EventScript_LandHint_Text_7:
# 406 "data/maps/PinestampAllotments/scripts.pory"
	.string "Four hearts each, that's what it'd take.\n"
	.string "There's a list pinned up by the rocks.$"

PinestampAllotments_EventScript_LandHint_Text_8:
# 411 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's all cleared, right up to the top\n"
	.string "terrace. I never thought I'd see it.$"

PinestampAllotments_EventScript_LandHint_Text_9:
# 413 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's nothing left to clear down here.\n"
	.string "But there's plenty to put back up on\l"
	.string "the terraces!\p"
	.string "Follow the north path. You'll find me\n"
	.string "there.$"

PinestampAllotments_EventScript_Neighbour_Text_0:
# 439 "data/maps/PinestampAllotments/scripts.pory"
	.string "Was there anything else?$"

PinestampAllotments_EventScript_Gift_Text_0:
# 454 "data/maps/PinestampAllotments/scripts.pory"
	.string "Give away one of what?$"

PinestampAllotments_EventScript_Gift_Text_1:
# 470 "data/maps/PinestampAllotments/scripts.pory"
	.string "A pumpkin, for me? Now that takes me\n"
	.string "back. There's nothing I like better!$"

PinestampAllotments_EventScript_Gift_Text_2:
# 472 "data/maps/PinestampAllotments/scripts.pory"
	.string "Strawberries! They're my favourite\n"
	.string "thing that isn't a stamp!$"

PinestampAllotments_EventScript_Gift_Text_3:
# 474 "data/maps/PinestampAllotments/scripts.pory"
	.string "A whole veg box! There's a lot of us to\n"
	.string "feed, you know. This is just what we\l"
	.string "needed.$"

PinestampAllotments_EventScript_Gift_Text_4:
# 476 "data/maps/PinestampAllotments/scripts.pory"
	.string "Sweetcorn! I'd eat it every day if I\n"
	.string "could. How did you know?$"

PinestampAllotments_EventScript_Gift_Text_5:
# 478 "data/maps/PinestampAllotments/scripts.pory"
	.string "A basket! I never have enough for the\n"
	.string "bread. It's perfect!$"

PinestampAllotments_EventScript_Gift_Text_6:
# 480 "data/maps/PinestampAllotments/scripts.pory"
	.string "Pickles! Oh, you dear thing. These won't\n"
	.string "last the evening.$"

PinestampAllotments_EventScript_Gift_Text_7:
# 482 "data/maps/PinestampAllotments/scripts.pory"
	.string "An aubergine! Flour, a hot pan and one\n"
	.string "of these. That's my idea of dinner.$"

PinestampAllotments_EventScript_Gift_Text_8:
# 484 "data/maps/PinestampAllotments/scripts.pory"
	.string "Tomatoes! I sell the seeds all day long\n"
	.string "and never get to eat one. Thank you!$"

PinestampAllotments_EventScript_Gift_Text_9:
# 487 "data/maps/PinestampAllotments/scripts.pory"
	.string "Did you make the {STR_VAR_2}\n"
	.string "yourself? That's so kind of you!$"

PinestampAllotments_EventScript_Gift_Text_10:
# 489 "data/maps/PinestampAllotments/scripts.pory"
	.string "Some of your own {STR_VAR_2}? Thank\n"
	.string "you! How lovely.$"

PinestampAllotments_EventScript_Order_Text_0:
# 497 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'm after {STR_VAR_1} by\n"
	.string "{STR_VAR_2}.\p"
	.string "You've got this many so far:\n"
	.string "{STR_VAR_3}$"

PinestampAllotments_EventScript_Order_Text_1:
# 500 "data/maps/PinestampAllotments/scripts.pory"
	.string "Is that my {STR_VAR_1}? Shall I take\n"
	.string "them off your hands?$"

PinestampAllotments_EventScript_Order_Text_2:
# 502 "data/maps/PinestampAllotments/scripts.pory"
	.string "Bring them by {STR_VAR_2}, then, if\n"
	.string "you can.$"

PinestampAllotments_EventScript_Order_Text_3:
# 509 "data/maps/PinestampAllotments/scripts.pory"
	.string "Just what I asked for! Here's\n"
	.string "¥{STR_VAR_1}.$"

PinestampAllotments_EventScript_Order_Text_4:
# 511 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} put a stamp in the stamp\n"
	.string "book.$"

PinestampAllotments_EventScript_Order_Text_5:
# 513 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} put two stamps in the stamp\n"
	.string "book.$"

PinestampAllotments_EventScript_Order_Text_6:
# 517 "data/maps/PinestampAllotments/scripts.pory"
	.string "And this is for you. It's only gathering\n"
	.string "dust here. It'd look better on your wall.$"

PinestampAllotments_EventScript_GotFurniture_Text_0:
# 526 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} received a\n"
	.string "{STR_VAR_1}!$"

PinestampAllotments_EventScript_GotFurniture_Text_1:
# 529 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's in the furniture catalogue at the\n"
	.string "cottage.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_0:
# 541 "data/maps/PinestampAllotments/scripts.pory"
	.string "My granddaughter's too old for this\n"
	.string "now, she says. Nobody's too old for it!\l"
	.string "You have it.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_1:
# 543 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've got two of these! So you can have\n"
	.string "one. The other one's mine, though.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_2:
# 545 "data/maps/PinestampAllotments/scripts.pory"
	.string "We bought a new television, and this old\n"
	.string "one still works. It's yours, if you've\l"
	.string "got the space.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_3:
# 547 "data/maps/PinestampAllotments/scripts.pory"
	.string "I had a go at something softer than\n"
	.string "pine. It was very strange. No splinters\l"
	.string "at all! Here.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_4:
# 549 "data/maps/PinestampAllotments/scripts.pory"
	.string "It looks like a bun before it goes in the\n"
	.string "oven, doesn't it? I saw it and thought\l"
	.string "of your cottage.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_5:
# 551 "data/maps/PinestampAllotments/scripts.pory"
	.string "I made this for you over the winter,\n"
	.string "dear. Combee kept sitting on it, so it's\l"
	.string "nicely worn in.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_6:
# 553 "data/maps/PinestampAllotments/scripts.pory"
	.string "This sat in the mill window for years.\n"
	.string "The flour never did it any harm. I'd like\l"
	.string "you to have it.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_7:
# 555 "data/maps/PinestampAllotments/scripts.pory"
	.string "I won this at a fair, and it's taken up\n"
	.string "half the cart ever since. Please, take\l"
	.string "it. It's a gift!$"

PinestampAllotments_EventScript_PerkNews_Text_0:
# 568 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're one of us now, you know. You\n"
	.string "ought to have my number.\p"
	.string "My granddaughter bought me a phone.\n"
	.string "I'll look in on your beds, and you can\l"
	.string "call me from anywhere to hear how\l"
	.string "they're doing.$"

PinestampAllotments_EventScript_PerkNews_Text_1:
# 571 "data/maps/PinestampAllotments/scripts.pory"
	.string "Uncle Seng was added to the Rotom\n"
	.string "Phone's contacts!$"

PinestampAllotments_EventScript_PerkNews_Text_2:
# 575 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're nice. You can fill my second\n"
	.string "stamp book, if you want!\p"
	.string "Whenever you bring somebody an order,\n"
	.string "they'll put a stamp in it. Show me when\l"
	.string "you've got five!$"

PinestampAllotments_EventScript_PerkNews_Text_3:
# 577 "data/maps/PinestampAllotments/scripts.pory"
	.string "I told everyone to give you two stamps\n"
	.string "an order from now on. I'm in charge of\l"
	.string "stamps, so they have to.$"

PinestampAllotments_EventScript_PerkNews_Text_4:
# 579 "data/maps/PinestampAllotments/scripts.pory"
	.string "My grandmother's grandmother saved\n"
	.string "these seeds. Pak choi, carrots and\l"
	.string "cabbages. I'd like you to have some.\p"
	.string "You'll pick one more from every patch,\n"
	.string "just as we always have.$"

PinestampAllotments_EventScript_PerkNews_Text_5:
# 581 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've taken such good care of them.\n"
	.string "Here, have the rest. There's some of\l"
	.string "every crop.\p"
	.string "Five generations of seeds! You'll pick\n"
	.string "one more from every patch, whatever\l"
	.string "you grow.$"

PinestampAllotments_EventScript_PerkNews_Text_6:
# 583 "data/maps/PinestampAllotments/scripts.pory"
	.string "I went by your cottage. That work table\n"
	.string "of yours wobbles! So I made you a new\l"
	.string "one.\p"
	.string "Solid pine. You'll get everything done in\n"
	.string "half the time.$"

PinestampAllotments_EventScript_PerkNews_Text_7:
# 585 "data/maps/PinestampAllotments/scripts.pory"
	.string "You can't farm on an empty stomach.\n"
	.string "Come and see me any day, and there'll be\l"
	.string "some toast for you.$"

PinestampAllotments_EventScript_PerkNews_Text_8:
# 587 "data/maps/PinestampAllotments/scripts.pory"
	.string "One of my Combee has taken a liking to\n"
	.string "your berry patch, dear. I think it's\l"
	.string "moving in!\p"
	.string "Look in on it every day. It'll have some\n"
	.string "Honey for you.$"

PinestampAllotments_EventScript_PerkNews_Text_9:
# 589 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've been good to me. From now on,\n"
	.string "when we swap, I'll put in half as much\l"
	.string "again.$"

PinestampAllotments_EventScript_PerkNews_Text_10:
# 591 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've been thinking. A third's a lot to\n"
	.string "keep from a friend. From now on, I'll only\l"
	.string "take a sixth of your flour.$"

PinestampAllotments_EventScript_PerkNews_Text_11:
# 593 "data/maps/PinestampAllotments/scripts.pory"
	.string "I don't show these to just anyone.\n"
	.string "Cabbages, strawberries and tomatoes!\l"
	.string "You can buy them from me any day now.$"

PinestampAllotments_EventScript_PerkNews_Text_12:
# 595 "data/maps/PinestampAllotments/scripts.pory"
	.string "All right, here's the good stuff.\n"
	.string "Pumpkins, sweetcorn and aubergines!\l"
	.string "That's every seed I have.\p"
	.string "And when we swap, I'll put in half as\n"
	.string "many again.$"

PinestampAllotments_EventScript_PerkNews_Text_13:
# 597 "data/maps/PinestampAllotments/scripts.pory"
	.string "Friends don't pay full price.\n"
	.string "Everything's a fifth off for you from\l"
	.string "now on.$"

PinestampAllotments_EventScript_Swap_Text_0:
# 615 "data/maps/PinestampAllotments/scripts.pory"
	.string "My swaps. What you give comes first,\n"
	.string "then what you get.$"

PinestampAllotments_EventScript_Swap_Text_1:
# 624 "data/maps/PinestampAllotments/scripts.pory"
	.string "Any kind will do, as long as it's five of\n"
	.string "the same. Which can you spare?$"

PinestampAllotments_EventScript_Swap_Text_2:
# 630 "data/maps/PinestampAllotments/scripts.pory"
	.string "Changed your mind? Something else,\n"
	.string "then?$"

PinestampAllotments_EventScript_Swap_Text_3:
# 636 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's a deal! Anything else?$"

PinestampAllotments_EventScript_Swap_Text_4:
# 638 "data/maps/PinestampAllotments/scripts.pory"
	.string "You haven't got enough of those.\n"
	.string "Something else?$"

PinestampAllotments_EventScript_Swap_Text_5:
# 640 "data/maps/PinestampAllotments/scripts.pory"
	.string "You haven't got room for any more of\n"
	.string "mine! Something else?$"

PinestampAllotments_EventScript_TycoonRefused_Text_0:
# 676 "data/maps/PinestampAllotments/scripts.pory"
	.string "So that's Grand Table. I've seen his\n"
	.string "sort before. Twenty years ago it was a\l"
	.string "golf course.\p"
	.string "You told him no, did you? Good. So did I.\n"
	.string "I've still got one of the balls.$"

PinestampAllotments_EventScript_TycoonRefused_Text_1:
# 678 "data/maps/PinestampAllotments/scripts.pory"
	.string "Everything on that new stall's got a\n"
	.string "stamp on it! “Grown in Pinestamp.” I've\l"
	.string "never seen so many.\p"
	.string "I've never seen them so neat, either.$"

PinestampAllotments_EventScript_TycoonRefused_Text_2:
# 680 "data/maps/PinestampAllotments/scripts.pory"
	.string "That tycoon's been to see me. He wanted\n"
	.string "to know who owns the land out there,\l"
	.string "where the beds are.\p"
	.string "He brought a fruit basket. There wasn't\n"
	.string "one thing in it from round here.$"

PinestampAllotments_EventScript_TycoonRefused_Text_3:
# 682 "data/maps/PinestampAllotments/scripts.pory"
	.string "He wanted shelves for that stall of his.\n"
	.string "Good pine, he said, and never mind the\l"
	.string "price. I told him I'd run out.\p"
	.string "There's a whole forest behind me. He\n"
	.string "wrote it down.$"

PinestampAllotments_EventScript_TycoonRefused_Text_4:
# 684 "data/maps/PinestampAllotments/scripts.pory"
	.string "Have you seen what he's asking for a\n"
	.string "loaf? It's less than I pay for the\l"
	.string "flour! I don't know how he does it.\p"
	.string "Thank you for saying no to him. We've all\n"
	.string "had a word, and there's a tenth extra in\l"
	.string "it for you, at every stall.$"

PinestampAllotments_EventScript_TycoonRefused_Text_5:
# 686 "data/maps/PinestampAllotments/scripts.pory"
	.string "Such nice manners, that tycoon. He\n"
	.string "bought a jar of everything, dear.\p"
	.string "Combee won't go near his stall, though.\n"
	.string "All that fruit, and not one of them will\l"
	.string "land on it.$"

PinestampAllotments_EventScript_TycoonRefused_Text_6:
# 688 "data/maps/PinestampAllotments/scripts.pory"
	.string "Grand Table wants all the flour I can\n"
	.string "grind. It's the biggest order I've had in\l"
	.string "years.\p"
	.string "I ought to be pleased. I keep telling\n"
	.string "myself that.$"

PinestampAllotments_EventScript_TycoonRefused_Text_7:
# 690 "data/maps/PinestampAllotments/scripts.pory"
	.string "He bought every seed on the cart! Then\n"
	.string "he asked me what they grow into.\p"
	.string "It's my best week in years. So why does\n"
	.string "it feel as if I've done something wrong?$"

PinestampAllotments_EventScript_TycoonHurt_Text_0:
# 698 "data/maps/PinestampAllotments/scripts.pory"
	.string "I hear you've signed up with him. Well,\n"
	.string "it's your field.\p"
	.string "Twenty years ago it was a golf course.\n"
	.string "One of us signed for that, too. We don't\l"
	.string "see much of him.$"

PinestampAllotments_EventScript_TycoonHurt_Text_1:
# 700 "data/maps/PinestampAllotments/scripts.pory"
	.string "You work for Grand Table now? Do you\n"
	.string "get the stamps free?\p"
	.string "Everybody's a bit cross with you. I'm\n"
	.string "only cross on market days.$"

PinestampAllotments_EventScript_TycoonHurt_Text_2:
# 702 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your name's on his contract, I hear. I'm\n"
	.string "not going to say anything about it.\p"
	.string "I'm just going to stand here and not\n"
	.string "say it.$"

PinestampAllotments_EventScript_TycoonHurt_Text_3:
# 704 "data/maps/PinestampAllotments/scripts.pory"
	.string "So you've gone in with him. I was halfway\n"
	.string "through carving you a Zigzagoon.\p"
	.string "I'll find something else to do with it. It\n"
	.string "might make a spoon.$"

PinestampAllotments_EventScript_TycoonHurt_Text_4:
# 706 "data/maps/PinestampAllotments/scripts.pory"
	.string "Oh. It's you. I saw your vegetables on\n"
	.string "his stall. They looked very nice.\p"
	.string "No, no. It's only business. I do know\n"
	.string "that.$"

PinestampAllotments_EventScript_TycoonHurt_Text_5:
# 708 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'm sure you had your reasons, dear. I\n"
	.string "told Combee so.\p"
	.string "They went very quiet.$"

PinestampAllotments_EventScript_TycoonHurt_Text_6:
# 710 "data/maps/PinestampAllotments/scripts.pory"
	.string "I can't say much, can I? He's my biggest\n"
	.string "order in years.\p"
	.string "It doesn't feel very good, though. Does\n"
	.string "it?$"

PinestampAllotments_EventScript_TycoonHurt_Text_7:
# 712 "data/maps/PinestampAllotments/scripts.pory"
	.string "You signed up with him, too? He's bought\n"
	.string "every seed I had.\p"
	.string "That makes two of us who can't look the\n"
	.string "baker in the eye.$"

PinestampAllotments_EventScript_TycoonEnded_Text_0:
# 722 "data/maps/PinestampAllotments/scripts.pory"
	.string "You tore it up? That took some doing.\n"
	.string "Sit down. Have some tea.\p"
	.string "The baker took it hardest. The\n"
	.string "beekeeper did, too, and so did my old\l"
	.string "neighbour. Put things right with those\l"
	.string "three, and the rest will come round.$"

PinestampAllotments_EventScript_TycoonEnded_Text_1:
# 724 "data/maps/PinestampAllotments/scripts.pory"
	.string "You ripped it up? The whole contract?\n"
	.string "Can I have a corner?\p"
	.string "Just the corner with the stamp on.$"

PinestampAllotments_EventScript_TycoonEnded_Text_2:
# 726 "data/maps/PinestampAllotments/scripts.pory"
	.string "So that's over with. Good. There were\n"
	.string "eleven of us at dinner, and nobody\l"
	.string "would say your name.\p"
	.string "You can bring me {STR_VAR_1}.\p"
	.string "I'll make soup for the lot of them.\n"
	.string "Nobody stays cross over soup.$"

PinestampAllotments_EventScript_TycoonEnded_Text_3:
# 728 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've broken it off? Then I'd better\n"
	.string "finish that Zigzagoon of yours.\p"
	.string "It's a spoon at the moment. Give me a\n"
	.string "while.$"

PinestampAllotments_EventScript_TycoonEnded_Text_4:
# 730 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've broken it off? I knew you would!\n"
	.string "Well, I hoped you would.\p"
	.string "If you want to make it up to me, I could\n"
	.string "do with {STR_VAR_1}.\p"
	.string "I'm going to bake until that stall of his\n"
	.string "looks silly.$"

PinestampAllotments_EventScript_TycoonEnded_Text_5:
# 732 "data/maps/PinestampAllotments/scripts.pory"
	.string "There you are, dear. I knew you'd see\n"
	.string "sense. Combee did, too.\p"
	.string "There is one little thing. I'm making jam\n"
	.string "for everybody he's upset. Could you\l"
	.string "find me {STR_VAR_1}?$"

PinestampAllotments_EventScript_TycoonEnded_Text_6:
# 734 "data/maps/PinestampAllotments/scripts.pory"
	.string "You got out, then. Good for you. I've\n"
	.string "told him he can have what I've ground\l"
	.string "already, and not one sack more.$"

PinestampAllotments_EventScript_TycoonEnded_Text_7:
# 736 "data/maps/PinestampAllotments/scripts.pory"
	.string "You tore it up? Just like that? I didn't\n"
	.string "know you could do that!\p"
	.string "I'm going to have to think about this.$"

PinestampAllotments_EventScript_TycoonDire_Text_0:
# 744 "data/maps/PinestampAllotments/scripts.pory"
	.string "I walked round the green last market\n"
	.string "day. Half the stalls had nobody at them.\l"
	.string "I counted twice.\p"
	.string "He doesn't have to buy the town, you\n"
	.string "see. He only has to wait. So let's not\l"
	.string "make it easy for him.$"

PinestampAllotments_EventScript_TycoonDire_Text_1:
# 746 "data/maps/PinestampAllotments/scripts.pory"
	.string "The kueh cart's stopped coming. I'd\n"
	.string "saved a whole page for kueh wrappers!$"

PinestampAllotments_EventScript_TycoonDire_Text_2:
# 748 "data/maps/PinestampAllotments/scripts.pory"
	.string "My youngest grandchild asked me if\n"
	.string "we're moving to the city. Five\l"
	.string "generations here, and there's a bag\l"
	.string "packed by the door.\p"
	.string "I looked inside. It's got a carrot in it.$"

PinestampAllotments_EventScript_TycoonDire_Text_3:
# 750 "data/maps/PinestampAllotments/scripts.pory"
	.string "I haven't sold a thing in two markets.\n"
	.string "He's got plastic Zigzagoon over there\l"
	.string "now.\p"
	.string "They don't even have splinters.$"

PinestampAllotments_EventScript_TycoonDire_Text_4:
# 752 "data/maps/PinestampAllotments/scripts.pory"
	.string "He wants to buy me out. I've got his\n"
	.string "letter here, all filled in. It only needs\l"
	.string "my name, and I've picked up the pen\l"
	.string "twice today.\p"
	.string "Don't let me do it. Sell something at the\n"
	.string "stalls, or fill an order. Just let me see\l"
	.string "that somebody's still buying from us.$"

PinestampAllotments_EventScript_TycoonDire_Text_5:
# 756 "data/maps/PinestampAllotments/scripts.pory"
	.string "And half of it's yours! What would I\n"
	.string "have told you?$"

PinestampAllotments_EventScript_TycoonDire_Text_6:
# 759 "data/maps/PinestampAllotments/scripts.pory"
	.string "I took all my jam home again, dear. Every\n"
	.string "last jar.\p"
	.string "Combee aren't dancing. They always\n"
	.string "dance at this time of year.$"

PinestampAllotments_EventScript_TycoonDire_Text_7:
# 761 "data/maps/PinestampAllotments/scripts.pory"
	.string "He's dropped his price. Take it or leave\n"
	.string "it, he says. Who else is there?\p"
	.string "There used to be everybody else. That's\n"
	.string "who.$"

PinestampAllotments_EventScript_TycoonDire_Text_8:
# 763 "data/maps/PinestampAllotments/scripts.pory"
	.string "He doesn't want any more seeds. He\n"
	.string "never planted the first lot! They're\l"
	.string "still in the van.\p"
	.string "What sort of farm doesn't need seeds?$"

PinestampAllotments_EventScript_TycoonAfter_Text_0:
# 771 "data/maps/PinestampAllotments/scripts.pory"
	.string "That's him gone, then. The golf course\n"
	.string "took us three years. You're quicker\l"
	.string "than we were.\p"
	.string "That pitch across the lane's empty\n"
	.string "again. Somebody ought to do something\l"
	.string "with it, one of these days.$"

PinestampAllotments_EventScript_TycoonAfter_Text_1:
# 773 "data/maps/PinestampAllotments/scripts.pory"
	.string "I got one of his stamps before he left!\n"
	.string "It's a fake, so that makes it evidence.\p"
	.string "I've got two stamps now! One of them's a\n"
	.string "crime!$"

PinestampAllotments_EventScript_TycoonAfter_Text_2:
# 775 "data/maps/PinestampAllotments/scripts.pory"
	.string "He doesn't want the land any more.\n"
	.string "Nobody's going to put anything on\l"
	.string "those beds but muck.\p"
	.string "I've kept the fruit basket. It's a good\n"
	.string "basket.$"

PinestampAllotments_EventScript_TycoonAfter_Text_3:
# 777 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've carved him, look! That's his face\n"
	.string "when the Co-op sold more than he did. I\l"
	.string "think I got the eyebrows just right.$"

PinestampAllotments_EventScript_TycoonAfter_Text_4:
# 779 "data/maps/PinestampAllotments/scripts.pory"
	.string "I put his letter in the oven. It burned\n"
	.string "beautifully. I got two trays of buns\l"
	.string "out of it!\p"
	.string "Everybody's back at the stalls. Thank\n"
	.string "you. I mean it.$"

PinestampAllotments_EventScript_TycoonAfter_Text_5:
# 781 "data/maps/PinestampAllotments/scripts.pory"
	.string "Combee were all over that empty pitch\n"
	.string "this morning, dear. Dancing!\p"
	.string "I think they were being rude.$"

PinestampAllotments_EventScript_TycoonAfter_Text_6:
# 783 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'm back to grinding for people who eat\n"
	.string "the bread. It's a smaller order. I sleep\l"
	.string "better, though.$"

PinestampAllotments_EventScript_TycoonAfter_Text_7:
# 785 "data/maps/PinestampAllotments/scripts.pory"
	.string "He went off without his seeds, so I've\n"
	.string "sold them all over again. He's the best\l"
	.string "customer I've ever had!$"

PinestampAllotments_EventScript_Favour_Text_0:
# 794 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's {STR_VAR_1} I'm after. There's\n"
	.string "no hurry.\p"
	.string "You've got this many so far:\n"
	.string "{STR_VAR_3}$"

PinestampAllotments_EventScript_Favour_Text_1:
# 797 "data/maps/PinestampAllotments/scripts.pory"
	.string "Is that {STR_VAR_1}? For me?$"

PinestampAllotments_EventScript_Favour_Text_2:
# 799 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'll keep. You know where I am.$"

PinestampAllotments_EventScript_Favour_Text_3:
# 805 "data/maps/PinestampAllotments/scripts.pory"
	.string "Here's ¥{STR_VAR_2}.\n"
	.string "I won't hear a word about it!$"

PinestampAllotments_EventScript_Favour_Text_4:
# 808 "data/maps/PinestampAllotments/scripts.pory"
	.string "Look at it all! As far as I'm concerned,\n"
	.string "you never signed a thing. I'm with you.$"

PinestampAllotments_EventScript_Favour_Text_5:
# 810 "data/maps/PinestampAllotments/scripts.pory"
	.string "Oh, aren't they lovely? You'll have the\n"
	.string "first jar, dear. Combee and I are right\l"
	.string "behind you.$"

PinestampAllotments_EventScript_Favour_Text_6:
# 812 "data/maps/PinestampAllotments/scripts.pory"
	.string "That'll do nicely. I'll tell them who\n"
	.string "brought it, too. All eleven of them. You\l"
	.string "can count on us.$"

PinestampAllotments_EventScript_SengsAdvice_Text_0:
# 828 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're in and out of that stall of his.\n"
	.string "If I were you, I'd want to see his books.$"

PinestampAllotments_EventScript_SengsAdvice_Text_1:
# 830 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nobody sells that cheap and grows it,\n"
	.string "too. Ask around town. Somebody must\l"
	.string "have noticed something.$"

PinestampAllotments_EventScript_SengsAdvice_Text_2:
# 833 "data/maps/PinestampAllotments/scripts.pory"
	.string "Crates by the trucks, over at Changu\n"
	.string "Airport? I'd go and have a look at\l"
	.string "those.$"

PinestampAllotments_EventScript_SengsAdvice_Text_3:
# 835 "data/maps/PinestampAllotments/scripts.pory"
	.string "So none of it's from here! Then you'd\n"
	.string "better tear up that contract, before\l"
	.string "we do anything else.$"

PinestampAllotments_EventScript_SengsAdvice_Text_4:
# 837 "data/maps/PinestampAllotments/scripts.pory"
	.string "The baker, the beekeeper and my old\n"
	.string "neighbour. Put things right with them,\l"
	.string "and we can make a start.$"

PinestampAllotments_EventScript_SengsAdvice_Text_5:
# 841 "data/maps/PinestampAllotments/scripts.pory"
	.string "We outsold him, and he's still there!\n"
	.string "Somebody had better go and tell him it's\l"
	.string "over.$"

PinestampAllotments_EventScript_SengsAdvice_Text_6:
# 843 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's the Co-op's turn, next market day.\n"
	.string "Fill up your store. We'll sell the lot!$"

PinestampAllotments_EventScript_SengsAdvice_Text_7:
# 846 "data/maps/PinestampAllotments/scripts.pory"
	.string "Anything you need?$"

PinestampAllotments_EventScript_PlanCoOp_Text_0:
# 852 "data/maps/PinestampAllotments/scripts.pory"
	.string "Let's see that label. “Product of\n"
	.string "Galar”! He's never grown so much as a\l"
	.string "bean sprout.\p"
	.string "It comes in by the crate, he sticks our\n"
	.string "name on it, and we're the ones going out\l"
	.string "of business.$"

PinestampAllotments_EventScript_PlanCoOp_Text_1:
# 853 "data/maps/PinestampAllotments/scripts.pory"
	.string "Well, I've had a word with the others.\n"
	.string "One market, with every stall together.\l"
	.string "The Pinestamp Co-op!\p"
	.string "If we outsell him with his own customers\n"
	.string "watching, what's he got left?$"

PinestampAllotments_EventScript_PlanCoOp_Text_2:
# 854 "data/maps/PinestampAllotments/scripts.pory"
	.string "We'll want plenty to sell, so fill that\n"
	.string "store of yours. Shall I tell them it's\l"
	.string "on?$"

PinestampAllotments_EventScript_PlanCoOp_Text_3:
# 856 "data/maps/PinestampAllotments/scripts.pory"
	.string "No hurry. They've waited this long.$"

PinestampAllotments_EventScript_PlanCoOp_Text_4:
# 861 "data/maps/PinestampAllotments/scripts.pory"
	.string "Next market day, then! Whatever you\n"
	.string "sell, at any of the stalls, counts for\l"
	.string "all of us.\p"
	.string "We need to sell: {STR_VAR_2}\p"
	.string "Golf course, my foot.$"

PinestampAllotments_EventScript_LeftBehind_Text_0:
# 869 "data/maps/PinestampAllotments/scripts.pory"
	.string "That tycoon dropped this on the green.\n"
	.string "You'd better have it.$"

PinestampAllotments_EventScript_MakeThings_Text_0:
# 884 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} ×{STR_VAR_2}:\n"
	.string "finished!\p"
	.string "It all went into the Bag.$"

PinestampAllotments_EventScript_MakeThings_Text_1:
# 886 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} ×{STR_VAR_2}:\n"
	.string "finished!\p"
	.string "It all went into the farm store.$"

PinestampAllotments_EventScript_MakeThings_Text_2:
# 892 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}: all done, but there's\n"
	.string "no room for any more in the Bag.$"

PinestampAllotments_EventScript_MakeThings_Text_3:
# 894 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}: all done, but there's\n"
	.string "no room for any more in the farm store.$"

PinestampAllotments_EventScript_MakeThings_Text_4:
# 897 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like to make?\n"
	.string "There's enough for this many of each.$"

PinestampAllotments_EventScript_MakeThings_Text_5:
# 905 "data/maps/PinestampAllotments/scripts.pory"
	.string "Still being made:$"

PinestampAllotments_EventScript_MakeOne_Text_0:
# 926 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. For each one, you need:\n"
	.string "{STR_VAR_2}.\p"
	.string "There aren't enough in the Bag.$"

PinestampAllotments_EventScript_MakeOne_Text_1:
# 928 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. For each one, you need:\n"
	.string "{STR_VAR_2}.\p"
	.string "There isn't enough in the farm store.$"

PinestampAllotments_EventScript_MakeOne_Text_2:
# 932 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've got four things on the go\n"
	.string "already. Something else has to finish\l"
	.string "first.$"

PinestampAllotments_EventScript_MakeOne_Text_3:
# 937 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. Each one needs:\n"
	.string "{STR_VAR_2}.\p"
	.string "Which Berries will you use?$"

PinestampAllotments_EventScript_MakeOne_Text_4:
# 946 "data/maps/PinestampAllotments/scripts.pory"
	.string "There aren't enough of those. It takes\n"
	.string "five of one kind.$"

PinestampAllotments_EventScript_MakeOne_Text_5:
# 949 "data/maps/PinestampAllotments/scripts.pory"
	.string "How many?$"

PinestampAllotments_EventScript_MakeOne_Text_6:
# 951 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. Each one needs:\n"
	.string "{STR_VAR_2}.\p"
	.string "How many?$"

PinestampAllotments_EventScript_MakeOne_Text_7:
# 961 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} got started. It'll be ready\n"
	.string "in {STR_VAR_3}.$"

PinestampAllotments_EventScript_Mix_Text_0:
# 969 "data/maps/PinestampAllotments/scripts.pory"
	.string "It takes at least two things from the\n"
	.string "farm store to try anything.$"

PinestampAllotments_EventScript_Mix_Text_1:
# 972 "data/maps/PinestampAllotments/scripts.pory"
	.string "Put two or three things together, and\n"
	.string "see what they might make.\p"
	.string "What's first?$"

PinestampAllotments_EventScript_Mix_Text_2:
# 981 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}.\n"
	.string "What else?$"

PinestampAllotments_EventScript_Mix_Text_3:
# 990 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}…$"

PinestampAllotments_EventScript_Mix_Text_4:
# 996 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} came up with a recipe!\n"
	.string "{STR_VAR_1}$"

PinestampAllotments_EventScript_Mix_Text_5:
# 1000 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'll need an oven or a stove. The\n"
	.string "cottage has both!\p"
	.string "Everything went back in the store.$"

PinestampAllotments_EventScript_Mix_Text_6:
# 1002 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'll need an oven or a stove. Any of the\n"
	.string "stalls' kitchens would do.\p"
	.string "Everything went back in the store.$"

PinestampAllotments_EventScript_Mix_Text_7:
# 1004 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'll need a kitchen, though. Uncle Seng\n"
	.string "could have one put in, or somebody at\l"
	.string "the market might share theirs with a\l"
	.string "partner.\p"
	.string "Everything went back in the store.$"

PinestampAllotments_EventScript_Mix_Text_8:
# 1007 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}! But {PLAYER} knows\n"
	.string "that one already.\p"
	.string "Everything went back in the store.$"

PinestampAllotments_EventScript_Mix_Text_9:
# 1009 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's nearly something. They go\n"
	.string "together, but the amounts aren't right.\p"
	.string "Everything went back in the store.$"

PinestampAllotments_EventScript_Mix_Text_10:
# 1011 "data/maps/PinestampAllotments/scripts.pory"
	.string "No. Those don't go together at all.\p"
	.string "Everything went back in the store.$"

PinestampAllotments_EventScript_StallNews_Text_0:
# 1023 "data/maps/PinestampAllotments/scripts.pory"
	.string "Here's your share of the takings:\n"
	.string "¥{STR_VAR_1}.\p"
	.string "Don't spend it all on seeds!$"

PinestampAllotments_EventScript_StallNews_Text_1:
# 1029 "data/maps/PinestampAllotments/scripts.pory"
	.string "Right, sleeves up! Watch closely, I'll\n"
	.string "only drop it once.$"

PinestampAllotments_EventScript_StallNews_Text_2:
# 1031 "data/maps/PinestampAllotments/scripts.pory"
	.string "Come round here, dear, and I'll show you\n"
	.string "how it's done. Mind, it's hot.$"

PinestampAllotments_EventScript_StallNews_Text_3:
# 1033 "data/maps/PinestampAllotments/scripts.pory"
	.string "Grandmother said never to tell anybody.\n"
	.string "But a partner isn't anybody!$"

PinestampAllotments_EventScript_StallNews_Text_4:
# 1035 "data/maps/PinestampAllotments/scripts.pory"
	.string "People think I only sell vegetables. Let\n"
	.string "me show you what to do with them.$"

PinestampAllotments_EventScript_StallNews_Text_5:
# 1041 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} learnt a recipe!\n"
	.string "{STR_VAR_1}$"

PinestampAllotments_EventScript_Stake_Text_0:
# 1058 "data/maps/PinestampAllotments/scripts.pory"
	.string "A partner? You know, I could use one.\n"
	.string "These ovens cost more than my house!$"

PinestampAllotments_EventScript_Stake_Text_1:
# 1060 "data/maps/PinestampAllotments/scripts.pory"
	.string "A partner, dear? What a lovely idea. I've\n"
	.string "only got the one pair of hands.$"

PinestampAllotments_EventScript_Stake_Text_2:
# 1062 "data/maps/PinestampAllotments/scripts.pory"
	.string "A partner? Grandmother always said to\n"
	.string "find one who grows things.$"

PinestampAllotments_EventScript_Stake_Text_3:
# 1064 "data/maps/PinestampAllotments/scripts.pory"
	.string "A partner? You do grow half of what's on\n"
	.string "here already.$"

PinestampAllotments_EventScript_Stake_Text_4:
# 1066 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'd be ¥{STR_VAR_1}. You could use\n"
	.string "my kitchen, and I'd teach you a recipe.\p"
	.string "And I'd pay you a tenth more for\n"
	.string "whatever you bring me.$"

PinestampAllotments_EventScript_Stake_Text_5:
# 1068 "data/maps/PinestampAllotments/scripts.pory"
	.string "You'd get a tenth off your seeds, too.$"

PinestampAllotments_EventScript_Stake_Text_6:
# 1070 "data/maps/PinestampAllotments/scripts.pory"
	.string "Shall we shake on it?$"

PinestampAllotments_EventScript_Stake_Text_7:
# 1074 "data/maps/PinestampAllotments/scripts.pory"
	.string "Go halves on the whole bakery? It'd be\n"
	.string "¥{STR_VAR_1}.\p"
	.string "You'd get a share of the takings from\n"
	.string "every market, and my pumpkin tart\l"
	.string "recipe. Nobody's ever had that one!$"

PinestampAllotments_EventScript_Stake_Text_8:
# 1076 "data/maps/PinestampAllotments/scripts.pory"
	.string "Half the stall, dear? It'd be\n"
	.string "¥{STR_VAR_1}.\p"
	.string "There'd be a share of the takings from\n"
	.string "every market. And I'd show you my\l"
	.string "strawberry jam. The real one.$"

PinestampAllotments_EventScript_Stake_Text_9:
# 1078 "data/maps/PinestampAllotments/scripts.pory"
	.string "Half the cart? It'd be ¥{STR_VAR_1}.\p"
	.string "You'd get a share of the takings from\n"
	.string "every market. You can have the left\l"
	.string "wheel, too.\p"
	.string "And Grandmother's pumpkin kueh! It\n"
	.string "wants rice flour, mind. Nothing else will\l"
	.string "do.$"

PinestampAllotments_EventScript_Stake_Text_10:
# 1080 "data/maps/PinestampAllotments/scripts.pory"
	.string "Go halves on the stall? It'd be\n"
	.string "¥{STR_VAR_1}.\p"
	.string "You'd get a share of the takings from\n"
	.string "every market, rain or shine.\p"
	.string "And I'd show you how my family wraps\n"
	.string "rice dumplings. You'd need the rice, of\l"
	.string "course.$"

PinestampAllotments_EventScript_Stake_Text_11:
# 1082 "data/maps/PinestampAllotments/scripts.pory"
	.string "What do you say?$"

PinestampAllotments_EventScript_Stake_Text_12:
# 1086 "data/maps/PinestampAllotments/scripts.pory"
	.string "Well, think it over. I'm not going\n"
	.string "anywhere.$"

PinestampAllotments_EventScript_Stake_Text_13:
# 1092 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah. That's a bit more than you've got on\n"
	.string "you. Another time!$"

PinestampAllotments_EventScript_Stake_Text_14:
# 1100 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} is a partner now!$"

PinestampAllotments_EventScript_Stake_Text_15:
# 1102 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} is a co-owner now!$"

PinestampAllotments_EventScript_Grind_Text_0:
# 1141 "data/maps/PinestampAllotments/scripts.pory"
	.string "Bring me some wheat and I'll grind it\n"
	.string "while you wait. It isn't worth starting\l"
	.string "the stones for less than three.$"

PinestampAllotments_EventScript_Grind_Text_1:
# 1144 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'll grind it while you wait, and keep a\n"
	.string "little for my trouble. How much?$"

PinestampAllotments_EventScript_Grind_Text_2:
# 1152 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've got nowhere to put that much\n"
	.string "flour! Use some up first.$"

PinestampAllotments_EventScript_Grind_Text_3:
# 1156 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! Fresh from the stones.\n"
	.string "Flour: {STR_VAR_1}\p"
	.string "The baker will want that, if you don't.$"

PinestampAllotments_EventScript_Miller_Text_0:
# 1165 "data/maps/PinestampAllotments/scripts.pory"
	.string "I run the mill, down the valley. I come up\n"
	.string "for the wheat, when there is any.$"

PinestampAllotments_EventScript_Miller_Text_1:
# 1175 "data/maps/PinestampAllotments/scripts.pory"
	.string "Don't mind the flour. It gets\n"
	.string "everywhere. I've found it in my shoes.$"

PinestampAllotments_EventScript_Miller_Text_2:
# 1176 "data/maps/PinestampAllotments/scripts.pory"
	.string "Straw, old Berries, all sorts. It goes on\n"
	.string "my heap and comes out as compost. Care\l"
	.string "to swap?$"

PinestampAllotments_EventScript_Miller_Text_3:
# 1177 "data/maps/PinestampAllotments/scripts.pory"
	.string "Fresh bread's all very well. But fried\n"
	.string "aubergine, now that's a meal.$"

PinestampAllotments_EventScript_Miller_Text_4:
# 1186 "data/maps/PinestampAllotments/scripts.pory"
	.string "Mind how you go.$"

PinestampAllotments_EventScript_SeedMerchant_Text_0:
# 1196 "data/maps/PinestampAllotments/scripts.pory"
	.string "Seeds, seeds, seeds! You look like\n"
	.string "somebody who needs a garden. Have a\l"
	.string "word with Uncle Seng.$"

PinestampAllotments_EventScript_SeedMerchant_Text_1:
# 1206 "data/maps/PinestampAllotments/scripts.pory"
	.string "Every one of these is a whole plant,\n"
	.string "folded up very small. Isn't that\l"
	.string "something?$"

PinestampAllotments_EventScript_SeedMerchant_Text_2:
# 1207 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've carried tomato seeds over three\n"
	.string "mountains. I've hardly ever tasted a\l"
	.string "tomato.$"

PinestampAllotments_EventScript_SeedMerchant_Text_3:
# 1208 "data/maps/PinestampAllotments/scripts.pory"
	.string "I buy as well as sell. It's only half what\n"
	.string "the market pays, but I'm here every day.$"

PinestampAllotments_EventScript_SeedMerchant_Text_4:
# 1215 "data/maps/PinestampAllotments/scripts.pory"
	.string "They come in packets of six. Which would\n"
	.string "you like?$"

PinestampAllotments_EventScript_SeedMerchant_Text_5:
# 1221 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's nothing in your store to sell!\n"
	.string "I'll take anything, for half what the\l"
	.string "market pays.$"

PinestampAllotments_EventScript_SeedMerchant_Text_6:
# 1223 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'll take anything off your hands, but I\n"
	.string "only pay half what the market does.$"

PinestampAllotments_EventScript_SeedMerchant_Text_7:
# 1229 "data/maps/PinestampAllotments/scripts.pory"
	.string "Happy planting!$"

PinestampAllotments_EventScript_Combee_Text_0:
# 1240 "data/maps/PinestampAllotments/scripts.pory"
	.string "Combee: Bzzz! Bzz!$"

PinestampAllotments_EventScript_Combee_Text_1:
# 1247 "data/maps/PinestampAllotments/scripts.pory"
	.string "Combee has brought some Honey!$"

PinestampAllotments_EventScript_Combee_Text_2:
# 1251 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's busy with the berry trees. There'll\n"
	.string "be more Honey tomorrow.$"

PinestampAllotments_EventScript_SeedShop_Text_0:
# 1271 "data/maps/PinestampAllotments/scripts.pory"
	.string "Thank you! Anything else?$"

PinestampAllotments_EventScript_SeedShop_Text_1:
# 1273 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're a bit short for those. Something\n"
	.string "else?$"

PinestampAllotments_EventScript_SeedShop_Text_2:
# 1275 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've got plenty of those already!\n"
	.string "Something else?$"

PinestampAllotments_EventScript_FurnitureShop_Text_0:
# 1296 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'll be in your catalogue at the\n"
	.string "cottage. Anything else?$"

PinestampAllotments_EventScript_FurnitureShop_Text_1:
# 1298 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're a bit short for that one.\n"
	.string "Something else?$"

PinestampAllotments_EventScript_FurnitureShop_Text_2:
# 1300 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your catalogue hasn't got a page left\n"
	.string "for one of those! Something else?$"

PinestampAllotments_EventScript_SellGoods_Text_0:
# 1315 "data/maps/PinestampAllotments/scripts.pory"
	.string "What are you selling?$"

PinestampAllotments_EventScript_SellGoods_Text_1:
# 1324 "data/maps/PinestampAllotments/scripts.pory"
	.string "The whole lot? Are you sure?$"

PinestampAllotments_EventScript_SellGoods_Text_2:
# 1332 "data/maps/PinestampAllotments/scripts.pory"
	.string "That's ¥{STR_VAR_2}. Thank you!$"

PinestampAllotments_EventScript_SellGoods_Text_3:
# 1338 "data/maps/PinestampAllotments/scripts.pory"
	.string "The Pinestamp Co-op has outsold Grand\n"
	.string "Table!$"

PinestampAllotments_EventScript_SellGoods_Text_4:
# 1341 "data/maps/PinestampAllotments/scripts.pory"
	.string "Across the lane, a certain tycoon has\n"
	.string "stopped smiling.$"

PinestampAllotments_EventScript_HowMany_Text_0:
# 1355 "data/maps/PinestampAllotments/scripts.pory"
	.string "Everybody's asking for {STR_VAR_2}\n"
	.string "today! I'll pay extra. How many?$"

PinestampAllotments_EventScript_HowMany_Text_1:
# 1357 "data/maps/PinestampAllotments/scripts.pory"
	.string "Every stall's full of {STR_VAR_2}\n"
	.string "today, so I can't pay much. How many?$"

PinestampAllotments_EventScript_HowMany_Text_2:
# 1359 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've had a lot of {STR_VAR_2} today,\n"
	.string "so I can't pay as much now. How many?$"

PinestampAllotments_EventScript_HowMany_Text_3:
# 1361 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah, {STR_VAR_2}! How many?$"

PinestampAllotments_EventScript_Plot_Text_0:
# 1376 "data/maps/PinestampAllotments/scripts.pory"
	.string "Dark, crumbly soil, raked ready for\n"
	.string "somebody.$"

PinestampAllotments_EventScript_Plot_Text_1:
# 1378 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's ready, but you don't have any\n"
	.string "seeds.$"

PinestampAllotments_EventScript_Plot_Text_2:
# 1386 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's nice and damp.$"

PinestampAllotments_EventScript_Plot_Text_3:
# 1392 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's more ready to pick. Harvest the\n"
	.string "whole bed with the tractor?$"

PinestampAllotments_EventScript_Plot_Text_4:
# 1399 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} harvested the whole bed,\n"
	.string "{STR_VAR_1} things in all!\p"
	.string "They all went into the farm store.$"

PinestampAllotments_EventScript_Plot_Text_5:
# 1401 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} harvested {STR_VAR_2}\n"
	.string "×{STR_VAR_1}, and some straw!\p"
	.string "It all went into the farm store.$"

PinestampAllotments_EventScript_Plot_Text_6:
# 1403 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} harvested {STR_VAR_2}\n"
	.string "×{STR_VAR_1}!\p"
	.string "It all went into the farm store.$"

PinestampAllotments_EventScript_Plot_Text_7:
# 1406 "data/maps/PinestampAllotments/scripts.pory"
	.string "Something's been nibbling, though.\n"
	.string "There's a bite missing.$"

PinestampAllotments_EventScript_Plot_Text_8:
# 1410 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}, ready to pick. But\n"
	.string "there's no room for any more in the farm\l"
	.string "store.$"

PinestampAllotments_EventScript_TimeLeft_Text_0:
# 1419 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. Ready to pick within\n"
	.string "the hour.$"

PinestampAllotments_EventScript_TimeLeft_Text_1:
# 1421 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. Ready to pick in about\n"
	.string "{STR_VAR_3} hours.$"

PinestampAllotments_EventScript_TimeLeft_Text_2:
# 1425 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's covered in {STR_VAR_1}.$"

PinestampAllotments_EventScript_OfferMulch_Text_0:
# 1436 "data/maps/PinestampAllotments/scripts.pory"
	.string "Spread some mulch along this row?$"

PinestampAllotments_EventScript_OfferMulch_Text_1:
# 1440 "data/maps/PinestampAllotments/scripts.pory"
	.string "Which would you like to use?$"

PinestampAllotments_EventScript_SpreadMulch_Text_0:
# 1456 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "Spread a bag of {STR_VAR_1} along\n"
	.string "the whole row?$"

PinestampAllotments_EventScript_SpreadMulch_Text_1:
# 1458 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "Patches still to cover: {STR_VAR_3}\n"
	.string "of 6.\p"
	.string "Use a bag of {STR_VAR_1}?$"

PinestampAllotments_EventScript_SpreadMulch_Text_2:
# 1464 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} spread the {STR_VAR_1}.$"

PinestampAllotments_EventScript_Extras_Text_0:
# 1486 "data/maps/PinestampAllotments/scripts.pory"
	.string "There were good seeds to keep, too.\n"
	.string "Seeds saved: {STR_VAR_1}$"

PinestampAllotments_EventScript_Extras_Text_1:
# 1488 "data/maps/PinestampAllotments/scripts.pory"
	.string "And something else had come up!\p"
	.string "It left {STR_VAR_1} {STR_VAR_2}\n"
	.string "seeds.$"

PinestampAllotments_EventScript_Extras_Text_2:
# 1490 "data/maps/PinestampAllotments/scripts.pory"
	.string "And something else had come up in among\n"
	.string "them!\p"
	.string "{PLAYER} found {STR_VAR_2}\n"
	.string "×{STR_VAR_1}!$"

PinestampAllotments_EventScript_Extras_Text_3:
# 1492 "data/maps/PinestampAllotments/scripts.pory"
	.string "The roots are still alive in the Gooey\n"
	.string "Mulch. It's coming up again!$"

PinestampAllotments_EventScript_Sow_Text_0:
# 1500 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like to sow here?$"

PinestampAllotments_EventScript_Sow_Text_1:
# 1511 "data/maps/PinestampAllotments/scripts.pory"
	.string "Sow the whole bed with the tractor?$"

PinestampAllotments_EventScript_Sow_Text_2:
# 1517 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} sowed {STR_VAR_2} in\n"
	.string "{STR_VAR_1} patches.$"

PinestampAllotments_EventScript_Sow_Text_3:
# 1519 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} sowed some {STR_VAR_2}.$"

PinestampAllotments_EventScript_Sow_Text_4:
# 1523 "data/maps/PinestampAllotments/scripts.pory"
	.string "Dig in some compost?\n"
	.string "You have: {STR_VAR_3}$"

PinestampAllotments_EventScript_Sow_Text_5:
# 1527 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} dug in some compost.$"

PinestampAllotments_EventScript_OfferWater_Text_0:
# 1539 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's dry.$"

PinestampAllotments_EventScript_OfferWater_Text_1:
# 1545 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's dry. Water the whole row?$"

PinestampAllotments_EventScript_OfferWater_Text_2:
# 1547 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's dry. Water it with the Wailmer\n"
	.string "Pail?$"

PinestampAllotments_EventScript_Store_Text_0:
# 1577 "data/maps/PinestampAllotments/scripts.pory"
	.string "Sacks of seed, stacked up under a\n"
	.string "sheet.$"

PinestampAllotments_EventScript_Store_Text_1:
# 1583 "data/maps/PinestampAllotments/scripts.pory"
	.string "The farm store. There's nothing in it\n"
	.string "yet.$"

PinestampAllotments_EventScript_Store_Text_2:
# 1585 "data/maps/PinestampAllotments/scripts.pory"
	.string "The farm store.$"

PinestampAllotments_EventScript_Store_Text_3:
# 1595 "data/maps/PinestampAllotments/scripts.pory"
	.string "You don't have any seeds.$"

PinestampAllotments_EventScript_Store_Text_4:
# 1597 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your seeds.$"

PinestampAllotments_EventScript_Pack_Text_0:
# 1612 "data/maps/PinestampAllotments/scripts.pory"
	.string "Put some {STR_VAR_2} in the Bag?\n"
	.string "They'll be for you and your Pokémon, not\l"
	.string "for selling at the market.$"

PinestampAllotments_EventScript_Pack_Text_1:
# 1622 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} put {STR_VAR_1}\n"
	.string "×{STR_VAR_2} in the Bag.$"

PinestampAllotments_EventScript_Pack_Text_2:
# 1624 "data/maps/PinestampAllotments/scripts.pory"
	.string "There isn't enough room in the Bag.$"

PinestampAllotments_EventScript_Barn_Text_0:
# 1630 "data/maps/PinestampAllotments/scripts.pory"
	.string "The barn. It smells of hay and flour.$"

PinestampAllotments_EventScript_Barn_Text_1:
# 1632 "data/maps/PinestampAllotments/scripts.pory"
	.string "Farm store$"

PinestampAllotments_EventScript_Barn_Text_2:
# 1632 "data/maps/PinestampAllotments/scripts.pory"
	.string "Hand mill$"

PinestampAllotments_EventScript_Barn_Text_3:
# 1632 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nothing$"

PinestampAllotments_EventScript_Overgrown_Text_0:
# 1651 "data/maps/PinestampAllotments/scripts.pory"
	.string "Knee-high grass and brambles. There\n"
	.string "might be another bed under there.$"

PinestampAllotments_EventScript_Overgrown_Text_1:
# 1653 "data/maps/PinestampAllotments/scripts.pory"
	.string "The brush is taller than you are. You\n"
	.string "can just see the edge of a roof.$"

PinestampAllotments_EventScript_Overgrown_Text_2:
# 1655 "data/maps/PinestampAllotments/scripts.pory"
	.string "Brambles, and rocks under the brambles.\n"
	.string "It'd take somebody strong to clear\l"
	.string "this.$"

PinestampAllotments_EventScript_Overgrown_Text_3:
# 1657 "data/maps/PinestampAllotments/scripts.pory"
	.string "Old trees, grown right into each other.\n"
	.string "Nobody's been through here in years.$"

PinestampAllotments_EventScript_Overgrown_Text_4:
# 1672 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} looks ready to help. Ask\n"
	.string "{STR_VAR_1} to clear it?$"

PinestampAllotments_EventScript_Overgrown_Text_5:
# 1677 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} gives the biggest tree\n"
	.string "a shove, but it won't budge.\p"
	.string "It's at level {STR_VAR_2}. It might\n"
	.string "manage at level 50.$"

PinestampAllotments_EventScript_Rockfall_Text_0:
# 1687 "data/maps/PinestampAllotments/scripts.pory"
	.string "A rockfall. The path north is completely\n"
	.string "blocked.$"

PinestampAllotments_EventScript_Rockfall_Text_1:
# 1694 "data/maps/PinestampAllotments/scripts.pory"
	.string "Everybody in town has said they'd help\n"
	.string "to shift it. Call them together?$"

PinestampAllotments_EventScript_Rockfall_Text_2:
# 1702 "data/maps/PinestampAllotments/scripts.pory"
	.string "Everybody in town would help to shift\n"
	.string "it. But there's nowhere for them to\l"
	.string "stand until the brush on the road has\l"
	.string "been cleared.$"

PinestampAllotments_EventScript_Rockfall_Text_3:
# 1705 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's a list pinned to a post.\n"
	.string "“Many hands needed! Four hearts each.”$"

PinestampAllotments_EventScript_AllTogether_Text_0:
# 1744 "data/maps/PinestampAllotments/scripts.pory"
	.string "SENG: Look at that. All eight of us!\p"
	.string "I've known this town my whole life, and\n"
	.string "I've never seen it turn out for anybody\l"
	.string "like this.$"

PinestampAllotments_EventScript_AllTogether_Text_1:
# 1748 "data/maps/PinestampAllotments/scripts.pory"
	.string "SENG: Right! Find something to hold on\n"
	.string "to.\p"
	.string "All together now! One, two… HEAVE!$"

PinestampAllotments_EventScript_AllTogether_Text_2:
# 1781 "data/maps/PinestampAllotments/scripts.pory"
	.string "The north path is open!$"

PinestampAllotments_EventScript_AllTogether_Text_3:
# 1787 "data/maps/PinestampAllotments/scripts.pory"
	.string "SENG: There were rice terraces at the\n"
	.string "end of that, when I was a boy. Four of\l"
	.string "them, right up to the spring.\p"
	.string "My mother planted the bottom one every\n"
	.string "year.$"

PinestampAllotments_EventScript_AllTogether_Text_4:
# 1788 "data/maps/PinestampAllotments/scripts.pory"
	.string "They'll be in a state by now. But the\n"
	.string "water never stopped, and that's the\l"
	.string "hard part done.\p"
	.string "Come up when you're ready. I want to see\n"
	.string "them.$"

PinestampAllotments_EventScript_AllTogether_Text_5:
# 1789 "data/maps/PinestampAllotments/scripts.pory"
	.string "And thank you, all of you! Back to work!$"

PinestampAllotments_EventScript_ClearLand_Text_0:
# 1832 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} used Cut!$"

PinestampAllotments_EventScript_ClearLand_Text_1:
# 1833 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} whirled into the brush,\n"
	.string "blades first!$"

PinestampAllotments_EventScript_ClearLand_Text_2:
# 1834 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} crushed the rocks\n"
	.string "between its pincers!$"

PinestampAllotments_EventScript_ClearLand_Text_3:
# 1835 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} took hold of the\n"
	.string "biggest tree and pulled!$"

PinestampAllotments_EventScript_ClearLand_Text_4:
# 1850 "data/maps/PinestampAllotments/scripts.pory"
	.string "There was another bed under there!\p"
	.string "And the road goes on, past the hedge\n"
	.string "and round to the south.$"

PinestampAllotments_EventScript_ClearLand_Text_5:
# 1852 "data/maps/PinestampAllotments/scripts.pory"
	.string "A yard, and a tool shed! There's plenty\n"
	.string "of room to build here.$"

PinestampAllotments_EventScript_ClearLand_Text_6:
# 1854 "data/maps/PinestampAllotments/scripts.pory"
	.string "A third bed! And the road carries on to\n"
	.string "the west.$"

PinestampAllotments_EventScript_ClearLand_Text_7:
# 1856 "data/maps/PinestampAllotments/scripts.pory"
	.string "A fourth bed, and a sunny corner that'd\n"
	.string "suit a greenhouse.$"

PinestampAllotments_EventScript_Place_Text_0:
# 1877 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Plot 2: {PLAYER}”$"

PinestampAllotments_EventScript_Place_Text_1:
# 1879 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Plot 3: {PLAYER}”$"

PinestampAllotments_EventScript_Place_Text_2:
# 1881 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's a lot of flat ground here.\n"
	.string "Enough for a barn.\p"
	.string "Uncle Seng might know somebody who\n"
	.string "could build one.$"

PinestampAllotments_EventScript_Place_Text_3:
# 1883 "data/maps/PinestampAllotments/scripts.pory"
	.string "The sunniest corner of the farm. A\n"
	.string "greenhouse would do well here.$"

PinestampAllotments_EventScript_Place_Text_4:
# 1888 "data/maps/PinestampAllotments/scripts.pory"
	.string "The tool shed. Everything's on its own\n"
	.string "hook, and the hose is coiled up by the\l"
	.string "door.$"

PinestampAllotments_EventScript_Place_Text_5:
# 1890 "data/maps/PinestampAllotments/scripts.pory"
	.string "An old tool shed. The roof leaks, and\n"
	.string "the hose is full of holes.$"

PinestampAllotments_EventScript_Place_Text_6:
# 1897 "data/maps/PinestampAllotments/scripts.pory"
	.string "Rows and rows of seedlings. It's lovely\n"
	.string "and warm in there.$"

PinestampAllotments_EventScript_Place_Text_7:
# 1899 "data/maps/PinestampAllotments/scripts.pory"
	.string "The pump that feeds the sprinklers. It\n"
	.string "hums to itself.$"

PinestampAllotments_EventScript_Place_Text_8:
# 1901 "data/maps/PinestampAllotments/scripts.pory"
	.string "A scarecrow in Uncle Seng's old hat. It's\n"
	.string "doing a fine job.$"

PinestampAllotments_EventScript_Place_Text_9:
# 1903 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's a tractor. It's very red.\p"
	.string "Face a bed to sow or harvest all of it at\n"
	.string "once.$"

PinestampAllotments_EventScript_Place_Text_10:
# 1905 "data/maps/PinestampAllotments/scripts.pory"
	.string "Big rocks, all across the road. You can\n"
	.string "hear Tauros somewhere beyond them.$"

PinestampAllotments_EventScript_Compost_Text_0:
# 1918 "data/maps/PinestampAllotments/scripts.pory"
	.string "The compost bay.\n"
	.string "Ready to dig in: {STR_VAR_3}$"

PinestampAllotments_EventScript_Compost_Text_1:
# 1921 "data/maps/PinestampAllotments/scripts.pory"
	.string "It takes two of something to make any\n"
	.string "more, and there's nothing spare in the\l"
	.string "store.$"

PinestampAllotments_EventScript_Compost_Text_2:
# 1924 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like to put in? Every two\n"
	.string "make enough for one patch.$"

PinestampAllotments_EventScript_Compost_Text_3:
# 1939 "data/maps/PinestampAllotments/scripts.pory"
	.string "The bay's full to the top!$"

PinestampAllotments_EventScript_Compost_Text_4:
# 1941 "data/maps/PinestampAllotments/scripts.pory"
	.string "That's started to rot down nicely.\n"
	.string "Compost made: {STR_VAR_1}$"

PinestampAllotments_EventScript_NeighboursPlot_Text_0:
# 1949 "data/maps/PinestampAllotments/scripts.pory"
	.string "Cabbages and carrots, in very straight\n"
	.string "rows.\n"
	.string "Somebody takes this seriously.$"

PinestampAllotments_EventScript_Board_Text_0:
# 1954 "data/maps/PinestampAllotments/scripts.pory"
	.string "Pinestamp Allotments\n"
	.string "“Beds to let. Ask for Seng.”$"

PinestampAllotments_EventScript_Board_Text_1:
# 1957 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's a smart new notice pinned over\n"
	.string "the top.\p"
	.string "“An offer has been received for this\n"
	.string "land. All enquiries to Grand Table.”$"

PinestampAllotments_EventScript_Board_Text_2:
# 1966 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like to read?$"

PinestampAllotments_EventScript_Board_Text_3:
# 1968 "data/maps/PinestampAllotments/scripts.pory"
	.string "The next market$"

PinestampAllotments_EventScript_Board_Text_4:
# 1968 "data/maps/PinestampAllotments/scripts.pory"
	.string "Orders$"

PinestampAllotments_EventScript_Board_Text_5:
# 1968 "data/maps/PinestampAllotments/scripts.pory"
	.string "Neighbours$"

PinestampAllotments_EventScript_Board_Text_6:
# 1975 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Good neighbours, and how well\n"
	.string "{PLAYER} knows them”$"

PinestampAllotments_EventScript_BoardMarket_Text_0:
# 1990 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Market day today, until 8 PM!”$"

PinestampAllotments_EventScript_BoardMarket_Text_1:
# 1992 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Market day tomorrow, from 6 AM!”$"

PinestampAllotments_EventScript_BoardMarket_Text_2:
# 1994 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Next market: {STR_VAR_3},\n"
	.string "6 AM to 8 PM.”$"

PinestampAllotments_EventScript_BoardMarket_Text_3:
# 1997 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Wanted: {STR_VAR_1}\n"
	.string "Too many: {STR_VAR_2}”$"

PinestampAllotments_EventScript_BoardOrders_Text_0:
# 2007 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Wanted by {STR_VAR_3}:\n"
	.string "{STR_VAR_1}, for {STR_VAR_2}.”$"

PinestampAllotments_EventScript_BoardOrders_Text_1:
# 2009 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Pays ¥{STR_VAR_1}”$"

PinestampAllotments_EventScript_BoardOrders_Text_2:
# 2015 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nobody's ordered anything at the\n"
	.string "moment.$"

PinestampAllotments_EventScript_BoardOrders_Text_3:
# 2017 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Please deliver by hand!”$"

PinestampAllotments_EventScript_Tools_Text_0:
# 2023 "data/maps/PinestampAllotments/scripts.pory"
	.string "A spade and a fork, worn smooth at the\n"
	.string "handles.$"

PinestampAllotments_EventScript_BedMarker_Text_0:
# 2030 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Plot 1: {PLAYER}”$"

PinestampAllotments_EventScript_BedMarker_Text_1:
# 2032 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Plot 1: to let”$"
