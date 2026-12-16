PinestampAllotments_MapScripts::
# 7 "data/maps/PinestampAllotments/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 14 "data/maps/PinestampAllotments/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampAllotments_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 8 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 9 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_NEW
	goto_if_eq PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 12 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PlaceObjects
	return

PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 10 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

PinestampAllotments_MapScripts_MAP_SCRIPT_ON_LOAD:
# 15 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_DrawFarm
	return


# 22 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengNotices:
# 23 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 24 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 27 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengTo14:
# 27 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 27 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 27 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 27 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 27 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 27 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 27 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 27 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 27 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
	step_end

# 28 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengTo15:
# 28 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 28 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 28 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 28 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 28 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 28 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 28 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 28 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
	step_end

# 29 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengTo16:
# 29 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 29 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 29 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 29 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 29 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 29 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 29 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
	step_end

# 30 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengTo17:
# 30 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 30 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 30 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 30 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 30 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 30 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
	step_end

# 31 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengFrom14:
# 31 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 31 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 31 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 31 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 31 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 31 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 31 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 31 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 31 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 31 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 31 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 32 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengFrom15:
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 32 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 32 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 33 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengFrom16:
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 33 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 34 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengFrom17:
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 34 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

PinestampAllotments_EventScript_MeetSeng::
# 37 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 38 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_TEMP_1, 0
# 39 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_PIN
# 40 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampAllotments_EventScript_MeetSeng_Movement_0
# 41 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengNotices
# 42 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 43 "data/maps/PinestampAllotments/scripts.pory"
	getplayerxy VAR_0x8008, VAR_0x8009
# 44 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8009
# 45 "data/maps/PinestampAllotments/scripts.pory"
	case 14, PinestampAllotments_EventScript_MeetSeng_3
# 46 "data/maps/PinestampAllotments/scripts.pory"
	case 15, PinestampAllotments_EventScript_MeetSeng_4
# 47 "data/maps/PinestampAllotments/scripts.pory"
	case 16, PinestampAllotments_EventScript_MeetSeng_5
# 48 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengTo17
PinestampAllotments_EventScript_MeetSeng_1:
# 50 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement LOCALID_PINESTAMP_SENG
# 51 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Offer
# 52 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MeetSeng_Text_0
# 53 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MeetSeng_Text_1
# 54 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferBed
# 55 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 56 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8009
# 57 "data/maps/PinestampAllotments/scripts.pory"
	case 14, PinestampAllotments_EventScript_MeetSeng_9
# 58 "data/maps/PinestampAllotments/scripts.pory"
	case 15, PinestampAllotments_EventScript_MeetSeng_10
# 59 "data/maps/PinestampAllotments/scripts.pory"
	case 16, PinestampAllotments_EventScript_MeetSeng_11
# 60 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengFrom17
PinestampAllotments_EventScript_MeetSeng_7:
# 62 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement LOCALID_PINESTAMP_SENG
# 63 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_MeetSeng_3:
# 45 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengTo14
	goto PinestampAllotments_EventScript_MeetSeng_1

PinestampAllotments_EventScript_MeetSeng_4:
# 46 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengTo15
	goto PinestampAllotments_EventScript_MeetSeng_1

PinestampAllotments_EventScript_MeetSeng_5:
# 47 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengTo16
	goto PinestampAllotments_EventScript_MeetSeng_1

PinestampAllotments_EventScript_MeetSeng_9:
# 57 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengFrom14
	goto PinestampAllotments_EventScript_MeetSeng_7

PinestampAllotments_EventScript_MeetSeng_10:
# 58 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengFrom15
	goto PinestampAllotments_EventScript_MeetSeng_7

PinestampAllotments_EventScript_MeetSeng_11:
# 59 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengFrom16
	goto PinestampAllotments_EventScript_MeetSeng_7


PinestampAllotments_EventScript_OfferBed:
# 68 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_0, MSGBOX_YESNO
# 69 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_OfferBed_2
# 73 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Start
	checkitem ITEM_WAILMER_PAIL
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_OfferBed_5
# 78 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_3
PinestampAllotments_EventScript_OfferBed_4:
# 80 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_4
# 81 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 82 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_OfferBed_Text_5
# 83 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 84 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 85 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_HowItWorks
# 86 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_6
# 87 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_NextLesson
	return

PinestampAllotments_EventScript_OfferBed_2:
# 70 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_1
	return

PinestampAllotments_EventScript_OfferBed_5:
# 75 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_2
# 76 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_WAILMER_PAIL
	goto PinestampAllotments_EventScript_OfferBed_4


PinestampAllotments_EventScript_HowItWorks:
# 92 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_0
# 93 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_1
# 94 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_2
# 95 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_3
# 96 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_4
# 97 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_5
# 98 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_6
	return


PinestampAllotments_EventScript_Seng::
# 103 "data/maps/PinestampAllotments/scripts.pory"
	lock
# 104 "data/maps/PinestampAllotments/scripts.pory"
	faceplayer
# 105 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 106 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Seng_2
# 112 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Lessons
# 113 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HasMetalCoat
# 114 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Seng_5
PinestampAllotments_EventScript_Seng_4:
# 117 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_SENG
# 118 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Chat
# 119 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 120 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Seng_Text_1
# 121 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 122 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 123 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_IMPROVE, PinestampAllotments_EventScript_Seng_9
# 125 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_LAND, PinestampAllotments_EventScript_Seng_10
# 127 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_HELP, PinestampAllotments_EventScript_Seng_11
# 130 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Seng_Text_2
PinestampAllotments_EventScript_Seng_7:
# 132 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Seng_2:
# 107 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Seng_Text_0
# 108 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferBed
# 109 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Seng_5:
# 115 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_MetalCoat
	goto PinestampAllotments_EventScript_Seng_4

PinestampAllotments_EventScript_Seng_9:
# 124 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Improve
	goto PinestampAllotments_EventScript_Seng_7

PinestampAllotments_EventScript_Seng_10:
# 126 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_LandHint
	goto PinestampAllotments_EventScript_Seng_7

PinestampAllotments_EventScript_Seng_11:
# 128 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_HowItWorks
	goto PinestampAllotments_EventScript_Seng_7


PinestampAllotments_EventScript_Lessons:
# 138 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLesson
# 139 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_LESSON_NOT_SET
	goto_if_eq PinestampAllotments_EventScript_Lessons_2
PinestampAllotments_EventScript_Lessons_1:
PinestampAllotments_EventScript_Lessons_5:
# 144 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_LESSON_DONE
	goto_if_eq PinestampAllotments_EventScript_Lessons_6
# 176 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetReport
# 177 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_REPORT_NO_SEEDS
	goto_if_eq PinestampAllotments_EventScript_Lessons_9
# 186 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 187 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLesson
# 188 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_LESSON_TO_DO
	goto_if_eq PinestampAllotments_EventScript_Lessons_19
# 192 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8006
# 193 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_REPORT_RIPE, PinestampAllotments_EventScript_Lessons_26
# 195 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_REPORT_DRY, PinestampAllotments_EventScript_Lessons_27
# 197 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_REPORT_EMPTY, PinestampAllotments_EventScript_Lessons_28
# 200 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_14
PinestampAllotments_EventScript_Lessons_24:
	return

PinestampAllotments_EventScript_Lessons_2:
# 140 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_0
# 141 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_NextLesson
# 142 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLesson
	goto PinestampAllotments_EventScript_Lessons_1

PinestampAllotments_EventScript_Lessons_6:
# 145 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 146 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_SOW, PinestampAllotments_EventScript_Lessons_13
# 149 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_WATER, PinestampAllotments_EventScript_Lessons_14
# 157 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_HARVEST, PinestampAllotments_EventScript_Lessons_15
# 160 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_MAKE, PinestampAllotments_EventScript_Lessons_16
# 165 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_6
	checkitem ITEM_HM01
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Lessons_22
PinestampAllotments_EventScript_Lessons_21:
# 170 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_SELL
# 171 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_8
PinestampAllotments_EventScript_Lessons_11:
# 173 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_NextLesson
# 174 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLesson
	goto PinestampAllotments_EventScript_Lessons_5

PinestampAllotments_EventScript_Lessons_9:
# 178 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_9
# 179 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GiveSpareSeeds
# 180 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 181 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Lessons_Text_10
# 182 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 183 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
	return

PinestampAllotments_EventScript_Lessons_13:
# 147 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_1
# 148 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_SOW
	goto PinestampAllotments_EventScript_Lessons_11

PinestampAllotments_EventScript_Lessons_14:
# 150 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_2
# 151 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GiveCabbageSeeds
# 152 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 153 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Lessons_Text_3
# 154 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 155 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 156 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_WATER
	goto PinestampAllotments_EventScript_Lessons_11

PinestampAllotments_EventScript_Lessons_15:
# 158 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_4
# 159 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_HARVEST
	goto PinestampAllotments_EventScript_Lessons_11

PinestampAllotments_EventScript_Lessons_16:
# 161 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_5
# 162 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_MIRACLE_SEED
# 163 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_MAKE
	goto PinestampAllotments_EventScript_Lessons_11

PinestampAllotments_EventScript_Lessons_19:
# 189 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_LessonHint
	return

PinestampAllotments_EventScript_Lessons_22:
# 167 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_7
# 168 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_HM01
	goto PinestampAllotments_EventScript_Lessons_21

PinestampAllotments_EventScript_Lessons_26:
# 194 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_11
	goto PinestampAllotments_EventScript_Lessons_24

PinestampAllotments_EventScript_Lessons_27:
# 196 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_12
	goto PinestampAllotments_EventScript_Lessons_24

PinestampAllotments_EventScript_Lessons_28:
# 198 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_13
	goto PinestampAllotments_EventScript_Lessons_24


PinestampAllotments_EventScript_NextLesson:
# 206 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_NextLesson
# 207 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 208 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_SOW, PinestampAllotments_EventScript_NextLesson_3
# 209 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_WATER, PinestampAllotments_EventScript_NextLesson_4
# 210 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_HARVEST, PinestampAllotments_EventScript_NextLesson_5
# 211 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_MAKE, PinestampAllotments_EventScript_NextLesson_6
# 212 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_SELL, PinestampAllotments_EventScript_NextLesson_7
PinestampAllotments_EventScript_NextLesson_1:
	return

PinestampAllotments_EventScript_NextLesson_3:
# 208 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_SOW
	goto PinestampAllotments_EventScript_NextLesson_1

PinestampAllotments_EventScript_NextLesson_4:
# 209 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_WATER
	goto PinestampAllotments_EventScript_NextLesson_1

PinestampAllotments_EventScript_NextLesson_5:
# 210 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_HARVEST
	goto PinestampAllotments_EventScript_NextLesson_1

PinestampAllotments_EventScript_NextLesson_6:
# 211 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_MAKE
	goto PinestampAllotments_EventScript_NextLesson_1

PinestampAllotments_EventScript_NextLesson_7:
# 212 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_SELL
	goto PinestampAllotments_EventScript_NextLesson_1


PinestampAllotments_EventScript_LessonHint:
# 219 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 220 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_SOW, PinestampAllotments_EventScript_LessonHint_3
# 222 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_WATER, PinestampAllotments_EventScript_LessonHint_4
# 224 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_HARVEST, PinestampAllotments_EventScript_LessonHint_5
# 226 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_MAKE, PinestampAllotments_EventScript_LessonHint_6
# 229 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_4
PinestampAllotments_EventScript_LessonHint_1:
	return

PinestampAllotments_EventScript_LessonHint_3:
# 221 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_0
	goto PinestampAllotments_EventScript_LessonHint_1

PinestampAllotments_EventScript_LessonHint_4:
# 223 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_1
	goto PinestampAllotments_EventScript_LessonHint_1

PinestampAllotments_EventScript_LessonHint_5:
# 225 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_2
	goto PinestampAllotments_EventScript_LessonHint_1

PinestampAllotments_EventScript_LessonHint_6:
# 227 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_3
	goto PinestampAllotments_EventScript_LessonHint_1


PinestampAllotments_EventScript_MetalCoat:
# 235 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MetalCoat_Text_0
# 236 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_METAL_COAT
# 237 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_MetalCoat_2
# 241 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_TookMetalCoat
# 242 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MetalCoat_Text_2
	return

PinestampAllotments_EventScript_MetalCoat_2:
# 238 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MetalCoat_Text_1
	return


PinestampAllotments_EventScript_AnotherMetalCoat:
# 248 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 17, 0
# 249 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AnotherMetalCoat_Text_0, MSGBOX_YESNO
# 250 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_AnotherMetalCoat_2
# 254 "data/maps/PinestampAllotments/scripts.pory"
	checkmoney 3000
# 255 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_AnotherMetalCoat_5
# 260 "data/maps/PinestampAllotments/scripts.pory"
	checkitemspace ITEM_METAL_COAT
# 261 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_AnotherMetalCoat_8
# 266 "data/maps/PinestampAllotments/scripts.pory"
	removemoney 3000
# 267 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 268 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 269 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AnotherMetalCoat_Text_3
# 270 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 271 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_METAL_COAT
	return

PinestampAllotments_EventScript_AnotherMetalCoat_2:
# 251 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_AnotherMetalCoat_5:
# 256 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 257 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AnotherMetalCoat_Text_1
	return

PinestampAllotments_EventScript_AnotherMetalCoat_8:
# 262 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 263 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AnotherMetalCoat_Text_2
	return


PinestampAllotments_EventScript_Improve:
# 278 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushUpgrades
# 279 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 280 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADES_NO_LAND, PinestampAllotments_EventScript_Improve_3
# 283 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADES_ALL_DONE, PinestampAllotments_EventScript_Improve_4
# 287 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 17, 0
# 288 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Improve_Text_2
# 289 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 290 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 291 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Improve_6
# 295 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 296 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 297 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SCARECROW, PinestampAllotments_EventScript_Improve_10
# 299 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SHED, PinestampAllotments_EventScript_Improve_11
# 301 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_COMPOST, PinestampAllotments_EventScript_Improve_12
# 303 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_BARN, PinestampAllotments_EventScript_Improve_13
# 305 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SPRINKLERS, PinestampAllotments_EventScript_Improve_14
# 307 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_GREENHOUSE, PinestampAllotments_EventScript_Improve_15
# 309 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_KITCHEN, PinestampAllotments_EventScript_Improve_16
# 311 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_EXTENSION, PinestampAllotments_EventScript_Improve_17
# 314 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_11, MSGBOX_YESNO
PinestampAllotments_EventScript_Improve_8:
# 316 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_Improve_20
# 321 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PayForUpgrade
# 322 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_BUY_NO_MONEY
	goto_if_eq PinestampAllotments_EventScript_Improve_23
# 327 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 328 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 329 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_14
# 330 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 331 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 332 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 333 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BuildUpgrade
# 334 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8004, ALLOTMENT_UPGRADE_TRACTOR
	goto_if_eq PinestampAllotments_EventScript_Improve_26
# 339 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_VITAL_THROW2
PinestampAllotments_EventScript_Improve_25:
# 341 "data/maps/PinestampAllotments/scripts.pory"
	delay 40
# 342 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 343 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 344 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SCARECROW, PinestampAllotments_EventScript_Improve_31
# 346 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SHED, PinestampAllotments_EventScript_Improve_32
# 348 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_COMPOST, PinestampAllotments_EventScript_Improve_33
# 350 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_BARN, PinestampAllotments_EventScript_Improve_34
# 352 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SPRINKLERS, PinestampAllotments_EventScript_Improve_35
# 354 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_GREENHOUSE, PinestampAllotments_EventScript_Improve_36
# 356 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_KITCHEN, PinestampAllotments_EventScript_Improve_37
# 358 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_EXTENSION, PinestampAllotments_EventScript_Improve_38
# 361 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_23
PinestampAllotments_EventScript_Improve_29:
	return

PinestampAllotments_EventScript_Improve_3:
# 281 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_0
	return

PinestampAllotments_EventScript_Improve_4:
# 284 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_1
	return

PinestampAllotments_EventScript_Improve_6:
# 292 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_Improve_10:
# 298 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_3, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_11:
# 300 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_4, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_12:
# 302 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_5, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_13:
# 304 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_6, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_14:
# 306 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_7, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_15:
# 308 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_8, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_16:
# 310 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_9, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_17:
# 312 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_10, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_20:
# 317 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 318 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_12
	return

PinestampAllotments_EventScript_Improve_23:
# 323 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 324 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_13
	return

PinestampAllotments_EventScript_Improve_26:
# 335 "data/maps/PinestampAllotments/scripts.pory"
	clearflag FLAG_TEMP_11
# 336 "data/maps/PinestampAllotments/scripts.pory"
	addobject LOCALID_PINESTAMP_TRACTOR
# 337 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_STRENGTH
	goto PinestampAllotments_EventScript_Improve_25

PinestampAllotments_EventScript_Improve_31:
# 345 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_15
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_32:
# 347 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_16
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_33:
# 349 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_17
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_34:
# 351 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_18
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_35:
# 353 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_19
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_36:
# 355 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_20
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_37:
# 357 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_21
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_38:
# 359 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_22
	goto PinestampAllotments_EventScript_Improve_29


PinestampAllotments_EventScript_LandHint:
# 367 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetNextLand
# 368 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 369 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_BRUSH, PinestampAllotments_EventScript_LandHint_3
# 371 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_YARD, PinestampAllotments_EventScript_LandHint_4
# 373 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_LandHint_5
# 379 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_TREES, PinestampAllotments_EventScript_LandHint_6
# 382 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetFriendCount
# 383 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_RESIDENT_COUNT
	goto_if_eq PinestampAllotments_EventScript_LandHint_12
# 386 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_5
# 387 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_6
PinestampAllotments_EventScript_LandHint_1:
	return

PinestampAllotments_EventScript_LandHint_3:
# 370 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_0
	goto PinestampAllotments_EventScript_LandHint_1

PinestampAllotments_EventScript_LandHint_4:
# 372 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_1
	goto PinestampAllotments_EventScript_LandHint_1

PinestampAllotments_EventScript_LandHint_5:
# 374 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_2
# 375 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HasMetalCoat
# 376 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_LandHint_9
	goto PinestampAllotments_EventScript_LandHint_1

PinestampAllotments_EventScript_LandHint_6:
# 380 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_3
	goto PinestampAllotments_EventScript_LandHint_1

PinestampAllotments_EventScript_LandHint_8:
# 377 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_AnotherMetalCoat
	goto PinestampAllotments_EventScript_LandHint_1

PinestampAllotments_EventScript_LandHint_9:
	checkitem ITEM_METAL_COAT
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_LandHint_8
	goto PinestampAllotments_EventScript_LandHint_1

PinestampAllotments_EventScript_LandHint_12:
# 384 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_4
	goto PinestampAllotments_EventScript_LandHint_1


PinestampAllotments_EventScript_Neighbour::
# 399 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 400 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 401 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushNeighbourMenu
# 402 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_Neighbour_2:
# 403 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_GIFT
	goto_if_eq PinestampAllotments_EventScript_Neighbour_3
# 403 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_ORDER
	goto_if_eq PinestampAllotments_EventScript_Neighbour_3
# 417 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HideHearts
	return

PinestampAllotments_EventScript_Neighbour_3:
# 404 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HideHearts
# 405 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_GIFT
	goto_if_eq PinestampAllotments_EventScript_Neighbour_8
# 408 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Order
PinestampAllotments_EventScript_Neighbour_7:
# 410 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 411 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Neighbour_Text_0
# 412 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 413 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 414 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushNeighbourMenu
# 415 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_Neighbour_2

PinestampAllotments_EventScript_Neighbour_8:
# 406 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Gift
	goto PinestampAllotments_EventScript_Neighbour_7


# 421 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_Heart:
# 422 "data/maps/PinestampAllotments/scripts.pory"
	emote_heart
	step_end

PinestampAllotments_EventScript_Gift:
# 426 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Gift_Text_0
# 427 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 428 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGifts
# 429 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 430 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Gift_2
# 433 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GiveGift
# 434 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 435 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_GIFT_FAVOURITE
	goto_if_eq PinestampAllotments_EventScript_Gift_5
# 458 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_GIFT_MADE
	goto_if_eq PinestampAllotments_EventScript_Gift_6
# 461 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_10
PinestampAllotments_EventScript_Gift_4:
	return

PinestampAllotments_EventScript_Gift_2:
	return

PinestampAllotments_EventScript_Gift_5:
# 436 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 437 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SUCCESS
# 438 "data/maps/PinestampAllotments/scripts.pory"
	applymovement VAR_LAST_TALKED, PinestampAllotments_Movement_Heart
# 439 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 440 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 441 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_Gift_11
# 443 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_Gift_12
# 445 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_Gift_13
# 447 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_Gift_14
# 449 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_Gift_15
# 451 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_Gift_16
# 453 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_Gift_17
# 456 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_8
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_6:
# 459 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_9
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_11:
# 442 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_1
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_12:
# 444 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_2
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_13:
# 446 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_3
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_14:
# 448 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_4
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_15:
# 450 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_5
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_16:
# 452 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_6
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_17:
# 454 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_7
	goto PinestampAllotments_EventScript_Gift_4


PinestampAllotments_EventScript_Order:
# 467 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckOrder
# 468 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_Order_2
# 472 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_1, MSGBOX_YESNO
# 473 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_Order_5
# 477 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BringOrder
# 478 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 479 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 480 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 481 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_3
# 482 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, 1
	goto_if_eq PinestampAllotments_EventScript_Order_8
# 484 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, 2
	goto_if_eq PinestampAllotments_EventScript_Order_9
PinestampAllotments_EventScript_Order_7:
# 487 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetOrdersFurniture
# 488 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Order_13
PinestampAllotments_EventScript_Order_12:
	return

PinestampAllotments_EventScript_Order_2:
# 469 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_0
	return

PinestampAllotments_EventScript_Order_5:
# 474 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_2
	return

PinestampAllotments_EventScript_Order_8:
# 483 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_4
	goto PinestampAllotments_EventScript_Order_7

PinestampAllotments_EventScript_Order_9:
# 485 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_5
	goto PinestampAllotments_EventScript_Order_7

PinestampAllotments_EventScript_Order_13:
# 489 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_6
# 490 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_GotFurniture
	goto PinestampAllotments_EventScript_Order_12


PinestampAllotments_EventScript_GotFurniture:
# 497 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 498 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_GotFurniture_Text_0
# 499 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 500 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 501 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_GotFurniture_Text_1
	return


PinestampAllotments_EventScript_FriendsFurniture:
# 507 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetFriendsFurniture
# 508 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_FriendsFurniture_2
# 511 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 512 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_FriendsFurniture_6
# 514 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_FriendsFurniture_7
# 516 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_FriendsFurniture_8
# 518 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_FriendsFurniture_9
# 520 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_FriendsFurniture_10
# 522 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_FriendsFurniture_11
# 524 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_FriendsFurniture_12
# 527 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_7
PinestampAllotments_EventScript_FriendsFurniture_4:
# 529 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_GotFurniture
	return

PinestampAllotments_EventScript_FriendsFurniture_2:
	return

PinestampAllotments_EventScript_FriendsFurniture_6:
# 513 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_0
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_7:
# 515 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_1
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_8:
# 517 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_2
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_9:
# 519 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_3
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_10:
# 521 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_4
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_11:
# 523 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_5
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_12:
# 525 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_6
	goto PinestampAllotments_EventScript_FriendsFurniture_4


PinestampAllotments_EventScript_PerkNews::
# 535 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_FriendsFurniture
# 536 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetPerkNews
PinestampAllotments_EventScript_PerkNews_2:
# 537 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PERK_NONE
	goto_if_ne PinestampAllotments_EventScript_PerkNews_3
	return

PinestampAllotments_EventScript_PerkNews_3:
# 538 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 539 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_PHONE, PinestampAllotments_EventScript_PerkNews_7
# 546 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_STAMPS, PinestampAllotments_EventScript_PerkNews_8
# 548 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_STAMPS_DOUBLE, PinestampAllotments_EventScript_PerkNews_9
# 550 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_HEIRLOOM, PinestampAllotments_EventScript_PerkNews_10
# 552 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_HEIRLOOM_ALL, PinestampAllotments_EventScript_PerkNews_11
# 554 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_TABLE, PinestampAllotments_EventScript_PerkNews_12
# 556 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_TOAST, PinestampAllotments_EventScript_PerkNews_13
# 558 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_HONEY, PinestampAllotments_EventScript_PerkNews_14
# 560 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_MILLER_SWAPS, PinestampAllotments_EventScript_PerkNews_15
# 562 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_MILLER_FLOUR, PinestampAllotments_EventScript_PerkNews_16
# 564 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_SEEDS, PinestampAllotments_EventScript_PerkNews_17
# 566 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_SEEDS_ALL, PinestampAllotments_EventScript_PerkNews_18
# 568 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_SEEDS_CHEAP, PinestampAllotments_EventScript_PerkNews_19
PinestampAllotments_EventScript_PerkNews_5:
# 571 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetPerkNews
	goto PinestampAllotments_EventScript_PerkNews_2

PinestampAllotments_EventScript_PerkNews_7:
# 540 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_0
# 541 "data/maps/PinestampAllotments/scripts.pory"
	setflag FLAG_PINESTAMP_SENG_PHONE
# 542 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_REGISTER_MATCH_CALL
# 543 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_PerkNews_Text_1
# 544 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 545 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_8:
# 547 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_2
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_9:
# 549 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_3
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_10:
# 551 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_4
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_11:
# 553 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_5
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_12:
# 555 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_6
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_13:
# 557 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_7
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_14:
# 559 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_8
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_15:
# 561 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_9
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_16:
# 563 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_10
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_17:
# 565 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_11
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_18:
# 567 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_12
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_19:
# 569 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_13
	goto PinestampAllotments_EventScript_PerkNews_5


PinestampAllotments_EventScript_TakeTreat::
# 578 "data/maps/PinestampAllotments/scripts.pory"
	giveitem VAR_0x8005
# 579 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_TakeTreat_2
PinestampAllotments_EventScript_TakeTreat_1:
	return

PinestampAllotments_EventScript_TakeTreat_2:
# 580 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_TookTreat
	goto PinestampAllotments_EventScript_TakeTreat_1


PinestampAllotments_EventScript_Swap:
# 587 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_0
# 588 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 589 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSwaps
# 590 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_Swap_2:
# 591 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_Swap_3
	return

PinestampAllotments_EventScript_Swap_3:
# 592 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 593 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_ITEM_ID, 1
# 594 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_SwapNeedsBerries
# 595 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Swap_6
PinestampAllotments_EventScript_Swap_5:
# 601 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_ITEM_ID, ITEM_NONE
	goto_if_eq PinestampAllotments_EventScript_Swap_9
# 604 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Swap
# 605 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 606 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_SWAP_DONE, PinestampAllotments_EventScript_Swap_13
# 609 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_SWAP_NOT_ENOUGH, PinestampAllotments_EventScript_Swap_14
# 612 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_5
PinestampAllotments_EventScript_Swap_8:
# 615 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 616 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSwaps
# 617 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_Swap_2

PinestampAllotments_EventScript_Swap_6:
# 596 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Swap_Text_1
# 597 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 598 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 599 "data/maps/PinestampAllotments/scripts.pory"
	special Bag_ChooseBerry
	goto PinestampAllotments_EventScript_Swap_5

PinestampAllotments_EventScript_Swap_9:
# 602 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_2
	goto PinestampAllotments_EventScript_Swap_8

PinestampAllotments_EventScript_Swap_13:
# 607 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 608 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_3
	goto PinestampAllotments_EventScript_Swap_8

PinestampAllotments_EventScript_Swap_14:
# 610 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_4
	goto PinestampAllotments_EventScript_Swap_8


PinestampAllotments_EventScript_MakeThings::
# 627 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CollectJob
PinestampAllotments_EventScript_MakeThings_2:
# 628 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_JOB_COLLECTED
	goto_if_eq PinestampAllotments_EventScript_MakeThings_3
# 637 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_JOB_NO_ROOM
	goto_if_eq PinestampAllotments_EventScript_MakeThings_6
PinestampAllotments_EventScript_MakeThings_5:
# 644 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_MakeThings_Text_4
# 645 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 646 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushRecipes
# 647 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 648 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 649 "data/maps/PinestampAllotments/scripts.pory"
	case MULTI_B_PRESSED, PinestampAllotments_EventScript_MakeThings_14
# 651 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TABLE_JOBS, PinestampAllotments_EventScript_MakeThings_15
# 656 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TABLE_MIX, PinestampAllotments_EventScript_MakeThings_16
# 659 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 660 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_MakeOne
PinestampAllotments_EventScript_MakeThings_12:
# 662 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
	return

PinestampAllotments_EventScript_MakeThings_3:
# 629 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SUCCESS
# 630 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq PinestampAllotments_EventScript_MakeThings_9
# 633 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeThings_Text_1
PinestampAllotments_EventScript_MakeThings_8:
# 635 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CollectJob
	goto PinestampAllotments_EventScript_MakeThings_2

PinestampAllotments_EventScript_MakeThings_6:
# 638 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq PinestampAllotments_EventScript_MakeThings_18
# 641 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeThings_Text_3
	goto PinestampAllotments_EventScript_MakeThings_5

PinestampAllotments_EventScript_MakeThings_9:
# 631 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeThings_Text_0
	goto PinestampAllotments_EventScript_MakeThings_8

PinestampAllotments_EventScript_MakeThings_14:
# 650 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
	goto PinestampAllotments_EventScript_MakeThings_12

PinestampAllotments_EventScript_MakeThings_15:
# 652 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_MakeThings_Text_5
# 653 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 654 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushJobs
# 655 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_MakeThings_12

PinestampAllotments_EventScript_MakeThings_16:
# 657 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Mix
	goto PinestampAllotments_EventScript_MakeThings_12

PinestampAllotments_EventScript_MakeThings_18:
# 639 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeThings_Text_2
	goto PinestampAllotments_EventScript_MakeThings_5


PinestampAllotments_EventScript_MakeOne:
# 668 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckRecipe
# 669 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 670 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MAKE_MISSING, PinestampAllotments_EventScript_MakeOne_3
# 678 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MAKE_BUSY, PinestampAllotments_EventScript_MakeOne_4
# 682 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_RecipeNeedsBerries
# 683 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_MakeOne_6
# 698 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_MakeOne_Text_6
PinestampAllotments_EventScript_MakeOne_5:
# 700 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 701 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushJobAmounts
# 702 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 703 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_MakeOne_14
# 706 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_MakeGoods
# 707 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SUCCESS
# 708 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeOne_Text_7
	return

PinestampAllotments_EventScript_MakeOne_3:
# 671 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_RecipeNeedsBerries
# 672 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_MakeOne_10
# 675 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeOne_Text_1
PinestampAllotments_EventScript_MakeOne_9:
	return

PinestampAllotments_EventScript_MakeOne_4:
# 679 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeOne_Text_2
	return

PinestampAllotments_EventScript_MakeOne_6:
# 684 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeOne_Text_3
# 685 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 686 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 687 "data/maps/PinestampAllotments/scripts.pory"
	special Bag_ChooseBerry
# 688 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_ITEM_ID, ITEM_NONE
	goto_if_eq PinestampAllotments_EventScript_MakeOne_17
# 691 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ChooseBerry
# 692 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_MakeOne_20
# 696 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_MakeOne_Text_5
	goto PinestampAllotments_EventScript_MakeOne_5

PinestampAllotments_EventScript_MakeOne_10:
# 673 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeOne_Text_0
	goto PinestampAllotments_EventScript_MakeOne_9

PinestampAllotments_EventScript_MakeOne_14:
	return

PinestampAllotments_EventScript_MakeOne_17:
	return

PinestampAllotments_EventScript_MakeOne_20:
# 693 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MakeOne_Text_4
	return


PinestampAllotments_EventScript_Mix:
# 714 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_StartMix
# 715 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_Mix_2
# 719 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Mix_Text_1
# 720 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 721 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushMix
# 722 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 723 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Mix_5
# 726 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_AddToMix
PinestampAllotments_EventScript_Mix_8:
# 727 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Mix_9
# 737 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_3
# 738 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Mix
# 739 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 740 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MIX_LEARNT, PinestampAllotments_EventScript_Mix_13
# 753 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MIX_KNOWN, PinestampAllotments_EventScript_Mix_14
# 755 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MIX_CLOSE, PinestampAllotments_EventScript_Mix_15
# 758 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_10
PinestampAllotments_EventScript_Mix_11:
	return

PinestampAllotments_EventScript_Mix_2:
# 716 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_0
	return

PinestampAllotments_EventScript_Mix_5:
	return

PinestampAllotments_EventScript_Mix_9:
# 728 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Mix_Text_2
# 729 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 730 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushMix
# 731 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 732 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Mix_18
# 735 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_AddToMix
	goto PinestampAllotments_EventScript_Mix_8

PinestampAllotments_EventScript_Mix_13:
# 741 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 742 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_TMHM
# 743 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Mix_Text_4
# 744 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 745 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 746 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, ALLOTMENT_MIX_AT_HOME
	goto_if_eq PinestampAllotments_EventScript_Mix_20
# 748 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, ALLOTMENT_MIX_AT_A_STALL
	goto_if_eq PinestampAllotments_EventScript_Mix_21
# 751 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_7
	goto PinestampAllotments_EventScript_Mix_11

PinestampAllotments_EventScript_Mix_14:
# 754 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_8
	goto PinestampAllotments_EventScript_Mix_11

PinestampAllotments_EventScript_Mix_15:
# 756 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_9
	goto PinestampAllotments_EventScript_Mix_11

PinestampAllotments_EventScript_Mix_18:
	return

PinestampAllotments_EventScript_Mix_20:
# 747 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_5
	goto PinestampAllotments_EventScript_Mix_11

PinestampAllotments_EventScript_Mix_21:
# 749 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Mix_Text_6
	goto PinestampAllotments_EventScript_Mix_11


PinestampAllotments_EventScript_StallNews::
# 767 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CollectCut
# 768 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_StallNews_2
PinestampAllotments_EventScript_StallNews_1:
# 772 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_LearnFromStall
# 773 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_StallNews_5
PinestampAllotments_EventScript_StallNews_4:
PinestampAllotments_EventScript_StallNews_8:
# 785 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_StallNews_9
	return

PinestampAllotments_EventScript_StallNews_2:
# 769 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 770 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_0
	goto PinestampAllotments_EventScript_StallNews_1

PinestampAllotments_EventScript_StallNews_5:
# 774 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 775 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_BAKERY, PinestampAllotments_EventScript_StallNews_12
# 777 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_HONEY, PinestampAllotments_EventScript_StallNews_13
# 779 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_KUEH, PinestampAllotments_EventScript_StallNews_14
# 782 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_4
	goto PinestampAllotments_EventScript_StallNews_4

PinestampAllotments_EventScript_StallNews_9:
# 786 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 787 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_TMHM
# 788 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_StallNews_Text_5
# 789 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 790 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 791 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 792 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_LearnFromStall
	goto PinestampAllotments_EventScript_StallNews_8

PinestampAllotments_EventScript_StallNews_12:
# 776 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_1
	goto PinestampAllotments_EventScript_StallNews_4

PinestampAllotments_EventScript_StallNews_13:
# 778 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_2
	goto PinestampAllotments_EventScript_StallNews_4

PinestampAllotments_EventScript_StallNews_14:
# 780 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_3
	goto PinestampAllotments_EventScript_StallNews_4


PinestampAllotments_EventScript_Stake::
# 799 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 17, 0
# 800 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetStake
# 801 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 802 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, ALLOTMENT_STAKE_NONE
	goto_if_eq PinestampAllotments_EventScript_Stake_2
# 819 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 820 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_BAKERY, PinestampAllotments_EventScript_Stake_16
# 822 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_HONEY, PinestampAllotments_EventScript_Stake_17
# 824 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_KUEH, PinestampAllotments_EventScript_Stake_18
# 827 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_10
PinestampAllotments_EventScript_Stake_14:
# 829 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_11, MSGBOX_YESNO
PinestampAllotments_EventScript_Stake_1:
# 831 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_Stake_6
# 836 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BuyStake
# 837 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_BUY_NO_MONEY
	goto_if_eq PinestampAllotments_EventScript_Stake_21
# 842 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 843 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 844 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 845 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 846 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, ALLOTMENT_STAKE_NONE
	goto_if_eq PinestampAllotments_EventScript_Stake_27
# 849 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Stake_Text_15
PinestampAllotments_EventScript_Stake_26:
# 851 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 852 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 853 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 854 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 855 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
	return

PinestampAllotments_EventScript_Stake_2:
# 803 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 804 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_BAKERY, PinestampAllotments_EventScript_Stake_10
# 806 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_HONEY, PinestampAllotments_EventScript_Stake_11
# 808 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_KUEH, PinestampAllotments_EventScript_Stake_12
# 811 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_3
PinestampAllotments_EventScript_Stake_8:
# 813 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_4
# 814 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8004, ALLOTMENT_STALL_GREENGROCER
	goto_if_eq PinestampAllotments_EventScript_Stake_24
PinestampAllotments_EventScript_Stake_23:
# 817 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_6, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Stake_1

PinestampAllotments_EventScript_Stake_6:
# 832 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 833 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_12
	return

PinestampAllotments_EventScript_Stake_10:
# 805 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_0
	goto PinestampAllotments_EventScript_Stake_8

PinestampAllotments_EventScript_Stake_11:
# 807 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_1
	goto PinestampAllotments_EventScript_Stake_8

PinestampAllotments_EventScript_Stake_12:
# 809 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_2
	goto PinestampAllotments_EventScript_Stake_8

PinestampAllotments_EventScript_Stake_16:
# 821 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_7
	goto PinestampAllotments_EventScript_Stake_14

PinestampAllotments_EventScript_Stake_17:
# 823 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_8
	goto PinestampAllotments_EventScript_Stake_14

PinestampAllotments_EventScript_Stake_18:
# 825 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_9
	goto PinestampAllotments_EventScript_Stake_14

PinestampAllotments_EventScript_Stake_21:
# 838 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 839 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_13
	return

PinestampAllotments_EventScript_Stake_24:
# 815 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_5
	goto PinestampAllotments_EventScript_Stake_23

PinestampAllotments_EventScript_Stake_27:
# 847 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Stake_Text_14
	goto PinestampAllotments_EventScript_Stake_26


PinestampAllotments_EventScript_Stall::
# 862 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 863 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushStallMenu
# 864 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 865 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
	return


PinestampAllotments_EventScript_StallBusiness::
# 871 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 872 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_KITCHEN, PinestampAllotments_EventScript_StallBusiness_3
# 876 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_STAKE, PinestampAllotments_EventScript_StallBusiness_4
PinestampAllotments_EventScript_StallBusiness_1:
	return

PinestampAllotments_EventScript_StallBusiness_3:
# 873 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8006, ALLOTMENT_MAKER_KITCHEN
# 874 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_MakeThings
# 875 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_RESULT, MULTI_B_PRESSED
	goto PinestampAllotments_EventScript_StallBusiness_1

PinestampAllotments_EventScript_StallBusiness_4:
# 877 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Stake
# 878 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_RESULT, MULTI_B_PRESSED
	goto PinestampAllotments_EventScript_StallBusiness_1


PinestampAllotments_EventScript_Grind:
# 886 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGrindAmounts
# 887 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Grind_2
# 891 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Grind_Text_1
# 892 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 893 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 894 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Grind_5
# 897 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GrindWheat
# 898 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_SWAP_NO_ROOM
	goto_if_eq PinestampAllotments_EventScript_Grind_8
# 902 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_ROCK_THROW
# 903 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Grind_Text_3
	return

PinestampAllotments_EventScript_Grind_2:
# 888 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Grind_Text_0
	return

PinestampAllotments_EventScript_Grind_5:
	return

PinestampAllotments_EventScript_Grind_8:
# 899 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Grind_Text_2
	return


PinestampAllotments_EventScript_Miller::
# 908 "data/maps/PinestampAllotments/scripts.pory"
	lock
# 909 "data/maps/PinestampAllotments/scripts.pory"
	faceplayer
# 910 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 911 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Miller_2
# 916 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_MILLER
# 917 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Chat
# 918 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 919 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 920 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8009
# 921 "data/maps/PinestampAllotments/scripts.pory"
	case 0, PinestampAllotments_EventScript_Miller_6
# 922 "data/maps/PinestampAllotments/scripts.pory"
	case 1, PinestampAllotments_EventScript_Miller_7
# 923 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Miller_Text_3
PinestampAllotments_EventScript_Miller_4:
# 925 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 926 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 927 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_SWAP, PinestampAllotments_EventScript_Miller_11
# 929 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_GRIND, PinestampAllotments_EventScript_Miller_12
PinestampAllotments_EventScript_Miller_9:
# 932 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Miller_Text_4
# 933 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Miller_2:
# 912 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Miller_Text_0
# 913 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Miller_6:
# 921 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Miller_Text_1
	goto PinestampAllotments_EventScript_Miller_4

PinestampAllotments_EventScript_Miller_7:
# 922 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Miller_Text_2
	goto PinestampAllotments_EventScript_Miller_4

PinestampAllotments_EventScript_Miller_11:
# 928 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Swap
	goto PinestampAllotments_EventScript_Miller_9

PinestampAllotments_EventScript_Miller_12:
# 930 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Grind
	goto PinestampAllotments_EventScript_Miller_9


PinestampAllotments_EventScript_SeedMerchant::
# 938 "data/maps/PinestampAllotments/scripts.pory"
	lock
# 939 "data/maps/PinestampAllotments/scripts.pory"
	faceplayer
# 940 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 941 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_SeedMerchant_2
# 946 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_MERCHANT
# 947 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Chat
# 948 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 949 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 950 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8009
# 951 "data/maps/PinestampAllotments/scripts.pory"
	case 0, PinestampAllotments_EventScript_SeedMerchant_6
# 952 "data/maps/PinestampAllotments/scripts.pory"
	case 1, PinestampAllotments_EventScript_SeedMerchant_7
# 953 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedMerchant_Text_3
PinestampAllotments_EventScript_SeedMerchant_4:
# 955 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 956 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 957 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampAllotments_EventScript_SeedMerchant_11
# 962 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampAllotments_EventScript_SeedMerchant_12
# 971 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_SWAP, PinestampAllotments_EventScript_SeedMerchant_13
PinestampAllotments_EventScript_SeedMerchant_9:
# 974 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SeedMerchant_Text_7
# 975 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_SeedMerchant_2:
# 942 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SeedMerchant_Text_0
# 943 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_SeedMerchant_6:
# 951 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedMerchant_Text_1
	goto PinestampAllotments_EventScript_SeedMerchant_4

PinestampAllotments_EventScript_SeedMerchant_7:
# 952 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedMerchant_Text_2
	goto PinestampAllotments_EventScript_SeedMerchant_4

PinestampAllotments_EventScript_SeedMerchant_11:
# 958 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_MERCHANT
# 959 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 0, 0
# 960 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedMerchant_Text_4
# 961 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SeedShop
	goto PinestampAllotments_EventScript_SeedMerchant_9

PinestampAllotments_EventScript_SeedMerchant_12:
# 963 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_MERCHANT
# 964 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 965 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_SeedMerchant_14
# 968 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SeedMerchant_Text_6
# 969 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampAllotments_EventScript_SeedMerchant_9

PinestampAllotments_EventScript_SeedMerchant_13:
# 972 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Swap
	goto PinestampAllotments_EventScript_SeedMerchant_9

PinestampAllotments_EventScript_SeedMerchant_14:
# 966 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SeedMerchant_Text_5
	goto PinestampAllotments_EventScript_SeedMerchant_9


PinestampAllotments_EventScript_Combee::
# 981 "data/maps/PinestampAllotments/scripts.pory"
	lock
# 982 "data/maps/PinestampAllotments/scripts.pory"
	faceplayer
# 983 "data/maps/PinestampAllotments/scripts.pory"
	waitse
# 984 "data/maps/PinestampAllotments/scripts.pory"
	playmoncry SPECIES_COMBEE, CRY_MODE_NORMAL
# 985 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Combee_Text_0
# 986 "data/maps/PinestampAllotments/scripts.pory"
	waitmoncry
# 987 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 988 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 989 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_PERK_HONEY
# 990 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckTreat
# 991 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Combee_2
# 996 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Combee_Text_2
PinestampAllotments_EventScript_Combee_1:
# 998 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 999 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Combee_2:
# 992 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Combee_Text_1
# 993 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8005, ITEM_HONEY
# 994 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TakeTreat
	goto PinestampAllotments_EventScript_Combee_1


PinestampAllotments_EventScript_SeedShop::
# 1007 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1008 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSeedShop
# 1009 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 14, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_SeedShop_2:
# 1010 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_SeedShop_3
# 1026 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_SeedShop_3:
# 1011 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BuySeeds
# 1012 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1013 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_BUY_DONE, PinestampAllotments_EventScript_SeedShop_7
# 1017 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_BUY_NO_MONEY, PinestampAllotments_EventScript_SeedShop_8
# 1020 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedShop_Text_2
PinestampAllotments_EventScript_SeedShop_5:
# 1022 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1023 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSeedShop
# 1024 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 14, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_SeedShop_2

PinestampAllotments_EventScript_SeedShop_7:
# 1014 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 1015 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 1016 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedShop_Text_0
	goto PinestampAllotments_EventScript_SeedShop_5

PinestampAllotments_EventScript_SeedShop_8:
# 1018 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedShop_Text_1
	goto PinestampAllotments_EventScript_SeedShop_5


PinestampAllotments_EventScript_FurnitureShop::
# 1032 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1033 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushFurniture
# 1034 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 12, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_FurnitureShop_2:
# 1035 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_FurnitureShop_3
# 1051 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_FurnitureShop_3:
# 1036 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BuyFurniture
# 1037 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1038 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_BUY_DONE, PinestampAllotments_EventScript_FurnitureShop_7
# 1042 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_BUY_NO_MONEY, PinestampAllotments_EventScript_FurnitureShop_8
# 1045 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_FurnitureShop_Text_2
PinestampAllotments_EventScript_FurnitureShop_5:
# 1047 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1048 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushFurniture
# 1049 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 12, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_FurnitureShop_2

PinestampAllotments_EventScript_FurnitureShop_7:
# 1039 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 1040 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 1041 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_FurnitureShop_Text_0
	goto PinestampAllotments_EventScript_FurnitureShop_5

PinestampAllotments_EventScript_FurnitureShop_8:
# 1043 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_FurnitureShop_Text_1
	goto PinestampAllotments_EventScript_FurnitureShop_5


PinestampAllotments_EventScript_SellGoods::
# 1058 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 0, 0
PinestampAllotments_EventScript_SellGoods_2:
# 1059 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampAllotments_EventScript_SellGoods_3
PinestampAllotments_EventScript_SellGoods_1:
# 1081 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_SellGoods_3:
# 1060 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SellGoods_Text_0
# 1061 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1062 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGoodsToSell
# 1063 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 12, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1064 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_SellGoods_6
# 1067 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1068 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_SELL_EVERYTHING
	goto_if_eq PinestampAllotments_EventScript_SellGoods_9
# 1071 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_HowMany
PinestampAllotments_EventScript_SellGoods_8:
# 1073 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampAllotments_EventScript_SellGoods_14
PinestampAllotments_EventScript_SellGoods_12:
# 1079 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CountGoodsToSell
	goto PinestampAllotments_EventScript_SellGoods_2

PinestampAllotments_EventScript_SellGoods_6:
	goto PinestampAllotments_EventScript_SellGoods_1

PinestampAllotments_EventScript_SellGoods_9:
# 1069 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SellGoods_Text_1, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_SellGoods_8

PinestampAllotments_EventScript_SellGoods_13:
# 1074 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_SellGoods
# 1075 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 1076 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 1077 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SellGoods_Text_2
	goto PinestampAllotments_EventScript_SellGoods_12

PinestampAllotments_EventScript_SellGoods_14:
# 1073 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_SellGoods_13
	goto PinestampAllotments_EventScript_SellGoods_12


PinestampAllotments_EventScript_HowMany:
# 1086 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetMood
# 1087 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1088 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MOOD_WANTED, PinestampAllotments_EventScript_HowMany_3
# 1090 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MOOD_GLUT, PinestampAllotments_EventScript_HowMany_4
# 1092 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MOOD_ENOUGH, PinestampAllotments_EventScript_HowMany_5
# 1095 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_HowMany_Text_3
PinestampAllotments_EventScript_HowMany_1:
# 1097 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1098 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushAmounts
# 1099 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 16, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	return

PinestampAllotments_EventScript_HowMany_3:
# 1089 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_HowMany_Text_0
	goto PinestampAllotments_EventScript_HowMany_1

PinestampAllotments_EventScript_HowMany_4:
# 1091 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_HowMany_Text_1
	goto PinestampAllotments_EventScript_HowMany_1

PinestampAllotments_EventScript_HowMany_5:
# 1093 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_HowMany_Text_2
	goto PinestampAllotments_EventScript_HowMany_1


PinestampAllotments_EventScript_Plot::
# 1106 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1107 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckPlot
# 1108 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1109 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_NOT_YOURS, PinestampAllotments_EventScript_Plot_3
# 1111 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_NO_SEEDS, PinestampAllotments_EventScript_Plot_4
# 1113 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_BARE, PinestampAllotments_EventScript_Plot_5
# 1115 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_DRY, PinestampAllotments_EventScript_Plot_6
# 1118 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_WET, PinestampAllotments_EventScript_Plot_7
# 1122 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_RIPE, PinestampAllotments_EventScript_Plot_8
# 1144 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_8
PinestampAllotments_EventScript_Plot_1:
# 1146 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1147 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Plot_3:
# 1110 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_0
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_4:
# 1112 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_1
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_5:
# 1114 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Sow
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_6:
# 1116 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TimeLeft
# 1117 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferWater
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_7:
# 1119 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TimeLeft
# 1120 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_2
# 1121 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferMulch
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_8:
# 1123 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8007, FALSE
# 1124 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CanUseTractor
# 1125 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Plot_11
PinestampAllotments_EventScript_Plot_10:
# 1129 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HarvestPlot
# 1130 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SUCCESS
# 1131 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1132 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq PinestampAllotments_EventScript_Plot_14
# 1134 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, TRUE
	goto_if_eq PinestampAllotments_EventScript_Plot_15
# 1137 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_6
PinestampAllotments_EventScript_Plot_13:
# 1139 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampAllotments_EventScript_Plot_20
PinestampAllotments_EventScript_Plot_19:
# 1142 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Extras
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_11:
# 1126 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_3, MSGBOX_YESNO
# 1127 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
	goto PinestampAllotments_EventScript_Plot_10

PinestampAllotments_EventScript_Plot_14:
# 1133 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_4
	goto PinestampAllotments_EventScript_Plot_13

PinestampAllotments_EventScript_Plot_15:
# 1135 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_5
	goto PinestampAllotments_EventScript_Plot_13

PinestampAllotments_EventScript_Plot_20:
# 1140 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_7
	goto PinestampAllotments_EventScript_Plot_19


PinestampAllotments_EventScript_TimeLeft:
# 1152 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, 1
	goto_if_le PinestampAllotments_EventScript_TimeLeft_2
# 1155 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TimeLeft_Text_1
PinestampAllotments_EventScript_TimeLeft_1:
# 1157 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetPlotMulch
# 1158 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_TimeLeft_6
PinestampAllotments_EventScript_TimeLeft_5:
	return

PinestampAllotments_EventScript_TimeLeft_2:
# 1153 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TimeLeft_Text_0
	goto PinestampAllotments_EventScript_TimeLeft_1

PinestampAllotments_EventScript_TimeLeft_6:
# 1159 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TimeLeft_Text_2
	goto PinestampAllotments_EventScript_TimeLeft_5


PinestampAllotments_EventScript_OfferMulch:
# 1166 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckMulch
# 1167 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_OfferMulch_2
# 1170 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferMulch_Text_0, MSGBOX_YESNO
# 1171 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_OfferMulch_5
# 1174 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_OfferMulch_Text_1
# 1175 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1176 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushMulches
# 1177 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1178 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_OfferMulch_8
# 1181 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1182 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SpreadMulch
	return

PinestampAllotments_EventScript_OfferMulch_2:
	return

PinestampAllotments_EventScript_OfferMulch_5:
	return

PinestampAllotments_EventScript_OfferMulch_8:
	return


PinestampAllotments_EventScript_SpreadMulch:
# 1188 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_DescribeMulch
# 1189 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_SpreadMulch_2
# 1192 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SpreadMulch_Text_1, MSGBOX_YESNO
PinestampAllotments_EventScript_SpreadMulch_1:
# 1194 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_SpreadMulch_6
PinestampAllotments_EventScript_SpreadMulch_5:
	return

PinestampAllotments_EventScript_SpreadMulch_2:
# 1190 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SpreadMulch_Text_0, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_SpreadMulch_1

PinestampAllotments_EventScript_SpreadMulch_6:
# 1195 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_MulchRow
# 1196 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_DIG
# 1197 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_DescribeMulch
# 1198 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SpreadMulch_Text_2
	goto PinestampAllotments_EventScript_SpreadMulch_5


PinestampAllotments_EventScript_UseMulch::
# 1205 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1206 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckPlot
# 1207 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_ITEM_ID
# 1208 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SpreadMulch
# 1209 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1210 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end


PinestampAllotments_EventScript_Extras:
# 1216 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetExtra
PinestampAllotments_EventScript_Extras_2:
# 1217 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_EXTRA_NONE
	goto_if_ne PinestampAllotments_EventScript_Extras_3
	return

PinestampAllotments_EventScript_Extras_3:
# 1218 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1219 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_EXTRA_SAVED_SEEDS, PinestampAllotments_EventScript_Extras_7
# 1221 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_EXTRA_SEEDS, PinestampAllotments_EventScript_Extras_8
# 1223 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_EXTRA_CROP, PinestampAllotments_EventScript_Extras_9
# 1225 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_EXTRA_GROWS_AGAIN, PinestampAllotments_EventScript_Extras_10
PinestampAllotments_EventScript_Extras_5:
# 1228 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetExtra
	goto PinestampAllotments_EventScript_Extras_2

PinestampAllotments_EventScript_Extras_7:
# 1220 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Extras_Text_0
	goto PinestampAllotments_EventScript_Extras_5

PinestampAllotments_EventScript_Extras_8:
# 1222 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Extras_Text_1
	goto PinestampAllotments_EventScript_Extras_5

PinestampAllotments_EventScript_Extras_9:
# 1224 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Extras_Text_2
	goto PinestampAllotments_EventScript_Extras_5

PinestampAllotments_EventScript_Extras_10:
# 1226 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Extras_Text_3
	goto PinestampAllotments_EventScript_Extras_5


PinestampAllotments_EventScript_Sow:
# 1234 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Sow_Text_0
# 1235 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1236 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSeeds
# 1237 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1238 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Sow_2
# 1241 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1242 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8007, FALSE
# 1243 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CanUseTractor
# 1244 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Sow_5
PinestampAllotments_EventScript_Sow_4:
# 1248 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PlantPlot
# 1249 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_DIG
# 1250 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_gt PinestampAllotments_EventScript_Sow_8
# 1253 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_3
PinestampAllotments_EventScript_Sow_7:
# 1255 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetCompost
# 1256 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampAllotments_EventScript_Sow_12
PinestampAllotments_EventScript_Sow_11:
# 1264 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckPlot
# 1265 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PLOT_DRY
	goto_if_eq PinestampAllotments_EventScript_Sow_15
PinestampAllotments_EventScript_Sow_14:
	return

PinestampAllotments_EventScript_Sow_2:
	return

PinestampAllotments_EventScript_Sow_5:
# 1245 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_1, MSGBOX_YESNO
# 1246 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
	goto PinestampAllotments_EventScript_Sow_4

PinestampAllotments_EventScript_Sow_8:
# 1251 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_2
	goto PinestampAllotments_EventScript_Sow_7

PinestampAllotments_EventScript_Sow_12:
# 1257 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_4, MSGBOX_YESNO
# 1258 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_Sow_17
	goto PinestampAllotments_EventScript_Sow_11

PinestampAllotments_EventScript_Sow_15:
# 1266 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferWater
	goto PinestampAllotments_EventScript_Sow_14

PinestampAllotments_EventScript_Sow_17:
# 1259 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CompostPlot
# 1260 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_DIG
# 1261 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_5
	goto PinestampAllotments_EventScript_Sow_11


PinestampAllotments_EventScript_OfferWater:
	checkitem ITEM_WAILMER_PAIL
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_OfferWater_2
# 1276 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_UPGRADE_SHED
# 1277 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckUpgrade
# 1278 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_OfferWater_5
# 1281 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferWater_Text_2, MSGBOX_YESNO
PinestampAllotments_EventScript_OfferWater_4:
# 1283 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_OfferWater_9
PinestampAllotments_EventScript_OfferWater_8:
	return

PinestampAllotments_EventScript_OfferWater_2:
# 1273 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferWater_Text_0
	return

PinestampAllotments_EventScript_OfferWater_5:
# 1279 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferWater_Text_1, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_OfferWater_4

PinestampAllotments_EventScript_OfferWater_9:
# 1284 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Water
	goto PinestampAllotments_EventScript_OfferWater_8


PinestampAllotments_EventScript_Water:
# 1290 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1291 "data/maps/PinestampAllotments/scripts.pory"
	special DoWateringBerryTreeAnim
# 1292 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_WaterPlot
	return


PinestampAllotments_EventScript_UsePail::
# 1298 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1299 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckPlot
# 1300 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Water
# 1301 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end


PinestampAllotments_EventScript_Store::
# 1308 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1309 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1310 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Store_2
# 1315 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGoods
# 1316 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Store_5
# 1319 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Store_Text_2
# 1320 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1321 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1322 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_Store_12
PinestampAllotments_EventScript_Store_4:
# 1327 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSeedStore
# 1328 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_Store_9
# 1331 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Store_Text_4
# 1332 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1333 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_Store_8:
# 1335 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1336 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Store_2:
# 1311 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Store_Text_0
# 1312 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Store_5:
# 1317 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Store_Text_1
	goto PinestampAllotments_EventScript_Store_4

PinestampAllotments_EventScript_Store_9:
# 1329 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Store_Text_3
	goto PinestampAllotments_EventScript_Store_8

PinestampAllotments_EventScript_Store_12:
# 1323 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1324 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Pack
	goto PinestampAllotments_EventScript_Store_4


PinestampAllotments_EventScript_Pack:
# 1342 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CanPack
# 1343 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_Pack_2
# 1346 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Pack_Text_0
# 1347 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1348 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushPackAmounts
# 1349 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1350 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Pack_5
# 1353 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PackGoods
# 1354 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Pack_8
# 1358 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Pack_Text_2
PinestampAllotments_EventScript_Pack_7:
	return

PinestampAllotments_EventScript_Pack_2:
	return

PinestampAllotments_EventScript_Pack_5:
	return

PinestampAllotments_EventScript_Pack_8:
# 1355 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SUCCESS
# 1356 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Pack_Text_1
	goto PinestampAllotments_EventScript_Pack_7


PinestampAllotments_EventScript_Barn:
# 1364 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Barn_Text_0
# 1365 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1366 "data/maps/PinestampAllotments/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, PinestampAllotments_EventScript_Barn_Text_1, PinestampAllotments_EventScript_Barn_Text_2, PinestampAllotments_EventScript_Barn_Text_3
# 1367 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1368 "data/maps/PinestampAllotments/scripts.pory"
	case 0, PinestampAllotments_EventScript_Barn_3
# 1370 "data/maps/PinestampAllotments/scripts.pory"
	case 1, PinestampAllotments_EventScript_Barn_4
PinestampAllotments_EventScript_Barn_1:
	return

PinestampAllotments_EventScript_Barn_3:
# 1369 "data/maps/PinestampAllotments/scripts.pory"
	goto PinestampAllotments_EventScript_Store
	goto PinestampAllotments_EventScript_Barn_1

PinestampAllotments_EventScript_Barn_4:
# 1371 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8006, ALLOTMENT_MAKER_MILL
# 1372 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_MakeThings
	goto PinestampAllotments_EventScript_Barn_1


PinestampAllotments_EventScript_Overgrown::
# 1380 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1381 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLand
# 1382 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 1383 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1384 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_BRUSH, PinestampAllotments_EventScript_Overgrown_3
# 1386 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_YARD, PinestampAllotments_EventScript_Overgrown_4
# 1388 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_Overgrown_5
# 1390 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_TREES, PinestampAllotments_EventScript_Overgrown_6
# 1393 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_4
# 1394 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Overgrown_1:
# 1397 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1398 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Overgrown_9
# 1402 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_FindHelper
# 1403 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1404 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_HELPER_READY, PinestampAllotments_EventScript_Overgrown_13
# 1409 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_HELPER_TOO_LOW, PinestampAllotments_EventScript_Overgrown_14
PinestampAllotments_EventScript_Overgrown_11:
# 1412 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1413 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Overgrown_3:
# 1385 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_0
	goto PinestampAllotments_EventScript_Overgrown_1

PinestampAllotments_EventScript_Overgrown_4:
# 1387 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_1
	goto PinestampAllotments_EventScript_Overgrown_1

PinestampAllotments_EventScript_Overgrown_5:
# 1389 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_2
	goto PinestampAllotments_EventScript_Overgrown_1

PinestampAllotments_EventScript_Overgrown_6:
# 1391 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_3
	goto PinestampAllotments_EventScript_Overgrown_1

PinestampAllotments_EventScript_Overgrown_9:
# 1399 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Overgrown_13:
# 1405 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_5, MSGBOX_YESNO
# 1406 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_Overgrown_15
	goto PinestampAllotments_EventScript_Overgrown_11

PinestampAllotments_EventScript_Overgrown_14:
# 1410 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_6
	goto PinestampAllotments_EventScript_Overgrown_11

PinestampAllotments_EventScript_Overgrown_15:
# 1407 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_ClearLand
	goto PinestampAllotments_EventScript_Overgrown_11


# 1417 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_Helper:
# 1418 "data/maps/PinestampAllotments/scripts.pory"
	delay_16
# 1419 "data/maps/PinestampAllotments/scripts.pory"
	jump_in_place_down
# 1420 "data/maps/PinestampAllotments/scripts.pory"
	delay_8
# 1421 "data/maps/PinestampAllotments/scripts.pory"
	jump_in_place_down
# 1422 "data/maps/PinestampAllotments/scripts.pory"
	delay_16
	step_end

PinestampAllotments_EventScript_ClearLand:
# 1427 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1428 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PrepareHelper
# 1429 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x800A, VAR_RESULT
# 1430 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x800A, TRUE
	goto_if_eq PinestampAllotments_EventScript_ClearLand_2
PinestampAllotments_EventScript_ClearLand_1:
# 1436 "data/maps/PinestampAllotments/scripts.pory"
	playmoncry VAR_0x8007, CRY_MODE_NORMAL
# 1437 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x800A, TRUE
	goto_if_eq PinestampAllotments_EventScript_ClearLand_5
PinestampAllotments_EventScript_ClearLand_4:
# 1441 "data/maps/PinestampAllotments/scripts.pory"
	waitmoncry
# 1442 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1443 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_BRUSH, PinestampAllotments_EventScript_ClearLand_9
# 1444 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_YARD, PinestampAllotments_EventScript_ClearLand_10
# 1445 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_ClearLand_11
# 1446 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_3
PinestampAllotments_EventScript_ClearLand_7:
# 1448 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1449 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1450 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_ClearingSound
# 1451 "data/maps/PinestampAllotments/scripts.pory"
	delay 24
# 1452 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_ClearingSound
# 1453 "data/maps/PinestampAllotments/scripts.pory"
	delay 24
# 1454 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ClearLandHere
# 1455 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x800A, TRUE
	goto_if_eq PinestampAllotments_EventScript_ClearLand_14
PinestampAllotments_EventScript_ClearLand_13:
# 1458 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 1459 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1460 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_BRUSH, PinestampAllotments_EventScript_ClearLand_18
# 1462 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_YARD, PinestampAllotments_EventScript_ClearLand_19
# 1464 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_ClearLand_20
# 1467 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_7
PinestampAllotments_EventScript_ClearLand_16:
	return

PinestampAllotments_EventScript_ClearLand_2:
# 1431 "data/maps/PinestampAllotments/scripts.pory"
	clearflag FLAG_TEMP_12
# 1432 "data/maps/PinestampAllotments/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_HELPER, VAR_0x8008, VAR_0x8009
# 1433 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_BALL_OPEN
# 1434 "data/maps/PinestampAllotments/scripts.pory"
	addobject LOCALID_PINESTAMP_HELPER
	goto PinestampAllotments_EventScript_ClearLand_1

PinestampAllotments_EventScript_ClearLand_5:
# 1438 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPER, PinestampAllotments_Movement_Helper
# 1439 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement LOCALID_PINESTAMP_HELPER
	goto PinestampAllotments_EventScript_ClearLand_4

PinestampAllotments_EventScript_ClearLand_9:
# 1443 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_0
	goto PinestampAllotments_EventScript_ClearLand_7

PinestampAllotments_EventScript_ClearLand_10:
# 1444 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_1
	goto PinestampAllotments_EventScript_ClearLand_7

PinestampAllotments_EventScript_ClearLand_11:
# 1445 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_2
	goto PinestampAllotments_EventScript_ClearLand_7

PinestampAllotments_EventScript_ClearLand_14:
# 1456 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPER
	goto PinestampAllotments_EventScript_ClearLand_13

PinestampAllotments_EventScript_ClearLand_18:
# 1461 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_4
	goto PinestampAllotments_EventScript_ClearLand_16

PinestampAllotments_EventScript_ClearLand_19:
# 1463 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_5
	goto PinestampAllotments_EventScript_ClearLand_16

PinestampAllotments_EventScript_ClearLand_20:
# 1465 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_6
	goto PinestampAllotments_EventScript_ClearLand_16


PinestampAllotments_EventScript_ClearingSound:
# 1473 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1474 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_ClearingSound_3
# 1475 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_TREES, PinestampAllotments_EventScript_ClearingSound_4
# 1476 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_CUT
PinestampAllotments_EventScript_ClearingSound_1:
	return

PinestampAllotments_EventScript_ClearingSound_3:
# 1474 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_STRENGTH
	goto PinestampAllotments_EventScript_ClearingSound_1

PinestampAllotments_EventScript_ClearingSound_4:
# 1475 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_VITAL_THROW2
	goto PinestampAllotments_EventScript_ClearingSound_1


PinestampAllotments_EventScript_Place::
# 1484 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1485 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetPlace
# 1486 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1487 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_BED2_MARKER, PinestampAllotments_EventScript_Place_3
# 1489 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_BED3_MARKER, PinestampAllotments_EventScript_Place_4
# 1491 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_BARN_SPOT, PinestampAllotments_EventScript_Place_5
# 1493 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_GREENHOUSE_SPOT, PinestampAllotments_EventScript_Place_6
# 1495 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_SHED, PinestampAllotments_EventScript_Place_7
# 1503 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_COMPOST, PinestampAllotments_EventScript_Place_8
# 1505 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_BARN, PinestampAllotments_EventScript_Place_9
# 1507 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_GREENHOUSE, PinestampAllotments_EventScript_Place_10
# 1509 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_PUMP, PinestampAllotments_EventScript_Place_11
# 1511 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_SCARECROW, PinestampAllotments_EventScript_Place_12
# 1513 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_TRACTOR, PinestampAllotments_EventScript_Place_13
# 1516 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_10
PinestampAllotments_EventScript_Place_1:
# 1518 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1519 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Place_3:
# 1488 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_0
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_4:
# 1490 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_1
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_5:
# 1492 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_2
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_6:
# 1494 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_3
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_7:
# 1496 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_UPGRADE_SHED
# 1497 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckUpgrade
# 1498 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Place_15
# 1501 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_5
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_8:
# 1504 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Compost
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_9:
# 1506 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Barn
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_10:
# 1508 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_6
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_11:
# 1510 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_7
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_12:
# 1512 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_8
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_13:
# 1514 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_9
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_15:
# 1499 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_4
	goto PinestampAllotments_EventScript_Place_1


PinestampAllotments_EventScript_Tractor::
# 1524 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_9, MSGBOX_SIGN
	return


PinestampAllotments_EventScript_Compost:
# 1528 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetCompost
# 1529 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Compost_Text_0
# 1530 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGoodsToCompost
# 1531 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Compost_2
# 1535 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Compost_Text_2
# 1536 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1537 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1538 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Compost_5
# 1541 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1542 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushCompostAmounts
# 1543 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1544 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Compost_8
# 1547 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_TurnToCompost
# 1548 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_DIG
# 1549 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Compost_11
# 1552 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Compost_Text_4
PinestampAllotments_EventScript_Compost_10:
	return

PinestampAllotments_EventScript_Compost_2:
# 1532 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Compost_Text_1
	return

PinestampAllotments_EventScript_Compost_5:
	return

PinestampAllotments_EventScript_Compost_8:
	return

PinestampAllotments_EventScript_Compost_11:
# 1550 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Compost_Text_3
	goto PinestampAllotments_EventScript_Compost_10


PinestampAllotments_EventScript_NeighboursPlot::
# 1560 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_NeighboursPlot_Text_0, MSGBOX_SIGN
	return


PinestampAllotments_EventScript_Board::
# 1564 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1565 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Board_Text_0
# 1566 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1567 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Board_2
# 1573 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Board_Text_1
# 1574 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1575 "data/maps/PinestampAllotments/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampAllotments_EventScript_Board_Text_2, PinestampAllotments_EventScript_Board_Text_3, PinestampAllotments_EventScript_Board_Text_4, PinestampAllotments_EventScript_Barn_Text_3
# 1576 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1577 "data/maps/PinestampAllotments/scripts.pory"
	case 0, PinestampAllotments_EventScript_Board_6
# 1579 "data/maps/PinestampAllotments/scripts.pory"
	case 1, PinestampAllotments_EventScript_Board_7
# 1581 "data/maps/PinestampAllotments/scripts.pory"
	case 2, PinestampAllotments_EventScript_Board_8
PinestampAllotments_EventScript_Board_4:
# 1588 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1589 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Board_2:
# 1568 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_BoardMarket
# 1569 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1570 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Board_6:
# 1578 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_BoardMarket
	goto PinestampAllotments_EventScript_Board_4

PinestampAllotments_EventScript_Board_7:
# 1580 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_BoardOrders
	goto PinestampAllotments_EventScript_Board_4

PinestampAllotments_EventScript_Board_8:
# 1582 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Board_Text_5
# 1583 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowAllHearts
# 1584 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1585 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 1586 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HideHearts
	goto PinestampAllotments_EventScript_Board_4


PinestampAllotments_EventScript_BoardMarket:
# 1594 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetMarketNews
# 1595 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1596 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MARKET_TODAY, PinestampAllotments_EventScript_BoardMarket_3
# 1598 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MARKET_TOMORROW, PinestampAllotments_EventScript_BoardMarket_4
# 1601 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_2
PinestampAllotments_EventScript_BoardMarket_1:
# 1603 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetMarketNews
# 1604 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_3
	return

PinestampAllotments_EventScript_BoardMarket_3:
# 1597 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_0
	goto PinestampAllotments_EventScript_BoardMarket_1

PinestampAllotments_EventScript_BoardMarket_4:
# 1599 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_1
	goto PinestampAllotments_EventScript_BoardMarket_1


PinestampAllotments_EventScript_BoardOrders:
# 1609 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8005, 0
# 1610 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8007, 0
PinestampAllotments_EventScript_BoardOrders_2:
# 1611 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_ORDER_COUNT
	goto_if_lt PinestampAllotments_EventScript_BoardOrders_3
# 1621 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, 0
	goto_if_eq PinestampAllotments_EventScript_BoardOrders_6
# 1624 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardOrders_Text_3
PinestampAllotments_EventScript_BoardOrders_5:
	return

PinestampAllotments_EventScript_BoardOrders_3:
# 1612 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetOrder
# 1613 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_BoardOrders_10
PinestampAllotments_EventScript_BoardOrders_9:
# 1619 "data/maps/PinestampAllotments/scripts.pory"
	addvar VAR_0x8005, 1
	goto PinestampAllotments_EventScript_BoardOrders_2

PinestampAllotments_EventScript_BoardOrders_6:
# 1622 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardOrders_Text_2
	goto PinestampAllotments_EventScript_BoardOrders_5

PinestampAllotments_EventScript_BoardOrders_10:
# 1614 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardOrders_Text_0
# 1615 "data/maps/PinestampAllotments/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_0x8006
# 1616 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardOrders_Text_1
# 1617 "data/maps/PinestampAllotments/scripts.pory"
	addvar VAR_0x8007, 1
	goto PinestampAllotments_EventScript_BoardOrders_9


PinestampAllotments_EventScript_Tools::
# 1630 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Tools_Text_0, MSGBOX_SIGN
	return


PinestampAllotments_EventScript_BedMarker::
# 1634 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1635 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1636 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampAllotments_EventScript_BedMarker_2
# 1639 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BedMarker_Text_1
PinestampAllotments_EventScript_BedMarker_1:
# 1641 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_BedMarker_2:
# 1637 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BedMarker_Text_0
	goto PinestampAllotments_EventScript_BedMarker_1


# 40 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_EventScript_MeetSeng_Movement_0:
# 40 "data/maps/PinestampAllotments/scripts.pory"
	face_left
	step_end

PinestampAllotments_EventScript_MeetSeng_Text_0:
# 52 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah, a visitor! Don't see many of those\n"
	.string "down here.\p"
	.string "Everyone calls me Uncle Seng. I look\n"
	.string "after the allotments.\n"
	.string "Well, I look after what's left of them.$"

PinestampAllotments_EventScript_MeetSeng_Text_1:
# 53 "data/maps/PinestampAllotments/scripts.pory"
	.string "Half the town used to grow something\n"
	.string "here. Then people got busy, and the\l"
	.string "weeds didn't.\p"
	.string "That bed behind me has been empty for\n"
	.string "years. Good soil, too.$"

PinestampAllotments_EventScript_OfferBed_Text_0:
# 68 "data/maps/PinestampAllotments/scripts.pory"
	.string "How about it? Would you like to grow\n"
	.string "something?$"

PinestampAllotments_EventScript_OfferBed_Text_1:
# 70 "data/maps/PinestampAllotments/scripts.pory"
	.string "No hurry. The soil isn't going anywhere.\p"
	.string "If you change your mind, I'm always\n"
	.string "here.$"

PinestampAllotments_EventScript_OfferBed_Text_2:
# 75 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ha! I knew it. You've got gardener's\n"
	.string "hands.\p"
	.string "You'll need something to water with.$"

PinestampAllotments_EventScript_OfferBed_Text_3:
# 78 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ha! I knew it. You've got gardener's\n"
	.string "hands.\n"
	.string "And you've brought your own pail!$"

PinestampAllotments_EventScript_OfferBed_Text_4:
# 80 "data/maps/PinestampAllotments/scripts.pory"
	.string "And seeds, of course. Pak choi and\n"
	.string "carrots, the easy ones.$"

PinestampAllotments_EventScript_OfferBed_Text_5:
# 82 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} received six pak choi seeds\n"
	.string "and six carrot seeds!$"

PinestampAllotments_EventScript_OfferBed_Text_6:
# 86 "data/maps/PinestampAllotments/scripts.pory"
	.string "The gate's on the far side of the bed.\n"
	.string "Off you go!$"

PinestampAllotments_EventScript_HowItWorks_Text_0:
# 92 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's simple. Face a bare patch of soil\n"
	.string "and choose what to sow.\p"
	.string "Water it once, and again when it's grown\n"
	.string "a bit. The more you water, the more you\l"
	.string "pick.$"

PinestampAllotments_EventScript_HowItWorks_Text_1:
# 93 "data/maps/PinestampAllotments/scripts.pory"
	.string "If you ever come across somebody\n"
	.string "selling mulch, buy a bag. One bag does a\l"
	.string "whole row, and each sort does something\l"
	.string "different.$"

PinestampAllotments_EventScript_HowItWorks_Text_2:
# 94 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nothing dies if you forget. This is a\n"
	.string "garden, not a Gym.\p"
	.string "Whatever you pick goes into the farm\n"
	.string "store, over by the seed sacks.$"

PinestampAllotments_EventScript_HowItWorks_Text_3:
# 95 "data/maps/PinestampAllotments/scripts.pory"
	.string "The berry patch up behind the pond is\n"
	.string "yours as well.\n"
	.string "Ten trees, if you've got the Berries for\l"
	.string "it.$"

PinestampAllotments_EventScript_HowItWorks_Text_4:
# 96 "data/maps/PinestampAllotments/scripts.pory"
	.string "The town has a market on Wednesdays\n"
	.string "and Saturdays. Sell what you grow\l"
	.string "there, and buy better seeds.\p"
	.string "Any other day, try the seed merchant at\n"
	.string "the gate. And the miller likes a swap.\p"
	.string "Check the notice board first. It says\n"
	.string "what people want.$"

PinestampAllotments_EventScript_HowItWorks_Text_5:
# 97 "data/maps/PinestampAllotments/scripts.pory"
	.string "And use the cottage! It comes with the\n"
	.string "bed. The bed in the garden, I mean.\l"
	.string "Though there's one of the other sort\l"
	.string "inside, too.\p"
	.string "There's a work table as well, if you'd\n"
	.string "rather sell something made than\l"
	.string "something muddy.$"

PinestampAllotments_EventScript_HowItWorks_Text_6:
# 98 "data/maps/PinestampAllotments/scripts.pory"
	.string "Grow some wheat and the miller will grind\n"
	.string "it for you. The baker's mad for flour.\p"
	.string "And if you get on well with the market\n"
	.string "people, ask to be a partner. They've all\l"
	.string "got kitchens!$"

PinestampAllotments_EventScript_Seng_Text_0:
# 107 "data/maps/PinestampAllotments/scripts.pory"
	.string "That bed's still empty, you know.$"

PinestampAllotments_EventScript_Seng_Text_1:
# 120 "data/maps/PinestampAllotments/scripts.pory"
	.string "Anything you need?$"

PinestampAllotments_EventScript_Seng_Text_2:
# 130 "data/maps/PinestampAllotments/scripts.pory"
	.string "Then I'll get back to my tea.$"

PinestampAllotments_EventScript_Lessons_Text_0:
# 140 "data/maps/PinestampAllotments/scripts.pory"
	.string "Now that you've settled in, let me show\n"
	.string "you how it's all done.\p"
	.string "Just the basics. It won't take long.$"

PinestampAllotments_EventScript_Lessons_Text_1:
# 147 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've got something in the ground!\n"
	.string "That bed's been waiting years for this.$"

PinestampAllotments_EventScript_Lessons_Text_2:
# 150 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nice and damp. You've a light touch with\n"
	.string "that pail.\p"
	.string "Have these. Cabbages take their time,\n"
	.string "so get them in early.$"

PinestampAllotments_EventScript_Lessons_Text_3:
# 153 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} received six cabbage seeds\n"
	.string "and six carrot seeds!$"

PinestampAllotments_EventScript_Lessons_Text_4:
# 158 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your first harvest! Doesn't it look\n"
	.string "better than anything in a shop?$"

PinestampAllotments_EventScript_Lessons_Text_5:
# 161 "data/maps/PinestampAllotments/scripts.pory"
	.string "You made that? At that old table? My\n"
	.string "wife used to do her pickles there.\p"
	.string "Here. She'd want you to have this.$"

PinestampAllotments_EventScript_Lessons_Text_6:
# 165 "data/maps/PinestampAllotments/scripts.pory"
	.string "Sown, grown and sold! That's all there is\n"
	.string "to it. The rest is weather.$"

PinestampAllotments_EventScript_Lessons_Text_7:
# 167 "data/maps/PinestampAllotments/scripts.pory"
	.string "You'd better have this, then. I'm too old\n"
	.string "to use it.$"

PinestampAllotments_EventScript_Lessons_Text_8:
# 171 "data/maps/PinestampAllotments/scripts.pory"
	.string "Teach Cut to one of your Pokémon, then\n"
	.string "walk down the road to where the brush\l"
	.string "starts.\p"
	.string "There's a lot more farm under there. If\n"
	.string "you clear it, it's yours.$"

PinestampAllotments_EventScript_Lessons_Text_9:
# 178 "data/maps/PinestampAllotments/scripts.pory"
	.string "Out of seeds? It happens to all of us.\p"
	.string "Here, have some of my pak choi. I always\n"
	.string "save too many.$"

PinestampAllotments_EventScript_Lessons_Text_10:
# 181 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} received some pak choi\n"
	.string "seeds!$"

PinestampAllotments_EventScript_Lessons_Text_11:
# 194 "data/maps/PinestampAllotments/scripts.pory"
	.string "Have you seen your beds? There's\n"
	.string "something ready to pick!$"

PinestampAllotments_EventScript_Lessons_Text_12:
# 196 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your crops could do with a drink, I'd\n"
	.string "say.$"

PinestampAllotments_EventScript_Lessons_Text_13:
# 198 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nothing in the ground and a pocket full\n"
	.string "of seeds! What are you waiting for?$"

PinestampAllotments_EventScript_Lessons_Text_14:
# 200 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's all coming along nicely. Now we wait.\p"
	.string "That's the hard part.$"

PinestampAllotments_EventScript_LessonHint_Text_0:
# 221 "data/maps/PinestampAllotments/scripts.pory"
	.string "First things first. Walk up to your bed,\n"
	.string "face a bare patch and sow something.$"

PinestampAllotments_EventScript_LessonHint_Text_1:
# 223 "data/maps/PinestampAllotments/scripts.pory"
	.string "Next, give something a drink. Face a\n"
	.string "plant and use your Wailmer Pail.$"

PinestampAllotments_EventScript_LessonHint_Text_2:
# 225 "data/maps/PinestampAllotments/scripts.pory"
	.string "Now be patient. When something's ripe,\n"
	.string "go and pick it.\p"
	.string "Pak choi's the quickest. A night in the\n"
	.string "cottage helps, too.$"

PinestampAllotments_EventScript_LessonHint_Text_3:
# 227 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's a work table in the cottage. Try\n"
	.string "making something to sell.\p"
	.string "Two carrots and a cabbage make a jar of\n"
	.string "pickles. And there's wheat seed at the\l"
	.string "gate, if you'd like straw for a basket.$"

PinestampAllotments_EventScript_LessonHint_Text_4:
# 229 "data/maps/PinestampAllotments/scripts.pory"
	.string "The market's in town on Wednesdays and\n"
	.string "Saturdays. Take something along and\l"
	.string "sell it!\p"
	.string "The notice board says when the next\n"
	.string "one is.$"

PinestampAllotments_EventScript_MetalCoat_Text_0:
# 235 "data/maps/PinestampAllotments/scripts.pory"
	.string "I had a look in the old tool shed, now\n"
	.string "that we can get to it.\p"
	.string "Mostly spiders. But this was in a drawer.$"

PinestampAllotments_EventScript_MetalCoat_Text_1:
# 238 "data/maps/PinestampAllotments/scripts.pory"
	.string "No room in your Bag? I'll hang on to it.$"

PinestampAllotments_EventScript_MetalCoat_Text_2:
# 242 "data/maps/PinestampAllotments/scripts.pory"
	.string "Try it on that Scyther of yours. I hear\n"
	.string "they take to it.$"

PinestampAllotments_EventScript_AnotherMetalCoat_Text_0:
# 249 "data/maps/PinestampAllotments/scripts.pory"
	.string "If you've used that Metal Coat up, I\n"
	.string "could send off for another. They want\l"
	.string "¥3,000 for it. Shall I?$"

PinestampAllotments_EventScript_AnotherMetalCoat_Text_1:
# 257 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah, you're a bit short. Ask me again\n"
	.string "after the market.$"

PinestampAllotments_EventScript_AnotherMetalCoat_Text_2:
# 263 "data/maps/PinestampAllotments/scripts.pory"
	.string "Best make some room in your Bag first.$"

PinestampAllotments_EventScript_AnotherMetalCoat_Text_3:
# 269 "data/maps/PinestampAllotments/scripts.pory"
	.string "As luck would have it, the post's just\n"
	.string "been.$"

PinestampAllotments_EventScript_Improve_Text_0:
# 281 "data/maps/PinestampAllotments/scripts.pory"
	.string "I know people who'd build you all sorts.\n"
	.string "But where would we put it?\p"
	.string "Clear some more land first.$"

PinestampAllotments_EventScript_Improve_Text_1:
# 284 "data/maps/PinestampAllotments/scripts.pory"
	.string "Improve it? Look at it! I can't think of\n"
	.string "a single thing it needs.$"

PinestampAllotments_EventScript_Improve_Text_2:
# 288 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like? I know people.\n"
	.string "They'll have it up in no time.$"

PinestampAllotments_EventScript_Improve_Text_3:
# 298 "data/maps/PinestampAllotments/scripts.pory"
	.string "Wild Pokémon pinch a bite now and then.\n"
	.string "A scarecrow would put a stop to that.\l"
	.string "Shall I?$"

PinestampAllotments_EventScript_Improve_Text_4:
# 300 "data/maps/PinestampAllotments/scripts.pory"
	.string "If we fix up the old tool shed, there's a\n"
	.string "hose in there that'll water a whole row\l"
	.string "at once. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_5:
# 302 "data/maps/PinestampAllotments/scripts.pory"
	.string "A compost bay. Put in what you can't\n"
	.string "sell, and dig it in when you sow. Things\l"
	.string "grow a quarter faster! Shall I?$"

PinestampAllotments_EventScript_Improve_Text_6:
# 304 "data/maps/PinestampAllotments/scripts.pory"
	.string "A proper barn! You could keep 99 of\n"
	.string "everything, instead of 30. And there's a\l"
	.string "hand mill for your wheat. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_7:
# 306 "data/maps/PinestampAllotments/scripts.pory"
	.string "A pump, and sprinklers on every bed.\n"
	.string "You'd never carry a pail again. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_8:
# 308 "data/maps/PinestampAllotments/scripts.pory"
	.string "With a greenhouse, whatever you sow is\n"
	.string "a young plant already. Saves you half\l"
	.string "the wait. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_9:
# 310 "data/maps/PinestampAllotments/scripts.pory"
	.string "A kitchen for the cottage! A sink, a\n"
	.string "hob, and the old stove lit at last. You\l"
	.string "could cook anything you know, right at\l"
	.string "home. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_10:
# 312 "data/maps/PinestampAllotments/scripts.pory"
	.string "We'd open up the old wing. You'd have\n"
	.string "twice the room!\p"
	.string "They'll pack your furniture away first.\n"
	.string "Don't worry, it'll all be in the\l"
	.string "catalogue. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_11:
# 314 "data/maps/PinestampAllotments/scripts.pory"
	.string "A tractor! You could sow or harvest a\n"
	.string "whole bed in one go. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_12:
# 318 "data/maps/PinestampAllotments/scripts.pory"
	.string "No hurry. It's not going anywhere, and\n"
	.string "neither am I.$"

PinestampAllotments_EventScript_Improve_Text_13:
# 324 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah, you're a bit short. A good market or\n"
	.string "two should do it.$"

PinestampAllotments_EventScript_Improve_Text_14:
# 329 "data/maps/PinestampAllotments/scripts.pory"
	.string "Leave it to me!$"

PinestampAllotments_EventScript_Improve_Text_15:
# 345 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! It's by the second bed. I gave it\n"
	.string "one of my old hats.$"

PinestampAllotments_EventScript_Improve_Text_16:
# 347 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! The shed's all yours, and the\n"
	.string "hose reaches every row.$"

PinestampAllotments_EventScript_Improve_Text_17:
# 349 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! It's next to the tool shed. You'll\n"
	.string "soon stop noticing the smell.$"

PinestampAllotments_EventScript_Improve_Text_18:
# 351 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! You can see it from the road.\n"
	.string "Everything in the store's been moved\l"
	.string "across, and the hand mill's by the door.$"

PinestampAllotments_EventScript_Improve_Text_19:
# 353 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! The pump's by the barn, and the\n"
	.string "beds will water themselves.$"

PinestampAllotments_EventScript_Improve_Text_20:
# 355 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! It's down by the fourth bed. Mind\n"
	.string "the glass.$"

PinestampAllotments_EventScript_Improve_Text_21:
# 357 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! The stove's lit, and there's a\n"
	.string "kettle on it. I expect to be asked\l"
	.string "round.$"

PinestampAllotments_EventScript_Improve_Text_22:
# 359 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! Go and see. Your furniture's all\n"
	.string "packed away, so you can lay it out\l"
	.string "however you like.$"

PinestampAllotments_EventScript_Improve_Text_23:
# 361 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! It's parked in the yard. Don't\n"
	.string "ask me how it starts.$"

PinestampAllotments_EventScript_LandHint_Text_0:
# 370 "data/maps/PinestampAllotments/scripts.pory"
	.string "The brush at the end of the road isn't\n"
	.string "too bad. A Pokémon that knows Cut would\l"
	.string "go right through it.\p"
	.string "I'm fairly sure there's another bed\n"
	.string "under there.$"

PinestampAllotments_EventScript_LandHint_Text_1:
# 372 "data/maps/PinestampAllotments/scripts.pory"
	.string "Up past the hedge there's a yard, with a\n"
	.string "tool shed. But Cut won't get through\l"
	.string "that. It's taller than I am!\p"
	.string "A Scyther, now. That'd do it.$"

PinestampAllotments_EventScript_LandHint_Text_2:
# 374 "data/maps/PinestampAllotments/scripts.pory"
	.string "West of the road it's brambles on top of\n"
	.string "rocks. You'd want something with\l"
	.string "pincers.\p"
	.string "A Scizor! Scyther turn into them, you\n"
	.string "know, if they're given a Metal Coat.$"

PinestampAllotments_EventScript_LandHint_Text_3:
# 380 "data/maps/PinestampAllotments/scripts.pory"
	.string "The old trees at the bottom are the\n"
	.string "last of it. They've been there longer\l"
	.string "than me.\p"
	.string "It'd take a strong Scizor. Level 50, I'd\n"
	.string "say.$"

PinestampAllotments_EventScript_LandHint_Text_4:
# 384 "data/maps/PinestampAllotments/scripts.pory"
	.string "Just the rocks on the north path now,\n"
	.string "and the whole town wants to help!\p"
	.string "Leave it with me. I'll get everybody\n"
	.string "together.$"

PinestampAllotments_EventScript_LandHint_Text_5:
# 386 "data/maps/PinestampAllotments/scripts.pory"
	.string "Just the rocks on the north path now.\n"
	.string "That's a job for the whole town.\p"
	.string "Eight of us, if everybody came. The\n"
	.string "number who'd do it for you so far:\l"
	.string "{STR_VAR_1}$"

PinestampAllotments_EventScript_LandHint_Text_6:
# 387 "data/maps/PinestampAllotments/scripts.pory"
	.string "Four hearts each, that's what it'd take.\n"
	.string "The notice board has the list.$"

PinestampAllotments_EventScript_Neighbour_Text_0:
# 411 "data/maps/PinestampAllotments/scripts.pory"
	.string "Was there anything else?$"

PinestampAllotments_EventScript_Gift_Text_0:
# 426 "data/maps/PinestampAllotments/scripts.pory"
	.string "Give away one of what?$"

PinestampAllotments_EventScript_Gift_Text_1:
# 442 "data/maps/PinestampAllotments/scripts.pory"
	.string "A pumpkin, for me? Now that takes me\n"
	.string "back. There's nothing I like better!$"

PinestampAllotments_EventScript_Gift_Text_2:
# 444 "data/maps/PinestampAllotments/scripts.pory"
	.string "Strawberries! They're my favourite\n"
	.string "thing that isn't a stamp!$"

PinestampAllotments_EventScript_Gift_Text_3:
# 446 "data/maps/PinestampAllotments/scripts.pory"
	.string "A whole veg box! There's a lot of us to\n"
	.string "feed, you know. This is just what we\l"
	.string "needed.$"

PinestampAllotments_EventScript_Gift_Text_4:
# 448 "data/maps/PinestampAllotments/scripts.pory"
	.string "Sweetcorn! I'd eat it every day if I\n"
	.string "could. How did you know?$"

PinestampAllotments_EventScript_Gift_Text_5:
# 450 "data/maps/PinestampAllotments/scripts.pory"
	.string "A basket! I never have enough for the\n"
	.string "bread. It's perfect!$"

PinestampAllotments_EventScript_Gift_Text_6:
# 452 "data/maps/PinestampAllotments/scripts.pory"
	.string "Pickles! Oh, you dear thing. These won't\n"
	.string "last the evening.$"

PinestampAllotments_EventScript_Gift_Text_7:
# 454 "data/maps/PinestampAllotments/scripts.pory"
	.string "An aubergine! Flour, a hot pan and one\n"
	.string "of these. That's my idea of dinner.$"

PinestampAllotments_EventScript_Gift_Text_8:
# 456 "data/maps/PinestampAllotments/scripts.pory"
	.string "Tomatoes! I sell the seeds all day long\n"
	.string "and never get to eat one. Thank you!$"

PinestampAllotments_EventScript_Gift_Text_9:
# 459 "data/maps/PinestampAllotments/scripts.pory"
	.string "Did you make the {STR_VAR_2}\n"
	.string "yourself? That's so kind of you!$"

PinestampAllotments_EventScript_Gift_Text_10:
# 461 "data/maps/PinestampAllotments/scripts.pory"
	.string "Some of your own {STR_VAR_2}? Thank\n"
	.string "you! How lovely.$"

PinestampAllotments_EventScript_Order_Text_0:
# 469 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'm after {STR_VAR_1} by\n"
	.string "{STR_VAR_2}.\p"
	.string "You've got this many so far:\n"
	.string "{STR_VAR_3}$"

PinestampAllotments_EventScript_Order_Text_1:
# 472 "data/maps/PinestampAllotments/scripts.pory"
	.string "Is that my {STR_VAR_1}? Shall I take\n"
	.string "them off your hands?$"

PinestampAllotments_EventScript_Order_Text_2:
# 474 "data/maps/PinestampAllotments/scripts.pory"
	.string "Bring them by {STR_VAR_2}, then, if\n"
	.string "you can.$"

PinestampAllotments_EventScript_Order_Text_3:
# 481 "data/maps/PinestampAllotments/scripts.pory"
	.string "Just what I asked for! Here's\n"
	.string "¥{STR_VAR_1}.$"

PinestampAllotments_EventScript_Order_Text_4:
# 483 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} put a stamp in the stamp\n"
	.string "book.$"

PinestampAllotments_EventScript_Order_Text_5:
# 485 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} put two stamps in the stamp\n"
	.string "book.$"

PinestampAllotments_EventScript_Order_Text_6:
# 489 "data/maps/PinestampAllotments/scripts.pory"
	.string "And this is for you. It's only gathering\n"
	.string "dust here. It'd look better on your wall.$"

PinestampAllotments_EventScript_GotFurniture_Text_0:
# 498 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} received a\n"
	.string "{STR_VAR_1}!$"

PinestampAllotments_EventScript_GotFurniture_Text_1:
# 501 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's in the furniture catalogue at the\n"
	.string "cottage.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_0:
# 513 "data/maps/PinestampAllotments/scripts.pory"
	.string "My granddaughter's too old for this\n"
	.string "now, she says. Nobody's too old for it!\l"
	.string "You have it.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_1:
# 515 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've got two of these! So you can have\n"
	.string "one. The other one's mine, though.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_2:
# 517 "data/maps/PinestampAllotments/scripts.pory"
	.string "We bought a new television, and this old\n"
	.string "one still works. It's yours, if you've\l"
	.string "got the space.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_3:
# 519 "data/maps/PinestampAllotments/scripts.pory"
	.string "I had a go at something softer than\n"
	.string "pine. It was very strange. No splinters\l"
	.string "at all! Here.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_4:
# 521 "data/maps/PinestampAllotments/scripts.pory"
	.string "It looks like a bun before it goes in the\n"
	.string "oven, doesn't it? I saw it and thought\l"
	.string "of your cottage.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_5:
# 523 "data/maps/PinestampAllotments/scripts.pory"
	.string "I made this for you over the winter,\n"
	.string "dear. Combee kept sitting on it, so it's\l"
	.string "nicely worn in.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_6:
# 525 "data/maps/PinestampAllotments/scripts.pory"
	.string "This sat in the mill window for years.\n"
	.string "The flour never did it any harm. I'd like\l"
	.string "you to have it.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_7:
# 527 "data/maps/PinestampAllotments/scripts.pory"
	.string "I won this at a fair, and it's taken up\n"
	.string "half the cart ever since. Please, take\l"
	.string "it. It's a gift!$"

PinestampAllotments_EventScript_PerkNews_Text_0:
# 540 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're one of us now, you know. You\n"
	.string "ought to have my number.\p"
	.string "My granddaughter bought me a phone.\n"
	.string "I'll look in on your beds, and you can\l"
	.string "call me from anywhere to hear how\l"
	.string "they're doing.$"

PinestampAllotments_EventScript_PerkNews_Text_1:
# 543 "data/maps/PinestampAllotments/scripts.pory"
	.string "Uncle Seng was added to the Rotom\n"
	.string "Phone's contacts!$"

PinestampAllotments_EventScript_PerkNews_Text_2:
# 547 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're nice. You can fill my second\n"
	.string "stamp book, if you want!\p"
	.string "Whenever you bring somebody an order,\n"
	.string "they'll put a stamp in it. Show me when\l"
	.string "you've got five!$"

PinestampAllotments_EventScript_PerkNews_Text_3:
# 549 "data/maps/PinestampAllotments/scripts.pory"
	.string "I told everyone to give you two stamps\n"
	.string "an order from now on. I'm in charge of\l"
	.string "stamps, so they have to.$"

PinestampAllotments_EventScript_PerkNews_Text_4:
# 551 "data/maps/PinestampAllotments/scripts.pory"
	.string "My grandmother's grandmother saved\n"
	.string "these seeds. Pak choi, carrots and\l"
	.string "cabbages. I'd like you to have some.\p"
	.string "You'll pick one more from every patch,\n"
	.string "just as we always have.$"

PinestampAllotments_EventScript_PerkNews_Text_5:
# 553 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've taken such good care of them.\n"
	.string "Here, have the rest. There's some of\l"
	.string "every crop.\p"
	.string "Five generations of seeds! You'll pick\n"
	.string "one more from every patch, whatever\l"
	.string "you grow.$"

PinestampAllotments_EventScript_PerkNews_Text_6:
# 555 "data/maps/PinestampAllotments/scripts.pory"
	.string "I went by your cottage. That work table\n"
	.string "of yours wobbles! So I made you a new\l"
	.string "one.\p"
	.string "Solid pine. You'll get everything done in\n"
	.string "half the time.$"

PinestampAllotments_EventScript_PerkNews_Text_7:
# 557 "data/maps/PinestampAllotments/scripts.pory"
	.string "You can't farm on an empty stomach.\n"
	.string "Come and see me any day, and there'll be\l"
	.string "some toast for you.$"

PinestampAllotments_EventScript_PerkNews_Text_8:
# 559 "data/maps/PinestampAllotments/scripts.pory"
	.string "One of my Combee has taken a liking to\n"
	.string "your berry patch, dear. I think it's\l"
	.string "moving in!\p"
	.string "Look in on it every day. It'll have some\n"
	.string "Honey for you.$"

PinestampAllotments_EventScript_PerkNews_Text_9:
# 561 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've been good to me. From now on,\n"
	.string "when we swap, I'll put in half as much\l"
	.string "again.$"

PinestampAllotments_EventScript_PerkNews_Text_10:
# 563 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've been thinking. A third's a lot to\n"
	.string "keep from a friend. From now on, I'll only\l"
	.string "take a sixth of your flour.$"

PinestampAllotments_EventScript_PerkNews_Text_11:
# 565 "data/maps/PinestampAllotments/scripts.pory"
	.string "I don't show these to just anyone.\n"
	.string "Cabbages, strawberries and tomatoes!\l"
	.string "You can buy them from me any day now.$"

PinestampAllotments_EventScript_PerkNews_Text_12:
# 567 "data/maps/PinestampAllotments/scripts.pory"
	.string "All right, here's the good stuff.\n"
	.string "Pumpkins, sweetcorn and aubergines!\l"
	.string "That's every seed I have.\p"
	.string "And when we swap, I'll put in half as\n"
	.string "many again.$"

PinestampAllotments_EventScript_PerkNews_Text_13:
# 569 "data/maps/PinestampAllotments/scripts.pory"
	.string "Friends don't pay full price.\n"
	.string "Everything's a fifth off for you from\l"
	.string "now on.$"

PinestampAllotments_EventScript_Swap_Text_0:
# 587 "data/maps/PinestampAllotments/scripts.pory"
	.string "My swaps. What you give comes first,\n"
	.string "then what you get.$"

PinestampAllotments_EventScript_Swap_Text_1:
# 596 "data/maps/PinestampAllotments/scripts.pory"
	.string "Any kind will do, as long as it's five of\n"
	.string "the same. Which can you spare?$"

PinestampAllotments_EventScript_Swap_Text_2:
# 602 "data/maps/PinestampAllotments/scripts.pory"
	.string "Changed your mind? Something else,\n"
	.string "then?$"

PinestampAllotments_EventScript_Swap_Text_3:
# 608 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's a deal! Anything else?$"

PinestampAllotments_EventScript_Swap_Text_4:
# 610 "data/maps/PinestampAllotments/scripts.pory"
	.string "You haven't got enough of those.\n"
	.string "Something else?$"

PinestampAllotments_EventScript_Swap_Text_5:
# 612 "data/maps/PinestampAllotments/scripts.pory"
	.string "You haven't got room for any more of\n"
	.string "mine! Something else?$"

PinestampAllotments_EventScript_MakeThings_Text_0:
# 631 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} ×{STR_VAR_2}:\n"
	.string "finished!\p"
	.string "It all went into the Bag.$"

PinestampAllotments_EventScript_MakeThings_Text_1:
# 633 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} ×{STR_VAR_2}:\n"
	.string "finished!\p"
	.string "It all went into the farm store.$"

PinestampAllotments_EventScript_MakeThings_Text_2:
# 639 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}: all done, but there's\n"
	.string "no room for any more in the Bag.$"

PinestampAllotments_EventScript_MakeThings_Text_3:
# 641 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}: all done, but there's\n"
	.string "no room for any more in the farm store.$"

PinestampAllotments_EventScript_MakeThings_Text_4:
# 644 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like to make?\n"
	.string "There's enough for this many of each.$"

PinestampAllotments_EventScript_MakeThings_Text_5:
# 652 "data/maps/PinestampAllotments/scripts.pory"
	.string "Still being made:$"

PinestampAllotments_EventScript_MakeOne_Text_0:
# 673 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. For each one, you need:\n"
	.string "{STR_VAR_2}.\p"
	.string "There aren't enough in the Bag.$"

PinestampAllotments_EventScript_MakeOne_Text_1:
# 675 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. For each one, you need:\n"
	.string "{STR_VAR_2}.\p"
	.string "There isn't enough in the farm store.$"

PinestampAllotments_EventScript_MakeOne_Text_2:
# 679 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've got four things on the go\n"
	.string "already. Something else has to finish\l"
	.string "first.$"

PinestampAllotments_EventScript_MakeOne_Text_3:
# 684 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. Each one needs:\n"
	.string "{STR_VAR_2}.\p"
	.string "Which Berries will you use?$"

PinestampAllotments_EventScript_MakeOne_Text_4:
# 693 "data/maps/PinestampAllotments/scripts.pory"
	.string "There aren't enough of those. It takes\n"
	.string "five of one kind.$"

PinestampAllotments_EventScript_MakeOne_Text_5:
# 696 "data/maps/PinestampAllotments/scripts.pory"
	.string "How many?$"

PinestampAllotments_EventScript_MakeOne_Text_6:
# 698 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. Each one needs:\n"
	.string "{STR_VAR_2}.\p"
	.string "How many?$"

PinestampAllotments_EventScript_MakeOne_Text_7:
# 708 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} got started. It'll be ready\n"
	.string "in {STR_VAR_3}.$"

PinestampAllotments_EventScript_Mix_Text_0:
# 716 "data/maps/PinestampAllotments/scripts.pory"
	.string "It takes at least two things from the\n"
	.string "farm store to try anything.$"

PinestampAllotments_EventScript_Mix_Text_1:
# 719 "data/maps/PinestampAllotments/scripts.pory"
	.string "Put two or three things together, and\n"
	.string "see what they might make.\p"
	.string "What's first?$"

PinestampAllotments_EventScript_Mix_Text_2:
# 728 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}.\n"
	.string "What else?$"

PinestampAllotments_EventScript_Mix_Text_3:
# 737 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}…$"

PinestampAllotments_EventScript_Mix_Text_4:
# 743 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} came up with a recipe!\n"
	.string "{STR_VAR_1}$"

PinestampAllotments_EventScript_Mix_Text_5:
# 747 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'll need an oven or a stove. The\n"
	.string "cottage has both!\p"
	.string "Everything went back in the store.$"

PinestampAllotments_EventScript_Mix_Text_6:
# 749 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'll need an oven or a stove. Any of the\n"
	.string "stalls' kitchens would do.\p"
	.string "Everything went back in the store.$"

PinestampAllotments_EventScript_Mix_Text_7:
# 751 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'll need a kitchen, though. Uncle Seng\n"
	.string "could have one put in, or somebody at\l"
	.string "the market might share theirs with a\l"
	.string "partner.\p"
	.string "Everything went back in the store.$"

PinestampAllotments_EventScript_Mix_Text_8:
# 754 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}! But {PLAYER} knows\n"
	.string "that one already.\p"
	.string "Everything went back in the store.$"

PinestampAllotments_EventScript_Mix_Text_9:
# 756 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's nearly something. They go\n"
	.string "together, but the amounts aren't right.\p"
	.string "Everything went back in the store.$"

PinestampAllotments_EventScript_Mix_Text_10:
# 758 "data/maps/PinestampAllotments/scripts.pory"
	.string "No. Those don't go together at all.\p"
	.string "Everything went back in the store.$"

PinestampAllotments_EventScript_StallNews_Text_0:
# 770 "data/maps/PinestampAllotments/scripts.pory"
	.string "Here's your share of the takings:\n"
	.string "¥{STR_VAR_1}.\p"
	.string "Don't spend it all on seeds!$"

PinestampAllotments_EventScript_StallNews_Text_1:
# 776 "data/maps/PinestampAllotments/scripts.pory"
	.string "Right, sleeves up! Watch closely, I'll\n"
	.string "only drop it once.$"

PinestampAllotments_EventScript_StallNews_Text_2:
# 778 "data/maps/PinestampAllotments/scripts.pory"
	.string "Come round here, dear, and I'll show you\n"
	.string "how it's done. Mind, it's hot.$"

PinestampAllotments_EventScript_StallNews_Text_3:
# 780 "data/maps/PinestampAllotments/scripts.pory"
	.string "Grandmother said never to tell anybody.\n"
	.string "But a partner isn't anybody!$"

PinestampAllotments_EventScript_StallNews_Text_4:
# 782 "data/maps/PinestampAllotments/scripts.pory"
	.string "People think I only sell vegetables. Let\n"
	.string "me show you what to do with them.$"

PinestampAllotments_EventScript_StallNews_Text_5:
# 788 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} learnt a recipe!\n"
	.string "{STR_VAR_1}$"

PinestampAllotments_EventScript_Stake_Text_0:
# 805 "data/maps/PinestampAllotments/scripts.pory"
	.string "A partner? You know, I could use one.\n"
	.string "These ovens cost more than my house!$"

PinestampAllotments_EventScript_Stake_Text_1:
# 807 "data/maps/PinestampAllotments/scripts.pory"
	.string "A partner, dear? What a lovely idea. I've\n"
	.string "only got the one pair of hands.$"

PinestampAllotments_EventScript_Stake_Text_2:
# 809 "data/maps/PinestampAllotments/scripts.pory"
	.string "A partner? Grandmother always said to\n"
	.string "find one who grows things.$"

PinestampAllotments_EventScript_Stake_Text_3:
# 811 "data/maps/PinestampAllotments/scripts.pory"
	.string "A partner? You do grow half of what's on\n"
	.string "here already.$"

PinestampAllotments_EventScript_Stake_Text_4:
# 813 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'd be ¥{STR_VAR_1}. You could use\n"
	.string "my kitchen, and I'd teach you a recipe.\p"
	.string "And I'd pay you a tenth more for\n"
	.string "whatever you bring me.$"

PinestampAllotments_EventScript_Stake_Text_5:
# 815 "data/maps/PinestampAllotments/scripts.pory"
	.string "You'd get a tenth off your seeds, too.$"

PinestampAllotments_EventScript_Stake_Text_6:
# 817 "data/maps/PinestampAllotments/scripts.pory"
	.string "Shall we shake on it?$"

PinestampAllotments_EventScript_Stake_Text_7:
# 821 "data/maps/PinestampAllotments/scripts.pory"
	.string "Go halves on the whole bakery? It'd be\n"
	.string "¥{STR_VAR_1}.\p"
	.string "You'd get a share of the takings from\n"
	.string "every market, and my pumpkin tart\l"
	.string "recipe. Nobody's ever had that one!$"

PinestampAllotments_EventScript_Stake_Text_8:
# 823 "data/maps/PinestampAllotments/scripts.pory"
	.string "Half the stall, dear? It'd be\n"
	.string "¥{STR_VAR_1}.\p"
	.string "There'd be a share of the takings from\n"
	.string "every market. And I'd show you my\l"
	.string "strawberry jam. The real one.$"

PinestampAllotments_EventScript_Stake_Text_9:
# 825 "data/maps/PinestampAllotments/scripts.pory"
	.string "Half the cart? It'd be ¥{STR_VAR_1}.\p"
	.string "You'd get a share of the takings from\n"
	.string "every market. You can have the left\l"
	.string "wheel, too.$"

PinestampAllotments_EventScript_Stake_Text_10:
# 827 "data/maps/PinestampAllotments/scripts.pory"
	.string "Go halves on the stall? It'd be\n"
	.string "¥{STR_VAR_1}.\p"
	.string "You'd get a share of the takings from\n"
	.string "every market, rain or shine.$"

PinestampAllotments_EventScript_Stake_Text_11:
# 829 "data/maps/PinestampAllotments/scripts.pory"
	.string "What do you say?$"

PinestampAllotments_EventScript_Stake_Text_12:
# 833 "data/maps/PinestampAllotments/scripts.pory"
	.string "Well, think it over. I'm not going\n"
	.string "anywhere.$"

PinestampAllotments_EventScript_Stake_Text_13:
# 839 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah. That's a bit more than you've got on\n"
	.string "you. Another time!$"

PinestampAllotments_EventScript_Stake_Text_14:
# 847 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} is a partner now!$"

PinestampAllotments_EventScript_Stake_Text_15:
# 849 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} is a co-owner now!$"

PinestampAllotments_EventScript_Grind_Text_0:
# 888 "data/maps/PinestampAllotments/scripts.pory"
	.string "Bring me some wheat and I'll grind it\n"
	.string "while you wait. It isn't worth starting\l"
	.string "the stones for less than three.$"

PinestampAllotments_EventScript_Grind_Text_1:
# 891 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'll grind it while you wait, and keep a\n"
	.string "little for my trouble. How much?$"

PinestampAllotments_EventScript_Grind_Text_2:
# 899 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've got nowhere to put that much\n"
	.string "flour! Use some up first.$"

PinestampAllotments_EventScript_Grind_Text_3:
# 903 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! Fresh from the stones.\n"
	.string "Flour: {STR_VAR_1}\p"
	.string "The baker will want that, if you don't.$"

PinestampAllotments_EventScript_Miller_Text_0:
# 912 "data/maps/PinestampAllotments/scripts.pory"
	.string "I run the mill, down the valley. I come up\n"
	.string "for the wheat, when there is any.$"

PinestampAllotments_EventScript_Miller_Text_1:
# 921 "data/maps/PinestampAllotments/scripts.pory"
	.string "Don't mind the flour. It gets\n"
	.string "everywhere. I've found it in my shoes.$"

PinestampAllotments_EventScript_Miller_Text_2:
# 922 "data/maps/PinestampAllotments/scripts.pory"
	.string "Straw, old Berries, all sorts. It goes on\n"
	.string "my heap and comes out as compost. Care\l"
	.string "to swap?$"

PinestampAllotments_EventScript_Miller_Text_3:
# 923 "data/maps/PinestampAllotments/scripts.pory"
	.string "Fresh bread's all very well. But fried\n"
	.string "aubergine, now that's a meal.$"

PinestampAllotments_EventScript_Miller_Text_4:
# 932 "data/maps/PinestampAllotments/scripts.pory"
	.string "Mind how you go.$"

PinestampAllotments_EventScript_SeedMerchant_Text_0:
# 942 "data/maps/PinestampAllotments/scripts.pory"
	.string "Seeds, seeds, seeds! You look like\n"
	.string "somebody who needs a garden. Have a\l"
	.string "word with Uncle Seng.$"

PinestampAllotments_EventScript_SeedMerchant_Text_1:
# 951 "data/maps/PinestampAllotments/scripts.pory"
	.string "Every one of these is a whole plant,\n"
	.string "folded up very small. Isn't that\l"
	.string "something?$"

PinestampAllotments_EventScript_SeedMerchant_Text_2:
# 952 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've carried tomato seeds over three\n"
	.string "mountains. I've hardly ever tasted a\l"
	.string "tomato.$"

PinestampAllotments_EventScript_SeedMerchant_Text_3:
# 953 "data/maps/PinestampAllotments/scripts.pory"
	.string "I buy as well as sell. It's only half what\n"
	.string "the market pays, but I'm here every day.$"

PinestampAllotments_EventScript_SeedMerchant_Text_4:
# 960 "data/maps/PinestampAllotments/scripts.pory"
	.string "They come in packets of six. Which would\n"
	.string "you like?$"

PinestampAllotments_EventScript_SeedMerchant_Text_5:
# 966 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's nothing in your store to sell!\n"
	.string "I'll take anything, for half what the\l"
	.string "market pays.$"

PinestampAllotments_EventScript_SeedMerchant_Text_6:
# 968 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'll take anything off your hands, but I\n"
	.string "only pay half what the market does.$"

PinestampAllotments_EventScript_SeedMerchant_Text_7:
# 974 "data/maps/PinestampAllotments/scripts.pory"
	.string "Happy planting!$"

PinestampAllotments_EventScript_Combee_Text_0:
# 985 "data/maps/PinestampAllotments/scripts.pory"
	.string "Combee: Bzzz! Bzz!$"

PinestampAllotments_EventScript_Combee_Text_1:
# 992 "data/maps/PinestampAllotments/scripts.pory"
	.string "Combee has brought some Honey!$"

PinestampAllotments_EventScript_Combee_Text_2:
# 996 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's busy with the berry trees. There'll\n"
	.string "be more Honey tomorrow.$"

PinestampAllotments_EventScript_SeedShop_Text_0:
# 1016 "data/maps/PinestampAllotments/scripts.pory"
	.string "Thank you! Anything else?$"

PinestampAllotments_EventScript_SeedShop_Text_1:
# 1018 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're a bit short for those. Something\n"
	.string "else?$"

PinestampAllotments_EventScript_SeedShop_Text_2:
# 1020 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've got plenty of those already!\n"
	.string "Something else?$"

PinestampAllotments_EventScript_FurnitureShop_Text_0:
# 1041 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'll be in your catalogue at the\n"
	.string "cottage. Anything else?$"

PinestampAllotments_EventScript_FurnitureShop_Text_1:
# 1043 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're a bit short for that one.\n"
	.string "Something else?$"

PinestampAllotments_EventScript_FurnitureShop_Text_2:
# 1045 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your catalogue hasn't got a page left\n"
	.string "for one of those! Something else?$"

PinestampAllotments_EventScript_SellGoods_Text_0:
# 1060 "data/maps/PinestampAllotments/scripts.pory"
	.string "What are you selling?$"

PinestampAllotments_EventScript_SellGoods_Text_1:
# 1069 "data/maps/PinestampAllotments/scripts.pory"
	.string "The whole lot? Are you sure?$"

PinestampAllotments_EventScript_SellGoods_Text_2:
# 1077 "data/maps/PinestampAllotments/scripts.pory"
	.string "That's ¥{STR_VAR_2}. Thank you!$"

PinestampAllotments_EventScript_HowMany_Text_0:
# 1089 "data/maps/PinestampAllotments/scripts.pory"
	.string "Everybody's asking for {STR_VAR_2}\n"
	.string "today! I'll pay extra. How many?$"

PinestampAllotments_EventScript_HowMany_Text_1:
# 1091 "data/maps/PinestampAllotments/scripts.pory"
	.string "Every stall's full of {STR_VAR_2}\n"
	.string "today, so I can't pay much. How many?$"

PinestampAllotments_EventScript_HowMany_Text_2:
# 1093 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've had a lot of {STR_VAR_2} today,\n"
	.string "so I can't pay as much now. How many?$"

PinestampAllotments_EventScript_HowMany_Text_3:
# 1095 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah, {STR_VAR_2}! How many?$"

PinestampAllotments_EventScript_Plot_Text_0:
# 1110 "data/maps/PinestampAllotments/scripts.pory"
	.string "Dark, crumbly soil, raked ready for\n"
	.string "somebody.$"

PinestampAllotments_EventScript_Plot_Text_1:
# 1112 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's ready, but you don't have any\n"
	.string "seeds.$"

PinestampAllotments_EventScript_Plot_Text_2:
# 1120 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's nice and damp.$"

PinestampAllotments_EventScript_Plot_Text_3:
# 1126 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's more ready to pick. Harvest the\n"
	.string "whole bed with the tractor?$"

PinestampAllotments_EventScript_Plot_Text_4:
# 1133 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} harvested the whole bed,\n"
	.string "{STR_VAR_1} things in all!\p"
	.string "They all went into the farm store.$"

PinestampAllotments_EventScript_Plot_Text_5:
# 1135 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} harvested {STR_VAR_2}\n"
	.string "×{STR_VAR_1}, and some straw!\p"
	.string "It all went into the farm store.$"

PinestampAllotments_EventScript_Plot_Text_6:
# 1137 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} harvested {STR_VAR_2}\n"
	.string "×{STR_VAR_1}!\p"
	.string "It all went into the farm store.$"

PinestampAllotments_EventScript_Plot_Text_7:
# 1140 "data/maps/PinestampAllotments/scripts.pory"
	.string "Something's been nibbling, though.\n"
	.string "There's a bite missing.$"

PinestampAllotments_EventScript_Plot_Text_8:
# 1144 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}, ready to pick. But\n"
	.string "there's no room for any more in the farm\l"
	.string "store.$"

PinestampAllotments_EventScript_TimeLeft_Text_0:
# 1153 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. Ready to pick within\n"
	.string "the hour.$"

PinestampAllotments_EventScript_TimeLeft_Text_1:
# 1155 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. Ready to pick in about\n"
	.string "{STR_VAR_3} hours.$"

PinestampAllotments_EventScript_TimeLeft_Text_2:
# 1159 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's covered in {STR_VAR_1}.$"

PinestampAllotments_EventScript_OfferMulch_Text_0:
# 1170 "data/maps/PinestampAllotments/scripts.pory"
	.string "Spread some mulch along this row?$"

PinestampAllotments_EventScript_OfferMulch_Text_1:
# 1174 "data/maps/PinestampAllotments/scripts.pory"
	.string "Which would you like to use?$"

PinestampAllotments_EventScript_SpreadMulch_Text_0:
# 1190 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "Spread a bag of {STR_VAR_1} along\n"
	.string "the whole row?$"

PinestampAllotments_EventScript_SpreadMulch_Text_1:
# 1192 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "Patches still to cover: {STR_VAR_3}\n"
	.string "of 6.\p"
	.string "Use a bag of {STR_VAR_1}?$"

PinestampAllotments_EventScript_SpreadMulch_Text_2:
# 1198 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} spread the {STR_VAR_1}.$"

PinestampAllotments_EventScript_Extras_Text_0:
# 1220 "data/maps/PinestampAllotments/scripts.pory"
	.string "There were good seeds to keep, too.\n"
	.string "Seeds saved: {STR_VAR_1}$"

PinestampAllotments_EventScript_Extras_Text_1:
# 1222 "data/maps/PinestampAllotments/scripts.pory"
	.string "And something else had come up!\p"
	.string "It left {STR_VAR_1} {STR_VAR_2}\n"
	.string "seeds.$"

PinestampAllotments_EventScript_Extras_Text_2:
# 1224 "data/maps/PinestampAllotments/scripts.pory"
	.string "And something else had come up in among\n"
	.string "them!\p"
	.string "{PLAYER} found {STR_VAR_2}\n"
	.string "×{STR_VAR_1}!$"

PinestampAllotments_EventScript_Extras_Text_3:
# 1226 "data/maps/PinestampAllotments/scripts.pory"
	.string "The roots are still alive in the Gooey\n"
	.string "Mulch. It's coming up again!$"

PinestampAllotments_EventScript_Sow_Text_0:
# 1234 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like to sow here?$"

PinestampAllotments_EventScript_Sow_Text_1:
# 1245 "data/maps/PinestampAllotments/scripts.pory"
	.string "Sow the whole bed with the tractor?$"

PinestampAllotments_EventScript_Sow_Text_2:
# 1251 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} sowed {STR_VAR_2} in\n"
	.string "{STR_VAR_1} patches.$"

PinestampAllotments_EventScript_Sow_Text_3:
# 1253 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} sowed some {STR_VAR_2}.$"

PinestampAllotments_EventScript_Sow_Text_4:
# 1257 "data/maps/PinestampAllotments/scripts.pory"
	.string "Dig in some compost?\n"
	.string "You have: {STR_VAR_3}$"

PinestampAllotments_EventScript_Sow_Text_5:
# 1261 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} dug in some compost.$"

PinestampAllotments_EventScript_OfferWater_Text_0:
# 1273 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's dry.$"

PinestampAllotments_EventScript_OfferWater_Text_1:
# 1279 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's dry. Water the whole row?$"

PinestampAllotments_EventScript_OfferWater_Text_2:
# 1281 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's dry. Water it with the Wailmer\n"
	.string "Pail?$"

PinestampAllotments_EventScript_Store_Text_0:
# 1311 "data/maps/PinestampAllotments/scripts.pory"
	.string "Sacks of seed, stacked up under a\n"
	.string "sheet.$"

PinestampAllotments_EventScript_Store_Text_1:
# 1317 "data/maps/PinestampAllotments/scripts.pory"
	.string "The farm store. There's nothing in it\n"
	.string "yet.$"

PinestampAllotments_EventScript_Store_Text_2:
# 1319 "data/maps/PinestampAllotments/scripts.pory"
	.string "The farm store.$"

PinestampAllotments_EventScript_Store_Text_3:
# 1329 "data/maps/PinestampAllotments/scripts.pory"
	.string "You don't have any seeds.$"

PinestampAllotments_EventScript_Store_Text_4:
# 1331 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your seeds.$"

PinestampAllotments_EventScript_Pack_Text_0:
# 1346 "data/maps/PinestampAllotments/scripts.pory"
	.string "Put some {STR_VAR_2} in the Bag?\n"
	.string "They'll be for you and your Pokémon, not\l"
	.string "for selling at the market.$"

PinestampAllotments_EventScript_Pack_Text_1:
# 1356 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} put {STR_VAR_1}\n"
	.string "×{STR_VAR_2} in the Bag.$"

PinestampAllotments_EventScript_Pack_Text_2:
# 1358 "data/maps/PinestampAllotments/scripts.pory"
	.string "There isn't enough room in the Bag.$"

PinestampAllotments_EventScript_Barn_Text_0:
# 1364 "data/maps/PinestampAllotments/scripts.pory"
	.string "The barn. It smells of hay and flour.$"

PinestampAllotments_EventScript_Barn_Text_1:
# 1366 "data/maps/PinestampAllotments/scripts.pory"
	.string "Farm store$"

PinestampAllotments_EventScript_Barn_Text_2:
# 1366 "data/maps/PinestampAllotments/scripts.pory"
	.string "Hand mill$"

PinestampAllotments_EventScript_Barn_Text_3:
# 1366 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nothing$"

PinestampAllotments_EventScript_Overgrown_Text_0:
# 1385 "data/maps/PinestampAllotments/scripts.pory"
	.string "Knee-high grass and brambles. There\n"
	.string "might be another bed under there.$"

PinestampAllotments_EventScript_Overgrown_Text_1:
# 1387 "data/maps/PinestampAllotments/scripts.pory"
	.string "The brush is taller than you are. You\n"
	.string "can just see the edge of a roof.$"

PinestampAllotments_EventScript_Overgrown_Text_2:
# 1389 "data/maps/PinestampAllotments/scripts.pory"
	.string "Brambles, and rocks under the brambles.\n"
	.string "It'd take somebody strong to clear\l"
	.string "this.$"

PinestampAllotments_EventScript_Overgrown_Text_3:
# 1391 "data/maps/PinestampAllotments/scripts.pory"
	.string "Old trees, grown right into each other.\n"
	.string "Nobody's been through here in years.$"

PinestampAllotments_EventScript_Overgrown_Text_4:
# 1393 "data/maps/PinestampAllotments/scripts.pory"
	.string "A rockfall. The path north is completely\n"
	.string "blocked.$"

PinestampAllotments_EventScript_Overgrown_Text_5:
# 1405 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} looks ready to help. Ask\n"
	.string "{STR_VAR_1} to clear it?$"

PinestampAllotments_EventScript_Overgrown_Text_6:
# 1410 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} gives the biggest tree\n"
	.string "a shove, but it won't budge.\p"
	.string "It's at level {STR_VAR_2}. It might\n"
	.string "manage at level 50.$"

PinestampAllotments_EventScript_ClearLand_Text_0:
# 1443 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} used Cut!$"

PinestampAllotments_EventScript_ClearLand_Text_1:
# 1444 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} whirled into the brush,\n"
	.string "blades first!$"

PinestampAllotments_EventScript_ClearLand_Text_2:
# 1445 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} crushed the rocks\n"
	.string "between its pincers!$"

PinestampAllotments_EventScript_ClearLand_Text_3:
# 1446 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} took hold of the\n"
	.string "biggest tree and pulled!$"

PinestampAllotments_EventScript_ClearLand_Text_4:
# 1461 "data/maps/PinestampAllotments/scripts.pory"
	.string "There was another bed under there!\p"
	.string "And the road goes on, past the hedge\n"
	.string "and round to the south.$"

PinestampAllotments_EventScript_ClearLand_Text_5:
# 1463 "data/maps/PinestampAllotments/scripts.pory"
	.string "A yard, and a tool shed! There's plenty\n"
	.string "of room to build here.$"

PinestampAllotments_EventScript_ClearLand_Text_6:
# 1465 "data/maps/PinestampAllotments/scripts.pory"
	.string "A third bed! And the road carries on to\n"
	.string "the west.$"

PinestampAllotments_EventScript_ClearLand_Text_7:
# 1467 "data/maps/PinestampAllotments/scripts.pory"
	.string "A fourth bed, and a sunny corner that'd\n"
	.string "suit a greenhouse.$"

PinestampAllotments_EventScript_Place_Text_0:
# 1488 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Plot 2: {PLAYER}”$"

PinestampAllotments_EventScript_Place_Text_1:
# 1490 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Plot 3: {PLAYER}”$"

PinestampAllotments_EventScript_Place_Text_2:
# 1492 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's a lot of flat ground here.\n"
	.string "Enough for a barn.\p"
	.string "Uncle Seng might know somebody who\n"
	.string "could build one.$"

PinestampAllotments_EventScript_Place_Text_3:
# 1494 "data/maps/PinestampAllotments/scripts.pory"
	.string "The sunniest corner of the farm. A\n"
	.string "greenhouse would do well here.$"

PinestampAllotments_EventScript_Place_Text_4:
# 1499 "data/maps/PinestampAllotments/scripts.pory"
	.string "The tool shed. Everything's on its own\n"
	.string "hook, and the hose is coiled up by the\l"
	.string "door.$"

PinestampAllotments_EventScript_Place_Text_5:
# 1501 "data/maps/PinestampAllotments/scripts.pory"
	.string "An old tool shed. The roof leaks, and\n"
	.string "the hose is full of holes.$"

PinestampAllotments_EventScript_Place_Text_6:
# 1508 "data/maps/PinestampAllotments/scripts.pory"
	.string "Rows and rows of seedlings. It's lovely\n"
	.string "and warm in there.$"

PinestampAllotments_EventScript_Place_Text_7:
# 1510 "data/maps/PinestampAllotments/scripts.pory"
	.string "The pump that feeds the sprinklers. It\n"
	.string "hums to itself.$"

PinestampAllotments_EventScript_Place_Text_8:
# 1512 "data/maps/PinestampAllotments/scripts.pory"
	.string "A scarecrow in Uncle Seng's old hat. It's\n"
	.string "doing a fine job.$"

PinestampAllotments_EventScript_Place_Text_9:
# 1514 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's a tractor. It's very red.\p"
	.string "Face a bed to sow or harvest all of it at\n"
	.string "once.$"

PinestampAllotments_EventScript_Place_Text_10:
# 1516 "data/maps/PinestampAllotments/scripts.pory"
	.string "Big rocks, all across the road. You can\n"
	.string "hear Tauros somewhere beyond them.$"

PinestampAllotments_EventScript_Compost_Text_0:
# 1529 "data/maps/PinestampAllotments/scripts.pory"
	.string "The compost bay.\n"
	.string "Ready to dig in: {STR_VAR_3}$"

PinestampAllotments_EventScript_Compost_Text_1:
# 1532 "data/maps/PinestampAllotments/scripts.pory"
	.string "It takes two of something to make any\n"
	.string "more, and there's nothing spare in the\l"
	.string "store.$"

PinestampAllotments_EventScript_Compost_Text_2:
# 1535 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like to put in? Every two\n"
	.string "make enough for one patch.$"

PinestampAllotments_EventScript_Compost_Text_3:
# 1550 "data/maps/PinestampAllotments/scripts.pory"
	.string "The bay's full to the top!$"

PinestampAllotments_EventScript_Compost_Text_4:
# 1552 "data/maps/PinestampAllotments/scripts.pory"
	.string "That's started to rot down nicely.\n"
	.string "Compost made: {STR_VAR_1}$"

PinestampAllotments_EventScript_NeighboursPlot_Text_0:
# 1560 "data/maps/PinestampAllotments/scripts.pory"
	.string "Cabbages and carrots, in very straight\n"
	.string "rows.\n"
	.string "Somebody takes this seriously.$"

PinestampAllotments_EventScript_Board_Text_0:
# 1565 "data/maps/PinestampAllotments/scripts.pory"
	.string "Pinestamp Allotments\n"
	.string "“Beds to let. Ask for Seng.”$"

PinestampAllotments_EventScript_Board_Text_1:
# 1573 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like to read?$"

PinestampAllotments_EventScript_Board_Text_2:
# 1575 "data/maps/PinestampAllotments/scripts.pory"
	.string "The next market$"

PinestampAllotments_EventScript_Board_Text_3:
# 1575 "data/maps/PinestampAllotments/scripts.pory"
	.string "Orders$"

PinestampAllotments_EventScript_Board_Text_4:
# 1575 "data/maps/PinestampAllotments/scripts.pory"
	.string "Neighbours$"

PinestampAllotments_EventScript_Board_Text_5:
# 1582 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Good neighbours, and how well\n"
	.string "{PLAYER} knows them”$"

PinestampAllotments_EventScript_BoardMarket_Text_0:
# 1597 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Market day today, until 8 PM!”$"

PinestampAllotments_EventScript_BoardMarket_Text_1:
# 1599 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Market day tomorrow, from 6 AM!”$"

PinestampAllotments_EventScript_BoardMarket_Text_2:
# 1601 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Next market: {STR_VAR_3},\n"
	.string "6 AM to 8 PM.”$"

PinestampAllotments_EventScript_BoardMarket_Text_3:
# 1604 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Wanted: {STR_VAR_1}\n"
	.string "Too many: {STR_VAR_2}”$"

PinestampAllotments_EventScript_BoardOrders_Text_0:
# 1614 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Wanted by {STR_VAR_3}:\n"
	.string "{STR_VAR_1}, for {STR_VAR_2}.”$"

PinestampAllotments_EventScript_BoardOrders_Text_1:
# 1616 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Pays ¥{STR_VAR_1}”$"

PinestampAllotments_EventScript_BoardOrders_Text_2:
# 1622 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nobody's ordered anything at the\n"
	.string "moment.$"

PinestampAllotments_EventScript_BoardOrders_Text_3:
# 1624 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Please deliver by hand!”$"

PinestampAllotments_EventScript_Tools_Text_0:
# 1630 "data/maps/PinestampAllotments/scripts.pory"
	.string "A spade and a fork, worn smooth at the\n"
	.string "handles.$"

PinestampAllotments_EventScript_BedMarker_Text_0:
# 1637 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Plot 1: {PLAYER}”$"

PinestampAllotments_EventScript_BedMarker_Text_1:
# 1639 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Plot 1: to let”$"
